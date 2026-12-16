#pragma once

#include "../View.h"
#include <math.h>

static bool float_eq(float a, float b) {
    return fabsf(a - b) < 0.01f;
}
#define CHECK_HEIGHT(name, view, exp_h, exp_min_h) do { \
    bool ok = float_eq((view)->height, (exp_h)) && float_eq((view)->actual_min_height, (exp_min_h)); \
    SDL_Log("[%s] %-24s | height=%.1f(exp %.1f), actual_min=%.1f(exp %.1f)", \
            ok ? "PASS" : "FAIL", (name), \
            (view)->height, (float)(exp_h), \
            (view)->actual_min_height, (float)(exp_min_h)); \
} while (0)

// 模拟一个“宽度越窄、换行越多、高度越高”的文本 fitting_size
static Size mock_wrap_text(View *v, float max_w, float max_h) {
    (void)v; (void)max_h;
    if (max_w < 0.0f) return (Size){ .width = 0, .height = -999.0f }; // 专门抓负数宽度 Bug
    if (max_w == 0.0f) return (Size){ .width = 0, .height = 20.0f };
    // 假设单行需要 200px 宽，每行高 20px
    float lines = ceilf(200.0f / max_w);
    return (Size){ .width = max_w, .height = lines * 20.0f };
}

// 模拟 ScrollView 的 get_min_height 钩子
static float mock_min_h_50(View *v) {
    (void)v;
    return 50.0f;
}

void test_view_fit_height(void) {
    // 0. NULL 安全测试（不崩溃即通过）
    view_fit_height(NULL);

    // 1. FIXED 父容器：height 不受子节点和自身 padding 影响，但子节点仍会被递归计算
    {
        View root = {
            .sizing_rule_vertical = SIZING_RULE_FIXED,
            .height = 100,
            .padding = { .top = 10, .bottom = 10 }
        };
        View child = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .padding = { .top = 8, .bottom = 12 }
        };
        view_add_subview(&root, &child);

        view_fit_height(&root);
        CHECK_HEIGHT("1a. Fixed 父容器(不加pad)", &root, 100, 100);
        CHECK_HEIGHT("1b. Fixed 下的子容器", &child, 20, 20);
    }

    // 2. 空 FIT 容器：验证垂直容器空子节点不会算出负 spacing，以及 min_height 生效
    {
        View empty_col = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .spacing = 30, // 空容器绝不能变成 -30
            .padding = { .top = 6, .bottom = 14 }
        };
        view_fit_height(&empty_col);
        CHECK_HEIGHT("2a. 空垂直容器(防负spacing)", &empty_col, 20, 20);

        View empty_min = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .padding = { .top = 6, .bottom = 14 },
            .min_height = 80
        };
        view_fit_height(&empty_min);
        CHECK_HEIGHT("2b. 空容器(min_height生效)", &empty_min, 80, 80);
    }

    // 3. 垂直容器（3子节点）：50+30+40 + 2*10 + (5+5) = 150
    {
        View col = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .spacing = 10,
            .padding = { .top = 5, .bottom = 5 }
        };
        View c1 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 50 };
        View c2 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 30 };
        View c3 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 40 };
        view_add_subview(&col, &c1);
        view_add_subview(&col, &c2);
        view_add_subview(&col, &c3);

        view_fit_height(&col);
        CHECK_HEIGHT("3. 垂直容器(3子节点)", &col, 150, 150);
    }

    // 4. 垂直容器（单子节点）：验证 spacing 不多加
    {
        View col = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .spacing = 20,
            .padding = { .top = 4, .bottom = 6 }
        };
        View c1 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 50 };
        view_add_subview(&col, &c1);

        view_fit_height(&col);
        CHECK_HEIGHT("4. 垂直容器(单子节点)", &col, 60, 60);
    }

    // 5. 水平容器：取最高子节点 + 上下 padding，spacing 不计入高度
    {
        View row = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_HORIZONTAL,
            .spacing = 99,
            .padding = { .top = 10, .bottom = 10 }
        };
        View c1 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 40 };
        View c2 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 90 };
        View c3 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 60 };
        view_add_subview(&row, &c1);
        view_add_subview(&row, &c2);
        view_add_subview(&row, &c3);

        view_fit_height(&row);
        do {
          _Bool ok = float_eq((&row)->height, (110)) &&
                     float_eq((&row)->actual_min_height, (110));
          SDL_Log(
              "[%s] %-24s | height=%.1f(exp %.1f), actual_min=%.1f(exp %.1f)",
              ok ? "PASS" : "FAIL", ("5. 水平容器(取最大值)"), (&row)->height,
              (float)(110), (&row)->actual_min_height, (float)(110));
        } while (0);
    }

    // 6. max_height 硬截断
    {
        View box = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .max_height = 100
        };
        View c1 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 80 };
        View c2 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 80 };
        view_add_subview(&box, &c1);
        view_add_subview(&box, &c2);

        view_fit_height(&box);
        CHECK_HEIGHT("6. max_height 硬截断", &box, 100, 100);
    }

    // 7. 叶子节点 fitting_size：验证扣掉左右 padding、换行增高、以及 width < padding 防负数
    {
        View text = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .width = 120, // 扣掉左右 padding(20) 后可用宽 100 -> 2行 -> 内容高 40
            .padding = { .left = 10, .right = 10, .top = 5, .bottom = 5 },
            .fitting_size = mock_wrap_text
        };
        view_fit_height(&text);
        CHECK_HEIGHT("7a. 换行文本(宽120->2行)", &text, 50, 50);

        text.width = 70; // 扣掉左右 padding(20) 后可用宽 50 -> 4行 -> 内容高 80
        view_fit_height(&text);
        CHECK_HEIGHT("7b. 换行文本(宽70->4行)", &text, 90, 90);

        View tiny = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .width = 10, // 小于左右 padding 之和(30)，应夹紧成 0 而不是传 -20
            .padding = { .left = 15, .right = 15 },
            .fitting_size = mock_wrap_text
        };
        view_fit_height(&tiny);
        CHECK_HEIGHT("7c. 宽度小于padding防负数", &tiny, 20, 20);
    }

    // 8. get_min_height 钩子（模拟 ScrollView）+ 嵌套向上汇总 + 删子节点重算
    {
        View root = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .spacing = 8,
            .padding = { .top = 10, .bottom = 10 }
        };
        View header = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 40 };
        View scroll = {
            .sizing_rule_vertical = SIZING_RULE_FIT,
            .axis = AXIS_VERTICAL,
            .padding = { .top = 5, .bottom = 5 },
            .get_min_height = mock_min_h_50 // 覆盖内容最小高度为 50
        };
        View item1 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 120 };
        View item2 = { .sizing_rule_vertical = SIZING_RULE_FIXED, .height = 180 };

        view_add_subview(&scroll, &item1);
        view_add_subview(&scroll, &item2);
        view_add_subview(&root, &header);
        view_add_subview(&root, &scroll);

        view_fit_height(&root);
        // scroll: h = 300 + 10 = 310, min_h = 50 + 10 = 60
        // root:   h = 40 + 310 + 8 + 20 = 378, min_h = 40 + 60 + 8 + 20 = 128
        CHECK_HEIGHT("8a. ScrollView(钩子生效)", &scroll, 310, 60);
        CHECK_HEIGHT("8b. 嵌套根容器汇总", &root, 378, 128);

        // 删掉 scroll 重新算，验证不残留旧高度
        header.next_sibling = NULL;
        view_fit_height(&root);
        CHECK_HEIGHT("8c. 删子节点后重算", &root, 60, 60);
    }
}
