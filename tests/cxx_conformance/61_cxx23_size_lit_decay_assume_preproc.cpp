#include <stdio.h>
#include <stddef.h>
#include <utility>

#define HAVE_BETA 1
#ifdef HAVE_ALPHA
#define PICKED_BRANCH 10
#elifdef HAVE_BETA
#define PICKED_BRANCH 20
#else
#define PICKED_BRANCH 30
#endif

#ifdef MISSING_A
#define PICKED_NEG 1
#elifndef MISSING_B
#define PICKED_NEG 2
#else
#define PICKED_NEG 3
#endif

static int g_side_effects = 0;
int bump_side(void) {
    g_side_effects += 1;
    return g_side_effects;
}

struct Pair2 {
    int x;
    int y;
};

int classify_small(int v) {
    [[assume(v >= 0 && v <= 2)]];
    switch (v) {
        case 0: return 100;
        case 1: return 200;
        case 2: return 300;
        default: std::unreachable();
    }
}

int main(void) {
    auto u1 = 42uz;
    auto u2 = 100zu;
    auto s1 = 7z;
    static_assert(sizeof(42uz) == sizeof(size_t));

    int orig = 10;
    auto cp = auto(orig);
    cp = 99;

    Pair2 p{3, 4};
    auto q = auto{p};
    q.x = 77;

    [[assume(bump_side() > 0)]];
    int cls = classify_small(2);
    printf("c23:%lld,%lld,%lld,%d,%d,%d,%d,%d,%d,%d\n",
           (long long)u1, (long long)u2, (long long)s1,
           orig, cp, p.x, q.x, PICKED_BRANCH + PICKED_NEG, g_side_effects, cls);
    return 0;
}
