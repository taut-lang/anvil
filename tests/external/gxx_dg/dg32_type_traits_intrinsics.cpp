// carve-dg: exec std=c++20 diff=1 expect=dg32:1,0,1,1
#include <stdio.h>
#include <type_traits>
struct Base { int x; };
struct Der : Base {};
int main(void) {
    printf("dg32:%d,%d,%d,%d\n",
           (int)std::is_same<int, int>::value,
           (int)std::is_same<int, long>::value,
           (int)std::is_base_of<Base, Der>::value,
           (int)std::is_trivially_copyable<Der>::value);
    return 0;
}
