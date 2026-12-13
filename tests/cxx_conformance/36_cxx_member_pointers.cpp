#include <cstdio>

struct Calc {
    int x;
    int y;
    Calc(int a, int b) : x(a), y(b) {}
    virtual ~Calc() {}
    int sum_add(int k) const { return x + y + k; }
    virtual int eval(int k) const { return x * k + y; }
};

struct FancyCalc : Calc {
    int z;
    FancyCalc(int a, int b, int c) : Calc(a, b), z(c) {}
    int eval(int k) const override { return (x + y + z) * k; }
};

int apply_data(Calc& obj, int Calc::*pm, int delta) {
    obj.*pm += delta;
    return obj.*pm;
}

int apply_fn(const Calc* p, int (Calc::*mf)(int) const, int arg) {
    return (p->*mf)(arg);
}

int main() {
    Calc c(3, 5);
    int Calc::*px = &Calc::x;
    int Calc::*py = &Calc::y;
    int r1 = apply_data(c, px, 4);
    int r2 = apply_data(c, py, 10);

    int (Calc::*mf_nv)(int) const = &Calc::sum_add;
    int (Calc::*mf_v)(int) const = &Calc::eval;

    int r3 = (c.*mf_nv)(2);
    int r4 = apply_fn(&c, mf_v, 3);

    FancyCalc fc(2, 3, 5);
    Calc* bp = &fc;
    int r5 = apply_fn(bp, mf_nv, 1);
    int r6 = apply_fn(bp, mf_v, 4);
    int r7 = (fc.*mf_v)(2);

    printf("mptr:%d,%d,%d,%d,%d,%d,%d\n", r1, r2, r3, r4, r5, r6, r7);
    return 0;
}
