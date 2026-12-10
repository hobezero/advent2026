#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_PANIC_IMPL
#define AOC_STRING_IMPL
#define AOC_VECTOR_IMPL
#include "aoc/panic.h"
#include "aoc/string.h"
#include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// Data structures
// ---------------

DECLARE_DEFINE_VECTOR_TYPE(VectorChar, char)

typedef struct {
	VectorChar grid;
	ptrdiff_t dim;
} Forest;

typedef struct {
	ptrdiff_t row;
	ptrdiff_t col;
} Pos;

static
Forest forest_new(void) {
	return (Forest){.grid = VectorChar_new(), .dim = 0};
}

static
void forest_destroy(Forest* forest) {
	VectorChar_free(&forest->grid);
}

static
bool forest_in_bounds(const Forest* forest, Pos pos) {
	assert(forest);
	return pos.row >= 0 && pos.row < forest->dim
		&& pos.col >= 0 && pos.col < forest->dim;
}

static
ptrdiff_t forest_pos_to_idx(const Forest* forest, Pos pos) {
	assert(forest);
	assert(forest_in_bounds(forest, pos));
	return (pos.row * forest->dim + pos.col);
}

static
Pos forest_idx_to_pos(const Forest* forest, ptrdiff_t idx) {
	assert(forest);
	return (Pos){
		.row = idx / forest->dim,
		.col = idx % forest->dim,
	};
}

static
char forest_at(const Forest* forest, ptrdiff_t row, ptrdiff_t col) {
	assert(forest);
	assert(row < forest->dim);
	assert(col < forest->dim);
	return *VectorChar_c_at(&forest->grid, row * forest->dim + col);
}

static
char forest_at_pos(const Forest* forest, Pos pos) {
	assert(forest);
	assert(forest_in_bounds(forest, pos));
	return *VectorChar_c_at(&forest->grid, forest_pos_to_idx(forest, pos));
}

#if AOC_ENABLE_DEBUG_LOGS

static
void forest_print(const Forest* forest, FILE* out) {
	assert(forest);
	assert(forest->dim * forest->dim == VectorChar_size(&forest->grid));
	const char* data = VectorChar_cdata(&forest->grid);
	for (ptrdiff_t row = 0; row < forest->dim; ++row) {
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
int count_aligned_squares_from(const Forest* forest, ptrdiff_t row, ptrdiff_t col, FILE* log) {
	if (forest_at(forest, row, col) != SYM_TREE)
		return 0;

	if (log)
		fprintf(log, "Tree at (%td, %td)\n", row, col);

	int count = 0;
	for (ptrdiff_t size = 1; col + size < forest->dim; ++size) {
		// Check top right first
		if (forest_at(forest, row, col + size) != SYM_TREE)
			continue;

		if (log)
			fprintf(log, "Top right at (%td, %td), candidate size %td...\n", row, col + size, size);

		// Check two bottom corners
		if (row + size >= forest->dim || col + size >= forest->dim)
			continue;

		if (log) {
			fprintf(log, "Checking (%td, %td) and (%td, %td)...\n", row + size, col, row + size,
				col + size);
		}

		const char bottom_left = forest_at(forest, row + size, col);
		const char bottom_right = forest_at(forest, row + size, col + size);
		if (bottom_left == SYM_TREE && bottom_right == SYM_TREE) {
			++count;
			if (log)
				fprintf(log, "Found square at (%td, %td), size %td\n", row, col, size);
		}
	}
	if (log)
		fputc('\n', log);
	
	return count;
}

static
int count_free_squares_from(const Forest* forest, Pos c1, FILE* log) {
	if (forest_at_pos(forest, c1) != SYM_TREE)
		return 0;

	if (log)
		fprintf(log, "Tree at (%td, %td)\n", c1.row, c1.col);

	int count = 0;
	
	for (ptrdiff_t idx = forest_pos_to_idx(forest, c1) + 1;
		idx < VectorChar_size(&forest->grid);
		++idx
	) {
		if (*VectorChar_c_at(&forest->grid, idx) != SYM_TREE)
			continue;
		
		const Pos c2 = forest_idx_to_pos(forest, idx);
		// c2.row == c1.row + offset_y
		// c2.col == c1.col + offset_x

		const ptrdiff_t offset_y = c2.row - c1.row; // NOTE: non-negative
		const ptrdiff_t offset_x = c2.col - c1.col; // NOTE: positive, negative, or zero

		if (log) {
			fprintf(log, "Tree #2 at (%td, %td), candidate offsets %td, %td...\n", c2.row, c2.col,
				offset_y, offset_x);
		}

		// Check other two corners. If t1 and t2 are the basis, t3 and t4 could be either up or down
		const Pos c3 = c2.col <= c1.col
			? (Pos){.row = c1.row - offset_x, .col = c1.col + offset_y} // c3 is to the right
			: (Pos){.row = c1.row + offset_x, .col = c1.col - offset_y} // c3 is to the left
		;
		const Pos c4 = c2.col <= c1.col
			? (Pos){.row = c2.row - offset_x, .col = c2.col + offset_y} // c4 is to the right
			: (Pos){.row = c2.row + offset_x, .col = c2.col - offset_y} // c4 is to the left
		;

		if (log) {
			fprintf(log, "Checking (%td, %td) and (%td, %td)...\n", c3.row, c3.col, c4.row, c4.col);
		}

		if (!forest_in_bounds(forest, c3) || !forest_in_bounds(forest, c4)) {
			if (log)
				fprintf(log, "Check failed: out of bounds\n");
			continue;
		}
		if (forest_pos_to_idx(forest, c3) < idx || forest_pos_to_idx(forest, c4) < idx) {
			if (log)
				fprintf(log, "Check failed: checked before already\n");
			continue;
		}

		const char c3_value = forest_at_pos(forest, c3);
		const char c4_value = forest_at_pos(forest, c4);
		if (log) {
			fprintf(log, "In bounds! c3 = '%c', c4 = '%c'\n", c3_value, c4_value);
		}
		if (c3_value == SYM_TREE && c4_value == SYM_TREE) {
			++count;
			if (log) {
				fprintf(log, "Found square at (%td, %td), offsets %td, %td\n", c1.row, c1.col,
					offset_y, offset_x);
			}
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
	for (ptrdiff_t row = 0; row < forest->dim; ++row) {
		for (ptrdiff_t col = 0; col < forest->dim; ++col) {
			count += count_aligned_squares_from(forest, row, col, log);
		}
	}

	return count;
}

static
int count_free_squares(const Forest* forest, FILE* log) {
	assert(forest);

	int count = 0;
	for (ptrdiff_t row = 0; row < forest->dim; ++row) {
		for (ptrdiff_t col = 0; col < forest->dim; ++col) {
			count += count_free_squares_from(forest, (Pos){row, col}, log);
		}
	}
	return count;
}

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day03 <input_file>\n", out);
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
	Pos pos = {0};
	int c;
	while ((c = fgetc(input_file)) != EOF) {
		switch (c) {
			case SYM_TREE:
			case SYM_GROUND: {
				++pos.col;
				VectorChar_push(&forest.grid, (char)c);
				break;
			}
			case '\n': {
				if (is_first_line) {
					is_first_line = false;
					forest.dim = pos.col;
				}
				else if (pos.col != 0 && pos.col != forest.dim) {
					ok = false;
					fprintf(stderr, "ERROR: In row %td expected %td columns, got %td\n",
						pos.row + 1, forest.dim, pos.col);
					goto cleanup;
				}
				pos.col = 0;
				++pos.row;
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

