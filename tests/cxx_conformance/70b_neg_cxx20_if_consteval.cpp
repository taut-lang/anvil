constexpr int f(int x) {
    if consteval { return x + 1; } else { return x + 2; }
}
int main(void) { return f(1); }
