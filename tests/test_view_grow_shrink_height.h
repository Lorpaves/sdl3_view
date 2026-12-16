#pragma once
#include "../View.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// 如果你的工程里已有这些头文件和定义，直接 include 你的头文件即可
// 这里假设非 GROW 规则为 SIZING_RULE_FIT / SIZING_RULE_FIXED，按你实际枚举名替换

#define ASSERT_EQF(actual, expected)                                      \
    do {                                                                       \
        float _a = (actual);                                                   \
        float _e = (expected);                                                 \
        if (fabsf(_a - _e) > 0.02f) {                                          \
            fprintf(stderr, "FAIL [%s:%d]: %s = %.3f, expected %.3f\n",        \
                    __func__, __LINE__, #actual, _a, _e);                      \
            assert(0);                                                         \
        }                                                                      \
    } while (0)

// ============================================================
// Test 1: 水平轴 GROW（常规撑满、max_height 截断、actual_min_height 托底、max 优先于 actual_min）
// ============================================================
static void test_horizontal_grow(void) {
    // 场景 A：父容器足够高 (available = 200 - 10 - 10 = 180)
    View parent = {0};
    parent.axis = AXIS_HORIZONTAL;
    parent.height = 200;
    parent.padding.top = 10;
    parent.padding.bottom = 10;

    View c1 = {0}; // 普通 GROW -> 180
    c1.sizing_rule_vertical = SIZING_RULE_GROW;
    c1.height = 30;
    c1.actual_min_height = 30;

    View c2 = {0}; // 带 max_height 的 GROW -> 100
    c2.sizing_rule_vertical = SIZING_RULE_GROW;
    c2.height = 30;
    c2.actual_min_height = 30;
    c2.max_height = 100;

    View c3 = {0}; // 极端情况：max_height(80) < actual_min_height(120) -> 80
    c3.sizing_rule_vertical = SIZING_RULE_GROW;
    c3.height = 30;
    c3.actual_min_height = 120;
    c3.max_height = 80;

    View c4 = {0}; // 非 GROW 且未溢出 -> 保持 50
    c4.sizing_rule_vertical = SIZING_RULE_FIT;
    c4.height = 50;
    c4.actual_min_height = 20;

    view_add_subview(&parent, &c1);
    view_add_subview(&parent, &c2);
    view_add_subview(&parent, &c3);
    view_add_subview(&parent, &c4);

    view_grow_shrink_height(&parent);

   	ASSERT_EQF(c1.height, 180.0f);
   	ASSERT_EQF(c2.height, 100.0f);
   	ASSERT_EQF(c3.height, 80.0f);
   	ASSERT_EQF(c4.height, 50.0f);

    // 场景 B：父容器很矮 (available = 50 - 10 - 10 = 30)
    View parent2 = {0};
    parent2.axis = AXIS_HORIZONTAL;
    parent2.height = 50;
    parent2.padding.top = 10;
    parent2.padding.bottom = 10;

    View b1 = {0}; // GROW 被 actual_min_height 托底 -> 60
    b1.sizing_rule_vertical = SIZING_RULE_GROW;
    b1.height = 20;
    b1.actual_min_height = 60;

    View b2 = {0}; // 极端情况：available(30) < max(80) < actual_min(100) -> 80
    b2.sizing_rule_vertical = SIZING_RULE_GROW;
    b2.height = 20;
    b2.actual_min_height = 100;
    b2.max_height = 80;

    view_add_subview(&parent2, &b1);
    view_add_subview(&parent2, &b2);

    view_grow_shrink_height(&parent2);

   	ASSERT_EQF(b1.height, 60.0f);
   	ASSERT_EQF(b2.height, 80.0f);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 2: 水平轴 SHRINK（溢出压缩、actual_min 保护、FIXED 保护、padding 大于 height 防负）
// ============================================================
static void test_horizontal_shrink(void) {
    View parent = {0};
    parent.axis = AXIS_HORIZONTAL;
    parent.height = 100;
    parent.padding.top = 10;
    parent.padding.bottom = 10; // available = 80

    View c1 = {0}; // FIT 溢出，底线足够低 -> 缩到 80
    c1.sizing_rule_vertical = SIZING_RULE_FIT;
    c1.height = 120;
    c1.actual_min_height = 40;

    View c2 = {0}; // FIT 溢出，撞底线 -> 缩到 90
    c2.sizing_rule_vertical = SIZING_RULE_FIT;
    c2.height = 120;
    c2.actual_min_height = 90;

    View c3 = {0}; // FIXED (actual_min == height) -> 保持 120
    c3.sizing_rule_vertical = SIZING_RULE_FIXED;
    c3.height = 120;
    c3.actual_min_height = 120;

    View c4 = {0}; // 未溢出 -> 保持 50
    c4.sizing_rule_vertical = SIZING_RULE_FIT;
    c4.height = 50;
    c4.actual_min_height = 20;

    view_add_subview(&parent, &c1);
    view_add_subview(&parent, &c2);
    view_add_subview(&parent, &c3);
    view_add_subview(&parent, &c4);

    view_grow_shrink_height(&parent);

   	ASSERT_EQF(c1.height, 80.0f);
   	ASSERT_EQF(c2.height, 90.0f);
   	ASSERT_EQF(c3.height, 120.0f);
   	ASSERT_EQF(c4.height, 50.0f);

    // padding > height 防负数
    View parent_neg = {0};
    parent_neg.axis = AXIS_HORIZONTAL;
    parent_neg.height = 10;
    parent_neg.padding.top = 20;
    parent_neg.padding.bottom = 20; // available = maxf(0, -30) = 0

    View cn = {0};
    cn.sizing_rule_vertical = SIZING_RULE_FIT;
    cn.height = 50;
    cn.actual_min_height = 0;

    view_add_subview(&parent_neg, &cn);
    view_grow_shrink_height(&parent_neg);
   	ASSERT_EQF(cn.height, 0.0f);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 3: 垂直轴 GROW（阶梯补齐 + padding + spacing）
// ============================================================
static void test_vertical_grow_equalize(void) {
    View parent = {0};
    parent.axis = AXIS_VERTICAL;
    parent.height = 300;
    parent.padding.top = 10;
    parent.padding.bottom = 10;
    parent.spacing = 10; // 3 个子节点 -> 2 个间距 = 20

    View c1 = {0}; // FIXED: 40
    c1.sizing_rule_vertical = SIZING_RULE_FIXED;
    c1.height = 40;
    c1.actual_min_height = 40;

    View c2 = {0}; // GROW: 20 -> 先补齐到 60，再和 c3 平分剩余 100 -> 110
    c2.sizing_rule_vertical = SIZING_RULE_GROW;
    c2.height = 20;
    c2.actual_min_height = 20;

    View c3 = {0}; // GROW: 60 -> 和 c2 平分剩余 100 -> 110
    c3.sizing_rule_vertical = SIZING_RULE_GROW;
    c3.height = 60;
    c3.actual_min_height = 60;

    view_add_subview(&parent, &c1);
    view_add_subview(&parent, &c2);
    view_add_subview(&parent, &c3);

    view_grow_shrink_height(&parent);

   	ASSERT_EQF(c1.height, 40.0f);
   	ASSERT_EQF(c2.height, 110.0f);
   	ASSERT_EQF(c3.height, 110.0f);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 4: 垂直轴 GROW 撞到 max_height（剩余空间转给其他 GROW）
// ============================================================
static void test_vertical_grow_max_cap(void) {
    View parent = {0};
    parent.axis = AXIS_VERTICAL;
    parent.height = 200;

    View c1 = {0}; // 上限 70
    c1.sizing_rule_vertical = SIZING_RULE_GROW;
    c1.height = 20;
    c1.max_height = 70;

    View c2 = {0}; // 无上限 -> 吃掉 c1 吃不下的部分 -> 130
    c2.sizing_rule_vertical = SIZING_RULE_GROW;
    c2.height = 20;

    view_add_subview(&parent, &c1);
    view_add_subview(&parent, &c2);

    view_grow_shrink_height(&parent);

   	ASSERT_EQF(c1.height, 70.0f);
   	ASSERT_EQF(c2.height, 130.0f);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 5: 垂直轴 SHRINK（阶梯削峰 + actual_min 截断 + FIXED 保护 + 溢出不死循环）
// ============================================================
static void test_vertical_shrink(void) {
    View parent = {0};
    parent.axis = AXIS_VERTICAL;
    parent.height = 200;
    parent.spacing = 10; // 3 个子节点 -> 20

    View c1 = {0}; // 120 -> 削到 100 撞底停止
    c1.sizing_rule_vertical = SIZING_RULE_FIT;
    c1.height = 120;
    c1.actual_min_height = 100;

    View c2 = {0}; // 100 -> 继续吃剩下的溢出，削到 20 撞底停止
    c2.sizing_rule_vertical = SIZING_RULE_FIT;
    c2.height = 100;
    c2.actual_min_height = 20;

    View c3 = {0}; // FIXED 80 -> 纹丝不动
    c3.sizing_rule_vertical = SIZING_RULE_FIXED;
    c3.height = 80;
    c3.actual_min_height = 80;

    view_add_subview(&parent, &c1);
    view_add_subview(&parent, &c2);
    view_add_subview(&parent, &c3);

    view_grow_shrink_height(&parent);

   	ASSERT_EQF(c1.height, 100.0f);
   	ASSERT_EQF(c2.height, 20.0f);
   	ASSERT_EQF(c3.height, 80.0f);

    // 专项场景：同高度下，一个可缩 FIT 和一个不可缩 FIXED 并存
    View parent2 = {0};
    parent2.axis = AXIS_VERTICAL;
    parent2.height = 150;

    View s1 = {0}; // 可缩 -> 100 缩到 50
    s1.sizing_rule_vertical = SIZING_RULE_FIT;
    s1.height = 100;
    s1.actual_min_height = 30;

    View s2 = {0}; // 同高 FIXED -> 保持 100
    s2.sizing_rule_vertical = SIZING_RULE_FIXED;
    s2.height = 100;
    s2.actual_min_height = 100;

    view_add_subview(&parent2, &s1);
    view_add_subview(&parent2, &s2);

    view_grow_shrink_height(&parent2);

   	ASSERT_EQF(s1.height, 50.0f);
   	ASSERT_EQF(s2.height, 100.0f);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 6: 边界防死循环（全员触达上限仍剩空间 / 无子元素）
// ============================================================
static void test_vertical_termination(void) {
    View parent = {0};
    parent.axis = AXIS_VERTICAL;
    parent.height = 500;

    View c1 = {0};
    c1.sizing_rule_vertical = SIZING_RULE_GROW;
    c1.height = 50;
    c1.max_height = 100;

    view_add_subview(&parent, &c1);
    view_grow_shrink_height(&parent);
   	ASSERT_EQF(c1.height, 100.0f);

    // 空容器不崩溃
    View empty = {0};
    empty.axis = AXIS_VERTICAL;
    empty.height = 100;
    view_grow_shrink_height(&empty);

    printf("PASS: %s\n", __func__);
}

// ============================================================
// Test 7: 嵌套递归（父 VERTICAL GROW -> 子 HORIZONTAL GROW & SHRINK）
// ============================================================
static void test_nested_recursion(void) {
    View root = {0};
    root.axis = AXIS_VERTICAL;
    root.height = 200;

    View header = {0};
    header.sizing_rule_vertical = SIZING_RULE_FIXED;
    header.height = 50;
    header.actual_min_height = 50;

    View body = {0};
    body.axis = AXIS_HORIZONTAL;
    body.sizing_rule_vertical = SIZING_RULE_GROW;
    body.height = 20;
    body.actual_min_height = 20;
    body.padding.top = 10;
    body.padding.bottom = 10; // GROW 后 height=150 -> available=130

    View left_panel = {0};
    left_panel.sizing_rule_vertical = SIZING_RULE_GROW;
    left_panel.height = 10;
    left_panel.actual_min_height = 10;

    View right_panel = {0};
    right_panel.sizing_rule_vertical = SIZING_RULE_FIT;
    right_panel.height = 200; // 溢出 -> 缩到 130
    right_panel.actual_min_height = 40;

    view_add_subview(&body, &left_panel);
    view_add_subview(&body, &right_panel);
    view_add_subview(&root, &header);
    view_add_subview(&root, &body);

    view_grow_shrink_height(&root);

   	ASSERT_EQF(header.height, 50.0f);
   	ASSERT_EQF(body.height, 150.0f);
   	ASSERT_EQF(left_panel.height, 130.0f);
   	ASSERT_EQF(right_panel.height, 130.0f);

    printf("PASS: %s\n", __func__);
}

void run_grow_shrink_height_tests(void) {
    test_horizontal_grow();
    test_horizontal_shrink();
    test_vertical_grow_equalize();
    test_vertical_grow_max_cap();
    test_vertical_shrink();
    test_vertical_termination();
    test_nested_recursion();
    printf("ALL 7 TESTS PASSED!\n");
}
