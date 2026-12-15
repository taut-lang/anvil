// std-parity: lang=cxx std=c++20 diff=1
#include <cstdio>
#include <coroutine>
struct Gen {
    struct promise_type {
        int cur = 0;
        Gen get_return_object() { return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) noexcept { cur = v; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    explicit Gen(std::coroutine_handle<promise_type> hh) : h(hh) {}
    ~Gen() { if (h) h.destroy(); }
    bool next() {
        h.resume();
        return !h.done();
    }
    int value() const { return h.promise().cur; }
};
Gen squares(int n) {
    for (int i = 1; i <= n; ++i) co_yield i * i;
}
int main() {
    auto g = squares(5);
    int sum = 0;
    while (g.next()) sum += g.value();
    std::printf("coro:%d\n", sum);
    return 0;
}
