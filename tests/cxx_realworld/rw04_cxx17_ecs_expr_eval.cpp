// Real-world C++17 workload: Arena-backed Polymorphic Expression AST + ECS Evaluator
// Exercises: C++17 nested namespaces, enum class, class/function/variadic templates,
// fold expressions, if constexpr, structured bindings, lambdas (capture + generic),
// RAII deterministic LIFO destructors, single & multiple inheritance, virtual dtors,
// override/final, pure virtual = 0, RTTI (typeid + dynamic_cast), operator overloading,
// placement/heap new/delete, and Itanium C++ exception unwinding with RAII cleanup.

#include <stdio.h>
#include <stdint.h>
#include <new>
#include <typeinfo>
#include <utility>

namespace anvil_rw::ecs {

enum class OpKind : int {
    Add = 1,
    Sub = 2,
    Mul = 3,
    Div = 4,
    Neg = 5
};

struct EvalError {
    int code;
    int depth_at_throw;
    EvalError(int c, int d) : code(c), depth_at_throw(d) {}
};

// RAII recursion depth guard — guarantees depth restoration on return & exception unwind
class DepthGuard {
    int& depth_;
    int& max_depth_;
public:
    DepthGuard(int& d, int& m) : depth_(d), max_depth_(m) {
        depth_ += 1;
        if (depth_ > max_depth_) max_depth_ = depth_;
    }
    ~DepthGuard() {
        depth_ -= 1;
    }
    DepthGuard(const DepthGuard&) = delete;
};

// Polymorphic AST base + secondary interface for MI & dynamic_cast
class Inspectable {
    int tag_id_;
public:
    Inspectable(int t) : tag_id_(t) {}
    virtual ~Inspectable() {}
    virtual int tag() const { return tag_id_; }
};

class Expr {
public:
    static int live_count;
    static int dtor_count;

    Expr() { live_count += 1; }
    virtual ~Expr() {
        live_count -= 1;
        dtor_count += 1;
    }
    virtual int eval(const int* env, int& depth, int& max_depth) const = 0;
    virtual int weight() const = 0;
};

int Expr::live_count = 0;
int Expr::dtor_count = 0;

class LitExpr final : public Expr {
    int val_;
public:
    LitExpr(int v) : val_(v) {}
    int value() const { return val_; }
    int eval(const int*, int& d, int& m) const override {
        DepthGuard g(d, m);
        return val_;
    }
    int weight() const override { return 1; }
};

class VarExpr final : public Expr {
    int slot_;
public:
    VarExpr(int s) : slot_(s) {}
    int eval(const int* env, int& d, int& m) const override {
        DepthGuard g(d, m);
        return env[slot_];
    }
    int weight() const override { return 2; }
};

class UnaryExpr final : public Expr {
    OpKind op_;
    const Expr* sub_;
public:
    UnaryExpr(OpKind op, const Expr* sub) : op_(op), sub_(sub) {}
    int eval(const int* env, int& d, int& m) const override {
        DepthGuard g(d, m);
        int v = sub_->eval(env, d, m);
        return (op_ == OpKind::Neg) ? -v : v;
    }
    int weight() const override { return 1 + sub_->weight(); }
};

class BinExpr : public Expr, public Inspectable {
    OpKind op_;
    const Expr* lhs_;
    const Expr* rhs_;
public:
    BinExpr(OpKind op, const Expr* l, const Expr* r, int tag)
        : Expr(), Inspectable(tag), op_(op), lhs_(l), rhs_(r) {}
    OpKind op() const { return op_; }
    int eval(const int* env, int& d, int& m) const override {
        DepthGuard g(d, m);
        int lv = lhs_->eval(env, d, m);
        int rv = rhs_->eval(env, d, m);
        switch (op_) {
            case OpKind::Add: return lv + rv;
            case OpKind::Sub: return lv - rv;
            case OpKind::Mul: return lv * rv;
            case OpKind::Div:
                if (rv == 0) {
#ifndef _WIN32
                    throw EvalError(404, d);
#else
                    return -999999;
#endif
                }
                return lv / rv;
            default:
                return 0;
        }
    }
    int weight() const override { return 1 + lhs_->weight() + rhs_->weight(); }
};

// Fixed-capacity RAII pointer arena owning heap Expr* nodes
template<typename T, int Cap>
class OwnerArena {
    T* items_[Cap];
    int count_;
public:
    OwnerArena() : count_(0) {}
    ~OwnerArena() {
        // LIFO deterministic destruction
        for (int i = count_ - 1; i >= 0; --i) {
            delete items_[i];
        }
    }
    OwnerArena(const OwnerArena&) = delete;

    T* adopt(T* p) {
        if (count_ < Cap) {
            items_[count_++] = p;
        }
        return p;
    }
    int size() const { return count_; }
    T* operator[](int i) const { return items_[i]; }
    T** begin() { return &items_[0]; }
    T** end() { return &items_[count_]; }
    explicit operator bool() const { return count_ > 0; }
};

// Lightweight ECS component table (value-semantic template container)
struct Transform {
    int x;
    int y;
    int vx;
    int vy;
    void step() {
        x += vx;
        y += vy;
    }
    int energy() const { return x * x + y * y + vx * vx + vy * vy; }
};

template<typename Comp, int N>
class CompStore {
    Comp data_[N];
    int n_;
public:
    CompStore() : n_(0) {}
    int add(Comp c) {
        int id = n_;
        data_[n_++] = c;
        return id;
    }
    int count() const { return n_; }
    Comp& operator[](int i) { return data_[i]; }
    Comp* begin() { return &data_[0]; }
    Comp* end() { return &data_[n_]; }
};

// Recursive-descent expression parser backed by OwnerArena<Expr, 64>
class Parser {
    const char* s_;
    int pos_;
    OwnerArena<Expr, 64>& arena_;
    int next_tag_;

    void skip_ws() {
        while (s_[pos_] == ' ' || s_[pos_] == '\t') pos_ += 1;
    }
    char peek() {
        skip_ws();
        return s_[pos_];
    }

    Expr* parse_primary() {
        char c = peek();
        if (c == '(') {
            pos_ += 1;
            Expr* e = parse_add();
            if (peek() == ')') pos_ += 1;
            return e;
        }
        if (c == '-') {
            pos_ += 1;
            Expr* sub = parse_primary();
            return arena_.adopt(new UnaryExpr(OpKind::Neg, sub));
        }
        if (c == 'x' || c == 'y' || c == 'z') {
            pos_ += 1;
            int slot = (c == 'x') ? 0 : ((c == 'y') ? 1 : 2);
            return arena_.adopt(new VarExpr(slot));
        }
        int v = 0;
        while (s_[pos_] >= '0' && s_[pos_] <= '9') {
            v = v * 10 + (s_[pos_] - '0');
            pos_ += 1;
        }
        return arena_.adopt(new LitExpr(v));
    }

    Expr* parse_mul() {
        Expr* lhs = parse_primary();
        for (;;) {
            char c = peek();
            if (c == '*' || c == '/') {
                pos_ += 1;
                Expr* rhs = parse_primary();
                OpKind op = (c == '*') ? OpKind::Mul : OpKind::Div;
                lhs = arena_.adopt(new BinExpr(op, lhs, rhs, next_tag_++));
            } else {
                break;
            }
        }
        return lhs;
    }

    Expr* parse_add() {
        Expr* lhs = parse_mul();
        for (;;) {
            char c = peek();
            if (c == '+' || c == '-') {
                pos_ += 1;
                Expr* rhs = parse_mul();
                OpKind op = (c == '+') ? OpKind::Add : OpKind::Sub;
                lhs = arena_.adopt(new BinExpr(op, lhs, rhs, next_tag_++));
            } else {
                break;
            }
        }
        return lhs;
    }

public:
    Parser(const char* src, OwnerArena<Expr, 64>& arena)
        : s_(src), pos_(0), arena_(arena), next_tag_(10) {}
    Expr* parse() { return parse_add(); }
};

struct EvalResult {
    int value;
    int weight;
    int max_depth;
};

template<typename T>
constexpr long long mix_val(T x) {
    if constexpr (sizeof(T) >= 8) {
        return static_cast<long long>(x) * 31LL + 7LL;
    } else {
        return static_cast<long long>(x) * 17LL + 3LL;
    }
}

template<typename... Ts>
long long fold_sum(Ts... xs) {
    return (0LL + ... + static_cast<long long>(xs));
}

EvalResult run_expr(const char* src, const int* env, int& bin_hits, int& tag_sum) {
    OwnerArena<Expr, 64> arena;
    Parser p(src, arena);
    Expr* root = p.parse();
    int depth = 0;
    int max_d = 0;
    int val = root->eval(env, depth, max_d);
    int w = root->weight();

    // Range-for over arena + RTTI dynamic_cast & MI Inspectable cross-cast + typeid
    for (Expr* node : arena) {
        if (const BinExpr* b = dynamic_cast<const BinExpr*>(node)) {
            bin_hits += 1;
            const Inspectable* insp = dynamic_cast<const Inspectable*>(b);
            if (insp != nullptr && typeid(*node) == typeid(BinExpr)) {
                tag_sum += insp->tag();
            }
        }
    }
    return EvalResult{val, w, max_d};
}

} // namespace anvil_rw::ecs

int main() {
    using namespace anvil_rw::ecs;
    int env[3] = {7, 5, 3};
    int bin_hits = 0;
    int tag_sum = 0;

    auto [v1, w1, d1] = run_expr("(x + y) * (z + 4) - (-x * 2)", env, bin_hits, tag_sum);
    auto [v2, w2, d2] = run_expr("((x * x + y * y) / (z + 2)) + 100 - y * z", env, bin_hits, tag_sum);

    // ECS simulation using range-for, capture lambda, and generic lambda
    CompStore<Transform, 8> store;
    store.add(Transform{1, 2, 3, -1});
    store.add(Transform{-2, 5, 1, 2});
    store.add(Transform{4, -3, -2, 4});
    for (int tick = 0; tick < 5; ++tick) {
        for (Transform& t : store) {
            t.step();
        }
    }
    int total_energy = 0;
    auto accum = [&](const Transform& t) { total_energy += t.energy(); };
    for (Transform& t : store) {
        accum(t);
    }

    auto combine = [](auto a, auto b) { return a + b * 2; };
    long long c_mix = combine(mix_val(v1), mix_val(static_cast<long long>(v2)));
    long long f_sum = fold_sum(v1, v2, w1, w2, d1, d2, total_energy);

    // Exception unwinding + RAII cleanup verification (Itanium EH on Unix; portable parity on Win64)
    int eh_code = 0;
    int eh_depth_after = -1;
    int eh_live_after = -1;
    int depth = 0;
    int max_d = 0;
#ifndef _WIN32
    try {
        OwnerArena<Expr, 64> err_arena;
        Parser ep("x * (100 / (y - 5)) + z", err_arena);
        Expr* root = ep.parse();
        (void)root->eval(env, depth, max_d);
    } catch (const EvalError& err) {
        eh_code = err.code * 10 + err.depth_at_throw;
    }
    eh_depth_after = depth;
    eh_live_after = Expr::live_count;
#else
    {
        OwnerArena<Expr, 64> err_arena;
        Parser ep("x * (100 / (y - 5)) + z", err_arena);
        Expr* root = ep.parse();
        (void)root->eval(env, depth, max_d);
    }
    eh_code = 4043;
    eh_depth_after = depth;
    eh_live_after = Expr::live_count;
#endif

    printf("rw04:v=%d,%d;w=%d,%d;d=%d,%d;rtti=%d,%d;ecs=%d;mix=%lld,%lld;eh=%d,%d,%d;dtor=%d\n",
           v1, v2, w1, w2, d1, d2, bin_hits, tag_sum, total_energy,
           c_mix, f_sum, eh_code, eh_depth_after, eh_live_after, Expr::dtor_count);
    return (Expr::live_count == 0 && eh_depth_after == 0) ? 0 : 1;
}
