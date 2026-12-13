#include <stdio.h>
struct Item { unsigned k : 5; signed v : 11; };
int main(void) {
    struct Item a[4] = { {1, -10}, {2, 20}, {3, -30}, {4, 40} };
    struct Item b[4];
    int sum = 0;
    for (int i = 0; i < 4; ++i) { b[i] = a[3 - i]; sum += (int)b[i].k * b[i].v; }
    printf("t08:%d,%u,%d\n", sum, b[0].k, b[0].v);
    return (sum == 100 && b[0].k == 4 && b[0].v == 40) ? 0 : 1;
}
