// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
struct ErrBase {
    int code;
    ErrBase(int c) : code(c) {}
    virtual ~ErrBase() {}
    virtual int kind() const { return 1; }
};
struct ErrDer : ErrBase {
    int sub;
    ErrDer(int c, int s) : ErrBase(c), sub(s) {}
    int kind() const override { return 2; }
};
struct Tr {
    int id;
    Tr(int i) : id(i) { std::printf("+%d ", id); }
    ~Tr() { std::printf("-%d ", id); }
};
static void inner() {
    Tr t2(2);
    try {
        throw ErrDer(42, 7);
    } catch (...) {
        throw;
    }
}
static void mid() {
    Tr t1(1);
    inner();
}
int main() {
    try {
        Tr t0(0);
        mid();
    } catch (const ErrBase& e) {
        std::printf("base:%d,%d\n", e.code, e.kind());
    }
    return 0;
}
