#include <assert.h>
#include <stdio.h>
#include "../Label.h"
#include <math.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

// 浮点数近似比较辅助宏
#define ASSERT_FLOAT_EQ(a, b) assert(fabsf((a) - (b)) < 0.01f)

// 辅助函数：打印每一行切分结果，方便肉眼核对
static void debug_print_lines(const char *test_name, const Label *label) {
    printf("[%s] width=%.1f -> lines=%d, height=%.1f\n",
           test_name, label->base.width, label->line_nums, label->base.height);
    for (int i = 0; i < label->line_nums; i++) {
        printf("  Line %d (w=%.1f, len=%zu): \"%.*s\"\n",
               i,
               label->lines[i].width,
               label->lines[i].length,
               (int)label->lines[i].length,
               label->text + label->lines[i].start_index);
    }
}

void run_wrap_text_tests(void) {
    assert(TTF_Init() && "TTF_Init failed");

    // macOS 系统自带字体（如果路径不存在可换成你本地任意 .ttf）
    TTF_Font *font = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 16.0f);
    assert(font != NULL && "Failed to load font");

    int line_skip = TTF_GetFontLineSkip(font);

    // =========================================================
    // 测试 1：宽度足够大 -> 不换行（单行）
    // =========================================================
    {
        Label lbl = {
            .base = { .width = 500.0f },
            .font = font,
            .text = "Hello Clay",
            .line_spacing = 4.0f, // 单行时 line_spacing 不应生效
        };
        label_wrap_lines(&lbl, lbl.base.width);
        debug_print_lines("Test 1: Single Line", &lbl);

        assert(lbl.line_nums == 1);
        assert(lbl.lines[0].start_index == 0);
        assert(lbl.lines[0].length == SDL_strlen(lbl.text));
        assert(lbl.lines[0].width > 0 && lbl.lines[0].width <= 500.0f);
        ASSERT_FLOAT_EQ(lbl.base.height, (float)line_skip);

        free(lbl.lines);
    }

    // =========================================================
    // 测试 2：多行换行 + 自定义 line_spacing 高度验证
    // =========================================================
    {
        Label lbl = {
            .base = { .width = 100.0f },
            .font = font,
            .text = "The quick brown fox jumps over the lazy dog",
            .line_spacing = 6.0f,
        };
        label_wrap_lines(&lbl, lbl.base.width);
        debug_print_lines("Test 2: Multi Line", &lbl);

        assert(lbl.line_nums > 1);

        // 验证所有行拼起来的总长度 == 原字符串长度（不丢字、不多字）
        size_t sum_len = 0;
        for (int i = 0; i < lbl.line_nums; i++) {
            assert(lbl.lines[i].start_index == sum_len);
            assert(lbl.lines[i].width <= 100.0f);
            sum_len += lbl.lines[i].length;
        }
        assert(sum_len == SDL_strlen(lbl.text));

        // 验证总高度公式
        float expected_h = (float)(line_skip * lbl.line_nums)
                         + (float)(lbl.line_nums - 1) * lbl.line_spacing;
        ASSERT_FLOAT_EQ(lbl.base.height, expected_h);

        free(lbl.lines);
    }

    // =========================================================
    // 测试 3：边界条件 -> 空字符串 ""
    // =========================================================
    {
        Label lbl = {
            .base = { .width = 200.0f },
            .font = font,
            .text = "",
            .line_spacing = 5.0f,
        };
        label_wrap_lines(&lbl, lbl.base.width);
        debug_print_lines("Test 3: Empty String", &lbl);

        assert(lbl.line_nums == 0);
        assert(lbl.lines == NULL);
        ASSERT_FLOAT_EQ(lbl.base.height, 0.0f);
    }

    // =========================================================
    // 测试 4：边界条件 -> 极窄宽度（比单个字符还窄，防死循环）
    // =========================================================
    {
        Label lbl = {
            .base = { .width = 1.0f },
            .font = font,
            .text = "ABCD",
            .line_spacing = 0.0f,
        };
        label_wrap_lines(&lbl,  lbl.base.width);
        debug_print_lines("Test 4: Ultra Narrow", &lbl);

        // 宽度 1px 放不下任何字符，兜底逻辑每次推进 1 字节，应切成 4 行
        assert(lbl.line_nums == 4);
        ASSERT_FLOAT_EQ(lbl.base.height, (float)(line_skip * 4));

        free(lbl.lines);
    }

    // =========================================================
    // 测试 5：模拟窗口缩放 -> 对同一个 Label 反复调用 label_wrap_lines
    // =========================================================
    {
        Label lbl = {
            .base = { .width = 80.0f },
            .font = font,
            .text = "Resize test for layout engine",
            .line_spacing = 2.0f,
        };

        // 第一次：窄窗口
        label_wrap_lines(&lbl,  lbl.base.width);
        int narrow_lines = lbl.line_nums;
        assert(narrow_lines > 1);

        // 第二次：拉宽窗口（测试旧 lines 是否正确释放且行数减少）
        lbl.base.width = 500.0f;
        label_wrap_lines(&lbl, lbl.base.width);
        assert(lbl.line_nums == 1);
        ASSERT_FLOAT_EQ(lbl.base.height, (float)line_skip);

        free(lbl.lines);
    }

    TTF_CloseFont(font);
    TTF_Quit();
    printf("\nAll label_wrap_lines tests passed!\n");
}

