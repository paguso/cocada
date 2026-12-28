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

#ifndef MEMDBG_H
#define MEMDBG_H

#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/**
 * @file memdbg.h
 * @brief Memory allocation debug
 * @author Paulo Fonseca
 *
 * Including this header causes the stdlib.h memory allocation/deallocation
 * functions (malloc, calloc, realloc and free) be replaced by
 * corresponding wrapper functions that keep a tally of the allocated
 * memory chunks along with other debug info.
 *
 * **This change only takes place if the MEM_DEBUG macro is defined**.
 * This can be done locally in the code, but most likely this is
 * done via a compiler option. For example, in gcc
 *
 * ```
 * gcc -DMEM_DEBUG
 * ```
 *
 * To deactivate memory debugging locally for a given compilation unit, the macro
 *
 * ```C
 * #define MEM_DEBUG_OFF
 * ```
 * must be inserted at the begining of the compilation unit file (.c), before this
 * header gets included.
 *
 * *NOTE* Using MEM_DEBUG_OFF only turns off memory tracking inside the compilation
 * unit in which this header is included. Beware of two issues:
 * 1. If this unit uses code compiled in another unit which allocates memory, these
 * allocations will be subject to the situation  found during the compilation of this
 * other unit.
 * 2. If another unit that tracks memory tries to deallocate  untracked memory blocks,
 * a false double free error will be issued.
 *
 * **Rule of thumb**
 *
 * 1) Use
 *
 * ```C
 * #include "memdbg.h"
 * ```
 *
 * in every compilation unit you want memory allocation tracking dependent
 * on compilation options. The tracking will only be active if the unit
 * is compiled with the -DMEM_DEBUG option. This is the most common option.
 *
 * 2) Use
 *
 * ```C
 * #define MEM_DEBUG_OFF
 * #include "memdbg.h"
 * ```
 *
 * in every compilation unit you want memory allocation tracking to be
 * *turned off* locally, regardless of the options used for compilation.
 *
 * 3) Use
 *
 * ```C
 * #define MEM_DEBUG
 * #include "memdbg.h"
 * ```
 *
 * in every compilation unit you want memory allocation tracking to be
 * *turned on* locally, regardless of the options used for compilation.
 *
 */


/**
 * @brief malloc wrapper. Not meant do be called directly.
 */
extern void *memdbg_malloc(size_t size, char *file, int line);


/**
 * @brief calloc wrapper. Not meant do be called directly.
 */
extern void *memdbg_calloc(size_t nmemb, size_t size, char *file, int line);


/**
 * @brief realloc wrapper. Not meant do be called directly.
 */
extern void *memdbg_realloc(void *ptr, size_t size, char *file, int line);


/**
 * @brief free wrapper. Not meant do be called directly.
 */
extern void memdbg_free(void *ptr, char *file, int line);


/**
 * @brief Print memory usage stats.
 * @param stream Output stream
 * @param print_chunks Display size and address of all allocated chunks
 */
extern void memdbg_print_stats(FILE *stream, bool print_chunks);


/**
 * @brief Returns the total memory (in bytes) accounted for in the tally.
 */
extern size_t memdbg_total();


/**
 * @brief Return the current number of allocated chunks in the tally
 */
extern size_t memdbg_nchunks();


/**
 * @brief Returns true if the memory tally is empty, and false otherwise.
 * @warning If true, it doesn't mean that no memory is allocated, but only
 * that none is accounted for in the tally.
 */
extern bool memdbg_is_empty();

/**
 * @brief #memdbg_query result type
 */
typedef struct {
	bool active; /**< Is the queried address an active memory block? */
	size_t size; /**< The size of the block, if one is found */
} memdbg_query_res;

/**
 * @brief Queries a given memory address.
 *
 * @param addr a memory address.
 *
 * @return If an active block of allocated memory is currently tracked at
 * the given address, returns  #memdbg_query_res value with the `active`
 * field set to `true` and the size of the block in bytes. Else the
 * returned result has the `active` field set to `false` and the value
 * of the `size` fiels is undetermined.
 */
extern memdbg_query_res memdbg_query(const void *addr);


/**
 * @brief Memory allocation tracking checkpoint type.
 */
typedef size_t memdbg_checkpoint_t;

/**
 * @brief Returns a value representing a memory tracking checkpoint.
 *
 * This value can be used with #memdbg_is_empty_since
 * and #memdbg_nchunks_since to keep track of modifications in
 * memory since that checkpoint.
 *
 * For example this can be used to check for memory leaks locally:
 * ```C
 * void test_something(ctest *test)
 * {
 * 	   memdbg_checkpoint_t cp = memdbg_checkpoint();
 * 	   // Do stuff ...
 * 	   CTASSERT_MSG(test, memdbg_is_empty_since(cp), "Memory leak.");
 * }
 * ```
 */
memdbg_checkpoint_t memdbg_checkpoint();


/**
 * @brief Checks whether any memory chunk has been allocated but
 * not yet deallocated since the given checkpoint.
 *
 * @warning A tracked memory realloc counts as a deallocation
 * immediately followed by a new allocation, no matter if
 * the block has been moved or if the new size is bigger, smaller
 * or equal to the previous size.
 */
bool  memdbg_is_empty_since(memdbg_checkpoint_t cp);


/**
 * @brief Returns the number of tracked  memory chunks that have
 * been allocated but not yet freed since the given checkpoint.
 *
 * Chunks reallocated since the checkpoint count as new allocations
 * (see #memdbg_is_empty_since).
 *
 * @see memdbg_is_empty_since
 */
size_t memdbg_nchunks_since(memdbg_checkpoint_t cp);


/**
 * @brief Returns the total size (in bytes) of the tracked memory chunks
 * that have been allocated but not yet freed since the given checkpoint.
 *
 * Chunks reallocated since the checkpoint count as new allocations
 * (see #memdbg_is_empty_since).
 *
 * @see memdbg_nchunks_since
 */
size_t memdbg_total_since(memdbg_checkpoint_t cp);


/**
 * @brief Prints the tracked memory chunks that have
 * been allocated but not yet freed since the given checkpoint.
 *
 * @see memdbg_nchunks_since
 */
void   memdbg_print_since(FILE *stream, memdbg_checkpoint_t cp);


#endif // MEMDBG_H


// The following redefinitions will be evaluated on each #include "memdbg.h"

#ifdef MEM_DEBUG // if MEM_DEBUG is not defined, ignore and use straight stdlib malloc/free

// However if MEM_DEBUG is set via compilation option -DMEM_DEBUG, an individual
// compilation unit may choose to turn memory tracking locally off by defining
// MEM_DEBUG_OFF just before including memdbg.h
// (!) See warnings on header comments
#ifndef MEM_DEBUG_OFF

#define malloc(size) (memdbg_malloc(size, __FILE__ , __LINE__))

#define calloc(nmemb, size) (memdbg_calloc(nmemb, size, __FILE__ , __LINE__))

#define realloc(ptr, size) (memdbg_realloc(ptr, size, __FILE__ , __LINE__))

#define free(ptr) (memdbg_free(ptr,  __FILE__ , __LINE__))

#else

#undef malloc
#undef calloc
#undef realloc
#undef free

#endif

#endif


