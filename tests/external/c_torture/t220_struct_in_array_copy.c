#include <stdio.h>
struct Item { short id; int val; char tag; };
int main(void) {
    struct Item a[4] = {{1, 10, 'a'}, {2, 20, 'b'}, {3, 30, 'c'}, {4, 40, 'd'}};
    struct Item tmp = a[0]; a[0] = a[3]; a[3] = tmp;
    printf("t220:%d,%d,%c|%d,%d,%c\n", a[0].id, a[0].val, a[0].tag, a[3].id, a[3].val, a[3].tag);
    return 0;
}
