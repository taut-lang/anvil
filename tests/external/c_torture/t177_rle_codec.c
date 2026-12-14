#include <stdio.h>
int main(void) {
    const char *s = "AAAABBBCCDAA";
    char out[32]; int oi = 0;
    for (int i = 0; s[i]; ) {
        char c = s[i]; int cnt = 0;
        while (s[i] == c) { cnt++; i++; }
        out[oi++] = (char)('0' + cnt);
        out[oi++] = c;
    }
    out[oi] = '\0';
    printf("t177:%s\n", out);
    return 0;
}
