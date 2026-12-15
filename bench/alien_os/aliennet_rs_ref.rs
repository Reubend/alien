// bench/alien_os/aliennet_rs_ref.rs -- Honest Rust (-C opt-level=3 -C target-cpu=native)
// matched reference baselines for all 9 Section 12 benchmarks in bench/alien_os/aliennet_bench.aln.
//
// Zero artificial handicaps; uses std::hint::black_box + runtime tables to prevent constant folding.
// Every benchmark executes the full contract and verifies the exact checksum produced by Alien.

use std::collections::HashMap;
use std::hint::black_box;
use std::rc::Rc;
use std::time::Instant;

const MAX_ID: i64 = 4_503_599_627_370_495;
const MAX_CHUNK: i64 = 65_536;

#[inline(always)]
fn rd16(w: &[u8], o: usize) -> u16 { u16::from_le_bytes([w[o], w[o + 1]]) }
#[inline(always)]
fn rd32(w: &[u8], o: usize) -> u32 { u32::from_le_bytes([w[o], w[o + 1], w[o + 2], w[o + 3]]) }
#[inline(always)]
fn rd64(w: &[u8], o: usize) -> u64 {
    u64::from_le_bytes([w[o], w[o+1], w[o+2], w[o+3], w[o+4], w[o+5], w[o+6], w[o+7]])
}

// --- 1. IPv4 zone classifier ---
#[inline(never)]
fn os_net_zone_v4(a: i64, b: i64, c: i64, d: i64) -> i64 {
    if ((a | b | c | d) as u64) >> 8 != 0 { return 0; }
    if a == 0 || a >= 224 { return 0; }
    if a == 127 { return 1; }
    if a == 10 { return 2; }
    if a == 100 {
        if b == 100 && c == 100 && d == 200 { return 0; }
        return if (64..=127).contains(&b) { 2 } else { 3 };
    }
    if a == 168 && b == 63 && c == 129 && d == 16 { return 0; }
    if a == 169 && b == 254 { return 0; }
    if a == 172 && (16..=31).contains(&b) { return 2; }
    if a == 192 {
        if b == 168 { return 2; }
        if (b == 0 && (c == 0 || c == 2)) || (b == 31 && c == 196) || (b == 52 && c == 193)
            || (b == 88 && c == 99) || (b == 175 && c == 48) { return 0; }
        return 3;
    }
    if a == 198 && ((18..=19).contains(&b) || (b == 51 && c == 100)) { return 0; }
    if a == 203 && b == 0 && c == 113 { return 0; }
    3
}

// --- 2. IPv6 zone classifier ---
#[inline(never)]
fn os_net_zone_v6_words(w0: u64, w1: u64) -> i64 {
    let h0 = w0 & 0xffff;
    if h0.wrapping_sub(8192) <= 8191 {
        let h1 = (w0 >> 16) & 0xffff;
        if (h0 == 8193 && (h1 < 512 || h1 == 3512)) || h0 == 8194 || (h0 == 16383 && h1 < 4096) { return 0; }
        return 3;
    }
    if h0.wrapping_sub(64512) <= 511 {
        let h1 = (w0 >> 16) & 0xffff;
        if ((h0 == 64768 && h1 == 3778) || (h0 == 64800 && h1 == 206))
            && (w0 >> 32) == 0 && (w1 & 0x0000_ffff_ffff_ffff) == 0 && (w1 >> 48) == 596 { return 0; }
        return 2;
    }
    if w0 == 0 {
        if (w1 & 0xffff_ffff) == 0 { return if (w1 >> 32) == 65536 { 1 } else { 0 }; }
        if (w1 & 0xffff_ffff) == 0xffff_0000 {
            return os_net_zone_v4(((w1 >> 40) & 255) as i64, ((w1 >> 32) & 255) as i64,
                                  ((w1 >> 56) & 255) as i64, ((w1 >> 48) & 255) as i64);
        }
        return 0;
    }
    if w0 == 4_288_348_260 && (w1 & 0xffff_ffff) == 0 {
        let z = os_net_zone_v4(((w1 >> 40) & 255) as i64, ((w1 >> 32) & 255) as i64,
                               ((w1 >> 56) & 255) as i64, ((w1 >> 48) & 255) as i64);
        return if z == 3 { 3 } else { 0 };
    }
    0
}

#[inline(always)] fn valid_id(v: i64) -> bool { (1..=MAX_ID).contains(&v) }
#[inline(always)] fn lease_ok(now: i64, exp: i64) -> bool {
    (0..=MAX_ID).contains(&now) && (0..=MAX_ID).contains(&exp) && (exp == 0 || (now >= 1 && now <= exp))
}
#[inline(always)] fn prov_ok(hwm: i64, fhwm: i64, sinks: i64, s: i64) -> bool {
    (0..=2).contains(&hwm) && (0..=1).contains(&fhwm) && (0..=63).contains(&sinks)
        && (s == 8 || s == 16) && !(hwm == 2 && s == 16) && (sinks & s) == s
}

// --- 3. TX chunk admission (216 B runtime tuple) ---
#[inline(never)]
fn os_net_tx_chunk_ok_buf(f: &[u64]) -> i64 {
    if f.len() < 27 { return 0; }
    let (clive, so, sa) = (f[0] as i64, f[1] as i64, f[2] as i64);
    if clive != 1 || (so != 0 && so != 1) || (sa != 0 && sa != 1) || (so == 0 && sa == 0) { return 0; }
    for &(a, b) in &[(3, 4), (5, 6), (7, 8), (9, 10), (11, 12), (13, 14)] {
        let x = f[a] as i64;
        if !valid_id(x) || x != f[b] as i64 { return 0; }
    }
    let (s_act, s_anc, now, s_lease, quar) = (f[15] as i64, f[16] as i64, f[17] as i64, f[18] as i64, f[19] as i64);
    if s_act != 1 || s_anc != 1 || quar != 0 || !lease_ok(now, s_lease) { return 0; }
    if !prov_ok(f[20] as i64, f[21] as i64, f[22] as i64, f[23] as i64) { return 0; }
    let (bsent, clen, maxb) = (f[24] as i64, f[25] as i64, f[26] as i64);
    if bsent < 0 || maxb < 0 || maxb > MAX_ID || bsent > maxb || clen < 1 || clen > MAX_CHUNK || clen > maxb - bsent { return 0; }
    1
}

// --- 4. Dial admission core (288 B runtime tuple) ---
#[inline(never)]
fn os_net_dial_allowed_buf(f: &[u64]) -> i64 {
    if f.len() < 36 { return 0; }
    if f[0] != 1 || f[1] != 1 || f[14] != 0 { return 0; }
    for &(a, b) in &[(2, 3), (4, 5), (6, 7), (8, 9), (10, 11)] {
        let x = f[a] as i64;
        if !valid_id(x) || x != f[b] as i64 { return 0; }
    }
    let (now, lease_exp, croom) = (f[12] as i64, f[13] as i64, f[35] as i64);
    if !lease_ok(now, lease_exp) || !valid_id(croom) { return 0; }
    let (d_untr, d_hwm, d_fhwm, d_sinks) = (f[15] as i64, f[16] as i64, f[17] as i64, f[18] as i64);
    let (c_kind, c_ops, c_flags, c_sinks, c_zones, c_schemes, c_tls) =
        (f[19] as i64, f[20] as i64, f[21] as i64, f[22] as i64, f[23] as i64, f[24] as i64, f[25] as i64);
    let (c_pmin, c_pmax, r_op, r_scheme, r_port, r_zone, hmatch, hip, lo_en) =
        (f[26] as i64, f[27] as i64, f[28] as i64, f[29] as i64, f[30] as i64, f[31] as i64, f[32] as i64, f[33] as i64, f[34] as i64);
    if (d_untr != 0 && d_untr != 1) || c_kind != 0 || !(1..=3).contains(&c_ops)
        || (r_op != 1 && r_op != 2) || (c_ops & r_op) != r_op || !(0..=7).contains(&c_flags) || (c_flags & 2) != 0 { return 0; }
    if d_untr != 0 && ((c_flags & 4) != 4 || r_op != 1) { return 0; }
    if !(1..=63).contains(&c_sinks) || (c_sinks & 39) != 0 { return 0; }
    if !(1..=32).contains(&r_scheme) || (r_scheme & (r_scheme - 1)) != 0 { return 0; }
    if !(1..=63).contains(&c_schemes) || !(0..=3).contains(&c_tls) { return 0; }
    if (c_schemes & if c_tls == 0 { 7 } else { 56 }) != 0 || (c_schemes & r_scheme) != r_scheme { return 0; }
    if c_pmin < 1 || c_pmin > r_port || r_port > c_pmax || c_pmax > 65535 { return 0; }
    if hmatch != 1 || (hip != 0 && hip != 1) || (hip != 0 && c_tls != 0 && c_tls != 3) { return 0; }
    if !(1..=3).contains(&r_zone) || !(0..=7).contains(&c_zones) || (lo_en != 0 && lo_en != 1) { return 0; }
    let zb = 1i64 << (r_zone - 1);
    let zs = if r_zone == 1 { 8 } else { 16 };
    if (c_zones & zb) != zb { return 0; }
    if r_zone == 1 && (lo_en == 0 || d_untr != 0) { return 0; }
    if r_zone == 2 && d_untr != 0 { return 0; }
    if r_scheme >= 8 && r_zone == 3 { return 0; }
    if d_untr != 0 && (r_zone != 3 || c_tls < 1) { return 0; }
    if (c_sinks & zs) != zs || !prov_ok(d_hwm, d_fhwm, d_sinks, zs) { return 0; }
    1
}

#[allow(clippy::too_many_arguments)]
fn os_net_resolve_allowed_core(
    active: i64, anc: i64, c_boot: i64, cur_boot: i64,
    o_dom: i64, d_dom: i64, o_gen: i64, d_gen: i64,
    c_nep: i64, cur_nep: i64, h_ep: i64, s_ep: i64,
    now: i64, lease_exp: i64, quar: i64, d_untr: i64,
    d_hwm: i64, d_fhwm: i64, d_sinks: i64, c_kind: i64,
    c_ops: i64, c_flags: i64, c_sinks: i64, c_schemes: i64,
    c_tls: i64, c_pmin: i64, c_pmax: i64, r_op: i64,
    r_scheme: i64, r_port: i64, hmatch: i64, hip: i64,
    has_res: i64, croom: i64,
) -> bool {
    if active != 1 || anc != 1 || quar != 0 || has_res != 1 || hip != 0 { return false; }
    if !valid_id(c_boot) || c_boot != cur_boot || !valid_id(o_dom) || o_dom != d_dom
        || !valid_id(o_gen) || o_gen != d_gen || !valid_id(c_nep) || c_nep != cur_nep
        || !valid_id(h_ep) || h_ep != s_ep || !lease_ok(now, lease_exp) || !valid_id(croom) { return false; }
    if (d_untr != 0 && d_untr != 1) || c_kind != 0 || !(1..=3).contains(&c_ops)
        || (r_op != 1 && r_op != 2) || (c_ops & r_op) != r_op || !(0..=7).contains(&c_flags) || (c_flags & 2) != 0 { return false; }
    if d_untr != 0 && ((c_flags & 4) != 4 || r_op != 1) { return false; }
    if !(1..=63).contains(&c_sinks) || (c_sinks & 39) != 0 { return false; }
    if !(1..=32).contains(&r_scheme) || (r_scheme & (r_scheme - 1)) != 0 { return false; }
    if !(1..=63).contains(&c_schemes) || !(0..=3).contains(&c_tls) { return false; }
    if (c_schemes & if c_tls == 0 { 7 } else { 56 }) != 0 || (c_schemes & r_scheme) != r_scheme { return false; }
    if c_pmin < 1 || c_pmin > r_port || r_port > c_pmax || c_pmax > 65535 || hmatch != 1 { return false; }
    if d_untr != 0 && c_tls < 1 { return false; }
    (c_sinks & 16) == 16 && prov_ok(d_hwm, d_fhwm, d_sinks, 16)
}

// --- 5. RFC 3986 URL parser ---
#[derive(Clone)]
struct ParsedUrl {
    scheme_bit: i64, host_ip: i64, port: i64,
    _scheme: String, host: String, _path: String, _query: String, target: String, canon: String,
}
#[inline(always)]
fn is_pchar(c: u8) -> bool {
    c.is_ascii_alphanumeric() || matches!(c, b'-'|b'.'|b'_'|b'~'|b'!'|b'$'|b'&'|b'\''|b'('|b')'|b'*'|b'+'|b','|b';'|b'='|b':'|b'@')
}
fn canon_dns_p(s: &[u8]) -> bool {
    if s.is_empty() || s.len() > 253 { return false; }
    let (mut lbl, mut lstart, mut dots, mut last_dash, mut all_dig) = (0usize, 0usize, 0usize, false, true);
    for (i, &c) in s.iter().enumerate() {
        if c == b'.' { if lbl == 0 || last_dash { return false; } lbl = 0; last_dash = false; all_dig = true; lstart = i + 1; dots += 1; }
        else if c == b'-' { if lbl == 0 { return false; } last_dash = true; all_dig = false; lbl += 1; if lbl > 63 { return false; } }
        else if c.is_ascii_lowercase() { last_dash = false; all_dig = false; lbl += 1; if lbl > 63 { return false; } }
        else if c.is_ascii_digit() { last_dash = false; lbl += 1; if lbl > 63 { return false; } }
        else { return false; }
    }
    if dots == 0 || lbl == 0 || last_dash || all_dig { return false; }
    let last = &s[lstart..];
    if last.len() >= 2 && last[0] == b'0' && last[1] == b'x' { return false; }
    if s == b"localhost6.localdomain6" { return false; }
    !matches!(last, b"alt" | b"arpa" | b"local" | b"onion" | b"invalid" | b"internal" | b"localhost" | b"localdomain")
}
fn special_use_name_p(h: &str) -> bool {
    h == "localhost" || h.ends_with(".localhost") || h.ends_with(".local") || h.ends_with(".arpa") || h.ends_with(".onion")
}
fn url_parse(raw: &str) -> Option<ParsedUrl> {
    let b = raw.as_bytes();
    if b.len() < 5 || b.len() > 8192 { return None; }
    if b.iter().any(|&c| c <= 32 || c >= 127) { return None; }
    let raw = match raw.find('#') { Some(h) => &raw[..h], None => raw };
    let sep = raw.find("://")?;
    let scheme_s = &raw[..sep];
    let (sbit, def_port) = match scheme_s {
        "https" => (1, 443), "http" => (8, 80), "wss" => (2, 443),
        "alnr" => (4, 443), "tcp" => (16, 0), "udp" => (32, 0), _ => return None,
    };
    let rest = &raw[sep + 3..];
    let auth_e = rest.find(|c| c == '/' || c == '?').unwrap_or(rest.len());
    let auth = &rest[..auth_e];
    if auth.is_empty() || auth.contains('@') { return None; }
    let (host_s, port) = if let Some(col) = auth.find(':') {
        let ps = &auth[col + 1..];
        if ps.is_empty() || ps.len() > 5 || (ps.len() > 1 && ps.starts_with('0')) { return None; }
        let p: i64 = ps.parse().ok()?;
        if !(1..=65535).contains(&p) { return None; }
        (&auth[..col], p)
    } else { (auth, def_port) };
    if port < 1 || !canon_dns_p(host_s.as_bytes()) { return None; }
    let tail = &rest[auth_e..];
    let (path_s, query_opt) = match tail.find('?') {
        Some(q) => (&tail[..q], Some(&tail[q + 1..])),
        None => (tail, None),
    };
    if !path_s.is_empty() {
        if !path_s.starts_with('/') { return None; }
        if !path_s.as_bytes()[1..].iter().all(|&c| c == b'/' || is_pchar(c)) { return None; }
    }
    if let Some(q) = query_opt {
        if !q.as_bytes().iter().all(|&c| c == b'/' || c == b'?' || is_pchar(c)) { return None; }
    }
    let path = if path_s.is_empty() { "/".to_string() } else { path_s.to_string() };
    let query = query_opt.unwrap_or("").to_string();
    let target = match query_opt {
        Some(q) => { let mut t = String::with_capacity(path.len() + 1 + q.len()); t.push_str(&path); t.push('?'); t.push_str(q); t }
        None => path.clone(),
    };
    let mut canon = String::with_capacity(scheme_s.len() + 3 + host_s.len() + 6 + target.len());
    canon.push_str(scheme_s); canon.push_str("://"); canon.push_str(host_s);
    if port != def_port { canon.push(':'); canon.push_str(&port.to_string()); }
    canon.push_str(&target);
    Some(ParsedUrl { scheme_bit: sbit, host_ip: 0, port, _scheme: scheme_s.to_string(), host: host_s.to_string(), _path: path, _query: query, target, canon })
}

// --- 6. Canonical 364 B AOSN1 v3 binary wire policy validator ---
fn path_ok_wire(w: &[u8], off: usize, n: usize, maxl: usize) -> bool {
    if n < 1 || n > maxl || off > w.len() || n > w.len() - off || w[off] != b'/' { return false; }
    if n >= 2 && w[off + 1] == b'/' { return false; }
    let (mut seg_len, mut seg_dots, mut i) = (0usize, 0usize, 1usize);
    while i < n {
        let c = w[off + i];
        if c == b'/' {
            if seg_len == seg_dots && (seg_len == 1 || seg_len == 2) { return false; }
            seg_len = 0; seg_dots = 0;
        } else if c == b'%' {
            if i + 2 >= n || !w[off + i + 1].is_ascii_hexdigit() || !w[off + i + 2].is_ascii_hexdigit() { return false; }
            if w[off + i + 1] == b'2' && (w[off + i + 2] == b'e' || w[off + i + 2] == b'E') { seg_dots += 1; }
            seg_len += 1; i += 2;
        } else {
            if !(33..=126).contains(&c) || matches!(c, b'"'|b'#'|b'<'|b'>'|b'?'|b'['|b']'|b'\\'|b'^'|b'`'|b'{'|b'|'|b'}') { return false; }
            seg_len += 1;
            if c == b'.' { seg_dots += 1; }
        }
        i += 1;
    }
    !(seg_len == seg_dots && (seg_len == 1 || seg_len == 2))
}
#[inline(never)]
fn policy_validate_wire_rs(w: &[u8]) -> i64 {
    let wlen = w.len();
    if !(89..=65536).contains(&wlen) || &w[..8] != b"AOSN1POL" { return 0; }
    let (ver, prof, back, gf) = (rd16(w, 8), w[10], w[11], w[12]);
    let (dc, ic, rc, pc, hc, gc) = (rd16(w, 77), rd16(w, 79), rd16(w, 81), rd16(w, 83), rd16(w, 85), rd16(w, 87));
    if ver != 3 || dc > 14 || ic > 1 || rc > 8 || pc > 16 || hc > 256 || gc > 256 { return 0; }
    let pair_ok = matches!((prof, back), (3, 1|2|4) | (0, 0) | (1, 1) | (2, 1) | (4, 3) | (5, 1));
    if !pair_ok || (back == 2 && ic != 0) || ((back == 1 || back == 4) && ic != 1) { return 0; }
    if (gf & 1) != 0 || ((gf & 48) != 0 && back != 2) || ((gf & 4) != 0 && (back == 2 || back == 3)) { return 0; }
    let ca_zero = (rd64(w, 45) | rd64(w, 53) | rd64(w, 61) | rd64(w, 69)) == 0;
    if prof == 0 && (gf != 0 || !ca_zero || (dc + ic + rc + pc + hc + gc) != 0) { return 0; }
    let mut off = 89usize;
    let mut dom_recv: u64 = if prof != 0 { 6 } else { 0 };
    let (mut dom_untr, mut res_mask, mut res_lan, mut pin_mask, mut res_psid_need) = (0u64, 0u64, 0u64, 0u64, 0u64);
    let mut prev: i64 = 0;
    for _ in 0..dc {
        if off + 10 > wlen { return 0; }
        let did = rd64(w, off) as i64; let (untr, recv) = (w[off + 8], w[off + 9]);
        if did <= prev || !(1..=13).contains(&did) || untr > 1 || recv > 1 { return 0; }
        if (back == 3 && untr != 0) || (prof != 0 && did <= 2 && (untr != 0 || recv == 0)) { return 0; }
        if recv != 0 { dom_recv |= 1u64 << did; }
        if untr != 0 { dom_untr |= 1u64 << did; }
        prev = did; off += 10;
    }
    prev = 0;
    for _ in 0..ic {
        if off + 13 > wlen { return 0; }
        let (iid, lk, plen) = (w[off], w[off + 1], w[off + 6]);
        let (gw, mtu) = (rd32(w, off + 7), rd16(w, off + 11));
        if (iid as i64) <= prev || !(1..=8).contains(&iid) || lk != 1 || !(8..=30).contains(&plen) || gw != 0 || !(576..=1500).contains(&mtu) { return 0; }
        let abe = ((w[off+2] as u32) << 24) | ((w[off+3] as u32) << 16) | ((w[off+4] as u32) << 8) | (w[off+5] as u32);
        let hmask = (1u32 << (32 - plen)) - 1;
        let hpart = abe & hmask;
        if hpart == 0 || hpart == hmask || os_net_zone_v4(w[off+2] as i64, w[off+3] as i64, w[off+4] as i64, w[off+5] as i64) <= 1 { return 0; }
        prev = iid as i64; off += 13;
    }
    prev = 0;
    for _ in 0..rc {
        if off + 13 > wlen { return 0; }
        let (rid, psid) = (rd32(w, off), rd32(w, off + 7));
        let (mode, tls, kex) = (w[off + 4], w[off + 5], w[off + 6]);
        let hlen = rd16(w, off + 11) as usize;
        if (rid as i64) <= prev || rid < 1 || (mode != 1 && mode != 2) || tls > 3 || kex > 1
            || (mode == 1 && back != 2) || (mode == 2 && back != 1 && back != 4)
            || (mode == 1 && tls == 0) || (tls == 0 && kex != 0)
            || ((tls == 1 || tls == 2) && ca_zero) || ((tls == 0 || tls == 1) && psid != 0)
            || ((tls == 2 || tls == 3) && psid == 0) { return 0; }
        if tls == 2 || tls == 3 { if psid > 62 { return 0; } res_psid_need |= 1u64 << psid; }
        let hoff = off + 13;
        if hoff + hlen + 4 > wlen || !canon_dns_p(&w[hoff..hoff + hlen]) { return 0; }
        let poff = hoff + hlen;
        let (port, plen) = (rd16(w, poff), rd16(w, poff + 2) as usize);
        let aoff = poff + 4 + plen;
        if port < 1 || aoff + 1 > wlen { return 0; }
        if mode == 1 {
            if !path_ok_wire(w, poff + 4, plen, 1024) || 167 + plen + hlen + if port == 443 { 0 } else { 6 } > 1024 { return 0; }
        } else if plen != 0 || port != 53 || tls != 0 { return 0; }
        let ac = w[aoff]; if !(1..=4).contains(&ac) { return 0; }
        let (mut cur, mut hlan) = (aoff + 1, false);
        for _ in 0..ac {
            if cur + 5 > wlen || w[cur] != 4 { return 0; }
            let z = os_net_zone_v4(w[cur+1] as i64, w[cur+2] as i64, w[cur+3] as i64, w[cur+4] as i64);
            if (back == 2 && z == 1) || (mode == 1 && z != 2 && z != 3) || (mode == 2 && z != 2) { return 0; }
            if z == 2 { hlan = true; }
            cur += 5;
        }
        if rid > 62 { return 0; }
        res_mask |= 1u64 << rid; if hlan { res_lan |= 1u64 << rid; }
        prev = rid as i64; off = cur;
    }
    prev = 0;
    for _ in 0..pc {
        if off + 5 > wlen { return 0; }
        let (pid, pcnt) = (rd32(w, off), w[off + 4]);
        if (pid as i64) <= prev || pid < 1 || pid > 62 || !(1..=8).contains(&pcnt) { return 0; }
        let pend = off + 5 + ((pcnt as usize) << 5);
        if pend > wlen { return 0; }
        for j in 1..(pcnt as usize) {
            let prev_p = &w[off + 5 + ((j - 1) << 5)..off + 5 + (j << 5)];
            let cur_p = &w[off + 5 + (j << 5)..off + 5 + ((j + 1) << 5)];
            if prev_p >= cur_p { return 0; }
        }
        pin_mask |= 1u64 << pid;
        prev = pid as i64; off = pend;
    }
    if (res_psid_need & pin_mask) != res_psid_need { return 0; }
    let mut prev_host: Option<&[u8]> = None;
    for _ in 0..hc {
        if off + 2 > wlen { return 0; }
        let hlen = rd16(w, off) as usize; let hoff = off + 2;
        if hoff + hlen + 1 > wlen || !canon_dns_p(&w[hoff..hoff + hlen]) { return 0; }
        let cur_h = &w[hoff..hoff + hlen];
        if let Some(ph) = prev_host { if ph >= cur_h { return 0; } }
        let aoff = hoff + hlen;
        let ac = w[aoff]; if !(1..=4).contains(&ac) { return 0; }
        let mut cur = aoff + 1;
        for _ in 0..ac {
            if cur + 5 > wlen || w[cur] != 4 { return 0; }
            if os_net_zone_v4(w[cur+1] as i64, w[cur+2] as i64, w[cur+3] as i64, w[cur+4] as i64) <= 1 { return 0; }
            cur += 5;
        }
        prev_host = Some(cur_h); off = cur;
    }
    let (mut pdom, mut pgid, mut dcnt, mut icnt) = (-1i64, 0i64, 0i64, 0i64);
    for _ in 0..gc {
        if off + 59 > wlen { return 0; }
        let did = rd64(w, off) as i64; let gid = rd32(w, off + 8);
        let (ck, ops, sinks, zones, schemes, tls, kex) =
            (w[off+12], w[off+13], w[off+14], w[off+15], w[off+16], w[off+17], w[off+18]);
        let (psid, rid) = (rd32(w, off + 19), rd32(w, off + 23));
        let (meta, flags) = (w[off + 27], w[off + 28]);
        let (pmin, pmax, conns) = (rd16(w, off + 29), rd16(w, off + 31), rd16(w, off + 33));
        let redir = w[off + 35]; let (reqb, respb) = (rd64(w, off + 36), rd64(w, off + 44));
        let (icls, isinks, fmeth, fplen) = (w[off+52], w[off+53], w[off+54], rd16(w, off + 55) as usize);
        if did < pdom || (did == pdom && (gid as i64) <= pgid) { return 0; }
        dcnt = if did == pdom { dcnt + 1 } else { 1 };
        if did == 2 { icnt += 1; }
        if !(1..=13).contains(&did) || did == 1 || icnt > 1 || dcnt > 96 || (dom_recv & (1u64 << did)) == 0 { return 0; }
        let untr = (dom_untr & (1u64 << did)) != 0;
        let is_flow = (ops & 2) != 0;
        let tmask = if tls == 0 { 7 } else { 56 };
        if gid < 1 || ck != 0 || !(1..=3).contains(&ops) || sinks != 16 || !(1..=7).contains(&zones) || (zones & 1) != 0
            || !(1..=63).contains(&schemes) || tls > 3 || kex > 1 || (schemes & tmask) != 0 || meta > 3 || (flags & 3) != 0
            || (!untr && flags != 0) || (untr && (flags != 4 || meta != 0 || ops != 1 || zones != 4 || tls < 1))
            || pmin < 1 || pmin > pmax || conns < 1 || redir > 5 || ((reqb | respb) >> 52) != 0
            || ((schemes & 9) != 0 && respb > 67_108_864) || icls > 3 || isinks > 63
            || (back == 2 && (schemes & 32) != 0) || ((schemes & 56) != 0 && ((gf & 2) == 0 || (zones & 4) != 0))
            || ((tls == 2 || tls == 3) && (psid == 0 || psid > 62 || (pin_mask & (1u64 << psid)) == 0))
            || ((tls == 0 || tls == 1) && psid != 0) || ((tls == 1 || tls == 2) && back != 3 && ca_zero)
            || (tls == 0 && kex != 0) || (rid != 0 && (rid > 62 || (res_mask & (1u64 << rid)) == 0))
            || (rid != 0 && (res_lan & (1u64 << rid)) != 0 && (zones & 2) == 0) { return 0; }
        let hpoff0 = off + 57 + fplen;
        if hpoff0 + 2 > wlen { return 0; }
        let hplen = rd16(w, hpoff0) as usize; let hpoff = hpoff0 + 2;
        if hpoff + hplen > wlen { return 0; }
        let is_star = hplen == 1 && w[hpoff] == b'*';
        if is_star { if untr || zones != 4 { return 0; } }
        else if !canon_dns_p(&w[hpoff..hpoff + hplen]) { return 0; }
        if is_flow {
            if (fmeth != 1 && fmeth != 2) || !path_ok_wire(w, off + 57, fplen, 1024)
                || schemes != 1 || zones != 4 || redir != 0 || is_star || pmin != pmax { return 0; }
        } else if fmeth != 0 || fplen != 0 { return 0; }
        pdom = did; pgid = gid as i64; off = hpoff + hplen;
    }
    if off == wlen { 1 } else { 0 }
}

// --- 7. In-place Ethernet II build + zero-pad (50->60 B) ---
#[inline(never)]
fn l2l3_eth_build_pad_rs(in_buf: &[u8], plen: usize, out: &mut [u8]) -> i64 {
    let total = 14 + plen;
    let olen = total.max(60);
    if total > 1514 || in_buf.len() < 16 + plen || out.len() < olen { return 0; }
    out[..12].copy_from_slice(&in_buf[..12]);
    let et = rd16(in_buf, 12);
    out[12] = (et >> 8) as u8;
    out[13] = (et & 0xff) as u8;
    out[14..14 + plen].copy_from_slice(&in_buf[16..16 + plen]);
    if total < 60 { out[total..60].fill(0); }
    olen as i64
}

// --- 8. HTTP/1.1 response feed ---
#[inline(always)]
fn is_tchar(c: u8) -> bool {
    c.is_ascii_alphanumeric() || matches!(c, b'!'|b'#'|b'$'|b'%'|b'&'|b'\''|b'*'|b'+'|b'-'|b'.'|b'^'|b'_'|b'`'|b'|'|b'~')
}
struct Http1Resp { _status: u16, _hdrs: Vec<(String, String)>, body: Vec<u8> }
fn http1_resp_feed(raw: &[u8], max_resp: usize) -> Option<Http1Resp> {
    let hend = raw.windows(4).position(|w| w == b"\r\n\r\n")?;
    if hend + 4 > 65536 { return None; }
    let sl_e = raw[..hend].windows(2).position(|w| w == b"\r\n")?;
    if sl_e < 12 || &raw[..9] != b"HTTP/1.1 " { return None; }
    if !(b'1'..=b'5').contains(&raw[9]) || !raw[10].is_ascii_digit() || !raw[11].is_ascii_digit() { return None; }
    let status = (raw[9] - b'0') as u16 * 100 + (raw[10] - b'0') as u16 * 10 + (raw[11] - b'0') as u16;
    if sl_e > 12 && raw[12] != b' ' { return None; }
    let mut hdrs = Vec::with_capacity(8);
    let mut cl: Option<usize> = None;
    let mut pos = sl_e + 2;
    while pos < hend {
        let rem = &raw[pos..hend + 2];
        let ll = rem.windows(2).position(|w| w == b"\r\n")?;
        if ll == 0 || ll > 8448 { return None; }
        let line = &raw[pos..pos + ll];
        let col = line.iter().position(|&c| c == b':')?;
        if col == 0 { return None; }
        let k = &line[..col];
        if !k.iter().all(|&c| is_tchar(c)) { return None; }
        let mut vs = col + 1; let mut ve = ll;
        while vs < ve && (line[vs] == b' ' || line[vs] == b'\t') { vs += 1; }
        while ve > vs && (line[ve - 1] == b' ' || line[ve - 1] == b'\t') { ve -= 1; }
        let v = &line[vs..ve];
        if v.iter().any(|&c| (c < 32 && c != 9) || c >= 127) { return None; }
        if k.eq_ignore_ascii_case(b"content-length") {
            if cl.is_some() || v.is_empty() { return None; }
            let mut n = 0usize;
            for &c in v { if !c.is_ascii_digit() { return None; } n = n * 10 + (c - b'0') as usize; }
            cl = Some(n);
        } else if k.eq_ignore_ascii_case(b"transfer-encoding") { return None; }
        hdrs.push((std::str::from_utf8(k).ok()?.to_string(), std::str::from_utf8(v).ok()?.to_string()));
        pos += ll + 2;
    }
    let blen = cl?;
    if blen > max_resp || hend + 4 + blen > raw.len() { return None; }
    Some(Http1Resp { _status: status, _hdrs: hdrs, body: raw[hend + 4..hend + 4 + blen].to_vec() })
}

// --- 9. NetBroker S0..S1 admission with real std::collections::HashMap ---
#[derive(Clone)]
struct CapSlot {
    slot_ep: i64, boot_id: i64, owner_dom: i64, owner_gen: i64, net_ep: i64,
    cap_kind: i64, op_mask: i64, flags: i64, sink_mask: i64, scheme_mask: i64, tls_mode: i64,
    pmin: i64, pmax: i64, max_conns: i64, active_conns: i64, resolver_id: i64,
    lease_exp: i64, active: i64, refs: i64, parent_slot: i64, host_pat: String,
}
#[derive(Clone)]
struct Principal { gen: i64, live: bool, untrusted: i64, hwm: i64, fhwm: i64, sinks: i64 }
#[derive(Clone, Default)]
struct DomCounters { live_ops: i64, live_handles: i64, live_resolves: i64, staging_bytes: i64, head_credit: i64 }
#[derive(Clone)]
struct OpRec { op_id: i64, _gen: i64, slot_id: i64, slot_ep: i64, owner_dom: i64, owner_gen: i64, cancelled: bool }
#[derive(Clone)]
struct HandleRec { _hid: i64, _gen: i64, op_id: i64 }
#[derive(Clone)]
struct ResolveRec { _rid: i64, _op_id: i64, _host: String, _addr: [u8; 4] }
#[derive(Clone)]
struct StagedReq { _charge: i64, url: ParsedUrl, _head: String }
#[derive(Clone)]
struct RateWin { win_ms: i64, cnt: i64 }
// Structural-sharing persistent BrokerState using Rc<HashMap<...>> so S0/S1 only clone modified maps.
#[derive(Clone)]
struct BrokerState {
    boot_id: i64, now_ms: i64, net_ep: i64, quar: i64,
    next_id: i64, next_hid: i64, next_gen: i64, total_ops: i64, total_resolves: i64, res_id: i64,
    princs: Rc<HashMap<i64, Principal>>, slots: Rc<HashMap<i64, CapSlot>>, dcs: Rc<HashMap<i64, DomCounters>>,
    ops: Rc<HashMap<i64, OpRec>>, handles: Rc<HashMap<i64, HandleRec>>, staged: Rc<HashMap<i64, StagedReq>>,
    resolves: Rc<HashMap<i64, ResolveRec>>, dns_rates: Rc<HashMap<i64, RateWin>>,
}
fn broker_admit_s0_s1(p0: &BrokerState, c_boot: i64, c_dom: i64, c_gen: i64, sid: i64, url_s: &str) -> i64 {
    let pr = match p0.princs.get(&c_dom) { Some(p) => p, None => return 0 };
    if !pr.live || pr.gen != c_gen || p0.boot_id != c_boot || p0.quar != 0 { return 0; }
    let sl = match p0.slots.get(&sid) { Some(s) => s, None => return 0 };
    if sl.active != 1 || sl.owner_dom != c_dom || sl.owner_gen != c_gen || sl.boot_id != c_boot { return 0; }
    if !matches!("GET", "GET" | "HEAD" | "POST" | "PUT" | "DELETE" | "PATCH") { return 0; }
    let pu0 = match url_parse(url_s) { Some(u) => u, None => return 0 };
    if pu0.host_ip == 0 && special_use_name_p(&pu0.host) { return 0; }
    let head = format!("GET {} HTTP/1.1\r\nHost: {}\r\nConnection: close\r\nAccept-Encoding: identity\r\n\r\n", pu0.target, pu0.host);
    let hlen = head.len() as i64;
    if hlen > 32768 { return 0; }
    let (oid, hid, gen) = (p0.next_id, p0.next_hid, p0.next_gen + 1);
    let dkey = (c_dom << 16) | c_gen;
    let mut ops1 = (*p0.ops).clone();
    ops1.insert(oid, OpRec { op_id: oid, _gen: gen, slot_id: sid, slot_ep: sl.slot_ep, owner_dom: c_dom, owner_gen: c_gen, cancelled: false });
    let mut handles1 = (*p0.handles).clone();
    handles1.insert(hid, HandleRec { _hid: hid, _gen: gen, op_id: oid });
    let mut staged1 = (*p0.staged).clone();
    staged1.insert(oid, StagedReq { _charge: hlen, url: pu0, _head: head });
    let mut dcs1 = (*p0.dcs).clone();
    let dc1 = dcs1.entry(dkey).or_default();
    dc1.live_ops += 1; dc1.live_handles += 1; dc1.staging_bytes += hlen; dc1.head_credit += 65536;
    let st1 = BrokerState {
        next_id: oid + 1, next_hid: hid + 1, next_gen: gen, total_ops: p0.total_ops + 1,
        ops: Rc::new(ops1), handles: Rc::new(handles1), staged: Rc::new(staged1), dcs: Rc::new(dcs1),
        ..p0.clone()
    };

    let hr = match st1.handles.get(&hid) { Some(h) => h, None => return 0 };
    let op = match st1.ops.get(&hr.op_id) { Some(o) => o, None => return 0 };
    let sr = match st1.staged.get(&op.op_id) { Some(s) => s, None => return 0 };
    let sl1 = match st1.slots.get(&op.slot_id) { Some(s) => s, None => return 0 };
    if op.cancelled || sr.url.canon != url_s { return 0; }
    let hmatch = if sl1.host_pat == "*" || sl1.host_pat == sr.url.host { 1 } else { 0 };
    let rw1 = match st1.dns_rates.get(&dkey) {
        Some(rw) if st1.now_ms - rw.win_ms < 1000 => RateWin { win_ms: rw.win_ms, cnt: rw.cnt + 1 },
        _ => RateWin { win_ms: st1.now_ms, cnt: 1 },
    };
    if !os_net_resolve_allowed_core(
        sl1.active, if sl1.parent_slot == 0 { 1 } else { 0 }, sl1.boot_id, st1.boot_id,
        sl1.owner_dom, op.owner_dom, sl1.owner_gen, op.owner_gen,
        sl1.net_ep, st1.net_ep, op.slot_ep, sl1.slot_ep,
        st1.now_ms, sl1.lease_exp, st1.quar, pr.untrusted, pr.hwm, pr.fhwm, pr.sinks,
        sl1.cap_kind, sl1.op_mask, sl1.flags, sl1.sink_mask, sl1.scheme_mask, sl1.tls_mode,
        sl1.pmin, sl1.pmax, 1, sr.url.scheme_bit, sr.url.port, hmatch, sr.url.host_ip, 1,
        sl1.max_conns - sl1.active_conns,
    ) || sl1.resolver_id != st1.res_id || rw1.cnt > 20 { return 0; }
    let rid = st1.next_id;
    let mut slots2 = (*st1.slots).clone();
    slots2.get_mut(&sid).unwrap().refs += 1;
    let mut dcs2 = (*st1.dcs).clone();
    dcs2.entry(dkey).or_default().live_resolves += 1;
    let mut rates2 = (*st1.dns_rates).clone();
    rates2.insert(dkey, rw1);
    let mut resolves2 = (*st1.resolves).clone();
    resolves2.insert(rid, ResolveRec { _rid: rid, _op_id: oid, _host: sr.url.host.clone(), _addr: [1, 1, 1, 1] });
    let st2 = BrokerState {
        total_resolves: st1.total_resolves + 1,
        slots: Rc::new(slots2), dcs: Rc::new(dcs2), dns_rates: Rc::new(rates2), resolves: Rc::new(resolves2),
        ..st1
    };
    let ok = black_box(st2.resolves.contains_key(&rid));
    if ok { 1 } else { 0 }
}

struct Row { id: &'static str, p50: f64, p99: f64, min_ns: f64, max_ns: f64, chk: i64 }
fn summarize(id: &'static str, mut s: Vec<f64>, chk: i64) -> Row {
    s.sort_by(|a, b| a.partial_cmp(b).unwrap());
    let n = s.len();
    Row { id, p50: s[n / 2], p99: s[(n * 99) / 100], min_ns: s[0], max_ns: s[n - 1], chk }
}

fn main() {
    let wire_path = std::env::args().nth(1).unwrap_or_else(|| "/tmp/an-s2/t2h.wire".to_string());
    let wire = std::fs::read(&wire_path).expect("failed to read AOSN1 wire fixture");
    const B: usize = 101;
    const B2: usize = 201;
    let mut rows = Vec::with_capacity(9);

    // 1. os_net_zone_v4 (201 x 2,000 = 402,000)
    let v4t = black_box([[93i64, 184, 216, 0], [10, 0, 2, 0], [127, 0, 0, 0], [169, 254, 1, 0]]);
    let mut acc = 0i64;
    for i in (1..=2000i64).rev() { let r = v4t[(i & 3) as usize]; acc += os_net_zone_v4(r[0], r[1], r[2], i & 255); }
    black_box(acc);
    let mut s = Vec::with_capacity(B2); let mut chk = 0i64;
    for _ in 0..B2 {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in (1..=2000i64).rev() { let r = v4t[(i & 3) as usize]; a += os_net_zone_v4(r[0], r[1], r[2], i & 255); }
        s.push(t0.elapsed().as_nanos() as f64 / 2000.0); chk += a;
    }
    assert_eq!(chk, 603000);
    rows.push(summarize("os_net_zone_v4", s, chk));

    // 2. os_net_zone_v6 (201 x 2,000 = 402,000)
    let v6w = black_box([
        (8193u64 | (3512u64 << 16), 0u64),
        (64512u64, 0u64),
        (0u64, 1u64 << 48),
        (65152u64, 0u64),
    ]);
    for i in (1..=2000i64).rev() {
        let k = (i & 3) as usize;
        let w1 = if k == 2 { v6w[k].1 } else { (v6w[k].1 & 0x0000_ffff_ffff_ffff) | (((i & 255) as u64) << 48) };
        acc += os_net_zone_v6_words(v6w[k].0, w1);
    }
    black_box(acc);
    let mut s = Vec::with_capacity(B2); chk = 0;
    for _ in 0..B2 {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in (1..=2000i64).rev() {
            let k = (i & 3) as usize;
            let w1 = if k == 2 { v6w[k].1 } else { (v6w[k].1 & 0x0000_ffff_ffff_ffff) | (((i & 255) as u64) << 48) };
            a += os_net_zone_v6_words(v6w[k].0, w1);
        }
        s.push(t0.elapsed().as_nanos() as f64 / 2000.0); chk += a;
    }
    assert_eq!(chk, 301500);
    rows.push(summarize("os_net_zone_v6", s, chk));

    // 3. os_net_tx_chunk_ok (201 x 1,000 = 201,000)
    let mut tx_f = black_box([1u64,0,1,7,7,1,1,5,5,1,1,1,1,2,2,1,1,1000,60000,0,1,0,63,16,0,4096,4194304]);
    for i in (1..=1000i64).rev() { tx_f[17] = 1000 + (i & 255) as u64; tx_f[24] = ((i & 63) << 10) as u64; acc += os_net_tx_chunk_ok_buf(&tx_f); }
    black_box(acc);
    let mut s = Vec::with_capacity(B2); chk = 0;
    for _ in 0..B2 {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in (1..=1000i64).rev() { tx_f[17] = 1000 + (i & 255) as u64; tx_f[24] = ((i & 63) << 10) as u64; a += os_net_tx_chunk_ok_buf(black_box(&tx_f)); }
        s.push(t0.elapsed().as_nanos() as f64 / 1000.0); chk += a;
    }
    assert_eq!(chk, 201000);
    rows.push(summarize("os_net_tx_chunk_ok", s, chk));

    // 4. os_net_dial_allowed_core (201 x 1,000 = 201,000)
    let mut dl_f = black_box([1u64,1,1,1,5,5,1,1,1,1,7,7,1000,60000,0,0,1,0,63,0,1,0,16,4,1,1,443,443,1,1,443,3,1,0,0,8]);
    for i in (1..=1000i64).rev() { dl_f[12] = 1000 + (i & 255) as u64; acc += os_net_dial_allowed_buf(&dl_f); }
    black_box(acc);
    let mut s = Vec::with_capacity(B2); chk = 0;
    for _ in 0..B2 {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in (1..=1000i64).rev() { dl_f[12] = 1000 + (i & 255) as u64; a += os_net_dial_allowed_buf(black_box(&dl_f)); }
        s.push(t0.elapsed().as_nanos() as f64 / 1000.0); chk += a;
    }
    assert_eq!(chk, 201000);
    rows.push(summarize("os_net_dial_allowed_core", s, chk));

    // 5. os_net_url_parse (exact same alternating 2 HTTPS URLs as aliennet_bench.aln)
    let u0 = String::from("https://upload.alienos.example:443/v1/photos?album=summer#top");
    let u1 = String::from("https://dns.alienos.example/dns-query?name=example.com");
    for i in (1..=2000i64).rev() {
        let u = if (i & 1) == 0 { u0.as_str() } else { u1.as_str() };
        if let Some(p) = url_parse(black_box(u)) { acc += black_box(p.port); }
    }
    black_box(acc);
    let mut s = Vec::with_capacity(B); chk = 0;
    for _ in 0..B {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in (1..=500i64).rev() {
            let u = if (i & 1) == 0 { u0.as_str() } else { u1.as_str() };
            if let Some(p) = url_parse(black_box(u)) { black_box(&p.canon); a += 1; }
        }
        s.push(t0.elapsed().as_nanos() as f64 / 500.0); chk += a;
    }
    assert_eq!(chk, 50500);
    rows.push(summarize("os_net_url_parse", s, chk));

    // 6. os_net_policy_validate (364 B canonical AOSN1 v3 wire)
    for _ in 0..500 { acc += policy_validate_wire_rs(black_box(&wire)); }
    black_box(acc);
    let mut s = Vec::with_capacity(B); chk = 0;
    for _ in 0..B {
        let t0 = Instant::now(); let mut a = 0i64;
        for _ in 0..500 { a += policy_validate_wire_rs(black_box(&wire)); }
        s.push(t0.elapsed().as_nanos() as f64 / 500.0); chk += a;
    }
    assert_eq!(chk, 50500);
    rows.push(summarize("os_net_policy_validate", s, chk));

    // 7. l2l3_eth_build_pad_a33 (in-place 50->60 B TX DMA buffer)
    let mut l2_in = [0u8; 64];
    l2_in[..6].fill(0xff); l2_in[6] = 2; l2_in[11] = 1; l2_in[13] = 0x08;
    l2_in[16..52].fill(b'A');
    let mut l2_out = [0u8; 64];
    for i in 0..500 { l2_in[16] = i as u8; acc += l2l3_eth_build_pad_rs(black_box(&l2_in), 36, black_box(&mut l2_out)); }
    black_box(acc);
    let mut s = Vec::with_capacity(B); chk = 0;
    for _ in 0..B {
        let t0 = Instant::now(); let mut a = 0i64;
        for i in 0..500 { l2_in[16] = i as u8; a += l2l3_eth_build_pad_rs(black_box(&l2_in), 36, black_box(&mut l2_out)); }
        s.push(t0.elapsed().as_nanos() as f64 / 500.0); chk += a;
    }
    assert_eq!(chk, 3030000);
    rows.push(summarize("l2l3_eth_build_pad_a33", s, chk));

    // 8. os_net_http1_resp_feed (exact same 3-header response as aliennet_bench.aln)
    let h1 = b"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: 27\r\nConnection: close\r\n\r\n{\"status\":\"ok\",\"items\":42}\n".to_vec();
    for _ in 0..2000 { if let Some(r) = http1_resp_feed(black_box(&h1), 65536) { acc += black_box(r.body.len() as i64); } }
    black_box(acc);
    let mut s = Vec::with_capacity(B); chk = 0;
    for _ in 0..B {
        let t0 = Instant::now(); let mut a = 0i64;
        for _ in 0..500 { if let Some(r) = http1_resp_feed(black_box(&h1), 65536) { a += r.body.len() as i64; black_box(&r.body); } }
        s.push(t0.elapsed().as_nanos() as f64 / 500.0); chk += a;
    }
    assert_eq!(chk, 1363500);
    rows.push(summarize("os_net_http1_resp_feed", s, chk));

    // 9. net_broker_admit_s0_s1 (structural-sharing Rc<HashMap>)
    let mut princs = HashMap::new();
    princs.insert(5, Principal { gen: 1, live: true, untrusted: 0, hwm: 0, fhwm: 0, sinks: 63 });
    let mut slots = HashMap::new();
    slots.insert(1, CapSlot {
        slot_ep: 1, boot_id: 1, owner_dom: 5, owner_gen: 1, net_ep: 1, cap_kind: 0, op_mask: 1,
        flags: 0, sink_mask: 16, scheme_mask: 1, tls_mode: 1, pmin: 443, pmax: 443, max_conns: 16,
        active_conns: 0, resolver_id: 1, lease_exp: 0, active: 1, refs: 0, parent_slot: 0, host_pat: "*".to_string(),
    });
    let br = BrokerState {
        boot_id: 1, now_ms: 1000, net_ep: 1, quar: 0, next_id: 1, next_hid: 1, next_gen: 1,
        total_ops: 0, total_resolves: 0, res_id: 1,
        princs: Rc::new(princs), slots: Rc::new(slots),
        dcs: Rc::new(HashMap::new()), ops: Rc::new(HashMap::new()), handles: Rc::new(HashMap::new()),
        staged: Rc::new(HashMap::new()), resolves: Rc::new(HashMap::new()), dns_rates: Rc::new(HashMap::new()),
    };
    let u2 = String::from("https://api.alienos.example/v1/status");
    for _ in 0..100 { acc += broker_admit_s0_s1(&br, 1, 5, 1, 1, black_box(u2.as_str())); }
    black_box(acc);
    let mut s = Vec::with_capacity(B); chk = 0;
    for _ in 0..B {
        let t0 = Instant::now(); let mut a = 0i64;
        for _ in 0..100 { a += broker_admit_s0_s1(&br, 1, 5, 1, 1, black_box(u2.as_str())); }
        s.push(t0.elapsed().as_nanos() as f64 / 100.0); chk += a;
    }
    assert_eq!(chk, 10100);
    rows.push(summarize("net_broker_admit_s0_s1", s, chk));

    println!("{{\n  \"compiler\": \"rustc -C opt-level=3 -C target-cpu=native\",\n  \"benchmarks\": [");
    for (i, r) in rows.iter().enumerate() {
        println!(
            "    {{\"id\":\"{}\",\"p50_ns\":{:.2},\"p99_ns\":{:.2},\"min_ns\":{:.2},\"max_ns\":{:.2},\"checksum\":{}}}{}",
            r.id, r.p50, r.p99, r.min_ns, r.max_ns, r.chk,
            if i + 1 == rows.len() { "" } else { "," }
        );
    }
    println!("  ]\n}}");
}
