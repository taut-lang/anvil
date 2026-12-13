int main(void) { int x = 5; [[assume(x > 0)]]; return x; }
