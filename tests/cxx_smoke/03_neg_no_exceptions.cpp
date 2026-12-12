// 03_neg_no_exceptions.cpp — MUST FAIL under `anvil++ -std=c++20 -fno-exceptions`
int main() {
    try {
        throw 42;
    } catch (int x) {
        return x;
    }
    return 0;
}
