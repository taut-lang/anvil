// std-parity: lang=c std=c23 diff=1
#include <stdio.h>
#define STR1(x) #x
#define STR(x) STR1(x)
#define CAT1(a, b) a##b
#define CAT(a, b) CAT1(a, b)
#define OPT_SUM(a, ...) ((a) __VA_OPT__(+ __VA_ARGS__))
#define APPLY(m, x) m(x)
#define ADD1(x) ((x) + 1)
#if (0u - 1u) > 0 && (-1 < 0) && ((1ULL << 40) > 1000000000ULL)
#define IF_OK 1
#else
#define IF_OK 0
#endif
int main(void) {
    int ab = 77;
    printf("pp:%s|%d|%d,%d|%d|%d\n",
           STR(a + b), CAT(a, b),
           OPT_SUM(10), OPT_SUM(10, 20),
           APPLY(ADD1, 41), IF_OK);
    return 0;
}
