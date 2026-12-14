// carve-dg: compile-fail std=c++20 extra=-fno-rtti err=RTTI
#include <typeinfo>
int main() { return typeid(int).name() != 0; }
