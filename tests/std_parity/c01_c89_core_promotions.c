/* std-parity: lang=c std=c89 diff=1 */
#include <stdio.h>
int main(void) {
    int neg = -1;
    unsigned int one = 1u;
    int cmp1 = (neg < one);
    unsigned char uc1 = 200, uc2 = 200;
    int sum_uc = uc1 + uc2;
    int cmp_uc = (uc1 - 250) < 0;
    short sh = -5;
    int sh_shr = sh >> 1;
    int x = 1;
    unsigned long sz = (unsigned long)sizeof(x++);
    int div_c89 = 20 //* C89 slash + block comment = division! */
        4;
    printf("c89:%d,%d,%d,%d,%d,%lu,%d\n", cmp1, sum_uc, cmp_uc, sh_shr, x, sz, div_c89);
    return 0;
}
