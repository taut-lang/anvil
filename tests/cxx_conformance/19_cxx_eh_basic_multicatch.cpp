// Native Itanium Zero-Cost C++ Exceptions via Kova Wave 10 LSDA:
// Multi-clause `catch(int)`, `catch(const Base&)` matching `Derived`, `catch(...)`, `throw;` rethrow, nested `try`
extern "C" int printf(const char *fmt, ...);

struct ErrBase {
    int code;
    ErrBase(int c) : code(c) {}
    virtual ~ErrBase() {}
    virtual int weight() const { return code; }
};

struct ErrDerived : public ErrBase {
    int extra;
    ErrDerived(int c, int e) : ErrBase(c), extra(e) {}
    int weight() const override { return code * 10 + extra; }
};

void throw_kind(int k) {
    if (k == 1) throw 42;
    if (k == 2) throw ErrDerived(7, 3);
    if (k == 3) throw 3.5;
}

int dispatch_try(int k) {
    try {
        throw_kind(k);
        return 0;
    } catch (int x) {
        return 100 + x;
    } catch (const ErrBase &e) {
        return 200 + e.weight();
    } catch (...) {
        return 999;
    }
}

int nested_rethrow() {
    int seen_inner = 0;
    try {
        try {
            throw_kind(2);
        } catch (const ErrBase &e) {
            seen_inner = e.code;
            throw;
        }
    } catch (const ErrBase &e2) {
        return seen_inner * 100 + e2.weight();
    }
    return -1;
}

int main() {
    int r0 = dispatch_try(0);
    int r1 = dispatch_try(1);
    int r2 = dispatch_try(2);
    int r3 = dispatch_try(3);
    int r4 = nested_rethrow();
    printf("eh:%d,%d,%d,%d,%d\n", r0, r1, r2, r3, r4);
    return 0;
}
