// carve-dg: exec std=c++20 diff=1 expect=dg36:30,1,0
#include <stdio.h>
#include <unordered_map>
int main(void) {
    std::unordered_map<int, int> m;
    m[1] = 10;
    m[2] = 20;
    printf("dg36:%d,%d,%d\n", m[1] + m[2], (int)m.contains(2), (int)m.contains(99));
    return 0;
}
