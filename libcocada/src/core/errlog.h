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

#ifndef ERRLOG_H
#define ERRLOG_H


#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

/**
 * @file errlog.h
 * @brief Error logging
 * @author Paulo Fonseca
 *
 * This module provides macros for three kinds of events, in decreasing
 * order of severity: **Errors**, **Warnings** and **Debug** messages.
 *
 * -  **Errors** are critical, unrecoverable conditions which cause the
 * program to print a message and exit with `EXIT_FAILURE` status.
 * Error macros (`ERROR`, `ERROR_IF`, `ERROR_ASSERT`, ...) are
 * **always active**, regardless of the debug level. Code following an
 * Error may therefore safely assume that the error condition does not
 * hold. Error macros should NOT be used for cheap precondition checks
 * that one may want to disable for performance. Use the standard
 * `assert` (disabled by `NDEBUG`) for those.
 *
 * - **Warnings** report recoverable errors or extreme conditions which
 * do not abort the program but may result in suboptimal behaviour.
 *
 * - **Debug** messages report specific information about the program
 * state during execution.
 *
 * Warnings and Debug messages are purely diagnostic and do not alter
 * the control flow of the program. Whether they are emitted depends
 * on the debug level, defined by the DEBUG_LVL macro, often declared
 * at compile time with the appropriate compiler option
 * (`-DDEBUG_LVL=L` in `gcc`). The three levels are
 *
 * - Error    (DEBUG_LVL=0) Errors only
 * - Warning  (DEBUG_LVL=1) Errors + Warnings
 * - Debug    (DEBUG_LVL=2) Errors + Warnings + Debug (Default)
 *
 * All macros must be followed by  a semicolon, e.g.
 * `ERROR_IF(n == 0, "Empty input.\n");`.
 */


#ifndef DEBUG_LVL
#warning Unset debug level (DEBUG_LVL). Setting to default DEBUG(2) level.
/**
 * @brief The debug level described in the module documentation
 */
#define DEBUG_LVL 2
#elif DEBUG_LVL<0 || DEBUG_LVL>2
#warning Invalid debug level (DEBUG_LVL). Setting to default DEBUG(2) level.
#undef DEBUG_LVL
#define DEBUG_LVL 2
#endif

/**
 * @brief Prints execution stack trace
 */
void print_trace(FILE *);


// ------------------------ ERROR ---------------------------
// Always active, regardless of DEBUG_LVL.

/**
 * @brief Triggers an ERROR and prints an error message to an
 * output stream after which the program exits with
 * `EXIT_FAILURE` status.
 *
 * @param STREAM The output stream
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FERROR(STREAM, FORMAT, ...) \
	do { \
		fprintf(STREAM, "Error: " FORMAT, ##__VA_ARGS__); \
		exit(EXIT_FAILURE); \
	} while (0)


/**
 * @brief Same as FERROR(stderr, FORMAT, ...)
 * @see FERROR
 */
#define ERROR(FORMAT, ...) FERROR(stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Conditionally triggers an ERROR and prints an error
 * message to an output stream, after which the program exits with
 * `EXIT_FAILURE` status.
 *
 * @param STREAM The output stream
 * @param CONDITION The condition that has to be satisfied for
 * the Error to occur.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FERROR_IF(CONDITION, STREAM, FORMAT, ...) \
	do { \
		if (CONDITION) { \
			FERROR(STREAM, FORMAT, ##__VA_ARGS__); \
		} \
	} while (0)


/**
 * @brief Same as FERROR_IF(CONDITION, stderr, FORMAT, ...)
 * @see FERROR_IF
 */
#define ERROR_IF(CONDITION, FORMAT, ...) \
	FERROR_IF(CONDITION, stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Triggers an ERROR if an assertion is false and prints
 * an error message to an output stream, after which the program
 * exits with `EXIT_FAILURE` status.
 *
 * @param STREAM The output stream
 * @param ASSERTION The condition which, if not satisfied, triggers
 * the Error.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FERROR_ASSERT(ASSERTION, STREAM, FORMAT, ...) \
	FERROR_IF(!(ASSERTION), STREAM, FORMAT, ##__VA_ARGS__)


/**
 * @brief Same as FERROR_ASSERT(ASSERTION, stderr, FORMAT, ...)
 * @see FERROR_ASSERT
 */
#define ERROR_ASSERT(ASSERTION, FORMAT, ...) \
	FERROR_ASSERT(ASSERTION, stderr, FORMAT, ##__VA_ARGS__)


// ------------------------ WARNING ---------------------------

#if DEBUG_LVL>=1

/**
 * @brief Issues a WARNING and prints a message to
 * an output stream if DEBUG_LVL>=1. Otherwise nothing takes place.
 *
 * @param STREAM The output stream
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FWARN(STREAM, FORMAT, ...) \
	do { \
		fprintf(STREAM, "Warning: " FORMAT, ##__VA_ARGS__); \
	} while (0)


/**
 * @brief Same as FWARN(stderr, FORMAT, ...)
 * @see FWARN
 */
#define WARN(FORMAT, ...) FWARN(stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Conditionally issues a WARNING and prints a message to
 * an output stream. If DEBUG_LVL < 1 nothing takes place regardless of
 * the condition.
 *
 * @param STREAM The output stream
 * @param CONDITION The condition that has to be satisfied for
 * the warning.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FWARN_IF(CONDITION, STREAM, FORMAT, ...) \
	do { \
		if (CONDITION) { \
			FWARN(STREAM, FORMAT, ##__VA_ARGS__); \
		} \
	} while (0)


/**
 * @brief Same as FWARN_IF(CONDITION, stderr, FORMAT, ...)
 * @see FWARN_IF
 */
#define WARN_IF(CONDITION, FORMAT, ...) \
	FWARN_IF(CONDITION, stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Issues a WARNING if an assertion is false and prints
 * a message to an output stream.
 * If DEBUG_LVL < 1 nothing takes place regardless of the assertion.
 *
 * @param STREAM The output stream
 * @param ASSERTION The condition which, if not satisfied, triggers
 * the Warning.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FWARN_ASSERT(ASSERTION, STREAM, FORMAT, ...) \
	FWARN_IF(!(ASSERTION), STREAM, FORMAT, ##__VA_ARGS__)


/**
 * @brief Same as FWARN_ASSERT(ASSERTION, stderr, FORMAT, ...)
 * @see FWARN_ASSERT
 */
#define WARN_ASSERT(ASSERTION, FORMAT, ...) \
	FWARN_ASSERT(ASSERTION, stderr, FORMAT, ##__VA_ARGS__)

#else

#define FWARN(IGN, ORE, ...) ((void)0)
#define WARN(IGNORE, ...) ((void)0)
#define FWARN_IF(IG, NO, RE, ...) ((void)0)
#define WARN_IF(IGN, ORE, ...) ((void)0)
#define FWARN_ASSERT(IG, NO, RE, ...) ((void)0)
#define WARN_ASSERT(IGN, ORE, ...) ((void)0)

#endif

// ------------------------ DEBUG ---------------------------

#if DEBUG_LVL>=2

/**
 * @brief Prints a DEBUG info message to an output stream
 * if DEBUG_LVL>=2. Otherwise nothing takes place.
 *
 * @param STREAM The output stream
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FDEBUG(STREAM, FORMAT, ...) \
	do { \
		fprintf(STREAM, "Debug: " FORMAT, ##__VA_ARGS__); \
	} while (0)


/**
 * @brief Same as FDEBUG(stderr, FORMAT, ...)
 * @see FDEBUG
 */
#define DEBUG(FORMAT, ...) FDEBUG(stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Conditionally prints a DEBUG info message to
 * an output stream. If DEBUG_LVL < 2 nothing takes place
 * regardless of the condition.
 *
 * @param STREAM The output stream
 * @param CONDITION The condition that has to be satisfied for
 * the message.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FDEBUG_IF(CONDITION, STREAM, FORMAT, ...) \
	do { \
		if (CONDITION) { \
			FDEBUG(STREAM, FORMAT, ##__VA_ARGS__); \
		} \
	} while (0)


/**
 * @brief Same as FDEBUG_IF(CONDITION, stderr, FORMAT, ...)
 * @see FDEBUG_IF
 */
#define DEBUG_IF(CONDITION, FORMAT, ...) \
	FDEBUG_IF(CONDITION, stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Prints a DEBUG info message to an output stream if
 * an assertion is false.
 * If DEBUG_LVL < 2 nothing takes place regardless of the assertion.
 *
 * @param STREAM The output stream
 * @param ASSERTION The condition which, if not satisfied, triggers
 * the message.
 * @param FORMAT Is the format string of the message, followed
 * by the variable list of arguments as in `printf`-like functions.
 */
#define FDEBUG_ASSERT(ASSERTION, STREAM, FORMAT, ...) \
	FDEBUG_IF(!(ASSERTION), STREAM, FORMAT, ##__VA_ARGS__)


/**
 * @brief Same as FDEBUG_ASSERT(ASSERTION, stderr, FORMAT, ...)
 * @see FDEBUG_ASSERT
 */
#define DEBUG_ASSERT(ASSERTION, FORMAT, ...) \
	FDEBUG_ASSERT(ASSERTION, stderr, FORMAT, ##__VA_ARGS__)


/**
 * @brief Executes a statement if in DEBUG mode, i.e. if DEBUG_LVL >= 2
 */
#define DEBUG_EXEC(STATEMENT) \
	do { \
		STATEMENT; \
	} while (0)

#else

#define FDEBUG(IGN, ORE, ...) ((void)0)
#define DEBUG(IGNORE , ...) ((void)0)
#define FDEBUG_IF(IG, NO, RE , ...) ((void)0)
#define DEBUG_IF(IGN, ORE , ...) ((void)0)
#define FDEBUG_ASSERT(IG, NO, RE , ...) ((void)0)
#define DEBUG_ASSERT(IGN, ORE , ...) ((void)0)
#define DEBUG_EXEC(IGNORE) ((void)0)

#endif

#endif // ERRLOG_H
