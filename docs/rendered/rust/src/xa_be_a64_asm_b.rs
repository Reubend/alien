// [Alien pure view (rust) | 115 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Test whether static data label `lbl` names an immutable startup-initialized `.data` constant safe to read speculatively.
// local
fn xa_be_a64_peep_const_data_lbl_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (lbl == "rt_val_t") {
            true
        } else {
            if (lbl == "rt_val_empty_str") {
                true
            } else {
                al_or(
                    if (lbl.len() >= 5) {
                        {
                            let p5 = (&lbl[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                            ((p5 == "xsym_") || ((p5 == "xstr_") || (p5 == "xbig_")))
                        }
                    } else {
                        None
                    },
                    || (
                        (lbl.len() >= 3) &&
                        ((&lbl[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xq_")
                    )
                )
            }
        }
    } else {
        None
    }
}

/// Return the destination GPR `d` (`0..28`, `d != 16`) if `ins` is a pure non-faulting non-flag-setting op reading no `x16`, else `-1`.
// local
fn xa_be_a64_peep_csel_op_dst(ins: Val) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    if (!(numberp(d) && (d >= 0) && (d <= 28) && (!(d == 16)))) {
        -1
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
            d
        } else if __xar_case_k == sym("adr-ldr-x") {
            if al_truthy(&(xa_be_a64_peep_const_data_lbl_p(nth(2, ins)))) {
                d
            } else {
                -1
            }
        } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
            let s = nth(2, ins);
            if ((s >= 0) && (s < 31) && (!(s == 16))) {
                d
            } else {
                -1
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
            let a = nth(2, ins);
            let b = nth(3, ins);
            if ((a >= 0) && (a < 31) && (!(a == 16)) && (b >= 0) && (b < 31) && (!(b == 16))) {
                d
            } else {
                -1
            }
        } else {
            -1
        }
    }
}

/// Classify a pure `csel` diamond arm as `'zero`, `'one`, `'neg1`, `(cons 'reg s)`, or `'op`.
// local
fn xa_be_a64_peep_csel_kind(ins: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("movz")) && (nth(3, ins) == 0) && (nth(2, ins) == 0)) {
        sym("zero")
    } else if (al_eq(op, sym("movz")) && (nth(3, ins) == 0) && (nth(2, ins) == 1)) {
        sym("one")
    } else if (al_eq(op, sym("movn")) && (nth(3, ins) == 0) && (nth(2, ins) == 0)) {
        sym("neg1")
    } else if al_eq(op, sym("mov-rr")) {
        cons(sym("reg"), nth(2, ins))
    } else {
        sym("op")
    }
}

/// Rewrite the destination GPR of a `csel-op-dst`-verified instruction to `nd` (`16`).
// local
fn xa_be_a64_peep_csel_retgt(ins: Val, nd: Val) -> Val {
    cons(head(ins), cons(nd, tail(tail(ins))))
}

/// Decode signed 16-bit immediate from `(movz/movn _ imm 0)`, or nil.
// local
fn xa_be_a64_peep_movw0_val(ins: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("movz")) && (nth(3, ins) == 0)) {
        nth(2, ins)
    } else if (al_eq(op, sym("movn")) && (nth(3, ins) == 0)) {
        al_wrap((-1 - nth(2, ins)))
    } else {
        None
    }
}

/// Build a branchless `csel`/`csinc`/`csinv`/`csneg`/`cset` sequence computing `ins-t` when `cc` holds else `ins-f` into `d`, or nil.
// local
fn xa_be_a64_peep_csel_pair(d: Val, ins_t: Val, ins_f: Val, cc: Val, x16_dead: Val) -> Val {
    let kt = xa_be_a64_peep_csel_kind(ins_t);
    let kf = xa_be_a64_peep_csel_kind(ins_f);
    let inv = xa_be_a64_invert_cc(cc);
    if inv.is_none() {
        None
    } else if (ins_t == ins_f) {
        vec![ins_t]
    } else if (al_eq(kt, sym("one")) && al_eq(kf, sym("zero"))) {
        vec![vec![sym("cset"), d, cc]]
    } else if (al_eq(kt, sym("zero")) && al_eq(kf, sym("one"))) {
        vec![vec![sym("cset"), d, inv]]
    } else if (al_eq(kt, sym("neg1")) && al_eq(kf, sym("zero"))) {
        vec![vec![sym("csinv"), d, 31, 31, inv]]
    } else if (al_eq(kt, sym("zero")) && al_eq(kf, sym("neg1"))) {
        vec![vec![sym("csinv"), d, 31, 31, cc]]
    } else if (pairp(kt) && pairp(kf)) {
        vec![vec![sym("csel"), d, tail(kt), tail(kf), cc]]
    } else if (pairp(kt) && al_eq(kf, sym("zero"))) {
        vec![vec![sym("csel"), d, tail(kt), 31, cc]]
    } else if (al_eq(kt, sym("zero")) && pairp(kf)) {
        vec![vec![sym("csel"), d, 31, tail(kf), cc]]
    } else if (pairp(kt) && al_eq(kf, sym("one"))) {
        vec![vec![sym("csinc"), d, tail(kt), 31, cc]]
    } else if (al_eq(kt, sym("one")) && pairp(kf)) {
        vec![vec![sym("csinc"), d, tail(kf), 31, inv]]
    } else if (pairp(kt) && al_eq(kf, sym("neg1"))) {
        vec![vec![sym("csinv"), d, tail(kt), 31, cc]]
    } else if (al_eq(kt, sym("neg1")) && pairp(kf)) {
        vec![vec![sym("csinv"), d, tail(kf), 31, inv]]
    } else if al_eq(kf, sym("zero")) {
        vec![ins_t, vec![sym("csel"), d, d, 31, cc]]
    } else if al_eq(kt, sym("zero")) {
        vec![ins_f, vec![sym("csel"), d, 31, d, cc]]
    } else if al_eq(kf, sym("one")) {
        vec![ins_t, vec![sym("csinc"), d, d, 31, cc]]
    } else if al_eq(kt, sym("one")) {
        vec![ins_f, vec![sym("csinc"), d, d, 31, inv]]
    } else if al_eq(kf, sym("neg1")) {
        vec![ins_t, vec![sym("csinv"), d, d, 31, cc]]
    } else if al_eq(kt, sym("neg1")) {
        vec![ins_f, vec![sym("csinv"), d, d, 31, inv]]
    } else if al_truthy(&({
        let vt = xa_be_a64_peep_movw0_val(ins_t);
        let vf = xa_be_a64_peep_movw0_val(ins_f);
        (
            (!vt.is_none()) &&
            (
                (!vf.is_none()) &&
                (
                    (vf == al_wrap((vt + 1))) ||
                    ((vt == al_wrap((vf + 1))) || ((vf == al_wrap((0 - vt))) || (vf == al_wrap((-1 - vt)))))
                )
            )
        )
    })) {
        let vt = xa_be_a64_peep_movw0_val(ins_t);
        let vf = xa_be_a64_peep_movw0_val(ins_f);
        if (vf == al_wrap((vt + 1))) {
            vec![ins_t, vec![sym("csinc"), d, d, d, cc]]
        } else if (vt == al_wrap((vf + 1))) {
            vec![ins_f, vec![sym("csinc"), d, d, d, inv]]
        } else if (vf == al_wrap((0 - vt))) {
            vec![ins_t, vec![sym("csneg"), d, d, d, cc]]
        } else {
            vec![ins_t, vec![sym("csinv"), d, d, d, cc]]
        }
    } else if pairp(kf) {
        if (!(tail(kf) == d)) {
            vec![ins_t, vec![sym("csel"), d, d, tail(kf), cc]]
        } else if al_truthy(&(x16_dead)) {
            vec![xa_be_a64_peep_csel_retgt(ins_t, 16), vec![sym("csel"), d, 16, tail(kf), cc]]
        } else {
            None
        }
    } else if pairp(kt) {
        if (!(tail(kt) == d)) {
            vec![ins_f, vec![sym("csel"), d, tail(kt), d, cc]]
        } else if al_truthy(&(x16_dead)) {
            vec![xa_be_a64_peep_csel_retgt(ins_f, 16), vec![sym("csel"), d, tail(kt), 16, cc]]
        } else {
            None
        }
    } else if al_truthy(&(x16_dead)) {
        vec![xa_be_a64_peep_csel_retgt(ins_t, 16), ins_f, vec![sym("csel"), d, 16, d, cc]]
    } else {
        None
    }
}

/// Fold zero-scratch skip-1 conditional updates and full 4/5-instruction non-faulting diamonds (`bcond`, `cbz`/`cbnz`,
/// `tbz`/`tbnz`) into branchless `csel`/`csinc`/`csinv`/`cset` sequences while strictly preserving NZCV, `x16` hygiene, and refcounts.
pub fn xa_be_a64_peep_fold_select_ex(br: Val, r1: Val, tgt: Val, ref_m: Val, back_m: Val, flag_m: Val, x16_ok_p: Val) -> Val {
    let op = head(br);
    if r1.is_none() {
        None
    } else if (al_eq(op, sym("bcond")) && al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(r1), tgt)))) {
        let sel0 = xa_be_a64_peep_branch_select(br, r1, tgt);
        if sel0.is_none() {
            None
        } else {
            cons(vec![sel0], tail(r1))
        }
    } else if (al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt))) &&
        (ref_m.get(tgt) == 1) &&
        (!back_m.contains_key(tgt)) &&
        pairp(tail(r1)) &&
        al_eq(head(head(tail(r1))), sym("b")) &&
        pairp(tail(tail(r1))) &&
        al_eq(head(head(tail(tail(r1)))), sym("lbl")) &&
        (nth(1, head(tail(tail(r1)))) == tgt) &&
        pairp(tail(tail(tail(r1))))) {
        let ins_f = head(r1);
        let lj = nth(1, head(tail(r1)));
        let r3 = tail(tail(tail(r1)));
        let ins_t = head(r3);
        let tail_2 = tail(r3);
        if ((tgt == lj) || (!(al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail_2, lj)))))) {
            None
        } else {
            let d = xa_be_a64_peep_csel_op_dst(ins_f);
            let tpost = xa_be_a64_peep_skip_lbls(tail_2);
            let skip_cmpbr = if (d >= 0) {
                if pairp(tpost) {
                    if (al_eq(head(ins_f), sym("movz")) ||
                            al_eq(head(ins_f), sym("adr-ldr-x")) ||
                            al_eq(head(ins_t), sym("movz")) ||
                            al_eq(head(ins_t), sym("adr-ldr-x"))) {
                        {
                            let ti = head(tpost);
                            (
                                (
                                    al_eq(head(ti), sym("cmp-i")) &&
                                    ((nth(1, ti) == d) && (pairp(tail(tpost)) && al_eq(head(head(tail(tpost))), sym("bcond"))))
                                ) ||
                                ((al_eq(head(ti), sym("cbz")) || al_eq(head(ti), sym("cbnz"))) && (nth(1, ti) == d))
                            )
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if ((d < 0) || al_truthy(&(skip_cmpbr)) || (!(xa_be_a64_peep_csel_op_dst(ins_t) == d))) {
                None
            } else {
                let cond_ok = (if al_eq(op, sym("bcond")) { (if (xa_be_a64_cc_code(nth(1, br)) < 14) { cons(None, nth(1, br)) } else { None }) } else { (if (al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) { {
                    let r = nth(1, br);
                    if ((r >= 0) &&
                        (r <= 28) &&
                        (!(r == 16)) &&
                        al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))) {
                        cons(vec![sym("cmp-i"), r, 0], (if al_eq(op, sym("cbz")) { "eq" } else { "ne" }))
                    } else {
                        None
                    }
                } } else { (if (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) { {
                    let r = nth(1, br);
                    let bit = nth(2, br);
                    if ((r >= 0) &&
                        (r <= 28) &&
                        (!(r == 16)) &&
                        (bit >= 0) &&
                        (bit <= 63) &&
                        al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))) {
                        cons(
                            vec![sym("tst-bm"), r, (al_wrap((64 - bit)) & 63), 0],
                            (if al_eq(op, sym("tbz")) { "eq" } else { "ne" })
                        )
                    } else {
                        None
                    }
                } } else { None }) }) });
                if cond_ok.is_none() {
                    None
                } else {
                    let pre_cmp = head(cond_ok);
                    let cc = tail(cond_ok);
                    let x16_dead = xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12);
                    let seq = xa_be_a64_peep_csel_pair(d, ins_t, ins_f, cc, x16_dead);
                    if seq.is_none() {
                        None
                    } else {
                        cons((if pre_cmp.is_none() { seq } else { cons(pre_cmp, seq) }), tail_2)
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Replace a branch over one register-only assignment with the corresponding conditional select.
/// The fallthrough assignment is not an independent entry point; the join label and NZCV stay intact.
pub fn xa_be_a64_peep_branch_select(br: Val, rest: Val, tgt: Val) -> Val {
    if (al_eq(head(br), sym("bcond")) &&
        pairp(rest) &&
        al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(rest), tgt))) &&
        (xa_be_a64_cc_code(nth(1, br)) < 14)) {
        let ins = head(rest);
        let op = head(ins);
        let d = nth(1, ins);
        let s = nth(2, ins);
        let cc = nth(1, br);
        let __xar_case_k = op;
        if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("add-i") {
            if ((d < 31) && (s < 31) && ((!(al_eq(op, sym("add-i")))) || (nth(3, ins) == 1))) {
                vec![
                    {
                        let __xar_case_k_2 = op;
                        if __xar_case_k_2 == sym("mov-rr") {
                            sym("csel")
                        } else if __xar_case_k_2 == sym("neg-r") {
                            sym("csneg")
                        } else if __xar_case_k_2 == sym("mvn-r") {
                            sym("csinv")
                        } else {
                            sym("csinc")
                        }
                    },
                    d,
                    d,
                    s,
                    cc
                ]
            } else {
                None
            }
        } else if __xar_case_k == sym("movn") || __xar_case_k == sym("movz") {
            if ((d < 31) && (nth(3, ins) == 0) && ((s == 0) || (al_eq(op, sym("movz")) && (s == 1)))) {
                vec![
                    (if al_eq(op, sym("movn")) { sym("csinv") } else { (if (s == 1) { sym("csinc") } else { sym("csel") }) }),
                    d,
                    d,
                    31,
                    cc
                ]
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

/// Exact key-value intersection of two association lists `a1` and `a2`.
pub fn xa_be_a64_peep_al_isect(a1: Val, a2: Val, acc: Val) -> Val {
    if (a1.is_none() || a2.is_none()) {
        acc
    } else {
        let p = head(a1);
        let hit = xa_be_a64_peep_al_get(head(p), a2);
        if ((!hit.is_none()) && (hit == tail(p))) {
            xa_be_a64_peep_al_isect(tail(a1), a2, cons(p, acc))
        } else {
            xa_be_a64_peep_al_isect(tail(a1), a2, acc)
        }
    }
}

/// Intersect two constant-fact alists `(reg . int|'nz)`, preserving exact constants and joining distinct non-zero facts to `'nz`.
pub fn xa_be_a64_peep_const_isect(c1: Val, c2: Val, acc: Val) -> Val {
    if (c1.is_none() || c2.is_none()) {
        acc
    } else {
        let p = head(c1);
        let k = head(p);
        let v1 = tail(p);
        let v2 = xa_be_a64_peep_al_get(k, c2);
        if v2.is_none() {
            xa_be_a64_peep_const_isect(tail(c1), c2, acc)
        } else if (v1 == v2) {
            xa_be_a64_peep_const_isect(tail(c1), c2, cons(p, acc))
        } else if ((al_eq(v1, sym("nz")) || (numberp(v1) && (!(v1 == 0)))) &&
            (al_eq(v2, sym("nz")) || (numberp(v2) && (!(v2 == 0))))) {
            xa_be_a64_peep_const_isect(tail(c1), c2, cons(cons(k, sym("nz")), acc))
        } else {
            xa_be_a64_peep_const_isect(tail(c1), c2, acc)
        }
    }
}

/// Read-only key presence check for single-key alists (`const-m`, `tag-m`).
pub fn xa_be_a64_peep_al_has_key_p(k: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == k) {
        true
    } else {
        xa_be_a64_peep_al_has_key_p(k, tail(al))
    }
}

/// Tail-recursive single-key filter for `const-m`/`tag-m`.
pub fn xa_be_a64_peep_al_del_key_loop(k: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if (head(p) == k) {
            xa_be_a64_peep_al_del_key_loop(k, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_key_loop(k, tail(al), cons(p, acc))
        }
    }
}

/// Remove key `k` from a single-key alist without allocating when `k` is absent.
pub fn xa_be_a64_peep_al_del_key(k: Val, al: Val) -> Val {
    if (al.is_none() || (!(al_truthy(&(xa_be_a64_peep_al_has_key_p(k, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_key_loop(k, al, None)
    }
}

/// Kill GPR `d` from `(const-m . tag-m)` pair `kt`.
pub fn xa_be_a64_peep_kt_kill(d: Val, kt: Val) -> Val {
    if ((d >= 31) || (head(kt).is_none() && tail(kt).is_none())) {
        kt
    } else {
        cons(xa_be_a64_peep_al_del_key(d, head(kt)), xa_be_a64_peep_al_del_key(d, tail(kt)))
    }
}

/// Kill `d` and optionally bind `(d . cval)` in `const-m` and `(d . tval)` in `tag-m`.
pub fn xa_be_a64_peep_kt_set(d: Val, cval: Val, tval: Val, kt: Val) -> Val {
    if (d >= 31) {
        kt
    } else {
        let c0 = xa_be_a64_peep_al_del_key(d, head(kt));
        let t0 = xa_be_a64_peep_al_del_key(d, tail(kt));
        let c1 = (if cval.is_none() { c0 } else { cons(cons(d, cval), c0) });
        let t1 = (if tval.is_none() { t0 } else { cons(cons(d, tval), t0) });
        cons(c1, t1)
    }
}

/// Filter `tag-m` across a call (`bl`): callee-saved `x19..x25` preserve their low 3 tag bits even across copying GC.
pub fn xa_be_a64_peep_tag_keep_cs(tm: Val, acc: Val) -> Val {
    if tm.is_none() {
        acc
    } else {
        let p = head(tm);
        let r = head(p);
        if ((r >= 19) && (r <= 25)) {
            xa_be_a64_peep_tag_keep_cs(tail(tm), cons(p, acc))
        } else {
            xa_be_a64_peep_tag_keep_cs(tail(tm), acc)
        }
    }
}

/// Update `(const-m . tag-m)` across a `bl` call (clearing `const-m` and caller-saved `tag-m`, preserving callee-saved `tag-m`).
pub fn xa_be_a64_peep_kt_bl(kt: Val) -> Val {
    if tail(kt).is_none() {
        cons(None, None)
    } else {
        cons(None, xa_be_a64_peep_tag_keep_cs(tail(kt), None))
    }
}

/// Single-pass check returning bitmask of whether `x16` (bit 0) and/or `x17` (bit 1) are upward-exposed after any label in `xs`.
pub fn xa_be_a64_peep_regs1617_ue_loop(xs: Val, in16: Val, in17: Val, ue: Val) -> Val {
    if (xs.is_none() || (ue == 3)) {
        ue
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), ((ue & 1) == 0), ((ue & 2) == 0), ue)
        } else if ((!al_truthy(&(in16))) && (!al_truthy(&(in17)))) {
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), None, None, ue)
        } else if (al_eq(op, sym("bl")) || al_eq(op, sym("ret")) || al_eq(op, sym("brk"))) {
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), None, None, ue)
        } else if (al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("stp-pre")) ||
            al_eq(op, sym("ldp-post")) ||
            al_eq(op, sym("nop"))) {
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), in16, in17, ue)
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            let r = head(tail(ins));
            let u16 = (if al_truthy(&(in16)) { (r == 16) } else { None });
            let u17 = (if al_truthy(&(in17)) { (r == 17) } else { None });
            let ue1 = (ue | ((if al_truthy(&(u16)) { 1 } else { 0 }) | (if al_truthy(&(u17)) { 2 } else { 0 })));
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), (if al_truthy(&(in16)) { (!al_truthy(&(u16))) } else { None }), (if al_truthy(&(in17)) { (!al_truthy(&(u17))) } else { None }), ue1)
        } else {
            let n16 = (if (!al_truthy(&(in16))) { None } else { (if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, 16))) { None } else { (if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 16))) { true } else { sym("ue") }) }) });
            let n17 = (if (!al_truthy(&(in17))) { None } else { (if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, 17))) { None } else { (if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 17))) { true } else { sym("ue") }) }) });
            let ue1 = (ue | ((if al_eq(n16, sym("ue")) { 1 } else { 0 }) | (if al_eq(n17, sym("ue")) { 2 } else { 0 })));
            xa_be_a64_peep_regs1617_ue_loop(tail(xs), al_eq(n16, true), al_eq(n17, true), ue1)
        }
    }
}

/// Check whether GPR `reg` (`16` or `17`) is ever upward-exposed (read before written) after any label in `xs`.
pub fn xa_be_a64_peep_reg_ue_p(xs: Val, reg: Val, in_blk: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_peep_reg_ue_p(tail(xs), reg, true)
        } else if (!al_truthy(&(in_blk))) {
            xa_be_a64_peep_reg_ue_p(tail(xs), reg, None)
        } else if (al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, reg))) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk"))) {
            xa_be_a64_peep_reg_ue_p(tail(xs), reg, None)
        } else if (al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("stp-pre")) ||
            al_eq(op, sym("ldp-post")) ||
            al_eq(op, sym("nop"))) {
            xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            if (nth(1, ins) == reg) {
                true
            } else {
                xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
            }
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, reg))) {
            xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
        } else {
            true
        }
    }
}

/// Check whether `x16` is ever upward-exposed (read before written) after any label in `xs`.
pub fn xa_be_a64_peep_x16_ue_p(xs: Val, in_blk: Val) -> Val {
    xa_be_a64_peep_reg_ue_p(xs, 16, in_blk)
}

/// Prove `x16` is dead in straight-line `tail` (assuming `x16-ok-p` proves `x16` is never upward-exposed at any label).
pub fn xa_be_a64_peep_x16_dead_tail_p(xs: Val, x16_ok_p: Val, fuel: Val) -> Val {
    if (!al_truthy(&(x16_ok_p))) {
        None
    } else if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, 16))) ||
            al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk"))) {
            true
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("stp-pre")) ||
            al_eq(op, sym("ldp-post")) ||
            al_eq(op, sym("nop"))) {
            xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            if (nth(1, ins) == 16) {
                None
            } else {
                xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
            }
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 16))) {
            xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Statically evaluate `cmp c, imm` (`0 <= imm <= 4095`, signed fixnum `c`) under ARMv8 condition `cc`; returns `'t`, `'f`, or `'unk`.
pub fn xa_be_a64_peep_eval_cmp_cc(cc: Val, c: Val, imm: Val) -> Val {
    if ((cc == "eq") || (cc == "e")) {
        if (c == imm) {
            true
        } else {
            sym("f")
        }
    } else if (cc == "ne") {
        if (!(c == imm)) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "lt") || (cc == "l")) {
        if (c < imm) {
            true
        } else {
            sym("f")
        }
    } else if (cc == "ge") {
        if (c >= imm) {
            true
        } else {
            sym("f")
        }
    } else if (cc == "le") {
        if (c <= imm) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "gt") || (cc == "g")) {
        if (c > imm) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "cc") || (cc == "lo") || (cc == "b")) {
        if ((c >= 0) && (c < imm)) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "cs") || (cc == "hs") || (cc == "ae")) {
        if ((c < 0) || (c >= imm)) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "ls") || (cc == "be")) {
        if ((c >= 0) && (c <= imm)) {
            true
        } else {
            sym("f")
        }
    } else if ((cc == "hi") || (cc == "a")) {
        if ((c < 0) || (c > imm)) {
            true
        } else {
            sym("f")
        }
    } else {
        sym("unk")
    }
}

/// Skip an optional `(b L_out)` before leading `(lbl L_out)` so un-inverted `b.le L_in; b L_out; L_out:` matches range fusion.
pub fn xa_be_a64_peep_range_skip_b(tail_2: Val, l_out: Val) -> Val {
    if (pairp(tail_2) &&
        al_eq(head(head(tail_2)), sym("b")) &&
        (nth(1, head(tail_2)) == l_out) &&
        al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(tail_2), l_out)))) {
        tail(tail_2)
    } else {
        tail_2
    }
}

/// Emit folded range-check sequence `(sub-i 16 r lo1)?; cmp-i; bcond u-cc tgt` onto `tail`, omitting `sub-i` when `lo1 == 0`.
// local
fn xa_be_a64_peep_emit_range(r: Val, lo1: Val, hi: Val, u_cc: Val, tgt: Val, tail_2: Val) -> Val {
    if (lo1 == 0) {
        cons(vec![sym("cmp-i"), r, hi], cons(vec![sym("bcond"), u_cc, tgt], tail_2))
    } else {
        cons(
            vec![sym("sub-i"), 16, r, lo1],
            cons(vec![sym("cmp-i"), 16, al_wrap((hi - lo1))], cons(vec![sym("bcond"), u_cc, tgt], tail_2))
        )
    }
}

/// Try signed range-check fusion on `(cmp-i r lo)` + `r1` with active `copy-m` substitution on the second compare
/// (handling `b.lt`/`b.le` and un-inverted `b.ge`/`b.gt`, closed `[lo1, hi]`, and half-open `[lo1, hi)`):
/// 1) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.le L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.ls L_in`
/// 2) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.gt L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.hi L_out`
/// 3) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.lt L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cc L_in`
/// 4) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.ge L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cs L_out`
/// Valid for all 64-bit signed `r` when `0 <= lo1 <= hi <= 4095` (`lo1 < hi` for half-open), NZCV flags (and `x16` if `lo1 > 0`) are dead.
pub fn xa_be_a64_peep_fold_range_cm(r: Val, lo: Val, r1: Val, ref_m: Val, flag_m: Val, x16_ok_p: Val, copy_m: Val) -> Val {
    if ((r < 0) ||
        (r > 28) ||
        (lo < 0) ||
        (lo > 4095) ||
        (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1)))))) {
        None
    } else {
        let b1 = head(r1);
        let s1 = (if (al_eq(head(b1), sym("bcond")) && ((nth(1, b1) == "lt") || (nth(1, b1) == "l"))) { vec![lo, nth(2, b1), tail(r1)] } else { (if (al_eq(head(b1), sym("bcond")) && (nth(1, b1) == "le") && (lo < 4095)) { vec![al_wrap((lo + 1)), nth(2, b1), tail(r1)] } else { (if (al_eq(head(b1), sym("bcond")) &&
            ((nth(1, b1) == "ge") || (nth(1, b1) == "gt") || (nth(1, b1) == "g")) &&
            al_eq(head(nth(1, r1)), sym("b")) &&
            al_eq(head(nth(2, r1)), sym("lbl")) &&
            (nth(1, nth(2, r1)) == nth(2, b1)) &&
            (!ref_m.is_none()) &&
            (ref_m.get(nth(2, b1)) == 1) &&
            ((nth(1, b1) == "ge") || (lo < 4095))) { vec![
            (if (nth(1, b1) == "ge") { lo } else { al_wrap((lo + 1)) }),
            nth(1, nth(1, r1)),
            tail(tail(tail(r1)))
        ] } else { None }) }) });
        if (s1.is_none() || (!(pairp(nth(2, s1)) && pairp(tail(nth(2, s1)))))) {
            None
        } else {
            let lo1 = nth(0, s1);
            let l_out = nth(1, s1);
            let after1 = nth(2, s1);
            let c2 = head(after1);
            let b2 = nth(1, after1);
            let tail0 = tail(tail(after1));
            if (((lo1 == 0) || (al_truthy(&(x16_ok_p)) && (!(r == 16)))) &&
                al_eq(head(c2), sym("cmp-i")) &&
                (xa_be_a64_peep_cp_reg(nth(1, c2), copy_m) == r) &&
                al_truthy(&({
                    let hi = nth(2, c2);
                    ((hi >= lo1) && (hi <= 4095))
                })) &&
                al_eq(head(b2), sym("bcond"))) {
                let hi = nth(2, c2);
                let cc2 = nth(1, b2);
                let l_tgt = nth(2, b2);
                let tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
                if ((cc2 == "le") &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail1, l_out))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))) &&
                    ((lo1 == 0) || al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12))))) {
                    xa_be_a64_peep_emit_range(r, lo1, hi, "ls", l_tgt, tail1)
                } else if (((cc2 == "gt") || (cc2 == "g")) &&
                    (l_tgt == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))) &&
                    ((lo1 == 0) || al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12))))) {
                    xa_be_a64_peep_emit_range(r, lo1, hi, "hi", l_out, tail0)
                } else if ((hi > lo1) &&
                    ((cc2 == "lt") || (cc2 == "l")) &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail1, l_out))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))) &&
                    ((lo1 == 0) || al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12))))) {
                    xa_be_a64_peep_emit_range(r, lo1, hi, "cc", l_tgt, tail1)
                } else if ((hi > lo1) &&
                    (cc2 == "ge") &&
                    (l_tgt == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))) &&
                    ((lo1 == 0) || al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12))))) {
                    xa_be_a64_peep_emit_range(r, lo1, hi, "cs", l_out, tail0)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Fuse sign-bit check `tbnz r, #63, L_out` (or un-inverted `tbz r, #63, L_mid; b L_out; L_mid:`) followed by
/// `cmp r, #hi; b.gt/ge/le/lt` (`0 <= hi < 2^63`) into one unsigned `cmp r, #hi; b.hi/cs/ls/cc` without clobbering `x16`.
pub fn xa_be_a64_peep_fold_tbnz63_range(ins: Val, r1: Val, ref_m: Val, flag_m: Val, copy_m: Val) -> Val {
    let op = head(ins);
    if (!((al_eq(op, sym("tbnz")) || al_eq(op, sym("tbz"))) &&
        (nth(2, ins) == 63) &&
        (nth(1, ins) < 31) &&
        pairp(r1) &&
        pairp(tail(r1)))) {
        None
    } else {
        let r = nth(1, ins);
        let s1 = (if al_eq(op, sym("tbnz")) { cons(nth(3, ins), r1) } else { (if (pairp(tail(tail(r1))) &&
            al_eq(head(head(r1)), sym("b")) &&
            al_eq(head(nth(1, r1)), sym("lbl")) &&
            (nth(1, nth(1, r1)) == nth(3, ins)) &&
            (!ref_m.is_none()) &&
            (ref_m.get(nth(3, ins)) == 1)) { cons(nth(1, head(r1)), tail(tail(r1))) } else { None }) });
        if (s1.is_none() || (!(pairp(tail(s1)) && pairp(tail(tail(s1)))))) {
            None
        } else {
            let l_out = head(s1);
            let after1 = tail(s1);
            let c2 = head(after1);
            let b2 = nth(1, after1);
            let tail0 = tail(tail(after1));
            let c2_ok = (
                (al_eq(head(c2), sym("cmp-i")) || al_eq(head(c2), sym("cmp-i12"))) &&
                (
                    (xa_be_a64_peep_cp_reg(nth(1, c2), copy_m) == r) &&
                    ((nth(2, c2) >= 0) && ((nth(2, c2) <= 4095) && al_eq(head(b2), sym("bcond"))))
                )
            );
            if (!al_truthy(&(c2_ok))) {
                None
            } else {
                let c2_out = vec![head(c2), r, nth(2, c2)];
                let cc2 = nth(1, b2);
                let l_tgt = nth(2, b2);
                let tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
                if (((cc2 == "gt") || (cc2 == "g")) &&
                    (l_tgt == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)))) {
                    cons(c2_out, cons(vec![sym("bcond"), "hi", l_out], tail0))
                } else if ((cc2 == "ge") &&
                    (l_tgt == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)))) {
                    cons(c2_out, cons(vec![sym("bcond"), "cs", l_out], tail0))
                } else if ((cc2 == "le") &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail1, l_out))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)))) {
                    cons(c2_out, cons(vec![sym("bcond"), "ls", l_tgt], tail1))
                } else if (((cc2 == "lt") || (cc2 == "l")) &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail1, l_out))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)))) {
                    cons(c2_out, cons(vec![sym("bcond"), "cc", l_tgt], tail1))
                } else {
                    None
                }
            }
        }
    }
}

/// Skip leading `(lbl ...)` entries in `xs` to locate the first real instruction of a label block.
// local
fn xa_be_a64_peep_skip_lbls(xs: Val) -> Val {
    if (pairp(xs) && al_eq(head(head(xs)), sym("lbl"))) {
        xa_be_a64_peep_skip_lbls(tail(xs))
    } else {
        xs
    }
}

/// Optional fallthrough target immediately after a conditional branch (either a leading local label or an unconditional `b`).
// local
fn xa_be_a64_peep_br_fall_tgt(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (al_eq(head(head(xs)), sym("lbl")) &&
        al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, head(xs)))))) {
        nth(1, head(xs))
    } else if al_eq(head(head(xs)), sym("b")) {
        nth(1, head(xs))
    } else {
        None
    }
}

/// Build forward-only `cmpbr-m` mapping non-backedge local labels whose body begins with `cmp-i; bcond` or `cbz`/`cbnz`
/// to `(kind reg imm cc taken-tgt fall-tgt)` for static jump threading.
// local
fn xa_be_a64_peep_build_cmpbr(xs: Val, back_m: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if (al_eq(head(ins), sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(back_m.contains_key(nth(1, ins))))) {
            let lbl = nth(1, ins);
            let body = xa_be_a64_peep_skip_lbls(r1);
            let i1 = (if pairp(body) { head(body) } else { None });
            let r2 = (if pairp(body) { tail(body) } else { None });
            if (pairp(i1) &&
                al_eq(head(i1), sym("cmp-i")) &&
                (nth(1, i1) < 31) &&
                pairp(r2) &&
                al_eq(head(head(r2)), sym("bcond"))) {
                let b1 = head(r2);
                xa_be_a64_peep_build_cmpbr(r1, back_m, map_put(m, lbl, vec![
                    sym("cmp"),
                    nth(1, i1),
                    nth(2, i1),
                    nth(1, b1),
                    nth(2, b1),
                    xa_be_a64_peep_br_fall_tgt(tail(r2))
                ]))
            } else if (pairp(i1) &&
                (al_eq(head(i1), sym("cbz")) || al_eq(head(i1), sym("cbnz"))) &&
                (nth(1, i1) < 31)) {
                xa_be_a64_peep_build_cmpbr(r1, back_m, map_put(m, lbl, vec![head(i1), nth(1, i1), 0, "", nth(2, i1), xa_be_a64_peep_br_fall_tgt(r2)]))
            } else {
                xa_be_a64_peep_build_cmpbr(r1, back_m, m)
            }
        } else {
            xa_be_a64_peep_build_cmpbr(r1, back_m, m)
        }
    }
}

/// Upgrade a 6-element `cfg` vector to an 8-element vector carrying `cmpbr-m` and `user-fn-p` (`xfn_*` entry) once at `peep-run-r6` entry.
/// Only `xfn_*` functions run strictly after `_start` and `xa_init_program` finish initializing `rt_val_t`/`rt_val_empty_str`/`xsym_*`/`xbig_*`.
// local
fn xa_be_a64_peep_cfg_upgrade(xs: Val, cfg: Val) -> Val {
    let user_fn_p = if pairp(xs) {
        if al_eq(head(head(xs)), sym("lbl")) {
            if stringp(head(tail(head(xs)))) {
                xa_be_a64_str_pfx_p(head(tail(head(xs))), "xfn_")
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    vec![
        cfg[0],
        cfg[1],
        cfg[2],
        cfg[3],
        cfg[4],
        cfg[5],
        xa_be_a64_peep_build_cmpbr(xs, cfg[3], HashMap::new()),
        user_fn_p
    ]
}

/// Try statically threading an unconditional `(b tgt)` through a forward `cmp-i; bcond` or `cbz`/`cbnz` label using `kt`.
// local
fn xa_be_a64_peep_thread_cmpbr(tgt: Val, kt: Val, cmpbr_m: Val, flag_m: Val) -> Val {
    if (cmpbr_m.is_none() ||
        (!cmpbr_m.contains_key(tgt)) ||
        (head(kt).is_none() && tail(kt).is_none())) {
        None
    } else {
        let ent = cmpbr_m.get(tgt);
        let kind = nth(0, ent);
        let r = nth(1, ent);
        let imm = nth(2, ent);
        let cc = nth(3, ent);
        let btgt = nth(4, ent);
        let fl = nth(5, ent);
        let cv = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, head(kt)) });
        let tv = (if tail(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, tail(kt)) });
        let stat = (if al_eq(kind, sym("cmp")) { (if numberp(cv) { xa_be_a64_peep_eval_cmp_cc(cc, cv, imm) } else { (if (al_eq(cv, sym("nz")) && (imm == 0) && ((cc == "eq") || (cc == "e"))) { sym("f") } else { (if (al_eq(cv, sym("nz")) && (imm == 0) && (cc == "ne")) { true } else { (if ((!tv.is_none()) && (!((imm & 7) == tv)) && ((cc == "eq") || (cc == "e"))) { sym("f") } else { (if ((!tv.is_none()) && (!((imm & 7) == tv)) && (cc == "ne")) { true } else { sym("unk") }) }) }) }) }) } else { (if (cv == 0) { (if al_eq(kind, sym("cbz")) { true } else { sym("f") }) } else { (if ((!cv.is_none()) || ((!tv.is_none()) && (!(tv == 0)))) { (if al_eq(kind, sym("cbz")) { sym("f") } else { true }) } else { sym("unk") }) }) });
        if (al_eq(stat, true) &&
            (!(btgt == tgt)) &&
            ((!(al_eq(kind, sym("cmp")))) ||
                (!al_truthy(&(xa_be_a64_peep_local_lbl_p(btgt)))) ||
                flag_m.contains_key(btgt))) {
            btgt
        } else if (al_eq(stat, sym("f")) &&
            (!fl.is_none()) &&
            (!(fl == tgt)) &&
            ((!(al_eq(kind, sym("cmp")))) ||
                (!al_truthy(&(xa_be_a64_peep_local_lbl_p(fl)))) ||
                flag_m.contains_key(fl))) {
            fl
        } else {
            None
        }
    }
}

/// Update `ref-m` (saturated at 2) in 8-element `cfg` when `(b old-tgt)` threads to `(b new-tgt)`.
/// Only an exact single-ref count (`1`) drops to 0; saturated counts (`>= 2`) stay saturated so live refs are never orphaned.
// local
fn xa_be_a64_peep_cfg_retarget(cfg: Val, old_tgt: Val, new_tgt: Val) -> Val {
    let rm0 = cfg[0];
    let rc = rm0.get(old_tgt);
    let rm1 = (if (rc == 1) { map_del(rm0, old_tgt) } else { rm0 });
    let rm2 = if al_truthy(&(xa_be_a64_peep_local_lbl_p(new_tgt))) {
        map_put(rm1, new_tgt, (if rm1.contains_key(new_tgt) { 2 } else { 1 }))
    } else {
        rm1
    };
    vec![rm2, cfg[1], cfg[2], cfg[3], cfg[4], cfg[5], cfg[6], cfg[7]]
}

/// Look up known low-3-bit tag `0..7` for GPR `r` (treating `xzr=31` as 0), or nil if unknown.
// local
fn xa_be_a64_peep_reg_tag(r: Val, kt: Val) -> Val {
    if (r == 31) {
        0
    } else if tail(kt).is_none() {
        None
    } else {
        xa_be_a64_peep_al_get(r, tail(kt))
    }
}

/// Static tag `(0..7)` for startup-initialized immutable global value slots loaded by `adr-ldr-x`, or nil.
// local
fn xa_be_a64_peep_const_lbl_tag(lbl: Val) -> Val {
    if (!stringp(lbl)) {
        None
    } else if ((lbl == "rt_val_t") || al_truthy(&(xa_be_a64_str_pfx_p(lbl, "xsym_")))) {
        3
    } else if (lbl == "rt_val_empty_str") {
        2
    } else if al_truthy(&(xa_be_a64_str_pfx_p(lbl, "xbig_"))) {
        6
    } else {
        None
    }
}

/// Compute updated `kt` `(const-m . tag-m)` after a single-GPR-def op in `peep-run-r6`, propagating tag-0 and user-fn const-data tags.
// local
fn xa_be_a64_peep_kt_for_op(op: Val, ins: Val, d: Val, kt: Val, user_fn_p: Val) -> Val {
    if (!(d < 31)) {
        kt
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("adr-ldr-x") {
            let tv = (if al_truthy(&(user_fn_p)) { xa_be_a64_peep_const_lbl_tag(nth(2, ins)) } else { None });
            if tv.is_none() {
                xa_be_a64_peep_kt_kill(d, kt)
            } else {
                xa_be_a64_peep_kt_set(d, sym("nz"), tv, kt)
            }
        } else if __xar_case_k == sym("adr-lbl-add") {
            let lbl = nth(2, ins);
            let off = nth(3, ins);
            if (al_truthy(&(xa_be_a64_peep_aligned8_lbl_p(lbl))) && (off >= 0) && (off <= 7)) {
                xa_be_a64_peep_kt_set(d, sym("nz"), off, kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") {
            let rn = nth(2, ins);
            let ta = (if ((rn < 31) && (!tail(kt).is_none())) { xa_be_a64_peep_al_get(rn, tail(kt)) } else { None });
            if ta.is_none() {
                xa_be_a64_peep_kt_kill(d, kt)
            } else {
                xa_be_a64_peep_kt_set(d, None, (if al_eq(op, sym("sub-i")) {
                    al_wrap((ta - nth(3, ins)))
                } else {
                    al_wrap((ta + nth(3, ins)))
                } & 7), kt)
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            if ((!ta.is_none()) && (!tb.is_none())) {
                xa_be_a64_peep_kt_set(d, None, ((if al_eq(op, sym("sub-r")) { al_wrap((ta - tb)) } else { al_wrap((ta + tb)) }) & 7), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("sub-r-lsl") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            let sh = nth(4, ins);
            if ((!ta.is_none()) && (sh >= 3)) {
                xa_be_a64_peep_kt_set(d, None, ta, kt)
            } else if ((!ta.is_none()) && (!tb.is_none()) && (sh >= 0) && (sh < 3)) {
                xa_be_a64_peep_kt_set(d, None, (if al_eq(op, sym("sub-r-lsl")) {
                    al_wrap((ta - al_wrap((tb << (sh & 63)))))
                } else {
                    al_wrap((ta + al_wrap((tb << (sh & 63)))))
                } & 7), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("mul") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            if ((ta == 0) || (tb == 0)) {
                xa_be_a64_peep_kt_set(d, None, 0, kt)
            } else if ((!ta.is_none()) && (!tb.is_none())) {
                xa_be_a64_peep_kt_set(d, None, (al_wrap((ta * tb)) & 7), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            let tc = xa_be_a64_peep_reg_tag(nth(4, ins), kt);
            let pt = (if ((ta == 0) || (tb == 0)) { 0 } else { (if ((!ta.is_none()) && (!tb.is_none())) { (al_wrap((ta * tb)) & 7) } else { None }) });
            if ((!pt.is_none()) && (!tc.is_none())) {
                xa_be_a64_peep_kt_set(d, None, ((if al_eq(op, sym("msub")) { al_wrap((tc - pt)) } else { al_wrap((tc + pt)) }) & 7), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("and-r") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            if ((ta == 0) || (tb == 0)) {
                xa_be_a64_peep_kt_set(d, None, 0, kt)
            } else if ((!ta.is_none()) && (!tb.is_none())) {
                xa_be_a64_peep_kt_set(d, None, (ta & tb), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            if ((!ta.is_none()) && (!tb.is_none())) {
                xa_be_a64_peep_kt_set(d, None, (if al_eq(op, sym("orr-r")) { (ta | tb) } else { (ta ^ tb) }), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("neg-r") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            if (!ta.is_none()) {
                xa_be_a64_peep_kt_set(d, None, (al_wrap((0 - ta)) & 7), kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else if __xar_case_k == sym("csel") {
            let ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt);
            let tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt);
            if ((!ta.is_none()) && (!tb.is_none()) && (ta == tb)) {
                xa_be_a64_peep_kt_set(d, None, ta, kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            }
        } else {
            xa_be_a64_peep_kt_kill(d, kt)
        }
    }
}

/// Derive `ext-m` sign/zero-extension fact produced by a general-group op in `peep-run-r6-g7`, or nil.
// local
fn xa_be_a64_peep_ext_for_op(op: Val, ins: Val, ext_m: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("csel") {
        xa_be_a64_peep_join_ext(
            xa_be_a64_peep_reg_ext(nth(2, ins), ext_m),
            xa_be_a64_peep_reg_ext(nth(3, ins), ext_m)
        )
    } else if __xar_case_k == sym("csinc") {
        if (nth(3, ins) == 31) {
            xa_be_a64_peep_join_ext(xa_be_a64_peep_reg_ext(nth(2, ins), ext_m), cons(sym("zext"), 0))
        } else {
            None
        }
    } else if __xar_case_k == sym("csinv") {
        if (nth(3, ins) == 31) {
            xa_be_a64_peep_join_ext(xa_be_a64_peep_reg_ext(nth(2, ins), ext_m), cons(sym("sext"), 0))
        } else {
            None
        }
    } else if __xar_case_k == sym("and-r") {
        let ea = xa_be_a64_peep_reg_ext(nth(2, ins), ext_m);
        let eb = xa_be_a64_peep_reg_ext(nth(3, ins), ext_m);
        if (pairp(ea) && al_eq(head(ea), sym("zext")) && pairp(eb) && al_eq(head(eb), sym("zext"))) {
            cons(sym("zext"), (if (tail(ea) <= tail(eb)) { tail(ea) } else { tail(eb) }))
        } else if (pairp(ea) && al_eq(head(ea), sym("zext"))) {
            ea
        } else if (pairp(eb) && al_eq(head(eb), sym("zext"))) {
            eb
        } else {
            None
        }
    } else if __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") {
        let ea = xa_be_a64_peep_reg_ext(nth(2, ins), ext_m);
        let eb = xa_be_a64_peep_reg_ext(nth(3, ins), ext_m);
        if (pairp(ea) && al_eq(head(ea), sym("zext")) && pairp(eb) && al_eq(head(eb), sym("zext"))) {
            cons(sym("zext"), (if (tail(ea) >= tail(eb)) { tail(ea) } else { tail(eb) }))
        } else {
            None
        }
    } else if __xar_case_k == sym("eor-bm") {
        if ((nth(3, ins) == 0) &&
            (nth(4, ins) == 0) &&
            (xa_be_a64_peep_reg_ext(nth(2, ins), ext_m) == cons(sym("zext"), 0))) {
            cons(sym("zext"), 0)
        } else {
            None
        }
    } else {
        xa_be_a64_peep_op_ext(op)
    }
}

/// Decode `-2^w` (`1 <= w <= 62`) materialized into `x16` by `orr-bm` or `movn`; return `w` or `-1`.
// local
fn xa_be_a64_peep_neg_pow2_w(ins: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("orr-bm")) &&
        (nth(1, ins) == 16) &&
        (nth(2, ins) == 31) &&
        al_truthy(&({
            let immr = nth(3, ins);
            let imms = nth(4, ins);
            ((immr >= 2) && ((immr <= 63) && (imms == al_wrap((immr - 1)))))
        }))) {
        al_wrap((64 - nth(3, ins)))
    } else if (al_eq(op, sym("movn")) && (nth(1, ins) == 16) && (nth(3, ins) == 0)) {
        xa_be_a64_imm_pow2_k(al_wrap((nth(2, ins) + 1)))
    } else {
        -1
    }
}

/// True when `ins` loads `+(2^w - 1)` into `x16` (`orr-bm` or `movz`).
// local
fn xa_be_a64_peep_pos_mask_w_p(ins: Val, w: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("orr-bm")) &&
        (nth(1, ins) == 16) &&
        (nth(2, ins) == 31) &&
        (nth(3, ins) == 0) &&
        (nth(4, ins) == al_wrap((w - 1)))) {
        true
    } else if (al_eq(op, sym("movz")) && (nth(1, ins) == 16) && (nth(3, ins) == 0)) {
        (xa_be_a64_imm_pow2_k(al_wrap((nth(2, ins) + 1))) == w)
    } else {
        None
    }
}

/// Fuse signed bit-width range check `r < -2^w || r > 2^w - 1` (`1 <= w <= 62`, e.g. `i32` `w=31`, fixnum `w=60`)
/// from 6 insns / 2 branches into 3 insns / 1 branch: `(sbfm 16 r 0 w); (cmp-r r 16); (bcond "ne"|"eq" tgt)`.
pub fn xa_be_a64_peep_fold_swidth_range(ins: Val, r1: Val, flag_m: Val, x16_ok_p: Val, copy_m: Val) -> Val {
    let w = (if al_truthy(&(x16_ok_p)) { xa_be_a64_peep_neg_pow2_w(ins) } else { -1 });
    if ((w < 1) ||
        (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1))) && pairp(tail(tail(tail(r1))))))) {
        None
    } else {
        let cm1 = (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(16, copy_m, None) });
        let c1 = nth(0, r1);
        let b1 = nth(1, r1);
        let r0 = if (al_eq(head(c1), sym("cmp-r")) &&
                (nth(2, c1) == 16) &&
                (nth(1, c1) < 29) &&
                (!(nth(1, c1) == 16))) {
            xa_be_a64_peep_cp_reg(nth(1, c1), cm1)
        } else {
            -1
        };
        let r = (if ((r0 >= 0) && (r0 < 29) && (!(r0 == 16))) { r0 } else { -1 });
        if ((r < 0) ||
            (!(al_eq(head(b1), sym("bcond")))) ||
            (!((nth(1, b1) == "lt") || (nth(1, b1) == "l")))) {
            None
        } else {
            let l_out = nth(2, b1);
            let after1 = tail(tail(r1));
            let i3 = head(after1);
            let hi_pair = (if (pairp(tail(after1)) &&
                pairp(tail(tail(after1))) &&
                al_truthy(&(xa_be_a64_peep_pos_mask_w_p(i3, w))) &&
                al_eq(head(head(tail(after1))), sym("cmp-r")) &&
                (nth(2, head(tail(after1))) == 16) &&
                (xa_be_a64_peep_cp_reg(nth(1, head(tail(after1))), cm1) == r) &&
                al_eq(head(head(tail(tail(after1)))), sym("bcond"))) { cons(head(tail(tail(after1))), tail(tail(tail(after1)))) } else { (if ((w <= 12) &&
                pairp(tail(after1)) &&
                al_eq(head(i3), sym("cmp-i")) &&
                (xa_be_a64_peep_cp_reg(nth(1, i3), cm1) == r) &&
                (nth(2, i3) == al_wrap((al_wrap((1 << (w & 63))) - 1))) &&
                al_eq(head(head(tail(after1))), sym("bcond"))) { cons(head(tail(after1)), tail(tail(after1))) } else { None }) });
            if hi_pair.is_none() {
                None
            } else {
                let b2 = head(hi_pair);
                let tail0 = tail(hi_pair);
                let cc2 = nth(1, b2);
                let l_tgt = nth(2, b2);
                let tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
                if (((cc2 == "gt") || (cc2 == "g")) &&
                    (l_tgt == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))) &&
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12)))) {
                    cons(
                        vec![sym("sbfm"), 16, r, 0, w],
                        cons(vec![sym("cmp-r"), r, 16], cons(vec![sym("bcond"), "ne", l_out], tail0))
                    )
                } else if ((cc2 == "le") &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail1, l_out))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))) &&
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12)))) {
                    cons(
                        vec![sym("sbfm"), 16, r, 0, w],
                        cons(vec![sym("cmp-r"), r, 16], cons(vec![sym("bcond"), "eq", l_tgt], tail1))
                    )
                } else if ((cc2 == "le") &&
                    pairp(tail0) &&
                    al_eq(head(head(tail0)), sym("b")) &&
                    (head(tail(head(tail0))) == l_out) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail0, l_tgt, flag_m))) &&
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12)))) {
                    cons(
                        vec![sym("sbfm"), 16, r, 0, w],
                        cons(vec![sym("cmp-r"), r, 16], cons(vec![sym("bcond"), "eq", l_tgt], tail0))
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Return an NZCV 4-bit immediate (`N=8, Z=4, C=2, V=1`) that forces condition `cc` to evaluate TRUE, or nil if unsupported.
// local
fn xa_be_a64_peep_cc_nzcv_true(cc: Val) -> Val {
    if ((cc == "eq") || (cc == "e") || (cc == "le") || (cc == "ls") || (cc == "be")) {
        4
    } else if ((cc == "ne") ||
        (cc == "ge") ||
        (cc == "gt") ||
        (cc == "g") ||
        (cc == "cc") ||
        (cc == "lo") ||
        (cc == "b") ||
        (cc == "pl")) {
        0
    } else if ((cc == "lt") || (cc == "l") || (cc == "mi")) {
        8
    } else if ((cc == "cs") || (cc == "hs") || (cc == "ae") || (cc == "hi") || (cc == "a")) {
        2
    } else {
        None
    }
}

/// Fuse two same-target branches `(bcond cc1 tgt) (cmp-i r2 imm5) (bcond cc2 tgt)` (`0 <= imm5 <= 31`) or
/// `(bcond cc1 tgt) (cbz/cbnz r2 tgt)` into one branchless `(ccmp-i r2 imm5 nzcv (inv cc1)) (bcond cc2 tgt)`.
pub fn xa_be_a64_peep_fold_ccmp(ins: Val, r1: Val, flag_m: Val, copy_m: Val) -> Val {
    if ((!(al_eq(head(ins), sym("bcond")))) || flag_m.is_none() || (!pairp(r1))) {
        None
    } else {
        let cc1 = nth(1, ins);
        let tgt = nth(2, ins);
        let inv1 = (if (xa_be_a64_cc_code(cc1) < 14) { xa_be_a64_invert_cc(cc1) } else { None });
        let i1 = head(r1);
        let op1 = head(i1);
        if inv1.is_none() {
            None
        } else if (al_eq(op1, sym("cmp-i")) &&
            (nth(1, i1) < 31) &&
            (nth(2, i1) >= 0) &&
            (nth(2, i1) <= 31) &&
            pairp(tail(r1)) &&
            al_eq(head(head(tail(r1))), sym("bcond")) &&
            (nth(2, head(tail(r1))) == tgt)) {
            let b2 = head(tail(r1));
            let cc2 = nth(1, b2);
            let nzcv = xa_be_a64_peep_cc_nzcv_true(cc2);
            let tail_2 = tail(tail(r1));
            let r2 = xa_be_a64_peep_cp_reg(nth(1, i1), copy_m);
            if ((!nzcv.is_none()) &&
                (r2 < 31) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, tgt, flag_m)))) {
                cons(vec![sym("ccmp-i"), r2, nth(2, i1), nzcv, inv1], cons(b2, tail_2))
            } else {
                None
            }
        } else if ((al_eq(op1, sym("cbz")) || al_eq(op1, sym("cbnz"))) &&
            (nth(1, i1) < 31) &&
            (nth(2, i1) == tgt)) {
            let tail_2 = tail(r1);
            let r2 = xa_be_a64_peep_cp_reg(nth(1, i1), copy_m);
            let is_z = al_eq(op1, sym("cbz"));
            if ((r2 < 31) && al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, tgt, flag_m)))) {
                cons(
                    vec![sym("ccmp-i"), r2, 0, (if al_truthy(&(is_z)) { 4 } else { 0 }), inv1],
                    cons(vec![sym("bcond"), (if al_truthy(&(is_z)) { "eq" } else { "ne" }), tgt], tail_2)
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Collect labels referenced by non-branch forms (`adr-lbl`/`u64-lbl`/`addr`/etc.) that must not be deduplicated.
// local
fn xa_be_a64_peep_trap_nonbr_refs(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(1, ins), true))
        } else if __xar_case_k == sym("bl") {
            xa_be_a64_peep_trap_nonbr_refs(tail(xs), if al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins)))) {
                map_put(m, nth(1, ins), true)
            } else {
                m
            })
        } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-ldr-w") || __xar_case_k == sym("adr-ldr-h") || __xar_case_k == sym("adr-ldr-b") || __xar_case_k == sym("adrp-lbl") || __xar_case_k == sym("adrp-add-lbl") || __xar_case_k == sym("adrp-ldr-lbl") {
            xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(2, ins), true))
        } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("adr-str-w") || __xar_case_k == sym("adr-str-h") || __xar_case_k == sym("adr-str-b") || __xar_case_k == sym("adrp-str-lbl") {
            xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(3, ins), true))
        } else {
            xa_be_a64_peep_trap_nonbr_refs(tail(xs), m)
        }
    }
}

/// True when `lbl` is a verified noreturn trap target safe inside a deduplicated cold `(brk ...)` stub.
// local
fn xa_be_a64_peep_trap_bl_ok_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (!(lbl == "rt_err_i64_msg")) {
            al_or(
                xa_be_a64_peep_noreturn_trap_p(lbl),
                || al_or(
                    xa_be_a64_str_pfx_p(lbl, "rt_err_"),
                    || (
                        (lbl == "rt_b_error") ||
                        (
                            (lbl == "rt_fatal_str") ||
                            (
                                (lbl == "rt_fx_ovf") ||
                                (
                                    (lbl == "rt_type_err") ||
                                    ((lbl == "rt_bad_ret") || ((lbl == "rt_error") || (lbl == "rt_unwind_return")))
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

/// Extract a short (`1..6` insns) branch-free noreturn trap body ending in `(brk ...)` starting at `xs`; returns `(body . after)` or nil.
// local
fn xa_be_a64_peep_trap_take(xs: Val, acc: Val, n: Val) -> Val {
    if (xs.is_none() || (n >= 6)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("brk")) {
            cons(reverse(cons(ins, acc)), tail(xs))
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("blr")) ||
            (al_eq(op, sym("bl")) && (!(al_truthy(&(xa_be_a64_peep_trap_bl_ok_p(nth(1, ins)))))))) {
            None
        } else {
            xa_be_a64_peep_trap_take(tail(xs), cons(ins, acc), al_wrap((n + 1)))
        }
    }
}

/// Scan `xs` for identical unreachable-by-fallthrough local-labeled `(brk ...)` cold stubs, building `dup-m` (`L_dup -> L_first`).
// local
fn xa_be_a64_peep_trap_scan(xs: Val, dead_ft: Val, nonbr_m: Val, seen_m: Val, dup_m: Val) -> Val {
    if xs.is_none() {
        dup_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_truthy(&(dead_ft)) &&
            al_eq(op, sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(nonbr_m.contains_key(nth(1, ins))))) {
            let tk = xa_be_a64_peep_trap_take(r1, None, 0);
            if tk.is_none() {
                xa_be_a64_peep_trap_scan(r1, None, nonbr_m, seen_m, dup_m)
            } else {
                let l = nth(1, ins);
                let body = head(tk);
                let first = seen_m.get(body);
                if first.is_none() {
                    xa_be_a64_peep_trap_scan(tail(tk), true, nonbr_m, map_put(seen_m, body, l), dup_m)
                } else {
                    xa_be_a64_peep_trap_scan(tail(tk), true, nonbr_m, seen_m, map_put(dup_m, l, first))
                }
            }
        } else {
            let dft1 = (
                al_eq(op, sym("b")) ||
                (al_eq(op, sym("b-far")) || (al_eq(op, sym("ret")) || al_eq(op, sym("brk"))))
            );
            xa_be_a64_peep_trap_scan(r1, dft1, nonbr_m, seen_m, dup_m)
        }
    }
}

/// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (brk ...)` stubs.
// local
fn xa_be_a64_peep_trap_rw(xs: Val, dup_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("lbl")) && dup_m.contains_key(nth(1, ins))) {
            let tk = xa_be_a64_peep_trap_take(r1, None, 0);
            if tk.is_none() {
                xa_be_a64_peep_trap_rw(r1, dup_m, cons(ins, acc))
            } else {
                xa_be_a64_peep_trap_rw(tail(tk), dup_m, acc)
            }
        } else if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
            let hit = dup_m.get(nth(1, ins));
            xa_be_a64_peep_trap_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, hit] }), acc))
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbnz-far"))) {
            let hit = dup_m.get(nth(2, ins));
            xa_be_a64_peep_trap_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, nth(1, ins), hit] }), acc))
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far"))) {
            let hit = dup_m.get(nth(3, ins));
            xa_be_a64_peep_trap_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, nth(1, ins), nth(2, ins), hit] }), acc))
        } else {
            xa_be_a64_peep_trap_rw(r1, dup_m, cons(ins, acc))
        }
    }
}

/// True when store `ins` writes any byte of the TC catch-record top `[x28 + 208, x28 + 216)`.
// local
fn xa_be_a64_peep_ctop_store_p(ins: Val) -> Val {
    let op = head(ins);
    let w = {
        let __xar_case_k = op;
        if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") {
            8
        } else if __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") {
            4
        } else if __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") {
            2
        } else if __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
            1
        } else if __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") {
            16
        } else if __xar_case_k == sym("stp-q-off") {
            32
        } else {
            0
        }
    };
    let pp = (al_eq(op, sym("stp-off")) || (al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-q-off"))));
    let o = (if (w == 0) { 0 } else { (if (!al_truthy(&(pp))) { nth(3, ins) } else { (if al_eq(op, sym("stp-q-off")) { al_wrap((nth(4, ins) * 16)) } else { al_wrap((nth(4, ins) * 8)) }) }) });
    (
        (w > 0) &&
        (
            ((if al_truthy(&(pp)) { nth(3, ins) } else { nth(2, ins) }) == 28) &&
            ((o < 216) && (al_wrap((o + w)) > 208))
        )
    )
}

/// True when `xs` writes the TC catch-record top `[x28 + 208]`, disabling trap deduplication across handler depths.
// local
fn xa_be_a64_peep_has_catch_top_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_peep_ctop_store_p(head(xs)))) {
        true
    } else {
        xa_be_a64_peep_has_catch_top_p(tail(xs))
    }
}

/// Deduplicate identical local-labeled cold `(brk ...)` trap stubs inside a function (zero-alloc when <2 `brk`s or no dups).
pub fn xa_be_a64_peep_dedup_traps(xs: Val) -> Val {
    if ((xa_be_a64_ir_count_op_loop(xs, sym("brk"), 0) < 2) ||
        al_truthy(&(xa_be_a64_peep_has_catch_top_p(xs)))) {
        xs
    } else {
        let nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, HashMap::new());
        let dup_m = xa_be_a64_peep_trap_scan(xs, None, nonbr_m, HashMap::new(), HashMap::new());
        if (dup_m.len() == 0) {
            xs
        } else {
            xa_be_a64_peep_trap_rw(xs, dup_m, None)
        }
    }
}

/// Public wrapper for signed range-check fusion with empty `copy-m`.
pub fn xa_be_a64_peep_fold_range(r: Val, lo: Val, r1: Val, ref_m: Val, flag_m: Val, x16_ok_p: Val) -> Val {
    xa_be_a64_peep_fold_range_cm(r, lo, r1, ref_m, flag_m, x16_ok_p, None)
}

/// Record/intersect forward-only incoming edge state `(copy and slot ext const tag csig mvclr)` at local label `tgt`.
/// Strip `x16`/`x17` from every register-tracked map to preserve strict intra-block scratch register discipline.
pub fn xa_be_a64_peep_record_edge(tgt: Val, copy_m: Val, and_m: Val, slot_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, back_m: Val, edge_m: Val) -> Val {
    if ((!al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt)))) || back_m.contains_key(tgt)) {
        edge_m
    } else {
        let cm0 = if copy_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_copy(17, xa_be_a64_peep_al_del_copy(16, copy_m, None), None)
        };
        let am0 = if and_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_and(17, xa_be_a64_peep_al_del_and(16, and_m, None), None)
        };
        let sm0 = if slot_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_slot_reg(17, xa_be_a64_peep_al_del_slot_reg(16, slot_m, None), None)
        };
        let em0 = if ext_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_ext(17, xa_be_a64_peep_al_del_ext(16, ext_m, None), None)
        };
        let kc0 = xa_be_a64_peep_al_del_key(17, xa_be_a64_peep_al_del_key(16, head(kt)));
        let kt0 = xa_be_a64_peep_al_del_key(17, xa_be_a64_peep_al_del_key(16, tail(kt)));
        let cs0 = xa_be_a64_peep_csig_kill(17, xa_be_a64_peep_csig_kill(16, cmp_sig));
        if (!edge_m.contains_key(tgt)) {
            map_put(edge_m, tgt, vec![cm0, am0, sm0, em0, kc0, kt0, cs0, mvclr_p])
        } else {
            let prev = edge_m.get(tgt);
            map_put(edge_m, tgt, vec![
                xa_be_a64_peep_al_isect(nth(0, prev), cm0, None),
                xa_be_a64_peep_al_isect(nth(1, prev), am0, None),
                xa_be_a64_peep_al_isect(nth(2, prev), sm0, None),
                xa_be_a64_peep_al_isect(nth(3, prev), em0, None),
                xa_be_a64_peep_const_isect(nth(4, prev), kc0, None),
                xa_be_a64_peep_al_isect(nth(5, prev), kt0, None),
                (if (nth(6, prev) == cs0) { cs0 } else { None }),
                (if al_truthy(&(nth(7, prev))) { mvclr_p } else { None })
            ])
        }
    }
}

/// Derive branch-sensitive `(taken-kt . fall-kt)` for `(bcond cc tgt)` using `cmp-sig` and `and-m`.
pub fn xa_be_a64_peep_refine_bcond(cc: Val, cmp_sig: Val, and_m: Val, kt: Val) -> Val {
    if cmp_sig.is_none() {
        cons(kt, kt)
    } else {
        let ci = nth(0, cmp_sig);
        let cop = head(ci);
        if (al_eq(cop, sym("cmp-i")) && (nth(1, ci) < 31)) {
            let r = nth(1, ci);
            let imm = nth(2, ci);
            let am_hit = if ((imm >= 0) && (imm <= 7) && (!and_m.is_none())) {
                xa_be_a64_peep_al_get(r, and_m)
            } else {
                None
            };
            let tag_base = if (pairp(am_hit) &&
                    al_eq(nth(1, am_hit), sym("and-bm")) &&
                    (nth(2, am_hit) == 0) &&
                    (nth(3, am_hit) == 2)) {
                nth(0, am_hit)
            } else {
                -1
            };
            let eq_kt0 = xa_be_a64_peep_kt_set(r, imm, (imm & 7), kt);
            let eq_kt = if (tag_base >= 0) {
                xa_be_a64_peep_kt_set(tag_base, xa_be_a64_peep_al_get(tag_base, head(eq_kt0)), imm, eq_kt0)
            } else {
                eq_kt0
            };
            let ne_kt = if ((imm == 0) && (xa_be_a64_peep_al_get(r, head(kt))).is_none()) {
                xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
            } else {
                kt
            };
            if ((cc == "eq") || (cc == "e")) {
                cons(eq_kt, ne_kt)
            } else if (cc == "ne") {
                cons(ne_kt, eq_kt)
            } else {
                cons(kt, kt)
            }
        } else if (al_eq(cop, sym("tst-bm")) && (nth(1, ci) < 31) && (nth(2, ci) == 0) && (nth(3, ci) == 2)) {
            let r = nth(1, ci);
            let z_kt0 = xa_be_a64_peep_kt_set(r, xa_be_a64_peep_al_get(r, head(kt)), 0, kt);
            let ohit = (if and_m.is_none() { None } else { xa_be_a64_peep_al_get(r, and_m) });
            let z_kt = if (pairp(ohit) && al_eq(nth(1, ohit), sym("orr-r"))) {
                {
                    let ra = nth(0, ohit);
                    let rb = nth(2, ohit);
                    let kt1 = xa_be_a64_peep_kt_set(ra, xa_be_a64_peep_al_get(ra, head(z_kt0)), 0, z_kt0);
                    xa_be_a64_peep_kt_set(rb, xa_be_a64_peep_al_get(rb, head(kt1)), 0, kt1)
                }
            } else {
                z_kt0
            };
            if ((cc == "eq") || (cc == "e")) {
                cons(z_kt, kt)
            } else if (cc == "ne") {
                cons(kt, z_kt)
            } else {
                cons(kt, kt)
            }
        } else {
            cons(kt, kt)
        }
    }
}

/// Update `kt` after an `and-bm`/`and-bm0` instruction (propagating tag-extract constants, cleared low-3-bit tag0, or preserved low tags).
// local
fn xa_be_a64_peep_kt_and_bm(op: Val, d: Val, rn: Val, immr: Val, imms: Val, kt: Val) -> Val {
    let rt = (if ((rn < 31) && (!tail(kt).is_none())) { xa_be_a64_peep_al_get(rn, tail(kt)) } else { None });
    if (al_eq(op, sym("and-bm")) && (immr == 0) && (imms == 2) && (!rt.is_none())) {
        xa_be_a64_peep_kt_set(d, rt, rt, kt)
    } else if (al_eq(op, sym("and-bm")) && (immr >= 1) && (immr <= 61) && (imms == al_wrap((immr - 1)))) {
        xa_be_a64_peep_kt_set(d, None, 0, kt)
    } else if (al_eq(op, sym("and-bm")) && (immr == 0) && (imms >= 2) && (!rt.is_none())) {
        xa_be_a64_peep_kt_set(d, None, rt, kt)
    } else {
        xa_be_a64_peep_kt_kill(d, kt)
    }
}

/// Single-pass O(n) forward AArch64 peephole optimizer with forward-edge state intersection (`edge-m`),
/// branch-sensitive `const-m`/`tag-m` propagation, static branch folding, compare-branch jump threading,
/// signed range-check fusion, `[x28+224]` clear tracking, and `fpd-env` x29-derived alias tracking.
/// `cfg` is `(vec ref-m flag-m ret1-m back-m sv-m x16-ok-p [cmpbr-m])`.
pub fn xa_be_a64_peep_run_r6(xs: Val, cfg: Val, safe_slot_min: Val, fpd_env: Val, fpd: Val, copy_m: Val, and_m: Val, slot_m0: Val, qslot_m0: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (acc.is_none() && (cfg.len() == 6)) {
        xa_be_a64_peep_run_r6(xs, xa_be_a64_peep_cfg_upgrade(xs, cfg), safe_slot_min, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
    } else {
        let ins0 = head(xs);
        let ins = (if copy_m.is_none() { ins0 } else { xa_be_a64_peep_copy_prop_fpd(ins0, copy_m, fpd) });
        let r1 = tail(xs);
        let op = head(ins);
        let fpd_hit = (if (!(fpd == 0)) { xa_be_a64_peep_fpd_store_hit_p(ins, fpd) } else { None });
        let slot_m = (if al_truthy(&(fpd_hit)) { None } else { slot_m0 });
        let qslot_m = (if al_truthy(&(fpd_hit)) { None } else { qslot_m0 });
        let fpd1 = (if fpd_env.is_none() { 0 } else { xa_be_a64_peep_fpd_step(ins, fpd, fpd_env, safe_slot_min) });
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let lbl = head(tail(ins));
            let ref_m = cfg[0];
            let back_m = cfg[3];
            let fall_p = (
                acc.is_none() ||
                (!(al_truthy(&({
                    let __xar_case_k_2 = head(head(acc));
                    if __xar_case_k_2 == sym("b") || __xar_case_k_2 == sym("b-far") || __xar_case_k_2 == sym("ret") || __xar_case_k_2 == sym("brk") || __xar_case_k_2 == sym("br") {
                        true
                    } else {
                        None
                    }
                }))))
            );
            let acc1 = xa_be_a64_peep_trim_acc_lbl(acc, lbl);
            if (al_truthy(&(xa_be_a64_peep_local_lbl_p(lbl))) && (!ref_m.contains_key(lbl))) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc1)
            } else if (al_truthy(&(xa_be_a64_peep_local_lbl_p(lbl))) &&
                (!back_m.contains_key(lbl)) &&
                edge_m.contains_key(lbl)) {
                let ec = edge_m.get(lbl);
                let cm_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_al_isect(copy_m, nth(0, ec), None)
                } else {
                    nth(0, ec)
                };
                let am_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_al_isect(and_m, nth(1, ec), None)
                } else {
                    nth(1, ec)
                };
                let sm_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_al_isect(slot_m, nth(2, ec), None)
                } else {
                    nth(2, ec)
                };
                let em_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_al_isect(ext_m, nth(3, ec), None)
                } else {
                    nth(3, ec)
                };
                let kc_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_const_isect(head(kt), nth(4, ec), None)
                } else {
                    nth(4, ec)
                };
                let kt_in = if al_truthy(&(fall_p)) {
                    xa_be_a64_peep_al_isect(tail(kt), nth(5, ec), None)
                } else {
                    nth(5, ec)
                };
                let cs_in = if al_truthy(&(fall_p)) {
                    (if (cmp_sig == nth(6, ec)) { cmp_sig } else { None })
                } else {
                    nth(6, ec)
                };
                let mv_in = if al_truthy(&(fall_p)) {
                    (if al_truthy(&(mvclr_p)) { nth(7, ec) } else { None })
                } else {
                    nth(7, ec)
                };
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm_in, am_in, sm_in, None, em_in, cons(kc_in, kt_in), cs_in, mv_in, edge_m, cons(ins, acc1))
            } else {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc1))
            }
        } else if __xar_case_k == sym("mov-rr") {
            let d = head(tail(ins));
            let s = nth(2, ins);
            let fmo = if ((d < 31) && (s < 31) && (!(d == 29)) && (!(d == s)) && pairp(r1)) {
                {
                    let f0 = xa_be_a64_peep_fold_mov_op(d, s, head(r1));
                    if (!f0.is_none()) {
                        f0
                    } else {
                        xa_be_a64_peep_fold_mov_mem(d, s, head(r1), tail(r1))
                    }
                }
            } else {
                None
            };
            let fmc = if (fmo.is_none() && (d < 31) && (s < 31) && (!(d == 29)) && (!(d == s))) {
                xa_be_a64_peep_fold_mov_cmp_br(d, s, r1, cfg[2])
            } else {
                None
            };
            if (d == s) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if (!fmo.is_none()) {
                xa_be_a64_peep_run_r6(cons(fmo, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if (!fmc.is_none()) {
                xa_be_a64_peep_run_r6(fmc, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if ((d < 31) && (!(d == 29)) && pairp(r1) && al_truthy(&(xa_be_a64_peep_kills_gpr_p(head(r1), d)))) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if ((d < 31) &&
                (s < 31) &&
                (!copy_m.is_none()) &&
                al_truthy(&({
                    let c1 = xa_be_a64_peep_al_get(d, copy_m);
                    let c2 = xa_be_a64_peep_al_get(s, copy_m);
                    (((!c1.is_none()) && (c1 == s)) || ((!c2.is_none()) && (c2 == d)))
                }))) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if ((d < 31) && (s < 31)) {
                let cm1 = cons(
                    cons(d, s),
                    (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(d, copy_m, None) })
                );
                let am1 = (if and_m.is_none() { None } else { xa_be_a64_peep_al_del_and(d, and_m, None) });
                let fp_ref = (s == 29);
                let sm1 = (if al_truthy(&(fp_ref)) { None } else { (if slot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) }) });
                let qsm1 = (if al_truthy(&(fp_ref)) { None } else { qslot_m });
                let sext = (if ext_m.is_none() { None } else { xa_be_a64_peep_al_get(s, ext_m) });
                let em0 = (if ext_m.is_none() { None } else { xa_be_a64_peep_al_del_ext(d, ext_m, None) });
                let em1 = (if sext.is_none() { em0 } else { cons(cons(d, sext), em0) });
                let sc = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(s, head(kt)) });
                let st = (if tail(kt).is_none() { None } else { xa_be_a64_peep_al_get(s, tail(kt)) });
                let kt1 = xa_be_a64_peep_kt_set(d, sc, st, kt);
                let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            } else {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc))
            }
        } else if __xar_case_k == sym("b") {
            let tgt = head(tail(ins));
            let back_m = cfg[3];
            let th = xa_be_a64_peep_thread_cmpbr(tgt, kt, cfg[6], cfg[1]);
            if (!th.is_none()) {
                xa_be_a64_peep_run_r6(cons(vec![sym("b"), th], r1), xa_be_a64_peep_cfg_retarget(cfg, tgt, th), safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if al_truthy(&(xa_be_a64_peep_leading_lbl_p(r1, tgt))) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if (pairp(acc) &&
                al_truthy(&({
                    let op0 = head(head(acc));
                    if (al_eq(op0, sym("bcond")) ||
                            al_eq(op0, sym("cbz")) ||
                            al_eq(op0, sym("cbnz")) ||
                            al_eq(op0, sym("tbz")) ||
                            al_eq(op0, sym("tbnz"))) {
                        xa_be_a64_peep_leading_lbl_p(r1, xa_be_a64_peep_br_tgt(head(acc)))
                    } else {
                        None
                    }
                }))) {
                let inv = xa_be_a64_peep_invert_br(head(acc), tgt);
                let em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m);
                if (!inv.is_none()) {
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(inv, tail(acc)))
                } else {
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(ins, acc))
                }
            } else {
                let em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(ins, acc))
            }
        } else {
            xa_be_a64_peep_run_r6_g2(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
        }
    }
}

/// Dispatch group 2 of `xa-be-a64-peep-run-r6` covering the `bcond cbz cbnz tbz tbnz` arm, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g3`.
// local
fn xa_be_a64_peep_run_r6_g2(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        let tgt = xa_be_a64_peep_br_tgt(ins);
        let ref_m = cfg[0];
        let flag_m = cfg[1];
        let r1s = xa_be_a64_peep_skip_unref_lbls(r1, ref_m);
        let back_m = cfg[3];
        let select_ex = xa_be_a64_peep_fold_select_ex(ins, r1, tgt, ref_m, back_m, flag_m, cfg[5]);
        let tbr = if select_ex.is_none() {
            xa_be_a64_peep_fold_tbnz63_range(ins, r1, ref_m, flag_m, copy_m)
        } else {
            None
        };
        let ccmp = if (select_ex.is_none() && tbr.is_none() && al_eq(op, sym("bcond"))) {
            xa_be_a64_peep_fold_ccmp(ins, r1, flag_m, copy_m)
        } else {
            None
        };
        let td = if (select_ex.is_none() && tbr.is_none() && ccmp.is_none()) {
            xa_be_a64_peep_fold_tail_diamond(ins, r1, tgt, ref_m, back_m)
        } else {
            None
        };
        let stat = (if (al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) { {
            let cv = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(nth(1, ins), head(kt)) });
            if cv.is_none() {
                sym("unk")
            } else if (cv == 0) {
                if al_eq(op, sym("cbz")) {
                    true
                } else {
                    sym("f")
                }
            } else {
                if al_eq(op, sym("cbz")) {
                    sym("f")
                } else {
                    true
                }
            }
        } } else { (if (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) { {
            let r = nth(1, ins);
            let bit = nth(2, ins);
            let cv = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, head(kt)) });
            let tv = (if ((bit <= 2) && (!tail(kt).is_none())) { xa_be_a64_peep_al_get(r, tail(kt)) } else { None });
            if (numberp(cv) && ((bit <= 59) || (bit == 63))) {
                let set_p = (if (bit == 63) { (cv < 0) } else { (!((cv & al_wrap((1 << (bit & 63)))) == 0)) });
                if al_eq(op, sym("tbnz")) {
                    if al_truthy(&(set_p)) {
                        true
                    } else {
                        sym("f")
                    }
                } else if al_truthy(&(set_p)) {
                    sym("f")
                } else {
                    true
                }
            } else if (!tv.is_none()) {
                let set_p = (!((tv & al_wrap((1 << (bit & 63)))) == 0));
                if al_eq(op, sym("tbnz")) {
                    if al_truthy(&(set_p)) {
                        true
                    } else {
                        sym("f")
                    }
                } else if al_truthy(&(set_p)) {
                    sym("f")
                } else {
                    true
                }
            } else {
                sym("unk")
            }
        } } else { (if (al_eq(op, sym("bcond")) && (!cmp_sig.is_none()) && al_eq(head(nth(0, cmp_sig)), sym("cmp-i"))) { {
            let ci = nth(0, cmp_sig);
            let r = nth(1, ci);
            let imm = nth(2, ci);
            let cc = nth(1, ins);
            let cv = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, head(kt)) });
            let tv = (if tail(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, tail(kt)) });
            if numberp(cv) {
                xa_be_a64_peep_eval_cmp_cc(cc, cv, imm)
            } else if (al_eq(cv, sym("nz")) && (imm == 0) && ((cc == "eq") || (cc == "e"))) {
                sym("f")
            } else if (al_eq(cv, sym("nz")) && (imm == 0) && (cc == "ne")) {
                true
            } else if ((!tv.is_none()) && (!((imm & 7) == tv)) && ((cc == "eq") || (cc == "e"))) {
                sym("f")
            } else if ((!tv.is_none()) && (!((imm & 7) == tv)) && (cc == "ne")) {
                true
            } else {
                sym("unk")
            }
        } } else { sym("unk") }) }) });
        if al_eq(stat, sym("f")) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_eq(stat, true) {
            xa_be_a64_peep_run_r6(cons(vec![sym("b"), tgt], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!select_ex.is_none()) {
            xa_be_a64_peep_run_r6(xa_append_fast(head(select_ex), tail(select_ex)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!tbr.is_none()) {
            xa_be_a64_peep_run_r6(tbr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!ccmp.is_none()) {
            xa_be_a64_peep_run_r6(ccmp, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, None, mvclr_p, edge_m, acc)
        } else if (!td.is_none()) {
            xa_be_a64_peep_run_r6(td, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_truthy(&(xa_be_a64_peep_leading_lbl_p(r1, tgt))) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (pairp(r1s) &&
            al_eq(head(head(r1s)), sym("b")) &&
            al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(r1s), tgt)))) {
            let tgt2 = nth(1, head(r1s));
            let inv = xa_be_a64_peep_invert_br(ins, tgt2);
            if (!inv.is_none()) {
                if al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(r1s), tgt2))) {
                    xa_be_a64_peep_run_r6(tail(r1s), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else {
                    xa_be_a64_peep_run_r6(cons(inv, tail(r1s)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                }
            } else {
                let em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, em1, cons(ins, acc))
            }
        } else {
            let ref_pr = (if al_eq(op, sym("cbz")) { {
                let r = nth(1, ins);
                cons(
                    xa_be_a64_peep_kt_set(r, 0, 0, kt),
                    if (xa_be_a64_peep_al_get(r, head(kt))).is_none() {
                        xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
                    } else {
                        kt
                    }
                )
            } } else { (if al_eq(op, sym("cbnz")) { {
                let r = nth(1, ins);
                cons(
                    if (xa_be_a64_peep_al_get(r, head(kt))).is_none() {
                        xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
                    } else {
                        kt
                    },
                    xa_be_a64_peep_kt_set(r, 0, 0, kt)
                )
            } } else { (if al_eq(op, sym("bcond")) { xa_be_a64_peep_refine_bcond(nth(1, ins), cmp_sig, and_m, kt) } else { cons(kt, kt) }) }) });
            let em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, head(ref_pr), cmp_sig, mvclr_p, back_m, edge_m);
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, tail(ref_pr), cmp_sig, mvclr_p, em1, cons(ins, acc))
        }
    } else {
        xa_be_a64_peep_run_r6_g3(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
    }
}

/// Dispatch group 3 of `xa-be-a64-peep-run-r6` covering the `cmp-i` through `cmp-r tst-r cmp-r-lsl cmp-r-lsr cmp-r...` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g4`.
// local
fn xa_be_a64_peep_run_r6_g3(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("cmp-i") {
        let r = head(tail(ins));
        let imm = nth(2, ins);
        let flag_m = cfg[1];
        let next_bcond = (pairp(r1) && al_eq(head(head(r1)), sym("bcond")));
        let st_br = if (al_truthy(&(next_bcond)) && (r < 31) && ((!head(kt).is_none()) || (!tail(kt).is_none()))) {
            {
                let cv = (if head(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, head(kt)) });
                let tv = (if tail(kt).is_none() { None } else { xa_be_a64_peep_al_get(r, tail(kt)) });
                if ((!cv.is_none()) || (!tv.is_none())) {
                    let cc1 = nth(1, head(r1));
                    let raw = (if numberp(cv) { xa_be_a64_peep_eval_cmp_cc(cc1, cv, imm) } else { (if (al_eq(cv, sym("nz")) && (imm == 0) && ((cc1 == "eq") || (cc1 == "e"))) { sym("f") } else { (if (al_eq(cv, sym("nz")) && (imm == 0) && (cc1 == "ne")) { true } else { (if ((!tv.is_none()) && (!((imm & 7) == tv)) && ((cc1 == "eq") || (cc1 == "e"))) { sym("f") } else { (if ((!tv.is_none()) && (!((imm & 7) == tv)) && (cc1 == "ne")) { true } else { sym("unk") }) }) }) }) });
                    if (al_eq(raw, sym("f")) && al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16)))) {
                        sym("f")
                    } else if (al_eq(raw, true) &&
                        al_truthy(&({
                            let btgt = nth(2, head(r1));
                            ((!al_truthy(&(xa_be_a64_peep_local_lbl_p(btgt)))) || flag_m.contains_key(btgt))
                        }))) {
                        true
                    } else {
                        sym("unk")
                    }
                } else {
                    sym("unk")
                }
            }
        } else {
            sym("unk")
        };
        let rng = if (al_truthy(&(next_bcond)) && al_eq(st_br, sym("unk"))) {
            xa_be_a64_peep_fold_range_cm(r, imm, r1, cfg[0], flag_m, cfg[5], copy_m)
        } else {
            None
        };
        let c1b = if (al_truthy(&(next_bcond)) && al_eq(st_br, sym("unk")) && rng.is_none()) {
            xa_be_a64_peep_fold_cmp_1bit(r, imm, r1, flag_m, cfg[5], copy_m)
        } else {
            None
        };
        if al_eq(st_br, sym("f")) {
            xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_eq(st_br, true) {
            xa_be_a64_peep_run_r6(cons(vec![sym("b"), nth(2, head(r1))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!rng.is_none()) {
            xa_be_a64_peep_run_r6(rng, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!c1b.is_none()) {
            xa_be_a64_peep_run_r6(c1b, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((imm == 0) &&
            (r < 29) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("cset")) &&
            (nth(1, head(r1)) < 29) &&
            ((nth(2, head(r1)) == "ne") || (nth(2, head(r1)) == "eq") || (nth(2, head(r1)) == "e")) &&
            (xa_be_a64_peep_reg_ext(r, ext_m) == cons(sym("zext"), 0)) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16)))) {
            let cd = nth(1, head(r1));
            let ccc = nth(2, head(r1));
            let rw = if (ccc == "ne") {
                (if (cd == r) { tail(r1) } else { cons(vec![sym("mov-rr"), cd, r], tail(r1)) })
            } else {
                cons(vec![sym("eor-bm"), cd, r, 0, 0], tail(r1))
            };
            xa_be_a64_peep_run_r6(rw, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((imm == 0) &&
            (r < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("bcond")) &&
            al_truthy(&({
                let cc1 = nth(1, head(r1));
                (
                    (cc1 == "eq") ||
                    (
                        (cc1 == "e") ||
                        (
                            (cc1 == "ne") ||
                            (
                                (cc1 == "lt") ||
                                (
                                    (cc1 == "l") ||
                                    (
                                        (cc1 == "ge") ||
                                        (
                                            (cc1 == "ls") ||
                                            (
                                                (cc1 == "be") ||
                                                (
                                                    (cc1 == "hi") ||
                                                    (
                                                        (cc1 == "a") ||
                                                        (
                                                            (cc1 == "cc") ||
                                                            ((cc1 == "lo") || ((cc1 == "b") || ((cc1 == "cs") || ((cc1 == "hs") || (cc1 == "ae")))))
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
            }))) {
            let cc1 = nth(1, head(r1));
            let tgt1 = nth(2, head(r1));
            if ((cc1 == "cc") || (cc1 == "lo") || (cc1 == "b")) {
                if al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16))) {
                    xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else {
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
                }
            } else if ((cc1 == "cs") || (cc1 == "hs") || (cc1 == "ae")) {
                if ((!al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt1)))) || flag_m.contains_key(tgt1)) {
                    xa_be_a64_peep_run_r6(cons(vec![sym("b"), tgt1], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else {
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
                }
            } else if al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail(r1), tgt1, flag_m))) {
                let br1 = (if ((cc1 == "eq") || (cc1 == "e") || (cc1 == "ls") || (cc1 == "be")) { vec![sym("cbz"), r, tgt1] } else { (if ((cc1 == "ne") || (cc1 == "hi") || (cc1 == "a")) { vec![sym("cbnz"), r, tgt1] } else { (if ((cc1 == "lt") || (cc1 == "l")) { vec![sym("tbnz"), r, 63, tgt1] } else { vec![sym("tbz"), r, 63, tgt1] }) }) });
                xa_be_a64_peep_run_r6(cons(br1, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
            }
        } else if ((!cmp_sig.is_none()) && (nth(0, cmp_sig) == ins)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("tst-bm") {
        let r = head(tail(ins));
        let flag_m = cfg[1];
        let tag_st = if ((nth(2, ins) == 0) &&
                (nth(3, ins) == 2) &&
                (r < 31) &&
                (!tail(kt).is_none()) &&
                pairp(r1) &&
                al_eq(head(head(r1)), sym("bcond")) &&
                ((nth(1, head(r1)) == "eq") || (nth(1, head(r1)) == "e") || (nth(1, head(r1)) == "ne"))) {
            {
                let tv = xa_be_a64_peep_al_get(r, tail(kt));
                if tv.is_none() {
                    sym("unk")
                } else {
                    let taken = (if (nth(1, head(r1)) == "ne") { (!(tv == 0)) } else { (tv == 0) });
                    let btgt = nth(2, head(r1));
                    if (al_truthy(&(taken)) &&
                        ((!al_truthy(&(xa_be_a64_peep_local_lbl_p(btgt)))) || flag_m.contains_key(btgt))) {
                        true
                    } else if ((!al_truthy(&(taken))) && al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16)))) {
                        sym("f")
                    } else {
                        sym("unk")
                    }
                }
            }
        } else {
            sym("unk")
        };
        if al_eq(tag_st, sym("f")) {
            xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_eq(tag_st, true) {
            xa_be_a64_peep_run_r6(cons(vec![sym("b"), nth(2, head(r1))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((nth(3, ins) == 0) &&
            (r < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("bcond")) &&
            ((nth(1, head(r1)) == "eq") || (nth(1, head(r1)) == "ne")) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail(r1), nth(2, head(r1)), flag_m)))) {
            let tb = vec![
                (if (nth(1, head(r1)) == "eq") { sym("tbz") } else { sym("tbnz") }),
                r,
                (al_wrap((64 - nth(2, ins))) & 63),
                nth(2, head(r1))
            ];
            xa_be_a64_peep_run_r6(cons(tb, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((!cmp_sig.is_none()) && (nth(0, cmp_sig) == ins)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-bm0") {
        if ((!cmp_sig.is_none()) && (nth(0, cmp_sig) == ins)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, nth(1, ins), -1], mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        if ((!cmp_sig.is_none()) && (nth(0, cmp_sig) == ins)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, vec![ins, nth(1, ins), nth(2, ins)], mvclr_p, edge_m, cons(ins, acc))
        }
    } else {
        xa_be_a64_peep_run_r6_g4(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
    }
}

/// Dispatch group 4 of `xa-be-a64-peep-run-r6` covering the `add-i sub-i` through `ubfm sbfm` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g5`.
// local
fn xa_be_a64_peep_run_r6_g4(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") {
        let retgt = xa_be_a64_peep_try_retarget(ins, r1);
        if ((nth(1, ins) == nth(2, ins)) && (nth(3, ins) == 0)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let aa = (if pairp(r1) { xa_be_a64_peep_fold_add_add(ins, head(r1)) } else { None });
            if al_eq(aa, sym("nop")) {
                xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if (!aa.is_none()) {
                xa_be_a64_peep_run_r6(cons(aa, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let folded = (if pairp(r1) { xa_be_a64_peep_fold_add_load(ins, head(r1)) } else { None });
                if (!folded.is_none()) {
                    xa_be_a64_peep_run_r6(cons(folded, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else {
                    let d = nth(1, ins);
                    let rn = nth(2, ins);
                    let imm = nth(3, ins);
                    let sig = if ((d < 31) && (rn < 31) && (!(d == rn)) && (!(rn == 29))) {
                        vec![rn, op, imm]
                    } else {
                        None
                    };
                    let cur = (if (sig.is_none() || and_m.is_none()) { None } else { xa_be_a64_peep_al_get(d, and_m) });
                    if ((!sig.is_none()) && (cur == sig)) {
                        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                    } else {
                        let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                            xa_be_a64_peep_al_del_copy(d, copy_m, None)
                        } else {
                            copy_m
                        };
                        let am0 = if ((d < 31) && (!and_m.is_none())) {
                            xa_be_a64_peep_al_del_and(d, and_m, None)
                        } else {
                            and_m
                        };
                        let am1 = (if sig.is_none() { am0 } else { cons(cons(d, sig), am0) });
                        let em1 = if ((d < 31) && (!ext_m.is_none())) {
                            xa_be_a64_peep_al_del_ext(d, ext_m, None)
                        } else {
                            ext_m
                        };
                        let fp_ref = (rn == 29);
                        let sm1 = (if al_truthy(&(fp_ref)) { None } else { (if ((d < 31) && (!slot_m.is_none())) { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) } else { slot_m }) });
                        let qsm1 = (if al_truthy(&(fp_ref)) { None } else { qslot_m });
                        let kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7]);
                        let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
                        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
                    }
                }
            }
        }
    } else if __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        let d = nth(1, ins);
        let rn = nth(2, ins);
        let immr = nth(3, ins);
        let imms = nth(4, ins);
        let is_lsl = (al_eq(op, sym("ubfm")) && ((immr >= 1) && (imms == al_wrap((immr - 1)))));
        let lsl_k = (if al_truthy(&(is_lsl)) { al_wrap((64 - immr)) } else { 0 });
        let retgt = xa_be_a64_peep_try_retarget(ins, r1);
        let sh_alu = if (retgt.is_none() && pairp(r1)) {
            xa_be_a64_peep_fold_shift_alu_ex(ins, head(r1), tail(r1))
        } else {
            None
        };
        if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((immr == 0) &&
            (d < 31) &&
            (rn < 31) &&
            (!ext_m.is_none()) &&
            al_truthy(&(xa_be_a64_peep_ext_redundant_p(xa_be_a64_peep_al_get(rn, ext_m), al_eq(op, sym("sbfm")), imms)))) {
            if (d == rn) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(cons(vec![sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            }
        } else if (al_truthy(&(is_lsl)) &&
            (d < 31) &&
            (rn < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("and-bm")) &&
            (nth(1, head(r1)) < 31) &&
            (nth(2, head(r1)) == d) &&
            (nth(3, head(r1)) >= 1) &&
            (nth(4, head(r1)) == al_wrap((nth(3, head(r1)) - 1))) &&
            (al_wrap((64 - nth(3, head(r1)))) <= lsl_k)) {
            let d2 = nth(1, head(r1));
            xa_be_a64_peep_run_r6(if (d2 == d) {
                cons(ins, tail(r1))
            } else {
                cons(ins, cons(vec![sym("mov-rr"), d2, d], tail(r1)))
            }, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (al_truthy(&(is_lsl)) &&
            (d < 31) &&
            (rn < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("and-bm")) &&
            (nth(1, head(r1)) == d) &&
            (nth(2, head(r1)) == d) &&
            al_truthy(&({
                let ir1 = nth(3, head(r1));
                let lo = (if (ir1 == 0) { 0 } else { al_wrap((64 - ir1)) });
                let hi = al_wrap((lo + nth(4, head(r1))));
                ((lo <= lsl_k) && (hi < 63))
            }))) {
            let ir1 = nth(3, head(r1));
            let lo = (if (ir1 == 0) { 0 } else { al_wrap((64 - ir1)) });
            let hi = al_wrap((lo + nth(4, head(r1))));
            let repl = if (hi < lsl_k) {
                vec![sym("movz"), d, 0, 0]
            } else {
                vec![sym("ubfm"), d, rn, immr, al_wrap((hi - lsl_k))]
            };
            xa_be_a64_peep_run_r6(cons(repl, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (al_truthy(&(is_lsl)) &&
            (d < 31) &&
            (rn < 31) &&
            pairp(r1) &&
            (al_eq(head(head(r1)), sym("sbfm")) || al_eq(head(head(r1)), sym("ubfm"))) &&
            (nth(1, head(r1)) == d) &&
            (nth(2, head(r1)) == d) &&
            (nth(3, head(r1)) >= lsl_k) &&
            (nth(4, head(r1)) == 63)) {
            xa_be_a64_peep_run_r6(cons(
                vec![head(head(r1)), d, rn, al_wrap((nth(3, head(r1)) - lsl_k)), al_wrap((63 - lsl_k))],
                tail(r1)
            ), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (al_eq(op, sym("sbfm")) &&
            (imms == 63) &&
            (d < 31) &&
            (rn < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("sbfm")) &&
            (nth(1, head(r1)) == d) &&
            (nth(2, head(r1)) == d) &&
            (nth(3, head(r1)) == 0) &&
            (al_wrap((immr + nth(4, head(r1)))) <= 63)) {
            xa_be_a64_peep_run_r6(cons(vec![sym("sbfm"), d, rn, immr, al_wrap((immr + nth(4, head(r1))))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
            (imms == 63) &&
            (d < 31) &&
            (rn < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("and-bm")) &&
            (nth(1, head(r1)) == d) &&
            (nth(2, head(r1)) == d) &&
            (nth(3, head(r1)) == 0) &&
            (al_wrap((immr + nth(4, head(r1)))) <= 63)) {
            xa_be_a64_peep_run_r6(cons(vec![sym("ubfm"), d, rn, immr, al_wrap((immr + nth(4, head(r1))))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!sh_alu.is_none()) {
            xa_be_a64_peep_run_r6(cons(sh_alu, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
            } else {
                copy_m
            };
            let am1 = if ((d < 31) && (!and_m.is_none())) {
                xa_be_a64_peep_al_del_and(d, and_m, None)
            } else {
                and_m
            };
            let sm1 = if ((d < 31) && (!slot_m.is_none())) {
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
            } else {
                slot_m
            };
            let em0 = if ((d < 31) && (!ext_m.is_none())) {
                xa_be_a64_peep_al_del_ext(d, ext_m, None)
            } else {
                ext_m
            };
            let em1 = if ((d < 31) && (imms >= immr)) {
                cons(
                    cons(
                        d,
                        cons((if al_eq(op, sym("sbfm")) { sym("sext") } else { sym("zext") }), al_wrap((imms - immr)))
                    ),
                    em0
                )
            } else {
                em0
            };
            let kt1 = if (al_truthy(&(is_lsl)) && (lsl_k >= 3)) {
                xa_be_a64_peep_kt_set(d, None, 0, kt)
            } else {
                xa_be_a64_peep_kt_kill(d, kt)
            };
            let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        }
    } else {
        xa_be_a64_peep_run_r6_g5(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
    }
}

/// Dispatch group 5 of `xa-be-a64-peep-run-r6` covering the `and-bm and-bm0` through `cmp-sp cmp-r-asr63 ccmp-i fcmp-d fcmp-s` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g6`.
// local
fn xa_be_a64_peep_run_r6_g5(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") {
        let d = nth(1, ins);
        let rn = nth(2, ins);
        let immr = nth(3, ins);
        let imms = nth(4, ins);
        let retgt = xa_be_a64_peep_try_retarget(ins, r1);
        if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (al_eq(op, sym("and-bm")) &&
            (immr == 0) &&
            (d < 31) &&
            (rn < 31) &&
            (!ext_m.is_none()) &&
            al_truthy(&(xa_be_a64_peep_ext_redundant_p(xa_be_a64_peep_al_get(rn, ext_m), None, imms)))) {
            if (d == rn) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(cons(vec![sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            }
        } else if (al_eq(op, sym("and-bm")) &&
            (immr == 61) &&
            (imms == 60) &&
            (d < 31) &&
            (rn < 31) &&
            (xa_be_a64_peep_reg_tag(rn, kt) == 0)) {
            if (d == rn) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(cons(vec![sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            }
        } else if ((d < 31) && (rn < 31)) {
            let sig = vec![rn, op, immr, imms];
            let cur = (if and_m.is_none() { None } else { xa_be_a64_peep_al_get(d, and_m) });
            if (cur == sig) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let cm1 = (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(d, copy_m, None) });
                let am0 = (if and_m.is_none() { None } else { xa_be_a64_peep_al_del_and(d, and_m, None) });
                let am1 = (if (d == rn) { am0 } else { cons(cons(d, sig), am0) });
                let sm1 = (if slot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) });
                let em0 = (if ext_m.is_none() { None } else { xa_be_a64_peep_al_del_ext(d, ext_m, None) });
                let em1 = if (al_eq(op, sym("and-bm")) && (immr == 0)) {
                    cons(cons(d, cons(sym("zext"), imms)), em0)
                } else {
                    em0
                };
                let kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt);
                let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            }
        } else if (d < 31) {
            let cm1 = (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_a64_peep_al_del_and(d, and_m, None) });
            let sm1 = (if slot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) });
            let em0 = (if ext_m.is_none() { None } else { xa_be_a64_peep_al_del_ext(d, ext_m, None) });
            let em1 = if (al_eq(op, sym("and-bm")) && (immr == 0)) {
                cons(cons(d, cons(sym("zext"), imms)), em0)
            } else {
                em0
            };
            let kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt);
            let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("mul") {
        let retgt = xa_be_a64_peep_try_retarget(ins, r1);
        let ma = if (retgt.is_none() && pairp(r1)) {
            xa_be_a64_peep_fold_mul_add_ex(ins, head(r1), tail(r1))
        } else {
            None
        };
        if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!ma.is_none()) {
            xa_be_a64_peep_run_r6(cons(ma, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let d = nth(1, ins);
            let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
            } else {
                copy_m
            };
            let am1 = if ((d < 31) && (!and_m.is_none())) {
                xa_be_a64_peep_al_del_and(d, and_m, None)
            } else {
                and_m
            };
            let sm1 = if ((d < 31) && (!slot_m.is_none())) {
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
            } else {
                slot_m
            };
            let em1 = if ((d < 31) && (!ext_m.is_none())) {
                xa_be_a64_peep_al_del_ext(d, ext_m, None)
            } else {
                ext_m
            };
            let kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7]);
            let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("ldur-x") {
        let retgt = xa_be_a64_peep_try_retarget(ins, r1);
        if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let rt = nth(1, ins);
            let rn = nth(2, ins);
            let off = nth(3, ins);
            if ((rn == 29) && (rt < 31) && (off < 0) && (off >= safe_slot_min)) {
                let cached = (if slot_m.is_none() { None } else { xa_be_a64_peep_al_get(off, slot_m) });
                if ((!cached.is_none()) && (cached == rt)) {
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else if (!cached.is_none()) {
                    xa_be_a64_peep_run_r6(cons(vec![sym("mov-rr"), rt, cached], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                } else {
                    let cm1 = (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(rt, copy_m, None) });
                    let am1 = (if and_m.is_none() { None } else { xa_be_a64_peep_al_del_and(rt, and_m, None) });
                    let sm0 = if slot_m.is_none() {
                        None
                    } else {
                        xa_be_a64_peep_al_del_slot_reg(rt, xa_be_a64_peep_al_del_slot_off(off, slot_m, None), None)
                    };
                    let sm1 = (if (rt == 29) { sm0 } else { cons(cons(off, rt), sm0) });
                    let em1 = (if ext_m.is_none() { None } else { xa_be_a64_peep_al_del_ext(rt, ext_m, None) });
                    let kt1 = xa_be_a64_peep_kt_kill(rt, kt);
                    let cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig);
                    xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
                }
            } else {
                let cm1 = if ((rt < 31) && (!copy_m.is_none())) {
                    xa_be_a64_peep_al_del_copy(rt, copy_m, None)
                } else {
                    copy_m
                };
                let am1 = if ((rt < 31) && (!and_m.is_none())) {
                    xa_be_a64_peep_al_del_and(rt, and_m, None)
                } else {
                    and_m
                };
                let sm1 = if ((rt < 31) && (!slot_m.is_none())) {
                    xa_be_a64_peep_al_del_slot_reg(rt, slot_m, None)
                } else {
                    slot_m
                };
                let em1 = if ((rt < 31) && (!ext_m.is_none())) {
                    xa_be_a64_peep_al_del_ext(rt, ext_m, None)
                } else {
                    ext_m
                };
                let kt1 = xa_be_a64_peep_kt_kill(rt, kt);
                let cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            }
        }
    } else if __xar_case_k == sym("stur-x") {
        let rt = nth(1, ins);
        let rn = nth(2, ins);
        let off = nth(3, ins);
        if (!(rn == 29)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        } else if ((off < 0) && (off >= safe_slot_min)) {
            let cached = (if slot_m.is_none() { None } else { xa_be_a64_peep_al_get(off, slot_m) });
            if ((rt < 31) && (!cached.is_none()) && (cached == rt)) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let sm0 = (if slot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_overlap(off, 8, slot_m, None) });
                let sm1 = (if ((rt < 31) && (!(rt == 29))) { cons(cons(off, rt), sm0) } else { sm0 });
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, sm1, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
            }
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("ldur-q") {
        let rt = nth(1, ins);
        let rn = nth(2, ins);
        let off = nth(3, ins);
        if ((rn == 29) && (off < 0) && (off >= safe_slot_min)) {
            let cached = (if qslot_m.is_none() { None } else { xa_be_a64_peep_al_get(off, qslot_m) });
            if ((!cached.is_none()) && (cached == rt)) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else if (!cached.is_none()) {
                let qsm1 = xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, None);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(vec![sym("v-mov"), rt, cached], acc))
            } else {
                let qsm0 = if qslot_m.is_none() {
                    None
                } else {
                    xa_be_a64_peep_al_del_slot_reg(rt, xa_be_a64_peep_al_del_slot_off(off, qslot_m, None), None)
                };
                let qsm1 = cons(cons(off, rt), qsm0);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
            }
        } else {
            let qsm1 = (if qslot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, None) });
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("stur-q") {
        let rt = nth(1, ins);
        let rn = nth(2, ins);
        let off = nth(3, ins);
        if (!(rn == 29)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        } else if ((off < 0) && (off >= safe_slot_min)) {
            let cached = (if qslot_m.is_none() { None } else { xa_be_a64_peep_al_get(off, qslot_m) });
            if ((!cached.is_none()) && (cached == rt)) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let qsm0 = if qslot_m.is_none() {
                    None
                } else {
                    xa_be_a64_peep_al_del_slot_overlap(off, 16, qslot_m, None)
                };
                let qsm1 = cons(cons(off, rt), qsm0);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
            }
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") {
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, None, mvclr_p, edge_m, cons(ins, acc))
    } else {
        xa_be_a64_peep_run_r6_g6(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
    }
}

/// True when `(bl "rt_alloc_clo")` follows within `k` straight-line setup instructions (before any label, branch, or other call).
// local
fn xa_be_a64_peep_near_alloc_clo_p(xs: Val, k: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        None
    } else if (head(xs) == vec![sym("bl"), "rt_alloc_clo"]) {
        true
    } else if al_truthy(&(member(
        head(head(xs)),
        vec![
            sym("lbl"),
            sym("b"),
            sym("bcond"),
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("bl"),
            sym("blr"),
            sym("br"),
            sym("ret"),
            sym("brk")
        ]
    ))) {
        None
    } else {
        xa_be_a64_peep_near_alloc_clo_p(tail(xs), al_wrap((k - 1)))
    }
}

/// Dispatch group 6 of `xa-be-a64-peep-run-r6` covering the `bcond-far cbz-far cbnz-far tbz-far tb...` through `add-r add-r-lsl` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g7`.
// local
fn xa_be_a64_peep_run_r6_g6(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") {
        let qsm1 = if qslot_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_slot_reg(nth(1, ins), qslot_m, None)
        };
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") {
        let vd = (if (al_eq(op, sym("v-eor")) && numberp(nth(1, ins))) { nth(1, ins) } else { nth(2, ins) });
        let qsm1 = (if qslot_m.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(vd, qslot_m, None) });
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        let qsm0 = if qslot_m.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_slot_reg(nth(1, ins), qslot_m, None)
        };
        let qsm1 = (if qsm0.is_none() { None } else { xa_be_a64_peep_al_del_slot_reg(nth(2, ins), qsm0, None) });
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("ldp-off") {
        let r0 = nth(1, ins);
        let r2 = nth(2, ins);
        let cm0 = if ((r0 < 31) && (!copy_m.is_none())) {
            xa_be_a64_peep_al_del_copy(r0, copy_m, None)
        } else {
            copy_m
        };
        let cm1 = (if ((r2 < 31) && (!cm0.is_none())) { xa_be_a64_peep_al_del_copy(r2, cm0, None) } else { cm0 });
        let am0 = if ((r0 < 31) && (!and_m.is_none())) {
            xa_be_a64_peep_al_del_and(r0, and_m, None)
        } else {
            and_m
        };
        let am1 = (if ((r2 < 31) && (!am0.is_none())) { xa_be_a64_peep_al_del_and(r2, am0, None) } else { am0 });
        let sm0 = if ((r0 < 31) && (!slot_m.is_none())) {
            xa_be_a64_peep_al_del_slot_reg(r0, slot_m, None)
        } else {
            slot_m
        };
        let sm1 = if ((r2 < 31) && (!sm0.is_none())) {
            xa_be_a64_peep_al_del_slot_reg(r2, sm0, None)
        } else {
            sm0
        };
        let em0 = if ((r0 < 31) && (!ext_m.is_none())) {
            xa_be_a64_peep_al_del_ext(r0, ext_m, None)
        } else {
            ext_m
        };
        let em1 = (if ((r2 < 31) && (!em0.is_none())) { xa_be_a64_peep_al_del_ext(r2, em0, None) } else { em0 });
        let kt1 = xa_be_a64_peep_kt_kill(r2, xa_be_a64_peep_kt_kill(r0, kt));
        let cs1 = xa_be_a64_peep_csig_kill(r2, xa_be_a64_peep_csig_kill(r0, cmp_sig));
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("adr-str-x") {
        let d = nth(2, ins);
        let cm1 = if ((d < 31) && (!copy_m.is_none())) {
            xa_be_a64_peep_al_del_copy(d, copy_m, None)
        } else {
            copy_m
        };
        let sm1 = if ((d < 31) && (!slot_m.is_none())) {
            xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
        } else {
            slot_m
        };
        let em1 = if ((d < 31) && (!ext_m.is_none())) {
            xa_be_a64_peep_al_del_ext(d, ext_m, None)
        } else {
            ext_m
        };
        let kt1 = xa_be_a64_peep_kt_kill(d, kt);
        let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, None, sm1, qslot_m, em1, kt1, cs1, None, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("str-x") {
        let rt = nth(1, ins);
        let rn = nth(2, ins);
        let off = nth(3, ins);
        if ((rt == 31) && (rn == 28) && (off == 224)) {
            if al_truthy(&(mvclr_p)) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, true, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, true, edge_m, cons(ins, acc))
            }
        } else if (rn == 29) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") {
        if (!(nth(2, ins) == 29)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        if ((nth(2, ins) == 29) || (nth(3, ins) == 29)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        if (!(nth(3, ins) == 29)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        } else {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
        let swr = if al_eq(op, sym("movn")) {
            xa_be_a64_peep_fold_swidth_range(ins, r1, cfg[1], cfg[5], copy_m)
        } else {
            None
        };
        let retgt = (if swr.is_none() { xa_be_a64_peep_try_retarget(ins, r1) } else { None });
        if (!swr.is_none()) {
            xa_be_a64_peep_run_r6(swr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let d = nth(1, ins);
            let imm = nth(2, ins);
            let hw = nth(3, ins);
            let cval = if (hw == 0) {
                (if al_eq(op, sym("movz")) { imm } else { al_wrap((-1 - imm)) })
            } else {
                None
            };
            let has_movk = (pairp(r1) && (al_eq(head(head(r1)), sym("movk")) && (nth(1, head(r1)) == d)));
            let cur_c = if ((!al_truthy(&(has_movk))) && (!cval.is_none()) && (d < 31) && (!head(kt).is_none())) {
                xa_be_a64_peep_al_get(d, head(kt))
            } else {
                None
            };
            let sig = (if ((d < 31) && (!(d == 29))) { vec![-1, op, imm, hw] } else { None });
            let cur = (if (sig.is_none() || and_m.is_none()) { None } else { xa_be_a64_peep_al_get(d, and_m) });
            if ((!(al_eq(op, sym("movz")) && (d == 0) && pairp(r1) && (head(r1) == vec![sym("bl"), "rt_alloc"]))) &&
                (!(al_eq(op, sym("movz")) &&
                    ((d == 1) || (d == 2)) &&
                    al_truthy(&(xa_be_a64_peep_near_alloc_clo_p(r1, 4))))) &&
                (((!sig.is_none()) && (cur == sig)) ||
                    ((!al_truthy(&(has_movk))) && (!cval.is_none()) && numberp(cur_c) && (cur_c == cval)))) {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                    xa_be_a64_peep_al_del_copy(d, copy_m, None)
                } else {
                    copy_m
                };
                let am0 = if ((d < 31) && (!and_m.is_none())) {
                    xa_be_a64_peep_al_del_and(d, and_m, None)
                } else {
                    and_m
                };
                let am1 = (if sig.is_none() { am0 } else { cons(cons(d, sig), am0) });
                let sm1 = if ((d < 31) && (!slot_m.is_none())) {
                    xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
                } else {
                    slot_m
                };
                let em0 = if ((d < 31) && (!ext_m.is_none())) {
                    xa_be_a64_peep_al_del_ext(d, ext_m, None)
                } else {
                    ext_m
                };
                let mext = if (d < 31) {
                    if al_eq(op, sym("movz")) {
                        xa_be_a64_peep_movz_ext(imm, hw)
                    } else {
                        xa_be_a64_peep_movn_ext(imm, hw)
                    }
                } else {
                    None
                };
                let em1 = (if mext.is_none() { em0 } else { cons(cons(d, mext), em0) });
                let kt1 = if ((!al_truthy(&(has_movk))) && (!cval.is_none())) {
                    xa_be_a64_peep_kt_set(d, cval, (cval & 7), kt)
                } else {
                    xa_be_a64_peep_kt_kill(d, kt)
                };
                let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            }
        }
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("add-r-lsl") {
        let rx = (if pairp(r1) { xa_be_a64_peep_fold_addr_rx(ins, head(r1), tail(r1)) } else { None });
        if (!rx.is_none()) {
            xa_be_a64_peep_run_r6(cons(rx, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let retgt = xa_be_a64_peep_try_retarget(ins, r1);
            if (!retgt.is_none()) {
                xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                let d = nth(1, ins);
                let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                    xa_be_a64_peep_al_del_copy(d, copy_m, None)
                } else {
                    copy_m
                };
                let am1 = if ((d < 31) && (!and_m.is_none())) {
                    xa_be_a64_peep_al_del_and(d, and_m, None)
                } else {
                    and_m
                };
                let fp_ref = ((nth(2, ins) == 29) || (nth(3, ins) == 29));
                let sm1 = (if al_truthy(&(fp_ref)) { None } else { (if ((d < 31) && (!slot_m.is_none())) { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) } else { slot_m }) });
                let qsm1 = (if al_truthy(&(fp_ref)) { None } else { qslot_m });
                let em1 = if ((d < 31) && (!ext_m.is_none())) {
                    xa_be_a64_peep_al_del_ext(d, ext_m, None)
                } else {
                    ext_m
                };
                let kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7]);
                let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            }
        }
    } else {
        xa_be_a64_peep_run_r6_g7(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)
    }
}

/// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering the `movk add-i12 sub-i12 adds-i subs-i ad...` through `bl` arms, split out to
/// respect the function size cap; it also holds the original fallback.
/// Find a GPR in `and-m` currently holding exact CSE signature `sig`, or -1.
// local
fn xa_be_a64_peep_al_find_sig(sig: Val, al: Val) -> Val {
    if al.is_none() {
        -1
    } else if (tail(head(al)) == sig) {
        head(head(al))
    } else {
        xa_be_a64_peep_al_find_sig(sig, tail(al))
    }
}

/// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering `adr-ldr-x` CSE and the single-GPR-def catch-all arm.
// local
fn xa_be_a64_peep_run_r6_g7(cfg: Val, safe_slot_min: Val, fpd_env: Val, copy_m: Val, and_m: Val, ext_m: Val, kt: Val, cmp_sig: Val, mvclr_p: Val, edge_m: Val, acc: Val, ins: Val, r1: Val, op: Val, slot_m: Val, qslot_m: Val, fpd1: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("adr-ldr-x") {
        let d = nth(1, ins);
        let lbl = nth(2, ins);
        let ro_p = if al_truthy(&(cfg[7])) {
            if (d < 31) {
                (if (!(d == 29)) { xa_be_a64_peep_const_data_lbl_p(lbl) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let sig = (if al_truthy(&(ro_p)) { vec![-1, sym("adr-ldr-x"), lbl] } else { None });
        let prev_r = if (al_truthy(&(ro_p)) && (!and_m.is_none())) {
            xa_be_a64_peep_al_find_sig(sig, and_m)
        } else {
            -1
        };
        let retgt = (if (prev_r >= 0) { None } else { xa_be_a64_peep_try_retarget(ins, r1) });
        if ((prev_r >= 0) && (prev_r == d)) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (prev_r >= 0) {
            xa_be_a64_peep_run_r6(cons(vec![sym("mov-rr"), d, prev_r], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
            } else {
                copy_m
            };
            let am0 = if ((d < 31) && (!and_m.is_none())) {
                xa_be_a64_peep_al_del_and(d, and_m, None)
            } else {
                and_m
            };
            let am1 = (if al_truthy(&(ro_p)) { cons(cons(d, sig), am0) } else { am0 });
            let sm1 = if ((d < 31) && (!slot_m.is_none())) {
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
            } else {
                slot_m
            };
            let em1 = if ((d < 31) && (!ext_m.is_none())) {
                xa_be_a64_peep_al_del_ext(d, ext_m, None)
            } else {
                ext_m
            };
            let kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7]);
            let cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("movk") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        let swr = if al_eq(op, sym("orr-bm")) {
            xa_be_a64_peep_fold_swidth_range(ins, r1, cfg[1], cfg[5], copy_m)
        } else {
            None
        };
        let csb = if (swr.is_none() && al_eq(op, sym("cset")) && pairp(r1)) {
            xa_be_a64_peep_fold_cset_bitop(ins, head(r1), tail(r1), ext_m)
        } else {
            None
        };
        let cs_same = (
            swr.is_none() &&
            (
                csb.is_none() &&
                (al_eq(op, sym("csel")) && ((nth(2, ins) == nth(3, ins)) && (nth(1, ins) < 29)))
            )
        );
        let id_bin = (
            swr.is_none() &&
            (
                csb.is_none() &&
                (
                    (!al_truthy(&(cs_same))) &&
                    (
                        (
                            al_eq(op, sym("orr-r")) ||
                            (al_eq(op, sym("and-r")) || (al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))))
                        ) &&
                        ((nth(2, ins) == nth(3, ins)) && ((nth(1, ins) < 29) && (nth(2, ins) < 31)))
                    )
                )
            )
        );
        let retgt = if ((!swr.is_none()) ||
                (!csb.is_none()) ||
                al_truthy(&(cs_same)) ||
                al_truthy(&(id_bin)) ||
                al_eq(op, sym("movk"))) {
            None
        } else {
            xa_be_a64_peep_try_retarget(ins, r1)
        };
        if (!swr.is_none()) {
            xa_be_a64_peep_run_r6(swr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!csb.is_none()) {
            xa_be_a64_peep_run_r6(cons(csb, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_truthy(&(cs_same)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            xa_be_a64_peep_run_r6((if (s == 31) { cons(vec![sym("movz"), d, 0, 0], r1) } else { (if (d == s) { r1 } else { cons(vec![sym("mov-rr"), d, s], r1) }) }), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if al_truthy(&(id_bin)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            xa_be_a64_peep_run_r6((if (al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))) { cons(vec![sym("movz"), d, 0, 0], r1) } else { (if (d == s) { r1 } else { cons(vec![sym("mov-rr"), d, s], r1) }) }), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else if (!retgt.is_none()) {
            xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let d = nth(1, ins);
            let cm1 = if ((d < 31) && (!copy_m.is_none())) {
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
            } else {
                copy_m
            };
            let am0 = if ((d < 31) && (!and_m.is_none())) {
                xa_be_a64_peep_al_del_and(d, and_m, None)
            } else {
                and_m
            };
            let am1 = if (al_eq(op, sym("orr-r")) &&
                    (d < 31) &&
                    (!(d == 29)) &&
                    (nth(2, ins) < 31) &&
                    (nth(3, ins) < 31) &&
                    (!(nth(2, ins) == d)) &&
                    (!(nth(3, ins) == d))) {
                cons(cons(d, vec![nth(2, ins), sym("orr-r"), nth(3, ins)]), am0)
            } else {
                am0
            };
            let fp_ref = al_or(
                if al_truthy(&({
                        let __xar_case_k_2 = op;
                        if __xar_case_k_2 == sym("add-i12") || __xar_case_k_2 == sym("sub-i12") || __xar_case_k_2 == sym("adds-i") || __xar_case_k_2 == sym("subs-i") || __xar_case_k_2 == sym("adds-i12") || __xar_case_k_2 == sym("subs-i12") || __xar_case_k_2 == sym("sub-r") || __xar_case_k_2 == sym("adds-r") || __xar_case_k_2 == sym("subs-r") || __xar_case_k_2 == sym("add-r-lsr") || __xar_case_k_2 == sym("add-r-asr") || __xar_case_k_2 == sym("sub-r-lsl") || __xar_case_k_2 == sym("sub-r-lsr") || __xar_case_k_2 == sym("sub-r-asr") {
                            true
                        } else {
                            None
                        }
                    })) {
                    (nth(2, ins) == 29)
                } else {
                    None
                },
                || if al_truthy(&({
                        let __xar_case_k_2 = op;
                        if __xar_case_k_2 == sym("adds-r") || __xar_case_k_2 == sym("subs-r") || __xar_case_k_2 == sym("add-r-lsr") || __xar_case_k_2 == sym("add-r-asr") || __xar_case_k_2 == sym("sub-r-lsl") || __xar_case_k_2 == sym("sub-r-lsr") || __xar_case_k_2 == sym("sub-r-asr") {
                            true
                        } else {
                            None
                        }
                    })) {
                    (nth(3, ins) == 29)
                } else {
                    None
                }
            );
            let sm1 = (if al_truthy(&(fp_ref)) { None } else { (if ((d < 31) && (!slot_m.is_none())) { xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) } else { slot_m }) });
            let qsm1 = (if al_truthy(&(fp_ref)) { None } else { qslot_m });
            let em0 = if ((d < 31) && (!ext_m.is_none())) {
                xa_be_a64_peep_al_del_ext(d, ext_m, None)
            } else {
                ext_m
            };
            let oext = (if (d < 31) { xa_be_a64_peep_ext_for_op(op, ins, ext_m) } else { None });
            let em1 = (if oext.is_none() { em0 } else { cons(cons(d, oext), em0) });
            let kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7]);
            let cs1 = if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
                None
            } else {
                xa_be_a64_peep_csig_kill(d, cmp_sig)
            };
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        }
    } else if __xar_case_k == sym("bl") {
        let tgt = head(tail(ins));
        let sv_m = cfg[4];
        let mv1 = al_or(
            xa_be_a64_peep_rt_sv_p(tgt),
            || ((!sv_m.is_none()) && ((!(al_eq(sv_m, true))) && sv_m.contains_key(tgt)))
        );
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, xa_be_a64_peep_kt_bl(kt), None, mv1, edge_m, cons(ins, acc))
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") {
        if (al_eq(op, sym("fmov-dd")) && (nth(1, ins) == nth(2, ins))) {
            xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        } else {
            let fret = xa_be_a64_peep_try_fp_retarget(ins, r1);
            if (!fret.is_none()) {
                xa_be_a64_peep_run_r6(cons(fret, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            } else {
                xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
            }
        }
    } else {
        xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc))
    }
}

/// Single-pass O(n) local peephole optimizer core wrapper delegating to `xa-be-a64-peep-run-r6`.
pub fn xa_be_a64_peep_run_loop(xs: Val, ref_m: Val, flag_m: Val, ret1_m: Val, safe_slot_min: Val, has_jtbl_p: Val, fpd_env: Val, fpd: Val, copy_m: Val, and_m: Val, slot_m0: Val, qslot_m0: Val, ext_m: Val, cmp_sig: Val, mvclr_p: Val, acc: Val) -> Val {
    xa_be_a64_peep_run_r6(xs, vec![
        ref_m,
        flag_m,
        ret1_m,
        HashMap::new(),
        (if al_eq(has_jtbl_p, true) { None } else { has_jtbl_p }),
        (!(al_truthy(&(xa_be_a64_peep_x16_ue_p(xs, None)))))
    ], safe_slot_min, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, cons(None, None), cmp_sig, mvclr_p, HashMap::new(), acc)
}

/// Single-pass O(n) local peephole optimizer over lowered AArch64 IR tracking copies, CSE, frame slots, Q-slots, extensions, and NZCV cmp-sig.
/// With slot forwarding on (`safe-slot-min < 0`) a pre-scan fixes which registers may hold x29-derived addresses at each label.
pub fn xa_be_a64_peep_run(xs: Val, info: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, qslot_m: Val, ext_m: Val, cmp_sig: Val, acc: Val) -> Val {
    xa_be_a64_peep_run_r6(xs, vec![
        nth(0, info),
        nth(1, info),
        nth(2, info),
        HashMap::new(),
        None,
        (!(al_truthy(&(xa_be_a64_peep_x16_ue_p(xs, None)))))
    ], safe_slot_min, xa_be_a64_peep_fpd_env(xs, safe_slot_min), 0, copy_m, and_m, slot_m, qslot_m, ext_m, cons(None, None), cmp_sig, None, HashMap::new(), acc)
}

/// Convert GPR index `0..28` to its 29-bit fixnum liveness bitmask (returns 0 for `x29`/`x30`/`x31`).
pub fn xa_be_a64_peep_gbit(r: i64) -> i64 {
    if ((r >= 0) && (r <= 28)) {
        al_wrap((1 << (r & 63)))
    } else {
        0
    }
}

/// Check whether string `s` begins with ASCII prefix `pfx` without allocating substrings.
pub fn xa_be_a64_str_pfx_loop(s: Val, pfx: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(s, i) == al_at(pfx, i)) {
        xa_be_a64_str_pfx_loop(s, pfx, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Fast zero-alloc string prefix check used to identify 8-byte-aligned static data symbols.
pub fn xa_be_a64_str_pfx_p(s: Val, pfx: Val) -> Val {
    let np = pfx.len();
    (if (s.len() >= np) { xa_be_a64_str_pfx_loop(s, pfx, 0, np) } else { None })
}

/// Identify static `.data` labels guaranteed 8-byte aligned so `adr-lbl + ldr/str/add` can fuse safely.
/// Uses exact names for `rt_*` globals (never prefix-matching code labels like `rt_gc_run` or `rt_cli_file_arg`).
pub fn xa_be_a64_peep_aligned8_lbl_p(lbl: Val) -> Val {
    if (!stringp(lbl)) {
        None
    } else {
        let n = lbl.len();
        if (n < 3) {
            None
        } else {
            match al_at(lbl, 0) {
                120 => {
                    match al_at(lbl, 1) {
                        115 => {
                            al_or(xa_be_a64_str_pfx_p(lbl, "xsym_"), || xa_be_a64_str_pfx_p(lbl, "xstr_"))
                        }
                        98 => {
                            al_or(xa_be_a64_str_pfx_p(lbl, "xbig_"), || xa_be_a64_str_pfx_p(lbl, "xba_d"))
                        }
                        113 => {
                            xa_be_a64_str_pfx_p(lbl, "xq_")
                        }
                        112 => {
                            xa_be_a64_str_pfx_p(lbl, "xpc_")
                        }
                        99 => {
                            xa_be_a64_str_pfx_p(lbl, "xclo_")
                        }
                        97 => {
                            ((lbl == "xa_bss_base") || ((lbl == "xa_exports_table") || (lbl == "xa_prof_table")))
                        }
                        _ => {
                            None
                        }
                    }
                }
                114 => {
                    if ((n < 8) || (!(al_at(lbl, 1) == 116)) || (!(al_at(lbl, 2) == 95))) {
                        None
                    } else {
                        match al_at(lbl, 3) {
                            97 => {
                                match n {
                                    13 => {
                                        (lbl == "rt_actor_lock")
                                    }
                                    16 => {
                                        (lbl == "rt_actor_buckets")
                                    }
                                    18 => {
                                        (lbl == "rt_arena_epoch_gen")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            99 => {
                                match n {
                                    11 => {
                                        ((lbl == "rt_cli_argc") || ((lbl == "rt_cli_argv") || (lbl == "rt_cli_envp")))
                                    }
                                    12 => {
                                        (lbl == "rt_conn_pend")
                                    }
                                    13 => {
                                        (lbl == "rt_cpend_next")
                                    }
                                    15 => {
                                        (lbl == "rt_const_frozen")
                                    }
                                    16 => {
                                        (lbl == "rt_cli_call_args")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            100 => {
                                ((n == 16) && ((lbl == "rt_dead_thr_head") || (lbl == "rt_dead_thr_lock")))
                            }
                            101 => {
                                (
                                    ((n == 18) && (lbl == "rt_ext_bytes_state")) ||
                                    (
                                        ((n == 20) && (lbl == "rt_ext_bytes_reg_ptr")) ||
                                        ((n == 24) && (lbl == "rt_ext_bytes_default_reg"))
                                    )
                                )
                            }
                            102 => {
                                (
                                    ((n == 17) && (lbl == "rt_ffi_state_root")) ||
                                    ((n == 22) && (lbl == "rt_ffi_handle_next_gen"))
                                )
                            }
                            104 => {
                                match n {
                                    10 => {
                                        (lbl == "rt_hs_next")
                                    }
                                    11 => {
                                        (lbl == "rt_hs_slots")
                                    }
                                    12 => {
                                        ((lbl == "rt_hash_seed") || (lbl == "rt_has_sse42"))
                                    }
                                    13 => {
                                        (lbl == "rt_has_sha_ni")
                                    }
                                    15 => {
                                        (lbl == "rt_has_avx2_fma")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            106 => {
                                ((n == 13) && (lbl == "rt_jit_symtab"))
                            }
                            108 => {
                                match n {
                                    12 => {
                                        (lbl == "rt_listen_fd")
                                    }
                                    14 => {
                                        (lbl == "rt_listen_port")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            109 => {
                                match n {
                                    11 => {
                                        (lbl == "rt_mmap_tab")
                                    }
                                    14 => {
                                        (lbl == "rt_mon_fl_lock")
                                    }
                                    15 => {
                                        ((lbl == "rt_mon_freelist") || (lbl == "rt_msg_slab_cnt"))
                                    }
                                    16 => {
                                        ((lbl == "rt_msg_slab_head") || ((lbl == "rt_msg_slab_lock") || (lbl == "rt_mut_bytes_gen")))
                                    }
                                    17 => {
                                        ((lbl == "rt_main_stk_limit") || (lbl == "rt_media_hw_flags"))
                                    }
                                    19 => {
                                        (lbl == "rt_multicore_active")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            110 => {
                                match n {
                                    10 => {
                                        (lbl == "rt_node_id")
                                    }
                                    14 => {
                                        (lbl == "rt_nur_rsv_end")
                                    }
                                    15 => {
                                        (lbl == "rt_nur_rsv_base")
                                    }
                                    16 => {
                                        (lbl == "rt_next_local_id")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            111 => {
                                ((n == 15) && (lbl == "rt_opt_sbworker"))
                            }
                            112 => {
                                match n {
                                    11 => {
                                        ((lbl == "rt_perm_end") || ((lbl == "rt_perm_ptr") || (lbl == "rt_proc_tab")))
                                    }
                                    12 => {
                                        (
                                            (lbl == "rt_peer_lock") ||
                                            ((lbl == "rt_perm_lock") || ((lbl == "rt_pool_lock") || (lbl == "rt_proc_lock")))
                                        )
                                    }
                                    14 => {
                                        (
                                            (lbl == "rt_pool_inited") ||
                                            ((lbl == "rt_pool_l0_gen") || ((lbl == "rt_pool_l0_job") || (lbl == "rt_pool_l1_job")))
                                        )
                                    }
                                    15 => {
                                        (
                                            (lbl == "rt_peer_buckets") ||
                                            (
                                                (lbl == "rt_pool_l0_done") ||
                                                ((lbl == "rt_pool_l0_lock") || ((lbl == "rt_pool_l1_done") || (lbl == "rt_pool_l1_lock")))
                                            )
                                        )
                                    }
                                    16 => {
                                        (
                                            (lbl == "rt_pool_fut_head") ||
                                            (
                                                (lbl == "rt_pool_fut_lock") ||
                                                (
                                                    (lbl == "rt_pool_fut_ring") ||
                                                    ((lbl == "rt_pool_fut_tail") || ((lbl == "rt_pool_nworkers") || (lbl == "rt_pool_wake_seq")))
                                                )
                                            )
                                        )
                                    }
                                    18 => {
                                        (
                                            (lbl == "rt_pool_l0_scratch") ||
                                            ((lbl == "rt_pool_l1_helpers") || (lbl == "rt_proc_generation"))
                                        )
                                    }
                                    21 => {
                                        ((lbl == "rt_pool_l0_inline_job") || (lbl == "rt_pool_l1_inline_job"))
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            114 => {
                                match n {
                                    14 => {
                                        (lbl == "rt_remote_pend")
                                    }
                                    18 => {
                                        (lbl == "rt_rl_stdin_poison")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            115 => {
                                match n {
                                    10 => {
                                        (lbl == "rt_shm_tab")
                                    }
                                    11 => {
                                        (lbl == "rt_sym_lock")
                                    }
                                    12 => {
                                        ((lbl == "rt_semi_size") || ((lbl == "rt_slab_pool") || (lbl == "rt_str_empty")))
                                    }
                                    14 => {
                                        (lbl == "rt_sym_buckets")
                                    }
                                    17 => {
                                        (lbl == "rt_shm_generation")
                                    }
                                    19 => {
                                        (lbl == "rt_static_roots_end")
                                    }
                                    21 => {
                                        (lbl == "rt_static_roots_start")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            116 => {
                                ((n == 15) && (lbl == "rt_tcp_conn_cnt"))
                            }
                            117 => {
                                match n {
                                    12 => {
                                        (lbl == "rt_uring_tab")
                                    }
                                    13 => {
                                        (lbl == "rt_ux_fd_lock")
                                    }
                                    14 => {
                                        (lbl == "rt_unix_fd_tab")
                                    }
                                    16 => {
                                        (lbl == "rt_user_cli_list")
                                    }
                                    19 => {
                                        (lbl == "rt_ux_fd_generation")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            118 => {
                                match n {
                                    8 => {
                                        (lbl == "rt_val_t")
                                    }
                                    16 => {
                                        (lbl == "rt_val_empty_str")
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            119 => {
                                ((n == 13) && (lbl == "rt_weak_swept"))
                            }
                            120 => {
                                match n {
                                    13 => {
                                        (lbl == "rt_xf_blk_cnt")
                                    }
                                    14 => {
                                        ((lbl == "rt_xf_blk_head") || (lbl == "rt_xf_blk_lock"))
                                    }
                                    _ => {
                                        None
                                    }
                                }
                            }
                            _ => {
                                None
                            }
                        }
                    }
                }
                _ => {
                    None
                }
            }
        }
    }
}

/// Identify known noreturn runtime error labels (reads at most `x0`, never returns to caller).
pub fn xa_be_a64_peep_noreturn_trap_p(lbl: Val) -> Val {
    (
        stringp(lbl) &&
        (
            (lbl.len() >= 9) &&
            (
                (al_at(lbl, 0) == 114) &&
                (
                    (al_at(lbl, 1) == 116) &&
                    (
                        (lbl == "rt_sb_stack_err") ||
                        (
                            (lbl == "rt_sandbox_fuel_err") ||
                            (
                                (lbl == "rt_err_type") ||
                                (
                                    (lbl == "rt_err_pair") ||
                                    (
                                        (lbl == "rt_err_not_num") ||
                                        (
                                            (lbl == "rt_err_i64_val") ||
                                            (
                                                (lbl == "rt_prim_oob") ||
                                                (
                                                    (lbl == "rt_div_zero") ||
                                                    (
                                                        (lbl == "rt_err_arity") ||
                                                        (
                                                            (lbl == "rt_err_i64raw_ovf") ||
                                                            ((lbl == "rt_sb_cap_err") || ((lbl == "rt_gc_oom") || (lbl == "rt_err_catch_depth")))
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

/// Return exact GPR argument bitmask (`0`, `1`, `3`, or `7`) for fixed-arity runtime helpers, or `-1` if unknown.
// local
fn xa_be_a64_peep_rt_arity_mask(lbl: Val) -> Val {
    if (!(stringp(lbl) &&
        (lbl.len() >= 7) &&
        (al_at(lbl, 0) == 114) &&
        (al_at(lbl, 1) == 116) &&
        (al_at(lbl, 2) == 95))) {
        -1
    } else if (lbl == "rt_f64_box") {
        0
    } else if ((lbl == "rt_alloc") ||
        (lbl == "rt_w1d_vec_writable") ||
        (lbl == "rt_w1d_in_nursery") ||
        (lbl == "rt_f64_unbox") ||
        (lbl == "rt_f64_from_i64_u") ||
        (lbl == "rt_b_string_length") ||
        (lbl == "rt_b_vec_len") ||
        (lbl == "rt_b_i64_vec_len") ||
        (lbl == "rt_b_f64_vec_len") ||
        (lbl == "rt_b_f32_vec_len") ||
        (lbl == "rt_b_i32_vec_len") ||
        (lbl == "rt_b_u8_vec_len")) {
        1
    } else if ((lbl == "rt_rem_slot") ||
        (lbl == "rt_add2") ||
        (lbl == "rt_sub2") ||
        (lbl == "rt_mul2") ||
        (lbl == "rt_div2") ||
        (lbl == "rt_mod2") ||
        (lbl == "rt_equal_bool") ||
        (lbl == "rt_b_char_code_at") ||
        (lbl == "rt_str_append2") ||
        (lbl == "rt_b_string_ref") ||
        (lbl == "rt_b_vec_ref") ||
        (lbl == "rt_b_i64_vec_ref") ||
        (lbl == "rt_b_f64_vec_ref") ||
        (lbl == "rt_b_f32_vec_ref") ||
        (lbl == "rt_b_i32_vec_ref") ||
        (lbl == "rt_b_u8_vec_ref")) {
        3
    } else if ((lbl == "rt_b_vec_set") ||
        (lbl == "rt_b_i64_vec_set") ||
        (lbl == "rt_fbip_i64_vec_set") ||
        (lbl == "rt_b_f64_vec_set") ||
        (lbl == "rt_fbip_f64_vec_set") ||
        (lbl == "rt_b_f32_vec_set") ||
        (lbl == "rt_fbip_f32_vec_set") ||
        (lbl == "rt_b_i32_vec_set") ||
        (lbl == "rt_fbip_i32_vec_set") ||
        (lbl == "rt_b_u8_vec_set") ||
        (lbl == "rt_fbip_u8_vec_set")) {
        7
    } else {
        -1
    }
}

/// Compute the 29-bit GPR use mask of `(bl lbl)`, honoring noreturn traps, `rt_tail_guard_chk` (`x0, x11`), exact
/// per-callee argument masks in `call-use-m`, and fixed-arity runtime helpers while always preserving GC roots.
pub fn xa_be_a64_peep_bl_use(lbl: Val, bl_use: Val, trap_live: Val, call_use_m: Val) -> Val {
    if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(lbl))) {
        trap_live
    } else if ((!call_use_m.is_none()) && call_use_m.contains_key(lbl)) {
        let v = call_use_m.get(lbl);
        ((bl_use & 536346624) | (if pairp(v) { head(v) } else { v }))
    } else if (lbl == "rt_tail_guard_chk") {
        (trap_live | 2048)
    } else {
        let rm = xa_be_a64_peep_rt_arity_mask(lbl);
        if (rm >= 0) {
            ((bl_use & 536346624) | rm)
        } else {
            bl_use
        }
    }
}

/// Return packed 58-bit fixnum `(use-mask | (def-mask << 29))` for one AArch64 IR instruction (zero allocation).
pub fn xa_be_a64_peep_live_ud(ins: Val, bl_use: Val, trap_live: Val, call_use_m: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("nop") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("brk") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-elt") {
        0
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("cset") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29))
    } else if __xar_case_k == sym("movk") {
        xa_be_a64_peep_gbit(head(tail(ins)))
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        (xa_be_a64_peep_gbit(nth(2, ins)) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        ((xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    } else if __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        ((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        ((xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(3, ins))) | al_wrap((xa_be_a64_peep_gbit(nth(2, ins)) << 29)))
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        ((xa_be_a64_peep_gbit(nth(2, ins)) | (xa_be_a64_peep_gbit(nth(3, ins)) | xa_be_a64_peep_gbit(nth(4, ins)))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("br") {
        xa_be_a64_peep_gbit(head(tail(ins)))
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        (xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(2, ins)))
    } else if __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        xa_be_a64_peep_gbit(nth(2, ins))
    } else if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        (xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))))
    } else if __xar_case_k == sym("adr-str-x") {
        (xa_be_a64_peep_gbit(head(tail(ins))) | al_wrap((xa_be_a64_peep_gbit(nth(2, ins)) << 29)))
    } else if __xar_case_k == sym("ldp-off") {
        (xa_be_a64_peep_gbit(nth(3, ins)) | al_wrap(((xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(2, ins))) << 29)))
    } else if __xar_case_k == sym("ldp-post") {
        (xa_be_a64_peep_gbit(nth(3, ins)) | al_wrap(((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) << 29)))
    } else if __xar_case_k == sym("stp-off") {
        (xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))))
    } else if __xar_case_k == sym("stp-pre") {
        ((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) | al_wrap((xa_be_a64_peep_gbit(nth(3, ins)) << 29)))
    } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("v-dup-gpr") {
        xa_be_a64_peep_gbit(nth(3, ins))
    } else if __xar_case_k == sym("bl") {
        let lbl = head(tail(ins));
        let v = if ((!call_use_m.is_none()) && call_use_m.contains_key(lbl)) {
            call_use_m.get(lbl)
        } else {
            None
        };
        let dmask = (if pairp(v) { al_wrap((tail(v) << 29)) } else { 140736951484416 });
        (xa_be_a64_peep_bl_use(lbl, bl_use, trap_live, call_use_m) | dmask)
    } else if __xar_case_k == sym("blr") {
        ((bl_use | xa_be_a64_peep_gbit(head(tail(ins)))) | 140736951484416)
    } else if __xar_case_k == sym("svc") {
        536871231
    } else {
        536870911
    }
}

/// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination `0..25` is dead.
pub fn xa_be_a64_peep_pure_dce_p(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        let d = nth(1, ins);
        ((d >= 0) && (d <= 25))
    } else {
        None
    }
}

/// Check whether `ins` can be retargeted to a new destination GPR `0..25` by replacing `(nth 1 ins)` (never `x26..x28`).
pub fn xa_be_a64_peep_retargetable_p(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        let d = nth(1, ins);
        (
            (d >= 0) &&
            (
                (d <= 25) &&
                (!(al_truthy(&(xa_be_a64_in_list_p(op, vec![sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")]))) &&
                    (nth(2, ins) == 29) &&
                    numberp(nth(3, ins)) &&
                    (nth(3, ins) >= 16)))
            )
        )
    } else {
        None
    }
}

/// Partition `ir` into basic blocks `(bid rev-insns buse bdef succ-lbls exit-live fallthrough-p)`,
/// computing `buse`/`bdef` incrementally in one pass and tracking local `adr-lbl` (catch handlers) without a pre-scan.
/// When `raw-mv-p` is true, `(ret)` always preserves `x0..x7` (`536346879`) even if `(str-x 31 28 224)` ran earlier.
pub fn xa_be_a64_peep_split_blks_ex(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, seen_clr: Val, buse: Val, bdef: Val, bl_use: Val, trap_live: Val, call_use_m: Val, raw_mv_p: Val, has_ladr: Val, lbl_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        let acc1 = if cur_rev.is_none() {
            acc
        } else {
            cons(vec![bid, cur_rev, buse, bdef, None, 536870911, None], acc)
        };
        vec![acc1, lbl_m, has_ladr]
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = nth(1, ins);
            if al_truthy(&(cur_nonlbl)) {
                let nbid = al_wrap((bid + 1));
                xa_be_a64_peep_split_blks_ex(r1, nbid, vec![ins], None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, map_put(lbl_m, l, nbid), cons(vec![bid, cur_rev, buse, bdef, None, 0, true], acc))
            } else {
                xa_be_a64_peep_split_blks_ex(r1, bid, cons(ins, cur_rev), None, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, map_put(lbl_m, l, bid), acc)
            }
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, vec![nth(1, ins)], 0, None], acc))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
            let buse1 = (buse | ((ud & 536870911) & (536870911 ^ bdef)));
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse1, bdef, vec![tgt], 0, true], acc))
        } else if __xar_case_k == sym("ret") {
            let ex = (if (al_truthy(&(seen_clr)) && (!al_truthy(&(raw_mv_p)))) { 536346625 } else { 536346879 });
            xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, None, ex, None], acc))
        } else if __xar_case_k == sym("brk") {
            xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, None, 0, None], acc))
        } else if __xar_case_k == sym("br") {
            let u = xa_be_a64_peep_gbit(nth(1, ins));
            let buse1 = (buse | (u & (536870911 ^ bdef)));
            xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse1, bdef, None, 536870911, None], acc))
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
            let u = (ud & 536870911);
            let d = (ud >> 29);
            let buse1 = (buse | (u & (536870911 ^ bdef)));
            let bdef1 = (bdef | d);
            let ladr1 = if al_truthy(&(has_ladr)) {
                has_ladr
            } else {
                al_or(
                    (if al_eq(op, sym("adr-lbl")) { xa_be_a64_peep_local_lbl_p(nth(2, ins)) } else { None }),
                    || if (al_eq(op, sym("bl")) || al_eq(op, sym("u64-lbl")) || al_eq(op, sym("addr"))) {
                        xa_be_a64_peep_local_lbl_p(head(tail(ins)))
                    } else {
                        None
                    }
                )
            };
            let sc1 = (if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
                (nth(2, ins) == 28) &&
                (nth(3, ins) == 224)) { (nth(1, ins) == 31) } else { (if (al_eq(op, sym("stp-off")) &&
                (nth(3, ins) == 28) &&
                ((nth(4, ins) == 27) || (nth(4, ins) == 28))) { None } else { (if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) { None } else { seen_clr }) }) });
            xa_be_a64_peep_split_blks_ex(r1, bid, cons(ins, cur_rev), true, sc1, buse1, bdef1, bl_use, trap_live, call_use_m, raw_mv_p, ladr1, lbl_m, acc)
        }
    }
}

/// Legacy single-ABI wrapper for `xa-be-a64-peep-split-blks-ex` (`raw-mv-p = nil`).
pub fn xa_be_a64_peep_split_blks(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, seen_clr: Val, buse: Val, bdef: Val, bl_use: Val, trap_live: Val, call_use_m: Val, has_ladr: Val, lbl_m: Val, acc: Val) -> Val {
    xa_be_a64_peep_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, None, has_ladr, lbl_m, acc)
}

/// True when `op` is a narrow load (`i8`/`i16`/`i32`, zero- or sign-extending) whose value fits in `[-2^31, 2^32 - 1]`,
/// so `(val << 3)` never overflows signed 64-bit arithmetic and preserves all NZCV/sign-bit outcomes under `>> 3`.
pub fn xa_be_a64_post_narrow_ld_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-rx") {
        true
    } else {
        None
    }
}

/// Look up 29-bit live-in mask for branch target `tgt` (treating noreturn traps with `trap-live` and unknown labels conservatively).
// local
fn xa_be_a64_post_tgt_lin(tgt: Val, lbl_m: Val, lin: Val, trap_live: Val) -> Val {
    let tbid = lbl_m.get(tgt);
    if (!tbid.is_none()) {
        if mapp(lin) {
            let v = lin.get(tbid);
            if v.is_none() {
                0
            } else {
                v
            }
        } else if ((tbid >= 0) && (tbid < lin.len())) {
            let v = al_vec_ref(lin, tbid);
            if (v < 0) {
                0
            } else {
                v
            }
        } else {
            0
        }
    } else if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt))) {
        trap_live
    } else {
        536870911
    }
}

/// Rewrite one basic block's trailing `cset; cbz/cbnz` or `and-bm(1-bit); cbz/cbnz` when the temp reg is dead in `lout`.
// local
fn xa_be_a64_post_rw_blk_tail(rev_ins: Val, lout: Val) -> Val {
    if (!(pairp(rev_ins) && pairp(tail(rev_ins)))) {
        cons(None, rev_ins)
    } else {
        let br = head(rev_ins);
        let bop = head(br);
        let prev = head(tail(rev_ins));
        let pop = head(prev);
        if (!(al_eq(bop, sym("cbz")) || al_eq(bop, sym("cbnz")))) {
            cons(None, rev_ins)
        } else {
            let r = nth(1, br);
            let tgt = nth(2, br);
            let dead_p = ((r >= 0) && ((r <= 28) && ((lout & xa_be_a64_peep_gbit(r)) == 0)));
            if (al_truthy(&(dead_p)) &&
                al_eq(pop, sym("cset")) &&
                (nth(1, prev) == r) &&
                (xa_be_a64_cc_code(nth(2, prev)) < 14)) {
                let cc = (if al_eq(bop, sym("cbz")) { xa_be_a64_invert_cc(nth(2, prev)) } else { nth(2, prev) });
                cons(true, cons(vec![sym("bcond"), cc, tgt], tail(tail(rev_ins))))
            } else if (al_truthy(&(dead_p)) &&
                al_eq(pop, sym("and-bm")) &&
                (nth(1, prev) == r) &&
                (nth(4, prev) == 0) &&
                (nth(2, prev) < 31)) {
                let bit = (al_wrap((64 - nth(3, prev))) & 63);
                cons(
                    true,
                    cons(
                        vec![(if al_eq(bop, sym("cbz")) { sym("tbz") } else { sym("tbnz") }), nth(2, prev), bit, tgt],
                        tail(tail(rev_ins))
                    )
                )
            } else {
                cons(None, rev_ins)
            }
        }
    }
}

/// Validate and unscale one block's forward instruction list for `r` (replacing `8*k` compares/cmn/masks/bit-tests with `k`).
/// Returns `(status . new-fwd)` where `status` is `'done` (r killed/dead), `'cont` (need fallthrough), or `'fail`.
// local
fn xa_be_a64_post_unscale_insns(xs: Val, r: Val, rbit: Val, lout: Val, lbl_m: Val, lin: Val, trap_live: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons((if ((lout & rbit) == 0) { sym("done") } else { sym("cont") }), reverse(acc))
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        if ((al_eq(op, sym("cmp-i")) || al_eq(op, sym("cmn-i"))) &&
            (nth(1, ins) == r) &&
            ((nth(2, ins) & 7) == 0)) {
            xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(vec![op, r, (nth(2, ins) >> 3)], acc))
        } else if (al_eq(op, sym("and-bm")) &&
            (nth(1, ins) == r) &&
            (nth(2, ins) == r) &&
            (nth(3, ins) >= 2) &&
            (nth(3, ins) <= 61) &&
            (nth(4, ins) < al_wrap((nth(3, ins) - 1)))) {
            let nr = (if (nth(3, ins) == 61) { 0 } else { al_wrap((nth(3, ins) + 3)) });
            xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(vec![sym("and-bm"), r, r, nr, nth(4, ins)], acc))
        } else if (al_eq(op, sym("tst-bm")) &&
            (nth(1, ins) == r) &&
            (nth(2, ins) >= 2) &&
            (nth(2, ins) <= 61) &&
            (nth(3, ins) < al_wrap((nth(2, ins) - 1)))) {
            let nr = (if (nth(2, ins) == 61) { 0 } else { al_wrap((nth(2, ins) + 3)) });
            xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(vec![sym("tst-bm"), r, nr, nth(3, ins)], acc))
        } else if (al_eq(op, sym("sub-i")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == r) &&
            (!(r == 16)) &&
            ((nth(3, ins) & 7) == 0) &&
            pairp(rest) &&
            al_eq(head(head(rest)), sym("cmp-i")) &&
            (nth(1, head(rest)) == 16) &&
            ((nth(2, head(rest)) & 7) == 0) &&
            pairp(tail(rest)) &&
            al_eq(head(head(tail(rest))), sym("bcond")) &&
            tail(tail(rest)).is_none() &&
            ((lout & 65536) == 0) &&
            ((xa_be_a64_post_tgt_lin(nth(2, head(tail(rest))), lbl_m, lin, trap_live) & rbit) == 0)) {
            let c2 = head(rest);
            let b2 = head(tail(rest));
            xa_be_a64_post_unscale_insns(None, r, rbit, lout, lbl_m, lin, trap_live, cons(
                b2,
                cons(
                    vec![sym("cmp-i"), 16, (nth(2, c2) >> 3)],
                    cons(vec![sym("sub-i"), 16, r, (nth(3, ins) >> 3)], acc)
                )
            ))
        } else if (al_eq(op, sym("orr-bm")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == r) &&
            (!(r == 16)) &&
            (nth(3, ins) >= 2) &&
            (nth(3, ins) <= 61) &&
            (nth(4, ins) < al_wrap((nth(3, ins) - 1))) &&
            pairp(rest) &&
            al_eq(head(head(rest)), sym("cmp-i")) &&
            (nth(1, head(rest)) == 16) &&
            ((nth(2, head(rest)) & 7) == 0) &&
            pairp(tail(rest)) &&
            al_eq(head(head(tail(rest))), sym("bcond")) &&
            tail(tail(rest)).is_none() &&
            ((lout & 65536) == 0) &&
            ((xa_be_a64_post_tgt_lin(nth(2, head(tail(rest))), lbl_m, lin, trap_live) & rbit) == 0)) {
            let nr = (if (nth(3, ins) == 61) { 0 } else { al_wrap((nth(3, ins) + 3)) });
            let c2 = head(rest);
            let b2 = head(tail(rest));
            xa_be_a64_post_unscale_insns(None, r, rbit, lout, lbl_m, lin, trap_live, cons(
                b2,
                cons(
                    vec![sym("cmp-i"), 16, (nth(2, c2) >> 3)],
                    cons(vec![sym("orr-bm"), 16, r, nr, nth(4, ins)], acc)
                )
            ))
        } else if ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) && (nth(1, ins) == r)) {
            if ((xa_be_a64_post_tgt_lin(nth(2, ins), lbl_m, lin, trap_live) & rbit) == 0) {
                xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
            } else {
                cons(sym("fail"), None)
            }
        } else if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (nth(1, ins) == r) && (nth(2, ins) >= 3)) {
            if ((xa_be_a64_post_tgt_lin(nth(3, ins), lbl_m, lin, trap_live) & rbit) == 0) {
                xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(vec![op, r, al_wrap((nth(2, ins) - 3)), nth(3, ins)], acc))
            } else {
                cons(sym("fail"), None)
            }
        } else if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, r))) {
            cons(sym("done"), xa_append_fast(reverse(acc), xs))
        } else if ((al_eq(op, sym("bcond")) ||
                al_eq(op, sym("cbz")) ||
                al_eq(op, sym("cbnz")) ||
                al_eq(op, sym("tbz")) ||
                al_eq(op, sym("tbnz"))) &&
            al_truthy(&({
                let tgt = xa_be_a64_peep_br_tgt(ins);
                (
                    ((xa_be_a64_post_tgt_lin(tgt, lbl_m, lin, trap_live) & rbit) == 0) &&
                    (al_eq(op, sym("bcond")) || (!(nth(1, ins) == r)))
                )
            }))) {
            xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
            xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
        } else {
            cons(sym("fail"), None)
        }
    }
}

/// True when block `fwd` has no referenced or non-local label at entry (pure fallthrough from predecessor).
// local
fn xa_be_a64_post_pure_ft_p(fwd: Val, ref_m: Val) -> Val {
    if fwd.is_none() {
        true
    } else if al_eq(head(head(fwd)), sym("lbl")) {
        let l = nth(1, head(fwd));
        if al_truthy(&(xa_be_a64_peep_local_lbl_p(l))) {
            (if (!ref_m.contains_key(l)) { xa_be_a64_post_pure_ft_p(tail(fwd), ref_m) } else { None })
        } else {
            None
        }
    } else {
        true
    }
}

/// Extend unscaled narrow-load compare validation across up to `fuel` pure-fallthrough successor blocks.
// local
fn xa_be_a64_post_unscale_chain(rem: Val, r: Val, rbit: Val, lbl_m: Val, lin: Val, ref_m: Val, trap_live: Val, fuel: Val, out_blks: Val) -> Val {
    if (rem.is_none() || (fuel <= 0)) {
        None
    } else {
        let blk = head(rem);
        let bid = nth(0, blk);
        let fwd = reverse(nth(1, blk));
        let lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((bid + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        );
        if (!(al_truthy(&(xa_be_a64_post_pure_ft_p(fwd, ref_m))))) {
            None
        } else {
            let res = xa_be_a64_post_unscale_insns(fwd, r, rbit, lout, lbl_m, lin, trap_live, None);
            if al_eq(head(res), sym("done")) {
                cons(reverse(cons(tail(res), out_blks)), tail(rem))
            } else if (al_eq(head(res), sym("cont")) && al_truthy(&(nth(6, blk)))) {
                xa_be_a64_post_unscale_chain(tail(rem), r, rbit, lbl_m, lin, ref_m, trap_live, al_wrap((fuel - 1)), cons(tail(res), out_blks))
            } else {
                None
            }
        }
    }
}

/// Find `(narrow-load r ...); (ubfm r r 61 60)` inside `fwd`, returning `(pref-rev r . tail)` or nil.
// local
fn xa_be_a64_post_find_zld_lsl3(fwd: Val, pref_rev: Val) -> Val {
    if (fwd.is_none() || tail(fwd).is_none()) {
        None
    } else {
        let i0 = head(fwd);
        let i1 = head(tail(fwd));
        if (al_truthy(&(xa_be_a64_post_narrow_ld_p(head(i0)))) &&
            al_eq(head(i1), sym("ubfm")) &&
            al_truthy(&({
                let r = nth(1, i0);
                (
                    (r >= 0) &&
                    (
                        (r <= 28) &&
                        ((nth(1, i1) == r) && ((nth(2, i1) == r) && ((nth(3, i1) == 61) && (nth(4, i1) == 60))))
                    )
                )
            }))) {
            cons(cons(i0, pref_rev), cons(nth(1, i0), tail(tail(fwd))))
        } else {
            xa_be_a64_post_find_zld_lsl3(tail(fwd), cons(i0, pref_rev))
        }
    }
}

/// Flatten a list of forward instruction lists onto `acc` (reversed).
// local
fn xa_be_a64_post_flat_blks(lists: Val, acc: Val) -> Val {
    if lists.is_none() {
        acc
    } else {
        xa_be_a64_post_flat_blks(tail(lists), xa_rev_prepend(head(lists), acc))
    }
}

/// Walk forward basic blocks, applying exact-liveness `cset + and-r/orr-r`, `cset/and-bit + cbz`,
/// `cset + tst-r + bcond -> ccmp-i`, and narrow-load `lsl #3` compare/mask unscaling.
// local
fn xa_be_a64_post_live_walk(blks: Val, lbl_m: Val, lin: Val, ref_m: Val, flag_m: Val, b1_m: Val, tc_m: Val, trap_live: Val, acc: Val, chg: Val) -> Val {
    if blks.is_none() {
        cons(chg, reverse(acc))
    } else {
        let blk = head(blks);
        let bid = nth(0, blk);
        let lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((bid + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        );
        let b1_in = if b1_m.is_none() {
            0
        } else {
            {
                let v = b1_m.get(bid);
                if v.is_none() {
                    0
                } else {
                    v
                }
            }
        };
        let next_fwd = if (al_truthy(&(nth(6, blk))) && pairp(tail(blks))) {
            reverse(nth(1, head(tail(blks))))
        } else {
            None
        };
        let tr = xa_be_a64_post_rw_blk_tail_ex(nth(1, blk), lout, b1_in, next_fwd, flag_m, tc_m);
        let chg1 = (if al_truthy(&(chg)) { chg } else { head(tr) });
        let fwd = reverse(tail(tr));
        let zf = xa_be_a64_post_find_zld_lsl3(fwd, None);
        if zf.is_none() {
            xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)
        } else {
            let pref_rev = head(zf);
            let r = head(tail(zf));
            let tail_2 = tail(tail(zf));
            let rbit = xa_be_a64_peep_gbit(r);
            let r0 = xa_be_a64_post_unscale_insns(tail_2, r, rbit, lout, lbl_m, lin, trap_live, None);
            if al_eq(head(r0), sym("done")) {
                let nfwd = xa_append_fast(reverse(pref_rev), tail(r0));
                xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(nfwd, acc), true)
            } else if (al_eq(head(r0), sym("cont")) && al_truthy(&(nth(6, blk)))) {
                let ch = xa_be_a64_post_unscale_chain(tail(blks), r, rbit, lbl_m, lin, ref_m, trap_live, 16, None);
                if ch.is_none() {
                    xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)
                } else {
                    let nfwd0 = xa_append_fast(reverse(pref_rev), tail(r0));
                    let acc1 = xa_be_a64_post_flat_blks(head(ch), xa_rev_prepend(nfwd0, acc));
                    xa_be_a64_post_live_walk(tail(ch), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, acc1, true)
                }
            } else {
                xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)
            }
        }
    }
}

/// True when `op` is a reg-indexed load/store whose base register is operand 2 (`(op rt base idx ...)`).
// local
fn xa_be_a64_post_idx_mem_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        true
    } else {
        None
    }
}

/// True when `(add-i 16 base disp)` + `i1` is an atomic `x16` base-displacement indexed load/store pair.
// local
fn xa_be_a64_post_add16_pair_p(i0: Val, i1: Val) -> Val {
    if al_eq(head(i0), sym("add-i")) {
        if (nth(1, i0) == 16) {
            if al_truthy(&({
                    let b = nth(2, i0);
                    let disp = nth(3, i0);
                    ((b >= 0) && ((b <= 28) && ((!(b == 16)) && ((disp >= 1) && (disp <= 4095)))))
                })) {
                if al_truthy(&(xa_be_a64_post_idx_mem_p(head(i1)))) {
                    (
                        (nth(2, i1) == 16) &&
                        (
                            (!(nth(3, i1) == 16)) &&
                            (
                                (!(al_truthy(&({
                                    let __xar_case_k = head(i1);
                                    if __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rx") {
                                        true
                                    } else {
                                        None
                                    }
                                })))) ||
                                (!(nth(1, i1) == 16))
                            )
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
}

/// Return the first local label at the start of a block's forward instructions `fwd`, or nil.
// local
fn xa_be_a64_post_blk_entry_lbl(fwd: Val) -> Val {
    if (pairp(fwd) &&
        al_eq(head(head(fwd)), sym("lbl")) &&
        al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, head(fwd)))))) {
        nth(1, head(fwd))
    } else {
        None
    }
}

/// Find the largest block id `>= bid-h` in `bvec[i..n)` that branches to `lh`, or -1.
// local
fn xa_be_a64_post_find_max_back(bvec: Val, i: Val, n: Val, lh: Val, best: Val) -> Val {
    if (i >= n) {
        best
    } else {
        let succs = nth(4, al_vec_ref(bvec, i));
        let nb = (if (pairp(succs) && (head(succs) == lh)) { i } else { best });
        xa_be_a64_post_find_max_back(bvec, al_wrap((i + 1)), n, lh, nb)
    }
}

/// True when no block outside `[lo .. hi]` has a branch targeting block `target-bid`.
// local
fn xa_be_a64_post_only_in_range_p(bvec: Val, i: Val, n: Val, lo: Val, hi: Val, target_bid: Val, lbl_m: Val) -> Val {
    if (i >= n) {
        true
    } else if ((i >= lo) && (i <= hi)) {
        xa_be_a64_post_only_in_range_p(bvec, al_wrap((i + 1)), n, lo, hi, target_bid, lbl_m)
    } else {
        let succs = nth(4, al_vec_ref(bvec, i));
        let sl = (if pairp(succs) { head(succs) } else { None });
        let tb = (if sl.is_none() { None } else { lbl_m.get(sl) });
        if ((!tb.is_none()) && (tb == target_bid)) {
            None
        } else {
            xa_be_a64_post_only_in_range_p(bvec, al_wrap((i + 1)), n, lo, hi, target_bid, lbl_m)
        }
    }
}

/// Collect out-of-line cold loop-wrap blocks `k > hi` (no fallthrough entry, only entered from `[lo .. hi]`, e.g. negative-index
/// checks) jumping back into `[lo .. hi]`; returns `(ok . cold-bids)` or `(nil . nil)` if any true external entry exists.
// local
fn xa_be_a64_post_check_ext_entries(bvec: Val, i: Val, n: Val, lo: Val, hi: Val, lbl_m: Val, cold_acc: Val) -> Val {
    if (i >= n) {
        cons(true, cold_acc)
    } else if ((i >= lo) && (i <= hi)) {
        xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cold_acc)
    } else {
        let succs = nth(4, al_vec_ref(bvec, i));
        let sl = (if pairp(succs) { head(succs) } else { None });
        let tb = (if sl.is_none() { None } else { lbl_m.get(sl) });
        if ((!tb.is_none()) && (tb >= lo) && (tb <= hi)) {
            if ((i > hi) &&
                (!(al_truthy(&(nth(6, al_vec_ref(bvec, al_wrap((i - 1)))))))) &&
                al_truthy(&(xa_be_a64_post_only_in_range_p(bvec, 0, n, lo, hi, i, lbl_m)))) {
                xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cons(i, cold_acc))
            } else {
                cons(None, None)
            }
        } else {
            xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cold_acc)
        }
    }
}

/// Merge call-freedom and touch/write/exit-live masks of out-of-line cold wrap blocks `cold-bids` into loop summary `sum`.
// local
fn xa_be_a64_post_merge_cold_wrap(bvec: Val, cold_bids: Val, lo: Val, hi: Val, lbl_m: Val, lin: Val, trap_live: Val, touch: Val, write: Val, ex_live: Val) -> Val {
    if cold_bids.is_none() {
        vec![true, touch, write, ex_live]
    } else {
        let bid = head(cold_bids);
        let blk = al_vec_ref(bvec, bid);
        let im = xa_be_a64_post_loop_ins_masks(nth(1, blk), touch, write);
        if (!(al_truthy(&(nth(0, im))))) {
            vec![None, 0, 0, 0]
        } else {
            let el1 = if al_truthy(&(nth(6, blk))) {
                (ex_live | {
                    let nb = al_wrap((bid + 1));
                    if mapp(lin) {
                        let v = lin.get(nb);
                        if v.is_none() {
                            0
                        } else {
                            v
                        }
                    } else if ((nb >= 0) && (nb < lin.len())) {
                        let v = al_vec_ref(lin, nb);
                        if (v < 0) {
                            0
                        } else {
                            v
                        }
                    } else {
                        0
                    }
                })
            } else {
                ex_live
            };
            xa_be_a64_post_merge_cold_wrap(bvec, tail(cold_bids), lo, hi, lbl_m, lin, trap_live, nth(1, im), nth(2, im), (el1 | nth(5, blk)))
        }
    }
}

/// Scan instructions of one loop block for call-freedom and accumulate `(ok touch write)` masks.
// local
fn xa_be_a64_post_loop_ins_masks(insns: Val, touch: Val, write: Val) -> Val {
    if insns.is_none() {
        vec![true, touch, write]
    } else {
        let ins = head(insns);
        let op = head(ins);
        if (al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("svc")) ||
            al_eq(op, sym("b-far"))) {
            vec![None, 0, 0]
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None);
            let u = (ud & 536870911);
            let d = ((ud >> 29) & 536870911);
            xa_be_a64_post_loop_ins_masks(tail(insns), (touch | (u | d)), (write | d))
        }
    }
}

/// Scan loop blocks `[i .. hi]` for call-freedom, reg touch/write masks, and exit live-in mask.
// local
fn xa_be_a64_post_loop_summary(bvec: Val, i: Val, hi: Val, lo: Val, lbl_m: Val, lin: Val, trap_live: Val, touch: Val, write: Val, ex_live: Val) -> Val {
    if (i > hi) {
        vec![true, touch, write, ex_live]
    } else {
        let blk = al_vec_ref(bvec, i);
        let im = xa_be_a64_post_loop_ins_masks(nth(1, blk), touch, write);
        if (!(al_truthy(&(nth(0, im))))) {
            vec![None, 0, 0, 0]
        } else {
            let succs = nth(4, blk);
            let sl = (if pairp(succs) { head(succs) } else { None });
            let tb = (if sl.is_none() { None } else { lbl_m.get(sl) });
            let el1 = (if sl.is_none() { ex_live } else { (if ((!tb.is_none()) && (tb >= lo) && (tb <= hi)) { ex_live } else { (ex_live | xa_be_a64_post_tgt_lin(sl, lbl_m, lin, trap_live)) }) });
            let el2 = if ((i == hi) && al_truthy(&(nth(6, blk)))) {
                (el1 | {
                    let nb = al_wrap((hi + 1));
                    if mapp(lin) {
                        let v = lin.get(nb);
                        if v.is_none() {
                            0
                        } else {
                            v
                        }
                    } else if ((nb >= 0) && (nb < lin.len())) {
                        let v = al_vec_ref(lin, nb);
                        if (v < 0) {
                            0
                        } else {
                            v
                        }
                    } else {
                        0
                    }
                })
            } else {
                (el1 | nth(5, blk))
            };
            xa_be_a64_post_loop_summary(bvec, al_wrap((i + 1)), hi, lo, lbl_m, lin, trap_live, nth(1, im), nth(2, im), el2)
        }
    }
}

/// Build list of free caller-saved scratch registers in `{15..8}` absent from `busy`.
// local
fn xa_be_a64_post_free_regs(r: Val, busy: Val, acc: Val) -> Val {
    if (r > 15) {
        acc
    } else {
        xa_be_a64_post_free_regs(al_wrap((r + 1)), busy, (if ((busy & al_wrap((1 << (r & 63)))) == 0) { cons(r, acc) } else { acc }))
    }
}

/// Prove `x16` is dead across the remainder of a basic block `tail` given exact block live-out `lout`.
pub fn xa_be_a64_post_x16_dead_blk_p(tail_2: Val, lout: Val) -> Val {
    if tail_2.is_none() {
        ((lout & 65536) == 0)
    } else {
        let ins = head(tail_2);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, 16))) {
            true
        } else if (al_eq(op, sym("b")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk"))) {
            xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz"))) {
            if (nth(1, ins) == 16) {
                None
            } else {
                xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
            }
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 16))) {
            xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
        } else {
            None
        }
    }
}

/// Collect loop-invariant `(base . disp)` pairs inside `fwd` eligible for hoisting into `free-rs`.
// local
fn xa_be_a64_post_collect_a16(fwd: Val, lout: Val, lwrite: Val, free_rs: Val, pm: Val, hoists: Val) -> Val {
    if (fwd.is_none() || tail(fwd).is_none() || free_rs.is_none()) {
        vec![pm, hoists, free_rs]
    } else {
        let i0 = head(fwd);
        let i1 = head(tail(fwd));
        let tail_2 = tail(tail(fwd));
        if (al_truthy(&(xa_be_a64_post_add16_pair_p(i0, i1))) &&
            al_truthy(&({
                let b = nth(2, i0);
                ((lwrite & al_wrap((1 << (b & 63)))) == 0)
            })) &&
            al_truthy(&(xa_be_a64_post_x16_dead_blk_p(tail_2, lout)))) {
            let key = cons(nth(2, i0), nth(3, i0));
            if pm.contains_key(key) {
                xa_be_a64_post_collect_a16(tail_2, lout, lwrite, free_rs, pm, hoists)
            } else {
                let rf = head(free_rs);
                xa_be_a64_post_collect_a16(tail_2, lout, lwrite, tail(free_rs), map_put(pm, key, rf), cons(vec![sym("add-i"), rf, nth(2, i0), nth(3, i0)], hoists))
            }
        } else {
            xa_be_a64_post_collect_a16(tail(fwd), lout, lwrite, free_rs, pm, hoists)
        }
    }
}

/// Collect hoistable `(base . disp)` pairs across loop blocks `[i .. hi]`.
// local
fn xa_be_a64_post_collect_loop_a16(bvec: Val, i: Val, hi: Val, lbl_m: Val, lin: Val, trap_live: Val, lwrite: Val, free_rs: Val, pm: Val, hoists: Val) -> Val {
    if ((i > hi) || free_rs.is_none()) {
        cons(pm, reverse(hoists))
    } else {
        let blk = al_vec_ref(bvec, i);
        let lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        );
        let r = xa_be_a64_post_collect_a16(reverse(nth(1, blk)), lout, lwrite, free_rs, pm, hoists);
        xa_be_a64_post_collect_loop_a16(bvec, al_wrap((i + 1)), hi, lbl_m, lin, trap_live, lwrite, nth(2, r), nth(0, r), nth(1, r))
    }
}

/// Rewrite hoisted `(add-i 16 base disp); (op rt 16 idx ...)` pairs in `fwd` to `(op rt rf idx ...)`,
/// verifying `x16` is dead after each individual rewritten site so live `x16` consumers are never broken.
// local
fn xa_be_a64_post_rw_a16(fwd: Val, lout: Val, pm: Val, acc: Val) -> Val {
    if fwd.is_none() {
        reverse(acc)
    } else if tail(fwd).is_none() {
        reverse(cons(head(fwd), acc))
    } else {
        let i0 = head(fwd);
        let i1 = head(tail(fwd));
        let tail_2 = tail(tail(fwd));
        if (al_truthy(&(xa_be_a64_post_add16_pair_p(i0, i1))) &&
            al_truthy(&(xa_be_a64_post_x16_dead_blk_p(tail_2, lout)))) {
            let rf = pm.get(cons(nth(2, i0), nth(3, i0)));
            if rf.is_none() {
                xa_be_a64_post_rw_a16(tail(fwd), lout, pm, cons(i0, acc))
            } else {
                let ni1 = cons(head(i1), cons(nth(1, i1), cons(rf, tail(tail(tail(i1))))));
                xa_be_a64_post_rw_a16(tail_2, lout, pm, cons(ni1, acc))
            }
        } else {
            xa_be_a64_post_rw_a16(tail(fwd), lout, pm, cons(i0, acc))
        }
    }
}

/// Emit rewritten loop blocks `[i .. hi]` onto reversed `acc`, passing each block's exact `lout` for per-site `x16` safety.
// local
fn xa_be_a64_post_emit_hoisted_loop(bvec: Val, i: Val, hi: Val, lbl_m: Val, lin: Val, trap_live: Val, pm: Val, acc: Val) -> Val {
    if (i > hi) {
        acc
    } else {
        let blk = al_vec_ref(bvec, i);
        let lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        );
        let nfwd = xa_be_a64_post_rw_a16(reverse(nth(1, blk)), lout, pm, None);
        xa_be_a64_post_emit_hoisted_loop(bvec, al_wrap((i + 1)), hi, lbl_m, lin, trap_live, pm, xa_rev_prepend(nfwd, acc))
    }
}

/// Walk block vector `bvec[i..n)`, hoisting loop-invariant `(add-i 16 base disp)` out of call-free single-entry loops
/// into dead caller-saved registers `x8..x15` right before the loop header label (0 privileged AIR ops, 100% GC-safe).
// local
fn xa_be_a64_post_hoist_loop_walk(bvec: Val, i: Val, n: Val, lbl_m: Val, lin: Val, trap_live: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(chg, reverse(acc))
    } else {
        let blk = al_vec_ref(bvec, i);
        let fwd = reverse(nth(1, blk));
        let lh = if ((i > 0) && al_truthy(&(nth(6, al_vec_ref(bvec, al_wrap((i - 1))))))) {
            xa_be_a64_post_blk_entry_lbl(fwd)
        } else {
            None
        };
        let hi = (if lh.is_none() { -1 } else { xa_be_a64_post_find_max_back(bvec, i, n, lh, -1) });
        let ext = if (hi < i) {
            cons(None, None)
        } else {
            xa_be_a64_post_check_ext_entries(bvec, 0, n, i, hi, lbl_m, None)
        };
        if (!al_truthy(&(head(ext)))) {
            xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
        } else {
            let sum0 = xa_be_a64_post_loop_summary(bvec, i, hi, i, lbl_m, lin, trap_live, 0, 0, 0);
            let sum_2 = if al_truthy(&(nth(0, sum0))) {
                xa_be_a64_post_merge_cold_wrap(bvec, tail(ext), i, hi, lbl_m, lin, trap_live, nth(1, sum0), nth(2, sum0), nth(3, sum0))
            } else {
                sum0
            };
            let free_rs = if al_truthy(&(nth(0, sum_2))) {
                xa_be_a64_post_free_regs(8, (nth(1, sum_2) | nth(3, sum_2)), None)
            } else {
                None
            };
            if free_rs.is_none() {
                xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
            } else {
                let hc = xa_be_a64_post_collect_loop_a16(bvec, i, hi, lbl_m, lin, trap_live, nth(2, sum_2), free_rs, HashMap::new(), None);
                let pm = head(hc);
                let hoists = tail(hc);
                if hoists.is_none() {
                    xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
                } else {
                    let acc1 = xa_be_a64_post_emit_hoisted_loop(bvec, i, hi, lbl_m, lin, trap_live, pm, xa_rev_prepend(hoists, acc));
                    xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((hi + 1)), n, lbl_m, lin, trap_live, acc1, true)
                }
            }
        }
    }
}

/// True when `xs` contains an indirect branch (`br`) or any non-local label after function entry (e.g. jump-table targets `xjtb_*`).
// local
fn xa_be_a64_post_unsafe_cfg_p(xs: Val, first_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("br")) {
            true
        } else if (al_eq(op, sym("lbl")) &&
            (!al_truthy(&(first_p))) &&
            (!(al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))))) {
            true
        } else {
            xa_be_a64_post_unsafe_cfg_p(tail(xs), None)
        }
    }
}

/// True when `xs` holds a `cbz`/`cbnz` on `r` within `fuel` steps of a preceding `cset r` or 1-bit `and-bm r`.
// local
fn xa_be_a64_post_near_cbz_p(xs: Val, r: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else if al_truthy(&({
        let op = head(head(xs));
        ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) && (nth(1, head(xs)) == r))
    })) {
        true
    } else if al_eq(head(head(xs)), sym("lbl")) {
        None
    } else {
        xa_be_a64_post_near_cbz_p(tail(xs), r, al_wrap((fuel - 1)))
    }
}

/// Zero-alloc prescan for liveness-dependent post-RA rewrites (`cset`/`and-bm(1-bit)` before `cbz`/`cbnz`/`tst-r`/`and-r`/`orr-r`,
/// narrow-ld + `lsl #3`, or `add-i 16` + indexed mem).
pub fn xa_be_a64_peep_has_post_live_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if al_truthy(&({
        let i0 = head(xs);
        let i1 = head(tail(xs));
        al_or(
            if (al_eq(head(i0), sym("cset")) || (al_eq(head(i0), sym("and-bm")) && (nth(4, i0) == 0))) {
                if (al_eq(head(i0), sym("cset")) &&
                        (al_eq(head(i1), sym("tst-r")) ||
                            al_eq(head(i1), sym("and-r")) ||
                            al_eq(head(i1), sym("orr-r")))) {
                    true
                } else {
                    xa_be_a64_post_near_cbz_p(tail(xs), nth(1, i0), 5)
                }
            } else {
                None
            },
            || al_or(
                if al_truthy(&(xa_be_a64_post_narrow_ld_p(head(i0)))) {
                    (
                        al_eq(head(i1), sym("ubfm")) &&
                        (
                            (nth(1, i0) == nth(1, i1)) &&
                            ((nth(1, i1) == nth(2, i1)) && ((nth(3, i1) == 61) && (nth(4, i1) == 60)))
                        )
                    )
                } else {
                    None
                },
                || al_or(
                    if (al_eq(head(i0), sym("ubfm")) || al_eq(head(i0), sym("sbfm"))) {
                        {
                            let __xar_case_k = head(i1);
                            if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("tst-r") {
                                true
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    },
                    || xa_be_a64_post_add16_pair_p(i0, i1)
                )
            )
        )
    })) {
        true
    } else {
        xa_be_a64_peep_has_post_live_p(tail(xs))
    }
}

/// True when `xs` contains at least one `(cset ...)` followed by `and-r`, `orr-r`, or `tst-r` (gate for cross-block `b1` solve).
// local
fn xa_be_a64_post_has_cset_b1_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if (al_eq(head(head(xs)), sym("cset")) &&
        al_truthy(&({
            let op1 = head(head(tail(xs)));
            (al_eq(op1, sym("and-r")) || (al_eq(op1, sym("orr-r")) || al_eq(op1, sym("tst-r"))))
        }))) {
        true
    } else {
        xa_be_a64_post_has_cset_b1_p(tail(xs))
    }
}

/// Walk block vector `bvec[i..n)`, sharing `(add-i 16 idx 11)` across multi-array indexed vector ops per block.
// local
fn xa_be_a64_post_share_idx11_walk(bvec: Val, i: Val, n: Val, lbl_m: Val, lin: Val, trap_live: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(chg, reverse(acc))
    } else {
        let blk = al_vec_ref(bvec, i);
        let lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        );
        let r = xa_be_a64_post_share_idx11_blk(reverse(nth(1, blk)), lout, None, None);
        xa_be_a64_post_share_idx11_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(tail(r), acc), (if al_truthy(&(chg)) { chg } else { head(r) }))
    }
}

/// True when `xs` holds at least one `(add-i 16 _ 11)` instruction (fast zero-alloc gate for multi-array idx11 sharing).
// local
fn xa_be_a64_post_has_add11_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("add-i")) && (nth(1, head(xs)) == 16) && (nth(3, head(xs)) == 11)) {
        true
    } else {
        xa_be_a64_post_has_add11_p(tail(xs))
    }
}

/// Collect external `xfn_*` tail-call targets in `xs` into a conservative `call-use-m` (`x0..x11` live; `x12..x15` never AArch64 ABI args).
// local
fn xa_be_a64_post_tc_use_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_eq(op, sym("b")) &&
            stringp(nth(1, ins)) &&
            al_truthy(&(xa_be_a64_str_pfx_p(nth(1, ins), "xfn_")))) {
            xa_be_a64_post_tc_use_map(tail(xs), map_put(m, nth(1, ins), 4095))
        } else {
            xa_be_a64_post_tc_use_map(tail(xs), m)
        }
    }
}

/// Run GC-root-safe backward-liveness post-RA pass (skips functions with local `adr-lbl`, `br`, or non-entry non-local labels such as `xjtb_*`):
/// applies `cset`/`and-bit` fusion, `cset + tst-r -> ccmp-i`, narrow-load `lsl #3` unscaling, call-free loop `(add-i 16 base disp)` hoisting,
/// and multi-array `(add-i 16 idx 11)` intra-block sharing.
pub fn xa_be_a64_peep_post_live_ex(ir: Val, ref_m: Val, flag_m: Val) -> Val {
    if al_truthy(&(xa_be_a64_post_unsafe_cfg_p(ir, true))) {
        ir
    } else {
        let tc_m0 = xa_be_a64_post_tc_use_map(ir, HashMap::new());
        let tc_m = (if (tc_m0.len() > 0) { tc_m0 } else { None });
        let sp = xa_be_a64_peep_split_blks_ex(ir, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, true, None, HashMap::new(), None);
        let rev_blks = nth(0, sp);
        let lbl_m = nth(1, sp);
        let has_ladr = nth(2, sp);
        if al_truthy(&(has_ladr)) {
            ir
        } else {
            let lin = xa_be_a64_peep_live_solve(rev_blks, lbl_m, HashMap::new(), 477626369, tc_m, 32);
            let fwd_blks = reverse(rev_blks);
            let bv0 = xa_air_list_to_vec(fwd_blks);
            let b1_m = if al_truthy(&(xa_be_a64_post_has_cset_b1_p(ir))) {
                xa_be_a64_post_b1_solve(bv0, lbl_m, map_put(HashMap::new(), 0, 0), 32)
            } else {
                None
            };
            let res = xa_be_a64_post_live_walk(fwd_blks, lbl_m, lin, ref_m, flag_m, b1_m, tc_m, 477626369, None, None);
            let ir1 = (if al_truthy(&(head(res))) { tail(res) } else { ir });
            let bvec = if al_truthy(&(head(res))) {
                {
                    let sp2 = xa_be_a64_peep_split_blks_ex(ir1, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, true, None, HashMap::new(), None);
                    if al_truthy(&(nth(2, sp2))) {
                        None
                    } else {
                        vec![
                            xa_air_list_to_vec(reverse(nth(0, sp2))),
                            nth(1, sp2),
                            xa_be_a64_peep_live_solve(nth(0, sp2), nth(1, sp2), HashMap::new(), 477626369, tc_m, 32)
                        ]
                    }
                }
            } else {
                vec![bv0, lbl_m, lin]
            };
            if bvec.is_none() {
                ir1
            } else {
                let hr = xa_be_a64_post_hoist_loop_walk(nth(0, bvec), 0, (nth(0, bvec)).len(), nth(1, bvec), nth(2, bvec), 477626369, None, None);
                let ir2 = (if al_truthy(&(head(hr))) { tail(hr) } else { ir1 });
                if (!al_truthy(&(xa_be_a64_post_has_add11_p(ir2)))) {
                    ir2
                } else {
                    let bv2 = if al_truthy(&(head(hr))) {
                        {
                            let sp3 = xa_be_a64_peep_split_blks_ex(ir2, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, true, None, HashMap::new(), None);
                            if al_truthy(&(nth(2, sp3))) {
                                None
                            } else {
                                vec![
                                    xa_air_list_to_vec(reverse(nth(0, sp3))),
                                    nth(1, sp3),
                                    xa_be_a64_peep_live_solve(nth(0, sp3), nth(1, sp3), HashMap::new(), 477626369, tc_m, 32)
                                ]
                            }
                        }
                    } else {
                        bvec
                    };
                    if bv2.is_none() {
                        ir2
                    } else {
                        let sr = xa_be_a64_post_share_idx11_walk(nth(0, bv2), 0, (nth(0, bv2)).len(), nth(1, bv2), nth(2, bv2), 477626369, None, None);
                        if al_truthy(&(head(sr))) {
                            tail(sr)
                        } else {
                            ir2
                        }
                    }
                }
            }
        }
    }
}

/// Backward-compatible wrapper around `xa-be-a64-peep-post-live-ex` with empty `flag-m`.
pub fn xa_be_a64_peep_post_live(ir: Val, ref_m: Val) -> Val {
    xa_be_a64_peep_post_live_ex(ir, ref_m, None)
}

/// Save the 15 reentrant TC slots into `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_save` helper.
// local
fn xa_be_a64_tramp_save_tc_x9(specs: Val, acc: Val) -> Val {
    if specs.is_none() {
        cons(vec![sym("ret")], acc)
    } else {
        let sp = head(specs);
        let tc_off = nth(0, sp);
        let rel = al_wrap((nth(1, sp) - 288));
        let reset_val = nth(2, sp);
        let a1 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, tc_off, 17, acc);
        let a2 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 9, rel, 17, a1);
        let a3 = if reset_val.is_none() {
            a2
        } else {
            xa_be_a64_emit_store_off_onto(
                sym("x"),
                16,
                28,
                tc_off,
                17,
                xa_be_a64_emit_imm64_onto(16, reset_val, a2)
            )
        };
        xa_be_a64_tramp_save_tc_x9(tail(specs), a3)
    }
}

/// Restore the 15 reentrant TC slots from `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_rest` helper.
// local
fn xa_be_a64_tramp_rest_tc_x9(specs: Val, acc: Val) -> Val {
    if specs.is_none() {
        cons(vec![sym("ret")], acc)
    } else {
        let sp = head(specs);
        let tc_off = nth(0, sp);
        let rel = al_wrap((nth(1, sp) - 288));
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 9, rel, 17, __th_1);
        let __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, __th_2);
        xa_be_a64_tramp_rest_tc_x9(tail(specs), __th_3)
    }
}

/// Emit once-per-object shared AArch64 export-c TC save/restore helpers (`x9 = sp + base + 288`).
pub fn xa_be_a64_tramp_shared_helpers() -> Val {
    let specs = xa_be_a64_tramp_tc_specs();
    let __th_1 = xa_be_a64_tramp_save_tc_x9(specs, vec![vec![sym("lbl"), "__xa_a64_tramp_tc_save"]]);
    let __th_2 = cons(vec![sym("lbl"), "__xa_a64_tramp_tc_rest"], __th_1);
    let __th_3 = xa_be_a64_tramp_rest_tc_x9(specs, __th_2);
    reverse(__th_3)
}

/// Emit inline or outlined AArch64 15-slot TC save onto `acc`.
pub fn xa_be_a64_tramp_save_tc_opt(tc_specs: Val, base: Val, out_p: Val, acc: Val) -> Val {
    if al_truthy(&(out_p)) {
        cons(
            vec![sym("bl"), "__xa_a64_tramp_tc_save"],
            xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, acc)
        )
    } else {
        xa_be_a64_tramp_save_tc_loop(tc_specs, base, acc)
    }
}

/// Emit inline or outlined AArch64 15-slot TC restore onto `acc`.
pub fn xa_be_a64_tramp_rest_tc_opt(tc_specs: Val, base: Val, out_p: Val, acc: Val) -> Val {
    if al_truthy(&(out_p)) {
        cons(
            vec![sym("bl"), "__xa_a64_tramp_tc_rest"],
            xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, acc)
        )
    } else {
        xa_be_a64_tramp_restore_tc_loop(tc_specs, base, acc)
    }
}

