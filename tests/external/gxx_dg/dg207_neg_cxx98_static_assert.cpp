// carve-dg: compile-fail std=c++98 err=static_assert
static_assert(1 == 1, "c++11");
int main() { return 0; }
