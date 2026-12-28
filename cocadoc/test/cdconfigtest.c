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
 * @file cdconfigtest.c
 * @author Paulo Fonseca
 * @ai ai-generated, Claude (Anthropic)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "ctest.h"
#include "cdconfig.h"
#include "memdbg.h"
#include "new.h"


void test_cdpath_join(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	const char *cases[][3] = {
		{".", "./doc/markdown", "doc/markdown"},
		{"cfg", "./doc", "cfg/doc"},
		{"cfg/", "doc/", "cfg/doc"},
		{"cfg", "./", "cfg"},
		{".", "./", "."},
		{"cfg", "/abs/path", "/abs/path"},
		{"", "a", "a"},
	};
	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		char *p = cdpath_join(cases[i][0], cases[i][1]);
		CTASSERT_EQ_CSTR(test, cases[i][2], p);
		FREE(p);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


static void write_text(const char *path, const char *text)
{
	FILE *f = fopen(path, "w");
	fputs(text, f);
	fclose(f);
}


void test_cdconfig_load(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char root[] = "/tmp/cocadoc-test-XXXXXX";
	CTASSERT(test, mkdtemp(root) != NULL);
	char path[512], cfgpath[512];
	const char *dirs[] = {"cfg", "base", "base/modA", "base/modA/src", "base/modA/src/sub",
	                      "base/modA/src/thrdpty", "base/modA/src/sub/thrdpty",
	                      "base/modB", "base/modB/src"
	                     };
	for (size_t i = 0; i < sizeof(dirs) / sizeof(dirs[0]); i++) {
		snprintf(path, sizeof(path), "%s/%s", root, dirs[i]);
		mkdir(path, 0755);
	}
	const char *files[] = {"base/modA/src/x.h", "base/modA/src/sub/y.h",
	                       "base/modA/src/x.c", "base/modA/src/thrdpty/t.h",
	                       "base/modA/src/sub/thrdpty/u.h", "base/modA/src/old_deprecated.h",
	                       "base/modB/src/w.h"
	                      };
	for (size_t i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
		snprintf(path, sizeof(path), "%s/%s", root, files[i]);
		write_text(path, "\n");
	}
	snprintf(cfgpath, sizeof(cfgpath), "%s/cfg/cocadoc.config", root);
	write_text(cfgpath,
	           "// a comment\n"
	           "PROJECT_NAME = Test   // trailing comment\n"
	           "VERSION =\n"
	           "\n"
	           "OUTPUT_DIRECTORY = ./out\n"
	           "BASE_DIR = ../base\n"
	           "MODULES = modB  modA\n"
	           "EXCLUDE_DIRS = thrdpty\n"
	           "EXCLUDE_FILES = *deprecated.h *temporary.h\n");

	char err[256] = "";
	cdconfig *cfg = cdconfig_load(cfgpath, err, sizeof(err));
	CTASSERT_MSG(test, cfg != NULL, err);
	CTASSERT_EQ_CSTR(test, "Test", cfg->project_name);
	CTASSERT(test, cfg->version == NULL);
	CTASSERT_EQ_CSTR(test, "markdown", cfg->output_type);
	snprintf(path, sizeof(path), "%s/cfg/out", root);
	CTASSERT_EQ_CSTR(test, path, cfg->output_dir);
	CTASSERT_EQ_SIZE(test, 2, vec_len(cfg->modules));

	vec *headers = cdconfig_find_headers(cfg);
	CTASSERT_EQ_SIZE(test, 3, vec_len(headers));
	const char *expected[] = {"base/modB/src/w.h", "base/modA/src/sub/y.h", "base/modA/src/x.h"};
	for (size_t i = 0; i < 3 && i < vec_len(headers); i++) {
		snprintf(path, sizeof(path), "%s/cfg/../%s", root, expected[i]);
		CTASSERT_EQ_CSTR(test, path, (char *)vec_get_rawptr(headers, i));
	}
	DESTROY(headers, finaliser_cons(FNR(vec), finaliser_new_ptr()));
	cdconfig_free(cfg);

	// errors
	const char *bad[][2] = {
		{"FOO = 1\n", "unknown key FOO"},
		{"MODULES\n", "expected KEY = value"},
		{"OUTPUT_TYPE = html\n", "unsupported OUTPUT_TYPE html"},
	};
	for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
		write_text(cfgpath, bad[i][0]);
		CTASSERT(test, cdconfig_load(cfgpath, err, sizeof(err)) == NULL);
		CTASSERT_MSG(test, strstr(err, bad[i][1]) != NULL, err);
	}
	snprintf(path, sizeof(path), "%s/none.config", root);
	CTASSERT(test, cdconfig_load(path, err, sizeof(err)) == NULL);
	CTASSERT_MSG(test, strstr(err, "cannot read") != NULL, err);

	char cmd[600];
	snprintf(cmd, sizeof(cmd), "rm -rf %s", root);
	CTASSERT_EQ_INT(test, 0, system(cmd));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


ctsuite *cdconfig_get_test_suite()
{
	ctsuite *suite = ctsuite_new("cdconfig");
	ctsuite_add_test_from_func(suite, test_cdpath_join);
	ctsuite_add_test_from_func(suite, test_cdconfig_load);
	return suite;
}
