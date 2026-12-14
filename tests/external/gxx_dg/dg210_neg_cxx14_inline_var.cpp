// carve-dg: compile-fail std=c++14 err=E_CXX17_INLINE_VAR
inline int gx = 1;
int main() { return gx; }
