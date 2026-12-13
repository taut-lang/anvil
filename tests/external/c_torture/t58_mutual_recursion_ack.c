#include <stdio.h>
static int is_odd(int n);
static int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }
static int is_odd(int n)  { return n == 0 ? 0 : is_even(n - 1); }
static int ack(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ack(m - 1, 1);
    return ack(m - 1, ack(m, n - 1));
}
int main(void) {
    int r1 = is_even(14), r2 = is_odd(15), r3 = ack(3, 4);
    printf("t58:%d,%d,%d\n", r1, r2, r3);
    return (r1 == 1 && r2 == 1 && r3 == 125) ? 0 : 1;
}
