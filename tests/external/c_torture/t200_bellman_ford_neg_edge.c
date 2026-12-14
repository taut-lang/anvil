#include <stdio.h>
struct Edge { int u, v, w; };
int main(void) {
    struct Edge e[7] = {{0,1,6},{0,2,7},{1,2,8},{1,3,5},{1,4,-4},{2,3,-3},{3,1,-2}};
    int d[5] = {0, 9999, 9999, 9999, 9999};
    for (int it = 0; it < 4; ++it)
        for (int i = 0; i < 7; ++i)
            if (d[e[i].u] < 9999 && d[e[i].u] + e[i].w < d[e[i].v])
                d[e[i].v] = d[e[i].u] + e[i].w;
    printf("t200:%d,%d,%d,%d,%d\n", d[0], d[1], d[2], d[3], d[4]);
    return 0;
}
