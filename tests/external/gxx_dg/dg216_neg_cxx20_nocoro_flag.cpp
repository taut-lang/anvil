// carve-dg: compile-fail std=c++20 extra=-fno-coroutines err=coroutines
int f() { co_return 1; }
int main() { return 0; }
