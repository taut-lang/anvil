// anvil-dg: exec std=c++20 diff=1 expect=dg72:10,30,50,20
#include <queue>
#include <stack>
#include <stdio.h>
int main() {
    std::queue<int> q; q.push(10); q.push(20);
    std::stack<int> st; st.push(10); st.push(30);
    std::priority_queue<int> pq;
    pq.push(15); pq.push(50); pq.push(20); pq.push(5);
    int top1 = pq.top(); pq.pop();
    int top2 = pq.top();
    printf("dg72:%d,%d,%d,%d\n", q.front(), st.top(), top1, top2);
    return 0;
}
