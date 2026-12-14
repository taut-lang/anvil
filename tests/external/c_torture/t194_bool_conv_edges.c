#include <stdio.h>
#include <stdbool.h>
int main(void) {
    bool a = 256;
    bool b = 0.0;
    bool c = -0.0;
    bool d = 0.25;
    int x = 1;
    bool e = &x;
    bool f = (void *)0;
    printf("t194:%d,%d,%d,%d,%d,%d\n", (int)a, (int)b, (int)c, (int)d, (int)e, (int)f);
    return 0;
}
