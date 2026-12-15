// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
struct Guard {
    int id;
    Guard(int i) : id(i) { std::printf("+%d ", id); }
    ~Guard() { std::printf("-%d ", id); }
};
static int take(const Guard& g) { std::printf("use(%d) ", g.id); return g.id; }
int main() {
    for (int i = 0; i < 4; ++i) {
        Guard g(i);
        if (i == 1) continue;
        if (i == 2) break;
        std::printf(". ");
    }
    {
        Guard g1(10);
        {
            Guard g2(20);
            goto done;
        }
    }
done:
    {
        const Guard& r = Guard(30);
        int k = take(Guard(40));
        std::printf("after(%d,%d) ", r.id, k);
    }
    std::printf("end\n");
    return 0;
}
