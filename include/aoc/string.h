#ifndef AOC_STRING_H
#define AOC_STRING_H

// TODO: Move includes that aren't needed in header to AOC_STRING_IMPL section

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Number of characters excluding the \0 that fit into the small buffer
// TODO: Actually implement SBO
#define INTERNAL_STRING_SBO_THRESHOLD 0 

typedef struct {
	union {
		char* ptr;
		// For SBO. Unused for now
		char small[sizeof(char*)]; 
	};
	ptrdiff_t size;
	// NOTE: Number of characters, NOT the size of the allocated buffer, as \0 doesn't count
	ptrdiff_t capacity;
} String;

typedef enum {
	IoStatus_Ok,
	IoStatus_Eof,
	IoStatus_Err,
} IoStatus;

inline
char* internal_string_buffer(String* self) {
	return self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
}

inline
const char* internal_string_c_buffer(const String* self) {
	return self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
}

inline
bool internal_string_ensure_cap(String* self, ptrdiff_t requested_cap) {
	assert(self);
	assert(self->capacity >= self->size);

	if (requested_cap <= self->capacity) {
		// TODO: Shrink storage?
		return true;
	}

	const ptrdiff_t natural_cap = self->capacity / 2 * 3;
	const ptrdiff_t new_cap = natural_cap > requested_cap ? natural_cap : requested_cap;

#if AOC_ENABLE_DEBUG_LOGS
		printf("String: growing from %zu to %zu characters, current size = %zu\n", self->capacity,
			new_cap, self->size);
#endif
	if (new_cap <= INTERNAL_STRING_SBO_THRESHOLD) {
		// TODO: Handle SBO
	}
	else {	
		// TODO: Utilize realloc when both `self->capacity` and `new_cap` are below the SBO
		// threshold
		char* const new_data = (char*)malloc((size_t)new_cap + 1);
		if (!new_data) {
			fprintf(stderr, "ERROR: String: failed to grow storage from %zu to %zu characters\n",
				self->capacity, new_cap);
			return false;
		}
		char* old_data = self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
		if (self->size > 0) {
			memcpy(new_data, old_data, (size_t)(self->size + 1));
		}

		if (self->capacity > INTERNAL_STRING_SBO_THRESHOLD) {
			free(self->ptr);
		}
		self->ptr = new_data;
	}

	self->capacity = new_cap;
	return true;
}

inline
String String_new(void) {
	return (String){
		.small = {0},
		.size = 0,
		.capacity = INTERNAL_STRING_SBO_THRESHOLD,
	};
}

inline
String String_make_from_str(const char* lit) {
	size_t len = strlen(lit);
	if (len == 0)
		return String_new();

	char* const data = (char*)malloc(len + 1);
	if (!data) {
		fputs("ERROR: String: failed to allocate memory\n", stderr);
		return String_new();
	}
	memcpy(data, lit, len + 1);
	
	return (String){
		.ptr = data,
		.size = (ptrdiff_t)len,
		.capacity = (ptrdiff_t)len
	};
}

inline
void String_destroy(String* self) {
	if (!self)
		return;

	if (self->capacity <= INTERNAL_STRING_SBO_THRESHOLD) {
		memset(self->small, 0, INTERNAL_STRING_SBO_THRESHOLD);
	}
	else {
		free(self->ptr);
		self->ptr = NULL;
	}
	self->size = 0;
	self->capacity = 0;
}

inline
void String_free(String* self) {
	if (!self)
		return;
	
	String_destroy(self);
	free(self);
}

inline
void String_clean(String* self) {
	assert(self);
	self->size = 0;
}

inline
void String_resize(String* self, ptrdiff_t new_size) {
	assert(self);
	if (new_size == self->size)
		return;
	// WIP
}

inline
const char* String_cdata(const String* self) {
	assert(self);

	if (self->size == 0)
		return NULL;

	return internal_string_c_buffer(self);
}

inline
char* String_data(String* self) {
	assert(self);

	if (self->size == 0)
		return NULL;

	return internal_string_buffer(self);
}

inline
bool String_append_char(String* self, char ch) {
	assert(self);
	if (!internal_string_ensure_cap(self, self->size + 1))
		return false;
	char* const data = internal_string_buffer(self);
	data[self->size++] = ch;
	data[self->size] = '\0';
	return true;
}

IoStatus String_read_line(String* str, FILE* stream);

#ifdef AOC_STRING_IMPL

extern inline
char* internal_string_buffer(String* self);

extern inline
const char* internal_string_c_buffer(const String* self);

extern inline
bool internal_string_ensure_cap(String* self, ptrdiff_t requested_cap);

extern inline
String String_new(void);

extern inline
String String_make_from_str(const char* lit);

extern inline
void String_destroy(String* self);

extern inline
void String_free(String* self);

extern inline
void String_clean(String* self);

extern inline
bool String_append_char(String* self, char ch);

extern inline
const char* String_cdata(const String* self);

extern inline
char* String_data(String* self);

IoStatus String_read_line(String* str, FILE* stream) {
	int c;
	while ((c = fgetc(stream)) != EOF) {
		if (c == '\n')
			break;
		String_append_char(str, (char)c);
	}

	if (c == EOF) {
		if (ferror(stream))
			return IoStatus_Err;
		if (feof(stream))
			return IoStatus_Eof;
	}
	
	return IoStatus_Ok;
}

#endif

#endif // include guard
