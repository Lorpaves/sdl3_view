#include "Label.h"
#include "View.h"
#include "utils.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static Size fitting_size(View *view, float width, float height) {
	Label *label = TO_VIEW(view, Label);
	int t_w = 0;
	int t_h = 0;
	if (width == FLT_MAX) {
		if (TTF_GetStringSize(label->font, label->text, SDL_strlen(label->text), &t_w, &t_h)) {
			return (Size){ .width = t_w, .height = t_h };
		}
	} else {
		if	(TTF_GetStringSizeWrapped(label->font, label->text, SDL_strlen(label->text), width, &t_w, &t_h)) {
			return (Size){ .width = t_w, .height = t_h };
		}
	}
	return (Size){.width = 0, .height = 0};
}

void label_wrap_lines(Label* label) {
	size_t start_index = 0;
	int line_count = 0;
	char *text = label->text;
	SizeTArray index_array = {0};
	SizeTArray width_array = {0};
	size_t text_len = SDL_strlen(text);
	while (start_index < text_len) {
		int current_w = 0;
		size_t current_len;
		size_t remaining = text_len - start_index;
		if (!TTF_MeasureString(label->font, text + start_index, remaining, label->base.width, &current_w, &current_len)) {
			break;
		} 

		if (current_len == 0) {
			current_len = 1;
		}
		line_count += 1;
		size_t_array_push(&index_array, start_index);
		size_t_array_push(&width_array, current_w);
		start_index += current_len;
	}

	if (line_count == 0) {
		free(label->lines);
		label->lines = NULL;
		label->base.height = 0;
		return;
	}
	size_t_array_push(&index_array, start_index);
	TextLine *lines = calloc(line_count, sizeof(TextLine));

	for (int i = 0; i < line_count; i++) {
		int start_index = index_array.data[i];
		int next_line_start_index = index_array.data[i+1];
		lines[i] = (TextLine) {
			.start_index = start_index,
			.length= next_line_start_index - start_index,
			.width = (float)width_array.data[i],
		};
	}
	free(index_array.data);
	free(width_array.data);
	label->lines = lines;
	label->line_nums = line_count;
	int line_height = TTF_GetFontLineSkip(label->font);
	label->base.height = (float)(line_height * line_count) + (float)(line_count - 1) * (label->line_spacing);

}

Label *label_init(char *name, char *text) {

	Label *label = calloc(1, sizeof(Label));

	if (!label) { return NULL; }

	label->text = text;
	view_init(&label->base, name);
	label->base.sizing_rule_horizontal = SIZING_RULE_FIT;
	label->base.fitting_size = fitting_size;
	label->max_lines = 1;
	return label;
}
