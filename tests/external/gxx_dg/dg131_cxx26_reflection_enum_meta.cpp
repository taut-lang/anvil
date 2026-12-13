// carve-dg: exec std=c++26 diff=0 expect=dg131:1,0,1,1,1,3,Red=10;Green=20;Blue=30;
#include <cstdio>
#include <meta>

enum class Color : int {
    Red = 10,
    Green = 20,
    Blue = 30
};

static_assert(std::meta::is_same_type(^^int, ^^int));
static_assert(!std::meta::is_same_type(^^int, ^^double));
static_assert(std::meta::is_pointer_type(^^int*));
static_assert(std::meta::is_floating_point_type(^^double));
static_assert(std::meta::is_enum_type(^^Color));
static_assert(std::meta::enumerator_count(^^Color) == 3);

int main() {
    int same_ii = std::meta::is_same_type(^^int, ^^int) ? 1 : 0;
    int same_id = std::meta::is_same_type(^^int, ^^double) ? 1 : 0;
    int is_ptr = std::meta::is_pointer_type(^^int*) ? 1 : 0;
    int is_flt = std::meta::is_floating_point_type(^^double) ? 1 : 0;
    int is_en = std::meta::is_enum_type(^^Color) ? 1 : 0;
    int n_en = (int)std::meta::enumerator_count(^^Color);
    std::printf("dg131:%d,%d,%d,%d,%d,%d,", same_ii, same_id, is_ptr, is_flt, is_en, n_en);
    template for (constexpr auto e : std::meta::enumerators_of(^^Color)) {
        std::printf("%s=%d;", std::meta::identifier_of(e), std::meta::extract<int>(e));
    }
    std::printf("\n");
    return 0;
}
