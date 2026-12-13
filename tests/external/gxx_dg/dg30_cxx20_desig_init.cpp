// carve-dg: exec std=c++20 diff=1 expect=dg30:10,20,30
#include <stdio.h>
struct Config { int a; int b; int c; };
int main(void) {
    Config cfg{.a = 10, .b = 20, .c = 30};
    printf("dg30:%d,%d,%d\n", cfg.a, cfg.b, cfg.c);
    return 0;
}
