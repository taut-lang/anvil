struct Cfg { int k; };
template<Cfg C> int run(int x) { return x + C.k; }
int main() {
    char8_t c = 65;
    return run<Cfg{3}>((int)c);
}
