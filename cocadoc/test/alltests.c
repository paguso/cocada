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

/**
 * @file alltests.c
 * @author Paulo Fonseca
 * @ai ai-generated, Claude (Anthropic)
 */

#include <stdio.h>
#include <string.h>

#include "ctest.h"
#include "new.h"
#include "vec.h"


ctsuite *cdlexer_get_test_suite();
ctsuite *cddecl_get_test_suite();
ctsuite *cddoc_get_test_suite();
ctsuite *cdlint_get_test_suite();
ctsuite *cdsym_get_test_suite();
ctsuite *cdmd_get_test_suite();
ctsuite *cdconfig_get_test_suite();
ctsuite *cdmacro_get_test_suite();


ctsuite *create_test_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, cdlexer_get_test_suite());
	ctsuite_add_child_suite(suite, cddecl_get_test_suite());
	ctsuite_add_child_suite(suite, cddoc_get_test_suite());
	ctsuite_add_child_suite(suite, cdlint_get_test_suite());
	ctsuite_add_child_suite(suite, cdsym_get_test_suite());
	ctsuite_add_child_suite(suite, cdmd_get_test_suite());
	ctsuite_add_child_suite(suite, cdconfig_get_test_suite());
	ctsuite_add_child_suite(suite, cdmacro_get_test_suite());
	return suite;
}

CTMAIN
