#ifndef AOC_STRVIEW_H
#define AOC_STRVIEW_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#ifdef AOC_STRVIEW_IMPL

#endif // AOC_STRVIEW_IMPL

#include "aoc/panic.h"

typedef struct {
	const char* data;
	ptrdiff_t size;
} StrView;

inline
StrView StrView_from_str(const char* lit) {
	return (StrView){
		.data = lit,
		.size = lit ? (ptrdiff_t)strlen(lit) : 0
	};
}

inline
char StrView_at(StrView view, ptrdiff_t idx) {
	assert(0 <= idx && idx < view.size);
	return view.data[idx];
}

inline
bool StrView_eq(StrView lhs, StrView rhs) {
	if (lhs.size != rhs.size)
		return false;
	if (lhs.size == 0) // `&& rhs.size == 0`
		return true;
	return strncmp(lhs.data, rhs.data, (size_t)lhs.size) == 0;
}

inline
StrView StrView_substr(StrView view, ptrdiff_t pos, ptrdiff_t count) {
	assert(pos <= view.size);
	const ptrdiff_t rlen
		= count == -1 ? view.size - pos
		: count < view.size - pos ? count
		: view.size - pos;
	return (StrView){.data = view.data + pos, .size = rlen};
}

#ifdef AOC_STRVIEW_IMPL

extern inline
StrView StrView_from_str(const char* lit);

extern inline
char StrView_at(StrView view, ptrdiff_t idx);

extern inline
bool StrView_eq(StrView lhs, StrView rhs);

extern inline
StrView StrView_substr(StrView view, ptrdiff_t pos, ptrdiff_t count);

#endif // AOC_STRVIEW_IMPL

#endif // include guard
