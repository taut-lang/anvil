// carve-dg: exec std=c++26 diff=0 expect=dg60:99
#include <stdio.h>
constexpr const char* reason_fn(void) { return "ok"; }
static_assert(sizeof(int) == 4, reason_fn());
struct S {
    static int ok(void) { return 99; }
    static void gone(void) = delete("removed in v2");
};
int main(void) {
    printf("dg60:%d\n", S::ok());
    return 0;
}
