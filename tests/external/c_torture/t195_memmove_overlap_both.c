#include <stdio.h>
#include <string.h>
int main(void) {
    char a[16] = "ABCDEFGHIJ";
    char b[16] = "ABCDEFGHIJ";
    memmove(a + 2, a, 6);
    memmove(b, b + 3, 6);
    printf("t195:%s|%s\n", a, b);
    return 0;
}
