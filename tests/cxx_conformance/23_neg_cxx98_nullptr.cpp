// Negative control: `-std=c++98` MUST reject `nullptr`
int main() {
    int *p = nullptr;
    return p ? 1 : 0;
}
