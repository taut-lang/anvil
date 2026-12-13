// anvil-dg: exec std=c++17 diff=1 expect=dg15:321
#include <stdio.h>
static int g_seq = 0;
struct Guard {
    int id;
    Guard(int i) : id(i) {}
    ~Guard() { g_seq = g_seq * 10 + id; }
};
int main(void) {
    {
        Guard g1(1);
        Guard g2(2);
        Guard g3(3);
    }
    printf("dg15:%d\n", g_seq);
    return 0;
}
