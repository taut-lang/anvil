#include <cstdio>
#include <type_traits>

#define _LIBCPP_HIDE_FROM_ABI __attribute__((__visibility__("hidden"), __abi_tag__("v1")))

namespace libcpp_demo {
inline namespace __1 {

struct Base {
    virtual ~Base() {}
    virtual int tag() const { return 1; }
};

struct Derived final : Base {
    int x = 0;
    int tag() const override { return 2; }
};

struct Pod {
    int a;
    double b;
};

template<typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
_LIBCPP_HIDE_FROM_ABI int dispatch_kind(T v) {
    return (int)v + 100;
}

template<typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
_LIBCPP_HIDE_FROM_ABI int dispatch_kind(T v) {
    return (int)(v * 10.0) + 200;
}

} // inline namespace __1
} // namespace libcpp_demo

static_assert(std::is_same_v<int, int>);
static_assert(!std::is_same_v<int, const int>);
static_assert(std::is_base_of_v<libcpp_demo::Base, libcpp_demo::Derived>);
static_assert(!std::is_base_of_v<libcpp_demo::Derived, libcpp_demo::Base>);
static_assert(std::is_trivially_copyable_v<libcpp_demo::Pod>);
static_assert(!std::is_trivially_copyable_v<libcpp_demo::Derived>);
static_assert(std::is_polymorphic_v<libcpp_demo::Base>);
static_assert(std::has_virtual_destructor_v<libcpp_demo::Base>);
static_assert(std::is_final_v<libcpp_demo::Derived>);
static_assert(std::is_convertible_v<int, double>);
static_assert(std::is_constructible_v<libcpp_demo::Pod>);

int main() {
    int a = libcpp_demo::dispatch_kind(25);
    int b = libcpp_demo::dispatch_kind(3.5);
    int c = libcpp_demo::__1::dispatch_kind(7);
    std::printf("libcpp:%d,%d,%d\n", a, b, c);
    return (a == 125 && b == 235 && c == 107) ? 0 : 1;
}
