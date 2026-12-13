// anvil-dg: compile-fail std=c++17 err=E_PARSE_EXPR
int main() { int a = 1, b = 2; return (a <=> b) == 0; }
