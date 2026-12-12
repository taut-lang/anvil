#include <stdio.h>

static int vla_work(int n) {
    int a[n];
    int sz = (int)sizeof(a);
    for (int i = 0; i < n; i++) {
        a[i] = (i + 1) * 3;
    }
    if (n == 4) {
        return a[0] + a[3] + sz;
    }
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i];
    }
    return sum + sz;
}

int main(void) {
    int r1 = vla_work(4);
    int r2 = vla_work(6);
    int acc = 0;
    for (int k = 1; k <= 3; k++) {
        int tmp[k + 1];
        for (int j = 0; j < k + 1; j++) tmp[j] = j + 1;
        acc += (int)sizeof(tmp) + tmp[k];
    }
    printf("vla:%d,%d,%d\n", r1, r2, acc);
    return 0;
}
