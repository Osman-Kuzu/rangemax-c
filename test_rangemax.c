#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "rangemax.c"

static void test_single_value(void) {
    const long long values[] = {42};
    long long max_value, min_value, range;

    assert(range_stats(values, 1, &max_value, &min_value, &range) == 0);
    assert(max_value == 42 && min_value == 42 && range == 0);
}

static void test_unsorted_values(void) {
    const long long values[] = {4, 9, 1, 7};
    long long max_value, min_value, range;

    assert(range_stats(values, 4, &max_value, &min_value, &range) == 0);
    assert(max_value == 9 && min_value == 1 && range == 8);
}

static void test_negative_values(void) {
    const long long values[] = {-8, -2, -5};
    long long max_value, min_value, range;

    assert(range_stats(values, 3, &max_value, &min_value, &range) == 0);
    assert(max_value == -2 && min_value == -8 && range == 6);
}

static void test_all_equal_values(void) {
    const long long values[] = {-3, -3, -3};
    long long max_value, min_value, range;

    assert(range_stats(values, 3, &max_value, &min_value, &range) == 0);
    assert(max_value == -3 && min_value == -3 && range == 0);
}

static void test_empty_input(void) {
    long long max_value, min_value, range;

    assert(range_stats(NULL, 0, &max_value, &min_value, &range) != 0);
}

static void test_unrepresentable_range(void) {
    const long long values[] = {LLONG_MIN, LLONG_MAX};
    long long max_value, min_value, range;

    assert(range_stats(values, 2, &max_value, &min_value, &range) != 0);
}

int main(void) {
    test_single_value();
    test_unsorted_values();
    test_negative_values();
    test_all_equal_values();
    test_empty_input();
    test_unrepresentable_range();
    puts("all tests passed");
    return 0;
}
