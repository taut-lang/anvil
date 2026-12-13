#include <stdio.h>
#define TYPE_ID(x) _Generic((x), int: 1, unsigned int: 2, double: 3, char *: 4, default: 9)
int main(void) {
    int i = 0; unsigned u = 0; double d = 0.0; char *p = 0; short s = 0;
    int code = TYPE_ID(i)*10000 + TYPE_ID(u)*1000 + TYPE_ID(d)*100 + TYPE_ID(p)*10 + TYPE_ID(s);
    printf("t63:%d\n", code);
    return (code == 12349) ? 0 : 1;
}
