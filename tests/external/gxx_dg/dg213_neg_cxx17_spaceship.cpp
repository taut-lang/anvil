// carve-dg: compile-fail std=c++17 err=E_CXX20_SPACESHIP
struct A { int x; int operator<=>(const A& o) const { return x - o.x; } };
int main() { return 0; }
