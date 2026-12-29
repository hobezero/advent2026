#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AOC_PANIC_IMPL
#define AOC_VECTOR_IMPL
#include "aoc/panic.h"
#include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// Vector
// ------

// The Algorithm
// -------------

typedef struct {
	int id;
	size_t frequency;
} Frequency;

DECLARE_VECTOR_TYPE(VectorInt, int)
DEFINE_VECTOR_TYPE(VectorInt, int)

DECLARE_VECTOR_TYPE(VectorFreq, Frequency)
DEFINE_VECTOR_TYPE(VectorFreq, Frequency)

#define SOLUTION_SIZE 3

typedef struct {
	Frequency top[SOLUTION_SIZE];
	Frequency bottom[SOLUTION_SIZE];
	long long top_product;
	long long bottom_product;
} Solution;

Solution solve(const VectorInt* ids) {
	VectorFreq freqs = VectorFreq_new();

	for (ptrdiff_t i = 0; i < VectorInt_size(ids); ++i) {
		int curr_id = *VectorInt_c_at(ids, i);
		// Very naive algo, O(n^2)
		bool found = false;
		for (ptrdiff_t fi = 0; fi < VectorFreq_size(&freqs); ++fi) {
			if (VectorFreq_c_at(&freqs, fi)->id == curr_id) {
				++(VectorFreq_at(&freqs, fi)->frequency);
				found = true;
				break;
			}
		}
		if (!found) {
			VectorFreq_push(&freqs, (Frequency){.id = curr_id, .frequency = 1});
		}
	}

	assert(VectorFreq_size(&freqs) <= VectorInt_size(ids));

	Solution solution = {0};
	for (ptrdiff_t i = 0; i < VectorFreq_size(&freqs); ++i) {
		int id = VectorFreq_c_at(&freqs, i)->id;
		size_t freq = VectorFreq_c_at(&freqs, i)->frequency;
		if (freq == 0) { // Can this ever happen?
			continue;
		}

		// Insertion sort, but with only three elements
		// Most common ids
		if (freq > solution.top[2].frequency) {
			if (freq > solution.top[1].frequency) {
				if (freq > solution.top[0].frequency) {
					solution.top[2] = solution.top[1];
					solution.top[1] = solution.top[0];
					solution.top[0] = (Frequency){.id = id, .frequency = freq};
				}
				else {
					solution.top[2] = solution.top[1];
					solution.top[1] = (Frequency){.id = id, .frequency = freq};
				}
			}
			else {
				solution.top[2] = (Frequency){.id = id, .frequency = freq};
			}
		}

		// Least common ids
		if (freq < solution.bottom[2].frequency || solution.bottom[2].frequency == 0) {
			if (freq < solution.bottom[1].frequency || solution.bottom[1].frequency == 0) {
				if (freq < solution.bottom[0].frequency || solution.bottom[0].frequency == 0) {
					solution.bottom[2] = solution.bottom[1];
					solution.bottom[1] = solution.bottom[0];
					solution.bottom[0] = (Frequency){.id = id, .frequency = freq};
				}
				else {
					solution.bottom[2] = solution.bottom[1];
					solution.bottom[1] = (Frequency){.id = id, .frequency = freq};
				}
			}
			else {
				solution.bottom[2] = (Frequency){.id = id, .frequency = freq};
			}
		}
	}

	solution.top_product
		= solution.top[0].id
		* solution.top[1].id
		* solution.top[2].id;

	solution.bottom_product
		= solution.bottom[0].id
		* solution.bottom[1].id
		* solution.bottom[2].id;

	VectorFreq_destroy(&freqs);
	return solution;
}

// CLI
// ---

void print_help(FILE* out) {
	fputs("Usage: day01 <input_file>\n", out);
}

int main(int argc, char* argv[]) {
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

	int num = 0;;
	VectorInt ids = VectorInt_new();
	while (fscanf(input_file, "%d", &num) == 1) {
		VectorInt_push(&ids, num);
	}
	// TODO: Check and report I/O errors

	Solution solution = solve(&ids);
	for (ptrdiff_t i = 0; i < SOLUTION_SIZE; ++i) {
		printf("Top #%td: %d (%zu)\n", i + 1, solution.top[i].id, solution.top[i].frequency);
	}
	printf("Top product: %lld\n", solution.top_product);
	for (ptrdiff_t i = 0; i < SOLUTION_SIZE; ++i) {
		printf("Bottom #%td: %d (%zu)\n", i + 1, solution.bottom[i].id,
			solution.bottom[i].frequency);
	}
	printf("Bottom product: %lld\n", solution.bottom_product);

#if AOC_ENABLE_DEBUG_LOGS
	printf("Read %td ids\n", VectorInt_size(&ids));
	if (VectorInt_size(&ids) > 0) {
		printf("First: %d, last: %d\n", *VectorInt_at(&ids, 0),
			*VectorInt_at(&ids, VectorInt_size(&ids) - 1));
	}
#endif

	VectorInt_destroy(&ids);
	fclose(input_file);
}

