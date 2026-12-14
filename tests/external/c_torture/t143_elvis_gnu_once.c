#include <stdio.h>
static int calls = 0;
static int probe(int v) { calls += 1; return v; }
int main(void) {
    int a = probe(7) ?: probe(99);
    int b = probe(0) ?: probe(42);
    printf("t143:%d,%d,%d\n", a, b, calls);
    return 0;
}
