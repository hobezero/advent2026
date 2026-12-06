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

// Data structures
// ---------------

DECLARE_DEFINE_VECTOR_TYPE(VectorChar, char)

typedef struct {
	VectorChar grid;
	size_t dim;
} Forest;

static
Forest forest_new(void) {
	return (Forest){.grid = VectorChar_new(), .dim = 0};
}

static
void forest_destroy(Forest* forest) {
	VectorChar_free(&forest->grid);
}

static
char forest_at(const Forest* forest, size_t row, size_t col) {
	assert(forest);
	return *VectorChar_at_c(&forest->grid, row * forest->dim + col);
}

static
void forest_print(const Forest* forest, FILE* out) {
	assert(forest);
	assert(forest->dim * forest->dim == VectorChar_size(&forest->grid));
	const char* data = VectorChar_cdata(&forest->grid);
	for (size_t row = 0; row < forest->dim; ++row) {
		fprintf(out, "%.*s\n", (int)forest->dim, data + row * forest->dim);
	}
	fputc('\n', out);
}

// The Algorithm
// -------------

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day01 <input_file>\n", out);
}

int main(int argc, char* argv[]) {
	bool ok = true;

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

	Forest forest = forest_new();
	bool is_first_line = true;
	size_t col = 0;
	size_t row = 0;
	int c;
	while ((c = fgetc(input_file)) != EOF) {
		switch (c) {
			case '#':
			case '.': {
				++col;
				VectorChar_push(&forest.grid, (char)c);
				break;
			}
			case '\n': {
				if (is_first_line) {
					is_first_line = false;
					forest.dim = col;
				}
				else if (col != 0 && col != forest.dim) {
					ok = false;
					fprintf(stderr, "ERROR: In row %zu expected %zu columns, got %zu\n", row + 1,
						forest.dim, col);
					goto cleanup;
				}
				col = 0;
				++row;
				break;
			}
			default:
				ok = false;
				fprintf(stderr, "ERROR: Unexpected character '%c'\n", c);
				goto cleanup;
		}
	}

	forest_print(&forest, stdout);

cleanup:
	fclose(input_file);
	forest_destroy(&forest);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

