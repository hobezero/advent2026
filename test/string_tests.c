#include "string_tests.h"

#include <stdio.h>

#define AOC_STRING_IMPL
#include "aoc/string.h"

TEST_CASE(test_string_new) {
	String str = String_new();

	CHECK(str.size == 0);
	CHECK(str.capacity == 0);
}

void run_string_tests(TestStats* stats) {
	printf(" -- Running string tests...\n");

	RUN_TEST_CASE(test_string_new);
}

