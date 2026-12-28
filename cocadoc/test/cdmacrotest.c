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
 * @file cdmacrotest.c
 * @author Paulo Fonseca
 * @ai ai-generated, Claude (Anthropic)
 */

#include <string.h>

#include "ctest.h"
#include "cddecl.h"
#include "cdfile.h"
#include "cdmacro.h"
#include "memdbg.h"
#include "new.h"


static const char *SRC_LIB =
    "#define XX_LIST(XX, ...) \\\n"
    "\tXX(int, __VA_ARGS__) \\\n"
    "\tXX(double, __VA_ARGS__)\n"
    "/**\n * @brief Declares a trait.\n */\n"
    "#define DECL_TRAIT(TYPE, TRAIT)\\\n"
    "\t/** @brief The TRAIT trait of a TYPE. */\\\n"
    "\tTRAIT * TYPE##_as_##TRAIT( TYPE *self );\n"
    "#define DECL_RESULT_OK(NAME, T) \\\n"
    "\ttypedef struct {\\\n\t\tbool ok; /**< Success */\\\n\t\tT val; /**< The T value */\\\n"
    "\t} NAME##_res;\n";

static const char *SRC_VEC =
    "/**\n * @brief Declares vec_push_TYPE.\n */\n"
    "#define DECL_VEC_PUSH( TYPE ) \\\n"
    "\t/**\\\n"
    "\t * @brief Appends a TYPE copy of @p val.\\\n"
    "\t */\\\n"
    "\tvoid vec_push_##TYPE(vec *v, TYPE val);\n"
    "#define DECL_VEC_GET( TYPE ) \\\n"
    "\tTYPE vec_get_##TYPE(const vec *v, size_t pos);\n"
    "/**\n * @brief Not used: composite.\n */\n"
    "#define DECL_TYPED_VEC( TYPE , ...) \\\n"
    "\tDECL_VEC_PUSH(TYPE) \\\n"
    "\tDECL_VEC_GET(TYPE)\n"
    "#define DECL_TWO(TYPE) int one_##TYPE(void); /** @hide */ int two_##TYPE(void);\n"
    "#define REC(X) REC(X)\n"
    "XX_LIST(DECL_TYPED_VEC)\n"
    "XX_LIST(DECL_TWO)\n"
    "/**\n * @brief The iterator as an iter.\n */\n"
    "DECL_TRAIT(vec_iter, iter);\n"
    "DECL_RESULT_OK(semver, semver *);\n"
    "DECL_RESULT_OK(version, int);\n"
    "UNKNOWN_MACRO(x)\n"
    "REC(1)\n";


static const char *inst_name(const cdfamily *fam, size_t i)
{
	return ((const cdinstance *)vec_get(fam->instances, i))->decl->name;
}


void test_cdmacro_families(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cdfile *lib = cdfile_new_from_str("lib.h", SRC_LIB, strlen(SRC_LIB));
	cdfile *vf = cdfile_new_from_str("vec.h", SRC_VEC, strlen(SRC_VEC));
	vec *files = vec_new(sizeof(cdfile *));
	vec_push_rawptr(files, lib);
	vec_push_rawptr(files, vf);
	cdmacrotab *tab = cdmacrotab_new(files);

	vec *warns = vec_new(sizeof(cdmacrowarn));
	vec *fams = cdmacro_families(tab, vf, warns);
	// vec_push, vec_get, one, two, as_trait, semver_res, version_res
	CTASSERT_EQ_SIZE(test, 7, vec_len(fams));

	const cdfamily *push = vec_get(fams, 0);
	CTASSERT_EQ_CSTR(test, "DECL_VEC_PUSH", push->gen->name);
	CTASSERT_EQ_CSTR(test, "vec_push_TYPE", push->pattern->name);
	CTASSERT_EQ_CSTR(test, "void vec_push_TYPE(vec *v, TYPE val)", push->pattern->sig);
	CTASSERT_EQ_CSTR(test, "vec_push_TYPE", cdfamily_name(push));
	CTASSERT_EQ_SIZE(test, 2, vec_len(push->instances));
	CTASSERT_EQ_CSTR(test, "vec_push_int", inst_name(push, 0));
	CTASSERT_EQ_CSTR(test, "vec_push_double", inst_name(push, 1));
	CTASSERT_EQ_CSTR(test, "int", ((const cdinstance *)vec_get(push->instances, 0))->args);
	CTASSERT_EQ_CSTR(test, "XX_LIST(DECL_TYPED_VEC)", (char *)vec_get_rawptr(push->via, 0));
	// documented by the doc in the body, not by the one above the #define
	CTASSERT(test, push->doc_decl == push->pattern);
	CTASSERT_EQ_CSTR(test, "/**\n\t * @brief Appends a TYPE copy of @p val.\n\t */", push->doc_decl->doc);
	CTASSERT(test, ((const cdinstance *)vec_get(push->instances, 0))->decl->doc != NULL);
	CTASSERT_EQ_SIZE(test, 5, cdmacro_doc_line(tab, push->gen, push->doc_decl->doc));
	CTASSERT_EQ_SIZE(test, 4, cdmacro_doc_line(tab, push->gen, "/** other */"));
	CTASSERT(test, !push->hidden);

	const cdfamily *get = vec_get(fams, 1);
	CTASSERT_EQ_CSTR(test, "vec_get_TYPE", get->pattern->name);
	CTASSERT(test, get->doc_decl == NULL); // undocumented

	const cdfamily *one = vec_get(fams, 2);
	CTASSERT_EQ_CSTR(test, "one_TYPE", one->pattern->name);
	CTASSERT(test, one->doc_decl == NULL);
	const cdfamily *two = vec_get(fams, 3);
	CTASSERT_EQ_CSTR(test, "two_TYPE", two->pattern->name);
	CTASSERT(test, two->doc_decl == two->pattern);
	CTASSERT(test, two->hidden);

	const cdfamily *trait = vec_get(fams, 4);
	CTASSERT_EQ_CSTR(test, "TYPE_as_TRAIT", trait->pattern->name);
	CTASSERT_EQ_CSTR(test, "vec_iter_as_iter", cdfamily_name(trait)); // single instance
	CTASSERT_EQ_CSTR(test, "iter *vec_iter_as_iter(vec_iter *self)",
	                 ((const cdinstance *)vec_get(trait->instances, 0))->decl->sig);
	CTASSERT(test, trait->gen_file == lib);
	// a single instance has its own doc, with the parameters replaced
	const cddecl *tinst = ((const cdinstance *)vec_get(trait->instances, 0))->decl;
	CTASSERT(test, trait->doc_decl == tinst);
	CTASSERT_EQ_CSTR(test, "/** @brief The iter trait of a vec_iter. */", tinst->doc);
	CTASSERT_EQ_CSTR(test, "/** @brief The TRAIT trait of a TYPE. */", trait->pattern->doc);

	const cdfamily *res = vec_get(fams, 5);
	CTASSERT_EQ_CSTR(test, "semver_res", cdfamily_name(res));
	CTASSERT_EQ_INT(test, CDD_TYPEDEF, res->pattern->kind);
	CTASSERT_EQ_CSTR(test, "NAME_res", res->pattern->name);
	// trailing member docs in the macro body are kept
	const cddecl *inst = ((const cdinstance *)vec_get(res->instances, 0))->decl;
	CTASSERT_EQ_SIZE(test, 2, vec_len(inst->members));
	CTASSERT_EQ_CSTR(test, "/**< Success */", ((cddecl *)vec_get(inst->members, 0))->doc);
	CTASSERT_EQ_CSTR(test, "/**< The semver * value */", ((cddecl *)vec_get(inst->members, 1))->doc);
	CTASSERT_EQ_CSTR(test, "/**< The T value */", ((cddecl *)vec_get(res->pattern->members, 1))->doc);
	CTASSERT(test, res->direct);
	CTASSERT(test, !push->direct);

	// each direct invocation of a generator makes a family of its own
	const cdfamily *res2 = vec_get(fams, 6);
	CTASSERT(test, res2->gen == res->gen);
	CTASSERT(test, res2->direct);
	CTASSERT_EQ_SIZE(test, 1, vec_len(res->instances));
	CTASSERT_EQ_SIZE(test, 1, vec_len(res2->instances));
	CTASSERT_EQ_CSTR(test, "version_res", cdfamily_name(res2));
	CTASSERT_EQ_SIZE(test, 1, vec_len(res2->via));
	CTASSERT_EQ_CSTR(test, "DECL_RESULT_OK(version, int)", (char *)vec_get_rawptr(res2->via, 0));
	const cddecl *inst2 = ((const cdinstance *)vec_get(res2->instances, 0))->decl;
	CTASSERT(test, res2->doc_decl == NULL); // no doc in the body
	CTASSERT_EQ_CSTR(test, "/**< The int value */", ((cddecl *)vec_get(inst2->members, 1))->doc);

	// generators
	const vec *pats;
	CTASSERT_EQ_INT(test, CDG_COMPOSITE, cdmacro_generator(tab, vec_get(vf->decls, 2), &pats));
	CTASSERT(test, pats == NULL);
	CTASSERT_EQ_INT(test, CDG_LEAF, cdmacro_generator(tab, vec_get(vf->decls, 0), &pats));
	CTASSERT_EQ_SIZE(test, 1, vec_len(pats));
	// a type list declares nothing by itself
	CTASSERT_EQ_INT(test, CDG_NONE, cdmacro_generator(tab, vec_get(lib->decls, 0), NULL));

	// UNKNOWN_MACRO is reported; REC stops
	CTASSERT_EQ_SIZE(test, 1, vec_len(warns));
	CTASSERT_MSG(test, strstr(((cdmacrowarn *)vec_get(warns, 0))->msg, "UNKNOWN_MACRO") != NULL,
	             ((cdmacrowarn *)vec_get(warns, 0))->msg);

	cdfamily_vec_free(fams);
	cdmacrowarn_vec_free(warns);
	cdmacrotab_free(tab);
	DESTROY_FLAT(files, vec);
	cdfile_free(lib);
	cdfile_free(vf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


ctsuite *cdmacro_get_test_suite()
{
	ctsuite *suite = ctsuite_new("cdmacro");
	ctsuite_add_test_from_func(suite, test_cdmacro_families);
	return suite;
}
