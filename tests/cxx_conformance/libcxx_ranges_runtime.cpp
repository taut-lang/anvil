// Unmodified upstream LLVM libc++ runtime parity test: `<ranges>` view pipelines & algorithms
// Exercises `std::views::filter | std::views::transform | std::views::take`,
// `std::ranges::sort`, and `std::ranges::find_if` with member-pointer projections.
#include <algorithm>
#include <array>
#include <cstdio>
#include <ranges>

struct Item {
    int key;
    int val;
};

int main() {
    std::array<int, 8> data = {1, 2, 3, 4, 5, 6, 7, 8};
    auto pipe = data
        | std::views::filter([](int x) { return x % 2 == 0; })
        | std::views::transform([](int x) { return x * x; })
        | std::views::take(3);
    int psum = 0;
    int pcnt = 0;
    for (int v : pipe) {
        psum += v;
        ++pcnt;
    }

    std::array<Item, 4> items = {{{30, 1}, {10, 2}, {40, 3}, {20, 4}}};
    std::ranges::sort(items, {}, &Item::key);
    auto it = std::ranges::find_if(items, [](int k) { return k == 20; }, &Item::key);
    int found_val = (it != items.end()) ? it->val : -1;

    std::printf("ranges:%d,%d|%d,%d,%d,%d|%d\n",
                pcnt, psum,
                items[0].key, items[1].key, items[2].key, items[3].key,
                found_val);
    return 0;
}
