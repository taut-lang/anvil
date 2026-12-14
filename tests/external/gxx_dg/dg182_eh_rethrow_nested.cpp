// carve-dg: exec-unix std=c++17 diff=1 expect=dg182:inner=7,outer=7
#include <stdio.h>
int main() {
    int a = 0, b = 0;
    try {
        try { throw 7; }
        catch (int e) { a = e; throw; }
    } catch (int e2) {
        b = e2;
    }
    printf("dg182:inner=%d,outer=%d\n", a, b);
    return 0;
}
