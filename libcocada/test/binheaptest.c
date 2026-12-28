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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ctest.h"

#include "arrays.h"
#include "binheap.h"
#include "randutil.h"
#include "order.h"



int cmp_ptr_dbl(const void *p1, const void *p2)
{
	double d1 = (*((double **)p1))[0];
	double d2 = (*((double **)p2))[0];
	if ( d1 < d2 )
		return -1;
	else if ( d1 == d2 )
		return 0;
	else
		return +1;
}


/*
 * Tests storing pointers to double
 */
void test_binheap_ins_remv(ctest *test)
{
	size_t len = 10;
	binheap *maxheap = binheap_new(sizeof(double *), &cmp_ptr_dbl);
	CTASSERT_EQ_SIZE(test, 0, binheap_size(maxheap));

	double rv[len];
	for (size_t i = 0; i < len; ++i) rv[i] = (double)i;
	shuffle_arr(rv, len, sizeof(double));


	for (size_t i = 0; i < len; i++) {
		double *d = &rv[i];
		binheap_ins(maxheap, &d);
		CTASSERT_EQ_SIZE(test, i + 1, binheap_size(maxheap));
	}


	for (size_t i = 0; i < len; i++) {
		double *d;
		binheap_remv(maxheap, &d);
		//printf("maxheap #%zu = %f\n",i,d);
		CTASSERT_EQ_SIZE(test, len - i - 1, binheap_size(maxheap));
		CTASSERT_EQ_DOUBLE_TOL(test, (double)(len - i - 1), *d, 0.1, 0);
	}

	DESTROY(maxheap, FNR(binheap));
}


void test_binheap_ins_remv_int(ctest *test)
{
	size_t len = 10;
	binheap *maxheap = binheap_new(sizeof(int), cmp_int);
	CTASSERT_EQ_SIZE(test, 0, binheap_size(maxheap));

	int rv[len];
	for (size_t i = 0; i < len; i++) rv[i] = i;
	shuffle_arr(rv, len, sizeof(int));

	for (size_t i = 0; i < len; i++) {
		binheap_ins_int(maxheap, rv[i]);
		CTASSERT_EQ_SIZE(test, i + 1, binheap_size(maxheap));
	}


	for (size_t i = 0; i < len; i++) {
		int d;
		d = binheap_remv_int(maxheap);
		//printf("maxheap #%zu = %d\n",i,d);
		CTASSERT_EQ_SIZE(test, len - i - 1, binheap_size(maxheap));
		CTASSERT_EQ_INT(test, (int)(len - i - 1), d);
	}

	DESTROY(maxheap, FNR(binheap));
}



ctsuite *binheap_get_test_suite()
{
	ctsuite *suite = ctsuite_new("binheap");
	ctsuite_add_test_from_func(suite, test_binheap_ins_remv);
	ctsuite_add_test_from_func(suite, test_binheap_ins_remv_int);
	return suite;
}
