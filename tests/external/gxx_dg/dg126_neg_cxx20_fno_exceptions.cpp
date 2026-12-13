// anvil-dg: compile-fail std=c++20 extra=-fno-exceptions err=E_CXX_NO_EXCEPTIONS
int main() { try { throw 1; } catch (...) {} return 0; }
