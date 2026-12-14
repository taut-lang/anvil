#include <stdio.h>
static int match(const char *p, const char *s) {
    if (*p == '\0') return *s == '\0';
    if (*p == '*') return match(p + 1, s) || (*s != '\0' && match(p, s + 1));
    if (*p == '?' || *p == *s) return *s != '\0' && match(p + 1, s + 1);
    return 0;
}
int main(void) {
    printf("t207:%d,%d,%d,%d\n",
           match("a*c?e", "abbbcdde"),
           match("a*c?e", "acxe"),
           match("*.taut", "carve.taut"),
           match("*.taut", "carve.cpp"));
    return 0;
}
