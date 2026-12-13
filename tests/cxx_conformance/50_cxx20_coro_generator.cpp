#include <cstdio>
#include <coroutine>

struct IntGen {
    struct promise_type {
        int current = 0;
        IntGen get_return_object() {
            return IntGen{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) noexcept {
            current = v;
            return {};
        }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };

    std::coroutine_handle<promise_type> h;
    explicit IntGen(std::coroutine_handle<promise_type> handle) : h(handle) {}
    ~IntGen() { if (h) h.destroy(); }

    bool next() {
        if (!h || h.done()) return false;
        h.resume();
        return !h.done();
    }
    int value() const { return h.promise().current; }
};

IntGen fib_gen(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        co_yield a;
        int t = a + b;
        a = b;
        b = t;
    }
}

int main() {
    auto g = fib_gen(8);
    int sum = 0, last = 0, count = 0;
    while (g.next()) {
        last = g.value();
        sum += last;
        count += 1;
    }
    std::printf("coro_gen:%d,%d,%d\n", count, last, sum);
    return (count == 8 && last == 13 && sum == 33) ? 0 : 1;
}
