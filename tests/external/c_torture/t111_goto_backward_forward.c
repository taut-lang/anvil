#include <stdio.h>
int main(void) {
    int i = 0, s = 0;
loop:
    if (i >= 10) goto done;
    i++;
    if (i % 3 == 0) goto loop;
    s += i * i;
    goto loop;
done:
    printf("t111:%d,%d\n", i, s);
    return 0;
}
