#include <stdio.h>
int main(void) {
    int p[5] = {10, 30, 5, 60, 10};
    int dp[5][5] = {{0}};
    for (int len = 2; len <= 4; ++len) {
        for (int i = 1; i <= 5 - len; ++i) {
            int j = i + len - 1;
            dp[i][j] = 1000000000;
            for (int k = i; k < j; ++k) {
                int q = dp[i][k] + dp[k+1][j] + p[i-1] * p[k] * p[j];
                if (q < dp[i][j]) dp[i][j] = q;
            }
        }
    }
    printf("t184:%d\n", dp[1][4]);
    return 0;
}
