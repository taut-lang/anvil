// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
struct Inner { int a; int b; char tag[4]; };
struct Outer {
    int k;
    union { int i; double d; unsigned char bytes[8]; } u;
    struct Inner in;
};
int main(void) {
    struct Outer o = {
        .k = 7,
        .u = { .i = 0x12345678 },
        .in = { .b = 99, .tag = "abcd" }
    };
    struct Outer o2 = { .in.a = 11, .in.b = 22, .in.a = 33 };
    char exact4[4] = "WXYZ";
    int *cp = (int[3]){ 10, [2] = 30 };
    printf("init:%d|%x|%d,%d,%.4s|%d,%d,%.4s|%d,%d,%d\n",
           o.k, o.u.i, o.in.a, o.in.b, o.in.tag,
           o2.in.a, o2.in.b, exact4, cp[0], cp[1], cp[2]);
    return 0;
}
