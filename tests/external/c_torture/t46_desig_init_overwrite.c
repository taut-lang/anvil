#include <stdio.h>
struct S { int a[5]; int b; };
int main(void) {
    struct S s = { .a = { [0 ... 4] = 1, [2] = 20, [4] = 40 }, .b = 7 };
    int sum = s.b;
    for (int i = 0; i < 5; ++i) sum += s.a[i];
    printf("t46:%d,%d,%d\n", sum, s.a[1], s.a[2]);
    return (sum == 70 && s.a[1] == 1 && s.a[2] == 20) ? 0 : 1;
}
