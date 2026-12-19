#pragma once // For LSP
//! Feature-detection logic
//!
//! License: `GPL-3.0-or-later`.
#include "Platform.h"

//! These macro are generally wrappers for optional check macros.

//! - `__cbuild_has_c_attribute` - `__has_c_attribute` or `false` (`0`)
#if defined(__has_c_attribute)
  #define __cbuild_has_c_attribute(a) __has_c_attribute(a)
#else
  #define __cbuild_has_c_attribute(a) 0
#endif // defined(__has_c_attribute)

//! - `__cbuild_has_include` - `__has_include` or `false` (`0`)
#if defined(__has_include)
  #define __cbuild_has_include(i) __has_include(i)
#else
  #define __cbuild_has_include(i) 0
#endif // defined(__has_include)

//! - `MAP_ANONYMOUS` is defined when only `MAP_ANON` is defined.
#if !defined(MAP_ANONYMOUS) && defined(MAP_ANON)
  #define MAP_ANONYMOUS MAP_ANON
#endif // !defined(MAP_ANONYMOUS) && defined(MAP_ANON)

//! These macro are actual feature-detect macro. All of them could be
//! Overridden by defining them prior to `#include "cbuild.h"` to either
//! `0` (disable feature) or `1` (enable feature)

//! - `CBUILD_DETECT_HAS_max_align_t` - use system `max_align_t`. Enabled
//!   by default on C11 and C++11.
#ifndef CBUILD_DETECT_HAS_max_align_t
  #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    // max_align_t is in C11. It seems to not be backported by compilers.
    #define CBUILD_DETECT_HAS_max_align_t 1
  #elif defined(__cplusplus) && __cplusplus >= 201103L
    // max_align_t is in C++11. It seems to not be backported by compilers.
    #define CBUILD_DETECT_HAS_max_align_t 1
  #else
    #define CBUILD_DETECT_HAS_max_align_t 0
  #endif
#endif // CBUILD_DETECT_HAS_max_align_t

//! - `CBUILD_DETECT_HAS_countof` - true if `countof` exist (check done by
//!   checking whether `<stdcountof.h>` header could be included.
#ifndef CBUILD_DETECT_HAS_countof
  #if __cbuild_has_include(<stdcountof.h>)
    #define CBUILD_DETECT_HAS_countof 1
  #else
    #define CBUILD_DETECT_HAS_countof 0
  #endif
#endif // CBUILD_DETECT_HAS_countof

//! - `CBUILD_DETECT_HAS_program_invocation_short_name` - use GNU
//!   `program_invocation_short_name` for program name.
#ifndef CBUILD_DETECT_HAS_program_invocation_short_name
  #if defined(CBUILD_OS_LINUX_GLIBC) || defined(CBUILD_OS_WINDOWS_CYGWIN)
    #define CBUILD_DETECT_HAS_program_invocation_short_name 1
  #else
    #define CBUILD_DETECT_HAS_program_invocation_short_name 0
  #endif
#endif // CBUILD_DETECT_HAS_program_invocation_short_name. Musl has too.

//! - `CBUILD_DETECT_HAS_getprogname` - use *BSD/MacOS `getprogname()` for
//!   program name.
#ifndef CBUILD_DETECT_HAS_getprogname
  #if defined(CBUILD_OS_BSD) || defined(CBUILD_OS_MACOS)
    #define CBUILD_DETECT_HAS_getprogname 1
  #else
    #define CBUILD_DETECT_HAS_getprogname 0
  #endif
#endif // CBUILD_DETECT_HAS_getprogname

//! - `CBUILD_DETECT_HAS_memrchr` - use libc's `memrchr` instead of naive
//!   builtin implementation.
#ifndef CBUILD_DETECT_HAS_memrchr
  #if defined(CBUILD_OS_LINUX_GLIBC) || defined(CBUILD_OS_LINUX_UCLIBC)
    // Both glibc and uclibc has memrchr. Musl has too.
    #define CBUILD_DETECT_HAS_memrchr 1
  #elif defined(CBUILD_OS_BSD)
    // *BSD has it too
    #define CBUILD_DETECT_HAS_memrchr 1
  #else
    #define CBUILD_DETECT_HAS_memrchr 0
  #endif
#endif // CBUILD_DETECT_HAS_memrchr

//! - `CBUILD_DETECT_HAS_memmem` - use libc's `memmem` instead of naive
//!   builtin implementation.
#ifndef CBUILD_DETECT_HAS_memmem
  #if defined(CBUILD_OS_LINUX_GLIBC) || defined(CBUILD_OS_LINUX_UCLIBC)
    // Both glibc and uclibc has memmem. Musl has too.
    #define CBUILD_DETECT_HAS_memmem 1
  #elif defined(CBUILD_OS_BSD)
    // *BSD has it too
    #define CBUILD_DETECT_HAS_memmem 1
  #elif defined(CBUILD_OS_MACOS)
    // MacOS has it too
    #define CBUILD_DETECT_HAS_memmem 1
  #else
    #define CBUILD_DETECT_HAS_memmem 0
  #endif
#endif // CBUILD_DETECT_HAS_memmem

//! - `CBUILD_DETECT_HAS_get_current_dir_name` - use `get_current_dir_name`
//!   instead of `getcwd` to not mess with manual allocations.
#ifndef CBUILD_DETECT_HAS_get_current_dir_name
  #if defined(CBUILD_OS_LINUX_GLIBC)
    // Both glibc has get_current_dir_name. Musl has too.
    #define CBUILD_DETECT_HAS_get_current_dir_name 1
  #elif defined(CBUILD_OS_BSD)
    // *BSD has it too
    #define CBUILD_DETECT_HAS_get_current_dir_name 1
  #else
    #define CBUILD_DETECT_HAS_get_current_dir_name 0
  #endif
#endif // CBUILD_DETECT_HAS_get_current_dir_name

//! - `CBUILD_DETECT_HAS_TIOCGWINSZ` - use `TIOCGWINSZ` instead of a constant.
#ifndef CBUILD_DETECT_HAS_TIOCGWINSZ
  #if defined(TIOCGWINSZ)
    #define CBUILD_DETECT_HAS_TIOCGWINSZ 1
  #else
    #define CBUILD_DETECT_HAS_TIOCGWINSZ 0
  #endif
#endif // CBUILD_DETECT_HAS_TIOCGWINSZ

//! - `CBUILD_DETECT_HAS__SC_NPROCESSORS_ONLN` - use `_SC_NPROCESSORS_ONLN`
//!   instead of a constant.
#ifndef CBUILD_DETECT_HAS__SC_NPROCESSORS_ONLN
  #if defined(_SC_NPROCESSORS_ONLN)
    #define CBUILD_DETECT_HAS__SC_NPROCESSORS_ONLN 1
  #else
    #define CBUILD_DETECT_HAS__SC_NPROCESSORS_ONLN 0
  #endif
#endif // CBUILD_DETECT_HAS__SC_NPROCESSORS_ONLN
