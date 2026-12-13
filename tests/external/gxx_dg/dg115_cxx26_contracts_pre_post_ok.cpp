// carve-dg: exec std=c++26 diff=0 expect=dg115:15
#include <stdio.h>
static int safe_add(int a, int b) pre(a >= 0 && b >= 0) post(r: r >= a) {
    contract_assert(a + b >= b);
    return a + b;
}
int main() {
    printf("dg115:%d\n", safe_add(6, 9));
    return 0;
}
