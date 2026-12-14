// carve-dg: exec std=c++26 diff=0 expect=dg196:30,8
#include <stdio.h>
template <typename... Ts> struct Pick { using T2 = Ts...[2]; };
template <typename... Ts>
int pick_second(Ts... args) {
    return (int)args...[1];
}
int main() {
    int r = pick_second(10, 30, 1.5);
    printf("dg196:%d,%zu\n", r, sizeof(Pick<char, int, double>::T2));
    return 0;
}
