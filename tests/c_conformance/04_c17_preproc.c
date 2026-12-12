// 04_c17_preproc.c — ISO C17 (-std=c17): hide-set blue-paint, #, ##, 64-bit unsigned #if, __COUNTER__, __has_include
#include <stdio.h>
#include <string.h>

#if __STDC_VERSION__ != 201710L
#error "expected C17 __STDC_VERSION__ == 201710L"
#endif

#if (0 && (1 / 0)) || !(-1U > 0)
#error "short-circuit or unsigned #if failed"
#endif

#if !__has_include(<stdint.h>)
#error "builtin <stdint.h> missing"
#endif

// Self-referential & mutually recursive macros (MUST terminate via hide-set!)
#define STR(x) #x
#define CAT(a, b) a ## b

int main(void) {
    int RECUR = 5;
    int PING = 77;
#define RECUR (RECUR + 10)
#define PING PONG
#define PONG PING
    int val = RECUR; // expands once to (RECUR + 10) == 15!
    int pval = PING; // PING -> PONG -> PING (stops via hide-set at PING == 77!)
    int CAT(foo_, bar) = 42;
    const char *s = STR(hello   anvil);
    int c0 = __COUNTER__;
    int c1 = __COUNTER__;
    printf("c17:%d,%d,%d,%s,%d\n", val, pval, foo_bar, s, c1 - c0);
    return (val == 15 && pval == 77 && foo_bar == 42 && strcmp(s, "hello anvil") == 0 && (c1 - c0) == 1) ? 0 : 1;
}
