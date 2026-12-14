// carve-dg: compile-fail std=c++17 err=consteval
consteval int f() { return 1; }
int main() { return f(); }
