// Unmodified upstream LLVM libc++ multi-TU linkage test (TU B / main)
// Compiled separately with `-c` and linked against `libcxx_multitu_a.cpp`.
#include <cstdio>
#include <span>
#include <string>
#include <vector>

int libcxx_tu_accumulate(const std::vector<int>& v, std::string& out_label, std::span<const int> extra);

int main() {
    std::vector<int> v;
    for (int i = 1; i <= 5; ++i) v.push_back(i * 10);
    std::string label("carve");
    int extra_arr[3] = {7, 8, 9};
    int sum = libcxx_tu_accumulate(v, label, std::span<const int>(extra_arr));
    std::printf("multitu:%d|%s(%zu)\n", sum, label.c_str(), label.size());
    return 0;
}
