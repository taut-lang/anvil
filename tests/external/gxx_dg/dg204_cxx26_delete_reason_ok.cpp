// carve-dg: exec std=c++26 diff=0 expect=dg204:10
#include <stdio.h>
int good(int x) { return x * 2; }
int good(double) = delete("floating point overload disallowed");
int main() {
    printf("dg204:%d\n", good(5));
    return 0;
}
