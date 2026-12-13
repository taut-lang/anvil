// anvil-dg: exec std=c++26 diff=0 expect=dg58:a=3;b=4;c=5;tot=12
#include <stdio.h>
#include <meta>
struct Tri { int a; int b; int c; };
int main(void) {
    Tri t{3, 4, 5};
    int tot = 0;
    printf("dg58:");
    template for (constexpr auto m : std::meta::nonstatic_data_members_of(^^Tri)) {
        printf("%s=%d;", std::meta::identifier_of(m), t.[: m :]);
        tot += t.[: m :];
    }
    printf("tot=%d\n", tot);
    return 0;
}
