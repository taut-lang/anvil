// carve-dg: exec-unix std=c++17 diff=1 expect=dg181:d1,c42,ok
#include <stdio.h>
static int log_d = 0;
struct Guard { ~Guard() { log_d += 1; } };
static void inner(int k) {
    Guard g;
    if (k == 1) throw 42;
}
int main() {
    int caught = 0;
    try { inner(1); }
    catch (double) { caught = -1; }
    catch (int e) { caught = e; }
    printf("dg181:d%d,c%d,ok\n", log_d, caught);
    return 0;
}
