// carve-dg: exec std=c++26 diff=0 expect=dg201:3,4,60
#include <stdio.h>
#include <inplace_vector>
int main() {
    std::inplace_vector<int, 4> iv;
    iv.push_back(10); iv.push_back(20); iv.push_back(30);
    printf("dg201:%zu,%zu,%d\n", iv.size(), iv.capacity(), iv[0] + iv[1] + iv[2]);
    return 0;
}
