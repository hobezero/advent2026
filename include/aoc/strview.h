#ifndef AOC_STRVIEW_H
#define AOC_STRVIEW_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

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

#ifdef AOC_STRVIEW_IMPL

extern inline
StrView StrView_from_str(const char* lit);

extern inline
char StrView_at(StrView view, ptrdiff_t idx);

#endif // AOC_STRVIEW_IMPL

#endif // include guard
