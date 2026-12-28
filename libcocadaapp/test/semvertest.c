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
#include "memdbg.h"
#include "new.h"
#include "semver.h"


void test_semver_from_str(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *src = "1.0.0-beta+exp.sha.5114f85";
	semver_res result = semver_new_from_str(src);
	CTASSERT_MSG(test, result.ok, "Semver parse error");
	semver *ver = result.val_ok;
	CTASSERT_EQ_INT(test, 1, ver->major);
	CTASSERT_EQ_INT(test, 0, ver->minor);
	CTASSERT_EQ_INT(test, 0, ver->patch);
	CTASSERT_EQ_CSTR(test, "beta", ver->pre_rel);
	CTASSERT_EQ_CSTR(test, "exp.sha.5114f85", ver->build);
	semver_free(ver);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


ctsuite *semver_get_test_suite()
{
	ctsuite *suite = ctsuite_new("semver");
	ctsuite_add_test_from_func(suite, test_semver_from_str);
	return suite;
}
