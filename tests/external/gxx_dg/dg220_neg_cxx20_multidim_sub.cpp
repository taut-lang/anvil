// carve-dg: compile-fail std=c++20 err=E_CXX23_MULTI_SUBSCRIPT
struct G { int operator[](int i, int j) { return i + j; } };
int main() { G g; return g[1, 2]; }
