namespace a::b {
inline int g = 1;
template<typename T>
struct Box {
    T v;
    Box(T x) : v(x) {}
};
}

int main() {
    a::b::Box b(10);
    return b.v + a::b::g;
}
