#include <stdio.h>
int main(void) {
    int w[5][5] = {
        {0, 10, 0, 30, 100},
        {0, 0, 50, 0, 0},
        {0, 0, 0, 0, 10},
        {0, 0, 20, 0, 60},
        {0, 0, 0, 0, 0}
    };
    int dist[5] = {0, 9999, 9999, 9999, 9999}, vis[5] = {0};
    for (int it = 0; it < 5; ++it) {
        int u = -1;
        for (int i = 0; i < 5; ++i) if (!vis[i] && (u < 0 || dist[i] < dist[u])) u = i;
        vis[u] = 1;
        for (int v = 0; v < 5; ++v)
            if (w[u][v] > 0 && dist[u] + w[u][v] < dist[v]) dist[v] = dist[u] + w[u][v];
    }
    printf("t181:%d,%d,%d,%d,%d\n", dist[0], dist[1], dist[2], dist[3], dist[4]);
    return 0;
}
