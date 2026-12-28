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
#include "avl.h"
#include "errlog.h"
#include "iter.h"
#include "memdbg.h"
#include "order.h"
#include "randutil.h"
#include "vec.h"

void print_int(FILE *stream, const void *ptr)
{
	fprintf(stream, "%d", *((int *)ptr));
}


typedef struct {
	int key;
	double value;
} obj_t;


int cmp_obj_t (const void *l, const void *r)
{
	obj_t *lo = (obj_t *)l;
	obj_t *ro = (obj_t *)r;
	if (lo->key == ro->key) return 0;
	if (lo->key < ro->key) return -1;
	else return +1;
}


void print_obj_t(FILE *stream, const void *ptr)
{
	fprintf(stream, "(key=%d value=%f)", ((obj_t *)ptr)->key,
	        ((obj_t *)ptr)->value);
}


int cmp_obj_t_refs (const void *l, const void *r)
{
	obj_t *lo = *((obj_t **)l);
	obj_t *ro = *((obj_t **)r);
	if (lo->key == ro->key) return 0;
	if (lo->key < ro->key) return -1;
	else return +1;
}


void print_obj_t_ref(FILE *stream, const void *ptr)
{
	fprintf(stream, "@%p(key=%d value=%f)", *((obj_t **)ptr),
	        (*(((obj_t **)ptr)))->key,
	        (*((obj_t **)ptr))->value);
}



void test_avl_ins(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	int half_univ = 100;
	// typed primitive values
	avl *tree = avl_new(sizeof(int), cmp_int);
	for (int i = 0; i < half_univ; i++) {
		int val = half_univ + ((i % 2) ? i : -i);
		DEBUG("Insert %d\n", val);
		CTASSERT_MSG(test, avl_ins_int(tree, val), "Failed AVL push");
		CTASSERT_MSG(test, !avl_ins_int(tree, val), "Wrongly well-succeeded AVL push");
		DEBUG_EXEC(avl_print(tree, stderr, print_int));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	DESTROY_FLAT(tree, avl);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// nodes with flat objects
	tree = avl_new(sizeof(obj_t), cmp_obj_t);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		obj_t obj;
		obj.key = key;
		obj.value = (double)key;
		DEBUG("\n\nInsert flat obj %d\n", key);
		CTASSERT_MSG(test, avl_ins(tree, &obj), "Failed AVL push");
		CTASSERT_MSG(test, !avl_ins(tree, &obj), "Wrongly well-succeeded AVL push");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t));
	DEBUG("\n\n\n");
	DESTROY(tree, finaliser_cons(FNR(avl), finaliser_new_empty()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// non-owned references with rawptr method
	// NB: plain array, not a vec, since a vec may relocate its backing
	// storage on push, which would invalidate pointers already held
	// by the tree
	obj_t *buf = malloc(half_univ * sizeof(obj_t));
	tree = avl_new(sizeof(obj_t *), cmp_obj_t_refs);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		buf[i] = (obj_t) {
			.key = key, .value = (double)key
		};
		DEBUG("\n\nInsert non-owned obj %d\n", key);
		CTASSERT_MSG(test, avl_ins_rawptr(tree, (void *)&buf[i]), "Failed AVL push");
		CTASSERT_MSG(test, !avl_ins_rawptr(tree, (void *)&buf[i]), "Wrongly well-succeeded AVL push");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	DESTROY_FLAT(tree, avl);
	free(buf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// owned references
	tree = avl_new(sizeof(obj_t *), cmp_obj_t_refs);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		obj_t *obj = NEW(obj_t);
		obj->key = key;
		obj->value = (double)key;
		DEBUG("\n\nInsert owned obj %d\n", key);
		CTASSERT_MSG(test, avl_ins_rawptr(tree, obj), "Failed AVL push");
		CTASSERT_MSG(test, !avl_ins_rawptr(tree, obj), "Wrongly well-succeeded AVL push");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	DESTROY(tree, finaliser_cons(FNR(avl), finaliser_new_ptr()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_avl_get(ctest *test)
{
	DEBUG("AVL Get");
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	int half_univ = 100;
	// typed primitive values
	avl *tree = avl_new(sizeof(int), cmp_int);
	for (int i = 0; i < half_univ; i++) {
		int val = half_univ + ((i % 2) ? i : -i);
		DEBUG("Get %d\n", val);
		CTASSERT_MSG(test, !avl_contains_int(tree, val), "AVL get error");
		CTASSERT_MSG(test, avl_ins_int(tree, val), "Failed AVL push");
		CTASSERT_MSG(test, avl_contains_int(tree, val), "AVL get error");
		DEBUG_EXEC(avl_print(tree, stderr, print_int));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	DESTROY_FLAT(tree, avl);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// nodes with flat objects
	tree = avl_new(sizeof(obj_t), cmp_obj_t);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		obj_t obj;
		obj.key = key;
		obj.value = (double)key;
		DEBUG("\n\nGet flat obj %d\n", key);
		const obj_t *ans = avl_get(tree, &obj);
		CTASSERT_MSG(test, ans == NULL, "AVL Get Fail");
		CTASSERT_MSG(test, avl_ins(tree, &obj), "Failed AVL push");
		ans = avl_get(tree, &obj);
		CTASSERT_MSG(test, cmp_obj_t(&obj, ans) == 0, "AVL Get Fail");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t));
	DEBUG("\n\n\n");
	DESTROY(tree, finaliser_cons(FNR(avl), finaliser_new_empty()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// non-owned references with rawptr method
	// NB: plain array, not a vec, since a vec may relocate its backing
	// storage on push, which would invalidate pointers already held
	// by the tree
	obj_t *buf = malloc(half_univ * sizeof(obj_t));
	tree = avl_new(sizeof(obj_t *), cmp_obj_t_refs);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		buf[i] = (obj_t) {
			.key = key, .value = (double)key
		};
		obj_t *obj_ref = &buf[i];
		DEBUG("\n\nInsert non-owned obj %d\n", key);
		CTASSERT_MSG(test, avl_get(tree, &obj_ref) == NULL, "AVL Get error");
		CTASSERT_MSG(test, avl_ins_rawptr(tree, obj_ref), "Failed AVL push");
		CTASSERT_MSG(test, avl_contains_rawptr(tree, obj_ref), "AVL Get error");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	DESTROY_FLAT(tree, avl);
	free(buf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// owned references
	tree = avl_new(sizeof(obj_t *), cmp_obj_t_refs);
	for (int i = 0; i < half_univ; i++) {
		int key = half_univ + ((i % 2) ? i : -i);
		obj_t *obj = NEW(obj_t);
		obj->key = key;
		obj->value = (double)key;
		DEBUG("\n\nInsert owned obj %d\n", key);
		CTASSERT_MSG(test, avl_get(tree, &obj) == NULL, "AVL Get error");
		CTASSERT_MSG(test, avl_ins_rawptr(tree, obj), "Failed AVL push");
		CTASSERT_MSG(test, cmp_obj_t_refs(avl_get(tree, &obj), &obj) == 0, "AVL Get error");
		DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	DESTROY(tree, finaliser_cons(FNR(avl), finaliser_new_ptr()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_avl_remv(ctest *test)
{
	DEBUG("AVL remove");
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	int half_univ = 10;
	// typed primitive values
	avl *tree = avl_new(sizeof(int), cmp_int);
	for (int i = 0; i < half_univ; i++) {
		int val = half_univ + ((i % 2) ? i : -i);
		//DEBUG("Insert %d\n", val);
		CTASSERT_MSG(test, avl_ins_int(tree, val), "Failed AVL push");
		//DEBUG_ACTION(avl_print(tree, stderr, print_int));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	// remove non-existent value
	CTASSERT_MSG(test, ! avl_del_int(tree, 2 * half_univ), "Attempt to delete non-existent element should return false");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	// remove leaf node
	CTASSERT_MSG(test, avl_del_int(tree, 2), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	CTASSERT_MSG(test, avl_del_int(tree, 4), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	CTASSERT_MSG(test, avl_del_int(tree, 6), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	CTASSERT_MSG(test, avl_del_int(tree, 13), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	CTASSERT_MSG(test, avl_del_int(tree, 17), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	CTASSERT_MSG(test, avl_del_int(tree, 19), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");
	DESTROY_FLAT(tree, avl);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");

	// owned references
	tree = avl_new(sizeof(obj_t *), cmp_obj_t_refs);
	for (int i = 0; i < half_univ; i++) {
		int val = half_univ + ((i % 2) ? i : -i);
		//DEBUG("Insert %d\n", val);
		obj_t *obj = NEW(obj_t);
		obj->key = val;
		obj->value = (double) val;
		CTASSERT_MSG(test, avl_ins_rawptr(tree, obj), "Failed AVL push");
		//DEBUG_ACTION(avl_print(tree, stderr, print_int));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	// remove non-existent value
	obj_t obj;
	obj_t *probe = &obj, *dest;
	obj.key = 2 * half_univ;
	CTASSERT_MSG(test, ! avl_remv(tree, &probe, &dest), "Attempt to delete non-existent element should return false");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	DEBUG("\n\n\n");
	// remove leaf node
	probe->key = 2;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	probe->key = 4;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	probe->key = 6;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	probe->key = 13;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	probe->key = 17;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	probe->key = 10;
	CTASSERT_MSG(test, avl_remv(tree, &probe, &dest), "Failed deletion");
	DEBUG_EXEC(avl_print(tree, stderr, print_obj_t_ref));
	CTASSERT_EQ_INT(test, probe->key, dest->key);
	free(dest);
	DEBUG("\n\n\n");
	DESTROY(tree, finaliser_cons(FNR(avl), finaliser_new_ptr()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}



void test_avl_get_iter(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	int half_univ = 10;
	// typed primitive values
	avl *tree = avl_new(sizeof(int), cmp_int);
	for (int i = 0; i < half_univ; i++) {
		int val = half_univ + ((i % 2) ? i : -i);
		//DEBUG("Insert %d\n", val);
		CTASSERT_MSG(test, avl_ins_int(tree, val), "Failed AVL push");
		//DEBUG_EXECUTE(avl_print(tree, stderr, print_int));
	}
	DEBUG_EXEC(avl_print(tree, stderr, print_int));
	DEBUG("\n\n\n");

	avl_iter *it = avl_get_iter(tree, PRE_ORDER);
	for (int k = 0; iter_has_next(avl_iter_as_iter(it)); k++) {
		int val = *((int *)iter_next(avl_iter_as_iter(it)));
		DEBUG("Pre-order[%d] = %d\n", k, val);
	}
	avl_iter_free(it);

	DEBUG("\n\n");
	it = avl_get_iter(tree, IN_ORDER);
	for (int k = 0; iter_has_next(avl_iter_as_iter(it)); k++) {
		int val = *((int *)iter_next(avl_iter_as_iter(it)));
		DEBUG("In-order[%d] = %d\n", k, val);
	}
	avl_iter_free(it);

	DEBUG("\n\n");
	it = avl_get_iter(tree, POST_ORDER);
	for (int k = 0; iter_has_next(avl_iter_as_iter(it)); k++) {
		int val = *((int *)iter_next(avl_iter_as_iter(it)));
		DEBUG("Post-order[%d] = %d\n", k, val);
	}
	avl_iter_free(it);
	DESTROY_FLAT(tree, avl);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_avl_del(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();

	// FLAT MAP

	avl *tree = avl_new(sizeof(int), cmp_int);
	size_t n = 20;

	for (int i = 0, step = 10; i < step * n; i += step) {
		int key = i;
		CTASSERT_MSG(test, !avl_contains(tree, &key), "Should not contain key.");
		avl_ins(tree, &key);
		CTASSERT_MSG(test, avl_contains(tree, &key), "Should contain key.");
		const int *v = avl_get(tree, &key);
		CTASSERT_EQ_INT(test, key, *v);

	}

	for (int i = 0, step = 10; i < step * n; i += step) {
		int key = i;
		DEBUG("\nDeleting %d\n\n", key);
		CTASSERT_MSG(test, avl_contains(tree, &key), "Should contain key.");
		avl_del(tree, &key);
		CTASSERT_MSG(test, !avl_contains(tree, &key), "Should not contain key.");
	}

	DESTROY_FLAT(tree, avl);

	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
		CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
	}

}


ctsuite *avl_get_test_suite()
{
	ctsuite *suite = ctsuite_new("avl");
	ctsuite_add_test_from_func(suite, test_avl_ins);
	ctsuite_add_test_from_func(suite, test_avl_get);
	ctsuite_add_test_from_func(suite, test_avl_remv);
	ctsuite_add_test_from_func(suite, test_avl_get_iter);
	ctsuite_add_test_from_func(suite, test_avl_del);
	return suite;
}
