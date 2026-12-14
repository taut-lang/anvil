// carve-dg: exec std=c++20 diff=1 expect=dg171:55
#include <stdio.h>
int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    int acc = 0;
    for (int idx = 1; int v : arr) {
        acc += v * idx;
        idx++;
    }
    printf("dg171:%d\n", acc);
    return 0;
}
