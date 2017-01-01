#include "test.h"
#include "string.h"
#include <stdio.h>
#include <stdlib.h>

int test_fail_count = 0;


void print_int(void* i) {
#ifdef BUILD64
    printf("%li", (long)i);
#else
    printf("%i", (int) i);
#endif
}

void print_string(void* str) {
    printf("%s", (char*)(str));
}

int operator_equals(int a, int b) {
    return (a == b);
}

int operator_greater_than(int a, int b) {
    return (a > b);
}

int operator_greater_than_equals(int a, int b) {
    return (a >= b);
}

int operator_less_than(int a, int b) {
    return (a < b);
}

int operator_less_than_equals(int a, int b) {
    return (a <= b);
}

int operator_string_equal(char* a, char* b) {
    if (a == NULL || b == NULL)
        return 0;
    return (strcmp(a, b) == 0);
}

operator EQUAL = {
    (operator_func)&operator_equals,
    &print_int,
    "==",
};


operator GREATER = {
    (operator_func)&operator_greater_than,
    &print_int,
    ">",
};


operator GREATER_OR_EQUAL = {
    (operator_func)&operator_greater_than_equals,
    &print_int,
    ">=",
};

operator LESS = {
    (operator_func)&operator_less_than,
    &print_int,
    "<",
};

operator LESS_OR_EQUAL = {
    (operator_func)&operator_less_than_equals,
    &print_int,
    "<=",
};


operator STRING_EQUAL = {
    (operator_func)&operator_string_equal,
    &print_string,
    "===",
};

operator BOOL = {
    (operator_func)&operator_greater_than,
    &print_int,
    "is not",
};

void _test(operator op, const char* desc, void* assertion, void* asserted, int inverted) {
    printf("Tested %s\n\t", desc);
    int assert = op.func(assertion, asserted);
    if (inverted)
        assert = !assert;
    if (assert)
        printf("\033[1;32mPassed\033[0m");
    else {
        printf("\033[1;31mFailed\033[0m\n");
        printf("\tassertion ");
        op.print(asserted);
        printf(" %s ", op.human_symbol);
        op.print(assertion);
        test_fail_count++;
        printf(" failed.");
    }
    printf("\n");
}
