#include <stdio.h>
int main(void) {
    constexpr int K = 16 * 4 + 3;
    int *p = nullptr;
    printf("t240:%d,%d\n", K, p == nullptr ? 1 : 0);
    return 0;
}
