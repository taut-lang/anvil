#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    _Atomic int acc = 10;
    for (int i = 1; i <= 5; i++) {
        int exp = atomic_load(&acc);
        while (!atomic_compare_exchange_strong(&acc, &exp, exp + i * 2)) {}
    }
    int old = atomic_exchange(&acc, 99);
    printf("t106:%d,%d\n", old, atomic_load(&acc));
    return 0;
}
