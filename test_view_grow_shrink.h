#pragma once

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "View.h"
#include "view_tests.h"
#include "test_label_wrap_lines.h"

void expect_eq(char *name, float actual, float expected) {
	if (fabsf(actual - expected) > 0.01f) {
			printf("❌ FAIL [%s]: got %.2f, expected %.2f\n", name, actual, expected);
			assert(0);
	} else {
			printf("✅ PASS [%s]: %.2f\n", name, actual);
	}
}
// 用例 1：横向 Grow（测试“倒水”拉平 + 忽略 FIXED）
void test_horizontal_grow(void) {
    printf("\n--- Test 1: Horizontal Grow ---\n");
		View *parent = view_create("Parent");
		parent->axis = AXIS_HORIZONTAL;
		parent->sizing_rule_horizontal = SIZING_RULE_FIXED;
		parent->width = 300;
    View *c1 = view_create("c1");

		c1->sizing_rule_horizontal = SIZING_RULE_FIXED;
			c1->width = 50;
		c1->min_width = 50; 
		c1->axis = AXIS_HORIZONTAL;
		

    View *c2 = view_create("c2");
		c2->sizing_rule_horizontal = SIZING_RULE_GROW;
		c2->width = 20;
		c2->axis = AXIS_HORIZONTAL;
    View *c3 = view_create("c3");
		c3->sizing_rule_horizontal = SIZING_RULE_GROW;
		c3->width = 50;
		c3->min_width = 50; 
		c3->axis = AXIS_HORIZONTAL;

		view_add_subview(parent, c1);
		view_add_subview(parent, c2);
		view_add_subview(parent, c3);

	  view_grow_shrink_width(parent);

    expect_eq("c1 (FIXED)", c1->width, 50.0f);
    expect_eq("c2 (GROW)",  c2->width, 125.0f);
    expect_eq("c3 (GROW)",  c3->width, 125.0f);

		print_subviews(parent, 0);
		free(parent);
		free(c1);
		free(c2);
		free(c3);
}

// 用例 1：基础横向 Shrink（验证“削山头”拉平 + 保护 FIXED 不被压扁）
void test_shrink_basic(void) {
    printf("\n--- Test 2: Basic Horizontal Shrink ---\n");
    View parent = { .axis = AXIS_HORIZONTAL, .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 200 };
    View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIT,   .width = 150, .actual_min_width = 30 };
    View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 80,  .actual_min_width = 80 };
    View c3 = { .sizing_rule_horizontal = SIZING_RULE_FIT,   .width = 70,  .actual_min_width = 20 };

		view_add_subview(&parent, &c1);
		view_add_subview(&parent, &c2);
		view_add_subview(&parent, &c3);

    view_grow_shrink_width(&parent);

    // c1 先从 150 削到 70，再和 c3 一起平分剩下的 -20
    expect_eq("c1 (FIT shrunk)", c1.width, 60.0f);
    expect_eq("c2 (FIXED kept)", c2.width, 80.0f);
    expect_eq("c3 (FIT shrunk)", c3.width, 60.0f);
}

// 用例 2：中途撞到 actual_min_width 下限（验证移出收缩名单，剩余溢出由兄弟继续承担）
void test_shrink_hit_min_limit(void) {
    printf("\n--- Test 3: Hit actual_min_width Limit ---\n");
    View parent = { .axis = AXIS_HORIZONTAL, .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 150 };
    View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIT, .width = 120, .actual_min_width = 90 };
    View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIT, .width = 100, .actual_min_width = 30 };

		view_add_subview(&parent, &c1);
		view_add_subview(&parent, &c2);

    view_grow_shrink_width(&parent);

    // c1 缩到 90 后触底停住，剩下的溢出全由 c2 吃掉（150 - 90 = 60）
    expect_eq("c1 (clamped at min)", c1.width, 90.0f);
    expect_eq("c2 (absorbs rest)",   c2.width, 60.0f);
}

// 用例 3：带 padding 和 spacing 的横向 Shrink
void test_shrink_padding_and_spacing(void) {
    printf("\n--- Test 4: Padding & Spacing ---\n");
    View parent = {
        .axis = AXIS_HORIZONTAL,
        .sizing_rule_horizontal = SIZING_RULE_FIXED,
        .width = 200,
        .padding = { .left = 10, .right = 10 }, // 扣 20
        .spacing = 15                           // 3 个子元素有 2 个间隙，扣 30，可用空间 = 150
    };
    View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIT, .width = 100, .actual_min_width = 20 };
    View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIT, .width = 100, .actual_min_width = 20 };
    View c3 = { .sizing_rule_horizontal = SIZING_RULE_FIT, .width = 100, .actual_min_width = 20 };

		view_add_subview(&parent, &c1);
		view_add_subview(&parent, &c2);
		view_add_subview(&parent, &c3);

    view_grow_shrink_width(&parent);

    expect_eq("c1", c1.width, 50.0f);
    expect_eq("c2", c2.width, 50.0f);
    expect_eq("c3", c3.width, 50.0f);
}

// 用例 4：纵向容器的水平 Shrink（验证可用宽度压窄 + 下限保护）
void test_shrink_vertical_container(void) {
    printf("\n--- Test 5: Vertical Container Shrink ---\n");
    View parent = {
        .axis = AXIS_VERTICAL,
        .sizing_rule_horizontal = SIZING_RULE_FIXED,
        .width = 200,
        .padding = { .left = 10, .right = 10 } // 可用宽度 = 180
    };
    View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIT,   .width = 300, .actual_min_width = 50 };
    View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIT,   .width = 250, .actual_min_width = 190 };
    View c3 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 220, .actual_min_width = 220 };

		view_add_subview(&parent, &c1);
		view_add_subview(&parent, &c2);
		view_add_subview(&parent, &c3);

    view_grow_shrink_width(&parent);

    expect_eq("c1 (shrunk to available)",    c1.width, 180.0f);
    expect_eq("c2 (clamped by min_width)",   c2.width, 190.0f);
    expect_eq("c3 (FIXED kept unchanged)",   c3.width, 220.0f);
}

// 用例 5：死循环压力测试（所有子元素都锁死在下限，程序必须瞬间退出）
void test_shrink_all_locked(void) {
    printf("\n--- Test 5: All Locked (No Infinite Loop) ---\n");
    View parent = { .axis = AXIS_HORIZONTAL, .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 100 };
    View c1 = { .sizing_rule_horizontal = SIZING_RULE_FIXED, .width = 80, .actual_min_width = 80 };
    View c2 = { .sizing_rule_horizontal = SIZING_RULE_FIT,   .width = 60, .actual_min_width = 60 };

		view_add_subview(&parent, &c1);
		view_add_subview(&parent, &c2);

    view_grow_shrink_width(&parent);

    expect_eq("c1 (unchanged)", c1.width, 80.0f);
    expect_eq("c2 (unchanged)", c2.width, 60.0f);
}

void test(){
	test_horizontal_grow();
	test_shrink_basic();
	test_shrink_hit_min_limit();
	test_shrink_padding_and_spacing();
	test_shrink_vertical_container();
	test_shrink_all_locked();
	run_wrap_text_tests();
}
