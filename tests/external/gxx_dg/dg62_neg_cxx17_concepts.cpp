// anvil-dg: compile-fail std=c++17 err=E_CXX20_CONCEPT
template<typename T> concept C = true;
int main(void) { return 0; }
