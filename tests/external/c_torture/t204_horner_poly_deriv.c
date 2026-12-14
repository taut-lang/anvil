#include <stdio.h>
int main(void) {
    double c[5] = {2.0, -3.0, 0.5, 4.0, -1.0};
    double x = 2.5, val = 0.0, deriv = 0.0;
    for (int i = 0; i < 5; ++i) {
        deriv = deriv * x + val;
        val = val * x + c[i];
    }
    printf("t204:%.4f,%.4f\n", val, deriv);
    return 0;
}
