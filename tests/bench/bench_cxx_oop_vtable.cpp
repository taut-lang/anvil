// tests/bench/bench_cxx_oop_vtable.cpp — Compute-Heavy C++17 OOP Virtual Dispatch + Template Kernel
//
// Benchmarks:
//   1. Polymorphic virtual dispatch over an array of heterogeneous Expr/Op objects (200k rounds)
//   2. Template generic functor transform/reduce pipeline + std::vector<int64_t> + std::sort
// 100% portable ISO C++17, zero undefined behavior.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>

struct Op {
    virtual ~Op() {}
    virtual int64_t apply(int64_t x, int64_t y) const = 0;
    virtual int tag() const = 0;
};

struct AddScaleOp final : Op {
    int64_t scale;
    explicit AddScaleOp(int64_t s) : scale(s) {}
    int64_t apply(int64_t x, int64_t y) const override {
        uint64_t ux = (uint64_t)x, uy = (uint64_t)y, us = (uint64_t)scale;
        return (int64_t)(((ux + uy) * us) ^ (uy >> 3));
    }
    int tag() const override { return 1; }
};

struct MixXorOp final : Op {
    int64_t mask;
    explicit MixXorOp(int64_t m) : mask(m) {}
    int64_t apply(int64_t x, int64_t y) const override {
        uint64_t u = (uint64_t)(x ^ mask);
        uint64_t v = (uint64_t)y;
        return (int64_t)((u * 11400714819323198485ULL) ^ (v + (u >> 17)));
    }
    int tag() const override { return 2; }
};

struct ClampLinearOp final : Op {
    int64_t bias;
    explicit ClampLinearOp(int64_t b) : bias(b) {}
    int64_t apply(int64_t x, int64_t y) const override {
        int64_t r = (x & 0xFFFFF) * 3 - (y & 0x7FFFF) + bias;
        return r < -1000000 ? -1000000 : (r > 1000000 ? 1000000 : r);
    }
    int tag() const override { return 3; }
};

template <typename T, typename Fn>
static T template_reduce(const std::vector<T>& xs, T init, Fn fn) {
    T acc = init;
    for (size_t i = 0; i < xs.size(); ++i) {
        acc = fn(acc, xs[i]);
    }
    return acc;
}

int main() {
    AddScaleOp op0(7);
    MixXorOp op1(0x5A5A5A5ALL);
    ClampLinearOp op2(1337);
    AddScaleOp op3(13);
    Op* ops[4] = { &op0, &op1, &op2, &op3 };

    int64_t vacc = 0x123456789ABCDEFLL;
    int tag_sum = 0;
    for (int round = 0; round < 450000; ++round) {
        Op* o0 = ops[round & 3];
        Op* o1 = ops[(round + 1) & 3];
        int64_t a = o0->apply(vacc, (int64_t)round * 17 + 3);
        int64_t b = o1->apply(a, (int64_t)round * 31 + 7);
        vacc = (int64_t)(((uint64_t)b ^ ((uint64_t)vacc >> 5)) + (uint64_t)o0->tag());
        tag_sum += o1->tag();
    }

    const size_t N = 65536;
    std::vector<int64_t> data;
    data.reserve(N);
    uint64_t st = 0xCAFEBABE12345678ULL;
    for (size_t i = 0; i < N; ++i) {
        st ^= st << 13;
        st ^= st >> 7;
        st ^= st << 17;
        data.push_back((int64_t)(st & 0x7FFFFFFFULL));
    }
    std::sort(data.begin(), data.end());

    int64_t red = template_reduce(data, (int64_t)0, [](int64_t acc, int64_t v) {
        return (int64_t)((((uint64_t)acc * 33ULL) ^ (uint64_t)v) & 0x7FFFFFFFFFFFFFFFULL);
    });
    int sorted_ok = 1;
    for (size_t i = 1; i < N; ++i) {
        if (data[i - 1] > data[i]) { sorted_ok = 0; break; }
    }

    std::printf("cxx_oop:v=%016llx,t=%d,red=%016llx,ok=%d\n",
                (unsigned long long)vacc, tag_sum, (unsigned long long)red, sorted_ok);
    return 0;
}
