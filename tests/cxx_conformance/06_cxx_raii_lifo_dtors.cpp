// C++ Deterministic LIFO RAII Destructors: nested blocks, early return, break/continue, members & bases
extern "C" int printf(const char *fmt, ...);

static int g_log[32];
static int g_n = 0;

static void push_log(int code) {
    if (g_n < 32) g_log[g_n++] = code;
}

struct Guard {
    int id;
    Guard(int i) : id(i) { push_log(i); }
    ~Guard() { push_log(-id); }
};

struct MemberBase {
    Guard bg;
    MemberBase() : bg(10) {}
    ~MemberBase() { push_log(-100); }
};

struct DerivedObj : public MemberBase {
    Guard m1;
    Guard m2;
    DerivedObj() : m1(20), m2(30) {}
    ~DerivedObj() { push_log(-200); }
};

int early_ret_fn(int x) {
    Guard a(1);
    {
        Guard b(2);
        if (x > 0) {
            Guard c(3);
            return x + 10;
        }
    }
    return 0;
}

void loop_break_fn() {
    for (int i = 0; i < 3; i++) {
        Guard g(40 + i);
        if (i == 0) continue;
        if (i == 1) break;
    }
}

int main() {
    int rv = early_ret_fn(5);
    loop_break_fn();
    {
        DerivedObj d;
    }
    printf("raii:%d;", rv);
    for (int i = 0; i < g_n; i++) {
        if (i > 0) printf(",");
        printf("%d", g_log[i]);
    }
    printf("\n");
    return 0;
}
