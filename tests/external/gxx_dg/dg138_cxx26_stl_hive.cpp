// carve-dg: exec std=c++26 diff=0 expect=dg138:12,1,9,1,690
#include <cstdio>
#include <hive>

int main() {
    std::hive<int> h;
    auto it0 = h.insert(10);
    const int* p0 = &(*it0);
    auto it1 = h.insert(20);
    auto it2 = h.insert(30);
    for (int i = 4; i <= 12; ++i) {
        h.insert(i * 10);
    }
    int sz1 = (int)h.size();
    int ptr_stable1 = (p0 == &(*it0) && *p0 == 10) ? 1 : 0;
    h.erase(it1);
    h.erase(it2);
    auto it_end = h.begin();
    ++it_end;
    h.erase(it_end); // erases 40
    int sz2 = (int)h.size();
    int ptr_stable2 = (*p0 == 10) ? 1 : 0;
    int sum = 0;
    for (auto it = h.begin(); it != h.end(); ++it) {
        sum += *it;
    }
    // sum of 10..120 = 780; minus 20, 30, 40 = 690
    std::printf("dg138:%d,%d,%d,%d,%d\n", sz1, ptr_stable1, sz2, ptr_stable2, sum);
    return 0;
}
