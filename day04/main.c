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

int minimum_instructions(const char* str, ptrdiff_t size) {
	int count = (int)size;
#if AOC_ENABLE_DEBUG_LOGS
	printf("%s\n", str);
#endif
	
	return count;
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

	int solution = 0;
	String line = String_new();

	while (String_read_line(&line, input_file) == IoStatus_Ok) {
#if AOC_ENABLE_DEBUG_LOGS
		printf("\n%s\n", String_cdata(&line));
#endif
		solution += minimum_instructions(String_cdata(&line), line.size);

		String_clean(&line);
	}

	printf("\nInstructions required: %d\n", solution);

	String_destroy(&line);

	fclose(input_file);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

