#include <stdio.h>
struct P { int x, y; };
static int dot(struct P a, struct P b) { return a.x * b.x + a.y * b.y; }
int main(void) {
    int acc = 0;
    for (int i = 1; i <= 5; ++i) {
        acc += dot((struct P){ i, i + 1 }, (struct P){ 2, 3 });
    }
    printf("t135:%d\n", acc);
    return 0;
}
