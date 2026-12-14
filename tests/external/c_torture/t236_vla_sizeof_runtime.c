#include <stdio.h>
static size_t vla_bytes(int n) {
    double arr[n];
    arr[0] = 1.0;
    return sizeof(arr) + (size_t)(arr[0] > 0.0);
}
int main(void) {
    printf("t236:%zu,%zu\n", vla_bytes(5), vla_bytes(12));
    return 0;
}
