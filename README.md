# libunittest

A lightweight unit testing framework for C, written as a college project.

It provides assertion macros for integer comparisons, string equality, boolean
conditions, and null pointer checks, with colored console output for
pass/fail results.

## Building

```
make
```

This produces `libunittest.a`, a static library you can link against.

## Usage

Include `test.h` in your test files and link against `libunittest.a`.

Available assertions include:

- `test_int_*` — integer comparison operators (==, >, >=, <, <=) and their inverses
- `test_string_equal` / `test_string_not_equal` — string equality
- `test_true` / `test_false` — boolean conditions
- `test_null` / `test_not_null` — null pointer checks
