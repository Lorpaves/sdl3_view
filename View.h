#pragma once

#include <stdio.h>
#include <SDL3/SDL.h>
#define AS_VIEW(ptr) __builtin_choose_expr( \
		__builtin_types_compatible_p(typeof(ptr), View*), \
		(ptr), \
		(&(ptr)->base) \
		)

#define TO_VIEW(ptr, Type) \
	((Type *)((char *)(ptr) - offsetof(Type, base)))




typedef struct View View ;
typedef enum ViewType {
	VIEW_TYPE_VIEW,
	VIEW_TYPE_BUTTON,
	VIEW_TYPE_LABEL,
	VIEW_TYPE_IMAGE,
	VIEW_TYPE_CUSTOM
} ViewType;
typedef enum SizingRule {
	SIZING_RULE_FIT,
	SIZING_RULE_FIXED,
	SIZING_RULE_GROW
} SizingRule;

typedef struct EdgeInset {
	float top, bottom, left, right;
} EdgeInset;

typedef enum Axis {
	AXIS_VERTICAL,
	AXIS_HORIZONTAL
} Direction ;

typedef struct Size {
	float width, height;
} Size ;

typedef struct View {
  View *parent;
	View *first_child;
	View *last_child;
	View *prev_sibling;
	View *next_sibling;

	char *name;

	float x, y;
	float width, height;
	float min_width, max_width;
	float actual_min_width, actual_min_height;
	float spacing;
	EdgeInset padding;
	SizingRule sizing_rule_horizontal, sizing_rule_vertical;
	enum Axis axis;

	Size (*fitting_size)(View* view, float width, float height);
	void SDLCALL (* deinit)(View *view);

} View;

View *view_create(char *name);
void view_init(View* view, char *name);
void view_remove_subview(View *self, View *subview);
void view_add_subview(View *self, View *subview);
void view_insert_subview_left(View *self,  View *subview, View *target_view);
void view_insert_subview_right(View *self, View *subview, View* target_view);

void view_fit_width(View *view);
void view_grow_shrink_width(View *view);
void view_layout(View *view);

