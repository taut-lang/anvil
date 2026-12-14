#include <stdio.h>
static int sols = 0, col[10], d1[20], d2[20];
static void solve(int r, int n) {
    if (r == n) { sols++; return; }
    for (int c = 0; c < n; ++c) {
        if (!col[c] && !d1[r + c] && !d2[r - c + n]) {
            col[c] = d1[r + c] = d2[r - c + n] = 1;
            solve(r + 1, n);
            col[c] = d1[r + c] = d2[r - c + n] = 0;
        }
    }
}
int main(void) {
    solve(0, 8);
    printf("t245:%d\n", sols);
    return 0;
}
