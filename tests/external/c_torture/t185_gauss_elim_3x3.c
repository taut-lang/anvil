#include <stdio.h>
int main(void) {
    double a[3][4] = {
        {2.0, 1.0, -1.0, 8.0},
        {-3.0, -1.0, 2.0, -11.0},
        {-2.0, 1.0, 2.0, -3.0}
    };
    for (int i = 0; i < 3; ++i) {
        double piv = a[i][i];
        for (int j = i; j < 4; ++j) a[i][j] /= piv;
        for (int k = 0; k < 3; ++k) if (k != i) {
            double f = a[k][i];
            for (int j = i; j < 4; ++j) a[k][j] -= f * a[i][j];
        }
    }
    printf("t185:%.1f,%.1f,%.1f\n", a[0][3], a[1][3], a[2][3]);
    return 0;
}
