// Real-world ISO C++23 workload: 2D `std::mdspan` Jacobi/Laplacian stencil +
// `[[assume]]` bounds hints + `std::expected` pipeline + `<bit>` + deducing `this`.
#include <bit>
#include <expected>
#include <mdspan>
#include <numbers>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static constexpr size_t GRID_N = 64uz;
static double g_buf_a[GRID_N * GRID_N];
static double g_buf_b[GRID_N * GRID_N];

using GridSpan = std::mdspan<double, std::extents<size_t, GRID_N, GRID_N>>;

struct StencilStepper {
    double omega;

    std::expected<double, int> step_grid(
        this const StencilStepper& self,
        GridSpan src,
        GridSpan dst
    ) {
        size_t rows = src.extent(0);
        size_t cols = src.extent(1);
        if (rows < 3uz || cols < 3uz) return std::unexpected(-1);
        [[assume(rows == GRID_N)]];
        [[assume(cols == GRID_N)]];
        double w = self.omega;
        double inv = 1.0 - w;
        double energy = 0.0;
        for (size_t i = 1uz; i + 1uz < rows; ++i) {
            for (size_t j = 1uz; j + 1uz < cols; ++j) {
                double avg = 0.25 * (src[i - 1uz, j] + src[i + 1uz, j] + src[i, j - 1uz] + src[i, j + 1uz]);
                double v = inv * src[i, j] + w * avg;
                dst[i, j] = v;
                energy += v * v;
            }
        }
        return energy;
    }
};

static uint64_t hash_grid(GridSpan g) {
    uint64_t h = 14695981039346656037ULL;
    size_t rows = g.extent(0);
    size_t cols = g.extent(1);
    [[assume(rows == GRID_N)]];
    [[assume(cols == GRID_N)]];
    for (size_t i = 0uz; i < rows; ++i) {
        for (size_t j = 0uz; j < cols; ++j) {
            int64_t q = (int64_t)(g[i, j] * 10000.0);
            uint32_t lo = (uint32_t)((uint64_t)q & 0xFFFFFFFFULL);
            uint32_t mixed = std::rotl(lo ^ 0x9e3779b9u, 7);
            h ^= (uint64_t)mixed + (uint64_t)std::popcount(mixed);
            h *= 1099511628211ULL;
        }
    }
    return h;
}

int main() {
    GridSpan a(g_buf_a);
    GridSpan b(g_buf_b);
    const double pi_scale = std::numbers::pi * 0.01;
    for (size_t i = 0uz; i < GRID_N; ++i) {
        for (size_t j = 0uz; j < GRID_N; ++j) {
            double v = (i == 0uz || j == 0uz || i + 1uz == GRID_N || j + 1uz == GRID_N)
                ? (double)(i + j) * pi_scale
                : 0.25 * (double)((i * 7uz + j * 13uz) & 31uz);
            a[i, j] = v;
            b[i, j] = v;
        }
    }

    StencilStepper stepper{0.75};
    double last_energy = 0.0;
    for (int iter = 0; iter < 400; ++iter) {
        auto r1 = stepper.step_grid(a, b);
        if (!r1.has_value()) return 1;
        auto r2 = stepper.step_grid(b, a);
        if (!r2.has_value()) return 2;
        last_energy = r2.value();
    }

    auto scaled = std::expected<long long, int>((long long)(last_energy * 10.0))
        .transform([](long long x) { return x / 100LL; });
    uint64_t h = hash_grid(a);
    uint32_t bc = std::bit_cast<uint32_t>(1.5f);
    printf("rw07:e=%lld,h=%016llx,bc=%08x,ok=%d\n",
           (long long)scaled.value(), (unsigned long long)h, bc, (int)scaled.has_value());
    return 0;
}
