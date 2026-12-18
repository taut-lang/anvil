// Unmodified upstream LLVM libc++ runtime parity test: dynamic-extent `std::span<T>`
// Exercises constructors from C-array, (ptr, count), `std::vector<int>`, converting
// `span<int>` -> `span<const int>`, plus `subspan`, `first`, and `last`.
#include <cstdio>
#include <span>
#include <vector>

int sum_span(std::span<const int> sp) {
    int s = 0;
    for (std::size_t i = 0; i < sp.size(); ++i) s += sp[i];
    return s;
}

int main() {
    int arr[6] = {1, 2, 3, 4, 5, 6};
    std::span<int> sp_arr(arr);
    std::span<int> sp_ptr(arr + 1, 4);
    std::span<int> sp_sub = sp_arr.subspan(2, 3);
    std::span<int> sp_first = sp_arr.first(2);
    std::span<int> sp_last = sp_arr.last(2);

    std::vector<int> vec;
    for (int i = 10; i <= 50; i += 10) vec.push_back(i);
    std::span<int> sp_vec(vec);

    std::printf("span:%zu,%d|%zu,%d|%zu,%d|%zu,%d|%zu,%d|%zu,%d\n",
                sp_arr.size(), sum_span(sp_arr),
                sp_ptr.size(), sum_span(sp_ptr),
                sp_sub.size(), sum_span(sp_sub),
                sp_first.size(), sum_span(sp_first),
                sp_last.size(), sum_span(sp_last),
                sp_vec.size(), sum_span(sp_vec));
    return 0;
}
