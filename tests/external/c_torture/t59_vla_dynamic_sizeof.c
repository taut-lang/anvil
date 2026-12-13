#include <stdio.h>
static int run_vla(int n) {
    int arr[n];
    for (int i = 0; i < n; ++i) arr[i] = i * i;
    int s = (int)sizeof(arr);
    for (int i = 0; i < n; ++i) s += arr[i];
    return s;
}
int main(void) {
    int a = run_vla(5);
    int b = run_vla(8);
    printf("t59:%d,%d\n", a, b);
    return (a == 50 && b == 172) ? 0 : 1;
}
