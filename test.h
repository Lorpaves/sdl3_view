#pragma once

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "View.h"
#include "view_tests.h"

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

   view_grow(parent);

    expect_eq("c1 (FIXED)", c1->width, 50.0f);
    expect_eq("c2 (GROW)",  c2->width, 125.0f);
    expect_eq("c3 (GROW)",  c3->width, 125.0f);

		print_subviews(parent, 0);
		free(parent);
		free(c1);
		free(c2);
		free(c3);
}

