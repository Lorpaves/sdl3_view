#include "View.h"
#include "Label.h"
#include "math.h"
#include "utils.h"
#include <_stdio.h>
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

View *view_create(char *name) {
	View *view = calloc(1, sizeof(View));
	if (!view) { return NULL; }
	view->name = name;
	view->x      = 0;
	view->y      = 0;
	view->width  = 0;
	view->height = 0;
	return view;
}

void view_init(View *view, char *name) {
	if (!view) { return; }
	view->name = name;
	view->x      = 0;
	view->y      = 0;
	view->width  = 0;
	view->height = 0;
}

// 0.  make sure it's parent must be `self`.
// 1. check the subview's position: head, tail or in the middle
// 2. head:  check if it's only child of it's parent.
// 		- if it is: clear parent first child and last child pointer
// 		- if not: which means it's first child,  make it's right sibling to first child.
// 3. tail: since we checked it's only child case, so we only need deal with the only case which it's last child.
//		- make it's left sibling to parent's last child. make sure the new last child's right sibling to be NULL;
// 4. middle:
// 		- update it's left sibling's right sibling to it's right sibling.
// 		- update it's right sibling's left to it's left sibling.
// 5. free up it's left, right sibling and parent.
void view_remove_subview(View *self, View *subview) {
	if (!self || !subview) { return; }
	if (subview->parent != self) {
		return;
	}
 	
	if (self->first_child == subview) {
		if (self->last_child == subview) {
			self->first_child = NULL;
			self->last_child = NULL;
		} else {
			self->first_child = subview->next_sibling;
			self->first_child->prev_sibling = NULL;
		}
	} else if (self->last_child == subview) {
		self->last_child = subview->prev_sibling;
		subview->prev_sibling->next_sibling = NULL;
	} else {
		subview->prev_sibling->next_sibling = subview->next_sibling;
		subview->next_sibling->prev_sibling = subview->prev_sibling;
	}
	subview->prev_sibling = NULL;
	subview->next_sibling = NULL;
	subview->parent = NULL;
}

// 1. get self's last child, last child if exists it will be  subview's  left sibling, point the left sib right to the current subview; 
// 2. assign the subview to self's last child 
// 3. the subview's left is old last child, right is null;
void view_add_subview(View *self, View *subview) {
  if (!self || !subview || self == subview) { return; }
  
	if (self->last_child) {
		self->last_child->next_sibling = subview;
	} else {
    self->first_child = subview;
	}
	subview->prev_sibling = self->last_child;
	self->last_child = subview;
	if (subview->parent) {
		view_remove_subview(self, subview);
	}
	subview->parent = self;
	subview->next_sibling = NULL;  //  if subview from other view and may have a next_sibling that not clear;
}


void view_insert_subview_left(View *self,  View *subview, View *target_view) {
  if  (!self || !subview || !target_view) { return; }
	
	if (subview == target_view || subview == self ||  target_view == self) { return; }

	if (target_view->parent != self) { return; }

	if (subview->parent) { view_remove_subview(subview->parent, subview); }
	if (target_view == self->first_child) {
		self->first_child = subview;
	} else {
		target_view->prev_sibling->next_sibling = subview;
	}
	subview->prev_sibling = target_view->prev_sibling;
	target_view->prev_sibling = subview;
	subview->next_sibling = target_view;

	subview->parent = self;
}

void view_insert_subview_right(View *self, View *subview, View* target_view) {
 if (!self || !subview || !target_view) { return; }

 if (self == subview || self == target_view ||  subview == target_view) { return; }
 if (target_view->parent != self) { return; }
 
 if (subview->parent) { view_remove_subview(subview->parent, subview); }

 // check if it's last child 
 if (self->last_child == target_view) {
	self->last_child = subview;
 } else {
	 target_view->next_sibling->prev_sibling = subview;
 }
 subview->prev_sibling = target_view;
 subview->next_sibling = target_view->next_sibling;
 target_view->next_sibling = subview;
 subview->parent = self;
}

static int get_subviews_count(View *view) {
	View *current = view->first_child;
	if (!current) { return 0; }
	int num_of_subviews = 1;
	while (current) {
		num_of_subviews += 1;
		current = current->next_sibling;
	}
	return num_of_subviews;
}

void view_fit_width(View *view) {
	View *current = view->first_child;
	while (current != NULL) {
		view_fit_width(current);
		current = current->next_sibling;
	}
	if (view->sizing_rule_horizontal == SIZING_RULE_FIXED) {
		view->actual_min_width = view->width;
		return;
	}


	float content_width = 0;
	float content_min_width = 0; 

	View *subview= view->first_child;
	int child_count;
	if (view->fitting_size) {
		Size view_size = view->fitting_size(view, FLT_MAX, FLT_MAX);
		content_width += view_size.width;
		content_min_width += view_size.width;
	} else if (subview) {
		switch (view->axis) {
			case AXIS_HORIZONTAL: 
				child_count = 0;
				while (subview) {
					content_width += subview->width;
					content_min_width += subview->actual_min_width;
					child_count += 1;
					subview = subview->next_sibling;
				}
				float spacing_width =  ((float)(child_count - 1) * view->spacing);
				content_width += spacing_width;
				content_min_width += spacing_width;
				break;
			case AXIS_VERTICAL:
				while (subview) {
					content_width = maxf(subview->width, content_width);
					content_min_width = maxf(subview->actual_min_width, content_min_width);
					subview = subview->next_sibling;
				}
				break;
		}
	} 
	
	// if it's a label, it needs to have a min width.
	// NEW: to expand view's capbility, I add this min width function to each view.
	if (view->get_min_width) {
		content_min_width = view->get_min_width(view);
	}
	float padding_horizontal = view->padding.left + view->padding.right;
	content_width += padding_horizontal;
	content_min_width += padding_horizontal;
	view->actual_min_width = maxf(view->min_width, content_min_width);
	view->width = maxf(view->actual_min_width, content_width);
	if (view->max_width> 0) {
		view->width = minf(view->width, view->max_width);
		view->actual_min_width = minf(view->max_width, view->actual_min_width);
	}
}

void view_grow_shrink_width(View *view) {
	if (view == NULL) { return; }

	switch (view->axis) {
		case AXIS_HORIZONTAL:
			{
				// 1. get current view's available width 
				float available_width = view->width - view->padding.left - view->padding.right;

				View *subview = view->first_child;
				int subviews_count = 0;
				while (subview != NULL) {
					available_width -= subview->width;
					subviews_count += 1;
					subview = subview->next_sibling;
				}
				available_width -= (view->spacing * maxf(0,(float)(subviews_count - 1)));

				// 2. find subview to grow width

				
				while (available_width > 0.01f) {
				
					View *current = view->first_child;
					float min_subview_width = FLT_MAX;
					float sec_min_subview_width = FLT_MAX;
					int smallest_count = 0;
					while (current) {
						float w = current->width;
						if (current->sizing_rule_horizontal == SIZING_RULE_GROW && (current->max_width == 0 || w < current->max_width - 0.01f)) {
							if (w < min_subview_width - 0.01f) {
								sec_min_subview_width = min_subview_width;
								min_subview_width = w;
								smallest_count = 1;
							} else if (w > min_subview_width + 0.01f && w < sec_min_subview_width) {
								sec_min_subview_width = w;
							} else if (fabsf(w - min_subview_width) <= 0.01f) {
								smallest_count += 1;
							}
						}
						current = current->next_sibling;
					}

					if (smallest_count == 0) { break; }
					float w_add = available_width / (float)smallest_count;
					if (sec_min_subview_width != FLT_MAX) {
						w_add = minf(w_add, sec_min_subview_width - min_subview_width);
					} 
					current = view->first_child;
					if (smallest_count > 0) {
						while (current) {
							float w = current->width;
							if (current->sizing_rule_horizontal == SIZING_RULE_GROW && (current->max_width == 0 || w < current->max_width - 0.01f)) {
								// find smalletst view and make it to the second smalletst
								// if we don't find the second smallets, wo just add to the avaliable space which is diveded to smallest_count
								if (fabsf(w - min_subview_width) <= 0.01f) {
									float actual_add = w_add;
									if (current->max_width > 0) {
										// make sure the grow view can't be larger than it's max width if it has.
										actual_add = minf(actual_add, current->max_width - w);
									}
									current->width += actual_add;
									available_width -= actual_add;
								}
							}
							current = current->next_sibling;
						}
					}
				}

				// shrink subviews
				// why?
				// 	- if subview current width is geater than it's parent container, we need shrink it...
				while (available_width < -0.01f) {
					View* subv = view->first_child;
					// find max width and second max width 
					float max_subv_width = 0;
					float sec_max_subv_width = 0;
					int max_count = 0;
					while (subv) {
						if (subv->width > subv->actual_min_width + 0.01f) { 
							if (subv->width > max_subv_width + 0.01f) {
								sec_max_subv_width = max_subv_width;
								max_subv_width = subv->width;
								max_count = 1;
							} else if (subv->width < max_subv_width - 0.01f) {
								sec_max_subv_width = maxf(subv->width, sec_max_subv_width);
							} else if (fabsf(subv->width - max_subv_width) <= 0.01f) {
								max_count += 1;
							}
						}
						subv = subv->next_sibling;
					}
					// make overflow subview's width to second
					subv = view->first_child;
					float w_sub = available_width;
					if (max_count >= 1) {
						w_sub = available_width / (float)max_count;
					} else {
						break;
					}
					while (subv) {
						if (subv->width > subv->actual_min_width + 0.01f && fabsf(subv->width - max_subv_width) <= 0.01f) {
							float actual_sub = w_sub;
							actual_sub = maxf(actual_sub, sec_max_subv_width - max_subv_width);
							actual_sub = maxf(actual_sub, subv->actual_min_width - subv->width);
							// TODO: maybe need call fitting size tu recalculate actual size? 
							// No. don't, since shrinkable width is not desided by it's fitting size, we need call it when it grows or shrinks height..
							subv->width += actual_sub;
							available_width -= actual_sub;
						}
						subv = subv->next_sibling;
					}
				}

			}
			break;
		case AXIS_VERTICAL:
			{
				// 1. get avaliable width.

				float available_width = view->width - view->padding.left - view->padding.right;
				available_width = maxf(0, available_width);
				View* subv = view->first_child;

				while (subv) {
					// 2. find subview which is growable and grow it's wdith;
					if (subv->sizing_rule_horizontal == SIZING_RULE_GROW) {
						if (subv->max_width != 0) {
							subv->width = maxf(subv->actual_min_width, minf(available_width, subv->max_width));
						} else {
							subv->width = maxf(subv->actual_min_width, available_width);
						}
					} else if (subv->width > available_width) {
						subv->width = maxf(subv->actual_min_width, available_width);
					}
					subv = subv->next_sibling;
				}
			}
			break;
	}

	View *subv = view->first_child;
	while (subv) {
		view_grow_shrink_width(subv);
		subv = subv->next_sibling;
	}
}

void view_fit_height(View *view) {
	
	if (view == NULL) { return; }
	// from bottom to top;
	View *subv =  view->first_child;
	while (subv) {
		view_fit_height(subv);
		subv = subv->next_sibling;
	}
	
	if (view ->sizing_rule_vertical == SIZING_RULE_FIXED) {
		view->actual_min_height = view->height;
		return;
	} 
	// calculate view's content height and min content height
	float content_height = 0;
	float content_min_height = 0;
	if (view->fitting_size) {
			// this is the only view and we need call fit size;
			Size fitting_size = view->fitting_size(
					view, 
					maxf(0, view->width - view->padding.left - view->padding.right), 
					FLT_MAX
			);
			content_height = fitting_size.height;
			content_min_height = fitting_size.height;
	} else {
		switch (view->axis) {
			case AXIS_HORIZONTAL:
				// horizontal layout 
				{
					View *current = view->first_child;
					while (current) {
						content_height = maxf(current->height, content_height);
						content_min_height = maxf(current->actual_min_height, content_min_height);
						current = current->next_sibling;
					}
					break;
				}
			case AXIS_VERTICAL:
				// vertical layout
				{
					View *current = view->first_child;
					int child_count = 0;
					while (current) {
						content_height += current->height;
						content_min_height += current->actual_min_height;
						current = current->next_sibling;
						child_count += 1;
					}
					if (child_count > 0) {
						float extra_height = (float)(child_count - 1) * view->spacing;
						content_height += extra_height;
						content_min_height += extra_height;
					}
					break;
				}
		}
	}
	if (view->get_min_height) {
		content_min_height = view->get_min_height(view);
	}
	content_height += (view->padding.top + view->padding.bottom);
	content_min_height += (view->padding.top + view->padding.bottom);

	view->actual_min_height= maxf(content_min_height, view->min_height);
	view->height = maxf(content_height, view->actual_min_height);

	if (view->max_height > 0) {
		view->height = minf(view->height, view->max_height);
		view->actual_min_height = minf(view->max_height, view->actual_min_height);
	}
}

void view_grow_shrink_height(View *view) {

	// 1. find subview to grow 
	
	switch (view->axis) {
		case AXIS_HORIZONTAL:
			{
				View *subv = view->first_child;
				if (subv == NULL) { return; }
				// ::GROW::
				float available_height = maxf(0, view->height - view->padding.top - view->padding.bottom);

				while (subv) {
					if (subv->sizing_rule_vertical == SIZING_RULE_GROW) {
						subv->height = available_height;
						subv->height = maxf(subv->height, subv->actual_min_height);
						if (subv->max_height > 0) {
							subv->height = minf(subv->height, subv->max_height);
						}
					}
					subv = subv->next_sibling;
				}

				// ::SHRINK::

				subv = view->first_child;
				while (subv) {
					if (subv->height > available_height) {
						subv->height = maxf(available_height, subv->actual_min_height);
						if (subv->max_height > 0) {
							subv->height = minf(subv->max_height, subv->height);
						}
					}
					subv = subv->next_sibling;
				}
				
				break; 
			}
		case AXIS_VERTICAL:
			{

				View *subv = view->first_child;
				if (subv == NULL) {
					return;
				}
				float available_height = maxf(0, view->height - view->padding.top - view->padding.bottom);
				// ::GROW::
				int subv_count = 0;
				while (subv) {
					available_height -= subv->height;
					subv_count += 1;
					subv = subv->next_sibling;
				}

				available_height -= (float)(subv_count - 1) * view->spacing;
				while (available_height > 0.01f) {
					// find min height and second min height 
					float min_height = FLT_MAX;
					float sec_height = FLT_MAX;
					int min_count = 0;
					subv = view->first_child;
					while (subv) {
						if (subv->sizing_rule_vertical == SIZING_RULE_GROW && (subv->max_height <= 0 || (subv->height < subv->max_height - 0.01f))) {
							if (subv->height < min_height - 0.01f) {
								sec_height = min_height;
								min_height = subv->height;
								min_count = 1;
							} else if (subv->height > (min_height + 0.01f)) {
								sec_height = minf(subv->height, sec_height);
							} else if (fabsf(subv->height - min_height) <= 0.01f) {
								min_count += 1;
							}
						} 
						
						subv = subv->next_sibling;
					}

					if (min_count == 0) {
						break;
					}

					// add to the min height subview
					subv = view->first_child;
					float height_add = minf(sec_height - min_height, available_height / (float)min_count);
					while (subv) {
						if (subv->sizing_rule_vertical == SIZING_RULE_GROW) {
							if (fabsf(subv->height - min_height) <= 0.01f) {
								float prev_height = subv->height;
								subv->height += height_add;
								subv->height = maxf(subv->actual_min_height, subv->height);
								if (subv->max_height > 0) {
									subv->height = minf(subv->max_height, subv->height);
								}
								available_height -= (subv->height - prev_height);
							}
						}

						subv = subv->next_sibling;
					}
				}
				// ::SHRINK::

				while (available_height < -0.01f) {
					// 2. find max height and second max height to shrink
					subv = view->first_child;
					int max_count = 0;
					float max_height = 0;
					float sec_max_height = 0;
					while (subv) {
						if (subv->height > subv->actual_min_height + 0.01f) {
							if (subv->height > max_height + 0.01f) {
								sec_max_height = max_height;
								max_height = subv->height;
								max_count = 1;
							} else if (fabsf(subv->height - max_height) <= 0.01f) {
								max_count += 1;
							} else {
								sec_max_height = maxf(sec_max_height, subv->height);
							}
						}
						subv = subv->next_sibling;
					}
					if (max_count == 0) { break; }
					
					float w_sub = (max_height - sec_max_height);
					w_sub = minf(w_sub, -available_height / (float)max_count);
					subv = view->first_child;
					while (subv) {
						if (fabsf(subv->height - max_height) <= 0.01f) {
							float prev_height = subv->height;
							subv->height -= w_sub;
							subv->height = maxf(subv->actual_min_height, subv->height);
							available_height -= (subv->height - prev_height);
						}
						subv = subv->next_sibling;
					}
				}
				break;
			}
	}
	View *subv = view->first_child;
	while (subv) {
		view_grow_shrink_height(subv);
		subv = subv->next_sibling;
	}
}


void view_layout(View *view) {
	// 1. calculate each view's fitting size and add to the parent.
	view_fit_width(view);
	
	// 2. grow and shrink subview's width
	view_grow_shrink_width(view);

	// 3. wrap lines if it's a label 
	if (TO_VIEW(view, Label))  {
		Label *lb = TO_VIEW(view, Label);
		label_wrap_lines(lb, lb->base.width);
	}
	
	// 4. calculate each view's height and add to the parent.
	view_fit_height(view);

	// 5. grow and shrink subview's height;
	view_grow_shrink_height(view);
}
