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
#include <stdlib.h>
#include <string.h>

#include "ctest.h"

#include "errlog.h"
#include "memdbg.h"
#include "strbuf.h"



void strbuf_test_setup(ctest *test)
{
}


void test_strbuf_new_from_str(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *str = (char *)malloc(11 * sizeof(char));
	strcpy(str, "0123456789");
	str[10] = '\0';
	strbuf *dstr;
	dstr = strbuf_new_from_str(str, strlen(str));
	CTASSERT_EQ_SIZE(test, 10, strbuf_len(dstr));
	CTASSERT_EQ_CSTR(test, str, strbuf_as_str(dstr));
	free(str);
	DESTROY_FLAT(dstr, strbuf);
	if (!memdbg_is_empty_since(cp)) DEBUG_EXEC(memdbg_print_since(stdout, cp));
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_get(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *str = (char *)malloc(11 * sizeof(char));
	strcpy(str, "0123456789");
	str[10] = '\0';
	strbuf *dstr;
	dstr = strbuf_new_from_str(str, strlen(str));
	for (size_t i = 0; i < strbuf_len(dstr); i++) {
		CTASSERT_EQ_INT(test, strbuf_get(dstr, i), '0' + (i % 10));
	}
	free(str);
	strbuf_free(dstr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_append_char(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *str = (char *)malloc(11 * sizeof(char));
	strcpy(str, "0123456789");
	str[10] = '\0';
	strbuf *dstr;
	dstr = strbuf_new_from_str(str, strlen(str));
	for (size_t i = 0; i < 1000; i++) {
		strbuf_append_char(dstr, '0' + (i % 10));
	}
	for (size_t i = 0; i < strbuf_len(dstr); i++) {
		CTASSERT_EQ_INT(test, strbuf_get(dstr, i), '0' + (i % 10));
	}
	//printf("final strbuf = %s\ncapacity=%zu\n", strbuf_as_str(dstr), strbuf_capacity(dstr));
	free(str);
	strbuf_free(dstr);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_append(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_with_capacity(0);
	strbuf_nappend(sb, "", 0);
	CTASSERT_EQ_SIZE(test, strbuf_len(sb), 0);
	strbuf_nappend(sb, "The", 3);
	CTASSERT_EQ_SIZE(test, strbuf_len(sb), 3);
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), "The");
	strbuf_nappend(sb, " quick brown fox", 16);
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), "The quick brown fox");
	strbuf_nappend(sb, " jumps over the lazy dog.", 25);
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), "The quick brown fox jumps over the lazy dog.");
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_insert(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_with_capacity(0);
	strbuf_append_char(sb, '.');
	strbuf_ins(sb, 0, "The", 3);
	strbuf_ins(sb, 3, " the lazy dog", 13);
	strbuf_ins(sb, 3, " quick brown fox", 16);
	strbuf_ins(sb, 19, " jumps over", 11);
	strbuf_ins(sb, 19, " jumps over", 0); // do nothing
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), "The quick brown fox jumps over the lazy dog.");
	CTASSERT_EQ_SIZE(test, 44, strbuf_len(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_cut(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_from_str("The quick brown fox jumps over the lazy dog.",
	                                 44);
	char dest[40];
	// "The quick brown fox jumps over the lazy dog."
	strbuf_cut(sb, 0, 4, dest);
	CTASSERT_EQ_SIZE(test, 40, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "The ", dest);
	// "quick brown fox jumps over the lazy dog."
	strbuf_cut(sb, 5, 25, dest);
	CTASSERT_EQ_SIZE(test, 15, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, " brown fox jumps over the", dest);
	// "quick lazy dog."
	strbuf_cut(sb, 10, 5, dest);
	CTASSERT_EQ_SIZE(test, 10, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, " dog.", dest);
	// "quick lazy"
	strbuf_cut(sb, 0, 10, dest);
	CTASSERT_EQ_SIZE(test, 0, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "quick lazy", dest);
	// ""
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), "");
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_paste(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_with_capacity(0);
	strbuf_paste(sb, 0, "The quick green", 15);
	CTASSERT_EQ_SIZE(test, 15, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "The quick green", strbuf_as_str(sb));
	strbuf_paste(sb, 10, "brown", 5);
	CTASSERT_EQ_SIZE(test, 15, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "The quick brown", strbuf_as_str(sb));
	strbuf_paste(sb, 10, "brown fox jumps over the lazy dog.", 34);
	CTASSERT_EQ_SIZE(test, 44, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "The quick brown fox jumps over the lazy dog.", strbuf_as_str(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_clip(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *str = "The quick brown fox jumps over the lazy dog.";
	strbuf *sb = strbuf_new_from_str(str, 44);
	strbuf_clip(sb, 0, strbuf_len(sb));
	CTASSERT_EQ_SIZE(test, 44, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), str);
	strbuf_clip(sb, 4, strbuf_len(sb));
	CTASSERT_EQ_SIZE(test, 40, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, strbuf_as_str(sb), str + 4);
	strbuf_clip(sb, 6, 15);
	CTASSERT_EQ_SIZE(test, 9, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "brown fox", strbuf_as_str(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_fit(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char *str = "The quick brown fox jumps over the lazy dog.";
	strbuf *sb = strbuf_new_from_str(str, 44);

	strbuf_fit(sb);
	CTASSERT_EQ_SIZE(test, strbuf_len(sb), 44);

	strbuf_append(sb, str);

	strbuf_clip(sb, 0, 9);
	CTASSERT_EQ_SIZE(test, 9, strbuf_len(sb));
	CTASSERT_EQ_CSTR(test, "The quick", strbuf_as_str(sb));

	strbuf_fit(sb);
	CTASSERT_EQ_SIZE(test, strbuf_len(sb), 9);

	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}



void test_strbuf_replace_n(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_from_str("macaca", 6);
	strbuf_replace_n(sb, "ca", "na", 2, 0);
	CTASSERT_EQ_CSTR(test, "manana", strbuf_as_str(sb));
	strbuf_replace_n(sb, "ma", "ba", 2, 0);
	CTASSERT_EQ_CSTR(test, "banana", strbuf_as_str(sb));
	strbuf_replace_n(sb, "ana", "aca", 2, 0);
	CTASSERT_EQ_CSTR(test, "bacana", strbuf_as_str(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_replace(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb = strbuf_new_from_str("The quick brown fox jumps over the lazy dog.",
	                                 44);
	strbuf_replace(sb, "black fox", "yellow arara", 0); // do nothing
	CTASSERT_EQ_CSTR(test, "The quick brown fox jumps over the lazy dog.", strbuf_as_str(sb));
	strbuf_replace(sb, "brown fox", "yellow arara", 0);
	CTASSERT_EQ_CSTR(test, "The quick yellow arara jumps over the lazy dog.", strbuf_as_str(sb));
	strbuf_replace(sb, "The quick", "My", 0);
	CTASSERT_EQ_CSTR(test, "My yellow arara jumps over the lazy dog.", strbuf_as_str(sb));
	strbuf_replace(sb, "ara", "cob", 0);
	CTASSERT_EQ_CSTR(test, "My yellow cobra jumps over the lazy dog.", strbuf_as_str(sb));
	strbuf_replace(sb, "yellow cobra jumps over the lazy ", "", 0);
	CTASSERT_EQ_CSTR(test, "My dog.", strbuf_as_str(sb));
	strbuf_replace(sb, "", "-", 0);
	CTASSERT_EQ_CSTR(test, "-My dog.", strbuf_as_str(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_replace_all(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	strbuf *sb =
	    strbuf_new_from_str("The__quick__brown__arara__jumps__over__the__lazy__arara.",
	                        56);
	strbuf_replace_all(sb, "__", " ", 0);
	CTASSERT_EQ_CSTR(test, "The quick brown arara jumps over the lazy arara.", strbuf_as_str(sb));
	strbuf_replace_all(sb, "ara", "ara", 0);
	CTASSERT_EQ_CSTR(test, "The quick brown arara jumps over the lazy arara.", strbuf_as_str(sb));
	strbuf_replace_all(sb, "ara", "cob", 0);
	CTASSERT_EQ_CSTR(test, "The quick brown cobra jumps over the lazy cobra.", strbuf_as_str(sb));
	strbuf_replace_all(sb, "quick brown cobra jumps over the lazy ", "", 0);
	CTASSERT_EQ_CSTR(test, "The cobra.", strbuf_as_str(sb));
	strbuf_replace_all(sb, "", "-", 0);
	CTASSERT_EQ_CSTR(test, "-T-h-e- -c-o-b-r-a-.-", strbuf_as_str(sb));
	DESTROY_FLAT(sb, strbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void test_strbuf_printf(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	char buf[1 << 12];
	char *s = buf;
	buf[0] = '\0';
	strbuf *sbuf = strbuf_new();
	int ws, wsbuf;

	ws = sprintf(s, "");
	s += ws;
	wsbuf = sbprintf(sbuf, "");
	CTASSERT_EQ_INT(test, ws, wsbuf);
	CTASSERT_EQ_CSTR(test, buf, strbuf_as_str(sbuf));

	ws = sprintf(s, "The");
	s += ws;
	wsbuf = sbprintf(sbuf, "The");
	CTASSERT_EQ_INT(test, ws, wsbuf);
	CTASSERT_EQ_CSTR(test, buf, strbuf_as_str(sbuf));


	ws = sprintf(s, " quick brown fox jumped over the lazy dog.");
	s += ws;
	wsbuf = sbprintf(sbuf, " quick brown fox jumped over the lazy dog.");
	CTASSERT_EQ_INT(test, ws, wsbuf);
	CTASSERT_EQ_CSTR(test, buf, strbuf_as_str(sbuf));

	//memdbg_print_stats(stdout, true);

	int i = (1 << 30) + 1;
	double d = 0.2 / 0.7;
	char *string = "The quick brown fox jumped over the lazy dog. "
	               "The quick brown fox jumped over the lazy dog."
	               "The quick brown fox jumped over the lazy dog."
	               "The quick brown fox jumped over the lazy dog.";

	ws = sprintf(s, " int=%d double=%lf string=%s", i, d, string);
	s += ws;
	wsbuf = sbprintf(sbuf, " int=%d double=%lf string=%s", i, d, string);
	CTASSERT_EQ_INT(test, ws, wsbuf);
	CTASSERT_EQ_CSTR(test, buf, strbuf_as_str(sbuf));

	ws = sprintf(s, "%*s", 10, string);
	s += ws;
	wsbuf = sbprintf(sbuf, "%*s", 10, string);
	CTASSERT_EQ_INT(test, ws, wsbuf);
	CTASSERT_EQ_CSTR(test, buf, strbuf_as_str(sbuf));

	strbuf_free(sbuf);
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak");
}


void strbuf_test_teardown(ctest *test)
{
}


ctsuite *strbuf_get_test_suite()
{
	ctsuite *suite = ctsuite_new("strbuf");
	ctsuite_add_test_from_func(suite, strbuf_test_setup);
	ctsuite_add_test_from_func(suite, test_strbuf_new_from_str);
	ctsuite_add_test_from_func(suite, test_strbuf_get);
	ctsuite_add_test_from_func(suite, test_strbuf_append_char);
	ctsuite_add_test_from_func(suite, test_strbuf_append);
	ctsuite_add_test_from_func(suite, test_strbuf_insert);
	ctsuite_add_test_from_func(suite, test_strbuf_cut);
	ctsuite_add_test_from_func(suite, test_strbuf_paste);
	ctsuite_add_test_from_func(suite, test_strbuf_clip);
	ctsuite_add_test_from_func(suite, test_strbuf_fit);
	ctsuite_add_test_from_func(suite, test_strbuf_replace_n);
	ctsuite_add_test_from_func(suite, test_strbuf_replace);
	ctsuite_add_test_from_func(suite, test_strbuf_replace_all);
	ctsuite_add_test_from_func(suite, test_strbuf_printf);
	ctsuite_add_test_from_func(suite, strbuf_test_teardown);
	return suite;
}
