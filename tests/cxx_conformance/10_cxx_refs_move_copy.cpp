// Lvalue Refs (`T&`), `const T&`, Rvalue Refs (`T&&`), `std::move`, Copy vs Move Ctor/Assign
#include <utility>
extern "C" int printf(const char *fmt, ...);

static int g_copies = 0;
static int g_moves = 0;

struct Buf {
    int val;
    Buf(int v) : val(v) {}
    Buf(const Buf &other) : val(other.val) { g_copies += 1; }
    Buf(Buf &&other) : val(other.val) {
        other.val = -1;
        g_moves += 1;
    }
    Buf &operator=(const Buf &other) {
        val = other.val;
        g_copies += 1;
        return *this;
    }
    Buf &operator=(Buf &&other) {
        val = other.val;
        other.val = -2;
        g_moves += 1;
        return *this;
    }
};

void bump(int &r) { r += 10; }
int pick(int &x) { return 100 + x; }
int pick(const int &x) { return 200 + x; }
int pick(int &&x) { return 300 + x; }

int main() {
    int x = 5;
    bump(x);
    int r1 = pick(x);
    int r2 = pick(7);
    int r3 = pick(std::move(x));

    Buf a(42);
    Buf b(a);
    Buf c(std::move(a));
    Buf d(0);
    d = b;
    d = std::move(b);
    printf("refmv:%d,%d,%d,%d;%d,%d,%d,%d,%d,%d\n",
           x, r1, r2, r3, a.val, b.val, c.val, d.val, g_copies, g_moves);
    return 0;
}
