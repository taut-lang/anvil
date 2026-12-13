#include <stdio.h>

struct Matrix3x4 {
    int cells[12];
    int& operator[](int r, int c) {
        return cells[r * 4 + c];
    }
    int operator[](int r, int c) const {
        return cells[r * 4 + c];
    }
};

struct StaticMul {
    static int operator()(int a, int b) {
        return a * b + 1;
    }
};

struct StaticGrid {
    static int operator[](int r, int c) {
        return r * 10 + c;
    }
};

int main(void) {
    Matrix3x4 m{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 4; ++c) {
            m[r, c] = (r + 1) * 10 + c;
        }
    }
    m[1, 2] = 99;
    StaticMul mul{};
    StaticGrid sg{};
    int a = m[0, 3];
    int b = m[1, 2];
    int c = m[2, 1];
    int d = mul(6, 7);
    int e = sg[4, 8];
    printf("mops:%d,%d,%d,%d,%d\n", a, b, c, d, e);
    return 0;
}
