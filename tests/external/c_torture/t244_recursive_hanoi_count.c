#include <stdio.h>
static int hanoi(int n, int from, int to, int aux) {
    if (n == 0) return 0;
    return hanoi(n - 1, from, aux, to) + 1 + hanoi(n - 1, aux, to, from);
}
int main(void) {
    printf("t244:%d,%d\n", hanoi(5, 1, 3, 2), hanoi(10, 1, 3, 2));
    return 0;
}
