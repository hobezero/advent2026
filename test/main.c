#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "parse_tests.h"
#include "string_tests.h"
#include "strview_tests.h"

int main(void) {
	TestStats stats = {0};

	run_parse_tests(&stats);
	run_string_tests(&stats);
	run_strview_tests(&stats);

	printf(" == Ran %d assertion(s): %d succeeded, %d failed\n", stats.assertions_total,
		stats.assertions_total - stats.assertions_failed, stats.assertions_failed);
	printf(" == Ran %d test case(s): %d succeeded, %d failed\n", stats.cases_total,
		stats.cases_total - stats.cases_failed, stats.cases_failed);
	printf(" == Testing: %s\n", stats.cases_failed == 0 ? "SUCCESS" : "FAILURE");

	return stats.cases_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

