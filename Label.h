#pragma  once
#include "View.h"
#include <SDL3_ttf/SDL_ttf.h>

typedef struct Label Label ;

typedef struct TextLine {
	float width;
	size_t start_index;
	size_t length;
} TextLine ;

typedef struct Label {
	View base;
	char *text;

	TTF_Font *font;

	int max_lines; // set zero to multiline.
	TextLine *lines;
	int line_nums;
	float line_spacing;

} Label ;


Label *label_init(char *name, char *text);

void label_wrap_lines(Label* label, float width);

float label_get_min_width(Label *label);
