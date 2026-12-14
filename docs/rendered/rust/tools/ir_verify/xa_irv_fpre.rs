// [Alien pure view (rust) | 133 fns, 0 structs | 4 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Read unsigned byte at offset `p` in `s`.
// local
fn xav_fp_u8(s: String, p: i64) -> i64 {
    al_at(s, p)
}

/// Read signed 8-bit integer at offset `p` in `s`.
// local
fn xav_fp_i8(s: String, p: i64) -> i64 {
    let b = al_at(s, p);
    if (b >= 128) {
        al_wrap((b - 256))
    } else {
        b
    }
}

/// Read unsigned 32-bit little-endian integer at offset `p` in `s`.
// local
fn xav_fp_u32(s: String, p: i64) -> i64 {
    (al_at(s, p) | (al_wrap((al_at(s, al_wrap((p + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((p + 2))) << 16)) | al_wrap((al_at(s, al_wrap((p + 3))) << 24)))))
}

/// Read signed 32-bit little-endian integer at offset `p` in `s`.
// local
fn xav_fp_i32(s: String, p: i64) -> i64 {
    let u = xav_fp_u32(s, p);
    if (u >= 2147483648) {
        al_wrap((u - 4294967296))
    } else {
        u
    }
}

/// Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61).
// local
fn xav_fp_u64(s: String, p: i64) -> Val {
    (xav_fp_u32(s, p) + (xav_fp_u32(s, al_wrap((p + 4))) * 4294967296))
}

/// Convert a raw byte string to lowercase hexadecimal.
// local
fn xav_fp_hex_loop(s: String, i: i64, n: i64, acc: Vec<Val>) -> String {
    if (i >= n) {
        string_join(reverse(acc), "")
    } else {
        let b = al_at(s, i);
        let dig = "0123456789abcdef";
        let hi = (&dig[(b >> 4)..al_wrap(((b >> 4) + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let lo = (&dig[(b & 15)..al_wrap(((b & 15) + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xav_fp_hex_loop(s, al_wrap((i + 1)), n, cons(concat(hi, lo), acc))
    }
}

/// Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding.
// local
fn xav_fp_sha256_hex(s: String) -> String {
    xav_fp_hex_loop(sha256(s), 0, 32, None)
}

/// Decode one hex nibble character to 0..15.
// local
fn xav_fp_hex_nib(c: i64) -> i64 {
    if ((c >= 48) && (c <= 57)) {
        al_wrap((c - 48))
    } else if ((c >= 97) && (c <= 102)) {
        al_wrap((c - 87))
    } else {
        al_wrap((c - 55))
    }
}

/// Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`.
// local
fn xav_fp_find_item(iv: Vec<Val>, lo: i64, hi: i64, va: i64) -> Val {
    if (lo >= hi) {
        None
    } else {
        let mid = (al_wrap((lo + hi)) >> 1);
        let it = al_at(iv, mid);
        let st = al_at(it, 2);
        let en = al_at(it, 3);
        if (va < st) {
            xav_fp_find_item(iv, lo, mid, va)
        } else if (va >= en) {
            xav_fp_find_item(iv, al_wrap((mid + 1)), hi, va)
        } else {
            it
        }
    }
}

/// True when `va` lies inside the 8-byte flag word `[g, g + 8)`.
// local
fn xav_fp_in_flag_p(va: Val, g: i64) -> bool {
    ((va >= g) && (va < (g + 8)))
}

/// True when `[va, va + w)` overlaps `[g, g + 8)`.
// local
fn xav_fp_overlap_flag_p(va: Val, w: i64, g: i64) -> bool {
    ((va < (g + 8)) && ((va + w) > g))
}

/// True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3).
// local
fn xav_fp_pad_bytes_p(s: String, p: i64, end: i64) -> bool {
    if (p >= end) {
        true
    } else {
        let b0 = al_at(s, p);
        if ((b0 == 144) || (b0 == 204)) {
            xav_fp_pad_bytes_p(s, al_wrap((p + 1)), end)
        } else if ((b0 == 102) && (al_wrap((p + 1)) < end) && (al_at(s, al_wrap((p + 1))) == 144)) {
            xav_fp_pad_bytes_p(s, al_wrap((p + 2)), end)
        } else if ((b0 == 15) && (al_wrap((p + 2)) < end) && (al_at(s, al_wrap((p + 1))) == 31)) {
            let mrm = al_at(s, al_wrap((p + 2)));
            let mod_ = (mrm >> 6);
            let rm = (mrm & 7);
            let sib = (if ((mod_ < 3) && (rm == 4)) { 1 } else { 0 });
            let disp = (if (mod_ == 1) { 1 } else { (if ((mod_ == 2) || ((mod_ == 0) && (rm == 5))) { 4 } else { 0 }) });
            let nxt = al_wrap((p + al_wrap((3 + al_wrap((sib + disp))))));
            if (nxt <= end) {
                xav_fp_pad_bytes_p(s, nxt, end)
            } else {
                None
            }
        } else if ((b0 == 102) &&
            (al_wrap((p + 2)) < end) &&
            (al_at(s, al_wrap((p + 1))) == 15) &&
            (al_at(s, al_wrap((p + 2))) == 31)) {
            xav_fp_pad_bytes_p(s, al_wrap((p + 1)), end)
        } else if ((b0 == 102) &&
            (al_wrap((p + 3)) < end) &&
            (al_at(s, al_wrap((p + 1))) == 46) &&
            (al_at(s, al_wrap((p + 2))) == 15) &&
            (al_at(s, al_wrap((p + 3))) == 31)) {
            xav_fp_pad_bytes_p(s, al_wrap((p + 2)), end)
        } else {
            None
        }
    }
}

/// True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span).
// local
fn xav_fp_pad_falls_through_p(s: String, p: i64, end: i64) -> bool {
    if (p >= end) {
        true
    } else if (al_at(s, p) == 204) {
        None
    } else {
        xav_fp_pad_falls_through_p(s, al_wrap((p + 1)), end)
    }
}

/// Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields.
// local
fn xav_fp_det_canon_hex() -> String {
    concat("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca", "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d", "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49", "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b", "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3", "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201", "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000", "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983", "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3")
}

/// Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body.
// local
fn xav_fp_det_open_offs() -> Vec<Val> {
    vec![1, 14, 21, 28, 95, 121, 162, 241, 267, 303, 329, 370, 423, 449, 521]
}

/// Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374.
// local
fn xav_fp_sse42_canon_hex() -> String {
    concat("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c", "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8", "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05", "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49", "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000", "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8", "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d")
}

/// True when offset `i` lies inside one of the 4-byte open relocation fields `opens`.
// local
fn xav_fp_in_open_p(i: i64, opens: Vec<Val>) -> bool {
    if opens.is_none() {
        None
    } else if ((i >= head(opens)) && (i < al_wrap((head(opens) + 4)))) {
        true
    } else {
        xav_fp_in_open_p(i, tail(opens))
    }
}

/// Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`.
// local
fn xav_fp_match_skel(elf: String, foff: i64, hex: String, opens: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xav_fp_in_open_p(i, opens))) {
        xav_fp_match_skel(elf, foff, hex, opens, al_wrap((i + 1)), n)
    } else {
        let want = (al_wrap((xav_fp_hex_nib(al_at(hex, al_wrap((2 * i)))) << 4)) | xav_fp_hex_nib(al_at(hex, al_wrap((al_wrap((2 * i)) + 1)))));
        if (al_at(elf, al_wrap((foff + i))) == want) {
            xav_fp_match_skel(elf, foff, hex, opens, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`.
// local
fn xav_fp_det_rip(elf: String, va: i64, foff: i64, off: i64) -> i64 {
    al_wrap((al_wrap((va + al_wrap((off + 4)))) + xav_fp_i32(elf, al_wrap((foff + off)))))
}

/// Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2).
// local
fn xav_fp_check_sse42(elf: String, vbase: i64, dv: i64, fb_end: i64, sse_it: Val, envp_va: i64, g_fma: i64, g_f16: i64, g_sha: i64) -> String {
    if (sse_it.is_none() || (!(al_eq(al_at(sse_it, 1), sym("stub"))))) {
        "missing canonical m4b_detect_sse42 stub"
    } else {
        let va = al_at(sse_it, 2);
        let en = al_at(sse_it, 3);
        let foff = al_wrap((va - vbase));
        if (!(al_wrap((en - va)) == 408)) {
            "m4b_detect_sse42 length differs from canonical 408 bytes"
        } else if (!(al_truthy(&(xav_fp_match_skel(elf, foff, xav_fp_sse42_canon_hex(), vec![33, 180, 197, 374], 0, 408))))) {
            "m4b_detect_sse42 bytes or internal CFG differ from canonical"
        } else {
            let e1_va = xav_fp_det_rip(elf, va, foff, 33);
            let g_sse_r = xav_fp_det_rip(elf, va, foff, 180);
            let e2_va = xav_fp_det_rip(elf, va, foff, 197);
            let g_sse = xav_fp_det_rip(elf, va, foff, 374);
            if ((!(e1_va == envp_va)) || (!(e2_va == envp_va))) {
                "m4b_detect_sse42 rt_cli_envp target disagrees with detector"
            } else if (!(g_sse_r == g_sse)) {
                "m4b_detect_sse42 rt_has_sse42 load and store targets disagree"
            } else if (!((g_sse & 7) == 0)) {
                "m4b_detect_sse42 flag word is not 8-byte aligned"
            } else if ((g_sse < dv) || (al_wrap((g_sse + 8)) > fb_end)) {
                "m4b_detect_sse42 flag word is not file-backed in RW data"
            } else if ((g_sse == g_fma) || (g_sse == g_f16) || (g_sse == g_sha)) {
                "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags"
            } else {
                ""
            }
        }
    }
}

/// Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`.
// local
fn xav_fp_check_detector(elf: String, vbase: i64, data_off: i64, dv: i64, data_filesz: i64, data_memsz: i64, iv: Vec<Val>, niv: i64, det_it: Vec<Val>) -> Vec<Val> {
    let va = al_at(det_it, 2);
    let en = al_at(det_it, 3);
    let foff = al_wrap((va - vbase));
    let rw_end = al_wrap((dv + data_memsz));
    let fb_end = al_wrap((dv + data_filesz));
    if (!(al_wrap((en - va)) == 527)) {
        vec!["m4b_detect_cpu_features length differs from canonical 527 bytes", 0, 0, 0, 0]
    } else if (!(al_truthy(&(xav_fp_match_skel(elf, foff, xav_fp_det_canon_hex(), xav_fp_det_open_offs(), 0, 527))))) {
        vec![
            "m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical",
            0,
            0,
            0,
            0
        ]
    } else {
        let sse_va = xav_fp_det_rip(elf, va, foff, 1);
        let sse_it = xav_fp_find_item(iv, 0, niv, sse_va);
        let z_fma = xav_fp_det_rip(elf, va, foff, 14);
        let z_f16 = xav_fp_det_rip(elf, va, foff, 21);
        let z_sha = xav_fp_det_rip(elf, va, foff, 28);
        let g_f16 = xav_fp_det_rip(elf, va, foff, 162);
        let g_fma = xav_fp_det_rip(elf, va, foff, 370);
        let g_sha = xav_fp_det_rip(elf, va, foff, 521);
        let e1 = xav_fp_det_rip(elf, va, foff, 95);
        let e2 = xav_fp_det_rip(elf, va, foff, 241);
        let e3 = xav_fp_det_rip(elf, va, foff, 303);
        let e4 = xav_fp_det_rip(elf, va, foff, 423);
        let s1 = xav_fp_det_rip(elf, va, foff, 121);
        let s2 = xav_fp_det_rip(elf, va, foff, 267);
        let s3 = xav_fp_det_rip(elf, va, foff, 329);
        let s4 = xav_fp_det_rip(elf, va, foff, 449);
        if (sse_it.is_none() || (!(sse_va == al_at(sse_it, 2)))) {
            vec!["m4b_detect_cpu_features leading call does not target a stub start", 0, 0, 0, 0]
        } else if (!((z_fma == g_fma) && (z_f16 == g_f16) && (z_sha == g_sha))) {
            vec!["m4b_detect_cpu_features zero-store and set-to-1 store targets disagree", 0, 0, 0, 0]
        } else if (!((e1 == e2) && (e2 == e3) && (e3 == e4))) {
            vec!["m4b_detect_cpu_features rt_cli_envp loads disagree", 0, 0, 0, 0]
        } else if (!(((g_fma & 7) == 0) && ((g_f16 & 7) == 0) && ((g_sha & 7) == 0))) {
            vec!["detector flag word is not 8-byte aligned", 0, 0, 0, 0]
        } else if (!((g_fma >= dv) &&
            (al_wrap((g_fma + 8)) <= fb_end) &&
            (g_f16 >= dv) &&
            (al_wrap((g_f16 + 8)) <= fb_end) &&
            (g_sha >= dv) &&
            (al_wrap((g_sha + 8)) <= fb_end))) {
            vec!["detector flag word is not file-backed in RW data", 0, 0, 0, 0]
        } else if ((g_fma == g_f16) || (g_fma == g_sha) || (g_f16 == g_sha)) {
            vec!["detector flag words overlap each other", 0, 0, 0, 0]
        } else if (al_truthy(&(xav_fp_in_flag_p(e1, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(e1, g_f16))) ||
            al_truthy(&(xav_fp_in_flag_p(s1, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(s1, g_f16))) ||
            al_truthy(&(xav_fp_in_flag_p(s2, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(s2, g_f16))) ||
            al_truthy(&(xav_fp_in_flag_p(s3, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(s3, g_f16))) ||
            al_truthy(&(xav_fp_in_flag_p(s4, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(s4, g_f16))) ||
            (e1 < dv) ||
            (e1 >= rw_end) ||
            (s1 < dv) ||
            (s1 >= rw_end) ||
            (s2 < dv) ||
            (s2 >= rw_end) ||
            (s3 < dv) ||
            (s3 >= rw_end) ||
            (s4 < dv) ||
            (s4 >= rw_end)) {
            vec!["detector envp or override string reference overlaps a flag or leaves RW data", 0, 0, 0, 0]
        } else if (!((xav_fp_u64(elf, al_wrap((data_off + al_wrap((g_fma - dv))))) == 0) &&
            (xav_fp_u64(elf, al_wrap((data_off + al_wrap((g_f16 - dv))))) == 0))) {
            vec!["detector flag word is nonzero in initial ELF image bytes", 0, 0, 0, 0]
        } else {
            let se = xav_fp_check_sse42(elf, vbase, dv, fb_end, sse_it, e1, g_fma, g_f16, g_sha);
            if (se == "") {
                vec!["", g_fma, g_f16, g_sha, sse_va]
            } else {
                vec![se, 0, 0, 0, 0]
            }
        }
    }
}

/// Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string).
// local
fn xav_fp_find_det_from_start(insts: Vec<Val>, i: i64, n: i64, iv: Vec<Val>, niv: i64, elf: String, vbase: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_at(insts, i);
        let kd = al_at(ins, 2);
        let tgt = al_at(ins, 3);
        if al_eq(kd, sym("call")) {
            let tit = xav_fp_find_item(iv, 0, niv, tgt);
            if ((!tit.is_none()) &&
                al_eq(al_at(tit, 1), sym("stub")) &&
                (tgt == al_at(tit, 2)) &&
                (al_wrap((al_at(tit, 3) - al_at(tit, 2))) == 527) &&
                al_truthy(&(xav_fp_match_skel(elf, al_wrap((al_at(tit, 2) - vbase)), xav_fp_det_canon_hex(), xav_fp_det_open_offs(), 0, 527)))) {
                tit
            } else {
                xav_fp_find_det_from_start(insts, al_wrap((i + 1)), n, iv, niv, elf, vbase)
            }
        } else {
            xav_fp_find_det_from_start(insts, al_wrap((i + 1)), n, iv, niv, elf, vbase)
        }
    }
}

/// Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`.
// local
fn xav_fp_parse_data_objs(objs: Vec<Val>, dv: i64, rw_end: i64, prev_end: i64, iset: HashMap<Val, Val>, m: HashMap<Val, Val>, ranges: Vec<Val>) -> Vec<Val> {
    if objs.is_none() {
        vec!["", m, reverse(ranges)]
    } else {
        let o = head(objs);
        if (!(pairp(o) &&
            (xav_list_len(o) == 3) &&
            stringp(nth(0, o)) &&
            al_truthy(&(fixnump(nth(1, o)))) &&
            al_truthy(&(fixnump(nth(2, o)))))) {
            vec!["malformed data-objs entry", m, None]
        } else {
            let nm = nth(0, o);
            let base = nth(1, o);
            let sz = nth(2, o);
            let en = al_wrap((base + sz));
            if m.contains_key(nm) {
                vec![concat("duplicate data-objs entry name: ", nm), m, None]
            } else if iset.contains_key(nm) {
                vec![concat("data-objs entry name collides with code item: ", nm), m, None]
            } else if ((sz < 0) || (base < dv) || (en > rw_end)) {
                vec![concat("data-objs entry out of RW segment bounds: ", nm), m, None]
            } else if ((sz > 0) && (base < prev_end)) {
                vec![concat("data-objs entry overlaps a preceding object: ", nm), m, None]
            } else {
                xav_fp_parse_data_objs(tail(objs), dv, rw_end, (if (sz > 0) { en } else { prev_end }), iset, map_put(m, nm, cons(base, sz)), (if (sz > 0) { cons(cons(base, en), ranges) } else { ranges }))
            }
        }
    }
}

/// Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`.
// local
fn xav_fp_build_rt_bss_objs(lbls: Vec<Val>, rt_bss_base: i64, rt_bss_size: i64, acc: Vec<Val>) -> Vec<Val> {
    if lbls.is_none() {
        reverse(acc)
    } else {
        let e = head(lbls);
        let nxt = tail(lbls);
        let off = nth(1, e);
        let end = (if nxt.is_none() { rt_bss_size } else { nth(1, head(nxt)) });
        xav_fp_build_rt_bss_objs(nxt, rt_bss_base, rt_bss_size, cons(vec![nth(0, e), al_wrap((rt_bss_base + off)), al_wrap((end - off))], acc))
    }
}

/// Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`.
// local
fn xav_fp_match_prefix(xs: Vec<Val>, pfx: Vec<Val>) -> (bool, Vec<Val>) {
    if pfx.is_none() {
        cons(true, xs)
    } else if xs.is_none() {
        cons(None, None)
    } else if (head(xs) == head(pfx)) {
        xav_fp_match_prefix(tail(xs), tail(pfx))
    } else {
        cons(None, None)
    }
}

/// Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`.
// local
fn xav_fp_check_mid_and_suffix(xs: Vec<Val>, nrem: i64, nsuf: i64, min_va: i64, max_va: i64, suf: Vec<Val>) -> String {
    if (nrem < nsuf) {
        "data-objs missing relocated runtime BSS suffix"
    } else if (nrem == nsuf) {
        if (xs == suf) {
            ""
        } else {
            "data-objs relocated runtime BSS entries do not match rebuilt layout"
        }
    } else {
        let o = head(xs);
        let base = nth(1, o);
        let sz = nth(2, o);
        if ((base < min_va) || (al_wrap((base + sz)) > max_va)) {
            concat("data-objs user entry overlaps runtime region: ", nth(0, o))
        } else {
            xav_fp_check_mid_and_suffix(tail(xs), al_wrap((nrem - 1)), nsuf, min_va, max_va, suf)
        }
    }
}

/// Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags.
// local
fn xav_fp_check_grounded_dobjs(dobjs: Vec<Val>, m: HashMap<Val, Val>, dv: i64, fb_end: i64, rw_end: i64, rt_fb: Vec<Val>, rtdsz: i64, rt_bss_sz: i64, rt_bss_lbls: Vec<Val>, g_fma: i64, g_f16: i64, g_sha: i64) -> String {
    let pr = xav_fp_match_prefix(dobjs, rt_fb);
    let rt_bss_base = al_wrap((rw_end - rt_bss_sz));
    let want_suf = xav_fp_build_rt_bss_objs(rt_bss_lbls, rt_bss_base, rt_bss_sz, None);
    let fma = m.get("rt_has_avx2_fma");
    let f16 = m.get("rt_has_f16c");
    let sha = m.get("rt_has_sha_ni");
    let s41 = m.get("rt_has_sse41");
    let a512 = m.get("rt_has_avx512vl_dq");
    let rs = m.get("rt_static_roots_start");
    let re = m.get("rt_static_roots_end");
    if (!al_truthy(&(head(pr)))) {
        "data-objs runtime file-backed prefix does not match rebuilt runtime data layout"
    } else if (rt_bss_base < fb_end) {
        "data-objs relocated runtime BSS extends into file-backed data"
    } else if (fma.is_none() || (!(head(fma) == g_fma)) || (!(tail(fma) == 8))) {
        "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address"
    } else if (f16.is_none() || (!(head(f16) == g_f16)) || (!(tail(f16) == 8))) {
        "data-objs missing dedicated 8-byte rt_has_f16c at detector address"
    } else if (sha.is_none() || (!(head(sha) == g_sha)) || (!(tail(sha) == 8))) {
        "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address"
    } else if ((!s41.is_none()) &&
        ((!(tail(s41) == 8)) ||
            (!((head(s41) & 7) == 0)) ||
            (head(s41) < dv) ||
            (al_wrap((head(s41) + 8)) > fb_end) ||
            (head(s41) == g_fma) ||
            (head(s41) == g_f16) ||
            (head(s41) == g_sha))) {
        "data-objs invalid rt_has_sse41 guard flag entry"
    } else if ((!a512.is_none()) &&
        ((!(tail(a512) == 8)) ||
            (!((head(a512) & 7) == 0)) ||
            (head(a512) < dv) ||
            (al_wrap((head(a512) + 8)) > fb_end) ||
            (head(a512) == g_fma) ||
            (head(a512) == g_f16) ||
            (head(a512) == g_sha) ||
            ((!s41.is_none()) && (head(a512) == head(s41))))) {
        "data-objs invalid rt_has_avx512vl_dq guard flag entry"
    } else if (pairp(rs) &&
        pairp(re) &&
        (((g_fma >= head(rs)) && (g_fma < head(re))) ||
            ((g_f16 >= head(rs)) && (g_f16 < head(re))) ||
            ((!s41.is_none()) && (head(s41) >= head(rs)) && (head(s41) < head(re))) ||
            ((!a512.is_none()) && (head(a512) >= head(rs)) && (head(a512) < head(re))))) {
        "guard flag lies inside GC static root range"
    } else {
        xav_fp_check_mid_and_suffix(tail(pr), xav_list_len(tail(pr)), xav_list_len(want_suf), al_wrap((dv + rtdsz)), rt_bss_base, want_suf)
    }
}

/// True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted).
// local
fn xav_fp_in_data_objs_p(ranges: Vec<Val>, va: i64) -> bool {
    if ranges.is_none() {
        None
    } else if ((va >= head(head(ranges))) && (va <= tail(head(ranges)))) {
        true
    } else {
        xav_fp_in_data_objs_p(tail(ranges), va)
    }
}

/// Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`.
// local
fn xav_fp_scan_s_loop(elf: String, doff: i64, dv: i64, j: i64, end: i64, iv: Vec<Val>, niv: i64, vbase: i64, text_end: i64, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, acc: Vec<Val>) -> Vec<Val> {
    if (j >= end) {
        vec!["", reverse(acc)]
    } else {
        let w = xav_fp_u64(elf, al_wrap((doff + j)));
        if (al_truthy(&(xav_fp_in_flag_p(w, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(w, g_f16))) ||
            ((g_s41 > 0) && al_truthy(&(xav_fp_in_flag_p(w, g_s41)))) ||
            ((g_512 > 0) && al_truthy(&(xav_fp_in_flag_p(w, g_512))))) {
            vec![concat("data word at ", (al_wrap((dv + j))).to_string(), " names a guard flag address"), None]
        } else if ((w >= vbase) && (w < al_wrap((vbase + 192)))) {
            vec![
                concat("data word at ", (al_wrap((dv + j))).to_string(), " points into ELF header prefix"),
                None
            ]
        } else if ((w >= al_wrap((vbase + 192))) && (w < al_wrap((vbase + text_end)))) {
            let it = xav_fp_find_item(iv, 0, niv, w);
            if it.is_none() {
                vec![
                    concat("data word at ", (al_wrap((dv + j))).to_string(), " points into an alignment gap"),
                    None
                ]
            } else {
                xav_fp_scan_s_loop(elf, doff, dv, al_wrap((j + 8)), end, iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, cons(vec![al_wrap((dv + j)), al_at(it, 0), w], acc))
            }
        } else {
            xav_fp_scan_s_loop(elf, doff, dv, al_wrap((j + 8)), end, iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, acc)
        }
    }
}

/// Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`.
// local
fn xav_fp_collect_lbl_pairs(iv: Vec<Val>, i: i64, n: i64, dobjs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (i < n) {
        let it = al_at(iv, i);
        xav_fp_collect_lbl_pairs(iv, al_wrap((i + 1)), n, dobjs, cons(vec![al_at(it, 0), al_at(it, 2)], acc))
    } else if pairp(dobjs) {
        let o = head(dobjs);
        xav_fp_collect_lbl_pairs(iv, i, n, tail(dobjs), cons(vec![nth(0, o), nth(1, o)], acc))
    } else {
        reverse(acc)
    }
}

/// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
/// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
fn xav_fp_user_insts_safe_p(insts: Vec<Val>) -> bool {
    if insts.is_none() {
        true
    } else if (!pairp(insts)) {
        None
    } else {
        let ins = head(insts);
        if (!(pairp(ins) && al_truthy(&(fixnump(head(ins)))))) {
            None
        } else {
            let op = head(ins);
            if ((op >= 46) && (op <= 50)) {
                None
            } else if (op == 51) {
                if tail(ins).is_none() {
                    xav_fp_user_insts_safe_p(tail(insts))
                } else {
                    None
                }
            } else if (op == 191) {
                if (tail(ins).is_none() ||
                    (pairp(tail(ins)) &&
                        tail(tail(ins)).is_none() &&
                        al_truthy(&(fixnump(nth(1, ins)))) &&
                        (nth(1, ins) >= 0) &&
                        (nth(1, ins) <= 31))) {
                    xav_fp_user_insts_safe_p(tail(insts))
                } else {
                    None
                }
            } else {
                xav_fp_user_insts_safe_p(tail(insts))
            }
        }
    }
}

/// Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops.
// local
fn xav_fp_extract_ufns(umir: Val, acc: Vec<Val>) -> (bool, Vec<Val>) {
    if umir.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(umir)) {
        cons(None, None)
    } else {
        let fe = head(umir);
        if (!(pairp(fe) &&
            (xav_list_len(fe) >= 5) &&
            stringp(nth(0, fe)) &&
            pairp(nth(4, fe)) &&
            al_truthy(&(xav_fp_user_insts_safe_p(nth(4, fe)))))) {
            cons(None, None)
        } else {
            xav_fp_extract_ufns(tail(umir), cons(vec![nth(0, fe), nth(4, fe)], acc))
        }
    }
}

/// Collect `(rt-name start-va)` pairs for all `rt` items in `iv`.
// local
fn xav_fp_collect_rt_items(iv: Vec<Val>, i: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        reverse(acc)
    } else {
        let it = al_at(iv, i);
        xav_fp_collect_rt_items(iv, al_wrap((i + 1)), n, (if al_eq(al_at(it, 1), sym("rt")) { cons(vec![al_at(it, 0), al_at(it, 2)], acc) } else { acc }))
    }
}

/// True when `iv` contains a `'stub` item named `nm`.
// local
fn xav_fp_has_stub_p(iv: Vec<Val>, i: i64, n: i64, nm: String) -> bool {
    if (i >= n) {
        None
    } else if (al_eq(al_at(al_at(iv, i), 1), sym("stub")) && (al_at(al_at(iv, i), 0) == nm)) {
        true
    } else {
        xav_fp_has_stub_p(iv, al_wrap((i + 1)), n, nm)
    }
}

/// Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`.
// local
// !caps: (!fs !exec)
fn xav_fp_run_grounding(comp: String, td: String, bclo: Val, jsyms: Val, dv: i64, vbase: i64, lbls: Vec<Val>, ufns: Vec<Val>, rt_items: Vec<Val>, o2_p: bool, cli_main_p: bool, init_args: Vec<Val>) -> (bool, Val) {
    let req_p = xav_path_join(td, "fpre-ground-req.aln");
    let out_p = xav_path_join(td, "fpre-ground-out.sexp");
    let body = concat(format_sexp(bclo), "\n", format_sexp(jsyms), "\n", dv.to_string(), "\n", vbase.to_string(), "\n", format_sexp(lbls), "\n", format_sexp(ufns), "\n", format_sexp(rt_items), "\n", format_sexp(vec![o2_p, cli_main_p]), "\n", format_sexp(init_args), "\n");
    write_file(req_p, body);
    let (ok, why) = xav_run_cmd(
    vec![comp, "--call", "xa-m4b-verify-grounding", "--aln-file-arg", req_p, "--out", out_p],
    "verify grounding"
);
    if (!al_truthy(&(ok))) {
        cons(None, concat("trusted grounding failed: ", why))
    } else {
        let forms = parse_lisp(read_file(out_p));
        if (pairp(forms) &&
            tail(forms).is_none() &&
            pairp(head(forms)) &&
            (xav_list_len(head(forms)) == 12)) {
            cons(true, head(forms))
        } else {
            cons(None, "malformed grounding response from compiler")
        }
    }
}

/// Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list.
// local
fn xav_fp_reenc_map(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xav_fp_reenc_map(tail(xs), map_put(m, nth(0, e), tail(e)))
    }
}

/// Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list.
// local
fn xav_fp_rt_reenc_map(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xav_fp_rt_reenc_map(tail(xs), map_put(m, nth(0, e), tail(e)))
    }
}

/// Build `stub-name -> stub-va` map from grounding `stub-vas` list.
// local
fn xav_fp_stub_va_map(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xav_fp_stub_va_map(tail(xs), map_put(m, nth(0, e), nth(1, e)))
    }
}

/// Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte.
// local
fn xav_fp_check_rt_fb_bytes(elf: String, data_off: i64, data_filesz: i64, rtdsz: i64, want_sha: String) -> String {
    if ((rtdsz < 0) || (rtdsz > data_filesz)) {
        "rebuilt runtime file-backed data size exceeds ELF data filesz"
    } else if (!(xav_fp_sha256_hex((&elf[data_off..al_wrap((data_off + rtdsz))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == want_sha)) {
        "ELF runtime file-backed data bytes differ from rebuilt runtime data"
    } else {
        ""
    }
}

/// Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte.
// local
fn xav_fp_check_stub_items(iv: Vec<Val>, i: i64, n: i64, elf: String, vbase: i64, tramp_end_va: i64, sv_m: HashMap<Val, Val>, init_va: i64, init_len: i64, init_sha: String, seen_init: bool) -> String {
    if (i >= n) {
        if al_truthy(&(seen_init)) {
            ""
        } else {
            "missing xa_init_program stub"
        }
    } else {
        let it = al_at(iv, i);
        if (!(al_eq(al_at(it, 1), sym("stub")))) {
            xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, seen_init)
        } else {
            let nm = al_at(it, 0);
            let st = al_at(it, 2);
            let en = al_at(it, 3);
            if (nm == "xa_init_program") {
                let r_end = al_wrap((st + init_len));
                if al_truthy(&(seen_init)) {
                    "duplicate xa_init_program stub"
                } else if (!(init_va == st)) {
                    "regenerated xa_init_program start VA disagrees with item start"
                } else if ((init_len <= 0) || (r_end > en)) {
                    "regenerated xa_init_program exceeds item bounds"
                } else if (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((r_end - vbase)), al_wrap((en - vbase))))))) {
                    "non-padding trailing bytes after regenerated xa_init_program"
                } else if (!(xav_fp_sha256_hex((&elf[al_wrap((st - vbase))..al_wrap((r_end - vbase))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == init_sha)) {
                    "ELF xa_init_program bytes differ from trusted init generator"
                } else {
                    xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, true)
                }
            } else if (!sv_m.contains_key(nm)) {
                concat("stub not emitted by trusted trampoline generator: ", nm)
            } else if (!(st == sv_m.get(nm))) {
                concat("stub VA disagrees with trusted trampoline generator: ", nm)
            } else if (st >= tramp_end_va) {
                concat("stub starts past regenerated trampoline prefix: ", nm)
            } else if ((en > tramp_end_va) &&
                (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((tramp_end_va - vbase)), al_wrap((en - vbase)))))))) {
                concat("non-padding bytes after regenerated trampoline prefix in ", nm)
            } else {
                xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, seen_init)
            }
        }
    }
}

/// Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record.
// local
fn xav_fp_check_stub_pin(iv: Vec<Val>, niv: i64, elf: String, vbase: i64, text_end: i64, stub_pin: Vec<Val>, init_pin: Vec<Val>) -> String {
    let tlen = nth(0, stub_pin);
    let tsha = nth(1, stub_pin);
    let sv_m = xav_fp_stub_va_map(nth(2, stub_pin), HashMap::new());
    let tend_off = al_wrap((192 + tlen));
    let iva = nth(0, init_pin);
    let ilen = nth(1, init_pin);
    let isha = nth(2, init_pin);
    if ((tlen <= 0) || (tend_off > text_end)) {
        "regenerated trampoline prefix exceeds text segment"
    } else if (!(xav_fp_sha256_hex((&elf[192..tend_off] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == tsha)) {
        "ELF trampoline/stub bytes differ from trusted trampoline generator"
    } else {
        xav_fp_check_stub_items(iv, 0, niv, elf, vbase, al_wrap((vbase + tend_off)), sv_m, iva, ilen, isha, None)
    }
}

/// Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`.
// local
fn xav_fp_check_rt_opens(raw: String, st: i64, opens: Vec<Val>, udata_lo: i64, udata_hi: i64, dranges: Vec<Val>, nm: String) -> String {
    if opens.is_none() {
        ""
    } else {
        let off = head(opens);
        let tva = al_wrap((al_wrap((st + al_wrap((off + 4)))) + xav_fp_i32(raw, off)));
        if ((tva >= udata_lo) && (tva < udata_hi) && al_truthy(&(xav_fp_in_data_objs_p(dranges, tva)))) {
            xav_fp_check_rt_opens(raw, st, tail(opens), udata_lo, udata_hi, dranges, nm)
        } else {
            concat("rt template open data relocation targets outside user data in ", nm, " at +", off.to_string())
        }
    }
}

/// Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template.
// local
fn xav_fp_mask_rt_opens(raw: String, opens: Vec<Val>, pos: i64, n: i64, acc: Vec<Val>) -> String {
    if opens.is_none() {
        bytes_concat(
            reverse(
                if (pos < n) {
                    cons((&raw[pos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                }
            )
        )
    } else {
        let off = head(opens);
        let acc1 = if (off > pos) {
            cons((&raw[pos..off] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        xav_fp_mask_rt_opens(raw, tail(opens), al_wrap((off + 4)), n, cons(bytes_u32(0), acc1))
    }
}

/// Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding).
// local
fn xav_fp_check_rt_reenc(iv: Vec<Val>, i: i64, n: i64, elf: String, vbase: i64, rt_m: HashMap<Val, Val>, udata_lo: i64, udata_hi: i64, dranges: Vec<Val>) -> String {
    if (i >= n) {
        ""
    } else {
        let it = al_at(iv, i);
        if (!(al_eq(al_at(it, 1), sym("rt")))) {
            xav_fp_check_rt_reenc(iv, al_wrap((i + 1)), n, elf, vbase, rt_m, udata_lo, udata_hi, dranges)
        } else {
            let nm = al_at(it, 0);
            let st = al_at(it, 2);
            let en = al_at(it, 3);
            let re = rt_m.get(nm);
            if re.is_none() {
                concat("rt item missing from template regeneration: ", nm)
            } else {
                let tlen = nth(0, re);
                let tsha = nth(1, re);
                let opens = nth(2, re);
                let r_end = al_wrap((st + tlen));
                if (r_end > en) {
                    concat("regenerated rt template exceeds item bounds for ", nm)
                } else if (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((r_end - vbase)), al_wrap((en - vbase))))))) {
                    concat("non-padding trailing bytes after regenerated rt template in ", nm)
                } else {
                    let raw = (&elf[al_wrap((st - vbase))..al_wrap((r_end - vbase))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let oerr = xav_fp_check_rt_opens(raw, st, opens, udata_lo, udata_hi, dranges, nm);
                    let chk_s = (if opens.is_none() { raw } else { xav_fp_mask_rt_opens(raw, opens, 0, tlen, None) });
                    if (!(oerr == "")) {
                        oerr
                    } else if (!(xav_fp_sha256_hex(chk_s) == tsha)) {
                        concat("ELF bytes differ from trusted x86-64 template shard for ", nm)
                    } else {
                        xav_fp_check_rt_reenc(iv, al_wrap((i + 1)), n, elf, vbase, rt_m, udata_lo, udata_hi, dranges)
                    }
                }
            }
        }
    }
}

/// Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding).
// local
fn xav_fp_check_user_reenc(iv: Vec<Val>, i: i64, n: i64, elf: String, vbase: i64, reenc_m: HashMap<Val, Val>) -> String {
    if (i >= n) {
        ""
    } else {
        let it = al_at(iv, i);
        if (!(al_eq(al_at(it, 1), sym("user")))) {
            xav_fp_check_user_reenc(iv, al_wrap((i + 1)), n, elf, vbase, reenc_m)
        } else {
            let nm = al_at(it, 0);
            let st = al_at(it, 2);
            let en = al_at(it, 3);
            let re = reenc_m.get(nm);
            if re.is_none() {
                concat("user item missing from USER-MIR re-encoding: ", nm)
            } else {
                let rst = nth(0, re);
                let rlen = nth(1, re);
                let rsha = nth(2, re);
                if (!(rst == st)) {
                    concat("re-encoded USER-MIR start VA disagrees with item start for ", nm)
                } else if (al_wrap((st + rlen)) > en) {
                    concat("re-encoded USER-MIR exceeds item bounds for ", nm)
                } else if (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((al_wrap((st + rlen)) - vbase)), al_wrap((en - vbase))))))) {
                    concat("non-padding trailing bytes after re-encoded USER-MIR in ", nm)
                } else if (!(xav_fp_sha256_hex((&elf[al_wrap((st - vbase))..al_wrap((al_wrap((st + rlen)) - vbase))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == rsha)) {
                    concat("ELF bytes differ from trusted re-encoding of USER-MIR for ", nm)
                } else {
                    xav_fp_check_user_reenc(iv, al_wrap((i + 1)), n, elf, vbase, reenc_m)
                }
            }
        }
    }
}

/// Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
/// Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
// local
fn xav_fp_dec_modrm(s: String, p: i64, end: i64, rex_r: i64, rex_b: i64) -> Vec<Val> {
    if (p >= end) {
        vec![-1, 0, 0, 0, None, 0, None, 0]
    } else {
        let mrm = al_at(s, p);
        let mod_ = (mrm >> 6);
        let reg = (((mrm >> 3) & 7) | al_wrap((rex_r << 3)));
        let rm_lo = (mrm & 7);
        let rm = (rm_lo | al_wrap((rex_b << 3)));
        let p1 = al_wrap((p + 1));
        if (mod_ == 3) {
            vec![p1, 3, reg, rm, None, 0, None, 0]
        } else if ((mod_ == 0) && (rm_lo == 5)) {
            if (al_wrap((p1 + 4)) > end) {
                vec![-1, 0, 0, 0, None, 0, None, 0]
            } else {
                vec![al_wrap((p1 + 4)), 0, reg, rm, true, xav_fp_i32(s, p1), None, 0]
            }
        } else {
            let has_sib = (rm_lo == 4);
            let sib = (if (al_truthy(&(has_sib)) && (p1 < end)) { al_at(s, p1) } else { 0 });
            let p2 = (if al_truthy(&(has_sib)) { al_wrap((p1 + 1)) } else { p1 });
            let base_lo = (if al_truthy(&(has_sib)) { (sib & 7) } else { rm_lo });
            let disp_len = (if (mod_ == 1) { 1 } else { (if (mod_ == 2) { 4 } else { (if ((mod_ == 0) && al_truthy(&(has_sib)) && (base_lo == 5)) { 4 } else { 0 }) }) });
            let p3 = al_wrap((p2 + disp_len));
            let rbp_p = ((!al_truthy(&(has_sib))) && ((rm == 5) && ((mod_ == 1) || (mod_ == 2))));
            let rbp_d = if (al_truthy(&(rbp_p)) && (p3 <= end)) {
                (if (mod_ == 1) { xav_fp_i8(s, p2) } else { xav_fp_i32(s, p2) })
            } else {
                0
            };
            if ((al_truthy(&(has_sib)) && (p1 >= end)) || (p3 > end)) {
                vec![-1, 0, 0, 0, None, 0, None, 0]
            } else {
                vec![p3, mod_, reg, rm, None, 0, rbp_p, rbp_d]
            }
        }
    }
}

/// True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`).
// local
fn xav_fp_fma3_op_p(op: i64) -> bool {
    (((op >= 150) && (op <= 159)) || (((op >= 166) && (op <= 175)) || ((op >= 182) && (op <= 191))))
}

/// True when VEX/EVEX map-1 opcode `op` takes an imm8 byte.
// local
fn xav_fp_vex_m1_imm8_p(op: i64) -> bool {
    (((op >= 112) && (op <= 115)) || ((op == 194) || ((op == 196) || ((op == 197) || (op == 198)))))
}

/// True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
/// `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
/// vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
// local
fn xav_fp_avx2_int_op_p(map_sel: i64, op: i64) -> bool {
    (
        ((map_sel == 2) && (op == 89)) ||
        (
            ((map_sel == 3) && ((op == 56) || (op == 57))) ||
            (
                (map_sel == 1) &&
                (
                    (op == 251) ||
                    (
                        (op == 219) ||
                        (
                            (op == 244) ||
                            (
                                (op == 108) ||
                                (
                                    (op == 115) ||
                                    (
                                        (op == 112) ||
                                        ((op == 212) || ((op == 239) || ((op == 235) || ((op == 116) || ((op == 111) || (op == 127))))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`.
// local
fn xav_fp_dec_vex(s: String, p0: i64, p: i64, end: i64, pc: i64) -> Vec<Val> {
    let v0 = al_at(s, p);
    let vex3 = (v0 == 196);
    let hdr = (if al_truthy(&(vex3)) { 3 } else { 2 });
    if (al_wrap((p + al_wrap((hdr + 1)))) > end) {
        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
    } else {
        let b1 = al_at(s, al_wrap((p + 1)));
        let map_sel = (if al_truthy(&(vex3)) { (b1 & 31) } else { 1 });
        let rex_r = (if ((b1 & 128) == 0) { 1 } else { 0 });
        let rex_b = (if (al_truthy(&(vex3)) && ((b1 & 32) == 0)) { 1 } else { 0 });
        let vex_l = (!((al_at(s, al_wrap((p + (if al_truthy(&(vex3)) { 2 } else { 1 })))) & 4) == 0));
        let op = al_at(s, al_wrap((p + hdr)));
        let p_mrm = al_wrap((p + al_wrap((hdr + 1))));
        if ((map_sel < 1) || (map_sel > 3)) {
            vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
        } else if ((map_sel == 1) && (op == 119)) {
            vec![al_wrap((p_mrm - p0)), sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
        } else {
            let mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b);
            let p_imm = al_at(mr, 0);
            let has_imm = if (map_sel == 3) {
                true
            } else {
                (if (map_sel == 1) { xav_fp_vex_m1_imm8_p(op) } else { None })
            };
            let p_end = (if ((p_imm >= 0) && al_truthy(&(has_imm))) { al_wrap((p_imm + 1)) } else { p_imm });
            let fpx = (if ((map_sel == 2) && al_truthy(&(xav_fp_fma3_op_p(op)))) { sym("fma") } else { (if (al_truthy(&(vex_l)) && al_truthy(&(xav_fp_avx2_int_op_p(map_sel, op)))) { sym("avx2") } else { (if (al_truthy(&(vex3)) && (map_sel == 1) && ((op == 110) || (op == 126))) { sym("avx2") } else { (if (((map_sel == 2) && (op == 19)) || ((map_sel == 3) && (op == 29))) { sym("f16c") } else { None }) }) }) });
            let wr_p = ((map_sel == 1) && ((op == 17) || ((op == 127) || ((op == 41) || (op == 214)))));
            let rip_p = al_at(mr, 4);
            let rip_a = if al_truthy(&(rip_p)) {
                al_wrap((al_wrap((pc + al_wrap((p_end - p0)))) + al_at(mr, 5)))
            } else {
                0
            };
            let rk = if al_truthy(&(rip_p)) {
                (if al_truthy(&(wr_p)) { sym("write") } else { sym("read") })
            } else {
                None
            };
            if ((p_imm < 0) || (p_end > end)) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                vec![al_wrap((p_end - p0)), sym("other"), 0, 0, rk, rip_a, None, fpx, vec![sym("kill-all")]]
            }
        }
    }
}

/// Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`.
// local
fn xav_fp_dec_evex(s: String, p0: i64, p: i64, end: i64, pc: i64) -> Vec<Val> {
    if (al_wrap((p + 5)) > end) {
        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
    } else {
        let e0 = al_at(s, al_wrap((p + 1)));
        let e1 = al_at(s, al_wrap((p + 2)));
        let map_sel = (e0 & 7);
        let rex_r = (if ((e0 & 128) == 0) { 1 } else { 0 });
        let rex_b = (if ((e0 & 32) == 0) { 1 } else { 0 });
        let op = al_at(s, al_wrap((p + 4)));
        let p_mrm = al_wrap((p + 5));
        if ((!((e0 & 8) == 0)) || (!((e1 & 4) == 4)) || (map_sel < 1) || (map_sel > 3)) {
            vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
        } else {
            let mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b);
            let p_imm = al_at(mr, 0);
            let has_imm = if (map_sel == 3) {
                true
            } else {
                (if (map_sel == 1) { xav_fp_vex_m1_imm8_p(op) } else { None })
            };
            let p_end = (if ((p_imm >= 0) && al_truthy(&(has_imm))) { al_wrap((p_imm + 1)) } else { p_imm });
            let fpx = sym("avx512");
            let wr_p = ((map_sel == 1) && ((op == 17) || ((op == 127) || ((op == 41) || (op == 214)))));
            let rip_p = al_at(mr, 4);
            let rip_a = if al_truthy(&(rip_p)) {
                al_wrap((al_wrap((pc + al_wrap((p_end - p0)))) + al_at(mr, 5)))
            } else {
                0
            };
            let rk = if al_truthy(&(rip_p)) {
                (if al_truthy(&(wr_p)) { sym("write") } else { sym("read") })
            } else {
                None
            };
            if ((p_imm < 0) || (p_end > end)) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                vec![al_wrap((p_end - p0)), sym("other"), 0, 0, rk, rip_a, None, fpx, vec![sym("kill-all")]]
            }
        }
    }
}

/// True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder.
// local
fn xav_fp_0f_modrm_ok_p(op: i64) -> bool {
    (
        ((op >= 16) && (op <= 23)) ||
        (
            (op == 31) ||
            (
                ((op >= 40) && (op <= 47)) ||
                (
                    ((op >= 64) && (op <= 118)) ||
                    (
                        (op == 126) ||
                        (
                            (op == 127) ||
                            (
                                ((op >= 144) && (op <= 159)) ||
                                (
                                    (op == 163) ||
                                    (
                                        (op == 164) ||
                                        (
                                            (op == 165) ||
                                            (
                                                (op == 171) ||
                                                (
                                                    (op == 172) ||
                                                    (
                                                        (op == 173) ||
                                                        (
                                                            (op == 174) ||
                                                            (
                                                                (op == 175) ||
                                                                (
                                                                    (op == 176) ||
                                                                    (
                                                                        (op == 177) ||
                                                                        (
                                                                            (op == 179) ||
                                                                            (
                                                                                (op == 182) ||
                                                                                (
                                                                                    (op == 183) ||
                                                                                    (
                                                                                        (op == 184) ||
                                                                                        (
                                                                                            (op == 186) ||
                                                                                            (
                                                                                                (op == 187) ||
                                                                                                (
                                                                                                    (op == 188) ||
                                                                                                    (
                                                                                                        (op == 189) ||
                                                                                                        (
                                                                                                            (op == 190) ||
                                                                                                            (
                                                                                                                (op == 191) ||
                                                                                                                (
                                                                                                                    (op == 192) ||
                                                                                                                    (
                                                                                                                        (op == 193) ||
                                                                                                                        ((op == 194) || ((op == 196) || ((op == 197) || ((op == 198) || ((op >= 208) && (op <= 255))))))
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes.
// local
fn xav_fp_dec_0f(s: String, p0: i64, p2: i64, end: i64, pc: i64, rex_r: i64, rex_b: i64) -> Vec<Val> {
    if (p2 >= end) {
        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
    } else {
        let op = al_at(s, p2);
        let p3 = al_wrap((p2 + 1));
        if ((op >= 128) && (op <= 143)) {
            if (al_wrap((p3 + 4)) > end) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                let ln = al_wrap((al_wrap((p3 + 4)) - p0));
                vec![
                    ln,
                    sym("jcc"),
                    al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p3))),
                    (op & 15),
                    None,
                    0,
                    None,
                    None,
                    vec![sym("nop")]
                ]
            }
        } else if ((op == 11) || (op == 5) || (op == 162) || (op == 49)) {
            vec![
                al_wrap((p3 - p0)),
                (if (op == 11) { sym("trap") } else { sym("other") }),
                0,
                0,
                None,
                0,
                None,
                None,
                (if (op == 11) { vec![sym("nop")] } else { vec![sym("kill-all")] })
            ]
        } else if ((op == 1) && (p3 < end) && (al_at(s, p3) == 208)) {
            vec![
                al_wrap((al_wrap((p3 + 1)) - p0)),
                sym("other"),
                0,
                0,
                None,
                0,
                None,
                None,
                vec![sym("kill-all")]
            ]
        } else if ((op >= 200) && (op <= 207)) {
            vec![
                al_wrap((p3 - p0)),
                sym("other"),
                0,
                0,
                None,
                0,
                None,
                None,
                vec![sym("kill-r"), (al_wrap((op - 200)) | al_wrap((rex_b << 3))), true]
            ]
        } else if ((op == 56) || (op == 58)) {
            if (p3 >= end) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                let op3 = al_at(s, p3);
                let mr = xav_fp_dec_modrm(s, al_wrap((p3 + 1)), end, rex_r, rex_b);
                let pe = (if (op == 58) { al_wrap((al_at(mr, 0) + 1)) } else { al_at(mr, 0) });
                let fpx = (if ((op == 58) && (op3 == 11)) { sym("sse41") } else { None });
                if ((al_at(mr, 0) < 0) || (pe > end)) {
                    vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                } else {
                    vec![
                        al_wrap((pe - p0)),
                        sym("other"),
                        0,
                        0,
                        (if al_truthy(&(al_at(mr, 4))) { sym("read") } else { None }),
                        if al_truthy(&(al_at(mr, 4))) {
                            al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5)))
                        } else {
                            0
                        },
                        None,
                        fpx,
                        vec![sym("kill-all")]
                    ]
                }
            }
        } else if (!al_truthy(&(xav_fp_0f_modrm_ok_p(op)))) {
            vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
        } else {
            let mr = xav_fp_dec_modrm(s, p3, end, rex_r, rex_b);
            let p_imm = al_at(mr, 0);
            let has_i8 = (
                (op == 112) ||
                (
                    (op == 113) ||
                    (
                        (op == 114) ||
                        (
                            (op == 115) ||
                            (
                                (op == 164) ||
                                ((op == 172) || ((op == 186) || ((op == 194) || ((op == 196) || ((op == 197) || (op == 198))))))
                            )
                        )
                    )
                )
            );
            let pe = (if ((p_imm >= 0) && al_truthy(&(has_i8))) { al_wrap((p_imm + 1)) } else { p_imm });
            let wr_p = (
                (op == 17) ||
                (
                    (op == 41) ||
                    (
                        (op == 127) ||
                        (
                            (op == 176) ||
                            ((op == 177) || ((op == 192) || ((op == 193) || ((op == 214) || ((op >= 144) && (op <= 159))))))
                        )
                    )
                )
            );
            let rip_p = al_at(mr, 4);
            let rip_a = if al_truthy(&(rip_p)) {
                al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5)))
            } else {
                0
            };
            let rop = (if ((op == 31) ||
                (op == 16) ||
                (op == 40) ||
                ((op >= 81) && (op <= 95)) ||
                (op == 110) ||
                (op == 111)) { vec![sym("nop")] } else { (if ((op == 182) || (op == 183) || (op == 190) || (op == 191) || ((op >= 64) && (op <= 79))) { vec![sym("kill-r"), al_at(mr, 2), true] } else { (if ((op == 175) || (op == 184) || (op == 188) || (op == 189)) { vec![sym("kill-r"), al_at(mr, 2), None] } else { (if ((op == 46) || (op == 47)) { vec![sym("kill-flags")] } else { vec![sym("kill-all")] }) }) }) });
            if ((p_imm < 0) || (pe > end)) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                vec![
                    al_wrap((pe - p0)),
                    (if (op == 31) { sym("nop") } else { sym("other") }),
                    0,
                    0,
                    if al_truthy(&(rip_p)) {
                        (if al_truthy(&(wr_p)) { sym("write") } else { sym("read") })
                    } else {
                        None
                    },
                    rip_a,
                    None,
                    None,
                    rop
                ]
            }
        }
    }
}

/// True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`).
// local
fn xav_fp_alu_mr_p(op: i64) -> bool {
    ((op <= 57) && ((op & 7) <= 1))
}

/// True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`).
// local
fn xav_fp_alu_rm_p(op: i64) -> bool {
    if (op <= 59) {
        {
            let lo = (op & 7);
            ((lo == 2) || (lo == 3))
        }
    } else {
        None
    }
}

/// True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder.
// local
fn xav_fp_1b_modrm_ok_p(op: i64, reg_lo: i64) -> bool {
    al_or(
        xav_fp_alu_mr_p(op),
        || al_or(
            xav_fp_alu_rm_p(op),
            || (
                (op == 99) ||
                (
                    (op == 105) ||
                    (
                        (op == 107) ||
                        (
                            (op == 128) ||
                            (
                                (op == 129) ||
                                (
                                    (op == 131) ||
                                    (
                                        (op == 132) ||
                                        (
                                            (op == 133) ||
                                            (
                                                (op == 134) ||
                                                (
                                                    (op == 135) ||
                                                    (
                                                        (op == 136) ||
                                                        (
                                                            (op == 137) ||
                                                            (
                                                                (op == 138) ||
                                                                (
                                                                    (op == 139) ||
                                                                    (
                                                                        (op == 141) ||
                                                                        (
                                                                            ((op == 143) && (reg_lo == 0)) ||
                                                                            (
                                                                                (op == 192) ||
                                                                                (
                                                                                    (op == 193) ||
                                                                                    (
                                                                                        (((op == 198) || (op == 199)) && (reg_lo == 0)) ||
                                                                                        (
                                                                                            (op == 208) ||
                                                                                            (
                                                                                                (op == 209) ||
                                                                                                (
                                                                                                    (op == 210) ||
                                                                                                    (
                                                                                                        (op == 211) ||
                                                                                                        (
                                                                                                            (op == 246) ||
                                                                                                            (
                                                                                                                (op == 247) ||
                                                                                                                (
                                                                                                                    ((op == 254) && (reg_lo <= 1)) ||
                                                                                                                    ((op == 255) && ((reg_lo <= 2) || ((reg_lo == 4) || (reg_lo == 6))))
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk).
// local
fn xav_fp_8bit_op_p(op: i64) -> bool {
    if (op == 128) {
        true
    } else {
        if (op == 134) {
            true
        } else {
            if (op == 136) {
                true
            } else {
                if (op == 138) {
                    true
                } else {
                    if (op == 192) {
                        true
                    } else {
                        if (op == 198) {
                            true
                        } else {
                            if (op == 208) {
                                true
                            } else {
                                if (op == 210) {
                                    true
                                } else {
                                    if (op == 246) {
                                        true
                                    } else {
                                        if (op == 254) {
                                            true
                                        } else {
                                            if al_truthy(&(al_or(xav_fp_alu_mr_p(op), || xav_fp_alu_rm_p(op)))) {
                                                ((op & 1) == 0)
                                            } else {
                                                None
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS).
// local
fn xav_fp_1b_rop(op: i64, mod_: i64, reg: i64, rm: i64, reg_lo: i64, rex_w: i64, p66: bool, pseg: bool, rip_p: bool, rk: Val, rip_a: i64, rbp_p: bool, rbp_d: i64, wr_p: bool, iv: i64) -> Vec<Val> {
    let is8 = xav_fp_8bit_op_p(op);
    let w_sz = (if al_truthy(&(is8)) { 1 } else { (if (rex_w == 1) { 8 } else { (if al_truthy(&(p66)) { 2 } else { 4 }) }) });
    let cmp_p = (
        (op == 56) ||
        (
            (op == 57) ||
            (
                (op == 58) ||
                (
                    (op == 59) ||
                    (
                        (op == 132) ||
                        (
                            (op == 133) ||
                            (
                                (((op == 128) || ((op == 129) || (op == 131))) && (reg_lo == 7)) ||
                                (((op == 246) || (op == 247)) && (reg_lo <= 1))
                            )
                        )
                    )
                )
            )
        )
    );
    if ((op == 255) && (reg_lo == 2)) {
        vec![sym("kill-all")]
    } else if ((op == 255) && (reg_lo == 4)) {
        vec![sym("nop")]
    } else if ((op == 134) || (op == 135)) {
        vec![sym("xchg")]
    } else if (((op == 246) || (op == 247)) && (reg_lo >= 4)) {
        vec![sym("kill-all")]
    } else if al_truthy(&(pseg)) {
        if al_truthy(&(rip_p)) {
            vec![sym("kill-all")]
        } else if al_truthy(&(wr_p)) {
            vec![sym("kill-all")]
        } else if ((!al_truthy(&(is8))) && ((op == 139) || (op == 141) || (op == 99))) {
            vec![sym("kill-r"), reg, true]
        } else {
            vec![sym("kill-all")]
        }
    } else if (al_truthy(&(rip_p)) && al_eq(rk, sym("load"))) {
        vec![sym("load-flag"), reg, rip_a]
    } else if (al_truthy(&(rip_p)) && al_eq(rk, sym("cmp0"))) {
        vec![sym("cmp-m0"), rip_a]
    } else if (al_truthy(&(rip_p)) && (op == 141)) {
        vec![sym("lea-rip"), reg]
    } else if ((op == 141) && (!(mod_ == 3))) {
        vec![sym("lea-reg"), reg, rm]
    } else if ((op == 137) && (rex_w == 1) && (mod_ == 3)) {
        vec![sym("mov-rr"), rm, reg]
    } else if ((op == 139) && (rex_w == 1) && (mod_ == 3)) {
        vec![sym("mov-rr"), reg, rm]
    } else if ((op == 137) && (rex_w == 1) && al_truthy(&(rbp_p))) {
        vec![sym("spill"), rbp_d, reg]
    } else if ((op == 139) && (rex_w == 1) && al_truthy(&(rbp_p))) {
        vec![sym("reload"), reg, rbp_d]
    } else if ((op == 137) && (!(mod_ == 3)) && (rm == 4)) {
        vec![sym("stk-store"), reg]
    } else if ((op == 133) && (rex_w == 1) && (mod_ == 3) && (reg == rm)) {
        vec![sym("test-r"), reg]
    } else if (((op == 131) || (op == 129)) && (rex_w == 1) && (mod_ == 3) && (reg_lo == 7) && (iv == 0)) {
        vec![sym("cmp-r0"), rm]
    } else if al_truthy(&(cmp_p)) {
        vec![sym("kill-flags")]
    } else if (al_truthy(&(is8)) && ((mod_ == 3) || al_truthy(&(xav_fp_alu_rm_p(op))) || (op == 138))) {
        vec![sym("kill-all")]
    } else if ((op == 139) || (op == 141) || (op == 99)) {
        vec![sym("kill-r"), reg, true]
    } else if (al_truthy(&(xav_fp_alu_rm_p(op))) || (op == 105) || (op == 107)) {
        vec![sym("kill-r"), reg, None]
    } else if ((mod_ == 3) && ((op == 137) || (op == 199) || (op == 143))) {
        vec![sym("kill-r"), rm, true]
    } else if ((mod_ == 3) && (!(op == 255))) {
        vec![sym("kill-r"), rm, None]
    } else if ((mod_ == 3) && (op == 255) && (reg_lo <= 1)) {
        vec![sym("kill-r"), rm, None]
    } else if ((op == 255) && (reg_lo == 6)) {
        vec![sym("kill-mem"), true]
    } else if (al_truthy(&(wr_p)) && al_truthy(&(rbp_p))) {
        vec![sym("kill-slot"), rbp_d, w_sz, ((op == 136) || ((op == 137) || ((op == 198) || (op == 199))))]
    } else if al_truthy(&(wr_p)) {
        vec![sym("kill-mem"), ((op == 136) || ((op == 137) || ((op == 198) || (op == 199))))]
    } else {
        vec![sym("kill-all")]
    }
}

/// Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes).
// local
fn xav_fp_dec_1b_modrm(s: String, p0: i64, op: i64, p: i64, end: i64, pc: i64, rex_w: i64, rex_r: i64, rex_b: i64, p66: bool, plock: bool, pseg: bool) -> Vec<Val> {
    let mr = xav_fp_dec_modrm(s, p, end, rex_r, rex_b);
    let p_imm = al_at(mr, 0);
    let mod_ = al_at(mr, 1);
    let reg = al_at(mr, 2);
    let rm = al_at(mr, 3);
    let rip_p = al_at(mr, 4);
    let rbp_p = al_at(mr, 6);
    let rbp_d = al_at(mr, 7);
    let reg_lo = (reg & 7);
    if ((p_imm < 0) || (!(al_truthy(&(xav_fp_1b_modrm_ok_p(op, reg_lo)))))) {
        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
    } else {
        let imm_sz = (if ((op == 128) || (op == 131) || (op == 192) || (op == 193) || (op == 198) || (op == 107)) { 1 } else { (if ((op == 246) && (reg_lo <= 1)) { 1 } else { (if ((op == 129) || (op == 199) || (op == 105) || ((op == 247) && (reg_lo <= 1))) { (if (al_truthy(&(p66)) && (rex_w == 0)) { 2 } else { 4 }) } else { 0 }) }) });
        let pe = al_wrap((p_imm + imm_sz));
        if (pe > end) {
            vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
        } else {
            let ln = al_wrap((pe - p0));
            let iv = (if (imm_sz == 0) { 0 } else { (if (imm_sz == 1) { if ((op == 192) || (op == 193) || (op == 246)) {
                al_at(s, p_imm)
            } else {
                xav_fp_i8(s, p_imm)
            } } else { (if (imm_sz == 2) { (al_at(s, p_imm) | al_wrap((al_at(s, al_wrap((p_imm + 1))) << 8))) } else { xav_fp_i32(s, p_imm) }) }) });
            let imms = (if (imm_sz > 0) { vec![iv] } else { None });
            let rip_a = (if al_truthy(&(rip_p)) { al_wrap((al_wrap((pc + ln)) + al_at(mr, 5))) } else { 0 });
            let wr_p = if al_truthy(&(plock)) {
                plock
            } else {
                if (op == 136) {
                    true
                } else {
                    if (op == 137) {
                        true
                    } else {
                        if (op == 198) {
                            true
                        } else {
                            if (op == 199) {
                                true
                            } else {
                                if (op == 134) {
                                    true
                                } else {
                                    if (op == 135) {
                                        true
                                    } else {
                                        al_or(
                                            (if al_truthy(&(xav_fp_alu_mr_p(op))) { ((!(op == 56)) && (!(op == 57))) } else { None }),
                                            || (
                                                (op == 192) ||
                                                (
                                                    (op == 193) ||
                                                    (
                                                        (op == 208) ||
                                                        (
                                                            (op == 209) ||
                                                            (
                                                                (op == 210) ||
                                                                (
                                                                    (op == 211) ||
                                                                    (
                                                                        (((op == 128) || ((op == 129) || (op == 131))) && (!(reg_lo == 7))) ||
                                                                        (
                                                                            (((op == 246) || (op == 247)) && ((reg_lo >= 2) && (reg_lo <= 3))) ||
                                                                            ((op == 254) || ((op == 255) && (reg_lo <= 1)))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    }
                                }
                            }
                        }
                    }
                }
            };
            let rk = (if (!al_truthy(&(rip_p))) { None } else { (if al_truthy(&(pseg)) { (if al_truthy(&(wr_p)) { sym("write") } else { sym("read") }) } else { (if (op == 141) { sym("lea") } else { (if al_truthy(&(wr_p)) { sym("write") } else { (if ((op == 139) && (rex_w == 1)) { sym("load") } else { (if (((op == 131) || (op == 129)) && (rex_w == 1) && (reg_lo == 7) && (iv == 0)) { sym("cmp0") } else { (if ((op == 133) || ((op == 247) && (reg_lo <= 1))) { sym("test") } else { sym("read") }) }) }) }) }) }) });
            let kind = (if ((op == 255) && (reg_lo == 2)) { sym("icall") } else { (if ((op == 255) && (reg_lo == 4)) { sym("ijmp") } else { sym("other") }) });
            let rop = xav_fp_1b_rop(op, mod_, reg, rm, reg_lo, rex_w, p66, pseg, rip_p, rk, rip_a, rbp_p, rbp_d, wr_p, iv);
            vec![ln, kind, 0, 0, rk, rip_a, imms, None, rop]
        }
    }
}

/// Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed).
// local
fn xav_fp_dec_pfx(s: String, p0: i64, p: i64, end: i64, pc: i64, p66: bool, pf2: bool, pf3: bool, plock: bool, pseg: bool) -> Vec<Val> {
    if ((p >= end) || (al_wrap((p - p0)) > 4)) {
        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
    } else {
        let b = al_at(s, p);
        if (b == 102) {
            xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, true, pf2, pf3, plock, pseg)
        } else if (b == 242) {
            xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, true, pf3, plock, pseg)
        } else if (b == 243) {
            xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, true, plock, pseg)
        } else if (b == 240) {
            xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, pf3, true, pseg)
        } else if ((b == 101) || (b == 100) || (b == 46) || (b == 38) || (b == 54) || (b == 62)) {
            xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, pf3, plock, true)
        } else if ((b == 196) || (b == 197)) {
            xav_fp_dec_vex(s, p0, p, end, pc)
        } else if (b == 98) {
            xav_fp_dec_evex(s, p0, p, end, pc)
        } else {
            let has_rex = ((b >= 64) && (b <= 79));
            let rex_w = (if al_truthy(&(has_rex)) { ((b >> 3) & 1) } else { 0 });
            let rex_r = (if al_truthy(&(has_rex)) { ((b >> 2) & 1) } else { 0 });
            let rex_b = (if al_truthy(&(has_rex)) { (b & 1) } else { 0 });
            let p1 = (if al_truthy(&(has_rex)) { al_wrap((p + 1)) } else { p });
            if (p1 >= end) {
                vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
            } else {
                let op = al_at(s, p1);
                let p2 = al_wrap((p1 + 1));
                if (op == 15) {
                    xav_fp_dec_0f(s, p0, p2, end, pc, rex_r, rex_b)
                } else if (op == 232) {
                    if (al_wrap((p2 + 4)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        let ln = al_wrap((al_wrap((p2 + 4)) - p0));
                        let tgt = al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p2)));
                        vec![ln, sym("call"), tgt, 0, None, 0, None, None, vec![sym("direct-call"), tgt]]
                    }
                } else if (op == 233) {
                    if (al_wrap((p2 + 4)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        let ln = al_wrap((al_wrap((p2 + 4)) - p0));
                        vec![
                            ln,
                            sym("jmp"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p2))),
                            0,
                            None,
                            0,
                            None,
                            None,
                            vec![sym("nop")]
                        ]
                    }
                } else if (op == 235) {
                    if (p2 >= end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        let ln = al_wrap((al_wrap((p2 + 1)) - p0));
                        vec![
                            ln,
                            sym("jmp"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i8(s, p2))),
                            0,
                            None,
                            0,
                            None,
                            None,
                            vec![sym("nop")]
                        ]
                    }
                } else if ((op >= 112) && (op <= 127)) {
                    if (p2 >= end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        let ln = al_wrap((al_wrap((p2 + 1)) - p0));
                        vec![
                            ln,
                            sym("jcc"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i8(s, p2))),
                            (op & 15),
                            None,
                            0,
                            None,
                            None,
                            vec![sym("nop")]
                        ]
                    }
                } else if (op == 195) {
                    vec![al_wrap((p2 - p0)), sym("ret"), 0, 0, None, 0, None, None, vec![sym("nop")]]
                } else if (op == 204) {
                    vec![al_wrap((p2 - p0)), sym("trap"), 0, 0, None, 0, None, None, vec![sym("nop")]]
                } else if (op == 144) {
                    vec![al_wrap((p2 - p0)), sym("nop"), 0, 0, None, 0, None, None, vec![sym("nop")]]
                } else if ((op == 153) ||
                    (op == 152) ||
                    (op == 156) ||
                    (op == 157) ||
                    (op == 201) ||
                    (op == 248) ||
                    (op == 249) ||
                    (op == 252) ||
                    (op == 253) ||
                    ((op >= 164) && (op <= 167)) ||
                    ((op >= 170) && (op <= 175))) {
                    vec![al_wrap((p2 - p0)), sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                } else if ((op >= 80) && (op <= 95)) {
                    vec![
                        al_wrap((p2 - p0)),
                        sym("other"),
                        0,
                        0,
                        None,
                        0,
                        None,
                        None,
                        if (op >= 88) {
                            vec![sym("pop-r"), (al_wrap((op - 88)) | al_wrap((rex_b << 3)))]
                        } else {
                            vec![sym("push-r"), (al_wrap((op - 80)) | al_wrap((rex_b << 3)))]
                        }
                    ]
                } else if (op == 106) {
                    if (p2 >= end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![xav_fp_i8(s, p2)],
                            None,
                            vec![sym("push-imm")]
                        ]
                    }
                } else if (op == 104) {
                    if (al_wrap((p2 + 4)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![
                            al_wrap((al_wrap((p2 + 4)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![xav_fp_i32(s, p2)],
                            None,
                            vec![sym("push-imm")]
                        ]
                    }
                } else if ((op >= 184) && (op <= 191)) {
                    let isz = (if (rex_w == 1) { 8 } else { 4 });
                    let r = (al_wrap((op - 184)) | al_wrap((rex_b << 3)));
                    if (al_wrap((p2 + isz)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        let iv = (if (isz == 8) { xav_fp_u64(s, p2) } else { xav_fp_u32(s, p2) });
                        vec![
                            al_wrap((al_wrap((p2 + isz)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![iv],
                            None,
                            vec![sym("kill-r"), r, true]
                        ]
                    }
                } else if ((op >= 176) && (op <= 183)) {
                    if (p2 >= end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![al_at(s, p2)],
                            None,
                            vec![sym("kill-all")]
                        ]
                    }
                } else if ((op == 5) ||
                    (op == 13) ||
                    (op == 21) ||
                    (op == 29) ||
                    (op == 37) ||
                    (op == 45) ||
                    (op == 53) ||
                    (op == 61) ||
                    (op == 169)) {
                    if (al_wrap((p2 + 4)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![
                            al_wrap((al_wrap((p2 + 4)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![xav_fp_i32(s, p2)],
                            None,
                            if ((op == 61) || (op == 169)) {
                                vec![sym("kill-flags")]
                            } else {
                                vec![sym("kill-r"), 0, None]
                            }
                        ]
                    }
                } else if ((op == 4) ||
                    (op == 12) ||
                    (op == 20) ||
                    (op == 28) ||
                    (op == 36) ||
                    (op == 44) ||
                    (op == 52) ||
                    (op == 60) ||
                    (op == 168)) {
                    if (p2 >= end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            vec![al_at(s, p2)],
                            None,
                            (if ((op == 60) || (op == 168)) { vec![sym("kill-flags")] } else { vec![sym("kill-all")] })
                        ]
                    }
                } else if (op == 194) {
                    if (al_wrap((p2 + 2)) > end) {
                        vec![-1, sym("other"), 0, 0, None, 0, None, None, vec![sym("kill-all")]]
                    } else {
                        vec![al_wrap((al_wrap((p2 + 2)) - p0)), sym("ret"), 0, 0, None, 0, None, None, vec![sym("nop")]]
                    }
                } else {
                    xav_fp_dec_1b_modrm(s, p0, op, p2, end, pc, rex_w, rex_r, rex_b, p66, plock, pseg)
                }
            }
        }
    }
}

/// Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple.
pub fn xav_fp_decode_one(s: String, p: i64, end: i64, pc: i64) -> Vec<Val> {
    xav_fp_dec_pfx(s, p, p, end, pc, None, None, None, None, None)
}

/// Convert a list to a vector in O(N) via in-place `!vec` updates.
// local
// !unique: v: (!vec any)
fn xav_fp_l2v_loop(xs: Vec<Val>, v: Vec<Val>, i: i64) -> Vec<Val> {
    if xs.is_none() {
        v
    } else {
        xav_fp_l2v_loop(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))
    }
}

/// Allocate and fill a vector from list `xs` in O(N).
// local
fn xav_fp_list_to_vec(xs: Vec<Val>) -> Vec<Val> {
    xav_fp_l2v_loop(xs, vec![None; (xav_list_len(xs)) as usize], 0)
}

/// Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`.
// local
fn xav_fp_decode_item_loop(elf: String, p: i64, end: i64, vbase: i64, idx: i64, o2i: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if (p >= end) {
        vec!["", xav_fp_list_to_vec(reverse(acc)), o2i]
    } else {
        let pc = al_wrap((vbase + p));
        let d = xav_fp_decode_one(elf, p, end, pc);
        let ln = al_at(d, 0);
        if ((ln <= 0) || (al_wrap((p + ln)) > end)) {
            vec![concat("failed to decode x86-64 instruction at VA ", pc.to_string()), vec![], o2i]
        } else {
            xav_fp_decode_item_loop(elf, al_wrap((p + ln)), end, vbase, al_wrap((idx + 1)), map_put(o2i, pc, idx), cons(
                vec![
                    pc,
                    ln,
                    al_at(d, 1),
                    al_at(d, 2),
                    al_at(d, 3),
                    al_at(d, 4),
                    al_at(d, 5),
                    al_at(d, 6),
                    al_at(d, 7),
                    al_at(d, 8)
                ],
                acc
            ))
        }
    }
}

/// Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves).
// local
fn xav_fp_known_stub_p(nm: String) -> bool {
    (
        (nm == "_start") ||
        (
            (nm == "m4b_detect_cpu_features") ||
            (
                (nm == "m4b_detect_sse42") ||
                (
                    (nm == "m4b_detect_sse41") ||
                    (
                        (nm == "m4b_detect_avx512vl_dq") ||
                        (
                            (nm == "m4b_cstr_eq") ||
                            (
                                (nm == "m4b_cstr_len") ||
                                (
                                    (nm == "m4b_write_u64") ||
                                    (
                                        (nm == "m4b_print_gc_stats") ||
                                        (
                                            (nm == "m4b_parse_cli_dashdash") ||
                                            (
                                                (nm == "m4b_run_cli_call") ||
                                                (
                                                    (nm == "rt_gc_entry") ||
                                                    (
                                                        (nm == "rt_call_clo") ||
                                                        (
                                                            (nm == "rt_tail_guard") ||
                                                            (
                                                                (nm == "rt_tail_guard_ret") ||
                                                                (
                                                                    (nm == "rt_tail_guard_chk") ||
                                                                    (
                                                                        (nm == "rt_x64_wr_slow") ||
                                                                        (
                                                                            (nm == "rt_call_clo_vec") ||
                                                                            (
                                                                                (nm == "rt_catch_barrier") ||
                                                                                (
                                                                                    (nm == "rt_bad_ret") ||
                                                                                    (
                                                                                        (nm == "rt_unwind_return") ||
                                                                                        (
                                                                                            (nm == "rt_b_xa_try") ||
                                                                                            (
                                                                                                (nm == "rt_try_catch") ||
                                                                                                (
                                                                                                    (nm == "rt_m4b_ur_arena_r15") ||
                                                                                                    (
                                                                                                        (nm == "rt_clone_thread") ||
                                                                                                        (
                                                                                                            (nm == "rt_sb_longjmp") ||
                                                                                                            (
                                                                                                                (nm == "rt_jit_invoke_tramp") ||
                                                                                                                (
                                                                                                                    (nm == "rt_sb_catch") ||
                                                                                                                    (
                                                                                                                        (nm == "rt_crc32c_hw") ||
                                                                                                                        (
                                                                                                                            (nm == "rt_sandbox_worker_main") ||
                                                                                                                            (
                                                                                                                                (nm == "rt_w2s_jit_cli_exec") ||
                                                                                                                                (
                                                                                                                                    (nm == "rt_w2s_jit_cli_cleanup") ||
                                                                                                                                    (
                                                                                                                                        (nm == "rt_b_xa_jit_call") ||
                                                                                                                                        (
                                                                                                                                            (nm == "xa_init_program") ||
                                                                                                                                            (
                                                                                                                                                (nm == "rt_w2s_unwind_try_jit") ||
                                                                                                                                                (
                                                                                                                                                    (nm == "rt_thr_pthread_start") ||
                                                                                                                                                    (
                                                                                                                                                        (nm == "rt_sha256_blocks_shani") ||
                                                                                                                                                        (
                                                                                                                                                            (nm == "rt_sha1_blocks_shani") ||
                                                                                                                                                            (
                                                                                                                                                                (nm == "rt_aead_hw_probe") ||
                                                                                                                                                                (
                                                                                                                                                                    (nm == "rt_aead_aes128_ecb_hw") ||
                                                                                                                                                                    (
                                                                                                                                                                        (nm == "rt_aead_aes_ecb_hw") ||
                                                                                                                                                                        (
                                                                                                                                                                            (nm == "rt_aead_aes128_cbcmac_hw") ||
                                                                                                                                                                            (
                                                                                                                                                                                (nm == "rt_aead_aes128_ctr_hw") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (nm == "rt_aead_aes128_gcm_hw") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (nm == "rt_aead_aes256_gcm_hw") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (nm == "rt_adler32_hw") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (nm == "rt_aead_aes256_gcm_siv_hw") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (nm == "rt_argon2_fill_block_avx512") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (nm == "rt_argon2_fill_block_avx2") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (nm == "rt_cg3_probe") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (nm == "rt_crc32_ieee_hw") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (nm == "rt_media_hw_probe") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (nm == "rt_aead_chacha20_avx2") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (nm == "rt_aead_chacha20_avx512") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (nm == "rt_aead_poly1305_x64") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (nm == "rt_sha512_hw_probe") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (nm == "rt_sha512_blocks_hw") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (nm == "rt_sha512_blocks_avx512") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (nm == "rt_pqc_hw_probe") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (nm == "rt_keccak1x_hw") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (nm == "rt_keccak1x_avx512") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (nm == "rt_keccak1x_absorb_avx512") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (nm == "rt_keccak4x_hw") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (nm == "rt_ntt_avx2") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (nm == "rt_pqmul_avx2") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (nm == "rt_ecc_hw_probe") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (nm == "rt_fe25519_mul_hw") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (nm == "rt_fe25519_sq_hw") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (nm == "rt_p256_mont_mul_hw") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (nm == "rt_p256_mont_sq_hw") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (nm == "rt_fe25519_add_hw") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (nm == "rt_fe25519_sub_hw") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (nm == "rt_p256_add_hw") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (nm == "rt_p256_sub_hw") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (nm == "rt_p256_dbl_hw") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (nm == "rt_p256_madd_hw") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (nm == "rt_fe25519_ed_dbl_hw") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (nm == "rt_fe25519_ed_add_hw") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (nm == "rt_ecc_lookup_hw") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (nm == "rt_p384_mont_mul_hw") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (nm == "rt_p384_mont_sq_hw") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (nm == "rt_p384_add_hw") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (nm == "rt_p384_sub_hw") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (nm == "rt_p384_lookup_hw") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (nm == "rt_modexp_hw_probe") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (nm == "rt_mont_mul_hw") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (nm == "rt_mont_sqr_hw") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (nm == "rt_mont_gather_hw") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (nm == "rt_mont_rmodn_hw") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (nm == "rt_ffi_bmi2_probe") ||
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                (nm == "rt_ffi_leb128_dec_bmi2") ||
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    (nm == "rt_ffi_leb128_enc_bmi2") ||
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        (nm == "rt_bytes_notstr") ||
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            (nm == "rt_f64_xmm0_to_int") ||
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                (nm.len() >= 12) &&
                                                                                                                                                                                                                                                                                                                                                                                                ((&nm[0..12] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_err_i64_r")
                                                                                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                )
                                                                                                                                                                                                                            )
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
/// allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
// local
fn xav_fp_hw_avx2_stub_p(nm: String) -> bool {
    (
        (nm == "rt_aead_aes128_gcm_hw") ||
        (
            (nm == "rt_aead_aes256_gcm_hw") ||
            (
                (nm == "rt_aead_aes256_gcm_siv_hw") ||
                (
                    (nm == "rt_aead_chacha20_avx2") ||
                    (
                        (nm == "rt_aead_chacha20_avx512") ||
                        (
                            (nm == "rt_argon2_fill_block_avx2") ||
                            (
                                (nm == "rt_argon2_fill_block_avx512") ||
                                (
                                    (nm == "rt_sha512_blocks_avx512") ||
                                    (
                                        (nm == "rt_keccak1x_avx512") ||
                                        (
                                            (nm == "rt_keccak1x_absorb_avx512") ||
                                            (
                                                (nm == "rt_keccak4x_hw") ||
                                                (
                                                    (nm == "rt_ntt_avx2") ||
                                                    ((nm == "rt_pqmul_avx2") || ((nm == "rt_adler32_hw") || (nm == "rt_crc32_ieee_hw")))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`.
// local
fn xav_fp_rtsv_p(nm: String) -> bool {
    (
        (nm == "rt_str_range_to_sym") ||
        (
            (nm == "rt_b_string_append") ||
            (
                (nm == "rt_b_string_length") ||
                ((nm == "rt_b_cons") || ((nm == "rt_b_vec") || (nm == "rt_b_number_to_string")))
            )
        )
    )
}

/// Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256.
// local
fn xav_fp_parse_items(xs: Vec<Val>, elf: String, vbase: i64, text_end: i64, prev_end: i64, seen: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        let code_end_va = al_wrap((vbase + text_end));
        if acc.is_none() {
            vec!["rt-air-v1 items list is empty", vec![]]
        } else if (al_wrap((code_end_va - prev_end)) > 15) {
            vec!["uncovered trailing executable bytes past last item", vec![]]
        } else if (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((prev_end - vbase)), text_end))))) {
            vec!["non-padding executable bytes after last tiled item", vec![]]
        } else {
            vec!["", xav_fp_list_to_vec(reverse(acc))]
        }
    } else {
        let it = head(xs);
        let kd = (if pairp(it) { head(it) } else { None });
        if (!(pairp(it) && (al_eq(kd, sym("stub")) || al_eq(kd, sym("rt")) || al_eq(kd, sym("user"))))) {
            vec!["malformed rt-air-v1 item record", vec![]]
        } else {
            let nm = nth(1, it);
            let st = nth(3, it);
            let en = nth(4, it);
            let ex = (if al_eq(kd, sym("stub")) { nth(2, it) } else { (if al_eq(kd, sym("rt")) { nth(5, it) } else { nth(2, it) }) });
            let sh = (if al_eq(kd, sym("stub")) { nth(5, it) } else { (if al_eq(kd, sym("rt")) { nth(6, it) } else { nth(5, it) }) });
            let ed = (if (al_eq(kd, sym("rt")) && (xav_list_len(it) >= 8)) { nth(7, it) } else { (if (al_eq(kd, sym("user")) && (xav_list_len(it) >= 7)) { nth(6, it) } else { None }) });
            if (!(stringp(nm) &&
                al_truthy(&(fixnump(st))) &&
                al_truthy(&(fixnump(en))) &&
                stringp(sh) &&
                (st < en))) {
                vec![concat("invalid item bounds or hash for ", nm.to_string()), vec![]]
            } else if seen.contains_key(nm) {
                vec![concat("duplicate rt-air-v1 item name: ", nm), vec![]]
            } else if ((st < al_wrap((vbase + 192))) || (en > al_wrap((vbase + text_end)))) {
                vec![concat("item outside executable code interval [192, text_end): ", nm), vec![]]
            } else if (st < prev_end) {
                vec![concat("overlapping tiled items at ", nm), vec![]]
            } else if (al_wrap((st - prev_end)) > 15) {
                vec![concat("gap > 15 bytes before tiled item ", nm), vec![]]
            } else if (!(al_truthy(&(xav_fp_pad_bytes_p(elf, al_wrap((prev_end - vbase)), al_wrap((st - vbase))))))) {
                vec![concat("non-padding executable bytes in gap before ", nm), vec![]]
            } else if (al_eq(kd, sym("stub")) &&
                ((!(al_eq(ex, sym("tramp")))) || (!al_truthy(&(xav_fp_known_stub_p(nm)))))) {
                vec![concat("unknown or unsupported stub: ", nm), vec![]]
            } else if (!(xav_fp_sha256_hex((&elf[al_wrap((st - vbase))..al_wrap((en - vbase))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == sh)) {
                vec![concat("image bytes do not match recorded MACH-SHA for ", nm), vec![]]
            } else {
                xav_fp_parse_items(tail(xs), elf, vbase, text_end, en, map_put(seen, nm, true), cons(vec![nm, kd, st, en, ex, sh, ed], acc))
            }
        }
    }
}

/// Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
/// and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
// local
fn xav_fp_check_imms(imms: Vec<Val>, nm: String, pc: i64, iv: Vec<Val>, niv: i64, det_st: i64, det_en: i64, vbase: i64, text_end: i64, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, cedges: Vec<Val>) -> (String, Vec<Val>) {
    if imms.is_none() {
        cons("", cedges)
    } else {
        let v = head(imms);
        if (al_truthy(&(xav_fp_in_flag_p(v, g_fma))) ||
            al_truthy(&(xav_fp_in_flag_p(v, g_f16))) ||
            ((g_s41 > 0) && al_truthy(&(xav_fp_in_flag_p(v, g_s41)))) ||
            ((g_512 > 0) && al_truthy(&(xav_fp_in_flag_p(v, g_512))))) {
            cons(concat(nm, "@", pc.to_string(), ": immediate operand lies in guard flag word [G, G+8)"), None)
        } else if ((v >= al_wrap((vbase + 192))) && (v < al_wrap((vbase + text_end)))) {
            let tit = xav_fp_find_item(iv, 0, niv, v);
            if tit.is_none() {
                cons(concat(nm, "@", pc.to_string(), ": immediate code address points into alignment gap"), None)
            } else if ((v > det_st) && (v < det_en)) {
                cons(concat(nm, "@", pc.to_string(), ": immediate code address targets interior of detector"), None)
            } else {
                xav_fp_check_imms(tail(imms), nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cons(vec![sym("imm-addr"), al_at(tit, 0), pc], cedges))
            }
        } else {
            xav_fp_check_imms(tail(imms), nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cedges)
        }
    }
}

/// Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
/// detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
/// Returns `#(err m-edges closure-edges interior-entries)`.
// local
fn xav_fp_check_item_insts(insts: Vec<Val>, o2i: HashMap<Val, Val>, i: i64, n: i64, it: Vec<Val>, iv: Vec<Val>, niv: i64, det_st: i64, det_en: i64, sse_st: i64, vbase: i64, text_end: i64, dv: i64, rw_end: i64, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, dranges: Vec<Val>, edges: Vec<Val>, cedges: Vec<Val>, entries: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        vec!["", reverse(edges), reverse(cedges), entries]
    } else {
        let ins = al_at(insts, i);
        let pc = al_at(ins, 0);
        let kd = al_at(ins, 2);
        let tgt = al_at(ins, 3);
        let rk = al_at(ins, 5);
        let ra = al_at(ins, 6);
        let imms = al_at(ins, 7);
        let fpx = al_at(ins, 8);
        let nm = al_at(it, 0);
        let ist = al_at(it, 2);
        let ien = al_at(it, 3);
        let det_p = (ist == det_st);
        let s41_det_p = (al_eq(al_at(it, 1), sym("stub")) && (nm == "m4b_detect_sse41"));
        let a512_det_p = (al_eq(al_at(it, 1), sym("stub")) && (nm == "m4b_detect_avx512vl_dq"));
        let ir = xav_fp_check_imms(imms, nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cedges);
        if (!(head(ir) == "")) {
            vec![head(ir), None, None, None]
        } else if (al_eq(al_at(it, 1), sym("stub")) &&
            (!fpx.is_none()) &&
            (!((al_eq(fpx, sym("avx2")) || al_eq(fpx, sym("avx512"))) &&
                al_truthy(&(xav_fp_hw_avx2_stub_p(nm)))))) {
            vec![concat("stub ", nm, " contains forbidden FMA/F16C instruction"), None, None, None]
        } else if ((!rk.is_none()) &&
            (al_truthy(&(xav_fp_overlap_flag_p(ra, 8, g_fma))) ||
                al_truthy(&(xav_fp_overlap_flag_p(ra, 8, g_f16)))) &&
            (al_eq(rk, sym("lea")) ||
                ((!al_truthy(&(det_p))) && al_eq(rk, sym("write"))) ||
                ((!al_truthy(&(det_p))) &&
                    (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test"))))))) {
            vec![
                concat(nm, "@", pc.to_string(), ": forbidden RIP-relative access to guard flag (", rk.to_string(), ")"),
                None,
                None,
                None
            ]
        } else if ((!rk.is_none()) &&
            (g_s41 > 0) &&
            al_truthy(&(xav_fp_overlap_flag_p(ra, 8, g_s41))) &&
            (al_eq(rk, sym("lea")) ||
                ((!al_truthy(&(s41_det_p))) && al_eq(rk, sym("write"))) ||
                ((!al_truthy(&(s41_det_p))) &&
                    (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test"))))))) {
            vec![
                concat(nm, "@", pc.to_string(), ": forbidden RIP-relative access to guard flag (", rk.to_string(), ")"),
                None,
                None,
                None
            ]
        } else if ((!rk.is_none()) &&
            (g_512 > 0) &&
            al_truthy(&(xav_fp_overlap_flag_p(ra, 8, g_512))) &&
            (al_eq(rk, sym("lea")) ||
                ((!al_truthy(&(a512_det_p))) && al_eq(rk, sym("write"))) ||
                ((!al_truthy(&(a512_det_p))) &&
                    (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test"))))))) {
            vec![
                concat(nm, "@", pc.to_string(), ": forbidden RIP-relative access to guard flag (", rk.to_string(), ")"),
                None,
                None,
                None
            ]
        } else if ((!rk.is_none()) &&
            (ra >= dv) &&
            (ra < rw_end) &&
            (!(al_truthy(&(xav_fp_in_data_objs_p(dranges, ra)))))) {
            vec![
                concat(nm, "@", pc.to_string(), ": RIP-relative RW reference outside data-objs: ", ra.to_string()),
                None,
                None,
                None
            ]
        } else if ((!rk.is_none()) && (ra >= vbase) && (ra < al_wrap((vbase + 192)))) {
            vec![
                concat(nm, "@", pc.to_string(), ": RIP-relative reference into ELF header prefix"),
                None,
                None,
                None
            ]
        } else if ((!rk.is_none()) && (ra > det_st) && (ra < det_en)) {
            vec![
                concat(nm, "@", pc.to_string(), ": RIP-relative reference targets interior of detector"),
                None,
                None,
                None
            ]
        } else if (al_eq(kd, sym("call")) || al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc"))) {
            if ((tgt >= vbase) && (tgt < al_wrap((vbase + 192)))) {
                vec![concat(nm, "@", pc.to_string(), ": branch/call targets ELF header prefix"), None, None, None]
            } else if ((tgt >= ist) && (tgt < ien)) {
                if (!o2i.contains_key(tgt)) {
                    vec![
                        concat(nm, "@", pc.to_string(), ": intra-item branch/call targets mid-instruction offset ", tgt.to_string()),
                        None,
                        None,
                        None
                    ]
                } else if (al_eq(kd, sym("call")) && (!(tgt == ist)) && (!(al_eq(al_at(it, 1), sym("stub"))))) {
                    vec![
                        concat(nm, "@", pc.to_string(), ": call targets nonzero interior offset of self"),
                        None,
                        None,
                        None
                    ]
                } else if al_eq(kd, sym("call")) {
                    xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, cons(vec![sym("call"), nm, pc], edges), tail(ir), entries)
                } else {
                    xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, edges, tail(ir), entries)
                }
            } else {
                let tit = xav_fp_find_item(iv, 0, niv, tgt);
                if tit.is_none() {
                    vec![
                        concat(nm, "@", pc.to_string(), ": inter-item branch/call targets gap or outside text"),
                        None,
                        None,
                        None
                    ]
                } else if ((!(tgt == al_at(tit, 2))) &&
                    ((al_at(tit, 2) == det_st) ||
                        (!(al_eq(al_at(it, 1), sym("stub")) && al_eq(al_at(tit, 1), sym("stub")))))) {
                    vec![
                        concat(nm, "@", pc.to_string(), ": inter-item transfer targets interior offset of ", al_at(tit, 0)),
                        None,
                        None,
                        None
                    ]
                } else {
                    let ek = (if al_eq(kd, sym("call")) { sym("call") } else { (if al_eq(kd, sym("jmp")) { sym("tail") } else { sym("cjmp") }) });
                    let en1 = (if (tgt == al_at(tit, 2)) { entries } else { cons(cons(al_at(tit, 0), tgt), entries) });
                    xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, cons(vec![ek, al_at(tit, 0), pc], edges), tail(ir), en1)
                }
            }
        } else if ((!rk.is_none()) && (ra >= al_wrap((vbase + 192))) && (ra < al_wrap((vbase + text_end)))) {
            let tit = xav_fp_find_item(iv, 0, niv, ra);
            if tit.is_none() {
                vec![
                    concat(nm, "@", pc.to_string(), ": RIP-relative code address targets alignment gap"),
                    None,
                    None,
                    None
                ]
            } else {
                let e1 = cons(vec![sym("addr"), al_at(tit, 0), pc], edges);
                let en1 = if ((ra == al_at(tit, 2)) ||
                        ((ist == sse_st) && ((ra == al_wrap((sse_st + 379))) || (ra == al_wrap((sse_st + 394)))))) {
                    entries
                } else {
                    cons(cons(al_at(tit, 0), ra), entries)
                };
                xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, e1, tail(ir), en1)
            }
        } else {
            xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, edges, tail(ir), entries)
        }
    }
}

/// Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id).
// local
fn xav_fp_meet_map(a: HashMap<Val, Val>, b: HashMap<Val, Val>, ks: Vec<Val>, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let va = a.get(k);
        let vb = b.get(k);
        xav_fp_meet_map(a, b, tail(ks), (if ((!va.is_none()) && (va == vb)) { map_put(acc, k, va) } else { acc }))
    }
}

/// Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point.
// local
fn xav_fp_meet_state(a: Vec<Val>, b: Vec<Val>) -> Vec<Val> {
    let gm = (al_at(a, 0) & al_at(b, 0));
    let rm = xav_fp_meet_map(al_at(a, 1), al_at(b, 1), map_keys(al_at(a, 1)), HashMap::new());
    let sm = xav_fp_meet_map(al_at(a, 2), al_at(b, 2), map_keys(al_at(a, 2)), HashMap::new());
    let cc = (if (al_at(a, 3) == al_at(b, 3)) { al_at(a, 3) } else { 0 });
    vec![gm, rm, sm, cc]
}

/// Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`.
// local
fn xav_fp_kill_overlap_slots(sm: HashMap<Val, Val>, ks: Vec<Val>, wdisp: i64, wsz: i64, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let d = head(ks);
        xav_fp_kill_overlap_slots(sm, tail(ks), wdisp, wsz, if ((d < al_wrap((wdisp + wsz))) && (al_wrap((d + 8)) > wdisp)) {
            acc
        } else {
            map_put(acc, d, sm.get(d))
        })
    }
}

/// Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`.
// local
fn xav_fp_keep_neg_slots(sm: HashMap<Val, Val>, ks: Vec<Val>, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let d = head(ks);
        xav_fp_keep_neg_slots(sm, tail(ks), (if (d <= -8) { map_put(acc, d, sm.get(d)) } else { acc }))
    }
}

/// Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`.
// local
fn xav_fp_call_ok_map(iv: Vec<Val>, i: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        xav_fp_call_ok_map(iv, al_wrap((i + 1)), n, map_put(m, al_at(al_at(iv, i), 2), true))
    }
}

/// Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
/// Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
/// direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
// local
fn xav_fp_step_state(st: Vec<Val>, ins: Vec<Val>, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, call_ok_m: HashMap<Val, Val>) -> Vec<Val> {
    let gm = al_at(st, 0);
    let rm = al_at(st, 1);
    let sm = al_at(st, 2);
    let cc = al_at(st, 3);
    let rop = al_at(ins, 9);
    if (!pairp(rop)) {
        vec![gm, HashMap::new(), HashMap::new(), 0]
    } else {
        let tag = head(rop);
        if al_eq(tag, sym("nop")) {
            st
        } else if al_eq(tag, sym("load-flag")) {
            let r = nth(1, rop);
            let addr = nth(2, rop);
            let fid = (if (addr == g_fma) { 1 } else { (if (addr == g_f16) { 2 } else { (if ((g_s41 > 0) && (addr == g_s41)) { 3 } else { (if ((g_512 > 0) && (addr == g_512)) { 4 } else { 0 }) }) }) });
            let sm1 = (if ((r == 5) || (r == 4)) { HashMap::new() } else { sm });
            vec![gm, (if (fid > 0) { map_put(rm, r, fid) } else { map_del(rm, r) }), sm1, cc]
        } else if al_eq(tag, sym("mov-rr")) {
            let dst = nth(1, rop);
            let src = nth(2, rop);
            let v = rm.get(src);
            let sm1 = (if ((dst == 5) || (dst == 4)) { HashMap::new() } else { sm });
            vec![gm, (if v.is_none() { map_del(rm, dst) } else { map_put(rm, dst, v) }), sm1, cc]
        } else if al_eq(tag, sym("spill")) {
            let disp = nth(1, rop);
            let src = nth(2, rop);
            let v = rm.get(src);
            let sm1 = xav_fp_kill_overlap_slots(sm, map_keys(sm), disp, 8, HashMap::new());
            vec![gm, rm, (if v.is_none() { sm1 } else { map_put(sm1, disp, v) }), cc]
        } else if al_eq(tag, sym("reload")) {
            let dst = nth(1, rop);
            let disp = nth(2, rop);
            let v = sm.get(disp);
            let sm1 = (if ((dst == 5) || (dst == 4)) { HashMap::new() } else { sm });
            vec![gm, (if v.is_none() { map_del(rm, dst) } else { map_put(rm, dst, v) }), sm1, cc]
        } else if (al_eq(tag, sym("test-r")) || al_eq(tag, sym("cmp-r0"))) {
            vec![gm, rm, sm, al_map_get_or(rm, nth(1, rop), 0)]
        } else if al_eq(tag, sym("cmp-m0")) {
            vec![
                gm,
                rm,
                sm,
                (if (nth(1, rop) == g_fma) { 1 } else { (if (nth(1, rop) == g_f16) { 2 } else { (if ((g_s41 > 0) && (nth(1, rop) == g_s41)) { 3 } else { (if ((g_512 > 0) && (nth(1, rop) == g_512)) { 4 } else { 0 }) }) }) })
            ]
        } else if al_eq(tag, sym("kill-r")) {
            let r = nth(1, rop);
            let keep_f = nth(2, rop);
            let sm1 = (if ((r == 5) || (r == 4)) { HashMap::new() } else { sm });
            vec![gm, map_del(rm, r), sm1, (if al_truthy(&(keep_f)) { cc } else { 0 })]
        } else if (al_eq(tag, sym("lea-rip")) || al_eq(tag, sym("lea-reg"))) {
            let r = nth(1, rop);
            let sm1 = (if ((r == 5) || (r == 4)) { HashMap::new() } else { sm });
            vec![gm, map_del(rm, r), sm1, cc]
        } else if al_eq(tag, sym("kill-slot")) {
            let sm1 = xav_fp_kill_overlap_slots(sm, map_keys(sm), nth(1, rop), nth(2, rop), HashMap::new());
            vec![gm, rm, sm1, (if al_truthy(&(nth(3, rop))) { cc } else { 0 })]
        } else if al_eq(tag, sym("pop-r")) {
            vec![gm, map_del(rm, nth(1, rop)), HashMap::new(), cc]
        } else if (al_eq(tag, sym("push-r")) || al_eq(tag, sym("push-imm")) || al_eq(tag, sym("stk-store"))) {
            vec![gm, rm, HashMap::new(), cc]
        } else if al_eq(tag, sym("kill-mem")) {
            vec![gm, rm, HashMap::new(), (if al_truthy(&(nth(1, rop))) { cc } else { 0 })]
        } else if al_eq(tag, sym("kill-flags")) {
            vec![gm, rm, sm, 0]
        } else if al_eq(tag, sym("direct-call")) {
            if call_ok_m.contains_key(nth(1, rop)) {
                vec![gm, HashMap::new(), xav_fp_keep_neg_slots(sm, map_keys(sm), HashMap::new()), 0]
            } else {
                vec![gm, HashMap::new(), HashMap::new(), 0]
            }
        } else {
            vec![gm, HashMap::new(), HashMap::new(), 0]
        }
    }
}

/// Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`.
// local
fn xav_fp_prop_edge(dst: i64, st: Vec<Val>, states: Vec<Val>, wl: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if ((dst < 0) || (dst >= states.len())) {
        cons(states, wl)
    } else {
        let cur = al_at(states, dst);
        if cur.is_none() {
            cons(vec_set(states, dst, st), cons(dst, wl))
        } else {
            let joined = xav_fp_meet_state(cur, st);
            if (joined == cur) {
                cons(states, wl)
            } else {
                cons(vec_set(states, dst, joined), cons(dst, wl))
            }
        }
    }
}

/// Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC.
// local
fn xav_fp_guard_wl(wl: Vec<Val>, insts: Vec<Val>, n: i64, o2i: HashMap<Val, Val>, states: Vec<Val>, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, call_ok_m: HashMap<Val, Val>) -> Vec<Val> {
    if wl.is_none() {
        states
    } else {
        let i = head(wl);
        let rem = tail(wl);
        let st = al_at(states, i);
        let ins = al_at(insts, i);
        let kd = al_at(ins, 2);
        let tgt = al_at(ins, 3);
        let cc = al_at(ins, 4);
        let st1 = xav_fp_step_state(st, ins, g_fma, g_f16, g_s41, g_512, call_ok_m);
        let fall = if (al_eq(kd, sym("jmp")) ||
                al_eq(kd, sym("ret")) ||
                al_eq(kd, sym("trap")) ||
                al_eq(kd, sym("ijmp"))) {
            -1
        } else {
            al_wrap((i + 1))
        };
        let ti = if (al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc"))) {
            al_map_get_or(o2i, tgt, -1)
        } else {
            -1
        };
        let cc_f = al_at(st, 3);
        let gbit = (if (cc_f == 4) { 9 } else { (if (cc_f > 0) { al_wrap((1 << (al_wrap((cc_f - 1)) & 63))) } else { 0 }) });
        let st_t = if (al_eq(kd, sym("jcc")) && (cc == 5) && (gbit > 0)) {
            vec![(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
        } else {
            st1
        };
        let st_f = if (al_eq(kd, sym("jcc")) && (cc == 4) && (gbit > 0)) {
            vec![(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
        } else {
            st1
        };
        let r1 = (if (fall >= 0) { xav_fp_prop_edge(fall, st_f, states, rem) } else { cons(states, rem) });
        let r2 = (if (ti >= 0) { xav_fp_prop_edge(ti, st_t, head(r1), tail(r1)) } else { r1 });
        xav_fp_guard_wl(tail(r2), insts, n, o2i, head(r2), g_fma, g_f16, g_s41, g_512, call_ok_m)
    }
}

/// Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC.
// local
fn xav_fp_seed_entries(nm: String, pcs: Vec<Val>, o2i: HashMap<Val, Val>, states: Vec<Val>, wl: Vec<Val>) -> Vec<Val> {
    if pcs.is_none() {
        vec!["", states, wl]
    } else {
        let idx = al_map_get_or(o2i, head(pcs), -1);
        if (idx < 0) {
            vec![
                concat(nm, ": entry/reference PC ", head(pcs).to_string(), " is not a decoded instruction boundary"),
                states,
                wl
            ]
        } else {
            let r = xav_fp_prop_edge(idx, vec![0, HashMap::new(), HashMap::new(), 0], states, wl);
            xav_fp_seed_entries(nm, tail(pcs), o2i, head(r), tail(r))
        }
    }
}

/// Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`).
// local
fn xav_fp_check_item_fpx(insts: Vec<Val>, states: Vec<Val>, i: i64, n: i64, nm: String, u_fma: bool, hw_stub: bool) -> Vec<Val> {
    if (i >= n) {
        vec!["", u_fma]
    } else {
        let ins = al_at(insts, i);
        let fpx = al_at(ins, 8);
        let st = al_at(states, i);
        let gm = (if st.is_none() { 0 } else { al_at(st, 0) });
        if (al_eq(fpx, sym("f16c")) && ((gm & 2) == 0)) {
            vec![
                concat(nm, "@", (al_at(ins, 0)).to_string(), ": unguarded F16C instruction (never excused by fpre)"),
                None
            ]
        } else if (al_eq(fpx, sym("sse41")) && ((gm & 4) == 0)) {
            vec![
                concat(nm, "@", (al_at(ins, 0)).to_string(), ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
                None
            ]
        } else if (al_eq(fpx, sym("avx512")) && (!al_truthy(&(hw_stub))) && ((gm & 8) == 0)) {
            vec![
                concat(nm, "@", (al_at(ins, 0)).to_string(), ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
                None
            ]
        } else if ((al_eq(fpx, sym("fma")) || al_eq(fpx, sym("avx2"))) && ((gm & 1) == 0)) {
            xav_fp_check_item_fpx(insts, states, al_wrap((i + 1)), n, nm, true, hw_stub)
        } else {
            xav_fp_check_item_fpx(insts, states, al_wrap((i + 1)), n, nm, u_fma, hw_stub)
        }
    }
}

/// Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`).
// local
fn xav_fp_has_unguarded_to_pp(edges: Vec<Val>, o2i: HashMap<Val, Val>, states: Vec<Val>, pp: HashMap<Val, Val>) -> bool {
    if edges.is_none() {
        None
    } else {
        let e = head(edges);
        let callee = nth(1, e);
        let pc = nth(2, e);
        let idx = al_map_get_or(o2i, pc, -1);
        let st = (if (idx >= 0) { al_at(states, idx) } else { None });
        let gm = (if st.is_none() { 0 } else { al_at(st, 0) });
        if (pp.contains_key(callee) && ((gm & 1) == 0)) {
            true
        } else {
            xav_fp_has_unguarded_to_pp(tail(edges), o2i, states, pp)
        }
    }
}

/// True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`.
// local
fn xav_fp_unguarded_fall_to_pp(i: i64, n: i64, iv: Vec<Val>, insts_v: Vec<Val>, states_v: Vec<Val>, elf: String, vbase: i64, pp: HashMap<Val, Val>) -> bool {
    if (al_wrap((i + 1)) >= n) {
        None
    } else {
        let it = al_at(iv, i);
        let nxt = al_at(iv, al_wrap((i + 1)));
        if ((!(pp.contains_key(al_at(nxt, 0)))) ||
            (!(al_truthy(&(xav_fp_pad_falls_through_p(elf, al_wrap((al_at(it, 3) - vbase)), al_wrap((al_at(nxt, 2) - vbase)))))))) {
            None
        } else {
            let ins_v = al_at(insts_v, i);
            let ni = ins_v.len();
            if (ni == 0) {
                true
            } else {
                let last_i = al_wrap((ni - 1));
                let lkd = al_at(al_at(ins_v, last_i), 2);
                let lst = al_at(al_at(states_v, i), last_i);
                (
                    (!lst.is_none()) &&
                    (
                        (!(al_eq(lkd, sym("jmp")) ||
                            al_eq(lkd, sym("ret")) ||
                            al_eq(lkd, sym("trap")) ||
                            al_eq(lkd, sym("ijmp")))) &&
                        ((al_at(lst, 0) & 1) == 0)
                    )
                )
            }
        }
    }
}

/// Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges).
// local
fn xav_fp_close_pprime(iv: Vec<Val>, insts_v: Vec<Val>, edges_v: Vec<Val>, cedges_v: Vec<Val>, o2i_v: Vec<Val>, states_v: Vec<Val>, elf: String, vbase: i64, pp: HashMap<Val, Val>, i: i64, n: i64, changed: bool) -> HashMap<Val, Val> {
    if (i >= n) {
        if al_truthy(&(changed)) {
            xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, pp, 0, n, None)
        } else {
            pp
        }
    } else {
        let nm = al_at(al_at(iv, i), 0);
        if ((!pp.contains_key(nm)) &&
            (al_truthy(&(xav_fp_has_unguarded_to_pp(al_at(edges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp))) ||
                al_truthy(&(xav_fp_has_unguarded_to_pp(al_at(cedges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp))) ||
                al_truthy(&(xav_fp_unguarded_fall_to_pp(i, n, iv, insts_v, states_v, elf, vbase, pp))))) {
            xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, map_put(pp, nm, true), al_wrap((i + 1)), n, true)
        } else {
            xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, pp, al_wrap((i + 1)), n, changed)
        }
    }
}

/// Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list.
// local
fn xav_fp_edge_set_from_rec(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xav_fp_edge_set_from_rec(tail(xs), if (pairp(e) && (xav_list_len(e) >= 2)) {
            map_put(m, concat((nth(0, e)).to_string(), ":", (nth(1, e)).to_string()), true)
        } else {
            m
        })
    }
}

/// Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list.
// local
fn xav_fp_edge_set_from_m(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xav_fp_edge_set_from_m(tail(xs), map_put(m, concat((nth(0, e)).to_string(), ":", (nth(1, e)).to_string()), true))
    }
}

/// Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped).
// local
fn xav_fp_check_t3(nm: String, kd: Val, rec_edges: Val, m_edges: Vec<Val>) -> String {
    if al_eq(kd, sym("stub")) {
        ""
    } else if (!(pairp(rec_edges) && al_eq(head(rec_edges), sym("edges")))) {
        concat(nm, ": T3 failure: missing required (edges ...) clause")
    } else {
        let rec_m = xav_fp_edge_set_from_rec(tail(rec_edges), HashMap::new());
        let m_m = xav_fp_edge_set_from_m(m_edges, HashMap::new());
        if (rec_m == m_m) {
            ""
        } else {
            concat(nm, ": T3 failure: recorded edges differ from decoded machine edges M(f)")
        }
    }
}

/// Insert all string keys in `xs` into `m`.
// local
fn xav_fp_put_list(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        xav_fp_put_list(tail(xs), map_put(m, head(xs), true))
    }
}

/// Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`.
// local
fn xav_fp_op_syn_targets(op: String, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) {
        map_put(m, "rt_div_zero", true)
    } else if ((op == "l.alloc") || (op == "l.alloc.fill")) {
        map_put(m, "rt_alloc", true)
    } else if (op == "h.clo.new") {
        map_put(m, "rt_alloc_clo", true)
    } else if ((op == "call.clo") || (op == "tailcall.clo") || (op == "h.mv.call")) {
        map_put(m, "rt_call_clo", true)
    } else if (op == "h.arena.enter") {
        map_put(m, "rt_arena_enter", true)
    } else if (op == "h.arena.exit") {
        map_put(map_put(m, "rt_arena_exit", true), "rt_arena_exit_mv", true)
    } else if (op == "h.catch.enter") {
        map_put(m, "rt_err_catch_depth", true)
    } else if (op == "h.catch-ret") {
        map_put(map_put(m, "rt_unwind_return", true), "rt_arena_unwind_to", true)
    } else if (op == "l.fma") {
        map_put(map_put(m, "rt_fma_soft_f64", true), "rt_fma_soft_f32", true)
    } else if (op == "l.fmsub") {
        map_put(map_put(m, "rt_fmsub_soft_f64", true), "rt_fmsub_soft_f32", true)
    } else if (op == "v.fma") {
        map_put(map_put(map_put(map_put(m, "rt_fma_soft_v2f64", true), "rt_fma_soft_v4f32", true), "rt_fma_soft_f64", true), "rt_fma_soft_f32", true)
    } else if (op == "l.f16.widen") {
        map_put(m, "rt_f16_to_f32", true)
    } else if (op == "l.f16.narrow") {
        map_put(m, "rt_f32_to_f16", true)
    } else if (op == "v.f16.widen") {
        map_put(m, "rt_f16_widen_v", true)
    } else if (op == "v.f16.narrow") {
        map_put(m, "rt_f16_narrow_v", true)
    } else if (op == "l.ffloor") {
        map_put(m, "rt_soft_f64_floor", true)
    } else if (op == "l.fceil") {
        map_put(m, "rt_soft_f64_ceil", true)
    } else if (op == "l.ftrunc") {
        map_put(m, "rt_soft_f64_trunc", true)
    } else {
        m
    }
}

/// Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`.
// local
fn xav_fp_scan_sexp_syms(x: Val, ulbl: HashMap<Val, Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if pairp(x) {
        let hd = head(x);
        if ((al_eq(hd, sym("sym")) || al_eq(hd, sym("fn")) || al_eq(hd, sym("label"))) && pairp(tail(x))) {
            let s = head(tail(x)).to_string();
            let ul = ulbl.get(s);
            let m1 = map_put((if stringp(ul) { map_put(m, ul, true) } else { m }), s, true);
            if (s == "rt_w1d_vec_writable") {
                map_put(m1, "rt_x64_wr_slow", true)
            } else {
                m1
            }
        } else if symbolp(hd) {
            xav_fp_scan_sexp_syms(tail(x), ulbl, xav_fp_op_syn_targets(hd.to_string(), m))
        } else {
            xav_fp_scan_sexp_syms(tail(x), ulbl, xav_fp_scan_sexp_syms(hd, ulbl, m))
        }
    } else if symbolp(x) {
        let s = x.to_string();
        let ul = ulbl.get(s);
        if stringp(ul) {
            map_put(m, ul, true)
        } else {
            m
        }
    } else {
        m
    }
}

/// Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function.
// local
fn xav_fp_air_fn_targets(air_fn: Val, user_lbl_m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let base = vec![
        "rt_sb_stack_err",
        "rt_sandbox_fuel_err",
        "rt_err_type",
        "rt_err_pair",
        "rt_err_not_num",
        "rt_err_not_f64",
        "rt_err_arity",
        "rt_err_i64raw_ovf",
        "rt_gc_oom",
        "rt_err_i64_val",
        "rt_b_error",
        "rt_prim_oob",
        "rt_prim_oob_val",
        "rt_err_user",
        "rt_sb_cap_err",
        "rt_err_expects",
        "rt_tail_guard",
        "rt_tail_guard_chk",
        "rt_rem_slot"
    ];
    let m0 = xav_fp_put_list(base, HashMap::new());
    xav_fp_scan_sexp_syms(air_fn, user_lbl_m, m0)
}

/// Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2.
// local
fn xav_fp_air_explicit_targets(x: Val, self_lbl: String, ulbl: HashMap<Val, Val>, iset: HashMap<Val, Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(x)) {
        m
    } else {
        let hd = head(x);
        if ((al_eq(hd, sym("call")) ||
                al_eq(hd, sym("call.u")) ||
                al_eq(hd, sym("call.rt")) ||
                al_eq(hd, sym("tailcall")) ||
                al_eq(hd, sym("tailcall.rt"))) &&
            pairp(tail(x)) &&
            pairp(head(tail(x)))) {
            let ref_ = head(tail(x));
            let raw = (if (pairp(ref_) && pairp(tail(ref_))) { head(tail(ref_)).to_string() } else { "" });
            let lbl = al_map_get_or(ulbl, raw, raw);
            let inl_p = (
                (lbl == "rt_w1d_in_nursery") ||
                ((lbl == "rt_w1d_vec_writable") || (lbl == "rt_w1d_hash_seed"))
            );
            let self_tail_p = ((al_eq(hd, sym("tailcall")) || al_eq(hd, sym("tailcall.rt"))) && (lbl == self_lbl));
            xav_fp_air_explicit_targets(tail(x), self_lbl, ulbl, iset, if ((!al_truthy(&(inl_p))) && (!al_truthy(&(self_tail_p))) && iset.contains_key(lbl)) {
                map_put(m, lbl, true)
            } else {
                m
            })
        } else {
            xav_fp_air_explicit_targets(tail(x), self_lbl, ulbl, iset, xav_fp_air_explicit_targets(hd, self_lbl, ulbl, iset, m))
        }
    }
}

/// Build set map `callee -> t` from decoded `(kind callee pc)` edge list.
// local
fn xav_fp_callee_set(edges: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if edges.is_none() {
        m
    } else {
        xav_fp_callee_set(tail(edges), map_put(m, nth(1, head(edges)), true))
    }
}

/// Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item.
// local
fn xav_fp_check_t1_edges(nm: String, edges: Vec<Val>, allowed: HashMap<Val, Val>) -> String {
    if edges.is_none() {
        ""
    } else {
        let callee = nth(1, head(edges));
        if allowed.contains_key(callee) {
            xav_fp_check_t1_edges(nm, tail(edges), allowed)
        } else {
            concat(nm, ": T1 failure: undocumented machine callee ", callee, " not in Targets(A(f))")
        }
    }
}

/// Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item.
// local
fn xav_fp_check_t2_targets(nm: String, ks: Vec<Val>, m_set: HashMap<Val, Val>) -> String {
    if ks.is_none() {
        ""
    } else if m_set.contains_key(head(ks)) {
        xav_fp_check_t2_targets(nm, tail(ks), m_set)
    } else {
        concat(nm, ": T2 failure: AIR-L callee ", head(ks), " vanished from machine edges M(f)")
    }
}

/// True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`.
// local
fn xav_fp_has_addr_to_pp(edges: Vec<Val>, pp: HashMap<Val, Val>) -> bool {
    if edges.is_none() {
        None
    } else if ((al_eq(nth(0, head(edges)), sym("addr")) || al_eq(nth(0, head(edges)), sym("imm-addr"))) &&
        pp.contains_key(nth(1, head(edges)))) {
        true
    } else {
        xav_fp_has_addr_to_pp(tail(edges), pp)
    }
}

/// Rule (b): reject any data word in `S` whose target item lies in `P'`.
// local
fn xav_fp_check_s_not_pp(scan_s: Vec<Val>, pp: HashMap<Val, Val>) -> String {
    if scan_s.is_none() {
        ""
    } else {
        let tgt = nth(1, head(scan_s));
        if pp.contains_key(tgt) {
            concat("rule (b) violation: data word targets item in P': ", tgt)
        } else {
            xav_fp_check_s_not_pp(tail(scan_s), pp)
        }
    }
}

/// Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean).
// local
fn xav_fp_check_rules(iv: Vec<Val>, edges_v: Vec<Val>, cedges_v: Vec<Val>, pp: HashMap<Val, Val>, scan_s: Vec<Val>, roots_m: HashMap<Val, Val>, fpre_m: HashMap<Val, Val>, i: i64, n: i64) -> String {
    if (i >= n) {
        xav_fp_check_s_not_pp(scan_s, pp)
    } else {
        let it = al_at(iv, i);
        let nm = al_at(it, 0);
        let kd = al_at(it, 1);
        let in_pp = pp.contains_key(nm);
        if (al_truthy(&(in_pp)) &&
            (al_eq(kd, sym("stub")) || al_eq(kd, sym("user")) || roots_m.contains_key(nm))) {
            concat("rule (a) violation: root/user/stub item in P': ", nm)
        } else if (al_truthy(&(in_pp)) && (!(al_eq(kd, sym("rt")) && fpre_m.contains_key(nm)))) {
            concat("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): ", nm)
        } else if (al_truthy(&(in_pp)) && al_truthy(&(xav_fp_rtsv_p(nm)))) {
            concat("rule (d) violation: P' contains RtSv helper: ", nm)
        } else if (al_truthy(&(xav_fp_has_addr_to_pp(al_at(edges_v, i), pp))) ||
            al_truthy(&(xav_fp_has_addr_to_pp(al_at(cedges_v, i), pp)))) {
            concat("rule (b) violation: addr/imm-addr edge from ", nm, " targets item in P'")
        } else {
            xav_fp_check_rules(iv, edges_v, cedges_v, pp, scan_s, roots_m, fpre_m, al_wrap((i + 1)), n)
        }
    }
}

/// Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil.
// local
fn xav_fp_clause(xs: Vec<Val>, key: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) && al_eq(head(head(xs)), key)) {
        tail(head(xs))
    } else {
        xav_fp_clause(tail(xs), key)
    }
}

/// Build `air-fn-name -> air-fn-sexp` map.
// local
fn xav_fp_index_air_fns(forms: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if forms.is_none() {
        m
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("func")) && pairp(tail(f))) {
            xav_fp_index_air_fns(tail(forms), map_put(m, head(tail(f)).to_string(), f))
        } else {
            xav_fp_index_air_fns(tail(forms), m)
        }
    }
}

/// Build `air-name -> label` map from all `user` items in `iv`.
// local
fn xav_fp_user_lbl_map(iv: Vec<Val>, i: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let it = al_at(iv, i);
        xav_fp_user_lbl_map(iv, al_wrap((i + 1)), n, (if al_eq(al_at(it, 1), sym("user")) { map_put(m, al_at(it, 4), al_at(it, 0)) } else { m }))
    }
}

/// Build item name set map from `iv`.
// local
fn xav_fp_item_name_set(iv: Vec<Val>, i: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        xav_fp_item_name_set(iv, al_wrap((i + 1)), n, map_put(m, al_at(al_at(iv, i), 0), true))
    }
}

/// Record interior entry PCs `(item-name . pc)` into `ent-m`.
// local
fn xav_fp_add_entries(xs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        let nm = head(e);
        let pc = tail(e);
        xav_fp_add_entries(tail(xs), map_put(m, nm, cons(pc, al_map_get_or(m, nm, None))))
    }
}

/// True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`.
// local
fn xav_fp_imms_have_code_p(imms: Vec<Val>, vbase: i64, text_end: i64) -> bool {
    if imms.is_none() {
        None
    } else if ((head(imms) >= al_wrap((vbase + 192))) && (head(imms) < al_wrap((vbase + text_end)))) {
        true
    } else {
        xav_fp_imms_have_code_p(tail(imms), vbase, text_end)
    }
}

/// Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`.
// local
fn xav_fp_cptr_union(ks: Vec<Val>, m0: HashMap<Val, Val>, changed: bool) -> (bool, HashMap<Val, Val>) {
    if ks.is_none() {
        cons(changed, m0)
    } else {
        let k = head(ks);
        if m0.contains_key(k) {
            xav_fp_cptr_union(tail(ks), m0, changed)
        } else {
            xav_fp_cptr_union(tail(ks), map_put(m0, k, true), true)
        }
    }
}

/// Propagate code-pointer register set `cm` to successor instruction index `dst`.
// local
fn xav_fp_cptr_prop(dst: i64, cm: HashMap<Val, Val>, csts: Vec<Val>, wl: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if ((dst < 0) || (dst >= csts.len())) {
        cons(csts, wl)
    } else {
        let cur = al_at(csts, dst);
        if cur.is_none() {
            cons(vec_set(csts, dst, cm), cons(dst, wl))
        } else {
            let u = xav_fp_cptr_union(map_keys(cm), cur, None);
            if al_truthy(&(head(u))) {
                cons(vec_set(csts, dst, tail(u)), cons(dst, wl))
            } else {
                cons(csts, wl)
            }
        }
    }
}

/// Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`.
// local
fn xav_fp_rt_icall_ok_p(nm: String) -> bool {
    (
        (nm == "rt_b_sys_time_ns") ||
        (
            (nm == "rt_b_sys_wall_seconds") ||
            (
                (nm == "rt_pal_vdso_gettime_raw") ||
                (
                    (nm == "rt_w2p_pmap_chunk_entry") ||
                    (
                        (nm == "rt_w2p_apply1_entry") ||
                        (
                            (nm == "rt_w2p_pfold_chunk_entry") ||
                            (
                                (nm == "rt_w2p_par_let_entry") ||
                                (
                                    (nm == "rt_w2p_actor_entry") ||
                                    (
                                        (nm == "rt_w2p_spawn_entry") ||
                                        ((nm == "rt_w2p_task_entry") || ((nm == "rt_b_funcall") || (nm == "rt_b_apply")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`.
// local
fn xav_fp_cptr_keep_mem(ks: Vec<Val>, cm: HashMap<Val, Val>, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xav_fp_cptr_keep_mem(tail(ks), cm, (if (k < 0) { map_put(acc, k, true) } else { acc }))
    }
}

/// Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
/// Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
// local
fn xav_fp_cptr_step(nm: String, kd_item: Val, ins: Vec<Val>, cm: HashMap<Val, Val>, vbase: i64, text_end: i64) -> (String, HashMap<Val, Val>) {
    let pc = al_at(ins, 0);
    let kd = al_at(ins, 2);
    let rk = al_at(ins, 5);
    let ra = al_at(ins, 6);
    let imms = al_at(ins, 7);
    let rop = al_at(ins, 9);
    let tag = (if pairp(rop) { head(rop) } else { None });
    let code_lo = al_wrap((vbase + 192));
    let code_hi = al_wrap((vbase + text_end));
    if (al_eq(kd, sym("icall")) &&
        (!(al_eq(kd_item, sym("user")))) &&
        (!(al_eq(kd_item, sym("rt")) && al_truthy(&(xav_fp_rt_icall_ok_p(nm)))))) {
        cons(
            concat(nm, "@", pc.to_string(), ": forbidden indirect call (ff /2) in non-trampoline item"),
            cm
        )
    } else if (al_eq(kd, sym("ijmp")) && (!(al_eq(kd_item, sym("user"))))) {
        cons(concat(nm, "@", pc.to_string(), ": forbidden indirect jump (ff /4) in non-user item"), cm)
    } else if (al_eq(kd, sym("ret")) && cm.contains_key(-2)) {
        cons(concat(nm, "@", pc.to_string(), ": code-pointer stack store before ret"), cm)
    } else if (al_eq(tag, sym("push-r")) && cm.contains_key(nth(1, rop))) {
        cons(
            concat(nm, "@", pc.to_string(), ": code-pointer pushed to stack from r", (nth(1, rop)).to_string()),
            cm
        )
    } else if (al_eq(tag, sym("push-imm")) && al_truthy(&(xav_fp_imms_have_code_p(imms, vbase, text_end)))) {
        cons(concat(nm, "@", pc.to_string(), ": code-pointer immediate pushed to stack"), cm)
    } else if (al_eq(tag, sym("lea-rip")) && al_eq(rk, sym("lea")) && (ra >= code_lo) && (ra < code_hi)) {
        cons("", map_put(cm, nth(1, rop), true))
    } else if al_eq(tag, sym("lea-rip")) {
        cons("", map_del(cm, nth(1, rop)))
    } else if al_eq(tag, sym("lea-reg")) {
        if cm.contains_key(nth(2, rop)) {
            cons(
                concat(nm, "@", pc.to_string(), ": code-pointer arithmetic via lea on r", (nth(2, rop)).to_string()),
                cm
            )
        } else {
            cons("", map_del(cm, nth(1, rop)))
        }
    } else if al_eq(tag, sym("mov-rr")) {
        let dst = nth(1, rop);
        let src = nth(2, rop);
        cons("", (if cm.contains_key(src) { map_put(cm, dst, true) } else { map_del(cm, dst) }))
    } else if al_eq(tag, sym("spill")) {
        let d = nth(1, rop);
        let s = nth(2, rop);
        if (d >= 0) {
            cons("", (if cm.contains_key(s) { map_put(cm, -2, true) } else { cm }))
        } else {
            let k = al_wrap((-1000 - d));
            cons("", (if cm.contains_key(s) { map_put(cm, k, true) } else { map_del(cm, k) }))
        }
    } else if al_eq(tag, sym("stk-store")) {
        cons("", (if cm.contains_key(nth(1, rop)) { map_put(cm, -2, true) } else { cm }))
    } else if al_eq(tag, sym("reload")) {
        let r = nth(1, rop);
        let k = al_wrap((-1000 - nth(2, rop)));
        cons(
            "",
            if (cm.contains_key(k) || cm.contains_key(-2)) {
                map_put(cm, r, true)
            } else {
                map_del(cm, r)
            }
        )
    } else if al_eq(tag, sym("pop-r")) {
        let r = nth(1, rop);
        cons("", (if cm.contains_key(-2) { map_put(cm, r, true) } else { map_del(cm, r) }))
    } else if al_eq(tag, sym("kill-r")) {
        let r = nth(1, rop);
        let keep_f = nth(2, rop);
        if ((!al_truthy(&(keep_f))) && cm.contains_key(r)) {
            cons(concat(nm, "@", pc.to_string(), ": code-pointer arithmetic on r", r.to_string()), cm)
        } else if (al_truthy(&(keep_f)) &&
            (cm.contains_key(-2) || al_truthy(&(xav_fp_imms_have_code_p(imms, vbase, text_end))))) {
            cons("", map_put(cm, r, true))
        } else {
            cons("", map_del(cm, r))
        }
    } else if (al_eq(tag, sym("xchg")) && (cm.len() > 0)) {
        cons(concat(nm, "@", pc.to_string(), ": code-pointer laundered via xchg"), cm)
    } else if (al_eq(tag, sym("kill-all")) || al_eq(tag, sym("direct-call"))) {
        cons("", xav_fp_cptr_keep_mem(map_keys(cm), cm, HashMap::new()))
    } else {
        cons("", cm)
    }
}

/// Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item.
// local
fn xav_fp_cptr_wl(wl: Vec<Val>, insts: Vec<Val>, o2i: HashMap<Val, Val>, csts: Vec<Val>, nm: String, kd_item: Val, vbase: i64, text_end: i64) -> String {
    if wl.is_none() {
        ""
    } else {
        let i = head(wl);
        let rem = tail(wl);
        let cm = al_at(csts, i);
        let ins = al_at(insts, i);
        let sr = xav_fp_cptr_step(nm, kd_item, ins, cm, vbase, text_end);
        if (!(head(sr) == "")) {
            head(sr)
        } else {
            let kd = al_at(ins, 2);
            let tgt = al_at(ins, 3);
            let cm1 = tail(sr);
            let fall = if (al_eq(kd, sym("jmp")) ||
                    al_eq(kd, sym("ret")) ||
                    al_eq(kd, sym("trap")) ||
                    al_eq(kd, sym("ijmp"))) {
                -1
            } else {
                al_wrap((i + 1))
            };
            let ti = if (al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc"))) {
                al_map_get_or(o2i, tgt, -1)
            } else {
                -1
            };
            let r1 = (if (fall >= 0) { xav_fp_cptr_prop(fall, cm1, csts, rem) } else { cons(csts, rem) });
            let r2 = (if (ti >= 0) { xav_fp_cptr_prop(ti, cm1, head(r1), tail(r1)) } else { r1 });
            xav_fp_cptr_wl(tail(r2), insts, o2i, head(r2), nm, kd_item, vbase, text_end)
        }
    }
}

/// Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`.
// local
fn xav_fp_check_code_ptr_arith(nm: String, kd_item: Val, insts: Vec<Val>, o2i: HashMap<Val, Val>, vbase: i64, text_end: i64) -> String {
    let n = insts.len();
    if ((n == 0) || (al_eq(kd_item, sym("stub")) && (!(nm == "xa_init_program")))) {
        ""
    } else {
        let csts = vec![None; (n) as usize];
        let r0 = xav_fp_cptr_prop(0, HashMap::new(), csts, None);
        xav_fp_cptr_wl(tail(r0), insts, o2i, head(r0), nm, kd_item, vbase, text_end)
    }
}

/// Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables.
// local
fn xav_fp_decode_all(iv: Vec<Val>, i: i64, n: i64, elf: String, vbase: i64, text_end: i64, dv: i64, rw_end: i64, det_st: i64, det_en: i64, sse_st: i64, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, dranges: Vec<Val>, air_m: HashMap<Val, Val>, ulbl: HashMap<Val, Val>, iset: HashMap<Val, Val>, insts_v: Vec<Val>, o2i_v: Vec<Val>, edges_v: Vec<Val>, cedges_v: Vec<Val>, ent_m: HashMap<Val, Val>) -> Vec<Val> {
    if (i >= n) {
        vec!["", insts_v, o2i_v, edges_v, cedges_v, ent_m]
    } else {
        let it = al_at(iv, i);
        let nm = al_at(it, 0);
        let kd = al_at(it, 1);
        let st = al_at(it, 2);
        let en = al_at(it, 3);
        let dec_en = (if (st == sse_st) { al_wrap((st + 379)) } else { en });
        let dr = xav_fp_decode_item_loop(elf, al_wrap((st - vbase)), al_wrap((dec_en - vbase)), vbase, 0, HashMap::new(), None);
        if (!(al_at(dr, 0) == "")) {
            vec![al_at(dr, 0), insts_v, o2i_v, edges_v, cedges_v, ent_m]
        } else {
            let ins_v = al_at(dr, 1);
            let o2i = al_at(dr, 2);
            let cr = xav_fp_check_item_insts(ins_v, o2i, 0, ins_v.len(), it, iv, n, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, None, None, None);
            if (!(al_at(cr, 0) == "")) {
                vec![al_at(cr, 0), insts_v, o2i_v, edges_v, cedges_v, ent_m]
            } else {
                let edges = al_at(cr, 1);
                let cedges = al_at(cr, 2);
                let cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end);
                let t3e = (if (cpe == "") { xav_fp_check_t3(nm, kd, al_at(it, 6), edges) } else { cpe });
                let miss_air = (al_eq(kd, sym("user")) && (!(air_m.contains_key(al_at(it, 4)))));
                let t1e = (if (!(t3e == "")) { t3e } else { (if al_truthy(&(miss_air)) { concat(nm, ": user item missing verified AIR-L body: ", (al_at(it, 4)).to_string()) } else { (if al_eq(kd, sym("user")) { xav_fp_check_t1_edges(nm, edges, xav_fp_air_fn_targets(air_m.get(al_at(it, 4)), ulbl)) } else { "" }) }) });
                let t2e = if ((t1e == "") && al_eq(kd, sym("user"))) {
                    xav_fp_check_t2_targets(nm, map_keys(xav_fp_air_explicit_targets(air_m.get(al_at(it, 4)), nm, ulbl, iset, HashMap::new())), xav_fp_callee_set(edges, HashMap::new()))
                } else {
                    ""
                };
                if (!(t1e == "")) {
                    vec![t1e, insts_v, o2i_v, edges_v, cedges_v, ent_m]
                } else if (!(t2e == "")) {
                    vec![t2e, insts_v, o2i_v, edges_v, cedges_v, ent_m]
                } else {
                    xav_fp_decode_all(iv, al_wrap((i + 1)), n, elf, vbase, text_end, dv, rw_end, det_st, det_en, sse_st, g_fma, g_f16, g_s41, g_512, dranges, air_m, ulbl, iset, vec_set(insts_v, i, ins_v), vec_set(o2i_v, i, o2i), vec_set(edges_v, i, edges), vec_set(cedges_v, i, cedges), xav_fp_add_entries(al_at(cr, 3), ent_m))
                }
            }
        }
    }
}

/// Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector).
// local
fn xav_fp_s_entries(scan_s: Vec<Val>, iv: Vec<Val>, niv: i64, det_st: i64, det_en: i64, m: HashMap<Val, Val>) -> Vec<Val> {
    if scan_s.is_none() {
        vec!["", m]
    } else {
        let d = head(scan_s);
        let nm = nth(1, d);
        let va = nth(2, d);
        let it = xav_fp_find_item(iv, 0, niv, va);
        if ((va > det_st) && (va < det_en)) {
            vec!["data word targets interior offset of detector", m]
        } else if ((!it.is_none()) && (!(va == al_at(it, 2)))) {
            xav_fp_s_entries(tail(scan_s), iv, niv, det_st, det_en, map_put(m, nm, cons(va, al_map_get_or(m, nm, None))))
        } else {
            xav_fp_s_entries(tail(scan_s), iv, niv, det_st, det_en, m)
        }
    }
}

/// Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry).
// local
fn xav_fp_run_guards(iv: Vec<Val>, i: i64, n: i64, insts_v: Vec<Val>, o2i_v: Vec<Val>, ent_m: HashMap<Val, Val>, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, call_ok_m: HashMap<Val, Val>, states_v: Vec<Val>, p0: HashMap<Val, Val>) -> Vec<Val> {
    if (i >= n) {
        vec!["", states_v, p0]
    } else {
        let it = al_at(iv, i);
        let nm = al_at(it, 0);
        let ins_v = al_at(insts_v, i);
        let o2i = al_at(o2i_v, i);
        let ni = ins_v.len();
        let sts = vec![None; (ni) as usize];
        let r0 = if (ni > 0) {
            xav_fp_prop_edge(0, vec![0, HashMap::new(), HashMap::new(), 0], sts, None)
        } else {
            cons(sts, None)
        };
        let r1 = xav_fp_seed_entries(nm, al_map_get_or(ent_m, nm, None), o2i, head(r0), tail(r0));
        if (!(al_at(r1, 0) == "")) {
            vec![al_at(r1, 0), states_v, p0]
        } else {
            let sts1 = xav_fp_guard_wl(al_at(r1, 2), ins_v, ni, o2i, al_at(r1, 1), g_fma, g_f16, g_s41, g_512, call_ok_m);
            let hw_avx2 = (if al_eq(al_at(it, 1), sym("stub")) { xav_fp_hw_avx2_stub_p(nm) } else { None });
            let fr = xav_fp_check_item_fpx(ins_v, sts1, 0, ni, nm, None, hw_avx2);
            if (!(al_at(fr, 0) == "")) {
                vec![al_at(fr, 0), states_v, p0]
            } else {
                xav_fp_run_guards(iv, al_wrap((i + 1)), n, insts_v, o2i_v, ent_m, g_fma, g_f16, g_s41, g_512, call_ok_m, vec_set(states_v, i, sts1), if (al_truthy(&(al_at(fr, 1))) && (!al_truthy(&(hw_avx2)))) {
                    map_put(p0, nm, true)
                } else {
                    p0
                })
            }
        }
    }
}

/// Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map.
// local
fn xav_fp_roots_map(rcl: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(rcl)) {
        m
    } else {
        let g = head(rcl);
        xav_fp_roots_map(tail(rcl), (if pairp(g) { xav_fp_put_list(tail(g), m) } else { m }))
    }
}

/// Check that every authoritative root in `xs` is present in `roots-m` and in `iset`.
// local
fn xav_fp_check_auth_roots(xs: Vec<Val>, roots_m: HashMap<Val, Val>, iset: HashMap<Val, Val>, kind: String) -> String {
    if xs.is_none() {
        ""
    } else if (!roots_m.contains_key(head(xs))) {
        concat("rt-air-v1 missing authoritative ", kind, " root: ", head(xs))
    } else if (!iset.contains_key(head(xs))) {
        concat("closure mismatch: authoritative ", kind, " root missing from items: ", head(xs))
    } else {
        xav_fp_check_auth_roots(tail(xs), roots_m, iset, kind)
    }
}

/// Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`.
// local
fn xav_fp_check_roots_all(roots_m: HashMap<Val, Val>, core_r: Vec<Val>, err_r: Vec<Val>, iset: HashMap<Val, Val>) -> String {
    let e1 = xav_fp_check_auth_roots(core_r, roots_m, iset, "core");
    if (!(e1 == "")) {
        e1
    } else {
        let e2 = xav_fp_check_auth_roots(err_r, roots_m, iset, "err");
        if (!(e2 == "")) {
            e2
        } else {
            xav_fp_check_roots_loop(map_keys(roots_m), iset)
        }
    }
}

/// Verify every listed root exists in the tiled image.
// local
fn xav_fp_check_roots_loop(ks: Vec<Val>, iset: HashMap<Val, Val>) -> String {
    if ks.is_none() {
        ""
    } else if iset.contains_key(head(ks)) {
        xav_fp_check_roots_loop(tail(ks), iset)
    } else {
        concat("closure mismatch: root missing from rt-air-v1 items: ", head(ks))
    }
}

/// Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding.
// !caps: (!fs !exec)
pub fn xav_fpre_verify_image_form(elf: String, form0: Val, comp: String, td: String) -> String {
    let lay = xav_elf_image_layout(elf);
    let text_end = al_at(lay, 0);
    let data_off = al_at(lay, 1);
    let data_filesz = al_at(lay, 2);
    let data_memsz = al_at(lay, 3);
    let entry = al_at(lay, 4);
    let vbase = 4194304;
    let dv = al_wrap((vbase + data_off));
    let rw_end = al_wrap((dv + data_memsz));
    if (text_end == 0) {
        "unsupported linked image layout"
    } else if (!(pairp(form0) &&
        (xav_list_len(form0) == 6) &&
        pairp(nth(5, form0)) &&
        al_eq(head(nth(5, form0)), sym("rt-air-v1")))) {
        "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)"
    } else {
        let rtv = tail(nth(5, form0));
        let items_cl = xav_fp_clause(rtv, sym("items"));
        let dargs_cl = xav_fp_clause(rtv, sym("data-args"));
        let iargs_cl = xav_fp_clause(rtv, sym("init-args"));
        let dobjs_cl = xav_fp_clause(rtv, sym("data-objs"));
        let drefs_cl = xav_fp_clause(rtv, sym("drefs"));
        let roots_cl = xav_fp_clause(rtv, sym("roots"));
        let pi = xav_fp_parse_items(items_cl, elf, vbase, text_end, al_wrap((vbase + 192)), HashMap::new(), None);
        if (!(al_at(pi, 0) == "")) {
            al_at(pi, 0)
        } else {
            let iv = al_at(pi, 1);
            let niv = iv.len();
            let start_it = xav_fp_find_item(iv, 0, niv, entry);
            if (start_it.is_none() ||
                (!(al_eq(al_at(start_it, 1), sym("stub")))) ||
                (!(al_at(start_it, 2) == entry))) {
                "ELF e_entry does not match _start stub start"
            } else {
                let sdr = xav_fp_decode_item_loop(elf, al_wrap((al_at(start_it, 2) - vbase)), al_wrap((al_at(start_it, 3) - vbase)), vbase, 0, HashMap::new(), None);
                if (!(al_at(sdr, 0) == "")) {
                    concat("_start decode failed: ", al_at(sdr, 0))
                } else {
                    let det_it = xav_fp_find_det_from_start(al_at(sdr, 1), 0, (al_at(sdr, 1)).len(), iv, niv, elf, vbase);
                    if det_it.is_none() {
                        "missing canonical m4b_detect_cpu_features stub reached from _start"
                    } else {
                        let dr = xav_fp_check_detector(elf, vbase, data_off, dv, data_filesz, data_memsz, iv, niv, det_it);
                        if (!(al_at(dr, 0) == "")) {
                            al_at(dr, 0)
                        } else {
                            xav_fpre_verify_image_body(elf, form0, comp, td, iv, niv, vbase, text_end, data_off, dv, data_filesz, data_memsz, rw_end, det_it, al_at(dr, 1), al_at(dr, 2), al_at(dr, 3), al_at(dr, 4), dargs_cl, iargs_cl, dobjs_cl, drefs_cl, roots_cl)
                        }
                    }
                }
            }
        }
    }
}

/// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
fn xav_fp_mir_max_ngc(insts: Vec<Val>, mx: i64) -> i64 {
    if insts.is_none() {
        mx
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            (head(ins) == 142) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) == -8) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            xav_fp_mir_max_ngc(tail(insts), (if (nth(3, ins) > mx) { nth(3, ins) } else { mx }))
        } else {
            xav_fp_mir_max_ngc(tail(insts), mx)
        }
    }
}

/// Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence.
// local
fn xav_fp_norm_mir_fns(fns: Vec<Val>, o2_p: bool, acc: Vec<Val>) -> Vec<Val> {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fe = head(fns);
        let flen = xav_list_len(fe);
        let ngc0 = nth(1, fe);
        let ngc = if (al_truthy(&(o2_p)) && al_truthy(&(fixnump(ngc0))) && (ngc0 == 0)) {
            xav_fp_mir_max_ngc(nth(4, fe), 0)
        } else {
            ngc0
        };
        let jts = (if (flen >= 6) { nth(5, fe) } else { None });
        let nfe = if (flen >= 7) {
            vec![nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts, nth(6, fe)]
        } else {
            vec![nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts]
        };
        xav_fp_norm_mir_fns(tail(fns), o2_p, cons(nfe, acc))
    }
}

/// Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding.
// local
fn xav_fp_verify_user_ir(form0: Val) -> String {
    let o2_p = (nth(1, form0) == "air-m4b-o2");
    let mir_fns = xav_fp_norm_mir_fns(nth(4, form0), o2_p, None);
    let form5 = vec![head(form0), nth(1, form0), nth(2, form0), nth(3, form0), mir_fns];
    let (ok, msg, _af, _mf, _mi) = xav_verify_air_form_rt(form5, xav_make_rt_tables_image());
    if al_truthy(&(ok)) {
        ""
    } else {
        concat("USER AIR/MIR verification failed: ", msg)
    }
}

/// Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
/// template-backed `rt` item bytes, and re-encoded `user` item bytes.
// local
fn xav_fp_check_grounding_all(elf: String, iv: Vec<Val>, niv: i64, vbase: i64, text_end: i64, data_off: i64, dv: i64, data_filesz: i64, rw_end: i64, g_fma: i64, g_f16: i64, g_sha: i64, dobjs_cl: Val, dm: HashMap<Val, Val>, dranges: Vec<Val>, g: Vec<Val>) -> String {
    let fb_end = al_wrap((dv + data_filesz));
    let rtdsz = nth(1, g);
    let rt_bss_sz = nth(2, g);
    let e1 = xav_fp_check_grounded_dobjs(dobjs_cl, dm, dv, fb_end, rw_end, nth(0, g), rtdsz, rt_bss_sz, nth(3, g), g_fma, g_f16, g_sha);
    let e2 = if (e1 == "") {
        xav_fp_check_rt_fb_bytes(elf, data_off, data_filesz, rtdsz, nth(8, g))
    } else {
        e1
    };
    let e3 = if (e2 == "") {
        xav_fp_check_stub_pin(iv, niv, elf, vbase, text_end, nth(9, g), nth(11, g))
    } else {
        e2
    };
    let e4 = if (e3 == "") {
        xav_fp_check_rt_reenc(iv, 0, niv, elf, vbase, xav_fp_rt_reenc_map(nth(10, g), HashMap::new()), al_wrap((dv + rtdsz)), al_wrap((rw_end - rt_bss_sz)), dranges)
    } else {
        e3
    };
    if (e4 == "") {
        xav_fp_check_user_reenc(iv, 0, niv, elf, vbase, xav_fp_reenc_map(nth(7, g), HashMap::new()))
    } else {
        e4
    }
}

/// Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins.
// local
// !caps: (!fs !exec)
fn xav_fpre_verify_image_body(elf: String, form0: Val, comp: String, td: String, iv: Vec<Val>, niv: i64, vbase: i64, text_end: i64, data_off: i64, dv: i64, data_filesz: i64, data_memsz: i64, rw_end: i64, det_it: Vec<Val>, g_fma: i64, g_f16: i64, g_sha: i64, sse_st: i64, dargs_cl: Val, iargs_cl: Val, dobjs_cl: Val, drefs_cl: Val, roots_cl: Val) -> String {
    let iset = xav_fp_item_name_set(iv, 0, niv, HashMap::new());
    let do_ = xav_fp_parse_data_objs(dobjs_cl, dv, rw_end, dv, iset, HashMap::new(), None);
    let uf = xav_fp_extract_ufns(nth(4, form0), None);
    let ir_err = if ((al_at(do_, 0) == "") && al_truthy(&(head(uf)))) {
        xav_fp_verify_user_ir(form0)
    } else {
        ""
    };
    if (!(al_at(do_, 0) == "")) {
        al_at(do_, 0)
    } else if (!(pairp(dargs_cl) && (xav_list_len(dargs_cl) == 2))) {
        "missing or malformed data-args clause"
    } else if (!(pairp(iargs_cl) && (xav_list_len(iargs_cl) == 7))) {
        "missing or malformed init-args clause"
    } else if (!al_truthy(&(head(uf)))) {
        "malformed or raw-byte USER-MIR function entry"
    } else if (!(ir_err == "")) {
        ir_err
    } else {
        let o2_p = (nth(1, form0) == "air-m4b-o2");
        let cli_main_p = (!(al_truthy(&(xav_fp_has_stub_p(iv, 0, niv, "m4b_run_cli_call")))));
        let rt_items = xav_fp_collect_rt_items(iv, 0, niv, None);
        let gr = xav_fp_run_grounding(comp, td, nth(0, dargs_cl), nth(1, dargs_cl), dv, vbase, xav_fp_collect_lbl_pairs(iv, 0, niv, dobjs_cl, None), tail(uf), rt_items, o2_p, cli_main_p, iargs_cl);
        if (!al_truthy(&(head(gr)))) {
            tail(gr)
        } else {
            let g = tail(gr);
            let gerr = xav_fp_check_grounding_all(elf, iv, niv, vbase, text_end, data_off, dv, data_filesz, rw_end, g_fma, g_f16, g_sha, dobjs_cl, al_at(do_, 1), al_at(do_, 2), g);
            if (!(gerr == "")) {
                gerr
            } else {
                let s41_o = (al_at(do_, 1)).get("rt_has_sse41");
                let a512_o = (al_at(do_, 1)).get("rt_has_avx512vl_dq");
                xav_fpre_verify_image_tail(elf, form0, iv, niv, vbase, text_end, data_off, dv, data_filesz, rw_end, det_it, g_fma, g_f16, (if pairp(s41_o) { head(s41_o) } else { 0 }), (if pairp(a512_o) { head(a512_o) } else { 0 }), sse_st, al_at(do_, 2), drefs_cl, roots_cl, nth(4, g), nth(5, g), xav_fp_put_list(nth(6, g), HashMap::new()))
            }
        }
    }
}

/// Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d).
// local
fn xav_fpre_verify_image_tail(elf: String, form0: Val, iv: Vec<Val>, niv: i64, vbase: i64, text_end: i64, data_off: i64, dv: i64, data_filesz: i64, rw_end: i64, det_it: Vec<Val>, g_fma: i64, g_f16: i64, g_s41: i64, g_512: i64, sse_st: i64, dranges: Vec<Val>, drefs_cl: Val, roots_cl: Val, core_r: Vec<Val>, err_r: Vec<Val>, fpre_m: HashMap<Val, Val>) -> String {
    let sr = xav_fp_scan_s_loop(elf, data_off, dv, 0, (data_filesz & -8), iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, None);
    if (!(al_at(sr, 0) == "")) {
        al_at(sr, 0)
    } else {
        let scan_s = al_at(sr, 1);
        if (!(drefs_cl == scan_s)) {
            "recorded drefs differ from authoritative image data-word scan S"
        } else {
            let det_st = al_at(det_it, 2);
            let det_en = al_at(det_it, 3);
            let se = xav_fp_s_entries(scan_s, iv, niv, det_st, det_en, HashMap::new());
            if (!(al_at(se, 0) == "")) {
                al_at(se, 0)
            } else {
                let air_l = nth(3, form0);
                let air_m = if (pairp(air_l) && pairp(tail(air_l))) {
                    xav_fp_index_air_fns(tail(tail(air_l)), HashMap::new())
                } else {
                    HashMap::new()
                };
                let ulbl = xav_fp_user_lbl_map(iv, 0, niv, HashMap::new());
                let iset = xav_fp_item_name_set(iv, 0, niv, HashMap::new());
                let da = xav_fp_decode_all(iv, 0, niv, elf, vbase, text_end, dv, rw_end, det_st, det_en, sse_st, g_fma, g_f16, g_s41, g_512, dranges, air_m, ulbl, iset, vec![vec![]; (niv) as usize], vec![HashMap::new(); (niv) as usize], vec![None; (niv) as usize], vec![None; (niv) as usize], al_at(se, 1));
                if (!(al_at(da, 0) == "")) {
                    al_at(da, 0)
                } else {
                    let roots_m = xav_fp_roots_map(roots_cl, HashMap::new());
                    let re = if (roots_m.len() == 0) {
                        "rt-air-v1 roots list is empty"
                    } else {
                        xav_fp_check_roots_all(roots_m, core_r, err_r, iset)
                    };
                    if (!(re == "")) {
                        re
                    } else {
                        let call_ok_m = xav_fp_call_ok_map(iv, 0, niv, HashMap::new());
                        let gr = xav_fp_run_guards(iv, 0, niv, al_at(da, 1), al_at(da, 2), al_at(da, 5), g_fma, g_f16, g_s41, g_512, call_ok_m, vec![vec![]; (niv) as usize], HashMap::new());
                        if (!(al_at(gr, 0) == "")) {
                            al_at(gr, 0)
                        } else {
                            let pp = xav_fp_close_pprime(iv, al_at(da, 1), al_at(da, 3), al_at(da, 4), al_at(da, 2), al_at(gr, 1), elf, vbase, al_at(gr, 2), 0, niv, None);
                            xav_fp_check_rules(iv, al_at(da, 3), al_at(da, 4), pp, scan_s, roots_m, fpre_m, 0, niv)
                        }
                    }
                }
            }
        }
    }
}

/// Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS.
// !caps: (!fs !exec !try)
pub fn xav_fpre_verify_image_files(elf_path: String, mir_path: String, comp: String, td: String) -> String {
    let r = xa_try(
        (|| {
            let forms = parse_lisp(read_file(mir_path));
            if (pairp(forms) && tail(forms).is_none()) {
                xav_fpre_verify_image_form(read_file(elf_path), head(forms), comp, td)
            } else {
                "expected exactly one MIR dump form"
            }
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        concat("linked-image verification error: ", (al_at(r, 1)).to_string())
    }
}

/// Encode a list of byte integers into a raw byte string for synthetic decoder unit tests.
// local
fn xav_fp_u_bytes(bs: Vec<Val>, acc: Vec<Val>) -> String {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xav_fp_u_bytes(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Encode 32-bit little-endian relative displacement `tgt - frm-next`.
// local
fn xav_fp_u_rel32(frm_next: i64, tgt: i64) -> String {
    bytes_u32((al_wrap((tgt - frm_next)) & 4294967295))
}

/// Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix).
// local
fn xav_fp_u_rep(b: i64, n: i64, acc: Vec<Val>) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xav_fp_u_rep(b, al_wrap((n - 1)), cons(bytes_byte(b), acc))
    }
}

/// Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
/// (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
// local
fn xav_fp_u_eval(nm: String, kd: Val, raw: String) -> (String, bool) {
    let vbase = 4194304;
    let text_end = 4096;
    let dv = 4198400;
    let rw_end = 4202496;
    let g_fma = 4198464;
    let g_f16 = 4198472;
    let g_s41 = 4198480;
    let g_512 = 4198488;
    let det_st = 4194560;
    let det_en = 4195087;
    let sse_st = 4195100;
    let st = 4195328;
    let en = al_wrap((st + raw.len()));
    let elf = concat(xav_fp_u_rep(0, 1024, None), raw);
    let it = vec![nm, kd, st, en, None, "", None];
    let iv = vec![
        vec!["m4b_detect_cpu_features", sym("stub"), det_st, det_en, None, "", None],
        it,
        vec!["xfn_target", sym("user"), 4196352, 4196416, "target", "", None]
    ];
    let dranges = vec![
        cons(g_fma, al_wrap((g_fma + 8))),
        cons(g_f16, al_wrap((g_f16 + 8))),
        cons(g_s41, al_wrap((g_s41 + 8))),
        cons(g_512, al_wrap((g_512 + 8)))
    ];
    let dr = xav_fp_decode_item_loop(elf, 1024, al_wrap((1024 + raw.len())), vbase, 0, HashMap::new(), None);
    if (!(al_at(dr, 0) == "")) {
        cons(al_at(dr, 0), None)
    } else {
        let ins_v = al_at(dr, 1);
        let o2i = al_at(dr, 2);
        let cr = xav_fp_check_item_insts(ins_v, o2i, 0, ins_v.len(), it, iv, 3, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, None, None, None);
        if (!(al_at(cr, 0) == "")) {
            cons(al_at(cr, 0), None)
        } else {
            let cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end);
            if (!(cpe == "")) {
                cons(cpe, None)
            } else {
                let call_ok_m = xav_fp_call_ok_map(iv, 0, 3, HashMap::new());
                let gr = xav_fp_run_guards(vec![it], 0, 1, vec![ins_v], vec![o2i], HashMap::new(), g_fma, g_f16, g_s41, g_512, call_ok_m, vec![vec![]], HashMap::new());
                if (!(al_at(gr, 0) == "")) {
                    cons(al_at(gr, 0), None)
                } else {
                    cons("", (al_at(gr, 2)).contains_key(nm))
                }
            }
        }
    }
}

/// Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status).
// local
fn xav_fp_u_expect(tag: String, nm: String, kd: Val, raw: String, want: String) -> String {
    let r = xav_fp_u_eval(nm, kd, raw);
    if (want == "GUARDED") {
        if ((head(r) == "") && (!al_truthy(&(tail(r))))) {
            ""
        } else {
            concat("fpre unit ", tag, ": expected guarded FMA, got ", r.to_string())
        }
    } else if (want == "UNGUARDED") {
        if ((head(r) == "") && al_truthy(&(tail(r)))) {
            ""
        } else {
            concat("fpre unit ", tag, ": expected unguarded FMA, got ", head(r))
        }
    } else if ((!(head(r) == "")) && (string_find(head(r), want, 0) >= 0)) {
        ""
    } else {
        concat("fpre unit ", tag, ": expected '", want, "', got '", head(r), "'")
    }
}

/// Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins).
// local
fn xav_fp_u_call_cases(st: i64, g_fma: i64, tgt: i64, fma_ret: String) -> Vec<Val> {
    let ld_r11 = concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_fma));
    let sp_neg = xav_fp_u_bytes(vec![76, 137, 93, 240], None);
    let rl_neg = xav_fp_u_bytes(vec![76, 139, 93, 240, 77, 133, 219, 117, 1, 195], None);
    let sp_pos = xav_fp_u_bytes(vec![76, 137, 93, 16], None);
    let rl_pos = xav_fp_u_bytes(vec![76, 139, 93, 16, 77, 133, 219, 117, 1, 195], None);
    let c_dcall = concat(ld_r11, sp_neg, bytes_byte(232), xav_fp_u_rel32(al_wrap((st + 16)), tgt), rl_neg, fma_ret);
    let c_icall = concat(ld_r11, sp_neg, xav_fp_u_bytes(vec![255, 208], None), rl_neg, fma_ret);
    let c_rspw = concat(ld_r11, sp_neg, xav_fp_u_bytes(vec![72, 131, 196, 16, 232], None), xav_fp_u_rel32(al_wrap((st + 20)), tgt), rl_neg, fma_ret);
    let c_pop = concat(ld_r11, sp_neg, xav_fp_u_bytes(vec![91, 232], None), xav_fp_u_rel32(al_wrap((st + 17)), tgt), rl_neg, fma_ret);
    let c_pos = concat(ld_r11, sp_pos, bytes_byte(232), xav_fp_u_rel32(al_wrap((st + 16)), tgt), rl_pos, fma_ret);
    vec![
        vec!["dcall-spill-ok", "xfn_u", sym("user"), c_dcall, "GUARDED"],
        vec!["icall-kills-spill", "xfn_u", sym("user"), c_icall, "UNGUARDED"],
        vec!["rspw-kills-spill", "xfn_u", sym("user"), c_rspw, "UNGUARDED"],
        vec!["pop-kills-spill", "xfn_u", sym("user"), c_pop, "UNGUARDED"],
        vec!["pos-slot-kills-spill", "xfn_u", sym("user"), c_pos, "UNGUARDED"]
    ]
}

/// Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS.
pub fn xav_fpre_decoder_unit_tests() -> String {
    let st = 4195328;
    let g_fma = 4198464;
    let g_f16 = 4198472;
    let g_s41 = 4198480;
    let g_512 = 4198488;
    let det_st = 4194560;
    let tgt = 4196352;
    let fma_ret = xav_fp_u_bytes(vec![196, 226, 241, 184, 194, 195], None);
    let s41_ret = xav_fp_u_bytes(vec![102, 15, 58, 11, 192, 9, 195], None);
    let vpmullq_ret = xav_fp_u_bytes(vec![98, 242, 245, 40, 64, 194, 195], None);
    let vprolq_ret = xav_fp_u_bytes(vec![98, 241, 253, 40, 114, 201, 7, 195], None);
    let tail_r11 = concat(xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195], None), fma_ret);
    let tail_rbx = concat(xav_fp_u_bytes(vec![72, 133, 219, 117, 1, 195], None), fma_ret);
    let c_ptra = concat(xav_fp_u_bytes(vec![72, 141, 5], None), xav_fp_u_rel32(al_wrap((st + 7)), tgt), xav_fp_u_bytes(vec![72, 131, 192, 40, 255, 224], None));
    let c_deta = concat(xav_fp_u_bytes(vec![72, 141, 5], None), xav_fp_u_rel32(al_wrap((st + 7)), det_st), xav_fp_u_bytes(vec![72, 131, 192, 64, 255, 208, 195], None));
    let c_stk = concat(xav_fp_u_bytes(vec![72, 141, 5], None), xav_fp_u_rel32(al_wrap((st + 7)), tgt), xav_fp_u_bytes(vec![72, 137, 68, 36, 248, 72, 139, 76, 36, 248, 72, 131, 193, 40, 81, 195], None));
    let c_pret = concat(xav_fp_u_bytes(vec![72, 141, 5], None), xav_fp_u_rel32(al_wrap((st + 7)), tgt), xav_fp_u_bytes(vec![80, 89, 72, 131, 193, 40, 81, 195], None));
    let c_dret = concat(xav_fp_u_bytes(vec![72, 141, 5], None), xav_fp_u_rel32(al_wrap((st + 7)), det_st), xav_fp_u_bytes(vec![80, 89, 72, 131, 193, 64, 81, 195], None));
    let c_iret = concat(bytes_byte(104), bytes_u32(tgt), bytes_byte(195));
    let c_fsl = concat(xav_fp_u_bytes(vec![100, 76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 8)), g_fma), tail_r11);
    let c_gsl = concat(xav_fp_u_bytes(vec![101, 76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 8)), g_fma), tail_r11);
    let c_fsc = concat(xav_fp_u_bytes(vec![100, 72, 131, 61], None), xav_fp_u_rel32(al_wrap((st + 9)), g_fma), xav_fp_u_bytes(vec![0, 117, 1, 195], None), fma_ret);
    let c_hb1 = concat(xav_fp_u_bytes(vec![72, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_fma), xav_fp_u_bytes(vec![183, 1], None), tail_rbx);
    let c_hb2 = concat(xav_fp_u_bytes(vec![72, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_fma), xav_fp_u_bytes(vec![128, 199, 1], None), tail_rbx);
    let c_s41_ok = concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_s41), xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195], None), s41_ret);
    let c_s41_bad = concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_f16), xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195], None), s41_ret);
    let c_512_ok = concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_512), xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195, 98, 242, 245, 40, 64, 194], None), vprolq_ret);
    let c_512_bad = concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_fma), xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195], None), vpmullq_ret);
    let cases = vec![
        vec!["ptrarith", "xa_init_program", sym("stub"), c_ptra, "code-pointer arithmetic"],
        vec!["detarith", "xa_init_program", sym("stub"), c_deta, "code-pointer arithmetic"],
        vec!["stk", "xa_init_program", sym("stub"), c_stk, "code-pointer"],
        vec!["pushret", "xa_init_program", sym("stub"), c_pret, "code-pointer pushed to stack"],
        vec!["detret", "xa_init_program", sym("stub"), c_dret, "code-pointer pushed to stack"],
        vec!["immret", "xa_init_program", sym("stub"), c_iret, "code-pointer immediate pushed to stack"],
        vec!["fsload", "xa_init_program", sym("stub"), c_fsl, "forbidden RIP-relative access to guard flag"],
        vec!["gsload", "xa_init_program", sym("stub"), c_gsl, "forbidden RIP-relative access to guard flag"],
        vec!["fscmp", "xa_init_program", sym("stub"), c_fsc, "forbidden RIP-relative access to guard flag"],
        vec!["fma-stub", "xa_init_program", sym("stub"), fma_ret, "contains forbidden FMA/F16C instruction"],
        vec![
            "sse41-stub",
            "xa_init_program",
            sym("stub"),
            s41_ret,
            "contains forbidden FMA/F16C instruction"
        ],
        vec![
            "sse41-roundsd-unguarded",
            "xfn_u",
            sym("user"),
            s41_ret,
            "unguarded SSE4.1 roundsd instruction"
        ],
        vec![
            "sse41-roundsd-wrong-flag",
            "xfn_u",
            sym("user"),
            c_s41_bad,
            "unguarded SSE4.1 roundsd instruction"
        ],
        vec!["sse41-roundsd-guarded", "xfn_u", sym("user"), c_s41_ok, "GUARDED"],
        vec![
            "avx512-stub",
            "xa_init_program",
            sym("stub"),
            vpmullq_ret,
            "contains forbidden FMA/F16C instruction"
        ],
        vec![
            "avx512-vpmullq-unguarded",
            "xfn_u",
            sym("user"),
            vpmullq_ret,
            "unguarded AVX-512 EVEX instruction"
        ],
        vec![
            "avx512-vprolq-unguarded",
            "xfn_u",
            sym("user"),
            vprolq_ret,
            "unguarded AVX-512 EVEX instruction"
        ],
        vec![
            "avx512-vpmullq-wrong-flag",
            "xfn_u",
            sym("user"),
            c_512_bad,
            "unguarded AVX-512 EVEX instruction"
        ],
        vec!["avx512-vpmullq-vprolq-guarded", "xfn_u", sym("user"), c_512_ok, "GUARDED"],
        vec![
            "avx2-vpaddq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes(vec![197, 245, 212, 194, 195], None),
            "UNGUARDED"
        ],
        vec![
            "avx2-vpxor-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes(vec![196, 225, 117, 239, 194, 195], None),
            "UNGUARDED"
        ],
        vec![
            "avx2-vmovdqu-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes(vec![196, 225, 126, 111, 193, 195], None),
            "UNGUARDED"
        ],
        vec![
            "avx2-vpsubq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes(vec![196, 225, 117, 251, 194, 195], None),
            "UNGUARDED"
        ],
        vec![
            "avx-vmovq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes(vec![196, 225, 249, 110, 192, 195], None),
            "UNGUARDED"
        ],
        vec![
            "avx2-vpaddq-guarded",
            "xfn_u",
            sym("user"),
            concat(xav_fp_u_bytes(vec![76, 139, 29], None), xav_fp_u_rel32(al_wrap((st + 7)), g_fma), xav_fp_u_bytes(vec![77, 133, 219, 117, 1, 195, 197, 245, 212, 194, 195], None)),
            "GUARDED"
        ],
        vec!["highbyte", "rt_unit", sym("rt"), c_hb1, "UNGUARDED"],
        vec!["highbyte2", "rt_unit", sym("rt"), c_hb2, "UNGUARDED"]
    ];
    let e1 = xav_fp_u_run_cases(cases);
    if (e1 == "") {
        xav_fp_u_run_cases(xav_fp_u_call_cases(st, g_fma, tgt, fma_ret))
    } else {
        e1
    }
}

/// Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message.
// local
fn xav_fp_u_run_cases(cs: Vec<Val>) -> String {
    if cs.is_none() {
        ""
    } else {
        let c = head(cs);
        let e = xav_fp_u_expect(nth(0, c), nth(1, c), nth(2, c), nth(3, c), nth(4, c));
        if (e == "") {
            xav_fp_u_run_cases(tail(cs))
        } else {
            e
        }
    }
}

