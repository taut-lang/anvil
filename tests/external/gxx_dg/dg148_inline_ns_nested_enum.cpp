// carve-dg: exec std=c++20 diff=1 expect=dg148:7,13,1
#include <stdio.h>
namespace mylib {
inline namespace v1 {
enum class Mode { Fast = 7, Safe = 13, Default = Fast };
constexpr int add_one(int x) { return x + 1; }
}
}
int main() {
    constexpr int a = (int)mylib::Mode::Fast;
    constexpr int b = (int)mylib::Mode::Safe;
    constexpr int eq = (mylib::Mode::Default == mylib::Mode::Fast) ? 1 : 0;
    printf("dg148:%d,%d,%d\n", a, b, eq);
    return 0;
}
