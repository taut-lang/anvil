// carve-dg: exec std=c++26 diff=0 expect=dg203:ok
#include <stdio.h>
struct Msg {
    const char* data() const { return "custom static_assert message"; }
    size_t size() const { return 28; }
};
static_assert(2 + 2 == 4, Msg{});
int main() {
    printf("dg203:ok\n");
    return 0;
}
