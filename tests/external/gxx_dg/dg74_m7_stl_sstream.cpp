// carve-dg: exec std=c++20 diff=1 expect=dg74:carve-26:ok=100
#include <sstream>
#include <stdio.h>
int main() {
    std::ostringstream oss;
    oss << "carve-" << 26 << ':' << "ok=" << 100LL;
    std::string out = oss.str();
    printf("dg74:%s\n", out.c_str());
    return 0;
}
