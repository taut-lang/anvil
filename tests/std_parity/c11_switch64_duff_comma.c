// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stdint.h>
static int sw64(int64_t x) {
    switch (x) {
        case 0x100000001LL: return 11;
        case 0x200000001LL: return 22;
        case -0x100000001LL: return 33;
        default: return 99;
    }
}
static int counter(int reset) {
    static int c = 10;
    if (reset) {
        static int c = 100;
        c += 5;
        return c;
    }
    c += 1;
    return c;
}
static int duff_sum(const int *src, int n) {
    int sum = 0;
    int count = (n + 3) / 4;
    switch (n % 4) {
        case 0: do { sum += *src++;
        case 3:      sum += *src++;
        case 2:      sum += *src++;
        case 1:      sum += *src++;
                } while (--count > 0);
    }
    return sum;
}
static int logv(int x) { printf("%d,", x); return x; }
int main(void) {
    int arr[7] = {1,2,3,4,5,6,7};
    int a = (logv(1), logv(2), logv(3));
    int b = (logv(0) && logv(99));
    int c = (logv(4) || logv(88));
    printf("|%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d|%d\n",
           a, b, c,
           sw64(0x100000001LL), sw64(0x200000001LL), sw64(-0x100000001LL), sw64(1LL),
           counter(0), counter(1), counter(0), counter(1),
           duff_sum(arr, 7));
    return 0;
}
