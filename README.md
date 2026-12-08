# rdp-calculator

A small command-line calculator in C++20, written from scratch:
a tokenizer, a recursive descent parser, an expression tree and tests.

## Example

```
$ ./calculator_app
Start of  session. Enter what you want to calculate:
2 + 3 * 4
= 14
2^3^2
= 512
-2^2
= -4
2 + * 3
= ERROR:number expected is not digit!
    ^
q
exiting...
```

It also works with piped input: `echo "2+3*4" | ./calculator_app`

## Features

- `+ - * / % ^`, parentheses, decimal numbers, unary minus
- correct precedence and associativity: `8/2/2 = 2`, `2^3^2 = 512`, `-2^2 = -4`
- error messages with a `^` under the place where parsing failed
- one expression per line; exit with `q`, `exit` or Ctrl+D

## How it works

- The tokenizer splits the line into `std::string_view` tokens, without copying the text.
- The parser has one function per precedence level and builds an expression tree.
- Tree nodes derive from an abstract `Expression` class and are owned by `std::unique_ptr` (no manual `delete`).
- Operators live in a table: symbol, function pointer, precedence level.
  A new binary operator is one line in the table; the parser does not change.
- Parser errors carry the token index. `run_process` turns it into a character position
  with `string_view::data()`: every token points into the original input line.

## Build and run

Requirements: CMake 3.15+, a C++20 compiler (tested with GCC 15 on Linux / WSL).

```
cmake -S . -B build
cmake --build build
./build/app/calculator_app
```

## Tests

```
ctest --test-dir build
```

Tests use GoogleTest (downloaded by CMake `FetchContent`).
The library is built with `-Wall -Wextra -Wconversion -Wsign-conversion`
and with AddressSanitizer + UndefinedBehaviorSanitizer, so the tests run under them too.

## Not supported yet

- variables and functions (`x = 3`, `sqrt`)
- scientific notation (`1e3`)
- division by zero returns `inf` / `nan` instead of an error
