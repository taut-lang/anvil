// carve-dg: exec std=c++26 diff=0 expect=dg118:45
#include <execution>
#include <stdio.h>
namespace ex = std::execution;
int main() {
    auto s1 = ex::just(10) | ex::then([](int x) { return x * 2; });
    auto s2 = ex::just(25);
    auto res = std::this_thread::sync_wait(ex::when_all(s1, s2));
    auto [a, b] = *res;
    printf("dg118:%d\n", a + b);
    return 0;
}
