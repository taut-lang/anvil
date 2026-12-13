#include <stdio.h>

struct Doubler {
    int twice(this auto&& self) {
        return self.value() * 2;
    }
    int triple_plus(this auto&& self, int k) {
        return self.value() * 3 + k;
    }
};

struct Box : Doubler {
    int v;
    Box(int x) : v(x) {}
    int value() const { return v; }
};

struct ScaledBox : Doubler {
    int v;
    int scale;
    ScaledBox(int x, int s) : v(x), scale(s) {}
    int value() const { return v * scale; }
};

int main(void) {
    auto fib = [](this auto&& self, int n) -> int {
        if (n <= 1) return n;
        return self(n - 1) + self(n - 2);
    };
    auto fact = [](this auto&& self, int n) -> int {
        return n <= 1 ? 1 : n * self(n - 1);
    };
    Box b(7);
    ScaledBox sb(5, 4);
    printf("dthis:%d,%d,%d,%d,%d\n", fib(10), fact(6), b.twice(), sb.twice(), sb.triple_plus(2));
    return 0;
}
