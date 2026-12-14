// carve-dg: exec std=c++26 diff=0 expect=dg195:25
#include <stdio.h>
int sq_pos(int x) pre(x > 0) post(r: r >= x) {
    contract_assert(x < 1000);
    return x * x;
}
int main() {
    printf("dg195:%d\n", sq_pos(5));
    return 0;
}
