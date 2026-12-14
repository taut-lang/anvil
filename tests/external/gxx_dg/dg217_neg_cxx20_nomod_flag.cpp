// carve-dg: compile-fail std=c++20 extra=-fno-modules err=modules
export module badmod;
int main() { return 0; }
