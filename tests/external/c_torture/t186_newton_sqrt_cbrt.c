#include <stdio.h>
int main(void) {
    double x = 2.0;
    for (int i = 0; i < 12; ++i) x = 0.5 * (x + 2.0 / x);
    double y = 27.0;
    for (int i = 0; i < 16; ++i) y = (2.0 * y + 27.0 / (y * y)) / 3.0;
    printf("t186:%.6f,%.4f\n", x, y);
    return 0;
}
