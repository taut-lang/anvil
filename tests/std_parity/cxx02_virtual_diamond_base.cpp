// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
struct V {
    int x;
    V(int v = 99) : x(v) { std::printf("V(%d) ", x); }
    virtual ~V() { std::printf("~V(%d) ", x); }
    virtual int get() const { return x; }
};
struct L : virtual V {
    int l;
    L(int a) : V(a + 1), l(a) { std::printf("L(%d) ", l); }
    ~L() { std::printf("~L "); }
};
struct R : virtual V {
    int r;
    R(int b) : V(b + 2), r(b) { std::printf("R(%d) ", r); }
    ~R() { std::printf("~R "); }
};
struct D : L, R {
    D() : V(42), L(10), R(20) { std::printf("D "); }
    ~D() { std::printf("~D "); }
};
int main() {
    {
        D d;
        L* lp = &d;
        R* rp = &d;
        V* vp = &d;
        std::printf("[%d,%d,%d] ", lp->x, rp->x, vp->get());
    }
    std::printf("\n");
    return 0;
}
