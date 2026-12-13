// anvil-dg: compile-fail std=c++20 extra=-fno-rtti err=E_CXX_NO_RTTI
struct B { virtual ~B() {} };
int main() { B b; return dynamic_cast<B*>(&b) == 0; }
