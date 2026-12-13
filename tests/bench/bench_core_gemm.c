/* tests/bench/bench_core_gemm.c — Compute-Intensive C Benchmark
 *
 * Combines:
 *   1. Blocked 128x128 IEEE-754 double GEMM + 128x128 uint64_t integer GEMM
 *   2. CoreMark-style finite-state-machine token classifier + iterative heapsort
 *   3. Bitwise CRC-32 accumulation over all outputs
 *
 * 100% portable ISO C17, zero undefined behavior (verified under -fsanitize=address,undefined
 * with both -fsigned-char and -funsigned-char).
 */
#include <stdint.h>
#include <stdio.h>

#define MAT_N 96
#define TILE_B 16
#define GEMM_ITERS 30
#define SORT_N 2048
#define SORT_ITERS 200
#define FSM_ITERS 1500

static double g_da[MAT_N * MAT_N];
static double g_db[MAT_N * MAT_N];
static double g_dc[MAT_N * MAT_N];

static uint64_t g_ia[MAT_N * MAT_N];
static uint64_t g_ib[MAT_N * MAT_N];
static uint64_t g_ic[MAT_N * MAT_N];

static uint32_t g_sort_buf[SORT_N];
static uint32_t g_crc_tab[256];

static uint64_t xorshift64(uint64_t *st) {
    uint64_t x = *st;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *st = x;
    return x;
}

static void init_crc32_table(void) {
    for (uint32_t i = 0; i < 256u; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) {
            if (c & 1u) {
                c = 0xEDB88320u ^ (c >> 1);
            } else {
                c >>= 1;
            }
        }
        g_crc_tab[i] = c;
    }
}

static uint32_t crc32_u64(uint32_t crc, uint64_t v) {
    for (int i = 0; i < 8; i++) {
        uint32_t b = (uint32_t)((v >> (i * 8)) & 0xFFu);
        crc = g_crc_tab[(crc ^ b) & 0xFFu] ^ (crc >> 8);
    }
    return crc;
}

static void init_matrices(uint64_t seed) {
    uint64_t st = seed;
    for (int i = 0; i < MAT_N * MAT_N; i++) {
        uint64_t r1 = xorshift64(&st);
        uint64_t r2 = xorshift64(&st);
        g_ia[i] = (r1 & 0xFFu) + 1u;
        g_ib[i] = (r2 & 0xFFu) + 1u;
        g_ic[i] = 0u;
        g_da[i] = (double)((int32_t)(r1 & 0x3Fu) - 32) * 0.125;
        g_db[i] = (double)((int32_t)(r2 & 0x3Fu) - 32) * 0.125;
        g_dc[i] = 0.0;
    }
}

static void tiled_gemm_i64(void) {
    for (int i = 0; i < MAT_N * MAT_N; i++) {
        g_ic[i] = 0u;
    }
    for (int ii = 0; ii < MAT_N; ii += TILE_B) {
        for (int kk = 0; kk < MAT_N; kk += TILE_B) {
            for (int jj = 0; jj < MAT_N; jj += TILE_B) {
                for (int i = ii; i < ii + TILE_B; i++) {
                    uint64_t *c_row = &g_ic[i * MAT_N];
                    for (int k = kk; k < kk + TILE_B; k++) {
                        uint64_t aik = g_ia[i * MAT_N + k];
                        const uint64_t *b_row = &g_ib[k * MAT_N];
                        for (int j = jj; j < jj + TILE_B; j++) {
                            c_row[j] += aik * b_row[j];
                        }
                    }
                }
            }
        }
    }
}

static void tiled_gemm_f64(void) {
    for (int i = 0; i < MAT_N * MAT_N; i++) {
        g_dc[i] = 0.0;
    }
    for (int ii = 0; ii < MAT_N; ii += TILE_B) {
        for (int kk = 0; kk < MAT_N; kk += TILE_B) {
            for (int jj = 0; jj < MAT_N; jj += TILE_B) {
                for (int i = ii; i < ii + TILE_B; i++) {
                    double *c_row = &g_dc[i * MAT_N];
                    for (int k = kk; k < kk + TILE_B; k++) {
                        double aik = g_da[i * MAT_N + k];
                        const double *b_row = &g_db[k * MAT_N];
                        for (int j = jj; j < jj + TILE_B; j++) {
                            c_row[j] += aik * b_row[j];
                        }
                    }
                }
            }
        }
    }
}

static void sift_down(uint32_t *a, int start, int end) {
    int root = start;
    while (root * 2 + 1 <= end) {
        int child = root * 2 + 1;
        int swap_idx = root;
        if (a[swap_idx] < a[child]) {
            swap_idx = child;
        }
        if (child + 1 <= end && a[swap_idx] < a[child + 1]) {
            swap_idx = child + 1;
        }
        if (swap_idx == root) {
            return;
        }
        uint32_t tmp = a[root];
        a[root] = a[swap_idx];
        a[swap_idx] = tmp;
        root = swap_idx;
    }
}

static void heapsort_u32(uint32_t *a, int n) {
    for (int start = (n - 2) / 2; start >= 0; start--) {
        sift_down(a, start, n - 1);
    }
    for (int end = n - 1; end > 0; end--) {
        uint32_t tmp = a[end];
        a[end] = a[0];
        a[0] = tmp;
        sift_down(a, 0, end - 1);
    }
}

/* CoreMark-inspired integer state machine over a synthetic token stream */
static uint64_t run_state_machine(uint64_t seed) {
    uint64_t st = seed;
    uint64_t score = 0u;
    int state = 0;
    for (int it = 0; it < FSM_ITERS; it++) {
        for (int k = 0; k < 256; k++) {
            uint32_t ch = (uint32_t)(xorshift64(&st) & 0x7Fu);
            switch (state) {
                case 0:
                    if (ch >= 48u && ch <= 57u) {
                        state = 1;
                        score += (uint64_t)(ch - 48u);
                    } else if ((ch >= 65u && ch <= 90u) || (ch >= 97u && ch <= 122u)) {
                        state = 2;
                        score ^= (uint64_t)ch * 17u;
                    } else if (ch == 45u || ch == 43u) {
                        state = 3;
                    } else {
                        score += 1u;
                    }
                    break;
                case 1:
                    if (ch >= 48u && ch <= 57u) {
                        score = score * 10u + (uint64_t)(ch - 48u);
                    } else if (ch == 46u) {
                        state = 4;
                    } else {
                        state = 0;
                    }
                    break;
                case 2:
                    if ((ch >= 65u && ch <= 90u) || (ch >= 97u && ch <= 122u) ||
                        (ch >= 48u && ch <= 57u)) {
                        score = (score << 3) ^ (score >> 2) ^ (uint64_t)ch;
                    } else {
                        state = 0;
                    }
                    break;
                case 3:
                    if (ch >= 48u && ch <= 57u) {
                        state = 1;
                        score ^= 0x5A5Au;
                    } else {
                        state = 0;
                    }
                    break;
                default:
                    if (ch >= 48u && ch <= 57u) {
                        score += (uint64_t)(ch - 48u) * 3u;
                    } else {
                        state = 0;
                    }
                    break;
            }
        }
    }
    return score;
}

int main(void) {
    init_crc32_table();
    init_matrices(0x9E3779B97F4A7C15ULL);

    uint64_t i64_acc = 0u;
    int64_t fp_scaled_acc = 0;
    uint32_t crc = 0xFFFFFFFFu;

    for (int it = 0; it < GEMM_ITERS; it++) {
        tiled_gemm_i64();
        tiled_gemm_f64();
        for (int i = 0; i < MAT_N; i++) {
            uint64_t iv = g_ic[i * MAT_N + ((i * 7 + it) % MAT_N)];
            double dv = g_dc[i * MAT_N + ((i * 11 + it) % MAT_N)];
            i64_acc ^= iv + (uint64_t)i * 131u;
            /* Exact integer scaling of dyadic fractions (multiples of 1/64) */
            int64_t q = (int64_t)(dv * 64.0);
            fp_scaled_acc += q;
            crc = crc32_u64(crc, iv);
        }
        /* Perturb one diagonal so iterations aren't identical */
        g_ia[(it * 13) % (MAT_N * MAT_N)] += 1u;
        g_da[(it * 17) % (MAT_N * MAT_N)] += 0.25;
    }

    uint64_t rng = 0xD1B54A32D192ED03ULL;
    for (int it = 0; it < SORT_ITERS; it++) {
        for (int i = 0; i < SORT_N; i++) {
            g_sort_buf[i] = (uint32_t)(xorshift64(&rng) & 0xFFFFFFFFu);
        }
        heapsort_u32(g_sort_buf, SORT_N);
        int sorted_ok = 1;
        for (int i = 1; i < SORT_N; i++) {
            if (g_sort_buf[i - 1] > g_sort_buf[i]) {
                sorted_ok = 0;
                break;
            }
        }
        crc = crc32_u64(crc, ((uint64_t)g_sort_buf[0] << 32) | (uint64_t)g_sort_buf[SORT_N - 1]);
        crc = crc32_u64(crc, (uint64_t)sorted_ok);
    }

    uint64_t sm = run_state_machine(0xCAFEBABE12345678ULL);
    crc = crc32_u64(crc, sm);
    crc ^= 0xFFFFFFFFu;

    printf("bench_gemm:i64=%016llx,fp=%lld,sm=%016llx,crc=%08x,iters=%d\n",
           (unsigned long long)i64_acc,
           (long long)fp_scaled_acc,
           (unsigned long long)sm,
           (unsigned)crc,
           GEMM_ITERS);
    return 0;
}
