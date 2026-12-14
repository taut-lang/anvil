#include <stdio.h>
static int sw(int k) {
    int r = 0;
    switch (k) {
        case 1: r += 10;
        default: r += 100; break;
        case 2: r += 20; break;
        case 3: case 4: r += 35; break;
    }
    return r;
}
int main(void) {
    printf("t139:%d,%d,%d,%d,%d\n", sw(1), sw(2), sw(3), sw(4), sw(9));
    return 0;
}
