#include <meta>
struct S { int x; };
int main(void) { auto r = ^^S; return (int)std::meta::size_of(r); }
