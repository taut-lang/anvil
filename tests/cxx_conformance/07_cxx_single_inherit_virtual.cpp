// Single Inheritance, Virtual Dispatch, `override`, `final`, Abstract Base (`= 0`), Virtual Destructor
extern "C" int printf(const char *fmt, ...);

static int g_dtor_sum = 0;

struct Shape {
    int tag;
    Shape(int t) : tag(t) {}
    virtual ~Shape() { g_dtor_sum += 1; }
    virtual int area() const = 0;
    virtual int bonus() const { return tag * 2; }
};

struct Rect : public Shape {
    int w;
    int h;
    Rect(int w_, int h_) : Shape(10), w(w_), h(h_) {}
    ~Rect() override { g_dtor_sum += 10; }
    int area() const override { return w * h; }
    int bonus() const override final { return tag + w + h; }
};

struct Square final : public Shape {
    int s;
    Square(int s_) : Shape(5), s(s_) {}
    ~Square() override { g_dtor_sum += 100; }
    int area() const override { return s * s; }
};

int eval_shape(const Shape &sh) {
    return sh.area() + sh.bonus();
}

int main() {
    Shape *p1 = new Rect(3, 4);
    Shape *p2 = new Square(6);
    int v1 = p1->area();
    int v2 = eval_shape(*p1);
    int v3 = eval_shape(*p2);
    delete p1;
    delete p2;
    printf("virt:%d,%d,%d,%d\n", v1, v2, v3, g_dtor_sum);
    return 0;
}
