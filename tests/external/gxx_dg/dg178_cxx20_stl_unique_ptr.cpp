// carve-dg: exec std=c++20 diff=1 expect=dg178:99,1
#include <stdio.h>
#include <memory>
static int dtors = 0;
struct Res { int v; Res(int x) : v(x) {} ~Res() { dtors++; } };
int main() {
    int got = 0;
    {
        std::unique_ptr<Res> p(new Res(99));
        got = p->v;
    }
    printf("dg178:%d,%d\n", got, dtors);
    return 0;
}
