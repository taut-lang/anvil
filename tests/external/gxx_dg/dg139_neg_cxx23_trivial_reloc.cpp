// carve-dg: compile-fail std=c++23 err=E_CXX26_TRIVIAL_RELOC
struct Box trivially_relocatable_if_eligible {
    int x;
};
int main() { Box b{1}; return b.x; }
