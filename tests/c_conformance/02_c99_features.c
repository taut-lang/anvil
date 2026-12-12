// 02_c99_features.c — ISO C99 (-std=c99): //, for-init decls, mixed decls, designated init, compound literals
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

struct Pt { int32_t x; int32_t y; int32_t z; };

static int32_t sum_pt(struct Pt p) {
    return p.x + p.y + p.z;
}

int main(void) {
    int sum = 0;
    for (int i = 1; i <= 5; i++) {
        sum += i;
    }
    bool ok = (sum == 15);
    int arr[5] = { [2] = 20, [4] = 40, [0] = 5 };
    struct Pt p = { .z = 30, .x = 10 };
    int32_t s1 = sum_pt(p);
    int32_t s2 = sum_pt((struct Pt){ .y = 7, .x = 3, .z = 2 });
    printf("c99:%d,%d,%d,%d\n", (int)ok, arr[0] + arr[2] + arr[4] + arr[1], s1, s2);
    return (ok && (arr[0] + arr[2] + arr[4] + arr[1] == 65) && s1 == 40 && s2 == 12) ? 0 : 1;
}
