// Cross-Frame RAII Destructor Unwinding on `throw` (incl. throwing through virtual method call!)
extern "C" int printf(const char *fmt, ...);

static int g_events[32];
static int g_cnt = 0;

static void record(int v) {
    if (g_cnt < 32) g_events[g_cnt++] = v;
}

struct TraceGuard {
    int id;
    TraceGuard(int i) : id(i) { record(i); }
    ~TraceGuard() { record(-id); }
};

struct Worker {
    virtual ~Worker() {}
    virtual int run(int x) = 0;
};

struct FaultyWorker : public Worker {
    int run(int x) override {
        TraceGuard g_inner(3);
        if (x < 0) {
            throw 77;
        }
        return x * 2;
    }
};

int middle_frame(Worker *w, int x) {
    TraceGuard g_mid(2);
    return w->run(x);
}

int main() {
    FaultyWorker fw;
    Worker *wp = &fw;
    int caught = 0;
    {
        TraceGuard g_outer(1);
        try {
            TraceGuard g_try(10);
            middle_frame(wp, -5);
            record(999); // unreachable
        } catch (int code) {
            caught = code;
        }
    }
    printf("unwind:%d;", caught);
    for (int i = 0; i < g_cnt; i++) {
        if (i > 0) printf(",");
        printf("%d", g_events[i]);
    }
    printf("\n");
    return 0;
}
