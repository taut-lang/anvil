// Negative control: `-std=c++98` MUST reject `override` specifier (`E_CXX11_OVERRIDE_FINAL`)
struct B { virtual int f() { return 1; } };
struct D : public B { int f() override { return 2; } };
int main() { D d; return d.f(); }
