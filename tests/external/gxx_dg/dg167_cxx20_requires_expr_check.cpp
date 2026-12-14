// carve-dg: exec std=c++20 diff=1 expect=dg167:1,0
#include <stdio.h>
struct HasSz { int size() const { return 3; } };
struct NoSz { int x; };
template <typename T> concept Sized = requires(const T& t) { t.size(); };
int main() {
    printf("dg167:%d,%d\n", Sized<HasSz> ? 1 : 0, Sized<NoSz> ? 1 : 0);
    return 0;
}
