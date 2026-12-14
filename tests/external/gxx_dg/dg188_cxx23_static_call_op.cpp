// carve-dg: exec std=c++23 diff=1 expect=dg188:36
#include <stdio.h>
struct Sq {
    static int operator()(int x) { return x * x; }
};
int main() {
    Sq sq;
    printf("dg188:%d\n", sq(6));
    return 0;
}
