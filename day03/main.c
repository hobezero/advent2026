#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_VECTOR_IMPL
#include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// The Algorithm
// -------------

DECLARE_VECTOR_TYPE(VectorChar, char)
DEFINE_VECTOR_TYPE(VectorChar, char)

typedef struct {
	VectorChar data;
	size_t dim;
} Forest;

static
char forest_at(const Forest* forest, size_t row, size_t col) {
	assert(forest);
	return VectorChar_at(forest->data, row * dim + col);
}

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day01 <input_file>\n", out);
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		print_help(stderr);
		return EXIT_FAILURE;
	}

	const char* input_path = argv[1];
	printf("Input: %s\n", input_path);

	FILE* input_file = fopen(input_path, "r");
	if (!input_file) {
		fprintf(stderr, "ERROR: Failed to open input file '%s'\n", input_path);
		return EXIT_FAILURE;
	}

	bool ok = true;

cleanup:
	fclose(input_file);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

