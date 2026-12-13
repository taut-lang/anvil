/*
 * rw03_crypto_sha256_chacha20.c — Real-World Pure-C Workload #3
 * FIPS 180-4 SHA-256 + RFC 8439 ChaCha20 Stream Cipher + RFC 8439 Poly1305 MAC
 * Verified against official NIST FIPS 180-4 and IETF RFC 8439 test vectors!
 *
 * Self-contained standard ISO C17 (zero external dependencies beyond libc).
 */

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* =========================================================================
 * 1. FIPS 180-4 SHA-256
 * ========================================================================= */
static const uint32_t SHA256_K[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
    0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
    0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
    0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
    0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

typedef struct {
    uint32_t h[8];
    uint64_t total_len;
    uint8_t  buf[64];
    size_t   buf_len;
} Sha256Ctx;

static inline uint32_t rotr32(uint32_t x, int n) {
    return (x >> n) | (x << (32 - n));
}

static inline uint32_t rotl32(uint32_t x, int n) {
    return (x << n) | (x >> (32 - n));
}

static uint32_t load_be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16)
         | ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}

static void store_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static uint32_t load_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void store_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static void sha256_compress(Sha256Ctx *ctx, const uint8_t block[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = load_be32(block + i * 4);
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = ctx->h[0], b = ctx->h[1], c = ctx->h[2], d = ctx->h[3];
    uint32_t e = ctx->h[4], f = ctx->h[5], g = ctx->h[6], h = ctx->h[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + SHA256_K[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    ctx->h[0] += a; ctx->h[1] += b; ctx->h[2] += c; ctx->h[3] += d;
    ctx->h[4] += e; ctx->h[5] += f; ctx->h[6] += g; ctx->h[7] += h;
}

static void sha256_init(Sha256Ctx *ctx) {
    ctx->h[0] = 0x6a09e667u; ctx->h[1] = 0xbb67ae85u;
    ctx->h[2] = 0x3c6ef372u; ctx->h[3] = 0xa54ff53au;
    ctx->h[4] = 0x510e527fu; ctx->h[5] = 0x9b05688cu;
    ctx->h[6] = 0x1f83d9abu; ctx->h[7] = 0x5be0cd19u;
    ctx->total_len = 0;
    ctx->buf_len = 0;
}

static void sha256_update(Sha256Ctx *ctx, const uint8_t *data, size_t len) {
    ctx->total_len += (uint64_t)len;
    size_t i = 0;
    if (ctx->buf_len > 0) {
        while (i < len && ctx->buf_len < 64) {
            ctx->buf[ctx->buf_len++] = data[i++];
        }
        if (ctx->buf_len == 64) {
            sha256_compress(ctx, ctx->buf);
            ctx->buf_len = 0;
        }
    }
    while (i + 64 <= len) {
        sha256_compress(ctx, data + i);
        i += 64;
    }
    while (i < len) {
        ctx->buf[ctx->buf_len++] = data[i++];
    }
}

static void sha256_final(Sha256Ctx *ctx, uint8_t out[32]) {
    uint64_t bit_len = ctx->total_len * 8u;
    ctx->buf[ctx->buf_len++] = 0x80u;
    if (ctx->buf_len > 56) {
        while (ctx->buf_len < 64) ctx->buf[ctx->buf_len++] = 0;
        sha256_compress(ctx, ctx->buf);
        ctx->buf_len = 0;
    }
    while (ctx->buf_len < 56) ctx->buf[ctx->buf_len++] = 0;
    store_be32(ctx->buf + 56, (uint32_t)(bit_len >> 32));
    store_be32(ctx->buf + 60, (uint32_t)(bit_len & 0xFFFFFFFFu));
    sha256_compress(ctx, ctx->buf);
    for (int i = 0; i < 8; i++) {
        store_be32(out + i * 4, ctx->h[i]);
    }
}

/* =========================================================================
 * 2. RFC 8439 ChaCha20 Stream Cipher
 * ========================================================================= */
static void chacha_qr(uint32_t st[16], int a, int b, int c, int d) {
    st[a] += st[b]; st[d] ^= st[a]; st[d] = rotl32(st[d], 16);
    st[c] += st[d]; st[b] ^= st[c]; st[b] = rotl32(st[b], 12);
    st[a] += st[b]; st[d] ^= st[a]; st[d] = rotl32(st[d], 8);
    st[c] += st[d]; st[b] ^= st[c]; st[b] = rotl32(st[b], 7);
}

static void chacha20_block(const uint8_t key[32], uint32_t counter,
                           const uint8_t nonce[12], uint8_t out[64]) {
    uint32_t st[16];
    uint32_t w[16];
    st[0] = 0x61707865u;
    st[1] = 0x3320646eu;
    st[2] = 0x79622d32u;
    st[3] = 0x6b206574u;
    for (int i = 0; i < 8; i++) st[4 + i] = load_le32(key + i * 4);
    st[12] = counter;
    for (int i = 0; i < 3; i++) st[13 + i] = load_le32(nonce + i * 4);

    memcpy(w, st, sizeof(st));
    for (int r = 0; r < 10; r++) {
        chacha_qr(w, 0, 4,  8, 12);
        chacha_qr(w, 1, 5,  9, 13);
        chacha_qr(w, 2, 6, 10, 14);
        chacha_qr(w, 3, 7, 11, 15);
        chacha_qr(w, 0, 5, 10, 15);
        chacha_qr(w, 1, 6, 11, 12);
        chacha_qr(w, 2, 7,  8, 13);
        chacha_qr(w, 3, 4,  9, 14);
    }
    for (int i = 0; i < 16; i++) {
        store_le32(out + i * 4, w[i] + st[i]);
    }
}

static void chacha20_xor(const uint8_t key[32], uint32_t counter,
                         const uint8_t nonce[12], const uint8_t *in,
                         uint8_t *out, size_t len) {
    uint8_t ks[64];
    size_t pos = 0;
    while (pos < len) {
        chacha20_block(key, counter++, nonce, ks);
        size_t chunk = (len - pos < 64) ? (len - pos) : 64;
        for (size_t i = 0; i < chunk; i++) {
            out[pos + i] = in[pos + i] ^ ks[i];
        }
        pos += chunk;
    }
}

/* =========================================================================
 * 3. RFC 8439 Poly1305 One-Time Authenticator (26-bit limb arithmetic)
 * ========================================================================= */
static void poly1305_mac(const uint8_t key[32], const uint8_t *msg,
                         size_t len, uint8_t mac[16]) {
    uint32_t r0 = (load_le32(key + 0))        & 0x3ffffffu;
    uint32_t r1 = (load_le32(key + 3) >> 2)   & 0x3ffff03u;
    uint32_t r2 = (load_le32(key + 6) >> 4)   & 0x3ffc0ffu;
    uint32_t r3 = (load_le32(key + 9) >> 6)   & 0x3f03fffu;
    uint32_t r4 = (load_le32(key + 12) >> 8)  & 0x00fffffu;

    uint32_t s1 = r1 * 5u, s2 = r2 * 5u, s3 = r3 * 5u, s4 = r4 * 5u;
    uint32_t h0 = 0, h1 = 0, h2 = 0, h3 = 0, h4 = 0;

    size_t pos = 0;
    while (pos < len) {
        uint8_t blk[17];
        memset(blk, 0, sizeof(blk));
        size_t take = (len - pos >= 16) ? 16 : (len - pos);
        memcpy(blk, msg + pos, take);
        blk[take] = 1u;
        pos += take;

        h0 += (load_le32(blk + 0))       & 0x3ffffffu;
        h1 += (load_le32(blk + 3) >> 2)  & 0x3ffffffu;
        h2 += (load_le32(blk + 6) >> 4)  & 0x3ffffffu;
        h3 += (load_le32(blk + 9) >> 6)  & 0x3ffffffu;
        h4 += (load_le32(blk + 12) >> 8) | ((uint32_t)blk[16] << 24);

        uint64_t d0 = (uint64_t)h0 * r0 + (uint64_t)h1 * s4 + (uint64_t)h2 * s3
                    + (uint64_t)h3 * s2 + (uint64_t)h4 * s1;
        uint64_t d1 = (uint64_t)h0 * r1 + (uint64_t)h1 * r0 + (uint64_t)h2 * s4
                    + (uint64_t)h3 * s3 + (uint64_t)h4 * s2;
        uint64_t d2 = (uint64_t)h0 * r2 + (uint64_t)h1 * r1 + (uint64_t)h2 * r0
                    + (uint64_t)h3 * s4 + (uint64_t)h4 * s3;
        uint64_t d3 = (uint64_t)h0 * r3 + (uint64_t)h1 * r2 + (uint64_t)h2 * r1
                    + (uint64_t)h3 * r0 + (uint64_t)h4 * s4;
        uint64_t d4 = (uint64_t)h0 * r4 + (uint64_t)h1 * r3 + (uint64_t)h2 * r2
                    + (uint64_t)h3 * r1 + (uint64_t)h4 * r0;

        uint32_t c;
        c = (uint32_t)(d0 >> 26); h0 = (uint32_t)d0 & 0x3ffffffu; d1 += c;
        c = (uint32_t)(d1 >> 26); h1 = (uint32_t)d1 & 0x3ffffffu; d2 += c;
        c = (uint32_t)(d2 >> 26); h2 = (uint32_t)d2 & 0x3ffffffu; d3 += c;
        c = (uint32_t)(d3 >> 26); h3 = (uint32_t)d3 & 0x3ffffffu; d4 += c;
        c = (uint32_t)(d4 >> 26); h4 = (uint32_t)d4 & 0x3ffffffu;
        h0 += c * 5u;
        c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;
    }

    uint32_t c;
    c = h1 >> 26; h1 &= 0x3ffffffu; h2 += c;
    c = h2 >> 26; h2 &= 0x3ffffffu; h3 += c;
    c = h3 >> 26; h3 &= 0x3ffffffu; h4 += c;
    c = h4 >> 26; h4 &= 0x3ffffffu; h0 += c * 5u;
    c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;

    uint32_t g0 = h0 + 5u; c = g0 >> 26; g0 &= 0x3ffffffu;
    uint32_t g1 = h1 + c;  c = g1 >> 26; g1 &= 0x3ffffffu;
    uint32_t g2 = h2 + c;  c = g2 >> 26; g2 &= 0x3ffffffu;
    uint32_t g3 = h3 + c;  c = g3 >> 26; g3 &= 0x3ffffffu;
    uint32_t g4 = h4 + c - (1u << 26);

    uint32_t mask = (g4 >> 31) - 1u;
    g0 &= mask; g1 &= mask; g2 &= mask; g3 &= mask;
    mask = ~mask;
    h0 = (h0 & mask) | g0;
    h1 = (h1 & mask) | g1;
    h2 = (h2 & mask) | g2;
    h3 = (h3 & mask) | g3;

    uint64_t f0 = (uint64_t)(h0 | (h1 << 26)) + load_le32(key + 16);
    uint64_t f1 = (uint64_t)((h1 >> 6) | (h2 << 20)) + load_le32(key + 20) + (f0 >> 32);
    uint64_t f2 = (uint64_t)((h2 >> 12) | (h3 << 14)) + load_le32(key + 24) + (f1 >> 32);
    uint64_t f3 = (uint64_t)((h3 >> 18) | (h4 << 8))  + load_le32(key + 28) + (f2 >> 32);

    store_le32(mac + 0,  (uint32_t)f0);
    store_le32(mac + 4,  (uint32_t)f1);
    store_le32(mac + 8,  (uint32_t)f2);
    store_le32(mac + 12, (uint32_t)f3);
}

static void to_hex(const uint8_t *b, size_t n, char *out) {
    static const char *HEX = "0123456789abcdef";
    for (size_t i = 0; i < n; i++) {
        out[i * 2]     = HEX[b[i] >> 4];
        out[i * 2 + 1] = HEX[b[i] & 0x0Fu];
    }
    out[n * 2] = '\0';
}

int main(void) {
    /* 1. NIST FIPS 180-4 SHA-256("abc") */
    Sha256Ctx sc;
    uint8_t d_abc[32];
    char hex_abc[65];
    sha256_init(&sc);
    sha256_update(&sc, (const uint8_t *)"abc", 3);
    sha256_final(&sc, d_abc);
    to_hex(d_abc, 32, hex_abc);
    int sha1_ok = (strcmp(hex_abc,
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") == 0);

    /* 2. NIST FIPS 180-4 SHA-256 multi-block (56 bytes) */
    const char *m2 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    uint8_t d_m2[32];
    char hex_m2[65];
    sha256_init(&sc);
    sha256_update(&sc, (const uint8_t *)m2, 20);
    sha256_update(&sc, (const uint8_t *)(m2 + 20), strlen(m2) - 20);
    sha256_final(&sc, d_m2);
    to_hex(d_m2, 32, hex_m2);
    int sha2_ok = (strcmp(hex_m2,
        "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1") == 0);

    /* 3. RFC 8439 Section 2.3.2 ChaCha20 block test vector */
    uint8_t key[32];
    for (int i = 0; i < 32; i++) key[i] = (uint8_t)i;
    uint8_t nonce[12] = { 0,0,0,0x09, 0,0,0,0x4a, 0,0,0,0 };
    uint8_t blk[64];
    chacha20_block(key, 1u, nonce, blk);
    char hex_cc[17];
    to_hex(blk, 8, hex_cc);
    int cc_vec_ok = (strcmp(hex_cc, "10f1e7e4d13b5915") == 0);

    /* ChaCha20 encrypt + decrypt round-trip */
    const char *pt = "Carve pure-Taut formally verified ISO C/C++ compiler on Kova!";
    size_t plen = strlen(pt);
    uint8_t ct[128], rt[128];
    chacha20_xor(key, 1u, nonce, (const uint8_t *)pt, ct, plen);
    chacha20_xor(key, 1u, nonce, ct, rt, plen);
    int cc_rt_ok = (memcmp(pt, rt, plen) == 0);

    /* 4. RFC 8439 Section 2.5.2 Poly1305 official test vector */
    const uint8_t pkey[32] = {
        0x85,0xd6,0xbe,0x78, 0x57,0x55,0x6d,0x33,
        0x7f,0x44,0x52,0xfe, 0x42,0xd5,0x06,0xa8,
        0x01,0x03,0x80,0x8a, 0xfb,0x0d,0xb2,0xfd,
        0x4a,0xbf,0xf6,0xaf, 0x41,0x49,0xf5,0x1b
    };
    const char *pmsg = "Cryptographic Forum Research Group";
    uint8_t tag[16];
    char hex_poly[33];
    poly1305_mac(pkey, (const uint8_t *)pmsg, strlen(pmsg), tag);
    to_hex(tag, 16, hex_poly);
    int poly_ok = (strcmp(hex_poly, "a8061dc1305136c6c22b8baf0c0127a9") == 0);

    printf("rw03_crypto:sha1=%d,sha2=%d,cc_vec=%d,cc_rt=%d,poly=%d,tag=%s\n",
           sha1_ok, sha2_ok, cc_vec_ok, cc_rt_ok, poly_ok, hex_poly);
    return (sha1_ok && sha2_ok && cc_vec_ok && cc_rt_ok && poly_ok) ? 0 : 1;
}
