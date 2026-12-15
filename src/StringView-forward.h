#pragma once // For LSP 
//! Forward declaration of cbuild_sv_t struct
//!
//! License: `GPL-3.0-or-later`.
#ifndef STRING_VIEW_FORWARD_H
#define STRING_VIEW_FORWARD_H

#include "Common.h"

/// String view datatype
///
/// * [fl:data] Pointer into data. This pointer does not "own" its data.
/// * [fl:size] Length of string view. Data in range from `data`{.c} to `data+size`{.c} is guaranteed to be valid.
typedef struct cbuild_sv_t {
	char*  data;
	size_t size;
} cbuild_sv_t;
#endif // STRING_VIEW_FORWARD_H
