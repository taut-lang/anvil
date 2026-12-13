#include <stdio.h>
int main(void) {
    unsigned char uc = 200;
    signed char sc = -10;
    int s = uc + sc;
    unsigned short us = 65000;
    int t = (int)us - 66000;
    unsigned int u = 1u;
    int neg = -1;
    int cmp1 = (neg < (int)u) ? 1 : 0;
    int cmp2 = ((unsigned int)neg > u) ? 1 : 0;
    printf("t33:%d,%d,%d,%d\n", s, t, cmp1, cmp2);
    return (s == 190 && t == -1000 && cmp1 == 1 && cmp2 == 1) ? 0 : 1;
}
