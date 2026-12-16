#include "../View.h"
#include <math.h>
#include <SDL3/SDL.h>

static bool float_eq(float a, float b) {
		return fabsf(a - b) < 0.01f;
}

#define CHECK_WIDTH(name, view, exp_w, exp_min_w) do { \
		bool ok = float_eq((view)->width, (exp_w)) && float_eq((view)->actual_min_width, (exp_min_w)); \
		SDL_Log("[%s] %-22s | width=%.1f(exp %.1f), actual_min=%.1f(exp %.1f)", \
						ok ? "PASS" : "FAIL", (name), \
						(view)->width, (float)(exp_w), \
						(view)->actual_min_width, (float)(exp_min_w)); \
} while (0)

// 辅助：挂接子节点（假设你用单链表 first_child / next_sibling）
static void test_add_child(View *parent, View *child) {
		child->next_sibling = NULL;
		if (!parent->first_child) {
				parent->first_child = child;
		} else {
				View *cur = parent->first_child;
				while (cur->next_sibling) cur = cur->next_sibling;
				cur->next_sibling = child;
		}
}

// 模拟一个带 fitting_size 的叶子节点（比如返回固定 120x30）
static Size mock_fitting_120(View *v, float max_w, float max_h) {
		(void)v; (void)max_w; (void)max_h;
		return (Size){ .width = 120.0f, .height = 30.0f };
}

static void test_view_fit_width(void) {
		// 1. FIXED 节点：width 不受子节点影响，actual_min_width == width，但子节点仍要被递归算到
		{
				View root = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 100 };
				View child = { .sizing_rule_horizontal = SIZING_RULE_FIT, .padding = { .left = 10, .right = 15 } };
				test_add_child(&root, &child);

				view_fit_width(&root);
				CHECK_WIDTH("1a. Fixed 父容器", &root, 100, 100);
				CHECK_WIDTH("1b. Fixed 下的子容器", &child, 25, 25);
		}

		// 2. 空 FIT 容器：只有 padding，以及 min_width 大于 padding 的情况
		{
				View empty_pad = { .sizing_rule_horizontal = SIZING_RULE_FIT, .padding = { .left = 8, .right = 12 } };
				view_fit_width(&empty_pad);
				CHECK_WIDTH("2a. 空容器(仅padding)", &empty_pad, 20, 20);

				View empty_min = { .sizing_rule_horizontal = SIZING_RULE_FIT, .padding = { .left = 8, .right = 12 }, .min_width = 80 };
				view_fit_width(&empty_min);
				CHECK_WIDTH("2b. 空容器(min_width生效)", &empty_min, 80, 80);
		}

		// 3. 水平容器：累加子宽 + (n-1)*spacing + padding
		//    3个子节点：50(fixed), 30(fixed), 40(fixed)，spacing=10，padding=5+5
		//    预期：50+30+40 + 2*10 + 10 = 150
		{
				View row = {
						.sizing_rule_horizontal = SIZING_RULE_FIT,
						.axis = AXIS_HORIZONTAL,
						.spacing = 10,
						.padding = { .left = 5, .right = 5 }
				};
				View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 50 };
				View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 30 };
				View c3 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 40 };
				test_add_child(&row, &c1);
				test_add_child(&row, &c2);
				test_add_child(&row, &c3);

				view_fit_width(&row);
				CHECK_WIDTH("3. 水平容器(3子节点)", &row, 150, 150);
		}

		// 4. 水平容器只有 1 个子节点：验证 spacing 不多加（child_count - 1 == 0）
		{
				View row = {
						.sizing_rule_horizontal = SIZING_RULE_FIT,
						.axis = AXIS_HORIZONTAL,
						.spacing = 20,
						.padding = { .left = 4, .right = 6 }
				};
				View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 50 };
				test_add_child(&row, &c1);

				view_fit_width(&row);
				CHECK_WIDTH("4. 水平容器(单子节点)", &row, 60, 60);
		}

		// 5. 垂直容器：取最大子宽 + padding，spacing 不计入宽度
		{
				View col = {
						.sizing_rule_horizontal = SIZING_RULE_FIT,
						.axis = AXIS_VERTICAL,
						.spacing = 99, // 垂直排布，spacing 绝不能影响宽度
						.padding = { .left = 10, .right = 10 }
				};
				View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 40 };
				View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 90 };
				View c3 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 60 };
				test_add_child(&col, &c1);
				test_add_child(&col, &c2);
				test_add_child(&col, &c3);

				view_fit_width(&col);
				CHECK_WIDTH("5. 垂直容器(取最大值)", &col, 110, 110);
		}

		// 6. max_width 截断：同时把 width 和 actual_min_width 压到 max_width
		{
				View box = {
						.sizing_rule_horizontal = SIZING_RULE_FIT,
						.axis = AXIS_HORIZONTAL,
						.max_width = 100
				};
				View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 80 };
				View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 80 };
				test_add_child(&box, &c1);
				test_add_child(&box, &c2);

				view_fit_width(&box);
				CHECK_WIDTH("6. max_width 硬截断", &box, 100, 100);
		}

		// 7. 嵌套树 + 可收缩节点(width != actual_min_width) + 二次重算无状态残留
		{
				View root = { .sizing_rule_horizontal = SIZING_RULE_FIT, .axis = AXIS_VERTICAL, .padding = { .left = 10, .right = 10 } };
				View row  = { .sizing_rule_horizontal = SIZING_RULE_FIT, .axis = AXIS_HORIZONTAL, .spacing = 8 };
				View icon = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 24 };
				// leaf: fitting_size 返回 120，min_width 设为 40（模拟类似文本：首选120，最小40）
				View leaf = { .sizing_rule_horizontal = SIZING_RULE_FIT, .fitting_size = mock_fitting_120, .min_width = 40 };

				test_add_child(&row, &icon);
				test_add_child(&row, &leaf);
				test_add_child(&root, &row);

				view_fit_width(&root);
				// row: width = 24 + 120 + 8 = 152, actual_min = 24 + 40 + 8 = 72
				// root: width = 152 + 20 = 172, actual_min = 72 + 20 = 92
				CHECK_WIDTH("7a. 嵌套行容器", &row, 152, 72);
				CHECK_WIDTH("7b. 嵌套根容器", &root, 172, 92);

				// 模拟下一帧删掉 leaf，重新布局，验证 actual_min_width 能缩回去（不残留旧值）
				icon.next_sibling = NULL;
				view_fit_width(&root);
				// row: 24 / 24, root: 44 / 44
				CHECK_WIDTH("7c. 删子节点后重算", &root, 44, 44);
		}
}

