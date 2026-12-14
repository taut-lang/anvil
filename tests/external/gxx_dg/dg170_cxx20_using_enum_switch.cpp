// carve-dg: exec std=c++20 diff=1 expect=dg170:10,20,30
#include <stdio.h>
enum class Color { Red, Green, Blue };
static int code(Color c) {
    using enum Color;
    switch (c) {
        case Red: return 10;
        case Green: return 20;
        case Blue: return 30;
    }
    return 0;
}
int main() {
    printf("dg170:%d,%d,%d\n", code(Color::Red), code(Color::Green), code(Color::Blue));
    return 0;
}
