// carve-dg: exec std=c++20 diff=0 expect=dg76:0,foo(int),ns::Bar::baz(int, double),Vec::len() const,vtable for Base,-2
#include <cxxabi.h>
#include <stdio.h>
#include <stdlib.h>
int main() {
    int s1 = -1, s2 = -1, s3 = -1, s4 = -1, s5 = 0;
    char* d1 = abi::__cxa_demangle("_Z3fooi", nullptr, nullptr, &s1);
    char* d2 = abi::__cxa_demangle("_ZN2ns3Bar3bazEid", nullptr, nullptr, &s2);
    char* d3 = abi::__cxa_demangle("_ZNK3Vec3lenEv", nullptr, nullptr, &s3);
    char* d4 = abi::__cxa_demangle("_ZTV4Base", nullptr, nullptr, &s4);
    char* d5 = abi::__cxa_demangle("not_mangled", nullptr, nullptr, &s5);
    printf("dg76:%d,%s,%s,%s,%s,%d\n", s1, d1, d2, d3, d4, s5);
    free(d1); free(d2); free(d3); free(d4); if (d5) free(d5);
    return 0;
}
