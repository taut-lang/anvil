// anvil-dg: exec std=c++20 diff=1 expect=dg21:20,40
#include <stdio.h>
int main(void) {
    int arr[4] = {2, 4, 6, 8};
    int sum = 0;
    for (int& x : arr) { sum += x; x *= 2; }
    int sum2 = 0;
    for (int factor = 1; int y : arr) { sum2 += y * factor; }
    printf("dg21:%d,%d\n", sum, sum2);
    return 0;
}
