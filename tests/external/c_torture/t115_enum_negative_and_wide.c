#include <stdio.h>
enum E { E_NEG = -5, E_NEXT, E_BIG = 100000 };
int main(void) {
    enum E a = E_NEG, b = E_NEXT, c = E_BIG;
    printf("t115:%d,%d,%d\n", (int)a, (int)b, (int)c);
    return 0;
}
