#include <stdio.h>

struct Item {
    int id;
    int weight;
};

extern int sep_global;
extern int sep_compute(struct Item it, int scale);

static int local_tag = 17;
static int local_fn(void) { return local_tag * 2; }

int main(void) {
    struct Item it = { .id = 5, .weight = 11 };
    sep_global += 8;
    int r = sep_compute(it, 3);
    printf("sepobj:%d,%d,%d\n", sep_global, r, local_fn());
    return 0;
}
