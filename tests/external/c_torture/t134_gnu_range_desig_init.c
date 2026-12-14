#include <stdio.h>
int main(void) {
    int a[10] = { [0 ... 3] = 5, [6 ... 8] = 9, [4] = 2 };
    int s = 0;
    for (int i = 0; i < 10; ++i) s = s * 3 + a[i];
    printf("t134:%d,%d,%d,%d\n", a[2], a[4], a[5], s);
    return 0;
}
