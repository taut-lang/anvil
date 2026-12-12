// 18_flag_signed_char.c — `-fsigned-char` makes plain `char` signed
#include <stdio.h>
#include <limits.h>

#ifdef __CHAR_UNSIGNED__
#error "unexpected __CHAR_UNSIGNED__ under -fsigned-char"
#endif

int main(void) {
    char c = (char)-1;
    int v = (int)c;
    printf("schar:%d,%d,%d\n", v, CHAR_MIN, CHAR_MAX);
    return (v == -1 && CHAR_MIN == -128 && CHAR_MAX == 127) ? 0 : 1;
}
