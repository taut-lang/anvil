// carve-dg: exec std=c++23 diff=0 expect=dg193:3,100,300
#include <stdio.h>
#include <flat_map>
int main() {
    std::flat_map<int, int> fm;
    fm.insert_or_assign(3, 300);
    fm.insert_or_assign(1, 100);
    fm.insert_or_assign(2, 200);
    printf("dg193:%zu,%d,%d\n", fm.size(), fm[1], fm[3]);
    return 0;
}
