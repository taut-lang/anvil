// anvil-dg: exec std=c++17 diff=1 expect=dg01:21,42,100
#include <stdio.h>
template<typename T> T pick_max(T a, T b) { return a > b ? a : b; }
template<> int pick_max<int>(int a, int b) { return (a > b ? a : b) * 2; }
int main(void) {
    printf("dg01:%d,%d,%d\n", (int)pick_max<short>(10, 21), pick_max<int>(15, 21), (int)pick_max(100LL, 50LL));
    return 0;
}
