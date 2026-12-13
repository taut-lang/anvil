// carve-dg: exec std=c++20 diff=1 expect=dg43:15,1,30
#include <stdio.h>
#include <atomic>
#include <mutex>
int main(void) {
    std::atomic<int> a(10);
    a.fetch_add(5);
    int v1 = a.load();
    int exp = 15;
    bool ok = a.compare_exchange_strong(exp, 30);
    std::mutex m;
    { std::lock_guard<std::mutex> lk(m); }
    printf("dg43:%d,%d,%d\n", v1, (int)ok, a.load());
    return 0;
}
