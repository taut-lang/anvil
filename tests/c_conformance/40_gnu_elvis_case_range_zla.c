#include <stdio.h>
#include <stdlib.h>

static int g_calls = 0;

static int side_effect(int v) {
    g_calls += 1;
    return v;
}

static int classify(int c) {
    switch (c) {
        case 'a' ... 'z': return 1;
        case 'A' ... 'Z': return 2;
        case '0' ... '9': return 3;
        default: return 0;
    }
}

struct ZlaHdr {
    int count;
    int elems[0];
};

int main(void) {
    int a = side_effect(42) ?: 99;
    int b = side_effect(0) ?: 77;
    struct ZlaHdr *h = (struct ZlaHdr *)malloc(sizeof(struct ZlaHdr) + 3 * sizeof(int));
    h->count = 3;
    h->elems[0] = 10;
    h->elems[1] = 20;
    h->elems[2] = 30;
    int zsum = h->elems[0] + h->elems[1] + h->elems[2];
    free(h);
    printf("elvis:%d,%d,%d;%d,%d,%d,%d;%d,%d\n",
           a, b, g_calls,
           classify('m'), classify('Q'), classify('7'), classify('!'),
           (int)sizeof(struct ZlaHdr), zsum);
    return 0;
}
