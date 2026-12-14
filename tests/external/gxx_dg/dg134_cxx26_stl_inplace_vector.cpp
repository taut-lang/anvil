// carve-dg: exec std=c++26 diff=0 expect=dg134:4,4,1,0,10,40,100
#include <cstdio>
#include <inplace_vector>

int main() {
    std::inplace_vector<int, 4> v;
    v.push_back(10);
    v.push_back(20);
    v.unchecked_push_back(30);
    int* p4 = v.try_push_back(40);
    int* p5 = v.try_push_back(50);
    int sum = 0;
    for (int x : v) sum += x;
    std::printf(
        "dg134:%d,%d,%d,%d,%d,%d,%d\n",
        (int)v.size(),
        (int)v.capacity(),
        v.full() && p4 != nullptr ? 1 : 0,
        p5 != nullptr ? 1 : 0,
        v.front(),
        v.back(),
        sum
    );
    return 0;
}
