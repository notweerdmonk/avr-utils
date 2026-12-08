/*
 * avr-utils - collection of utilities for AVR microntrollers with avr-libc
 * Copyright (C) 2026 notweerdmonk
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
 * SOFTWARE.
*/

/**
 * @file avr_trace.h
 * @brief Tracing utilities for AVR microcontrollers
 * @author notweerdmonk
 *
 * This header provides tracing support: register trace sink callbacks,
 * route characters/strings emitted by trace_* functions to those
 * sinks, and prefix trace output with source location information.
 */

#ifndef _AVR_UTIL_TRACE_H_
#define _AVR_UTIL_TRACE_H_

#include <string.h>

/**
 * @brief Callback invoked for each string chunk emitted by avr_trace_puts
 * @param s Pointer to the string to emit
 * @param n Number of characters to emit
 */
typedef void (*trace_fn_puts)(const char *s, size_t n);

/**
 * @brief Callback invoked for each single character emitted by avr_trace_putch
 * @param c Character to emit
 */
typedef void (*trace_fn_putch)(char c);

/** @brief Stringify token x */
#define AVR_TRACE_STRINGIFY(x) #x

/** @brief Expands to __FILE__ */
#define AVR_TRACE_FILE __FILE__

/** @brief Expands to __func__ */
#define AVR_TRACE_FUNC __func__

/** @brief Expands to __LINE__ */
#define AVR_TRACE_LINE __LINE__

/**
 * @brief View of a string in RAM
 */
struct avr_string_view
{
    const char *p;
    size_t n;
};

static trace_fn_puts __avr_do_trace_puts = NULL;
static trace_fn_putch __avr_do_trace_putch = NULL;

/**
 * @brief Register trace sink callbacks
 * @param puts Callback for string output (may be NULL)
 * @param putch Callback for single-character output (may be NULL)
 */
static inline
void avr_trace_register_fn(trace_fn_puts puts, trace_fn_putch putch) {
    if (puts) {
        __avr_do_trace_puts = puts;
    }
    if (putch) {
        __avr_do_trace_putch = putch;
    }
}

/**
 * @brief Route one character to the registered putch sink
 */
static inline
void avr_trace_putch(char c) {
    if (!__avr_do_trace_putch) {
        return;
    }
    __avr_do_trace_putch(c);
}

/**
 * @brief Route n characters to the registered puts sink
 * @param s Pointer to the string to emit
 * @param n Number of characters to emit
 */
static inline
void avr_trace_puts(const char *s, size_t n) {
    if (!__avr_do_trace_puts) {
        return;
    }
    __avr_do_trace_puts(s, n);
}

/**
 * @brief Convert an unsigned long value to a string view
 * @param ul Value to convert
 * @return String view into a static digit buffer
 */
static inline
struct avr_string_view
avr_trace_ulongtos(size_t ul) {
    static char digits[20] = { 0 };
    static size_t i = 0;

    i = sizeof(digits) - 1;
    do {
        digits[--i] = '0' + ul % 10;
        ul /= 10;
    } while (ul && i > 0);

    struct avr_string_view s = { .p = digits + i, .n = sizeof(digits) - 1 - i };
    return s;
}

/**
 * @brief Print an unsigned long via the registered puts sink
 * @param ul Value to print
 */
static inline
void avr_trace_ulong(size_t ul) {
    struct avr_string_view s = avr_trace_ulongtos(ul);
    avr_trace_puts(s.p, s.n);
}

/**
 * @brief Prefix trace output with file, function, and line
 * @param file Source file name
 * @param func Function name
 * @param line Source line number
 */
static inline
void avr_trace_prefix(
        const char *file,
        const char *func,
        size_t line
) {
    avr_trace_puts(file, strlen(file));
    avr_trace_puts(": ", 2);
    avr_trace_puts(func, strlen(func));
    avr_trace_puts(": ", 2);
    avr_trace_ulong(line);
    avr_trace_puts(": ", 2);
}

#endif /* _AVR_UTIL_TRACE_H__ */
