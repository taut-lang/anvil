// carve-dg: exec std=c++20 diff=1 expect=dg172:10,0,30
#include <stdio.h>
struct Opts { int a; int b; int c; };
int main() {
    Opts o{ .a = 10, .c = 30 };
    printf("dg172:%d,%d,%d\n", o.a, o.b, o.c);
    return 0;
}
