// carve-dg: exec std=c++23 diff=0 expect=dg135:4,1,0,1,3,10,20,40
#include <cstdio>
#include <flat_set>

int main() {
    std::flat_set<int> fs;
    fs.insert(30);
    fs.insert(10);
    fs.insert(40);
    fs.insert(20);
    auto dup = fs.insert(20);
    int sz1 = (int)fs.size();
    int has30 = fs.contains(30) ? 1 : 0;
    int dup_ins = dup.second ? 1 : 0;
    int er = (int)fs.erase(30);
    int sz2 = (int)fs.size();
    int vals[3] = {0, 0, 0};
    int k = 0;
    for (auto it = fs.begin(); it != fs.end(); ++it) {
        vals[k++] = *it;
    }
    std::printf("dg135:%d,%d,%d,%d,%d,%d,%d,%d\n", sz1, has30, dup_ins, er, sz2, vals[0], vals[1], vals[2]);
    return 0;
}
