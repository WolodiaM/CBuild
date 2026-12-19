/**
 * @file cbuild.c
 * @author WolodiaM (w_melnyk@outlook.com)
 * @brief Build script for CBuild
 * Replaces old build.sh. So this repo will become C+Markdown.
 * And a lot of generated HTML ;)
 *
 * @date 2025-09-12
 * @copyright (C) 2025-2026 WolodiaM
 * @license GPL-3.0-or-later
 *
 * Copyright (C) 2025-2026 WolodiaM
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
// TODO: Use pre-compiled header for cbuild
// -x=c-header -o cbuild.h.pch
// Linking will be done automatically

// Includes
#define CBUILDDEF static inline
#define CBUILD_LOG_MIN_LEVEL CBUILD_LOG_TRACE
#define CBUILD_PROFILER
#define CBUILD_LOG_CUSTOM_LEVELS "../cbuild.c.log-levels.h"
#include "cbuild.split.h"
#include "framework.h"
// Log messages
const char* g_cbuild_log_level_names[] = {
	[TEST_LOG_FAILED] = CBUILD_TERM_FG(CBUILD_TERM_RED)"[FAILED]"CBUILD_TERM_RESET" ",
	[TEST_LOG_SUCCESS] = CBUILD_TERM_FG(CBUILD_TERM_GREEN)"[SUCCESS]"CBUILD_TERM_RESET" ",
	[TEST_LOG_START] = CBUILD_TERM_FG(CBUILD_TERM_MAGENTA)"[START]"CBUILD_TERM_RESET,
	[CBUILD_LOG_ERROR] = CBUILD_TERM_FG(CBUILD_TERM_RED)"[ERROR]"CBUILD_TERM_RESET" ",
	[CBUILD_LOG_WARN]  = CBUILD_TERM_FG(CBUILD_TERM_YELLOW)"[WARN]"CBUILD_TERM_RESET" ",
	[CBUILD_LOG_INFO]  = "[INFO] ",
	[CBUILD_LOG_TRACE] = CBUILD_TERM_FG(CBUILD_TERM_BRBLACK)"[TRACE]"CBUILD_TERM_RESET" ",
};

// Test system globals
typedef enum test_status_t {
	TEST_SUCCEED = 0,     // Should be 0
	TEST_FAILED,          // 1 is expected here
	TEST_SKIPPED,         // Should be placed somewhere
	TEST_MEMCHECK_FAILED, // Now errors can just continue
	TEST_COMP_FAILED,     // Compilation failed
	TEST_STATUS_COUNT = 5,
} test_status_t;
static const char* TEST_STATUS_REPORTS[] = {
	[TEST_SUCCEED]         = CBUILD_TERM_FG(CBUILD_TERM_GREEN)  "+"CBUILD_TERM_RESET,
	[TEST_FAILED]          = CBUILD_TERM_FG(CBUILD_TERM_RED)    "-"CBUILD_TERM_RESET,
	[TEST_SKIPPED]         = CBUILD_TERM_FG(CBUILD_TERM_BRBLACK)"."CBUILD_TERM_RESET,
	[TEST_MEMCHECK_FAILED] = CBUILD_TERM_FG(CBUILD_TERM_MAGENTA)"M"CBUILD_TERM_RESET,
	[TEST_COMP_FAILED]     = CBUILD_TERM_FG(CBUILD_TERM_YELLOW) "!"CBUILD_TERM_RESET,
};
_Static_assert(TEST_STATUS_COUNT == cbuild_arr_len(TEST_STATUS_REPORTS),
	"TEST_STATUS_ERRORS should have one report per test_status_t entry");
enum {
	TPL_X86_64_LINUX_GLIBC_GCC = 0,
	TPL_X86_64_LINUX_GLIBC_CLANG,
	TPL_X86_64_LINUX_MUSL_GCC,
	TPL_AARCH64_LINUX_GLIBC_GCC,
	TPL_AARCH64_LINUX_GLIBC_CLANG,
	TPL_AARCH64_LINUX_MUSL_GCC,
	TPL_X86_64_POSIX_GCC,
	TPL_X86_64_POSIX_CLANG,
	TPL_AARCH64_POSIX_GCC,
	TPL_AARCH64_POSIX_CLANG,
	TPL_X86_64_MACOS_GCC,
	TPL_X86_64_MACOS_CLANG,
	TPL_AARCH64_MACOS_GCC,
	TPL_AARCH64_MACOS_CLANG,
	TPL_X86_64_WINDOWS_CYGWIN_GCC,
	TPL_X86_64_FREEBSD_GCC,
	TPL_X86_64_FREEBSD_CLANG,
	TPL_AARCH64_FREEBSD_GCC,
	TPL_AARCH64_FREEBSD_CLANG,
	TPL_COUNT,
};
#define TPL_MASK(idx) (1u << (idx))
#define TPLM_ALL      ((1u << TPL_COUNT) - 1u)
enum {
	TPLM_X86_64_LINUX_GLIBC_GCC    = TPL_MASK(TPL_X86_64_LINUX_GLIBC_GCC),
	TPLM_X86_64_LINUX_GLIBC_CLANG  = TPL_MASK(TPL_X86_64_LINUX_GLIBC_CLANG),
	TPLM_X86_64_LINUX_MUSL_GCC     = TPL_MASK(TPL_X86_64_LINUX_MUSL_GCC),
	TPLM_AARCH64_LINUX_GLIBC_GCC   = TPL_MASK(TPL_AARCH64_LINUX_GLIBC_GCC),
	TPLM_AARCH64_LINUX_GLIBC_CLANG = TPL_MASK(TPL_AARCH64_LINUX_GLIBC_CLANG),
	TPLM_AARCH64_LINUX_MUSL_GCC    = TPL_MASK(TPL_AARCH64_LINUX_MUSL_GCC),
	TPLM_X86_64_POSIX_GCC          = TPL_MASK(TPL_X86_64_POSIX_GCC),
	TPLM_X86_64_POSIX_CLANG        = TPL_MASK(TPL_X86_64_POSIX_CLANG),
	TPLM_AARCH64_POSIX_GCC         = TPL_MASK(TPL_AARCH64_POSIX_GCC),
	TPLM_AARCH64_POSIX_CLANG       = TPL_MASK(TPL_AARCH64_POSIX_CLANG),
	TPLM_X86_64_MACOS_GCC          = TPL_MASK(TPL_X86_64_MACOS_GCC),
	TPLM_X86_64_MACOS_CLANG        = TPL_MASK(TPL_X86_64_MACOS_CLANG),
	TPLM_AARCH64_MACOS_GCC         = TPL_MASK(TPL_AARCH64_MACOS_GCC),
	TPLM_AARCH64_MACOS_CLANG       = TPL_MASK(TPL_AARCH64_MACOS_CLANG),
	TPLM_X86_64_WINDOWS_CYGWIN_GCC = TPL_MASK(TPL_X86_64_WINDOWS_CYGWIN_GCC),
	TPLM_X86_64_FREEBSD_GCC        = TPL_MASK(TPL_X86_64_FREEBSD_GCC),
	TPLM_X86_64_FREEBSD_CLANG      = TPL_MASK(TPL_X86_64_FREEBSD_CLANG),
	TPLM_AARCH64_FREEBSD_GCC       = TPL_MASK(TPL_AARCH64_FREEBSD_GCC),
	TPLM_AARCH64_FREEBSD_CLANG     = TPL_MASK(TPL_AARCH64_FREEBSD_CLANG),
};
_Static_assert(TPL_COUNT == 19, "Enum TPLM_* expects 19 test platforms.");
#if defined(CBUILD_OS_LINUX)
	#define EXE_NAME "run"
	#if defined(__x86_64__)
		const uint32_t TPLM_RUNNER_HOST =
			TPLM_X86_64_LINUX_GLIBC_GCC   |
			TPLM_X86_64_LINUX_GLIBC_CLANG |
			TPLM_X86_64_LINUX_MUSL_GCC    |
			TPLM_X86_64_POSIX_GCC         |
			TPLM_X86_64_POSIX_CLANG;
	#elif defined(__aarch64__)
		const uint32_t TPLM_RUNNER_HOST = 
			TPLM_AARCH64_LINUX_GLIBC_GCC   |
			TPLM_AARCH64_LINUX_GLIBC_CLANG |
			TPLM_AARCH64_LINUX_MUSL_GCC    |
			TPLM_AARCH64_POSIX_GCC         |
			TPLM_AARCH64_POSIX_CLANG;
	#endif
#elif defined(CBUILD_OS_MACOS)
	#define EXE_NAME "run"
	#if defined(__x86_64__)
		const uint32_t TPLM_RUNNER_HOST =
			TPLM_X86_64_MACOS_GCC         |
			TPLM_X86_64_MACOS_CLANG;
	#elif defined(__aarch64__)
		const uint32_t TPLM_RUNNER_HOST =
			TPLM_AARCH64_MACOS_GCC        |
			TPLM_AARCH64_MACOS_CLANG;
	#endif
#elif defined(CBUILD_OS_BSD)
	#define EXE_NAME "run"
	#if defined(__x86_64__)
		const uint32_t TPLM_RUNNER_HOST =
			TPLM_X86_64_FREEBSD_GCC         |
			TPLM_X86_64_FREEBSD_CLANG;
	#elif defined(__aarch64__)
		const uint32_t TPLM_RUNNER_HOST =
			TPLM_AARCH64_FREEBSD_GCC        |
			TPLM_AARCH64_FREEBSD_CLANG;
	#endif
#elif defined(CBUILD_OS_WINDOWS_CYGWIN)
	#define EXE_NAME "exe"
	const uint32_t TPLM_RUNNER_HOST =
		TPLM_X86_64_WINDOWS_CYGWIN_GCC;
#endif
typedef struct test_case_t {
	union {
		uint32_t platforms;
	};
	union {
		struct {
			uint32_t group : 1;
			uint32_t       : 31;
		};
		uint32_t flags;
	};
	const char* file;
	cbuild_arglist_t argv; // 'capacity' can be unset. Runner guarantee to not update this DA
	cbuild_cmd_t cargs;    // 'capacity' can be unset. Runner guarantee to not update this DA
} test_case_t;
volatile size_t TPL_RUN_REGISTERED_CURR = 0;
volatile const char* TPL_RUN_REGISTERED_GROUP = NULL;
#define	TPL_RUN_REGISTERED(run_callback, skip_callback)         \
	for(size_t tpl_idx = 0; tpl_idx < TPL_COUNT; tpl_idx++) {     \
		if(test.platforms & TPL_MASK(tpl_idx) & TPLM_RUNNER_HOST) { \
			cbuild_assert(tpl_idx < cbuild_arr_len(TPL_RUNNERS),      \
				"Invalid test platform specified!");                    \
			size_t checkpoint = cbuild_temp_checkpoint();             \
			TPL_RUN_REGISTERED_CURR = tpl_idx;                        \
			test_status_t status = TPL_RUNNERS[tpl_idx](test);        \
			cbuild_temp_reset(checkpoint);                            \
			run_callback;                                             \
		} else {                                                    \
			skip_callback;                                            \
		}                                                           \
	}
test_case_t TESTS[] = {
	{
		.file = "Common",
		.group = true,
	},
	{
		.file = "arr",
		.platforms = TPLM_ALL,
	},
	{
		.file = "shift",
		.platforms = TPLM_ALL,
	},
	{
		.file = "Compile",
		.group = true,
	},
	{
		.file = "mtime_single",
		.platforms = TPLM_ALL,
	},
	{
		.file = "mtime_multi",
		.platforms = TPLM_ALL,
	},
	{
		.file = "DynArray",
		.group = true,
	},
	{
		.file = "alloc",
		.platforms = TPLM_ALL,
		.cargs = {.data = (const char*[]){
			"-DCBUILD_INIT_CAPACITY=2ul",
		}, .size = 1},
	},
	{
		.file = "append_single",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_arr",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_multi",
		.platforms = TPLM_ALL,
	},
	{
		.file = "set",
		.platforms = TPLM_ALL,
	},
	{
		.file = "get",
		.platforms = TPLM_ALL,
	},
	{
		.file = "remove_ordered",
		.platforms = TPLM_ALL,
	},
	{
		.file = "remove_unordered",
		.platforms = TPLM_ALL,
	},
	{
		.file = "foreach",
		.platforms = TPLM_ALL,
	},
	{
		.file = "pop",
		.platforms = TPLM_ALL,
	},
	{
		.file = "StringBuilder",
		.group = true,
	},
	{
		.file = "alloc",
		.platforms = TPLM_ALL,
		.cargs = {.data = (const char*[]){
			"-DCBUILD_INIT_CAPACITY=2ul",
		}, .size = 1},
	},
	{
		.file = "append_single",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_arr",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_multi",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_cstr",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_utf8",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append_fmt",
		.platforms = TPLM_ALL,
	},
	{
		.file = "set",
		.platforms = TPLM_ALL,
	},
	{
		.file = "get",
		.platforms = TPLM_ALL,
	},
	{
		.file = "remove",
		.platforms = TPLM_ALL,
	},
	{
		.file = "foreach",
		.platforms = TPLM_ALL,
	},
	{
		.file = "cmp",
		.platforms = TPLM_ALL,
	},
	{
		.file = "SB-SV",
		.group = true,
	},
	{
		.file = "interop",
		.platforms = TPLM_ALL,
	},
	{
		.file = "StringView",
		.group = true,
	},
	{
		.file = "create",
		.platforms = TPLM_ALL,
	},
	{
		.file = "trim",
		.platforms = TPLM_ALL,
	},
	{
		.file = "cmp",
		.platforms = TPLM_ALL,
	},
	{
		.file = "chop",
		.platforms = TPLM_ALL,
	},
	{
		.file = "search",
		.platforms = TPLM_ALL,
	},
	{
		.file = "utf8_valid",
		.platforms = TPLM_ALL,
	},
	{
		.file = "utf8_len",
		.platforms = TPLM_ALL,
	},
	{
		.file = "utf8_chop",
		.platforms = TPLM_ALL,
	},
	{
		.file = "convert_cstr",
		.platforms = TPLM_ALL,
	},
	{
		.file = "chop_parse",
		.platforms = TPLM_ALL,
	},
	{
		.file = "Proc",
		.group = true,
	},
	{
		.file = "ctrl",
		.platforms = TPLM_ALL,
	},
	{
		.file = "Command",
		.group = true,
	},
	{
		.file = "cmd_to_sb",
		.platforms = TPLM_ALL,
	},
	{
		.file = "run_sync",
		.platforms = TPLM_ALL,
	},
	{
		.file = "run_async",
		.platforms = TPLM_ALL,
	},
	{
		.file = "redirect",
		.platforms = TPLM_ALL,
	},
	{
		.file = "Map",
		.group = true,
	},
	{
		.file = "get",
		.platforms = TPLM_ALL,
	},
	{
		.file = "find",
		.platforms = TPLM_ALL,
	},
	{
		.file = "find_idx",
		.platforms = TPLM_ALL,
	},
	{
		.file = "append",
		.platforms = TPLM_ALL,
	},
	{
		.file = "LL",
		.group = true,
	},
	{
		.file = "create_and_read",
		.platforms = TPLM_ALL,
	},
	{
		.file = "scan",
		.platforms = TPLM_ALL,
	},
	{
		.file = "FS",
		.group = true,
	},
	{
		.file = "file_read",
		.platforms = TPLM_ALL,
	},
	{
		.file = "file_write",
		.platforms = TPLM_ALL,
	},
	{
		.file = "file_copy",
		.platforms = TPLM_ALL,
		.cargs = {.data = (const char*[]){
			"-DCBUILD_TMP_BUFF_SIZE=64",
		}, .size = 1},
	},
	{
		.file = "file_copy_big",
		.platforms = TPLM_ALL,
		.cargs = {.data = (const char*[]){
			"-DCBUILD_TMP_BUFF_SIZE=64",
		}, .size = 1},
	},
	{
		.file = "file_check",
		.platforms = TPLM_ALL,
	},
	{
		.file = "file_move",
		.platforms = TPLM_ALL,
	},
	{
		.file = "file_rename",
		.platforms = TPLM_ALL,
	},
	{
		.file = "file_remove",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_check",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_list",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_walk",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_walk_symlink",
		.platforms = TPLM_ALL, // They are all POSIX it is work on all of them
	},
	{
		.file = "dir_create",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_copy",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_move",
		.platforms = TPLM_ALL,
	},
	{
		.file = "dir_remove",
		.platforms = TPLM_ALL,
	},
	{
		.file = "path_check_type",
		.platforms = TPLM_ALL,
	},
	{
		.file = "path_ext",
		.platforms = TPLM_ALL,
	},
	{
		.file = "path_filename",
		.platforms = TPLM_ALL,
	},
	{
		.file = "path_basename",
		.platforms = TPLM_ALL,
	},
	{
		.file = "path_normalize",
		.platforms = TPLM_ALL,
	},
	{
		.file = "FlagParse",
		.group = true,
	},
	{
		.file = "basic",
		.platforms = TPLM_ALL,
		.argv =  {.data = (char*[]){
			"--long",
			"--arg_req", "a",
			"-L", "foo", "bar",
			"-t", "-foo", "---bar", "baz", "^",
			"--long",
			"-bc",
			"bar", "--", "--foo"
		}, .size = 16},
	},
	{
		.file = "Arena",
		.group = true,
	},
	{
		.file = "allocation",
		.platforms = TPLM_ALL,
	},
	{
		.file = "realloc",
		.platforms = TPLM_ALL,
	},
	{
		.file = "reset",
		.platforms = TPLM_ALL,
	},
	{
		.file = "utils",
		.platforms = TPLM_ALL,
	},
	{
		.file = "RGlob",
		.group = true,
	},
	{
		.file = "basic",
		.platforms = TPLM_ALL,
	},
	{
		.file = "options",
		.platforms = TPLM_ALL,
	},
	{
		.file = "match",
		.platforms = TPLM_ALL,
	},
	{
		.file = "advanced",
		.platforms = TPLM_ALL,
	},
	{
		.file = "double_asterisk",
		.platforms = TPLM_ALL,
	},
	{
		.file = "PoolAlloc",
		.group = true,
	},
	{
		.file = "basic",
		.platforms = TPLM_ALL,
	},
};
static const char* TPL_NAMES[] = {
	[TPL_X86_64_LINUX_GLIBC_GCC]    = "x86_64-linux-glibc-gcc",
	[TPL_X86_64_LINUX_GLIBC_CLANG]  = "x86_64-linux-glibc-clang",
	[TPL_X86_64_LINUX_MUSL_GCC]     = "x86_64-linux-musl-gcc",
	[TPL_AARCH64_LINUX_GLIBC_GCC]   = "aarch64-linux-glibc-gcc",
	[TPL_AARCH64_LINUX_GLIBC_CLANG] = "aarch64-linux-glibc-clang",
	[TPL_AARCH64_LINUX_MUSL_GCC]    = "aarch64-linux-musl-gcc",
	[TPL_X86_64_POSIX_GCC]          = "x86_64-posix-gcc",
	[TPL_X86_64_POSIX_CLANG]        = "x86_64-posix-clang",
	[TPL_AARCH64_POSIX_GCC]         = "aarch64-posix-gcc",
	[TPL_AARCH64_POSIX_CLANG]       = "aarch64-posix-clang",
	[TPL_X86_64_MACOS_GCC]          = "x86_64-macos-gcc",
	[TPL_X86_64_MACOS_CLANG]        = "x86_64-macos-clang",
	[TPL_AARCH64_MACOS_GCC]         = "aarch64-macos-gcc",
	[TPL_AARCH64_MACOS_CLANG]       = "aarch64-macos-clang",
	[TPL_X86_64_WINDOWS_CYGWIN_GCC] = "x86_64-windows-cygwin-gcc",
	[TPL_X86_64_FREEBSD_GCC]        = "x86_64-freebsd-gcc",
	[TPL_X86_64_FREEBSD_CLANG]      = "x86_64-freebsd-clang",
	[TPL_AARCH64_FREEBSD_GCC]       = "aarch64-freebsd-gcc",
	[TPL_AARCH64_FREEBSD_CLANG]     = "aarch64-freebsd-clang",
};
_Static_assert(TPL_COUNT == cbuild_arr_len(TPL_NAMES),
	"TPL_NAMES expect 14 test platforms.");
// Test runner
#define test_log_failed(msg, ...)                            \
	cbuild_log(TEST_LOG_FAILED, msg __VA_OPT__(,) __VA_ARGS__)
#define test_log_success(msg, ...)                            \
	cbuild_log(TEST_LOG_SUCCESS, msg __VA_OPT__(,) __VA_ARGS__)
#define test_log_start(msg, ...)                            \
	cbuild_log(TEST_LOG_START, msg __VA_OPT__(,) __VA_ARGS__)
void test_cmd_append_valrind(cbuild_cmd_t* cmd) {
	cbuild_da_append(cmd, "valgrind");
	cbuild_da_append(cmd, "--error-exitcode=255");
	cbuild_da_append(cmd, "--track-origins=yes");
	cbuild_da_append_many(cmd, "--leak-check=full", "--show-leak-kinds=all");
	cbuild_da_append(cmd, "--errors-for-leak-kinds=definite,indirect,possible");
}
void test_cmd_append_clang_san(cbuild_cmd_t* cmd) {
	cbuild_da_append(cmd, "-fsanitize=address");
}
void test_cmd_append_cc_base(test_case_t test, cbuild_cmd_t* cmd) {
	cbuild_da_append_many(cmd, CBUILD_CARGS_WARN, CBUILD_CARGS_WERROR);
	cbuild_da_append_many(cmd, CBUILD_CARGS_INCLUDE("framework.h"));
	cbuild_da_append_many(cmd, "-fmacro-prefix-map=tests/=");
	#if defined(__x86_64__)
		cbuild_da_append_many(cmd, "-march=x86-64-v2");
	#endif // Arch
	cbuild_da_append_many(cmd,
		cbuild_temp_sprintf("-DTEST_RUN_PLATFORM=\"%s\"",
			TPL_NAMES[TPL_RUN_REGISTERED_CURR]));
	cbuild_da_append(cmd, "-ggdb");
	cbuild_da_append_arr(cmd, test.cargs.data, test.cargs.size);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_case_run_valgrind(test_case_t test, const char* oname) {
	cbuild_cmd_t cmd = {0};
	cbuild_log_trace("Running test \"%s\"...", test.file);
	test_cmd_append_valrind(&cmd);
	cbuild_da_append(&cmd, oname);
	cbuild_da_append_arr(&cmd, test.argv.data, test.argv.size);
	cbuild_proc_t proc;
	cbuild_cmd_run(&cmd, .proc = &proc);
	cbuild_da_clear(&cmd);
	int code = cbuild_proc_wait_code(proc);
	if(code == 255) {
		test_log_failed("Test \"%s\" leaks memory.", test.file);
		return TEST_MEMCHECK_FAILED;
	} else if(code != 0) {
		test_log_failed("Test \"%s\" failed.", test.file);
		cbuild_file_remove(cbuild_temp_sprintf("vgcore.%d", proc));
		return TEST_FAILED;
	} else {
		test_log_success("Test \"%s\" succeed.", test.file);
		return TEST_SUCCEED;
	}
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_case_run_simple(test_case_t test, const char* oname) {
	cbuild_cmd_t cmd = {0};
	cbuild_log_trace("Running test \"%s\"...", test.file);
	cbuild_da_append(&cmd, oname);
	cbuild_da_append_arr(&cmd, test.argv.data, test.argv.size);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_FAILED;
	}
	test_log_success("Test \"%s\" succeed.", test.file);
	cbuild_da_clear(&cmd);
	return TEST_SUCCEED;
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_case_run_clang_san(test_case_t test, const char* oname) {
	cbuild_cmd_t cmd = {0};
	cbuild_log_trace("Running test \"%s\"...", test.file);
	cbuild_da_append(&cmd, oname);
	cbuild_da_append_arr(&cmd, test.argv.data, test.argv.size);
	cbuild_proc_t proc;
	cbuild_cmd_run(&cmd, .proc = &proc);
	cbuild_da_clear(&cmd);
	int code = cbuild_proc_wait_code(proc);
	if(code == 255) {
		test_log_failed("Test \"%s\" leaks memory.", test.file);
		return TEST_MEMCHECK_FAILED;
	} else if(code != 0) {
		test_log_failed("Test \"%s\" failed.", test.file);
		cbuild_file_remove(cbuild_temp_sprintf("vgcore.%d", proc));
		return TEST_FAILED;
	} else {
		test_log_success("Test \"%s\" succeed.", test.file);
		return TEST_SUCCEED;
	}
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_linux_glibc_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/glibc, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_linux_glibc_gcc_%s_%s.run", 
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_valgrind(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_linux_glibc_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/glibc, Arch: x86_64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_linux_glibc_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_linux_musl_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/musl, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_linux_musl_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "musl-gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_simple(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_linux_glibc_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/glibc, Arch: aarch64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_linux_glibc_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_valgrind(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_linux_glibc_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/glibc, Arch: aarch64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_linux_glibc_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_linux_musl_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Linux/musl, Arch: aarch64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_linux_musl_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "musl-gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_simple(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_posix_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Posix, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_posix_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-DCBUILD_API_DEFINED", "-DCBUILD_API_STRICT_POSIX");
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_valgrind(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_posix_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Posix, Arch: x86_64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_posix_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-DCBUILD_API_DEFINED", "-DCBUILD_API_STRICT_POSIX");
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_posix_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Posix, Arch: aarch64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_posix_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-DCBUILD_API_DEFINED", "-DCBUILD_API_STRICT_POSIX");
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_valgrind(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_posix_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Posix, Arch: aarch64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_posix_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-DCBUILD_API_DEFINED", "-DCBUILD_API_STRICT_POSIX");
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_macos_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: MacOS, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_macos_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc-15");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return TEST_SUCCEED;
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_macos_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: MacOS, Arch: x86_64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_macos_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_macos_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: MacOS, Arch: aarch64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_macos_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc-15");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_simple(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_macos_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: MacOS, Arch: aarch64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_macos_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_windows_cygwin_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: Windows/Cygwin, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_windows_cygwin_gcc_%s_%s.exe",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "/usr/bin/gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_simple(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_freebsd_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: FreeBSD, Arch: x86_64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_freebsd_gcc_%s_%s.run", 
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_valgrind(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_x86_64_freebsd_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: FreeBSD, Arch: x86_64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_x86_64_freebsd_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_freebsd_gcc(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: FreeBSD, Arch: aarch64, Compiler: gcc");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_freebsd_gcc_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "gcc");
	test_cmd_append_cc_base(test, &cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_simple(test, oname);
}
_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
test_status_t test_aarch64_freebsd_clang(test_case_t test) {
	test_log_start("Running test case \"%s\"", test.file);
	cbuild_log_info("Platform: FreeBSD, Arch: aarch64, Compiler: clang");
	cbuild_log_trace("Building test \"%s\"...", test.file);
	cbuild_cmd_t cmd = {0};
	const char* fname =	cbuild_temp_sprintf(TEST_FOLDER"/%s_%s.c",
		TPL_RUN_REGISTERED_GROUP, test.file);
	const char* oname =
		cbuild_temp_sprintf(BUILD_FOLDER"/test_aarch64_freebsd_clang_%s_%s.run",
			TPL_RUN_REGISTERED_GROUP, test.file);
	cbuild_da_append(&cmd, "clang");
	test_cmd_append_cc_base(test, &cmd);
	test_cmd_append_clang_san(&cmd);
	cbuild_da_append_many(&cmd, "-o", oname);
	cbuild_da_append(&cmd, fname);
	if(!cbuild_cmd_run(&cmd)) {
		test_log_failed("Test \"%s\" failed to build.", test.file);
		cbuild_da_clear(&cmd);
		return TEST_COMP_FAILED;
	}
	cbuild_log_trace("Test \"%s\" built successfully.", test.file);
	cbuild_da_clear(&cmd);
	return test_case_run_clang_san(test, oname);
}
static test_status_t (*TPL_RUNNERS[])(test_case_t test) = {
	[TPL_X86_64_LINUX_GLIBC_GCC]    = test_x86_64_linux_glibc_gcc,
	[TPL_X86_64_LINUX_GLIBC_CLANG]  = test_x86_64_linux_glibc_clang,
	[TPL_X86_64_LINUX_MUSL_GCC]     = test_x86_64_linux_musl_gcc,
	[TPL_AARCH64_LINUX_GLIBC_GCC]   = test_aarch64_linux_glibc_gcc,
	[TPL_AARCH64_LINUX_GLIBC_CLANG] = test_aarch64_linux_glibc_clang,
	[TPL_AARCH64_LINUX_MUSL_GCC]    = test_aarch64_linux_musl_gcc,
	[TPL_X86_64_POSIX_GCC]          = test_x86_64_posix_gcc,
	[TPL_X86_64_POSIX_CLANG]        = test_x86_64_posix_clang,
	[TPL_AARCH64_POSIX_GCC]         = test_aarch64_posix_gcc,
	[TPL_AARCH64_POSIX_CLANG]       = test_aarch64_posix_clang,
	[TPL_X86_64_MACOS_GCC]          = test_x86_64_macos_gcc,
	[TPL_X86_64_MACOS_CLANG]        = test_x86_64_macos_clang,
	[TPL_AARCH64_MACOS_GCC]         = test_aarch64_macos_gcc,
	[TPL_AARCH64_MACOS_CLANG]       = test_aarch64_macos_clang,
	[TPL_X86_64_WINDOWS_CYGWIN_GCC] = test_x86_64_windows_cygwin_gcc,
	[TPL_X86_64_FREEBSD_GCC]        = test_x86_64_freebsd_gcc,
	[TPL_X86_64_FREEBSD_CLANG]      = test_x86_64_freebsd_clang,
	[TPL_AARCH64_FREEBSD_GCC]       = test_aarch64_freebsd_gcc,
	[TPL_AARCH64_FREEBSD_CLANG]     = test_aarch64_freebsd_clang,
};
_Static_assert(TPL_COUNT == cbuild_arr_len(TPL_RUNNERS),
	"TPL_RUNNERS expect 19 test platforms.");
// Single-case runner
bool test_case(test_case_t test) {
	bool failed = false;
	TPL_RUN_REGISTERED(if(status != TEST_SUCCEED) failed = true,);
	return failed;
}
// Full runner
bool test(void) {
	// Prepare output array
	size_t testcnt = 0;
	for(size_t i = 0; i < cbuild_arr_len(TESTS); i++) testcnt++;
	test_status_t* statuses = calloc(testcnt * TPL_COUNT,  sizeof(test_status_t));
	#define get_status(test, tpl) (&statuses[test * TPL_COUNT + tpl])
	// Failure marker
	bool failed = false;
	// Silence output
	cbuild_fd_t dev_null = cbuild_fd_open_write("/dev/null");
	cbuild_fd_t fdstdout = dup(STDOUT_FILENO);
	cbuild_fd_t fdstderr = dup(STDERR_FILENO);
	if (getenv("CBUILD_TEST_LOG_FULL") == NULL) {
		fflush(stdout);
		fflush(stderr);
		dup2(dev_null, STDOUT_FILENO);
		dup2(dev_null, STDERR_FILENO);
	}
	// Run tests
	for(size_t test_idx = 0; test_idx < cbuild_arr_len(TESTS); test_idx++) {
		test_case_t test = TESTS[test_idx];
		if (test.group) {
			TPL_RUN_REGISTERED_GROUP = (char*)test.file;
			cbuild_fd_write(fdstdout, test.file, strlen(test.file));
			cbuild_fd_write(fdstdout, "\n", 1);
			// Just pad things
			for(size_t tpl_idx = 0; tpl_idx < TPL_COUNT; tpl_idx++) {
				*get_status(test_idx, tpl_idx) = TEST_SKIPPED;
			}
			continue;
		}
		// To see progress
		cbuild_fd_write(fdstdout, "  ", 2);
		cbuild_fd_write(fdstdout, test.file, strlen(test.file));
		cbuild_fd_write(fdstdout, "\n", 1);
		// Test platforms
		TPL_RUN_REGISTERED(*get_status(test_idx, tpl_idx) = status,
			*get_status(test_idx, tpl_idx) = TEST_SKIPPED);
	}
	if (getenv("CBUILD_TEST_LOG_FULL") == NULL) {
		// Restore output
		fflush(stdout);
		fflush(stderr);
		dup2(fdstdout, STDOUT_FILENO);
		dup2(fdstderr, STDERR_FILENO);
		close(dev_null);
		close(fdstdout);
		close(fdstderr);
	}
	// Print report
	size_t name_len = 0;
	for(size_t i = 0; i < cbuild_arr_len(TESTS); i++) {
		if(TESTS[i].group) name_len = CBUILD_MAX(name_len, strlen(TESTS[i].file));
		else name_len = CBUILD_MAX(name_len, strlen(TESTS[i].file) + 2);
	}
	// Top platform names
	for(size_t i = 0; i < TPL_COUNT; i++) {
		printf("%*s", (int)name_len, "");
		for(size_t j = 0; j < i; j++) printf(" | ");
		printf(" /-");
		for(size_t j = 0; j < TPL_COUNT - i; j++) printf("---");
		printf(" "CBUILD_TERM_FG(CBUILD_TERM_BLUE)"%s"CBUILD_TERM_RESET"\n",
			TPL_NAMES[i]);
	}
	printf("%*s", (int)name_len, "");
	for(size_t i = 0; i < TPL_COUNT; i++) printf(" | ");
	printf("\n");
	// Test cases
	for(size_t i = 0; i < cbuild_arr_len(TESTS); i++) {
		if(TESTS[i].group) {
			printf(CBUILD_TERM_FG(CBUILD_TERM_BRCYAN)"%-*s"CBUILD_TERM_RESET,
				(int)name_len, TESTS[i].file);
			for(size_t j = 0; j < TPL_COUNT; j++) printf(" | ");
		} else {
			printf(CBUILD_TERM_FG(CBUILD_TERM_CYAN)"  %-*s"CBUILD_TERM_RESET,
				(int)name_len - 2, TESTS[i].file);
			for(size_t j = 0; j < TPL_COUNT; j++) {
				printf(" %s ", TEST_STATUS_REPORTS[*get_status(i, j)]);
				if(*get_status(i, j) != TEST_SUCCEED &&
					*get_status(i, j) != TEST_SKIPPED) {
					failed = true;
				}
			}
		}
		printf("\n");
	}
	// Bottom platform names
	printf("%*s", (int)name_len, "");
	for(size_t i = 0; i < TPL_COUNT; i++) printf(" | ");
	printf("\n");
	for(ssize_t i = (ssize_t)TPL_COUNT - 1; i >= 0; i--) {
		printf("%*s", (int)name_len, "");
		for(ssize_t j = 0; j < i; j++) printf(" | ");
		printf(" \\-");
		for(ssize_t j = 0; j < TPL_COUNT - i; j++) printf("---");
		printf(" "CBUILD_TERM_FG(CBUILD_TERM_BLUE)"%s"CBUILD_TERM_RESET"\n",
			TPL_NAMES[i]);
	}
	// Help
	_Static_assert(TEST_STATUS_COUNT == 5, "Enum test_status_t expected to hold 5 statuses.");
	printf("'%s' - Test succeed.\n", TEST_STATUS_REPORTS[TEST_SUCCEED]);
	printf("'%s' - Test assertion failed.\n", TEST_STATUS_REPORTS[TEST_FAILED]);
	printf("'%s' - Test was skipped.\n", TEST_STATUS_REPORTS[TEST_SKIPPED]);
	printf("'%s' - Test leaks memory.\n", TEST_STATUS_REPORTS[TEST_MEMCHECK_FAILED]);
	printf("'%s' - Test failed to compile.\n", TEST_STATUS_REPORTS[TEST_COMP_FAILED]);
	// Exit
	free(statuses);
	return failed;
}
// Amalgamation
#define SOURCE_DIR "src"
#define CHANGELOG_DIR "changelog"
#define CHANGELOG_FIRST_NEW_ZEROVER 15
bool insert_new_changelog_entry(cbuild_sb_t* output, const char* path);
bool amalgamate(void) {
	cbuild_log_info("Building cbuild.h");
	cbuild_sb_t output = {0};
	// Changelog
	cbuild_sb_append_cstr(&output, "// cbuild.h by WolodiaM\n");
	cbuild_sb_append_cstr(&output, "// License: GPL-3.0-or-later\n");
	cbuild_sb_append_cstr(&output, "//\n");
	cbuild_sb_append_cstr(&output, "// Copyright (C) 2025-2026 WolodiaM\n");
	cbuild_sb_append_cstr(&output, "// This program is free software: you can redistribute it and/or modify\n");
	cbuild_sb_append_cstr(&output, "// it under the terms of the GNU General Public License as published by\n");
	cbuild_sb_append_cstr(&output, "// the Free Software Foundation, either version 3 of the License, or\n");
	cbuild_sb_append_cstr(&output, "// (at your option) any later version.\n");
	cbuild_sb_append_cstr(&output, "// This program is distributed in the hope that it will be useful,\n");
	cbuild_sb_append_cstr(&output, "// but WITHOUT ANY WARRANTY; without even the implied warranty of\n");
	cbuild_sb_append_cstr(&output, "// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n");
	cbuild_sb_append_cstr(&output, "// GNU General Public License for more details.\n");
	cbuild_sb_append_cstr(&output, "// You should have received a copy of the GNU General Public License\n");
	cbuild_sb_append_cstr(&output, "// along with this program.  If not, see <https://www.gnu.org/licenses/>.\n");
	cbuild_sb_append_cstr(&output, "//\n");
	cbuild_sb_append_cstr(&output, "/* CHANGELOG\n");
	cbuild_sb_t changelog_old = {0};
	if (!cbuild_file_read(CHANGELOG_DIR"/changelog.txt", &changelog_old)) return false;
	cbuild_sv_t changelog_old_content = cbuild_sb_to_sv(changelog_old);
	// NOTE: This removes "markdown" header used by wikimk
	for (size_t i = 0; i < 4; i++) cbuild_sv_chop_by_delim(&changelog_old_content, '\n');
	while (changelog_old_content.size > 0) {
		cbuild_sv_t line = cbuild_sv_chop_by_delim(&changelog_old_content, '\n');
		if (cbuild_sv_cmp(line, cbuild_sv_from_lit("```")) == 0) continue;
		cbuild_sb_append_cstr(&output, " * ");
		cbuild_sb_append_sv(&output, line);
		cbuild_sb_append_cstr(&output, "\n");
	}
	cbuild_da_clear(&changelog_old);
	// NOTE: For now I use zerover, so it is really easy to iterate over versions
	int version = CHANGELOG_FIRST_NEW_ZEROVER;
	const char* ch_path = cbuild_temp_sprintf(CHANGELOG_DIR"/v0.%d.md", version++);
	cbuild_sb_t changelog = {0};
	while (cbuild_file_check(ch_path)) {
		cbuild_sb_append_cstr(&output, " * --------------------------------------------\n");
		if (!cbuild_file_read(ch_path, &changelog)) return false;
		cbuild_sv_t ch = cbuild_sb_to_sv(changelog);
		cbuild_sv_chop_by_delim(&ch, '\n'); // ---
		cbuild_sv_chop_by_delim(&ch, '\n'); // title: ...
		cbuild_sv_chop_by_delim(&ch, ' ');  // date: 
		cbuild_sv_t date = cbuild_sv_chop_by_delim(&ch, '\n'); // yyyy-mm-dd
		cbuild_sv_chop_by_delim(&ch, '\n'); // ---
		cbuild_sv_chop_by_delim(&ch, '\n'); // <blank>
		cbuild_sb_appendf(&output, " * "CBuildSVFmt"  v0.%d\n", CBuildSVArg(date), version - 1);
		while (ch.size > 0) {
			cbuild_sv_t header = cbuild_sv_chop_by_delim(&ch, '\n');
			cbuild_sv_chop(&header, 2); // #<space>
			cbuild_sb_append_cstr(&output, " * ");
			cbuild_sb_append_sv(&output, header);
			cbuild_sb_append_cstr(&output, "\n");
			cbuild_sv_chop_by_delim(&ch, '\n'); // <blank>
			cbuild_sv_t line = cbuild_sv_chop_by_delim(&ch, '\n');
			while (line.size > 0) {
				cbuild_sb_append_cstr(&output, " *   ");
				cbuild_sb_append_sv(&output, line);
				cbuild_sb_append_cstr(&output, "\n");
				line = cbuild_sv_chop_by_delim(&ch, '\n');
			}
		}
		changelog.size = 0;
		ch_path = cbuild_temp_sprintf(CHANGELOG_DIR"/v0.%d.md", version++);
	}
	cbuild_da_clear(&changelog);
	cbuild_sb_append_cstr(&output, " */\n");
	// Headers
	cbuild_sb_append_cstr(&output, "#ifndef __CBUILD_H__\n");
	cbuild_sb_append_cstr(&output, "#define __CBUILD_H__\n");
	const char* headers[] = {
		SOURCE_DIR"/Platform.h",
		SOURCE_DIR"/Detect.h",
		SOURCE_DIR"/Common.h",
		SOURCE_DIR"/Version.h",
		SOURCE_DIR"/Term.h",
		SOURCE_DIR"/Log.h",
		SOURCE_DIR"/Allocator.h",
		SOURCE_DIR"/LL.h",
		SOURCE_DIR"/StringView-forward.h",
		SOURCE_DIR"/Arena.h",
		SOURCE_DIR"/PoolAlloc.h",
		SOURCE_DIR"/Temp.h",
		SOURCE_DIR"/Span.h",
		SOURCE_DIR"/DynArray.h",
		SOURCE_DIR"/StringView.h",
		SOURCE_DIR"/StringBuilder.h",
		SOURCE_DIR"/Map.h",
		SOURCE_DIR"/Proc.h",
		SOURCE_DIR"/Command.h",
		SOURCE_DIR"/FS.h",
		SOURCE_DIR"/Compile.h",
		SOURCE_DIR"/FlagParse.h",
		SOURCE_DIR"/RGlob.h",
	};
	cbuild_sb_t header = {0};
	for (size_t i = 0; i < cbuild_arr_len(headers); i++) {
		if(!cbuild_file_read(headers[i], &header)) return false;
		cbuild_sb_appendf(&output, "\n/* %s */\n\n", cbuild_path_name(headers[i]));
		cbuild_sv_t content = cbuild_sb_to_sv(header);
		while (content.size > 0) {
			cbuild_sv_t line = cbuild_sv_chop_by_delim(&content, '\n');
			if (cbuild_sv_prefix(line, cbuild_sv_from_lit("#pragma once")) ||
				(i != 0 && cbuild_sv_prefix(line, cbuild_sv_from_lit("#include")))) {
				cbuild_sb_append_cstr(&output, "// ");
			}
			cbuild_sb_append_sv(&output, line);
			cbuild_sb_append_cstr(&output, "\n");
		}
		header.size = 0;
	}
	cbuild_da_clear(&header);
	cbuild_sb_append_cstr(&output, "#endif // __CBUILD_H__\n");
	cbuild_sb_append_cstr(&output, "#ifdef CBUILD_IMPLEMENTATION\n");
	const char* sources[] = {
		"", // Platform.h
		"", // Detect.h
		SOURCE_DIR"/Common.c",
		"", // Version.h
		SOURCE_DIR"/Term.c",
		SOURCE_DIR"/Log.c",
		"", // Allocator.h
		"", // LL.h
		"", // StringView-forward.c
		SOURCE_DIR"/Arena.c",
		SOURCE_DIR"/PoolAlloc.c",
		SOURCE_DIR"/Temp.c",
		"", // Span.h
		"", // DynArray.h
		SOURCE_DIR"/StringView.c",
		SOURCE_DIR"/StringBuilder.c",
		SOURCE_DIR"/Map.c",
		SOURCE_DIR"/Proc.c",
		SOURCE_DIR"/Command.c",
		SOURCE_DIR"/FS.c",
		SOURCE_DIR"/Compile.c",
		SOURCE_DIR"/FlagParse.c",
		SOURCE_DIR"/RGlob.c",
	};
	cbuild_sb_t source = {0};
	for (size_t i = 0; i < cbuild_arr_len(sources); i++) {
		if (strlen(sources[i]) == 0) continue;
		if(!cbuild_file_read(sources[i], &source)) return false;
		cbuild_sb_appendf(&output, "\n/* %s */\n\n", cbuild_path_name(headers[i]));
		cbuild_sv_t content = cbuild_sb_to_sv(source);
		while (content.size > 0) {
			cbuild_sv_t line = cbuild_sv_chop_by_delim(&content, '\n');
			if (cbuild_sv_prefix(line, cbuild_sv_from_lit("#include"))) {
				cbuild_sb_append_cstr(&output, "// ");
			}
			cbuild_sb_append_sv(&output, line);
			cbuild_sb_append_cstr(&output, "\n");
		}
	}
	cbuild_sb_append_cstr(&output, "#endif // CBUILD_IMPLEMENTATION\n");
	// Add license
	cbuild_sb_append_cstr(&output, "// License: \n");
	cbuild_sb_t license = {0};
	if(!cbuild_file_read("LICENSE", &license)) return false;
	cbuild_sv_t content = cbuild_sb_to_sv(license);
	while (content.size > 0) {
		cbuild_sv_t line = cbuild_sv_chop_by_delim(&content, '\n');
		cbuild_sb_append_cstr(&output, "// ");
		cbuild_sb_append_sv(&output, line);
		cbuild_sb_append_cstr(&output, "\n");
	}
	if(!cbuild_file_write("cbuild.h", &output)) return false;
	cbuild_da_clear(&output);
	return true;
}
// Hooks
void help(const char* app_name) {
	printf("Usage: %s [OPTIONS] <subcommand> [argument]\n", app_name);
	cbuild_flag_print_help();
	printf("Commands:\n");
	printf("\tbuild    Build cbuild.h\n");
	printf("\tdocs     Build documentation. Requires argument\n");
	printf("\t\twikimk.run      Build wikimk.run\n");
	printf("\t\tcodeparse.so    Build codeparse.so\n");
	printf("\t\ttemplate.so     Build template.so\n");
	printf("\t\tbuild-all       Build all binaries\n");
	printf("\t\tgenerate        Generate output wiki\n");
	// printf("\t\twikimk     Build wikimk.run\n");
	// printf("\t\twiki       Build wiki\n");
	// printf("\t\tdoxygen    Build doxygen\n");
	// printf("\t\tserve      Host local copy of wiki on localhost:\n");
	printf("\ttest     Run test. Format of argument is <group>:<test>[/platform]. If no platform is specified that test is run for all registered platforms.\n");
	printf("\tclean    Clean all generated files\n");
	printf("\ttags     Generate CTags\n");
	printf("Tests:\n");
	for(size_t i = 0; i < cbuild_arr_len(TESTS); i++) {
		if(TESTS[i].group) {
			printf("\tGroup %s\n", TESTS[i].file);
		} else {
			printf("\t\t- %s\n", TESTS[i].file);
		}
	}
	printf("Test platforms:\n");
	for(size_t i = 0; i < TPL_COUNT; i++) {
		printf("\t%s\n", TPL_NAMES[i]);
	}
}
void version(const char* app_name) {
	CBUILD_UNUSED(app_name);
	printf("CBuild version "CBUILD_VERSION"\n");
	printf("Buildscript version "BUILD_VERSION"\n");
	printf("License: GPL-3.0-or-later\n");
	printf("Author: WolodiaM\n");
}
// Main
int main(int argc, char** argv) {
	setenv("ASAN_OPTIONS", "exitcode=255", false);
	cbuild_selfrebuild(argc, argv);
	atexit(cbuild_temp_profiler);
	cbuild_flag_set_option(CBUILD_FLAG_HELP_HOOK, help);
	cbuild_flag_set_option(CBUILD_FLAG_VERSION_HOOK, version);
	cbuild_flag_parse(argc, argv);
	cbuild_arglist_t* pargs_orig =	cbuild_flag_get_pargs();
	cbuild_arglist_t pargs = *pargs_orig;
	if(pargs.size == 0) {
		cbuild_log(CBUILD_LOG_ERROR, "No subcommand specified!");
		help(cbuild_flag_app_name());
		return 1;
	}
	if(!cbuild_dir_check(BUILD_FOLDER)) {
		if(!cbuild_dir_create(BUILD_FOLDER)) {
			cbuild_log(CBUILD_LOG_ERROR, "Cannot create \""BUILD_FOLDER"\" folder!");
			return 1;
		}
	}
	char* subcommand = cbuild_shift(pargs.size, pargs.data);
	if(strcmp(subcommand, "docs") == 0) {
		if(pargs.size == 0) {
			cbuild_log(CBUILD_LOG_ERROR, "No argument specified!");
			help(cbuild_flag_app_name());
			return 1;
		}
		char* arg = cbuild_shift(pargs.size, pargs.data);
		if (strcmp(arg, "wikimk.run") == 0 || strcmp(arg, "build-all") == 0) {
			cbuild_cmd_t cmd = {0};
			cbuild_da_append_many(&cmd, CC,
				CBUILD_CARGS_WARN,
				"-O3", CBUILD_CARGS_DEBUG_GDB,
				CBUILD_CARGS_LIBINCLUDE("dl"));
			#if defined(CBUILD_OS_LINUX) || defined(CBUILD_OS_BSD) || defined(CBUILD_OS_UNIX)
				cbuild_da_append_many(&cmd,
					"-Wl,--export-dynamic",
					"-Wl,-z,origin", "-Wl,-rpath,$ORIGIN/");
			#elif defined(CBUILD_OS_MACOS)
				cbuild_da_append_many(&cmd, "-Wl,-rpath,@loader_path/");
			#elif defined(CBUILD_OS_WINDOWS_CYGWIN)
				cbuild_da_append_many(&cmd,
					"-Wl,--export-dynamic",
					"-Wl,-rpath,$ORIGIN/");
			#else
				#error "Unsupported OS for wikimk."
			#endif
			cbuild_da_append_many(&cmd, 
				"wikimk/wikimk.c", "-o", BUILD_FOLDER"/wikimk.run");
			if (!cbuild_cmd_run(&cmd)) return 1;
		}
		if (strcmp(arg, "codeparse.so") == 0 || strcmp(arg, "build-all") == 0) {
			cbuild_cmd_t cmd = {0};
			cbuild_da_append_many(&cmd, CC,
				CBUILD_CARGS_WARN,
				"-O3", CBUILD_CARGS_DEBUG_GDB,
				"-shared", "-fPIC");
			cbuild_da_append_many(&cmd, 
				"wikimk/codeparse.c", "-o", BUILD_FOLDER"/codeparse.so");
			if (!cbuild_cmd_run(&cmd)) return 1;
		}
		if (strcmp(arg, "template.so") == 0 || strcmp(arg, "build-all") == 0) {
			cbuild_cmd_t cmd = {0};
			cbuild_da_append_many(&cmd, CC,
				CBUILD_CARGS_WARN,
				"-O3", CBUILD_CARGS_DEBUG_GDB,
				"-shared", "-fPIC");
			cbuild_da_append_many(&cmd, 
				"wikimk/template.c", "-o", BUILD_FOLDER"/template.so");
			if (!cbuild_cmd_run(&cmd)) return 1;
		}
		if (strcmp(arg, "generate") == 0) {
			cbuild_cmd_t cmd = {0};
			cbuild_da_append_many(&cmd, BUILD_FOLDER"/wikimk.run", "build");
			if (!cbuild_cmd_run(&cmd)) return 1;
		}
	} else if(strcmp(subcommand, "test") == 0) {
		if(pargs.size == 0) {
			// Remove temp files
			cbuild_cmd_t cmd = {0};
			cbuild_da_append_many(&cmd, "sh", "-c", "rm -rf "BUILD_FOLDER"/test_*");
			if(!cbuild_cmd_run(&cmd)) return 1;
			// Run tests
			if(test()) return 1;
		} else {
			bool failed = false;
			cbuild_span_foreach(&pargs, test_group) {
				// Parse spec
				char* test_name = strchr(*test_group, ':');
				if(test_name != NULL) {
					*test_name = '\0';
					test_name++;
				} else {
					cbuild_log_error("Test group is required!");
					help(cbuild_flag_app_name());
				}
				char* tpl_name = strchr(test_name, '/');
				if(tpl_name != NULL) {
					*tpl_name = '\0';
					tpl_name++;
				}
				// Check platform
				bool platform_found = false;
				uint32_t platform_mask = 0;
				if(tpl_name != NULL) {
					for(int j = 0; j < TPL_COUNT; j++) {
						if(strcmp(tpl_name, TPL_NAMES[j]) == 0) {
							platform_mask = TPL_MASK(j);
							platform_found = true;
							break;
						}
					}
					if(!platform_found) {
						cbuild_log_error("Invalid test platform specified: \"%s\"!",
							tpl_name);
						help(cbuild_flag_app_name());
						return 1;
					}
				}
				// Remove temp files
				cbuild_cmd_t cmd = {0};
				cbuild_da_append_many(&cmd, "sh", "-c",
					cbuild_temp_sprintf("rm -rf "BUILD_FOLDER"/test_%s_%s_%s_*", 
						tpl_name ? tpl_name : "*", *test_group, test_name));
				if(!cbuild_cmd_run(&cmd)) return 1;
				// Setup test group and run test
				bool test_found = false;
				cbuild_glob_t glob_state = {0};
				if (!cbuild_glob_compile(&glob_state, test_name)) return 1;
				for(size_t i = 0; i < cbuild_arr_len(TESTS); i++) {
					test_case_t test = TESTS[i];
					if(test.group) {
						if(TPL_RUN_REGISTERED_GROUP != NULL) break;
						if(strcmp(test.file, *test_group) == 0) {
							TPL_RUN_REGISTERED_GROUP = *test_group;
						}
					} else {
						if(TPL_RUN_REGISTERED_GROUP != NULL) {
							if (cbuild_glob_match_single(&glob_state, test.file)) {
								if(platform_found) test.platforms = platform_mask;
								test_found = true;
								if(test_case(test)) failed = true;
							}
						}
					}
				}
				cbuild_glob_free(&glob_state);
				if(!test_found) {
					cbuild_log_error("Invalid test specified: \"%s:%s\"!",
						*test_group, test_name);
					help(cbuild_flag_app_name());
					return 1;
				}
				if(failed) return 1;
				// Reset group
				TPL_RUN_REGISTERED_GROUP = NULL;
			}
		}
	} else if(strcmp(subcommand, "clean") == 0) {
		cbuild_dir_remove(BUILD_FOLDER);
		cbuild_dir_remove("wiki/doxygen/html");
		cbuild_dir_remove("wiki/out");
		cbuild_file_remove("wiki/wikimk/template/nav.html");
		cbuild_file_remove("TAGS");
		cbuild_file_remove("wikimk."EXE_NAME);
	} else if(strcmp(subcommand, "tags") == 0) {
		cbuild_cmd_t cmd = {0};
		cbuild_da_append_many(&cmd, "ctags",
			"-e", "--languages=C", "--kinds-C=+px",
			"cbuild.h");
		if(!cbuild_cmd_run(&cmd)) {
			return 1;
		}
	} else if (strcmp(subcommand, "build") == 0) {
		if (!amalgamate()) {
			cbuild_log_error("Creation of cbuild.h failed.");
			return 1;
		}
		cbuild_log_info("Successfully created cbuild.h");
	} else {
		cbuild_log(CBUILD_LOG_ERROR, "Invalid subcommand specified: \"%s\"!", subcommand);
		help(cbuild_flag_app_name());
		return 1;
	}
	return 0;
}
