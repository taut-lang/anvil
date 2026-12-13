// carve-dg: exec std=c++26 diff=0 expect=dg53:35,10
#include <stdio.h>
int mul_pos(int a, int b) pre(a > 0) pre(b > 0) post(r: r >= a) {
    contract_assert(b >= 1);
    return a * b;
}
int main(void) {
    printf("dg53:%d,%d\n", mul_pos(7, 5), mul_pos(10, 1));
    return 0;
}
