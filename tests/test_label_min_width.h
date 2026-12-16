#pragma once
#include "../utils.h"
#include "../Label.h"
#include <assert.h>


void test_label_min_width() {

	assert(TTF_Init());
	// macOS 系统自带字体（如果路径不存在可换成你本地任意 .ttf）
	TTF_Font *font = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 16.0f);
	assert(font != NULL && "Failed to load font");
	struct {
			const char *name;
			char *input;
			const char *expected_widest;
	} cases[] = {
			// --- 1. 基础边界与 ASCII (1 字节 UTF-8) ---
			{ "空字符串",         "",                          "" },
			{ "纯空白与换行",     "   \t\r\n  ",               "" },
			{ "英文多词",         "Hi Clay LayoutEngine",      "LayoutEngine" },

			// --- 2. 欧洲语言 / 拉丁扩展 (2 字节 UTF-8) ---
			{ "德语变音符",       "Hi Überraschung",           "Überraschung" },
			{ "法语重音",         "Bonjour bibliothèque",      "bibliothèque" },
			{ "西班牙语",         "Hola programación",         "programación" },
			{ "越南语多声调",     "Xin chào chương trình",     "chương" },

			// --- 3. 西里尔 & 希腊字母 (2 字节 UTF-8) ---
			{ "俄语",             "Привет программирование",   "программирование" },
			{ "希腊语",           "Γειά υπολογιστής",          "υπολογιστής" },

			// --- 4. RTL 右到左语言 (2 字节 UTF-8，按空格分词) ---
			{ "阿拉伯语",         "مرحبا بالمبرمجين",          "بالمبرمجين" },
			{ "希伯来语",         "שלום מתכנתים",              "מתכנתים" },

			// --- 5. 东亚语言 (3 字节 UTF-8，检验 is_cjk 范围) ---
			{ "中文简体",         "你好世界",                  "你" },
			{ "中文繁体",         "繁體中文測試",              "繁" },
			{ "日文汉字+假名",    "日本語テスト",              "日" }, // 注：取决于 is_cjk 是否包含平/片假名
			{ "韩文(空格分词)",   "안녕 프로그래밍",            "프로그래밍" }, // 注：如果 is_cjk 包含韩文，预期则是单个字

			// --- 6. 4 字节 UTF-8 (检验 SDL_StepUTF8 步进与 len=4) ---
			{ "Emoji(4字节)",     "a 🚀🎉🎊 b",                "🚀🎉🎊" },
			{ "生僻汉字(Ext-B)",  "a 𠀀 b",                    "𠀀" }, // U+20000，4字节汉字

			// --- 7. 多语种无空格混排压力测试 ---
			{ "德+中+俄混排",     "Über世界Программирование",  "Программирование" },
			{ "英文+中文+Emoji",  "Hi世界🚀Test",              "🚀Test" },
	};

	int total = (int)(sizeof(cases) / sizeof(cases[0]));
	int passed = 0;

	for (int i = 0; i < total; i++) {
			Label lb = { .font = font, .text = cases[i].input };
			float actual = label_get_min_width(&lb);

			int expected = 0;
			if (cases[i].expected_widest[0] != '\0') {
					TTF_GetStringSize(font, cases[i].expected_widest, 0, &expected, NULL);
			}

			bool ok = ((int)actual == expected);
			if (ok) passed++;

			SDL_Log("[%s-%d] %-18s | actual=%.1f, expected=%d | input=\"%s\"",
							ok ? "PASS" : "FAIL", i,
							cases[i].name, actual, expected, cases[i].input);
	}

	// int i = 14;
	// 		Label lb = { .font = font, .text = cases[i].input };
	// 		float actual = label_get_min_width(&lb);
	//
	// 		int expected = 0;
	// 		if (cases[i].expected_widest[0] != '\0') {
	// 				TTF_GetStringSize(font, cases[i].expected_widest, 0, &expected, NULL);
	// 		}
	//
	// 		bool ok = ((int)actual == expected);
	// 		if (ok) passed++;
	//
	// 		SDL_Log("[%s] %-18s | actual=%.1f, expected=%d | input=\"%s\"",
	// 						ok ? "PASS" : "FAIL",
	// 						cases[i].name, actual, expected, cases[i].input);

	TTF_CloseFont(font);
	TTF_Quit();
	SDL_Log("Summary: %d / %d passed", passed, total);
}
