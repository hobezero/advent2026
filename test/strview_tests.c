#include "strview_tests.h"

#define AOC_STRVIEW_IMPL
#include "aoc/strview.h"

TEST_CASE(test_strview_eq) {
	const char a_arr[] = "0123456789";
	const char b_arr[] = "0123456789";
	const char c_arr[] = "012345_789";
	const char d_arr[] = "0123456789abc";

	CHECK(StrView_eq(StrView_from_str(a_arr), StrView_from_str(a_arr)));
	CHECK(StrView_eq(StrView_from_str(a_arr), StrView_from_str(b_arr)));
	CHECK(!StrView_eq(StrView_from_str(a_arr), StrView_from_str(c_arr)));
	CHECK(!StrView_eq(StrView_from_str(a_arr), StrView_from_str(d_arr)));
}

TEST_CASE(test_strview_substr) {
	const char arr[] = "0123456789";
	const StrView s = StrView_from_str(arr);
	CHECK(StrView_eq(StrView_substr(s, 0, 1), StrView_from_str("0")));
	CHECK(StrView_eq(StrView_substr(s, 0, 0), (StrView){0}));
	CHECK(StrView_eq(StrView_substr(s, 3, 0), (StrView){0}));
	CHECK(StrView_eq(StrView_substr(s, 3, 2), StrView_from_str("34")));
	CHECK(StrView_eq(StrView_substr(s, 7, 3), StrView_from_str("789")));
	CHECK(StrView_eq(StrView_substr(s, 7, 5), StrView_from_str("789")));
	CHECK(StrView_eq(StrView_substr(s, 0, 10), StrView_from_str("0123456789")));
	CHECK(StrView_eq(StrView_substr(s, 0, 14), StrView_from_str("0123456789")));
}

void run_strview_tests(TestStats* stats) {
	RUN_TEST_CASE(test_strview_eq);
	RUN_TEST_CASE(test_strview_substr);
}
