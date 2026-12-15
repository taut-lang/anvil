// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
struct Member {
    int id;
    Member(int i, bool fail = false) : id(i) {
        std::printf("+M%d ", id);
        if (fail) throw id;
    }
    ~Member() { std::printf("-M%d ", id); }
};
struct Base {
    Base() { std::printf("+B "); }
    ~Base() { std::printf("-B "); }
};
struct Derived : Base {
    Member m1;
    Member m2;
    Member m3;
    Derived() : m1(1), m2(2), m3(3, true) { std::printf("+D "); }
    ~Derived() { std::printf("-D "); }
};
int main() {
    try {
        Derived d;
    } catch (int e) {
        std::printf("caught:%d\n", e);
    }
    return 0;
}
