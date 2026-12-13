// Function Templates (deduction + explicit specialization), Class Templates (`N = 4`), Member Templates, Alias Templates
extern "C" int printf(const char *fmt, ...);

template<typename T>
T max_of(T a, T b) {
    return a > b ? a : b;
}

template<>
int max_of<int>(int a, int b) {
    return (a > b ? a : b) + 1000;
}

template<typename T, int N = 4>
struct FixedArr {
    T data[N];
    int count() const { return N; }
    T sum() const {
        T s = 0;
        for (int i = 0; i < N; i++) s += data[i];
        return s;
    }
    template<typename U>
    U scaled_sum(U factor) const {
        return (U)sum() * factor;
    }
};

template<typename T>
using PtrTo = T *;

int main() {
    int m1 = max_of(3, 9);
    double m2 = max_of(1.5, 4.25);
    int m3 = max_of<long>(10, 25);

    FixedArr<int> fa;
    fa.data[0] = 1; fa.data[1] = 2; fa.data[2] = 3; fa.data[3] = 4;
    FixedArr<int, 2> fb;
    fb.data[0] = 10; fb.data[1] = 20;

    int x = 77;
    PtrTo<int> px = &x;
    double sc = fa.scaled_sum<double>(2.5);
    printf("tpl:%d,%.2f,%d;%d,%d,%d,%.1f,%d\n",
           m1, m2, m3, fa.count(), fa.sum(), fb.sum(), sc, *px);
    return 0;
}
