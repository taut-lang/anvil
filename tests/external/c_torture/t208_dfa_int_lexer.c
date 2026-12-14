#include <stdio.h>
static int lex_hex_dec(const char *s) {
    int st = 0, val = 0;
    for (int i = 0; s[i]; ++i) {
        char c = s[i];
        if (st == 0 && c == '0') { st = 1; }
        else if (st == 1 && (c == 'x' || c == 'X')) { st = 2; }
        else if (st == 2) {
            int d = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : c - 'A' + 10;
            val = val * 16 + d;
        } else { st = 3; val = val * 10 + (c - '0'); }
    }
    return val;
}
int main(void) {
    printf("t208:%d,%d\n", lex_hex_dec("0x1A3f"), lex_hex_dec("4209"));
    return 0;
}
