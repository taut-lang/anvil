#include <stdio.h>
static double f12(int a, double b, int c, double d, int e, double f,
                  int g, double h, int i, double j, int k, double l) {
    return a + b + c + d + e + f + g + h + i + j + k + l;
}
int main(void) {
    printf("t152:%.2f\n", f12(1, 0.5, 2, 1.5, 3, 2.5, 4, 3.5, 5, 4.5, 6, 5.5));
    return 0;
}
