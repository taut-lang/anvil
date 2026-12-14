#include <stdio.h>
int main(void) {
    const char s[] = "\101\x42\063\t\n";
    printf("t218:%d,%d,%d,%d,%d\n",
           (unsigned char)s[0], (unsigned char)s[1], (unsigned char)s[2],
           (unsigned char)s[3], (unsigned char)s[4]);
    return 0;
}
