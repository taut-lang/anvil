// anvil-dg: compile-fail std=c++98 err=lambda
int main() { auto f = [](int x) { return x; }; return f(1); }
