int bad_bitint(void) {
    _BitInt(17) x = 5;
    return (int)x;
}
