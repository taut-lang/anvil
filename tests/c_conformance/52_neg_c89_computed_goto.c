int main(void) {
    void *p = &&L;
    goto *p;
L:
    return 0;
}
