// Strict ISO C++98 positive conformance (`-std=c++98`): classes, virtuals, templates, overloading
extern "C" int printf(const char *fmt, ...);

template<typename T>
T add_t(T a, T b) {
    return a + b;
}

class Animal {
public:
    virtual int legs() const { return 0; }
};

class Dog : public Animal {
public:
    virtual int legs() const { return 4; }
};

int main() {
    Dog d;
    Animal *ap = &d;
    int is98 = (__cplusplus == 199711L) ? 1 : 0;
    printf("cxx98:%d,%d,%d\n", is98, ap->legs(), add_t(15, 27));
    return 0;
}
