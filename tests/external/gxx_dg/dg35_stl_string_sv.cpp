// carve-dg: exec std=c++20 diff=1 expect=dg35:carve-cxx,9,1
#include <stdio.h>
#include <string>
#include <string_view>
int main(void) {
    std::string s("carve");
    s += "-cxx";
    std::string_view sv(s.c_str(), s.size());
    printf("dg35:%s,%lld,%d\n", s.c_str(), (long long)sv.size(), (int)(sv.substr(0, 5) == "carve"));
    return 0;
}
