#include <stdio.h>
#include <execution>

int main(void) {
    namespace ex = std::execution;
    auto s1 = ex::just(10)
        | ex::then([](int x) { return x * 3; })
        | ex::then([](int x) { return x + 7; });
    auto r1 = std::this_thread::sync_wait(s1);

    auto s2 = ex::when_all(
        ex::then(ex::just(6), [](int x) { return x * x; }),
        ex::then(ex::just(5), [](int x) { return x + 15; })
    );
    auto r2 = std::this_thread::sync_wait(s2);
    auto p = r2.value();
    printf("exec:%d,%d,%d\n", r1.value(), p.first, p.second);
    return 0;
}
