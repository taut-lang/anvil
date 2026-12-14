#include <stdio.h>
struct Node { int k, l, r; };
static struct Node pool[16];
static int pcnt = 0;
static int ins(int root, int k) {
    if (root < 0) { int id = pcnt++; pool[id].k = k; pool[id].l = -1; pool[id].r = -1; return id; }
    if (k < pool[root].k) pool[root].l = ins(pool[root].l, k);
    else if (k > pool[root].k) pool[root].r = ins(pool[root].r, k);
    return root;
}
static int acc = 0, idx = 1;
static void inord(int u) {
    if (u < 0) return;
    inord(pool[u].l);
    acc += pool[u].k * idx++;
    inord(pool[u].r);
}
int main(void) {
    int vals[8] = {50, 30, 70, 20, 40, 60, 80, 35};
    int root = -1;
    for (int i = 0; i < 8; ++i) root = ins(root, vals[i]);
    inord(root);
    printf("t198:%d,%d\n", pcnt, acc);
    return 0;
}
