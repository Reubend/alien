// [Alien pure view (rust) | 173 fns, 0 structs | 0 effectful]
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

/// Symbol or string name of evidence head `x` ("" for anything else).
// local
fn xav_a64_csp_head(x: Val) -> String {
    if pairp(x) {
        let h = head(x);
        if (symbolp(h) || stringp(h)) {
            h.to_string()
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Name of an atom (symbol or string), else "".
// local
fn xav_a64_csp_atom(x: Val) -> String {
    if (symbolp(x) || stringp(x)) {
        x.to_string()
    } else {
        ""
    }
}

/// The unique `(csp-v1 ...)` section of evidence sections `secs`, or a diagnostic string (unknown or duplicate section).
// local
fn xav_a64_csp_find_sec(secs: Val, found: Val) -> Val {
    if secs.is_none() {
        if found.is_none() {
            "evidence lacks its (csp-v1 ...) section"
        } else {
            found
        }
    } else if (!pairp(secs)) {
        "malformed evidence section list"
    } else if (xav_a64_csp_head(head(secs)) == "csp-v1") {
        if found.is_none() {
            xav_a64_csp_find_sec(tail(secs), head(secs))
        } else {
            "duplicate (csp-v1 ...) evidence section"
        }
    } else if al_truthy(&({
        let h = xav_a64_csp_head(head(secs));
        ((h == "tier2-v1") || ((h == "air-fn") || (h == "rodata")))
    })) {
        xav_a64_csp_find_sec(tail(secs), found)
    } else {
        concat("unknown evidence section: ", xav_a64_csp_head(head(secs)))
    }
}

/// Canonical path name of an imap / def / origin path form: "main", "fast", "slow", "rt-cold", "dup" (`(dup K)`, the
/// K-th duplicate of an instruction's hot code a pass copied, K >= 1) or "pro" (`(pro)`, a shrink-wrapped frame push
/// between a prefix and the body), else "".
// local
fn xav_a64_csp_path(p: Val) -> String {
    let s = (if pairp(p) { xav_a64_csp_head(p) } else { xav_a64_csp_atom(p) });
    if (pairp(p) && (s == "rt-cold") && (xav_list_len(p) == 2) && al_truthy(&(fixnump(nth(1, p))))) {
        "rt-cold"
    } else if (pairp(p) &&
        (s == "dup") &&
        (xav_list_len(p) == 2) &&
        al_truthy(&(fixnump(nth(1, p)))) &&
        (nth(1, p) >= 1)) {
        "dup"
    } else if (pairp(p) && (s == "pro") && tail(p).is_none()) {
        "pro"
    } else if pairp(p) {
        ""
    } else if ((s == "main") || (s == "fast") || (s == "slow")) {
        s
    } else {
        ""
    }
}

/// Diagnostic for a malformed `(BLK IDX PATH START END)` imap entry list, or nil.
// local
fn xav_a64_csp_imap_shape_err(es: Val) -> Option<String> {
    if es.is_none() {
        None
    } else if (!pairp(es)) {
        "malformed (imap ...) section"
    } else if al_truthy(&({
        let e = head(es);
        (!(pairp(e) &&
            (xav_list_len(e) == 5) &&
            al_truthy(&(fixnump(nth(0, e)))) &&
            al_truthy(&(fixnump(nth(1, e)))) &&
            (!(xav_a64_csp_path(nth(2, e)) == "")) &&
            al_truthy(&(fixnump(nth(3, e)))) &&
            al_truthy(&(fixnump(nth(4, e))))))
    })) {
        concat("malformed imap range: ", head(es).to_string())
    } else {
        xav_a64_csp_imap_shape_err(tail(es))
    }
}

/// True when `as` is a non-empty list of `(PATH MACH-IDX RES-POS)` anchors.
// local
fn xav_a64_csp_anchors_p(as_: Val) -> bool {
    if pairp(as_) {
        xav_list_fold(
            (|ok: bool, a| -> bool {
                if al_truthy(&(ok)) {
                    if pairp(a) {
                        if al_truthy(&(if ((xav_list_len(a) == 3) && (!(xav_a64_csp_path(nth(0, a)) == ""))) {
                                true
                            } else {
                                if (xav_list_len(a) == 4) {
                                    (if al_truthy(&(xav_a64_csp_dup_anchor_p(a))) { stringp(nth(3, a)) } else { None })
                                } else {
                                    None
                                }
                            })) {
                            (if al_truthy(&(fixnump(nth(1, a)))) { fixnump(nth(2, a)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }),
            true,
            as_
        )
    } else {
        None
    }
}

/// True for a duplicate-range anchor `(dup J POS LOC)` (the value computed again by a copy of its position's code, in
/// register LOC of its own).
// local
fn xav_a64_csp_dup_anchor_p(a: Val) -> bool {
    (pairp(a) && ((xav_list_len(a) == 4) && (xav_a64_csp_atom(nth(0, a)) == "dup")))
}

/// Location of anchor `a` of a def record of location `loc`: its own for a duplicate-range anchor.
// local
fn xav_a64_csp_anchor_loc(a: Vec<Val>, loc: String) -> String {
    if al_truthy(&(xav_a64_csp_dup_anchor_p(a))) {
        nth(3, a)
    } else {
        loc
    }
}

/// Diagnostic for a malformed `(VID ((PATH J RES) | (dup J RES LOC) ...) LOC)` def list, or nil.
// local
fn xav_a64_csp_def_shape_err(ds: Val) -> Option<String> {
    if ds.is_none() {
        None
    } else if (!pairp(ds)) {
        "malformed (def ...) section"
    } else if al_truthy(&({
        let d = head(ds);
        (!(pairp(d) &&
            (xav_list_len(d) == 3) &&
            stringp(nth(0, d)) &&
            al_truthy(&(xav_a64_csp_anchors_p(nth(1, d)))) &&
            stringp(nth(2, d))))
    })) {
        concat("malformed def record: ", head(ds).to_string())
    } else {
        xav_a64_csp_def_shape_err(tail(ds))
    }
}

/// Diagnostic for a malformed `(IDX ORIGIN SP)` call record list, or nil.
// local
fn xav_a64_csp_calls_shape_err(recs: Val) -> Option<String> {
    if recs.is_none() {
        None
    } else if (!pairp(recs)) {
        "malformed (calls ...) section"
    } else if al_truthy(&({
        let r = head(recs);
        (!(pairp(r) &&
            (xav_list_len(r) == 3) &&
            al_truthy(&(fixnump(nth(0, r)))) &&
            pairp(nth(1, r)) &&
            al_truthy(&(fixnump(nth(2, r))))))
    })) {
        concat("malformed call record: ", head(recs).to_string())
    } else {
        xav_a64_csp_calls_shape_err(tail(recs))
    }
}

/// Diagnostic for a malformed `(site IDX (plan (REG CLASS OFF) ...))` record list, or nil (an empty plan is legal: a
/// converted call with nothing live in caller-saved registers).
// local
fn xav_a64_csp_sites_shape_err(sites: Val) -> Option<String> {
    if sites.is_none() {
        None
    } else if (!pairp(sites)) {
        "malformed site list"
    } else if al_truthy(&({
        let s = head(sites);
        (!((xav_a64_csp_head(s) == "site") &&
            (xav_list_len(s) == 3) &&
            al_truthy(&(fixnump(nth(1, s)))) &&
            (xav_a64_csp_head(nth(2, s)) == "plan") &&
            al_truthy(&(xav_a64_csp_plan_shape_p(tail(nth(2, s)))))))
    })) {
        concat("malformed site record: ", head(sites).to_string())
    } else {
        xav_a64_csp_sites_shape_err(tail(sites))
    }
}

/// True when every plan entry is `("xN"|"dN" val|raw|fp OFF)`.
// local
fn xav_a64_csp_plan_shape_p(ents: Val) -> bool {
    if ents.is_none() {
        true
    } else if (!pairp(ents)) {
        None
    } else if al_truthy(&({
        let e = head(ents);
        if pairp(e) {
            if (xav_list_len(e) == 3) {
                if stringp(nth(0, e)) {
                    if al_truthy(&(fixnump(nth(2, e)))) {
                        {
                            let c = xav_a64_csp_atom(nth(1, e));
                            ((c == "val") || ((c == "raw") || (c == "fp")))
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xav_a64_csp_plan_shape_p(tail(ents))
    } else {
        None
    }
}

/// `xs` without its first `k` elements.
// local
fn xav_a64_csp_drop(xs: Val, k: i64) -> Val {
    if ((k <= 0) || (!pairp(xs))) {
        xs
    } else {
        xav_a64_csp_drop(tail(xs), al_wrap((k - 1)))
    }
}

/// True for an instruction that ends a straight-line run: a label, branch, call, return or trap.
// local
fn xav_a64_csp_cut_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// True for a branch or return that ends a machine basic block (calls do not).
// local
fn xav_a64_csp_br_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// True for an unconditional transfer (no fallthrough successor).
// local
fn xav_a64_csp_uncond_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Branch target label of `ins` (the last label-like operand of a branch), or nil.
// local
fn xav_a64_csp_br_tgt(ins: Vec<Val>) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
        xav_i1(ins)
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
        xav_i2(ins)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
        xav_i3(ins)
    } else {
        None
    }
}

/// Verifier noreturn routine set (`bl` of one is followed by `brk #0`): every `rt_err_*` except returning `rt_err_i64_msg`,
/// plus the bounds, divide, stack, fuel, capability and out-of-memory traps.
pub fn xav_a64_csp_noreturn_p(lbl: Val) -> bool {
    if stringp(lbl) {
        if (!(lbl == "rt_err_i64_msg")) {
            al_or(
                xav_str_starts_with_p(lbl, "rt_err_"),
                || (
                    (lbl == "rt_prim_oob") ||
                    (
                        (lbl == "rt_prim_oob_val") ||
                        (
                            (lbl == "rt_div_zero") ||
                            (
                                (lbl == "rt_sb_stack_err") ||
                                (
                                    (lbl == "rt_sandbox_fuel_err") ||
                                    ((lbl == "rt_sb_cap_err") || ((lbl == "rt_gc_oom") || (lbl == "rt_fatal_str")))
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// GPR read mask of `ins`: value sources plus the base (and index) register of every memory access.
// local
fn xav_a64_csp_gpr_reads(ins: Vec<Val>) -> i64 {
    let base = {
        let __xar_case_k = head(ins);
        if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") {
            xav_i2(ins)
        } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-pre") {
            xav_i3(ins)
        } else {
            -1
        }
    };
    let dyn_ = xav_a64_dyn_index(ins);
    ((xav_a64_gpr_val_read_mask(ins) | (if (al_truthy(&(fixnump(base))) && (base >= 0) && (base < 31)) { xav_bit(base) } else { 0 })) | if (al_truthy(&(fixnump(dyn_))) && (dyn_ >= 0) && (dyn_ < 31) && (!(dyn_ == base))) {
        xav_bit(dyn_)
    } else {
        0
    })
}

/// FP/SIMD read mask of `ins`: compute sources plus the stored registers of FP and Q stores.
// local
fn xav_a64_csp_fp_reads(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("str-rd") {
        xav_a64_vbit(xav_i1(ins))
    } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)))
    } else {
        xav_a64_fp_src_mask(ins)
    }
}

/// `(base . (lo . hi))` of a store to `[base + off]` (single, pair, partial or FP), or nil.
// local
fn xav_a64_csp_store_span(ins: Vec<Val>) -> Val {
    let (is_st, base, lo, hi) = xav_a64_store_span(ins);
    if (al_truthy(&(is_st)) && (!(al_eq(head(ins), sym("stp-pre"))))) {
        cons(base, cons(lo, hi))
    } else {
        None
    }
}

/// `(base . (lo . width))` of an immediate-offset load (single or pair), or nil.
// local
fn xav_a64_csp_load_span(ins: Vec<Val>) -> Val {
    let op = head(ins);
    let w = xav_a64_load_width(op);
    let pair_p = member(op, vec![sym("ldp-off"), sym("ldp-d-off"), sym("ldp-q-off")]);
    if ((w == 0) || al_eq(op, sym("ldp-post")) || (xav_a64_dyn_index(ins) >= 0)) {
        None
    } else {
        cons((if al_truthy(&(pair_p)) { xav_i3(ins) } else { xav_i2(ins) }), cons(xav_a64_load_off(ins), w))
    }
}

/// True when op stores a full 8-byte X register word (single or pair).
// local
fn xav_a64_csp_xstore_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stp-off") {
        true
    } else {
        None
    }
}

/// Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k), or -1 when unknown (xzr counts as 0).
// local
fn xav_a64_csp_const(v: Vec<Val>, i: i64, k: i64, r: i64, acc: i64) -> i64 {
    if (r == 31) {
        0
    } else if (i >= k) {
        acc
    } else {
        let ins = al_at(v, i);
        xav_a64_csp_const(v, al_wrap((i + 1)), k, r, (if (al_eq(head(ins), sym("movz")) && (xav_i1(ins) == r)) { al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63))) } else { (if (al_eq(head(ins), sym("movk")) && (xav_i1(ins) == r) && (acc >= 0)) { (al_wrap((acc - (acc & al_wrap((65535 << (al_wrap((16 * xav_i3(ins))) & 63)))))) | al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))) } else { (if (!((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == 0)) { -1 } else { acc }) }) }))
    }
}

/// First index of the frame push `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
// local
fn xav_a64_csp_push(v: Vec<Val>, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else if (al_at(v, i) == vec![sym("stp-pre"), 29, 30, 31, -2]) {
        i
    } else {
        xav_a64_csp_push(v, al_wrap((i + 1)), n)
    }
}

/// Association lookup of `k` in alist `xs`, or nil.
// local
fn xav_a64_csp_alist(k: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == k) {
        head(xs)
    } else {
        xav_a64_csp_alist(k, tail(xs))
    }
}

/// `xb` without register `r` when the write mask `wm` (-1: unconditionally) covers it.
// local
fn xav_a64_csp_xb_drop(r: i64, xb: Val, wm: i64) -> Val {
    if ((wm & xav_bit(r)) == 0) {
        xb
    } else {
        xav_list_fold(
            (|acc: Val, e| -> Val {
                if (head(e) == r) {
                    acc
                } else {
                    append(acc, vec![e])
                }
            }),
            None,
            xb
        )
    }
}

/// Straight-line x29-relative address registers `xb` (`(reg . off)`, `off` nil when x29-derived with an unknown
/// offset) after `ins`, over every GPR: moves, `add`/`sub` immediates (`i12` forms shifted by 12) and register adds of
/// a known `movz` constant (`kb`: constant registers) keep exact offsets; any other write of an x29-derived source makes
/// the destination unknown; other writes drop the register.
// local
fn xav_a64_csp_xb_step(ins: Vec<Val>, xb: Val, kb: Val) -> Val {
    let op = head(ins);
    let wm = xav_a64_gpr_write_mask(ins);
    let d = xav_i1(ins);
    let src = xav_a64_gpr_val_read_mask(ins);
    let b2 = xav_a64_csp_fb(xav_i2(ins), xb);
    let b3 = xav_a64_csp_fb(xav_i3(ins), xb);
    let sub_p = member(op, vec![sym("sub-i"), sym("sub-i12"), sym("sub-r")]);
    let off = {
        let __xar_case_k = op;
        if __xar_case_k == sym("mov-rr") {
            b2
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") {
            if al_truthy(&(fixnump(b2))) {
                let k = if al_truthy(&(member(op, vec![sym("add-i12"), sym("sub-i12")]))) {
                    al_wrap((xav_i3(ins) * 4096))
                } else {
                    xav_i3(ins)
                };
                if al_truthy(&(sub_p)) {
                    al_wrap((b2 - k))
                } else {
                    al_wrap((b2 + k))
                }
            } else {
                b2
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") {
            let c3 = xav_a64_csp_alist(xav_i3(ins), kb);
            if (al_truthy(&(fixnump(b2))) && pairp(c3)) {
                if al_truthy(&(sub_p)) {
                    al_wrap((b2 - tail(c3)))
                } else {
                    al_wrap((b2 + tail(c3)))
                }
            } else if ((!b2.is_none()) || (!b3.is_none())) {
                sym("unk")
            } else {
                None
            }
        } else {
            if al_truthy(&(xav_a64_csp_any_fb_p(src, xb))) {
                sym("unk")
            } else {
                None
            }
        }
    };
    if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
        xav_a64_csp_xb_drop_mask(xb, wm)
    } else if ((wm == 0) || (!al_truthy(&(fixnump(d)))) || (d >= 31)) {
        xb
    } else if off.is_none() {
        xav_a64_csp_xb_drop(d, xb, -1)
    } else {
        cons(cons(d, (if al_eq(off, sym("unk")) { None } else { off })), xav_a64_csp_xb_drop(d, xb, -1))
    }
}

/// x29 offset of address register `r` under `xb`: 0 for x29 itself, the recorded offset, `unk` for an x29-derived
/// register of unknown offset, else nil.
// local
fn xav_a64_csp_fb(r: Val, xb: Val) -> Val {
    if (r == 29) {
        0
    } else if (!al_truthy(&(fixnump(r)))) {
        None
    } else if pairp(xav_a64_csp_alist(r, xb)) {
        let o = tail(xav_a64_csp_alist(r, xb));
        if o.is_none() {
            sym("unk")
        } else {
            o
        }
    } else {
        None
    }
}

/// True when a register of read mask `m` is x29 or x29-derived under `xb`.
// local
fn xav_a64_csp_any_fb_p(m: i64, xb: Val) -> bool {
    if (!((m & xav_bit(29)) == 0)) {
        true
    } else {
        xav_list_fold(
            (|acc: bool, e| -> bool {
                (if al_truthy(&(acc)) { acc } else { (!((m & xav_bit(head(e))) == 0)) })
            }),
            None,
            xb
        )
    }
}

/// `xb` without the registers of write mask `wm`.
// local
fn xav_a64_csp_xb_drop_mask(xb: Val, wm: i64) -> Val {
    xav_list_fold(
        (|acc: Val, e| -> Val {
            if ((wm & xav_bit(head(e))) == 0) {
                append(acc, vec![e])
            } else {
                acc
            }
        }),
        None,
        xb
    )
}

/// Constant registers `kb` (`(reg . value)`) after `ins`: `movz` defines, `movk` updates, any other write drops.
// local
fn xav_a64_csp_kb_step(ins: Vec<Val>, kb: Val) -> Val {
    let op = head(ins);
    let d = xav_i1(ins);
    let wm = xav_a64_gpr_write_mask(ins);
    let old = (if al_truthy(&(fixnump(d))) { xav_a64_csp_alist(d, kb) } else { None });
    let kb1 = xav_a64_csp_xb_drop_mask(kb, wm);
    if al_eq(op, sym("movz")) {
        cons(cons(d, al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))), kb1)
    } else if (al_eq(op, sym("movk")) && pairp(old)) {
        let acc = tail(old);
        cons(
            cons(
                d,
                (al_wrap((acc - (acc & al_wrap((65535 << (al_wrap((16 * xav_i3(ins))) & 63)))))) | al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63))))
            ),
            kb1
        )
    } else {
        kb1
    }
}

/// `(lo . hi)` x29-relative byte span of store `ins` under the address registers `xb`, `unk` for a store through an
/// x29-derived register of unknown offset, or nil for a non-frame store.
// local
fn xav_a64_csp_fspan(ins: Vec<Val>, xb: Val) -> Val {
    let sp = xav_a64_csp_store_span(ins);
    let adj = (if pairp(sp) { xav_a64_csp_fb(head(sp), xb) } else { None });
    if adj.is_none() {
        None
    } else if al_eq(adj, sym("unk")) {
        sym("unk")
    } else {
        cons(al_wrap((adj + head(tail(sp)))), al_wrap((adj + tail(tail(sp)))))
    }
}

/// True when vector register `r` holds a nil vector at `j`: its last write in v(p, j] is `v-dup-gpr` of a GPR holding 7.
// local
fn xav_a64_csp_vnil_p(v: Vec<Val>, p: i64, j: i64, r: Val) -> bool {
    if (j <= p) {
        None
    } else if (!((xav_a64_fp_dest_mask(al_at(v, j)) & xav_a64_vbit(r)) == 0)) {
        let ins = al_at(v, j);
        (
            al_eq(head(ins), sym("v-dup-gpr")) &&
            (xav_a64_csp_const(v, al_wrap((p + 1)), j, xav_i3(ins), -1) == 7)
        )
    } else {
        xav_a64_csp_vnil_p(v, p, al_wrap((j - 1)), r)
    }
}

/// True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
/// `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
/// The GC footprint words are restricted further by xav-a64-csp-pro-store-err.
// local
fn xav_a64_csp_pro_src_ok(v: Vec<Val>, p: i64, i: i64, r: Val, woff: Val) -> bool {
    if (!al_truthy(&(fixnump(r)))) {
        None
    } else if ((r == 31) || ((r >= 19) && (r <= 25))) {
        true
    } else if ((r == 16) || (r == 17)) {
        let c = xav_a64_csp_const(v, al_wrap((p + 1)), i, r, -1);
        if (woff == -8) {
            (c >= 0)
        } else {
            (c == 7)
        }
    } else {
        None
    }
}

/// True for the instruction at `i` of the frame-setup sequence after the push at `p` (`xb`: x29-derived address
/// registers): frame pointer and stack adjustments, `x16`/`x17` constants and frame addresses, the nil vector, stores of
/// prologue sources (xav-a64-csp-pro-src-ok, `d8..d15`, nil vectors) and the uncounted `stp Rt, xzr, [x29, #-16]` raw
/// save with its zero count. The first other instruction ends it.
pub fn xav_a64_csp_pro_p(v: Vec<Val>, p: i64, i: i64, xb: Val) -> bool {
    let ins = al_at(v, i);
    let op = head(ins);
    let fs = xav_a64_csp_fspan(ins, xb);
    let w0 = (if pairp(fs) { head(fs) } else { None });
    let w1 = (if pairp(fs) { al_wrap((head(fs) + 8)) } else { None });
    let __xar_case_k = op;
    if __xar_case_k == sym("mov-rr") {
        (ins == vec![sym("mov-rr"), 29, 31])
    } else if __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") {
        (
            ((xav_i1(ins) == 31) && (xav_i2(ins) == 31)) ||
            (((xav_i1(ins) == 16) || (xav_i1(ins) == 17)) && (xav_i2(ins) == 29))
        )
    } else if __xar_case_k == sym("add-i") {
        (((xav_i1(ins) == 16) || (xav_i1(ins) == 17)) && (xav_i2(ins) == 29))
    } else if __xar_case_k == sym("sub-ext") {
        ((xav_i1(ins) == 31) && (xav_i2(ins) == 31))
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") {
        ((xav_i1(ins) == 16) || (xav_i1(ins) == 17))
    } else if __xar_case_k == sym("v-dup-gpr") {
        ((xav_i3(ins) == 16) || (xav_i3(ins) == 17))
    } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
        (if pairp(fs) { xav_a64_csp_pro_src_ok(v, p, i, xav_i1(ins), w0) } else { None })
    } else if __xar_case_k == sym("stp-off") {
        if pairp(fs) {
            if ((xav_i2(ins) == 31) && (xav_i3(ins) == 29) && (xav_i4(ins) == -2)) {
                true
            } else {
                if al_truthy(&(xav_a64_csp_pro_src_ok(v, p, i, xav_i1(ins), w0))) {
                    xav_a64_csp_pro_src_ok(v, p, i, xav_i2(ins), w1)
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
        if pairp(fs) {
            if al_truthy(&(fixnump(xav_i1(ins)))) {
                ((xav_i1(ins) >= 8) && (xav_i1(ins) <= 15))
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("stp-d-off") {
        if pairp(fs) {
            if al_truthy(&(fixnump(xav_i1(ins)))) {
                if (xav_i1(ins) >= 8) {
                    if (xav_i1(ins) <= 15) {
                        if al_truthy(&(fixnump(xav_i2(ins)))) {
                            ((xav_i2(ins) >= 8) && (xav_i2(ins) <= 15))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
        (if pairp(fs) { xav_a64_csp_vnil_p(v, p, al_wrap((i - 1)), xav_i1(ins)) } else { None })
    } else if __xar_case_k == sym("stp-q-off") {
        if pairp(fs) {
            if al_truthy(&(xav_a64_csp_vnil_p(v, p, al_wrap((i - 1)), xav_i1(ins)))) {
                xav_a64_csp_vnil_p(v, p, al_wrap((i - 1)), xav_i2(ins))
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

/// First index at or after `i` outside the prologue region of the push at `p`, or n.
pub fn xav_a64_csp_pro_end(v: Vec<Val>, p: i64, i: i64, n: i64, xb: Val) -> i64 {
    if (i >= n) {
        n
    } else if al_truthy(&(xav_a64_csp_pro_p(v, p, i, xb))) {
        xav_a64_csp_pro_end(v, p, al_wrap((i + 1)), n, xav_a64_csp_xb_step(al_at(v, i), xb, None))
    } else {
        i
    }
}

/// Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
// local
fn xav_a64_csp_hdr(v: Vec<Val>, i: i64, e: i64, xb: Val) -> i64 {
    if (i >= e) {
        -1
    } else {
        let fs = xav_a64_csp_fspan(al_at(v, i), xb);
        if (pairp(fs) && (head(fs) < 0) && (tail(fs) > -8)) {
            i
        } else {
            xav_a64_csp_hdr(v, al_wrap((i + 1)), e, xav_a64_csp_xb_step(al_at(v, i), xb, None))
        }
    }
}

/// Last index in the region v[i, e) of a store overlapping `[x29 - 8*(N+1), x29)`, at least `last`.
// local
fn xav_a64_csp_last_fp_store(v: Vec<Val>, i: i64, e: i64, nn: i64, last: i64, xb: Val) -> i64 {
    if (i >= e) {
        last
    } else {
        let fs = xav_a64_csp_fspan(al_at(v, i), xb);
        xav_a64_csp_last_fp_store(v, al_wrap((i + 1)), e, nn, if (pairp(fs) && (head(fs) < 0) && (tail(fs) > al_wrap((-8 * al_wrap((nn + 1)))))) {
            i
        } else {
            last
        }, xav_a64_csp_xb_step(al_at(v, i), xb, None))
    }
}

/// Slot count written by the header store `h` of the region of the push at `p`: the constant of `Rt2` of
/// `stp Rt1, Rt2, [x29, #-16]` or of `Rt` of `stur Rt, [x29, #-8]`; 0 for any other shape.
// local
fn xav_a64_csp_hdr_count(v: Vec<Val>, p: i64, h: i64) -> i64 {
    let ins = al_at(v, h);
    if (al_eq(head(ins), sym("stp-off")) && (xav_i3(ins) == 29) && (xav_i4(ins) == -2)) {
        xav_a64_csp_const(v, al_wrap((p + 1)), h, xav_i2(ins), -1)
    } else if (al_eq(head(ins), sym("stur-x")) && (xav_i2(ins) == 29) && (xav_i3(ins) == -8)) {
        xav_a64_csp_const(v, al_wrap((p + 1)), h, xav_i1(ins), -1)
    } else {
        0
    }
}

/// `(N . PEND)` of the first counted prologue region of v[i, n): the count its header writes and the index of its last
/// footprint store, or `(0 . -1)` when no frame-push region writes a count (frameless, uncounted, bare trap pads).
// local
fn xav_a64_csp_frame_from(v: Vec<Val>, i: i64, n: i64) -> Val {
    let p = xav_a64_csp_push(v, i, n);
    let e = (if (p < 0) { -1 } else { xav_a64_csp_pro_end(v, p, al_wrap((p + 1)), n, None) });
    let h = (if (p < 0) { -1 } else { xav_a64_csp_hdr(v, al_wrap((p + 1)), e, None) });
    let nn = (if (h < 0) { 0 } else { xav_a64_csp_hdr_count(v, p, h) });
    if (p < 0) {
        cons(0, -1)
    } else if (nn > 0) {
        cons(nn, xav_a64_csp_last_fp_store(v, al_wrap((p + 1)), e, nn, h, None))
    } else {
        xav_a64_csp_frame_from(v, al_wrap((p + 1)), n)
    }
}

/// `(N . PEND)` re-derived from the prologue regions of `v` (xav-a64-csp-frame-from).
pub fn xav_a64_csp_frame(v: Vec<Val>) -> Val {
    xav_a64_csp_frame_from(v, 0, v.len())
}

/// Prologue-region map of `v`: a vector holding, at every index inside a frame-push region, the index of its push
/// (-1 elsewhere).
// local
fn xav_a64_csp_pro_map(v: Vec<Val>, i: i64, n: i64, acc: Vec<Val>, p: i64, pe: i64) -> Vec<Val> {
    if (i >= n) {
        apply(vec, reverse(acc))
    } else {
        let push_p = (al_at(v, i) == vec![sym("stp-pre"), 29, 30, 31, -2]);
        let p1 = (if al_truthy(&(push_p)) { i } else { p });
        let pe1 = (if al_truthy(&(push_p)) { xav_a64_csp_pro_end(v, i, al_wrap((i + 1)), n, None) } else { (if (i >= pe) { -1 } else { pe }) });
        xav_a64_csp_pro_map(v, al_wrap((i + 1)), n, cons((if ((!al_truthy(&(push_p))) && (pe1 >= 0) && (i < pe1)) { p1 } else { -1 }), acc), p1, pe1)
    }
}

/// True when GPR `r` holds `7` at index `i` (region from `p`) or is a root register `x19..x22`.
// local
fn xav_a64_csp_root_or_nil_p(v: Vec<Val>, p: i64, i: i64, r: Val) -> bool {
    if al_truthy(&(fixnump(r))) {
        (((r >= 19) && (r <= 22)) || (xav_a64_csp_const(v, al_wrap((p + 1)), i, r, -1) == 7))
    } else {
        None
    }
}

/// Diagnostic for a prologue-region store `ins` at `i` writing the count header (count `nn`, push at `p`), or nil:
/// `stp Rt1, Rt2, [x29, #-16]` with `Rt2` the count and `Rt1` nil or a root register, `stur Rt, [x29, #-8]` with the
/// count, or a zero count in an uncounted frame.
// local
fn xav_a64_csp_pro_hdr_err(v: Vec<Val>, p: i64, i: i64, nn: i64, ins: Vec<Val>) -> Option<String> {
    let stp_p = (al_eq(head(ins), sym("stp-off")) && ((xav_i3(ins) == 29) && (xav_i4(ins) == -2)));
    let stur_p = (al_eq(head(ins), sym("stur-x")) && ((xav_i2(ins) == 29) && (xav_i3(ins) == -8)));
    if (!(al_truthy(&(stp_p)) || al_truthy(&(stur_p)))) {
        concat("@", i.to_string(), ": count header written by a store that is no counted header shape")
    } else if (!(xav_a64_csp_hdr_count(v, p, i) == nn)) {
        concat("@", i.to_string(), ": prologue count header does not store the slot count ", nn.to_string())
    } else if (al_truthy(&(stp_p)) &&
        (nn > 0) &&
        (!(al_truthy(&(xav_a64_csp_root_or_nil_p(v, p, i, xav_i1(ins))))))) {
        concat("@", i.to_string(), ": counted prologue stp slot 0 holds neither nil nor a root register")
    } else {
        None
    }
}

/// True when the word at x29 offset `w` lies in the GC slot footprint `[x29 - 8*(N+1), x29 - 8)`.
// local
fn xav_a64_csp_in_fp_p(w: i64, nn: i64) -> bool {
    ((nn > 0) && ((w < -8) && (w >= al_wrap((-8 * al_wrap((nn + 1)))))))
}

/// Diagnostic for one prologue-region store at `i` (fs its x29 span, count `nn`, push at `p`), or nil: a header store
/// must have a counted header shape (xav-a64-csp-pro-hdr-err); every GC slot word is written by an aligned 8-byte X
/// store of nil or a root register `x19..x22` (never a D register, a raw callee-saved `x23..x25` or `xzr`) or by a
/// nil Q vector.
// local
fn xav_a64_csp_pro_store_err(v: Vec<Val>, p: i64, i: i64, nn: i64, fs: Val) -> Option<String> {
    let ins = al_at(v, i);
    let op = head(ins);
    let w0 = (if pairp(fs) { head(fs) } else { 0 });
    if (!(pairp(fs) && (head(fs) < 0) && (tail(fs) > al_wrap((-8 * al_wrap((nn + 1))))))) {
        None
    } else if (tail(fs) > -8) {
        xav_a64_csp_pro_hdr_err(v, p, i, nn, ins)
    } else if (!((al_wrap((0 - w0)) & 7) == 0)) {
        concat("@", i.to_string(), ": prologue stores a misaligned word into a GC slot")
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
            xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i1(ins), w0)
        } else if __xar_case_k == sym("stp-off") {
            if al_truthy(&(xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i1(ins), w0))) {
                xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i2(ins), al_wrap((w0 + 8)))
            } else {
                None
            }
        } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
            true
        } else if __xar_case_k == sym("stp-q-off") {
            true
        } else {
            None
        }
    })) {
        None
    } else {
        concat("@", i.to_string(), ": prologue ", op.to_string(), " writes a raw, FP or non-root word into the GC slot footprint")
    }
}

/// True when GPR `r` may source the prologue word at x29 offset `w`: any prologue source outside the GC footprint, nil or
/// a root register `x19..x22` inside it.
// local
fn xav_a64_csp_pro_word_ok_p(v: Vec<Val>, p: i64, i: i64, nn: i64, r: Val, w: i64) -> bool {
    if (!(al_truthy(&(xav_a64_csp_in_fp_p(w, nn))))) {
        true
    } else {
        xav_a64_csp_root_or_nil_p(v, p, i, r)
    }
}

/// Runtime routines the compiler lowers as non-safepoint `call.rt` (the verifier's copy of xa-be-a64-rt-nogc-p, its word
/// builtins and the portable FFI helpers).
// local
fn xav_a64_csp_rt_nogc_names() -> Vec<Val> {
    vec![
        "rt_cmp",
        "rt_b_eq",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_not",
        "rt_cmp_i",
        "rt_b_len",
        "rt_b_nth",
        "rt_b_fxor",
        "rt_b_null",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_pairp",
        "rt_b_equal",
        "rt_el_core",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_slicep",
        "rt_b_length",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_b_f64_eq",
        "rt_rem_slot",
        "rt_b_num_eq",
        "rt_f64_both",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_futurep",
        "rt_b_u8_vecp",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_slice_chk",
        "rt_b_map_has",
        "rt_b_map_get",
        "rt_f64_unbox",
        "rt_f64_from_i64_u",
        "rt_crc32c_hw",
        "rt_b_fx_sub_v",
        "rt_b_f64_vecp",
        "rt_b_i64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_equal_bool",
        "rt_b_slice_eq",
        "rt_val_to_i64",
        "rt_ryu_ent_mv",
        "rt_ryu_format",
        "rt_err_u8_rng",
        "rt_err_i32_rng",
        "rt_b_functionp",
        "rt_b_slice_len",
        "rt_b_char_code",
        "rt_b_slice_ref",
        "rt_arena_enter",
        "rt_big_cmp_abs",
        "rt_b_u8_vec_len",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_sum",
        "rt_str_range_eq",
        "rt_b_bytes_byte",
        "rt_b_unix_close",
        "rt_b_f64_vec_len",
        "rt_b_i64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_string_find",
        "rt_b_i32_vec_ref",
        "rt_b_u8_vec_find",
        "rt_b_map_get_raw",
        "rt_b_map_has_raw",
        "rt_arena_exit_mv",
        "rt_b_char_code_at",
        "rt_b_string_eq_at",
        "rt_b_bytes_u32_at",
        "rt_val_to_raw_i64",
        "rt_w1d_in_nursery",
        "rt_b_string_length",
        "rt_b_bytes_skip_ws",
        "rt_arena_unwind_to",
        "rt_b_recv_deadline",
        "rt_b_f64_vec_sum_u",
        "rt_b_f64_vec_dot_u",
        "rt_b_recv_stash_put",
        "rt_b_shm_ring_close",
        "rt_w1d_vec_writable",
        "rt_w1d_hash_seed",
        "rt_map_get_str_range",
        "rt_b_map_get_sym_raw",
        "rt_b_map_has_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_b_bytes_find_byte",
        "rt_b_recv_stash_take",
        "rt_b_shm_ring_attach",
        "rt_sha1_blocks_shani",
        "rt_sha256_blocks_shani",
        "rt_arena_unwind_to_depth",
        "rt_b_bytes_find_non_ascii",
        "rt_b_bytes_find_html_special",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_fxmulhi",
        "rt_b_i64_bit_raw",
        "rt_w1d_strbuf_writable",
        "rt_aead_hw_probe",
        "rt_w1d_val_to_low_u64",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_aead_aes128_ecb_hw",
        "rt_aead_aes_ecb_hw",
        "rt_aead_aes128_cbcmac_hw",
        "rt_aead_aes128_ctr_hw",
        "rt_aead_aes128_gcm_hw",
        "rt_aead_aes256_gcm_hw",
        "rt_aead_chacha20_avx2",
        "rt_aead_chacha20_avx512",
        "rt_aead_aes256_gcm_siv_hw",
        "rt_argon2_fill_block_avx512",
        "rt_argon2_fill_block_avx2",
        "rt_media_hw_probe",
        "rt_crc32_ieee_hw",
        "rt_adler32_hw",
        "rt_r4_byte_op_hw",
        "rt_r4_swizzle4_hw",
        "rt_r4_deinterleave_hw",
        "rt_r4_interleave_hw",
        "rt_r4_macc_u8_hw",
        "rt_r4_resample_h_hw",
        "rt_r4_resample_v16_hw",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_b_adler32_update",
        "rt_b_adler32_combine",
        "rt_ext_bytes_len",
        "rt_ext_bytes_u8_at",
        "rt_ext_bytes_u16_at",
        "rt_ext_bytes_u32_at",
        "rt_ext_bytes_eq",
        "rt_ext_bytes_eq_str_at",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_crc32c",
        "rt_mut_bytes_len",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_i64",
        "rt_mut_bytes_fill",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_swizzle4",
        "rt_mut_bytes_color_conv",
        "rt_mut_bytes_png_unfilter",
        "rt_mut_bytes_yuv420_to_rgba",
        "rt_ffi_find_json_special",
        "rt_ffi_skip_json_ws",
        "rt_ffi_span_eq",
        "rt_ffi_memeq",
        "rt_ffi_copy_at",
        "rt_ffi_memcpy",
        "rt_ffi_memset",
        "rt_ffi_read_u8",
        "rt_ffi_write_u8",
        "rt_ffi_read_i64_fx",
        "rt_ffi_read_i32",
        "rt_ffi_read_u32",
        "rt_ffi_write_i32",
        "rt_ffi_write_i64",
        "rt_ffi_write_f64",
        "rt_ffi_write_f32",
        "rt_ffi_read_u32_be",
        "rt_ffi_write_u32_be",
        "rt_ffi_write_u64_be",
        "rt_ffi_f64_dot_ptr_u",
        "rt_ffi_scan_copy_json_str",
        "rt_ffi_parse_i64_to",
        "rt_ffi_parse_f64_to",
        "rt_ffi_read_leb128_to",
        "rt_ffi_read_zigzag_to",
        "rt_ffi_read_zigzag_array",
        "rt_ffi_write_leb128",
        "rt_ffi_write_zigzag",
        "rt_ffi_write_zigzag_from",
        "rt_ffi_write_zigzag_array",
        "rt_ffi_write_bytes",
        "rt_ffi_write_i64_dec",
        "rt_ffi_zc_aes128_gcm_seal",
        "rt_ffi_zc_aes128_gcm_open",
        "rt_ffi_zc_aes256_gcm_seal",
        "rt_ffi_zc_aes256_gcm_open",
        "rt_ffi_zc_chacha20_poly1305_seal",
        "rt_ffi_zc_chacha20_poly1305_open",
        "rt_ffi_zc_sha256",
        "rt_ffi_zc_hmac_sha256",
        "rt_ext_bytes_f32_dot_at_u",
        "rt_ext_bytes_f32_l2_at_u",
        "rt_r5_fdct8x8_hw",
        "rt_r5_idct8x8_hw",
        "rt_r5_png_unfilter_hw",
        "rt_r5_media_ext_hw",
        "rt_r5_inflate_hw",
        "rt_r5_color_hw",
        "rt_r5_jdec_hw",
        "rt_r5_jenc_hw",
        "rt_r5_vp8_lpf_hw",
        "rt_r5_vp8l_xform_hw",
        "rt_ffi_memcpy_raw"
    ]
}

/// nogc runtime routines that are still no no-heap-regs callees (arena, variadic argv, GC metadata and the fixnum
/// helpers that may promote), the verifier's copy of xa-be-a64-rt-nhr-p's exclusions.
// local
fn xav_a64_csp_rt_nhr_excl_p(c: String) -> bool {
    al_or(
        xav_str_starts_with_p(c, "rt_arena_"),
        || member(
            c,
            vec![
                "rt_b_vec",
                "rt_b_add",
                "rt_b_sub",
                "rt_b_mul",
                "rt_b_list",
                "rt_b_print",
                "rt_b_apply",
                "rt_b_error",
                "rt_b_append",
                "rt_b_funcall",
                "rt_b_map_new",
                "rt_b_fx_sub_v",
                "rt_b_print_err",
                "rt_b_string_append",
                "rt_b_xa_jit_sandbox",
                "rt_b_xa_jit_sandbox_stats",
                "rt_b_xa_jit_sandbox_isolated",
                "rt_rem_slot",
                "rt_b_recv_stash_put",
                "rt_ffi_memset",
                "rt_fatal_str",
                "rt_w1d_in_nursery",
                "rt_w1d_vec_writable",
                "rt_w1d_hash_seed",
                "rt_w1d_strbuf_writable",
                "rt_b_fx_add",
                "rt_b_fx_sub",
                "rt_b_fx_mul",
                "rt_b_fx_div",
                "rt_b_fx_mod"
            ]
        )
    )
}

/// AIR-L `l.*` opcodes no no-heap-regs function may contain (allocation, polls, syscalls, barriers, heap and
/// thread-context registers, arenas).
// local
fn xav_a64_csp_nhr_l_bad_p(op: String) -> bool {
    al_or(
        member(
            op,
            vec![
                "l.alloc",
                "l.alloc.fill",
                "l.gc.poll",
                "l.sys",
                "l.store.wb",
                "l.fp.get",
                "l.hp.get",
                "l.hp.set",
                "l.hl.get",
                "l.hl.set",
                "l.tc.load",
                "l.tc.store"
            ]
        ),
        || xav_str_starts_with_p(op, "l.arena")
    )
}

/// Callee name of a call's operands (`(sym NAME)`, a string or a symbol first operand), or "".
// local
fn xav_a64_csp_callee(args: Val) -> String {
    if (!pairp(args)) {
        ""
    } else {
        let a0 = head(args);
        if (pairp(a0) && al_truthy(&(member(xav_a64_csp_head(a0), vec!["sym", "str"]))) && pairp(tail(a0))) {
            xav_a64_csp_atom(nth(1, a0))
        } else {
            xav_a64_csp_atom(a0)
        }
    }
}

/// No-heap-regs dependency state after one call (the verifier's copy of xa-be-a64-nhr-call-deps): `deps` (t: none yet,
/// a list: module callees) or nil when the call is not provably heap-register free.
// local
fn xav_a64_csp_nhr_call(op: String, args: Val, cls: Val, deps: Val, nogc: HashMap<Val, Val>) -> Val {
    let c = xav_a64_csp_callee(args);
    if ((c == "") || al_truthy(&(xav_air_clauses_has_attr_p(cls, "safepoint")))) {
        None
    } else if al_truthy(&(member(op, vec!["call", "call.u", "tailcall", "tailcall.u"]))) {
        cons(c, (if al_eq(deps, true) { None } else { deps }))
    } else if (nogc.contains_key(c) && (!al_truthy(&(xav_a64_csp_rt_nhr_excl_p(c))))) {
        deps
    } else {
        None
    }
}

/// Dependency state of one parsed instruction `pi` = `(dsts op args clauses)`.
// local
fn xav_a64_csp_nhr_inst(pi: Vec<Val>, deps: Val, nogc: HashMap<Val, Val>) -> Val {
    let op = nth(1, pi);
    if deps.is_none() {
        None
    } else if (al_truthy(&(member(op, vec!["call", "call.u", "tailcall", "tailcall.u"]))) ||
        (op == "call.rt") ||
        (op == "tailcall.rt")) {
        xav_a64_csp_nhr_call(op, nth(2, pi), nth(3, pi), deps, nogc)
    } else if ((op == "h.const") || (op == "h.refine") || al_truthy(&(xav_str_starts_with_p(op, "v.")))) {
        deps
    } else if (al_truthy(&(xav_str_starts_with_p(op, "l."))) && (!al_truthy(&(xav_a64_csp_nhr_l_bad_p(op))))) {
        deps
    } else if al_truthy(&(member(op, vec!["ret", "jump", "br", "switch", "unreachable"]))) {
        deps
    } else if ((op == "trap") && (!(xav_a64_csp_callee(nth(2, pi)) == "user"))) {
        deps
    } else {
        None
    }
}

/// No-heap-regs dependency state of the parsed AIR function model `af` (xav-a64-csp-air-fn).
// local
fn xav_a64_csp_nhr_fn_deps(af: Vec<Val>, nogc: HashMap<Val, Val>) -> Val {
    if al_truthy(&(al_at(af, 9))) {
        None
    } else {
        xav_list_fold(
            (|deps: Val, b| -> Val {
                xav_a64_csp_nhr_inst(al_at(b, 4), xav_list_fold(
                    (|d: Val, pi| -> Val {
                        xav_a64_csp_nhr_inst(pi, d, nogc)
                    }),
                    deps,
                    al_at(b, 3)
                ), nogc)
            }),
            true,
            al_at(af, 1)
        )
    }
}

/// Greatest no-heap-regs fixpoint over `cands` (name -> deps): drop every candidate with a callee outside the set.
// local
fn xav_a64_csp_nhr_fix(cands: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let next = al_map_fold((|acc: HashMap<Val, Val>, k: String, deps| -> HashMap<Val, Val> {
        if (pairp(deps) &&
            (!(al_truthy(&(xav_list_fold(
                (|ok: bool, c| -> bool {
                    (if al_truthy(&(ok)) { cands.contains_key(c) } else { None })
                }),
                true,
                deps
            )))))) {
            acc
        } else {
            map_put(acc, k, deps)
        }
    }), HashMap::new(), cands);
    if (next.len() == cands.len()) {
        cands
    } else {
        xav_a64_csp_nhr_fix(next)
    }
}

/// Prepared module of a dump for the csp shard: `(vec 'csp-prep lmod fns nhr legacy-p labels nogc)` with `fns` the parsed
/// AIR function models by name, `nhr` the no-heap-regs function set, `labels` AIR name -> entry label from the entries'
/// `(imap (fn NAME))` claims. A nil `lmod` prepares an AIR-free dump.
pub fn xav_a64_csp_prep(lmod: Val, mir_fns: Val, rt_tbls: Vec<Val>) -> Vec<Val> {
    let nogc = xav_list_fold(
        (|m: HashMap<Val, Val>, s| -> HashMap<Val, Val> {
            map_put(m, s, true)
        }),
        HashMap::new(),
        xav_a64_csp_rt_nogc_names()
    );
    let items = (if (pairp(lmod) && pairp(tail(lmod))) { tail(tail(lmod)) } else { None });
    let fns = xav_list_fold(
        (|m: HashMap<Val, Val>, it| -> HashMap<Val, Val> {
            if (pairp(it) && (xav_a64_csp_head(it) == "func") && (xav_list_len(it) >= 6)) {
                let af = xav_a64_csp_air_fn(it);
                if vecp(af) {
                    map_put(m, al_at(af, 0), af)
                } else {
                    m
                }
            } else {
                m
            }
        }),
        HashMap::new(),
        (if (xav_list_len(items) >= 0) { items } else { None })
    );
    let cands = al_map_fold((|m: HashMap<Val, Val>, k: String, af| -> HashMap<Val, Val> {
        let d = xav_a64_csp_nhr_fn_deps(af, nogc);
        if d.is_none() {
            m
        } else {
            map_put(m, k, d)
        }
    }), HashMap::new(), fns);
    vec![
        sym("csp-prep"),
        lmod,
        fns,
        xav_a64_csp_nhr_fix(cands),
        xav_a64_csp_legacy_p(rt_tbls),
        xav_a64_csp_labels(mir_fns, HashMap::new()),
        nogc,
        xav_a64_gc_air_gfp_fixret(lmod)
    ]
}

/// Like xav-a64-csp-prep, recording whether `form` uses a historical `-v1` root under `--legacy-dump`.
pub fn xav_a64_csp_prep_form(form: Val, lmod: Val, mir_fns: Val, rt_tbls: Vec<Val>) -> Vec<Val> {
    let p = xav_a64_csp_prep(lmod, mir_fns, rt_tbls);
    map_put(p, 4, if al_truthy(&(al_at(p, 4))) {
        (nth(1, xav_mir_dump_root_of(form, "a64")) == 1)
    } else {
        None
    })
}

/// `rt-tbls` for `--strict-binding`, kept for command-line compatibility: every binding inconsistency is fatal by default.
pub fn xav_a64_csp_strict_tbls(rt_tbls: Vec<Val>) -> Vec<Val> {
    rt_tbls
}

/// AIR name -> entry label map of the entries `fents` (their `(imap (fn NAME) ...)` claims).
// local
fn xav_a64_csp_labels(fents: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(fents)) {
        m
    } else {
        let fe = head(fents);
        let sec = if (pairp(fe) && (xav_list_len(fe) == 7) && pairp(nth(6, fe))) {
            xav_a64_csp_find_sec(tail(tail(nth(6, fe))), None)
        } else {
            None
        };
        let im = (if (pairp(sec) && (xav_list_len(sec) >= 4)) { nth(3, sec) } else { None });
        let fnf = (if (pairp(im) && pairp(tail(im))) { nth(1, im) } else { None });
        xav_a64_csp_labels(tail(fents), if (pairp(fnf) && (xav_a64_csp_head(fnf) == "fn") && pairp(tail(fnf)) && stringp(nth(0, fe))) {
            map_put(m, xav_a64_csp_atom(nth(1, fnf)), nth(0, fe))
        } else {
            m
        })
    }
}

/// The raw AIR-L module behind a prepared module (or `x` itself), for shards that read the dump's own AIR-L.
pub fn xav_a64_csp_raw_lmod(x: Val) -> Val {
    if (vecp(x) && (x.len() > 1) && al_eq(al_at(x, 0), sym("csp-prep"))) {
        al_at(x, 1)
    } else {
        x
    }
}

/// `rt-tbls` marked to accept historical `-v1` dump roots (`--legacy-dump`).
pub fn xav_a64_csp_legacy_tbls(rt_tbls: Vec<Val>) -> Vec<Val> {
    append(rt_tbls, vec![sym("legacy-dump")])
}

/// True when `rt-tbls` carries the `--legacy-dump` mark.
pub fn xav_a64_csp_legacy_p(rt_tbls: Vec<Val>) -> bool {
    xav_list_fold(
        (|acc: bool, x| -> bool {
            (if al_truthy(&(acc)) { acc } else { al_eq(x, sym("legacy-dump")) })
        }),
        None,
        rt_tbls
    )
}

/// Raw `(attrs ...)` clause list of a raw block form (its 4th element when it is an attrs form), else nil.
// local
fn xav_a64_csp_battrs(bf: Val) -> Val {
    let b0 = xav_a64_csp_drop(bf, 3);
    if (pairp(b0) && pairp(head(b0)) && (xav_a64_csp_head(head(b0)) == "attrs")) {
        tail(head(b0))
    } else {
        None
    }
}

/// Parsed model of a `(func NAME PARAMS -> RETS [attrs] blocks...)` form, or a diagnostic string:
/// `(vec name blocks b2i val-ty fparams fattrs nblk succs fn-ok handler-p bvec fix-names)` with each block
/// `(vec bid bname bparams insts term battrs insts-vec cold-p)` (instructions parsed `(dsts op args clauses)`).
pub fn xav_a64_csp_air_fn(form: Val) -> Val {
    let name = xav_a64_csp_atom(nth(1, form));
    let body0 = xav_a64_csp_drop(form, 5);
    let has_a = (pairp(body0) && (pairp(head(body0)) && (xav_a64_csp_head(head(body0)) == "attrs")));
    let bforms = (if al_truthy(&(has_a)) { tail(body0) } else { body0 });
    let (ok_p, fparams, err_p) = if (nth(2, form)).is_none() {
    (true, None, None)
} else {
    xav_air_parse_params_loop(nth(2, form), None)
};
    let (ok_b, blks, b2i, b2a, b2h, err_b) = if al_truthy(&(ok_p)) {
    xav_air_parse_blocks_loop(bforms, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), name)
} else {
    (None, None, None, None, None, err_p)
};
    if (!al_truthy(&(ok_b))) {
        concat("unparsable AIR-L function ", name, ": ", err_b.to_string())
    } else {
        xav_a64_csp_air_fn_mk(name, blks, bforms, b2i, fparams, (if al_truthy(&(has_a)) { tail(head(body0)) } else { None }), xav_a64_csp_fix_names(form, HashMap::new()))
    }
}

/// Set of the value names form `x` (a raw AIR-L function) declares fixnums: a parameter `(NAME val (... fix ...))` and the
/// single destination of an instruction carrying `(facts ... fix ...)` (the facts the register allocator keeps a value
/// out of the roots by: a fixnum is no heap pointer).
// local
fn xav_a64_csp_fix_names(x: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(x)) {
        m
    } else if ((xav_list_len(x) == 3) &&
        (symbolp(nth(0, x)) || stringp(nth(0, x))) &&
        (xav_a64_csp_atom(nth(1, x)) == "val") &&
        pairp(nth(2, x)) &&
        al_truthy(&(xav_list_fold(
            (|a: bool, f| -> bool {
                (if al_truthy(&(a)) { a } else { (xav_a64_csp_atom(f) == "fix") })
            }),
            None,
            nth(2, x)
        )))) {
        map_put(m, xav_a64_csp_atom(nth(0, x)), true)
    } else if ((xav_a64_csp_head(x) == "=") &&
        pairp(tail(x)) &&
        pairp(nth(1, x)) &&
        (xav_list_len(nth(1, x)) == 2) &&
        al_truthy(&(xav_list_fold(
            (|acc: bool, c| -> bool {
                if al_truthy(&(acc)) {
                    acc
                } else {
                    if pairp(c) {
                        if (xav_a64_csp_head(c) == "facts") {
                            xav_list_fold(
                                (|a: bool, f| -> bool {
                                    (if al_truthy(&(a)) { a } else { (xav_a64_csp_atom(f) == "fix") })
                                }),
                                None,
                                tail(c)
                            )
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }),
            None,
            xav_a64_csp_drop(x, 3)
        )))) {
        map_put(m, xav_a64_csp_atom(nth(0, nth(1, x))), true)
    } else {
        xav_list_fold(
            (|acc: HashMap<Val, Val>, y| -> HashMap<Val, Val> {
                xav_a64_csp_fix_names(y, acc)
            }),
            m,
            x
        )
    }
}

/// Assemble the model of xav-a64-csp-air-fn from its parsed blocks.
// local
fn xav_a64_csp_air_fn_mk(name: String, blks: Vec<Val>, bforms: Vec<Val>, b2i: HashMap<Val, Val>, fparams: Vec<Val>, fattrs: Val, fixm: HashMap<Val, Val>) -> Vec<Val> {
    let bl = xav_a64_csp_blk_models(blks, bforms, None);
    let vt = xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            xav_a64_csp_blk_types(b, m)
        }),
        xav_list_fold(
            (|m: HashMap<Val, Val>, p| -> HashMap<Val, Val> {
                map_put(m, head(p), tail(p))
            }),
            HashMap::new(),
            fparams
        ),
        bl
    );
    let hp = xav_list_fold(
        (|acc: bool, b| -> bool {
            (if al_truthy(&(acc)) { acc } else { xav_air_list_has_id_p(al_at(b, 5), "handler") })
        }),
        None,
        bl
    );
    let bad = xav_list_fold(
        (|acc: bool, b| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                xav_list_fold(
                    (|a: bool, pi| -> bool {
                        if al_truthy(&(a)) {
                            a
                        } else {
                            member(nth(1, pi), vec!["h.catch.enter", "h.arena.enter", "h.arena.exit"])
                        }
                    }),
                    None,
                    al_at(b, 3)
                )
            }
        }),
        None,
        bl
    );
    let ok = (
        (!al_truthy(&(hp))) &&
        (
            (!al_truthy(&(bad))) &&
            (
                (!(al_truthy(&(xav_air_list_has_id_p(fattrs, "isr"))))) &&
                (!(al_truthy(&(xav_air_list_has_id_p(fattrs, "acr-preempt")))))
            )
        )
    );
    vec![
        name,
        bl,
        b2i,
        vt,
        fparams,
        fattrs,
        xav_list_len(bl),
        xav_a64_csp_succs(bl, b2i),
        ok,
        hp,
        apply(vec, bl),
        fixm
    ]
}

/// Block models of the parsed blocks `blks` with their raw forms `bfs`, on `acc`.
// local
fn xav_a64_csp_blk_models(blks: Vec<Val>, bfs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (blks.is_none() || (!pairp(bfs))) {
        reverse(acc)
    } else {
        let b = head(blks);
        let ba = xav_a64_csp_battrs(head(bfs));
        xav_a64_csp_blk_models(tail(blks), tail(bfs), cons(
            vec![
                nth(0, b),
                nth(1, b),
                nth(2, b),
                nth(3, b),
                nth(4, b),
                ba,
                apply(vec, nth(3, b)),
                xav_air_list_has_id_p(ba, "cold")
            ],
            acc
        ))
    }
}

/// `val-ty` extended with the types of block model `b`'s parameters and destinations.
// local
fn xav_a64_csp_blk_types(b: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|acc: HashMap<Val, Val>, pi| -> HashMap<Val, Val> {
            xav_list_fold(
                (|a: HashMap<Val, Val>, d| -> HashMap<Val, Val> {
                    map_put(a, head(d), tail(d))
                }),
                acc,
                nth(0, pi)
            )
        }),
        xav_list_fold(
            (|acc: HashMap<Val, Val>, p| -> HashMap<Val, Val> {
                map_put(acc, head(p), tail(p))
            }),
            m,
            al_at(b, 2)
        ),
        al_at(b, 3)
    )
}

/// Successor vector of the block models `bl`: per block the `(target-bid . args)` edges of its terminator and of the
/// `(blk ...)` operands of its instructions.
// local
fn xav_a64_csp_succs(bl: Vec<Val>, b2i: HashMap<Val, Val>) -> Vec<Val> {
    apply(vec, xav_a64_csp_rev_fold((|acc: Vec<Val>, b| -> Vec<Val> {
        let (ok, tg, vs, er) = xav_air_term_info(al_at(b, 4));
        let edges = append(
            (if al_truthy(&(ok)) { tg } else { None }),
            xav_list_fold(
                (|a: Vec<Val>, pi| -> Vec<Val> {
                    append(a, xav_air_collect_blk_opnds_loop(nth(2, pi), None))
                }),
                None,
                al_at(b, 3)
            )
        );
        cons(
            reverse(
                xav_list_fold(
                    (|a: Vec<Val>, e| -> Vec<Val> {
                        if b2i.contains_key(head(e)) {
                            cons(cons(b2i.get(head(e)), tail(e)), a)
                        } else {
                            a
                        }
                    }),
                    None,
                    edges
                )
            ),
            acc
        )
    }), None, bl))
}

/// Value names an instruction or terminator `pi` reads (its operands, edge arguments included).
// local
fn xav_a64_csp_uses(pi: Vec<Val>, term_p: bool) -> Vec<Val> {
    if al_truthy(&(term_p)) {
        let (ok, tg, vs, er) = xav_air_term_info(pi);
        if al_truthy(&(ok)) {
            vs
        } else {
            xav_air_opnds_vars_loop(nth(2, pi), None)
        }
    } else {
        xav_air_opnds_vars_loop(nth(2, pi), None)
    }
}

/// `fold` of `f` over `xs` consing onto a list, reversed at the end (linear in the length of `xs`).
// local
fn xav_a64_csp_rev_fold(f: Val, acc: Vec<Val>, xs: Vec<Val>) -> Vec<Val> {
    reverse(xav_list_fold(f, acc, xs))
}

/// Live-in sets (vector of maps) of the AIR blocks of `af`, each block's live parameters included: backward SSA
/// liveness to a fixpoint (an edge argument is a use of the predecessor's terminator when its target parameter is live,
/// block parameters are definitions of the successor). The sweeps keep the sets in a `bid -> set` map, so one sweep is
/// linear in the function size.
// local
fn xav_a64_csp_live_in(af: Vec<Val>) -> Vec<Val> {
    let m = xav_a64_csp_live_iter(af, HashMap::new(), 0);
    apply(vec, xav_a64_csp_map_list(m, al_wrap((al_at(af, 6) - 1)), HashMap::new(), None))
}

/// Values of map `m` at keys 0 .. `i` in order (`dflt` for an absent key), onto `acc`.
// local
fn xav_a64_csp_map_list(m: HashMap<Val, Val>, i: i64, dflt: Val, acc: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        acc
    } else {
        xav_a64_csp_map_list(m, al_wrap((i - 1)), dflt, cons(al_map_get_or(m, i, dflt), acc))
    }
}

/// One backward sweep of xav-a64-csp-live-in, repeated until no set grows (bounded by the block count plus 2).
// local
fn xav_a64_csp_live_iter(af: Vec<Val>, li: HashMap<Val, Val>, it: i64) -> HashMap<Val, Val> {
    let nl = xav_a64_csp_live_sweep(af, li, al_wrap((al_at(af, 6) - 1)));
    if ((it > al_wrap((al_at(af, 6) + 2))) ||
        al_truthy(&(xav_a64_csp_live_same_p(nl, li, al_wrap((al_at(af, 6) - 1)))))) {
        nl
    } else {
        xav_a64_csp_live_iter(af, nl, al_wrap((it + 1)))
    }
}

/// True when the live-in maps `a` and `b` hold sets of equal sizes for blocks `i` down to 0 (sets only grow).
// local
fn xav_a64_csp_live_same_p(a: HashMap<Val, Val>, b: HashMap<Val, Val>, i: i64) -> bool {
    if (i < 0) {
        true
    } else if (!((al_map_get_or(a, i, HashMap::new())).len() == (al_map_get_or(b, i, HashMap::new())).len())) {
        None
    } else {
        xav_a64_csp_live_same_p(a, b, al_wrap((i - 1)))
    }
}

/// Backward sweep over blocks `i` down to 0 updating their live-in sets.
// local
fn xav_a64_csp_live_sweep(af: Vec<Val>, li: HashMap<Val, Val>, i: i64) -> HashMap<Val, Val> {
    if (i < 0) {
        li
    } else {
        xav_a64_csp_live_sweep(af, map_put(li, i, xav_a64_csp_live_entry(af, li, i)), al_wrap((i - 1)))
    }
}

/// Values live at the entry of block `bid`, its live parameters included.
// local
fn xav_a64_csp_live_entry(af: Vec<Val>, li: Val, bid: i64) -> HashMap<Val, Val> {
    let iv = al_at(al_at(al_at(af, 10), bid), 6);
    xav_a64_csp_live_back(iv, al_wrap((iv.len() - 1)), -1, xav_a64_csp_live_term(af, li, bid))
}

/// Values live just before the terminator of block `bid`: its live-out set and the terminator's reads.
// local
fn xav_a64_csp_live_term(af: Vec<Val>, li: Val, bid: i64) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, u| -> HashMap<Val, Val> {
            map_put(m, u, true)
        }),
        xav_a64_csp_live_out(af, li, bid),
        xav_a64_csp_term_uses(af, li, al_at(al_at(al_at(af, 10), bid), 4))
    )
}

/// Value names terminator `term` reads under the live-in sets `li`: its operands outside its edges and every edge
/// argument whose target parameter is live (an argument of a dead parameter is no use, the register allocator drops it).
// local
fn xav_a64_csp_term_uses(af: Vec<Val>, li: Val, term: Vec<Val>) -> Vec<Val> {
    let (ok, tg, vs, er) = xav_air_term_info(term);
    if (!al_truthy(&(ok))) {
        xav_air_opnds_vars_loop(nth(2, term), None)
    } else {
        xav_list_fold(
            (|acc: Vec<Val>, e| -> Vec<Val> {
                let sb = al_map_get_or(al_at(af, 2), head(e), -1);
                let ps = (if (sb >= 0) { al_at(al_at(al_at(af, 10), sb), 2) } else { None });
                let lv = (if (sb >= 0) { xav_a64_csp_li_at(li, sb) } else { HashMap::new() });
                xav_a64_csp_edge_uses(tail(e), ps, lv, (sb < 0), acc)
            }),
            xav_list_fold(
                (|acc: Vec<Val>, e| -> Vec<Val> {
                    xav_a64_csp_msub(acc, xav_air_opnds_vars_loop(tail(e), None))
                }),
                vs,
                tg
            ),
            tg
        )
    }
}

/// `acc` with the variables of the edge arguments `as` whose parameter of `ps` is live in `lv` (all when `all-p`).
// local
fn xav_a64_csp_edge_uses(as_: Val, ps: Vec<Val>, lv: HashMap<Val, Val>, all_p: bool, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(as_)) {
        acc
    } else {
        xav_a64_csp_edge_uses(tail(as_), (if pairp(ps) { tail(ps) } else { None }), lv, all_p, if (al_truthy(&(all_p)) || (!pairp(ps)) || lv.contains_key(head(head(ps)))) {
            append(xav_air_opnd_vars(head(as_), None), acc)
        } else {
            acc
        })
    }
}

/// `xs` without one occurrence of each element of `ys`.
// local
fn xav_a64_csp_msub(xs: Vec<Val>, ys: Vec<Val>) -> Vec<Val> {
    if ys.is_none() {
        xs
    } else {
        xav_a64_csp_msub(xav_a64_csp_del1(xs, head(ys)), tail(ys))
    }
}

/// `xs` without its first occurrence of `y`.
// local
fn xav_a64_csp_del1(xs: Vec<Val>, y: Val) -> Vec<Val> {
    if xs.is_none() {
        None
    } else if (head(xs) == y) {
        tail(xs)
    } else {
        cons(head(xs), xav_a64_csp_del1(tail(xs), y))
    }
}

/// Live-in set of block `i` from the live-in sets `li` (the final vector, or the sweep's map).
// local
fn xav_a64_csp_li_at(li: Val, i: i64) -> HashMap<Val, Val> {
    if vecp(li) {
        al_at(li, i)
    } else {
        al_map_get_or(li, i, HashMap::new())
    }
}

/// Live-out set of block `bid`: the union of its successors' live-in sets without their parameters.
// local
fn xav_a64_csp_live_out(af: Vec<Val>, li: Val, bid: i64) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, e| -> HashMap<Val, Val> {
            let ps = al_at(al_at(al_at(af, 10), head(e)), 2);
            al_map_fold((|a: HashMap<Val, Val>, k: String, v| -> HashMap<Val, Val> {
                if al_truthy(&(xav_a64_csp_alist(k, ps))) {
                    a
                } else {
                    map_put(a, k, true)
                }
            }), m, xav_a64_csp_li_at(li, head(e)))
        }),
        HashMap::new(),
        al_at(al_at(af, 7), bid)
    )
}

/// Values live just after instruction `idx` of block `bid` (-1: the block entry, block parameters removed).
// local
fn xav_a64_csp_live_before(af: Vec<Val>, li: Val, bid: i64, idx: i64) -> HashMap<Val, Val> {
    let b = al_at(al_at(af, 10), bid);
    let iv = al_at(b, 6);
    let l0 = xav_a64_csp_live_term(af, li, bid);
    let l1 = xav_a64_csp_live_back(iv, al_wrap((iv.len() - 1)), idx, l0);
    if (idx < 0) {
        xav_list_fold(
            (|m: HashMap<Val, Val>, p| -> HashMap<Val, Val> {
                map_del(m, head(p))
            }),
            l1,
            al_at(b, 2)
        )
    } else {
        l1
    }
}

/// Backward liveness over instructions iv[k] down to (excluding) `stop`.
// local
fn xav_a64_csp_live_back(iv: Vec<Val>, k: i64, stop: i64, live: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (k <= stop) {
        live
    } else {
        let pi = al_at(iv, k);
        let l1 = xav_list_fold(
            (|m: HashMap<Val, Val>, d| -> HashMap<Val, Val> {
                map_del(m, head(d))
            }),
            live,
            nth(0, pi)
        );
        xav_a64_csp_live_back(iv, al_wrap((k - 1)), stop, xav_list_fold(
            (|m: HashMap<Val, Val>, u| -> HashMap<Val, Val> {
                map_put(m, u, true)
            }),
            l1,
            xav_a64_csp_uses(pi, None)
        ))
    }
}

/// `L(c)`: names of the values live across instruction `idx` of block `bid` (live after it, its own results removed).
pub fn xav_a64_csp_live_across(af: Vec<Val>, li: Vec<Val>, bid: i64, idx: i64) -> Vec<Val> {
    if ((bid < 0) || (idx < 0) || (idx >= (al_at(al_at(al_at(af, 10), bid), 6)).len())) {
        None
    } else {
        xav_a64_csp_live_across_ins(af, li, bid, idx)
    }
}

/// xav-a64-csp-live-across of an instruction (not a terminator) position.
// local
fn xav_a64_csp_live_across_ins(af: Vec<Val>, li: Vec<Val>, bid: i64, idx: i64) -> Vec<Val> {
    let b = al_at(al_at(af, 10), bid);
    let pi = al_at(al_at(b, 6), idx);
    let l = xav_list_fold(
        (|m: HashMap<Val, Val>, d| -> HashMap<Val, Val> {
            map_del(m, head(d))
        }),
        xav_a64_csp_live_before(af, li, bid, idx),
        nth(0, pi)
    );
    map_keys(l)
}

/// Parsed AIR instruction `idx` of block `bid` (the terminator when `idx` is the instruction count), or nil.
// local
fn xav_a64_csp_air_ins(af: Vec<Val>, bid: i64, idx: i64) -> Val {
    if ((bid < 0) || (bid >= al_at(af, 6))) {
        None
    } else {
        let b = al_at(al_at(af, 10), bid);
        if (idx < 0) {
            None
        } else if (idx < (al_at(b, 6)).len()) {
            al_at(al_at(b, 6), idx)
        } else if (idx == (al_at(b, 6)).len()) {
            al_at(b, 4)
        } else {
            None
        }
    }
}

/// True for the AIR call opcodes with a machine call per lowering path.
// local
fn xav_a64_csp_call_op_p(op: Val) -> bool {
    member(op, vec!["call", "call.u", "call.rt", "call.clo", "h.mv.call", "call.ext", "call.ext.raw"])
}

/// Recomputed safepoint bit of AIR call `pi` (the verifier's copy of the MIR rules): `call.ext*` none; `call.rt` none
/// for a nogc routine or a pure `(nogc ...)` attribute without `safepoint`; `call` / `call.u` none for a no-heap-regs
/// callee without `safepoint`; every other call one.
pub fn xav_a64_csp_air_sp(prep: Vec<Val>, pi: Vec<Val>) -> i64 {
    let op = nth(1, pi);
    let c = xav_a64_csp_callee(nth(2, pi));
    let sp_attr = xav_air_clauses_has_attr_p(nth(3, pi), "safepoint");
    if al_truthy(&(member(op, vec!["call.ext", "call.ext.raw"]))) {
        0
    } else if (op == "call.rt") {
        if ((!al_truthy(&(sp_attr))) &&
            ((al_at(prep, 6)).contains_key(c) || al_truthy(&(xav_a64_csp_pure_nogc_p(nth(3, pi)))))) {
            0
        } else {
            1
        }
    } else if al_truthy(&(member(op, vec!["call", "call.u"]))) {
        if ((!al_truthy(&(sp_attr))) && (al_at(prep, 3)).contains_key(c)) {
            0
        } else {
            1
        }
    } else {
        1
    }
}

/// True when the instruction clauses `cls` carry a non-empty `(attr nogc ...)` whose effect masks clear alloc, move
/// and hp (bits 4, 8 and 16, as xa-air-v-attr-eff-mask reads them).
// local
fn xav_a64_csp_pure_nogc_p(cls: Val) -> bool {
    let ng = xav_list_fold(
        (|acc: Val, c| -> Val {
            if (acc.is_none() &&
                pairp(c) &&
                (xav_a64_csp_head(c) == "attr") &&
                pairp(tail(c)) &&
                (xav_a64_csp_atom(nth(1, c)) == "nogc") &&
                pairp(tail(tail(c)))) {
                tail(tail(c))
            } else {
                acc
            }
        }),
        None,
        (if pairp(cls) { cls } else { None })
    );
    (pairp(ng) && ((!head(ng).is_none()) && ((xav_a64_csp_eff_mask(cls, 0) & 28) == 0)))
}

/// Union of the numeric effect masks of an attribute list: `(eff N)` / `(effects N)` and `(attr eff N)` clauses.
// local
fn xav_a64_csp_eff_mask(xs: Val, acc: i64) -> i64 {
    if (!pairp(xs)) {
        acc
    } else if al_truthy(&({
        let c = head(xs);
        if pairp(c) {
            if al_truthy(&(member(xav_a64_csp_head(c), vec!["eff", "effects"]))) {
                (if pairp(tail(c)) { fixnump(nth(1, c)) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xav_a64_csp_eff_mask(tail(xs), (acc | nth(1, head(xs))))
    } else if al_truthy(&({
        let c = head(xs);
        if pairp(c) {
            if (xav_a64_csp_head(c) == "attr") {
                if (xav_list_len(c) == 3) {
                    if al_truthy(&(member(xav_a64_csp_atom(nth(1, c)), vec!["eff", "effects"]))) {
                        fixnump(nth(2, c))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xav_a64_csp_eff_mask(tail(xs), (acc | nth(2, head(xs))))
    } else {
        xav_a64_csp_eff_mask(tail(xs), acc)
    }
}

/// True when AIR instruction `(bid, idx)` of `af` is an eligible A1 cold safepoint call: `call`, `call.u` or `call.rt`
/// with a recomputed safepoint, in a cold block of a function without handler, catch or arena region (or `isr` /
/// `acr-preempt` attribute).
pub fn xav_a64_csp_eligible_p(prep: Vec<Val>, af: Vec<Val>, bid: i64, idx: i64) -> bool {
    let pi = xav_a64_csp_air_ins(af, bid, idx);
    if al_truthy(&(al_at(af, 8))) {
        if pairp(pi) {
            if (idx < (al_at(al_at(al_at(af, 10), bid), 6)).len()) {
                if al_truthy(&(member(nth(1, pi), vec!["call", "call.u", "call.rt"]))) {
                    if al_truthy(&(al_at(al_at(al_at(af, 10), bid), 7))) {
                        (xav_a64_csp_air_sp(prep, pi) == 1)
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// True for a frame address token `(f . OFF)` or `fpu`.
// local
fn xav_a64_csp_frame_tok_p(x: Val) -> bool {
    (al_eq(x, sym("fpu")) || (pairp(x) && al_eq(head(x), sym("f"))))
}

/// Join of two tokens: equal tokens stay, two value tokens keep the names they share (weak unless both are strong), `clob` and
/// `undef` dominate, mixing a frame address with anything else gives `fpu` (a store through it fails closed), two
/// different words no path makes a heap pointer (xav-a64-csp-fxk-p) join to `fxk`, two other GC-safe words
/// (xav-a64-csp-gc-safe-p over the GC-safe value names `gcs`) join to `gcok` (a word the
/// collector may scan, of no known value), any other mix `unk`.
// local
fn xav_a64_csp_tjoin(a: Val, b: Val, gcs: HashMap<Val, Val>) -> Val {
    if (a == b) {
        a
    } else if (pairp(xav_a64_csp_tnames(a)) &&
        pairp(xav_a64_csp_tnames(b)) &&
        pairp(xav_a64_csp_tinter(xav_a64_csp_tnames(a), xav_a64_csp_tnames(b)))) {
        let inter = xav_a64_csp_tinter(xav_a64_csp_tnames(a), xav_a64_csp_tnames(b));
        let res = xav_a64_csp_tmk((if (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) &&
            al_truthy(&(xav_a64_csp_tag0_p(b, gcs))) &&
            (al_eq(head(a), sym("f0")) ||
                al_eq(head(b), sym("f0")) ||
                (!(al_truthy(&(xav_a64_csp_tag0_p(xav_a64_csp_tmk(sym("w"), inter), gcs))))))) { sym("f0") } else { (if (al_eq(head(a), sym("v")) && al_eq(head(b), sym("v"))) { sym("v") } else { sym("w") }) }), inter);
        if ((al_truthy(&(xav_a64_csp_dp_join_p(a, gcs))) || al_truthy(&(xav_a64_csp_dp_join_p(b, gcs)))) &&
            (!(al_truthy(&(xav_a64_csp_dp_join_p(res, gcs)))))) {
            if (al_truthy(&(xav_a64_csp_gc_safe_p(a, gcs))) && al_truthy(&(xav_a64_csp_gc_safe_p(b, gcs)))) {
                sym("gcok")
            } else {
                sym("dp")
            }
        } else {
            res
        }
    } else if (al_eq(a, sym("clob")) || al_eq(b, sym("clob"))) {
        sym("clob")
    } else if (al_eq(a, sym("stale")) || al_eq(b, sym("stale"))) {
        sym("stale")
    } else if (al_eq(a, sym("undef")) || al_eq(b, sym("undef"))) {
        sym("undef")
    } else if (al_truthy(&(xav_a64_csp_frame_tok_p(a))) || al_truthy(&(xav_a64_csp_frame_tok_p(b)))) {
        sym("fpu")
    } else if (al_truthy(&(xav_a64_csp_tc_tok_p(a))) || al_truthy(&(xav_a64_csp_tc_tok_p(b)))) {
        sym("tcu")
    } else if (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) && al_truthy(&(xav_a64_csp_tag0_p(b, gcs)))) {
        sym("tag0")
    } else if (al_truthy(&(xav_a64_csp_fxk_p(a, gcs))) && al_truthy(&(xav_a64_csp_fxk_p(b, gcs)))) {
        sym("fxk")
    } else if (al_truthy(&(xav_a64_csp_gc_safe_p(a, gcs))) && al_truthy(&(xav_a64_csp_gc_safe_p(b, gcs)))) {
        sym("gcok")
    } else if ((al_truthy(&(xav_a64_csp_gc_safe_p(a, gcs))) ||
            al_eq(a, sym("eroot")) ||
            (pairp(a) && al_eq(head(a), sym("e")) && (tail(a) >= 19) && (tail(a) <= 22))) &&
        (al_truthy(&(xav_a64_csp_gc_safe_p(b, gcs))) ||
            al_eq(b, sym("eroot")) ||
            (pairp(b) && al_eq(head(b), sym("e")) && (tail(b) >= 19) && (tail(b) <= 22)))) {
        sym("eroot")
    } else if (al_truthy(&(xav_a64_csp_dp_join_p(a, gcs))) || al_truthy(&(xav_a64_csp_dp_join_p(b, gcs)))) {
        sym("dp")
    } else {
        sym("unk")
    }
}

/// True for a word no path makes a heap pointer: nil, t, a fixnum constant, a `b1` value or tag-0 fixnum (`gcs` maps
/// their names to `b1`/`tag0`, xav-a64-csp-gc-names), `tag0`, or `fxk` (a join of such words).
// local
fn xav_a64_csp_fxk_p(x: Val, gcs: HashMap<Val, Val>) -> bool {
    if (al_eq(x, sym("fxk")) || al_eq(x, sym("tag0"))) {
        true
    } else if (!pairp(x)) {
        None
    } else if al_eq(head(x), sym("f0")) {
        true
    } else if al_eq(head(x), sym("csel")) {
        if al_truthy(&(xav_a64_csp_fxk_p(nth(1, x), gcs))) {
            xav_a64_csp_fxk_p(nth(2, x), gcs)
        } else {
            None
        }
    } else if al_eq(head(x), sym("k")) {
        ((tail(x) == 7) || ((tail(x) == 15) || ((tail(x) & 7) == 0)))
    } else if al_truthy(&(member(head(x), vec![sym("v"), sym("w")]))) {
        let ns = xav_a64_csp_tnames(x);
        if pairp(ns) {
            if al_truthy(&(xav_list_fold(
                    (|acc: bool, nm| -> bool {
                        if al_truthy(&(acc)) {
                            acc
                        } else {
                            (!((member(al_map_get_or(gcs, nm, None), vec![sym("b1"), sym("tag0")])).is_none()))
                        }
                    }),
                    None,
                    ns
                ))) {
                xav_list_fold(
                    (|acc: bool, nm| -> bool {
                        (if al_truthy(&(acc)) { (!(al_eq(al_map_get_or(gcs, nm, None), true))) } else { None })
                    }),
                    true,
                    ns
                )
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

/// True for a token a GC slot may hold: nil or a fixnum constant, `gcok`, `fxk`, `tag0`, or a value whose name is in `gcs`
/// (`val`, `b1`, and `tag0` values by identity class, xav-a64-csp-gc-names).
// local
fn xav_a64_csp_gc_safe_p(x: Val, gcs: HashMap<Val, Val>) -> bool {
    if (al_eq(x, sym("gcok")) || al_eq(x, sym("fxk")) || al_eq(x, sym("tag0"))) {
        true
    } else if (!pairp(x)) {
        None
    } else if al_eq(head(x), sym("f0")) {
        true
    } else if al_eq(head(x), sym("csel")) {
        if al_truthy(&(xav_a64_csp_gc_safe_p(nth(1, x), gcs))) {
            xav_a64_csp_gc_safe_p(nth(2, x), gcs)
        } else {
            None
        }
    } else if al_eq(head(x), sym("k")) {
        ((tail(x) == 7) || ((tail(x) == 15) || ((tail(x) & 7) == 0)))
    } else if al_truthy(&(member(head(x), vec![sym("v"), sym("w")]))) {
        xav_list_fold(
            (|acc: bool, nm| -> bool {
                (if al_truthy(&(acc)) { acc } else { gcs.contains_key(nm) })
            }),
            None,
            xav_a64_csp_tnames(x)
        )
    } else {
        None
    }
}

/// Value names of a value token: `(v . NAME)` / `(w . NAME)` / `(f0 . NAME)` (strong / weak / tag-000), or
/// `(kind . (NAME ...))` for the several SSA values whose bits one word holds; nil for any other token.
// local
fn xav_a64_csp_tnames(x: Val) -> Vec<Val> {
    if (!(pairp(x) &&
        (al_eq(head(x), sym("v")) || al_eq(head(x), sym("w")) || al_eq(head(x), sym("f0"))))) {
        None
    } else if stringp(tail(x)) {
        vec![tail(x)]
    } else {
        tail(x)
    }
}

/// Value token of kind `kind` over the names `ns` (deduplicated and sorted, so equal sets are equal tokens), `unk` when
/// empty.
// local
fn xav_a64_csp_tmk(kind: Val, ns: Vec<Val>) -> Val {
    let ss = xav_list_fold(
        (|acc: Vec<Val>, nm| -> Vec<Val> {
            xav_a64_csp_sins(acc, nm)
        }),
        None,
        ns
    );
    if ss.is_none() {
        sym("unk")
    } else if tail(ss).is_none() {
        cons(kind, head(ss))
    } else {
        cons(kind, ss)
    }
}

/// Sorted string list `xs` with `nm` inserted once.
// local
fn xav_a64_csp_sins(xs: Vec<Val>, nm: Val) -> Vec<Val> {
    if xs.is_none() {
        vec![nm]
    } else if (head(xs) == nm) {
        xs
    } else if al_truthy(&(xav_a64_csp_str_lt(nm, head(xs), 0))) {
        cons(nm, xs)
    } else {
        cons(head(xs), xav_a64_csp_sins(tail(xs), nm))
    }
}

/// True when string `a` sorts before `b` (bytewise from `i`, a prefix first).
// local
fn xav_a64_csp_str_lt(a: String, b: String, i: i64) -> bool {
    if (i >= b.len()) {
        None
    } else if (i >= a.len()) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xav_a64_csp_str_lt(a, b, al_wrap((i + 1)))
    }
}

/// Names of `a` also in `b`.
// local
fn xav_a64_csp_tinter(a: Vec<Val>, b: Vec<Val>) -> Vec<Val> {
    xav_list_fold(
        (|acc: Vec<Val>, nm| -> Vec<Val> {
            if al_truthy(&(member(nm, b))) {
                cons(nm, acc)
            } else {
                acc
            }
        }),
        None,
        a
    )
}

/// True when value token `x` names `nm`.
// local
fn xav_a64_csp_tok_has_p(x: Val, nm: Val) -> bool {
    (!((member(nm, xav_a64_csp_tnames(x))).is_none()))
}

/// Entry state of a function: registers hold their entry values, x28 the TC base, x29 the frame base, frame unwritten.
// local
fn xav_a64_csp_st_entry() -> Vec<Val> {
    xav_a64_csp_st_fill(0, vec![HashMap::new(), sym("undef"), HashMap::new()], (|r: i64| -> Val {
        if (r == 29) {
            cons(sym("f"), 0)
        } else if (r == 28) {
            cons(sym("tc"), 0)
        } else if (r == 31) {
            sym("unk")
        } else {
            cons(sym("e"), r)
        }
    }))
}

/// State of a block reached only by the unwinder or an address (no CFG predecessor): every token unknown.
// local
fn xav_a64_csp_st_unknown() -> Vec<Val> {
    xav_a64_csp_st_fill(0, vec![HashMap::new(), sym("unk"), HashMap::new()], (|r: i64| -> Val {
        if (r == 29) {
            cons(sym("f"), 0)
        } else if (r == 28) {
            cons(sym("tc"), 0)
        } else {
            sym("unk")
        }
    }))
}

/// 67-slot state with register `r < 64` set by `f` and the three trailing slots `tail`, built from index `r`.
// local
fn xav_a64_csp_st_fill(r: i64, tail_2: Vec<Val>, f: impl Fn(i64) -> Val) -> Vec<Val> {
    apply(vec, append(xav_a64_csp_st_regs(63, f, None), tail_2))
}

/// Register tokens `f(0) .. f(r)` as a list.
// local
fn xav_a64_csp_st_regs(r: i64, f: impl Fn(i64) -> Val, acc: Vec<Val>) -> Vec<Val> {
    if (r < 0) {
        acc
    } else {
        xav_a64_csp_st_regs(al_wrap((r - 1)), f, cons(f(r), acc))
    }
}

/// Join of two states (slot by slot; frame words absent on one side read as its absent-word token; `kmap` intersected).
// local
fn xav_a64_csp_st_join(a: Vec<Val>, b: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    let da = al_at(a, 65);
    let db = al_at(b, 65);
    let fa = al_at(a, 64);
    let fb = al_at(b, 64);
    let ka = al_at(a, 66);
    let kb = al_at(b, 66);
    let tda = al_map_get_or(fa, 1000000, sym("unk"));
    let tdb = al_map_get_or(fb, 1000000, sym("unk"));
    let fm = (if (al_eq(fa, fb) && (da == db)) { fa } else { al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        if fb.contains_key(k) {
            m
        } else {
            let j1 = xav_a64_csp_tjoin(t1, (if (k >= 1000000) { tdb } else { db }), gcs);
            if (j1 == t1) {
                m
            } else {
                map_put(m, k, j1)
            }
        }
    }), al_map_fold((|m: HashMap<Val, Val>, k: i64, t2| -> HashMap<Val, Val> {
        let t1 = al_map_get_or(fa, k, (if (k >= 1000000) { tda } else { da }));
        let j1 = xav_a64_csp_tjoin(t1, t2, gcs);
        if (fa.contains_key(k) && (j1 == t1)) {
            m
        } else {
            map_put(m, k, j1)
        }
    }), fa, fb), fa) });
    let km = (if al_eq(ka, kb) { ka } else { (if ((ka.len() == 0) || (kb.len() == 0)) { HashMap::new() } else { al_map_fold((|m: HashMap<Val, Val>, r: i64, c1| -> HashMap<Val, Val> {
        if (kb.contains_key(r) && (c1 == kb.get(r))) {
            map_put(m, r, c1)
        } else {
            m
        }
    }), HashMap::new(), ka) }) });
    map_put(map_put(map_put(xav_a64_csp_reg_join(a, b, 0, a, gcs), 64, fm), 65, xav_a64_csp_tjoin(da, db, gcs)), 66, km)
}

/// `acc` with registers [r, 64) joined from `a` and `b`.
// local
fn xav_a64_csp_reg_join(a: Vec<Val>, b: Vec<Val>, r: i64, acc: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if (r >= 64) {
        acc
    } else if (al_at(a, r) == al_at(b, r)) {
        xav_a64_csp_reg_join(a, b, al_wrap((r + 1)), acc, gcs)
    } else {
        xav_a64_csp_reg_join(a, b, al_wrap((r + 1)), map_put(acc, r, xav_a64_csp_tjoin(al_at(a, r), al_at(b, r), gcs)), gcs)
    }
}

/// True when states `a` and `b` are equal.
// local
fn xav_a64_csp_st_eq_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if al_truthy(&(xav_a64_csp_reg_eq_p(a, b, 0))) {
        if (al_at(a, 65) == al_at(b, 65)) {
            if ((al_at(a, 64)).len() == (al_at(b, 64)).len()) {
                if ((al_at(a, 66)).len() == (al_at(b, 66)).len()) {
                    if al_truthy(&(al_map_fold((|ok: bool, k: i64, t1| -> bool {
                            (if al_truthy(&(ok)) { (t1 == al_map_get_or(al_at(b, 64), k, sym("none"))) } else { None })
                        }), true, al_at(a, 64)))) {
                        al_map_fold((|ok: bool, r: i64, c1| -> bool {
                            if al_truthy(&(ok)) {
                                ((al_at(b, 66)).contains_key(r) && (c1 == (al_at(b, 66)).get(r)))
                            } else {
                                None
                            }
                        }), true, al_at(a, 66))
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// True when the register slots [r, 64) of `a` and `b` are equal.
// local
fn xav_a64_csp_reg_eq_p(a: Vec<Val>, b: Vec<Val>, r: i64) -> bool {
    if (r >= 64) {
        true
    } else if (!(al_at(a, r) == al_at(b, r))) {
        None
    } else {
        xav_a64_csp_reg_eq_p(a, b, al_wrap((r + 1)))
    }
}

/// State `st` renamed by the alist `pairs`, all at once. A `(from . to)` entry of value tokens adds the name of `to` to
/// every word holding `from`'s name (the edge argument keeps its own: it may still be live); a token entry (`(e . r)`,
/// the entry registers) replaces the token. A `(slot from . to)` entry names only register `slot`, when it holds
/// `from`'s name or, for `from` = `(c . gc-names)` (a constant `val` argument, which the allocator may take from any
/// register known to hold it), any GC-safe word, or, for `(sel . 0)`, a fresh word (the branchless select of two edges);
/// else, the parameter not in its register, it acts like a plain entry. Every parameter name is first dropped from
/// every word (it is redefined on this edge).
// local
fn xav_a64_csp_rename(st: Vec<Val>, pairs: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if pairs.is_none() {
        st
    } else {
        let tn = (|pr| -> Val {
            if al_truthy(&(fixnump(head(pr)))) {
                tail(tail(tail(pr)))
            } else {
                tail(tail(pr))
            }
        });
        let hits = xav_list_fold(
            (|m: HashMap<Val, Val>, pr| -> HashMap<Val, Val> {
                let x = (if (!al_truthy(&(fixnump(head(pr))))) { None } else { (if (head(pr) >= 0) { al_at(st, head(pr)) } else { al_map_get_or(al_at(st, 64), head(pr), al_at(st, 65)) }) });
                let fr = (if al_truthy(&(fixnump(head(pr)))) { head(tail(pr)) } else { None });
                if (!al_truthy(&(fixnump(head(pr))))) {
                    m
                } else if (pairp(xav_a64_csp_tnames(fr)) &&
                    al_truthy(&(xav_a64_csp_tok_has_p(x, head(xav_a64_csp_tnames(fr)))))) {
                    map_put(m, head(pr), tn(pr))
                } else if (pairp(fr) && al_eq(head(fr), sym("k")) && (x == fr)) {
                    map_put(m, head(pr), tn(pr))
                } else if (pairp(fr) && al_eq(head(fr), sym("c")) && al_truthy(&(xav_a64_csp_gc_safe_p(x, tail(fr))))) {
                    map_put(m, head(pr), tn(pr))
                } else if (pairp(fr) && al_eq(head(fr), sym("c0")) && al_truthy(&(xav_a64_csp_tag0_p(x, tail(fr))))) {
                    map_put(m, head(pr), tn(pr))
                } else if (pairp(fr) && al_eq(head(fr), sym("cf")) && al_truthy(&(xav_a64_csp_fxk_p(x, tail(fr))))) {
                    map_put(m, head(pr), tn(pr))
                } else if (pairp(fr) &&
                    al_eq(head(fr), sym("sel")) &&
                    al_truthy(&(xav_a64_csp_sel_match_p(x, tail(fr), gcs)))) {
                    map_put(m, head(pr), tn(pr))
                } else {
                    m
                }
            }),
            HashMap::new(),
            pairs
        );
        let ph = al_map_fold((|m: HashMap<Val, Val>, k: i64, x| -> HashMap<Val, Val> {
            map_put(m, x, true)
        }), HashMap::new(), hits);
        let ent = xav_list_fold(
            (|acc: Val, pr| -> Val {
                let fr = (if al_truthy(&(fixnump(head(pr)))) { head(tail(pr)) } else { head(pr) });
                let to = (if al_truthy(&(fixnump(head(pr)))) { tail(tail(pr)) } else { tail(pr) });
                let fn_ = xav_a64_csp_tnames(fr);
                if ((!al_truthy(&(fixnump(head(pr))))) &&
                    pairp(fr) &&
                    al_truthy(&(member(head(fr), vec![sym("e"), sym("k")])))) {
                    let tm = al_at(acc, 1);
                    let t1 = if (tm.contains_key(fr) && pairp(to) && stringp(tail(to))) {
                        xav_a64_csp_tok_add(tm.get(fr), tail(to))
                    } else {
                        to
                    };
                    vec![al_at(acc, 0), map_put(tm, fr, t1), al_at(acc, 2)]
                } else if fn_.is_none() {
                    vec![
                        al_at(acc, 0),
                        al_at(acc, 1),
                        (if pairp(to) { map_put(al_at(acc, 2), tail(to), true) } else { al_at(acc, 2) })
                    ]
                } else if (al_truthy(&(fixnump(head(pr)))) && ph.contains_key(tail(to))) {
                    vec![al_at(acc, 0), al_at(acc, 1), map_put(al_at(acc, 2), tail(to), true)]
                } else {
                    vec![
                        map_put(al_at(acc, 0), head(fn_), xav_a64_csp_sins(al_map_get_or(al_at(acc, 0), head(fn_), None), tail(to))),
                        al_at(acc, 1),
                        map_put(al_at(acc, 2), tail(to), true)
                    ]
                }
            }),
            vec![HashMap::new(), HashMap::new(), HashMap::new()],
            pairs
        );
        let rn = (|x| -> Val {
            xav_a64_csp_ren_tok(x, al_at(ent, 0), al_at(ent, 1), al_at(ent, 2), gcs)
        });
        let s1 = map_put(xav_a64_csp_st_map_regs(st, 0, rn), 64, al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
            map_put(m, k, rn(t1))
        }), HashMap::new(), al_at(st, 64)));
        al_map_fold((|s2: Vec<Val>, k: i64, nm| -> Vec<Val> {
            if (k >= 0) {
                map_put(s2, k, xav_a64_csp_tok_add(al_at(s2, k), nm))
            } else {
                map_put(s2, 64, map_put(al_at(s2, 64), k, xav_a64_csp_tok_add(al_map_get_or(al_at(s2, 64), k, sym("unk")), nm)))
            }
        }), s1, hits)
    }
}

/// Token `x` renamed (xav-a64-csp-rename): a replaced entry token, or a value token without the redefined names `tos`
/// and with every name `gm` maps one of its names to (preserving `fxk`/`gcok` if the last name of a GC-safe word is
/// dropped); any other token unchanged.
// local
fn xav_a64_csp_ren_tok(x: Val, gm: HashMap<Val, Val>, tm: HashMap<Val, Val>, tos: HashMap<Val, Val>, gcs: HashMap<Val, Val>) -> Val {
    let ns = xav_a64_csp_tnames(x);
    if (pairp(x) && tm.contains_key(x)) {
        tm.get(x)
    } else if ns.is_none() {
        x
    } else {
        let r = xav_a64_csp_tmk(head(x), xav_list_fold(
            (|acc: Vec<Val>, nm| -> Vec<Val> {
                append(al_map_get_or(gm, nm, None), (if tos.contains_key(nm) { acc } else { cons(nm, acc) }))
            }),
            None,
            ns
        ));
        if ((!(al_eq(r, sym("unk")))) &&
            ((!(al_truthy(&(xav_a64_csp_dp_join_p(x, gcs))))) ||
                al_truthy(&(xav_a64_csp_dp_join_p(r, gcs))))) {
            r
        } else if al_truthy(&(xav_a64_csp_tag0_p(x, gcs))) {
            sym("tag0")
        } else if al_truthy(&(xav_a64_csp_fxk_p(x, gcs))) {
            sym("fxk")
        } else if al_truthy(&(xav_a64_csp_gc_safe_p(x, gcs))) {
            sym("gcok")
        } else {
            sym("unk")
        }
    }
}

/// Token `x` with the name `nm` added (a weak token of `nm` when `x` names no value).
// local
fn xav_a64_csp_tok_add(x: Val, nm: Val) -> Val {
    if pairp(xav_a64_csp_tnames(x)) {
        xav_a64_csp_tmk(head(x), cons(nm, xav_a64_csp_tnames(x)))
    } else {
        cons(sym("w"), nm)
    }
}

/// `st` with every register token [r, 64) mapped through `f`, skipping vector copy when unchanged.
// local
fn xav_a64_csp_st_map_regs(st: Vec<Val>, r: i64, f: impl Fn(Val) -> Val) -> Vec<Val> {
    if (r >= 64) {
        st
    } else {
        let v = al_at(st, r);
        let nv = f(v);
        xav_a64_csp_st_map_regs((if al_eq(nv, v) { st } else { map_put(st, r, nv) }), al_wrap((r + 1)), f)
    }
}

/// Token of GPR operand `r` (`sp-p`: register 31 is sp, else the zero register).
// local
fn xav_a64_csp_gtok(st: Vec<Val>, r: Val, sp_p: bool) -> Val {
    if (!al_truthy(&(fixnump(r)))) {
        sym("unk")
    } else if (r == 31) {
        if al_truthy(&(sp_p)) {
            al_at(st, 31)
        } else {
            cons(sym("k"), 0)
        }
    } else if (r < 0) {
        sym("unk")
    } else {
        al_at(st, r)
    }
}

/// `st` with GPR `r` set to `x` (writes to register 31 as the zero register are dropped).
// local
fn xav_a64_csp_gset(st: Vec<Val>, r: Val, x: Val) -> Vec<Val> {
    if (al_truthy(&(fixnump(r))) && (r >= 0) && (r < 31)) {
        map_put(st, r, x)
    } else {
        st
    }
}

/// Token of `a + k` for a token `a`: frame addresses and constants offset exactly, `fpu` stays, tag-000 words plus a
/// multiple of 8 stay `tag0`, others become fresh.
// local
fn xav_a64_csp_tadd(a: Val, k: i64, fresh: Val) -> Val {
    if (pairp(a) && al_eq(head(a), sym("f"))) {
        cons(sym("f"), al_wrap((tail(a) + k)))
    } else if al_eq(a, sym("fpu")) {
        sym("fpu")
    } else if (pairp(a) && al_eq(head(a), sym("tc"))) {
        cons(sym("tc"), al_wrap((tail(a) + k)))
    } else if al_eq(a, sym("tcu")) {
        sym("tcu")
    } else if (pairp(a) && al_eq(head(a), sym("k"))) {
        cons(sym("k"), al_wrap((tail(a) + k)))
    } else if (al_eq(a, sym("tag0")) && ((k & 7) == 0)) {
        sym("tag0")
    } else {
        fresh
    }
}

/// Token of a register add / subtract of tokens `a` and `b`: frame/TC address plus constant exact, any other mix with a
/// frame/TC address `fpu`/`tcu`, two constants folded, two tag-000 words stay `tag0`, anything else fresh.
// local
fn xav_a64_csp_tadd_r(a: Val, b: Val, sub_p: bool, fresh: Val, gcs: HashMap<Val, Val>) -> Val {
    let kc = (|x| -> bool {
        (pairp(x) && al_eq(head(x), sym("k")))
    });
    if (al_truthy(&(kc(b))) && (!al_truthy(&(kc(a))))) {
        xav_a64_csp_tadd(a, (if al_truthy(&(sub_p)) { al_wrap((0 - tail(b))) } else { tail(b) }), (if al_truthy(&(xav_a64_csp_frame_tok_p(a))) { sym("fpu") } else { (if al_truthy(&(xav_a64_csp_tc_tok_p(a))) { sym("tcu") } else { fresh }) }))
    } else if (al_truthy(&(kc(a))) &&
        (!al_truthy(&(sub_p))) &&
        (al_truthy(&(xav_a64_csp_frame_tok_p(b))) || al_truthy(&(xav_a64_csp_tc_tok_p(b))))) {
        xav_a64_csp_tadd(b, tail(a), (if al_truthy(&(xav_a64_csp_frame_tok_p(b))) { sym("fpu") } else { sym("tcu") }))
    } else if (al_truthy(&(kc(a))) && al_truthy(&(kc(b)))) {
        cons(
            sym("k"),
            (if al_truthy(&(sub_p)) { al_wrap((tail(a) - tail(b))) } else { al_wrap((tail(a) + tail(b))) })
        )
    } else if (al_truthy(&(xav_a64_csp_frame_tok_p(a))) || al_truthy(&(xav_a64_csp_frame_tok_p(b)))) {
        sym("fpu")
    } else if (al_truthy(&(xav_a64_csp_tc_tok_p(a))) || al_truthy(&(xav_a64_csp_tc_tok_p(b)))) {
        sym("tcu")
    } else if (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) && al_truthy(&(xav_a64_csp_tag0_p(b, gcs)))) {
        sym("tag0")
    } else {
        fresh
    }
}

/// State after a fresh write of every GPR of mask `wm` and FP register of mask `fm` by instruction `j`, fresh tokens
/// becoming `fpu`/`tcu` when a source operand (`src` GPR mask) is a frame/TC address or `(dp . j)` when `dp-p` holds.
// local
fn xav_a64_csp_write_fresh(st: Vec<Val>, wm: i64, fm: i64, j: i64, src: i64, dp_p: bool) -> Vec<Val> {
    let x = (if al_truthy(&(xav_a64_csp_mask_frame_p(st, src, 0))) { sym("fpu") } else { (if al_truthy(&(xav_a64_csp_mask_tc_p(st, src, 0))) { sym("tcu") } else { (if al_truthy(&(dp_p)) { cons(sym("dp"), j) } else { cons(sym("i"), j) }) }) });
    xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, x), fm, 0, 32, 32, (if al_truthy(&(dp_p)) { cons(sym("dp"), j) } else { cons(sym("i"), j) }))
}

/// True when a GPR of mask `m` (from `r`) holds a frame address token.
// local
fn xav_a64_csp_mask_frame_p(st: Vec<Val>, m: i64, r: i64) -> bool {
    if (r >= 31) {
        None
    } else if ((!((m & xav_bit(r)) == 0)) && al_truthy(&(xav_a64_csp_frame_tok_p(al_at(st, r))))) {
        true
    } else {
        xav_a64_csp_mask_frame_p(st, m, al_wrap((r + 1)))
    }
}

/// `st` with slot `base + r` set to `x` for every bit `r < lim` of mask `m` (a fresh `(i . J)` / `(dp . J)` made
/// distinct per slot, `(tag . 64 J + slot)`, since the written registers hold different words).
// local
fn xav_a64_csp_fresh_loop(st: Vec<Val>, m: i64, r: i64, lim: i64, base: i64, x: Val) -> Vec<Val> {
    if ((r >= lim) || (m == 0)) {
        st
    } else if ((m & xav_bit(r)) == 0) {
        xav_a64_csp_fresh_loop(st, m, al_wrap((r + 1)), lim, base, x)
    } else {
        xav_a64_csp_fresh_loop(map_put(st, al_wrap((base + r)), if (pairp(x) && (al_eq(head(x), sym("i")) || al_eq(head(x), sym("dp")))) {
            cons(head(x), al_wrap((al_wrap((tail(x) * 64)) + al_wrap((base + r)))))
        } else {
            x
        }), al_wrap((m - xav_bit(r))), al_wrap((r + 1)), lim, base, x)
    }
}

/// Frame word map `fm` after a store of bytes [lo, hi): every overlapped word dropped, then the aligned 8-byte words
/// of `ws` (`(off . token)`) written.
// local
fn xav_a64_csp_fm_store(fm: HashMap<Val, Val>, lo: i64, hi: i64, ws: Vec<Val>) -> HashMap<Val, Val> {
    let m1 = if (fm.len() < al_wrap((hi - lo))) {
        al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
            if ((k < hi) && (al_wrap((k + 8)) > lo)) {
                m
            } else {
                map_put(m, k, t1)
            }
        }), HashMap::new(), fm)
    } else {
        xav_a64_csp_fm_del(fm, al_wrap((lo - 7)), hi)
    };
    xav_list_fold(
        (|m: HashMap<Val, Val>, w| -> HashMap<Val, Val> {
            map_put(m, head(w), tail(w))
        }),
        m1,
        ws
    )
}

/// `m` without the word keys [k, hi) (the words a store of [k + 7, hi) overlaps).
// local
fn xav_a64_csp_fm_del(m: HashMap<Val, Val>, k: i64, hi: i64) -> HashMap<Val, Val> {
    if (k >= hi) {
        m
    } else {
        xav_a64_csp_fm_del((if m.contains_key(k) { map_del(m, k) } else { m }), al_wrap((k + 1)), hi)
    }
}

/// State after store `ins` at `j` through a frame base of offset `o` (its span from xav-a64-csp-store-span): 8-byte X
/// and D words take their source tokens, nil-vector Q words the vector's constant, partial and other words fresh.
// local
fn xav_a64_csp_step_store(st: Vec<Val>, ins: Vec<Val>, j: i64, o: i64, cx: Vec<Val>) -> Vec<Val> {
    let sp = xav_a64_csp_store_span(ins);
    let lo = al_wrap((o + head(tail(sp))));
    let hi = al_wrap((o + tail(tail(sp))));
    let op = head(ins);
    let fr = cons(sym("i"), al_wrap((al_wrap((j * 64)) + 62)));
    let ws = {
        let __xar_case_k = op;
        if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
            vec![cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None))]
        } else if __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
            vec![cons(lo, al_at(st, al_wrap((32 + xav_i1(ins)))))]
        } else if __xar_case_k == sym("stp-off") {
            vec![
                cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None)),
                cons(al_wrap((lo + 8)), xav_a64_csp_gtok(st, xav_i2(ins), None))
            ]
        } else if __xar_case_k == sym("stp-d-off") {
            vec![
                cons(lo, al_at(st, al_wrap((32 + xav_i1(ins))))),
                cons(al_wrap((lo + 8)), al_at(st, al_wrap((32 + xav_i2(ins)))))
            ]
        } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
            let q = xav_a64_csp_qtok(al_at(st, al_wrap((32 + xav_i1(ins)))), fr, al_at(cx, 2), al_at(cx, 6));
            vec![cons(lo, q), cons(al_wrap((lo + 8)), q)]
        } else if __xar_case_k == sym("stp-q-off") {
            let q1 = xav_a64_csp_qtok(al_at(st, al_wrap((32 + xav_i1(ins)))), fr, al_at(cx, 2), al_at(cx, 6));
            let q2 = xav_a64_csp_qtok(al_at(st, al_wrap((32 + xav_i2(ins)))), fr, al_at(cx, 2), al_at(cx, 6));
            vec![
                cons(lo, q1),
                cons(al_wrap((lo + 8)), q1),
                cons(al_wrap((lo + 16)), q2),
                cons(al_wrap((lo + 24)), q2)
            ]
        } else {
            xav_a64_csp_fresh_words(lo, hi, fr)
        }
    };
    map_put(st, 64, xav_a64_csp_fm_store(al_at(st, 64), lo, hi, ws))
}

/// Fresh tokens for the aligned words of a partial store of [lo, hi) that lie fully inside it (none for a sub-word).
// local
fn xav_a64_csp_fresh_words(lo: i64, hi: i64, fr: Val) -> Vec<Val> {
    if (((al_wrap((0 - lo)) & 7) == 0) && (al_wrap((hi - lo)) >= 8)) {
        vec![cons(lo, fr)]
    } else {
        None
    }
}

/// State after a call at `j`: the result registers `x0 .. x(g-1)` and `d0 .. d(f-1)` fresh, every other caller-saved
/// register (`x0..x18`, `x30`, `d0..d7`, `d16..d31`) clobbered; at a safepoint (`sp-p`) every `val` token outside the
/// root registers and the GC footprint (`nn` slots) turns stale.
// local
fn xav_a64_csp_step_call(st: Vec<Val>, j: i64, g: i64, f: i64, sp_p: bool, vt: Val, nn: i64, raw: HashMap<Val, Val>) -> Vec<Val> {
    let s1 = xav_a64_csp_clob_range(st, 0, 19, g, j);
    let s2a = map_put(xav_a64_csp_clob_range(xav_a64_csp_clob_range(s1, 32, 40, al_wrap((32 + f)), j), 48, 64, 0, j), 30, sym("clob"));
    let td = (if (al_truthy(&(sp_p)) && mapp(vt)) { sym("stale") } else { sym("clob") });
    let s2 = map_put(s2a, 64, map_put(al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        map_put(m, k, (if (k >= 1000000) { td } else { t1 }))
    }), HashMap::new(), al_at(s2a, 64)), 1000000, td));
    if (al_truthy(&(sp_p)) && mapp(vt)) {
        xav_a64_csp_stale(s2, vt, nn, raw)
    } else {
        s2
    }
}

/// `st` with slots [r, e) clobbered, except the slots below `keep`, which become fresh results of `j` (one distinct
/// token per result register).
// local
fn xav_a64_csp_clob_range(st: Vec<Val>, r: i64, e: i64, keep: i64, j: i64) -> Vec<Val> {
    if (r >= e) {
        st
    } else {
        xav_a64_csp_clob_range(map_put(st, r, (if (r < keep) { cons(sym("i"), al_wrap((al_wrap((j * 64)) + r))) } else { sym("clob") })), al_wrap((r + 1)), e, keep, j)
    }
}

/// True for a value token naming a value whose AIR type (`vt`) is `val`, unless a name of it is in `raw` (an identity
/// class only raw members of which, `l.val.bits` copies, live across the call, or a pointer-free one: the token's bits,
/// which all its names share, stay a raw word).
// local
fn xav_a64_csp_val_tok_p(x: Val, vt: HashMap<Val, Val>, raw: HashMap<Val, Val>) -> bool {
    if (!(pairp(x) && al_eq(head(x), sym("f0")))) {
        xav_list_fold(
            (|acc: bool, nm| -> bool {
                if al_truthy(&(acc)) {
                    acc
                } else {
                    ((al_map_get_or(vt, nm, "val") == "val") && (!raw.contains_key(nm)))
                }
            }),
            None,
            xav_a64_csp_tnames(x)
        )
    } else {
        None
    }
}

/// Safepoint invalidation: `val` tokens and GC-safe words of unknown value (`gcok`, a `val` a join lost the name of) in
/// `x23..x25`, FP registers and frame words outside the GC footprint become `stale` (the collector moves the object and
/// updates only roots and GC slots); reading a stale word is rejected like a clobbered one (xav-a64-csp-clob-read-err).
// local
fn xav_a64_csp_stale(st: Vec<Val>, vt: HashMap<Val, Val>, nn: i64, raw: HashMap<Val, Val>) -> Vec<Val> {
    let s1 = xav_a64_csp_stale_regs(st, vt, 23, 26, raw);
    let s2 = xav_a64_csp_stale_dp_regs(xav_a64_csp_stale_regs(s1, vt, 32, 64, raw), 19, 23);
    map_put(s2, 64, al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        map_put(m, k, if (al_truthy(&(xav_a64_csp_stale_tok_p(t1, vt, raw))) &&
                (!(al_truthy(&(xav_a64_csp_in_fp_p(k, nn))))) &&
                (k < 1000000)) {
            sym("stale")
        } else {
            t1
        })
    }), HashMap::new(), al_at(s2, 64)))
}

/// `st` with the `val`, `gcok`, and entry-root tokens of slots [r, e) stale.
// local
fn xav_a64_csp_stale_regs(st: Vec<Val>, vt: HashMap<Val, Val>, r: i64, e: i64, raw: HashMap<Val, Val>) -> Vec<Val> {
    if (r >= e) {
        st
    } else if al_truthy(&(xav_a64_csp_stale_tok_p(al_at(st, r), vt, raw))) {
        xav_a64_csp_stale_regs(map_put(st, r, sym("stale")), vt, al_wrap((r + 1)), e, raw)
    } else {
        xav_a64_csp_stale_regs(st, vt, al_wrap((r + 1)), e, raw)
    }
}

/// Step `csinc`/`csinv` in A-CSP using either an explicit `(k . C)` token or exact machine-computed `kmap` entry (slot 66).
// local
fn xav_a64_csp_step_csop(op: Symbol, st: Vec<Val>, ins: Vec<Val>, d: Val, j: i64, cx: Vec<Val>) -> Vec<Val> {
    let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
    let r2 = xav_i3(ins);
    let b = xav_a64_csp_gtok(st, r2, None);
    let kb = (if (pairp(b) && al_eq(head(b), sym("k")) && al_truthy(&(fixnump(tail(b))))) { tail(b) } else { (if (al_truthy(&(fixnump(r2))) && (r2 >= 0) && (r2 < 31) && (al_at(st, 66)).contains_key(r2)) { (al_at(st, 66)).get(r2) } else { None }) });
    if (al_truthy(&(fixnump(kb))) && (kb >= -140737488355328) && (kb < 140737488355327)) {
        xav_a64_csp_gset(st, d, xav_a64_csp_csel_tok(
            a,
            cons(sym("k"), (if al_eq(op, sym("csinc")) { al_wrap((kb + 1)) } else { (kb ^ -1) })),
            al_at(cx, 6)
        ))
    } else {
        xav_a64_csp_step_mem(st, ins, j, cx)
    }
}

/// State after instruction `ins` at `j` (`cx` = `(vec defs calls vt nn names raw)`: def anchors `j -> ((name . slot)
/// ...)`, call facts `j -> (g f sp-p)`, fresh-word names of xav-a64-csp-move-names, the raw roots of each safepoint call,
/// xav-a64-csp-raw-roots), before its def anchors are applied (xav-a64-csp-step).
// local
fn xav_a64_csp_step_raw(st: Vec<Val>, ins: Vec<Val>, j: i64, cx: Vec<Val>) -> Vec<Val> {
    let op = head(ins);
    let d = xav_i1(ins);
    let fr = cons(sym("i"), al_wrap((al_wrap((j * 64)) + 63)));
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") {
        if (al_at(cx, 2)).is_none() {
            st
        } else {
            map_put(map_put(st, 16, sym("clob")), 17, sym("clob"))
        }
    } else if __xar_case_k == sym("mov-rr") {
        if ((d == 29) && (xav_i2(ins) == 31)) {
            map_put(map_put(st, 29, cons(sym("f"), 0)), 31, cons(sym("f"), 0))
        } else if (d == 31) {
            map_put(st, 31, xav_a64_csp_gtok(st, xav_i2(ins), true))
        } else {
            xav_a64_csp_gset(st, d, xav_a64_csp_gtok(st, xav_i2(ins), true))
        }
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") {
        let k = if al_truthy(&(member(op, vec![sym("add-i12"), sym("sub-i12")]))) {
            al_wrap((xav_i3(ins) * 4096))
        } else {
            xav_i3(ins)
        };
        let src = xav_a64_csp_gtok(st, xav_i2(ins), true);
        let x0 = xav_a64_csp_tadd(src, if al_truthy(&(member(op, vec![sym("sub-i"), sym("sub-i12"), sym("subs-i")]))) {
            al_wrap((0 - k))
        } else {
            k
        }, fr);
        let x = (if ((x0 == fr) && ((k & 7) == 0) && al_truthy(&(xav_a64_csp_tag0_p(src, al_at(cx, 6))))) { sym("tag0") } else { (if ((x0 == fr) && al_truthy(&(xav_a64_csp_ptr_src_p(src, al_at(cx, 2), al_at(cx, 6))))) { cons(sym("dp"), tail(fr)) } else { x0 }) });
        if (d == 31) {
            map_put(st, 31, x)
        } else {
            xav_a64_csp_gset(st, d, x)
        }
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") {
        let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let b = xav_a64_csp_gtok(st, xav_i3(ins), None);
        let x0 = xav_a64_csp_tadd_r(a, b, member(op, vec![sym("sub-r"), sym("subs-r")]), fr, al_at(cx, 6));
        let x = if ((x0 == fr) &&
                (al_truthy(&(xav_a64_csp_ptr_src_p(a, al_at(cx, 2), al_at(cx, 6)))) ||
                    al_truthy(&(xav_a64_csp_ptr_src_p(b, al_at(cx, 2), al_at(cx, 6)))))) {
            cons(sym("dp"), tail(fr))
        } else {
            x0
        };
        xav_a64_csp_gset(st, d, x)
    } else if __xar_case_k == sym("mul") {
        let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let b = xav_a64_csp_gtok(st, xav_i3(ins), None);
        if ((!al_truthy(&(xav_a64_csp_frame_tok_p(a)))) &&
            (!al_truthy(&(xav_a64_csp_frame_tok_p(b)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(a)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(b)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(a, al_at(cx, 2), al_at(cx, 6)))))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(b, al_at(cx, 2), al_at(cx, 6)))))) &&
            (al_truthy(&(xav_a64_csp_tag0_p(a, al_at(cx, 6)))) ||
                al_truthy(&(xav_a64_csp_tag0_p(b, al_at(cx, 6)))))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("adr-ldr-x") {
        let sym_2 = xav_i2(ins);
        if (sym_2 == "rt_val_t") {
            xav_a64_csp_gset(st, d, cons(sym("k"), 15))
        } else if (stringp(sym_2) &&
            ((sym_2 == "rt_val_empty_str") ||
                al_truthy(&(xav_str_starts_with_p(sym_2, "xsym_"))) ||
                al_truthy(&(xav_str_starts_with_p(sym_2, "xq_"))) ||
                al_truthy(&(xav_str_starts_with_p(sym_2, "xbig_"))))) {
            xav_a64_csp_gset(st, d, sym("gcok"))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("adr-lbl-add") {
        let sym_2 = xav_i2(ins);
        if (stringp(sym_2) && al_truthy(&(xav_str_starts_with_p(sym_2, "xstr_"))) && (xav_i3(ins) == 2)) {
            xav_a64_csp_gset(st, d, sym("gcok"))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("movz") {
        xav_a64_csp_gset(st, d, cons(sym("k"), al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))))
    } else if __xar_case_k == sym("movn") {
        xav_a64_csp_gset(st, d, cons(sym("k"), al_wrap((-1 - al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))))))
    } else if __xar_case_k == sym("ubfm") {
        let c = xav_a64_csp_gtok(st, xav_i2(ins), None);
        if ((!al_truthy(&(xav_a64_csp_frame_tok_p(c)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(c)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(c, al_at(cx, 2), al_at(cx, 6)))))) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i3(ins) >= 1) &&
            (xav_i3(ins) <= 61) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) < xav_i3(ins))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("csel") {
        xav_a64_csp_gset(st, d, xav_a64_csp_csel_tok(
            xav_a64_csp_gtok(st, xav_i2(ins), None),
            xav_a64_csp_gtok(st, xav_i3(ins), None),
            al_at(cx, 6)
        ))
    } else if __xar_case_k == sym("csneg") {
        let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let b = xav_a64_csp_gtok(st, xav_i3(ins), None);
        if ((!al_truthy(&(xav_a64_csp_frame_tok_p(b)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(b)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(b, al_at(cx, 2), al_at(cx, 6)))))) &&
            al_truthy(&(xav_a64_csp_tag0_p(b, al_at(cx, 6))))) {
            xav_a64_csp_gset(st, d, xav_a64_csp_csel_tok(a, sym("tag0"), al_at(cx, 6)))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") {
        xav_a64_csp_step_csop(op, st, ins, d, j, cx)
    } else if __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("and-r-lsl") {
        let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let b = xav_a64_csp_gtok(st, xav_i3(ins), None);
        let sh = xav_i4(ins);
        if ((!al_truthy(&(xav_a64_csp_frame_tok_p(a)))) &&
            (!al_truthy(&(xav_a64_csp_frame_tok_p(b)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(a)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(b)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(a, al_at(cx, 2), al_at(cx, 6)))))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(b, al_at(cx, 2), al_at(cx, 6)))))) &&
            al_truthy(&(fixnump(sh))) &&
            (sh >= 0) &&
            (sh < 64)) {
            if ((al_eq(op, sym("add-r-lsl")) || al_eq(op, sym("sub-r-lsl"))) &&
                pairp(a) &&
                al_eq(head(a), sym("k")) &&
                pairp(b) &&
                al_eq(head(b), sym("k")) &&
                (sh < 60)) {
                xav_a64_csp_gset(st, d, cons(
                    sym("k"),
                    if al_eq(op, sym("add-r-lsl")) {
                        al_wrap((tail(a) + al_wrap((tail(b) << (sh & 63)))))
                    } else {
                        al_wrap((tail(a) - al_wrap((tail(b) << (sh & 63)))))
                    }
                ))
            } else if (((sh >= 3) || al_truthy(&(xav_a64_csp_tag0_p(b, al_at(cx, 6))))) &&
                (al_eq(op, sym("and-r-lsl")) || al_truthy(&(xav_a64_csp_tag0_p(a, al_at(cx, 6)))))) {
                xav_a64_csp_gset(st, d, sym("tag0"))
            } else {
                xav_a64_csp_step_mem(st, ins, j, cx)
            }
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") {
        let c = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let m8 = if al_truthy(&(fixnump(xav_i3(ins)))) {
            if al_truthy(&(fixnump(xav_i4(ins)))) {
                (
                    (xav_i3(ins) > 0) &&
                    ((xav_i3(ins) <= 61) && ((xav_i4(ins) >= 0) && (xav_i4(ins) < xav_i3(ins))))
                )
            } else {
                None
            }
        } else {
            None
        };
        if (al_truthy(&(m8)) &&
            (!al_truthy(&(xav_a64_csp_frame_tok_p(c)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(c)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(c, al_at(cx, 2), al_at(cx, 6)))))) &&
            (al_eq(op, sym("and-bm")) || al_truthy(&(xav_a64_csp_tag0_p(c, al_at(cx, 6)))))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else if (pairp(c) &&
            al_eq(head(c), sym("k")) &&
            (xav_i3(ins) == 0) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) < 60)) {
            let m = al_wrap((al_wrap((1 << (al_wrap((xav_i4(ins) + 1)) & 63))) - 1));
            xav_a64_csp_gset(st, d, cons(
                sym("k"),
                {
                    let __xar_case_k_2 = op;
                    if __xar_case_k_2 == sym("and-bm") {
                        (tail(c) & m)
                    } else if __xar_case_k_2 == sym("orr-bm") {
                        ((tail(c) & al_wrap((-1 - m))) | m)
                    } else {
                        (tail(c) ^ m)
                    }
                }
            ))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
        let c = xav_a64_csp_gtok(st, xav_i2(ins), None);
        if (al_truthy(&(fixnump(xav_i3(ins)))) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            al_truthy(&(xav_a64_gc_bm0_fix_p(xav_i3(ins), xav_i4(ins)))) &&
            (!al_truthy(&(xav_a64_csp_frame_tok_p(c)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(c)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(c, al_at(cx, 2), al_at(cx, 6)))))) &&
            (al_eq(op, sym("and-bm0")) || al_truthy(&(xav_a64_csp_tag0_p(c, al_at(cx, 6)))))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            xav_a64_csp_step_mem(st, ins, j, cx)
        }
    } else if __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("lslv") {
        let s1 = xav_a64_csp_step_tag0(st, ins, d, al_at(cx, 2), al_at(cx, 6));
        if s1.is_none() {
            xav_a64_csp_step_mem(st, ins, j, cx)
        } else {
            s1
        }
    } else if __xar_case_k == sym("movk") {
        let c = xav_a64_csp_gtok(st, d, None);
        xav_a64_csp_gset(st, d, (if (pairp(c) && al_eq(head(c), sym("k"))) { cons(
            sym("k"),
            (al_wrap((tail(c) - (tail(c) & al_wrap((65535 << (al_wrap((16 * xav_i3(ins))) & 63)))))) | al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63))))
        ) } else { (if al_truthy(&(xav_a64_csp_frame_tok_p(c))) { sym("fpu") } else { (if al_truthy(&(xav_a64_csp_tc_tok_p(c))) { sym("tcu") } else { (if al_truthy(&(xav_a64_csp_ptr_src_p(c, al_at(cx, 2), al_at(cx, 6)))) { cons(sym("dp"), tail(fr)) } else { fr }) }) }) }))
    } else if __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("v-mov") {
        map_put(st, al_wrap((32 + d)), al_at(st, al_wrap((32 + xav_i2(ins)))))
    } else if __xar_case_k == sym("fmov-xd") {
        xav_a64_csp_gset(st, d, al_at(st, al_wrap((32 + xav_i2(ins)))))
    } else if __xar_case_k == sym("fmov-dx") {
        map_put(st, al_wrap((32 + d)), xav_a64_csp_gtok(st, xav_i2(ins), None))
    } else if __xar_case_k == sym("v-dup-gpr") {
        map_put(st, al_wrap((32 + xav_i2(ins))), {
            let c = xav_a64_csp_gtok(st, xav_i3(ins), None);
            if (pairp(c) && al_eq(head(c), sym("k"))) {
                c
            } else if al_truthy(&(xav_a64_csp_frame_tok_p(c))) {
                sym("fpu")
            } else if al_truthy(&(xav_a64_csp_tc_tok_p(c))) {
                sym("tcu")
            } else if al_truthy(&(xav_a64_csp_ptr_src_p(c, al_at(cx, 2), al_at(cx, 6)))) {
                cons(sym("dp"), tail(fr))
            } else {
                fr
            }
        })
    } else if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
        let ci = al_map_get_or(al_at(cx, 1), j, vec![8, 8, true]);
        let s3 = xav_a64_csp_step_call(st, j, nth(0, ci), nth(1, ci), nth(2, ci), al_at(cx, 2), al_at(cx, 3), al_map_get_or(al_at(cx, 5), j, HashMap::new()));
        if (al_eq(op, sym("bl")) &&
            stringp(xav_i1(ins)) &&
            al_truthy(&(xav_a64_gc_rt_fix_ret_p(xav_i1(ins))))) {
            map_put(s3, 0, sym("tag0"))
        } else if (al_eq(op, sym("bl")) && al_truthy(&(xav_a64_csp_rt_val_ret_p(xav_i1(ins))))) {
            map_put(s3, 0, sym("gcok"))
        } else {
            s3
        }
    } else if __xar_case_k == sym("stp-pre") {
        xav_a64_csp_step_stp_pre(st, ins)
    } else if __xar_case_k == sym("ldp-post") {
        xav_a64_csp_step_ldp_post(st, ins, j, cx)
    } else if __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") {
        if (d == 31) {
            map_put(st, 31, xav_a64_csp_tadd_r(xav_a64_csp_gtok(st, xav_i2(ins), true), xav_a64_csp_gtok(st, xav_i3(ins), None), al_eq(op, sym("sub-ext")), sym("unk"), al_at(cx, 6)))
        } else {
            let src = xav_a64_gpr_val_read_mask(ins);
            xav_a64_csp_write_fresh(st, xav_a64_gpr_write_mask(ins), 0, j, src, xav_a64_csp_mask_ptr_p(st, src, 0, al_at(cx, 2), al_at(cx, 6)))
        }
    } else {
        xav_a64_csp_step_mem(st, ins, j, cx)
    }
}

/// Apply one checked `l.select` def anchor `(sl tk)` onto `s` using `s0[sl]` and arm `specs`: accepts a matching `csel`
/// or valid arm copy, clobbers a pure-variable heap-`val` `csel` with a definite wrong operand, and drops non-selects.
// local
fn xav_a64_csp_apply_lsel(s: Vec<Val>, s0: Vec<Val>, sl: i64, tk: Val, src: Val, specs: Vec<Val>, gcs: HashMap<Val, Val>, nm: Val, kill_p: Val) -> Vec<Val> {
    let cur = al_at(s0, sl);
    let s1 = xav_a64_csp_kill_if(s, nm, kill_p, gcs);
    if (pairp(cur) && al_eq(head(cur), sym("csel"))) {
        if al_truthy(&(xav_a64_csp_sel_match_p(cur, specs, gcs))) {
            map_put(s1, sl, tk)
        } else if ((!al_truthy(&(xav_a64_csp_specs_has_k_p(specs)))) &&
            (al_truthy(&(xav_a64_csp_def_wrong_sel_op_p(nth(1, cur), specs, gcs))) ||
                al_truthy(&(xav_a64_csp_def_wrong_sel_op_p(nth(2, cur), specs, gcs))))) {
            map_put(s1, sl, sym("clob"))
        } else {
            s1
        }
    } else if ((!src.is_none()) && al_truthy(&(xav_a64_csp_sel_op_ok_p(cur, specs, gcs)))) {
        map_put(s1, sl, tk)
    } else if ((!al_truthy(&(xav_a64_csp_specs_has_k_p(specs)))) &&
        ((pairp(cur) && al_eq(head(cur), sym("i"))) || al_truthy(&(xav_a64_csp_dp_tok_p(cur))))) {
        map_put(s1, sl, sym("clob"))
    } else {
        s1
    }
}

/// State after instruction `ins` at `j` with its checked def anchors applied: each `(token slot . root-p)` writes the token
/// into the slot (the anchor of an identity-class root first drops the name from every older copy).
/// An anchor on a register move or frame reload (xav-a64-csp-copy-src) also names the copied bits: when the source held a fresh word `(i . J)`, every copy of
/// that word takes the value's token (a pass may compute a value into a scratch register and move it to the RA's
/// register later, keeping a copy); when the source holds another AIR value, the move copies that value and the anchor
/// claim is dropped (conservative: the claimed value is then just not held there).
/// Exact machine-computed constant map `kmap` (GPR 0..30 -> 64-bit constant) after `ins` stepped `st` -> `s0`.
/// Clears every GPR written by `ins` (plus x0..x18/x30 on calls and x16/x17 on labels), then records exact `(k . c)`
/// constants computed by `xav-a64-csp-step-raw` or copied via `mov-rr`.
// local
fn xav_a64_csp_step_kmap(st: Vec<Val>, s0: Vec<Val>, ins: Vec<Val>) -> HashMap<Val, Val> {
    let km0 = al_at(st, 66);
    let op = head(ins);
    let wm = (if al_truthy(&(member(op, vec![sym("bl"), sym("blr")]))) { 1074266111 } else { (if al_eq(op, sym("lbl")) { 196608 } else { xav_a64_gpr_write_mask(ins) }) });
    let km1 = if ((km0.len() == 0) || (wm == 0)) {
        km0
    } else {
        al_map_fold((|m: HashMap<Val, Val>, r: i64, c| -> HashMap<Val, Val> {
            if (!((wm & xav_bit(r)) == 0)) {
                m
            } else {
                map_put(m, r, c)
            }
        }), HashMap::new(), km0)
    };
    let d = xav_i1(ins);
    if (al_truthy(&(fixnump(d))) &&
        (d >= 0) &&
        (d < 31) &&
        (!(al_truthy(&(member(op, vec![sym("bl"), sym("blr"), sym("lbl")]))))) &&
        (!((wm & xav_bit(d)) == 0))) {
        let t0 = al_at(s0, d);
        if (pairp(t0) && al_eq(head(t0), sym("k")) && al_truthy(&(fixnump(tail(t0))))) {
            map_put(km1, d, tail(t0))
        } else if (al_eq(op, sym("mov-rr")) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            km0.contains_key(xav_i2(ins))) {
            map_put(km1, d, km0.get(xav_i2(ins)))
        } else {
            km1
        }
    } else {
        km1
    }
}

// local
fn xav_a64_csp_step(st: Vec<Val>, ins: Vec<Val>, j: i64, cx: Vec<Val>) -> Vec<Val> {
    let s0 = xav_a64_csp_step_raw(st, ins, j, cx);
    let nm = al_map_get_or(al_at(cx, 4), j, None);
    let s1 = if nm.is_none() {
        s0
    } else {
        xav_list_fold(
            (|s: Vec<Val>, pr| -> Vec<Val> {
                xav_a64_csp_subst_tok(xav_a64_csp_kill(s, tail(tail(pr)), al_at(cx, 6)), head(pr), tail(pr))
            }),
            s0,
            nm
        )
    };
    let s2 = xav_list_fold(
        (|s: Vec<Val>, d| -> Vec<Val> {
            let sl = head(tail(d));
            let src = xav_a64_csp_copy_src(st, ins, sl);
            let tk = if (al_truthy(&(xav_a64_csp_tag0_p(al_at(s0, sl), al_at(cx, 6)))) &&
                    pairp(head(d)) &&
                    al_truthy(&(member(head(head(d)), vec![sym("v"), sym("w")])))) {
                cons(sym("f0"), tail(head(d)))
            } else {
                head(d)
            };
            let specs = if ((cx.len() > 7) && pairp(head(d))) {
                al_map_get_or(al_at(cx, 7), tail(head(d)), None)
            } else {
                None
            };
            if (al_truthy(&(xav_a64_csp_frame_tok_p(al_at(s0, sl)))) ||
                al_truthy(&(xav_a64_csp_tc_tok_p(al_at(s0, sl))))) {
                s
            } else if pairp(specs) {
                xav_a64_csp_apply_lsel(s, s0, sl, tk, src, specs, al_at(cx, 6), tail(head(d)), tail(tail(d)))
            } else if pairp(xav_a64_csp_tnames(src)) {
                s
            } else if (pairp(src) && al_eq(head(src), sym("i"))) {
                xav_a64_csp_subst_tok(map_put(xav_a64_csp_kill_if(s, tail(head(d)), tail(tail(d)), al_at(cx, 6)), sl, tk), src, tk)
            } else {
                map_put(xav_a64_csp_kill_if(s, tail(head(d)), tail(tail(d)), al_at(cx, 6)), sl, tk)
            }
        }),
        s1,
        al_map_get_or(al_at(cx, 0), j, None)
    );
    let km = xav_a64_csp_step_kmap(st, s0, ins);
    if al_eq(km, al_at(s2, 66)) {
        s2
    } else {
        map_put(s2, 66, km)
    }
}

/// `st` with the value name `nm` dropped from every word (a def anchor of `nm` redefines it: older copies hold an older
/// instance's bits, preserving `fxk`/`gcok` GC-safety when the last name of a GC-safe token is dropped).
// local
fn xav_a64_csp_kill(st: Vec<Val>, nm: Val, gcs: HashMap<Val, Val>) -> Vec<Val> {
    let rn = (|x| -> Val {
        if al_truthy(&(xav_a64_csp_tok_has_p(x, nm))) {
            let r = xav_a64_csp_tmk(head(x), xav_list_fold(
                (|a: Vec<Val>, n| -> Vec<Val> {
                    if (n == nm) {
                        a
                    } else {
                        cons(n, a)
                    }
                }),
                None,
                xav_a64_csp_tnames(x)
            ));
            if ((!(al_eq(r, sym("unk")))) &&
                ((!(al_truthy(&(xav_a64_csp_dp_join_p(x, gcs))))) ||
                    al_truthy(&(xav_a64_csp_dp_join_p(r, gcs))))) {
                r
            } else if al_truthy(&(xav_a64_csp_tag0_p(x, gcs))) {
                sym("tag0")
            } else if al_truthy(&(xav_a64_csp_fxk_p(x, gcs))) {
                sym("fxk")
            } else if al_truthy(&(xav_a64_csp_gc_safe_p(x, gcs))) {
                sym("gcok")
            } else {
                sym("unk")
            }
        } else {
            x
        }
    });
    let s1 = xav_a64_csp_st_map_regs(st, 0, rn);
    let m0 = al_at(s1, 64);
    let m1 = al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        let t2 = rn(t1);
        if al_eq(t2, t1) {
            m
        } else {
            map_put(m, k, t2)
        }
    }), m0, m0);
    if al_eq(m1, m0) {
        s1
    } else {
        map_put(s1, 64, m1)
    }
}

/// `st` with `nm` dropped (xav-a64-csp-kill) when `kill-p` (an anchor of the identity class's root itself; a copy's
/// anchor names the same bits).
// local
fn xav_a64_csp_kill_if(st: Vec<Val>, nm: Val, kill_p: Val, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if al_truthy(&(kill_p)) {
        xav_a64_csp_kill(st, nm, gcs)
    } else {
        st
    }
}

/// `st` with every word holding token `from` set to `to`.
// local
fn xav_a64_csp_subst_tok(st: Vec<Val>, from: Val, to: Val) -> Vec<Val> {
    let rn = (|x| -> Val {
        if (x == from) {
            to
        } else {
            x
        }
    });
    let s1 = xav_a64_csp_st_map_regs(st, 0, rn);
    let m0 = al_at(s1, 64);
    let m1 = al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        let t2 = rn(t1);
        if al_eq(t2, t1) {
            m
        } else {
            map_put(m, k, t2)
        }
    }), m0, m0);
    if al_eq(m1, m0) {
        s1
    } else {
        map_put(s1, 64, m1)
    }
}

/// Token a copying instruction `ins` copies in state `st`: the source of a register move, or the frame word of an 8-byte
/// load through a frame address (a reload); nil for any other instruction.
// local
fn xav_a64_csp_copy_src(st: Vec<Val>, ins: Vec<Val>, sl: i64) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("mov-rr") {
        xav_a64_csp_gtok(st, xav_i2(ins), true)
    } else if __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("v-mov") {
        al_at(st, al_wrap((32 + xav_i2(ins))))
    } else if __xar_case_k == sym("fmov-dx") {
        xav_a64_csp_gtok(st, xav_i2(ins), None)
    } else if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") {
        let b = xav_a64_csp_gtok(st, xav_i2(ins), true);
        if (pairp(b) && al_eq(head(b), sym("f")) && al_truthy(&(fixnump(xav_i3(ins))))) {
            al_map_get_or(al_at(st, 64), al_wrap((tail(b) + head(tail(xav_a64_csp_load_span(ins))))), al_at(st, 65))
        } else {
            None
        }
    } else if __xar_case_k == sym("ldp-off") {
        let b = xav_a64_csp_gtok(st, xav_i3(ins), true);
        if (pairp(b) && al_eq(head(b), sym("f")) && al_truthy(&(fixnump(xav_i4(ins))))) {
            let lo = al_wrap((tail(b) + head(tail(xav_a64_csp_load_span(ins)))));
            if (sl == xav_i1(ins)) {
                al_map_get_or(al_at(st, 64), lo, al_at(st, 65))
            } else if (sl == xav_i2(ins)) {
                al_map_get_or(al_at(st, 64), al_wrap((lo + 8)), al_at(st, 65))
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

/// True when runtime helper `tgt` always returns a tagged fixnum (`(w & 7) == 0`) in `x0`.
pub fn xav_a64_gc_rt_fix_ret_p(tgt: String) -> bool {
    if (tgt == "rt_b_len") {
        true
    } else {
        if (tgt == "rt_b_length") {
            true
        } else {
            if (tgt == "rt_b_string_length") {
                true
            } else {
                if (tgt == "rt_b_vec_len") {
                    true
                } else {
                    if (tgt == "rt_b_u8_vec_len") {
                        true
                    } else {
                        if (tgt == "rt_b_i64_vec_len") {
                            true
                        } else {
                            if (tgt == "rt_b_f64_vec_len") {
                                true
                            } else {
                                if (tgt == "rt_b_i32_vec_len") {
                                    true
                                } else {
                                    if (tgt == "rt_b_f32_vec_len") {
                                        true
                                    } else {
                                        if (tgt == "rt_b_map_len") {
                                            true
                                        } else {
                                            if (tgt == "rt_b_slice_len") {
                                                true
                                            } else {
                                                if (tgt == "rt_b_strbuf_len") {
                                                    true
                                                } else {
                                                    if (tgt == "rt_b_u8_vec_ref") {
                                                        true
                                                    } else {
                                                        if (tgt == "rt_b_i32_vec_ref") {
                                                            true
                                                        } else {
                                                            if (tgt == "rt_b_char_code") {
                                                                true
                                                            } else {
                                                                if (tgt == "rt_b_char_code_at") {
                                                                    true
                                                                } else {
                                                                    if (tgt == "rt_b_bytes_byte") {
                                                                        true
                                                                    } else {
                                                                        if (tgt == "rt_b_bytes_u16_at") {
                                                                            true
                                                                        } else {
                                                                            if (tgt == "rt_b_bytes_u32_at") {
                                                                                true
                                                                            } else {
                                                                                if (tgt == "rt_b_bytes_find_byte") {
                                                                                    true
                                                                                } else {
                                                                                    if (tgt == "rt_b_bytes_find_byte_in") {
                                                                                        true
                                                                                    } else {
                                                                                        if (tgt == "rt_b_bytes_find_json_special") {
                                                                                            true
                                                                                        } else {
                                                                                            if (tgt == "rt_b_bytes_find_html_special") {
                                                                                                true
                                                                                            } else {
                                                                                                if (tgt == "rt_b_bytes_skip_ws") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (tgt == "rt_b_bytes_skip_json_ws") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (tgt == "rt_b_bytes_scan_atom") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (tgt == "rt_b_bytes_crc32c") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (tgt == "rt_b_string_find") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (tgt == "rt_b_string_index_of") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (tgt == "rt_ext_bytes_len") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (tgt == "rt_ext_bytes_u8_at") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (tgt == "rt_ext_bytes_u16_at") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (tgt == "rt_ext_bytes_u32_at") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (tgt == "rt_ext_bytes_crc32c") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (tgt == "rt_ext_bytes_cmp_str_range") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (tgt == "rt_mut_bytes_len") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (tgt == "rt_mut_bytes_u8_at") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (tgt == "rt_mut_bytes_u16_at") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (tgt == "rt_mut_bytes_u32_at") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                if (tgt == "rt_b_i64_popcnt") {
                                                                                                                                                                    true
                                                                                                                                                                } else {
                                                                                                                                                                    if (tgt == "rt_b_i64_ctz") {
                                                                                                                                                                        true
                                                                                                                                                                    } else {
                                                                                                                                                                        (if (tgt == "rt_b_i64_clz") { true } else { xav_str_starts_with_p(tgt, "rt_b_fx_") })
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
                    }
                }
            }
        }
    }
}

/// Mark multi-value `call`/`call.u` destinations `dsts[i]` whose lane `i < 8` is set in callee fixnum mask `cm`.
pub fn xav_a64_gc_mv_call_fix(dsts: Val, i: i64, cm: i64, acc: XaiStrSet) -> XaiStrSet {
    if ((!pairp(dsts)) || (i >= 8) || (cm == 0)) {
        acc
    } else {
        let d = head(dsts);
        let dnm = (if pairp(d) { xav_air_id(head(d)) } else { None });
        let dty = (if (pairp(d) && pairp(tail(d))) { xav_air_id(nth(1, d)) } else { "" });
        let hit = (stringp(dnm) && ((dty == "val") && (!((cm & xav_bit(i)) == 0))));
        xav_a64_gc_mv_call_fix(tail(dsts), al_wrap((i + 1)), cm, (if al_truthy(&(hit)) { map_put(acc, dnm, true) } else { acc }))
    }
}

/// Scan prologue/preheader `imap[k..lim)` tracking regs/slots holding `rstr` (`sp` set: reg `0..29` or `1000-off` for
/// `[x29+off]`) and regs/slots holding `sat_sub([rstr + 6], slack)` (`lm` map: key -> slack `>= 0`).
// local
fn xav_a64_bcs_scan_len(imap: Vec<Val>, k: i64, lim: i64, sp: XaiIntIntMap, lm: XaiIntIntMap) -> XaiIntIntMap {
    if (k >= lim) {
        lm
    } else {
        let ins = al_at(imap, k);
        let op = head(ins);
        if (al_eq(op, sym("ldur-x")) &&
            (xav_i3(ins) == 6) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            sp.contains_key(xav_i2(ins))) {
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, map_del(sp, xav_i1(ins)), map_put(lm, xav_i1(ins), 0))
        } else if (al_eq(op, sym("ldur-x")) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0)) {
            let d = xav_i1(ins);
            let sk = al_wrap((1000 - xav_i3(ins)));
            let sp1 = (if sp.contains_key(sk) { map_put(sp, d, 1) } else { map_del(sp, d) });
            let lm1 = (if lm.contains_key(sk) { map_put(lm, d, lm.get(sk)) } else { map_del(lm, d) });
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, sp1, lm1)
        } else if (al_eq(op, sym("stur-x")) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0)) {
            let s = xav_i1(ins);
            let sk = al_wrap((1000 - xav_i3(ins)));
            let sp1 = (if sp.contains_key(s) { map_put(sp, sk, 1) } else { map_del(sp, sk) });
            let lm1 = (if lm.contains_key(s) { map_put(lm, sk, lm.get(s)) } else { map_del(lm, sk) });
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, sp1, lm1)
        } else if (al_eq(op, sym("ldp-off")) &&
            (xav_i3(ins) == 29) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) < 0)) {
            let r0 = xav_i1(ins);
            let r1 = xav_i2(ins);
            let o0 = al_wrap((8 * xav_i4(ins)));
            let k0 = al_wrap((1000 - o0));
            let k1 = al_wrap((1000 - al_wrap((o0 + 8))));
            let sp0 = (if sp.contains_key(k0) { map_put(sp, r0, 1) } else { map_del(sp, r0) });
            let sp1 = (if sp.contains_key(k1) { map_put(sp0, r1, 1) } else { map_del(sp0, r1) });
            let lm0 = (if lm.contains_key(k0) { map_put(lm, r0, lm.get(k0)) } else { map_del(lm, r0) });
            let lm1 = (if lm.contains_key(k1) { map_put(lm0, r1, lm.get(k1)) } else { map_del(lm0, r1) });
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, sp1, lm1)
        } else if (al_eq(op, sym("stp-off")) &&
            (xav_i3(ins) == 29) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) < 0)) {
            let r0 = xav_i1(ins);
            let r1 = xav_i2(ins);
            let o0 = al_wrap((8 * xav_i4(ins)));
            let k0 = al_wrap((1000 - o0));
            let k1 = al_wrap((1000 - al_wrap((o0 + 8))));
            let sp0 = (if sp.contains_key(r0) { map_put(sp, k0, 1) } else { map_del(sp, k0) });
            let sp1 = (if sp.contains_key(r1) { map_put(sp0, k1, 1) } else { map_del(sp0, k1) });
            let lm0 = (if lm.contains_key(r0) { map_put(lm, k0, lm.get(r0)) } else { map_del(lm, k0) });
            let lm1 = (if lm.contains_key(r1) { map_put(lm0, k1, lm.get(r1)) } else { map_del(lm0, k1) });
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, sp1, lm1)
        } else if (al_eq(op, sym("mov-rr")) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            al_truthy(&(fixnump(xav_i2(ins))))) {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let sp1 = (if sp.contains_key(s) { map_put(sp, d, 1) } else { map_del(sp, d) });
            let lm1 = (if lm.contains_key(s) { map_put(lm, d, lm.get(s)) } else { map_del(lm, d) });
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, sp1, lm1)
        } else if (al_eq(op, sym("csel")) &&
            (xav_i3(ins) == 31) &&
            (((xav_i4(ins) == "cs") &&
                    (k >= 2) &&
                    al_truthy(&({
                        let i1 = al_at(imap, al_wrap((k - 1)));
                        let i2 = al_at(imap, al_wrap((k - 2)));
                        if al_eq(head(i1), sym("sub-i")) {
                            if (xav_i1(i1) == xav_i2(ins)) {
                                if al_truthy(&(fixnump(xav_i3(i1)))) {
                                    (
                                        (xav_i3(i1) > 0) &&
                                        (
                                            al_eq(head(i2), sym("cmp-i")) &&
                                            ((xav_i1(i2) == xav_i2(i1)) && ((xav_i2(i2) == xav_i3(i1)) && lm.contains_key(xav_i2(i1))))
                                        )
                                    )
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    }))) ||
                ((xav_i4(ins) == "ne") &&
                    (k >= 4) &&
                    al_truthy(&({
                        let i1 = al_at(imap, al_wrap((k - 1)));
                        let i2 = al_at(imap, al_wrap((k - 2)));
                        let i3 = al_at(imap, al_wrap((k - 3)));
                        let i4 = al_at(imap, al_wrap((k - 4)));
                        if al_eq(head(i1), sym("cmp-i")) {
                            if (xav_i2(i1) == 0) {
                                if al_eq(head(i3), sym("cset")) {
                                    if (xav_i1(i3) == xav_i1(i1)) {
                                        if (xav_i2(i3) == "cs") {
                                            if al_eq(head(i2), sym("sub-i")) {
                                                if (xav_i1(i2) == xav_i2(ins)) {
                                                    if al_truthy(&(fixnump(xav_i3(i2)))) {
                                                        (
                                                            (xav_i3(i2) > 0) &&
                                                            (
                                                                al_eq(head(i4), sym("cmp-i")) &&
                                                                ((xav_i1(i4) == xav_i2(i2)) && ((xav_i2(i4) == xav_i3(i2)) && lm.contains_key(xav_i2(i2))))
                                                            )
                                                        )
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    }))))) {
            let d = xav_i1(ins);
            let subi = al_at(imap, (if (xav_i4(ins) == "cs") { al_wrap((k - 1)) } else { al_wrap((k - 2)) }));
            let sl = al_wrap((lm.get(xav_i2(subi)) + xav_i3(subi)));
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, map_del(sp, d), map_put(lm, d, sl))
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
                true
            } else {
                None
            }
        })) {
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, xav_a64_bcs_del_caller(sp, 0), xav_a64_bcs_del_caller(lm, 0))
        } else {
            let wm = xav_a64_gpr_write_mask(ins);
            xav_a64_bcs_scan_len(imap, al_wrap((k + 1)), lim, xav_a64_bcs_del_mask(sp, wm, 0), xav_a64_bcs_del_mask(lm, wm, 0))
        }
    }
}

/// Delete caller-saved GPR keys `0..18` from `m`.
// local
fn xav_a64_bcs_del_caller(m: XaiIntIntMap, r: i64) -> XaiIntIntMap {
    if (r >= 19) {
        m
    } else {
        xav_a64_bcs_del_caller((if m.contains_key(r) { map_del(m, r) } else { m }), al_wrap((r + 1)))
    }
}

/// Delete GPR keys `0..29` set in bitmask `wm` from `m`.
// local
fn xav_a64_bcs_del_mask(m: XaiIntIntMap, wm: i64, r: i64) -> XaiIntIntMap {
    if ((wm == 0) || (r >= 30)) {
        m
    } else if (!((wm & xav_bit(r)) == 0)) {
        xav_a64_bcs_del_mask((if m.contains_key(r) { map_del(m, r) } else { m }), wm, al_wrap((r + 1)))
    } else {
        xav_a64_bcs_del_mask(m, wm, al_wrap((r + 1)))
    }
}

/// Scan backward `imap[j..lim)` (stopping on any write to `rlen`, label, or call) for `(ldur-x rlen 29 off)` in `lm`.
// local
fn xav_a64_bcs_find_rlen_ld(imap: Vec<Val>, j: i64, lim: i64, rlen: i64, lm: XaiIntIntMap) -> i64 {
    if (j < lim) {
        -1
    } else {
        let p = al_at(imap, j);
        let op = head(p);
        if (al_eq(op, sym("ldur-x")) &&
            (xav_i1(p) == rlen) &&
            (xav_i2(p) == 29) &&
            al_truthy(&(fixnump(xav_i3(p)))) &&
            (xav_i3(p) < 0) &&
            lm.contains_key(al_wrap((1000 - xav_i3(p))))) {
            lm.get(al_wrap((1000 - xav_i3(p))))
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            -1
        } else if (!((xav_a64_gpr_write_mask(p) & xav_bit(rlen)) == 0)) {
            -1
        } else {
            xav_a64_bcs_find_rlen_ld(imap, al_wrap((j - 1)), lim, rlen, lm)
        }
    }
}

/// Resolve string-length slack (`>= 0`) of register `rlen` at `imap[k]` using `lm` (directly or via `(ldur-x rlen 29 off)`).
// local
fn xav_a64_bcs_rlen_slack(imap: Vec<Val>, k: i64, rlen: i64, lm: XaiIntIntMap) -> i64 {
    if lm.contains_key(rlen) {
        lm.get(rlen)
    } else {
        xav_a64_bcs_find_rlen_ld(imap, al_wrap((k - 1)), (if (al_wrap((k - 10)) > 0) { al_wrap((k - 10)) } else { 0 }), rlen, lm)
    }
}

/// Find the tagged fixnum source register `rfix` of `(sbfm didx rfix 3 63)` in `imap[j..lim)` without overwriting `didx`.
// local
fn xav_a64_bcs_fix_src(imap: Vec<Val>, j: i64, lim: i64, didx: i64) -> i64 {
    if (j < lim) {
        -1
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("sbfm")) &&
            (xav_i1(ins) == didx) &&
            (xav_i3(ins) == 3) &&
            (xav_i4(ins) == 63) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) < 28)) {
            xav_i2(ins)
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            -1
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(didx)) == 0)) {
            -1
        } else {
            xav_a64_bcs_fix_src(imap, al_wrap((j - 1)), lim, didx)
        }
    }
}

/// Find sole branch targeting `lbl` in `imap[k..n)` (`-1` if none, `-2` if multiple).
// local
fn xav_a64_bcs_sole_br(imap: Vec<Val>, k: i64, n: i64, lbl: Val, found: i64) -> i64 {
    if (k >= n) {
        found
    } else {
        let ins = al_at(imap, k);
        let op = head(ins);
        let tg = {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
                xav_i1(ins)
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
                xav_i2(ins)
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                xav_i3(ins)
            } else {
                None
            }
        };
        if ((!tg.is_none()) && (tg == lbl)) {
            if (found >= 0) {
                -2
            } else {
                xav_a64_bcs_sole_br(imap, al_wrap((k + 1)), n, lbl, k)
            }
        } else {
            xav_a64_bcs_sole_br(imap, al_wrap((k + 1)), n, lbl, found)
        }
    }
}

/// Scan backward `j..lim` for `(cmp-r didx rlen); (bcond "cs" _)` (and optional `+M` high-byte check) proving
/// `0 <= didx` and `didx + req < len(rstr)`. `has-lo` tracks `didx < len`, `max-m` tracks proved margin `>= req`.
// local
fn xav_a64_bcs_find_chk(imap: Vec<Val>, j: i64, lim: i64, didx: i64, rfix: i64, req: i64, lm: XaiIntIntMap, has_lo: bool, max_m: i64, allow_lbl: bool) -> bool {
    if (al_truthy(&(has_lo)) && (max_m >= req)) {
        true
    } else if (j < lim) {
        None
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("bcond")) &&
            (xav_i1(ins) == "cs") &&
            (j > 0) &&
            al_eq(head(al_at(imap, al_wrap((j - 1)))), sym("cmp-r")) &&
            al_truthy(&(fixnump(xav_i2(al_at(imap, al_wrap((j - 1)))))))) {
            let ci = al_at(imap, al_wrap((j - 1)));
            let r1 = xav_i1(ci);
            let sl = xav_a64_bcs_rlen_slack(imap, al_wrap((j - 1)), xav_i2(ci), lm);
            let ak = if ((j >= 3) &&
                    al_eq(head(al_at(imap, al_wrap((j - 2)))), sym("ldur-x")) &&
                    (xav_i1(al_at(imap, al_wrap((j - 2)))) == xav_i2(ci))) {
                al_wrap((j - 3))
            } else {
                al_wrap((j - 2))
            };
            if ((sl >= 0) && (r1 == didx)) {
                xav_a64_bcs_find_chk(imap, al_wrap((j - 2)), lim, didx, rfix, req, lm, true, (if (sl > max_m) { sl } else { max_m }), allow_lbl)
            } else if ((sl >= 0) &&
                (ak >= 0) &&
                al_eq(head(al_at(imap, ak)), sym("add-i")) &&
                (xav_i1(al_at(imap, ak)) == r1) &&
                (xav_i2(al_at(imap, ak)) == didx) &&
                al_truthy(&(fixnump(xav_i3(al_at(imap, ak))))) &&
                (xav_i3(al_at(imap, ak)) > 0)) {
                let m1 = al_wrap((sl + xav_i3(al_at(imap, ak))));
                xav_a64_bcs_find_chk(imap, al_wrap((ak - 1)), lim, didx, rfix, req, lm, has_lo, (if (m1 > max_m) { m1 } else { max_m }), allow_lbl)
            } else if ((sl >= 0) &&
                (rfix >= 0) &&
                (j >= 3) &&
                al_eq(head(al_at(imap, al_wrap((j - 2)))), sym("sbfm")) &&
                (xav_i1(al_at(imap, al_wrap((j - 2)))) == r1) &&
                (xav_i3(al_at(imap, al_wrap((j - 2)))) == 3) &&
                (xav_i4(al_at(imap, al_wrap((j - 2)))) == 63) &&
                al_eq(head(al_at(imap, al_wrap((j - 3)))), sym("add-i")) &&
                (xav_i1(al_at(imap, al_wrap((j - 3)))) == xav_i2(al_at(imap, al_wrap((j - 2))))) &&
                (xav_i2(al_at(imap, al_wrap((j - 3)))) == rfix) &&
                al_truthy(&(fixnump(xav_i3(al_at(imap, al_wrap((j - 3))))))) &&
                (xav_i3(al_at(imap, al_wrap((j - 3)))) > 0) &&
                ((xav_i3(al_at(imap, al_wrap((j - 3)))) & 7) == 0)) {
                let m1 = al_wrap((sl + (xav_i3(al_at(imap, al_wrap((j - 3)))) >> 3)));
                xav_a64_bcs_find_chk(imap, al_wrap((j - 4)), lim, didx, rfix, req, lm, has_lo, (if (m1 > max_m) { m1 } else { max_m }), allow_lbl)
            } else {
                xav_a64_bcs_find_chk(imap, al_wrap((j - 1)), lim, didx, rfix, req, lm, has_lo, max_m, allow_lbl)
            }
        } else if (al_eq(op, sym("lbl")) && al_truthy(&(allow_lbl)) && (req == 0)) {
            xav_a64_bcs_find_chk(imap, al_wrap((j - 1)), lim, didx, rfix, req, lm, has_lo, max_m, None)
        } else if (al_eq(op, sym("lbl")) &&
            al_truthy(&(allow_lbl)) &&
            (!al_truthy(&(has_lo))) &&
            (max_m >= req) &&
            (j > 0) &&
            al_truthy(&({
                let __xar_case_k = head(al_at(imap, al_wrap((j - 1))));
                if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                    true
                } else {
                    None
                }
            }))) {
            let pj = xav_a64_bcs_sole_br(imap, 0, imap.len(), xav_i1(ins), -1);
            if (pj > 0) {
                xav_a64_bcs_find_chk(imap, al_wrap((pj - 1)), (if (al_wrap((pj - 12)) > 0) { al_wrap((pj - 12)) } else { 0 }), didx, -1, 0, lm, None, -1, None)
            } else {
                None
            }
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            None
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(didx)) == 0)) {
            if ((req == 0) &&
                al_eq(op, sym("add-i")) &&
                (xav_i1(ins) == didx) &&
                al_truthy(&(fixnump(xav_i2(ins)))) &&
                al_truthy(&(fixnump(xav_i3(ins)))) &&
                (xav_i3(ins) >= 1) &&
                (xav_i3(ins) <= 8)) {
                xav_a64_bcs_find_chk(imap, al_wrap((j - 1)), lim, xav_i2(ins), -1, xav_i3(ins), lm, None, -1, None)
            } else {
                None
            }
        } else {
            xav_a64_bcs_find_chk(imap, al_wrap((j - 1)), lim, didx, rfix, req, lm, has_lo, max_m, allow_lbl)
        }
    }
}

/// Find `(add-i base rstr 13/14)` in `imap[j..lim)` without intervening write to `base` or call, returning `(values pos rstr off)`.
// local
fn xav_a64_bcs_find_base(imap: Vec<Val>, j: i64, lim: i64, base: i64, w: i64) -> (i64, i64, i64) {
    if (j < lim) {
        (-1, -1, 0)
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("add-i")) &&
            (xav_i1(ins) == base) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) < 28) &&
            ((xav_i3(ins) == 14) || ((xav_i3(ins) == 13) && (w == 8)))) {
            (j, xav_i2(ins), xav_i3(ins))
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            (-1, -1, 0)
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(base)) == 0)) {
            (-1, -1, 0)
        } else {
            xav_a64_bcs_find_base(imap, al_wrap((j - 1)), lim, base, w)
        }
    }
}

/// Find the entry register `s` copied into `rstr` via `(mov-rr rstr s)` or `(stur-x s 29 ssl)` in `imap[k..lim)`.
// local
fn xav_a64_bcs_orig_reg(imap: Vec<Val>, k: i64, lim: i64, rstr: i64, ssl: i64) -> i64 {
    if (k >= lim) {
        -1
    } else {
        let ins = al_at(imap, k);
        let op = head(ins);
        if ((ssl == 0) &&
            al_eq(op, sym("mov-rr")) &&
            (xav_i1(ins) == rstr) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 8)) {
            xav_i2(ins)
        } else if ((ssl < 0) &&
            al_eq(op, sym("stur-x")) &&
            (xav_i2(ins) == 29) &&
            (xav_i3(ins) == ssl) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            (xav_i1(ins) < 8)) {
            xav_i1(ins)
        } else if ((ssl < 0) &&
            al_eq(op, sym("stp-off")) &&
            (xav_i3(ins) == 29) &&
            al_truthy(&(fixnump(xav_i4(ins))))) {
            let o0 = al_wrap((8 * xav_i4(ins)));
            let sr = (if (o0 == ssl) { xav_i1(ins) } else { (if (al_wrap((o0 + 8)) == ssl) { xav_i2(ins) } else { -1 }) });
            if (al_truthy(&(fixnump(sr))) && (sr >= 0) && (sr < 8)) {
                sr
            } else if (al_truthy(&(fixnump(sr))) &&
                (sr >= 8) &&
                (k > 0) &&
                al_eq(head(al_at(imap, al_wrap((k - 1)))), sym("ldur-x")) &&
                (xav_i1(al_at(imap, al_wrap((k - 1)))) == sr) &&
                (xav_i2(al_at(imap, al_wrap((k - 1)))) == 29) &&
                al_truthy(&(fixnump(xav_i3(al_at(imap, al_wrap((k - 1))))))) &&
                (xav_i3(al_at(imap, al_wrap((k - 1)))) < 0)) {
                xav_a64_bcs_orig_reg(imap, 0, k, rstr, xav_i3(al_at(imap, al_wrap((k - 1)))))
            } else {
                xav_a64_bcs_orig_reg(imap, al_wrap((k + 1)), lim, rstr, ssl)
            }
        } else {
            xav_a64_bcs_orig_reg(imap, al_wrap((k + 1)), lim, rstr, ssl)
        }
    }
}

/// True when `sub` is a tag-5 vector subtype whose `[rb + 3]` word is an immutable 64-bit integer element count.
// local
fn xav_a64_sa_vec_sub_p(sub: Val) -> bool {
    if al_truthy(&(fixnump(sub))) {
        (
            (sub == 56) ||
            ((sub == 88) || ((sub == 104) || ((sub == 136) || ((sub == 184) || (sub == 248)))))
        )
    } else {
        None
    }
}

/// Backward scan in `[lo, k]` confirming straight-line dominating `(and-bm t2 rb 0 2; cmp-i t2 5; bcond ne)` and
/// `(ldur-x t rb -5; and-bm t t 61 4; cmp-i t vec-sub; bcond ne)` guards on `rb` with no intervening label, call,
/// store, or write to `rb`.
// local
fn xav_a64_sa_vec_len_guard_p(imap: Vec<Val>, k: i64, lo: i64, rb: i64, sub_ok: bool) -> bool {
    if (k < lo) {
        None
    } else {
        let ins = al_at(imap, k);
        let op = head(ins);
        if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rh") {
                true
            } else {
                None
            }
        })) {
            None
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(rb)) == 0)) {
            None
        } else if ((!al_truthy(&(sub_ok))) &&
            (k >= 3) &&
            al_eq(op, sym("bcond")) &&
            (xav_i1(ins) == "ne") &&
            al_truthy(&({
                let i1 = al_at(imap, al_wrap((k - 1)));
                let i2 = al_at(imap, al_wrap((k - 2)));
                let i3 = al_at(imap, al_wrap((k - 3)));
                if al_eq(head(i1), sym("cmp-i")) {
                    if al_truthy(&(xav_a64_sa_vec_sub_p(xav_i2(i1)))) {
                        {
                            let t1 = xav_i1(i1);
                            if al_truthy(&(fixnump(t1))) {
                                (
                                    (t1 >= 0) &&
                                    (
                                        (t1 < 30) &&
                                        (
                                            (!(t1 == rb)) &&
                                            (
                                                al_eq(head(i2), sym("and-bm")) &&
                                                (
                                                    (xav_i1(i2) == t1) &&
                                                    (
                                                        (xav_i2(i2) == t1) &&
                                                        (
                                                            (xav_i3(i2) == 61) &&
                                                            (
                                                                (xav_i4(i2) == 4) &&
                                                                (
                                                                    al_eq(head(i3), sym("ldur-x")) &&
                                                                    ((xav_i1(i3) == t1) && ((xav_i2(i3) == rb) && (xav_i3(i3) == -5)))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            xav_a64_sa_vec_len_guard_p(imap, al_wrap((k - 4)), lo, rb, true)
        } else if (al_truthy(&(sub_ok)) &&
            (k >= 2) &&
            al_eq(op, sym("bcond")) &&
            (xav_i1(ins) == "ne") &&
            al_truthy(&({
                let i1 = al_at(imap, al_wrap((k - 1)));
                let i2 = al_at(imap, al_wrap((k - 2)));
                if al_eq(head(i1), sym("cmp-i")) {
                    if (xav_i2(i1) == 5) {
                        {
                            let t2 = xav_i1(i1);
                            if al_truthy(&(fixnump(t2))) {
                                (
                                    (t2 >= 0) &&
                                    (
                                        (t2 < 30) &&
                                        (
                                            (!(t2 == rb)) &&
                                            (
                                                al_eq(head(i2), sym("and-bm")) &&
                                                ((xav_i1(i2) == t2) && ((xav_i2(i2) == rb) && ((xav_i3(i2) == 0) && (xav_i4(i2) == 2))))
                                            )
                                        )
                                    )
                                )
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            true
        } else {
            xav_a64_sa_vec_len_guard_p(imap, al_wrap((k - 1)), lo, rb, sub_ok)
        }
    }
}

/// True when `(ldur-x d rb 6)` reads a verified-AIR-L string length word, or `(ldur-x d rb 3)` reads a length word
/// of a straight-line tag-5 vector-subtype-guarded register (never frame/TCB/sp-off).
pub fn xav_a64_sa_str_len_ld_p(op: Symbol, off: i64, rb: Val, xlens: XaiStrIntMap, spm: i64, tcm: i64, sp_off: Val, imap: Vec<Val>, idx: i64) -> bool {
    if al_eq(op, sym("ldur-x")) {
        if al_truthy(&(fixnump(rb))) {
            if (rb >= 0) {
                if (rb < 28) {
                    if (((spm | tcm) & xav_bit(rb)) == 0) {
                        if (sp_off.is_none() || (!sp_off.contains_key(rb))) {
                            if ((off == 6) && (xlens.len() > 0)) {
                                true
                            } else {
                                if (off == 3) {
                                    if (idx > 5) {
                                        xav_a64_sa_vec_len_guard_p(imap, al_wrap((idx - 1)), (if (al_wrap((idx - 24)) > 0) { al_wrap((idx - 24)) } else { 0 }), rb, None)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// Compute tag-7 fixnum-proven mask for `(and-bm rd rn 0 2)`: for in-place `rd == rn`, expand live copies of `rn`
/// before `rd` is overwritten and clear `rd`'s own bit.
pub fn xav_a64_gc_andbm_t7_mask(rd: i64, rn: i64, om: XaiIntIntMap, exp_m: i64) -> i64 {
    let b = ((if (rd == rn) { exp_m } else { xav_bit(rn) }) | al_map_get_or(om, rn, 0));
    if ((rd >= 0) && (rd < 31)) {
        (b & (xav_bit(rd) ^ -1))
    } else {
        b
    }
}

/// Drop or narrow `orr-m` entries affected by GPR write mask `wm` (narrowing `700..780` tag-test bitmasks when only
/// a subset of tested registers is overwritten, and deleting when the tag/boolean register itself is written).
pub fn xav_a64_gc_orrm_kill(ks: Vec<Val>, om: XaiIntIntMap, wm: i64) -> XaiIntIntMap {
    if ks.is_none() {
        om
    } else {
        let k = head(ks);
        let v = om.get(k);
        if (((k >= 700) && (k < 731)) || ((k >= 750) && (k < 781))) {
            let r = (if (k >= 750) { al_wrap((k - 750)) } else { al_wrap((k - 700)) });
            if (!((wm & xav_bit(r)) == 0)) {
                xav_a64_gc_orrm_kill(tail(ks), map_del(om, k), wm)
            } else if (!((wm & v) == 0)) {
                let nv = (v & (wm ^ -1));
                xav_a64_gc_orrm_kill(tail(ks), (if (nv == 0) { map_del(om, k) } else { map_put(om, k, nv) }), wm)
            } else {
                xav_a64_gc_orrm_kill(tail(ks), om, wm)
            }
        } else {
            let hit = (if ((k >= 600) && (k < 631)) { (
                (!((wm & xav_bit(al_wrap((k - 600)))) == 0)) ||
                (
                    ((v >= 10) && ((v <= 40) && (!((wm & xav_bit(al_wrap((v - 10)))) == 0)))) ||
                    ((v >= 50) && ((v <= 80) && (!((wm & xav_bit(al_wrap((v - 50)))) == 0))))
                )
            ) } else { (if (k == 640) { ((!((wm & xav_bit((v >> 5))) == 0)) || (!((wm & xav_bit((v & 31))) == 0))) } else { (if ((k >= 512) && (k < 543)) { (!((wm & xav_bit(al_wrap((k - 512)))) == 0)) } else { (if ((k >= 800) && (k < 831)) { (!((wm & xav_bit(al_wrap((k - 800)))) == 0)) } else { (if ((k >= 256) && (k < 287)) { ((!((wm & xav_bit(al_wrap((k - 256)))) == 0)) || (!((wm & xav_bit(v)) == 0))) } else { (if ((k >= 64) && (k < 95)) { (!((wm & xav_bit(al_wrap((k - 64)))) == 0)) } else { (if ((k == 130) || (k == 132)) { (!((wm & xav_bit(v)) == 0)) } else { (if ((k >= 0) && (k < 31)) { ((!((wm & xav_bit(k)) == 0)) || (!((wm & v) == 0))) } else { None }) }) }) }) }) }) }) });
            xav_a64_gc_orrm_kill(tail(ks), (if al_truthy(&(hit)) { map_del(om, k) } else { om }), wm)
        }
    }
}

/// Intersect two `orr-m` maps at a CFG join: bitmask-intersect `700..780` tag-proof sets, exact-match all other keys.
pub fn xav_a64_gc_om_inter(ks: Vec<Val>, a: XaiIntIntMap, b: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (!b.contains_key(k)) {
            xav_a64_gc_om_inter(tail(ks), a, b, acc)
        } else {
            let va = a.get(k);
            let vb = b.get(k);
            if (((k >= 700) && (k < 731)) || ((k >= 750) && (k < 781))) {
                let nv = (va & vb);
                xav_a64_gc_om_inter(tail(ks), a, b, (if (nv == 0) { acc } else { map_put(acc, k, nv) }))
            } else if (va == vb) {
                xav_a64_gc_om_inter(tail(ks), a, b, map_put(acc, k, va))
            } else {
                xav_a64_gc_om_inter(tail(ks), a, b, acc)
            }
        }
    }
}

/// Preserve callee-saved (`x19..x25`, mask `66584576`) `700..780` tag-proof entries across a call (ABI preserves
/// `x19..x25`, and GC relocation preserves low 3 tag bits of `x19..x22`).
pub fn xav_a64_gc_om_call_keep(ks: Vec<Val>, om: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (((k >= 719) && (k <= 725)) || ((k >= 769) && (k <= 775))) {
            let nv = (om.get(k) & 66584576);
            xav_a64_gc_om_call_keep(tail(ks), om, (if (nv == 0) { acc } else { map_put(acc, k, nv) }))
        } else {
            xav_a64_gc_om_call_keep(tail(ks), om, acc)
        }
    }
}

/// Record `cset rd eq/ne` tag-test boolean provenance in `om[750+rd]` (`eq`) or `om[700+rd]` (`ne`) when `st0` holds
/// an active NZCV fixnum test (`cinv == -1`, `cfxm != 0`), clearing `rd`'s own bit from the proven register mask.
pub fn xav_a64_gc_cset_om(st0: Vec<Val>, s1: Vec<Val>, rd: i64, cc: Val) -> Vec<Val> {
    let cfxm = al_at(st0, 12);
    let cinv = al_at(st0, 13);
    if ((cinv == -1) && (!(cfxm == 0)) && (rd >= 0) && (rd < 31) && stringp(cc)) {
        let fm = (cfxm & (xav_bit(rd) ^ -1));
        if (fm == 0) {
            s1
        } else if ((cc == "eq") || (cc == "e")) {
            map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((750 + rd)), fm))
        } else if (cc == "ne") {
            map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((700 + rd)), fm))
        } else {
            s1
        }
    } else {
        s1
    }
}

/// Upgrade a proven-tagged stack slot `[x29 + w]` (`sl[w] == 1`) to `3` (`pfix`) on a proven `(slot & 7) == 0` edge.
pub fn xav_a64_gc_refine_slot_pfix(st: Vec<Val>, w: i64) -> Vec<Val> {
    if ((w <= -16) && ((w & 7) == 0) && (al_map_get_or(al_at(st, 8), w, 2) == 1)) {
        map_put(st, 8, map_put(al_at(st, 8), w, 3))
    } else {
        st
    }
}

/// Refine an NZCV stack-slot tag-test (`om[850] == w`) to `pfix` on a matching `bcond` edge (`eq` taken / `ne` fallthrough).
pub fn xav_a64_gc_bcond_slot_pfix(st: Vec<Val>, top: Symbol, ok_p: bool) -> Vec<Val> {
    if (al_eq(top, sym("bcond")) && al_truthy(&(ok_p)) && (al_at(st, 15)).contains_key(850)) {
        xav_a64_gc_refine_slot_pfix(st, (al_at(st, 15)).get(850))
    } else {
        st
    }
}

/// Record GPR tag-test (`om[700+rd] = fm`) and stack-slot tag-test (`om[800+rd] = w` from `om[512+rn]`) after `and-bm rd rn 0 2`.
pub fn xav_a64_gc_andbm_slot_om(s1: Vec<Val>, om: XaiIntIntMap, is_t7: bool, rd: i64, rn: i64, fm: i64) -> Vec<Val> {
    if (!((rd >= 0) && (rd < 31))) {
        s1
    } else {
        let m0 = al_at(s1, 15);
        let m1 = (if (!(fm == 0)) { map_put(m0, al_wrap((700 + rd)), fm) } else { m0 });
        let sw = if (al_truthy(&(is_t7)) && (rn >= 0) && (rn < 31) && om.contains_key(al_wrap((512 + rn)))) {
            om.get(al_wrap((512 + rn)))
        } else {
            0
        };
        let m2 = (if ((sw <= -16) && ((sw & 7) == 0)) { map_put(m1, al_wrap((800 + rd)), sw) } else { m1 });
        if al_eq(m2, m0) {
            s1
        } else {
            map_put(s1, 15, m2)
        }
    }
}

/// Update NZCV stack-slot tag-test `om[850]` on a flag-setting instruction: bind `om[800+r]` on `cmp-i r 0`, else clear.
pub fn xav_a64_gc_cmp_slot_om(om: XaiIntIntMap, op: Symbol, r: Val, imm: Val) -> XaiIntIntMap {
    if (al_eq(op, sym("cmp-i")) &&
        (imm == 0) &&
        al_truthy(&(fixnump(r))) &&
        (r >= 0) &&
        (r < 31) &&
        om.contains_key(al_wrap((800 + r)))) {
        map_put(om, 850, om.get(al_wrap((800 + r))))
    } else if om.contains_key(850) {
        map_del(om, 850)
    } else {
        om
    }
}

/// True when `ins` at `imap[i]` is either an `ro` string load or a verified-AIR-L in-bounds tag-2 string payload read.
pub fn xav_a64_sa_str_pay_ld_p(op: Symbol, ins: Vec<Val>, imap: Vec<Val>, i: i64, sp_off: Val, xlens: XaiStrIntMap) -> bool {
    if (al_eq(op, sym("ldr-rb")) ||
            al_eq(op, sym("ldr-rx")) ||
            al_eq(op, sym("ldr-rw")) ||
            al_eq(op, sym("ldr-rh"))) {
        al_or(
            xav_a64_ro_sa_load_ok_p(ins, sp_off),
            || if (xlens.len() > 0) {
                if (xav_i4(ins) == 0) {
                    xav_a64_sa_bc_str_read_p(imap, i, xav_i2(ins), xav_i3(ins), xav_a64_load_width(op))
                } else {
                    None
                }
            } else {
                None
            }
        )
    } else {
        None
    }
}

/// True when `(ldr-r{b,h,w,x} d base didx 0)` at `imap[idx]` is a proven in-bounds read of a tag-2 string's UTF-8 payload
/// (`base = rstr + 14` with `didx + w - 1 < [rstr + 6]`, or `base = rstr + 13` with `w == 8` and `didx + 6 < [rstr + 6]`).
pub fn xav_a64_sa_bc_str_read_p(imap: Vec<Val>, idx: i64, base: i64, didx: i64, w: i64) -> bool {
    if ((idx < 3) || (base < 0) || (base >= 28) || (didx < 0) || (didx >= 30) || (base == didx)) {
        None
    } else {
        let (jb, rstr, off) = xav_a64_bcs_find_base(imap, al_wrap((idx - 1)), (if (al_wrap((idx - 80)) > 0) { al_wrap((idx - 80)) } else { 0 }), base, w);
        if (jb < 1) {
            None
        } else {
            let req = (if (off == 13) { 6 } else { al_wrap((w - 1)) });
            let pv = al_at(imap, al_wrap((jb - 1)));
            let ssl = if (al_eq(head(pv), sym("ldur-x")) &&
                    (xav_i1(pv) == rstr) &&
                    (xav_i2(pv) == 29) &&
                    al_truthy(&(fixnump(xav_i3(pv)))) &&
                    (xav_i3(pv) < 0)) {
                xav_i3(pv)
            } else {
                0
            };
            let oreg = xav_a64_bcs_orig_reg(imap, 0, (if (40 < idx) { 40 } else { idx }), rstr, ssl);
            let sp0a = if (ssl < 0) {
                map_put(HashMap::new(), al_wrap((1000 - ssl)), 1)
            } else {
                map_put(HashMap::new(), rstr, 1)
            };
            let sp0 = (if (oreg >= 0) { map_put(sp0a, oreg, 1) } else { sp0a });
            let lm = xav_a64_bcs_scan_len(imap, 0, (if (100 < idx) { 100 } else { idx }), sp0, HashMap::new());
            if (lm.len() == 0) {
                None
            } else {
                let lim = (if (al_wrap((idx - 16)) > 0) { al_wrap((idx - 16)) } else { 0 });
                let rfix = xav_a64_bcs_fix_src(imap, al_wrap((idx - 1)), (if (al_wrap((idx - 16)) > 0) { al_wrap((idx - 16)) } else { 0 }), didx);
                xav_a64_bcs_find_chk(imap, al_wrap((idx - 1)), lim, didx, rfix, req, lm, None, -1, true)
            }
        }
    }
}

/// True when an `N=0` AArch64 logical bitmask immediate `(immr, imms)` clears all low 3 bits `(w & 7) == 0`.
pub fn xav_a64_gc_bm0_fix_p(immr: i64, imms: i64) -> bool {
    if ((immr < 0) || (immr > 63) || (imms < 0) || (imms > 59)) {
        None
    } else {
        let es = (if (imms < 32) { 32 } else { (if (imms < 48) { 16 } else { (if (imms < 56) { 8 } else { 4 }) }) });
        let m = al_wrap((es - 1));
        let r = (immr & m);
        let s = (imms & m);
        ((r >= 1) && ((r <= al_wrap((es - 3))) && (s < r)))
    }
}

/// True when `(add-r rd r1 r2)` computes `v + 8*k` for verified all-fixnum quote vector `v` and bounds-checked byte offset `8*k`.
pub fn xav_a64_gc_fxv_addr_p(om: XaiIntIntMap, r1: i64, r2: i64) -> bool {
    (
        (r1 >= 0) &&
        (
            (r1 < 31) &&
            (
                (r2 >= 0) &&
                (
                    (r2 < 31) &&
                    (
                        (
                            (al_map_get_or(om, al_wrap((600 + r1)), 0) == 1) &&
                            (al_map_get_or(om, al_wrap((600 + r2)), 0) == al_wrap((50 + r1)))
                        ) ||
                        (
                            (al_map_get_or(om, al_wrap((600 + r2)), 0) == 1) &&
                            (al_map_get_or(om, al_wrap((600 + r1)), 0) == al_wrap((50 + r2)))
                        )
                    )
                )
            )
        )
    )
}

/// Update pending verified-fixvec bounds check `om[640]` on a flag-setting instruction (`cmp-r-lsl ridx rlen 3` sets `ridx*32+rv`; others clear).
pub fn xav_a64_gc_fxv_flag_om(ins: Vec<Val>, om: XaiIntIntMap, pfix: i64) -> XaiIntIntMap {
    let om0 = (if om.contains_key(640) { map_del(om, 640) } else { om });
    let op = head(ins);
    if (al_eq(op, sym("cmp-r-lsl")) &&
        (xav_i3(ins) == 3) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        al_truthy(&(fixnump(xav_i2(ins))))) {
        let ri = xav_i1(ins);
        let rl = xav_i2(ins);
        let lv = (if ((rl >= 0) && (rl < 31)) { al_map_get_or(om0, al_wrap((600 + rl)), 0) } else { 0 });
        if ((lv >= 10) &&
            (lv <= 40) &&
            (ri >= 0) &&
            (ri < 31) &&
            (!(ri == al_wrap((lv - 10)))) &&
            (!((pfix & xav_bit(ri)) == 0))) {
            map_put(om0, 640, (al_wrap((ri << 5)) | al_wrap((lv - 10))))
        } else {
            om0
        }
    } else {
        om0
    }
}

/// Refine `st` on `bcond cc` (`taken-p`: branch taken vs fallthrough) using pending `om[640]` (`ridx < len(rv)*8` unsigned).
pub fn xav_a64_gc_fxv_bcond(st: Vec<Val>, cc: String, taken_p: bool) -> Vec<Val> {
    let om = al_at(st, 15);
    if (!om.contains_key(640)) {
        st
    } else {
        let p = om.get(640);
        let ri = (p >> 5);
        let rv = (p & 31);
        let om0 = map_del(om, 640);
        let ok = if al_truthy(&(taken_p)) {
            ((cc == "cc") || ((cc == "lo") || (cc == "b")))
        } else {
            ((cc == "cs") || ((cc == "hs") || (cc == "ae")))
        };
        map_put(st, 15, if (al_truthy(&(ok)) && (al_map_get_or(om0, al_wrap((600 + rv)), 0) == 1)) {
            map_put(om0, al_wrap((600 + ri)), al_wrap((50 + rv)))
        } else {
            om0
        })
    }
}

/// Evaluate AArch64 condition code `cc` against 4-bit NZCV flags (`N=8, Z=4, C=2, V=1`): 1=true, 0=false, -1=unknown.
pub fn xav_a64_nzcv_cc_eval(cc: String, nzcv: i64) -> i64 {
    let n = (!((nzcv & 8) == 0));
    let z = (!((nzcv & 4) == 0));
    let c = (!((nzcv & 2) == 0));
    let v = (!((nzcv & 1) == 0));
    let nv = al_eq(n, v);
    if ((cc == "eq") || (cc == "e")) {
        if al_truthy(&(z)) {
            1
        } else {
            0
        }
    } else if (cc == "ne") {
        if al_truthy(&(z)) {
            0
        } else {
            1
        }
    } else if ((cc == "cs") || (cc == "hs") || (cc == "ae")) {
        if al_truthy(&(c)) {
            1
        } else {
            0
        }
    } else if ((cc == "cc") || (cc == "lo") || (cc == "b")) {
        if al_truthy(&(c)) {
            0
        } else {
            1
        }
    } else if (cc == "mi") {
        if al_truthy(&(n)) {
            1
        } else {
            0
        }
    } else if (cc == "pl") {
        if al_truthy(&(n)) {
            0
        } else {
            1
        }
    } else if (cc == "vs") {
        if al_truthy(&(v)) {
            1
        } else {
            0
        }
    } else if (cc == "vc") {
        if al_truthy(&(v)) {
            0
        } else {
            1
        }
    } else if ((cc == "hi") || (cc == "a")) {
        if (al_truthy(&(c)) && (!al_truthy(&(z)))) {
            1
        } else {
            0
        }
    } else if ((cc == "ls") || (cc == "be")) {
        if ((!al_truthy(&(c))) || al_truthy(&(z))) {
            1
        } else {
            0
        }
    } else if (cc == "ge") {
        if al_truthy(&(nv)) {
            1
        } else {
            0
        }
    } else if ((cc == "lt") || (cc == "l")) {
        if al_truthy(&(nv)) {
            0
        } else {
            1
        }
    } else if ((cc == "gt") || (cc == "g")) {
        if ((!al_truthy(&(z))) && al_truthy(&(nv))) {
            1
        } else {
            0
        }
    } else if (cc == "le") {
        if (al_truthy(&(z)) || (!al_truthy(&(nv)))) {
            1
        } else {
            0
        }
    } else {
        -1
    }
}

