// carve-dg: exec std=c++23 diff=0 expect=dg111:3,200,1
#include <flat_map>
#include <stdio.h>
int main() {
    std::flat_map<int, int> fm;
    fm[30] = 300; fm[10] = 100; fm[20] = 200;
    printf("dg111:%d,%d,%d\n", (int)fm.size(), fm[20], (int)fm.contains(10));
    return 0;
}
