#include "parse_tests.h"

#define AOC_PARSE_IMPL
#include "aoc/parse.h"

#define CHECK_U64(num_str, expected) { \
	uint64_t actual = 4242; \
	ptrdiff_t read_idx = -4200; \
	\
	REQUIRE(parse_u64(StrView_from_str(num_str), &read_idx, &actual)); \
	CHECK(actual == expected); \
	CHECK((size_t)read_idx == strlen(num_str)); \
}

TEST_CASE(test_parse_number) {
	CHECK_U64("0", 0);
	CHECK_U64("1", 1);
	CHECK_U64("12", 12);
	CHECK_U64("1234567", 1234567);
	CHECK_U64("18446744073709551615", UINT64_MAX);

cleanup:
	return;
}

void run_parse_tests(TestStats* stats) {
	RUN_TEST_CASE(test_parse_number);
}

