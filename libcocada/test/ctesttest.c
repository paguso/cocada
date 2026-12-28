
#include "CuTest.h"

#include "ctest.h"
#include "cstrutil.h"
#include "memdbg.h"


void pass_func(ctest *test)
{
}

#define PI 3.14

int suc(int n)
{
	return n+1;
}

void fail_func(ctest *test)
{
	CTASSERT_EQ_DOUBLE(test, 0.1, 0.8-0.7);
	CTASSERT_EQ_FLOAT(test, 0.1, 0.8-0.7);
	CTASSERT_EQ_CHAR(test, 'h', 'w');
	CTASSERT_EQ_CSTR(test, "hello", "world");
}

void fail_helper_func(ctest *test)
{
	fail_func(test);
}

void named_func(ctest *test)
{
	CTASSERT(test, true);
}

ctsuite* suite;

void setup()
{
	suite = ctsuite_new("main");

	ctsuite_add_test_from_func(suite, pass_func);
	ctsuite_add_test_from_func(suite, fail_func);
	ctsuite_add_test_from_func(suite, fail_helper_func);

	ctsuite *c1 = ctsuite_new("child 1");
	ctsuite_add_test_from_func(c1, pass_func);
	ctsuite_add_test_from_func(c1, fail_func);
	ctsuite_add_child_suite(suite, c1);

	ctsuite *c2 = ctsuite_new("child 2");
	ctsuite_add_test_from_func(c2, pass_func);
	ctsuite_add_test_from_func(c2, fail_func);
	ctsuite_add_test_from_func(c2, named_func);
	ctsuite_add_child_suite(suite, c2);

	ctsuite *c11 = ctsuite_new("child 1.1");
	ctsuite_add_test_from_func(c11, pass_func);
	ctsuite_add_test_from_func(c11, fail_func);
	ctsuite_add_child_suite(c1, c11);
}


void teardown()
{
	DESTROY_FLAT(suite, ctsuite);
}

void test_csuite_fprint(CuTest *tc)
{
	memdbg_reset();
	setup();
	ctsuite_fprint(suite, stdout);
	teardown();
	if (!memdbg_is_empty()) {
		memdbg_print_stats(stderr, true);
	}
	CuAssert(tc, "Memory leak", memdbg_is_empty());
}


void test_csuite_run(CuTest *tc)
{
	memdbg_reset();
	setup();
	vec *names = vec_new(sizeof(cstr));
	vec_push_cstr(names, cstr_clone(""));
	vec_push_cstr(names, cstr_clone("child 1"));
	vec_push_cstr(names, cstr_clone("named_func"));
	int res = ctsuite_run(suite, names);
	DESTROY(names, finaliser_cons(FNR(vec), finaliser_new_ptr()));
	teardown();
	if (!memdbg_is_empty()) {
		memdbg_print_stats(stderr, true);
	}
	CuAssert(tc, "", memdbg_is_empty());
}



void test_csuite_run_all(CuTest *tc)
{
	memdbg_reset();
	setup();
	int res = ctsuite_run_all(suite);
	teardown();
	if (!memdbg_is_empty()) {
		memdbg_print_stats(stderr, true);
	}
	CuAssert(tc, "", memdbg_is_empty());
}



CuSuite *ctest_get_test_suite()
{
	CuSuite *suite = CuSuiteNew("ctest");
	SUITE_ADD_TEST(suite, test_csuite_fprint);
	SUITE_ADD_TEST(suite, test_csuite_run_all);
	SUITE_ADD_TEST(suite, test_csuite_run);
	return suite;
}

