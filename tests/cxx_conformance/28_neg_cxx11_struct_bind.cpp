// Negative control: `-std=c++11` MUST reject C++17 structured bindings (`E_CXX17_STRUCT_BIND`)
struct P { int a; int b; };
int main() {
    P p = {1, 2};
    auto [x, y] = p;
    return x + y;
}
