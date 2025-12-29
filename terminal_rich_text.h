/**== Terminal Rich-Text C-Library ==

A string-builder for generating rich-textual-output for terminals, supporting
Select Graphic Rendition ANSI-escape-sequences (see
https://en.wikipedia.org/wiki/ANSI_escape_code#Select_Graphic_Rendition_parameters
); implemented as a single-header C-library.

-- IMPORTANT NOTICE --

CURRENTLY NOT WELL TESTED! FOR NOW, ONLY USE THIS LIBRARY IF YOU'RE WILLING TO
UNDERSTANDING THE CODE AND FIXING BUGS YOURSELF!

-- Including the Library in your code --

1. Copy the file terminal_rich_text.h into your code-base.

2. Include the library in code:

    // Tell the C-compiler to generate instructions-code for the library
    // implementation, while processing the header.
    #define TRT_IMPLEMENTATION
    //
    //  Only add the above line in ONE single file in your code-base!
    //  (Or once for each entry-point; in which case you probably know what
    //   you're doing anyway.)
    //  In contrast, the include directive `#include trt.h` can be used
    //  in multiple source-code files.
    //
    //  See https://github.com/nothings/stb/blob/master/docs/stb_howto.txt
    //  for more information on the single-header-file-library concept.
    //
    #include terminal_rich_text.h

-- Example Usage --

#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#define TRT_IMPLEMENTATION
#include "terminal_rich_text.h"

int main(void) {
    char str[4096];
    char* str_ptr  = str;
    char* str_stop = str + sizeof(str)/sizeof(char);

    uint64_t rich_text_state = 0;

    uint64_t colors_instruction[] = {
        TRT_COLOR_4BIT_TEXT(TRT_BLACK),
        TRT_COLOR_4BIT_TEXT(TRT_WHITE),
        TRT_COLOR_4BIT_TEXT(TRT_RED),

        TRT_COLOR_4BIT_TEXT(TRT_BRIGHT|TRT_BLUE),
        TRT_COLOR_4BIT_BACKGROUND(TRT_CYAN),
        TRT_RESET,

        TRT_COLOR_8BIT_TEXT(42),
        TRT_COLOR_RGB_TEXT(42, 111, 222),

        TRT_COLOR_RGB_TEXT(1, 2, 3)|TRT_COLOR_4BIT_BACKGROUND(TRT_BRIGHT|TRT_WHITE)
    };
    for (int i = 0; i < sizeof(colors_instruction)/sizeof(uint64_t); ++i) {
        if (trt_rich(&str_ptr, str_stop, &rich_text_state, colors_instruction[i]))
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
                             TRT_INVERT_COLORS, "Inverted Colors")
            || trt_rich_text(&str_ptr, str_stop, &rich_text_state,
                             TRT_BOLD|TRT_UNDERLINE, "Bold Underline\n")
        )   return EXIT_FAILURE;
    }

    if (write(1, str, str_ptr - str) == -1)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}

-- API Documentation --

See header definitions.


-- License (MIT) --

Copyright (c) 2025 Oscar Butler-Aldridge

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
**/

#ifndef TERMINAL_RICH_TEXT_H
#define TERMINAL_RICH_TEXT_H

typedef __UINT64_TYPE__ trt_u64;

#define TRT_CONTROL_SEQUENCE_INTRODUCER "\e["

/** 3-bit color-index of black. **/
#define TRT_BLACK                                            0
/** 3-bit color-index of red. **/
#define TRT_RED                                              1
/** 3-bit color-index of green. **/
#define TRT_GREEN                                            2
/** 3-bit color-index of yellow. **/
#define TRT_YELLOW                                           3
/** 3-bit color-index of blue. **/
#define TRT_BLUE                                             4
/** 3-bit color-index of magenta. **/
#define TRT_MAGENTA                                          5
/** 3-bit color-index of cyan. **/
#define TRT_CYAN                                             6
/** 3-bit color-index of white. **/
#define TRT_WHITE                                            7
/** High 4th-bit in a color-index. When the bit is set,
  * the color is flagged as being as bright / high-intensity. **/
#define TRT_BRIGHT                                           8
/** Flag the foreground color as having 4-bit index value:
  *     indices 0-7 : eight 3-bit "standard" colors
  *     indices 8-15: eight 3-bit bright / high-intensity colors **/
#define TRT_FOREGROUND_COLOR_IS_4BIT (trt_u64)0x01000000000000ULL
/** Flag the background color as having 4-bit index value.
  *     indices 0-7 : eight 3-bit "standard" colors
  *     indices 8-15: eight 3-bit bright / high-intensity colors **/
#define TRT_BACKGROUND_COLOR_IS_4BIT (trt_u64)0x02000000000000ULL
/** Flag the foreground color as having 8-bit index value:
  *     indices   0-7  : eight 3-bit "standard" colors
  *     indices   8-15 : eight 3-bit bright / high-intensity colors
  *     indices  16-231: 6x6x6 RGB colors
  *     indices 232-255: 24 gray hues, from dark to light **/
#define TRT_FOREGROUND_COLOR_IS_8BIT (trt_u64)0x04000000000000ULL
/** Flag the background color as having 8-bit index value:
  *     indices   0-7  : eight 3-bit "standard" colors
  *     indices   8-15 : eight 3-bit bright / high-intensity colors
  *     indices  16-231: 6x6x6 RGB colors
  *     indices 232-255: 24 gray hues, from dark to light **/
#define TRT_BACKGROUND_COLOR_IS_8BIT (trt_u64)0x08000000000000ULL
/** Flag the foreground color as having 8x8x8-bit, 3-byte RGB value. **/
#define TRT_FOREGROUND_COLOR_IS_RGB  (trt_u64)0x10000000000000ULL
/** Flag the background color as having 8x8x8-bit, 3-byte RGB value. **/
#define TRT_BACKGROUND_COLOR_IS_RGB  (trt_u64)0x20000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for Select Graphic Rendition reset. **/
#define TRT_RESET                    (trt_u64)0x40000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for bolding text, if required. **/
#define TRT_BOLD                     (trt_u64)0x80000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for making text faint, if required. **/
#define TRT_FAINT                  (trt_u64)0x0100000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for underlining, if required. **/
#define TRT_UNDERLINE              (trt_u64)0x0200000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for inverting fore- and background color values, if required. **/
#define TRT_INVERT_COLORS          (trt_u64)0x0400000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for striking text through / crossing-out text, if required. **/
#define TRT_STRIKETHROUGH          (trt_u64)0x0800000000000000ULL
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * for italicizing text, if required. **/
#define TRT_ITALIC                 (trt_u64)0x1000000000000000ULL

/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the 4-bit text, foreground color, passed to the macro. **/
#define TRT_COLOR_4BIT_TEXT(color) ((color)|TRT_FOREGROUND_COLOR_IS_4BIT)
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the 4-bit background color, passed to the macro. **/
#define TRT_COLOR_4BIT_BACKGROUND(color) \
    ((((trt_u64)(color))<<24)|TRT_BACKGROUND_COLOR_IS_4BIT)

/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the 8-bit text, foreground color, passed to the macro. **/
#define TRT_COLOR_8BIT_TEXT(color) ((color)|TRT_FOREGROUND_COLOR_IS_8BIT)
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the 8-bit background color, passed to the macro. **/
#define TRT_COLOR_8BIT_BACKGROUND(color) \
    ((((trt_u64)(color))<<24)|TRT_BACKGROUND_COLOR_IS_8BIT)

/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the RGB text, foreground color, passed to the macro. **/
#define TRT_COLOR_RGB_TEXT(r, g, b) (\
    (((trt_u64)(r))<<16) |\
    (((trt_u64)(g))<< 8) |\
    ( (trt_u64)(b)) |\
    TRT_FOREGROUND_COLOR_IS_RGB)
/** Direct `trt_rich` and `trt_rich_text` to append ANSI-escape
  * to set/change the RGB background color, passed to the macro. **/
#define TRT_COLOR_RGB_BACKGROUND(r, g, b) (\
    (((trt_u64)(r))<<40) |\
    (((trt_u64)(g))<<32) |\
    (((trt_u64)(b))<<24) |\
    TRT_BACKGROUND_COLOR_IS_RGB)

int trt_1_to_3digit_uint64(char** dst_ptr_ptr, char* dst_stop, trt_u64 x);

/** Generate an ANSI-escape sequence, appending it's characters after the
  * character pointed-to by `*dst_ptr_ptr` and increment the value of
  * `*dst_ptr_ptr` by the number of characters appended. **/
int trt_rich(
    char** dst_ptr_ptr, char* dst_stop,
    trt_u64* ansi_esc_seq_state_ptr, trt_u64 next_ansi_esc_seq_state);

/* Append `str` after character pointed-to by `*dst_ptr_ptr` and increment
 * the value of `*dst_ptr_ptr` by the length of `str`. */
int trt_text(char** dst_ptr_ptr, char* dst_stop, char* str);

/* Generate an ANSI-escape sequence, appending it's characters after the
 * character pointed-to by `*dst_ptr_ptr`, then append `str`,
 * then increment the value of `*dst_ptr_ptr` by the sum of the lengths
 * of the ANSI-escape sequence and `str`. */
int trt_rich_text(
    char** dst_ptr_ptr, char* dst_stop,
    trt_u64* ansi_esc_seq_state_ptr, trt_u64 next_ansi_esc_seq_state,
    char* str);

#endif // TERMINAL_RICH_TEXT_H

#ifdef TRT_IMPLEMENTATION

int trt_1_to_3digit_uint64(char** dst_ptr_ptr, char* dst_stop, trt_u64 x) {
    const int SUCCESS = 0, FAILURE = -1;
    char* dst_ptr = *dst_ptr_ptr;
    if (x > 100) {
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '0' + (char)(x / 100);
    }
    if (x > 10) {
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '0' + (char)((x / 10) % 10);
    }
    if (dst_ptr >= dst_stop) { return FAILURE; }
    *dst_ptr++ = '0' + (char)(x % 10);
    *dst_ptr_ptr = dst_ptr;
    return SUCCESS;
}

int trt_rich(
    char** dst_ptr_ptr, char* dst_stop,
    trt_u64* ansi_esc_seq_state_ptr, trt_u64 next_ansi_esc_seq_state
) {
    const int SUCCESS = 0, FAILURE = -1;

    trt_u64 prev_ansi_esc_seq_state = *ansi_esc_seq_state_ptr;

    if (prev_ansi_esc_seq_state == next_ansi_esc_seq_state) {
        // Nothing changed / nothing to do, so just return
        return SUCCESS;
    }

    char* dst_ptr = *dst_ptr_ptr;

    // Append control sequence introducer
    if (dst_ptr >= dst_stop) { return FAILURE; }
    *dst_ptr++ = TRT_CONTROL_SEQUENCE_INTRODUCER[0];
    if (dst_ptr >= dst_stop) { return FAILURE; }
    *dst_ptr++ = TRT_CONTROL_SEQUENCE_INTRODUCER[1];

    if (next_ansi_esc_seq_state & TRT_RESET) {
        // An empty escape sequence is treated as a reset
        goto end_escape_sequence;
    }

    int needs_semicolon = 0;

    // Bold on
    if ( ~(prev_ansi_esc_seq_state & TRT_BOLD)
        & (next_ansi_esc_seq_state & TRT_BOLD)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '1';
        needs_semicolon = 1;
    }
    // Faint on
    else if ( ~(prev_ansi_esc_seq_state & TRT_FAINT)
             & (next_ansi_esc_seq_state & TRT_FAINT)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        needs_semicolon = 1;
    }
    // Bold or Faint and possibly Bright-Colors off
    else if (   (prev_ansi_esc_seq_state & (TRT_BOLD|TRT_FAINT))
             & ~(next_ansi_esc_seq_state & (TRT_BOLD|TRT_FAINT))
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        needs_semicolon = 1;
    }

    // Italic on
    if ( ~(prev_ansi_esc_seq_state & TRT_ITALIC)
        & (next_ansi_esc_seq_state & TRT_ITALIC)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '3';
        needs_semicolon = 1;
    }
    // Italic off
    else if (   (prev_ansi_esc_seq_state & TRT_ITALIC)
             & ~(next_ansi_esc_seq_state & TRT_ITALIC)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '3';
        needs_semicolon = 1;
    }

    // Underline on
    if ( ~(prev_ansi_esc_seq_state & TRT_UNDERLINE)
        & (next_ansi_esc_seq_state & TRT_UNDERLINE)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '4';
        needs_semicolon = 1;
    }
    // Underline off
    else if (   (prev_ansi_esc_seq_state & TRT_UNDERLINE)
             & ~(next_ansi_esc_seq_state & TRT_UNDERLINE)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '4';
        needs_semicolon = 1;
    }

    // Invert colors on
    if ( ~(prev_ansi_esc_seq_state & TRT_INVERT_COLORS)
        & (next_ansi_esc_seq_state & TRT_INVERT_COLORS)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '7';
        needs_semicolon = 1;
    }
    // Invert colors off
    else if (   (prev_ansi_esc_seq_state & TRT_INVERT_COLORS)
             & ~(next_ansi_esc_seq_state & TRT_INVERT_COLORS)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '7';
        needs_semicolon = 1;
    }

    // Strikethrough on
    if ( ~(prev_ansi_esc_seq_state & TRT_STRIKETHROUGH)
        & (next_ansi_esc_seq_state & TRT_STRIKETHROUGH)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '9';
        needs_semicolon = 1;
    }
    // Strikethrough off
    else if (   (prev_ansi_esc_seq_state & TRT_STRIKETHROUGH)
             & ~(next_ansi_esc_seq_state & TRT_STRIKETHROUGH)
    ) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '9';
        needs_semicolon = 1;
    }

    // Set RGB foreground color
    if (next_ansi_esc_seq_state & TRT_FOREGROUND_COLOR_IS_RGB) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '3';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '8';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                   (next_ansi_esc_seq_state >> 16) & 255))
            { return FAILURE; }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                   (next_ansi_esc_seq_state >> 8) & 255))
            { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                    next_ansi_esc_seq_state & 255))
            { return FAILURE; }
    }
    // Set 8-bit foreground color
    else if (next_ansi_esc_seq_state & TRT_FOREGROUND_COLOR_IS_8BIT) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '3';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '8';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '5';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(
                &dst_ptr, dst_stop,
                next_ansi_esc_seq_state & 255)
        ) { return FAILURE; }
    }
    // Set 4-bit foreground color
    else if (next_ansi_esc_seq_state & TRT_FOREGROUND_COLOR_IS_4BIT) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        trt_u64 color = next_ansi_esc_seq_state & 15;
        if (color & TRT_BRIGHT) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = '9';
            color ^= TRT_BRIGHT;
        } else {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = '3';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '0' + (char)color;
    }

    // Set RGB background color
    if (next_ansi_esc_seq_state & TRT_BACKGROUND_COLOR_IS_RGB) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '4';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '8';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '2';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                   (next_ansi_esc_seq_state >> 40) & 255))
            { return FAILURE; }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                   (next_ansi_esc_seq_state >> 32) & 255))
            { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(&dst_ptr, dst_stop,
                                   (next_ansi_esc_seq_state >> 24) & 255))
            { return FAILURE; }
    }
    // Set 8-bit background color
    else if (next_ansi_esc_seq_state & TRT_BACKGROUND_COLOR_IS_8BIT) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '4';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '8';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '5';
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = ';';
        if (trt_1_to_3digit_uint64(
                &dst_ptr, dst_stop,
                (next_ansi_esc_seq_state >> 24) & 255)
        ) { return FAILURE; }
    }
    // Set 4-bit background color
    else if (next_ansi_esc_seq_state & TRT_BACKGROUND_COLOR_IS_4BIT) {
        if (needs_semicolon) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = ';';
        }
        trt_u64 color = (next_ansi_esc_seq_state >> 24)>>15;
        if (color & TRT_BRIGHT) {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = '1';
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = '0';
            color ^= TRT_BRIGHT;
        } else {
            if (dst_ptr >= dst_stop) { return FAILURE; }
            *dst_ptr++ = '4';
        }
        if (dst_ptr >= dst_stop) { return FAILURE; }
        *dst_ptr++ = '0' + (char)color;
    }

end_escape_sequence:
    if (dst_ptr >= dst_stop) { return FAILURE; }
    *dst_ptr++ = 'm';

    *ansi_esc_seq_state_ptr = next_ansi_esc_seq_state;
    *dst_ptr_ptr            = dst_ptr;
    return SUCCESS;
}

int trt_text(char** dst_ptr_ptr, char* dst_stop, char* str) {
    const int SUCCESS = 0, FAILURE = -1;
    char* dst_ptr = *dst_ptr_ptr;
    for (char c; dst_ptr < dst_stop && (c = *str); ++dst_ptr, ++str)
        { *dst_ptr = c; }
    if (*str != '\0') { return FAILURE; }
    *dst_ptr_ptr = dst_ptr;
    return SUCCESS;
}

int trt_rich_text(
    char** dst_ptr_ptr, char* dst_stop,
    trt_u64* ansi_esc_seq_state_ptr, trt_u64 next_ansi_esc_seq_state,
    char* str
) {
    return trt_rich(dst_ptr_ptr, dst_stop,
                    ansi_esc_seq_state_ptr, next_ansi_esc_seq_state)
        || trt_text(dst_ptr_ptr, dst_stop, str);
}

#endif // TRT_IMPLEMENTATION

