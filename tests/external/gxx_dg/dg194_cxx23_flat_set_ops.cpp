// carve-dg: exec std=c++23 diff=0 expect=dg194:3,1,0
#include <stdio.h>
#include <flat_set>
int main() {
    std::flat_set<int> fs;
    fs.insert(20); fs.insert(10); fs.insert(20); fs.insert(30);
    printf("dg194:%zu,%d,%d\n", fs.size(), fs.contains(10) ? 1 : 0, fs.contains(99) ? 1 : 0);
    return 0;
}
