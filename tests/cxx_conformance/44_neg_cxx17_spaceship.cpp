struct S {
    int x;
    auto operator<=>(const S&) const = default;
};

int main() {
    S a{1}, b{2};
    return (a <=> b) < 0 ? 0 : 1;
}
