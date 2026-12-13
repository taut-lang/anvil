#include <stdio.h>
#include <stdlib.h>
struct Item { int key; int id; };
static int cmp_item(const void* a, const void* b) {
    const struct Item* x = (const struct Item*)a;
    const struct Item* y = (const struct Item*)b;
    if (x->key != y->key) return x->key < y->key ? -1 : 1;
    return x->id - y->id;
}
int main(void) {
    struct Item arr[6] = { {30,1}, {10,2}, {20,3}, {10,1}, {30,0}, {5,9} };
    qsort(arr, 6, sizeof(struct Item), cmp_item);
    printf("t93:%d:%d,%d:%d,%d:%d,%d:%d\n",
           arr[0].key, arr[0].id, arr[1].key, arr[1].id, arr[2].key, arr[2].id, arr[5].key, arr[5].id);
    return 0;
}
