#include <stdio.h>
int main(void) {
    int h[7] = {2, 1, 5, 6, 2, 3, 0};
    int stk[8], sp = 0, best = 0;
    for (int i = 0; i < 7; ++i) {
        while (sp > 0 && h[stk[sp - 1]] > h[i]) {
            int ht = h[stk[--sp]];
            int w = sp == 0 ? i : i - stk[sp - 1] - 1;
            if (ht * w > best) best = ht * w;
        }
        stk[sp++] = i;
    }
    printf("t251:%d\n", best);
    return 0;
}
