// anvil-dg: compile-fail std=c++11 err=constexpr
int main() { if constexpr (1) return 0; return 1; }
