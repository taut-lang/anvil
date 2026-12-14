// carve-dg: exec std=c++20 diff=0 expect=dg174:10,20,30|sum=60
#include <stdio.h>
#include <coroutine>
struct Gen {
    struct promise_type {
        int val = 0;
        Gen get_return_object() { return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { val = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    ~Gen() { if (h) h.destroy(); }
    bool next() { if (!h || h.done()) return false; h.resume(); return !h.done(); }
    int value() const { return h.promise().val; }
};
Gen seq3() {
    co_yield 10;
    co_yield 20;
    co_yield 30;
}
int main() {
    Gen g = seq3();
    int a[3], n = 0, s = 0;
    while (g.next()) { a[n++] = g.value(); s += g.value(); }
    printf("dg174:%d,%d,%d|sum=%d\n", a[0], a[1], a[2], s);
    return 0;
}
