// C++11/17 Classes, Access Specifiers, Member Init Lists, Delegating Ctors, `= default`, `mutable`, `static`, `friend`
extern "C" int printf(const char *fmt, ...);

class Counter {
private:
    int val = 10;
    mutable int reads = 0;
    static int total_created;
public:
    Counter() : Counter(7) {}
    Counter(int v) : val(v) { total_created += 1; }
    int get() const {
        reads += 1;
        return val;
    }
    int get_reads() const { return reads; }
    static int created() { return total_created; }
    friend int peek_secret(const Counter &c);
};

int Counter::total_created = 0;

int peek_secret(const Counter &c) {
    return c.val * 3;
}

struct DefaultBox {
    int a = 5;
    int b = 12;
    DefaultBox() = default;
    DefaultBox(int x, int y) : a(x), b(y) {}
};

int main() {
    Counter c1;
    Counter c2(20);
    int r1 = c1.get() + c1.get();
    DefaultBox db1;
    DefaultBox db2(3, 4);
    printf("cls:%d,%d,%d,%d,%d,%d\n",
           r1, c1.get_reads(), c2.get(), Counter::created(),
           peek_secret(c2), db1.a + db1.b + db2.a + db2.b);
    return 0;
}
