consteval int ct_only(int x) { return x * 3; }

int main(int argc, char**) {
    return ct_only(argc);
}
