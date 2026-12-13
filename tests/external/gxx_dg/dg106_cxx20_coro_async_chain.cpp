// anvil-dg: exec std=c++20 diff=0 expect=dg106:55
#include <coroutine>
#include <stdio.h>
struct Gen {
    struct promise_type {
        int cur = 0;
        Gen get_return_object() { return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { cur = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    ~Gen() { if (h) h.destroy(); }
    bool next() { if (!h || h.done()) return false; h.resume(); return !h.done(); }
    int value() const { return h.promise().cur; }
};
static Gen iota_n(int n) {
    for (int i = 1; i <= n; ++i) co_yield i;
}
int main() {
    auto g = iota_n(10);
    int s = 0;
    while (g.next()) s += g.value();
    printf("dg106:%d\n", s);
    return 0;
}
