#include <cstdio>

static int g_init_calls = 0;

struct Singleton {
    int base;
    int hits;
    Singleton(int seed) : base(seed * 3), hits(0) { g_init_calls += 1; }
    int next(int delta) {
        hits += 1;
        return base + hits * 10 + delta;
    }
};

int compute_seed(int x) {
    g_init_calls += 100;
    return x * 7 + 5;
}

Singleton& get_inst(int seed) {
    static Singleton s(seed);
    return s;
}

int get_cached(int x) {
    static int val = compute_seed(x);
    return val;
}

int main() {
    int a = get_inst(10).next(1);
    int b = get_inst(99).next(2);
    int c = get_inst(77).next(3);
    int v1 = get_cached(4);
    int v2 = get_cached(999);
    printf("sguard:%d,%d,%d,%d,%d,%d\n", a, b, c, v1, v2, g_init_calls);
    return 0;
}
