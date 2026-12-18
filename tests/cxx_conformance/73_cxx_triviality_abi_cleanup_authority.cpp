// Single-authority C++ triviality, Itanium §3.1.1 / Win64 ABI & destructor cleanup E2E regression:
//   1. `= default` special members: `__is_trivially_copyable`, `__is_trivial`, `__is_trivially_destructible`,
//      direct register pass/return ABI parity, and cookie-free `new[]` / `delete[]`.
//   2. User-defined `operator=` breaks `__is_trivially_copyable` & `__is_trivially_assignable`
//      while staying ABI-trivial per Itanium §3.1.1.
//   3. Non-trivial base + `~Derived() = default` stays non-trivially destructible and destroys bases on `delete[]`.
//   4. Inherited `virtual ~Base() = default` synthesizes virtual `~Derived()` override BEFORE vtable build,
//      satisfying `__has_virtual_destructor(Derived)` and destroying `Derived`'s member subobjects via `delete base_ptr`.
//   5. Virtual base classes forbid `__is_trivially_copyable` and trigger virtual-base destructor unwind on throw.
//   6. Multidimensional object arrays `Track[2][3]` preserve exact LIFO destruction order for:
//      (a) automatic local `Track a[2][3]`,
//      (b) class member `MatrixHolder { Track m[2][3]; }`,
//      (c) partial-construction exception unwind (throwing at element 3 destroys only 2,1,0),
//      (d) structured-binding array copy (`auto [r0, r1] = ...`) via unified `register_local_raii`.

#include <cstdio>

static int g_log[64];
static int g_log_len = 0;
static int g_throw_at = -1;
static int g_next_id = 0;

static void reset_log(int throw_at = -1) {
    g_log_len = 0;
    g_throw_at = throw_at;
    g_next_id = 0;
}

static int encode_log() {
    int h = 0;
    for (int i = 0; i < g_log_len; ++i) {
        h = h * 10 + g_log[i];
    }
    return h;
}

// 1. Explicitly `= default` copy/move/dtor -> trivially copyable, trivial, trivially destructible, ABI-trivial
struct DefTriv {
    int a;
    int b;
    DefTriv() = default;
    DefTriv(const DefTriv&) = default;
    DefTriv(DefTriv&&) = default;
    ~DefTriv() = default;
};
static_assert(__is_trivially_copyable(DefTriv));
static_assert(__is_trivial(DefTriv));
static_assert(__is_trivially_destructible(DefTriv));
static_assert(__is_trivially_destructible(DefTriv[2][3]));
static_assert(__is_trivially_copyable(DefTriv[2][3]));

static DefTriv add_def_triv(DefTriv x, DefTriv y) {
    DefTriv r;
    r.a = x.a + y.a;
    r.b = x.b + y.b;
    return r;
}

// 2. User-defined copy assignment -> NOT trivially copyable, NOT trivially assignable, still ABI-trivial
struct UserAssign {
    int x;
    UserAssign() = default;
    UserAssign(int v) : x(v) {}
    UserAssign& operator=(const UserAssign& o) {
        x = o.x + 1;
        return *this;
    }
};
static_assert(!__is_trivially_copyable(UserAssign));
static_assert(__is_trivially_destructible(UserAssign));
static_assert(__is_assignable(UserAssign&, const UserAssign&));
static_assert(!__is_trivially_assignable(UserAssign&, const UserAssign&));

static UserAssign bump_ua(UserAssign u) {
    u.x += 5;
    return u;
}

// 3. Non-trivial base with `~DerDefDtor() = default` -> STILL non-trivially destructible!
struct NonTrivBase {
    int tag;
    NonTrivBase() : tag(++g_next_id) {}
    ~NonTrivBase() {
        if (g_log_len < 64) g_log[g_log_len++] = tag;
    }
};
struct DerDefDtor : NonTrivBase {
    ~DerDefDtor() = default;
};
static_assert(!__is_trivially_destructible(DerDefDtor));
static_assert(!__is_trivially_copyable(DerDefDtor));

// 4. Inherited `virtual ~VirtBase() = default` -> `DerVirt` gets virtual synthesized `~DerVirt()`!
struct Track {
    int id;
    Track() : id(++g_next_id) {
        if (g_throw_at == id) throw 55;
    }
    Track(int explicit_id) : id(explicit_id) {}
    Track(const Track& o) : id(o.id) {}
    ~Track() {
        if (g_log_len < 64) g_log[g_log_len++] = id;
    }
};
static_assert(!__is_trivially_destructible(Track));
static_assert(!__is_trivially_destructible(Track[2][3]));

struct VirtBase {
    int k = 10;
    virtual ~VirtBase() = default;
};
struct DerVirt : VirtBase {
    Track member;
    DerVirt(int id) : member(id) {}
};
static_assert(__has_virtual_destructor(VirtBase));
static_assert(__has_virtual_destructor(DerVirt));
static_assert(!__is_trivially_destructible(DerVirt));

// 5. Virtual base classes -> NOT trivially copyable, vbase dtor unwinds on ctor throw
struct VBasePlain : virtual DefTriv {
    int z = 0;
};
static_assert(!__is_trivially_copyable(VBasePlain));
static_assert(__is_trivially_destructible(VBasePlain));

struct VBaseThrow : virtual Track {
    VBaseThrow() : Track(9) { throw 88; }
};
static_assert(!__is_trivially_destructible(VBaseThrow));

// 6. Member multidimensional array `Track m[2][3]` + partial-construction exception unwind
struct MatrixHolder {
    Track m[2][3];
};

// 7. Deleted dtor & reference member edge cases
struct DelDtor {
    int x;
    ~DelDtor() = delete;
};
struct RefMem {
    int& r;
};
static_assert(!__is_destructible(DelDtor));
static_assert(!__is_trivially_destructible(DelDtor));
static_assert(__is_trivially_copyable(RefMem));
static_assert(!__is_trivially_copyable(int&));
static_assert(__is_trivially_destructible(int&));

int main() {
    // Test 1: DefTriv ABI by-value + cookie-free `new[]`/`delete[]`
    DefTriv d1; d1.a = 10; d1.b = 20;
    DefTriv d2; d2.a = 3;  d2.b = 7;
    DefTriv d3 = add_def_triv(d1, d2);
    DefTriv* darr = new DefTriv[4];
    darr[0].a = 1; darr[3].b = 9;
    int r1 = d3.a + d3.b + darr[0].a + darr[3].b; // 13 + 27 + 1 + 9 = 50
    delete[] darr;

    // Test 2: UserAssign ABI pass/return + operator=
    UserAssign u1(10);
    UserAssign u2 = bump_ua(u1); // 15
    u1 = u2; // 16
    int r2 = u1.x; // 16

    // Test 3: `new DerDefDtor[3]` / `delete[]` runs base dtors in reverse order (3,2,1 -> 321)
    reset_log();
    DerDefDtor* dd = new DerDefDtor[3];
    delete[] dd;
    int r3 = encode_log(); // 321

    // Test 4: `VirtBase* p = new DerVirt(7); delete p;` invokes synthesized virtual `~DerVirt()` -> destroys `member(7)`!
    reset_log();
    VirtBase* vp = new DerVirt(7);
    delete vp;
    int r4 = encode_log(); // 7

    // Test 5: Virtual base partial-construction exception unwind destroys `Track(9)`!
    reset_log();
    int caught5 = 0;
    try {
        VBaseThrow vt;
        (void)vt;
    } catch (int e) {
        caught5 = e;
    }
    int r5 = caught5 * 10 + encode_log(); // 889

    // Test 6a: Automatic local `Track a[2][3]` LIFO destruction -> 654321
    reset_log();
    {
        Track a[2][3];
        (void)a;
    }
    int r6a = encode_log(); // 654321

    // Test 6b: Member `MatrixHolder { Track m[2][3]; }` LIFO destruction -> 654321
    reset_log();
    {
        MatrixHolder h;
        (void)h;
    }
    int r6b = encode_log(); // 654321

    // Test 6c: Partial-construction throw on element #4 of `MatrixHolder::m[2][3]` -> destroys ONLY 3,2,1 -> 321!
    reset_log(4);
    int caught6c = 0;
    try {
        MatrixHolder h;
        (void)h;
    } catch (int e) {
        caught6c = e;
    }
    int r6c = caught6c * 1000 + encode_log(); // 55321

    // Test 6d: Structured binding by-value copy of an array of objects (`auto [p0, p1] = src`)
    //          exercises `register_local_raii(slot, array_ty)` -> destroys copied elements 2,1 -> 21!
    reset_log();
    {
        Track src[2] = { Track(1), Track(2) };
        {
            auto [p0, p1] = src;
            (void)p0;
            (void)p1;
        }
        // `p0`/`p1` hidden array copy MUST already be destroyed here before `src`!
    }
    int r6d = encode_log(); // 2121

    std::printf("triv:%d,%d,%d,%d,%d,%d,%d,%d,%d\n", r1, r2, r3, r4, r5, r6a, r6b, r6c, r6d);
    return (r1 == 50 && r2 == 16 && r3 == 321 && r4 == 7 && r5 == 889
        && r6a == 654321 && r6b == 654321 && r6c == 55321 && r6d == 2121) ? 0 : 1;
}
