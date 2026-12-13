#include <cstdio>
#include <string>
#include <unordered_map>
#include <tuple>
#include <variant>
#include <functional>
#include <ranges>
#include <format>
#include <vector>

int main() {
    std::string s("Carve");
    s += "+Kova";

    std::unordered_map<int, int> mp;
    mp.insert_or_assign(10, 100);
    mp.insert_or_assign(20, 250);
    mp.insert_or_assign(10, 175);
    int msum = mp.at(10) + mp.at(20) + (mp.contains(30) ? 1 : 0);

    std::tuple<int, int, int> tp(4, 5, 6);
    int tsum = std::get<0>(tp) + std::get<1>(tp) + std::get<2>(tp);

    std::variant<int, double> v(42);
    int v1 = std::get<0>(v);
    v = 3.5;
    int v2 = (int)(std::get<1>(v) * 10.0);

    std::function<int(int)> fn = [](int x) { return x * 2 + 1; };
    int fres = fn(15);

    std::vector<int> nums;
    for (int i = 1; i <= 6; ++i) nums.push_back(i);
    int rsum = 0;
    for (int x : std::views::transform(std::views::filter(nums, [](int a) { return a % 2 == 0; }),
                                       [](int a) { return a * a; })) {
        rsum += x;
    }

    std::string fmt = std::format("k={},n={}", 7, 99);
    std::printf("stl5:%s,%zu;%d;%d;%d,%d;%d;%d;%s\n",
                s.c_str(), s.size(), msum, tsum, v1, v2, fres, rsum, fmt.c_str());
    return (s.size() == 10 && msum == 425 && tsum == 15 && v1 == 42 && v2 == 35 && fres == 31 && rsum == 56) ? 0 : 1;
}
