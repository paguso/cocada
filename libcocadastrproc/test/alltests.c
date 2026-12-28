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


ctsuite* alphabet_get_test_suite();
ctsuite* roaringbitvec_get_test_suite();
ctsuite* sais_get_test_suite();
ctsuite* xstr_get_test_suite();
ctsuite* xstrreader_get_test_suite();
ctsuite* csrsbitarr_get_test_suite();


ctsuite *create_test_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, alphabet_get_test_suite());
	ctsuite_add_child_suite(suite, csrsbitarr_get_test_suite());
	ctsuite_add_child_suite(suite, roaringbitvec_get_test_suite());
	ctsuite_add_child_suite(suite, sais_get_test_suite());
	ctsuite_add_child_suite(suite, xstr_get_test_suite());
	ctsuite_add_child_suite(suite, xstrreader_get_test_suite());
	return suite;
}


CTMAIN
