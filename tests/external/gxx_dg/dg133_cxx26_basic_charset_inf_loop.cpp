// carve-dg: exec std=c++26 diff=0 expect=dg133:64,36,96,3,42,1,1
#include <cstdio>
#include <cstring>

static int spin_once(int stop) {
    int acc = 0;
    while (true) {
        acc += 42;
        if (stop) break;
    }
    if (stop == 999) {
        while (true) {}
    }
    return acc;
}

int main() {
    const char* s = "@$`";
    int c_at = (int)'@';
    int c_dl = (int)'$';
    int c_bt = (int)'`';
    int has_eh_macro = (__cpp_constexpr_exceptions >= 202411L) ? 1 : 0;
    int has_reloc_macro = (__cpp_trivial_relocatability >= 202502L) ? 1 : 0;
    std::printf("dg133:%d,%d,%d,%d,%d,%d,%d\n",
        c_at, c_dl, c_bt, (int)strlen(s), spin_once(1), has_eh_macro, has_reloc_macro);
    return 0;
}
