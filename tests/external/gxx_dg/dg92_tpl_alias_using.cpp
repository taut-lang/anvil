// anvil-dg: exec std=c++20 diff=1 expect=dg92:35
#include <stdio.h>
template<typename A, typename B> struct Pair { A first; B second; };
template<typename T> using SamePair = Pair<T, T>;
int main() {
    SamePair<int> p{15, 20};
    printf("dg92:%d\n", p.first + p.second);
    return 0;
}
