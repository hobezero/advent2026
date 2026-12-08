#ifndef AOC_STRING_H
#define AOC_STRING_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	union {
		char* ptr;
		char small[sizeof(char*)]; // For SBO. Unused for now
	};
	ptrdiff_t size;
	ptrdiff_t capacity;
} String;

String String_new(void);

String String_make_from_str(const char* lit);

const char* String_cdata(const String* self);

char* String_data(String* self);

#if 0
bool internal_string_ensure_cap(String* self, ptrdiff_t requested_cap) {
	assert(self);
	assert(self->capacity >= self->size);

	if (requested_cap <= self->capacity) {
		return true;
	}

	const ptrdiff_t natural_cap = self->capacity == 0 ? 8 : self->capacity / 2 * 3;
	const ptrdiff_t new_cap = natural_cap > requested_cap ? natural_cap : requested_cap;
	
	char* const new_data = malloc((size_t)new_cap);
	if (!new_data) {
		fprintf(stderr, "ERROR: String: failed to grow storage from %zu to %zu bytes\n",
			self->capacity, new_cap);
		return false;
	}
	if (self->size > 0) {
		memcpy(new_data, self->data, (size_t)(elem_size * self->size));
	}

#if AOC_ENABLE_DEBUG_LOGS
	printf("String: growing from %zu to %zu elements, current size = %zu\n", self->capacity,
		new_cap, self->size);
#endif
	free(self->data);
	self->data = new_data;
	self->capacity = new_cap;
	return true;
}

bool String_read_line(String* str, File* stream);

#endif
#ifdef AOC_STRING_IMPL

String String_new(void) {
	return (String){
		.small = {0},
		.size = 0,
		.capacity = 0
	};
}

String String_make_from_str(const char* lit) {
	size_t len = strlen(lit);
	if (len == 0)
		return String_new();

	char* const data = (char*)malloc(len + 1);
	if (!data) {
		fputs("ERROR: String: failed to allocate memory\n", stderr);
		return String_new();
	}
	
	return (String){
		.ptr = data,
		.size = (ptrdiff_t)len,
		.capacity = (ptrdiff_t)len
	};
}

const char* String_cdata(const String* self) {
	assert(self);
	return self->size == 0 ? self->small : self->ptr;
}

char* String_data(String* self) {
	assert(self);
	return self->size == 0 ? NULL : self->ptr;
}

#if 0
bool String_read_line_to(String* str, File* stream) {
	int c;
	while ((c = fgetc(stream)) != EOF) {
		if (c == '\n')
			break;
		String_push(str, (char)c);
	}
	String_push('\0');

	if (c == EOF) {
		if (ferror(stream))
			return false;
	}
	
	return true;
}
#endif

#endif

#endif // include guard
