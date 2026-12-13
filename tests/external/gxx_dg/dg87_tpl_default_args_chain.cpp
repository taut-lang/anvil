// carve-dg: exec std=c++20 diff=1 expect=dg87:14,26
#include <stdio.h>
template<typename T, int N = 4>
struct Buf {
    T data[N];
    int sum() const { int s = 0; for (int i = 0; i < N; ++i) s += (int)data[i]; return s; }
};
int main() {
    Buf<int> a = {{ 2, 3, 4, 5 }};
    Buf<int, 3> b = {{ 8, 9, 9 }};
    printf("dg87:%d,%d\n", a.sum(), b.sum());
    return 0;
}
