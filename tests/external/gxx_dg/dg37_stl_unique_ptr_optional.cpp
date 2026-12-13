// anvil-dg: exec std=c++20 diff=1 expect=dg37:42,10,99
#include <stdio.h>
#include <memory>
#include <optional>
int main(void) {
    std::unique_ptr<int> up(new int(42));
    std::optional<int> o1(10);
    std::optional<int> o2;
    printf("dg37:%d,%d,%d\n", *up, o1.value_or(-1), o2.value_or(99));
    return 0;
}
