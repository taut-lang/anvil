// carve-dg: compile-fail std=c++14 err=E_CXX17_FOLD_EXPR
template <typename... Ts> int s(Ts... xs) { return (xs + ...); }
int main() { return s(1, 2); }
