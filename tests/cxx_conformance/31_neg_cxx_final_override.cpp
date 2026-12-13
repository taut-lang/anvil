// Negative control: overriding a `final` virtual method MUST fail (`E_CXX_FINAL_OVERRIDE`)
struct Base {
    virtual int foo() final { return 1; }
};
struct Derived : public Base {
    int foo() override { return 2; }
};
int main() { Derived d; return d.foo(); }
