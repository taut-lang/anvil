// Unmodified upstream LLVM libc++ runtime parity test: `std::vector<T>`
// Exercises heap allocation, push_back/emplace_back, reserve/resize, copy & move
// ctors/assignment, range-for iteration, nested `vector<vector<int>>`, and RAII
// element lifetime balance (zero leaks).
#include <cstdio>
#include <utility>
#include <vector>

static int g_live = 0;
static int g_ctors = 0;
static int g_dtors = 0;

struct Tracked {
    int id;
    Tracked(int v = 0) : id(v) { ++g_live; ++g_ctors; }
    Tracked(const Tracked& o) : id(o.id) { ++g_live; ++g_ctors; }
    Tracked(Tracked&& o) noexcept : id(o.id) { o.id = -1; ++g_live; ++g_ctors; }
    Tracked& operator=(const Tracked& o) { id = o.id; return *this; }
    Tracked& operator=(Tracked&& o) noexcept { id = o.id; o.id = -1; return *this; }
    ~Tracked() { --g_live; ++g_dtors; }
};

int main() {
    std::vector<int> v;
    v.reserve(8);
    for (int i = 1; i <= 5; ++i) v.push_back(i * 10);
    v.emplace_back(60);
    v.resize(8, 7);
    int sum = 0;
    for (int x : v) sum += x;

    std::vector<int> v2(v);
    std::vector<int> v3;
    v3 = v2;
    std::vector<int> v4(std::move(v2));
    std::vector<int> v5;
    v5 = std::move(v3);

    std::vector<std::vector<int>> mat;
    for (int r = 0; r < 3; ++r) {
        std::vector<int> row;
        for (int c = 0; c < 4; ++c) row.push_back(r * 10 + c);
        mat.push_back(std::move(row));
    }
    int msum = 0;
    for (const auto& row : mat) {
        for (int x : row) msum += x;
    }

    int tsum = 0;
    {
        std::vector<Tracked> tv;
        tv.emplace_back(3);
        tv.push_back(Tracked(4));
        tv.emplace_back(5);
        std::vector<Tracked> tv2 = tv;
        for (const auto& t : tv2) tsum += t.id;
    }

    std::printf("vec:%zu,%d|%zu,%zu,%zu|%d|%d,%d,%d\n",
                v.size(), sum, v4.size(), v5.size(), v2.size(),
                msum, tsum, g_live, g_ctors == g_dtors ? 1 : 0);
    return 0;
}
