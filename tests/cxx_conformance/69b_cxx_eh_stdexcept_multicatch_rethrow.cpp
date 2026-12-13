#include <stdio.h>
#include <stdexcept>

static void level2(int k) {
    if (k == 1) throw std::out_of_range("oob_idx");
    if (k == 2) throw std::runtime_error("io_fail");
    throw 77;
}

static void level1(int k) {
    try {
        level2(k);
    } catch (const std::out_of_range&) {
        throw;
    }
}

int main(void) {
    int score = 0;
    try {
        level1(1);
    } catch (const std::out_of_range& e) {
        if (e.what()[0] == 'o') score += 100;
    } catch (...) {
        score += 1;
    }
    try {
        level1(2);
    } catch (const std::runtime_error& e) {
        if (e.what()[0] == 'i') score += 20;
    } catch (...) {
        score += 2;
    }
    try {
        level1(3);
    } catch (int x) {
        score += x;
    }
    printf("eh_multi:%d\n", score);
    return 0;
}
