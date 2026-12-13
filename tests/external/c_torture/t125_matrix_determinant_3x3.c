#include <stdio.h>
static int det3(const int m[3][3]) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}
int main(void) {
    int a[3][3] = { {6, 1, 1}, {4, -2, 5}, {2, 8, 7} };
    printf("t125:%d\n", det3(a));
    return 0;
}
