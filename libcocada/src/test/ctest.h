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
 */

#ifndef CTEST_H
#define CTEST_H

#include <setjmp.h>
#include <stdio.h>
#include <string.h>

#include "coretype.h"
#include "cstrutil.h"
#include "mathutil.h"
#include "new.h"
#include "result.h"
#include "strbuf.h"
#include "vec.h"

/**
 * @file ctest.h
 * @brief Cocada Unit Test framework.
 * @author Paulo Fonseca
 *
 * ## Main concepts:
 * - A (unit) test (#ctest) is associated to a test function (#ctest_fn).
 * - A test suite (#ctsuite) contains tests and/or nested sub-suites.
 * - One can run tests directly (#ctest_run) or, more commonly, via
 *  test suites (#ctsuite_run_all).
 * - One can also selectively run only some tests/sub-suites of
 *   test suites (#ctsuite_run).
 *
 * ## Typical workflow:
 * 1. Create a test suite (#ctsuite_new) for each class/header;
 * 2. Write test functions (#ctest_fn) for the functionalities;
 * you want to test. The test function must use the various assertions
 * contained in this header;
 * 3. Add those tests to the suite (#ctsuite_add_test_from_func);
 * 4. Run the suite (#ctsuite_run_all).
 *
 * The test runner will run the tests, print summary information and
 * return the number of passed, failed, and skipped tests (#ctsuite_run_res).
 *
 * COCADA includes a separate source dir for unit tests for
 * each module (under `<module>/test`). Then each module includes
 * a global `<module>/test/alltests.c` that creates and aggregates
 * all suites under a global suite (called simply "all"). The main
 * funtion created via #CTMAIN makes it compile into an application to
 * run those tests.
 *
 * *This framework is based on CuTest (https://github.com/ennorehling/cutest)*
 */


/**
 * @brief Test failure information
 */
typedef struct cterror_info {
	char *file; /**< The file in which error occurred (not owned)*/
	int  line;  /**< The line in which error occurred */
	char *msg;  /**< An optional owned custom error message */
} cterror_info;


/**
 * @brief Test execution error result type. The error value is a cterror_info.
 * @see result.h
 */
DECL_RESULT_ERR(ctest, cterror_info);


/**
 * @brief Unit test type.
 */
typedef struct ctest ctest;


/**
 * @brief Test function type.
 */
typedef void (*ctest_fn) (ctest *test);

/**
 * @brief Test execution status type.
 */
typedef enum {
	PASS = 0,
	FAIL = 1,
	UNTESTED = 2,
} ctest_status;


/**
 * @brief Unit test type.
 */
struct ctest {
	char *name;           /**< Test name (owned) */
	ctest_fn fn;          /**< Test function */
	ctest_status status;  /**< Test execution status */
	ctest_res res;        /**< Test execution result */
	jmp_buf *env;         /**< Test execution environment for returning on failure */
};


/**
 * @brief Unit test constructor.
 * This is normally used indirectly via #ctsuite_add_test_from_func
 */
ctest* ctest_new(const char *name, ctest_fn func);


/**
 * @brief Unit test finaliser. Usually called indirectly via #ctsuite_finalise.
 */
void ctest_finalise(void *ptr, const finaliser *fnr);


/**
 * @brief Runs a unit test.
 * @returns 0 if test passed, 1 else.
 * @param quiet if true, supress output to stdtout and stderr during test execution
 */
int ctest_run(ctest *self, bool quiet);


/**
 * @brief Unit test suite type.
 */
typedef struct _ctsuite ctsuite;


/**
 * @brief Unit test suite constructor.
 */
ctsuite *ctsuite_new(const char *name);


/**
 * @brief Returns the name of the test suite
 */
const char* ctsuite_name(const ctsuite *self);


/**
 * @brief Unit test suite finaliser.
 */
void ctsuite_finalise(void *ptr, const finaliser *fnr);


/**
 * @brief Adds a child test suite.
 * @return 1 if @p child is succesfully added, or 0 if it is already
 * a sub-suite of @p at any level.
 */
int ctsuite_add_child_suite(ctsuite *self, const ctsuite *child);


/**
 * @brief Adds a test to a suite.
 * @return 1 if @p test is succesfully added, or 0 if it is already
 * contained by @p self or any of its sub-suites.
 */
int ctsuite_add_test(ctsuite *self, ctest *test);


/**
 * @brief Prints a tree-like representation of the given test suite to an output stream.
 */
void ctsuite_fprint(const ctsuite *self, FILE *stream);


/**
 * @brief Creates a test with the given test function @p test_fn, with the name name as
 * the function, and adds it to the @p suite.
 */
#define ctsuite_add_test_from_func(suite, test_fn) \
	do {\
	ctest *test = ctest_new(#test_fn, test_fn); \
	ctsuite_add_test(suite, test);\
	} while (0)


/**
 * @brief ctsuite test exectuion result.
 */
typedef  struct ctsuite_run_res {
	int npassed;    /**< Number of passed tests */
	int nfailed;    /**< Number of failed tests */
	int nskipped;   /**< Number of skipped tests */

} ctsuite_run_res;

/**
 * @brief Runs the tests and suits within the given suite, whose names match one of
 * the names given in the vector @p names.
 * If a given (sub)suite is found to match any of the given names, then all its tests
 * and sub-suites will be run recursively.
 * @param names A vector of test and/or suite names.
 * @param quiet if true, supress output to stdtout and stderr during test execution
 * @return The number of failed tests.
 */
ctsuite_run_res ctsuite_run(ctsuite *self, vec* names, bool quiet);


/**
 * @brief Runs all the tests of the given suite and its sub-suites recursively.
 * @param quiet if true, supress output to stdtout and stderr during test execution
 * @return The number of failed tests.
 */
ctsuite_run_res ctsuite_run_all(ctsuite *self, bool quiet);


/**
 * @brief Signals a test function failure by setting the corresponding
 * test status to #ctest_status.FAIL, and its result to an unsuccessful
 * #ctest_res with the filename and line number set to where this macro
 * has been called, but no custom error message.
 * The execution then usually returns to the point in the test runner
 * (#ctest_run) where the test function was fired.
 */
#define CTFAIL(test) \
do {\
	test->status = FAIL;\
	test->res.ok = false;\
	test->res.val_err.file = __FILE__;\
	test->res.val_err.line = __LINE__;\
	if (test->env != NULL) longjmp(*(test->env), 1);\
} while(0)


/**
 * @brief Same as #CTFAIL but with a custom error message to the
 * unsuccessful test result. The given message is *copied* onto
 * the custom message owned by #ctest_res.
 */
#define CTFAIL_MSG(test, message) \
do {\
	test->status = FAIL;\
	test->res.ok = false;\
	test->res.val_err.file = __FILE__;\
	test->res.val_err.line = __LINE__;\
	test->res.val_err.msg = cstr_clone(message);\
	if (test->env != NULL) longjmp(*(test->env), 1);\
} while(0)


/**
 * @brief Same as #CTFAIL but with a custom error message to the
 * unsuccessful test result. The given message is *moved* into
 * the #ctest_res test result.
 */
#define CTFAIL_MSG_MOVE(test, message) \
do {\
	test->status = FAIL;\
	test->res.ok = false;\
	test->res.val_err.file = __FILE__;\
	test->res.val_err.line = __LINE__;\
	test->res.val_err.msg = message;\
	if (test->env != NULL) longjmp(*(test->env), 1);\
} while(0)


/**
 * @brief Generic test assertion. If the boolean @p condition is false, a
 * test failure is signaled via #CTFAIL.
 */
#define CTASSERT(test, condition) \
	if ((condition) == false) {\
		CTFAIL(test);\
	}


/**
 * @brief Test assertion with custom message. If the boolean @p condition
 * is false, a test failure is signaled via #CTFAIL_MSG.
 */
#define CTASSERT_MSG(test, condition, message) \
	if ((condition) == false)  {\
    	CTFAIL_MSG(test, message);\
	}


/**
 * Generic equality assertion. `expected` and `actual` are evaluated
 * exactly once and converted to TYPE, so the values passed to the
 * format string FMT always have the right type.
 * NEQ(e, a) must evaluate to true iff e and a are considered different.
 * Local names are prefixed to avoid capturing user variables.
 * @hide
 */
#define _CTASSERT_EQ(test, TYPE, FMT, NEQ, expected, actual)\
{\
	TYPE _ct_exp_ = (TYPE)(expected);\
	TYPE _ct_act_ = (TYPE)(actual);\
	if (NEQ(_ct_exp_, _ct_act_)) {\
		strbuf *_ct_msg_ = strbuf_new();\
		sbprintf(_ct_msg_, "Expected: " FMT " != Actual: " FMT, _ct_exp_, _ct_act_);\
		CTFAIL_MSG_MOVE(test, strbuf_detach(_ct_msg_));\
	}\
}

/** @hide */
#define _CT_NEQ(E, A) ((E) != (A))
/** @hide */
#define _CT_NEQ_REAL(E, A) (!ARE_CLOSE((E), (A)))
/** @hide */
#define _CT_NEQ_FLOAT(E, A) (!ARE_CLOSE_FLOAT((E), (A)))
/** @hide */
#define _CT_NEQ_CSTR(E, A) (strcmp((E), (A)) != 0)


/**
 * @brief Equality assertion for `int` values.
 */
#define CTASSERT_EQ_INT(test, expected, actual)\
	_CTASSERT_EQ(test, int, "%d", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `unsigned int` values.
 */
#define CTASSERT_EQ_UINT(test, expected, actual)\
	_CTASSERT_EQ(test, uint, "%u", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `long` values.
 */
#define CTASSERT_EQ_LONG(test, expected, actual)\
	_CTASSERT_EQ(test, long, "%ld", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `unsigned long` values.
 */
#define CTASSERT_EQ_ULONG(test, expected, actual)\
	_CTASSERT_EQ(test, ulong, "%lu", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `unsigned long long` values.
 */
#define CTASSERT_EQ_ULLONG(test, expected, actual)\
	_CTASSERT_EQ(test, ullong, "%llu", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `size_t` values.
 */
#define CTASSERT_EQ_SIZE(test, expected, actual)\
	_CTASSERT_EQ(test, size_t, "%zu", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for `float` values.
 */
#define CTASSERT_EQ_FLOAT(test, expected, actual)\
	_CTASSERT_EQ(test, float, "%f", _CT_NEQ_FLOAT, expected, actual)


/**
 * @brief Approximate equality assertion for `float` values with
 * explicit tolerances.
 *
 * Same as #CTASSERT_EQ_DOUBLE_TOL, but values and tolerances are
 * converted to `float` and compared with #are_close_float.
 */
#define CTASSERT_EQ_FLOAT_TOL(test, expected, actual, abs_tol, rel_tol)\
{\
	float _ct_exp_ = (float)(expected);\
	float _ct_act_ = (float)(actual);\
	float _ct_abs_tol_ = (float)(abs_tol);\
	float _ct_rel_tol_ = (float)(rel_tol);\
	if (!are_close_float(_ct_exp_, _ct_act_, _ct_abs_tol_, _ct_rel_tol_)) {\
		strbuf *_ct_msg_ = strbuf_new();\
		sbprintf(_ct_msg_, "Expected: %f != Actual: %f (abs_tol: %g, rel_tol: %g)",\
		         _ct_exp_, _ct_act_, _ct_abs_tol_, _ct_rel_tol_);\
		CTFAIL_MSG_MOVE(test, strbuf_detach(_ct_msg_));\
	}\
}


/**
 * @brief Equality assertion for `double` values.
 */
#define CTASSERT_EQ_DOUBLE(test, expected, actual)\
	_CTASSERT_EQ(test, double, "%lf", _CT_NEQ_REAL, expected, actual)


/**
 * @brief Approximate equality assertion for `double` values with
 * explicit tolerances.
 *
 * Passes iff `are_close(expected, actual, abs_tol, rel_tol)`, that is, iff
 * `|expected - actual| <= max(abs_tol, rel_tol * max(|expected|, |actual|))`.
 * Pass 0 to disable either tolerance. A negative or non-finite tolerance
 * (see #are_close) makes the assertion fail.
 *
 * Example: `CTASSERT_EQ_DOUBLE_TOL(test, 1.0, x, 0.1, 0)` checks that
 * `x` lies within 0.1 of 1.0.
 */
#define CTASSERT_EQ_DOUBLE_TOL(test, expected, actual, abs_tol, rel_tol)\
{\
	double _ct_exp_ = (double)(expected);\
	double _ct_act_ = (double)(actual);\
	double _ct_abs_tol_ = (double)(abs_tol);\
	double _ct_rel_tol_ = (double)(rel_tol);\
	if (!are_close(_ct_exp_, _ct_act_, _ct_abs_tol_, _ct_rel_tol_)) {\
		strbuf *_ct_msg_ = strbuf_new();\
		sbprintf(_ct_msg_, "Expected: %lf != Actual: %lf (abs_tol: %g, rel_tol: %g)",\
		         _ct_exp_, _ct_act_, _ct_abs_tol_, _ct_rel_tol_);\
		CTFAIL_MSG_MOVE(test, strbuf_detach(_ct_msg_));\
	}\
}


/**
 * @brief Equality assertion for `char` values.
 */
#define CTASSERT_EQ_CHAR(test, expected, actual)\
	_CTASSERT_EQ(test, char, "\'%c\'", _CT_NEQ, expected, actual)


/**
 * @brief Equality assertion for (null-terminated) `C string` values.
 */
#define CTASSERT_EQ_CSTR(test, expected, actual)\
	_CTASSERT_EQ(test, const char *, "\"%s\"", _CT_NEQ_CSTR, expected, actual)


/**
 * @brief Equality assertion for pointer values.
 */
#define CTASSERT_EQ_PTR(test, expected, actual)\
	_CTASSERT_EQ(test, const void *, "%p", _CT_NEQ, expected, actual)


/**
 * @brief Asserts that a given pointer is non-NULL.
 */
#define CTASSERT_PTR_NOT_NULL(test, ptr)\
	if ((void *)(ptr) == NULL)  {\
		strbuf *msg = strbuf_new();\
		sbprintf(msg, "Unexpected NULL pointer");\
		CTFAIL_MSG_MOVE(test, strbuf_detach(msg));\
	}


#define CTMAIN \
int main(int argc, char **argv)\
{\
	ctsuite *root = create_test_suite();\
	ctsuite_run_res res = {0, 0, 0};\
	bool quiet = false, list = false;\
	int iarg;\
	for (iarg = 1; iarg < argc; iarg++) {\
		if (!strcmp(argv[iarg], "-l")) list = true;\
		else if (!strcmp(argv[iarg], "-q")) quiet = true;\
		else break;\
	}\
	if (list) {\
		fprintf(stdout, "Available tests\n");\
		ctsuite_fprint(root, stdout);\
	} else if (iarg == argc) {\
		res = ctsuite_run_all(root, quiet);\
	} else {\
		vec *names = vec_new(sizeof(char *));\
		for (int i = iarg; i < argc; i++) {\
			vec_push_rawptr(names, argv[i]);\
		}\
		res = ctsuite_run(root, names, quiet);\
		DESTROY_FLAT(names, vec);\
	}\
	DESTROY_FLAT(root, ctsuite);\
	return (res.nfailed == 0) ? 0 : 1;\
}


#endif// !CTEST_H
