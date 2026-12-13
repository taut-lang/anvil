#include <stdio.h>

int checked_scale(int x, int k)
    pre(x >= 0)
    pre(k > 0)
    post(r: r >= 0)
{
    contract_assert(k != 0);
    return x * k;
}

int main(void) {
    int a = checked_scale(7, 6);
    int b = checked_scale(0, 5);
    printf("ctr:%d,%d\n", a, b);
    return 0;
}
