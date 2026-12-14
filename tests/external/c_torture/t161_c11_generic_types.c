#include <stdio.h>
#define KIND(x) _Generic((x), int: 1, long: 2, double: 3, char *: 4, default: 9)
int main(void) {
    int a = 0; long b = 0; double c = 0.0; char *d = "hi"; short e = 0;
    printf("t161:%d,%d,%d,%d,%d\n", KIND(a), KIND(b), KIND(c), KIND(d), KIND(e));
    return 0;
}
