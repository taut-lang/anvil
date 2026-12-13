// anvil-dg: exec std=c++17 diff=1 expect=dg12:15,45
#include <stdio.h>
struct Calc {
    int x;
    int add(int y) const { return x + y; }
    int mul(int y) const { return x * y; }
};
int main(void) {
    Calc c{15};
    int Calc::*dp = &Calc::x;
    int (Calc::*mp)(int) const = &Calc::mul;
    printf("dg12:%d,%d\n", c.*dp, (c.*mp)(3));
    return 0;
}
