// carve-dg: exec std=c++20 diff=1 expect=dg69:4,10,40,20,30
#include <deque>
#include <stdio.h>
int main() {
    std::deque<int> dq;
    dq.push_back(20);
    dq.push_back(30);
    dq.push_front(10);
    dq.push_back(40);
    dq.push_front(5);
    dq.pop_front();
    printf("dg69:%d,%d,%d,%d,%d\n", (int)dq.size(), dq.front(), dq.back(), dq[1], dq[2]);
    return 0;
}
