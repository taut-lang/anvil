#include <stdio.h>
int main(void) {
    int a = 0b1010'0101;
    int b = 1'000'000;
    int c = 0xDEAD'BEEF & 0xFFFF;
    printf("t239:%d,%d,%x\n", a, b, c);
    return 0;
}
