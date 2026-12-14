#include <stdio.h>
#define LOG_SUM(a, ...) sum_impl(a __VA_OPT__(,) __VA_ARGS__)
static int sum_impl(int a, ...) { return a; }
#define COUNT_ARGS(...) (sizeof((int[]){0 __VA_OPT__(,) __VA_ARGS__}) / sizeof(int) - 1)
int main(void) {
    printf("t242:%zu,%zu,%d\n", COUNT_ARGS(), COUNT_ARGS(10, 20, 30), LOG_SUM(7));
    return 0;
}
