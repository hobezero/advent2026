#ifndef AOC_STRING_H
#define AOC_STRING_H

// TODO: Move includes that aren't needed in header to AOC_STRING_IMPL section

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#ifdef AOC_ENABLE_DEBUG_LOGS
#	include <stdio.h>
#endif

#include "aoc/panic.h"
#include "aoc/strview.h"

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
const char* internal_string_c_buffer(const String* self) {
	return self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
}

inline
char* internal_string_buffer(String* self) {
	return self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
}

inline
void internal_string_ensure_cap(String* self, ptrdiff_t requested_cap, bool preserve_data) {
	assert(self);
	assert(self->capacity >= self->size);

	if (requested_cap <= self->capacity) {
		// TODO: Shrink storage?
		return;
	}

	const ptrdiff_t natural_cap = self->capacity == 0 ? 16 : 2 * self->capacity;
	const ptrdiff_t new_cap = natural_cap > requested_cap ? natural_cap : requested_cap;

#if AOC_ENABLE_DEBUG_LOGS
		printf("String: growing from %zu to %zu bytes, current size = %zu\n", self->capacity,
			new_cap, self->size);
#endif
	if (new_cap <= INTERNAL_STRING_SBO_THRESHOLD) {
		// TODO: Handle SBO
	}
	else {
		// TODO: Utilize realloc when both `self->capacity` and `new_cap` are below the SBO
		// threshold
		char* const new_data = (char*)malloc((size_t)new_cap + 1);
		PANIC_CHECK_FMT(new_data,"String: failed to grow storage from %zu to %zu bytes",
			self->capacity, new_cap);
		char* old_data = self->capacity <= INTERNAL_STRING_SBO_THRESHOLD ? self->small : self->ptr;
		if (preserve_data && self->size > 0) {
			memcpy(new_data, old_data, (size_t)(self->size + 1));
		}

		if (self->capacity > INTERNAL_STRING_SBO_THRESHOLD) {
			free(self->ptr);
		}
		self->ptr = new_data;
	}

	self->capacity = new_cap;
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
String String_from_str(const char* lit) {
	size_t len = strlen(lit);
	if (len == 0)
		return String_new();

	// TODO: handle SBO
	char* const data = (char*)malloc(len + 1);
	PANIC_CHECK_MSG(data, "String: failed to allocate memory");
	memcpy(data, lit, len + 1);
	
	return (String){
		.ptr = data,
		.size = (ptrdiff_t)len,
		.capacity = (ptrdiff_t)len,
	};
}

inline
String String_from_range(const char* str, ptrdiff_t len) {
	if (len == 0)
		return String_new();

	// TODO: handle SBO
	char* const data = (char*)malloc((size_t)len + 1);
	PANIC_CHECK_MSG(data, "String: failed to allocate memory");
	memcpy(data, str, (size_t)len);
	data[len] = '\0';

	return (String){
		.ptr = data,
		.size = len,
		.capacity = len,
	};
}

inline
void String_assign_range(String* self, const char* str, ptrdiff_t len) {
	assert(self);

	if (len == 0) {
		self->size = 0;
		return;
	}

	internal_string_ensure_cap(self, len, false);
	char* data = internal_string_buffer(self);
	memcpy(data, str, (size_t)len);
	data[len] = '\0';
	self->size = len;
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
void String_clear(String* self) {
	assert(self);
	self->size = 0;
}

inline
void String_resize(String* self, ptrdiff_t new_size) {
	assert(self);
	if (new_size == self->size)
		return;
	// WIP
	// FIXME: Add implementation
}

inline
const char* String_cdata(const String* self) {
	assert(self);

	return internal_string_c_buffer(self);
}

inline
char* String_data(String* self) {
	assert(self);

	return internal_string_buffer(self);
}

inline
const char* String_cend(const String* self) {
	assert(self);

	return internal_string_c_buffer(self) + self->size;
}

inline
char* String_end(String* self) {
	assert(self);

	return internal_string_buffer(self) + self->size;
}

inline
StrView String_make_view(const String* self) {
	assert(self);
	return (StrView){internal_string_c_buffer(self), self->size};
}

inline
bool String_is_empty(const String* self) {
	assert(self);

	return self->size == 0;
}

inline
char String_c_at(const String* self, ptrdiff_t idx) {
	assert(self);
	assert(idx < self->size);

	return internal_string_c_buffer(self)[idx];
}

inline
char* String_at(String* self, ptrdiff_t idx) {
	assert(self);
	assert(idx < self->size);

	return internal_string_buffer(self) + idx;
}

inline
void String_append_char(String* self, char ch) {
	assert(self);
	internal_string_ensure_cap(self, self->size + 1, true);
	char* const data = internal_string_buffer(self);
	data[self->size++] = ch;
	data[self->size] = '\0';
}

inline
void String_append_view(String* self, StrView other) {
	assert(self);
	if (other.size == 0)
		return;

	internal_string_ensure_cap(self, self->size + other.size, true);
	char* const data = internal_string_buffer(self);
	memcpy(data + self->size, other.data, (size_t)other.size);
	self->size += other.size;
	data[self->size] = '\0';
}

void String_remove_any_of(String* str, const char* pattern);

IoStatus String_read_line(String* str, FILE* stream);

#ifdef AOC_STRING_IMPL

extern inline
const char* internal_string_c_buffer(const String* self);

extern inline
char* internal_string_buffer(String* self);

extern inline
const char* internal_string_c_buffer(const String* self);

extern inline
void internal_string_ensure_cap(String* self, ptrdiff_t requested_cap, bool preserve_data);

extern inline
String String_new(void);

extern inline
String String_from_str(const char* lit);

extern inline
String String_from_range(const char* str, ptrdiff_t len);

extern inline
void String_assign_range(String* self, const char* str, ptrdiff_t len);

extern inline
void String_destroy(String* self);

extern inline
void String_free(String* self);

extern inline
void String_clear(String* self);

extern inline
void String_append_char(String* self, char ch);

extern inline
void String_append_view(String* self, StrView other);

extern inline
const char* String_cdata(const String* self);

extern inline
char* String_data(String* self);

extern inline
const char* String_cend(const String* self);

extern inline
char* String_end(String* self);

extern inline
StrView String_make_view(const String* self);

extern inline
bool String_is_empty(const String* self);

extern inline
char String_c_at(const String* self, ptrdiff_t idx);

extern inline
char* String_at(String* self, ptrdiff_t idx);

void String_remove_any_of(String* str, const char* pattern) {
	assert(str);
	assert(pattern);

	char* const buf = String_data(str);
	char* const end = String_end(str);

	char* writer = buf;
	for (const char* reader = buf; reader != end; ++reader) {
		if (strchr(pattern, *reader) == NULL) {
			*writer = *reader;
			++writer;
		}
	}
	if (writer)
		*writer = '\0';
	str->size = writer - buf;
}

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

#endif // AOC_STRING_IMPL

#endif // include guard
