#include <stdio.h>
static int classify(long long x) {
    switch (x) {
        case -1000000000000LL: return 1;
        case 0LL: return 2;
        case 42LL: return 3;
        case 1000000000000LL: return 4;
        default: return 9;
    }
}
int main(void) {
    int r = classify(-1000000000000LL)*1000 + classify(0)*100 + classify(42)*10 + classify(1000000000000LL) + classify(7);
    printf("t19:%d\n", r);
    return (r == 1243) ? 0 : 1;
}
