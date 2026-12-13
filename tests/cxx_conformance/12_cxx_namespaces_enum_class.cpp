// C++17 Nested Namespaces (`a::b`), Inline Namespace, `using namespace`, `using` Alias, `enum class`
extern "C" int printf(const char *fmt, ...);

namespace outer::inner {
    inline namespace v1 {
        int magic(int x) { return x * 3 + 1; }
    }
    using Num = long long;
    enum class Color : unsigned char {
        Red = 1,
        Green = 2,
        Blue = 5
    };
}

extern "C" int c_helper(int a, int b) {
    return a * 10 + b;
}

int main() {
    using namespace outer::inner;
    Num n = magic(10);
    Color c = Color::Blue;
    int r = outer::inner::v1::magic(4);
    printf("ns:%lld,%d,%d,%d,%d\n",
           n, (int)c, (int)sizeof(Color), r, c_helper(2, 7));
    return 0;
}
