#include <stdio.h>
int main(void) {
    int *p = (int[]){ 10, 20, 30, 40 };
    p[2] += 5;
    struct { int x, y; } *q = &(struct { int x, y; }){ .y = 9, .x = 4 };
    q->x *= 3;
    printf("t45:%d,%d,%d\n", p[2], q->x, q->y);
    return (p[2] == 35 && q->x == 12 && q->y == 9) ? 0 : 1;
}
