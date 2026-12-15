// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
#include <typeinfo>
struct Base {
    int b = 10;
    virtual ~Base() { std::printf("~Base "); }
    virtual Base* clone() const { return new Base(*this); }
    virtual int val() const { return b; }
};
struct Mixin {
    int m = 20;
    virtual ~Mixin() { std::printf("~Mixin "); }
    virtual int mval() const { return m; }
};
struct Der : Base, Mixin {
    int d = 30;
    ~Der() override { std::printf("~Der "); }
    Der* clone() const override { return new Der(*this); }
    int val() const override { return b + m + d; }
};
int main() {
    Base* p = new Der();
    Base* c = p->clone();
    Mixin* mp = dynamic_cast<Mixin*>(c);
    void* vp1 = dynamic_cast<void*>(c);
    void* vp2 = dynamic_cast<void*>(mp);
    std::printf("mi:v=%d,m=%d,same=%d,ti=%d|", c->val(), mp ? mp->mval() : -1,
                vp1 == vp2 ? 1 : 0, typeid(*c) == typeid(Der) ? 1 : 0);
    delete c;
    delete p;
    std::printf("\n");
    return 0;
}
