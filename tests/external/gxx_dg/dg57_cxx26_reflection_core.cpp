// anvil-dg: exec std=c++26 diff=0 expect=dg57:Point,2,42
#include <stdio.h>
#include <meta>
struct Point { int x; int y; };
static_assert(std::meta::member_count(^^Point) == 2);
static_assert(std::meta::is_class_type(^^Point));
int main(void) {
    [: ^^int :] v = 42;
    printf("dg57:%s,%lld,%d\n", std::meta::identifier_of(^^Point), (long long)std::meta::member_count(^^Point), v);
    return 0;
}
