constinit int g_c20 = 42;

struct Pair {
    int a;
    int b;
};

int main() {
    Pair p = { .a = 1, .b = 2 };
    return p.a + p.b + g_c20;
}
