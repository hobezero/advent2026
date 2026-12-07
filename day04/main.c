#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_VECTOR_IMPL
#include "aoc/vector.h"

#define AOC_STRING_IMPL
#include "aoc/string.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// Data structures
// ---------------

// The Algorithm
// -------------

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day04 <input_file>\n", out);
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

	int c;
	while ((c = fgetc(input_file)) != EOF) {
	}

	fclose(input_file);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

