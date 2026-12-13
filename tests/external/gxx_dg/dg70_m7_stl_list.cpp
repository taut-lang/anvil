// carve-dg: exec std=c++20 diff=1 expect=dg70:4,40,10,100
#include <list>
#include <stdio.h>
int main() {
    std::list<int> ls;
    ls.push_back(20);
    ls.push_back(30);
    ls.push_front(10);
    ls.push_back(40);
    ls.reverse();
    int sum = 0;
    for (int x : ls) sum += x;
    printf("dg70:%d,%d,%d,%d\n", (int)ls.size(), ls.front(), ls.back(), sum);
    return 0;
}
