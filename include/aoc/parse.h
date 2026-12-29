#ifndef AOC_PARSE_UTILS_H
#define AOC_PARSE_UTILS_H

#include <stdio.h>

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "aoc/strview.h"

/// @note Unhandled cases: underflow, overflow, negative numbers, non-base10 numbers, ...
/// @note The most naive (and slow) algorithm possible
inline
bool parse_u64(StrView str, ptrdiff_t* read_idx, uint64_t* result) {
	assert(read_idx);
	assert(result);

	*result = 0u;
	for (*read_idx = 0; *read_idx < str.size; ++(*read_idx)) {
		const char c = str.data[*read_idx];
		if (c < '0' || c > '9') {
			break;
		}
		*result = *result * 10u + (uint64_t)(c - '0');
	}

	if (*read_idx <= 0)
		return false;
	return true;
}

#ifdef AOC_PARSE_IMPL

extern inline
bool parse_u64(StrView str, ptrdiff_t* read_idx, uint64_t* result);

#endif // AOC_PARSE_IMPL

#endif // include guard

