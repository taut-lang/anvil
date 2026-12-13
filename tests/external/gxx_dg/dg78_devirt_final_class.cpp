// anvil-dg: exec std=c++20 diff=1 expect=dg78:150
#include <stdio.h>
struct Base { virtual int eval(int x) const { return x; } virtual ~Base() {} };
struct Leaf final : Base { int eval(int x) const override { return x * 5; } };
static int run_leaf(const Leaf* p) {
    int acc = 0;
    for (int i = 1; i <= 5; ++i) acc += p->eval(i * 2);
    return acc;
}
int main() {
    Leaf lf;
    printf("dg78:%d\n", run_leaf(&lf));
    return 0;
}
