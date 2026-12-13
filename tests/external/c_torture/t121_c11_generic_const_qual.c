#include <stdio.h>
#define TYPE_TAG(x) _Generic((x), int: 1, double: 2, const char*: 3, char*: 4, default: 9)
int main(void) {
    int a = 0; double b = 1.0; const char* c = "hi"; char buf[4] = "ok";
    printf("t121:%d,%d,%d,%d\n", TYPE_TAG(a), TYPE_TAG(b), TYPE_TAG(c), TYPE_TAG(&buf[0]));
    return 0;
}
