struct Cfg { int k; };
template<Cfg C> int run(int x) { return x + C.k; }
int main() {
    return run<Cfg{3}>(10);
}
