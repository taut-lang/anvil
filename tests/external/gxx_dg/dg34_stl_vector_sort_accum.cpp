// anvil-dg: exec std=c++20 diff=1 expect=dg34:1,2,3,5,8;19
#include <stdio.h>
#include <vector>
#include <algorithm>
#include <numeric>
int main(void) {
    std::vector<int> v;
    v.push_back(8); v.push_back(1); v.push_back(5); v.push_back(2); v.push_back(3);
    std::sort(v.begin(), v.end());
    int s = std::accumulate(v.begin(), v.end(), 0);
    printf("dg34:%d,%d,%d,%d,%d;%d\n", v[0], v[1], v[2], v[3], v[4], s);
    return 0;
}
