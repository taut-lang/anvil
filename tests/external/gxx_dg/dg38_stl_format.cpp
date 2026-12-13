// carve-dg: exec std=c++20 diff=0 expect=dg38:ok=7,hex=ff
#include <stdio.h>
#include <format>
#include <string>
int main(void) {
    std::string s = std::format("dg38:ok={},hex={:x}", 7, 255);
    printf("%s\n", s.c_str());
    return 0;
}
