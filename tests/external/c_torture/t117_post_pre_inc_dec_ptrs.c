#include <stdio.h>
int main(void) {
    int a[5] = { 10, 20, 30, 40, 50 };
    int* p = a;
    int v1 = *p++;
    int v2 = *++p;
    int v3 = (*p)++;
    int v4 = *p--;
    int v5 = *p;
    printf("t117:%d,%d,%d,%d,%d\n", v1, v2, v3, v4, v5);
    return 0;
}
