#include <stdio.h>
int main(void) {
    int x = 0, i = 0;
loop:
    if (i >= 5) goto done;
    {
        int t = i * i;
        if (i == 2) { i++; goto loop; }
        x += t;
    }
    i++;
    goto loop;
done:
    printf("t21:%d,%d\n", x, i);
    return (x == 26 && i == 5) ? 0 : 1;
}
