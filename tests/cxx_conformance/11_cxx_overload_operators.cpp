// Function Overloading (exact/promotion/conversion/const/defaults) & Operator Overloading
extern "C" int printf(const char *fmt, ...);

int ov(int x) { return x * 2; }
int ov(double x) { return (int)(x * 10.0); }
int ov(int a, int b, int c = 100) { return a + b + c; }

struct Vec2 {
    int x;
    int y;
    Vec2(int a = 0, int b = 0) : x(a), y(b) {}
    Vec2 operator+(const Vec2 &rhs) const { return Vec2(x + rhs.x, y + rhs.y); }
    Vec2 operator-(const Vec2 &rhs) const { return Vec2(x - rhs.x, y - rhs.y); }
    bool operator==(const Vec2 &rhs) const { return x == rhs.x && y == rhs.y; }
    int &operator[](int idx) { return idx == 0 ? x : y; }
    int operator()(int scale) const { return (x + y) * scale; }
    explicit operator bool() const { return x != 0 || y != 0; }
};

struct SmartPtr {
    Vec2 *ptr;
    SmartPtr(Vec2 *p) : ptr(p) {}
    Vec2 *operator->() const { return ptr; }
};

int main() {
    short s = 4;
    int r1 = ov(s);
    int r2 = ov(2.5);
    int r3 = ov(3, 4);
    int r4 = ov(3, 4, 5);

    Vec2 a(2, 3);
    Vec2 b(4, 5);
    Vec2 c = a + b;
    Vec2 d = c - a;
    int eq = (d == b) ? 1 : 0;
    c[0] = 99;
    int fn_r = c(2);
    SmartPtr sp(&c);
    int sp_x = sp->x;
    Vec2 zero(0, 0);
    int b1 = c ? 1 : 0;
    int b0 = zero ? 1 : 0;
    printf("ovop:%d,%d,%d,%d;%d,%d,%d,%d,%d,%d,%d\n",
           r1, r2, r3, r4, c.x, c.y, eq, fn_r, sp_x, b1, b0);
    return 0;
}
