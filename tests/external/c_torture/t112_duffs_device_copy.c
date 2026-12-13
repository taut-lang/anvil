#include <stdio.h>
static void duff_add(int* dst, const int* src, int count) {
    int n = (count + 3) / 4;
    switch (count % 4) {
        case 0: do { *dst++ += *src++;
        case 3:      *dst++ += *src++;
        case 2:      *dst++ += *src++;
        case 1:      *dst++ += *src++;
                } while (--n > 0);
    }
}
int main(void) {
    int a[11] = {1,2,3,4,5,6,7,8,9,10,11};
    int b[11] = {10,10,10,10,10,10,10,10,10,10,10};
    duff_add(a, b, 11);
    int s = 0; for (int i = 0; i < 11; i++) s += a[i];
    printf("t112:%d,%d,%d\n", a[0], a[10], s);
    return 0;
}
