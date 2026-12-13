#include <stdio.h>
#include <string.h>
int main(void) {
    char buf[32] = "ABCDEFGHIJKLMNOP";
    memmove(buf + 4, buf, 10);
    char b2[32] = "0123456789ABCDEF";
    memmove(b2, b2 + 5, 10);
    printf("t47:%.14s,%.10s\n", buf, b2);
    return (strncmp(buf, "ABCDABCDEFGHIJ", 14) == 0 && strncmp(b2, "56789ABCDE", 10) == 0) ? 0 : 1;
}
