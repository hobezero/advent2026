#ifndef AOC_VECTOR_H
#define AOC_VECTOR_H

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef AOC_VECTOR_IMPL
#	define AOC_VECTOR_IMPL 0
#endif

typedef struct {
	void* data;
	ptrdiff_t size;
	ptrdiff_t capacity;
} InternalVector;

inline
bool internal_vector_ensure_cap(
	InternalVector* self,
	ptrdiff_t elem_size,
	ptrdiff_t requested_cap
) {
	assert(self);
	assert(self->capacity >= self->size);

	if (requested_cap <= self->capacity) {
		return true;
	}

	const ptrdiff_t natural_cap = self->capacity == 0 ? 4 : self->capacity / 2 * 3;
	const ptrdiff_t new_cap = natural_cap > requested_cap ? natural_cap : requested_cap;
	
#if AOC_ENABLE_DEBUG_LOGS
	printf("Vector: growing from %zu to %zu elements, current size = %zu\n", self->capacity,
		new_cap, self->size);
#endif
	// TODO: Replace malloc with realloc (forgot we are not in C++)
	void* const new_data = malloc((size_t)(elem_size * new_cap));
	if (!new_data) {
		fprintf(stderr, "Vector: failed to grow storage from %zu to %zu elements\n",
			self->capacity, new_cap);
		return false;
	}
	if (self->size > 0) {
		memcpy(new_data, self->data, (size_t)(elem_size * self->size));
	}

	free(self->data);
	self->data = new_data;
	self->capacity = new_cap;
	return true;
}

#ifdef AOC_VECTOR_IMPL
extern inline
bool internal_vector_ensure_cap(InternalVector* self, ptrdiff_t elem_size, ptrdiff_t requested_cap);
#endif

#define DECLARE_VECTOR_TYPE(name, elem_type) \
	typedef struct { \
		InternalVector impl; \
	} name; \
	\
	inline \
	name name##_new(void) { \
		return (name){.impl = (InternalVector){.data = NULL, .size = 0, .capacity = 0}}; \
	} \
	\
	inline \
	void name##_free(name* self) { \
		assert(self); \
	\
		free(self->impl.data); \
		self->impl.data = NULL; \
		self->impl.size = 0; \
		self->impl.capacity = 0; \
	} \
	\
	inline \
	const elem_type* name##_cdata(const name* self) { \
		return self->impl.data; \
	} \
	inline \
	elem_type* name##_data(name* self) { \
		return self->impl.data; \
	} \
	\
	inline \
	ptrdiff_t name##_size(const name* self) { \
		return self->impl.size; \
	} \
	\
	inline \
	ptrdiff_t name##_capacity(const name* self) { \
		return self->impl.capacity; \
	} \
	\
	inline \
	const elem_type* name##_c_at(const name* self, ptrdiff_t idx) { \
		assert(self); \
		assert(idx < self->impl.size); \
		elem_type* elems = (elem_type*)self->impl.data; \
		return &elems[idx]; \
	} \
	\
	inline \
	elem_type* name##_at(name* self, ptrdiff_t idx) { \
		assert(self); \
		assert(idx < self->impl.size); \
		elem_type* elems = (elem_type*)self->impl.data; \
		return &elems[idx]; \
	} \
	\
	inline \
	bool name##_push(name* self, elem_type value) { \
		if (!internal_vector_ensure_cap(&self->impl, sizeof(elem_type), self->impl.size + 1)) \
			return false; \
		elem_type* elems = (elem_type*)self->impl.data; \
		elems[self->impl.size++] = value; \
		return true; \
	}

#define DEFINE_VECTOR_TYPE(name, elem_type) \
	extern inline \
	name name##_new(void); \
	\
	extern inline \
	void name##_free(name* self); \
	\
	extern inline \
	const elem_type* name##_cdata(const name* self); \
	\
	extern inline \
	elem_type* name##_data(name* self); \
	\
	extern inline \
	ptrdiff_t name##_size(const name* self); \
	\
	extern inline \
	ptrdiff_t name##_capacity(const name* self); \
	\
	extern inline \
	const elem_type* name##_c_at(const name* self, ptrdiff_t idx) ;\
	\
	extern inline \
	elem_type* name##_at(name* self, ptrdiff_t idx); \
	\
	extern inline \
	bool name##_push(name* self, elem_type value);

#define DECLARE_DEFINE_VECTOR_TYPE(name, elem_type) \
	DECLARE_VECTOR_TYPE(name, elem_type) \
	DEFINE_VECTOR_TYPE(name, elem_type)

#endif // include guard
