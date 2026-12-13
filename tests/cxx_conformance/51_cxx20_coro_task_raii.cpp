#include <cstdio>
#include <coroutine>

static int g_dtor_log = 0;

struct Guard {
    int id;
    Guard(int i) : id(i) {}
    ~Guard() { g_dtor_log = g_dtor_log * 10 + id; }
};

struct LazyTask {
    struct promise_type {
        int result = 0;
        LazyTask get_return_object() {
            return LazyTask{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_value(int v) noexcept { result = v; }
        void unhandled_exception() {}
    };

    std::coroutine_handle<promise_type> h;
    explicit LazyTask(std::coroutine_handle<promise_type> handle) : h(handle) {}
    ~LazyTask() { if (h) h.destroy(); }

    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> caller) noexcept {
        h.resume();
        caller.resume();
    }
    int await_resume() const noexcept { return h.promise().result; }

    int run() {
        while (!h.done()) h.resume();
        return h.promise().result;
    }
};

LazyTask leaf_work(int x) {
    Guard g1(1);
    Guard g2(2);
    co_return x * 3 + 4;
}

LazyTask parent_work(int base) {
    Guard gp(3);
    int a = co_await leaf_work(base);
    int b = co_await leaf_work(a);
    co_return a + b;
}

struct PauseGen {
    struct promise_type {
        int val = 0;
        PauseGen get_return_object() {
            return PauseGen{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) noexcept { val = v; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    explicit PauseGen(std::coroutine_handle<promise_type> handle) : h(handle) {}
    ~PauseGen() { if (h) h.destroy(); }
};

PauseGen early_destroy_coro() {
    Guard g4(4);
    Guard g5(5);
    co_yield 100;
    Guard g6(6);
    co_yield 200;
}

int main() {
    int ans = 0;
    {
        auto t = parent_work(5);
        ans = t.run();
    }
    int log1 = g_dtor_log;
    g_dtor_log = 0;
    {
        auto p = early_destroy_coro();
        p.h.resume(); /* runs up to first co_yield; g4 & g5 constructed, g6 NOT constructed! */
        /* ~PauseGen destroys suspended frame -> must destroy g5 then g4 (log == 54), NOT g6! */
    }
    int log2 = g_dtor_log;
    std::printf("coro_task:%d,%d,%d\n", ans, log1, log2);
    return (ans == 80 && log1 == 21213 && log2 == 54) ? 0 : 1;
}
