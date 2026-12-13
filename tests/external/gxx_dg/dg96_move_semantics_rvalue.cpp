// anvil-dg: exec std=c++20 diff=1 expect=dg96:42,0,1
#include <stdio.h>
#include <utility>
struct Box {
    int val;
    int moved;
    Box(int v) : val(v), moved(0) {}
    Box(Box&& o) noexcept : val(o.val), moved(1) { o.val = 0; }
};
int main() {
    Box a(42);
    Box b(std::move(a));
    printf("dg96:%d,%d,%d\n", b.val, a.val, b.moved);
    return 0;
}
