// carve-dg: exec std=c++26 diff=0 expect=dg130:1,1,1,0,0,1,30,10,20
#include <cstdio>
#include <type_traits>
#include <memory>

struct Pod {
    int x;
};

struct OptIn trivially_relocatable_if_eligible replaceable_if_eligible {
    int v;
    ~OptIn() {}
};

struct NonTriv {
    int v;
    ~NonTriv() {}
};

struct VBase {
    int k;
};

struct HasVBase trivially_relocatable_if_eligible : virtual VBase {
    int z;
};

static_assert(std::is_trivially_relocatable_v<int>);
static_assert(std::is_trivially_relocatable_v<Pod>);
static_assert(std::is_trivially_relocatable_v<OptIn>);
static_assert(std::is_replaceable_v<OptIn>);
static_assert(!std::is_trivially_relocatable_v<NonTriv>);
static_assert(!std::is_trivially_relocatable_v<HasVBase>);

int main() {
    Pod src[3] = { {30}, {10}, {20} };
    Pod dst[3] = { {0}, {0}, {0} };
    Pod* endp = std::trivially_relocate(src, src + 3, dst);
    int end_ok = (endp == dst + 3) ? 1 : 0;
    std::printf(
        "dg130:%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
        (int)std::is_trivially_relocatable<Pod>::value,
        (int)std::is_trivially_relocatable<OptIn>::value,
        (int)std::is_replaceable<OptIn>::value,
        (int)std::is_trivially_relocatable<NonTriv>::value,
        (int)std::is_trivially_relocatable<HasVBase>::value,
        end_ok,
        dst[0].x,
        dst[1].x,
        dst[2].x
    );
    return 0;
}
