#include <stdio.h>
#include <string.h>
int main(void) {
    const char *s = "babadcbab";
    int n = (int)strlen(s), best = 1;
    for (int c = 0; c < n; ++c) {
        int l = c, r = c;
        while (l >= 0 && r < n && s[l] == s[r]) { if (r - l + 1 > best) best = r - l + 1; l--; r++; }
        l = c; r = c + 1;
        while (l >= 0 && r < n && s[l] == s[r]) { if (r - l + 1 > best) best = r - l + 1; l--; r++; }
    }
    printf("t255:%d\n", best);
    return 0;
}
