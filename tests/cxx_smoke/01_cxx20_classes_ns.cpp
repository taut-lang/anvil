// 01_cxx20_classes_ns.cpp — C++20 native E2E via `carve++ -std=c++20`:
// namespace, class, constructor member-init, const method + `this`, extern "C", bool/nullptr/constexpr/static_assert/auto
#include <cstdio>

#if __cplusplus != 202002L
#error "expected C++20 __cplusplus == 202002L"
#endif

extern "C" int c_bridge_add(int a, int b) {
    return a + b;
}

namespace math {
    constexpr int SCALE = 10;

    class Vec2 {
    public:
        int x;
        int y;
        Vec2(int a, int b) : x(a), y(b) {}
        int dot(int sx, int sy) const {
            return this->x * sx + y * sy;
        }
        void shift(int dx, int dy) {
            x += dx;
            y += dy;
        }
    };

    int bonus(int v) {
        return v + SCALE;
    }
}

static_assert(math::SCALE == 10, "constexpr scale");

int main() {
    math::Vec2 v(3, 4);
    v.shift(2, 1); // (5, 5)
    auto d = v.dot(2, 6); // 10 + 30 = 40
    bool ok = (d == 40);
    int *np = nullptr;
    int res = math::bonus(c_bridge_add(d, 2)); // 42 + 10 = 52
    printf("cxx20:%d,%d,%d\n", d, (int)(ok && np == nullptr), res);
    return (ok && np == nullptr && res == 52) ? 0 : 1;
}
