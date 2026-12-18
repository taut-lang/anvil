// Unmodified upstream LLVM libc++ multi-TU linkage test (TU A)
// Compiled separately with `-c` and linked against `libcxx_multitu_b.cpp`.
#include <span>
#include <string>
#include <vector>

int libcxx_tu_accumulate(const std::vector<int>& v, std::string& out_label, std::span<const int> extra) {
    int total = 0;
    for (int x : v) total += x;
    for (std::size_t i = 0; i < extra.size(); ++i) total += extra[i];
    out_label.append("_linked_across_multi_tu_boundary");
    return total;
}
