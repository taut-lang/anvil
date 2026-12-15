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

// F6 / R2 / R4: C++11 raw string preserving backslash-newline verbatim + comment/string context + spliced prefix & physical __LINE__!
static int test_f6_raw_str() {
    // R"( comment must not trigger raw-string mode!
    const char *q = "R\"(";
    const char *s = R"(a\
b)";
    const char *sp = R\
"(x\
y)";
#line 100
    const char *rs_ln = R\
"(a
b)"; int ln_after_raw = __LINE__;
    return (q[0] == 'R' && q[1] == '"' && q[2] == '(' && q[3] == 0
        && s[0] == 'a' && s[1] == '\\' && s[2] == '\n' && s[3] == 'b' && s[4] == 0
        && sp[0] == 'x' && sp[1] == '\\' && sp[2] == '\n' && sp[3] == 'y' && sp[4] == 0
        && rs_ln[0] == 'a' && rs_ln[1] == '\n' && rs_ln[2] == 'b' && rs_ln[3] == 0
        && ln_after_raw == 102) ? 1 : 0;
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

// R4: Constructor type-trait soundness (default/converting/const-ref/rvalue-ref/trivial/nothrow)
struct NoDefCtorR4 { NoDefCtorR4(int) {} };
struct DefTrivR4 { int x; DefTrivR4() = default; };
struct MoveOnlyR4 {
    int v;
    MoveOnlyR4() = default;
    MoveOnlyR4(MoveOnlyR4&& o) noexcept : v(o.v) {}
    MoveOnlyR4(const MoveOnlyR4&) = delete;
};
struct UserConvR4 { UserConvR4(int) {} };
static_assert(!__is_constructible(NoDefCtorR4), "A(int) is not default constructible");
static_assert(__is_trivially_constructible(DefTrivR4), "A()=default is trivially default constructible");
static_assert(__is_constructible(MoveOnlyR4, MoveOnlyR4&&), "move constructible");
static_assert(__is_nothrow_constructible(MoveOnlyR4, MoveOnlyR4&&), "nothrow move constructible");
static_assert(!__is_constructible(MoveOnlyR4, const MoveOnlyR4&&), "const rvalue cannot bind T&&");
static_assert(!__is_constructible(MoveOnlyR4, const MoveOnlyR4&), "deleted copy ctor");
static_assert(__is_constructible(UserConvR4, int), "converting ctor constructible");
static_assert(!__is_trivially_constructible(UserConvR4, int), "user converting ctor is non-trivial");

// R5: Multi-overload copy ctor resolution, throwing default member init nothrow, & private ctor access!
struct CopyOrderR5 {
    CopyOrderR5() = default;
    CopyOrderR5(CopyOrderR5&) = delete;
    CopyOrderR5(const CopyOrderR5&) noexcept {}
};
static_assert(!__is_constructible(CopyOrderR5, CopyOrderR5&), "deleted X(X&) wins over X(const X&)");
static_assert(__is_nothrow_constructible(CopyOrderR5, const CopyOrderR5&), "const X& binds X(const X&) noexcept");
static int may_throw_r5() { return 1; }
static int no_throw_r5() noexcept { return 1; }
struct ThrowInitR5 { int x = may_throw_r5(); };
struct NothrowInitR5 { int x = no_throw_r5(); };
class PrivCtorR5 { PrivCtorR5() = default; };
static_assert(!__is_nothrow_constructible(ThrowInitR5), "throwing default member init");
static_assert(__is_nothrow_constructible(NothrowInitR5), "noexcept default member init");
static_assert(!__is_constructible(PrivCtorR5), "private default ctor inaccessible");

// R5 P1-1: Implicit copy partial unwind destroys completed base subobject!
static int g_base_unwind_r5 = 0;
struct BaseUnwindR5 {
    int bv;
    BaseUnwindR5(int v = 5) : bv(v) {}
    ~BaseUnwindR5() { ++g_base_unwind_r5; }
};
struct ThrowMemR5 {
    static int armed;
    ThrowMemR5() = default;
    ThrowMemR5(const ThrowMemR5&) { if (armed) throw 41; }
};
int ThrowMemR5::armed = 0;
struct DerUnwindR5 : BaseUnwindR5 {
    ThrowMemR5 m;
};
static DerUnwindR5 copy_der_unwind_r5(const DerUnwindR5& d) { return d; }

// R5 P1-2: Secondary-base return-value slicing adjusts source pointer AND installs Base vptr!
struct SecA {
    int a;
    SecA(int x = 11) : a(x) {}
    virtual int fa() { return a; }
};
struct SecB {
    int b;
    SecB(int y = 22) : b(y) {}
    virtual int fb() { return b; }
};
struct SecD : SecA, SecB {
    SecD(int x, int y) : SecA(x), SecB(y) {}
    int fb() override { return b + 1000; }
};
static SecB slice_sec_b(const SecD& d) { return d; }

// R4: Shadowed-local NRVO soundness (MUST NOT reuse outer slot for inner shadowed `x`!)
struct ShadowNrvoR4 {
    int v;
    static int live;
    ShadowNrvoR4(int x) : v(x) { ++live; }
    ShadowNrvoR4(const ShadowNrvoR4& o) : v(o.v) { ++live; }
    ~ShadowNrvoR4() { --live; }
};
int ShadowNrvoR4::live = 0;
static ShadowNrvoR4 make_shadow_nrvo(bool b) {
    ShadowNrvoR4 x(10);
    if (b) {
        ShadowNrvoR4 x(20);
        return x;
    }
    return x;
}

// R5 P1-4: Range-for shadowing local declaration must NOT trigger outer NRVO!
static ShadowNrvoR4 make_rf_nrvo(ShadowNrvoR4 (&items)[2]) {
    ShadowNrvoR4 x(10);
    for (ShadowNrvoR4& x : items) {
        return x;
    }
    return x;
}

// R4: Polymorphic derived-to-base by-value slicing MUST install Base vptr!
struct PolySliceBase {
    int v;
    PolySliceBase(int x) : v(x) {}
    virtual int value() { return v + 1; }
};
struct PolySliceDer : PolySliceBase {
    PolySliceDer(int x) : PolySliceBase(x) {}
    int value() override { return v + 100; }
};
static int consume_poly_base(PolySliceBase b) { return b.value(); }

// R4: Implicit memberwise copy partial unwind on throwing array element!
struct ThrowCopyElemR4 {
    int id;
    static int dtor_log;
    static int fail_id;
    ThrowCopyElemR4(int i = 0) : id(i) {}
    ThrowCopyElemR4(const ThrowCopyElemR4& o) : id(o.id) {
        if (id == fail_id) throw 55;
    }
    ~ThrowCopyElemR4() { dtor_log = dtor_log * 10 + id; }
};
int ThrowCopyElemR4::dtor_log = 0;
int ThrowCopyElemR4::fail_id = -1;
struct ThrowCopyWrapR4 { ThrowCopyElemR4 items[3]; };
static ThrowCopyWrapR4 copy_wrap_r4(const ThrowCopyWrapR4& src) { return src; }

// R4: Multidimensional brace-elided explicit member-array init + partial unwind!
struct MdItemR4 {
    int id;
    static int dtor_log;
    static int fail_val;
    MdItemR4(int v = 9) : id(v) { if (v == fail_val) throw 88; }
    ~MdItemR4() { dtor_log = dtor_log * 10 + id; }
};
int MdItemR4::dtor_log = 0;
int MdItemR4::fail_val = -1;
struct MdOwnerR4 {
    MdItemR4 a[2][2];
    MdOwnerR4() : a{1, 2, 3, 4} {}
};

// R2 & R4 Part 3: Scoped member templates, out-of-line member templates, instantiated nested `final` template,
// and in-class non-type template value arg `Box<K<int>::value>`!
template<int N> struct BoxValR4 { static constexpr int k = N; };
struct HasMemTplR2 {
    template<typename T> static int mt_leak(int x) { return x + (int)sizeof(T); }
    template<typename T> static int ool_fn(int x);
    template<typename U> struct NestedTplR2 { static constexpr int value = (int)sizeof(U); U x; };
    BoxValR4<NestedTplR2<int>::value> boxed;
};
template<typename T> int HasMemTplR2::ool_fn(int x) { return x + (int)sizeof(T); }
template<class T>
struct OuterFinalR4 {
    template<class U>
    struct Inner final {
        T first;
        U second;
    };
};
// R5 Part 3: Out-of-line member scope restoration, nested template-type argument, & alignas(32) nested template!
struct OolScopeR5 {
    template<class T> static int ool_g(int x) { return x + (int)sizeof(T); }
    template<class T> static int ool_self(int x);
    template<class T> struct OolK { T v; };
};
template<class T> int OolScopeR5::ool_self(int x) {
    OolK<int> k;
    k.v = ool_g<T>(x);
    return k.v;
}
template<class T> struct WrapTypeR5 {
    static constexpr int sz = (int)sizeof(T);
};
template<class T>
struct OuterAlignR5 {
    template<class U>
    struct alignas(32) Inner final {
        T a;
        U b;
    };
};
// R6 Part 1a: Implicit-copy unwind vptr on base with virtual base copied from further-derived source `E : D`!
int g_vptr_unwind_seen_r6 = 0;
struct VBaseUnwR6 {
    int magic;
    VBaseUnwR6(int m = 77) : magic(m) {}
    ~VBaseUnwR6() { g_vptr_unwind_seen_r6 += 1000; }
};
struct BaseWithVbR6 : virtual VBaseUnwR6 {
    int tag;
    BaseWithVbR6() : VBaseUnwR6(77), tag(1) {}
    virtual int ping() { return 1; }
    ~BaseWithVbR6() { g_vptr_unwind_seen_r6 += this->magic; }
};
struct ThrowBaseR6 {
    static int armed;
    ThrowBaseR6() = default;
    ThrowBaseR6(const ThrowBaseR6&) { if (armed) throw 61; }
};
int ThrowBaseR6::armed = 0;
struct DerSliceUnwR6 : BaseWithVbR6, ThrowBaseR6 {};
struct FurtherDerR6 : DerSliceUnwR6 {
    long long pad[8]; // shifts VBaseUnwR6 offset far beyond sizeof(DerSliceUnwR6)!
    FurtherDerR6() : VBaseUnwR6(77), DerSliceUnwR6() { pad[0] = 0; }
};
static DerSliceUnwR6 copy_der_slice_unw_r6(const DerSliceUnwR6& s) { return s; }

// R6 Part 2: Out-of-line `is_static` overload matching, owner scope shadowing, 3-level nested type, dependent `alignas(N)`!
struct OolStaticOvR6 {
    int bias;
    template<class T> static int f(T *p);
    template<class T> int f(T v);
};
template<class T> int OolStaticOvR6::f(T *p) { return (int)(*p) + 100; }
template<class T> int OolStaticOvR6::f(T v) { return bias + (int)v; }

struct ShadowOwnerR6 {
    template<class T> struct K { T v; };
};
namespace ns_r6 {
    struct ShadowOwnerR6 {
        int m(int K, int a, int b);
    };
    #ifdef __clang__
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wparentheses"
    #endif
    int ShadowOwnerR6::m(int K, int a, int b) { return (K < a > b); }
    #ifdef __clang__
    #pragma clang diagnostic pop
    #endif
}

template<class T>
struct Outer3R6 {
    template<class U>
    struct Inner3 {
        struct Leaf {
            T first;
            U second;
        };
    };
};

template<int N>
struct alignas(N) DepAlignR6 {
    char c;
};

// R7: Secondary polymorphic base with user copy ctor (vptr replaced before later throwing base!),
//     overload rank hierarchy, NTTP out-of-line static matching, & nested template default-arg boundaries!
int g_sec_vptr_unw_r7 = 0;
struct PolyA1R7 {
    int a = 1;
    virtual int fa() { return a; }
    virtual ~PolyA1R7() = default;
};
struct PolySecB2R7 {
    int b;
    PolySecB2R7(int x = 13) : b(x) {}
    PolySecB2R7(const PolySecB2R7& o) : b(o.b + 1) {}
    virtual int fb() { return b; }
    virtual ~PolySecB2R7() { g_sec_vptr_unw_r7 += this->fb(); }
};
struct ThrowThirdR7 {
    static int armed;
    ThrowThirdR7() = default;
    ThrowThirdR7(const ThrowThirdR7&) { if (armed) throw 73; }
};
int ThrowThirdR7::armed = 0;
struct PolyMultiUnwR7 : PolyA1R7, PolySecB2R7, ThrowThirdR7 {
    int fb() override { return b + 100; }
};
static PolyMultiUnwR7 copy_poly_multi_r7(const PolyMultiUnwR7& s) { return s; }

struct OvBaseR7 { int v = 1; };
struct OvDerR7 : OvBaseR7 {};
static int ov_drv_r7(const OvBaseR7&) { return 1; }
static int ov_drv_r7(OvBaseR7&&) { return 2; }
static int ov_promo_r7(double) { return 10; }
static int ov_promo_r7(const int&) { return 20; }

template<int N> struct TagR7 {};
struct OolTagOvR7 {
    int bias;
    template<class T> static int g(TagR7<1>, T);
    template<class T> int g(TagR7<2>, T);
};
template<class T> int OolTagOvR7::g(TagR7<1>, T x) { return (int)x + 50; }
template<class T> int OolTagOvR7::g(TagR7<2>, T x) { return bias + (int)x; }

template<class T = char>
struct OuterDefR7 {
    template<class U = short>
    struct InnerDef {
        struct Leaf {
            T a;
            U b;
        };
    };
};

// R8: dependent call-expression NTTP out-of-line overload matching & `typename Outer<>::Inner<double>::Leaf`!
constexpr int add_r8(int a, int b) { return a + b; }
struct OolCallArgOvR8 {
    int bias;
    template<int N> static int h(TagR7<add_r8(N, 1)>);
    template<int N> int h(TagR7<add_r8(N, 2)>);
};
template<int N> int OolCallArgOvR8::h(TagR7<add_r8(N, 1)>) { return N * 10 + 1; }
template<int N> int OolCallArgOvR8::h(TagR7<add_r8(N, 2)>) { return bias + N; }

// R9: Renamed template-param scope `T::f(N)` vs `U::f(M)` AND explicit call template args `key<1>(N)` vs `key<2>(N)`!
struct ScopeBoxR9 {
    static constexpr int f(int x) { return x + 1; }
};
struct OolScopeRenameR9 {
    template<class T, int N> static int m(TagR7<(T::f(N))>);
};
template<class U, int M> int OolScopeRenameR9::m(TagR7<(U::f(M))>) { return M + 70; }

template<int K> constexpr int key_r9(int n) { return n + K; }
struct OolCallTargsR9 {
    int bias;
    template<int N> static int q(TagR7<key_r9<1>(N)>);
    template<int N> int q(TagR7<key_r9<2>(N)>);
};
template<int N> int OolCallTargsR9::q(TagR7<key_r9<1>(N)>) { return N * 10 + 1; }
template<int N> int OolCallTargsR9::q(TagR7<key_r9<2>(N)>) { return bias + N; }
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wparentheses"
#endif
static int test_r2_no_mem_tpl_leak(int mt_leak, int NestedTplR2, int c) {
    int ool_fn = mt_leak;
    int OolK = NestedTplR2;
    int ool_self = mt_leak;
    NestedTplR2++;
    OolK++;
    OuterFinalR4<int>::Inner<double> iv;
    iv.first = 7;
    iv.second = 2.5;
    WrapTypeR5<OuterFinalR4<int>::Inner<double>> wrapped;
    (void)wrapped;
    OuterDefR7<>::InnerDef<double>::Leaf def_leaf;
    def_leaf.a = 'Z';
    def_leaf.b = 3.5;
    typename OuterDefR7<>::InnerDef<double>::Leaf tn_leaf;
    tn_leaf.a = 'Y';
    tn_leaf.b = 2.25;
    int ok_inst = (iv.first == 7 && iv.second == 2.5 && sizeof(iv) == 16
        && WrapTypeR5<OuterFinalR4<int>::Inner<double>>::sz == 16
        && WrapTypeR5<Outer3R6<int>::Inner3<double>::Leaf>::sz == 16
        && sizeof(Outer3R6<int>::Inner3<double>::Leaf) == 16
        && sizeof(def_leaf.a) == 1 && sizeof(def_leaf.b) == 8 && sizeof(def_leaf) == 16
        && sizeof(tn_leaf.a) == 1 && sizeof(tn_leaf.b) == 8 && sizeof(tn_leaf) == 16
        && WrapTypeR5<OuterDefR7<>::InnerDef<double>::Leaf>::sz == 16
        && alignof(OuterAlignR5<int>::Inner<double>) == 32
        && sizeof(OuterAlignR5<int>::Inner<double>) == 32
        && alignof(DepAlignR6<64>) == 64
        && sizeof(DepAlignR6<64>) == 64) ? 1 : 0;
    int ov_x = 5;
    OolStaticOvR6 ov_obj;
    ov_obj.bias = 20;
    OolTagOvR7 tag_obj;
    tag_obj.bias = 30;
    OolCallArgOvR8 call_ov;
    call_ov.bias = 22;
    OolCallTargsR9 targ_ov;
    targ_ov.bias = 40;
    ns_r6::ShadowOwnerR6 sh_obj;
    short sv_r7 = 4;
    int ok_r6_ool = (OolStaticOvR6::f(&ov_x) == 105 && ov_obj.f(7) == 27 && sh_obj.m(1, 5, 0) == 1
        && OolTagOvR7::g(TagR7<1>{}, 7) == 57 && tag_obj.g(TagR7<2>{}, 7) == 37
        && OolCallArgOvR8::h<3>(TagR7<4>{}) == 31 && call_ov.h<3>(TagR7<5>{}) == 25
        && OolScopeRenameR9::m<ScopeBoxR9, 4>(TagR7<5>{}) == 74
        && OolCallTargsR9::q<5>(TagR7<6>{}) == 51 && targ_ov.q<5>(TagR7<7>{}) == 45
        && ov_drv_r7(OvDerR7{}) == 2 && ov_promo_r7(sv_r7) == 20) ? 1 : 0;
    int ok_ool = (OolScopeR5::ool_self<double>(3) == 11 && (ool_self < OolK > (c)) == 1 && ok_r6_ool) ? 1 : 0;
    int ok_box = (BoxValR4<HasMemTplR2::NestedTplR2<int>::value>::k == 4) ? 1 : 0;
    return (ool_fn < NestedTplR2 > (c)) * 10 + HasMemTplR2::mt_leak<int>(3) + ok_inst * 100 + ok_box * 1000
        + ok_ool * 10000;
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
        int pushed = 0;
        try {
            for (int k = 0; k < 6; ++k) {
                sd.push_front(ThrowMoveElem(90 + k));
                ++pushed;
            }
        } catch (int e) { c = e; }
        ThrowMoveElem::copies_left = -1;
        int all_intact = (c == 77 && (int)sd.size() == 8 + pushed && ThrowMoveElem::live == (int)sd.size());
        for (int k = 0; k < pushed && all_intact; ++k) {
            if (sd[pushed - 1 - k].val != 90 + k) all_intact = 0;
        }
        for (int i = 0; i < 8 && all_intact; ++i) {
            if (sd[pushed + i].val != 10 + i) all_intact = 0;
        }
        strong_deq_ok = all_intact;
    }
    int strong_clean = (ThrowMoveElem::live == 0) ? 1 : 0;

    // R4 & R5 checks: shadowed/range-for NRVO, polymorphic & secondary-base slicing, base/member copy partial unwind!
    ShadowNrvoR4::live = 0;
    int shadow_ok = 0;
    {
        ShadowNrvoR4 r1 = make_shadow_nrvo(true);
        ShadowNrvoR4 r2 = make_shadow_nrvo(false);
        ShadowNrvoR4 rf_arr[2] = { ShadowNrvoR4(33), ShadowNrvoR4(44) };
        ShadowNrvoR4 r3 = make_rf_nrvo(rf_arr);
        shadow_ok = (r1.v == 20 && r2.v == 10 && r3.v == 33) ? 1 : 0;
    }
    if (ShadowNrvoR4::live != 0) shadow_ok = 0;

    PolySliceDer pd(5);
    SecD secd(11, 77);
    SecB sliced_b = slice_sec_b(secd);
    int poly_slice_ok = (consume_poly_base(pd) == 6 && pd.value() == 105
        && sliced_b.b == 77 && sliced_b.fb() == 77 && secd.fb() == 1077) ? 1 : 0;

    g_base_unwind_r5 = 0;
    ThrowMemR5::armed = 0;
    int base_unwind_ok = 0;
    {
        DerUnwindR5 src_du;
        ThrowMemR5::armed = 1;
        int bc = 0;
        try {
            DerUnwindR5 dst_du = copy_der_unwind_r5(src_du);
            (void)dst_du;
        } catch (int e) { bc = e; }
        ThrowMemR5::armed = 0;
        base_unwind_ok = (bc == 41 && g_base_unwind_r5 == 1) ? 1 : 0;
    }
    if (g_base_unwind_r5 != 2) base_unwind_ok = 0;

    g_vptr_unwind_seen_r6 = 0;
    ThrowBaseR6::armed = 0;
    {
        FurtherDerR6 fd;
        fd.magic = 77;
        ThrowBaseR6::armed = 1;
        int vc = 0;
        try {
            DerSliceUnwR6 dst_v = copy_der_slice_unw_r6(fd);
            (void)dst_v;
        } catch (int e) { vc = e; }
        ThrowBaseR6::armed = 0;
        if (vc != 61 || g_vptr_unwind_seen_r6 != 1077) base_unwind_ok = 0;
    }
    g_sec_vptr_unw_r7 = 0;
    ThrowThirdR7::armed = 0;
    {
        PolyMultiUnwR7 pm;
        ThrowThirdR7::armed = 1;
        int pc = 0;
        try {
            PolyMultiUnwR7 dst_pm = copy_poly_multi_r7(pm);
            (void)dst_pm;
        } catch (int e) { pc = e; }
        ThrowThirdR7::armed = 0;
        if (pc != 73 || g_sec_vptr_unw_r7 <= 0) base_unwind_ok = 0;
    }

    ThrowCopyElemR4::fail_id = -1;
    ThrowCopyElemR4::dtor_log = 0;
    int copy_unwind_ok = 0;
    {
        ThrowCopyWrapR4 src = { { ThrowCopyElemR4(1), ThrowCopyElemR4(2), ThrowCopyElemR4(3) } };
        ThrowCopyElemR4::dtor_log = 0;
        ThrowCopyElemR4::fail_id = 2;
        int cc = 0;
        try {
            ThrowCopyWrapR4 dst = copy_wrap_r4(src);
            (void)dst;
        } catch (int e) { cc = e; }
        ThrowCopyElemR4::fail_id = -1;
        copy_unwind_ok = (cc == 55 && ThrowCopyElemR4::dtor_log == 1) ? 1 : 0;
    }

    MdItemR4::fail_val = -1;
    MdItemR4::dtor_log = 0;
    int md_ok = 0;
    {
        MdOwnerR4 mo;
        md_ok = (mo.a[0][0].id == 1 && mo.a[0][1].id == 2 && mo.a[1][0].id == 3 && mo.a[1][1].id == 4) ? 1 : 0;
    }
    MdItemR4::dtor_log = 0;
    MdItemR4::fail_val = 3;
    int md_caught = 0;
    try { MdOwnerR4 mo2; (void)mo2; } catch (int e) { md_caught = e; }
    MdItemR4::fail_val = -1;
    int md_unwind_ok = (md_ok && md_caught == 88 && MdItemR4::dtor_log == 21) ? 1 : 0;

    int leak_ok = (test_r2_no_mem_tpl_leak(1, 5, 0) == 11117) ? 1 : 0;
    return ctor_ok * 10000000 + slice_ok * 1000000 + (nrvo_ok && arr_copy_ok && arr_live_ok ? 100000 : 0)
        + expl_ok * 10000 + (strong_vec_ok && strong_deq_ok && strong_clean ? 1000 : 0)
        + (shadow_ok && poly_slice_ok ? 100 : 0)
        + (copy_unwind_ok && base_unwind_ok && md_unwind_ok ? 10 : 0) + leak_ok;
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
