// carve-dg: exec std=c++23 diff=1 expect=dg185:55
#include <stdio.h>
int main() {
    auto fib = [](this auto&& self, int n) -> int {
        return n <= 1 ? n : self(n - 1) + self(n - 2);
    };
    printf("dg185:%d\n", fib(10));
    return 0;
}
