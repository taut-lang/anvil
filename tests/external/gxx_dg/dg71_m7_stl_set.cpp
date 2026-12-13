// anvil-dg: exec std=c++20 diff=1 expect=dg71:3,1,0,65
#include <set>
#include <stdio.h>
int main() {
    std::set<int> s;
    s.insert(30); s.insert(10); s.insert(20); s.insert(10); s.insert(25);
    s.erase(20);
    int sum = 0;
    for (int x : s) sum += x;
    printf("dg71:%d,%d,%d,%d\n", (int)s.size(), (int)s.count(25), (int)s.count(20), sum);
    return 0;
}
