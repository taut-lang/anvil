#include <stdio.h>
int main(void) {
    int a = 0, b = 10, s = 0;
    for (a = 1, b = 10; a < b; a += 2, b -= 1) {
        s += (a * 10 + b);
    }
    int r = (a += 3, b *= 2, a + b);
    printf("t24:%d,%d\n", s, r);
    return (s == 117 && r == 24) ? 0 : 1;
}
