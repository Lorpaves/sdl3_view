#pragma once
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#define AS_VIEW(ptr) __builtin_choose_expr( \
		__builtin_types_compatible_p(typeof(ptr), View*), \
		(ptr), \
		(&(ptr)->base) \
		)

#define TO_VIEW(ptr, Type) \
	((Type *)((char *)(ptr) - offsetof(Type, base)))

typedef struct SizeTArray {
	size_t *data;
	int lenth;
	int capability;
} SizeTArray;

void size_t_array_push( SizeTArray *array, size_t el);

bool is_whitespce_or_newline(Uint32 cp);

bool is_cjk(Uint32 cp);

void expect_eq(char *name, float actual, float expected);
