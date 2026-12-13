#include <stdio.h>
int main(void) {
    volatile double z = 0.0;
    double nanv = z / z;
    int r = (nanv == nanv) * 10000
          + (nanv != nanv) * 1000
          + (nanv < 1.0) * 100
          + (nanv > 1.0) * 10
          + (!(nanv <= 1.0));
    printf("t50:%d\n", r);
    return (r == 1001) ? 0 : 1;
}
