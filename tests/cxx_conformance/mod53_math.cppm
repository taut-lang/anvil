export module math;
export import :helpers;

static int unexported_helper(int x) { return x + 999; }

export struct Vec2 {
    int x;
    int y;
    int dot(const Vec2& o) const { return x * o.x + y * o.y; }
};

export int compute_norm2(int a, int b);

export {
    int triple(int x) { return x * 3; }
    constexpr int MOD_CONST = 42;
}

module :private;
static int secret_mul(int a, int b) { return a * b; }
