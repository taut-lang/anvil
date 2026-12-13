#include <stdio.h>
#include <stddef.h>
struct Node { long long k; int v; int pad; };
int main(void) {
    struct Node arr[10];
    for (int i = 0; i < 10; ++i) { arr[i].k = i * 100LL; arr[i].v = i; }
    struct Node *p1 = &arr[2], *p2 = &arr[8];
    ptrdiff_t d = p2 - p1;
    struct Node *p3 = p2 - 3;
    printf("t41:%td,%lld,%d\n", d, p3->k, p3[-2].v);
    return (d == 6 && p3->k == 500 && p3[-2].v == 3) ? 0 : 1;
}
