int main(void) {
	#define TCASE(val_, left_, res_) \
		{.val = cbuild_sv_from_lit(val_), .left = cbuild_sv_from_lit(left_), .res = res_}
	struct {
		cbuild_sv_t val;
		cbuild_sv_t left;
		int64_t res;
	} parse_int_cases[] = {
		TCASE("", "", 0),
		TCASE("0", "", 0),
		TCASE("678", "", 678),
		TCASE("0xaB6", "", 0xaB6),
		TCASE("0Xfd", "", 0xfd),
		TCASE("0b101", "", 0b101),
		TCASE("0o34", "", 0o34),
		TCASE("0O76", "", 0o76),
		TCASE("+2", "", 2),
		TCASE("-80", "", -80),
		TCASE("0xp", "xp", 0),
		TCASE("80abc", "abc", 80),
		TCASE("foo", "foo", 0),
		TCASE("+foo", "+foo", 0),
		TCASE("+0xff", "", 0xFF),
		TCASE("-0xabc", "", -0xabc),
		TCASE("-", "-", 0),
		TCASE("+0x", "x", 0),
		TCASE("+0v", "v", 0),
	};
	for (size_t i = 0; i < cbuild_arr_len(parse_int_cases); i++) {
		cbuild_sv_t val = parse_int_cases[i].val;
		int64_t res = cbuild_sv_chop_int(&val);
		fflush(stdout);
		TEST_ASSERT_EQ(cbuild_sv_cmp(val, parse_int_cases[i].left), 0,
			"cbuild_parse_int: wrong part left"TEST_EXPECT_RMSG(CBuildSVFmt),
			CBuildSVArg(parse_int_cases[i].left), CBuildSVArg(val));
		TEST_ASSERT_EQ(res, parse_int_cases[i].res,
			"cbuild_parse_int: wrong part chopped and parsed"TEST_EXPECT_RMSG("%"PRIi64),
			parse_int_cases[i].res, res);
	}
	#undef TCASE
	return 0;
}
