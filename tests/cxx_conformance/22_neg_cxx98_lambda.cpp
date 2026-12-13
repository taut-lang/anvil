// Negative control: `-std=c++98` MUST reject lambda expressions (`E_CXX11_LAMBDA`)
int main() {
    return [](int x) { return x + 1; }(5);
}
