# avr-utils

A header-only C library providing utilities for AVR microcontrollers (ATmega family) using `avr-libc`.

---

## Features

- **GPIO Manipulation** (`avr_io.h`) - Register read/write, pin direction, set/clear/toggle, immediate addressing macros for smaller code size, and software pin debouncing
- **Utility Macros** (`avr_utility.h`) - Compiler attributes, preprocessor utilities, bitmask manipulation, atomic operations, PROGMEM access, and hex conversion functions
- **ASCII Constants** (`avr_ascii.h`) - Control character definitions, escape sequences, and digit-to-ASCII conversion
- **Tracing** (`avr_trace.h`) - Callback registration, trace prefixing, and unsigned-to-string conversion for logging/debug output

## Supported Devices

- ATmega48/48A/48P/48PA
- ATmega88/88A/88P/88PA
- ATmega168/168A/168P/168PA
- ATmega328/328P
- Other ATmega family devices (with fallback implementations for some features)

---

## Installation

This is a header-only library. Copy the `include/` directory to your project and
add it to your include path:

```console
avr-gcc -Ipath/to/avr-utils/include -mmcu=atmega328p ...
```

Yet another method is to add this repository as a `submodule` using `git`.

```console
git submodule add https://github.com/notweerdmonk/avr-utils libs/avr-utils
```

The project Makefile can then define variables specifying the path to the
`include/` directory, the `-I` flags for the compiler and other pertinent file
paths:

```make
export DEP_LIBS_MODULES := $(DEP_LIBS_MODULES) avr-utils

ifeq ($(strip $(ROOT_DIR)),)
ROOT_DIR := $(PROJECT_ROOT)
endif

ifeq ($(strip $(LIB_DIR)),)
LIB_DIR := $(ROOT_DIR)/libs
endif

INCLUDE_DIRS := \
$(foreach d, $(DEP_LIBS_MODULES), $(LIB_DIR)/$(d)/include)

export INCLUDE_DIRS := \
$(foreach i, $(INCLUDE_DIRS), $(realpath $(i)))
export INCLUDE_HEADERS := \
$(foreach dir, $(abspath $(INCLUDE_DIRS)), $(wildcard $(dir)/*.h))
export INCLUDE := \
$(foreach i, $(INCLUDE_DIRS), -I$(realpath $(i)))

override CFLAGS += $(INCLUDE)
```

---

## Usage

### GPIO Pin Manipulation

```c
#include <avr_utility.h>
#include <avr_io.h>

// Set pin B5 as output
AVR_UTIL_OUTPUT_PIN(B, 5);

// Set pin B5 high
AVR_UTIL_SET_PIN(B, 5);

// Clear pin B5 low
AVR_UTIL_CLR_PIN(B, 5);

// Toggle pin B5
AVR_UTIL_TOGGLE_PIN(B, 5);

// Immediate versions (smaller code, requires literal pin numbers)
AVR_UTIL_OUTPUT_PIN_IMM(B, 5);
AVR_UTIL_SET_PIN_IMM(B, 5);
```

### Bitmask Operations

```c
#include <avr_utility.h>

uint8_t flags = 0;
AVR_UTIL_SET_MASK(flags, 0x03);   // Set bits 0 and 1
AVR_UTIL_CLR_MASK(flags, 0x01);   // Clear bit 0
AVR_UTIL_SET_BIT(flags, 7);       // Set bit 7
AVR_UTIL_CLR_BIT(flags, 7);       // Clear bit 7
uint8_t val = AVR_UTIL_GET_BIT(flags, 0);  // Read bit 0
```

### Atomic Operations

```c
#include <avr_utility.h>
#include <avr/interrupt.h>

uint8_t shared_var;

// Atomically copy with interrupts disabled
AVR_UTIL_ATOMIC_COPY_BYTE(dest, shared_var);
AVR_UTIL_ATOMIC_COPY_WORD(dest16, shared_word);
```

### Hex Conversion

```c
#include <avr_utility.h>

char hex_buf[5];
avr_util_byte_to_hex(0xAB, hex_buf);   // hex_buf = "AB"
avr_util_word_to_hex(0x1234, hex_buf); // hex_buf = "1234"
```

### ASCII Constants

```c
#include <avr_ascii.h>

/* Send CRLF over UART */
uart_send(AVR_UTIL_CONSTANT_RETURN);
uart_send(AVR_UTIL_CONSTANT_NEWLINE);

/* Or use the combined string */
uart_send_string(AVR_UTIL_CONSTANT_CRLF);

/* Convert digit to ASCII */
char c = avr_util_ascii(5);  // c = '5'
```

### Tracing variables

```c
#include <avr_trace.h>

/* The parameters file, func and line are required to prepend the log prefix */
void trace_lcd_cursor(
        const char *file,
        const char *func,
        size_t line
) {
    avr_trace_prefix(file, func, line);
    struct cursor cur = avr_lcd_get_cursor();
    avr_trace_puts("LCD cursor: ", sizeof("LCD cursor: ") - 1);
    avr_trace_ulong(cur.row);
    avr_trace_putch(':');
    avr_trace_ulong(cur.col);
    avr_trace_putch('\r');
    avr_trace_putch('\n');
}
```


## API Reference

### avr_io.h - GPIO Utilities

| Macro | Description |
|-------|-------------|
| `AVR_UTIL_READ_DDR(x)` | Read DDR register for port x |
| `AVR_UTIL_WRITE_DDR(x, y)` | Write value to DDR register |
| `AVR_UTIL_READ_PORT(x)` | Read PORT register |
| `AVR_UTIL_WRITE_PORT(x, y)` | Write value to PORT register |
| `AVR_UTIL_SET_DDR(x, y)` | Set bits in DDR |
| `AVR_UTIL_CLR_DDR(x, y)` | Clear bits in DDR |
| `AVR_UTIL_SET_PORT(x, y)` | Set bits in PORT |
| `AVR_UTIL_CLR_PORT(x, y)` | Clear bits in PORT |
| `AVR_UTIL_ZERO_PORT(x)` | Clear entire PORT |
| `AVR_UTIL_OUTPUT_PORT(x)` | Set entire port as output |
| `AVR_UTIL_INPUT_PORT(x)` | Set entire port as input |
| `AVR_UTIL_OUTPUT_PIN(x, y)` | Set single pin as output |
| `AVR_UTIL_INPUT_PIN(x, y)` | Set single pin as input |
| `AVR_UTIL_READ_PIN(x, y)` | Read pin state |
| `AVR_UTIL_SET_PIN(x, y)` | Set pin high |
| `AVR_UTIL_CLR_PIN(x, y)` | Set pin low |
| `AVR_UTIL_OUTPUT_PIN_IMM(x, y)` | Set pin as output (immediate) |
| `AVR_UTIL_INPUT_PIN_IMM(x, y)` | Set pin as input (immediate) |
| `AVR_UTIL_SET_PIN_IMM(x, y)` | Set pin high (immediate) |
| `AVR_UTIL_CLR_PIN_IMM(x, y)` | Set pin low (immediate) |
| `AVR_UTIL_TOGGLE_PIN(x, y)` | Toggle pin state |
| `AVR_UTIL_TOGGLE_PIN_IMM(x, y)` | Toggle pin (immediate) |
| `AVR_UTIL_POLL_PIN_LEVEL(port, pin, state)` | Debounced pin poll |
| `AVR_UTIL_PIN_NC` | Pin not connected marker (-1) |

### avr_utility.h - Utility Macros

| Macro/Function | Description |
|----------------|-------------|
| `UNUSED_FUNCTION` | Mark function as intentionally unused |
| `UNUSED_VARIABLE` | Mark variable as intentionally unused |
| `AVR_UTIL_DEPRECATED_FUNCTION(msg)` | Mark function as deprecated |
| `AVR_UTIL_DEPRECATED_VARIABLE(msg)` | Mark variable as deprecated |
| `AVR_UTIL_CONCAT(A, B)` | Token concatenation |
| `AVR_UTIL_CONCAT_EXPAND(A, B)` | Token concatenation (expanded, no macro indirection) |
| `AVR_UTIL_STRINGIFY(s)` | Token stringification |
| `AVR_UTIL_STRINGIFY_HELPER(s)` | Token stringification (helper used by `AVR_UTIL_STRINGIFY`) |
| `AVR_UTIL_BITMASK(byte)` | Generate 8-bit mask from bit position |
| `AVR_UTIL_SET_MASK(x, y)` | Set bits in variable |
| `AVR_UTIL_CLR_MASK(x, y)` | Clear bits in variable |
| `AVR_UTIL_ZERO_MASK(x)` | Clear all bits |
| `AVR_UTIL_SET_BIT(x, y)` | Set single bit |
| `AVR_UTIL_CLR_BIT(x, y)` | Clear single bit |
| `AVR_UTIL_GET_BIT(x, y)` | Get single bit value |
| `AVR_UTIL_ATOMIC_COPY_BYTE(dest, src)` | Atomic byte copy |
| `AVR_UTIL_ATOMIC_COPY_WORD(dest, src)` | Atomic word copy |
| `AVR_UTIL_GET_PROGMEM_STR(pgm_ptr)` | Copy PROGMEM string to RAM |
| `AVR_UTIL_HEX_TO_BYTE(hex_ptr)` | Convert 2-char hex string to byte |
| `AVR_UTIL_HEX_TO_WORD(hex_ptr)` | Convert 4-char hex string to word |
| `AVR_UTIL_TIMER_VAL_FROM_SEC(x)` | Convert ms to timer value |
| `avr_util_byte_to_hex(byte, str)` | Convert byte to hex string |
| `avr_util_word_to_hex(word, str)` | Convert word to hex string |
| `avr_util_hex_to_nibble(hex)` | Convert hex char to nibble |

### avr_ascii.h - ASCII Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `avr_util_ascii(c)` | `48 + c` | Convert digit to ASCII |
| `AVR_UTIL_CONSTANT_RETURN` | `0x0D` | Carriage return |
| `AVR_UTIL_CONSTANT_NEWLINE` | `0x0A` | Line feed |
| `AVR_UTIL_CONSTANT_TAB` | `0x09` | Horizontal tab |
| `AVR_UTIL_CONSTANT_BKSPACE` | `0x08` | Backspace |
| `AVR_UTIL_CONSTANT_ESCAPE` | `0x1B` | Escape |
| `AVR_UTIL_CONSTANT_DEL` | `0x7F` | Delete |
| `AVR_UTIL_CONSTANT_CLEARSCREEN_STRING` | `"\x1b\x5b\x48\x1b\x5b\x32\x4a"` | Clear terminal |
| `AVR_UTIL_CONSTANT_CRLF` | `"\r\n"` | CRLF sequence |

### avr_trace.h - Tracing API

Macros:

| Macro | Description |
|-------|-------------|
| `AVR_TRACE_STRINGIFY(x)` | Stringify token `x` |
| `AVR_TRACE_FILE` | Expands to `__FILE__` |
| `AVR_TRACE_FUNC` | Expands to `__func__` |
| `AVR_TRACE_LINE` | Expands to `__LINE__` |

Types / callbacks:

| Declaration | Description |
|-------------|-------------|
| `trace_fn_puts` | Callback: `void (*)(const char *s, size_t n)` |
| `trace_fn_putch` | Callback: `void (*)(char c)` |
| `struct avr_string_view` | `{ const char *p; size_t n; }` |

Functions:

| Declaration | Description |
|-------------|-------------|
| `avr_trace_register_fn(puts, putch)` | Register trace sink callbacks |
| `avr_trace_putch(c)` | Route one char to the registered putch sink |
| `avr_trace_puts(s, n)` | Route n chars to the registered puts sink |
| `avr_trace_ulongtos(ul)` | Convert `size_t` to a `struct avr_string_view` |
| `avr_trace_ulong(ul)` | Print `ul` as decimal via the puts sink |
| `avr_trace_prefix(file, func, line)` | Print `file: func: line: ` prefix |

## Build

The library is header-only and requires no build step. Include the headers in your AVR project:

```console
avr-gcc -Iinclude -mmcu=atmega328p -Os main.c -o main.elf
```

For functions with implementations (hex conversion), define `AVR_UTIL_UTILITY_IMPL` in one translation unit:

```console
avr-gcc -Iinclude -mmcu=atmega328p -DAVR_UTIL_UTILITY_IMPL -Os main.c -o main.elf
```

---

## License

MIT License - see LICENSE file for details.

## Author

notweerdmonk (2026)

## Acknowledgements

Documentation created with [OpenCode](https://opencode.ai) (qwen3.6 plus free model).
