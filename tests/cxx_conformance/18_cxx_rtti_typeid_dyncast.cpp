// C++ RTTI: `typeid` (static & dynamic polymorphic) and `dynamic_cast` (downcast, failed null, MI cross-cast, `void*`)
#include <typeinfo>
extern "C" int printf(const char *fmt, ...);

struct Base1 {
    int a;
    Base1(int x) : a(x) {}
    virtual ~Base1() {}
    virtual int id() const { return 1; }
};

struct Base2 {
    int b;
    Base2(int y) : b(y) {}
    virtual ~Base2() {}
    virtual int id2() const { return 2; }
};

struct SubA : public Base1, public Base2 {
    int c;
    SubA(int x, int y, int z) : Base1(x), Base2(y), c(z) {}
    int id() const override { return 10 + c; }
    int id2() const override { return 20 + c; }
};

struct SubB : public Base1 {
    int d;
    SubB(int x, int y) : Base1(x), d(y) {}
    int id() const override { return 30 + d; }
};

int main() {
    SubA sa(1, 2, 5);
    SubB sb(3, 4);
    Base1 *p1 = &sa;
    Base1 *p2 = &sb;

    int ti_same = (typeid(*p1) == typeid(SubA)) ? 1 : 0;
    int ti_diff = (typeid(*p1) != typeid(*p2)) ? 1 : 0;
    int ti_int = (typeid(int) == typeid(int)) ? 1 : 0;

    SubA *ok_a = dynamic_cast<SubA *>(p1);
    SubB *bad_b = dynamic_cast<SubB *>(p1);
    Base2 *cross = dynamic_cast<Base2 *>(p1);
    void *top_from_b2 = dynamic_cast<void *>(cross);
    int top_match = (top_from_b2 == (void *)&sa) ? 1 : 0;

    printf("rtti:%d,%d,%d;%d,%d,%d,%d\n",
           ti_same, ti_diff, ti_int,
           ok_a ? ok_a->c : -1,
           bad_b ? 1 : 0,
           cross ? cross->id2() : -1,
           top_match);
    return 0;
}
