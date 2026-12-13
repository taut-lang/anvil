// Negative control: calling a `= delete` function MUST fail (`E_CXX_DELETED_FN`)
int forbidden(int x) = delete;
int main() {
    return forbidden(42);
}
