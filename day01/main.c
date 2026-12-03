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
		self->impl.data = NULL; \
		self->impl.size = 0; \
		self->impl.capacity = 0; \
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

typedef struct {
	int id;
	size_t frequency;
} Frequency;

DECLARE_VECTOR_TYPE(VectorInt, int)
DECLARE_VECTOR_TYPE(VectorFreq, Frequency)

typedef struct {
	Frequency top[3];
	Frequency bottom[3];
	size_t top_product;
	size_t bottom_product;
} Solution;

Solution solve(const VectorInt* ids) {
	VectorFreq freqs = VectorFreq_new();

	for (size_t i = 0; i < VectorInt_size(ids); ++i) {
		int curr_id = *VectorInt_at_c(ids, i);
		// Very naive algo, O(n^2)
		bool found = false;
		for (size_t fi = 0; fi < VectorFreq_size(&freqs); ++fi) {
			if (VectorFreq_at_c(&freqs, fi)->id == curr_id) {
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
	for (size_t i = 0; i < VectorFreq_size(&freqs); ++i) {
		int id = VectorFreq_at_c(&freqs, i)->id;
		size_t freq = VectorFreq_at_c(&freqs, i)->frequency;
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

	VectorFreq_free(&freqs);
	return solution;
}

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
		return 2;
	}

	int num = 0;;
	VectorInt ids = VectorInt_new();
	while (fscanf(input_file, "%d", &num) == 1) {
		VectorInt_push(&ids, num);
	}

	Solution solution = solve(&ids);
	for (size_t i = 0; i < sizeof(solution.top) / sizeof(solution.top[0]); ++i) {
		printf("Top #%zu: %d (%zu)\n", i + 1, solution.top[i].id, solution.top[i].frequency);
	}
	printf("Top product: %zu\n", solution.top_product);
	for (size_t i = 0; i < sizeof(solution.bottom) / sizeof(solution.bottom[0]); ++i) {
		printf("Bottom #%zu: %d (%zu)\n", i + 1, solution.bottom[i].id, solution.bottom[i].frequency);
	}
	printf("Bottom product: %zu\n", solution.bottom_product);

#if ENABLE_DEBUG_LOGS
	printf("Read %zu ids\n", VectorInt_size(&ids));
	if (VectorInt_size(&ids) > 0) {
		printf("First: %d, last: %d\n",
			*VectorInt_at(&ids, 0), *VectorInt_at(&ids, VectorInt_size(&ids) - 1));
	}
#endif

	VectorInt_free(&ids);
	fclose(input_file);
}

