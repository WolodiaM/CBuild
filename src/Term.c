//! License: `GPL-3.0-or-later`.

#include "FlagParse.h"
bool cbuild_term_has_color(void) {
	if (cbuild_flag_get_flag("no-color")) return false;
	if (cbuild_flag_get_flag("color")) return true;
	const char* nocolor_env = getenv("NO_COLOR");
	if (nocolor_env && nocolor_env[0] != '\0') return false;
	if (isatty(STDOUT_FILENO) == 0) return false;
	// TODO: Probably here we should check for $TERM. But it is a mess and I does
	// not want to just check for presence of xterm. So, I need to parse termcap,
	// and it is more complex than I want to write here now.
	// This function gives pretty good estimate anyway, assuming vt100-compatible
	// terminals are a norm now.
	// Primarily I want this function to resolve all color-related flags and env
	// variables and their priorities.
	return true;
}
