#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef ENABLE_DEBUG_LOGS
#	define ENABLE_DEBUG_LOGS 0
#endif

// Vector
// ------

typedef struct {
	int* data;
	size_t size;
	size_t capacity;
} Vector;

Vector vector_new(void) {
	return (Vector){.data = NULL, .size = 0, .capacity = 0};
}

void vector_free(Vector* self) {
	assert(self);

	free(self->data);
}

bool vector_push(Vector* self, int value) {
	assert(self);
	assert(self->capacity >= self->size);

	if (self->size == self->capacity) {
		size_t new_cap = self->capacity == 0 ? 4 : 2 * self->capacity;
		
		int* new_data = (int*)malloc(sizeof(int) * new_cap);
		if (!new_data) {
			fprintf(stderr, "Vector: failed to grow storage from %zu to %zu elements\n",
				self->capacity, new_cap);
			return false;
		}
		if (self->size > 0) {
			memcpy(new_data, self->data, sizeof(int) * self->size);
		}

#if ENABLE_DEBUG_LOGS
		printf("Vector: growing from %zu to %zu elements, current size = %zu\n", self->capacity,
			new_cap, self->size);
#endif
		free(self->data);
		self->data = new_data;
		self->capacity = new_cap;
	}

	self->data[self->size++] = value;
	return true;
}

int vector_at(Vector* self, size_t idx) {
	assert(self);
	assert(idx < self->size);

	return self->data[idx];
}

// Algorithm
// ---------

//
void print_help(FILE* out) {
	fputs("Usage: day1 <input_file>\n", out);
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		print_help(stderr);
		return 2;
	}

	const char* input_path = argv[1];
	printf("Input: %s\n", input_path);

	FILE* input_file = fopen(input_path, "r");
	if (!input_file) {
		fprintf(stderr, "Failed to open input file '%s'\n", input_path);
	}

	int num = 0;;
	Vector nums = vector_new();
	while (fscanf(input_file, "%d", &num) == 1) {
		vector_push(&nums, num);
	}
	printf("Read %zu numbers\n", nums.size);
	if (nums.size > 0) {
		printf("First: %d, last: %d\n",
			vector_at(&nums, 0), vector_at(&nums, nums.size - 1));
	}

	vector_free(&nums);
	fclose(input_file);
}

