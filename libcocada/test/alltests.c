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

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "CuTest.h"
#include "ctest.h"
#include "new.h"
#include "vec.h"

/*
 * Transitional runner: suites already translated to ctest are run by
 * ctest, the remaining ones by CuTest. Once every suite is translated,
 * the CuTest part goes away.
 */

// suites translated to ctest
ctsuite *arrays_get_test_suite();
ctsuite *binheap_get_test_suite();
ctsuite *cstrutil_get_test_suite();
ctsuite *hashset_get_test_suite();
ctsuite *mathutil_get_test_suite();
ctsuite *minqueue_get_test_suite();
ctsuite *randutil_get_test_suite();
ctsuite *range_get_test_suite();
ctsuite *segtree_get_test_suite();
ctsuite *sort_get_test_suite();
ctsuite *stack_get_test_suite();
ctsuite *strfileread_get_test_suite();

// suites still on CuTest
CuSuite *avl_get_test_suite();
CuSuite *avlmap_get_test_suite();
CuSuite *bitarray_get_test_suite();
CuSuite *bitbyte_get_test_suite();
CuSuite *bitvec_get_test_suite();
CuSuite *bytearray_get_test_suite();
CuSuite *deque_get_test_suite();
CuSuite *hashmap_get_test_suite();
CuSuite *serialise_get_test_suite();
CuSuite *strbuf_get_test_suite();
CuSuite *strview_get_test_suite();
CuSuite *vebset_get_test_suite();
CuSuite *vec_get_test_suite();
CuSuite *ctest_get_test_suite();


ctsuite *create_ctest_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, arrays_get_test_suite());
	ctsuite_add_child_suite(suite, binheap_get_test_suite());
	ctsuite_add_child_suite(suite, cstrutil_get_test_suite());
	ctsuite_add_child_suite(suite, hashset_get_test_suite());
	ctsuite_add_child_suite(suite, mathutil_get_test_suite());
	ctsuite_add_child_suite(suite, minqueue_get_test_suite());
	ctsuite_add_child_suite(suite, randutil_get_test_suite());
	ctsuite_add_child_suite(suite, range_get_test_suite());
	ctsuite_add_child_suite(suite, segtree_get_test_suite());
	ctsuite_add_child_suite(suite, sort_get_test_suite());
	ctsuite_add_child_suite(suite, stack_get_test_suite());
	ctsuite_add_child_suite(suite, strfileread_get_test_suite());
	return suite;
}


CuSuite *create_cutest_suite()
{
	CuSuite *suite = CuSuiteNew("all");
	CuSuiteAddSuite(suite, avl_get_test_suite());
	CuSuiteAddSuite(suite, avlmap_get_test_suite());
	CuSuiteAddSuite(suite, bitarray_get_test_suite());
	CuSuiteAddSuite(suite, bitbyte_get_test_suite());
	CuSuiteAddSuite(suite, bitvec_get_test_suite());
	CuSuiteAddSuite(suite, bytearray_get_test_suite());
	CuSuiteAddSuite(suite, deque_get_test_suite());
	CuSuiteAddSuite(suite, hashmap_get_test_suite());
	CuSuiteAddSuite(suite, serialise_get_test_suite());
	CuSuiteAddSuite(suite, strbuf_get_test_suite());
	CuSuiteAddSuite(suite, strview_get_test_suite());
	CuSuiteAddSuite(suite, vebset_get_test_suite());
	CuSuiteAddSuite(suite, vec_get_test_suite());
	CuSuiteAddSuite(suite, ctest_get_test_suite());
	return suite;
}


int main(int argc, char **argv)
{
	ctsuite *ctroot = create_ctest_suite();
	CuSuite *curoot = create_cutest_suite();
	int nfail = 0;
	bool cu_ok = true;
	if (argc > 1 && !strcmp(argv[1], "-l")) {
		fprintf(stdout, "Available tests\n");
		ctsuite_fprint(ctroot, stdout);
		CuSuitePrint(curoot);
	} else if (argc == 1) {
		nfail = ctsuite_run_all(ctroot);
		cu_ok = CuSuiteRun(curoot);
		CuSuitePrintResults(curoot, stdout);
	} else {
		// select suites and/or individual tests by name
		vec *names = vec_new(sizeof(char *));
		for (int i = 1; i < argc; i++) {
			vec_push_rawptr(names, argv[i]);
		}
		nfail = ctsuite_run(ctroot, names);
		DESTROY_FLAT(names, vec);
		for (int i = 1; i < argc; i++) {
			cu_ok = CuSuiteRunSuite(curoot, argv[i]) && cu_ok;
		}
		CuSuitePrintResults(curoot, stdout);
	}
	DESTROY_FLAT(ctroot, ctsuite);
	CuSuiteDelete(curoot);
	return (nfail == 0 && cu_ok) ? 0 : 1;
}
