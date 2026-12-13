int pick(int a, int b) {
    return a + 1 > a ? (a <= b ? a : b) : a;
}
