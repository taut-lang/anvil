consteval int must_be_ct(int x) { return x + 1; }

enum class E { A = 1, B = 2 };

int main() {
    using enum E;
    int arr[2] = {1, 2};
    int s = 0;
    for (int i = 0; int v : arr) { s += i + v; ++i; }
    return s + must_be_ct(1) + (int)A;
}
