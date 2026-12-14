#include <stdio.h>
#include <string.h>
static int kmp_count(const char *txt, const char *pat) {
    int n = (int)strlen(txt), m = (int)strlen(pat), pi[32], cnt = 0;
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; ++i) {
        while (k > 0 && pat[k] != pat[i]) k = pi[k - 1];
        if (pat[k] == pat[i]) k++;
        pi[i] = k;
    }
    for (int i = 0, k = 0; i < n; ++i) {
        while (k > 0 && pat[k] != txt[i]) k = pi[k - 1];
        if (pat[k] == txt[i]) k++;
        if (k == m) { cnt++; k = pi[k - 1]; }
    }
    return cnt;
}
int main(void) {
    printf("t180:%d,%d\n", kmp_count("ababaababaaba", "aba"), kmp_count("aaaaaaa", "aaa"));
    return 0;
}
