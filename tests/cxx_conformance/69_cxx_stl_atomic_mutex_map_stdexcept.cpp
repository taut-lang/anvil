#include <stdio.h>
#include <atomic>
#include <mutex>
#include <map>
#include <stdexcept>
#include <thread>

int main(void) {
    std::atomic<int> counter(10);
    int prev = counter.fetch_add(5);
    int exp = 15;
    bool cas_ok = counter.compare_exchange_strong(exp, 25);
    int cur = counter.load();

    std::mutex mtx;
    int guarded = 0;
    {
        std::lock_guard<std::mutex> lk(mtx);
        guarded = 42;
    }
    {
        std::unique_lock<std::mutex> ul(mtx);
        guarded += 8;
        ul.unlock();
        if (!ul.owns_lock()) guarded += 1;
    }

    std::map<int, int> mp;
    mp[3] = 30;
    mp[1] = 10;
    mp[2] = 20;
    int sum = 0;
    int order_ok = 1;
    int last_k = 0;
    for (auto it = mp.begin(); it != mp.end(); ++it) {
        if (it->first <= last_k) order_ok = 0;
        last_k = it->first;
        sum += it->second;
    }

    std::runtime_error re("rt_err");
    std::out_of_range oor("oor_err");
    const std::exception* e1 = &re;
    const std::exception* e2 = &oor;
    unsigned int hc = std::thread::hardware_concurrency();
    printf("stl:%d,%d,%d,%d,%d,%d,%s,%s,%d\n",
           prev, (int)cas_ok, cur, guarded, sum, order_ok, e1->what(), e2->what(), hc > 0 ? 1 : 0);
    return 0;
}
