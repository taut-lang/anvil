int ext_counter = 20;

static int tu_secret = 500;
static int tu_local_fn(void) { return tu_secret + 2; }

int __attribute__((weak)) overridable_fn(void) {
    return -1;
}

int __attribute__((weak)) overridable_val = -1;

int helper_from_b(int x) {
    return x * 3 + tu_local_fn();
}
