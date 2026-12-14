// carve-dg: exec std=c++17 diff=1 expect=dg159:77,100
#include <stdio.h>
inline int g_shared = 77;
struct Cfg { static inline constexpr int LIMIT = 100; };
int main() {
    printf("dg159:%d,%d\n", g_shared, Cfg::LIMIT);
    return 0;
}
