#include <cstdio>

consteval int sq_ct(int x) {
    return x * x;
}

consteval int hash_pair(int a, int b) {
    return a * 31 + b;
}

constinit int g_runtime_seed = sq_ct(9);

enum class Mode {
    Idle = 1,
    Fast = 2,
    Turbo = 5
};

namespace sched {
using enum Mode;
int mode_weight(Mode m) {
    switch (m) {
        case Idle: return 10;
        case Fast: return 20;
        case Turbo: return 50;
    }
    return 0;
}
}

struct WindowCfg {
    int width;
    int height;
    int fps;
};

static_assert(sq_ct(7) == 49);
static_assert(hash_pair(3, 7) == 100);

int main() {
    // Mutate constinit global at runtime
    int init_v = g_runtime_seed;
    g_runtime_seed += 19;

    // Local `using enum`
    using enum Mode;
    int w = sched::mode_weight(Idle) + sched::mode_weight(Turbo);

    // C++20 designated initializers
    WindowCfg cfg = { .width = 1280, .height = 720, .fps = 60 };

    // C++20 range-based for with init-statement
    int vals[5] = { 10, 20, 30, 40, 50 };
    int weighted = 0;
    for (int idx = 1; int v : vals) {
        weighted += idx * v;
        ++idx;
    }

    // Constinit static local
    static constinit int s_acc = hash_pair(2, 8);
    s_acc += 5;

    printf("c20:%d,%d;%d;%d,%d,%d;%d;%d,%d\n",
           init_v, g_runtime_seed, w,
           cfg.width, cfg.height, cfg.fps,
           weighted, s_acc, sq_ct(11));
    return 0;
}
