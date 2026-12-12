/* 01_c89_core.c — Strict ISO C89/C90 conformance (-std=c89 -pedantic-errors) */
??=include <stdio.h>
??=define SCALE(x) ((x) * 3)

static int fact(int n) {
    int acc;
    acc = 1;
    while (n > 1) {
        acc = acc * n;
        n = n - 1;
    }
    return acc;
}

int main(void) {
    int a;
    int b;
    int div_c89;
    a = SCALE(4);
    b = fact(5);
    /* Classic C89 test: //* is `/` followed by block comment! */
    div_c89 = 20 //*c89_comment*/ 4;
    printf("c89:%d,%d,%d\n", a, b, div_c89);
    if (a != 12) return 1;
    if (b != 120) return 2;
    if (div_c89 != 5) return 3;
    return 0;
}
