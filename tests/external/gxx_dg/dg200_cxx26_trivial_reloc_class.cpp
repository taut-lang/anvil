// carve-dg: exec std=c++26 diff=0 expect=dg200:1,42
#include <stdio.h>
struct Reloc trivially_relocatable_if_eligible {
    int v;
};
int main() {
    Reloc r{42};
    printf("dg200:%d,%d\n", __is_trivially_relocatable(Reloc) ? 1 : 0, r.v);
    return 0;
}
