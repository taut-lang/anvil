// carve-dg: exec std=c++26 diff=0 expect=dg129:25,-7,99,42
#include <cstdio>

constexpr int safe_div(int a, int b) {
    if (b == 0) throw -7;
    return a / b;
}

constexpr int outer_catch(int a, int b) {
    try {
        return safe_div(a, b);
    } catch (int code) {
        return code;
    }
}

constexpr int rethrow_inner(int x) {
    try {
        if (x > 0) throw 99;
        return 1;
    } catch (int e) {
        if (e == 99) throw;
        return 2;
    }
}

constexpr int rethrow_test(int x) {
    try {
        return rethrow_inner(x);
    } catch (int e) {
        return e;
    }
}

constexpr int ternary_throw(int x) {
    try {
        return x > 0 ? x : throw 42;
    } catch (...) {
        return 42;
    }
}

static_assert(outer_catch(100, 4) == 25);
static_assert(outer_catch(100, 0) == -7);
static_assert(rethrow_test(1) == 99);
static_assert(ternary_throw(0) == 42);

int main() {
    constexpr int a = outer_catch(100, 4);
    constexpr int b = outer_catch(100, 0);
    constexpr int c = rethrow_test(1);
    constexpr int d = ternary_throw(0);
    std::printf("dg129:%d,%d,%d,%d\n", a, b, c, d);
    return 0;
}
