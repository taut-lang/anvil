// carve-dg: exec std=c++26 diff=0 expect=dg117:Rec3,60
#include <meta>
#include <stdio.h>
struct Rec3 { int a; int b; int c; };
int main() {
    Rec3 r{10, 20, 30};
    int s = 0;
    template for (constexpr auto m : std::meta::nonstatic_data_members_of(^^Rec3)) {
        s += r.[: m :];
    }
    printf("dg117:%s,%d\n", std::meta::identifier_of(^^Rec3), s);
    return 0;
}
