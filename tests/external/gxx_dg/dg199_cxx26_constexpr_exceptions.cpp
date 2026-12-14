// carve-dg: exec std=c++26 diff=0 expect=dg199:5,99
#include <stdio.h>
constexpr int safe_div(int a, int b) {
    try {
        if (b == 0) throw 99;
        return a / b;
    } catch (int e) {
        return e;
    }
}
int main() {
    constexpr int x = safe_div(25, 5);
    constexpr int y = safe_div(25, 0);
    printf("dg199:%d,%d\n", x, y);
    return 0;
}
