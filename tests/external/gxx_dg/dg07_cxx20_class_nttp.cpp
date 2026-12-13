// anvil-dg: exec std=c++20 diff=1 expect=dg07:53,10
#include <stdio.h>
struct ScaleCfg { int mul; int bias; };
template<ScaleCfg C>
int apply_cfg(int x) { return x * C.mul + C.bias; }
int main(void) {
    printf("dg07:%d,%d\n", apply_cfg<ScaleCfg{5, 3}>(10), apply_cfg<ScaleCfg{2, 0}>(5));
    return 0;
}
