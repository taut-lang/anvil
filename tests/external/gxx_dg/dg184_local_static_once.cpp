// carve-dg: exec std=c++17 diff=1 expect=dg184:1,50,50
#include <stdio.h>
static int init_cnt = 0;
static int make_val() { init_cnt++; return 50; }
static int get_singleton() {
    static int val = make_val();
    return val;
}
int main() {
    int a = get_singleton();
    int b = get_singleton();
    printf("dg184:%d,%d,%d\n", init_cnt, a, b);
    return 0;
}
