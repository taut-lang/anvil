#include <stdio.h>
static int grade(int s) {
    return s >= 90 ? 4 : s >= 80 ? 3 : s >= 70 ? 2 : s >= 60 ? 1 : 0;
}
int main(void) {
    printf("t229:%d,%d,%d,%d,%d\n", grade(95), grade(82), grade(71), grade(60), grade(40));
    return 0;
}
