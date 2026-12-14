// carve-dg: exec std=c++17 diff=1 expect=dg183:10,35
#include <stdio.h>
struct Vec {
    int x, y;
    int sum(int k) const { return x + y + k; }
};
int main() {
    int Vec::* px = &Vec::x;
    int (Vec::* fn)(int) const = &Vec::sum;
    Vec v{10, 20};
    printf("dg183:%d,%d\n", v.*px, (v.*fn)(5));
    return 0;
}
