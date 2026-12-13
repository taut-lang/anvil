// `constexpr` Recursive Functions, `static_assert`, C++17 `if constexpr`, `decltype`, `noexcept(expr)`
extern "C" int printf(const char *fmt, ...);

constexpr int fact(int n) {
    return n <= 1 ? 1 : n * fact(n - 1);
}

constexpr int sum_loop(int n) {
    int acc = 0;
    for (int i = 1; i <= n; i++) {
        acc += i;
    }
    return acc;
}

static_assert(fact(6) == 720);
static_assert(sum_loop(10) == 55, "sum_loop(10) must be 55");

void safe_fn() noexcept {}
void risky_fn() {}

template<typename T>
int size_tag(T x) {
    if constexpr (sizeof(T) == 8) {
        return (int)(x + 800);
    } else if constexpr (sizeof(T) == 4) {
        return (int)(x + 400);
    } else {
        return (int)(x + 100);
    }
}

int main() {
    int a = 12;
    decltype(a + 1LL) big = 3000000000LL;
    int t1 = size_tag((char)5);
    int t2 = size_tag(5);
    int t3 = size_tag(5LL);
    int ne1 = noexcept(safe_fn()) ? 1 : 0;
    int ne2 = noexcept(risky_fn()) ? 1 : 0;
    printf("ce:%d,%d,%d,%d,%d,%d,%d,%d\n",
           fact(5), sum_loop(10), (int)sizeof(big), t1, t2, t3, ne1, ne2);
    return 0;
}
