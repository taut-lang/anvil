#include <stdio.h>
int main(void) {
    float x = 1.0f;
    for (int i = 0; i < 10; ++i) x = x * 1.5f - 0.25f;
    printf("t54:%.3f\n", (double)x);
    return (x > 29.0f && x < 30.0f) ? 0 : 1;
}
