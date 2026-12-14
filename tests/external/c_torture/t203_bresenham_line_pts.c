#include <stdio.h>
int main(void) {
    int x0 = 1, y0 = 2, x1 = 13, y1 = 7;
    int dx = x1 - x0, dy = y1 - y0, err = dx - dy, cnt = 0, sum = 0;
    while (1) {
        cnt++; sum += x0 * 17 + y0;
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0++; }
        if (e2 < dx) { err += dx; y0++; }
    }
    printf("t203:%d,%d\n", cnt, sum);
    return 0;
}
