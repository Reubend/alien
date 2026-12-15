// bench/os_net/baselines/rust_loopback_ring.rs -- Matched Rust (-C opt-level=3 -C target-cpu=native)
// in-broker provenance loopback ring baseline (Suite 1b: SINK_NET_LOOPBACK=8 + 8-scalar os_acc_hwm_recv
// + NS7/NS8 checks + 64 B / 1,220 B payload delivery copy).

use std::hint::black_box;
use std::time::{Duration, Instant};

#[inline]
fn valid_ts(x: i64) -> bool { (0..=4_503_599_627_370_495).contains(&x) }
#[inline]
fn lease_ok(now_ms: i64, le: i64) -> bool {
    valid_ts(now_ms) && valid_ts(le) && (le == 0 || (now_ms >= 1 && now_ms <= le))
}
#[inline]
fn prov_ok(h: i64, f: i64, s: i64, rs: i64) -> bool {
    (0..=4).contains(&h) && (0..=4).contains(&f) && (0..=63).contains(&s) &&
    (rs == 8 || rs == 16) && h < 3 && f < 2 && !(h == 2 && rs == 16) && (s & rs) == rs
}
#[inline]
fn os_acc_hwm_recv(dh: i64, df: i64, ds: i64, sh: i64, sf: i64, ss: i64, sdom: i64, ddom: i64) -> i64 {
    if !(0..=4).contains(&dh) || !(0..=4).contains(&df) || !(0..=63).contains(&ds) { return -1; }
    if !(0..=4).contains(&sh) || !(0..=4).contains(&sf) || !(0..=63).contains(&ss) { return -1; }
    if sdom < 1 || ddom < 1 { return -1; }
    let nh = dh.max(sh);
    let mut nf = df.max(sf);
    /* Exact Lean-proven os-acc-hwm-recv: cross-domain foreign HWM applies only at sh >= 2. */
    if sdom != ddom && sh >= 2 && sh > nf { nf = sh; }
    let ns = ds & ss;
    nh | (nf << 4) | (ns << 8)
}

struct LbRingSlot {
    quar: i64, aborted: i64, queued_bytes: i64,
    sdom: i64, ddom: i64, srid: i64, drid: i64, sgen: i64, dgen: i64,
    sp_live: i64, dp_live: i64, sh: i64, sf: i64, ss: i64, dh: i64, df: i64, ds: i64,
    slease: i64, dlease: i64, delivered_bytes: i64,
    p0: i64, key56: i64,
}

#[inline]
fn lb_event_class_ok(cls: i64, dlen: usize, has_fin: i64, dok: i64, tok: i64) -> bool {
    if (has_fin != 0 && has_fin != 1) || (dok != 0 && dok != 1) || (tok != 0 && tok != 1) { return false; }
    match cls {
        1 | 2 => dlen == 0 && has_fin == 0,
        3 => (1..=65536).contains(&dlen) && dok == 1 && (has_fin == 0 || tok == 1),
        4 => dlen == 0 && has_fin == 1 && tok == 1,
        _ => false,
    }
}
#[inline]
fn lb_join_ok(packed: i64, sh: i64, sf: i64, ss: i64, sdom: i64, ddom: i64, anc: i64, lok: i64) -> bool {
    if !(0..=16383).contains(&packed) { return false; }
    let (dh, df, ds) = (packed & 15, (packed >> 4) & 15, packed >> 8);
    let cap = if sdom == ddom { 2 } else { 1 };
    (1..=4_503_599_627_370_495).contains(&sdom) && (1..=4_503_599_627_370_495).contains(&ddom) &&
    anc == 1 && lok == 1 && (0..=cap).contains(&sh) && (0..=1).contains(&sf) &&
    (0..=63).contains(&ss) && (ss & 8) == 8 && (0..=cap).contains(&dh) &&
    (0..2).contains(&df) && (0..=63).contains(&ds) && (ds & 8) == 8
}

#[inline(never)]
#[allow(clippy::too_many_arguments)]
fn lb_ring_admit(v: &LbRingSlot, ev_cls: i64, sdom: i64, ddom: i64,
                 srid: i64, drid: i64, sgen: i64, dgen: i64,
                 plen: usize, sample_ms: i64) -> i64 {
    if v.quar != 0 || v.aborted != 0 { return -1; }
    if !(1..=5).contains(&ev_cls) || v.queued_bytes + plen as i64 > 65536 { return -2; }
    if sdom != v.sdom || ddom != v.ddom || srid != v.srid || drid != v.drid ||
       sgen != v.sgen || dgen != v.dgen { return -3; }
    if v.sp_live != 1 || v.dp_live != 1 { return -4; }
    if !lease_ok(sample_ms, v.slease) || !lease_ok(sample_ms, v.dlease) { return -5; }
    let norm_cls = if ev_cls == 5 { 3 } else { ev_cls };
    let has_fin = if ev_cls == 4 || ev_cls == 5 { 1 } else { 0 };
    if !lb_event_class_ok(norm_cls, plen, has_fin, 1, 1) { return -6; }
    let packed = os_acc_hwm_recv(v.dh, v.df, v.ds, v.sh, v.sf, v.ss, sdom, ddom);
    if packed < 0 || !prov_ok(v.sh, v.sf, v.ss, 8) || !prov_ok(v.dh, v.df, v.ds, 8) ||
       (sdom != ddom && (v.sh > 1 || v.dh > 1)) ||
       !lb_join_ok(packed, v.sh, v.sf, v.ss, sdom, ddom, 1, 1) { return -7; }
    packed
}

// Exact algorithmic equivalent of Alien's loopback-ring-step-fast! (packed steady-state + cold fallback).
#[inline(never)]
fn lb_ring_step_fast(v: &mut LbRingSlot, key56: i64, plen: usize, sample_ms: i64) -> bool {
    let p0 = v.p0;
    if (p0 & 38_353_301_247) != 34_360_262_704 ||
       (((p0 >> 8) ^ (p0 >> 24)) & 16_131) != 0 ||
       ((p0 & 268_435_456) == 0 && (p0 & 4_096) != 0) {
        if (p0 & 128) != 0 || ((key56 as u64) >> 56) != 0 { return false; }
        let (sdom, ddom) = (key56 & 4095, (key56 >> 12) & 4095);
        let (srid, drid) = ((key56 >> 24) & 255, (key56 >> 32) & 255);
        let (sgen, dgen) = ((key56 >> 40) & 255, (key56 >> 48) & 255);
        let pr = lb_ring_admit(v, 3, sdom, ddom, srid, drid, sgen, dgen, plen, sample_ms);
        if pr < 0 { return false; }
        v.dh = pr & 15; v.df = (pr >> 4) & 15; v.ds = pr >> 8;
        v.p0 = (v.p0 & 16_777_215) | (v.dh << 24) | (v.df << 28) | (v.ds << 32);
        v.delivered_bytes += plen as i64;
        return true;
    }
    if plen < 1 || plen > 65536 || v.queued_bytes + plen as i64 > 65536 ||
       key56 != v.key56 || ((sample_ms as u64) >> 52) != 0 { return false; }
    v.delivered_bytes += plen as i64;
    true
}

fn run_size(plen: usize) -> (f64, f64, f64, f64, f64) {
    let mut src = [0u8; 1600];
    let mut dst = [0u8; 1600];
    for i in 0..plen { src[i] = ((i * 31 + 7) & 0xff) as u8; }
    let key56: i64 = 10 | (9 << 12) | (10 << 24) | (11 << 32) | (1 << 40) | (1 << 48);
    let p0: i64 = 48 | (63 << 16) | (63 << 32);
    let mut v = LbRingSlot {
        quar: 0, aborted: 0, queued_bytes: 0,
        sdom: 10, ddom: 9, srid: 10, drid: 11, sgen: 1, dgen: 1,
        sp_live: 1, dp_live: 1, sh: 0, sf: 0, ss: 63, dh: 0, df: 0, ds: 63,
        slease: 0, dlease: 0, delivered_bytes: 0, p0, key56,
    };
    let mut req = black_box([key56, 10000i64]);
    for _ in 0..1000 {
        assert!(lb_ring_step_fast(black_box(&mut v), req[0], plen, req[1]));
        dst[..plen].copy_from_slice(&src[..plen]);
        black_box(&dst[..plen]);
    }
    dst.fill(0);
    const ITERS: usize = 2000;
    let mut samps = [0u64; ITERS];
    let t0 = Instant::now();
    for (idx, s) in samps.iter_mut().enumerate() {
        req = black_box(req);
        dst[0] = src[0] ^ 0xff;
        let a = Instant::now();
        assert!(lb_ring_step_fast(black_box(&mut v), req[0], plen, req[1]));
        dst[..plen].copy_from_slice(&src[..plen]);
        black_box(&dst[..plen]);
        *s = a.elapsed().as_nanos() as u64;
        assert!(dst[0] == src[0] && dst[plen - 1] == src[plen - 1]);
        if idx == ITERS - 1 { assert_eq!(&dst[..plen], &src[..plen]); }
    }
    assert_eq!(v.delivered_bytes, (3000 * plen) as i64);
    let tot_s = t0.elapsed().as_secs_f64().max(1e-7);
    samps.sort_unstable();
    let p50 = samps[(ITERS * 50) / 100] as f64 / 1000.0;
    let p95 = samps[(ITERS * 95) / 100] as f64 / 1000.0;
    let p99 = samps[(ITERS * 99) / 100] as f64 / 1000.0;
    let ops = ITERS as f64 / tot_s;
    let mib = (ITERS as f64 * plen as f64) / (1048576.0 * tot_s);
    (p50, p95, p99, ops, mib)
}

fn main() {
    let w_end = Instant::now() + Duration::from_millis(30);
    let mut wa = 0u64;
    while Instant::now() < w_end { wa = wa.wrapping_add(1); }
    black_box(wa);
    let (p50_64, p95_64, p99_64, ops_64, mib_64) = run_size(64);
    let (p50_1220, p95_1220, p99_1220, ops_1220, mib_1220) = run_size(1220);
    println!(
        "{{\"suite1b_loopback\":{{\"seg64\":{{\"iters\":2000,\"ok_iters\":2000,\"p50_us\":{:.3},\"p95_us\":{:.3},\"p99_us\":{:.3},\"ops_per_sec\":{:.3},\"mib_per_sec\":{:.3}}},\"seg1220\":{{\"iters\":2000,\"ok_iters\":2000,\"p50_us\":{:.3},\"p95_us\":{:.3},\"p99_us\":{:.3},\"ops_per_sec\":{:.3},\"mib_per_sec\":{:.3}}}}}}}",
        p50_64, p95_64, p99_64, ops_64, mib_64,
        p50_1220, p95_1220, p99_1220, ops_1220, mib_1220
    );
}
