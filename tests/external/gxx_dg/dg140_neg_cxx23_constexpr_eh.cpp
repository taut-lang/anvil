// carve-dg: compile-fail std=c++23 err=E_CXX26_CONSTEXPR_EH
constexpr int fail_ce(int x) {
    try {
        if (x == 0) throw 1;
        return x;
    } catch (int e) {
        return e;
    }
}
static_assert(fail_ce(0) == 1);
int main() { return 0; }
