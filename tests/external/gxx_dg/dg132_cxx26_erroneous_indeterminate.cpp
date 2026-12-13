// carve-dg: exec std=c++26 diff=0 expect=dg132:aaaaaaaa,1,77
#include <cstdio>

int main() {
    unsigned int err_auto;
    unsigned char err_buf[4];
    int ok_buf = (err_buf[0] == 0xAA && err_buf[1] == 0xAA && err_buf[2] == 0xAA && err_buf[3] == 0xAA) ? 1 : 0;
    int indet_val [[indeterminate]];
    indet_val = 77;
    std::printf("dg132:%08x,%d,%d\n", err_auto, ok_buf, indet_val);
    return 0;
}
