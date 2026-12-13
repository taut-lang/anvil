// Negative control: `-std=c++98` MUST reject rvalue references `&&` (`E_CXX11_RVALUE_REF`)
int take(int &&x) { return x; }
int main() { return take(5); }
