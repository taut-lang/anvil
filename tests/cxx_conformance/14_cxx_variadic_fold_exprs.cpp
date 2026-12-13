// Variadic Templates (`typename... Args`, `sizeof...`, Recursive Pack) & C++17 Fold Expressions
extern "C" int printf(const char *fmt, ...);

template<typename T>
T rec_sum(T v) {
    return v;
}

template<typename T, typename... Rest>
T rec_sum(T first, Rest... rest) {
    return first + rec_sum(rest...);
}

template<typename... Args>
int fold_left_add(Args... args) {
    return (... + args);
}

template<typename... Args>
int fold_right_sub(Args... args) {
    return (args - ...);
}

template<typename... Args>
int fold_bin_init(Args... args) {
    return (100 + ... + args);
}

template<typename... Args>
int count_pack(Args... args) {
    return (int)sizeof...(Args);
}

int main() {
    int r1 = rec_sum(1, 2, 3, 4, 5);
    int r2 = fold_left_add(10, 20, 30);
    int r3 = fold_right_sub(10, 3, 1); // 10 - (3 - 1) = 8
    int r4 = fold_bin_init(5, 6, 7);   // 100 + 5 + 6 + 7 = 118
    int r5 = count_pack(1, 2, 3, 4);
    int r6 = count_pack();
    printf("vfold:%d,%d,%d,%d,%d,%d\n", r1, r2, r3, r4, r5, r6);
    return 0;
}
