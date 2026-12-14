#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    _Atomic int x = 10;
    int a = atomic_fetch_add(&x, 5);
    int b = atomic_fetch_sub(&x, 3);
    int c = atomic_fetch_or(&x, 1);
    int d = atomic_fetch_and(&x, 0x0F);
    int exp = 13;
    int ok1 = atomic_compare_exchange_strong(&x, &exp, 99);
    int exp2 = 0;
    int ok2 = atomic_compare_exchange_strong(&x, &exp2, 77);
    printf("t158:%d,%d,%d,%d|%d,%d,%d,%d\n", a, b, c, d, ok1, ok2, exp2, atomic_load(&x));
    return 0;
}
