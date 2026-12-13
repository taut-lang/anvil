// carve-dg: compile-fail std=c++14 err=structured
struct P { int a, b; };
int main() { P p{1, 2}; auto [x, y] = p; return x + y; }
