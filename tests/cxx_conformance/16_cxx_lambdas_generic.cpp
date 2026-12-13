// C++11/14 Lambdas: `[]`, fn-ptr decay, `[=]`, `[&]`, `[x, &y]`, `mutable`, generic `[](auto x)`
extern "C" int printf(const char *fmt, ...);

int apply_fp(int (*fn)(int), int v) {
    return fn(v);
}

int main() {
    auto sq = [](int x) { return x * x; };
    int r1 = apply_fp(sq, 6);

    int base = 10;
    int acc = 1;
    auto by_val = [=](int k) { return base + k; };
    auto by_ref = [&](int k) { acc += k; return acc; };
    auto mixed = [base, &acc](int k) { acc += base * k; return acc; };

    int r2 = by_val(5);
    int r3 = by_ref(4);
    int r4 = mixed(2);

    auto gen_add = [](auto a, auto b) { return a + b; };
    int g1 = gen_add(7, 8);
    double g2 = gen_add(1.25, 2.5);

    printf("lam:%d,%d,%d,%d,%d,%d,%.2f\n", r1, r2, r3, r4, acc, g1, g2);
    return 0;
}
