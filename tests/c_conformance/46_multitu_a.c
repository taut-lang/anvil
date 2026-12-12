#include <stdio.h>

extern int ext_counter;
extern int helper_from_b(int x);
extern int overridable_fn(void);
extern int overridable_val;
int shared_tentative;

static int tu_secret = 10;
static int tu_local_fn(void) { return tu_secret + 1; }

int main(void) {
    ext_counter += 5;
    int b_res = helper_from_b(7);
    printf("mtu:%d,%d,%d,%d,%d,%d\n",
           ext_counter, b_res, tu_local_fn(),
           shared_tentative, overridable_fn(), overridable_val);
    return 0;
}
