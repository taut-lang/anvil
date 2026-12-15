// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
static int apply(int (*fn)(int), int x) { return fn(x); }
int main() {
    int base = 10;
    auto lam = [c = base + 5](int x) mutable { c += x; return c; };
    int a = lam(3);
    int b = lam(4);
    int r = apply([](int v) { return v * v; }, 9);
    auto gen = [](auto x, auto y) { return x + y; };
    int ref_target = 100;
    auto rlam = [&t = ref_target](int d) { t += d; return t; };
    std::printf("lam:%d,%d|%d|%d,%.1f|%d,%d\n",
                a, b, r, gen(2, 3), gen(1.5, 2.5), rlam(7), ref_target);
    return 0;
}
