// carve-dg: exec std=c++14 diff=1 expect=dg156:15,42
#include <stdio.h>
static decltype(auto) get_sum(int a, int b) { return a + b; }
static decltype(auto) get_prod(int a, int b) { return a * b; }
int main() {
    printf("dg156:%d,%d\n", get_sum(7, 8), get_prod(6, 7));
    return 0;
}
