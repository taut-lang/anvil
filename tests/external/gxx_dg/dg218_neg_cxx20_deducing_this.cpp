// carve-dg: compile-fail std=c++20 err=E_CXX23_DEDUCING_THIS
struct S { int f(this S& self) { return 1; } };
int main() { return 0; }
