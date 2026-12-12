#include <stdio.h>
#include <stdalign.h>

struct __declspec(align(16)) MsAligned {
    int a;
    __int64 b;
};

struct MsOuter {
    int tag;
    struct {
        int inner_x;
        int inner_y;
    };
};

__forceinline static int ms_mul(int x, int y) {
    return x * y;
}

__declspec(dllexport) int __stdcall ms_stdcall_fn(int a, int b) {
    return a + b * 2;
}

int __cdecl ms_cdecl_fn(int a, int b) {
    return a - b;
}

__declspec(noreturn) static void ms_dead(void) {
    for (;;) {}
}

int main(void) {
    struct MsAligned m = { 3, 10000000000LL };
    struct MsOuter o = { 1, { 11, 22 } };
    int r = ms_mul(4, 5) + ms_stdcall_fn(3, 7) + ms_cdecl_fn(10, 4);
    if (r < 0) ms_dead();
    printf("msvc:%d,%d,%lld,%d,%d\n",
           (int)alignof(struct MsAligned),
           (int)sizeof(__int64),
           (long long)m.b,
           o.inner_x + o.inner_y,
           r);
    return 0;
}
