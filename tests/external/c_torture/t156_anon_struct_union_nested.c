#include <stdio.h>
struct Tagged {
    int tag;
    union {
        struct { int x, y; };
        long long raw;
    };
};
int main(void) {
    struct Tagged t;
    t.tag = 2; t.x = 11; t.y = 22;
    printf("t156:%d,%d,%d\n", t.tag, t.x, t.y);
    return 0;
}
