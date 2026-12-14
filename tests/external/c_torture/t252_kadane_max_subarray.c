#include <stdio.h>
int main(void) {
    int a[9] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int cur = a[0], best = a[0];
    for (int i = 1; i < 9; ++i) {
        cur = (cur + a[i] > a[i]) ? cur + a[i] : a[i];
        if (cur > best) best = cur;
    }
    printf("t252:%d\n", best);
    return 0;
}
