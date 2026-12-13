// carve-dg: exec std=c++20 diff=1 expect=dg94:1,2
#include <stdio.h>
template<typename T> concept HasA = requires(T t) { t.a; };
template<typename T> concept HasAB = HasA<T> && requires(T t) { t.b; };
template<HasA T> int pick(T) { return 1; }
template<HasAB T> int pick(T) { return 2; }
struct OnlyA { int a; };
struct BothAB { int a; int b; };
int main() {
    printf("dg94:%d,%d\n", pick(OnlyA{1}), pick(BothAB{1, 2}));
    return 0;
}
