#include <stdio.h>
#include <stdatomic.h>
#include <stdint.h>
int main(void) {
    _Atomic uint8_t b = 0x0Fu;
    _Atomic uint16_t h = 0x1000u;
    _Atomic uint64_t q = 100ULL;
    atomic_fetch_or(&b, 0xA0u);
    atomic_fetch_xor(&b, 0x05u);
    atomic_fetch_add(&h, 0x234u);
    atomic_fetch_sub(&q, 37ULL);
    printf("t107:%02x,%04x,%llu\n", (unsigned)atomic_load(&b), (unsigned)atomic_load(&h),
           (unsigned long long)atomic_load(&q));
    return 0;
}
