#include "string_tests.h"

#include <stdio.h>

#define AOC_PANIC_IMPL
#define AOC_STRING_IMPL
#include "aoc/string.h"

TEST_CASE(test_string_new) {
	String str = String_new();

	CHECK(strcmp(String_data(&str), "") == 0);
	CHECK(str.size == 0);
	CHECK(str.capacity == 0);
}

TEST_CASE(test_string_from_str) {
	String str = String_from_str("abc");

	REQUIRE(str.size == 3);
	CHECK(str.capacity >= 3);
	CHECK(strcmp(String_data(&str), "abc") == 0);
	CHECK(strcmp(String_cdata(&str), "abc") == 0);

cleanup:
	String_destroy(&str);
}

TEST_CASE(test_string_from_range) {
	const char src[] = "12345678901234567890";
	String str = String_from_range(src + 2, 10);

	REQUIRE(str.size == 10);
	CHECK(str.capacity >= 10);
	CHECK(strcmp(String_data(&str), "3456789012") == 0);
	CHECK(strcmp(String_cdata(&str), "3456789012") == 0);

cleanup:
	String_destroy(&str);
}

TEST_CASE(test_string_assign_range) {
	String str = String_from_str("abc");

	{ // Lower size to bigger
		const char src1[] = "12345678901234567890";
		String_assign_range(&str, src1 + 2, 10);

		REQUIRE(str.size == 10);
		CHECK(str.capacity >= 10);
		CHECK(strcmp(String_data(&str), "3456789012") == 0);
		CHECK(strcmp(String_cdata(&str), "3456789012") == 0);
	}
	{ // Bigger size to lower
		const char src2[] = "zxcvbn";
		String_assign_range(&str, src2, 4);

		REQUIRE(str.size == 4);
		CHECK(str.capacity >= 4);
		CHECK(strcmp(String_data(&str), "zxcv") == 0);
		CHECK(strcmp(String_cdata(&str), "zxcv") == 0);
	}
	{ // Same size
		const char src3[] = "asdfgh";
		String_assign_range(&str, src3, 4);

		REQUIRE(str.size == 4);
		CHECK(str.capacity >= 4);
		CHECK(strcmp(String_data(&str), "asdf") == 0);
		CHECK(strcmp(String_cdata(&str), "asdf") == 0);
	}

cleanup:
	String_destroy(&str);
}

TEST_CASE(test_string_append_char) {
	String str = String_new();
	REQUIRE(str.size == 0);

	String_append_char(&str, '1');
	REQUIRE(str.size == 1);
	CHECK(str.capacity >= 1);
	CHECK(strcmp(String_data(&str), "1") == 0);

	String_append_char(&str, '2');
	REQUIRE(str.size == 2);
	CHECK(str.capacity >= 2);
	CHECK(strcmp(String_data(&str), "12") == 0);

	String_append_char(&str, '3');
	REQUIRE(str.size == 3);
	CHECK(str.capacity >= 3);
	CHECK(strcmp(String_data(&str), "123") == 0);

	String_append_char(&str, '4');
	REQUIRE(str.size == 4);
	CHECK(str.capacity >= 4);
	CHECK(strcmp(String_data(&str), "1234") == 0);

	String_append_char(&str, '5');
	String_append_char(&str, '6');
	String_append_char(&str, '7');

	String_append_char(&str, '8');
	REQUIRE(str.size == 8);
	CHECK(str.capacity >= 8);
	CHECK(strcmp(String_data(&str), "12345678") == 0);

	String_append_char(&str, '9');
	REQUIRE(str.size == 9);
	CHECK(str.capacity >= 9);
	CHECK(strcmp(String_data(&str), "123456789") == 0);

cleanup:
	String_destroy(&str);
}

TEST_CASE(test_string_append_string) {
#if 0 // WIP
	String str = String_new();
	REQUIRE(str.size == 0);

	String_append_string(&str, "1");
	REQUIRE(str.size == 1);
	CHECK(str.capacity >= 1);
	CHECK(strcmp(String_data(&str), "1") == 0);

	String_append_string(&str, "23");
	REQUIRE(str.size == 3);
	CHECK(str.capacity >= 3);
	CHECK(strcmp(String_data(&str), "123") == 0);

	String_append_string(&str, "23");
	REQUIRE(str.size == 3);
	CHECK(str.capacity >= 3);
	CHECK(strcmp(String_data(&str), "123") == 0);

	String_append_string(&str, "4");
	REQUIRE(str.size == 4);
	CHECK(str.capacity >= 4);
	CHECK(strcmp(String_data(&str), "1234") == 0);

	String_append_string(&str, "5678");
	REQUIRE(str.size == 8);
	CHECK(str.capacity >= 8);
	CHECK(strcmp(String_data(&str), "12345678") == 0);

	String_append_char(&str, "90123");
	REQUIRE(str.size == 13);
	CHECK(str.capacity >= 13);
	CHECK(strcmp(String_data(&str), "1234567890123") == 0);

cleanup:
	String_destroy(&str);
#endif
}

TEST_CASE(test_string_remove_any_of) {
	const char pattern[] = "^_$&";

	{
		String str = String_from_str("^12__$3$$$$$^^^&&456$78$_");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "12345678") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("1234");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "1234") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("1");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "1") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("&&^_");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("&");
		String_remove_any_of(&str, pattern);
		CHECK(strcmp(String_data(&str), "") == 0);
		String_destroy(&str);
	}
	{
		String str = String_from_str("12345");
		String_remove_any_of(&str, "");
		CHECK(strcmp(String_data(&str), "12345") == 0);
		String_destroy(&str);
	}
}

void run_string_tests(TestStats* stats) {
	RUN_TEST_CASE(test_string_new);
	RUN_TEST_CASE(test_string_from_str);
	RUN_TEST_CASE(test_string_from_range);
	RUN_TEST_CASE(test_string_append_char);
	RUN_TEST_CASE(test_string_append_string);
	RUN_TEST_CASE(test_string_assign_range);
	RUN_TEST_CASE(test_string_remove_any_of);
}

