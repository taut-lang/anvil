// carve-dg: compile-fail std=c++98 err=nullptr
int main() { int* p = nullptr; return p != 0; }
