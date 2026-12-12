#include <stdio.h>

struct Pair {
    int x;
    int y;
};

static int *g_arr = (int[]){ 10, 20, 30, 40 };
static struct Pair *g_pair = &(struct Pair){ .y = 9, .x = 7 };

static int sum_pair(struct Pair p) {
    return p.x * 10 + p.y;
}

static int sum_arr(const int *p, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s += p[i];
    return s;
}

int main(void) {
    struct Pair *lp = &(struct Pair){ .x = 3, .y = 4 };
    lp->x += 2;
    int s1 = sum_pair((struct Pair){ .y = 6, .x = 5 });
    int s2 = sum_arr((int[]){ 1, 2, 3, 4, 5 }, 5);
    int gs = g_arr[0] + g_arr[1] + g_arr[2] + g_arr[3];
    printf("clit:%d,%d,%d,%d,%d\n", gs, g_pair->x * 10 + g_pair->y, lp->x * 10 + lp->y, s1, s2);
    return 0;
}
