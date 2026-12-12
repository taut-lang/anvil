// 28_neg_werror_unused.c — MUST FAIL under `-Wall -Werror`, MUST PASS under `-Wall -Werror -Wno-unused-variable`
int main(void) {
    int never_used = 123;
    return 0;
}
