// anvil-dg: exec std=c++20 diff=1 expect=dg75:1,0,1,1,0
#include <regex>
#include <stdio.h>
int main() {
    std::regex r_id("^[a-z]+_[0-9]+$");
    std::regex r_num("\\d+");
    std::regex r_opt("ab?c+d");
    printf("dg75:%d,%d,%d,%d,%d\n",
           (int)std::regex_match("foo_123", r_id),
           (int)std::regex_match("123_foo", r_id),
           (int)std::regex_search("ver=2026!", r_num),
           (int)std::regex_match("acccd", r_opt),
           (int)std::regex_match("abbd", r_opt));
    return 0;
}
