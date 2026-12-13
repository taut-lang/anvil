int main(void) {
    auto f = [](this auto&& self, int n) -> int { return n <= 0 ? 0 : self(n - 1); };
    return f(2);
}
