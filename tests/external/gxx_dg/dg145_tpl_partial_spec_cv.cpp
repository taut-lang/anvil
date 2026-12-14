// carve-dg: exec std=c++20 diff=1 expect=dg145:0,1,2,3
#include <stdio.h>
template <typename T> struct CvKind { static constexpr int v = 0; };
template <typename T> struct CvKind<const T> { static constexpr int v = 1; };
template <typename T> struct CvKind<volatile T> { static constexpr int v = 2; };
template <typename T> struct CvKind<const volatile T> { static constexpr int v = 3; };
int main() {
    printf("dg145:%d,%d,%d,%d\n",
           CvKind<int>::v, CvKind<const int>::v,
           CvKind<volatile int>::v, CvKind<const volatile int>::v);
    return 0;
}
