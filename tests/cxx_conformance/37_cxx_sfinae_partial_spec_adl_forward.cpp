#include <cstdio>
#include <type_traits>
#include <utility>

// 1. Class template partial specialization & specificity ordering
template<typename T> struct KindTag { static constexpr int code = 1; };
template<typename T> struct KindTag<T*> { static constexpr int code = 2; };
template<typename T> struct KindTag<const T> { static constexpr int code = 3; };
template<typename T> struct KindTag<T&> { static constexpr int code = 4; };
template<> struct KindTag<int*> { static constexpr int code = 9; };

// 2. SFINAE with std::enable_if + std::is_integral + std::is_pointer
template<typename T, typename = typename std::enable_if<std::is_integral<T>::value>::type>
int classify(T v) { return (int)v + 100; }

template<typename T, typename = typename std::enable_if<std::is_pointer<T>::value>::type, typename = void>
int classify(T p) { return p ? (*p + 200) : 299; }

// 3. ADL (Argument-Dependent Lookup)
namespace geom {
struct Pt { int x; int y; };
int metric(const Pt& p) { return p.x * 10 + p.y; }
Pt operator+(const Pt& a, const Pt& b) {
    Pt out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    return out;
}
}

// 4. Perfect forwarding (`std::forward<T>` + reference collapsing)
int sink(int& x) { x += 1; return 10; }
int sink(int&& x) { return x + 20; }

template<typename T>
int relay(T&& arg) {
    return sink(std::forward<T>(arg));
}

int main() {
    static_assert(std::is_same<int, int>::value);
    static_assert(!std::is_same<int, long>::value);
    static_assert(std::is_pointer<const int*>::value);
    static_assert(std::is_same<std::remove_reference_t<int&>, int>::value);
    static_assert(std::is_same<std::remove_reference_t<int&&>, int>::value);

    int t1 = KindTag<double>::code;
    int t2 = KindTag<double*>::code;
    int t3 = KindTag<const double>::code;
    int t4 = KindTag<int&>::code;
    int t5 = KindTag<int*>::code;

    int x = 7;
    int s1 = classify(5);
    int s2 = classify(&x);

    geom::Pt p1; p1.x = 2; p1.y = 3;
    geom::Pt p2; p2.x = 4; p2.y = 1;
    geom::Pt p3 = p1 + p2; // ADL operator+
    int adl_r = metric(p3); // unqualified ADL call!

    int lv = 5;
    int f1 = relay(lv); // lvalue -> T=int& -> sink(int&) -> lv becomes 6, returns 10
    int f2 = relay(5);  // rvalue -> T=int  -> sink(int&&) -> returns 25

    printf("cxxm3:%d,%d,%d,%d,%d;%d,%d;%d;%d,%d,%d\n",
                t1, t2, t3, t4, t5, s1, s2, adl_r, f1, lv, f2);
    return 0;
}
