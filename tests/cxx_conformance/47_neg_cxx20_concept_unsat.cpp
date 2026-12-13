#include <concepts>

template<std::integral T>
T only_ints(T x) { return x; }

int main() {
    return (int)only_ints(3.14);
}
