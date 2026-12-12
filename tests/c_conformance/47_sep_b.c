struct Item {
    int id;
    int weight;
};

int sep_global = 40;

static int local_tag = 300;
static int local_fn(void) { return local_tag + 9; }

int sep_compute(struct Item it, int scale) {
    return (it.id + it.weight) * scale + local_fn();
}
