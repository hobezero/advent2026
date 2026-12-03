#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The Algorithm
// -------------

#define INST_COUNT 6

// Waypoint sequence: "roygbv..."
static size_t lookup[INST_COUNT][INST_COUNT] = {
	{6, 1, 2, 3, 4, 5},
	{5, 6, 1, 2, 3, 4},
	{4, 5, 6, 1, 2, 3},
	{3, 4, 5, 6, 1, 2},
	{2, 3, 4, 5, 6, 1},
	{1, 2, 3, 4, 5, 6},
};

static
int map_instruction(char instr) {
	switch (instr) {
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
		default: return -1;
	}
}

// Part 1
// ^^^^^^

typedef struct {
	size_t distance;
	int pos; // In the range [0, 5]
} Robot;

static
Robot robot_new(void) {
	return (Robot){.distance = 0, .pos = 0};
}

static
bool robot_step_inst(Robot* robot, int inst_idx) {
	assert(robot);

	robot->distance += lookup[robot->pos][inst_idx];
	robot->pos = inst_idx;
	return true;
}

// Part 2
// ^^^^^^

typedef struct {
	// Total counts of each instruction
	size_t count[INST_COUNT];
} ProgramBag;

static
size_t optimize_program(const ProgramBag* prog, int starting_pos) {
	assert(prog);

	ProgramBag bag = *prog;
	size_t prog_size = 0;
	for (size_t i = 0; i < INST_COUNT; ++i) {
		prog_size += bag.count[i];
	}

	return prog_size;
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
	ProgramBag prog = {0};

	int c;
	while ((c = fgetc(input_file)) != EOF) {
		if (isspace(c))
			continue;

		const int idx = map_instruction((char)c);;
		if (idx == -1) {
			fprintf(stderr, "ERROR: Unknown waypoint '%c'\n", idx);
			ok = false;
			goto cleanup;
		}

		if (!robot_step_inst(&robot, idx)) {
			ok = false;
			goto cleanup;
		}

		++prog.count[idx];
	}
	if (ferror(input_file)) {
		fprintf(stderr, "ERROR: Failed to read input file\n");
		ok = false;
		goto cleanup;
	}

	const size_t optimum_distance = optimize_program(&prog, 0);

	printf("Distance traveled: %zu\n", robot.distance);
	printf("Optimum distance: %zu\n", optimum_distance);

cleanup:
	fclose(input_file);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

