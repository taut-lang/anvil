// 10_duffs_device_switch.c — Duff's device (switch jumping into do-while body) + goto + fallthrough
#include <stdio.h>
#include <stdint.h>

static void duff_copy(int *to, const int *from, int count) {
    int n = (count + 7) / 8;
    switch (count % 8) {
    case 0: do { *to++ = *from++;
    case 7:      *to++ = *from++;
    case 6:      *to++ = *from++;
    case 5:      *to++ = *from++;
    case 4:      *to++ = *from++;
    case 3:      *to++ = *from++;
    case 2:      *to++ = *from++;
    case 1:      *to++ = *from++;
            } while (--n > 0);
    }
}

int main(void) {
    int src[13] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };
    int dst[13] = { 0 };
    duff_copy(dst, src, 13);

    int sum = 0;
    for (int i = 0; i < 13; i++) {
        if (dst[i] != src[i]) goto fail;
        sum += dst[i];
    }
    printf("duff:%d\n", sum);
    return (sum == 91) ? 0 : 1;
fail:
    printf("duff:FAIL\n");
    return 2;
}
