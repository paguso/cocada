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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "ctest.h"
#include "fasta.h"
#include "memdbg.h"

static char *filename = "test_fasta.fa";
static size_t nseq = 4;
static char *seq[4] = {
	"aaaaaaaaaa",
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n\
cccccccccccccccccccccccccccccccccccccccc",
	"ggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg",
	"t\n\
tt\n\
tttt\n\
tttttttt\n\
tttttttttttttttt\n\
tttttttttttttttttttttttttttttttt\n\
tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt\n\
tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt\n\
tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
};
static char *ids[4] = {
	"seq0",
	"seq1",
	"seq2",
	"seq3"
};
static char *desc[4] = {
	"",
	"",
	"short description",
	"a very very very very a very very very very a very very very very a very very very very a very very very very a very very very very long sequence"
};
static size_t id_offsets[4] = {-1, -1, -1, -1};
static size_t seq_offsets[4] = {-1, -1, -1, -1};

static void test_setup()
{
	FILE *file = fopen(filename, "w");
	size_t offset = 0;
	for (size_t i = 0; i < nseq; i++) {
		id_offsets[i] = offset;
		fputc('>', file);
		offset += 1;
		fputs(ids[i], file);
		offset += strlen(ids[i]);
		if (strlen(desc[i])) {
			fputc(' ', file);
			offset += 1;
			fputs(desc[i], file);
			offset += strlen(desc[i]);
		}
		fputc('\n', file);
		offset += 1;
		seq_offsets[i] = offset;
		fputs(seq[i], file);
		offset += strlen(seq[i]);
		fputc('\n', file);
		offset += 1;
	}
	fclose(file);
}


static void test_teardown()
{
	remove(filename);
}

void test_fasta_goto(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	test_setup();

	fasta_open_res result = fasta_open(filename);
	CTASSERT_MSG(test, result.ok, "Error opening fasta");
	fasta *f = result.val.ok;
	for (size_t i = 0; i < nseq; i++) {
		CTASSERT(test, fasta_goto(f, id_offsets[i]));
		CTASSERT_EQ_CSTR(test, ids[i], fasta_next(f).val.ok->id);
	}

	CTASSERT_MSG(test, fasta_goto(f, id_offsets[nseq - 1] + 1) == false,
	             "should not have found a record\n");

	for (int i = nseq - 1; i >= 0; i--) {
		CTASSERT(test, fasta_goto(f, id_offsets[i]));
		CTASSERT_EQ_CSTR(test, ids[i], fasta_next(f).val.ok->id);
	}

	fasta_close(f);


	test_teardown();
	if (!memdbg_is_empty_since(cp)) {
		CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
	}
}


void test_fasta_next(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	test_setup();

	fasta_open_res result = fasta_open(filename);
	CTASSERT_MSG(test, result.ok, "Error opening fasta");
	fasta *f = result.val.ok;
	size_t i = 0;
	for (i = 0; fasta_has_next(f); i++) {
		fasta_next_res result = fasta_next(f);
		CTASSERT_MSG(test, result.ok, "fasta_next error");
		const fasta_rec *rr = result.val.ok;
		CTASSERT_EQ_SIZE(test, id_offsets[i], rr->hdr_off);
		CTASSERT_EQ_SIZE(test, seq_offsets[i], rr->seq_off);
		CTASSERT_EQ_CSTR(test, desc[i], rr->descr);
		size_t seq_i_len = strlen(seq[i]);
		size_t k = 0;
		for (size_t j = 0, rl = strlen(rr->seq); j < rl; j++) {
			while ( k < seq_i_len && seq[i][k] == '\n') k++;
			CTASSERT_MSG(test, k < seq_i_len, "fasta read error: read too many chars");
			CTASSERT_MSG(test, seq[i][k] == rr->seq[j], "fasta read error: char mismatch");
			k++;
		}
		CTASSERT_MSG(test, k == seq_i_len, "fasta read error: premature end of sequence");
	}
	CTASSERT_EQ_SIZE(test, nseq, i);
	fasta_close(f);

	test_teardown();
	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
}

/*
void test_fasta_next_read(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	test_setup();

	fasta_open_res result = fasta_open(filename);
	CTASSERT_MSG(test, result.ok, "Error opening fasta");
	fasta *f = result.val.ok;
	size_t i = 0;
	for (i = 0; fasta_has_next(f); i++) {
		const fasta_rec_rdr *rr = fasta_next_reader(f);
		CTASSERT_EQ_SIZE(test, desc_offsets[i], rr->descr_offset);
		CTASSERT_EQ_SIZE(test, seq_offsets[i], rr->seq_offset);
		CTASSERT_EQ_CSTR(test, desc[i], rr->descr);
		size_t k = 0;
		char c;
		size_t l = strlen(seq[i]);
		while ((c = strread_getc(rr->seqrdr)) != EOF) {
			while ( k < l && seq[i][k] == '\n') k++;
			CTASSERT_MSG(test, k < l, "fasta read error: read too many chars");
			CTASSERT_MSG(test, seq[i][k] == c, "fasta read error: char mismatch");
			k++;
		}
		CTASSERT_MSG(test, k == l, "fasta read error: premature end of sequence");
	}
	CTASSERT_EQ_SIZE(test, nseq, i);
	fasta_close(f);

	test_teardown();
	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
}
*/


ctsuite *fasta_get_test_suite()
{
	ctsuite *suite = ctsuite_new("fasta");
	ctsuite_add_test_from_func(suite, test_fasta_next);
//	ctsuite_add_test_from_func(suite, test_fasta_next_read);
	ctsuite_add_test_from_func(suite, test_fasta_goto);
	return suite;
}
