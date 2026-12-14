// carve-dg: compile-fail std=c++98 err=constexpr
constexpr int f() { return 1; }
int main() { return f(); }
