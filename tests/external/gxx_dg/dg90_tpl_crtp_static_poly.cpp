// anvil-dg: exec std=c++20 diff=1 expect=dg90:49
#include <stdio.h>
template<typename Derived>
struct Counter {
    int doubled() const { return static_cast<const Derived*>(this)->val() * 2 + 1; }
};
struct Impl : Counter<Impl> {
    int k;
    Impl(int v) : k(v) {}
    int val() const { return k * 3; }
};
int main() {
    Impl x(8);
    printf("dg90:%d\n", x.doubled());
    return 0;
}
