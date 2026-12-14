// carve-dg: exec std=c++23 diff=1 expect=dg189:10,20
#include <stdio.h>
int main() {
    auto a = 10uz;
    auto b = 20zu;
    printf("dg189:%zu,%zu\n", a, b);
    return 0;
}
