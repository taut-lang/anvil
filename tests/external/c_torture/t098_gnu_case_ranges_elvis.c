#include <stdio.h>
static int classify(int c) {
    switch (c) {
        case '0' ... '9': return 1;
        case 'a' ... 'z': return 2;
        case 'A' ... 'Z': return 3;
        default: return 0;
    }
}
int main(void) {
    int a = 0 ?: 42;
    int b = 7 ?: 99;
    printf("t98:%d,%d,%d,%d,%d,%d\n", classify('5'), classify('m'), classify('Q'), classify('!'), a, b);
    return 0;
}
