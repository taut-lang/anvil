// anvil-dg: exec std=c++20 diff=1 expect=dg95:1,0
#include <stdio.h>
template<typename T>
concept Addable = requires(T a, T b) { a + b; };
struct NoAdd { int x; };
int main() {
    printf("dg95:%d,%d\n", (int)Addable<int>, (int)Addable<NoAdd>);
    return 0;
}
