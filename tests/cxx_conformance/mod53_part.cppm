export module math:helpers;

static int internal_part_only(int x) { return x * 100; }

export int square_val(int x) {
    return x * x;
}

export inline int add_bias(int x) {
    return x + 7;
}
