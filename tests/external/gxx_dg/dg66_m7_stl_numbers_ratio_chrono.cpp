// anvil-dg: exec std=c++20 diff=1 expect=dg66:314,5,6,2500,3
#include <chrono>
#include <numbers>
#include <ratio>
#include <stdio.h>
int main() {
    using Sum = std::ratio_add<std::ratio<1, 2>, std::ratio<1, 3>>;
    std::chrono::seconds s(2);
    std::chrono::seconds s180(180);
    std::chrono::milliseconds ms(500);
    auto total_ms = std::chrono::duration_cast<std::chrono::milliseconds>(s) + ms;
    auto mins = std::chrono::duration_cast<std::chrono::minutes>(s180);
    printf("dg66:%d,%lld,%lld,%lld,%lld\n",
           (int)(std::numbers::pi * 100.0), (long long)Sum::num, (long long)Sum::den,
           (long long)total_ms.count(), (long long)mins.count());
    return 0;
}
