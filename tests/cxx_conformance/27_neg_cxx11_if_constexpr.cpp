// Negative control: `-std=c++11` MUST reject C++17 `if constexpr` (`E_CXX17_IF_CONSTEXPR`)
int main() {
    if constexpr (sizeof(int) == 4) return 1;
    return 0;
}
