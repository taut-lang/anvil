#include <stdio.h>
int main(void) {
    int wt[5] = {2, 3, 4, 5, 9};
    int val[5] = {3, 4, 5, 8, 10};
    int dp[21] = {0};
    for (int i = 0; i < 5; ++i)
        for (int c = 20; c >= wt[i]; --c)
            if (dp[c - wt[i]] + val[i] > dp[c]) dp[c] = dp[c - wt[i]] + val[i];
    printf("t182:%d,%d\n", dp[10], dp[20]);
    return 0;
}
