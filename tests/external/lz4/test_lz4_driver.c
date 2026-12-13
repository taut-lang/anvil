#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lz4.h"

static uint32_t fnv1a_32(const unsigned char* data, int n) {
    uint32_t h = 2166136261u;
    int i;
    for (i = 0; i < n; i++) {
        h ^= (uint32_t)data[i];
        h *= 16777619u;
    }
    return h;
}

int main(void) {
    enum { RAW_LEN = 8192 };
    unsigned char raw[RAW_LEN];
    int i;
    for (i = 0; i < RAW_LEN; i++) {
        /* Mix repeating structured records and pseudo-random payload */
        if ((i & 63) < 40) {
            raw[i] = (unsigned char)('A' + ((i / 64 + i) % 26));
        } else {
            raw[i] = (unsigned char)((i * 73 + (i >> 3) * 19) & 0xFF);
        }
    }

    int bound = LZ4_compressBound(RAW_LEN);
    char* comp = (char*)malloc((size_t)bound);
    char* decomp = (char*)malloc((size_t)RAW_LEN);
    if (!comp || !decomp) return 2;

    int clen = LZ4_compress_default((const char*)raw, comp, RAW_LEN, bound);
    if (clen <= 0) {
        printf("LZ4 compress failed: %d\n", clen);
        return 3;
    }

    memset(decomp, 0, RAW_LEN);
    int dlen = LZ4_decompress_safe(comp, decomp, clen, RAW_LEN);
    int eq1 = (dlen == RAW_LEN && memcmp(raw, decomp, RAW_LEN) == 0) ? 1 : 0;

    /* Test accelerated compression (acceleration=4) + fast decompress */
    char* comp2 = (char*)malloc((size_t)bound);
    int clen2 = LZ4_compress_fast((const char*)raw, comp2, RAW_LEN, bound, 4);
    memset(decomp, 0, RAW_LEN);
    int dlen2 = LZ4_decompress_safe(comp2, decomp, clen2, RAW_LEN);
    int eq2 = (dlen2 == RAW_LEN && memcmp(raw, decomp, RAW_LEN) == 0) ? 1 : 0;

    /* Test streaming LZ4_stream_t + LZ4_streamDecode_t across 4 contiguous blocks */
    LZ4_stream_t* st = LZ4_createStream();
    LZ4_streamDecode_t* sd = LZ4_createStreamDecode();
    char dstream[RAW_LEN];
    memset(dstream, 0, sizeof(dstream));
    int stream_ok = 1;
    uint32_t shash = 2166136261u;
    int blk;
    for (blk = 0; blk < 4; blk++) {
        const char* src_blk = (const char*)(raw + blk * 2048);
        char cblk[2560];
        char* dblk = dstream + blk * 2048;
        int cb = LZ4_compress_fast_continue(st, src_blk, cblk, 2048, (int)sizeof(cblk), 1);
        int db = LZ4_decompress_safe_continue(sd, cblk, dblk, cb, 2048);
        if (cb <= 0 || db != 2048 || memcmp(src_blk, dblk, 2048) != 0) {
            stream_ok = 0;
        }
        shash ^= fnv1a_32((const unsigned char*)cblk, cb > 0 ? cb : 0);
        shash *= 16777619u;
    }
    LZ4_freeStream(st);
    LZ4_freeStreamDecode(sd);

    uint32_t ch1 = fnv1a_32((const unsigned char*)comp, clen);
    uint32_t ch2 = fnv1a_32((const unsigned char*)comp2, clen2);
    printf("lz4:ver=%d,raw=%d,c1=%d,eq1=%d,h1=%08x,c2=%d,eq2=%d,h2=%08x,stream=%d,sh=%08x\n",
           LZ4_versionNumber(), RAW_LEN, clen, eq1, ch1, clen2, eq2, ch2, stream_ok, shash);

    free(comp);
    free(comp2);
    free(decomp);
    return (eq1 && eq2 && stream_ok) ? 0 : 1;
}
