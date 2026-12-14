#include <stdio.h>
int main(void) {
    int a[7] = {10, 20, 30, 40, 50, 60, 70};
    int *mid = &a[3];
    printf("t225:%d,%d,%d,%d\n", mid[-3], mid[-1], mid[0], mid[3]);
    return 0;
}
