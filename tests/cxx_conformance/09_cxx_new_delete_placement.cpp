// `new`, `delete`, `new[]`, `delete[]` (reverse element dtor order), and Placement `new`
#include <new>
extern "C" int printf(const char *fmt, ...);

static int g_seq = 0;
static int g_dtor_order = 0;

struct Item {
    int id;
    Item() : id(++g_seq) {}
    Item(int x) : id(x) {}
    ~Item() { g_dtor_order = g_dtor_order * 10 + id; }
};

int main() {
    Item *one = new Item(9);
    int v1 = one->id;
    delete one;

    Item *arr = new Item[3];
    int v_arr = arr[0].id * 100 + arr[1].id * 10 + arr[2].id;
    delete[] arr;

    alignas(Item) char raw_buf[sizeof(Item)];
    Item *placed = new (raw_buf) Item(7);
    int vp = placed->id;
    placed->~Item();

    printf("newdel:%d,%d,%d,%d\n", v1, v_arr, vp, g_dtor_order);
    return 0;
}
