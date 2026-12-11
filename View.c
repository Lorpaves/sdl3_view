#include "View.h"
#include <stdlib.h>

View *view_init(char *name) {
	View *view = calloc(1, sizeof(View));
	if (!view) { return NULL; }
	view->name = name;
	return view;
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

