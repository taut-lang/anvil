// carve-dg: exec std=c++23 diff=0 expect=dg136:carve=42 -9,42,-9,carve=42
#include <cstdio>
#include <spanstream>
#include <string>

int main() {
    char buf[64];
    std::ospanstream os(buf, sizeof(buf) - 1);
    os << "carve=" << 42 << ' ' << -9;
    buf[os.size()] = '\0';

    std::ispanstream is(buf, os.size());
    std::string tok;
    int neg_v = 0;
    is >> tok >> neg_v;

    std::ispanstream is2("42", 2);
    int pos_v = 0;
    is2 >> pos_v;

    std::printf("dg136:%s,%d,%d,%s\n", buf, pos_v, neg_v, tok.c_str());
    return 0;
}
