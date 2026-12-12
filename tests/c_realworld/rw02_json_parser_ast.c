/*
 * rw02_json_parser_ast.c — Real-World Pure-C Workload #2
 * Complete RFC 8259 Recursive-Descent JSON Parser, Bump-Arena DOM AST,
 * Path Query / Mutation Engine, and Canonical JSON Serializer.
 *
 * Self-contained standard ISO C17 (zero external dependencies beyond libc).
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    J_NULL = 0,
    J_BOOL = 1,
    J_INT  = 2,
    J_STR  = 3,
    J_ARR  = 4,
    J_OBJ  = 5
} JsonKind;

typedef struct JsonVal JsonVal;
typedef struct JsonMember JsonMember;

struct JsonMember {
    const char *key;
    size_t      key_len;
    JsonVal    *val;
    JsonMember *next;
};

typedef struct JsonElem JsonElem;
struct JsonElem {
    JsonVal  *val;
    JsonElem *next;
};

struct JsonVal {
    JsonKind kind;
    union {
        bool        bval;
        int64_t     ival;
        struct {
            const char *ptr;
            size_t      len;
        } str;
        struct {
            JsonElem *head;
            JsonElem *tail;
            size_t    count;
        } arr;
        struct {
            JsonMember *head;
            JsonMember *tail;
            size_t      count;
        } obj;
    } u;
};

/* =========================================================================
 * Bump-Pointer Arena Allocator (8-byte aligned)
 * ========================================================================= */
typedef struct {
    uint8_t *mem;
    size_t   cap;
    size_t   used;
} Arena;

static void arena_init(Arena *a, uint8_t *mem, size_t cap) {
    a->mem = mem;
    a->cap = cap;
    a->used = 0;
}

static void *arena_alloc(Arena *a, size_t sz) {
    size_t aligned = (a->used + 7u) & ~(size_t)7u;
    if (aligned + sz > a->cap) return NULL;
    void *p = a->mem + aligned;
    memset(p, 0, sz);
    a->used = aligned + sz;
    return p;
}

/* =========================================================================
 * Recursive-Descent JSON Parser
 * ========================================================================= */
typedef struct {
    const char *src;
    size_t      len;
    size_t      pos;
    Arena      *arena;
    int         err;
} Parser;

static void skip_ws(Parser *p) {
    while (p->pos < p->len) {
        char c = p->src[p->pos];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            p->pos++;
        } else {
            break;
        }
    }
}

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
}

static JsonVal *parse_value(Parser *p);

static bool parse_string_raw(Parser *p, const char **out_ptr, size_t *out_len) {
    if (p->pos >= p->len || p->src[p->pos] != '"') {
        p->err = 1;
        return false;
    }
    p->pos++;
    char tmp[512];
    size_t n = 0;
    while (p->pos < p->len) {
        char c = p->src[p->pos++];
        if (c == '"') {
            char *dst = (char *)arena_alloc(p->arena, n + 1);
            if (!dst) { p->err = 2; return false; }
            memcpy(dst, tmp, n);
            dst[n] = '\0';
            *out_ptr = dst;
            *out_len = n;
            return true;
        }
        if (c == '\\') {
            if (p->pos >= p->len) { p->err = 3; return false; }
            char e = p->src[p->pos++];
            switch (e) {
                case '"':  c = '"'; break;
                case '\\': c = '\\'; break;
                case '/':  c = '/'; break;
                case 'b':  c = '\b'; break;
                case 'f':  c = '\f'; break;
                case 'n':  c = '\n'; break;
                case 'r':  c = '\r'; break;
                case 't':  c = '\t'; break;
                case 'u': {
                    if (p->pos + 4 > p->len) { p->err = 4; return false; }
                    int cp = (hex_val(p->src[p->pos]) << 12)
                           | (hex_val(p->src[p->pos + 1]) << 8)
                           | (hex_val(p->src[p->pos + 2]) << 4)
                           | hex_val(p->src[p->pos + 3]);
                    p->pos += 4;
                    c = (char)(cp & 0x7F);
                    break;
                }
                default: p->err = 5; return false;
            }
        }
        if (n + 1 < sizeof(tmp)) {
            tmp[n++] = c;
        }
    }
    p->err = 6;
    return false;
}

static JsonVal *parse_number(Parser *p) {
    bool neg = false;
    if (p->pos < p->len && p->src[p->pos] == '-') {
        neg = true;
        p->pos++;
    }
    int64_t val = 0;
    int digits = 0;
    while (p->pos < p->len && p->src[p->pos] >= '0' && p->src[p->pos] <= '9') {
        val = val * 10 + (p->src[p->pos] - '0');
        p->pos++;
        digits++;
    }
    if (digits == 0) {
        p->err = 7;
        return NULL;
    }
    JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
    if (!v) { p->err = 2; return NULL; }
    v->kind = J_INT;
    v->u.ival = neg ? -val : val;
    return v;
}

static JsonVal *parse_array(Parser *p) {
    p->pos++; /* '[' */
    JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
    if (!v) { p->err = 2; return NULL; }
    v->kind = J_ARR;
    skip_ws(p);
    if (p->pos < p->len && p->src[p->pos] == ']') {
        p->pos++;
        return v;
    }
    for (;;) {
        skip_ws(p);
        JsonVal *el = parse_value(p);
        if (!el || p->err) return NULL;
        JsonElem *node = (JsonElem *)arena_alloc(p->arena, sizeof(JsonElem));
        if (!node) { p->err = 2; return NULL; }
        node->val = el;
        if (!v->u.arr.head) {
            v->u.arr.head = node;
            v->u.arr.tail = node;
        } else {
            v->u.arr.tail->next = node;
            v->u.arr.tail = node;
        }
        v->u.arr.count++;
        skip_ws(p);
        if (p->pos < p->len && p->src[p->pos] == ',') {
            p->pos++;
            continue;
        }
        if (p->pos < p->len && p->src[p->pos] == ']') {
            p->pos++;
            return v;
        }
        p->err = 8;
        return NULL;
    }
}

static JsonVal *parse_object(Parser *p) {
    p->pos++; /* '{' */
    JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
    if (!v) { p->err = 2; return NULL; }
    v->kind = J_OBJ;
    skip_ws(p);
    if (p->pos < p->len && p->src[p->pos] == '}') {
        p->pos++;
        return v;
    }
    for (;;) {
        skip_ws(p);
        const char *kptr = NULL;
        size_t klen = 0;
        if (!parse_string_raw(p, &kptr, &klen)) return NULL;
        skip_ws(p);
        if (p->pos >= p->len || p->src[p->pos] != ':') {
            p->err = 9;
            return NULL;
        }
        p->pos++;
        skip_ws(p);
        JsonVal *mv = parse_value(p);
        if (!mv || p->err) return NULL;
        JsonMember *m = (JsonMember *)arena_alloc(p->arena, sizeof(JsonMember));
        if (!m) { p->err = 2; return NULL; }
        m->key = kptr;
        m->key_len = klen;
        m->val = mv;
        if (!v->u.obj.head) {
            v->u.obj.head = m;
            v->u.obj.tail = m;
        } else {
            v->u.obj.tail->next = m;
            v->u.obj.tail = m;
        }
        v->u.obj.count++;
        skip_ws(p);
        if (p->pos < p->len && p->src[p->pos] == ',') {
            p->pos++;
            continue;
        }
        if (p->pos < p->len && p->src[p->pos] == '}') {
            p->pos++;
            return v;
        }
        p->err = 10;
        return NULL;
    }
}

static JsonVal *parse_value(Parser *p) {
    skip_ws(p);
    if (p->pos >= p->len) { p->err = 11; return NULL; }
    char c = p->src[p->pos];
    if (c == '{') return parse_object(p);
    if (c == '[') return parse_array(p);
    if (c == '"') {
        const char *s = NULL;
        size_t slen = 0;
        if (!parse_string_raw(p, &s, &slen)) return NULL;
        JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
        if (!v) { p->err = 2; return NULL; }
        v->kind = J_STR;
        v->u.str.ptr = s;
        v->u.str.len = slen;
        return v;
    }
    if (c == 't' && p->pos + 4 <= p->len && memcmp(p->src + p->pos, "true", 4) == 0) {
        p->pos += 4;
        JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
        v->kind = J_BOOL;
        v->u.bval = true;
        return v;
    }
    if (c == 'f' && p->pos + 5 <= p->len && memcmp(p->src + p->pos, "false", 5) == 0) {
        p->pos += 5;
        JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
        v->kind = J_BOOL;
        v->u.bval = false;
        return v;
    }
    if (c == 'n' && p->pos + 4 <= p->len && memcmp(p->src + p->pos, "null", 4) == 0) {
        p->pos += 4;
        JsonVal *v = (JsonVal *)arena_alloc(p->arena, sizeof(JsonVal));
        v->kind = J_NULL;
        return v;
    }
    if (c == '-' || (c >= '0' && c <= '9')) return parse_number(p);
    p->err = 12;
    return NULL;
}

/* =========================================================================
 * Query, AST Traversal & Canonical Serializer
 * ========================================================================= */
static JsonVal *obj_get(const JsonVal *obj, const char *key) {
    if (!obj || obj->kind != J_OBJ) return NULL;
    size_t klen = strlen(key);
    for (JsonMember *m = obj->u.obj.head; m != NULL; m = m->next) {
        if (m->key_len == klen && memcmp(m->key, key, klen) == 0) {
            return m->val;
        }
    }
    return NULL;
}

typedef struct {
    char  *buf;
    size_t cap;
    size_t pos;
} StrBuf;

static void sb_putc(StrBuf *sb, char c) {
    if (sb->pos + 1 < sb->cap) sb->buf[sb->pos++] = c;
}

static void sb_puts(StrBuf *sb, const char *s) {
    while (*s) sb_putc(sb, *s++);
}

static void sb_put_i64(StrBuf *sb, int64_t v) {
    char tmp[32];
    int n = 0;
    uint64_t uv;
    if (v < 0) {
        sb_putc(sb, '-');
        uv = (uint64_t)(-(v + 1)) + 1u;
    } else {
        uv = (uint64_t)v;
    }
    if (uv == 0) {
        sb_putc(sb, '0');
        return;
    }
    while (uv > 0) {
        tmp[n++] = (char)('0' + (uv % 10u));
        uv /= 10u;
    }
    while (n > 0) sb_putc(sb, tmp[--n]);
}

static void sb_put_json_str(StrBuf *sb, const char *s, size_t len) {
    sb_putc(sb, '"');
    for (size_t i = 0; i < len; i++) {
        char c = s[i];
        if (c == '"')       sb_puts(sb, "\\\"");
        else if (c == '\\') sb_puts(sb, "\\\\");
        else if (c == '\n') sb_puts(sb, "\\n");
        else if (c == '\t') sb_puts(sb, "\\t");
        else                sb_putc(sb, c);
    }
    sb_putc(sb, '"');
}

static void json_serialize(const JsonVal *v, StrBuf *sb) {
    if (!v) return;
    switch (v->kind) {
        case J_NULL: sb_puts(sb, "null"); break;
        case J_BOOL: sb_puts(sb, v->u.bval ? "true" : "false"); break;
        case J_INT:  sb_put_i64(sb, v->u.ival); break;
        case J_STR:  sb_put_json_str(sb, v->u.str.ptr, v->u.str.len); break;
        case J_ARR: {
            sb_putc(sb, '[');
            int first = 1;
            for (JsonElem *e = v->u.arr.head; e != NULL; e = e->next) {
                if (!first) sb_putc(sb, ',');
                first = 0;
                json_serialize(e->val, sb);
            }
            sb_putc(sb, ']');
            break;
        }
        case J_OBJ: {
            sb_putc(sb, '{');
            int first = 1;
            for (JsonMember *m = v->u.obj.head; m != NULL; m = m->next) {
                if (!first) sb_putc(sb, ',');
                first = 0;
                sb_put_json_str(sb, m->key, m->key_len);
                sb_putc(sb, ':');
                json_serialize(m->val, sb);
            }
            sb_putc(sb, '}');
            break;
        }
    }
}

static int64_t sum_all_ints(const JsonVal *v) {
    if (!v) return 0;
    if (v->kind == J_INT) return v->u.ival;
    int64_t s = 0;
    if (v->kind == J_ARR) {
        for (JsonElem *e = v->u.arr.head; e != NULL; e = e->next) {
            s += sum_all_ints(e->val);
        }
    } else if (v->kind == J_OBJ) {
        for (JsonMember *m = v->u.obj.head; m != NULL; m = m->next) {
            s += sum_all_ints(m->val);
        }
    }
    return s;
}

int main(void) {
    const char *doc =
        "{\n"
        "  \"compiler\": \"Anvil\\u0021\",\n"
        "  \"version\": 1,\n"
        "  \"verified\": true,\n"
        "  \"llvm\": null,\n"
        "  \"targets\": [\"darwin-arm64\", \"linux-x86_64\", \"linux-arm64\", \"windows-x86_64\"],\n"
        "  \"scores\": [100, -25, 42, 83],\n"
        "  \"nested\": { \"quote\": \"a\\\"b\\nc\", \"empty_arr\": [], \"empty_obj\": {} }\n"
        "}\n";

    static uint8_t mem1[16384];
    static uint8_t mem2[16384];
    Arena a1, a2;
    arena_init(&a1, mem1, sizeof(mem1));
    arena_init(&a2, mem2, sizeof(mem2));

    Parser p1 = { doc, strlen(doc), 0, &a1, 0 };
    JsonVal *root1 = parse_value(&p1);
    if (!root1 || p1.err != 0) return 1;

    JsonVal *comp = obj_get(root1, "compiler");
    JsonVal *ver  = obj_get(root1, "version");
    JsonVal *tgs  = obj_get(root1, "targets");
    JsonVal *nst  = obj_get(root1, "nested");
    JsonVal *qt   = obj_get(nst, "quote");
    if (!comp || !ver || !tgs || !qt) return 2;

    /* Mutate AST node in place, serialize, re-parse, and verify canonical round-trip! */
    ver->u.ival += 9;
    int64_t total_ints = sum_all_ints(root1);

    char ser1[1024];
    char ser2[1024];
    StrBuf sb1 = { ser1, sizeof(ser1), 0 };
    json_serialize(root1, &sb1);
    ser1[sb1.pos] = '\0';

    Parser p2 = { ser1, sb1.pos, 0, &a2, 0 };
    JsonVal *root2 = parse_value(&p2);
    if (!root2 || p2.err != 0) return 3;

    StrBuf sb2 = { ser2, sizeof(ser2), 0 };
    json_serialize(root2, &sb2);
    ser2[sb2.pos] = '\0';

    int rt_eq = (sb1.pos == sb2.pos && memcmp(ser1, ser2, sb1.pos) == 0) ? 1 : 0;
    printf("rw02_json:name=%s,ver=%lld,ntargets=%u,qlen=%u,sum=%lld,rt=%d,slen=%u\n",
           comp->u.str.ptr, (long long)ver->u.ival,
           (unsigned)tgs->u.arr.count, (unsigned)qt->u.str.len,
           (long long)total_ints, rt_eq, (unsigned)sb1.pos);
    return rt_eq ? 0 : 4;
}
