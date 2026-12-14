#include <stdio.h>
#include "Button.h"
#include "Label.h"
#include "View.h"
#include "test_view_grow_shrink.h"
#include "view_tests.h"

View *root_view;


int main(int argc, char **argv) {
	test();
	// root_view = init_root_view();
	// root_view = view_create("Root");
	// root_view->axis = AXIS_HORIZONTAL;
	//
	// printf("Axis: %d\n", root_view->axis);
	//
	// View *window_submenu_open = view_create("Open Window");
	// window_submenu_open->axis = AXIS_HORIZONTAL;
	//
	// Button *open_image = button_init("➕");
	// Label *open_title = label_init("Open Window Title", "Open Window...");
	// view_add_subview(window_submenu_open, AS_VIEW(open_image));
	// view_add_subview(window_submenu_open, AS_VIEW(open_title));
	//
	// view_add_subview(root_view, window_submenu_open);


	// View *file_menu = view_create("File Menu");
	// View *file_submenu_add = view_create("Add File");
	// View *file_submenu_export = view_create("Export File");
	// view_add_subview(file_menu, file_submenu_add);
	// view_add_subview(file_menu, file_submenu_export);
	//
	// View *window_menu = view_create("Window Menu");
	// View *window_submenu_open = view_create("Open Window");
	// Button *open_image = button_init("➕");
	// Label *open_title = label_init("Open Window Title", "Open Window...");
	// view_add_subview(window_submenu_open, AS_VIEW(open_image));
	// view_add_subview(window_submenu_open, AS_VIEW(open_title));
	// View *window_submenu_close = view_create("Close Window");
	// view_add_subview(window_menu, window_submenu_open);
	// view_add_subview(window_menu, window_submenu_close);
	//
	//
	// view_add_subview(root_view, file_menu);
	// view_add_subview(root_view, window_menu);
	//
	//

	// view_layout(root_view);
	// print_subviews(root_view, 0);
	// printf("-------------------------------------\n");
	// print_subviews(root_view, 0);
	// printf("-------------------------------------\n");
	// view_remove_subview(window_menu, window_submenu_open);
	// print_subviews(root_view, 0);
	// printf("-------------------------------------\n");
	// view_insert_subview_left(file_menu, window_submenu_open, file_submenu_export);
	// print_subviews(root_view, 0);
	// printf("-------------------------------------\n");
	// view_remove_subview(file_menu, file_submenu_export);

	// root_view->axis = AXIS_VERTICAL;
	// window_submenu_open->axis = AXIS_VERTICAL;
	//
	// view_layout(root_view);
	// print_subviews(root_view, 0);
}

