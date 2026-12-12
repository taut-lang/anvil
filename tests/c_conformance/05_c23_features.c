// 05_c23_features.c — ISO C23 (-std=c23): bool/nullptr/constexpr/static_assert/typeof/0b/'/fixed-enum/__VA_OPT__/[[attr]]/#elifdef
#include <stdio.h>
#include <stdint.h>

#define FLAG_B 1
#ifdef FLAG_A
#error "wrong branch"
#elifdef FLAG_B
constexpr int BASE = 1'000;
#else
#error "missed elifdef"
#endif

enum Small : uint8_t { SM_A = 1, SM_B = 200 };
static_assert(sizeof(enum Small) == 1);
static_assert(BASE == 1000);

#define SUM_OPT(a, ...) (a __VA_OPT__(+) __VA_ARGS__)

int main(void) {
    [[maybe_unused]] int unused_ok = 99;
    bool flag = true;
    int *p = nullptr;
    int bin = 0b0010'1010; // 42
    const int cx = 17;
    typeof_unqual(cx) mutable_copy = cx;
    mutable_copy += 3;
    typeof(bin) doubled = bin * 2;
    int s1 = SUM_OPT(10);
    int s2 = SUM_OPT(10, 32);
    enum Small sm = SM_B;
    printf("c23:%d,%d,%d,%d,%d,%d,%d\n", (int)flag, (int)(p == nullptr), bin, mutable_copy, doubled, s1 + s2, (int)sm);
    return (flag && p == nullptr && bin == 42 && mutable_copy == 20 && doubled == 84 && s1 == 10 && s2 == 42 && sm == 200) ? 0 : 1;
}
