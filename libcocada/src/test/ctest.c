#include <assert.h>
#include <setjmp.h>

#include "ctest.h"
#include "cstrutil.h"
#include "new.h"
#include "strbuf.h"
#include "vec.h"

ctest *ctest_new(const char *name, ctest_fn func)
{
	ctest *ret = NEW(ctest);
	ret->name = cstr_clone(name);
	ret->fn = func;
	ret->status = UNTESTED;
	ret->res.val_err.msg = NULL;
	ret->env = NULL;
	return ret;
}


void ctest_finalise(void *ptr, const finaliser *fnr)
{
	ctest *self = (ctest *)ptr;
	if (self->status == FAIL && self->res.ok == false && self->res.val_err.msg != NULL) {
		FREE(self->res.val_err.msg);
	}
	FREE(self->name);
}


int ctest_run(ctest *self, bool quiet)
{
	assert(self);
	self->status = UNTESTED;
	printf("Running test %s...", self->name);
	jmp_buf buf;
	self->env = &buf;

	FILE *oldstdout = NULL, *newstdout = NULL, *oldstderr = NULL, *newstderr = NULL;
	if (quiet) {
		oldstdout = stdout;
		newstdout = fopen("/dev/null", "w");
		if (newstdout == NULL)
			newstdout = fopen("NUL", "w");
		if (newstdout != NULL)
			stdout = newstdout;
		oldstderr = stderr;
		newstderr = fopen("/dev/null", "w");
		if (newstderr == NULL)
			newstderr = fopen("NUL", "w");
		if (newstderr != NULL)
			stderr = newstderr;
	}

	if (setjmp(buf) == 0) {
		self->fn(self);
		self->status = PASS;
	}

	if (quiet) {
		stdout = oldstdout;
		stderr = oldstderr;
	}

	self->env = NULL;
	if (self->status == FAIL) {
		if (self->res.val_err.msg != NULL) {
			printf(" \x1b[1;31mFAIL\x1b[0m (%s:%d %s)\n", self->res.val_err.file, self->res.val_err.line, self->res.val_err.msg);
		} else {
			printf(" \x1b[1;31mFAIL\x1b[0m (%s:%d)\n", self->res.val_err.file, self->res.val_err.line);
		}
		return FAIL;
	} else if (self->status == PASS) {
		printf(" \x1b[1;32mPASS\x1b[0m\n");
		return PASS;
	} else {
		assert(false);
	}
}


struct _ctsuite {
	char *name; //owned
	vec *chd_suites;
	vec *tests;
};


ctsuite *ctsuite_new(const char *name)
{
	ctsuite *ret = NEW(ctsuite);
	ret->name = cstr_clone(name);
	ret->chd_suites = vec_new(sizeof(ctsuite*));
	ret->tests = vec_new(sizeof(ctest*));
	return ret;
}

void ctsuite_finalise(void *ptr, const finaliser *fnr)
{
	ctsuite *self = (ctsuite *)ptr;
	FREE(self->name);
	DESTROY(self->chd_suites, finaliser_cons(FNR(vec), FNR_PTR_TO_OBJ(ctsuite)));
	DESTROY(self->tests, finaliser_cons(FNR(vec), FNR_PTR_TO_OBJ(ctest)));
}


const char* ctsuite_name(const ctsuite *self)
{
	return self->name;
}


static bool _is_sub_suite(const ctsuite *self, const ctsuite *inner)
{
	for (int i = 0; i < vec_len(self->chd_suites); i++) {
		const ctsuite *s = vec_get_rawptr(self->chd_suites, i);
		if (inner == s || _is_sub_suite(s, inner)) {
			return true;
		}
	}
	return false;
}


int ctsuite_add_child_suite(ctsuite *self, const ctsuite *child)
{
	assert(child && child->name);
	if (_is_sub_suite(self, child)) {
		return 0;
	}
	vec_push_rawptr(self->chd_suites, (rawptr)child);
	return 1;
}


bool ctstuite_has_child_suite(const ctsuite *self, const char *name)
{
	for (size_t i = 0; i < vec_len(self->chd_suites); i++) {
		ctsuite *s = (ctsuite*)vec_get_rawptr(self->chd_suites, i);
		if (cstr_equals(name, s->name)) {
			return true;
		}
	}
	return false;
}


ctsuite *ctsuite_get_child_suite(const ctsuite *self, const char* child_name)
{
	for (size_t i = 0; i < vec_len(self->chd_suites); i++) {
		ctsuite *s = (ctsuite*)vec_get_rawptr(self->chd_suites, i);
		if (cstr_equals(child_name, s->name)) {
			return s;
		}
	}
	return NULL;
}


static bool _is_contained_test(const ctsuite *self, const ctest *test)
{
	if (vec_find(self->tests, test, eq_rawptr) < vec_len(self->tests)) {
		return true;
	}
	for (int i = 0; i < vec_len(self->chd_suites); i++) {
		const ctsuite *s = vec_get_rawptr(self->chd_suites, i);
		if (_is_contained_test(s, test)) {
			return true;
		}
	}
	return false;
}


int ctsuite_add_test(ctsuite *self, ctest *test)
{
	if (_is_contained_test(self, test)) return 0;
	vec_push_rawptr(self->tests, (rawptr)test);
	return 1;
}


bool _cstr_ptr_eq(const void *left, const void *right)
{
	return cstr_equals(*((char**)left),  *((char**)right));
}


static const char *SUMM_SYMB = "VF.";

int _ctsuite_run(ctsuite *self, int level, bool all, vec* names, int *npassed, int *nfailed, int *nskipped, strbuf *summ, bool quiet)
{
	printf("%*.sRunning suite %s\n", 2*level, "", self->name);

	int ret = 0;

	for (size_t i = 0; i < vec_len(self->tests); i++) {
		ctest *t = vec_get_rawptr(self->tests, i);
		if (all || vec_find(names, &(t->name), _cstr_ptr_eq) < vec_len(names)) {
			printf("%*.s", 2*(level+1), "");
			ret += ctest_run(t, quiet);
			if (t->status == PASS) *npassed += 1;
			else if (t->status == FAIL) *nfailed += 1;
		} else {
			*nskipped += 1;
		}
		strbuf_append_char(summ, SUMM_SYMB[t->status]);
	}

	for (size_t i = 0; i < vec_len(self->chd_suites); i++) {
		ctsuite *chd = (ctsuite*)vec_get_rawptr(self->chd_suites, i);
		if (all || vec_find(names, &(chd->name), _cstr_ptr_eq) < vec_len(names)) {
			ret += _ctsuite_run(chd, level+1, true, names, npassed, nfailed, nskipped, summ, quiet);
		} else {
			ret += _ctsuite_run(chd, level+1, false, names, npassed, nfailed, nskipped, summ, quiet);
		}
	}

	return ret;
}

static void _print_summary(char* suite_name, int npassed, int nfailed, int nskipped, strbuf *summ)
{
	printf("\nTest summary for %s:\n", suite_name);
	for (size_t i = 0; i < strbuf_len(summ); i++) {
		if (i > 0 && i % 80 == 0) printf("\n");
		char c = strbuf_get(summ, i);
		switch (c) {
		case 'V':
			printf("\x1b[1;32mV\x1b[0m");
			break;
		case 'F':
			printf("\x1b[1;31mF\x1b[0m");
			break;
		default:
			printf("%c", c);
			break;
		}
	}
	if (npassed > 0)
		printf("\n\x1b[1;32mPassed: %d\x1b[0m", npassed);
	else
		printf("\n\x1b[38;5;245mPassed: %d\x1b[0m", npassed);
	if (nfailed > 0)
		printf("  \x1b[1;31mFailed: %d\x1b[0m", nfailed);
	else
		printf("  \x1b[38;5;245mFailed: %d\x1b[0m", nfailed);
	if (nskipped > 0)
		printf("  \x1b[0mSkipped: %d\x1b[0m\n", nskipped);
	else
		printf("  \x1b[38;5;245mSkipped: %d\x1b[0m\n", nskipped);
}


ctsuite_run_res ctsuite_run(ctsuite *self, vec *names, bool quiet)
{
	int npassed=0, nfailed=0, nskipped=0;
	strbuf *summ = strbuf_new();
	int ret =  _ctsuite_run(self, 0, false, names, &npassed, &nfailed, &nskipped, summ, quiet);
	_print_summary(self->name, npassed, nfailed, nskipped, summ);
	strbuf_free(summ);
	return (ctsuite_run_res) {
		.nfailed = nfailed, .npassed = npassed, .nskipped = nskipped
	};
}


ctsuite_run_res ctsuite_run_all(ctsuite *self, bool quiet)
{
	int npassed=0, nfailed=0, nskipped=0;
	strbuf *summ = strbuf_new();
	int ret =  _ctsuite_run(self, 0, true, NULL, &npassed, &nfailed, &nskipped, summ, quiet);
	_print_summary(self->name, npassed, nfailed, nskipped, summ);
	strbuf_free(summ);
	return (ctsuite_run_res) {
		.nfailed = nfailed, .npassed = npassed, .nskipped = nskipped
	};
}


void _ctsuite_fprint(const ctsuite *self, FILE *stream, int level)
{
	for (int i = 0; i < level; i++)
		fprintf(stream, "| ");
	fprintf(stream, "+ Suite %s (%zu test%s)\n", self->name, vec_len(self->tests), (vec_len(self->tests)==1)?"":"s");
	//fprintf(stream, "%*.sSuite %s\n", 2*level, "", self->name);

	for (size_t i = 0; i < vec_len(self->chd_suites); i++) {
		ctsuite *chd = (ctsuite*)vec_get_rawptr(self->chd_suites, i);
		_ctsuite_fprint(chd, stream, level+1);
	}
}


void ctsuite_fprint(const ctsuite *self, FILE *stream)
{
	_ctsuite_fprint(self, stream, 0);
}

