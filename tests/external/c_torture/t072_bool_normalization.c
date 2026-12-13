#include <stdio.h>
#include <stdbool.h>
static bool to_b(int x) { return x; }
static bool ptr_b(const void* p) { return p; }
int main(void) {
    bool a = 256;
    bool b = -5;
    bool c = 0;
    bool d = 0.25;
    int x = 1;
    printf("t72:%d,%d,%d,%d,%d,%d,%d\n", (int)a, (int)b, (int)c, (int)d, (int)to_b(512), (int)ptr_b(&x), (int)ptr_b(NULL));
    return 0;
}
