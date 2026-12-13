#include <stdio.h>
static int hits = 0;
static int probe(int v) { hits += 1; return v; }
int main(void) {
    int a = (0 && probe(1)) ? 1 : 0;
    int b = (1 || probe(1)) ? 1 : 0;
    int c = (1 && probe(2)) ? 1 : 0;
    int d = (0 || probe(0) || probe(3)) ? 1 : 0;
    printf("t82:%d,%d,%d,%d,%d\n", a, b, c, d, hits);
    return 0;
}
