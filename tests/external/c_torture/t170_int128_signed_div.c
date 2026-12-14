#include <stdio.h>
int main(void) {
    __int128 a = -((__int128)1000000000000LL * 1000000000LL);
    __int128 b = 97;
    __int128 q = a / b;
    __int128 r = a % b;
    printf("t170:%d,%lld\n", (q * b + r == a) ? 1 : 0, (long long)r);
    return 0;
}
