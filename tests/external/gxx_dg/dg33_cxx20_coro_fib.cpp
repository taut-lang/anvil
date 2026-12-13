// carve-dg: exec std=c++20 diff=1 expect=dg33:0,1,1,2,3,5,8
#include <stdio.h>
#include <coroutine>
struct IntGen {
    struct promise_type {
        int cur;
        IntGen get_return_object() { return IntGen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) noexcept { cur = v; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    ~IntGen() { if (h) h.destroy(); }
    bool next() { h.resume(); return !h.done(); }
    int value() const { return h.promise().cur; }
};
IntGen fib_gen(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        co_yield a;
        int t = a + b; a = b; b = t;
    }
}
int main(void) {
    IntGen g = fib_gen(7);
    printf("dg33:");
    int k = 0;
    while (g.next()) {
        if (k > 0) printf(",");
        printf("%d", g.value());
        ++k;
    }
    printf("\n");
    return 0;
}
