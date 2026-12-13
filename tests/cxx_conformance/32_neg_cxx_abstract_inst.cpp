// Negative control: instantiating an abstract class (`= 0`) MUST fail (`E_CXX_ABSTRACT`)
struct Abstract {
    virtual int compute() = 0;
};
int main() {
    Abstract a;
    return a.compute();
}
