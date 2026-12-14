#include <stdio.h>
static int ch[64][26], cnt[64], nodes = 1;
static void insert(const char *s) {
    int u = 0;
    for (int i = 0; s[i]; ++i) {
        int c = s[i] - 'a';
        if (!ch[u][c]) ch[u][c] = nodes++;
        u = ch[u][c];
        cnt[u]++;
    }
}
static int query(const char *s) {
    int u = 0;
    for (int i = 0; s[i]; ++i) { int c = s[i] - 'a'; if (!ch[u][c]) return 0; u = ch[u][c]; }
    return cnt[u];
}
int main(void) {
    insert("carve"); insert("cart"); insert("carbon"); insert("code"); insert("car");
    printf("t254:%d,%d,%d\n", query("car"), query("c"), query("z"));
    return 0;
}
