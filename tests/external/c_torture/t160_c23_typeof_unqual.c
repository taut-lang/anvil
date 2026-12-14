#include <stdio.h>
int main(void) {
    const int ci = 17;
    typeof_unqual(ci) x = ci;
    x += 25;
    printf("t160:%d,%d\n", ci, x);
    return 0;
}
