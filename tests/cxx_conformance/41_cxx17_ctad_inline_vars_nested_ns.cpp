#include <cstdio>

namespace engine::math::v2 {
inline int g_scale = 7;

struct Counter {
    static inline int hits = 10;
    static int bump(int d) {
        hits += d;
        return hits;
    }
};

template<typename T>
struct Box {
    T val;
    Box(T v) : val(v) {}
    T doubled() const { return val + val; }
};

template<typename A, typename B>
struct Pair {
    A first;
    B second;
    Pair(A a, B b) : first(a), second(b) {}
};

template<typename T>
struct Wrap {
    T item;
};
}

int main() {
    engine::math::v2::g_scale += 3;
    int h = engine::math::v2::Counter::bump(5);

    using namespace engine::math::v2;
    // C++17 CTAD from constructor arguments
    Box b1(21);
    Pair p1(11, 29);

    // C++17/20 CTAD from aggregate initializer
    Wrap w1{45};

    printf("c17:%d,%d;%d;%d,%d;%d\n",
           engine::math::v2::g_scale, h, b1.doubled(), p1.first, p1.second, w1.item);
    return 0;
}
