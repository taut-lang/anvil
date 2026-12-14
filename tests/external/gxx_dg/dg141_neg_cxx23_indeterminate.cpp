// carve-dg: compile-fail std=c++23 err=E_CXX26_INDETERMINATE
int main() {
    int x [[indeterminate]];
    x = 5;
    return x;
}
