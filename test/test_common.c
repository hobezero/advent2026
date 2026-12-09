#include "test_common.h"

#include <assert.h>
#include <stdio.h>

CaseResult case_result_new(void) {
	return (CaseResult){
		.ok = true,
		.assertions_total = 0,
		.assertions_failed = 0,
	};
}

void test_stats_merge_in(TestStats* stats, const CaseResult* case_result) {
	assert(stats);
	assert(case_result);

	++stats->cases_total;
	if (case_result->assertions_failed != 0)
		++stats->cases_failed;

	stats->assertions_total += case_result->assertions_total;
	stats->assertions_failed += case_result->assertions_failed;
}

void handle_test_assertion_failure(const AssertionResult* result) {
	assert(result);
	printf("    ERROR: Test assertion '%s' failed at %s:%d\n", result->expr_str, result->file,
		result->line);
	fflush(stdout);
}

