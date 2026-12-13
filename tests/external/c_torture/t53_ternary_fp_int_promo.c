#include <stdio.h>
static double pick(int flag, int iv, double dv) {
    return flag ? iv : dv;
}
int main(void) {
    double a = pick(1, 7, 2.5);
    double b = pick(0, 7, 2.5);
    printf("t53:%.1f,%.1f\n", a, b);
    return (a == 7.0 && b == 2.5) ? 0 : 1;
}
