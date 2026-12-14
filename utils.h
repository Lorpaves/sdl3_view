#pragma once
#include <stddef.h>
#include <stdlib.h>
typedef struct SizeTArray {
	size_t *data;
	int lenth;
	int capability;
} SizeTArray;

void size_t_array_push( SizeTArray *array, size_t el) {
	if (array->capability <= array->lenth) {
		size_t new_cap = array->capability == 0 ? 8 : array->capability * 2;
		
		size_t *new_data = realloc(array->data, new_cap * sizeof(size_t));
		if (!new_data) { return; }
		array->capability = new_cap;
		array->data = new_data;
	}
	array->data[array->lenth++] = el;
}
