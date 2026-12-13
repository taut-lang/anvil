#include <stdio.h>
static int side = 0;
static int bump(void) { side += 1; return 42; }
int main(void) {
    int sz1 = (int)sizeof(bump());
    int sz2 = (int)sizeof(double[3]);
    printf("t116:%d,%d,%d\n", sz1, sz2, side);
    return 0;
}
