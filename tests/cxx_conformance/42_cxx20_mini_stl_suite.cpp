#include <cstdio>
#include <vector>
#include <array>
#include <optional>
#include <string_view>
#include <span>
#include <memory>
#include <algorithm>
#include <numeric>
#include <concepts>
#include <compare>

static int g_dtors = 0;

struct Tracked {
    int id;
    Tracked() : id(0) {}
    explicit Tracked(int v) : id(v) {}
    Tracked(const Tracked& o) : id(o.id) {}
    Tracked(Tracked&& o) noexcept : id(o.id) { o.id = -1; }
    Tracked& operator=(const Tracked& o) { id = o.id; return *this; }
    ~Tracked() {
        if (id >= 0) ++g_dtors;
    }
};

std::optional<int> safe_div(int a, int b) {
    if (b == 0) return std::nullopt;
    return std::optional<int>(a / b);
}

int main() {
    // 1. std::vector + std::algorithm::sort + std::numeric::accumulate
    std::vector<int> v;
    v.push_back(42);
    v.push_back(7);
    v.push_back(19);
    v.push_back(3);
    v.push_back(25);
    std::sort(v.begin(), v.end());
    int sum = std::accumulate(v.begin(), v.end(), 0);
    auto it_lb = std::lower_bound(v.begin(), v.end(), 19);
    int lb_idx = (int)(it_lb - v.begin());
    int evens = (int)std::count_if(v.begin(), v.end(), [](int x) { return (x % 2) == 0; });
    std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    int max_v = v.front();
    int min_v = v.back();

    // 2. std::array + std::iota + std::reverse + std::span
    std::array<int, 5> arr = {0, 0, 0, 0, 0};
    std::iota(arr.begin(), arr.end(), 10);
    std::reverse(arr.begin(), arr.end());
    std::span<int> sp(arr.data(), arr.size());
    std::span<int> sub = sp.subspan(1, 3);
    int sub_sum = 0;
    for (int x : sub) sub_sum += x;

    // 3. std::optional
    auto d1 = safe_div(100, 4);
    auto d2 = safe_div(100, 0);
    int opt_res = d1.value_or(-1) + d2.value_or(9);

    // 4. std::string_view
    std::string_view sv("anvil-cxx20-compiler");
    int sv_sw = sv.starts_with("anvil") ? 1 : 0;
    int sv_ew = sv.ends_with("compiler") ? 1 : 0;
    size_t dash = sv.find('-');
    std::string_view mid = sv.substr(dash + 1, 5);
    int mid_eq = (mid == std::string_view("cxx20")) ? 1 : 0;
    int sv_cmp = ((std::string_view("alpha") <=> std::string_view("beta")) < 0) ? 1 : 0;

    // 5. std::unique_ptr + std::make_unique + RAII destruction
    int up_val = 0;
    {
        auto p1 = std::make_unique<Tracked>(55);
        auto p2 = std::move(p1);
        up_val = (p1 ? 0 : 100) + p2->id;
    }

    // 6. std::clamp / gcd / lcm
    int cl = std::clamp(150, 0, 100);
    int g = std::gcd(48, 18);
    int l = std::lcm(12, 18);

    printf("stl:%d,%d,%d,%d,%d;%d,%d;%d;%d%d%d%d;%d,%d;%d,%d,%d\n",
           sum, lb_idx, evens, max_v, min_v,
           (int)sub.size(), sub_sum,
           opt_res,
           sv_sw, sv_ew, mid_eq, sv_cmp,
           up_val, g_dtors,
           cl, g, l);
    return 0;
}
