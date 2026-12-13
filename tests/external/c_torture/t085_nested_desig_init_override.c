#include <stdio.h>
struct Inner { int x; int y; };
struct Outer { struct Inner in[3]; int tag; };
int main(void) {
    struct Outer o = {
        .tag = 99,
        .in = { [2] = { .y = 30, .x = 20 }, [0] = { .x = 1, .y = 2 } }
    };
    printf("t85:%d,%d,%d,%d,%d\n", o.in[0].x, o.in[0].y, o.in[1].x, o.in[2].x, o.in[2].y + o.tag);
    return 0;
}
