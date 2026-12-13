#include <stdio.h>
struct Node { int v; struct Node* next; };
static struct Node* merge(struct Node* a, struct Node* b) {
    struct Node dummy = { 0, NULL };
    struct Node* t = &dummy;
    while (a && b) {
        if (a->v <= b->v) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
static struct Node* msort(struct Node* h) {
    if (!h || !h->next) return h;
    struct Node* slow = h; struct Node* fast = h->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    struct Node* mid = slow->next; slow->next = NULL;
    return merge(msort(h), msort(mid));
}
int main(void) {
    int vals[8] = { 42, 7, 19, 3, 88, 12, 5, 31 };
    struct Node nodes[8];
    for (int i = 0; i < 8; i++) { nodes[i].v = vals[i]; nodes[i].next = (i < 7) ? &nodes[i + 1] : NULL; }
    struct Node* p = msort(&nodes[0]);
    printf("t124:");
    while (p) { printf("%d%s", p->v, p->next ? "," : "\n"); p = p->next; }
    return 0;
}
