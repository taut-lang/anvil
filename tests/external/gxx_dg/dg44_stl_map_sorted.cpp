// anvil-dg: exec std=c++20 diff=1 expect=dg44:60,1
#include <stdio.h>
#include <map>
int main(void) {
    std::map<int, int> m;
    m[30] = 30; m[10] = 10; m[20] = 20;
    int s = 0, last = 0, sorted = 1;
    for (auto it = m.begin(); it != m.end(); ++it) {
        if (it->first <= last) sorted = 0;
        last = it->first;
        s += it->second;
    }
    printf("dg44:%d,%d\n", s, sorted);
    return 0;
}
