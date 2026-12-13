// carve-dg: exec std=c++20 diff=0 expect=dg108:a=1,b=2,c=3,d=ok
#include <format>
#include <stdio.h>
int main() {
    auto s = std::format("a={},b={},c={},d={}", 1, 2, 3, "ok");
    printf("dg108:%s\n", s.c_str());
    return 0;
}
