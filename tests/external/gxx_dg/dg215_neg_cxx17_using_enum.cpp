// carve-dg: compile-fail std=c++17 err=E_CXX20_USING_ENUM
enum class E { A };
int main() { using enum E; return (int)A; }
