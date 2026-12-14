#include <stdio.h>
int main(void) {
    int adj[6][6] = {{0}};
    int indeg[6] = {0};
    int edges[6][2] = {{5,2},{5,0},{4,0},{4,1},{2,3},{3,1}};
    for (int i = 0; i < 6; ++i) { adj[edges[i][0]][edges[i][1]] = 1; indeg[edges[i][1]]++; }
    int used[6] = {0}, hash = 0;
    for (int step = 0; step < 6; ++step) {
        int u = -1;
        for (int i = 0; i < 6; ++i) if (!used[i] && indeg[i] == 0) { u = i; break; }
        used[u] = 1;
        hash = hash * 10 + u;
        for (int v = 0; v < 6; ++v) if (adj[u][v]) indeg[v]--;
    }
    printf("t201:%d\n", hash);
    return 0;
}
