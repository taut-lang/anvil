#include <stdio.h>
static int bucket(int x) {
    switch (x) {
        case -5 ... -1: return 1;
        case 0: return 2;
        case 1 ... 10: return 3;
        case 11 ... 20: return 4;
        default: return 5;
    }
}
int main(void) {
    printf("t140:%d,%d,%d,%d,%d\n", bucket(-3), bucket(0), bucket(7), bucket(15), bucket(99));
    return 0;
}
