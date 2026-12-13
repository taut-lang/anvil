#include <stdio.h>
struct Node { int v; struct Node* next; };
static struct Node n2 = { 20, NULL };
static struct Node n1 = { 10, &n2 };
int main(void) {
    int s = 0;
    for (struct Node* p = &n1; p != NULL; p = p->next) s += p->v;
    printf("t87:%d\n", s);
    return 0;
}
