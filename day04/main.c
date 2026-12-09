#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_PANIC_IMPL
#include "aoc/panic.h"
#define AOC_STRING_IMPL
#include "aoc/string.h"
#define AOC_VECTOR_IMPL
#include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// The Algorithm
// -------------

void solve_barcode(const String* barcode, String* program) {
	if (barcode->size == 0) {
		String_clear(program);
	}
	// [0; split - 1] - template
	// [split; barcode->size - 1] - tail, repeated template
	for (ptrdiff_t split = 1; split <= barcode->size; ++split) {
		String_assign_range(program, String_cdata(barcode), split);

		ptrdiff_t j = split;
		for (; j < barcode->size; ++j) {
			const ptrdiff_t projected_idx = j % split;
			char* prog_ch = String_at(program, projected_idx);
			const char bar_ch = String_c_at(barcode, j);
			if (*prog_ch == '?') {
#if AOC_ENABLE_DEBUG_LOGS
				printf("Candidate %s refined: [%td] is '%c'\n", String_cdata(program),
					projected_idx, bar_ch);
#endif
				*prog_ch = bar_ch;
			}
			else if (*prog_ch != bar_ch && bar_ch != '?') {
#if AOC_ENABLE_DEBUG_LOGS
				printf("Candidate %s failed: [%td] (%c) != [%td] (%c)\n", String_cdata(program),
					projected_idx, *prog_ch, j, bar_ch);
#endif
				break;
			}
		}
		if (j == barcode->size)
			return;
	}
}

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

	ptrdiff_t total_instructions = 0;
	String barcode = String_new();
	String program = String_new();

	while (String_read_line(&barcode, input_file) == IoStatus_Ok) {
#if AOC_ENABLE_DEBUG_LOGS
		printf("\n%s\n", String_cdata(&barcode));
#endif
		solve_barcode(&barcode, &program);
		total_instructions += program.size;

#if AOC_ENABLE_DEBUG_LOGS
		printf("%s\n", String_cdata(&program));
#endif

		String_clear(&barcode);
	}

	printf("\nInstructions required (unmerged): %td\n", total_instructions);

	String_destroy(&barcode);
	String_destroy(&program);
	fclose(input_file);

	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

