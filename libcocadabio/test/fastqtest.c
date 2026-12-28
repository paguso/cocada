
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
#include "fastq.h"
#include "memdbg.h"

static char *filename = "test_fastq.fa";
static size_t nseq = 4;
static char *seq[4] = {
	"aaaaaaaaaa",
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc\n"
	"ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc",
	"ggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg",

	// "t\n"
	// "tt\n"
	// "tttt\n"
	// "tttttttt\n"
	// "tttttttttttttttt\n"
	// "tttttttttttttttttttttttttttttttt\n"
	// "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt\n"
	// "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt\n"
	"tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
};


static char *id[4] = {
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
static size_t qlty_offsets[4] = {-1, -1, -1, -1};

static void test_setup()
{
	FILE *file = fopen(filename, "w");
	size_t offset = 0;
	for (size_t i = 0; i < nseq; i++) {
		id_offsets[i] = offset;
		fputc('@', file);
		offset += 1;
		fputs(id[i], file);
		offset += strlen(id[i]);
		fputc(' ', file);
		offset += 1;
		fputs(desc[i], file);
		offset += strlen(desc[i]);
		fputc('\n', file);
		offset += 1;
		seq_offsets[i] = offset;
		fputs(seq[i], file);
		offset += strlen(seq[i]);
		fputc('\n', file);
		offset += 1;
		fputc('+', file);
		offset += 1;
		fputs(desc[i], file);
		offset += strlen(desc[i]);
		fputc('\n', file);
		offset += 1;
		qlty_offsets[i] = offset;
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

void test_fastq_next(ctest *test)
{
	memdbg_checkpoint_t cp = memdbg_checkpoint();
	test_setup();

	fastq_open_res r = fastq_open(filename);
	CTASSERT_MSG(test, r.ok, "Error opening fasta");
	fastq *f = r.val.ok;
	size_t i = 0;
	for (i = 0; fastq_has_next(f); i++) {
		fastq_next_res r = fastq_next(f);
		CTASSERT_MSG(test, r.ok, "fastq_next error");
		const fastq_rec *rr = r.val.ok;
		CTASSERT_EQ_SIZE(test, id_offsets[i], rr->hdr_off);
		CTASSERT_EQ_SIZE(test, seq_offsets[i], rr->seq_off);
		CTASSERT_EQ_SIZE(test, qlty_offsets[i], rr->qlty_off);
		CTASSERT_EQ_CSTR(test, id[i], rr->id);
		CTASSERT_EQ_CSTR(test, desc[i], rr->descr);
		size_t seq_i_len = strlen(seq[i]);
		size_t k = 0;
		for (size_t j = 0, rl = strlen(rr->seq); j < rl; j++) {
			while ( k < seq_i_len && seq[i][k] == '\n') k++;
			CTASSERT_MSG(test, k < seq_i_len, "fasta read error: read too many chars");
			CTASSERT_MSG(test, seq[i][k] == rr->seq[j], "fasta read error: char mismatch");
			k++;
		}
		CTASSERT_MSG(test, k == seq_i_len, "fastq read error: premature end of sequence");
	}
	CTASSERT_EQ_SIZE(test, nseq, i);
	fastq_close(f);

	test_teardown();
	if (!memdbg_is_empty_since(cp)) {
		memdbg_print_since(stderr, cp);
	}
	CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak!");
}


ctsuite *fastq_get_test_suite()
{
	ctsuite *suite = ctsuite_new("fastq");
	ctsuite_add_test_from_func(suite, test_fastq_next);
	return suite;
}
