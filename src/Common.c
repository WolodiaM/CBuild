//! License: `GPL-3.0-or-later`.

#include "Common.h"
#if defined(CBUILD_API_POSIX) && !CBUILD_DETECT_HAS_program_invocation_short_name && !CBUILD_DETECT_HAS_getprogname
	extern const char* __progname;
#endif // CBUILD_API_POSIX && !HAS program_invocation_short_name and getprogname
CBUILDDEF const char* __cbuild_progname(void) {
	#if defined(CBUILD_API_POSIX)
		#if CBUILD_DETECT_HAS_program_invocation_short_name
			return program_invocation_short_name;
		#elif CBUILD_DETECT_HAS_getprogname
			return getprogname();
		#else
			return __progname;
		#endif // HAS program_invocation_short_name and getprogname
	#endif // CBUILD_API_*
}
CBUILDDEF void* __cbuild_memrchr(const void* s, int c, size_t n) {
	#if CBUILD_DETECT_HAS_memrchr
		return memrchr(s, c, n);
	#else
		char* chrptr = (char*)s;
		chrptr += n;
		do {
			chrptr--;
			if(*chrptr == c) {
				goto loop_end;
			}
		} while(chrptr > (char*)s);
		chrptr = NULL;
	loop_end:
		return chrptr;
	#endif // HAS memrchr
}
CBUILDDEF void* __cbuild_memmem(const void* haystack, size_t hsize,
	const void* needle, size_t nsize) {
	#if CBUILD_DETECT_HAS_memmem
		return memmem(haystack, hsize, needle, nsize);
	#else
		if (hsize < nsize) return NULL;
		const char* orig = haystack;
		const char* p = orig;
		size_t rem = hsize;
		while ((p = memchr(p, *(const char*)needle, rem)) != NULL) {
			size_t offset = (size_t)(p - orig);
			rem = hsize - offset;
			if (rem < nsize) return NULL;
			if (memcmp(needle, p, nsize) == 0) return (void*)p;
			p++;
			rem--;
		}
		return NULL;
	#endif // HAS memmem
}
CBUILDDEF void __cbuild_assert(const char* file, unsigned int line, const char* func,
	const char* expr, ...) {
	__CBUILD_PRINTF("%s: %s:%u: %s: Assertion \"%s\" failed with message:\n",
		__cbuild_progname(), file, line, func, expr);
	va_list args;
	va_start(args, expr);
	const char* fmt = va_arg(args, char*);
	__CBUILD_VPRINTF(fmt, args);
	va_end(args);
	__CBUILD_FLUSH();
	abort();
}
#if defined(CBUILD_API_POSIX)
	CBUILDDEF uint64_t cbuild_time_nanos(void) {
		struct timespec t;
		clock_gettime(CLOCK_MONOTONIC, &t);
		return (uint64_t)(CBUILD_NANOS_PER_SEC * t.tv_sec + t.tv_nsec);
	}
#endif // CBUILD_API_*
