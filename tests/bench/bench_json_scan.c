/* tests/bench/bench_json_scan.c — Throughput Recursive-Descent JSON Parser & Aggregator
 *
 * Parses and evaluates a realistic nested JSON payload 6,000 times, stressing byte scanning,
 * escape handling, integer/boolean/array/object dispatch, and stack-based recursion.
 * 100% portable ISO C17, zero undefined behavior.
 */
#include <stdint.h>
#include <stdio.h>

typedef struct {
    const char *p;
    int err;
    uint64_t hash;
    int64_t num_sum;
    int64_t str_bytes;
    int64_t items;
} JsonCtx;

static void skip_ws(JsonCtx *c) {
    while (*c->p == ' ' || *c->p == '\t' || *c->p == '\n' || *c->p == '\r') {
        c->p++;
    }
}

static void parse_value(JsonCtx *c);

static void parse_string(JsonCtx *c) {
    if (*c->p != '"') { c->err = 1; return; }
    c->p++;
    uint64_t h = c->hash;
    int64_t len = 0;
    while (*c->p && *c->p != '"') {
        unsigned char ch = (unsigned char)*c->p++;
        if (ch == '\\' && *c->p) {
            ch = (unsigned char)*c->p++;
        }
        h = (h ^ (uint64_t)ch) * 1099511628211ULL;
        len++;
    }
    if (*c->p == '"') c->p++; else c->err = 2;
    c->hash = h;
    c->str_bytes += len;
}

static void parse_number(JsonCtx *c) {
    int neg = 0;
    if (*c->p == '-') { neg = 1; c->p++; }
    int64_t v = 0;
    while (*c->p >= '0' && *c->p <= '9') {
        v = v * 10 + (*c->p - '0');
        c->p++;
    }
    if (*c->p == '.') {
        c->p++;
        while (*c->p >= '0' && *c->p <= '9') {
            v = v * 10 + (*c->p - '0');
            c->p++;
        }
    }
    if (neg) v = -v;
    c->num_sum += v;
    c->hash = (c->hash ^ (uint64_t)v) * 1099511628211ULL;
}

static void parse_array(JsonCtx *c) {
    c->p++; /* '[' */
    skip_ws(c);
    if (*c->p == ']') { c->p++; return; }
    while (*c->p && !c->err) {
        parse_value(c);
        c->items++;
        skip_ws(c);
        if (*c->p == ',') { c->p++; skip_ws(c); }
        else if (*c->p == ']') { c->p++; return; }
        else { c->err = 3; return; }
    }
}

static void parse_object(JsonCtx *c) {
    c->p++; /* '{' */
    skip_ws(c);
    if (*c->p == '}') { c->p++; return; }
    while (*c->p && !c->err) {
        parse_string(c);
        skip_ws(c);
        if (*c->p != ':') { c->err = 4; return; }
        c->p++;
        parse_value(c);
        c->items++;
        skip_ws(c);
        if (*c->p == ',') { c->p++; skip_ws(c); }
        else if (*c->p == '}') { c->p++; return; }
        else { c->err = 5; return; }
    }
}

static void parse_value(JsonCtx *c) {
    skip_ws(c);
    char ch = *c->p;
    if (ch == '{') {
        parse_object(c);
    } else if (ch == '[') {
        parse_array(c);
    } else if (ch == '"') {
        parse_string(c);
    } else if (ch == 't') {
        c->p += 4;
        c->num_sum += 1;
    } else if (ch == 'f') {
        c->p += 5;
    } else if (ch == 'n') {
        c->p += 4;
    } else if (ch == '-' || (ch >= '0' && ch <= '9')) {
        parse_number(c);
    } else {
        c->err = 6;
    }
}

static const char *JSON_DOC =
    "{\"cluster\":\"carve-arm64\",\"epoch\":20261215,\"healthy\":true,\"nodes\":["
    "{\"id\":\"n0\",\"cpu\":88,\"mem\":4096,\"tags\":[\"c17\",\"c23\",\"cxx20\",\"kova\"],\"lat\":[12,15,9,21,14,11]},"
    "{\"id\":\"n1\",\"cpu\":64,\"mem\":8192,\"tags\":[\"strict\",\"verify\",\"lean4\",\"z3\"],\"lat\":[8,10,7,13,9,12]},"
    "{\"id\":\"n2\",\"cpu\":91,\"mem\":2048,\"tags\":[\"simd\",\"neon\",\"sroa\",\"dce\"],\"lat\":[19,17,22,16,18,15]},"
    "{\"id\":\"n3\",\"cpu\":52,\"mem\":16384,\"tags\":[\"eh\",\"rtti\",\"vbase\",\"coro\"],\"lat\":[5,6,7,5,8,6]}"
    "],\"meta\":{\"escaped\":\"hello\\nworld\\\"quoted\\\"\",\"neg\":-4219,\"pi\":3.14159,\"nullv\":null,\"ok\":false}}";

int main(void) {
    JsonCtx ctx;
    ctx.err = 0;
    ctx.hash = 14695981039346656037ULL;
    ctx.num_sum = 0;
    ctx.str_bytes = 0;
    ctx.items = 0;

    for (int it = 0; it < 12000; ++it) {
        ctx.p = JSON_DOC;
        parse_value(&ctx);
        if (ctx.err) break;
    }
    printf("json_scan:err=%d,items=%lld,sum=%lld,str=%lld,h=%016llx\n",
           ctx.err,
           (long long)ctx.items,
           (long long)ctx.num_sum,
           (long long)ctx.str_bytes,
           (unsigned long long)ctx.hash);
    return 0;
}
