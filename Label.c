#include "Label.h"
#include "View.h"
#include <stdio.h>
#include <stdlib.h>

static Size fitting_size(float width, float height) {
	return (Size){.width = 200, .height = 100};
}

Label *label_init(char *name, char *text) {

	Label *label = calloc(1, sizeof(Label));

	if (!label) { return NULL; }

	label->text = text;
	view_init(&label->base, name);
	label->base.sizing_rule_horizontal = SIZING_RULE_FIT;
	label->base.fitting_size = fitting_size;
	return label;
}
