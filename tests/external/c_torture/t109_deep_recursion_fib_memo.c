#include <stdio.h>
static long long memo[64];
static long long fib(int n) {
    if (n <= 1) return n;
    if (memo[n] != 0) return memo[n];
    memo[n] = fib(n - 1) + fib(n - 2);
    return memo[n];
}
int main(void) {
    printf("t109:%lld,%lld\n", fib(20), fib(40));
    return 0;
}
