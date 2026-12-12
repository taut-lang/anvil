int main(void) {
    int x = 3;
    switch (x) {
        case 1 ... 5: return 1;
        default: return 0;
    }
}
