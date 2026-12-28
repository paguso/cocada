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

#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "ctest.h"

#include "errlog.h"
#include "mathutil.h"



void test_is_prime_mr(ctest *test)
{
	//bool a = is_prime_mr(18023405708736723011);
	//bool b = is_prime_naive(18023405708736723011);

	uint64_t val = 1;
	for (size_t p = 0; p < 63; p++) {
		for (size_t n = 0; n < 1000; n++) {
			bool ispr = is_prime_mr(val);
			//DEBUG("%zu is %s prime\n", val, ispr ? "" : "NOT");
			if (ispr != is_prime_naive(val)) {
				ispr = is_prime_mr(val);
				CTASSERT_MSG(test, ispr == is_prime_naive(val), "primality test failed");
			}
			val++;
		}
		val <<= 1;
	}
}


void test_prime_succ(ctest *test)
{
	for (uint64_t n = 0; n < 100000; n++) {
		uint64_t psucc = prime_succ(n);
		//DEBUG("The prime successor of %"PRIu64" is %"PRIu64"\n", n, psucc);
		for (uint64_t s = n + 1; s < psucc; s++) {
			CTASSERT_MSG(test, !is_prime_mr(s), "Prime successor not minimal");
		}
		CTASSERT_MSG(test, is_prime_mr(psucc), "Prime successor is NOT a prime");
	}
}

void test_are_close(ctest *test)
{

	CTASSERT_MSG(test, are_close(1.23456, 1.23457, 0, 1e-3), "");
	CTASSERT_MSG(test, are_close(0.8-0.7, 0.1, 0, 1e-9), "");
	CTASSERT_MSG(test, !are_close(0.8-0.7, 0.2, 0, 1e-9), "");
}


void test_are_close_float(ctest *test)
{
	float a = 0.1f, b = 0.8f - 0.7f;
	CTASSERT(test, ARE_CLOSE_FLOAT(a, b));
	CTASSERT(test, ARE_CLOSE_FLOAT(1.0f, 1.0f + FLT_EPSILON)); // adjacent floats
	CTASSERT(test, !ARE_CLOSE_FLOAT(1.0f, 1.00001f));
	CTASSERT(test, are_close_float(1.0f, 1.2f, 0.25f, 0));
	CTASSERT(test, !are_close_float(1.0f, 1.3f, 0.25f, 0));
	// tolerances below 4 * FLT_EPSILON are invalid, even for equal values
	CTASSERT(test, !are_close_float(1.0f, 1.0f, 0, 1e-10f));
	CTASSERT(test, are_close_float(1.0f, 1.0f, 0, 0));
	CTASSERT_EQ_FLOAT(test, a, b);
	CTASSERT_EQ_FLOAT_TOL(test, 1.0f, 1.2f, 0.25f, 0);
	CTASSERT_EQ_DOUBLE_TOL(test, 1.0, 1.2, 0.25, 0);
}


ctsuite *mathutil_get_test_suite()
{
	ctsuite *suite = ctsuite_new("mathutil");
	//ctsuite_add_test_from_func(suite, test_is_prime_mr);
	ctsuite_add_test_from_func(suite, test_prime_succ);
	ctsuite_add_test_from_func(suite, test_are_close);
	ctsuite_add_test_from_func(suite, test_are_close_float);
	return suite;
}
