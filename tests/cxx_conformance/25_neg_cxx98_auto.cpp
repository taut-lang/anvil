// Negative control: `-std=c++98` MUST reject `auto` type deduction (`E_CXX11_AUTO`)
int main() {
    auto x = 42;
    return x;
}
