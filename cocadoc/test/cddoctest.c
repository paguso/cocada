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
 * @file cddoctest.c
 * @author Paulo Fonseca
 * @ai ai-generated, Claude (Anthropic)
 */

#include <string.h>

#include "ctest.h"
#include "cddoc.h"
#include "memdbg.h"
#include "new.h"


static cddoc *parse(const char *s)
{
	return cddoc_parse(s, strlen(s));
}


static const char *str_at(const vec *v, size_t i)
{
	return (const char *)vec_get_rawptr(v, i);
}


// Number of diagnostics of a rule whose message contains substr
static size_t count_diag(const cddoc *doc, const char *rule, const char *substr)
{
	size_t n = 0;
	for (size_t i = 0; i < vec_len(doc->diags); i++) {
		const cddiag *d = vec_get(doc->diags, i);
		n += strcmp(d->rule, rule) == 0 && strstr(d->msg, substr) != NULL;
	}
	return n;
}


#define ASSERT_DIAG(DOC, RULE, SUBSTR) \
	CTASSERT_MSG(test, count_diag(DOC, RULE, SUBSTR) == 1, "missing " RULE " diagnostic: " SUBSTR)


void test_cddoc_strip(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	const char *src =
	    "/**\n"
	    " * First line.\n"
	    " *\n"
	    " *  - item\n"
	    " *     indented\n"
	    " */";
	vec *lines = cddoc_strip(src, strlen(src));
	CTASSERT_EQ_SIZE(test, 4, vec_len(lines));
	CTASSERT_EQ_CSTR(test, "First line.", str_at(lines, 0));
	CTASSERT_EQ_CSTR(test, "", str_at(lines, 1));
	CTASSERT_EQ_CSTR(test, " - item", str_at(lines, 2));
	CTASSERT_EQ_CSTR(test, "    indented", str_at(lines, 3));
	DESTROY(lines, finaliser_cons(FNR(vec), finaliser_new_ptr()));

	// no star column: a leading "**" is bold, not decoration
	const char *src2 = "/**< Option\n     **may** be used */";
	lines = cddoc_strip(src2, strlen(src2));
	CTASSERT_EQ_SIZE(test, 2, vec_len(lines));
	CTASSERT_EQ_CSTR(test, "Option", str_at(lines, 0));
	CTASSERT_EQ_CSTR(test, "**may** be used", str_at(lines, 1));
	DESTROY(lines, finaliser_cons(FNR(vec), finaliser_new_ptr()));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_brief(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse("/**\n * @brief Pushes a value\n *        to the end.\n *\n * More text.\n */");
	CTASSERT_EQ_CSTR(test, "Pushes a value to the end.", doc->brief);
	CTASSERT_EQ_CSTR(test, "More text.", doc->details);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);

	// member docs: the first sentence is the brief
	doc = parse("/**< Option MUST be used on every call */");
	CTASSERT_EQ_CSTR(test, "Option MUST be used on every call", doc->brief);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);

	// no @brief: the first sentence is used, with a warning
	doc = parse("/**\n * A vector, e.g. a dynamic array. It grows.\n */");
	CTASSERT_EQ_CSTR(test, "A vector, e.g. a dynamic array.", doc->brief);
	CTASSERT_EQ_CSTR(test, "It grows.", doc->details);
	ASSERT_DIAG(doc, "DC5", "no @brief");
	cddoc_free(doc);

	doc = parse("/**\n * @brief One. Two.\n */");
	ASSERT_DIAG(doc, "DC5", "more than one sentence");
	cddoc_free(doc);

	doc = parse("/**\n * - a\n * - b\n */");
	CTASSERT_EQ_CSTR(test, "", doc->brief);
	ASSERT_DIAG(doc, "DC5", "no brief description");
	cddoc_free(doc);

	doc = parse("/**\n * @brief\n */");
	ASSERT_DIAG(doc, "DC5", "empty @brief");
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_params(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse(
	                 "/**\n"
	                 " * @brief Moves.\n"
	                 " * @param @move buf The buffer\n"
	                 " *            continued.\n"
	                 " * @param name The name.\n"
	                 " * @return @move The vector\n"
	                 " */");
	CTASSERT_EQ_SIZE(test, 2, vec_len(doc->params));
	const cdparam *p = vec_get(doc->params, 0);
	CTASSERT_EQ_CSTR(test, "buf", p->name);
	CTASSERT(test, p->move);
	CTASSERT_EQ_CSTR(test, "The buffer\ncontinued.", p->desc);
	CTASSERT_EQ_SIZE(test, 2, p->line);
	p = vec_get(doc->params, 1);
	CTASSERT_EQ_CSTR(test, "name", p->name);
	CTASSERT(test, !p->move);
	CTASSERT_EQ_CSTR(test, "The vector", doc->ret);
	CTASSERT(test, doc->ret_move);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);

	// deprecated forms: accepted, with warnings
	doc = parse(
	          "/**\n"
	          " * @brief Moves.\n"
	          " * @param ab (move) alphabet\n"
	          " * @param name (**no transfer**) The name.\n"
	          " * @param (no transfer) src Source.\n"
	          " * @param x, The x.\n"
	          " * @param y @move The y.\n"
	          " * @param [in] z The z.\n"
	          " * @return (**transfer**) The result\n"
	          " */");
	CTASSERT_EQ_SIZE(test, 6, vec_len(doc->params));
	p = vec_get(doc->params, 0);
	CTASSERT(test, p->move);
	CTASSERT_EQ_CSTR(test, "alphabet", p->desc);
	ASSERT_DIAG(doc, "DC9", "write @param @move ab instead of (move)");
	p = vec_get(doc->params, 1);
	CTASSERT(test, !p->move);
	CTASSERT_EQ_CSTR(test, "The name.", p->desc);
	CTASSERT_EQ_SIZE(test, 2, count_diag(doc, "DC9", "not moving is the default"));
	p = vec_get(doc->params, 2);
	CTASSERT_EQ_CSTR(test, "src", p->name);
	CTASSERT_EQ_CSTR(test, "Source.", p->desc);
	p = vec_get(doc->params, 3);
	CTASSERT_EQ_CSTR(test, "x", p->name);
	ASSERT_DIAG(doc, "DC8", "punctuation after the parameter name");
	p = vec_get(doc->params, 4);
	CTASSERT(test, p->move);
	CTASSERT_EQ_CSTR(test, "The y.", p->desc);
	ASSERT_DIAG(doc, "DC9", "@move goes before the parameter name");
	p = vec_get(doc->params, 5);
	CTASSERT_EQ_CSTR(test, "z", p->name);
	ASSERT_DIAG(doc, "DC8", "direction annotations");
	CTASSERT(test, doc->ret_move);
	CTASSERT_EQ_CSTR(test, "The result", doc->ret);
	ASSERT_DIAG(doc, "DC9", "write @return @move instead of (**transfer**)");
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_sections(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse(
	                 "/**\n"
	                 " * @brief B.\n"
	                 " * @param x The x.\n"
	                 " * @warning\n"
	                 " * - one\n"
	                 " * - two\n"
	                 " *\n"
	                 " * Back in details, with @p x.\n"
	                 " * @warn Second.\n"
	                 " * @note A note.\n"
	                 " * @deprecated\n"
	                 " * @see a_sym, file.h\n"
	                 " */");
	CTASSERT_EQ_SIZE(test, 2, vec_len(doc->warnings));
	CTASSERT_EQ_CSTR(test, "- one\n- two", str_at(doc->warnings, 0));
	CTASSERT_EQ_CSTR(test, "Second.", str_at(doc->warnings, 1));
	CTASSERT_EQ_CSTR(test, "Back in details, with @p x.", doc->details);
	CTASSERT_EQ_CSTR(test, "A note.", str_at(doc->notes, 0));
	CTASSERT_EQ_CSTR(test, "", doc->deprecated);
	CTASSERT_EQ_CSTR(test, "a_sym, file.h", str_at(doc->see, 0));
	CTASSERT(test, doc->ret == NULL);
	ASSERT_DIAG(doc, "DC7", "details after @warning");
	ASSERT_DIAG(doc, "DC6", "@warn is not allowed; use @warning");
	CTASSERT_EQ_SIZE(test, 2, vec_len(doc->diags));
	cddoc_free(doc);

	// block commands in mid line
	doc = parse("/**\n * @brief Creates a TYPE vector @see coretype.h\n */");
	CTASSERT_EQ_CSTR(test, "Creates a TYPE vector", doc->brief);
	CTASSERT_EQ_CSTR(test, "coretype.h", str_at(doc->see, 0));
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_code(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse(
	                 "/**\n"
	                 " * @brief B.\n"
	                 " *\n"
	                 " * Example:\n"
	                 " * @code\n"
	                 " * x = f(); // @param here is code\n"
	                 " *\n"
	                 " *     indented\n"
	                 " * @endcode\n"
	                 " * ```\n"
	                 " * @see not a command, <tt>not html</tt>\n"
	                 " * ```\n"
	                 " * Use `@return` and `f()` literally.\n"
	                 " */");
	CTASSERT_EQ_CSTR(test,
	                 "Example:\n"
	                 "```c\n"
	                 "x = f(); // @param here is code\n"
	                 "\n"
	                 "    indented\n"
	                 "```\n"
	                 "```\n"
	                 "@see not a command, <tt>not html</tt>\n"
	                 "```\n"
	                 "Use `@return` and `f()` literally.", doc->details);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->params));
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->see));
	ASSERT_DIAG(doc, "DC12", "@code is not allowed");
	CTASSERT_EQ_SIZE(test, 1, vec_len(doc->diags));
	cddoc_free(doc);

	doc = parse("/**\n * @brief B.\n * ```\n * never closed\n */");
	ASSERT_DIAG(doc, "DC12", "unterminated");
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_text_rules(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse(
	                 "/**\n"
	                 " * @brief From a source string @src.\n"
	                 " *\n"
	                 " * See ::other and other_func() and <tt>x</tt> and cddoc::brief.\n"
	                 " * ## Heading\n"
	                 " * Ownership @move here is misplaced.\n"
	                 " * Mail paguso@cin.ufpe.br is fine.\n"
	                 " * @par par The parent SOM\n"
	                 " * @returns R\n"
	                 " * \\note Backslash form.\n"
	                 " * @see foo for details\n"
	                 " */");
	ASSERT_DIAG(doc, "DC6", "unknown command @src (did you mean @p src?)");
	ASSERT_DIAG(doc, "DC11", "::other: write #other");
	ASSERT_DIAG(doc, "DC11", "other_func(): write #other_func");
	ASSERT_DIAG(doc, "DC11", "cddoc::brief: write #cddoc.brief");
	ASSERT_DIAG(doc, "DC12", "HTML tag <tt>");
	ASSERT_DIAG(doc, "DC12", "heading outside a file comment");
	ASSERT_DIAG(doc, "DC9", "@move must come right after");
	ASSERT_DIAG(doc, "DC6", "did you mean @param or @p?");
	ASSERT_DIAG(doc, "DC6", "@returns is not allowed; use @return");
	ASSERT_DIAG(doc, "DC6", "\\note: write @note");
	ASSERT_DIAG(doc, "DC10", "found \"foo for details\"");
	// line numbers are relative to the opening /**
	for (size_t i = 0; i < vec_len(doc->diags); i++) {
		const cddiag *d = vec_get(doc->diags, i);
		if (strstr(d->msg, "@returns")) {
			CTASSERT_EQ_SIZE(test, 8, d->line);
		}
	}
	cddoc_free(doc);

	// headings are fine in file comments
	doc = parse("/**\n * @file x.h\n * @author A\n * @brief X.\n *\n * # Usage\n */");
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_form(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse("/** @brief One line. */");
	ASSERT_DIAG(doc, "DC1", "one-line doc comment");
	cddoc_free(doc);

	doc = parse("/** @brief Opening.\n * More.\n **/");
	ASSERT_DIAG(doc, "DC1", "text on the opening");
	ASSERT_DIAG(doc, "DC1", "close with */, not **/");
	cddoc_free(doc);

	doc = parse("/**\n * @brief Closing.\n * text */");
	ASSERT_DIAG(doc, "DC1", "text on the closing");
	cddoc_free(doc);

	doc = parse("/**< A member\n     on two lines */");
	ASSERT_DIAG(doc, "DC2", "single line");
	cddoc_free(doc);

	doc = parse("/**< A member **/");
	ASSERT_DIAG(doc, "DC1", "close with */, not **/");
	cddoc_free(doc);

	doc = parse("/**< A member @see x */");
	ASSERT_DIAG(doc, "DC2", "no block commands");
	cddoc_free(doc);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


void test_cddoc_ai(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	cddoc *doc = parse(
	                 "/**\n"
	                 " * @file x.h\n"
	                 " * @author A\n"
	                 " * @ai ai-generated, Claude (Anthropic)\n"
	                 " * @ai ai-assisted,Other AI\n"
	                 " * @brief X.\n"
	                 " */");
	CTASSERT_EQ_SIZE(test, 2, vec_len(doc->ai));
	const cdai *ai = vec_get(doc->ai, 0);
	CTASSERT_EQ_CSTR(test, "ai-generated", ai->level);
	CTASSERT_EQ_CSTR(test, "Claude (Anthropic)", ai->agent);
	ai = vec_get(doc->ai, 1);
	CTASSERT_EQ_CSTR(test, "ai-assisted", ai->level);
	CTASSERT_EQ_CSTR(test, "Other AI", ai->agent);
	CTASSERT_EQ_CSTR(test, "X.", doc->brief);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);

	doc = parse("/**\n * @file x.h\n * @author A\n * @ai human\n * @brief X.\n */");
	CTASSERT_EQ_CSTR(test, "", ((cdai *)vec_get(doc->ai, 0))->agent);
	CTASSERT_EQ_SIZE(test, 0, vec_len(doc->diags));
	cddoc_free(doc);

	doc = parse("/**\n * @file x.h\n * @author A\n * @ai ai-written, Claude\n"
	            " * @ai ai-assisted\n * @brief X.\n */");
	ASSERT_DIAG(doc, "DC15", "unknown AI level \"ai-written\"");
	ASSERT_DIAG(doc, "DC15", "@ai ai-assisted without the AI used");
	cddoc_free(doc);

	doc = parse("/**\n * @brief F.\n * @ai ai-generated, Claude (Anthropic)\n */");
	ASSERT_DIAG(doc, "DC15", "only used in file comments");
	cddoc_free(doc);

	CTASSERT_EQ_CSTR(test, "AI-generated, human-directed", cdai_level_title("ai-generated"));
	CTASSERT(test, cdai_level_title("nonsense") == NULL);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
}


ctsuite *cddoc_get_test_suite()
{
	ctsuite *suite = ctsuite_new("cddoc");
	ctsuite_add_test_from_func(suite, test_cddoc_strip);
	ctsuite_add_test_from_func(suite, test_cddoc_brief);
	ctsuite_add_test_from_func(suite, test_cddoc_params);
	ctsuite_add_test_from_func(suite, test_cddoc_sections);
	ctsuite_add_test_from_func(suite, test_cddoc_code);
	ctsuite_add_test_from_func(suite, test_cddoc_text_rules);
	ctsuite_add_test_from_func(suite, test_cddoc_form);
	ctsuite_add_test_from_func(suite, test_cddoc_ai);
	return suite;
}
