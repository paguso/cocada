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
#include <string.h>

#include "ctest.h"
#include "new.h"
#include "vec.h"


ctsuite *arrays_get_test_suite();
ctsuite *avl_get_test_suite();
ctsuite *avlmap_get_test_suite();
ctsuite *binheap_get_test_suite();
ctsuite *bitarray_get_test_suite();
ctsuite *bitbyte_get_test_suite();
ctsuite *bitvec_get_test_suite();
ctsuite *bytearray_get_test_suite();
ctsuite *cstrutil_get_test_suite();
ctsuite *ctest_get_test_suite();
ctsuite *deque_get_test_suite();
ctsuite *hashmap_get_test_suite();
ctsuite *hashset_get_test_suite();
ctsuite *mathutil_get_test_suite();
ctsuite *minqueue_get_test_suite();
ctsuite *randutil_get_test_suite();
ctsuite *range_get_test_suite();
ctsuite *segtree_get_test_suite();
ctsuite *serialise_get_test_suite();
ctsuite *sort_get_test_suite();
ctsuite *stack_get_test_suite();
ctsuite *strbuf_get_test_suite();
ctsuite *strfileread_get_test_suite();
ctsuite *strview_get_test_suite();
ctsuite *vebset_get_test_suite();
ctsuite *vec_get_test_suite();


ctsuite *create_test_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, arrays_get_test_suite());
	ctsuite_add_child_suite(suite, avl_get_test_suite());
	ctsuite_add_child_suite(suite, avlmap_get_test_suite());
	ctsuite_add_child_suite(suite, binheap_get_test_suite());
	ctsuite_add_child_suite(suite, bitarray_get_test_suite());
	ctsuite_add_child_suite(suite, bitbyte_get_test_suite());
	ctsuite_add_child_suite(suite, bitvec_get_test_suite());
	ctsuite_add_child_suite(suite, bytearray_get_test_suite());
	ctsuite_add_child_suite(suite, cstrutil_get_test_suite());
	ctsuite_add_child_suite(suite, ctest_get_test_suite());
	ctsuite_add_child_suite(suite, deque_get_test_suite());
	ctsuite_add_child_suite(suite, hashmap_get_test_suite());
	ctsuite_add_child_suite(suite, hashset_get_test_suite());
	ctsuite_add_child_suite(suite, mathutil_get_test_suite());
	ctsuite_add_child_suite(suite, minqueue_get_test_suite());
	ctsuite_add_child_suite(suite, randutil_get_test_suite());
	ctsuite_add_child_suite(suite, range_get_test_suite());
	ctsuite_add_child_suite(suite, segtree_get_test_suite());
	ctsuite_add_child_suite(suite, serialise_get_test_suite());
	ctsuite_add_child_suite(suite, sort_get_test_suite());
	ctsuite_add_child_suite(suite, stack_get_test_suite());
	ctsuite_add_child_suite(suite, strbuf_get_test_suite());
	ctsuite_add_child_suite(suite, strfileread_get_test_suite());
	ctsuite_add_child_suite(suite, strview_get_test_suite());
	ctsuite_add_child_suite(suite, vebset_get_test_suite());
	ctsuite_add_child_suite(suite, vec_get_test_suite());
	return suite;
}


int main(int argc, char **argv)
{
	ctsuite *root = create_test_suite();
	int nfail = 0;
	if (argc > 1 && !strcmp(argv[1], "-l")) {
		fprintf(stdout, "Available tests\n");
		ctsuite_fprint(root, stdout);
	} else if (argc == 1) {
		nfail = ctsuite_run_all(root);
	} else {
		// select suites and/or individual tests by name
		vec *names = vec_new(sizeof(char *));
		for (int i = 1; i < argc; i++) {
			vec_push_rawptr(names, argv[i]);
		}
		nfail = ctsuite_run(root, names);
		DESTROY_FLAT(names, vec);
	}
	DESTROY_FLAT(root, ctsuite);
	return (nfail == 0) ? 0 : 1;
}
