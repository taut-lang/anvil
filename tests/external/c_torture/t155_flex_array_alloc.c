#include <stdio.h>
#include <stdlib.h>
struct Vec { int len; int data[]; };
int main(void) {
    struct Vec *v = (struct Vec *)malloc(sizeof(struct Vec) + 6 * sizeof(int));
    v->len = 6;
    for (int i = 0; i < 6; ++i) v->data[i] = (i + 1) * (i + 1);
    int s = 0;
    for (int i = 0; i < v->len; ++i) s += v->data[i];
    printf("t155:%d,%d\n", v->len, s);
    free(v);
    return 0;
}
