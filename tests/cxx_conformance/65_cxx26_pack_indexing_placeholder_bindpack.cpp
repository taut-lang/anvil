#include <stdio.h>

template<typename... Ts>
struct PackPick {
    using First = Ts...[0];
    using Mid = Ts...[1];
    using Last = Ts...[2];
};

template<typename... Args>
int pick_sum(Args... args) {
    return (int)args...[0] + (int)args...[2];
}

static int g_side = 0;
int side_step(int d) {
    g_side += d;
    return g_side;
}

struct ScopeLog {
    int id;
    int* acc;
    ScopeLog(int i, int* a) : id(i), acc(a) {}
    ~ScopeLog() { *acc = (*acc) * 10 + id; }
};

struct Pt2 {
    int x;
    int y;
};

struct Quad {
    int a;
    int b;
    int c;
    int d;
};

int main(void) {
    static_assert(sizeof(PackPick<char, short, long long>::First) == 1);
    static_assert(sizeof(PackPick<char, short, long long>::Mid) == 2);
    static_assert(sizeof(PackPick<char, short, long long>::Last) == 8);
    int psum = pick_sum(10, 20, 35);

    int dtor_log = 0;
    {
        int _ = side_step(3);
        int _ = side_step(4);
        ScopeLog _(1, &dtor_log);
        ScopeLog _(2, &dtor_log);
    }

    constexpr Pt2 cp{11, 22};
    constexpr auto [cx, cy] = cp;
    static_assert(cx + cy == 33);

    Quad q{10, 20, 30, 40};
    auto [head, ...mid, tail] = q;
    int mid_cnt = (int)sizeof...(mid);
    int mid_sum = (mid + ...);
    int mid_pick = mid...[0] * 100 + mid...[1];

    printf("c26p:%d,%d,%d,%d,%d,%d,%d,%d\n",
           psum, g_side, dtor_log, cx + cy, head + tail, mid_cnt, mid_sum, mid_pick);
    return 0;
}
