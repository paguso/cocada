/*
 * COCADA - COCADA Collection of Algorithms and DAta Structures
 *
 * Copyright (C) 2016  Paulo G S Fonseca
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301  USA
 *
 */

#include <assert.h>
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "arrays.h"
#include "coretype.h"
#include "errlog.h"
#include "mathutil.h"
#include "new.h"
#include "randutil.h"



#define IMPL_DIVFLOOR( TYPE , ...)\
	TYPE divfloor_##TYPE(TYPE num, TYPE den) {\
		return num / den;\
	}

XX_UNSIGNED_INT(IMPL_DIVFLOOR)


#define IMPL_DIVCEIL( TYPE , ...)\
	TYPE divceil_##TYPE(TYPE num, TYPE den) {\
		return (num == 0) ? 0 : 1 + ((num - 1) / den);\
	}

XX_UNSIGNED_INT(IMPL_DIVCEIL)


#define IMPL_POW2CEIL( TYPE, ... )\
	TYPE pow2ceil_##TYPE( TYPE val ) {\
		TYPE pow = 1;\
		while (pow < val) pow *= 2;\
		return pow;\
	}

XX_UNSIGNED_INT(IMPL_POW2CEIL)


uint64_t mod_sum(uint64_t a, uint64_t b, uint64_t m)
{
	a %= m;
	b %= m;
	if ( a <= UINT64_MAX - b) {
		return (a + b) % m;
	} else {
		return b - ( m - a);
	}

}


uint64_t mod_mult(uint64_t a, uint64_t b, uint64_t m)
{
	uint64_t ans = 0;
	a = a % m;
	while (b > 0) {
		if ( IS_ODD(b) ) {
			ans = mod_sum(ans, a, m); // ans = ans + a mod m
		}
		a = mod_sum(a, a, m); // a = 2*a mod m
		b /= 2;
	}
	return ans % m;
}


uint64_t mod_pow(uint64_t b, uint64_t e, uint64_t m)
{
	b = b % m;
	if (b == 0) return 0;
	uint64_t ans = 1;
	while (e) {
		if ( IS_ODD(e) )
			ans = mod_mult(ans, b, m); // ans = (ans*b) % m;
		e >>= 1;
		b = mod_mult(b, b, m); // b = b^2 % m;
	}
	return ans;
}


bool is_prime_naive(uint64_t val)
{
	if (val < 2) return false;
	for (uint64_t q = 2; q * q <= val; q++) {
		if (val % q == 0) {
			return false;
		}
	}
	return true;
}


bool is_prime_mr(uint64_t n)
{
	uint64_t a[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
	uint64_t limits[] = {2046, 1373652, 25326000, 3215031750, 2152302898746, 3474749660382, 341550071728320, 3825123056546413050, 18446744073709551615ull};
	size_t nwitness[] = {1, 2, 3, 4, 5, 6, 7, 9, 12};
	if (n < 2) return false;
	if (n == 2) return true;
	if (IS_EVEN(n)) return false;

	size_t nwit = 1;
	for (size_t j = 0; j < 9 && n >= limits[j]; nwit = nwitness[++j]);

	uint64_t d = n - 1;
	uint64_t r = 0;
	while (IS_EVEN(d)) {
		d >>= 1;
		r += 1;
	}

	bool prime = true;
	for (size_t i = 0; prime && i < nwit; i++) {
		prime = false;
		uint64_t x = mod_pow(a[i], d, n); // (a[i]^d) mod n
		if ( x == 1 || x == (n - 1) ) {
			prime = true;
			continue;
		}
		for (size_t _j = 0; _j < r - 1; _j++) {
			x = mod_mult(x, x, n); // (x*x) % n;
			if ( x == n - 1 ) {
				prime = true;
				break;
			}
		}
	}
	return prime;
}


uint64_t prime_succ(uint64_t n)
{
	uint64_t firstfew[] = {2, 2, 2, 3, 5, 5, 7};
	if (n <= 6) return firstfew[n];
	uint64_t k = divceil_uint64_t(n, 6);
	assert (n <= k * 6);
	uint64_t ret = 6 * k - 1;
	bool pm = true;
	if (ret < n) {
		ret += 2;
		pm = false;
	}
	while ( !is_prime_mr(ret) ) {
		ret += (pm) ? 2 : 4;
		pm = !pm;
	}
	return ret;
}


#define INVALID_TOLERANCE(tol) !((tol) == 0.0 || ((tol) >= 4 * DBL_EPSILON && isfinite(tol)))
#define INVALID_TOLERANCE_FLOAT(tol) !((tol) == 0.0f || ((tol) >= 4 * FLT_EPSILON && isfinite(tol)))


bool are_close(double a, double b, double abs_tol, double rel_tol)
{
	if (INVALID_TOLERANCE(abs_tol) || INVALID_TOLERANCE(rel_tol))
		return false;

	// The following is needed to catch infinities of the same sign since their
	// difference is NAN. And rarely, finite inputs may also be equal.
	if (a == b)
		return true;

	// Since an infinity would have an infinite relative tolerance,
	// any finite number would be considered relatively close to an infinity.
	// Further we need to catch infinities of opposite signs whose
	// difference is infinite and would compare equal to their relative
	// tolerance. The following is needed for both those cases:
	if (isinf(a) || isinf(b))
		return false;

	// The below is effectively the same as:
	// abs(a - b) <= max(abs_tol, rel_tol * max(abs(a), abs(b)))
	double diff = fabs(a - b);
	return diff <= abs_tol ||
	       diff <= fabs(rel_tol * a) ||
	       diff <= fabs(rel_tol * b);
}


bool are_close_float(float a, float b, float abs_tol, float rel_tol)
{
	if (INVALID_TOLERANCE_FLOAT(abs_tol) || INVALID_TOLERANCE_FLOAT(rel_tol))
		return false;

	if (a == b)
		return true;

	if (isinf(a) || isinf(b))
		return false;

	float diff = fabsf(a - b);
	return diff <= abs_tol ||
	       diff <= fabsf(rel_tol * a) ||
	       diff <= fabsf(rel_tol * b);
}



#define __uchar_max UCHAR_MAX
#define __ushort_max USHRT_MAX
#define __uint_max UINT_MAX
#define __ulong_max ULONG_MAX
#define __ullong_max ULLONG_MAX
#define __size_t_max SIZE_MAX
#define __uint8_t_max UINT8_MAX
#define __uint16_t_max UINT16_MAX
#define __uint32_t_max UINT32_MAX
#define __uint64_t_max UINT32_MAX
#define __byte_t_max BYTE_MAX

#define IMPL_AVG(TYPE, ...)\
	double average_##TYPE(TYPE *vals, size_t n)\
	{\
		double avg = 0;\
		TYPE acc = 0;\
		for (size_t i = 0; i < n; i++) {\
			if ((__##TYPE##_max - acc) < vals[i]) {\
				avg += (double) acc / (double) n;\
				acc = 0;\
			}\
			acc += vals[i];\
		}\
		avg += (double) acc / (double) n;\
		return avg;\
	}

XX_UNSIGNED_INT(IMPL_AVG)

/*double average_uint64_t(uint64_t *vals, size_t n)
{
	double avg = 0;
	uint64_t acc = 0;
	for (size_t i = 0; i < n; i++) {
		if ((UINT64_MAX - acc) < vals[i]) {
			avg += (double) acc / (double) n;
			acc = 0;
		}
		acc += vals[i];
	}
	avg += (double) acc / (double) n;
	return avg;
}*/


#define SWAP(X, Y, TMP) \
	{ TMP = X; X = Y; Y = TMP;}


#define IMPL__PARTITION(TYPE, ...)\
	static size_t _partition_##TYPE(TYPE *v, size_t l, size_t r) {\
		assert(l < r);\
		TYPE tmp;\
		size_t p = rand_range_size_t(l, r);\
		SWAP(v[l], v[p], tmp);\
		size_t i = l;\
		size_t j = r-1;\
		while ( i < j ) {\
			while ( i < r && v[i] <= v[l] )\
				i++;\
			while ( v[j] > v[l] )\
				j--;\
			if ( i < j )\
				SWAP(v[i], v[j], tmp);\
		}\
		SWAP(v[l], v[j], tmp);\
		return j;\
	}

XX_PRIMITIVES(IMPL__PARTITION)


#define IMPL_KTH_SMALLEST(TYPE, ...)\
	TYPE kth_smallest_##TYPE(TYPE *v, size_t len, size_t k, bool dirty)\
	{\
		assert(k < len);\
		TYPE *w = v;\
		if (!dirty) {\
			w = ARR_NEW(TYPE , len);\
			memcpy(w, v, len * sizeof(TYPE));\
		}\
		size_t p = len;\
		size_t l = 0, r = len;\
		do {\
			p = _partition_##TYPE(w, l, r);\
			if ( p < k ) {\
				l = p + 1;\
			}\
			else if ( p > k ) {\
				r = p;\
			}\
		} while (p!=k);\
		if (dirty) \
			return w[p];\
		TYPE ret = w[p];\
		FREE(w);\
		return ret;\
	}

XX_PRIMITIVES(IMPL_KTH_SMALLEST)


#define IMPL_MEDIAN(TYPE, ...)\
	TYPE median_##TYPE(TYPE *v, size_t len, bool dirty)\
	{\
		return kth_smallest_##TYPE(v, len, len/2, dirty);\
	}

XX_PRIMITIVES(IMPL_MEDIAN)


