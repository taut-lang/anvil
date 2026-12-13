#include <cstdio>
#include <concepts>

template<typename T>
concept Addable = requires(T a, T b) {
    a + b;
};

template<typename T>
concept HasSize = requires(const T& x) {
    { x.size() } -> std::convertible_to<int>;
};

template<typename T>
concept SignedInt = std::integral<T> && std::signed_integral<T>;

// Constraint-based overload ordering & subsumption specificity:
//   SignedInt (most specific) > std::integral > unconstrained fallback
template<SignedInt T>
int classify(T x) { return 300 + (int)x; }

template<std::integral T>
int classify(T x) { return 200 + (int)x; }

template<typename T>
int classify(T) { return 100; }

// Trailing `requires`-clause on function template
template<typename T>
T double_if_addable(T x) requires Addable<T> {
    return x + x;
}

// Abbreviated function template with constrained `auto`
auto sum_integrals(std::integral auto a, std::integral auto b) {
    return a + b;
}

// Constrained class template
template<typename T>
requires std::integral<T>
struct IntBox {
    T v;
    T get() const { return v; }
};

struct Vec2 {
    int x;
    int y;
    Vec2 operator+(Vec2 o) const { return Vec2{x + o.x, y + o.y}; }
    int size() const { return 2; }
};

struct Base {};
struct Derived : Base {};
struct Unrelated {};

static_assert(std::integral<int>);
static_assert(!std::integral<double>);
static_assert(std::floating_point<double>);
static_assert(std::same_as<int, int>);
static_assert(!std::same_as<int, long>);
static_assert(std::derived_from<Derived, Base>);
static_assert(!std::derived_from<Unrelated, Base>);
static_assert(Addable<int>);
static_assert(Addable<Vec2>);
static_assert(HasSize<Vec2>);
static_assert(!HasSize<int>);

template<typename T>
int measure(const T& x) {
    if constexpr (HasSize<T>) {
        return x.size() * 10;
    } else {
        return -1;
    }
}

int main() {
    int c1 = classify(-5);         // SignedInt -> 295
    int c2 = classify(7u);         // std::integral (unsigned) -> 207
    int c3 = classify(3.5);        // unconstrained -> 100
    Vec2 v = double_if_addable(Vec2{3, 4});
    int s = sum_integrals(19, 23);
    IntBox<long> box{77};
    int m1 = measure(v);
    int m2 = measure(42);
    printf("concepts:%d,%d,%d;%d,%d;%d,%ld;%d,%d\n",
           c1, c2, c3, v.x, v.y, s, box.get(), m1, m2);
    return 0;
}
