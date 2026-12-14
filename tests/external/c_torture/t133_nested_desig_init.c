#include <stdio.h>
struct Inner { int p, q; };
struct Outer { struct Inner arr[3]; int tail; };
int main(void) {
    struct Outer o = { .tail = 99, .arr = { [2] = { .q = 7, .p = 6 }, [0].p = 1 } };
    printf("t133:%d,%d,%d,%d,%d,%d,%d\n",
           o.arr[0].p, o.arr[0].q, o.arr[1].p, o.arr[1].q,
           o.arr[2].p, o.arr[2].q, o.tail);
    return 0;
}
