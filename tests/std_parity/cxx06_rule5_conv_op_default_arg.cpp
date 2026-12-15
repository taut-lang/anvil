// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
#include <utility>
struct Buf {
    int v;
    Buf(int x = 0) : v(x) { std::printf("C(%d) ", v); }
    Buf(const Buf& o) : v(o.v) { std::printf("CC(%d) ", v); }
    Buf(Buf&& o) noexcept : v(o.v) { o.v = -1; std::printf("MC(%d) ", v); }
    Buf& operator=(const Buf& o) { v = o.v; std::printf("CA(%d) ", v); return *this; }
    Buf& operator=(Buf&& o) noexcept { v = o.v; o.v = -2; std::printf("MA(%d) ", v); return *this; }
    ~Buf() { std::printf("D(%d) ", v); }
};
struct Handle {
    int fd;
    explicit operator bool() const { return fd >= 0; }
    operator int() const { return fd; }
    operator double() const { return (double)fd + 0.5; }
};
struct VBase {
    virtual int f(int x = 10) const { return x + 1; }
    virtual ~VBase() = default;
};
struct VDer : VBase {
    int f(int x = 20) const override { return x + 100; }
};
int main() {
    {
        Buf a(10);
        Buf b(a);
        Buf c(std::move(a));
        b = c;
        c = std::move(b);
    }
    Handle ha{3}, hb{-1};
    int iv = ha;
    double dv = ha;
    VDer vd;
    VBase* vbp = &vd;
    std::printf("|%d,%d,%d,%d,%.1f|%d,%d\n",
                ha ? 1 : 0, hb ? 1 : 0, (!hb) ? 1 : 0, iv, dv, vd.f(), vbp->f());
    return 0;
}
