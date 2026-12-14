#include <stdio.h>
static void check(int a, int b) {
    printf("%d,%d;", a / b, a % b);
}
int main(void) {
    printf("t166:");
    check(17, 5); check(-17, 5); check(17, -5); check(-17, -5);
    printf("\n");
    return 0;
}
