#include <cstdio>
#include <compare>

struct Point {
    int x;
    int y;
    auto operator<=>(const Point&) const = default;
};

struct Segment {
    Point a;
    Point b;
    auto operator<=>(const Segment&) const = default;
};

struct Priority {
    int rank;
    int tag;
    std::strong_ordering operator<=>(const Priority& o) const {
        if (rank < o.rank) return std::strong_ordering::less;
        if (rank > o.rank) return std::strong_ordering::greater;
        return std::strong_ordering::equal;
    }
    bool operator==(const Priority& o) const {
        return rank == o.rank;
    }
};

int main() {
    Point p1{1, 2};
    Point p2{1, 5};
    Point p3{1, 2};
    Point p4{2, 0};

    // Synthesized ==, !=, <, <=, >, >= from defaulted <=>
    int eq1 = (p1 == p3) ? 1 : 0;
    int ne1 = (p1 != p2) ? 1 : 0;
    int lt1 = (p1 < p2) ? 1 : 0;
    int lt2 = (p2 < p4) ? 1 : 0;
    int ge1 = (p4 >= p2) ? 1 : 0;
    int gt1 = (p1 > p2) ? 1 : 0;
    int ord_lt = ((p1 <=> p2) < 0) ? 1 : 0;
    int ord_eq = ((p1 <=> p3) == 0) ? 1 : 0;
    int ord_gt = ((p4 <=> p1) > 0) ? 1 : 0;

    // Nested defaulted <=>
    Segment s1{{1, 2}, {3, 4}};
    Segment s2{{1, 2}, {3, 9}};
    Segment s3{{1, 2}, {3, 4}};
    int seg_lt = (s1 < s2) ? 1 : 0;
    int seg_eq = (s1 == s3) ? 1 : 0;
    int seg_ne = (s1 != s2) ? 1 : 0;

    // Explicit <=> + rewritten relational operators
    Priority r1{1, 99};
    Priority r2{1, 10};
    Priority r3{5, 1};
    int pr_eq = (r1 == r2) ? 1 : 0;
    int pr_ne = (r1 != r3) ? 1 : 0;
    int pr_lt = (r1 < r3) ? 1 : 0;
    int pr_gt = (r3 > r2) ? 1 : 0;
    int pr_le = (r1 <= r2) ? 1 : 0;

    // Scalar <=>
    int sc1 = std::is_lt(10 <=> 20) ? 1 : 0;
    int sc2 = std::is_eq(20 <=> 20) ? 1 : 0;
    int sc3 = std::is_gt(30 <=> 20) ? 1 : 0;

    printf("sp:%d%d%d%d%d%d,%d%d%d;%d%d%d;%d%d%d%d%d;%d%d%d\n",
           eq1, ne1, lt1, lt2, ge1, gt1,
           ord_lt, ord_eq, ord_gt,
           seg_lt, seg_eq, seg_ne,
           pr_eq, pr_ne, pr_lt, pr_gt, pr_le,
           sc1, sc2, sc3);
    return 0;
}
