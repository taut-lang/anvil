// anvil-dg: exec std=c++23 diff=1 expect=dg49:10,20,30,1
#include <stdio.h>
#include <stddef.h>
int main(void) {
    auto a = 10uz;
    auto b = 20zu;
    auto c = 30z;
    printf("dg49:%lld,%lld,%lld,%d\n", (long long)a, (long long)b, (long long)c, (int)(sizeof(a) == sizeof(size_t)));
    return 0;
}
