// carve-dg: exec std=c++20 diff=1 expect=dg73:3499211612,581869302,48271,1
#include <random>
#include <stdio.h>
int main() {
    std::mt19937 rng(5489u);
    uint32_t r1 = rng();
    uint32_t r2 = rng();
    std::minstd_rand mr(1u);
    uint32_t m1 = mr();
    std::uniform_int_distribution<int> dist(10, 20);
    int v = dist(rng);
    printf("dg73:%u,%u,%u,%d\n", r1, r2, m1, (int)(v >= 10 && v <= 20));
    return 0;
}
