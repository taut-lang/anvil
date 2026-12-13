// Multiple Inheritance, Secondary Vtables & Non-Virtual `this`-Adjustment Thunks (`_ZThn...`)
extern "C" int printf(const char *fmt, ...);

struct BaseA {
    int a;
    BaseA(int x) : a(x) {}
    virtual int fa() const { return a; }
    virtual int common() const { return a + 1; }
};

struct BaseB {
    int b;
    BaseB(int y) : b(y) {}
    virtual int fb() const { return b; }
    virtual int common() const { return b + 2; }
};

struct Multi : public BaseA, public BaseB {
    int c;
    Multi(int x, int y, int z) : BaseA(x), BaseB(y), c(z) {}
    int fa() const override { return a * 10 + c; }
    int fb() const override { return b * 10 + c; }
    int common() const override { return a + b + c; }
};

int call_via_a(BaseA *pa) { return pa->fa() + pa->common(); }
int call_via_b(BaseB *pb) { return pb->fb() + pb->common(); }

int main() {
    Multi m(2, 3, 5);
    BaseA *pa = &m;
    BaseB *pb = &m;
    int ra = call_via_a(pa);
    int rb = call_via_b(pb);
    int diff = (int)((char *)pb - (char *)pa);
    printf("mi:%d,%d,%d,%d\n", ra, rb, diff > 0 ? 1 : 0, m.common());
    return 0;
}
