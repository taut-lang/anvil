// Negative control: `override` on a method that does NOT override any base virtual MUST fail (`E_CXX_OVERRIDE`)
struct Base {
    virtual int foo(int x) { return x; }
};
struct Derived : public Base {
    int bar(int x) override { return x + 1; }
};
int main() { Derived d; return d.bar(1); }
