// carve-dg: compile-fail std=c++11 err=E_CXX14_GENERIC_LAMBDA
int main() { auto f = [](auto x) { return x; }; return f(1); }
