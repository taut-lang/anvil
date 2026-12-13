// 04_neg_no_rtti.cpp — MUST FAIL under `carve++ -std=c++20 -fno-rtti`
int main() {
    int x = 1;
    void *p = (void *)&typeid(x);
    return p != nullptr ? 0 : 1;
}
