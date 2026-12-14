// Tracked in `tests/external/xfail.yaml` (M10: C99 `_Complex double` arithmetic lowering).
#include <stdio.h>
int main(void) {
    _Complex double a = 3.0 + 4.0i;
    _Complex double b = 1.0 + 2.0i;
    _Complex double c = a * b;
    printf("cplx:%.1f,%.1f\n", __real__ c, __imag__ c);
    return 0;
}
