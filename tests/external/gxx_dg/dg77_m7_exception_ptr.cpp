// carve-dg: exec-unix std=c++20 diff=0 expect=dg77:1,42,0
#include <exception>
#include <stdio.h>
int main() {
    auto ep = std::make_exception_ptr(42);
    int caught = 0;
    try {
        std::rethrow_exception(ep);
    } catch (int v) {
        caught = v;
    }
    printf("dg77:%d,%d,%d\n", (int)(bool)ep, caught, std::uncaught_exceptions());
    return 0;
}
