#include <stdio.h>
static float fadd(float a, float b) { return a + b; }
static double dmul(float a, double b) { return (double)a * b; }
int main(void) {
    float x = fadd(1.5f, 2.25f);
    double y = dmul(x, 4.0);
    printf("t226:%.2f,%.2f\n", (double)x, y);
    return 0;
}
