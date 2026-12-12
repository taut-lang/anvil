/* 27_neg_c89_mixed_decl.c — MUST FAIL under `-std=c89 -pedantic-errors` */
int main(void) {
    int a;
    a = 10;
    int b = 20;
    return a + b - 30;
}
