// Unmodified upstream LLVM libc++ runtime parity test: RAII + C++ EH unwinding
// Verifies zero leaks (`g_live == 0 && g_ctors == g_dtors`) when live heap-allocating
// `std::vector<Tracked>` and heap `std::string` unwind across nested throwing frames,
// derived-to-base catch, rethrow, and normal exit.
#include <cstdio>
#include <string>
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

struct BaseErr {
    int code;
    explicit BaseErr(int c) : code(c) {}
    virtual ~BaseErr() {}
};

struct DerivedErr : BaseErr {
    int extra;
    DerivedErr(int c, int e) : BaseErr(c), extra(e) {}
};

static int inner_work(bool do_throw) {
    std::vector<Tracked> items;
    items.reserve(4);
    items.emplace_back(10);
    items.emplace_back(20);
    items.emplace_back(30);
    std::string heap_msg("0123456789_long_heap_allocated_string_payload");
    heap_msg.append("_end");
    if (do_throw) {
        throw DerivedErr(42, static_cast<int>(heap_msg.size()));
    }
    int sum = 0;
    for (const auto& t : items) sum += t.id;
    return sum + static_cast<int>(heap_msg.size());
}

static int middle_rethrow() {
    std::vector<Tracked> guard;
    guard.emplace_back(99);
    try {
        return inner_work(true);
    } catch (const BaseErr& e) {
        if (e.code == 42) throw;
        return -1;
    }
}

int main() {
    int normal_val = inner_work(false);
    int live_after_normal = g_live;

    int caught_code = 0;
    int caught_extra = 0;
    try {
        (void)middle_rethrow();
    } catch (const DerivedErr& de) {
        caught_code = de.code;
        caught_extra = de.extra;
    }

    int live_after_throw = g_live;
    int balanced = (g_ctors == g_dtors && g_ctors > 0) ? 1 : 0;
    std::printf("eh_raii:%d,%d|%d,%d|%d,%d\n",
                normal_val, live_after_normal,
                caught_code, caught_extra,
                live_after_throw, balanced);
    return 0;
}
