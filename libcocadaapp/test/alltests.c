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


ctsuite *cli_get_test_suite();
ctsuite *semver_get_test_suite();


ctsuite *create_test_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, cli_get_test_suite());
	ctsuite_add_child_suite(suite, semver_get_test_suite());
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
