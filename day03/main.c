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
	assert(row < forest->dim);
	assert(col < forest->dim);
	return *VectorChar_at_c(&forest->grid, row * forest->dim + col);
}

#if AOC_ENABLE_DEBUG_LOGS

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

#endif

#define SYM_TREE '#'
#define SYM_GROUND '.'

// The Algorithm
// -------------

static
int count_aligned_squares_from(const Forest* forest, size_t row, size_t col, FILE* log) {
	if (forest_at(forest, row, col) != SYM_TREE)
		return 0;

	if (log)
		fprintf(log, "Tree at (%zu, %zu)\n", row, col);

	int count = 0;
	for (size_t size = 1; col + size < forest->dim; ++size) {
		// Check top right first
		if (forest_at(forest, row, col + size) != SYM_TREE)
			continue;

		if (log)
			fprintf(log, "Top right at (%zu, %zu), candidate size %zu...\n", row, col + size, size);

		// Check two bottom corners
		if (row + size >= forest->dim || col + size >= forest->dim)
			continue;

		if (log) {
			fprintf(log, "Checking (%zu, %zu) and (%zu, %zu)...\n", row + size, col, row + size,
				col + size);
		}

		const char bottom_left = forest_at(forest, row + size, col);
		const char bottom_right = forest_at(forest, row + size, col + size);
		if (bottom_left == SYM_TREE && bottom_right == SYM_TREE) {
			++count;
			if (log)
				fprintf(log, "Found square at (%zu, %zu), size %zu\n", row, col, size);
		}
	}
	if (log)
		fputc('\n', log);
	
	return count;
}

static
int count_free_squares_from(const Forest* forest, size_t row, size_t col, FILE* log) {
	if (forest_at(forest, row, col) != SYM_TREE)
		return 0;

	if (log)
		fprintf(log, "Tree at (%zu, %zu)\n", row, col);

	int count = 0;
	for (size_t size = 1; col + size < forest->dim; ++size) {
		// Check top right first
		if (forest_at(forest, row, col + size) != SYM_TREE)
			continue;

		if (log)
			fprintf(log, "Top right at (%zu, %zu), candidate size %zu...\n", row, col + size, size);

		// Check two bottom corners
		if (row + size >= forest->dim || col + size >= forest->dim)
			continue;

		if (log) {
			fprintf(log, "Checking (%zu, %zu) and (%zu, %zu)...\n", row + size, col, row + size,
				col + size);
		}

		const char bottom_left = forest_at(forest, row + size, col);
		const char bottom_right = forest_at(forest, row + size, col + size);
		if (bottom_left == SYM_TREE && bottom_right == SYM_TREE) {
			++count;
			if (log)
				fprintf(log, "Found square at (%zu, %zu), size %zu\n", row, col, size);
		}
	}
	if (log)
		fputc('\n', log);
	
	return count;
}

static
int count_aligned_squares(const Forest* forest, FILE* log) {
	assert(forest);

	int count = 0;
	for (size_t row = 0; row < forest->dim; ++row) {
		for (size_t col = 0; col < forest->dim; ++col) {
			count += count_aligned_squares_from(forest, row, col, log);
		}
	}

	return count;
}

static
int count_free_squares(const Forest* forest, FILE* log) {
	assert(forest);

	int count = 0;
	for (size_t row = 0; row < forest->dim; ++row) {
		for (size_t col = 0; col < forest->dim; ++col) {
			count += count_free_squares_from(forest, row, col, log);
		}
	}

	return count;
}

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
			case SYM_TREE:
			case SYM_GROUND: {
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

#if AOC_ENABLE_DEBUG_LOGS
	printf("Input forest:\n");
	forest_print(&forest, stdout);
#endif
	FILE* log = AOC_ENABLE_DEBUG_LOGS ? stdout : NULL;
	printf("Grid-aligned squares: %d\n", count_aligned_squares(&forest, log));
	printf("Free squares: %d\n", count_free_squares(&forest, log));

cleanup:
	fclose(input_file);
	forest_destroy(&forest);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

