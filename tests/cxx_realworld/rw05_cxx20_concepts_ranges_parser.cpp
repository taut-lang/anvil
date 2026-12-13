// rw05_cxx20_concepts_ranges_parser.cpp — Real-World C++20 Telemetry Parser & Query Analytics Engine
//
// Exercises:
//   - C++20 Concepts & requires-expressions (<concepts>, custom concepts, constrained overloads)
//   - C++20 Three-Way Comparison (<compare>, defaulted multi-key operator<=>, rewritten ops)
//   - C++20 consteval, constinit, using enum, designated initializers, range-for with init-stmt
//   - C++17 nested namespaces, inline variables, CTAD
//   - Core Mini-STL: <vector>, <array>, <span>, <string_view>, <optional>, <memory>, <algorithm>, <numeric>
//   - Verified 100% bit-exact against host `c++ -std=c++20 -O2`.

#include <cstdio>
#include <cstdint>
#include <concepts>
#include <compare>
#include <vector>
#include <array>
#include <span>
#include <string_view>
#include <optional>
#include <memory>
#include <algorithm>
#include <numeric>

namespace telemetry::query::v2 {

inline int g_schema_version = 20;

consteval uint32_t fnv1a_step(uint32_t h, uint32_t b) {
    return (h ^ b) * 16777619u;
}

consteval uint32_t fnv1a_tag4(int a, int b, int c, int d) {
    uint32_t h = 2166136261u;
    h = fnv1a_step(h, (uint32_t)a);
    h = fnv1a_step(h, (uint32_t)b);
    h = fnv1a_step(h, (uint32_t)c);
    h = fnv1a_step(h, (uint32_t)d);
    return h;
}

static_assert(fnv1a_tag4('A', 'N', 'V', 'L') == 2321624724u);

constinit uint32_t g_base_seed = fnv1a_tag4('A', 'N', 'V', 'L');

enum class Severity {
    Debug = 0,
    Info = 1,
    Warn = 2,
    Error = 3
};

template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<typename T>
concept KeyedRecord = requires(const T& r) {
    { r.latency_us } -> std::convertible_to<int>;
    { r.code } -> std::convertible_to<int>;
};

template<std::signed_integral T>
T normalize_metric(T v, T lo, T hi) {
    return std::clamp(v, lo, hi);
}

template<Numeric T>
T normalize_metric(T v, T lo, T hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

struct MetricKey {
    int region;
    int severity;
    int latency_us;
    auto operator<=>(const MetricKey&) const = default;
};

struct Record {
    MetricKey key;
    int code;
    int latency_us;
    int bytes;
    auto operator<=>(const Record&) const = default;
};

template<typename T>
struct SummaryBox {
    T total;
    int count;
    SummaryBox(T t, int c) : total(t), count(c) {}
    T avg_trunc() const { return count > 0 ? total / count : 0; }
};

struct ParseConfig {
    int min_latency;
    int max_latency;
    int default_region;
};

// Zero-copy std::string_view unsigned decimal parser
std::optional<int> parse_uint(std::string_view sv) {
    if (sv.empty()) return std::nullopt;
    int acc = 0;
    for (size_t i = 0; i < sv.size(); ++i) {
        char c = sv[i];
        if (c < '0' || c > '9') return std::nullopt;
        acc = acc * 10 + (int)(c - '0');
    }
    return std::optional<int>(acc);
}

std::optional<Severity> parse_severity(std::string_view sv) {
    using enum Severity;
    if (sv == std::string_view("DBG")) return std::optional<Severity>(Debug);
    if (sv == std::string_view("INF")) return std::optional<Severity>(Info);
    if (sv == std::string_view("WRN")) return std::optional<Severity>(Warn);
    if (sv == std::string_view("ERR")) return std::optional<Severity>(Error);
    return std::nullopt;
}

// Parse one line: "region,SEV,code,latency,bytes"
std::optional<Record> parse_record(std::string_view line, const ParseConfig& cfg) {
    if (line.empty() || line.starts_with('#')) return std::nullopt;

    std::array<std::string_view, 5> cols;
    size_t pos = 0;
    for (size_t k = 0; k < 5; ++k) {
        size_t comma = line.find(',', pos);
        if (k < 4) {
            if (comma == std::string_view::npos) return std::nullopt;
            cols[k] = line.substr(pos, comma - pos);
            pos = comma + 1;
        } else {
            cols[k] = line.substr(pos);
        }
    }

    auto reg = parse_uint(cols[0]);
    auto sev = parse_severity(cols[1]);
    auto code = parse_uint(cols[2]);
    auto lat = parse_uint(cols[3]);
    auto bytes = parse_uint(cols[4]);
    if (!reg || !sev || !code || !lat || !bytes) return std::nullopt;

    int clat = normalize_metric(*lat, cfg.min_latency, cfg.max_latency);
    int rval = *reg == 0 ? cfg.default_region : *reg;
    Record rec{
        MetricKey{rval, (int)(*sev), clat},
        *code,
        clat,
        *bytes
    };
    return std::optional<Record>(rec);
}

// Polymorphic Filter AST owned via std::unique_ptr
class FilterNode {
public:
    virtual ~FilterNode() {}
    virtual bool matches(const Record& r) const = 0;
};

class MinSeverityFilter : public FilterNode {
    int min_sev_;
public:
    explicit MinSeverityFilter(Severity s) : min_sev_((int)s) {}
    bool matches(const Record& r) const override {
        return r.key.severity >= min_sev_;
    }
};

class LatencyRangeFilter : public FilterNode {
    int lo_;
    int hi_;
public:
    LatencyRangeFilter(int lo, int hi) : lo_(lo), hi_(hi) {}
    bool matches(const Record& r) const override {
        return r.latency_us >= lo_ && r.latency_us <= hi_;
    }
};

class AndFilter : public FilterNode {
    std::unique_ptr<FilterNode> lhs_;
    std::unique_ptr<FilterNode> rhs_;
public:
    AndFilter(std::unique_ptr<FilterNode> a, std::unique_ptr<FilterNode> b)
        : lhs_(std::move(a)), rhs_(std::move(b)) {}
    bool matches(const Record& r) const override {
        return lhs_->matches(r) && rhs_->matches(r);
    }
};

template<KeyedRecord R>
uint32_t digest_records(std::span<const R> recs, uint32_t seed) {
    uint32_t h = seed;
    for (int idx = 1; const R& r : recs) {
        h = (h ^ (uint32_t)(r.key.region * 17 + r.key.severity * 31 + idx)) * 16777619u;
        h = (h ^ (uint32_t)(r.code * 7 + r.latency_us + r.bytes)) * 16777619u;
        ++idx;
    }
    return h;
}

} // namespace telemetry::query::v2

int main() {
    using namespace telemetry::query::v2;
    using enum Severity;

    ParseConfig cfg = { .min_latency = 5, .max_latency = 5000, .default_region = 9 };

    const char* raw_log =
        "# header comment\n"
        "2,WRN,503,420,1024\n"
        "1,INF,200,18,512\n"
        "1,ERR,500,6200,2048\n"
        "bad,line,here\n"
        "2,ERR,504,910,4096\n"
        "0,WRN,429,250,768\n"
        "1,DBG,200,2,128\n"
        "2,INF,200,75,640\n"
        "1,WRN,408,330,1536\n"
        "3,ERR,502,1250,3072\n"
        "2,WRN,429,420,900\n"
        "3,INF,201,95,800\n";

    std::string_view log_sv(raw_log);
    std::vector<Record> records;
    size_t pos = 0;
    while (pos < log_sv.size()) {
        size_t nl = log_sv.find('\n', pos);
        std::string_view line = (nl == std::string_view::npos)
            ? log_sv.substr(pos)
            : log_sv.substr(pos, nl - pos);
        pos = (nl == std::string_view::npos) ? log_sv.size() : nl + 1;
        auto parsed = parse_record(line, cfg);
        if (parsed) {
            records.push_back(*parsed);
        }
    }

    // Sort all valid records using synthesized C++20 defaulted operator<=>!
    std::sort(records.begin(), records.end());

    // Build polymorphic unique_ptr filter tree: severity >= Warn && latency in [200, 5000]
    std::unique_ptr<FilterNode> f_sev(new MinSeverityFilter(Warn));
    std::unique_ptr<FilterNode> f_lat(new LatencyRangeFilter(200, 5000));
    auto combined = std::make_unique<AndFilter>(std::move(f_sev), std::move(f_lat));

    std::vector<int> matched_lats;
    int matched_bytes = 0;
    for (int rank = 0; const Record& r : records) {
        if (combined->matches(r)) {
            matched_lats.push_back(r.latency_us);
            matched_bytes += r.bytes + rank;
        }
        ++rank;
    }

    int sum_lat = std::accumulate(matched_lats.begin(), matched_lats.end(), 0);
    // C++17 CTAD
    SummaryBox box(sum_lat, (int)matched_lats.size());

    int err_cnt = (int)std::count_if(records.begin(), records.end(), [](const Record& r) {
        return r.key.severity == (int)Severity::Error;
    });

    std::span<const Record> all_span(records.data(), records.size());
    uint32_t dig = digest_records(all_span, g_base_seed ^ (uint32_t)g_schema_version);

    int cmp_check = (records.front() < records.back() && records.front() != records.back()) ? 1 : 0;

    printf("rw05:%d,%d,%d,%d,%d,%d,%u\n",
           (int)records.size(),
           (int)matched_lats.size(),
           box.avg_trunc(),
           matched_bytes,
           err_cnt,
           cmp_check,
           dig);
    return 0;
}
