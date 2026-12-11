#pragma once

#include <stdio.h>

typedef struct View View ;

typedef struct View {
  View *parent;
	View *first_child;
	View *last_child;
	View *prev_sibling;
	View *next_sibling;

	char *name;

	float width;
	float height;
} View;

View *view_init(char *name);
void view_remove_subview(View *self, View *subview);
void view_add_subview(View *self, View *subview);
void view_insert_subview_left(View *self,  View *subview, View *target_view);
void view_insert_subview_right(View *self, View *subview, View* target_view);

void view_layout(View *view);
void view_fit_to_size(View *view);

