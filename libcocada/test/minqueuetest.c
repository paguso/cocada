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
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "ctest.h"

#include "minqueue.h"
#include "deque.h"
#include "randutil.h"
#include "memdbg.h"

typedef struct _minqobj {
	int i;
	double f;
	char c;
} minqobj;

int minqobj_cmp(const void *first, const void *second)
{
	minqobj *f = (minqobj *)first;
	minqobj *s = (minqobj *)second;
	if (f->i < s->i) return -1;
	else if (f->i > s->i) return +1;
	else if (f->f < s->f) return -1;
	else if (f->f > s->f) return +1;
	else if (f->c < s->c) return -1;
	else if (f->c > s->c) return +1;
	else return 0;
}


void test_minqueue_push_pop(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	minqueue *q = minqueue_new(sizeof(minqobj), minqobj_cmp);
	deque *v = deque_new(sizeof(minqobj));

	size_t n = 1000;
	for (int i = 0; i < n; i++) {
		int r = rand_range_int(0, n);
		minqobj o = {(int)r, (double)r, (char)r};
		minqueue_push(q, &o);
		deque_push_back(v, &o);
	}
	CTASSERT_EQ_SIZE(test, n, minqueue_len(q));
	CTASSERT_EQ_SIZE(test, n, deque_len(v));

	const minqobj *min;
	for (int i = 0; i < n / 2; i++) {
		min = minqueue_min(q);
		for (int j = 0; j < deque_len(v); j++) {
			CTASSERT_MSG(test, minqobj_cmp(min, deque_get(v, j)) <= 0, "Min is not minimmal");
		}
		minqueue_del(q);
		deque_del_front(v);
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2), minqueue_len(q));


	for (int i = 0; i < n / 2; i++) {
		int r = rand_range_int(0, n);
		minqobj o = {(int)r, (double)r, (char)r};
		minqueue_push(q, &o);
		deque_push_back(v, &o);
	}
	CTASSERT_EQ_SIZE(test, n, minqueue_len(q));
	CTASSERT_EQ_SIZE(test, n, deque_len(v));

	for (int i = 0; i < n / 2; i++) {
		min = minqueue_min(q);
		for (int j = 0; j < deque_len(v); j++) {
			CTASSERT_MSG(test, minqobj_cmp(min, deque_get(v, j)) <= 0, "Min is not minimmal");
		}
		minqueue_del(q);
		deque_del_front(v);
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2), minqueue_len(q));

	min = minqueue_min(q);
	size_t nmin = 0;
	minqueue_iter *iter = minqueue_all_min(q);
	for (int j = 0; j < deque_len(v); j++) {
		if (minqobj_cmp(min, deque_get(v, j)) == 0) {
			nmin++;
		}
	}
	CTASSERT_MSG(test, nmin > 0, "must have at least one min");
	while (minqueue_iter_has_next(iter)) {
		CTASSERT_MSG(test, minqobj_cmp(min, minqueue_iter_next(iter)) == 0,
		             "iterator returns not min");
		nmin--;
	}
	CTASSERT_EQ_SIZE(test, 0, nmin);
	minqueue_iter_free(iter);

	DESTROY_FLAT(q, minqueue);
	DESTROY_FLAT(v, deque);
	memdbg_print_stats(stdout, true);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");

}


void test_minqueue_front_back(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	minqueue *q = minqueue_new(sizeof(int), cmp_int);
	deque *v = deque_new(sizeof(int));

	size_t n = 1000;
	for (int i = 0; i < n; i++) {
		int r = rand_range_int(0, n);
		minqueue_push_int(q, r);
		deque_push_back_int(v, r);
		CTASSERT_MSG(test, r == minqueue_back_int(q), "Wrong back value");
	}
	CTASSERT_EQ_SIZE(test, n, minqueue_len(q));
	CTASSERT_EQ_SIZE(test, n, deque_len(v));

	int imin;
	for (int i = 0; i < n / 2; i++) {
		imin = minqueue_min_int(q);
		for (int j = 0; j < deque_len(v); j++) {
			CTASSERT_MSG(test, imin <= deque_get_int(v, j), "Min is not minimmal");
		}
		int fq = minqueue_front_int(q);
		int fv = deque_front_int(v);
		CTASSERT_MSG(test, fq == fv, "Wrong front value");
		fq = minqueue_pop_int(q);
		CTASSERT_MSG(test, fq == fv, "Wrong front value");
		deque_del_front(v);
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2), minqueue_len(q));

	DESTROY_FLAT(q, minqueue);
	DESTROY_FLAT(v, deque);
	//memdbg_print_stats(stdout, true);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");

}


ctsuite *minqueue_get_test_suite()
{
	ctsuite *suite = ctsuite_new("minqueue");
	ctsuite_add_test_from_func(suite, test_minqueue_push_pop);
	ctsuite_add_test_from_func(suite, test_minqueue_front_back);
	return suite;
}
