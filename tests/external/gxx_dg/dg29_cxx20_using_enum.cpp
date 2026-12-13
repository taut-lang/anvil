// carve-dg: exec std=c++20 diff=1 expect=dg29:1,2,3
#include <stdio.h>
enum class Color : int { Red = 1, Green = 2, Blue = 3 };
int main(void) {
    using enum Color;
    printf("dg29:%d,%d,%d\n", (int)Red, (int)Green, (int)Blue);
    return 0;
}
