// carve-dg: exec std=c++20 diff=1 expect=dg166:10,20
#include <stdio.h>
template <typename T> concept Small = sizeof(T) <= 4;
template <typename T> concept Large = sizeof(T) > 4;
template <Small T> int tag(T) { return 10; }
template <Large T> int tag(T) { return 20; }
int main() {
    printf("dg166:%d,%d\n", tag(1), tag(1.0));
    return 0;
}
