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
#include "cstrutil.h"
#include "order.h"
#include "hash.h"
#include "hashmap.h"
#include "memdbg.h"


void test_hashmap_int(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	hashmap *hmap = hashmap_new(sizeof(uint32_t), sizeof(uint32_t),
	                            ident_hash_uint32_t, eq_uint32_t);

	size_t n = 1000000;
	for (int i = 0; i < n; i++) {
		//printf("Adding [%d,%d] to hashmap\n", i, i);
		hashmap_ins(hmap, &i, &i);
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));

	for (int i = 0; i < n; i++) {
		CTASSERT_MSG(test, hashmap_contains(hmap, &i), "map should contain key");
		CTASSERT_EQ_INT(test, i, *((int *)hashmap_get(hmap, &i)));
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));

	for (int i = 0; i < n; i += 7) {
		CTASSERT_MSG(test, hashmap_contains(hmap, &i), "map should contain key");
		hashmap_del(hmap, &i);
		CTASSERT_MSG(test, !hashmap_contains(hmap, &i), "map should NOT contain key");
		n--;
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));
	DESTROY_FLAT(hmap, hashmap);
	if (! memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}




typedef struct {
	uint64_t k1;
	uint64_t k2;
	char *k3;
} object;

void object_finalise(void *ptr, const finaliser *fnr)
{
}

uint64_t hash_bin_str(const void *key)
{
	char *s = ((char **)key)[0];
	size_t n = strlen(s);
	uint64_t h = 0;
	uint64_t pow = 2;
	for (size_t i = 0; i < n; i++) {
		h = (pow * h) +  (s[i] - '0');
	}
	return h;
}

bool bin_str_eq(const void *a, const void *b)
{
	char *sa = ((char **)a)[0];
	char *sb = ((char **)b)[0];
	return strcmp(sa, sb) == 0;
}

void test_hashmap_obj(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	hashmap *hmap = hashmap_new(sizeof(char *), sizeof(object), hash_bin_str,
	                            bin_str_eq);

	uint64_t n = 100;
	uint64_t mink = 1;
	mink <<= 32;
	uint64_t maxk = mink + n;
	for (uint64_t i = mink; i < maxk; i++) {
		char *k = cstr_new(64);
		uint_to_cstr(k, i, 'b');
		//printf("%zu => adding %s to hashmap\n", i-mink, k);
		object v = {i, i + 1, k};
		hashmap_ins(hmap, &k, &v);
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));

	for (uint64_t i = mink; i < maxk; i++) {
		char *k = cstr_new(64);
		uint_to_cstr(k, i, 'b');
		CTASSERT_MSG(test, hashmap_contains(hmap, &k), "map should contain key");
		object *v = (object *)hashmap_get(hmap, &k);
		CTASSERT_MSG(test, i == v->k1, "wrong k1 value");
		CTASSERT_MSG(test, i + 1 == v->k2, "wrong k2 value");
		CTASSERT_MSG(test, strcmp(k, v->k3) == 0, "wrong k3 value");
		FREE(k);
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));

	for (uint64_t i = mink; i < maxk; i += 2) {
		char *k = cstr_new(64);
		uint_to_cstr(k, i, 'b');
		CTASSERT_MSG(test, hashmap_contains(hmap, &k), "map should contain key");
		char *rem_key;
		object rem_val;
		hashmap_remv(hmap, &k, &rem_key, &rem_val);
		free(rem_key);
		CTASSERT_MSG(test, !hashmap_contains(hmap, &k), "map should NOT contain key");
		n--;
		FREE(k);
	}

	hashmap_fit(hmap);

	for (uint64_t i = mink; i < maxk; i++) {
		char *k = cstr_new(64);
		uint_to_cstr(k, i, 'b');
		if (i % 2) {
			object *v = (object *)hashmap_get(hmap, &k);
			CTASSERT_MSG(test, hashmap_contains(hmap, &k), "map should contain key");
			CTASSERT_MSG(test, i == v->k1, "wrong k1 value");
			CTASSERT_MSG(test, i + 1 == v->k2, "wrong k2 value");
			CTASSERT_MSG(test, strcmp(k, v->k3) == 0, "wrong k3 value");
		} else {
			object *v = (object *)hashmap_get(hmap, &k);
			CTASSERT_MSG(test, v == NULL, "should be null");
		}
		FREE(k);
	}
	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));


	CTASSERT_EQ_SIZE(test, n, hashmap_size(hmap));
	DESTROY(hmap, finaliser_cons(finaliser_cons(FNR(hashmap), finaliser_new_ptr()),
	                             FNR(object)));
	if (! memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}



ctsuite *hashmap_get_test_suite()
{
	ctsuite *suite = ctsuite_new("hashmap");
	ctsuite_add_test_from_func(suite, test_hashmap_int);
	ctsuite_add_test_from_func(suite, test_hashmap_obj);
	return suite;
}
