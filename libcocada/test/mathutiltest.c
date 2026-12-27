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

#include <inttypes.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "CuTest.h"

#include "errlog.h"
#include "mathutil.h"



void test_is_prime_mr(CuTest *tc)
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
				CuAssert(tc, "primality test failed", ispr == is_prime_naive(val));
			}
			val++;
		}
		val <<= 1;
	}
}


void test_prime_succ(CuTest *tc)
{
	for (uint64_t n = 0; n < 100000; n++) {
		uint64_t psucc = prime_succ(n);
		//DEBUG("The prime successor of %"PRIu64" is %"PRIu64"\n", n, psucc);
		for (uint64_t s = n + 1; s < psucc; s++) {
			CuAssert(tc, "Prime successor not minimal", !is_prime_mr(s));
		}
		CuAssert(tc, "Prime successor is NOT a prime", is_prime_mr(psucc));
	}
}

void test_are_close(CuTest *tc)
{

	CuAssert(tc, "", are_close(1.23456, 1.23457, 0, 1e-3));
	CuAssert(tc, "", are_close(0.8-0.7, 0.1, 0, 1e-9));
	CuAssert(tc, "", !are_close(0.8-0.7, 0.2, 0, 1e-9));
}


CuSuite *mathutil_get_test_suite()
{
	CuSuite *suite = CuSuiteNew("mathutil");
	//SUITE_ADD_TEST(suite, test_is_prime_mr);
	SUITE_ADD_TEST(suite, test_prime_succ);
	SUITE_ADD_TEST(suite, test_are_close);
	return suite;
}
