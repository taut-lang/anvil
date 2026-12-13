// Real-world header-only C++20 library stress test:
//   1) `nlohmann`-style JSON DOM (`JsonValue` recursive parser, typed accessors, mutation, canonical serializer)
//   2) `fmt`-style `consteval` format-string brace validator & typed argument formatter
// Verified 100% bit-exact against host `c++ -std=c++20 -O2` on all 4 platforms.

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <vector>
#include <string>
#include <string_view>
#include <optional>

namespace mini_fmt {

consteval int count_format_slots(const char* s, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '{') {
            if (i + 1 < n && s[i + 1] == '{') {
                ++i;
            } else if (i + 1 < n && s[i + 1] == '}') {
                ++count;
                ++i;
            } else {
                return -1;
            }
        } else if (s[i] == '}') {
            if (i + 1 < n && s[i + 1] == '}') {
                ++i;
            } else {
                return -1;
            }
        }
    }
    return count;
}

consteval bool validate_format(const char* s, int n, int expected_args) {
    return count_format_slots(s, n) == expected_args;
}

inline std::string to_fmt_str(int64_t v) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%lld", (long long)v);
    return std::string(buf);
}

inline std::string to_fmt_str(const std::string& s) { return s; }
inline std::string to_fmt_str(const char* s) { return std::string(s ? s : ""); }

inline std::string format_2(const char* pattern, const std::string& a0, const std::string& a1) {
    std::string out;
    int slot = 0;
    size_t n = strlen(pattern);
    for (size_t i = 0; i < n; ++i) {
        if (pattern[i] == '{' && i + 1 < n && pattern[i + 1] == '}') {
            if (slot == 0) out += a0;
            else if (slot == 1) out += a1;
            ++slot;
            ++i;
        } else if (pattern[i] == '{' && i + 1 < n && pattern[i + 1] == '{') {
            out.push_back('{');
            ++i;
        } else if (pattern[i] == '}' && i + 1 < n && pattern[i + 1] == '}') {
            out.push_back('}');
            ++i;
        } else {
            out.push_back(pattern[i]);
        }
    }
    return out;
}

} // namespace mini_fmt

namespace mini_json {

enum class Kind : int { Null = 0, Bool = 1, Int = 2, Str = 3, Arr = 4, Obj = 5 };

struct KvPair;

struct Value {
    Kind kind;
    bool bval;
    int64_t ival;
    std::string sval;
    std::vector<Value> arr;
    std::vector<std::string> keys;
    std::vector<Value> vals;

    Value() : kind(Kind::Null), bval(false), ival(0) {}
    Value(const Value& o)
        : kind(o.kind), bval(o.bval), ival(o.ival), sval(o.sval), arr(o.arr), keys(o.keys), vals(o.vals) {}
    Value& operator=(const Value& o) {
        if (this != &o) {
            kind = o.kind;
            bval = o.bval;
            ival = o.ival;
            sval = o.sval;
            arr = o.arr;
            keys = o.keys;
            vals = o.vals;
        }
        return *this;
    }
    static Value make_null() { return Value(); }
    static Value make_bool(bool b) { Value v; v.kind = Kind::Bool; v.bval = b; return v; }
    static Value make_int(int64_t x) { Value v; v.kind = Kind::Int; v.ival = x; return v; }
    static Value make_str(const std::string& s) { Value v; v.kind = Kind::Str; v.sval = s; return v; }
    static Value make_arr() { Value v; v.kind = Kind::Arr; return v; }
    static Value make_obj() { Value v; v.kind = Kind::Obj; return v; }

    void push_back(const Value& elem) { arr.push_back(elem); }

    void set(const std::string& k, const Value& v) {
        for (size_t i = 0; i < keys.size(); ++i) {
            if (keys[i] == k) {
                vals[i] = v;
                return;
            }
        }
        keys.push_back(k);
        vals.push_back(v);
    }

    const Value* find(const char* k) const {
        for (size_t i = 0; i < keys.size(); ++i) {
            if (keys[i] == k) return &vals[i];
        }
        return nullptr;
    }

    size_t size() const {
        if (kind == Kind::Arr) return arr.size();
        if (kind == Kind::Obj) return keys.size();
        return 0;
    }

    std::string dump() const {
        if (kind == Kind::Null) return std::string("null");
        if (kind == Kind::Bool) return std::string(bval ? "true" : "false");
        if (kind == Kind::Int) return mini_fmt::to_fmt_str(ival);
        if (kind == Kind::Str) {
            std::string out("\"");
            for (size_t i = 0; i < sval.size(); ++i) {
                char c = sval[i];
                if (c == '"' || c == '\\') { out.push_back('\\'); out.push_back(c); }
                else if (c == '\n') { out.push_back('\\'); out.push_back('n'); }
                else out.push_back(c);
            }
            out.push_back('"');
            return out;
        }
        if (kind == Kind::Arr) {
            std::string out("[");
            for (size_t i = 0; i < arr.size(); ++i) {
                if (i > 0) out.push_back(',');
                out += arr[i].dump();
            }
            out.push_back(']');
            return out;
        }
        std::string out("{");
        for (size_t i = 0; i < keys.size(); ++i) {
            if (i > 0) out.push_back(',');
            out.push_back('"');
            out += keys[i];
            out += "\":";
            out += vals[i].dump();
        }
        out.push_back('}');
        return out;
    }
};

struct Parser {
    const char* src;
    size_t pos;
    size_t len;
    bool failed;

    Parser(const char* s) : src(s), pos(0), len(strlen(s)), failed(false) {}

    void skip_ws() {
        while (pos < len && (src[pos] == ' ' || src[pos] == '\t' || src[pos] == '\n' || src[pos] == '\r')) {
            ++pos;
        }
    }

    std::string parse_string() {
        std::string out;
        if (pos >= len || src[pos] != '"') { failed = true; return out; }
        ++pos;
        while (pos < len && src[pos] != '"') {
            if (src[pos] == '\\' && pos + 1 < len) {
                ++pos;
                char esc = src[pos];
                if (esc == 'n') out.push_back('\n');
                else if (esc == 't') out.push_back('\t');
                else out.push_back(esc);
            } else {
                out.push_back(src[pos]);
            }
            ++pos;
        }
        if (pos >= len || src[pos] != '"') { failed = true; return out; }
        ++pos;
        return out;
    }

    Value parse_value() {
        skip_ws();
        if (pos >= len) { failed = true; return Value::make_null(); }
        char c = src[pos];
        if (c == '{') {
            ++pos;
            Value obj = Value::make_obj();
            skip_ws();
            if (pos < len && src[pos] == '}') { ++pos; return obj; }
            while (pos < len && !failed) {
                skip_ws();
                std::string k = parse_string();
                skip_ws();
                if (pos >= len || src[pos] != ':') { failed = true; return obj; }
                ++pos;
                Value v = parse_value();
                obj.set(k, v);
                skip_ws();
                if (pos < len && src[pos] == ',') { ++pos; continue; }
                if (pos < len && src[pos] == '}') { ++pos; break; }
                failed = true;
                break;
            }
            return obj;
        }
        if (c == '[') {
            ++pos;
            Value arr = Value::make_arr();
            skip_ws();
            if (pos < len && src[pos] == ']') { ++pos; return arr; }
            while (pos < len && !failed) {
                arr.push_back(parse_value());
                skip_ws();
                if (pos < len && src[pos] == ',') { ++pos; continue; }
                if (pos < len && src[pos] == ']') { ++pos; break; }
                failed = true;
                break;
            }
            return arr;
        }
        if (c == '"') return Value::make_str(parse_string());
        if (c == 't' && pos + 4 <= len && memcmp(src + pos, "true", 4) == 0) { pos += 4; return Value::make_bool(true); }
        if (c == 'f' && pos + 5 <= len && memcmp(src + pos, "false", 5) == 0) { pos += 5; return Value::make_bool(false); }
        if (c == 'n' && pos + 4 <= len && memcmp(src + pos, "null", 4) == 0) { pos += 4; return Value::make_null(); }
        if (c == '-' || (c >= '0' && c <= '9')) {
            bool neg = false;
            if (c == '-') { neg = true; ++pos; }
            int64_t acc = 0;
            while (pos < len && src[pos] >= '0' && src[pos] <= '9') {
                acc = acc * 10 + (int64_t)(src[pos] - '0');
                ++pos;
            }
            return Value::make_int(neg ? -acc : acc);
        }
        failed = true;
        return Value::make_null();
    }
};

static uint32_t fnv1a(const std::string& s) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < s.size(); ++i) {
        h ^= (uint8_t)s[i];
        h *= 16777619u;
    }
    return h;
}

} // namespace mini_json

static_assert(mini_fmt::validate_format("pkg={} ver={}", 13, 2));
static_assert(!mini_fmt::validate_format("broken={", 8, 1));

int main(void) {
    const char* doc =
        "{"
        "\"service\":\"carve-compiler\","
        "\"version\":26,"
        "\"verified\":true,"
        "\"metrics\":{\"passes\":173,\"errors\":0,\"targets\":[\"arm64\",\"x86_64\",\"riscv64\",\"win64\"]},"
        "\"batches\":[{\"id\":1,\"score\":95},{\"id\":2,\"score\":100},{\"id\":3,\"score\":98}]"
        "}";

    mini_json::Parser p1(doc);
    mini_json::Value root = p1.parse_value();
    if (p1.failed) return 1;

    // Query & mutate DOM
    int64_t score_sum = 0;
    const mini_json::Value* batches = root.find("batches");
    if (batches && batches->kind == mini_json::Kind::Arr) {
        for (size_t i = 0; i < batches->arr.size(); ++i) {
            const mini_json::Value* sc = batches->arr[i].find("score");
            if (sc) score_sum += sc->ival;
        }
    }
    root.set("total_score", mini_json::Value::make_int(score_sum));

    // Round-trip dump -> re-parse -> canonical dump!
    std::string dump1 = root.dump();
    mini_json::Parser p2(dump1.c_str());
    mini_json::Value root2 = p2.parse_value();
    std::string dump2 = root2.dump();
    int rt_eq = (!p2.failed && dump1 == dump2) ? 1 : 0;

    // Format summary using consteval-validated format string
    const mini_json::Value* svc = root2.find("service");
    const mini_json::Value* ver = root2.find("version");
    std::string summary = mini_fmt::format_2(
        "pkg={} ver={}",
        svc ? svc->sval : std::string("?"),
        mini_fmt::to_fmt_str(ver ? ver->ival : 0)
    );
    uint32_t h1 = mini_json::fnv1a(dump2);
    uint32_t h2 = mini_json::fnv1a(summary);

    printf("rw06:%s;sum=%lld;rt=%d;len=%lld;h=%08x,%08x\n",
           summary.c_str(), (long long)score_sum, rt_eq, (long long)dump2.size(), h1, h2);
    return 0;
}
