#include <stdio.h>
enum Perm { P_NONE = 0, P_READ = 1 << 0, P_WRITE = 1 << 1, P_EXEC = 1 << 2, P_ALL = 7 };
int main(void) {
    unsigned p = P_READ | P_EXEC;
    p |= P_WRITE;
    p &= ~(unsigned)P_EXEC;
    printf("t212:%u,%d\n", p, p == (P_READ | P_WRITE));
    return 0;
}
