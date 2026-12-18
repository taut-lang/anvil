// Unmodified upstream LLVM libc++ runtime parity test: `std::string`
// Exercises SSO short strings, heap-allocated long strings (> 22 bytes),
// push_back/append/+=, substr, comparisons (==, <), copy/move ctors & assignment, and dtors.
#include <cstdio>
#include <string>
#include <utility>

int main() {
    std::string s_short("hi");
    s_short.push_back('!');
    s_short += " ok";

    std::string s_long("0123456789abcdefghijklmnopqrstuvwxyz");
    s_long.append("_TAIL");
    std::string sub = s_long.substr(10, 6);

    std::string scopy(s_long);
    std::string smove(std::move(scopy));
    std::string sassign;
    sassign = s_short;
    sassign += "_end";

    int cmp_eq = (smove == s_long) ? 1 : 0;
    int cmp_lt = (s_short < s_long) ? 1 : 0;
    std::printf("str:%s(%zu)|%s(%zu)|%s|%s|%d,%d\n",
                s_short.c_str(), s_short.size(),
                smove.c_str(), smove.size(),
                sub.c_str(), sassign.c_str(),
                cmp_eq, cmp_lt);
    return 0;
}
