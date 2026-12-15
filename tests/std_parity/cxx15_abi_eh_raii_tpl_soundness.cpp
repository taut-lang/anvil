// std-parity: std=c++17
// Regression suite covering P0-06, P0-11, P0-12, P1-06, P1-07, P1-08, P1-09, P1-10, P1-13
#include <cstdio>
#include <vector>
#include <deque>

// P0-06: virtual multi-register & SRet & non-trivial returns
struct P16 { long long a, b; };
struct Hfa3 { float v[3]; };
struct S24 { long long a, b, c; };
struct Nt {
    int v;
    static int live;
    Nt(int x) : v(x) { ++live; }
    Nt(const Nt& o) : v(o.v + 100) { ++live; }
    ~Nt() { --live; }
};
int Nt::live = 0;

struct BaseV {
    virtual ~BaseV() {}
    virtual P16 get_p16() = 0;
    virtual Hfa3 get_hfa3() = 0;
    virtual S24 get_s24() = 0;
    virtual Nt get_nt(int x) = 0;
};
struct DerV : BaseV {
    P16 get_p16() override { return { 11, 22 }; }
    Hfa3 get_hfa3() override { return { { 1.0f, 2.0f, 3.0f } }; }
    S24 get_s24() override { return { 100, 200, 300 }; }
    Nt get_nt(int x) override { return Nt(x * 3); }
};

// P0-11: exceptions through multi-reg return & raw fn ptr
static P16 fail_p16(int k) { if (k > 0) throw 42; return { 1, 2 }; }
static void fail_void() { throw 99; }
static int test_p011(void (*fp)()) {
    int r = 0;
    try { P16 p = fail_p16(1); r += (int)p.a; } catch (int e) { r += e; }
    try { fp(); } catch (int e) { r += e * 100; }
    return r;
}

// P0-12: automatic 1D, 2D, and partial-throw C++ object arrays
static int arr_ctor = 0, arr_dtor = 0;
struct ArrObj {
    int id;
    ArrObj() : id(++arr_ctor) { if (id == 9) throw 7; }
    ~ArrObj() { arr_dtor = arr_dtor * 10 + id; }
};
static int test_p012() {
    arr_ctor = 0; arr_dtor = 0;
    { ArrObj a[2]; (void)a; }
    int d1 = arr_dtor;
    arr_dtor = 0;
    { ArrObj m[2][2]; (void)m; }
    int d2 = arr_dtor;
    arr_dtor = 0;
    int caught = 0;
    try { ArrObj b[4]; (void)b; } catch (int e) { caught = e; }
    return d1 * 100000 + d2 + caught * 100 + arr_dtor;
}

// P1-06: explicit function-template specialization matching <int> vs <double>
template<class T> int tag() { return 1; }
template<> int tag<int>() { return 2; }

// P1-07: template vs ordinary overload conversion ranking
static int pick(double) { return 1; }
template<class T> int pick(T x) { return 2 + (int)(x * 0); }
static int pick_tie(int) { return 10; }
template<class T> int pick_tie(T x) { return 20 + (int)(x * 0); }

// P1-08: full-expression temporary cleanup
static int n_p108 = 0;
struct TmpX { int v; ~TmpX() { ++n_p108; } };
static void use_tmp(const TmpX&) {}
static int test_p108_ret() {
    n_p108 = 0;
    return (use_tmp(TmpX{}), n_p108);
}

// P1-09: backward goto same-block destructor
static int n_p109 = 0;
struct GotoX { int k; ~GotoX() { ++n_p109; } };
static int test_p109() {
    n_p109 = 0;
    int i = 0;
L:  ;
    GotoX x;
    if (i++ == 0) goto L;
    return n_p109;
}

// P1-10: template lookahead on shift expressions
static int test_p110(int a, int b, int c) {
    return a < b >> (c);
}

// P1-13: alias-safe std::vector::push_back(v[0]) & std::deque::push_back(d[0])
static int test_p113() {
    std::vector<int> v(1, 7);
    v.push_back(v[0]);
    v.push_back(v[1]);
    std::deque<int> d;
    for (int i = 0; i < 8; ++i) d.push_back(i + 10);
    d.push_back(d[0]);
    d.push_front(d[1]);
    return v[0] * 1000 + v[1] * 100 + v[2] * 10 + (d.back() == 10 && d.front() == 11);
}

int main() {
    DerV dv;
    BaseV* b = &dv;
    P16 p = b->get_p16();
    Hfa3 h = b->get_hfa3();
    S24 s24 = b->get_s24();
    int nt_v = 0;
    { Nt nt = b->get_nt(7); nt_v = nt.v; }
    int r108 = test_p108_ret();
    int r108_end = n_p108;
    int r109 = test_p109();
    int r109_end = n_p109;
    std::printf("P006=%lld,%.0f,%lld,%d,%d P011=%d P012=%d P106=%d,%d P107=%d,%d P108=%d,%d P109=%d,%d P110=%d P113=%d\n",
                p.a + p.b, (double)(h.v[0] + h.v[1] + h.v[2]), s24.a + s24.b + s24.c, nt_v, Nt::live,
                test_p011(fail_void), test_p012(),
                tag<double>(), tag<int>(),
                pick(0), pick_tie(0),
                r108, r108_end,
                r109, r109_end,
                test_p110(1, 8, 1),
                test_p113());
    return 0;
}
