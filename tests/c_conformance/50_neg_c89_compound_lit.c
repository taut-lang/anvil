struct S { int x; };
int main(void) {
    struct S s = (struct S){ 42 };
    return s.x;
}
