// anvil-dg: compile-fail std=c++14 err=E_CXX17_NESTED_NS
namespace a::b { int x = 1; }
int main(void) { return a::b::x; }
