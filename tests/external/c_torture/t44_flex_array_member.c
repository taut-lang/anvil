#include <stdio.h>
#include <stdlib.h>
struct DynBuf { int len; int data[]; };
int main(void) {
    struct DynBuf *b = (struct DynBuf *)malloc(sizeof(struct DynBuf) + 8 * sizeof(int));
    b->len = 8;
    for (int i = 0; i < b->len; ++i) b->data[i] = (i + 1) * (i + 1);
    int s = 0;
    for (int i = 0; i < b->len; ++i) s += b->data[i];
    printf("t44:%zu,%d\n", sizeof(struct DynBuf), s);
    free(b);
    return (sizeof(struct DynBuf) == 4 && s == 204) ? 0 : 1;
}
