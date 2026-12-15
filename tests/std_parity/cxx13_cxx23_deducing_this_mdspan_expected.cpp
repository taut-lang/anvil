// std-parity: lang=cxx std=c++23 diff=1
#include <cstdio>
#include <expected>
#include <mdspan>
constexpr int eval_mode(int x) {
    if consteval { return x * 10; }
    else { return x + 10; }
}
int main() {
    auto fact = [](this auto self, int n) -> int {
        return n <= 1 ? 1 : n * self(n - 1);
    };
    constexpr int ce = eval_mode(5);
    int rt = eval_mode(5);
    int buf[6] = {1, 2, 3, 4, 5, 6};
    std::mdspan<int, std::extents<size_t, 2uz, 3uz>> m(buf);
    std::expected<int, int> ok(42);
    std::expected<int, int> er(std::unexpected(-7));
    std::printf("c23:%d,%d|%d,%d|%d,%d|%d,%d\n",
                fact(5), fact(7), ce, rt,
                m[0uz, 2uz], m[1uz, 1uz],
                ok.value(), er.error());
    return 0;
}
