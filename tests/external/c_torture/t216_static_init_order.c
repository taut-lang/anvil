#include <stdio.h>
static int next_id(void) {
    static int cur = 100;
    return cur++;
}
int main(void) {
    int a = next_id(), b = next_id(), c = next_id();
    printf("t216:%d,%d,%d\n", a, b, c);
    return 0;
}
