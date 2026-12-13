// carve-dg: exec std=c++26 diff=0 expect=dg54:1,4,8,50
#include <stdio.h>
template<typename... Ts> struct Tup { using T0 = Ts...[0]; using T1 = Ts...[1]; using T2 = Ts...[2]; };
template<typename... Args> int pick(Args... a) { return (int)a...[0] + (int)a...[2]; }
int main(void) {
    printf("dg54:%d,%d,%d,%d\n",
           (int)sizeof(Tup<char, int, long long>::T0),
           (int)sizeof(Tup<char, int, long long>::T1),
           (int)sizeof(Tup<char, int, long long>::T2),
           pick(10, 20, 40));
    return 0;
}
