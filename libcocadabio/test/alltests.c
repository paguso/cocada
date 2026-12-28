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


ctsuite *align_get_test_suite();
ctsuite *fasta_get_test_suite();
ctsuite *fastq_get_test_suite();


ctsuite *create_test_suite()
{
	ctsuite *suite = ctsuite_new("all");
	ctsuite_add_child_suite(suite, align_get_test_suite());
	ctsuite_add_child_suite(suite, fasta_get_test_suite());
	ctsuite_add_child_suite(suite, fastq_get_test_suite());
	return suite;
}

CTMAIN
