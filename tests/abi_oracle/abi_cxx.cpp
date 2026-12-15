#include <stdio.h>
#include <stdint.h>

struct S3  { uint8_t a, b, c; };
struct S12 { uint32_t a, b, c; };
struct S16 { uint64_t a, b; };
struct S24 { uint64_t a, b, c; };
struct HfaF4Arr { float v[4]; };

struct NonTrivial {
    int x;
    int y;
    static int ctor_cnt;
    static int dtor_cnt;
    NonTrivial(int a, int b) : x(a), y(b) { ctor_cnt++; }
    NonTrivial(const NonTrivial &o) : x(o.x + 1), y(o.y + 1) { ctor_cnt++; }
    ~NonTrivial() { dtor_cnt++; }
};
int NonTrivial::ctor_cnt = 0;
int NonTrivial::dtor_cnt = 0;

struct Base {
    virtual ~Base() {}
    virtual struct S3 get_s3(int k) { struct S3 r = { (uint8_t)k, (uint8_t)(k+1), (uint8_t)(k+2) }; return r; }
    virtual struct S12 get_s12(uint32_t k) { struct S12 r = { k, k+10, k+20 }; return r; }
    virtual struct S16 get_s16(uint64_t k) { struct S16 r = { k, k+100 }; return r; }
    virtual struct HfaF4Arr get_hfa(float base) {
        struct HfaF4Arr r;
        r.v[0] = base; r.v[1] = base + 1.0f; r.v[2] = base + 2.0f; r.v[3] = base + 3.0f;
        return r;
    }
    virtual struct S24 get_s24(uint64_t k) { struct S24 r = { k, k*2, k*3 }; return r; }
    virtual NonTrivial make_nt(int a) { return NonTrivial(a, a + 5); }
};

struct Derived : Base {
    struct S3 get_s3(int k) override { struct S3 r = { (uint8_t)(k+10), (uint8_t)(k+20), (uint8_t)(k+30) }; return r; }
    struct S12 get_s12(uint32_t k) override { struct S12 r = { k+1, k+2, k+3 }; return r; }
    struct S16 get_s16(uint64_t k) override { struct S16 r = { k*10, k*20 }; return r; }
    struct HfaF4Arr get_hfa(float base) override {
        struct HfaF4Arr r;
        r.v[0] = base + 10.0f; r.v[1] = base + 20.0f; r.v[2] = base + 30.0f; r.v[3] = base + 40.0f;
        return r;
    }
    struct S24 get_s24(uint64_t k) override { struct S24 r = { k+100, k+200, k+300 }; return r; }
    NonTrivial make_nt(int a) override { return NonTrivial(a * 2, a * 3); }
};

int main() {
    Derived d;
    Base *b = &d;
    struct S3 r3 = b->get_s3(1);
    struct S12 r12 = b->get_s12(5);
    struct S16 r16 = b->get_s16(7);
    struct HfaF4Arr rh = b->get_hfa(1.0f);
    struct S24 r24 = b->get_s24(9);
    int nt_sum = 0;
    {
        NonTrivial nt = b->make_nt(10);
        nt_sum = nt.x * 100 + nt.y;
    }
    printf("V3=%u,%u,%u V12=%u,%u,%u V16=%llu,%llu VH=%.1f,%.1f,%.1f,%.1f V24=%llu,%llu,%llu NT=%d BAL=%d\n",
           r3.a, r3.b, r3.c, r12.a, r12.b, r12.c,
           (unsigned long long)r16.a, (unsigned long long)r16.b,
           rh.v[0], rh.v[1], rh.v[2], rh.v[3],
           (unsigned long long)r24.a, (unsigned long long)r24.b, (unsigned long long)r24.c,
           nt_sum, NonTrivial::ctor_cnt - NonTrivial::dtor_cnt);
    if (r3.a != 11 || r3.c != 31) return 1;
    if (r12.a != 6 || r12.c != 8) return 2;
    if (r16.a != 70 || r16.b != 140) return 3;
    if (rh.v[0] != 11.0f || rh.v[3] != 41.0f) return 4;
    if (r24.a != 109 || r24.c != 309) return 5;
    if (nt_sum != 2030) return 6;
    if (NonTrivial::ctor_cnt != NonTrivial::dtor_cnt || NonTrivial::ctor_cnt < 1) return 7;
    return 0;
}
