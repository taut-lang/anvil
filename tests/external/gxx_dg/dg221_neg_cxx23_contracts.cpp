// carve-dg: compile-fail std=c++23 err=E_CXX26_CONTRACTS
int f(int x) pre(x > 0) { return x; }
int main() { return f(1); }
