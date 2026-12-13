// carve-dg: exec std=c++23 diff=1 expect=dg100:120,55
#include <stdio.h>
int main() {
    auto fact = [](this auto&& self, int n) -> int { return n <= 1 ? 1 : n * self(n - 1); };
    auto fib = [](this auto&& self, int n) -> int { return n <= 1 ? n : self(n - 1) + self(n - 2); };
    printf("dg100:%d,%d\n", fact(5), fib(10));
    return 0;
}
