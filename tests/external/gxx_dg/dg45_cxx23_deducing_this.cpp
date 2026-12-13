// anvil-dg: exec std=c++23 diff=1 expect=dg45:34,24
#include <stdio.h>
struct Mixin {
    int quad(this auto&& self) { return self.get() * 4; }
};
struct Leaf : Mixin {
    int v;
    Leaf(int x) : v(x) {}
    int get() const { return v; }
};
int main(void) {
    auto fib = [](this auto&& self, int n) -> int { return n <= 1 ? n : self(n - 1) + self(n - 2); };
    Leaf l(6);
    printf("dg45:%d,%d\n", fib(9), l.quad());
    return 0;
}
