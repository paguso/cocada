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

#ifndef RESULT_H
#define RESULT_H

/**
 * @file result.h
 * @brief Generic Result type
 * @author Paulo Fonseca
 *
 * This header contain macros for declaring generic Result types.
 * A Result type is used in functions that may result in runtime errors.
 * The type encapsulates possible results of such operations,
 * the successful result and the error result.
 *
 * There are three kinds of results:
 * 1. OK-Result
 * 2. Error-Result
 * 3. OK-Error-Result
 *
 * An *OK-Result* encapsulates a boolean indicating if the operation was
 * successful and a result value of a given type `T` if the operation succeeds.
 *
 * ```C
 * do_something_res res = do_something(...);
 * if (res.ok) {
 * 		T val = res.val_ok;
 * 		consume res.val_ok ...
 * } else {
 * 		handle failure...
 * }
 * ```
 *
 * An *Error-Result* encapsulates a boolean indicating if the operation was
 * successful and a result value of a given type `E` if the operation fails.
 *
 * ```C
 * do_something_res res = do_something(...);
 * if (!res.ok) {
 * 		E val = res.val_err;
 * 		consume res.val_err ...
 * } else {
 * 		successful operation ...
 * }
 * ```
 *
 * An *OK-Error-Result* encapsulates a boolean indicating if the operation was
 * successful and one of two result values for when the operation succeeds or fails.
 *
 * ```C
 * do_something_res res = do_something(...);
 * if (res.ok) {
 * 		T ok_val = res.val.ok;
 * 		consume res.val.ok ...
 * } else {
 * 		E err_val = res.val.err;
 * 		consume res.val.err ...
 * 		handle failure...
 * }
 * ```
 *
 * When to use a Result type
 * -------------------------
 *
 * Result types are one of four ways in which COCADA functions deal
 * with failures. Which one applies depends on *who is at fault*:
 *
 * 1. **Contract violations** -- the caller broke a documented
 *    precondition (e.g. out-of-bounds index, `pop` on an empty
 *    container, `NULL` argument). These are bugs in the calling
 *    code. They are **not checked** at runtime, for performance.
 *    The precondition is documented, and may be enforced with the
 *    standard `assert`, which is removed in builds with `NDEBUG`.
 *
 * 2. **Legitimate edge cases** -- the input is valid, but the answer
 *    is "nothing" (e.g. search with no match). The function returns
 *    a documented **sentinel value** (`NULL`, the length, `-1`,
 *    `false`, ...). This is a normal outcome, not an error.
 *
 * 3. **External failures** -- something the caller could not have
 *    prevented went wrong (e.g. a file cannot be opened, malformed
 *    input, invalid command line arguments). The function returns a
 *    **Result type** carrying the error information. This mostly
 *    concerns IO, parsing and application code. Pure data structures
 *    should rarely need it.
 *
 * 4. **Unrecoverable conditions** -- e.g. memory exhaustion or a broken
 *    internal invariant. The program halts with one of the `ERROR`
 *    macros from errlog.h, which are always active regardless of the
 *    debug level.
 *
 * A rule of thumb to tell (1) from (3): if the caller can cheaply
 * verify the condition *before* the call, it is a contract (1);
 * otherwise it should be reported as a Result (3).
 *
 * A function that returns an error Result should not also report the
 * error with `WARN`. The Result is the reporting channel. A `DEBUG`
 * message just before returning is fine, since it is only emitted in
 * debug builds. Such messages should report the same information
 * (e.g. the same file offset) as the returned error.
 *
 * @see errlog.h
 */


#include "coretype.h"

/**
 * @brief Declares an OK-Result `NAME_res`.
 * @param NAME The type name prefix.
 * @param OK_TYPE The type of the successful operation result value.
 */
#define DECL_RESULT_OK(NAME, OK_TYPE) \
	/**\
	 * @brief OK-Result type.\
	 */\
	typedef struct {\
		bool ok;        	/**< Success/fail indicator */  \
		OK_TYPE val_ok;	    /**< Successful result value */\
	} NAME##_res;

/**
 * @brief Declares an Error-Result `NAME_res`.
 * @param NAME The type name prefix.
 * @param ERR_TYPE The type of the unsuccessful operation result value.
 */
#define DECL_RESULT_ERR(NAME, ERR_TYPE) \
	/**\
	 * @brief Error-Result type.\
	 */\
	typedef struct {\
		bool ok;        	/**< Success/fail indicator */  \
		ERR_TYPE val_err;	/**< Unsuccessful result value */\
	} NAME##_res;

/**
 * @brief Declares an OK-Error-Result `NAME_res`.
 * @param NAME The type name prefix.
 * @param OK_TYPE The type of the successful operation result value.
 * @param ERR_TYPE The type of the unsuccessful operation result value.
 */
#define DECL_RESULT_OK_ERR(NAME, OK_TYPE, ERR_TYPE) \
	/**\
	 * @brief OK-Error-Result type.\
	 */\
	typedef struct {\
		bool ok;        	/**< Success/fail indicator */  \
		union {\
			OK_TYPE ok;     /**< Successful result value */ \
			ERR_TYPE err;   /**< Unsucessful result value */\
		} val;              /**< The value(Ok/Err) attached to the result */\
	} NAME##_res;

/**
 * @brief A Code-Message error type intended to be used with an
 * OK-Error-Result type.
 *
 * Example:
 *
 * ```C
 * #include <errno.h>
 * #include <string.h>
 * #include "errlog.h"
 *
 * DECL_RESULT_OK_ERR(do_something, rawptr, code_msg_err)
 *
 * do_something_res do_something(const char* path)
 * {
 *	do_something_res result = {.ok = true};
 *	FILE *f = fopen(path, "r");
 *	if (!f) {
 *		result.ok = false;
 *		result.val.err = (code_msg_err) {
 *			.code = errno, .msg = strerror(errno)
 *		};
 *		DEBUG( "Error opening file '%s'.\n", path);
 *		return result;
 *	}
 *	// go on to do something with file
 *	return result;
 * }
 * ```
 *
 * @warning This type is supposed to live in the stack and be passed
 * on by value. Therefore the @p msg field is not owned by the type.
 */
typedef struct code_msg_err {
	int code;         /**< The error code */
	const char *msg;  /**< The error message (non-owned) */
} code_msg_err;

#endif
