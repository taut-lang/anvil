#include <stdio.h>
#include <stdatomic.h>
#include <stdint.h>
int main(void) {
    _Atomic uint64_t a64 = 10;
    uint64_t o1 = atomic_fetch_add(&a64, 5);
    uint64_t o2 = atomic_fetch_sub(&a64, 3);
    uint64_t o3 = atomic_fetch_or(&a64, 0x100);
    uint64_t o4 = atomic_fetch_and(&a64, 0xFF);
    uint64_t exp = 12;
    int cas_ok = atomic_compare_exchange_strong(&a64, &exp, 99);
    uint64_t fin = atomic_load(&a64);
    printf("t61:%llu,%llu,%llu,%llu,%d,%llu\n",
           (unsigned long long)o1, (unsigned long long)o2,
           (unsigned long long)o3, (unsigned long long)o4,
           cas_ok, (unsigned long long)fin);
    return (o1 == 10 && o2 == 15 && o3 == 12 && o4 == 268 && cas_ok == 1 && fin == 99) ? 0 : 1;
}
