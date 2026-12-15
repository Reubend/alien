/*
 * bench/os_net/baselines/c_nghttp2_bench.c -- Compiled C11 -O3 -march=native HTTP/2 comparator (nghttp2).
 *
 * Performs the exact same Suite 2 work as alien_os_net_bench_bin.aln (h2_12hdr_16k):
 *   1. HPACK encode 4 pseudo-headers + 12 request headers (non-indexed static matching),
 *   2. HPACK decode all 16 headers via nghttp2_hd_inflate_hd2, asserting 16 headers decoded,
 *   3. Encode 9-byte RFC 9113 HTTP/2 DATA frame header + 16 KiB payload and decode it back.
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <nghttp2/nghttp2.h>

#define WARMUP_ITERS 300
#define MEAS_ITERS   2000
#define DATA_BYTES   16384

static inline uint64_t now_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        perror("clock_gettime");
        exit(2);
    }
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int cmp_u64(const void *a, const void *b) {
    uint64_t va = *(const uint64_t *)a;
    uint64_t vb = *(const uint64_t *)b;
    return (va < vb) ? -1 : (va > vb ? 1 : 0);
}

#define MK_NV(k, v) { (uint8_t *)(k), (uint8_t *)(v), sizeof(k) - 1, sizeof(v) - 1, NGHTTP2_NV_FLAG_NO_INDEX }

static nghttp2_nv REQ_NVS[16] = {
    MK_NV(":method", "GET"),
    MK_NV(":scheme", "https"),
    MK_NV(":authority", "api.lan"),
    MK_NV(":path", "/v1/items"),
    MK_NV("accept", "application/json"),
    MK_NV("accept-language", "en-US,en;q=0.9"),
    MK_NV("cache-control", "no-store"),
    MK_NV("user-agent", "AlienBench/3.0"),
    MK_NV("x-request-id", "req-0001-abcdef-987654"),
    MK_NV("x-client-version", "3.0.0"),
    MK_NV("x-trace-span", "4bf92f3577b34da6a3ce929d0e0e4736"),
    MK_NV("x-feature-flags", "h2,h3,tls13,pqc"),
    MK_NV("x-tenant-zone", "lan-01"),
    MK_NV("x-correlation", "corr-12345678"),
    MK_NV("x-content-digest", "sha256-0123456789abcdef"),
    MK_NV("x-bench-suite", "os-net-v3-suite2"),
};

static int run_step(nghttp2_hd_deflater *def, nghttp2_hd_inflater *inf,
                    const uint8_t *data16k, uint8_t *hbuf, size_t hbuf_cap,
                    uint8_t *fbuf, uint8_t *out16k) {
    ssize_t hlen = nghttp2_hd_deflate_hd(def, hbuf, hbuf_cap, REQ_NVS, 16);
    if (hlen <= 0) return -1;

    const uint8_t *in = hbuf;
    size_t inlen = (size_t)hlen;
    int decoded = 0;
    for (;;) {
        nghttp2_nv nv_out;
        int inflate_flags = 0;
        ssize_t rv = nghttp2_hd_inflate_hd2(inf, &nv_out, &inflate_flags, in, inlen, 1);
        if (rv < 0) return -2;
        in += (size_t)rv;
        inlen -= (size_t)rv;
        if (inflate_flags & NGHTTP2_HD_INFLATE_EMIT) {
            decoded++;
        }
        if (inflate_flags & NGHTTP2_HD_INFLATE_FINAL) {
            nghttp2_hd_inflate_end_headers(inf);
            break;
        }
        if ((inflate_flags & NGHTTP2_HD_INFLATE_EMIT) == 0 && inlen == 0) {
            return -3;
        }
    }
    if (decoded != 16) return -4;

    /* Encode 9-byte RFC 9113 HTTP/2 DATA frame header + 16 KiB payload */
    fbuf[0] = (uint8_t)((DATA_BYTES >> 16) & 0xff);
    fbuf[1] = (uint8_t)((DATA_BYTES >> 8) & 0xff);
    fbuf[2] = (uint8_t)(DATA_BYTES & 0xff);
    fbuf[3] = 0; /* DATA */
    fbuf[4] = 0; /* flags */
    fbuf[5] = 0; fbuf[6] = 0; fbuf[7] = 0; fbuf[8] = 1; /* stream 1 */
    memcpy(fbuf + 9, data16k, DATA_BYTES);

    /* Decode 9-byte header + copy payload (poison/verify outside timer, 1:1 with Alien) */
    uint32_t plen = ((uint32_t)fbuf[0] << 16) | ((uint32_t)fbuf[1] << 8) | (uint32_t)fbuf[2];
    uint8_t ftype = fbuf[3];
    if (ftype != 0 || plen != DATA_BYTES) return -5;
    memcpy(out16k, fbuf + 9, plen);
    __asm__ volatile("" : : "r"(out16k) : "memory");
    return decoded + (int)plen;
}

int main(void) {
    nghttp2_hd_deflater *def = NULL;
    nghttp2_hd_inflater *inf = NULL;
    if (nghttp2_hd_deflate_new(&def, 4096) != 0 || nghttp2_hd_inflate_new(&inf) != 0) {
        fprintf(stderr, "c_nghttp2_bench: init failed\n");
        return 1;
    }

    uint8_t data16k[DATA_BYTES];
    uint8_t out16k[DATA_BYTES];
    uint8_t fbuf[9 + DATA_BYTES];
    uint8_t hbuf[4096];
    for (int i = 0; i < DATA_BYTES; i++) {
        data16k[i] = (uint8_t)((i * 31 + 7) & 255);
    }

    volatile int sink = 0;
    for (int i = 0; i < WARMUP_ITERS; i++) {
        int r = run_step(def, inf, data16k, hbuf, sizeof(hbuf), fbuf, out16k);
        if (r <= 0) {
            fprintf(stderr, "c_nghttp2_bench: warmup step failed (%d)\n", r);
            return 1;
        }
        sink += r;
    }

    uint64_t samples[MEAS_ITERS];
    uint64_t t_start = now_ns();
    for (int i = 0; i < MEAS_ITERS; i++) {
        out16k[0] = (uint8_t)(data16k[0] ^ 0xff);
        uint64_t t0 = now_ns();
        int r = run_step(def, inf, data16k, hbuf, sizeof(hbuf), fbuf, out16k);
        uint64_t dt = now_ns() - t0;
        if (r <= 0 || out16k[0] != data16k[0] || out16k[DATA_BYTES - 1] != data16k[DATA_BYTES - 1]) {
            fprintf(stderr, "c_nghttp2_bench: measured step or payload check failed (%d)\n", r);
            return 1;
        }
        if (i == MEAS_ITERS - 1 && memcmp(out16k, data16k, DATA_BYTES) != 0) {
            fprintf(stderr, "c_nghttp2_bench: final full 16 KiB payload mismatch\n");
            return 1;
        }
        sink += r;
        samples[i] = dt;
    }
    uint64_t total_ns = now_ns() - t_start;
    (void)sink;

    nghttp2_hd_deflate_del(def);
    nghttp2_hd_inflate_del(inf);

    qsort(samples, MEAS_ITERS, sizeof(uint64_t), cmp_u64);
    double p50_us = (double)samples[(MEAS_ITERS * 50) / 100] / 1000.0;
    double p95_us = (double)samples[(MEAS_ITERS * 95) / 100] / 1000.0;
    double p99_us = (double)samples[(MEAS_ITERS * 99) / 100] / 1000.0;
    double tot_s = (double)total_ns / 1e9;
    if (tot_s < 1e-7) tot_s = 1e-7;
    double ops = (double)MEAS_ITERS / tot_s;
    double mib = ((double)MEAS_ITERS * (double)DATA_BYTES) / (1048576.0 * tot_s);

    printf("{\"h2_12hdr_16k\":{\"iters\":%d,\"ok_iters\":%d,"
           "\"p50_us\":%.3f,\"p95_us\":%.3f,\"p99_us\":%.3f,"
           "\"ops_per_sec\":%.3f,\"mib_per_sec\":%.3f}}\n",
           MEAS_ITERS, MEAS_ITERS, p50_us, p95_us, p99_us, ops, mib);
    return 0;
}
