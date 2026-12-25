#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// #define AOC_PANIC_IMPL
// #define AOC_STRING_IMPL
// #define AOC_STRVIEW_IMPL
// #define AOC_VECTOR_IMPL
// #include "aoc/panic.h"
// #include "aoc/string.h"
// #include "aoc/strview.h"
// #include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// The Algorithm
// -------------

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day05 <input_file>\n", out);
}

int main(int argc, char* argv[]) {
	bool ok = true;

	if (argc != 2) {
		print_help(stderr);
		return EXIT_FAILURE;
	}

	const char* input_path = argv[1];
	printf("Input file: %s\n", input_path);

	FILE* input_file = fopen(input_path, "r");
	if (!input_file) {
		fprintf(stderr, "ERROR: Failed to open input file '%s'\n", input_path);
		return EXIT_FAILURE;
	}

	fclose(input_file);

	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

