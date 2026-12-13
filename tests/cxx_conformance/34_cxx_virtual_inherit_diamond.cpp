#include <cstdio>

struct VBase {
    int shared;
    static int ctors;
    static int dtors;
    VBase(int x = 10) : shared(x) { ctors += 1; }
    virtual ~VBase() { dtors += 1; }
    virtual int id() const { return shared; }
    int get_shared() const { return shared; }
};
int VBase::ctors = 0;
int VBase::dtors = 0;

struct Left : virtual VBase {
    int l;
    Left(int a = 1) : VBase(100), l(a) { shared += 1; }
    ~Left() override {}
    int id() const override { return shared + l; }
};

struct Right : virtual VBase {
    int r;
    Right(int b = 2) : VBase(200), r(b) { shared += 2; }
    ~Right() override {}
    int right_read() const { return shared + r; }
};

struct Diamond : Left, Right {
    int d;
    Diamond(int s, int a, int b, int c) : VBase(s), Left(a), Right(b), d(c) {}
    ~Diamond() override {}
    int id() const override { return shared + l + r + d; }
};

int read_via_left(const Left* lp) { return lp->get_shared() * 10 + lp->id(); }
int read_via_right(const Right* rp) { return rp->right_read(); }
int read_via_vbase(const VBase* vp) { return vp->id(); }

int main() {
    int r_stand = 0;
    {
        Left solo(7);
        VBase* vp = &solo;
        r_stand = solo.shared * 100 + vp->id();
    }
    int c1 = VBase::ctors;
    int d1 = VBase::dtors;

    int r_diam = 0;
    int r_dyn = 0;
    {
        Diamond dm(50, 3, 4, 5);
        Left* lp = &dm;
        Right* rp = &dm;
        VBase* vp = &dm;
        VBase* vp_from_l = lp;
        VBase* vp_from_r = rp;
        int same_addr = (vp == vp_from_l && vp == vp_from_r) ? 1 : 0;
        r_diam = same_addr * 100000 + read_via_left(lp) * 100 + read_via_right(rp) + read_via_vbase(vp);
        Diamond* back = dynamic_cast<Diamond*>(vp);
        Right* cross = dynamic_cast<Right*>(lp);
        r_dyn = (back ? back->d : -1) * 10 + (cross ? cross->r : -1);
    }
    printf("vi:%d,%d,%d,%d,%d,%d,%d\n", r_stand, c1, d1, r_diam, r_dyn, VBase::ctors, VBase::dtors);
    return 0;
}
