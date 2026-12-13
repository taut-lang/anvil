#include <stdio.h>
#include <stdlib.h>
struct Packet { int len; int tag; int data[]; };
int main(void) {
    struct Packet* p = (struct Packet*)malloc(sizeof(struct Packet) + 8 * sizeof(int));
    p->len = 8; p->tag = 42;
    int s = 0;
    for (int i = 0; i < 8; i++) { p->data[i] = (i + 1) * 3; s += p->data[i]; }
    printf("t70:%d,%d,%d\n", p->tag, p->len, s);
    free(p);
    return 0;
}
