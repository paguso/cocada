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
 * @file cdsymtest.c
 * @author Paulo Fonseca
 * @ai ai-generated, Claude (Anthropic)
 */

#include <string.h>

#include "ctest.h"
#include "cdfile.h"
#include "cdsym.h"
#include "memdbg.h"
#include "new.h"


static const char *SRC_X =
    "/**\n * @file x.h\n * @author X\n * @brief X.\n */\n"
    "#if WIDTH == 1\n"
    "typedef char xchar_t;\n"
    "#else\n"
    "typedef int xchar_t;\n"
    "#endif\n"
    "typedef struct {\n\tint len;\n\tchar *s;\n} xstr;\n"
    "enum colour {\n\tRED,\n\tGREEN\n};\n"
    "void f(void);\n";

static const char *SRC_Y =
    "/**\n * @file y.h\n * @author Y\n * @brief Y.\n */\n"
    "void f(void);\n";


void test_cdsym_table(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cdfile *x = cdfile_new_from_str("lib/x.h", SRC_X, strlen(SRC_X));
	cdfile *y = cdfile_new_from_str("y.h", SRC_Y, strlen(SRC_Y));
	vec *files = vec_new(sizeof(cdfile *));
	vec_push_rawptr(files, x);
	vec_push_rawptr(files, y);
	cdsymtab *tab = cdsymtab_new(files);

	size_t n;
	const cdsym *s = cdsymtab_resolve(tab, "x.h", NULL, &n);
	CTASSERT(test, s && s->kind == CDD_FILE && s->file == x && n == 1);
	CTASSERT(test, s->decl && s->decl->kind == CDD_FILE);

	// alternative declarations in one file: one file, not ambiguous
	s = cdsymtab_resolve(tab, "xchar_t", NULL, &n);
	CTASSERT(test, s && s->kind == CDD_TYPEDEF && n == 1);

	s = cdsymtab_resolve(tab, "xstr.len", NULL, &n);
	CTASSERT(test, s && s->kind == CDD_MEMBER && n == 1);
	CTASSERT_EQ_CSTR(test, "xstr", s->parent->name);
	CTASSERT(test, cdsymtab_resolve(tab, "len", NULL, NULL) == NULL);

	// enum constants: qualified and plain
	CTASSERT(test, cdsymtab_resolve(tab, "colour.RED", NULL, NULL) != NULL);
	s = cdsymtab_resolve(tab, "GREEN", NULL, NULL);
	CTASSERT(test, s && s->kind == CDD_MEMBER);

	// declared in two files: prefer the referring one
	s = cdsymtab_resolve(tab, "f", y, &n);
	CTASSERT(test, s && s->file == y && n == 2);
	s = cdsymtab_resolve(tab, "f", x, NULL);
	CTASSERT(test, s->file == x);

	CTASSERT(test, cdsymtab_resolve(tab, "nothing", NULL, &n) == NULL && n == 0);

	cdsymtab_free(tab);
	DESTROY_FLAT(files, vec);
	cdfile_free(x);
	cdfile_free(y);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


ctsuite *cdsym_get_test_suite()
{
	ctsuite *suite = ctsuite_new("cdsym");
	ctsuite_add_test_from_func(suite, test_cdsym_table);
	return suite;
}
