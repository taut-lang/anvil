#include <cstdio>

struct ScaleCfg {
    int mul;
    int add;
};

template<ScaleCfg Cfg>
struct Transformer {
    int apply(int x) const { return x * Cfg.mul + Cfg.add; }
};

template<ScaleCfg Cfg>
constexpr int apply_cfg(int x) {
    return x * Cfg.mul + Cfg.add;
}

constexpr int sum_dynamic(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; ++i) arr[i] = (i + 1) * (i + 1);
    int s = 0;
    for (int i = 0; i < n; ++i) s += arr[i];
    delete[] arr;
    return s;
}

static_assert(apply_cfg<ScaleCfg{3, 7}>(10) == 37);
static_assert(apply_cfg<ScaleCfg{.mul = 4, .add = 1}>(10) == 41);
static_assert(sum_dynamic(5) == 55);

int main() {
    Transformer<ScaleCfg{3, 7}> t1;
    Transformer<ScaleCfg{.mul = 5, .add = 2}> t2;
    int r1 = t1.apply(10);
    int r2 = t2.apply(10);
    int r3 = sum_dynamic(6);
    const char8_t *u8s = u8"Carve";
    char8_t c0 = u8'C';
    int u8_ok = (sizeof(char8_t) == 1 && u8s[0] == c0 && u8s[4] == u8'e') ? 1 : 0;
    std::printf("c20m5:%d,%d,%d,%d,%d\n", r1, r2, r3, u8_ok, (int)u8s[0]);
    return (r1 == 37 && r2 == 52 && r3 == 91 && u8_ok == 1 && (int)u8s[0] == 67) ? 0 : 1;
}
