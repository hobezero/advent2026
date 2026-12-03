#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The Algorithm
// -------------

// Waypoint sequence: "roygbv..."
static size_t lookup[6][6] = {
	{6, 1, 2, 3, 4, 5},
	{5, 6, 1, 2, 3, 4},
	{4, 5, 6, 1, 2, 3},
	{3, 4, 5, 6, 1, 2},
	{2, 3, 4, 5, 6, 1},
	{1, 2, 3, 4, 5, 6},
};

typedef struct {
	size_t distance;
	int pos; // In the range [0, 5]
} Robot;

Robot robot_new(void) {
	return (Robot){.distance = 0, .pos = 0};
}

bool robot_step_inst(Robot* robot, char instr, FILE* log) {
	assert(robot);

	int idx;
	switch (instr) {
		case 'r': idx = 0; break;
		case 'o': idx = 1; break;
		case 'y': idx = 2; break;
		case 'g': idx = 3; break;
		case 'b': idx = 4; break;
		case 'v': idx = 5; break;
		default: {
			if (log)
				fprintf(log, "ERROR: Unknown waypoint '%c'\n", instr);
			return false;
		}
	}
	robot->distance += lookup[robot->pos][idx];
	robot->pos = idx;
	return true;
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
	Robot robot = robot_new();

	int c;
	while ((c = fgetc(input_file)) != EOF) {
		if (isspace(c))
			continue;
		// fputc(c, stdout);
		if (!robot_step_inst(&robot, (char)c, stderr)) {
			ok = false;
			goto cleanup;
		}
	}
	if (ferror(input_file)) {
		fprintf(stderr, "ERROR: Failed to read input file\n");
		ok = false;
		goto cleanup;
	}
	printf("Distance travaled: %zu\n", robot.distance);

cleanup:
	fclose(input_file);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

