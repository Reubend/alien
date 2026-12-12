// [Alien pure view (rust) | 46 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
/// little-endian below).
pub fn xa_be_leaf_gm_nops(n: Val) -> Val {
    xa_dwc_bytes(xa_be_leaf_gm_unpack(reverse(xa_push_nops_raw(n, None)), None))
}

/// Reversed byte list of packed fill entries pks pushed onto acc.
pub fn xa_be_leaf_gm_unpack(pks: Val, acc: Val) -> Val {
    if pks.is_none() {
        acc
    } else {
        xa_be_leaf_gm_unpack(tail(pks), xa_be_leaf_gm_unpack1((head(pks) & 72057594037927935), (head(pks) >> 56), acc))
    }
}

/// Push the low cnt bytes of v (little-endian) onto reversed acc.
pub fn xa_be_leaf_gm_unpack1(v: Val, cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        xa_be_leaf_gm_unpack1((v >> 8), al_wrap((cnt - 1)), cons((v & 255), acc))
    }
}

/// Round p up to a multiple of a.
pub fn xa_be_leaf_gm_up(p: Val, a: Val) -> Val {
    al_wrap((al_div(al_wrap((p + al_wrap((a - 1)))), a) * a))
}

/// True when bytes [p, b) of text are all zero.
pub fn xa_be_leaf_gm_zeros_p(text: Val, p: Val, b: Val) -> Val {
    if (p >= b) {
        true
    } else if (al_at(text, p) == 0) {
        xa_be_leaf_gm_zeros_p(text, al_wrap((p + 1)), b)
    } else {
        None
    }
}

/// True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
/// `align8` zero bytes. A zero-length gap is fill.
pub fn xa_be_leaf_gm_x64_fill_p(text: Val, p: Val, b: Val) -> Val {
    if (p == b) {
        true
    } else {
        if (((xa_be_leaf_gm_up(p, 16) == b) || (xa_be_leaf_gm_up(p, 32) == b)) &&
                ((&text[p..b] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == xa_be_leaf_gm_nops(al_wrap((b - p))))) {
            true
        } else {
            (if (xa_be_leaf_gm_up(p, 8) == b) { xa_be_leaf_gm_zeros_p(text, p, b) } else { None })
        }
    }
}

/// Little-endian u32 of text at p.
pub fn xa_be_leaf_gm_w(text: Val, p: Val) -> Val {
    xa_be_leaf_md_rd(text, p, 4)
}

/// True when words [p, b) are all `nop` (0xd503201f).
pub fn xa_be_leaf_gm_nopw_p(text: Val, p: Val, b: Val) -> Val {
    if (p >= b) {
        true
    } else if (xa_be_leaf_gm_w(text, p) == 3573751839) {
        xa_be_leaf_gm_nopw_p(text, al_wrap((p + 4)), b)
    } else {
        None
    }
}

/// True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
/// `align8` / `align16` zero words. A zero-length gap is fill.
pub fn xa_be_leaf_gm_a64_fill_p(text: Val, p: Val, b: Val) -> Val {
    if (p == b) {
        true
    } else {
        al_or(
            (if (xa_be_leaf_gm_up(p, 32) == b) { xa_be_leaf_gm_nopw_p(text, p, b) } else { None }),
            || if ((xa_be_leaf_gm_up(p, 8) == b) || (xa_be_leaf_gm_up(p, 16) == b)) {
                xa_be_leaf_gm_zeros_p(text, p, b)
            } else {
                None
            }
        )
    }
}

/// Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
/// exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
pub fn xa_be_leaf_gm_bounds(text: Val, isa: Val, p: Val, b: Val, acc: Val) -> Val {
    if (p == b) {
        reverse(cons(p, acc))
    } else if (p > b) {
        None
    } else if (isa == "x86-64") {
        let n = xa_dwc_pk_len(xa_dwc_decode(text, p, b));
        if (n <= 0) {
            None
        } else {
            xa_be_leaf_gm_bounds(text, isa, al_wrap((p + n)), b, cons(p, acc))
        }
    } else {
        xa_be_leaf_gm_bounds(text, isa, al_wrap((p + 4)), b, cons(p, acc))
    }
}

/// End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
/// exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
pub fn xa_be_leaf_gm_end(text: Val, isa: Val, start: Val, b: Val) -> Val {
    if ((start < 0) || (start > b) || (b > text.len())) {
        -1
    } else {
        xa_be_leaf_gm_first_fill(text, isa, xa_be_leaf_gm_bounds(text, isa, start, b, None), b)
    }
}

pub fn xa_be_leaf_gm_first_fill(text: Val, isa: Val, bs: Val, b: Val) -> Val {
    if bs.is_none() {
        -1
    } else if al_truthy(&(if (isa == "x86-64") {
        xa_be_leaf_gm_x64_fill_p(text, head(bs), b)
    } else {
        xa_be_leaf_gm_a64_fill_p(text, head(bs), b)
    })) {
        head(bs)
    } else {
        xa_be_leaf_gm_first_fill(text, isa, tail(bs), b)
    }
}

/// Offset of the global text symbol named nm, or -1.
pub fn xa_be_leaf_gm_goff(globals: Val, nm: Val) -> Val {
    xa_be_leaf_md_off(globals, nm)
}

/// Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
/// bailout label, else 1.
pub fn xa_be_leaf_gm_tier(bodies: Val, c_sym: Val, isa: Val) -> Val {
    let b = xa_be_leaf_gm_body(bodies, c_sym);
    if b.is_none() {
        0
    } else if al_truthy(&(xa_be_leaf_md_has_lbl_p(tail(b), isa, xa_be_leaf_bail_lbl(c_sym)))) {
        2
    } else {
        1
    }
}

/// The `(c-sym . insts)` entry of bodies for c-sym, or nil.
pub fn xa_be_leaf_gm_body(bodies: Val, c_sym: Val) -> Val {
    if bodies.is_none() {
        None
    } else if (head(head(bodies)) == c_sym) {
        head(bodies)
    } else {
        xa_be_leaf_gm_body(tail(bodies), c_sym)
    }
}

/// One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
/// cannot be derived exactly (the gate then reports the missing record).
pub fn xa_be_leaf_gm_record(c_sym: Val, tier: Val, defs: Val, globals: Val, text: Val, isa: Val) -> Val {
    let tsz = text.len();
    let c_off = xa_be_leaf_gm_goff(globals, c_sym);
    let f_off = (if (tier > 0) { xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym)) } else { 0 });
    let s_off = (if (tier > 0) { xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym)) } else { 0 });
    if (c_off < 0) {
        None
    } else if (tier == 0) {
        let ce = xa_be_leaf_gm_end(text, isa, c_off, xa_be_leaf_md_next(defs, c_off, tsz));
        if (ce <= c_off) {
            None
        } else {
            vec![c_sym, 0, c_off, al_wrap((ce - c_off)), 0, 0, 0, 0]
        }
    } else if ((f_off <= c_off) || (s_off <= f_off)) {
        None
    } else {
        let ce = xa_be_leaf_gm_end(text, isa, c_off, f_off);
        let fe = xa_be_leaf_gm_end(text, isa, f_off, s_off);
        let se = xa_be_leaf_gm_end(text, isa, s_off, xa_be_leaf_md_next(defs, s_off, tsz));
        if ((ce <= c_off) ||
            (fe <= f_off) ||
            (se <= s_off) ||
            (!(xa_be_leaf_md_next(defs, c_off, tsz) == f_off)) ||
            (!(xa_be_leaf_md_next(defs, f_off, tsz) == s_off))) {
            None
        } else {
            vec![
                c_sym,
                tier,
                c_off,
                al_wrap((ce - c_off)),
                f_off,
                al_wrap((fe - f_off)),
                s_off,
                al_wrap((se - s_off))
            ]
        }
    }
}

/// Records of every export of exps (nil records dropped), sorted by c_off.
pub fn xa_be_leaf_gm_records(exps: Val, bodies: Val, defs: Val, globals: Val, text: Val, isa: Val, acc: Val) -> Val {
    if exps.is_none() {
        xa_be_leaf_gm_sort(acc)
    } else {
        let c = head(exps);
        let r = xa_be_leaf_gm_record(c, xa_be_leaf_gm_tier(bodies, c, isa), defs, globals, text, isa);
        xa_be_leaf_gm_records(tail(exps), bodies, defs, globals, text, isa, (if r.is_none() { acc } else { cons(r, acc) }))
    }
}

/// Insertion sort of records by c_off.
pub fn xa_be_leaf_gm_sort(rs: Val) -> Val {
    xa_be_leaf_gm_sort_loop(rs, None)
}

pub fn xa_be_leaf_gm_sort_loop(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_gm_sort_loop(tail(rs), xa_be_leaf_gm_ins(head(rs), acc, None))
    }
}

pub fn xa_be_leaf_gm_ins(r: Val, xs: Val, pre: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(pre, vec![r])
    } else if (r[2] <= head(xs)[2]) {
        xa_rev_prepend(pre, cons(r, xs))
    } else {
        xa_be_leaf_gm_ins(r, tail(xs), cons(head(xs), pre))
    }
}

/// Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed).
pub fn xa_be_leaf_gm_exports(gdefs: Val, lib_p: Val, lib_pfx: Val) -> Val {
    if (!al_truthy(&(lib_p))) {
        None
    } else {
        xa_be_leaf_gm_minus(gdefs, xa_ffi_lifecycle_names(lib_pfx), None)
    }
}

pub fn xa_be_leaf_gm_minus(xs: Val, drop: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_leaf_gm_in_p(head(xs), drop))) {
        xa_be_leaf_gm_minus(tail(xs), drop, acc)
    } else {
        xa_be_leaf_gm_minus(tail(xs), drop, cons(head(xs), acc))
    }
}

/// True when string x equals some element of xs.
pub fn xa_be_leaf_gm_in_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_be_leaf_gm_in_p(x, tail(xs))
    }
}

/// Encode records as the section payload: header, 40-byte records, string table (exact size, no padding).
pub fn xa_be_leaf_gm_encode(recs: Val) -> Val {
    let __th_1 = xa_be_leaf_md_u(xa_list_len(recs), 4, xa_be_leaf_md_u(1, 4, xa_be_leaf_md_str("ALNLEAF1", 0, None)));
    let __th_2 = xa_be_leaf_gm_enc_recs(recs, 0, __th_1);
    let __th_3 = xa_be_leaf_gm_enc_strs(recs, __th_2);
    xa_dwc_bytes(__th_3)
}

pub fn xa_be_leaf_gm_enc_recs(rs: Val, noff: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let r = head(rs);
        xa_be_leaf_gm_enc_recs(tail(rs), al_wrap((noff + al_wrap((r[0].len() + 1)))), {
            let __th_1 = acc;
            let __th_2 = xa_be_leaf_md_u(noff, 4, __th_1);
            let __th_3 = xa_be_leaf_md_u(r[1], 4, __th_2);
            let __th_4 = xa_be_leaf_md_u(1, 4, __th_3);
            let __th_5 = xa_be_leaf_md_u(0, 4, __th_4);
            let __th_6 = xa_be_leaf_md_u(r[2], 4, __th_5);
            let __th_7 = xa_be_leaf_md_u(r[3], 4, __th_6);
            let __th_8 = xa_be_leaf_md_u(r[4], 4, __th_7);
            let __th_9 = xa_be_leaf_md_u(r[5], 4, __th_8);
            let __th_10 = xa_be_leaf_md_u(r[6], 4, __th_9);
            xa_be_leaf_md_u(r[7], 4, __th_10)
        })
    }
}

pub fn xa_be_leaf_gm_enc_strs(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_gm_enc_strs(tail(rs), cons(0, xa_be_leaf_md_str(head(rs)[0], 0, acc)))
    }
}

/// NUL-terminated string of s at p (stopping at lim), or nil when unterminated.
pub fn xa_be_leaf_gm_cstr(s: Val, p: Val, lim: Val) -> Val {
    let e = xa_be_leaf_gm_nul(s, p, lim);
    if (e < 0) {
        None
    } else {
        (&s[p..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

pub fn xa_be_leaf_gm_nul(s: Val, p: Val, lim: Val) -> Val {
    if (p >= lim) {
        -1
    } else if (al_at(s, p) == 0) {
        p
    } else {
        xa_be_leaf_gm_nul(s, al_wrap((p + 1)), lim)
    }
}

/// Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
/// when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
/// in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
pub fn xa_be_leaf_gm_decode(s: Val) -> Val {
    if ((!stringp(s)) ||
        (s.len() < 16) ||
        (!((&s[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ALNLEAF1")) ||
        (!(xa_be_leaf_md_rd(s, 8, 4) == 1))) {
        None
    } else {
        let n = xa_be_leaf_md_rd(s, 12, 4);
        let sb = al_wrap((16 + al_wrap((40 * n))));
        let sz = s.len();
        if ((sb > sz) ||
            ((n > 0) && ((sb == sz) || (!(al_at(s, al_wrap((sz - 1))) == 0)))) ||
            ((n == 0) && (!(sb == sz)))) {
            None
        } else {
            let rs = xa_be_leaf_gm_dec_recs(s, 16, n, sb, sz, None);
            if ((!(al_eq(rs, sym("bad")))) && al_truthy(&(xa_be_leaf_gm_shape_ok_p(rs, -1, None)))) {
                rs
            } else {
                None
            }
        }
    }
}

pub fn xa_be_leaf_gm_dec_recs(s: Val, p: Val, k: Val, sb: Val, sz: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(acc)
    } else {
        let no = xa_be_leaf_gm_f(s, p, 0);
        let nm = (if (al_wrap((sb + no)) < sz) { xa_be_leaf_gm_cstr(s, al_wrap((sb + no)), sz) } else { None });
        if (nm.is_none() ||
            (nm.len() == 0) ||
            (!(xa_be_leaf_gm_f(s, p, 2) == 1)) ||
            (!(xa_be_leaf_gm_f(s, p, 3) == 0))) {
            sym("bad")
        } else {
            xa_be_leaf_gm_dec_recs(s, al_wrap((p + 40)), al_wrap((k - 1)), sb, sz, cons(
                vec![
                    nm,
                    xa_be_leaf_gm_f(s, p, 1),
                    1,
                    xa_be_leaf_gm_f(s, p, 4),
                    xa_be_leaf_gm_f(s, p, 5),
                    xa_be_leaf_gm_f(s, p, 6),
                    xa_be_leaf_gm_f(s, p, 7),
                    xa_be_leaf_gm_f(s, p, 8),
                    xa_be_leaf_gm_f(s, p, 9)
                ],
                acc
            ))
        }
    }
}

/// Field i (u32) of the 40-byte record at p.
pub fn xa_be_leaf_gm_f(s: Val, p: Val, i: Val) -> Val {
    xa_be_leaf_md_rd(s, al_wrap((p + al_wrap((4 * i)))), 4)
}

/// True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
/// unique names (prev-end the end of the previous record's last range, names the names seen).
pub fn xa_be_leaf_gm_shape_ok_p(rs: Val, prev_end: Val, names: Val) -> Val {
    if rs.is_none() {
        true
    } else {
        let r = head(rs);
        let tier = r[1];
        let c0 = r[3];
        let cl = r[4];
        let f0 = r[5];
        let fl = r[6];
        let s0 = r[7];
        let sl = r[8];
        let ok = (if (tier == 0) { ((cl > 0) && ((f0 == 0) && ((fl == 0) && ((s0 == 0) && (sl == 0))))) } else { (if ((tier == 1) || (tier == 2)) { (
            (cl > 0) &&
            ((fl > 0) && ((sl > 0) && ((al_wrap((c0 + cl)) <= f0) && (al_wrap((f0 + fl)) <= s0))))
        ) } else { None }) });
        let end = (if (tier == 0) { al_wrap((c0 + cl)) } else { al_wrap((s0 + sl)) });
        if al_truthy(&(ok)) {
            if (c0 >= prev_end) {
                if (!(al_truthy(&(xa_be_leaf_gm_in_p(r[0], names))))) {
                    xa_be_leaf_gm_shape_ok_p(tail(rs), end, cons(r[0], names))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
/// libraries without `export-c` stay byte-identical).
pub fn xa_be_leaf_gm_payload(bundle: Val, code: Val, isa: Val, exps: Val) -> Val {
    if exps.is_none() {
        None
    } else {
        let locals = xa_obj_b_locals(bundle);
        let globals = xa_obj_b_globals(bundle);
        let text = xa_obj_elf_payload_str(xa_obj_b_text(bundle));
        let bodies = xa_be_leaf_md_bodies(code, isa, None);
        xa_be_leaf_gm_encode(xa_be_leaf_gm_records(exps, bodies, xa_append_fast(locals, globals), globals, text, isa, None))
    }
}

/// The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil.
pub fn xa_obj_b_leaf_unw(b: Val) -> Val {
    if (xa_list_len(b) > 17) {
        let m = nth(17, b);
        if (stringp(m) && (m.len() > 0)) {
            m
        } else {
            None
        }
    } else {
        None
    }
}

/// Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw.
pub fn xa_be_leaf_gm_set(b: Val, gate: Val, unw: Val) -> Val {
    let n = xa_list_len(b);
    xa_be_leaf_md_set_nth(
        xa_be_leaf_md_set_nth(
            (if (n < 18) { xa_append_fast(b, xa_be_leaf_gm_nils(al_wrap((18 - n)), None)) } else { b }),
            16,
            gate,
            0,
            None
        ),
        17,
        unw,
        0,
        None
    )
}

pub fn xa_be_leaf_gm_nils(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_leaf_gm_nils(al_wrap((k - 1)), cons(None, acc))
    }
}

/// Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
/// the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
pub fn xa_obj_leaf_twin_td(td: Val, opts: Val) -> Val {
    let m = opts.get("leaf-twin");
    let k = (if al_truthy(&(opts.get("leaf-test-short-catch"))) { vec![sym("short-catch")] } else { None });
    if (m.is_none() && k.is_none()) {
        td
    } else if ((!m.is_none()) && (!al_truthy(&(xa_tgt_apple_p(td))))) {
        panic!("{}", "--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target");
    } else if (xa_list_len(td) >= 9) {
        xa_append_fast(td, cons(m, k))
    } else {
        xa_append_fast(td, cons(None, cons(m, k)))
    }
}

/// True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
/// never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
/// `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
pub fn xa_obj_leaf_short_catch_p(td: Val) -> Val {
    (pairp(td) && ((xa_list_len(td) > 10) && al_eq(nth(10, td), sym("short-catch"))))
}

/// Twin mode of a target descriptor ('elf, 'manifest, or nil).
pub fn xa_obj_leaf_twin_mode(td: Val) -> Val {
    if (pairp(td) && (xa_list_len(td) > 9)) {
        nth(9, td)
    } else {
        None
    }
}

/// The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text.
pub fn xa_obj_leaf_apple_emit(pb: Val, td: Val) -> Val {
    let m = xa_obj_leaf_twin_mode(td);
    if al_eq(m, sym("elf")) {
        xa_obj_elf_emit(pb)
    } else if al_eq(m, sym("manifest")) {
        xa_obj_leaf_manifest(pb)
    } else {
        xa_obj_macho_emit(pb)
    }
}

/// True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged.
pub fn xa_obj_leaf_twin_bytes_p(b: Val) -> Val {
    (
        stringp(b) &&
        (
            (b.len() >= 4) &&
            (
                ((&b[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == xa_dwc_bytes(vec![70, 76, 69, 127])) ||
                ((&b[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "(ali")
            )
        )
    )
}

/// Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
/// symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
pub fn xa_obj_leaf_manifest(b: Val) -> Val {
    bytes_concat(
        vec![
            "(alien-leaf-manifest 1\n (locals",
            xa_obj_leaf_mf_syms(xa_obj_b_locals(b), None),
            ")\n (globals",
            xa_obj_leaf_mf_syms(xa_obj_b_globals(b), None),
            ")\n (exts",
            xa_obj_leaf_mf_strs(xa_obj_b_exts(b), None),
            ")\n (trelocs",
            xa_obj_leaf_mf_rels(xa_obj_b_trelocs(b), None),
            "))\n"
        ]
    )
}

pub fn xa_obj_leaf_mf_q(s: Val) -> Val {
    concat("\"", s.to_string(), "\"")
}

pub fn xa_obj_leaf_mf_syms(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = head(ss);
        xa_obj_leaf_mf_syms(tail(ss), cons(
            concat("\n  (", xa_obj_leaf_mf_q(xa_obj_sym_name(s)), " ", xa_obj_sym_sec(s).to_string(), " ", xa_obj_sym_off(s).to_string(), " ", {
                let k = xa_obj_sym_kind(s);
                if k.is_none() {
                    "none"
                } else {
                    k.to_string()
                }
            }, ")"),
            acc
        ))
    }
}

pub fn xa_obj_leaf_mf_strs(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_obj_leaf_mf_strs(tail(ss), cons(concat(" ", xa_obj_leaf_mf_q(head(ss))), acc))
    }
}

pub fn xa_obj_leaf_mf_rels(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let r = head(rs);
        xa_obj_leaf_mf_rels(tail(rs), cons(
            concat("\n  (", xa_obj_tr_off(r).to_string(), " ", xa_obj_tr_kind(r).to_string(), " ", xa_obj_tr_skind(r).to_string(), " ", xa_obj_leaf_mf_q(xa_obj_lbl_name(xa_obj_tr_sname(r))), " ", xa_obj_tr_addend(r).to_string(), ")"),
            acc
        ))
    }
}

