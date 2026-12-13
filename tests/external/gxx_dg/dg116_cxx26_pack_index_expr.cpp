// carve-dg: exec std=c++26 diff=0 expect=dg116:30,10
#include <stdio.h>
template<typename... Ts>
int pick2(Ts... args) { return args...[2]; }
template<typename... Ts>
int pick0(Ts... args) { return args...[0]; }
int main() {
    printf("dg116:%d,%d\n", pick2(10, 20, 30, 40), pick0(10, 20, 30));
    return 0;
}
