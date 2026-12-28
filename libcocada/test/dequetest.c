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

#include "deque.h"
#include "memdbg.h"
#include "new.h"

typedef struct _dequeobj {
	int i;
	double f;
	char c;
} dequeobj;


void test_deque_push_pop(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	size_t n = 10000;
	deque *q = deque_new(sizeof(dequeobj));
	CTASSERT_EQ_SIZE(test, 0, deque_len(q));
	CTASSERT(test, deque_empty(q));

	for (int i = 0; i < n; i++) {
		dequeobj o = {i, (double)i, (char)i};
		deque_push_back(q, &o);
	}
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	dequeobj o;
	for (int i = 0; i < n / 2; i++) {
		deque_pop_front(q, &o);
		CTASSERT_EQ_INT(test, i, o.i);
		CTASSERT_EQ_DOUBLE_TOL(test, (double)i, o.f, 0.1, 0);
		CTASSERT_EQ_CHAR(test, (char)i, o.c);
		deque_push_back(q, &o);
	}
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	for (int i = n / 2 - 1; i >= 0; i--) {
		deque_pop_back(q, &o);
		CTASSERT_EQ_INT(test, i, o.i);
		CTASSERT_EQ_DOUBLE_TOL(test, (double)(i), o.f, 0.1, 0);
		CTASSERT_EQ_CHAR(test, (char)(i), o.c);
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2), deque_len(q));

	for (int i = 0; i < n / 4; i++) {
		if (i % 2 == 0) {
			deque_pop_back(q, &o);
			CTASSERT_EQ_INT(test, n - 1 - (i / 2), o.i);
			CTASSERT_EQ_DOUBLE_TOL(test, (double)(n - 1 - (i / 2)), o.f, 0.1, 0);
			CTASSERT_EQ_CHAR(test, (char)(n - 1 - (i / 2)), o.c);
		} else {
			deque_pop_front(q, &o);
			CTASSERT_EQ_INT(test, (n / 2) + ((i - 1) / 2), o.i);
			CTASSERT_EQ_DOUBLE_TOL(test, (double)((n / 2) + ((i - 1) / 2)), o.f, 0.1, 0);
			CTASSERT_EQ_CHAR(test, (char)((n / 2) + ((i - 1) / 2)), o.c);
		}
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2) - (n / 4), deque_len(q));
	DESTROY_FLAT(q, deque);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_deque_push_pop_refs(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	size_t n = 10000;
	deque *q = deque_new(sizeof(dequeobj *));
	CTASSERT_EQ_SIZE(test, 0, deque_len(q));
	CTASSERT(test, deque_empty(q));

	for (int i = 0; i < n; i++) {
		dequeobj *o = NEW(dequeobj);
		*o = (dequeobj) {
			.i = i, .f = (double)i, .c = (char)i
		};
		deque_push_back_rawptr(q, o);
	}
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	dequeobj *o;
	for (int i = 0; i < n / 2; i++) {
		o = deque_pop_front_rawptr(q);
		CTASSERT_EQ_INT(test, i, o->i);
		CTASSERT_EQ_DOUBLE_TOL(test, (double)i, o->f, 0.1, 0);
		CTASSERT_EQ_CHAR(test, (char)i, o->c);
		deque_push_back(q, &o);
	}
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	for (int i = n / 2 - 1; i >= 0; i--) {
		deque_pop_back(q, &o);
		CTASSERT_EQ_INT(test, i, o->i);
		CTASSERT_EQ_DOUBLE_TOL(test, (double)(i), o->f, 0.1, 0);
		CTASSERT_EQ_CHAR(test, (char)(i), o->c);
		free(o);
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2), deque_len(q));

	for (int i = 0; i < n / 4; i++) {
		if (i % 2 == 0) {
			deque_pop_back(q, &o);
			CTASSERT_EQ_INT(test, n - 1 - (i / 2), o->i);
			CTASSERT_EQ_DOUBLE_TOL(test, (double)(n - 1 - (i / 2)), o->f, 0.1, 0);
			CTASSERT_EQ_CHAR(test, (char)(n - 1 - (i / 2)), o->c);
			free(o);
		} else {
			deque_pop_front(q, &o);
			CTASSERT_EQ_INT(test, (n / 2) + ((i - 1) / 2), o->i);
			CTASSERT_EQ_DOUBLE_TOL(test, (double)((n / 2) + ((i - 1) / 2)), o->f, 0.1, 0);
			CTASSERT_EQ_CHAR(test, (char)((n / 2) + ((i - 1) / 2)), o->c);
			free(o);
		}
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2) - (n / 4), deque_len(q));
	DESTROY(q, finaliser_cons(FNR(deque), finaliser_new_ptr()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_deque_push_pop_int(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	size_t n = 10000;
	deque *q = deque_new_int();
	CTASSERT_EQ_SIZE(test, 0, deque_len(q));
	CTASSERT(test, deque_empty(q));

	for (int i = 0; i < n; i++) {
		deque_push_back_int(q, i);
	}
	// 0 1 2 ... n-1
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	int o;
	for (int i = 0; i < n / 2; i++) {
		o = deque_pop_front_int(q);
		CTASSERT_EQ_INT(test, i, o);
		deque_push_back_int(q, o);
	}
	// n/2 n/2+1 ... n-1 0 1 2 ... n/2-1
	CTASSERT_EQ_SIZE(test, n, deque_len(q));

	for (int i = n / 2 - 1; i >= 0; i--) {
		o = deque_pop_back_int(q);
		CTASSERT_EQ_INT(test, i, o);
	}
	// n/2 n/2+1 ... n-1
	CTASSERT_EQ_SIZE(test, n - (n / 2), deque_len(q));

	for (int i = 0; i < n - (n / 2); i++) {
		CTASSERT_EQ_INT(test, deque_get_int(q, i), n / 2 + i);
	}

	for (int i = 0; i < n / 4; i++) {
		if (i % 2 == 0) {
			o = deque_pop_back_int(q);
			CTASSERT_EQ_INT(test, n - 1 - (i / 2), o);
		} else {
			o = deque_pop_front_int(q);
			CTASSERT_EQ_INT(test, (n / 2) + ((i - 1) / 2), o);
		}
	}
	CTASSERT_EQ_SIZE(test, n - (n / 2) - (n / 4), deque_len(q));
	DESTROY_FLAT(q, deque);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}



ctsuite *deque_get_test_suite()
{
	ctsuite *suite = ctsuite_new("deque");
	ctsuite_add_test_from_func(suite, test_deque_push_pop);
	ctsuite_add_test_from_func(suite, test_deque_push_pop_refs);
	ctsuite_add_test_from_func(suite, test_deque_push_pop_int);
	return suite;
}
