// Negative control: `-std=c++11` MUST reject C++17 fold expressions (`E_CXX17_FOLD_EXPR`)
template<typename... Args>
int sum_f(Args... args) {
    return (... + args);
}
int main() { return sum_f(1, 2, 3); }
