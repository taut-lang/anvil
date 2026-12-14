// carve-dg: compile-fail std=c++23 err=E_CXX26_REFLECTION
int main() { constexpr auto r = ^^int; return (int)r; }
