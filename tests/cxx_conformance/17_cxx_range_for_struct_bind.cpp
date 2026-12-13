// C++11 Range-based `for` (raw array + custom `.begin()/.end()`) & C++17 Structured Bindings
extern "C" int printf(const char *fmt, ...);

struct MiniVec {
    int buf[4];
    int n;
    MiniVec() : n(0) {}
    void push(int v) { buf[n++] = v; }
    int *begin() { return buf; }
    int *end() { return buf + n; }
};

struct Triple {
    int a;
    int b;
    int c;
};

Triple make_triple(int x) {
    Triple t;
    t.a = x;
    t.b = x * 2;
    t.c = x * 3;
    return t;
}

int main() {
    int arr[4] = {1, 2, 3, 4};
    for (auto &v : arr) {
        v *= 10;
    }
    int s1 = 0;
    for (int v : arr) {
        s1 += v;
    }

    MiniVec mv;
    mv.push(5);
    mv.push(15);
    mv.push(25);
    int s2 = 0;
    for (auto x : mv) {
        s2 += x;
    }

    auto [p, q, r] = make_triple(7);
    Triple t2 = make_triple(3);
    auto &[x, y, z] = t2;
    y += 100;

    printf("rfsb:%d,%d;%d,%d,%d;%d\n", s1, s2, p, q, r, t2.b);
    return 0;
}
