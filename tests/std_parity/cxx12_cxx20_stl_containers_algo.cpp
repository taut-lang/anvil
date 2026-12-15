// std-parity: lang=cxx std=c++20 diff=1
#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <optional>
int main() {
    std::vector<int> v;
    for (int i = 10; i >= 1; --i) v.push_back(i * i);
    std::sort(v.begin(), v.end());
    int sum = 0;
    for (int x : v) sum += x;
    std::unordered_map<std::string, int> mp;
    mp["alpha"] = 10;
    mp["beta"] = 25;
    mp["gamma"] = 7;
    std::optional<int> oi(99);
    std::optional<int> oe;
    std::printf("stl:%d,%d,%d|%d|%d,%d\n",
                v[0], v[9], sum,
                mp["alpha"] + mp["beta"] + mp["gamma"],
                oi.value_or(0), oe.value_or(-1));
    return 0;
}
