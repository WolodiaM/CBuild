#pragma once // For LSP 
//! This file provides OS-selection logic, includes and some general utilities.
//!
//! License: `GPL-3.0-or-later`.
//! 
//! ::: note
//! CBuild should be first header included in translation unit. On `CBUILD_API_POSIX`
//! it defines `_GNU_SOURCE`.
//! :::

//! # Compiler defines [line:cbuild-cc-defines]
//!
//! Valid compilers:
//!
//! - `CBUILD_CC_CLANG` - clang or its derivative.
//! - `CBUILD_CC_GCC` - gcc or its derivative.
//!
//! ::: note
//! This selection can be overridden by manually defining valid compiler and `CBUILD_CC_DEFINED`.
//! :::
//!
//! Several compiler extensions are required from supported compiler:
//!
//! - Binary literals support (`0b`) either trough c standard (c23+) or as extension.
//! - Attributes trough `__attribute__((...))` syntax, some are supported trough `[[...]]` syntax if support is detected 
//!   * deprecated.
//!   * format.
//!   * noreturn.
//!   * falltrough.
//! - Unnamed structs/enums/unions.
//! - typeof.
//! - `__VA_OPT__`.
//! - GNU statement expressions `({...})`.
//!
//! Explicitly unsupported compilers:
//!
//! - TCC - no statement expression (at least).
//! - MSVC - no extensions at all.
//!
//! # Debug
//!
//! By default CBuild provides _debug_ logging from most of its modules. All logging goes
//! trough `cbuild_log`, so if your app does no need any messages in terminal you can
//! disable CBuild's logger (which will hide all messages).

//@ cbuild-cc-defines
#if !defined(CBUILD_CC_DEFINED)
	#if defined(__clang__)
		#define CBUILD_CC_CLANG
	#elif defined(__TINYC__)
		#error "You are trying to compile CBuild with TinyC compiler. This compile is not supported."
	#elif defined(__GNUC__)
		#define CBUILD_CC_GCC
	#elif defined(_MSC_VER)
		#error "You are trying to compile CBuild with MSVC compiler. It does not support 'gnu99' extensions, including binary literals; attributes; unnamed (anonymous) structs, enums, unions; typeof; __VA_OPT__; statement expressions."
	#else
		#error "This compile is unsupported. If it supports 'gnu99' standard with extensions, including binary literals; attributes; unnamed (anonymous) structs, enums, unions; typeof; __VA_OPT__; statement expressions; then you can simply add a check to this block for it. Additionally you would need to extend definiton of CBUILD_CC in Compile.h module to support this compiler properly."
	#endif // Compiler check
	#define CBUILD_CC_DEFINED
#endif // !CBUILD_CC_DEFINNED

//! # OS defines [line:cbuild-os-defines]
//!
//! Valid OSes:
//!
//! - `CBUILD_OS_LINUX` - Any desktop Linux (excluding Android or ChromeOS for example).
//! - `CBUILD_OS_MACOS` - MacOS.
//! - `CBUILD_OS_BSD` - Any desktop BSD.
//! - `CBUILD_OS_UNIX` - Generic Unix, should support at least POSIX.1-2001.
//! - `CBUILD_OS_WINDOWS` - Windows.
//!
//! Also, there are some auxiliary OS checks, valid values are:
//!
//! - `CBUILD_OS_WINDOWS`:
//!   * `CBUILD_OS_WINDOWS_CYGWIN `- Windows under Cygwin.
//! - `CBUILD_OS_LINUX`:
//!   * `CBUILD_OS_LINUX_GLIBC` - Linux with glibc.
//!   * `CBUILD_OS_LINUX_UCLIBC` - Linux with uclibc.
//!   * `CBUILD_OS_LINUX_UNKNOWN` - libc could not be reliable detected 

//@ cbuild-os-defines
#if !defined(CBUILD_OS_DEFINED)
	#if defined(__linux__) || defined(linux) || defined(__linux)
		#define CBUILD_OS_LINUX
	#elif defined(__APPLE__) || defined(__MACH__)
		#define CBUILD_OS_MACOS
	#elif defined(__FreeBSD__) || \
		defined(__NetBSD__) || defined(__NETBSD__) || \
		defined(__OpenBSD__) || \
		defined(__DragonFly__)
		#define CBUILD_OS_BSD
	#elif defined(__CYGWIN__) || defined(__cygwin__)
		#define CBUILD_OS_WINDOWS
		#define CBUILD_OS_WINDOWS_CYGWIN
	#elif defined(__unix__) || defined(unix) || defined(__unix)
		#define CBUILD_OS_UNIX
	#else
		#error "This OS is unsupported by CBuild. If it supports POSIX.1-2001 you can simply add check for it to a list of checks here. If not you should add a check for OS and a macro for its API and then implement OS/API specifc parts of CBuild."
	#endif // OS detect
	// TODO: Android and IOS
#endif // !CBUILD_OS_DEFINED

//! # API defines [line:cbuild-api-defines]
//!
//! Valid APIs:
//!
//! - `CBUILD_API_POSIX`.
//!   POSIX.1-2001 (`_POSIX_C_SOURCE == 200112L`). 
//!   Any detected extension can be used.
//!   Permorms detection for extensions on MacOS, BSD, Linux.
//!   Default for:
//!   * `CBUILD_OS_LINUX`
//!   * `CBUILD_OS_MACOS`
//!   * `CBUILD_OS_BSD`
//!   * `CBUILD_OS_WINDOWS_CYGWIN`

//@ cbuild-api-defines
#if !defined(CBUILD_API_DEFINED)
	#if defined(CBUILD_OS_LINUX) || defined(CBUILD_OS_MACOS) || defined(CBUILD_OS_BSD)
		#define CBUILD_API_POSIX
	#elif defined(CBUILD_OS_WINDOWS_CYGWIN)
		#define CBUILD_API_POSIX
	#else
		// TODO: Android/IOS/ChromeOS/IPadOS
		#error "This OS is not known by CBuild. If it supports POSIX.1-2001 you can simply add check for it's OS to a list of OS checks and define appropriate API macro there. If not you should add a check for OS and a macro for its API and then implement OS/API specifc parts of CBuild."
	#endif // API select
#endif // !CBUILD_API_DEFINED
//! # Platform selector [line:cbuild-platform-selector]
//!
//! This selector include platform-specific headers and configures platforms's libc.

//@ cbuild-platform-selector
#if defined(CBUILD_API_POSIX)
	// Use GNU extentions if possible
	#if !defined(_GNU_SOURCE)
		#define _GNU_SOURCE
	#endif // _GNU_SOURCE
	// Platform include
	#include <dirent.h>
	#include <dlfcn.h>
	#include <errno.h>
	#include <fcntl.h>
	#include <termios.h>
	#include <signal.h>
	#include <sys/mman.h>
	#include <sys/stat.h>
	#include <sys/time.h>
	#include <sys/types.h>
	#include <sys/wait.h>
	#include <sys/ioctl.h>
	#include <unistd.h>
	#if defined(CBUILD_OS_MACOS)
		#include <crt_externs.h>
	#endif // CBUILD_OS_MACOS
	#if defined(CBUILD_OS_LINUX)
		#include <sys/prctl.h>
		// This need to be done after including "features.h"
		#if !defined(CBUILD_OS_LINUX_LIBC_DEFINED)
			#if defined(__GLIBC__)
				#define CBUILD_OS_LINUX_GLIBC
			#elif defined(__UCLIBC__)
				#define CBUILD_OS_LINUX_UCLIBC
			#else // Either not known or not detectable (musl)
				#define CBUILD_OS_LINUX_UNKNOWN
			#endif // Libc select
			#define CBUILD_OS_LINUX_LIBC_DEFINED
		#endif // !CBUILD_OS_LINUX_LIBC_DEFINED
	#endif // CBUILD_OS_LINUX
	/// Process handle
	typedef pid_t cbuild_proc_t;
	/// Invalid process handle
	#define CBUILD_INVALID_PROC -1
	/// File descriptor
	typedef int cbuild_fd_t;
	/// Invalid file descriptor
	#define CBUILD_INVALID_FD -1
	/// Directory descriptor
	typedef DIR* cbuild_dir_t;
	/// Invalid directory descriptor
	#define CBUILD_INVALID_DIR NULL
	/// Additional error value for pointers (when error and not found are separate cases)
	#define CBUILD_PTR_ERR (void*)((intptr_t)-1)
	/// Handle for dynamic library
	typedef void* cbuild_dlib_t;
#endif // CBUILD_API_*

//! # Normal platform-independent includes [lines:cbuild-includes]

//@ cbuild-includes
#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <regex.h> // mingw seems to provide it too
