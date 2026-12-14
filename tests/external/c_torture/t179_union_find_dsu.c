#include <stdio.h>
static int par[16];
static int find(int x) { return par[x] == x ? x : (par[x] = find(par[x])); }
static void unite(int a, int b) { a = find(a); b = find(b); if (a != b) par[a] = b; }
int main(void) {
    for (int i = 0; i < 10; ++i) par[i] = i;
    unite(0, 1); unite(1, 2); unite(3, 4); unite(5, 6); unite(2, 6);
    int comps = 0;
    for (int i = 0; i < 10; ++i) if (find(i) == i) comps++;
    printf("t179:%d,%d,%d\n", comps, find(0) == find(5), find(0) == find(3));
    return 0;
}
