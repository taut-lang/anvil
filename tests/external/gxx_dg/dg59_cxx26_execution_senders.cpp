// anvil-dg: exec std=c++26 diff=0 expect=dg59:25,16,9
#include <stdio.h>
#include <execution>
int main(void) {
    namespace ex = std::execution;
    auto a = std::this_thread::sync_wait(ex::just(5) | ex::then([](int x) { return x * 5; }));
    auto b = std::this_thread::sync_wait(ex::when_all(
        ex::then(ex::just(4), [](int x) { return x * x; }),
        ex::then(ex::just(3), [](int x) { return x * x; })
    ));
    auto p = b.value();
    printf("dg59:%d,%d,%d\n", a.value(), p.first, p.second);
    return 0;
}
