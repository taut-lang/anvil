/* tests/bench/bench_sha256_sort.c — Bulk SHA-256 + Introsort/Quicksort + Radix Sort Kernel
 *
 * Stresses 32-bit unsigned bit-rotation arithmetic (FIPS 180-4 SHA-256), recursive
 * Lomuto/Hoare quicksort, and multi-pass 8-bit LSB radix sort on 131,072 uint32_t keys.
 * 100% portable ISO C17, zero undefined behavior.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SORT_N 131072
#define SHA_BLOCKS 24576 /* 1.5 MiB hashed */

static const uint32_t K256[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

static uint32_t g_a[SORT_N];
static uint32_t g_b[SORT_N];
static uint32_t g_tmp[SORT_N];
static uint8_t g_msg[64];

static inline uint32_t rotr32(uint32_t x, unsigned int n) {
    return (x >> n) | (x << (32u - n));
}

static void sha256_compress(uint32_t st[8], const uint8_t blk[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i) {
        w[i] = ((uint32_t)blk[i * 4] << 24) |
               ((uint32_t)blk[i * 4 + 1] << 16) |
               ((uint32_t)blk[i * 4 + 2] << 8) |
               ((uint32_t)blk[i * 4 + 3]);
    }
    for (int i = 16; i < 64; ++i) {
        uint32_t s0 = rotr32(w[i - 15], 7u) ^ rotr32(w[i - 15], 18u) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17u) ^ rotr32(w[i - 2], 19u) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = st[0], b = st[1], c = st[2], d = st[3];
    uint32_t e = st[4], f = st[5], g = st[6], h = st[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t S1 = rotr32(e, 6u) ^ rotr32(e, 11u) ^ rotr32(e, 25u);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + K256[i] + w[i];
        uint32_t S0 = rotr32(a, 2u) ^ rotr32(a, 13u) ^ rotr32(a, 22u);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    st[0] += a; st[1] += b; st[2] += c; st[3] += d;
    st[4] += e; st[5] += f; st[6] += g; st[7] += h;
}

static void qsort_u32(uint32_t *arr, int lo, int hi) {
    while (lo < hi) {
        int mid = lo + ((hi - lo) >> 1);
        uint32_t piv = arr[mid];
        int i = lo, j = hi;
        while (i <= j) {
            while (arr[i] < piv) ++i;
            while (arr[j] > piv) --j;
            if (i <= j) {
                uint32_t t = arr[i]; arr[i] = arr[j]; arr[j] = t;
                ++i; --j;
            }
        }
        if (j - lo < hi - i) {
            if (lo < j) qsort_u32(arr, lo, j);
            lo = i;
        } else {
            if (i < hi) qsort_u32(arr, i, hi);
            hi = j;
        }
    }
}

static void radix_sort_u32(uint32_t *src, uint32_t *dst, int n) {
    uint32_t counts[256];
    for (int pass = 0; pass < 4; ++pass) {
        unsigned int shift = (unsigned int)(pass * 8);
        for (int i = 0; i < 256; ++i) counts[i] = 0u;
        for (int i = 0; i < n; ++i) counts[(src[i] >> shift) & 0xFFu]++;
        uint32_t sum = 0u;
        for (int i = 0; i < 256; ++i) {
            uint32_t c = counts[i];
            counts[i] = sum;
            sum += c;
        }
        for (int i = 0; i < n; ++i) {
            uint32_t v = src[i];
            dst[counts[(v >> shift) & 0xFFu]++] = v;
        }
        uint32_t *sw = src; src = dst; dst = sw;
    }
}

int main(void) {
    uint32_t st[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    for (int i = 0; i < 64; ++i) g_msg[i] = (uint8_t)(i * 37 + 13);
    for (int b = 0; b < SHA_BLOCKS; ++b) {
        g_msg[0] = (uint8_t)(b & 0xFF);
        g_msg[1] = (uint8_t)((b >> 8) & 0xFF);
        g_msg[63] ^= (uint8_t)(st[0] & 0xFFu);
        sha256_compress(st, g_msg);
    }

    uint64_t rng = 0x9E3779B97F4A7C15ULL;
    for (int i = 0; i < SORT_N; ++i) {
        rng ^= rng << 13;
        rng ^= rng >> 7;
        rng ^= rng << 17;
        uint32_t v = (uint32_t)(rng & 0xFFFFFFFFULL);
        g_a[i] = v;
        g_b[i] = v;
    }
    qsort_u32(g_a, 0, SORT_N - 1);
    radix_sort_u32(g_b, g_tmp, SORT_N);

    int eq_ok = 1;
    uint64_t chk = 0;
    for (int i = 0; i < SORT_N; ++i) {
        if (g_a[i] != g_b[i]) eq_ok = 0;
        if (i > 0 && g_a[i - 1] > g_a[i]) eq_ok = 0;
        chk = (chk * 1315423911ULL) ^ (uint64_t)g_a[i];
    }

    printf("sha_sort:h=%08x%08x%08x%08x|ok=%d|chk=%016llx\n",
           st[0], st[1], st[2], st[3], eq_ok, (unsigned long long)chk);
    return 0;
}
