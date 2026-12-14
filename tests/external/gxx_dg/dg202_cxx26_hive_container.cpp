// carve-dg: exec std=c++26 diff=0 expect=dg202:3,60
#include <stdio.h>
#include <hive>
int main() {
    std::hive<int> h;
    h.insert(10); h.insert(20); h.insert(30);
    int s = 0;
    for (auto it = h.begin(); it != h.end(); ++it) s += *it;
    printf("dg202:%zu,%d\n", h.size(), s);
    return 0;
}
