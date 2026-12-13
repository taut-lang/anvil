// carve-dg: exec std=c++20 diff=1 expect=dg68:96,3,1,0,1,3
#include <bitset>
#include <stdio.h>
int main() {
    std::bitset<96> b;
    b.set(0); b.set(31); b.set(70); b.set(95);
    b.reset(31);
    std::bitset<96> m(1ULL);
    auto c = b & m;
    printf("dg68:%d,%d,%d,%d,%d,%d\n",
           (int)b.size(), (int)b.count(), (int)b.test(70), (int)b.test(31),
           (int)c.any(), (int)(b | m).count());
    return 0;
}
