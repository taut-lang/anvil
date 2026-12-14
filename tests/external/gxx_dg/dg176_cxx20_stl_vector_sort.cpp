// carve-dg: exec std=c++20 diff=1 expect=dg176:5|1,3,5,7,9
#include <stdio.h>
#include <vector>
#include <algorithm>
int main() {
    std::vector<int> v;
    v.push_back(7); v.push_back(1); v.push_back(9); v.push_back(3); v.push_back(5);
    std::sort(v.begin(), v.end());
    printf("dg176:%zu|%d,%d,%d,%d,%d\n", v.size(), v[0], v[1], v[2], v[3], v[4]);
    return 0;
}
