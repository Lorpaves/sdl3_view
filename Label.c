#include "Label.h"
#include "View.h"
#include "math.h"
#include "utils.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

float label_get_min_width(Label *label) {

	if (label == NULL) { return 0; }
	const char *text = label->text;
	size_t text_len = SDL_strlen(text);
	size_t start_index = 0;
	size_t remaining = text_len;
	size_t current_len = 0;
	int max_width = 0;
	
	while (remaining > 0) {
		const char *current_text = text + start_index + current_len;
		size_t prev_remaining = remaining;
		Uint32 cp = SDL_StepUTF8(&current_text, &remaining);

		size_t len = prev_remaining - remaining;
		bool is_cp_cjk = is_cjk(cp);

		bool should_break = is_whitespce_or_newline(cp);
		// if it's whitespace or new line, we need break and calculate next word, ignore if it's cjk or not.
		if (should_break || is_cp_cjk) {
			// calculate prev word.
			int w = 0;
			int h = 0;
			// in what case current_len will be 0:
			// 	- start from text 
			// 	- meet cjk character.
			//  so if it's not cjk word.
			if (current_len > 0) {
				/// for example: 'abc def'
				if (TTF_GetStringSize(label->font, text + start_index, current_len, &w, &h)) {
					// printf("\nCurrent word: '%.*s', ", (int)current_len, text + start_index);
					max_width = maxf(w, max_width);
				}
				// for example: 'a你'  
				if (is_cp_cjk) {
					// printf("CJK: %d, ", is_cp_cjk);
					// need caculate current cjk word width
					if (TTF_GetStringSize(label->font, text + start_index+current_len, len, &w, &h)) {
						// printf("JCK word: '%.*s'\t", (int)len, text + start_index + current_len);
						max_width = maxf(w, max_width);
					}
				}
				
			} else if (is_cp_cjk) {
				// else if it is a cjk word.
				// '你好''
				if (TTF_GetStringSize(label->font, text + start_index, len, &w, &h)) {
					max_width = maxf(w, max_width);
				}
			} 
			if (len == 0) {
				len = 1;
			}
			start_index += (current_len + len);
			current_len = 0;
		} else {
			current_len += len;
		}
	}
	if (current_len > 0) {
		int w, h;
		if (TTF_GetStringSize(label->font, text+start_index, current_len, &w, &h)) {
			max_width = maxf(w, max_width);
			// printf("\nCurrent word: '%.*s'", (int)current_len, text + start_index);
		}
	}
	// printf("\n");
	return max_width;
}
static Size fitting_size(View *view, float width, float height) {
	Label *label = TO_VIEW(view, Label);
	int t_w = 0;
	int t_h = 0;
	if (width == FLT_MAX) {
		if (TTF_GetStringSize(label->font, label->text, SDL_strlen(label->text), &t_w, &t_h)) {
			return (Size){ .width = t_w, .height = t_h };
		}
	} else {
		Label *label = TO_VIEW(view, Label);
		float min_width = label_get_min_width(label);
		view->min_width = min_width;
		// TODO: we need setup min width.
		// TODO: we don't need TTF get string size because we have custom line spacng..
		if	(TTF_GetStringSizeWrapped(label->font, label->text, SDL_strlen(label->text), width, &t_w, &t_h)) {
			return (Size){ .width = t_w, .height = t_h };
		}
	}
	return (Size){.width = 0, .height = 0};
}


// TODO: maybe need another function to calculate label's height when it has calculated lines.
// should we modify height in wrap lines. in grow height we need cal fitting size again to calculate the height with desired width?


void label_wrap_lines(Label* label, float width) {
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
		if (!TTF_MeasureString(label->font, text + start_index, remaining, width, &current_w, &current_len)) {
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

static float view_get_min_width(View* view) {
	Label *label = TO_VIEW(view, Label);
	if (label) {
		return label_get_min_width(label);
	}
	return 0;
}

Label *label_init(char *name, char *text) {

	Label *label = calloc(1, sizeof(Label));

	if (!label) { return NULL; }

	label->text = text;
	view_init(&label->base, name);
	label->base.get_min_width = view_get_min_width;
	label->base.sizing_rule_horizontal = SIZING_RULE_FIT;
	label->base.fitting_size = fitting_size;
	label->max_lines = 1;
	return label;
}
