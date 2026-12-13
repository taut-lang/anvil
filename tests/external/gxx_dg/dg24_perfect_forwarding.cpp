// carve-dg: exec std=c++17 diff=1 expect=dg24:1,2,20
#include <stdio.h>
#include <utility>
int which(int&) { return 1; }
int which(int&&) { return 2; }
template<typename T> int fwd(T&& x) { return which(std::forward<T>(x)); }
int main(void) {
    int v = 10;
    int a = fwd(v);
    int b = fwd(20);
    int c = std::exchange(v, 99) + 10;
    printf("dg24:%d,%d,%d\n", a, b, c);
    return 0;
}
