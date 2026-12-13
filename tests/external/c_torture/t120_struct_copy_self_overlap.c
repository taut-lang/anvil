#include <stdio.h>
struct Big { int v[12]; };
static struct Big rot1(struct Big b) {
    int first = b.v[0];
    for (int i = 0; i < 11; i++) b.v[i] = b.v[i + 1];
    b.v[11] = first;
    return b;
}
int main(void) {
    struct Big b = {{1,2,3,4,5,6,7,8,9,10,11,12}};
    b = rot1(rot1(b));
    printf("t120:%d,%d,%d\n", b.v[0], b.v[5], b.v[11]);
    return 0;
}
