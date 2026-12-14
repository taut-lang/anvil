#include <stdio.h>
struct Ring { int buf[8]; int head, tail, cnt; };
static void push(struct Ring *r, int v) { r->buf[r->tail] = v; r->tail = (r->tail + 1) & 7; r->cnt++; }
static int pop(struct Ring *r) { int v = r->buf[r->head]; r->head = (r->head + 1) & 7; r->cnt--; return v; }
int main(void) {
    struct Ring r = {{0}, 0, 0, 0};
    int sum = 0;
    for (int i = 1; i <= 20; ++i) {
        push(&r, i * 3);
        if (r.cnt >= 5) sum += pop(&r);
    }
    while (r.cnt > 0) sum += pop(&r) * 2;
    printf("t187:%d\n", sum);
    return 0;
}
