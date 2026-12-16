#include "abi_cxx_interop.hpp"
#include <stdio.h>

extern "C" int g_nt_ctor_cnt = 0;
extern "C" int g_nt_dtor_cnt = 0;

int main() {
    TrivialDefaultDtor t;
    t.x = 7;
    t.y = 8;
    TrivialDefaultDtor rt = cxx_echo_trivial_dtor(t);

    int r1 = 0;
    int r2 = 0;
    {
        NonTrivialByVal nt(41);
        r1 = cxx_check_nt_byval(nt);
        ImplicitNtWrap w{ 3, NonTrivialByVal(50) };
        r2 = cxx_check_implicit_nt_wrap(w);
    }

    int bal = g_nt_ctor_cnt - g_nt_dtor_cnt;
    printf("CXX_INTEROP=%d,%d|%d|%d|BAL=%d\n", rt.x, rt.y, r1, r2, bal);
    if (rt.x != 17 || rt.y != 28) return 1;
    if (r1 != 1042) return 2;
    if (r2 != 10351) return 3;
    if (bal != 0 || g_nt_ctor_cnt < 3) return 4;
    return 0;
}
