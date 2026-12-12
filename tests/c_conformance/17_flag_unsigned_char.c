// 17_flag_unsigned_char.c — `-funsigned-char` makes plain `char` unsigned & defines __CHAR_UNSIGNED__
#include <stdio.h>
#include <limits.h>

#ifndef __CHAR_UNSIGNED__
#error "expected __CHAR_UNSIGNED__ under -funsigned-char"
#endif

int main(void) {
    char c = (char)-1;
    int v = (int)c;
    printf("uchar:%d,%d,%d\n", v, CHAR_MIN, CHAR_MAX);
    return (v == 255 && CHAR_MIN == 0 && CHAR_MAX == 255) ? 0 : 1;
}
