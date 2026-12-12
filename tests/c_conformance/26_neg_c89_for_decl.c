/* 26_neg_c89_for_decl.c — MUST FAIL under `-std=c89 -pedantic-errors` */
int main(void) {
    int sum;
    sum = 0;
    for (int i = 0; i < 4; i = i + 1) {
        sum = sum + i;
    }
    return sum;
}
