// carve-dg: exec std=c++20 diff=1 expect=dg99:11,12,13,10
#include <stdio.h>
int main() {
    int base = 10;
    auto gen = [base]() mutable { base += 1; return base; };
    int a = gen(), b = gen(), c = gen();
    printf("dg99:%d,%d,%d,%d\n", a, b, c, base);
    return 0;
}
