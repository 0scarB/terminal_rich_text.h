#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#define TRT_IMPLEMENTATION
#include "terminal_rich_text.h"

int main(void) {
    char str[128 * 1024];
    char* str_ptr  = str;
    char* str_stop = str + sizeof(str)/sizeof(char);

    uint64_t rich_text_state = 0;

    uint64_t colors_4bit[] = {
        // Foreground colors
        TRT_RESET,
        TRT_COLOR_4BIT_TEXT(TRT_BLACK),
        TRT_COLOR_4BIT_TEXT(TRT_RED),
        TRT_COLOR_4BIT_TEXT(TRT_GREEN),
        TRT_COLOR_4BIT_TEXT(TRT_BLUE),
        TRT_COLOR_4BIT_TEXT(TRT_CYAN),
        TRT_COLOR_4BIT_TEXT(TRT_YELLOW),
        TRT_COLOR_4BIT_TEXT(TRT_MAGENTA),
        TRT_COLOR_4BIT_TEXT(TRT_WHITE),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_BLACK),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_RED),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_GREEN),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_BLUE),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_CYAN),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_YELLOW),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_MAGENTA),
        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_WHITE),
        // Background colors
        TRT_RESET,
        TRT_COLOR_4BIT_BACKGROUND(TRT_BLACK),
        TRT_COLOR_4BIT_BACKGROUND(TRT_RED),
        TRT_COLOR_4BIT_BACKGROUND(TRT_GREEN),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BLUE),
        TRT_COLOR_4BIT_BACKGROUND(TRT_CYAN),
        TRT_COLOR_4BIT_BACKGROUND(TRT_YELLOW),
        TRT_COLOR_4BIT_BACKGROUND(TRT_MAGENTA),
        TRT_COLOR_4BIT_BACKGROUND(TRT_WHITE),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_BLACK),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_RED),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_GREEN),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_BLUE),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_CYAN),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_YELLOW),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_MAGENTA),
        TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_WHITE),

        TRT_RESET,
    };
    uint64_t colors[sizeof(colors_4bit)/sizeof(uint64_t)
                    + 128+1 + 128+1
                    + 6*6*6+1 + 6*6*6+1] = {0};
    int i = 0;
    for (; i < sizeof(colors_4bit)/sizeof(uint64_t); ++i)
        colors[i] = colors_4bit[i];
    colors[i++] = TRT_RESET;
    for (int color_8bit = 0; color_8bit < 256; color_8bit += 2)
        colors[i++] = TRT_COLOR_8BIT_TEXT(color_8bit);
    colors[i++] = TRT_RESET;
    for (int color_8bit = 0; color_8bit < 256; color_8bit += 2)
        colors[i++] = TRT_COLOR_8BIT_BACKGROUND(color_8bit);
    colors[i++] = TRT_RESET;
    for (int r = 0; r <= 256; r += (256 / 5)) {
        r = r >= 256 ? 255 : r;
        for (int g = 0; g <= 256; g += (256 / 5)) {
            g = g >= 256 ? 255 : g;
            for (int b = 0; b <= 256; b += (256 / 5)) {
                b = b >= 256 ? 255 : b;
                colors[i++] = TRT_COLOR_RGB_TEXT(r, g, b);
            }
        }
    }
    colors[i++] = TRT_RESET;
    for (int r = 0; r <= 256; r += (256 / 5)) {
        r = r >= 256 ? 255 : r;
        for (int g = 0; g <= 256; g += (256 / 5)) {
            g = g >= 256 ? 255 : g;
            for (int b = 0; b <= 256; b += (256 / 5)) {
                b = b >= 256 ? 255 : b;
                colors[i++] = TRT_COLOR_RGB_BACKGROUND(r, g, b);
            }
        }
    }

    for (int j = 0; colors[j]; ++j) {
        if (trt_rich(&str_ptr, str_stop, &rich_text_state, colors[j]))
            return EXIT_FAILURE;

        if (   trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_BOLD, "Bold ")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_FAINT, "Faint ")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_ITALIC, "Italic ")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_UNDERLINE, "Underline ")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_STRIKETHROUGH, "Strikethrough ")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_INVERT_COLORS, "Inverted Colors\n")
        )   return EXIT_FAILURE;
    }

    if (write(1, str, str_ptr - str) == -1)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}

