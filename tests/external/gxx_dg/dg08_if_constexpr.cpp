// carve-dg: exec std=c++17 diff=1 expect=dg08:100,200
#include <stdio.h>
template<typename T>
int dispatch_size(T x) {
    if constexpr (sizeof(T) == 4) return (int)x * 10;
    else return (int)x * 20;
}
int main(void) {
    printf("dg08:%d,%d\n", dispatch_size(10), dispatch_size((long long)10));
    return 0;
}
