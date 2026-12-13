#include <stdio.h>
struct Inner { unsigned a : 6; unsigned b : 10; };
struct Outer { char tag; struct Inner in; signed short tail; };
int main(void) {
    struct Outer o = { 'K', { 45, 900 }, -1234 };
    struct Outer c = o;
    c.in.a += 5;
    printf("t07:%c,%u,%u,%d,%u\n", c.tag, c.in.a, c.in.b, (int)c.tail, o.in.a);
    return (c.in.a == 50 && o.in.a == 45 && c.in.b == 900 && c.tail == -1234) ? 0 : 1;
}
