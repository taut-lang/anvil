struct M { int operator[](int r, int c) { return r + c; } };
int main(void) { M m; return m[1, 2]; }
