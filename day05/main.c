#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_PANIC_IMPL
#define AOC_STRING_IMPL
#define AOC_STRVIEW_IMPL
#define AOC_VECTOR_IMPL
#include "aoc/panic.h"
#include "aoc/string.h"
#include "aoc/strview.h"
#include "aoc/vector.h"

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// Data structures
// ---------------

typedef enum {
	Op_Append,
	Op_Mult,
	Op_Div,
	Op_Replace,
	Op_Oct,
	Op_Bksp,
} Operator;

typedef struct {
	Operator op;
	int arg1;
	int arg2;
} Button;

DECLARE_DEFINE_VECTOR_TYPE(Buttons, Button)

static
void print_button(const Button* button, FILE* out) {
	assert(button);
	switch (button->op) {
		case Op_Append: {
			fprintf(out, "APPEND %d\n", button->arg1);
			break;
		}
		case Op_Mult: {
			fprintf(out, "MULT %d\n", button->arg1);
			break;
		}
		case Op_Div: {
			fprintf(out, "DIV %d\n", button->arg1);
			break;
		}
		case Op_Replace: {
			fprintf(out, "REPLACE %d %d\n", button->arg1, button->arg2);
			break;
		}
		case Op_Oct: {
			fprintf(out, "OCT\n");
			break;
		}
		case Op_Bksp: {
			fprintf(out, "BKSP\n");
			break;
		}
	}
}

static
void print_buttons(const Button* buttons, ptrdiff_t size, FILE* out) {
	assert(buttons);
	for (ptrdiff_t i = 0; i < size; ++i) {
		print_button(buttons + i, out);
	}
}

/// @note Unhandled cases: underflow, overflow, negative numbers, non-base10 numbers, ...
/// @note The most naive (and slow) algorithm
static
bool parse_number(StrView str, ptrdiff_t* read_idx, int* result) {
	assert(read_idx);
	assert(result);

	*result = 0;
	for (*read_idx = 0; *read_idx < str.size; ++*read_idx) {
		const char c = str.data[*read_idx];
		if (c <= '0' || c >= '9') {
			break;
		}
		*result = *result * 10 + (c - '0');
	}

	if (*read_idx < 0)
		return false;
	return true;
}

static
bool parse_single_arg_command(StrView str, Operator op, Button* result, FILE* err) {
	result->op = op;
	if (str.size == 1) {
		if (err) {
			fprintf(err, "ERROR: while parsing %.*s: missing argument\n",
				(int)str.size, str.data);
		}
		return false;
	}

	ptrdiff_t read_idx = 0;
	if (!parse_number((StrView){str.data + 1, str.size - 1}, &read_idx, &result->arg1)) {
		if (err) {
			fprintf(err, "ERROR: while parsing %.*s: failed to parse argument\n",
				(int)str.size, str.data);
		}
		return false;
	}
	return true;
}

static
bool parse_button(StrView str, Button* result, FILE* err) {
	assert(result);

	if (str.size == 0) {
		if (err)
			fprintf(err, "ERROR: Empty button string\n");
		return false;
	}

	if (isdigit(str.data[0])) {
		// out->op = Op_Append;
		// Append or Replace

		ptrdiff_t read_idx = 0;
		if (!parse_number(str, &read_idx, &result->arg1)) {
			if (err) {
				fprintf(err, "ERROR: while parsing %.*s: failed to parse argument\n",
					(int)str.size, str.data);
			}
			return false;
		}
		if (read_idx == str.size) {
			result->op = Op_Append;
		}
		else if (str.data[read_idx] == '-') {
			if (++read_idx != str.size && str.data[read_idx] == '>') {
				++read_idx;
				if (!parse_number(StrView_substr(str, read_idx, -1), &read_idx, &result->arg2)) {
					if (err) {
						fprintf(err, "ERROR: while parsing %.*s: failed to parse argument\n",
							(int)str.size, str.data);
					}
					return false;
				}
				if (result->arg1 > 10 || result->arg2 > 10) {
					if (err) {
						fprintf(err, "ERROR: while parsing %.*s: REPLACE arguments must be"
							" digits\n", (int)str.size, str.data);
					}
					return false;
				}
				result->op = Op_Replace;
			}
			else {
				if (err) {
					fprintf(err, "ERROR: Incorrect syntax when parsing %.*s\n", (int)str.size,
						str.data);
				}
				return false;
			}
		}
	}
	else if (str.data[0] == '*') {
		if (!parse_single_arg_command(str, Op_Mult, result, err))
			return false;
	}
	else if (str.data[0] == '/') {
		if (!parse_single_arg_command(str, Op_Div, result, err))
			return false;
	}
	else if (str.data[0] == 'o') {
		if (StrView_eq(str, StrView_from_str("oct"))) {
			result->op = Op_Oct;
		}
		else {
			if (err)
				fprintf(err, "ERROR: Unknown command %.*s\n", (int)str.size, str.data);
			return false;
		}
	}
	else if (str.data[0] == 'b') {
		if (StrView_eq(str, StrView_from_str("bksp"))) {
			result->op = Op_Bksp;
		}
		else {
			if (err)
				fprintf(err, "ERROR: Unknown command %.*s\n", (int)str.size, str.data);
			return false;
		}
	}
	else {
		if (err)
			fprintf(err, "ERROR: Unknown command %.*s\n", (int)str.size, str.data);
		return false;
	}

	return true;
}

static
bool parse_scheme(FILE* in, Buttons* out, FILE* err) {
	bool ok = true;

	String buffer = String_new();

	int ci;
	bool reading_button = false;
	for(int idx = 0; (ci = fgetc(in)) != EOF; ++idx) {
		if (isspace(ci))
			continue;
		const char c = (char)ci;
		if (c == '[') {
			if (reading_button) {
				ok = false;
				if (err)
					fprintf(err, "ERROR: Unexpected '[' at col %d\n", idx);
				goto cleanup;
			}
			reading_button = true;
		}
		else if (c == ']') {
			if (!reading_button) {
				ok = false;
				if (err)
					fprintf(err, "ERROR: Unexpected ']' at col %d\n", idx);
				goto cleanup;
			}
			reading_button = false;
			// printf("Read string: %s\n", String_cdata(&buffer));
			// Buttons_push(&buttons,
			Button button = {0};
			if (!parse_button(String_make_view(&buffer), &button, err))
				goto cleanup;

			Buttons_push(out, button);
			String_clear(&buffer);
		}
		else {
			String_append_char(&buffer, c);
		}
	}

	if (ferror(in)) {
		fprintf(err, "ERROR: Failed to read input file\n");
		ok = false;
		goto cleanup;
	}

cleanup:
	String_destroy(&buffer);
	return ok;
}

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

	FILE* log = AOC_ENABLE_DEBUG_LOGS ? stdout : NULL;

	Buttons buttons = Buttons_new();
	if (!parse_scheme(input_file, &buttons, log)) {
		goto cleanup;
	}

	print_buttons(Buttons_cdata(&buttons), Buttons_size(&buttons), stdout);

cleanup:
	fclose(input_file);

	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

