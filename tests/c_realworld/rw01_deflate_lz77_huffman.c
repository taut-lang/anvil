/*
 * rw01_deflate_lz77_huffman.c — Real-World Pure-C Workload #1
 * Complete IEEE 802.3 CRC-32 + LZ77 Sliding-Window Compressor + Canonical Huffman
 * Bit-Stream Encoder & Decoder (RFC 1951 architecture).
 *
 * Self-contained standard ISO C17 (zero external dependencies beyond libc).
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * 1. IEEE 802.3 CRC-32 (0xEDB88320 reflected polynomial)
 * ========================================================================= */
static uint32_t g_crc_table[256];
static bool g_crc_ready = false;

static void crc32_init(void) {
    if (g_crc_ready) return;
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) {
            if (c & 1u) {
                c = 0xEDB88320u ^ (c >> 1);
            } else {
                c >>= 1;
            }
        }
        g_crc_table[i] = c;
    }
    g_crc_ready = true;
}

static uint32_t crc32_compute(const uint8_t *data, size_t len) {
    crc32_init();
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        c = g_crc_table[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

/* =========================================================================
 * 2. Bit-Stream Reader / Writer (LSB-first, RFC 1951 convention)
 * ========================================================================= */
typedef struct {
    uint8_t *buf;
    size_t   cap;
    size_t   byte_pos;
    uint64_t bit_buf;
    int      bit_cnt;
} BitWriter;

static void bw_init(BitWriter *bw, uint8_t *buf, size_t cap) {
    bw->buf = buf;
    bw->cap = cap;
    bw->byte_pos = 0;
    bw->bit_buf = 0;
    bw->bit_cnt = 0;
}

static void bw_put(BitWriter *bw, uint32_t val, int nbits) {
    uint64_t mask = (1ULL << nbits) - 1ULL;
    bw->bit_buf |= ((uint64_t)val & mask) << bw->bit_cnt;
    bw->bit_cnt += nbits;
    while (bw->bit_cnt >= 8) {
        if (bw->byte_pos < bw->cap) {
            bw->buf[bw->byte_pos++] = (uint8_t)(bw->bit_buf & 0xFFu);
        }
        bw->bit_buf >>= 8;
        bw->bit_cnt -= 8;
    }
}

static size_t bw_flush(BitWriter *bw) {
    if (bw->bit_cnt > 0) {
        if (bw->byte_pos < bw->cap) {
            bw->buf[bw->byte_pos++] = (uint8_t)(bw->bit_buf & 0xFFu);
        }
        bw->bit_buf = 0;
        bw->bit_cnt = 0;
    }
    return bw->byte_pos;
}

typedef struct {
    const uint8_t *buf;
    size_t         len;
    size_t         byte_pos;
    uint64_t       bit_buf;
    int            bit_cnt;
} BitReader;

static void br_init(BitReader *br, const uint8_t *buf, size_t len) {
    br->buf = buf;
    br->len = len;
    br->byte_pos = 0;
    br->bit_buf = 0;
    br->bit_cnt = 0;
}

static uint32_t br_get(BitReader *br, int nbits) {
    while (br->bit_cnt < nbits) {
        uint64_t b = (br->byte_pos < br->len) ? (uint64_t)br->buf[br->byte_pos++] : 0ULL;
        br->bit_buf |= b << br->bit_cnt;
        br->bit_cnt += 8;
    }
    uint64_t mask = (1ULL << nbits) - 1ULL;
    uint32_t out = (uint32_t)(br->bit_buf & mask);
    br->bit_buf >>= nbits;
    br->bit_cnt -= nbits;
    return out;
}

/* =========================================================================
 * 3. Canonical Huffman Tree Builder & Prefix Codec (288-symbol alphabet)
 *    0..255   = literal byte
 *    256      = end-of-block (EOB)
 *    257..287 = LZ77 match lengths (3..33)
 * ========================================================================= */
#define NUM_SYMS    288
#define MAX_CODEBIT 15
#define EOB_SYM     256
#define MATCH_BASE  257
#define MIN_MATCH   3
#define MAX_MATCH   33
#define WINDOW_MAX  4095

typedef struct {
    uint32_t freq;
    int16_t  left;
    int16_t  right;
    int16_t  parent;
} HNode;

typedef struct {
    int lengths[NUM_SYMS];
    int codes[NUM_SYMS];
    int count[MAX_CODEBIT + 1];
    int sorted_syms[NUM_SYMS];
} HuffTable;

static void huff_build_canonical(HuffTable *ht) {
    int next_code[MAX_CODEBIT + 1];
    int offs[MAX_CODEBIT + 1];
    memset(ht->count, 0, sizeof(ht->count));
    memset(next_code, 0, sizeof(next_code));
    memset(offs, 0, sizeof(offs));

    for (int s = 0; s < NUM_SYMS; s++) {
        int l = ht->lengths[s];
        if (l > 0 && l <= MAX_CODEBIT) {
            ht->count[l]++;
        }
    }
    int code = 0;
    int total = 0;
    for (int bits = 1; bits <= MAX_CODEBIT; bits++) {
        code = (code + ht->count[bits - 1]) << 1;
        next_code[bits] = code;
        offs[bits] = total;
        total += ht->count[bits];
    }
    for (int s = 0; s < NUM_SYMS; s++) {
        int len = ht->lengths[s];
        if (len > 0 && len <= MAX_CODEBIT) {
            ht->codes[s] = next_code[len]++;
            ht->sorted_syms[offs[len]++] = s;
        } else {
            ht->codes[s] = 0;
        }
    }
}

static void huff_from_freqs(const uint32_t freqs[NUM_SYMS], HuffTable *ht) {
    HNode nodes[NUM_SYMS * 2];
    int active[NUM_SYMS];
    int n_active = 0;

    memset(ht->lengths, 0, sizeof(ht->lengths));
    for (int s = 0; s < NUM_SYMS; s++) {
        nodes[s].freq = freqs[s];
        nodes[s].left = -1;
        nodes[s].right = -1;
        nodes[s].parent = -1;
        if (freqs[s] > 0) {
            active[n_active++] = s;
        }
    }
    if (n_active == 0) {
        ht->lengths[EOB_SYM] = 1;
        huff_build_canonical(ht);
        return;
    }
    if (n_active == 1) {
        ht->lengths[active[0]] = 1;
        huff_build_canonical(ht);
        return;
    }

    int next_node = NUM_SYMS;
    while (n_active > 1) {
        int i1 = 0, i2 = 1;
        if (nodes[active[i2]].freq < nodes[active[i1]].freq) {
            int tmp = i1; i1 = i2; i2 = tmp;
        }
        for (int k = 2; k < n_active; k++) {
            uint32_t fk = nodes[active[k]].freq;
            if (fk < nodes[active[i1]].freq) {
                i2 = i1;
                i1 = k;
            } else if (fk < nodes[active[i2]].freq) {
                i2 = k;
            }
        }
        int a = active[i1];
        int b = active[i2];
        int p = next_node++;
        nodes[p].freq = nodes[a].freq + nodes[b].freq;
        nodes[p].left = (int16_t)a;
        nodes[p].right = (int16_t)b;
        nodes[p].parent = -1;
        nodes[a].parent = (int16_t)p;
        nodes[b].parent = (int16_t)p;
        active[i1] = p;
        active[i2] = active[n_active - 1];
        n_active--;
    }

    int max_depth = 0;
    for (int s = 0; s < NUM_SYMS; s++) {
        if (freqs[s] == 0) continue;
        int d = 0;
        int cur = s;
        while (nodes[cur].parent >= 0) {
            d++;
            cur = nodes[cur].parent;
        }
        if (d > MAX_CODEBIT) d = MAX_CODEBIT;
        if (d > max_depth) max_depth = d;
        ht->lengths[s] = d;
    }
    (void)max_depth;
    huff_build_canonical(ht);
}

/* Authentic RFC 1951 canonical Huffman prefix-range decoder (O(code_len), zero linear scan!) */
static int huff_decode_sym(BitReader *br, const HuffTable *ht) {
    int code = 0;
    int first = 0;
    int index = 0;
    for (int len = 1; len <= MAX_CODEBIT; len++) {
        code |= (int)br_get(br, 1);
        int count = ht->count[len];
        if (code - count < first) {
            return ht->sorted_syms[index + (code - first)];
        }
        index += count;
        first += count;
        first <<= 1;
        code <<= 1;
    }
    return -1;
}

/* =========================================================================
 * 4. LZ77 + Canonical Huffman Compress & Decompress
 * ========================================================================= */
typedef struct {
    uint16_t sym;
    uint16_t dist;
} LzTok;

static size_t lz_huff_compress(const uint8_t *in, size_t in_len, uint8_t *out, size_t out_cap) {
    LzTok *toks = (LzTok *)malloc((in_len + 2) * sizeof(LzTok));
    uint32_t freqs[NUM_SYMS];
    memset(freqs, 0, sizeof(freqs));

    size_t ntok = 0;
    size_t pos = 0;
    while (pos < in_len) {
        size_t best_len = 0;
        size_t best_dist = 0;
        size_t win_start = (pos > WINDOW_MAX) ? (pos - WINDOW_MAX) : 0;
        size_t max_l = in_len - pos;
        if (max_l > MAX_MATCH) max_l = MAX_MATCH;

        if (max_l >= MIN_MATCH) {
            for (size_t cand = pos; cand > win_start; ) {
                cand--;
                if (in[cand] != in[pos] || in[cand + 1] != in[pos + 1] || in[cand + 2] != in[pos + 2]) {
                    continue;
                }
                size_t l = 3;
                while (l < max_l && in[cand + l] == in[pos + l]) {
                    l++;
                }
                if (l > best_len) {
                    best_len = l;
                    best_dist = pos - cand;
                    if (best_len == max_l) break;
                }
            }
        }

        if (best_len >= MIN_MATCH) {
            uint16_t sym = (uint16_t)(MATCH_BASE + (best_len - MIN_MATCH));
            toks[ntok].sym = sym;
            toks[ntok].dist = (uint16_t)best_dist;
            ntok++;
            freqs[sym]++;
            pos += best_len;
        } else {
            uint16_t sym = in[pos];
            toks[ntok].sym = sym;
            toks[ntok].dist = 0;
            ntok++;
            freqs[sym]++;
            pos++;
        }
    }
    toks[ntok].sym = EOB_SYM;
    toks[ntok].dist = 0;
    ntok++;
    freqs[EOB_SYM]++;

    HuffTable ht;
    huff_from_freqs(freqs, &ht);

    BitWriter bw;
    bw_init(&bw, out, out_cap);

    /* Header: 4-bit code lengths for all 288 symbols */
    for (int s = 0; s < NUM_SYMS; s++) {
        bw_put(&bw, (uint32_t)ht.lengths[s], 4);
    }
    /* Encoded LZ77 + Canonical Huffman payload (MSB-first prefix code bits) */
    for (size_t i = 0; i < ntok; i++) {
        uint16_t sym = toks[i].sym;
        int code = ht.codes[sym];
        int clen = ht.lengths[sym];
        for (int b = clen - 1; b >= 0; b--) {
            bw_put(&bw, (uint32_t)((code >> b) & 1), 1);
        }
        if (sym >= MATCH_BASE) {
            bw_put(&bw, (uint32_t)(toks[i].dist - 1u), 12);
        }
    }
    size_t comp_len = bw_flush(&bw);
    free(toks);
    return comp_len;
}

static size_t lz_huff_decompress(const uint8_t *in, size_t in_len, uint8_t *out, size_t out_cap) {
    BitReader br;
    br_init(&br, in, in_len);

    HuffTable ht;
    memset(&ht, 0, sizeof(ht));
    for (int s = 0; s < NUM_SYMS; s++) {
        ht.lengths[s] = (int)br_get(&br, 4);
    }
    huff_build_canonical(&ht);

    size_t pos = 0;
    for (;;) {
        int sym = huff_decode_sym(&br, &ht);
        if (sym < 0 || sym == EOB_SYM) break;
        if (sym < 256) {
            if (pos < out_cap) out[pos++] = (uint8_t)sym;
        } else {
            size_t len = (size_t)(sym - MATCH_BASE) + MIN_MATCH;
            size_t dist = (size_t)br_get(&br, 12) + 1u;
            for (size_t k = 0; k < len; k++) {
                if (pos < out_cap && dist <= pos) {
                    out[pos] = out[pos - dist];
                    pos++;
                }
            }
        }
    }
    return pos;
}

int main(void) {
    /* 1. Verify official IEEE 802.3 CRC-32 test vector ("123456789" -> 0xCBF43926) */
    const char *vec = "123456789";
    uint32_t vec_crc = crc32_compute((const uint8_t *)vec, 9);

    /* 2. Build realistic structured JSON/log telemetry payload (~3464 bytes) */
    uint8_t raw[4096];
    size_t raw_len = 0;
    const char *chunks[4] = {
        "{\"service\":\"carve-cc\",\"stage\":\"lowering\",\"status\":\"ok\",\"pass\":",
        ",\"metrics\":{\"nodes\":1024,\"blocks\":64,\"verified\":true,\"target\":\"kova\"}}\n",
        "INFO [carve::ir] lowered function block_entry -> kir_v0.1 (zero-llvm, formally-checked)\n",
        "WARN [carve::opt] constant fold & dead-code sweep converged in 2 iterations!\n"
    };
    for (int i = 0; i < 16; i++) {
        const char *c0 = chunks[0];
        size_t l0 = strlen(c0);
        memcpy(raw + raw_len, c0, l0);
        raw_len += l0;
        raw[raw_len++] = (uint8_t)('0' + (i % 10));
        const char *c1 = chunks[1];
        size_t l1 = strlen(c1);
        memcpy(raw + raw_len, c1, l1);
        raw_len += l1;
        const char *c2 = chunks[2 + (i & 1)];
        size_t l2 = strlen(c2);
        memcpy(raw + raw_len, c2, l2);
        raw_len += l2;
    }

    uint32_t raw_crc = crc32_compute(raw, raw_len);
    uint8_t comp[4096];
    uint8_t dec[4096];
    size_t comp_len = lz_huff_compress(raw, raw_len, comp, sizeof(comp));
    size_t dec_len = lz_huff_decompress(comp, comp_len, dec, sizeof(dec));
    uint32_t dec_crc = crc32_compute(dec, dec_len);
    int eq1 = (dec_len == raw_len && memcmp(raw, dec, raw_len) == 0) ? 1 : 0;

    /* 3. Round-trip deterministic binary pseudo-random + run-length stream */
    uint8_t bin[1024];
    uint32_t rng = 0x12345678u;
    for (size_t i = 0; i < 1024; i++) {
        if ((i & 31u) < 20u) {
            bin[i] = (uint8_t)((i >> 5) * 7u);
        } else {
            rng = rng * 1664525u + 1013904223u;
            bin[i] = (uint8_t)((rng >> 24) & 0x3Fu);
        }
    }
    uint32_t bin_crc = crc32_compute(bin, 1024);
    size_t bcomp_len = lz_huff_compress(bin, 1024, comp, sizeof(comp));
    size_t bdec_len = lz_huff_decompress(comp, bcomp_len, dec, sizeof(dec));
    uint32_t bdec_crc = crc32_compute(dec, bdec_len);
    int eq2 = (bdec_len == 1024 && memcmp(bin, dec, 1024) == 0) ? 1 : 0;

    int ratio_ok = (comp_len * 100 < raw_len * 35) ? 1 : 0;
    printf("rw01_deflate:vec=%08x,raw=%u,comp=%u,ratio_ok=%d,eq1=%d,crc1=%08x,eq2=%d,crc2=%08x\n",
           vec_crc, (unsigned)raw_len, (unsigned)comp_len, ratio_ok, eq1,
           raw_crc ^ dec_crc, eq2, bin_crc ^ bdec_crc);
    return (vec_crc == 0xCBF43926u && eq1 && eq2 && ratio_ok) ? 0 : 1;
}
