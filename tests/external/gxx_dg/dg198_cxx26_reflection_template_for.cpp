// carve-dg: exec std=c++26 diff=0 expect=dg198:3,60
#include <stdio.h>
#include <meta>
struct Triple { int a; int b; int c; };
int main() {
    Triple t{10, 20, 30};
    int sum = 0;
    int cnt = 0;
    template for (constexpr auto m : std::meta::nonstatic_data_members_of(^^Triple)) {
        sum += t.[:m:];
        cnt++;
    }
    printf("dg198:%d,%d\n", cnt, sum);
    return 0;
}
