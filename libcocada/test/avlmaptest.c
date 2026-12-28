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

#include "ctest.h"

#include "avlmap.h"
#include "errlog.h"
#include "memdbg.h"
#include "new.h"
#include "order.h"

typedef struct {
	int key;
} testkey_t;

typedef struct {
	double val;
} testval_t;

int cmp_testkey_t(const void *left, const void *right)
{
	return cmp_int(left, right);
}

int cmp_testkey_ptr_t(const void *left, const void *right)
{
	return cmp_int(*(const void **)left, *(const void **)right);
}


void avlmap_test_ins(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();

	// FLAT MAP

	avlmap *map = avlmap_new(sizeof(testkey_t), sizeof(testval_t), cmp_testkey_t);
	size_t n = 100;

	for (int i = 0, step = 10; i < step * n; i += step) {
		testkey_t key = {.key = i};
		testval_t val = {.val = (double)i};
		CTASSERT_MSG(test, !avlmap_contains(map, &key), "Should not contain key.");
		avlmap_ins(map, &key, &val);
		CTASSERT_MSG(test, avlmap_contains(map, &key), "Should contain key.");
		const testval_t *v = avlmap_get(map, &key);
		CTASSERT_EQ_DOUBLE_TOL(test, val.val, v->val, 0.1, 0);
	}

	DESTROY_FLAT(map, avlmap);

	// store pointers to objects

	map = avlmap_new(sizeof(testkey_t *), sizeof(testval_t *), cmp_testkey_ptr_t);

	for (int i = 0, step = 10; i < step * n; i += step) {
		testkey_t *key = NEW(testkey_t);
		key->key = i;
		testval_t *val = NEW(testval_t);
		val->val = (double)i;
		CTASSERT_MSG(test, !avlmap_contains(map, &key), "Should not contain key.");
		avlmap_ins(map, &key, &val);
		CTASSERT_MSG(test, avlmap_contains(map, &key), "Should contain key.");
		testval_t **v = (testval_t **)avlmap_get(map, &key);
		CTASSERT_EQ_DOUBLE_TOL(test, val->val, (*v)->val, 0.1, 0);
	}

	DESTROY(map, finaliser_cons(finaliser_cons(FNR(avlmap), finaliser_new_ptr()),
	                            finaliser_new_ptr()));


	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stdout, cp);
		CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
	}

}


void prt_map_entry(FILE *stream, void *entry)
{
	int **k = entry;
	double **v = (void *)((byte_t *)entry + sizeof(int *));
	fprintf(stream, "[KEY=%d VAL=%lf]", **k, **v);
}

void avlmap_test_del(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();

	// FLAT MAP

	avlmap *map = avlmap_new(sizeof(testkey_t), sizeof(testval_t), cmp_testkey_t);
	size_t n = 100;

	for (int i = 0, step = 10; i < step * n; i += step) {
		testkey_t key = {.key = i};
		testval_t val = {.val = (double)i};
		CTASSERT_MSG(test, !avlmap_contains(map, &key), "Should not contain key.");
		avlmap_ins(map, &key, &val);
		CTASSERT_MSG(test, avlmap_contains(map, &key), "Should contain key.");
		const testval_t *v = avlmap_get(map, &key);
		CTASSERT_EQ_DOUBLE_TOL(test, val.val, v->val, 0.1, 0);
	}

	for (int i = 0, step = 10; i < step * n; i += step) {
		testkey_t key = {.key = i};
		CTASSERT_MSG(test, avlmap_contains(map, &key), "Should contain key.");
		avlmap_del(map, &key);
		CTASSERT_MSG(test, !avlmap_contains(map, &key), "Should not contain key.");
	}
	CTASSERT_EQ_SIZE(test, 0, avlmap_size(map));

	DESTROY_FLAT(map, avlmap);

	// store pointers to objects

	map = avlmap_new(sizeof(testkey_t *), sizeof(testval_t *), cmp_testkey_ptr_t);

	for (int i = 0, step = 10; i < step * n; i += step) {
		testkey_t *key = NEW(testkey_t);
		key->key = i;
		testval_t *val = NEW(testval_t);
		val->val = (double)i;
		CTASSERT_MSG(test, !avlmap_contains(map, &key), "Should not contain key.");
		avlmap_ins(map, &key, &val);
		CTASSERT_MSG(test, avlmap_contains(map, &key), "Should contain key.");
		testval_t **v = (testval_t **)avlmap_get(map, &key);
		CTASSERT_EQ_DOUBLE_TOL(test, val->val, (*v)->val, 0.1, 0);
	}

	testkey_t *probekey = NEW(testkey_t);
	for (int i = 0, step = 10; i < step * n; i += step) {
		probekey->key = i;
		CTASSERT_MSG(test, avlmap_contains(map, &probekey), "Should contain key.");
		testkey_t *key;
		testval_t *val;
		avlmap_remv(map, &probekey, &key, &val);
		CTASSERT_MSG(test, !avlmap_contains(map, &probekey), "Should not contain key.");
		CTASSERT_EQ_DOUBLE_TOL(test, (double)(key->key), val->val, 0.1, 0);
		free(key);
		free(val);
	}
	CTASSERT_EQ_SIZE(test, 0, avlmap_size(map));
	free(probekey);


	DESTROY(map, finaliser_cons(finaliser_cons(FNR(avlmap), finaliser_new_ptr()),
	                            finaliser_new_ptr()));


	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stdout, cp);
		CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
	}

}


ctsuite *avlmap_get_test_suite()
{
	ctsuite *suite = ctsuite_new("avlmap");

	ctsuite_add_test_from_func(suite, avlmap_test_ins);
	ctsuite_add_test_from_func(suite, avlmap_test_del);

	return suite;
}
