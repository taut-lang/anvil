#include <stdio.h>
int main(void) {
    int g[5][5] = {
        {1,1,0,0,1},
        {1,0,0,1,1},
        {0,0,1,1,0},
        {1,1,1,0,0},
        {0,0,0,1,1}
    };
    int qx[32], qy[32], qh = 0, qt = 0, area = 0;
    int dr[4] = {-1,1,0,0}, dc[4] = {0,0,-1,1};
    qx[qt] = 2; qy[qt++] = 2; g[2][2] = 2;
    while (qh < qt) {
        int r = qx[qh], c = qy[qh++]; area++;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nr < 5 && nc >= 0 && nc < 5 && g[nr][nc] == 1) {
                g[nr][nc] = 2; qx[qt] = nr; qy[qt++] = nc;
            }
        }
    }
    printf("t202:%d\n", area);
    return 0;
}
