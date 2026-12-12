#include <stdio.h>
#include <stdatomic.h>

static atomic_uchar a8;
static atomic_ushort a16;
static atomic_int a32;
static atomic_llong a64;
static atomic_flag flg = ATOMIC_FLAG_INIT;

int main(void) {
    atomic_init(&a8, (unsigned char)10);
    atomic_init(&a16, (unsigned short)1000);
    atomic_init(&a32, 100);
    atomic_init(&a64, 1000000LL);

    unsigned char p8 = atomic_fetch_add(&a8, (unsigned char)5);
    unsigned short p16 = atomic_fetch_sub(&a16, (unsigned short)250);
    int p32_add = atomic_fetch_add(&a32, 20);
    int p32_sub = atomic_fetch_sub(&a32, 5);
    int p32_or  = atomic_fetch_or(&a32, 0x04);
    int p32_and = atomic_fetch_and(&a32, 0x7F);
    int p32_xor = atomic_fetch_xor(&a32, 0x03);

    int exp_miss = 999;
    bool cas_miss = atomic_compare_exchange_strong(&a32, &exp_miss, 500);
    int exp_hit = exp_miss;
    bool cas_hit = atomic_compare_exchange_strong(&a32, &exp_hit, 777);

    long long old64 = atomic_exchange(&a64, 2000000LL);
    long long exp64 = 2000000LL;
    bool cas64 = atomic_compare_exchange_weak(&a64, &exp64, 3000000LL);

    bool f1 = atomic_flag_test_and_set(&flg);
    bool f2 = atomic_flag_test_and_set(&flg);
    atomic_flag_clear(&flg);
    bool f3 = atomic_flag_test_and_set(&flg);
    atomic_thread_fence(memory_order_seq_cst);

    printf("atom:%u,%u,%u,%u;%d,%d,%d,%d,%d,%d,%d,%d;%lld,%lld,%d;%d,%d,%d\n",
           (unsigned)p8, (unsigned)atomic_load(&a8),
           (unsigned)p16, (unsigned)atomic_load(&a16),
           p32_add, p32_sub, p32_or, p32_and, p32_xor,
           (int)cas_miss, (int)cas_hit, atomic_load(&a32),
           old64, atomic_load(&a64), (int)cas64,
           (int)f1, (int)f2, (int)f3);
    return 0;
}
