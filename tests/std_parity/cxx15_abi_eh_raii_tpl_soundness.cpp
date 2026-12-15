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

// P0-11: exceptions through multi-reg return, raw fn ptr, AND outer RAII guard before mismatched catch!
static P16 fail_p16(int k) { if (k > 0) throw 42; return { 1, 2 }; }
static void fail_void() { throw 99; }
static void fail_dbl() { throw 3.5; }
static int g_outer_guard = 0;
struct OuterGuard { ~OuterGuard() { ++g_outer_guard; } };
static void outer_guard_rethrow(void (*fp)()) {
    OuterGuard og;
    try { fp(); } catch (int) {}
}
static int test_p011(void (*fp)()) {
    int r = 0;
    try { P16 p = fail_p16(1); r += (int)p.a; } catch (int e) { r += e; }
    try { fp(); } catch (int e) { r += e * 100; }
    g_outer_guard = 0;
    int caught_d = 0;
    try { outer_guard_rethrow(fail_dbl); } catch (double) { caught_d = 1; }
    return r + caught_d * 100000 + g_outer_guard * 10000;
}

// P0-12: automatic 1D, 2D, partial-throw C++ object arrays, member-array partial unwind, & nested init
static int arr_ctor = 0, arr_dtor = 0;
struct ArrObj {
    int id;
    ArrObj() : id(++arr_ctor) { if (id == 9) throw 7; }
    ArrObj(int v) : id(v) {}
    ~ArrObj() { arr_dtor = arr_dtor * 10 + id; }
};
struct MemArrHolder {
    ArrObj elems[3];
    MemArrHolder() {}
};
struct SubInitObj {
    int v;
    SubInitObj() : v(9) {}
    SubInitObj(int x) : v(x) {}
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
    int d3 = arr_dtor;
    // Member array partial-unwind throw (ctor starts at id=7, 8, throws at 9 -> unwinds 8, 7!)
    arr_ctor = 6; arr_dtor = 0;
    int mcaught = 0;
    try { MemArrHolder mh; (void)mh; } catch (int e) { mcaught = e; }
    int d4 = arr_dtor;
    // Nested 2D sub-aggregate initialization preserves row boundaries!
    SubInitObj mat[2][2] = {{1}, {2}};
    int msum = mat[0][0].v * 1000 + mat[0][1].v * 100 + mat[1][0].v * 10 + mat[1][1].v;
    return d1 * 100000 + d2 + caught * 100 + d3 + (mcaught == 7 && d4 == 87 ? 1 : 0) + (msum == 1929 ? 2 : 0);
}

// P1-06 / F5: explicit function-template specialization (parameterless AND parameterized!)
template<class T> int tag() { return 1; }
template<> int tag<int>() { return 2; }
template<class T> int tag_p(int) { return 1; }
template<> int tag_p<int>(int) { return 2; }

// P1-07 / Part 2 #14: template vs ordinary overload conversion ranking & nonviable SFINAE (unqualified + qualified)
static int pick(double) { return 1; }
template<class T> int pick(T x) { return 2 + (int)(x * 0); }
static int pick_tie(int) { return 10; }
template<class T> int pick_tie(T x) { return 20 + (int)(x * 0); }
static int pick_sf(double) { return 3; }
template<class T> int pick_sf(int) { return 4; }
namespace sfns {
    static int pick_q(double) { return 5; }
    template<class T> int pick_q(int) { return 6; }
}

// P1-08 / Part 1 #12: full-expression temporary cleanup (comma, conditional &&/||/?:, discarded return temp)
static int n_p108 = 0;
struct TmpX { int v; ~TmpX() { ++n_p108; } };
static void use_tmp(const TmpX&) {}
static bool obs_tmp(const TmpX&) { return true; }
static TmpX make_tmp(int v) { return TmpX{v}; }
static int test_p108_ret() {
    n_p108 = 0;
    int a = (use_tmp(TmpX{}), n_p108);
    int b = n_p108;
    n_p108 = 0;
    int c = (true && obs_tmp(TmpX{}), n_p108);
    int d = n_p108;
    n_p108 = 0;
    int e = (false && obs_tmp(TmpX{}), n_p108);
    int f = n_p108;
    n_p108 = 0;
    make_tmp(5);
    int g = n_p108;
    return a * 1000000 + b * 100000 + c * 10000 + d * 1000 + e * 100 + f * 10 + g;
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

// P1-10: template lookahead on shift expressions, namespace comparisons, & forced rollback after >> split
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wparentheses"
#endif
template<int N> static int sh_tpl(int x) { return x + N; }
namespace p110_ns {
    static int cmp_ns(int a, int b, int c) { return a < b > (c); }
}
static int test_p110(int a, int b, int c) {
    int sh_tpl = 0;
    int r_rb = sh_tpl < 1 < 2 >> (1);
    return (a < b >> (c)) * 100 + p110_ns::cmp_ns(1, 2, 0) * 10 + r_rb;
}
#ifdef __clang__
#pragma clang diagnostic pop
#endif

// F6 / R2: C++11 raw string preserving backslash-newline verbatim + comment/string context + spliced prefix!
static int test_f6_raw_str() {
    // R"( comment must not trigger raw-string mode!
    const char *q = "R\"(";
    const char *s = R"(a\
b)";
    const char *sp = R\
"(x\
y)";
    return (q[0] == 'R' && q[1] == '"' && q[2] == '(' && q[3] == 0
        && s[0] == 'a' && s[1] == '\\' && s[2] == '\n' && s[3] == 'b' && s[4] == 0
        && sp[0] == 'x' && sp[1] == '\\' && sp[2] == '\n' && sp[3] == 'y' && sp[4] == 0) ? 1 : 0;
}

// P2-05: legal C++ oversized bitfield
struct BigBfCxx { int x : 40; char c; };
static int test_p205_cxx_bf() {
    BigBfCxx b;
    b.x = -7;
    b.c = 42;
    return (sizeof(BigBfCxx) == 8 ? 100 : 0) + (b.x == -7 ? 10 : 0) + (b.c == 42 ? 1 : 0);
}

// P1-13: alias-safe & exception-safe std::vector & std::deque relocation!
struct ThrowElem {
    int val;
    static int live;
    static int copies_left;
    ThrowElem(int v) : val(v) { ++live; }
    ThrowElem(const ThrowElem& o) : val(o.val) {
        if (copies_left == 0) throw 13;
        if (copies_left > 0) --copies_left;
        ++live;
    }
    ~ThrowElem() { --live; }
};
int ThrowElem::live = 0;
int ThrowElem::copies_left = -1;

static int test_p113() {
    std::vector<int> v(1, 7);
    v.push_back(v[0]);
    v.push_back(v[1]);
    std::deque<int> d;
    for (int i = 0; i < 8; ++i) d.push_back(i + 10);
    d.push_back(d[0]);
    d.push_front(d[1]);

    // Strong exception safety on throwing relocation for vector & deque!
    ThrowElem::live = 0;
    ThrowElem::copies_left = -1;
    int vec_ok = 0;
    {
        std::vector<ThrowElem> tv;
        tv.reserve(2);
        tv.push_back(ThrowElem(11));
        tv.push_back(ThrowElem(22));
        ThrowElem::copies_left = 2; // new element + elem 0 succeed, elem 1 throws!
        int caught = 0;
        try { tv.push_back(ThrowElem(33)); } catch (int e) { caught = e; }
        ThrowElem::copies_left = -1;
        vec_ok = (caught == 13 && tv.size() == 2 && tv[0].val == 11 && tv[1].val == 22 && ThrowElem::live == 2);
    }
    int vec_clean = (ThrowElem::live == 0);

    int deq_ok = 0;
    {
        std::deque<ThrowElem> td;
        for (int i = 0; i < 8; ++i) td.push_back(ThrowElem(i + 1));
        ThrowElem::copies_left = 3; // Carve throws mid-_grow() relocation; libc++ throws on 4th push!
        int caught = 0;
        try {
            for (int k = 0; k < 6; ++k) td.push_back(ThrowElem(100 + k));
        } catch (int e) { caught = e; }
        ThrowElem::copies_left = -1;
        deq_ok = (caught == 13 && td.size() >= 8 && td[0].val == 1 && td[7].val == 8 && ThrowElem::live == (int)td.size());
    }
    int deq_clean = (ThrowElem::live == 0);

    return v[0] * 1000 + v[1] * 100 + v[2] * 10 + (d.back() == 10 && d.front() == 11)
        + (vec_ok && vec_clean ? 10000 : 0) + (deq_ok && deq_clean ? 20000 : 0);
}

// R2 P0-2: C++ constructor & virtual-base C2 constructor register-pressure ABI!
struct RegCtorR2 {
    long long sum;
    RegCtorR2(int a, int b, int c, int d, P16 p, S24 s)
        : sum(a + b + c + d + p.a + p.b + s.a + s.b + s.c) {}
};
struct VBaseR2 {
    int vb;
    VBaseR2(int x = 0) : vb(x) {}
};
struct MidVBaseR2 : virtual VBaseR2 {
    long long ms;
    MidVBaseR2(int a, int b, int c, int d, P16 p)
        : VBaseR2(a), ms(b + c + d + p.a + p.b) {}
};
struct LeafVBaseR2 : MidVBaseR2 {
    LeafVBaseR2() : VBaseR2(5), MidVBaseR2(1, 2, 3, 4, P16{10, 20}) {}
};

// R2 P0-3: Non-trivial derived-to-base by-value slicing must copy-construct Base temporary!
struct BaseSliceR2 {
    int v;
    static int copies;
    BaseSliceR2(int x) : v(x) {}
    BaseSliceR2(const BaseSliceR2& o) : v(o.v) { ++copies; }
    ~BaseSliceR2() {}
};
int BaseSliceR2::copies = 0;
struct DerSliceR2 : BaseSliceR2 {
    int extra;
    DerSliceR2(int x, int e) : BaseSliceR2(x), extra(e) {}
};
static int mutate_base_byval(BaseSliceR2 b) {
    b.v += 100;
    return b.v;
}

// R2 P0-4: True NRVO (0 copies!) + implicit copy of non-trivial member-array invokes element copy ctors!
struct NtArrElem {
    int v;
    static int copies;
    static int live;
    NtArrElem(int x = 0) : v(x) { ++live; }
    NtArrElem(const NtArrElem& o) : v(o.v + 1) { ++copies; ++live; }
    ~NtArrElem() { --live; }
};
int NtArrElem::copies = 0;
int NtArrElem::live = 0;
static NtArrElem make_nrvo_r2(int x) {
    NtArrElem local(x);
    return local;
}
struct ArrWrapR2 {
    NtArrElem a[2];
};
static ArrWrapR2 make_arr_wrap_copy(const ArrWrapR2& src) {
    return src;
}

// R2 P0-6: Explicit member-array ctor initializer (`a{}`) unwinds constructed prefix on throw!
struct ExplArrItem {
    int id;
    static int next_id;
    static int dtor_log;
    ExplArrItem() : id(next_id++) {
        if (id == 2) throw 66;
    }
    ~ExplArrItem() { dtor_log = dtor_log * 10 + (id + 1); }
};
int ExplArrItem::next_id = 0;
int ExplArrItem::dtor_log = 0;
struct ExplArrOwner {
    ExplArrItem a[3];
    ExplArrOwner() : a{} {}
};

// R2 Part 3 #2: Strong exception safety with copyable + throwing-move type (`move_if_noexcept`)!
struct ThrowMoveElem {
    int val;
    static int live;
    static int copies_left;
    ThrowMoveElem(int v) : val(v) { ++live; }
    ThrowMoveElem(const ThrowMoveElem& o) : val(o.val) {
        if (copies_left == 0) throw 77;
        if (copies_left > 0) --copies_left;
        ++live;
    }
    ThrowMoveElem(ThrowMoveElem&& o) : val(o.val) {
        o.val = -999; // poison source if erroneously moved instead of copied!
        if (copies_left == 0) throw 77;
        if (copies_left > 0) --copies_left;
        ++live;
    }
    ~ThrowMoveElem() { --live; }
};
int ThrowMoveElem::live = 0;
int ThrowMoveElem::copies_left = -1;

// R2 Part 3 #4: Member-template names MUST NOT leak into unrelated relational expressions!
struct HasMemTplR2 {
    template<typename T> static int mt_leak(int x) { return x + (int)sizeof(T); }
    template<typename U> struct NestedTplR2 { U x; };
};
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wparentheses"
#endif
static int test_r2_no_mem_tpl_leak(int mt_leak, int NestedTplR2, int c) {
    return (mt_leak < NestedTplR2 > (c)) * 10 + HasMemTplR2::mt_leak<int>(3);
}
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static int test_r2_cxx_all() {
    RegCtorR2 rc(1, 2, 3, 4, P16{5, 6}, S24{7, 8, 9});
    LeafVBaseR2 lv;
    int ctor_ok = (rc.sum == 45 && lv.vb == 5 && lv.ms == 39) ? 1 : 0;

    BaseSliceR2::copies = 0;
    DerSliceR2 ds(42, 99);
    int mv = mutate_base_byval(ds);
    int slice_ok = (mv == 142 && ds.v == 42 && ds.extra == 99 && BaseSliceR2::copies == 1) ? 1 : 0;

    NtArrElem::copies = 0;
    NtArrElem::live = 0;
    int nrvo_ok = 0;
    {
        NtArrElem r = make_nrvo_r2(17);
        nrvo_ok = (r.v == 17 && NtArrElem::copies == 0) ? 1 : 0;
    }
    int arr_copy_ok = 0;
    {
        ArrWrapR2 w1;
        w1.a[0].v = 10;
        w1.a[1].v = 20;
        NtArrElem::copies = 0;
        ArrWrapR2 w2 = make_arr_wrap_copy(w1);
        arr_copy_ok = (w2.a[0].v == 11 && w2.a[1].v == 21 && NtArrElem::copies == 2) ? 1 : 0;
    }
    int arr_live_ok = (NtArrElem::live == 0) ? 1 : 0;

    ExplArrItem::next_id = 0;
    ExplArrItem::dtor_log = 0;
    int expl_caught = 0;
    try { ExplArrOwner ow; } catch (int e) { expl_caught = e; }
    int expl_ok = (expl_caught == 66 && ExplArrItem::dtor_log == 21) ? 1 : 0;

    ThrowMoveElem::live = 0;
    ThrowMoveElem::copies_left = -1;
    int strong_vec_ok = 0;
    {
        std::vector<ThrowMoveElem> sv;
        sv.reserve(2);
        sv.push_back(ThrowMoveElem(10));
        sv.push_back(ThrowMoveElem(20));
        ThrowMoveElem::copies_left = 2; // new tail + elem 0 copy ok, elem 1 throws!
        int c = 0;
        try { sv.push_back(ThrowMoveElem(30)); } catch (int e) { c = e; }
        ThrowMoveElem::copies_left = -1;
        // Original elem 0 MUST still be 10 (NOT -999 moved-from)!
        strong_vec_ok = (c == 77 && sv.size() == 2 && sv[0].val == 10 && sv[1].val == 20 && ThrowMoveElem::live == 2) ? 1 : 0;
    }
    int strong_deq_ok = 0;
    {
        std::deque<ThrowMoveElem> sd;
        for (int i = 0; i < 8; ++i) sd.push_back(ThrowMoveElem(10 + i));
        ThrowMoveElem::copies_left = 2;
        int c = 0;
        try {
            for (int k = 0; k < 6; ++k) sd.push_front(ThrowMoveElem(90 + k));
        } catch (int e) { c = e; }
        ThrowMoveElem::copies_left = -1;
        strong_deq_ok = (c == 77 && sd.size() >= 8 && sd.back().val == 17 && sd[0].val != -999 && ThrowMoveElem::live == (int)sd.size()) ? 1 : 0;
    }
    int strong_clean = (ThrowMoveElem::live == 0) ? 1 : 0;

    int leak_ok = (test_r2_no_mem_tpl_leak(1, 5, 0) == 17) ? 1 : 0;
    return ctor_ok * 1000000 + slice_ok * 100000 + (nrvo_ok && arr_copy_ok && arr_live_ok ? 10000 : 0)
        + expl_ok * 1000 + (strong_vec_ok && strong_deq_ok && strong_clean ? 100 : 0) + leak_ok;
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
    std::printf("P006=%lld,%.0f,%lld,%d,%d P011=%d P012=%d P106=%d,%d,%d,%d P107=%d,%d,%d,%d P108=%d,%d P109=%d,%d P110=%d F6=%d P205=%d P113=%d R2=%d\n",
                p.a + p.b, (double)(h.v[0] + h.v[1] + h.v[2]), s24.a + s24.b + s24.c, nt_v, Nt::live,
                test_p011(fail_void), test_p012(),
                tag<double>(), tag<int>(), tag_p<double>(0), tag_p<int>(0),
                pick(0), pick_tie(0), pick_sf(0), sfns::pick_q(0),
                r108, r108_end,
                r109, r109_end,
                test_p110(1, 8, 1),
                test_f6_raw_str(),
                test_p205_cxx_bf(),
                test_p113(),
                test_r2_cxx_all());
    return 0;
}
