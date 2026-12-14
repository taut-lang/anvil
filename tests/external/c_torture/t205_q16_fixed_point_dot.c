#include <stdio.h>
#include <stdint.h>
int main(void) {
    int32_t a[4] = { 98304, -32768, 131072, 16384 }; // 1.5, -0.5, 2.0, 0.25
    int32_t b[4] = { 65536, 131072, 49152, 262144 }; // 1.0,  2.0, 0.75, 4.0
    int64_t acc = 0;
    for (int i = 0; i < 4; ++i) acc += ((int64_t)a[i] * b[i]) >> 16;
    printf("t205:%lld\n", (long long)acc);
    return 0;
}
