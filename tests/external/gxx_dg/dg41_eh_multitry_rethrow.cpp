// carve-dg: exec-unix std=c++20 diff=1 expect=dg41:197
#include <stdio.h>
#include <stdexcept>
void f_throw(int k) {
    if (k == 1) throw std::out_of_range("o");
    if (k == 2) throw std::runtime_error("r");
    throw 77;
}
void f_relay(int k) {
    try { f_throw(k); } catch (const std::out_of_range&) { throw; }
}
int main(void) {
    int acc = 0;
    try { f_relay(1); } catch (const std::out_of_range& e) { if (e.what()[0] == 'o') acc += 100; }
    try { f_relay(2); } catch (const std::runtime_error& e) { if (e.what()[0] == 'r') acc += 20; }
    try { f_relay(3); } catch (int v) { acc += v; }
    printf("dg41:%d\n", acc);
    return 0;
}
