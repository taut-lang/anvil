#include <stdio.h>

int require_pos(int x)
    pre(x > 0)
{
    return x * 2;
}

int main(void) {
    int v = require_pos(-5);
    printf("after:%d\n", v);
    return 0;
}
