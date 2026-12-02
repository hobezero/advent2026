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
	void* data;
	size_t size;
	size_t capacity;
} InternalVector;

bool internal_vector_ensure_cap(InternalVector* self, size_t elem_size, size_t requested_cap) {
	assert(self);
	assert(self->capacity >= self->size);

	if (requested_cap <= self->capacity) {
		return true;
	}

	const size_t natural_cap = self->capacity == 0 ? 4 : self->capacity / 2 * 3;
	const size_t new_cap = natural_cap > requested_cap ? natural_cap : requested_cap;
	
	void* const new_data = malloc(elem_size * new_cap);
	if (!new_data) {
		fprintf(stderr, "Vector: failed to grow storage from %zu to %zu elements\n",
			self->capacity, new_cap);
		return false;
	}
	if (self->size > 0) {
		memcpy(new_data, self->data, elem_size * self->size);
	}

#if ENABLE_DEBUG_LOGS
	printf("Vector: growing from %zu to %zu elements, current size = %zu\n", self->capacity,
		new_cap, self->size);
#endif
	free(self->data);
	self->data = new_data;
	self->capacity = new_cap;
	return true;
}

#define DECLARE_VECTOR_TYPE(name, elem_type) \
	typedef struct { \
		InternalVector impl; \
	} name; \
	\
	name name##_new(void) { \
		return (name){.impl = (InternalVector){.data = NULL, .size = 0, .capacity = 0}}; \
	} \
	\
	void name##_free(name* self) { \
		assert(self); \
	\
		free(self->impl.data); \
	} \
	\
	size_t name##_size(const name* self) { \
		return self->impl.size; \
	} \
	\
	size_t name##_capacity(const name* self) { \
		return self->impl.capacity; \
	} \
	\
	const elem_type* name##_at_c(const name* self, size_t idx) { \
		assert(self); \
		assert(idx < self->impl.size); \
		elem_type* elems = (elem_type*)self->impl.data; \
		return &elems[idx]; \
	} \
	\
	elem_type* name##_at(name* self, size_t idx) { \
		assert(self); \
		assert(idx < self->impl.size); \
		elem_type* elems = (elem_type*)self->impl.data; \
		return &elems[idx]; \
	} \
	\
	bool name##_push(name* self, elem_type value) { \
		if (!internal_vector_ensure_cap(&self->impl, sizeof(elem_type), self->impl.size + 1)) \
			return false; \
		elem_type* elems = (elem_type*)self->impl.data; \
		elems[self->impl.size++] = value; \
		return true; \
	}

// The Algorithm
// -------------

DECLARE_VECTOR_TYPE(VectorInt, int)

typedef struct {
	int top_ids[3];
} Solution;

// Solution solve(const VectorInt* numbers) {
// 	return 
// }

// CLI
// ---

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
	VectorInt nums = VectorInt_new();
	while (fscanf(input_file, "%d", &num) == 1) {
		VectorInt_push(&nums, num);
	}
	printf("Read %zu numbers\n", VectorInt_size(&nums));
	if (VectorInt_size(&nums) > 0) {
		printf("First: %d, last: %d\n",
			*VectorInt_at(&nums, 0), *VectorInt_at(&nums, VectorInt_size(&nums) - 1));
	}

	VectorInt_free(&nums);
	fclose(input_file);
}

