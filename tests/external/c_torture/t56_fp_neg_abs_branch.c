#include <stdio.h>
static double my_abs(double x) { return x < 0.0 ? -x : x; }
int main(void) {
    double s = my_abs(-3.5) + my_abs(2.25) + my_abs(-0.25);
    printf("t56:%.2f\n", s);
    return (s == 6.0) ? 0 : 1;
}
