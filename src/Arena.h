#pragma once // For LSP 
//! Arena allocator.
//!
//! License: `GPL-3.0-or-later`.

#include "Common.h"
#include "StringView-forward.h"

/// Arena allocator state.
///
/// ::: note
/// Arena automatically pad things to `2 * sizeof(void*)`{.c}. This is done to
/// be a little more cache-friendly. Padding is done after allocation so it is
/// always placed after the data.
/// :::
///
/// * [fl:base] Base pointer for allocated memory.
/// * [fl:capacity] Capacity of this arena.
/// * [fl:pointer] Pointer to first unallocated byte.
typedef struct cbuild_arena_t {
	void* base;
	size_t capacity;
	size_t pointer;
	#ifdef CBUILD_PROFILER
		size_t max_pointer;
	#endif // CBUILD_PROFILER
} cbuild_arena_t;
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L) || \
	(defined (__cplusplus) && __cplusplus >= 201103L) || \
	defined(_GCC_MAX_ALIGN_T) || defined(__DEFINED_max_align_t)
	/// max_align_t for CBuild. In case of max_align_t found it just mirror what
	/// clang does because gcc has some special cases for 32-bit systems.
	typedef max_align_t cbuild_max_align_t;
#else
	typedef union cbuild_max_align_t {
		long long ll __attribute__((__aligned__(__alignof__(long long))));;
		long double ldb __attribute__((__aligned__(__alignof__(long double))));;
	} cbuild_max_align_t;
#endif // Extension check
/// Reallocate arena base to new size.
///
/// If old base is `NULL` then new memory will be allocated.
///
/// ::: note
/// This is just a direct call to `realloc` plus some metadata management.
/// This will invalidate pointers to all data allocated in arena.
/// :::
CBUILDDEF void cbuild_arena_base_realloc(cbuild_arena_t* arena, size_t new_capacity);
/// Allocate new arena base.
///
/// * [pl:arena:cbuild_arena_t*] Arena object.
/// * [pl:capacity:size_t] Capacity of arena.
#define cbuild_arena_base_malloc(arena, capacity) cbuild_arena_base_realloc(arena, capacity)
/// Free arena base.
CBUILDDEF void cbuild_arena_base_free(cbuild_arena_t* arena);
/// Allocate inside of arena.
///
/// * [pl:arena] Arena object.
/// * [pl:size] Number of bytes to allocate.
///
/// [r:] Pointer into arena. NULL if out-of-memory.
CBUILDDEF void* cbuild_arena_malloc(cbuild_arena_t* arena, size_t size);
/// `realloc` for arena. Will not free old memory.
///
/// It [p:size] is bigger than old size then memory from adjacent allocations
/// will be used to initialize new memory block. This is safe access (no
/// segmentation fault possible), but can expose unrelated memory trough
/// new allocation.
CBUILDDEF void* cbuild_arena_realloc(cbuild_arena_t* arena, void* ptr, size_t size);
/// Save checkpoint into arena.
CBUILDDEF size_t cbuild_arena_checkpoint(cbuild_arena_t* arena);
/// Reset arena to some checkpoint.
CBUILDDEF void cbuild_arena_reset(cbuild_arena_t* arena, size_t checkpoint);
/// `strdup` that uses arena as allocator.
CBUILDDEF char* cbuild_arena_strdup(cbuild_arena_t* arena, const char* src);
/// `memdup` that uses arena as its allocator.
CBUILDDEF void* cbuild_arena_memdup(cbuild_arena_t* arena, const void* src, size_t n);
/// `sprintf` that uses arena as its allocator.
CBUILDDEF char* cbuild_arena_sprintf(cbuild_arena_t* arena, const char* fmt, ...);
/// `vsprintf` that uses arena as its allocator.
CBUILDDEF char* cbuild_arena_vsprintf(cbuild_arena_t* arena, const char* fmt,
	va_list args);
// Copy sv into arena.
CBUILDDEF cbuild_sv_t cbuild_arena_svdup(cbuild_arena_t* arena, cbuild_sv_t sv);

//! # Arena allocator profiles
//!
//! This adds one size_t field to each arena that track maximum allocated size.
//! This makes each allocation a little slower.
//!
//! `cbuild_arena_profiler` Just prints usage as `TRACE` log.

#ifdef CBUILD_PROFILER
	CBUILDDEF void cbuild_arena_profiler(cbuild_arena_t* arena, const char* arena_id);
#endif // CBUILD_PROFILER
