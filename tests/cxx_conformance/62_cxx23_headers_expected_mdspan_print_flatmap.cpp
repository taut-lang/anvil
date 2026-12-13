#include <expected>
#include <mdspan>
#include <flat_map>
#include <print>
#include <stacktrace>

std::expected<int, int> safe_div(int a, int b) {
    if (b == 0) return std::unexpected<int>(-1);
    return a / b;
}

int main(void) {
    auto ok = safe_div(42, 6)
        .transform([](int v) { return v * 3; })
        .and_then([](int v) { return safe_div(v + 9, 3); });
    auto bad = safe_div(42, 0)
        .transform([](int v) { return v + 1; })
        .or_else([](int e) { return std::expected<int, int>(e * -10); });

    int buf[12] = {0};
    std::mdspan<int, std::dextents<size_t, 2>> mat(buf, 3, 4);
    for (size_t r = 0; r < mat.extent(0); ++r) {
        for (size_t c = 0; c < mat.extent(1); ++c) {
            mat[r, c] = (int)(r * 10 + c);
        }
    }
    int md_sum = mat[0, 3] + mat[1, 2] + mat[2, 1];

    std::flat_map<int, int> fm;
    fm[30] = 300;
    fm[10] = 100;
    fm[20] = 200;
    fm[20] = 250;
    int fm_ok = (fm.size() == 3 && fm.key_at(0) == 10 && fm.key_at(1) == 20 && fm.key_at(2) == 30 && fm[20] == 250) ? 1 : 0;

    auto st = std::stacktrace::current();
    std::println("c23lib:{},{},{},{},{}", ok.value_or(-9), bad.value_or(-9), md_sum, fm_ok, (int)(st.size() > 0));
    return 0;
}
