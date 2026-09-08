#pragma once // For LSP 
//! Small allocator wrapper to provide libc allocators with extra parameters.
//!
//! License: `GPL-3.0-or-later`.

#include "Common.h"

typedef void* (*cbuild_malloc_fn_t)(void* self, size_t size);
typedef void* (*cbuild_realloc_fn_t)(void* self, void* ptr, size_t size);
typedef void (*cbuild_free_fn_t)(void* self, void* ptr);
