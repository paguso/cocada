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

#include <stdlib.h>
#include <stdio.h>

#include "ctest.h"
#include "arrays.h"
#include "memdbg.h"
#include "order.h"
#include "randutil.h"
#include "range.h"
#include "sort.h"

void test_q_sort(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	size_t n = 100;
	size_t typesize = sizeof(int);
	int *arr = (int *)malloc(n * typesize);
	for (size_t i = 0; i < n; i++) {
		arr[i] = rand_range_size_t(0, 100);
	}
	quicksort(arr, n, typesize, cmp_int);
	for (size_t i = 0; i < n - 1; i++) {
		CTASSERT(test, arr[i] <= arr[i + 1]);
	}
	free(arr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");

}

void test_index_q_sort(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	size_t n = 100;
	size_t typesize = sizeof(int);
	int *arr = (int *)malloc(n * typesize);
	for (size_t i = 0; i < n; i++) {
		arr[i] = rand_range_size_t(0, 100);
	}
	size_t *idx = index_quicksort(arr, n, typesize, cmp_int);
	for (size_t i = 0; i < n - 1; i++) {
		CTASSERT(test, arr[idx[i]] <= arr[idx[i + 1]]);
	}
	free(arr);
	free(idx);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}

void test_succ(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	range_int r = range_arr_new_int(0, 500, 5);
	for (int i = 0; i < 505; i++) {
		size_t idx = succ(r.arr, r.n, sizeof(int), cmp_int, &i);
		if (idx == 0) {
			CTASSERT(test, i <= r.arr[0]);
		} else if (0 < idx && idx < r.n) {
			CTASSERT(test, r.arr[idx - 1] < i);
			CTASSERT(test, i <= r.arr[idx]);
		} else { // no successor
			CTASSERT(test, r.arr[r.n - 1] < i);
		}
	}
	free(r.arr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}

void test_strict_succ(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	range_int r = range_arr_new_int(0, 500, 5);
	for (int i = 0; i < 505; i++) {
		size_t idx = strict_succ(r.arr, r.n, sizeof(int), cmp_int, &i);
		if (idx == 0) {
			CTASSERT(test, i < r.arr[0]);
		} else if (0 < idx && idx < r.n) {
			CTASSERT(test, r.arr[idx - 1] <= i);
			CTASSERT(test, i < r.arr[idx]);
		} else { // no successor
			CTASSERT(test, r.arr[r.n - 1] <= i);
		}
	}
	free(r.arr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_pred(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	range_int r = range_arr_new_int(20, 520, 5);
	for (int i = 0; i < 525; i++) {
		size_t idx = pred(r.arr, r.n, sizeof(int), cmp_int, &i);
		if (0 <= idx && idx < r.n - 1) {
			CTASSERT(test, r.arr[idx] <= i);
			CTASSERT(test, i < r.arr[idx + 1]);
		} else if (idx == r.n - 1) {
			CTASSERT(test, r.arr[r.n - 1] <= i);
		} else { // no predecessor
			CTASSERT(test, i < r.arr[0]);
		}
	}
	free(r.arr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}

void test_strict_pred(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	range_int r = range_arr_new_int(20, 520, 5);
	for (int i = 0; i < 525; i++) {
		size_t idx = strict_pred(r.arr, r.n, sizeof(int), cmp_int, &i);
		if (0 <= idx && idx < r.n - 1) {
			CTASSERT(test, r.arr[idx] < i);
			CTASSERT(test, i <= r.arr[idx + 1]);
		} else if (idx == r.n - 1) {
			CTASSERT(test, r.arr[r.n - 1] < i);
		} else { // no predecessor
			CTASSERT(test, i <= r.arr[0]);
		}
	}
	free(r.arr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


ctsuite *sort_get_test_suite()
{
	ctsuite *suite = ctsuite_new("sort");
	ctsuite_add_test_from_func(suite, test_q_sort);
	ctsuite_add_test_from_func(suite, test_index_q_sort);
	ctsuite_add_test_from_func(suite, test_succ);
	ctsuite_add_test_from_func(suite, test_strict_succ);
	ctsuite_add_test_from_func(suite, test_pred);
	ctsuite_add_test_from_func(suite, test_strict_pred);
	return suite;
}
