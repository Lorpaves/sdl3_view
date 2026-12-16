#pragma once
#include <stdio.h>
#include "../View.h"
char *MIDDLE = "├";

char *HEAD   = "└";
char *V_BAR  = "│";
char *H_BAR  = "─";

void print_subviews(View *view, int indent) {
	if (view == NULL) { return; }
 	View *current = view;

	while (current != NULL) {
		for (int i = indent-4; i > 0; i--) {
			if (i % 4 == 0) {
				// check each parent view has a sibling, if has we need to add a vertical bar to the indent start and rest of output need to be a blankspace.
				int parent_depth = i / 4;
				View *parent = current;
				for (int j = 0; j < parent_depth; j++) {
					parent = parent->parent;
				}
				if (parent != NULL && parent->next_sibling != NULL) {
					printf("%s", V_BAR);
				} else {
					printf(" ");
				}
			}
			printf(" ");
		}

		if (indent > 0) {
			for (int i = 0; i < 4; i++) {
				if (i == 0) {
					if (current->next_sibling != NULL) {
						printf("%s", MIDDLE);
					} else {
						printf("%s", HEAD);
					}
				} else {
					printf("%s", H_BAR);
				}
			}
		}
		printf("%s (x: %.2f, y: %.2f, width: %.2f, height: %.2f), min width: %.2f, actual min width: %.2f)", current->name, current->x, current->y, current->width, current->height, current->min_width, current->actual_min_width);
		printf("\n");
		if (current->first_child != NULL) {
			print_subviews(current->first_child, indent + 4);
		}
		current = current->next_sibling;
	}

}

View *init_root_view() {
    View *root_view = view_create("MainWindow");

    // 1. 顶部菜单栏 (MenuBar)
    View *menu_bar = view_create("MenuBar");

        View *file_menu = view_create("File Menu");
            View *file_new = view_create("New");
                View *file_new_proj = view_create("New Project");
                View *file_new_file = view_create("New File");
                view_add_subview(file_new, file_new_proj);
                view_add_subview(file_new, file_new_file);
            View *file_open = view_create("Open");
            View *file_export = view_create("Export");
                View *export_pdf = view_create("Export PDF");
                View *export_png = view_create("Export PNG");
                View *export_svg = view_create("Export SVG");
                view_add_subview(file_export, export_pdf);
                view_add_subview(file_export, export_png);
                view_add_subview(file_export, export_svg);
            View *file_quit = view_create("Quit");
            view_add_subview(file_menu, file_new);
            view_add_subview(file_menu, file_open);
            view_add_subview(file_menu, file_export);
            view_add_subview(file_menu, file_quit);

        View *edit_menu = view_create("Edit Menu");
            View *edit_undo = view_create("Undo");
            View *edit_redo = view_create("Redo");
            View *edit_find = view_create("Find");
                View *find_file = view_create("Find in File");
                View *find_proj = view_create("Find in Project");
                view_add_subview(edit_find, find_file);
                view_add_subview(edit_find, find_proj);
            view_add_subview(edit_menu, edit_undo);
            view_add_subview(edit_menu, edit_redo);
            view_add_subview(edit_menu, edit_find);

        view_add_subview(menu_bar, file_menu);
        view_add_subview(menu_bar, edit_menu);

    // 2. 中间主工作区 (Workspace)
    View *workspace = view_create("Workspace");

        // 左侧边栏
        View *sidebar = view_create("Sidebar");
            View *explorer = view_create("Explorer");
                View *dir_src = view_create("src/");
                    View *f_main = view_create("main.c");
                    View *f_view_c = view_create("View.c");
                    View *f_view_h = view_create("View.h");
                    view_add_subview(dir_src, f_main);
                    view_add_subview(dir_src, f_view_c);
                    view_add_subview(dir_src, f_view_h);
                View *dir_assets = view_create("assets/");
                    View *f_icon = view_create("icon.png");
                    view_add_subview(dir_assets, f_icon);
                view_add_subview(explorer, dir_src);
                view_add_subview(explorer, dir_assets);
            View *search_panel = view_create("SearchPanel");
            view_add_subview(sidebar, explorer);
            view_add_subview(sidebar, search_panel);

        // 中间编辑器 + 底部终端
        View *editor_area = view_create("EditorArea");
            View *tab_bar = view_create("TabBar");
                View *tab_1 = view_create("Tab: main.c");
                View *tab_2 = view_create("Tab: View.c");
                view_add_subview(tab_bar, tab_1);
                view_add_subview(tab_bar, tab_2);

            View *code_editor = view_create("CodeEditor");
                View *line_nums = view_create("LineNumbers");
                View *text_buf = view_create("TextBuffer");
                View *scrollbar = view_create("Scrollbar");
                view_add_subview(code_editor, line_nums);
                view_add_subview(code_editor, text_buf);
                view_add_subview(code_editor, scrollbar);

            View *terminal = view_create("Terminal");
                View *term_zsh = view_create("zsh");
                view_add_subview(terminal, term_zsh);

            view_add_subview(editor_area, tab_bar);
            view_add_subview(editor_area, code_editor);
            view_add_subview(editor_area, terminal);

        // 右侧属性面板
        View *inspector = view_create("Inspector");
            View *props = view_create("Properties");
                View *prop_pos = view_create("Position");
                View *prop_size = view_create("Size");
                View *prop_color = view_create("Color");
                view_add_subview(props, prop_pos);
                view_add_subview(props, prop_size);
                view_add_subview(props, prop_color);
            view_add_subview(inspector, props);

        view_add_subview(workspace, sidebar);
        view_add_subview(workspace, editor_area);
        view_add_subview(workspace, inspector);

    // 3. 底部状态栏 (StatusBar)
    View *status_bar = view_create("StatusBar");
        View *sb_branch = view_create("Branch: main");
        View *sb_encoding = view_create("UTF-8");
        View *sb_cursor = view_create("Ln 42, Col 8");
        view_add_subview(status_bar, sb_branch);
        view_add_subview(status_bar, sb_encoding);
        view_add_subview(status_bar, sb_cursor);

    // 挂到根节点
    view_add_subview(root_view, menu_bar);
    view_add_subview(root_view, workspace);
    view_add_subview(root_view, status_bar);

		return root_view;
}

