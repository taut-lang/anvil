// anvil-dg: compile-fail std=c++20 extra=-fno-coroutines err=E_CXX20
void f() { co_return; }
