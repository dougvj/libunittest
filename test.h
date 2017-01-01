
#if UINTPTR_MAX == 0xffffffff
#define BUILD32
#else
#define BUILD64
#endif

#ifndef false
#define false 0
#endif
#ifndef true
#define true 1
#endif
#ifndef NULL
#define NULL 0
#endif

#ifdef  BUILD32
typedef int word;
#else
typedef long word;
#endif

#define DEFINE_TEST_INT_FUNC(name, type) \
static void name(const char* desc, word a, word b){ \
    _test(type, desc, (void*)a, (void*)b, false); \
}

#define DEFINE_INVERSE_TEST_INT_FUNC(name, type) \
static void name(const char* desc, word a, word b){ \
    _test(type, desc, (void*)a, (void*)b, true); \
}

typedef int(*operator_func)(void*, void*);
typedef void(*print_op)(void*);

typedef struct operator_t {
    operator_func func;
    print_op print;
    char* human_symbol;
} operator;

void _test(operator op, const char* desc, void* assertion, void* asserted, int inverted);
void print_int(void* i);
void print_string(void* str);
int operator_equals(int a, int b);
int operator_greater_than(int a, int b);
int operator_greater_than_equals(int a, int b);
int operator_less_than(int a, int b);
int operator_less_than_equals(int a, int b);
int operator_string_equal(char* a, char* b);

extern operator EQUAL;
extern operator GREATER;
extern operator GREATER_OR_EQUAL;
extern operator LESS;
extern operator LESS_OR_EQUAL;
extern operator STRING_EQUAL;
extern operator BOOL;

DEFINE_TEST_INT_FUNC(test_int_equal, EQUAL);
DEFINE_TEST_INT_FUNC(test_int_greater, GREATER);
DEFINE_TEST_INT_FUNC(test_int_greater_or_equal, GREATER_OR_EQUAL);
DEFINE_TEST_INT_FUNC(test_int_less, LESS);
DEFINE_TEST_INT_FUNC(test_int_less_or_equal, LESS_OR_EQUAL);

DEFINE_INVERSE_TEST_INT_FUNC(test_int_not_equal, EQUAL);
DEFINE_INVERSE_TEST_INT_FUNC(test_int_not_greater, GREATER);
DEFINE_INVERSE_TEST_INT_FUNC(test_int_not_greater_or_equal, GREATER_OR_EQUAL);
DEFINE_INVERSE_TEST_INT_FUNC(test_int_not_less, LESS);
DEFINE_INVERSE_TEST_INT_FUNC(test_int_not_less_or_equal, LESS_OR_EQUAL);

static void test_string_equal(const char* desc, const char* a, const char* b){
    _test(STRING_EQUAL, desc, (void*)a, (void*)b, false);
}

static void test_bool(const char* desc, word bool) {
    _test(BOOL, desc, (void*)bool, 0, false);
}

static void test_not_null(const char* desc, void* ptr) {
     test_int_not_equal(desc, (word)ptr, (word)NULL);
}

static void test_null(const char* desc, void* ptr) {
     test_int_equal(desc, (word)ptr, (word)NULL);
}

