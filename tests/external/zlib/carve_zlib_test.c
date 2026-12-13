/* Real-world unmodified upstream zlib v1.3.1 conformance harness for Carve.
 * Verifies adler32, crc32, compress2/uncompress across levels 0/1/6/9, and streaming
 * deflate/inflate with Z_SYNC_FLUSH bit-exact against host cc -O2! */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zlib.h"

static void fill_payload(unsigned char *buf, size_t n) {
    unsigned int s = 0x12345678u;
    size_t i;
    for (i = 0; i < n; ++i) {
        if ((i & 31) < 20) {
            buf[i] = (unsigned char)("Carve+Kova+zlib131!"[i % 19]);
        } else {
            s = s * 1664525u + 1013904223u;
            buf[i] = (unsigned char)((s >> 16) & 0x7fu);
        }
    }
}

int main(void) {
    unsigned char raw[4096];
    unsigned char comp[5000];
    unsigned char out[4096];
    fill_payload(raw, sizeof(raw));

    /* 1. Adler-32 & CRC-32 standard vectors + combine */
    const unsigned char vec[] = "123456789";
    unsigned long c_vec = crc32(0L, vec, 9);
    unsigned long a_vec = adler32(1L, vec, 9);
    unsigned long c_all = crc32(0L, raw, (uInt)sizeof(raw));
    unsigned long c_p1 = crc32(0L, raw, 1500);
    unsigned long c_p2 = crc32(0L, raw + 1500, (uInt)(sizeof(raw) - 1500));
    unsigned long c_comb = crc32_combine(c_p1, c_p2, (z_off_t)(sizeof(raw) - 1500));

    unsigned long a_all = adler32(1L, raw, (uInt)sizeof(raw));
    unsigned long a_p1 = adler32(1L, raw, 1500);
    unsigned long a_p2 = adler32(1L, raw + 1500, (uInt)(sizeof(raw) - 1500));
    unsigned long a_comb = adler32_combine(a_p1, a_p2, (z_off_t)(sizeof(raw) - 1500));

    /* 2. compress2 / uncompress across levels 0, 1, 6, 9 */
    int levels[4] = {0, 1, 6, 9};
    unsigned long lens[4] = {0, 0, 0, 0};
    int all_ok = 1;
    int li;
    for (li = 0; li < 4; ++li) {
        uLongf clen = (uLongf)sizeof(comp);
        int rc = compress2(comp, &clen, raw, (uLong)sizeof(raw), levels[li]);
        if (rc != Z_OK) { all_ok = 0; break; }
        lens[li] = (unsigned long)clen;
        memset(out, 0, sizeof(out));
        uLongf ulen = (uLongf)sizeof(out);
        rc = uncompress(out, &ulen, comp, clen);
        if (rc != Z_OK || ulen != sizeof(raw) || memcmp(raw, out, sizeof(raw)) != 0) {
            all_ok = 0;
            break;
        }
    }

    /* 3. Streaming deflate (chunked with Z_SYNC_FLUSH) + streaming inflate */
    z_stream ds;
    memset(&ds, 0, sizeof(ds));
    int s_ok = 1;
    if (deflateInit(&ds, 6) != Z_OK) s_ok = 0;
    ds.next_out = comp;
    ds.avail_out = (uInt)sizeof(comp);
    size_t pos = 0;
    while (s_ok && pos < sizeof(raw)) {
        size_t chunk = sizeof(raw) - pos;
        if (chunk > 512) chunk = 512;
        ds.next_in = raw + pos;
        ds.avail_in = (uInt)chunk;
        int fl = (pos + chunk == sizeof(raw)) ? Z_FINISH : Z_SYNC_FLUSH;
        int rc = deflate(&ds, fl);
        if (fl == Z_FINISH) {
            if (rc != Z_STREAM_END) s_ok = 0;
        } else {
            if (rc != Z_OK) s_ok = 0;
        }
        pos += chunk;
    }
    unsigned long s_clen = ds.total_out;
    deflateEnd(&ds);

    z_stream is;
    memset(&is, 0, sizeof(is));
    memset(out, 0, sizeof(out));
    if (s_ok && inflateInit(&is) != Z_OK) s_ok = 0;
    is.next_in = comp;
    is.avail_in = (uInt)s_clen;
    is.next_out = out;
    is.avail_out = (uInt)sizeof(out);
    if (s_ok && inflate(&is, Z_FINISH) != Z_STREAM_END) s_ok = 0;
    unsigned long s_ulen = is.total_out;
    inflateEnd(&is);
    if (s_ulen != sizeof(raw) || memcmp(raw, out, sizeof(raw)) != 0) s_ok = 0;

    printf("zlib:%s;crc=%08lx,eq=%d;adl=%08lx,eq=%d;lv=%lu,%lu,%lu,%lu,ok=%d;stream=%lu,%d\n",
           zlibVersion(), c_vec, (c_all == c_comb) ? 1 : 0,
           a_vec, (a_all == a_comb) ? 1 : 0,
           lens[0], lens[1], lens[2], lens[3], all_ok,
           s_clen, s_ok);
    return (c_vec == 0xcbf43926UL && a_vec == 0x091e01deUL && c_all == c_comb && a_all == a_comb && all_ok && s_ok) ? 0 : 1;
}
