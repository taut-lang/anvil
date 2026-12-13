#include <stdio.h>
#include <stdint.h>
int main(void) {
    double d = -4294967297.0;
    int64_t s64 = (int64_t)d;
    uint64_t big = 10000000000000000000ULL;
    double dbig = (double)big;
    int ok = (dbig > 9.9e18 && dbig < 1.01e19) ? 1 : 0;
    float f = 1.5f;
    double df = (double)f + 0.25;
    printf("t51:%lld,%d,%.2f\n", (long long)s64, ok, df);
    return (s64 == -4294967297LL && ok == 1 && df == 1.75) ? 0 : 1;
}
