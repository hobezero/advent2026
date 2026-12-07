#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef AOC_ENABLE_DEBUG_LOGS
#	define AOC_ENABLE_DEBUG_LOGS 0
#endif

// The Algorithm
// -------------

#define INST_COUNT 6

#if AOC_ENABLE_DEBUG_LOGS

static const char sequence[INST_COUNT] = {'r', 'o', 'y', 'g', 'b', 'v'};

#endif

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
int inst_to_idx(char instr) {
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

#if AOC_ENABLE_DEBUG_LOGS

static
char idx_to_inst(int idx) {
	if (idx < 0 || idx >= INST_COUNT)
		return '\0';
	return sequence[idx];
}

#endif

// Part 1
// ^^^^^^

typedef struct {
	int pos; // In the range [0, 5]
	size_t distance;
} Robot;

static
Robot robot_new(int starting_pos) {
	return (Robot){.pos = starting_pos, .distance = 0};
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
	size_t remaining_size = 0;
	for (size_t i = 0; i < INST_COUNT; ++i) {
		remaining_size += bag.count[i];
	}

	Robot robot = robot_new(starting_pos);

	// TODO: Optimize algo
	while (remaining_size > 0) {
		size_t best_jump = 0;
		int best_inst = -1;
		for (int i = 0; i < INST_COUNT; ++i) {
			if (bag.count[i] == 0)
				continue;
			size_t jump = lookup[robot.pos][i];
			if (best_inst == -1 || jump > best_jump) {
				best_inst = i;
				best_jump = jump;
			}
		}
		assert(best_inst != -1);
		--bag.count[best_inst];
		--remaining_size;
		robot.distance += best_jump;
		robot.pos = best_inst;
#if AOC_ENABLE_DEBUG_LOGS
		fputc(idx_to_inst(best_inst), stdout);
#endif
	}

#if AOC_ENABLE_DEBUG_LOGS
	fputc('\n', stdout);
#endif

	return robot.distance;
}

// CLI
// ---

static
void print_help(FILE* out) {
	fputs("Usage: day02 <input_file>\n", out);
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

	bool ok = true;
	Robot robot = robot_new(0);
	ProgramBag prog = {0};

	int c;
	while ((c = fgetc(input_file)) != EOF) {
		if (isspace(c))
			continue;
#if AOC_ENABLE_DEBUG_LOGS
		fputc(c, stdout);
#endif

		const int idx = inst_to_idx((char)c);;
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
#if AOC_ENABLE_DEBUG_LOGS
	fputc('\n', stdout);
#endif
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

