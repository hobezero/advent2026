#ifndef AOC_TEST_TEST_COMMON_H
#define AOC_TEST_TEST_COMMON_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
	int cases_total;
	int cases_failed;
	int assertions_total;
	int assertions_failed;
} TestStats;

typedef struct {
	bool ok;
	int assertions_total;
	int assertions_failed;
} CaseResult;

CaseResult case_result_new(void);

void test_stats_merge_in(TestStats* stats, const CaseResult* case_result);

typedef struct {
	const char* case_name;
	const char* file;
	int line;
	const char* expr_str;
} AssertionResult;

void handle_test_assertion_failure(const AssertionResult* result);

#define TEST_CASE(name) \
	void name(const char* internal_case_name, CaseResult* internal_case_result) \

#define RUN_TEST_CASE(name) \
	do { \
		printf(" -- Running " #name "...\n"); \
		CaseResult result = case_result_new(); \
		name(#name, &result); \
		test_stats_merge_in(stats, &result); \
	} while (false)

#define SUBCASE_ARGS const char* internal_case_name, CaseResult* internal_case_result

#define RUN_SUBCASE(name, ...) \
	name(internal_case_name, internal_case_result, __VA_ARGS__)

#define CHECK(expr) \
	do { \
		++internal_case_result->assertions_total; \
		if (!(expr)) { \
			++internal_case_result->assertions_failed; \
			handle_test_assertion_failure(&(AssertionResult) { \
				.case_name = internal_case_name, \
				.file = __FILE__, \
				.line = __LINE__, \
				.expr_str = #expr \
			}); \
		} \
	} while (false)

#define REQUIRE(expr) \
	do { \
		++internal_case_result->assertions_total; \
		if (!(expr)) { \
			++internal_case_result->assertions_failed; \
			handle_test_assertion_failure(&(AssertionResult) { \
				.case_name = internal_case_name, \
				.file = __FILE__, \
				.line = __LINE__, \
				.expr_str = #expr \
			}); \
			goto cleanup; \
		} \
	} while (false)

#endif // include guard
