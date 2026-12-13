#include <stdio.h>
static void copy_duff(int *dst, const int *src, int count) {
    int n = (count + 7) / 8;
    switch (count % 8) {
        case 0: do { *dst++ = *src++;
        case 7:      *dst++ = *src++;
        case 6:      *dst++ = *src++;
        case 5:      *dst++ = *src++;
        case 4:      *dst++ = *src++;
        case 3:      *dst++ = *src++;
        case 2:      *dst++ = *src++;
        case 1:      *dst++ = *src++;
                } while (--n > 0);
    }
}
int main(void) {
    int s[19], d[19];
    for (int i = 0; i < 19; ++i) { s[i] = i * 3 + 1; d[i] = 0; }
    copy_duff(d, s, 19);
    int sum = 0;
    for (int i = 0; i < 19; ++i) sum += d[i];
    printf("t17:%d,%d,%d\n", d[0], d[18], sum);
    return (d[0] == 1 && d[18] == 55 && sum == 532) ? 0 : 1;
}
