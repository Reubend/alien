// [Alien pure view (rust) | 156 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Lookup integer key `k` in peephole alist `al`, returning its cdr or nil.
pub fn xa_be_x64_peep_al_get(k: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == k) {
        tail(head(al))
    } else {
        xa_be_x64_peep_al_get(k, tail(al))
    }
}

/// Return true if GPR `r` appears as destination or source in register-copy alist `al`.
pub fn xa_be_x64_peep_al_has_copy_p(r: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if ((head(head(al)) == r) || (tail(head(al)) == r)) {
        true
    } else {
        xa_be_x64_peep_al_has_copy_p(r, tail(al))
    }
}

/// Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
pub fn xa_be_x64_peep_al_del_copy_loop(r: Val, al: Val, peer: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if ((head(p) == r) || (tail(p) == r)) {
            let other = (if (head(p) == r) { tail(p) } else { head(p) });
            if (other == r) {
                xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            } else if (peer < 0) {
                xa_be_x64_peep_al_del_copy_loop(r, tail(al), other, acc)
            } else if (other == peer) {
                xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            } else {
                xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, cons(cons(other, peer), acc))
            }
        } else {
            xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, cons(p, acc))
        }
    }
}

/// Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links.
pub fn xa_be_x64_peep_al_del_copy(r: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_copy_p(r, al)))))) {
        al
    } else {
        xa_be_x64_peep_al_del_copy_loop(r, al, -1, acc)
    }
}

/// Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`.
pub fn xa_be_x64_peep_al_has_and_p(r: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if ((head(head(al)) == r) || (head(tail(head(al))) == r)) {
        true
    } else {
        xa_be_x64_peep_al_has_and_p(r, tail(al))
    }
}

/// Tail-recursively filter cached `and`-mask facts involving GPR `r`.
pub fn xa_be_x64_peep_al_del_and_loop(r: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_al_del_and_loop(r, tail(al), (if ((head(p) == r) || (head(tail(p)) == r)) { acc } else { cons(p, acc) }))
    }
}

/// Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent).
pub fn xa_be_x64_peep_al_del_and(r: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_and_p(r, al)))))) {
        al
    } else {
        xa_be_x64_peep_al_del_and_loop(r, al, acc)
    }
}

/// Return true if any stack-slot cache entry currently maps to GPR `r`.
pub fn xa_be_x64_peep_al_has_slot_reg_p(r: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (tail(head(al)) == r) {
        true
    } else {
        xa_be_x64_peep_al_has_slot_reg_p(r, tail(al))
    }
}

/// Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`.
pub fn xa_be_x64_peep_al_del_slot_reg_loop(r: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_al_del_slot_reg_loop(r, tail(al), (if (tail(p) == r) { acc } else { cons(p, acc) }))
    }
}

/// Find another live GPR aliased to `r` in copy alist `cm`, or -1.
// local
fn xa_be_x64_peep_copy_peer(r: Val, cm: Val) -> Val {
    if cm.is_none() {
        -1
    } else if (head(head(cm)) == r) {
        tail(head(cm))
    } else if (tail(head(cm)) == r) {
        head(head(cm))
    } else {
        xa_be_x64_peep_copy_peer(r, tail(cm))
    }
}

/// Rewrite stack-slot entries cached in `r` to peer GPR `p`.
// local
fn xa_be_x64_peep_al_xfer_slot_loop(r: Val, p: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let e = head(al);
        xa_be_x64_peep_al_xfer_slot_loop(r, p, tail(al), cons((if (tail(e) == r) { cons(head(e), p) } else { e }), acc))
    }
}

/// Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent).
// local
fn xa_be_x64_peep_al_xfer_slot_reg(r: Val, cm: Val, sm: Val) -> Val {
    if (sm.is_none() || (!(al_truthy(&(xa_be_x64_peep_al_has_slot_reg_p(r, sm)))))) {
        sm
    } else {
        let p = (if cm.is_none() { -1 } else { xa_be_x64_peep_copy_peer(r, cm) });
        if ((p >= 0) && (!(p == 4)) && (!(p == 5))) {
            xa_be_x64_peep_al_xfer_slot_loop(r, p, sm, None)
        } else {
            xa_be_x64_peep_al_del_slot_reg_loop(r, sm, None)
        }
    }
}

/// Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent).
pub fn xa_be_x64_peep_al_del_slot_reg(r: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_slot_reg_p(r, al)))))) {
        al
    } else {
        xa_be_x64_peep_al_del_slot_reg_loop(r, al, acc)
    }
}

/// Return true if frame offset `off` is present in stack-slot cache `al`.
pub fn xa_be_x64_peep_al_has_slot_off_p(off: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == off) {
        true
    } else {
        xa_be_x64_peep_al_has_slot_off_p(off, tail(al))
    }
}

/// Tail-recursively filter the stack-slot cache entry for frame offset `off`.
pub fn xa_be_x64_peep_al_del_slot_off_loop(off: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_al_del_slot_off_loop(off, tail(al), (if (head(p) == off) { acc } else { cons(p, acc) }))
    }
}

/// Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent).
pub fn xa_be_x64_peep_al_del_slot_off(off: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_slot_off_p(off, al)))))) {
        al
    } else {
        xa_be_x64_peep_al_del_slot_off_loop(off, al, acc)
    }
}

/// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
pub fn xa_be_x64_peep_al_del_slot_overlap(off: Val, w: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        let k = head(p);
        if ((al_wrap((k + w)) > off) && (k < al_wrap((off + w)))) {
            xa_be_x64_peep_al_del_slot_overlap(off, w, tail(al), acc)
        } else {
            xa_be_x64_peep_al_del_slot_overlap(off, w, tail(al), cons(p, acc))
        }
    }
}

/// Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
/// (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
pub fn xa_be_x64_peep_skip_unref_lbls(xs: Val, ref_m: Val) -> Val {
    if (pairp(xs) &&
        (head(head(xs)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        (!(head(ref_m).contains_key(nth(1, head(xs)))))) {
        xa_be_x64_peep_skip_unref_lbls(tail(xs), ref_m)
    } else {
        xs
    }
}

/// Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string).
pub fn xa_be_x64_peep_local_lbl_p(lbl: Val) -> Val {
    (
        numberp(lbl) ||
        (stringp(lbl) && ((lbl.len() >= 2) && ((al_at(lbl, 0) == 46) && (al_at(lbl, 1) == 76))))
    )
}

/// Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing.
// local
fn xa_be_x64_peep_note_pred(m: Val, lbl: Val, fact: Val) -> Val {
    let old = m.get(lbl);
    if al_eq(old, sym("bad")) {
        m
    } else if old.is_none() {
        map_put(m, lbl, fact)
    } else if (old == fact) {
        m
    } else {
        map_put(m, lbl, sym("bad"))
    }
}

/// A single predecessor can supply either a slot store or a register copy, never both.
// local
fn xa_be_x64_peep_pred_fact(ins: Val) -> Val {
    if ins.is_none() {
        sym("bad")
    } else if ((head(ins) == 3) && (head(tail(ins)) == 5) && (nth(2, ins) < 0) && (!(nth(3, ins) == 5))) {
        cons(sym("slot"), cons(nth(2, ins), nth(3, ins)))
    } else if (head(ins) == 1) {
        let d = head(tail(ins));
        let src = nth(2, ins);
        if ((d == src) || (d == 4) || (d == 5) || (src == 4) || (src == 5)) {
            sym("bad")
        } else {
            cons(sym("copy"), cons(d, src))
        }
    } else {
        sym("bad")
    }
}

/// Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
/// A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
/// The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
/// empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
pub fn xa_be_x64_peep_label_info_r2(xs: Val, ref_m: Val, flag_m: Val, seen: Val, back_m: Val, pred_m: Val, prev_ins: Val) -> Val {
    let rg = (if (seen.len() == 0) { xa_be_x64_peep_def_lbl_span(xs, 0, 0, None) } else { None });
    let res = if (rg.is_none() || (al_wrap((tail(rg) - head(rg))) > 65535)) {
        xa_be_x64_peep_label_info_m(xs, ref_m, flag_m, seen, back_m, pred_m, prev_ins)
    } else {
        xa_be_x64_peep_label_info_bs(xs, ref_m, flag_m, vec![0; (al_wrap((al_wrap((tail(rg) - head(rg))) + 1))) as usize], head(rg), tail(rg), seen, back_m, pred_m, prev_ins)
    };
    vec![nth(0, res), nth(1, res), nth(2, res), xa_be_x64_peep_cold_clobs(xs, ref_m, nth(3, res))]
}

/// `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none.
pub fn xa_be_x64_peep_def_lbl_span(xs: Val, lo: Val, hi: Val, found: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(found)) {
            cons(lo, hi)
        } else {
            None
        }
    } else {
        let ins = head(xs);
        if ((head(ins) == 0) && numberp(head(tail(ins)))) {
            let l = head(tail(ins));
            if al_truthy(&(found)) {
                xa_be_x64_peep_def_lbl_span(tail(xs), (if (l < lo) { l } else { lo }), (if (l > hi) { l } else { hi }), true)
            } else {
                xa_be_x64_peep_def_lbl_span(tail(xs), l, l, true)
            }
        } else {
            xa_be_x64_peep_def_lbl_span(tail(xs), lo, hi, found)
        }
    }
}

/// xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
/// (other labels go to the `seen` map).
// local
// !unique: sb: !i64-vec
fn xa_be_x64_peep_label_info_bs(xs: Val, ref_m: Val, flag_m: Val, sb: Vec<i64>, lo: i64, hi: i64, seen: Val, back_m: Val, pred_m: Val, prev_ins: Val) -> Val {
    if xs.is_none() {
        vec![ref_m, flag_m, back_m, pred_m]
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = head(tail(ins));
                let in_p = (numberp(l) && ((l >= lo) && (l <= hi)));
                xa_be_x64_peep_label_info_bs(rest, ref_m, if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(rest, None, 8))) {
                    map_put(flag_m, l, true)
                } else {
                    flag_m
                }, (if al_truthy(&(in_p)) { i64_vec_set(sb, al_wrap((l - lo)), 1) } else { sb }), lo, hi, (if al_truthy(&(in_p)) { seen } else { map_put(seen, l, true) }), back_m, pred_m, None)
            }
            51 | 191 => {
                xa_be_x64_peep_label_info_bs(rest, ref_m, flag_m, sb, lo, hi, seen, back_m, pred_m, prev_ins)
            }
            5 | 6 | 7 | 8 => {
                let jcc = (op <= 6);
                let l = (if al_truthy(&(jcc)) { nth(2, ins) } else { head(tail(ins)) });
                let pred1 = if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    xa_be_x64_peep_note_pred(pred_m, l, (if al_truthy(&(jcc)) { sym("bad") } else { xa_be_x64_peep_pred_fact(prev_ins) }))
                } else {
                    pred_m
                };
                let seen_p = if (numberp(l) && (l >= lo) && (l <= hi)) {
                    (al_vec_ref(sb, al_wrap((l - lo))) == 1)
                } else {
                    seen.contains_key(l)
                };
                xa_be_x64_peep_label_info_bs(rest, (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }), flag_m, sb, lo, hi, seen, (if al_truthy(&(seen_p)) { map_put(back_m, l, true) } else { back_m }), pred1, None)
            }
            15 | 16 | 17 | 47 => {
                let l = (if (op <= 16) { nth(2, ins) } else { head(tail(ins)) });
                let pred1 = if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    xa_be_x64_peep_note_pred(pred_m, l, sym("bad"))
                } else {
                    pred_m
                };
                xa_be_x64_peep_label_info_bs(rest, (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }), flag_m, sb, lo, hi, seen, map_put(back_m, l, true), pred1, None)
            }
            _ => {
                xa_be_x64_peep_label_info_bs(rest, ref_m, flag_m, sb, lo, hi, seen, back_m, pred_m, ins)
            }
        }
    }
}

/// xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map.
// local
fn xa_be_x64_peep_label_info_m(xs: Val, ref_m: Val, flag_m: Val, seen: Val, back_m: Val, pred_m: Val, prev_ins: Val) -> Val {
    if xs.is_none() {
        vec![ref_m, flag_m, back_m, pred_m]
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = head(tail(ins));
                xa_be_x64_peep_label_info_m(rest, ref_m, if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(rest, None, 8))) {
                    map_put(flag_m, l, true)
                } else {
                    flag_m
                }, map_put(seen, l, true), back_m, pred_m, None)
            }
            51 | 191 => {
                xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, prev_ins)
            }
            5 | 6 | 7 | 8 => {
                let jcc = (op <= 6);
                let l = (if al_truthy(&(jcc)) { nth(2, ins) } else { head(tail(ins)) });
                let pred1 = if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    xa_be_x64_peep_note_pred(pred_m, l, (if al_truthy(&(jcc)) { sym("bad") } else { xa_be_x64_peep_pred_fact(prev_ins) }))
                } else {
                    pred_m
                };
                xa_be_x64_peep_label_info_m(rest, (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }), flag_m, seen, (if seen.contains_key(l) { map_put(back_m, l, true) } else { back_m }), pred1, None)
            }
            15 | 16 | 17 | 47 => {
                let l = (if (op <= 16) { nth(2, ins) } else { head(tail(ins)) });
                let pred1 = if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    xa_be_x64_peep_note_pred(pred_m, l, sym("bad"))
                } else {
                    pred_m
                };
                xa_be_x64_peep_label_info_m(rest, (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }), flag_m, seen, map_put(back_m, l, true), pred1, None)
            }
            _ => {
                xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, ins)
            }
        }
    }
}

/// Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
/// targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
pub fn xa_be_x64_peep_label_info_ex(xs: Val, ref_m: Val, flag_m: Val, seen: Val, back_m: Val) -> Val {
    let r = xa_be_x64_peep_label_info_r2(xs, ref_m, flag_m, seen, back_m, HashMap::new(), None);
    vec![nth(0, r), nth(1, r), nth(2, r)]
}

/// Collect referenced labels and independently prove which label entries discard incoming flags.
pub fn xa_be_x64_peep_label_info(xs: Val, ref_m: Val, flag_m: Val) -> Val {
    let r = xa_be_x64_peep_label_info_ex(xs, ref_m, flag_m, HashMap::new(), HashMap::new());
    cons(nth(0, r), nth(1, r))
}

/// Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r.
pub fn xa_be_x64_peep_copy_root(r: Val, copy_m: Val, fuel: Val) -> Val {
    if (copy_m.is_none() || (fuel <= 0)) {
        r
    } else {
        let hit = xa_be_x64_peep_al_get(r, copy_m);
        if hit.is_none() {
            r
        } else {
            xa_be_x64_peep_copy_root(hit, copy_m, al_wrap((fuel - 1)))
        }
    }
}

/// Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
/// Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
/// (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
pub fn xa_be_x64_peep_subst_ins(ins: Val, copy_m: Val) -> Val {
    if copy_m.is_none() {
        ins
    } else {
        let op = head(ins);
        match op {
            1 => {
                let d = nth(1, ins);
                let s = nth(2, ins);
                let s1 = xa_be_x64_peep_copy_root(s, copy_m, 4);
                if (s1 == s) {
                    ins
                } else {
                    vec![1, d, s1]
                }
            }
            10 | 13 => {
                let r = nth(1, ins);
                let r1 = xa_be_x64_peep_copy_root(r, copy_m, 4);
                if (r1 == r) {
                    ins
                } else {
                    vec![op, r1, nth(2, ins)]
                }
            }
            22 | 28 | 263 => {
                let a = nth(1, ins);
                let b = nth(2, ins);
                let a1 = xa_be_x64_peep_copy_root(a, copy_m, 4);
                let b1 = xa_be_x64_peep_copy_root(b, copy_m, 4);
                if ((a1 == a) && (b1 == b)) {
                    ins
                } else {
                    vec![op, a1, b1]
                }
            }
            2 | 14 | 38 | 135 | 143 | 245 | 261 => {
                let b = nth(2, ins);
                let b1 = (if (b == 5) { 5 } else { xa_be_x64_peep_copy_root(b, copy_m, 4) });
                if (b1 == b) {
                    ins
                } else {
                    vec![op, nth(1, ins), b1, nth(3, ins)]
                }
            }
            3 | 39 | 136 | 144 => {
                let b = nth(1, ins);
                let v = nth(3, ins);
                let b1 = (if (b == 5) { 5 } else { xa_be_x64_peep_copy_root(b, copy_m, 4) });
                let v1 = xa_be_x64_peep_copy_root(v, copy_m, 4);
                if ((b1 == b) && (v1 == v)) {
                    ins
                } else {
                    vec![op, b1, nth(2, ins), v1]
                }
            }
            148 => {
                let b = nth(2, ins);
                let idx = nth(3, ins);
                let b1 = (if (b == 5) { 5 } else { xa_be_x64_peep_copy_root(b, copy_m, 4) });
                let i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4);
                let i1 = (if ((i0 & 7) == 4) { idx } else { i0 });
                if ((b1 == b) && (i1 == idx)) {
                    ins
                } else {
                    vec![148, nth(1, ins), b1, i1, nth(4, ins), nth(5, ins)]
                }
            }
            40 | 42 | 44 | 187 | 120 | 246 | 247 => {
                let b = nth(2, ins);
                let idx = nth(3, ins);
                let b1 = (if (b == 5) { 5 } else { xa_be_x64_peep_copy_root(b, copy_m, 4) });
                let i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4);
                let i1 = (if ((i0 & 7) == 4) { idx } else { i0 });
                if ((b1 == b) && (i1 == idx)) {
                    ins
                } else {
                    let t4 = tail(tail(tail(tail(ins))));
                    if pairp(t4) {
                        vec![op, nth(1, ins), b1, i1, head(t4)]
                    } else {
                        vec![op, nth(1, ins), b1, i1]
                    }
                }
            }
            41 | 43 | 45 | 188 | 248 => {
                let b = nth(1, ins);
                let idx = nth(2, ins);
                let v = nth(3, ins);
                let b1 = (if (b == 5) { 5 } else { xa_be_x64_peep_copy_root(b, copy_m, 4) });
                let i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4);
                let i1 = (if ((i0 & 7) == 4) { idx } else { i0 });
                let v1 = xa_be_x64_peep_copy_root(v, copy_m, 4);
                if ((b1 == b) && (i1 == idx) && (v1 == v)) {
                    ins
                } else {
                    let t4 = tail(tail(tail(tail(ins))));
                    if pairp(t4) {
                        vec![op, b1, i1, v1, head(t4)]
                    } else {
                        vec![op, b1, i1, v1]
                    }
                }
            }
            23 | 24 | 25 | 26 | 27 | 37 | 56 | 69 | 78 | 189 | 79 | 92 | 139 => {
                let d = nth(1, ins);
                let s = nth(2, ins);
                if ((op == 27) && (d == s)) {
                    ins
                } else {
                    let s1 = xa_be_x64_peep_copy_root(s, copy_m, 4);
                    if (s1 == s) {
                        ins
                    } else {
                        vec![op, d, s1]
                    }
                }
            }
            77 => {
                let s = nth(2, ins);
                let s1 = xa_be_x64_peep_copy_root(s, copy_m, 4);
                if (s1 == s) {
                    ins
                } else {
                    vec![77, nth(1, ins), s1, nth(3, ins)]
                }
            }
            76 => {
                let s = nth(3, ins);
                let s1 = xa_be_x64_peep_copy_root(s, copy_m, 4);
                if (s1 == s) {
                    ins
                } else {
                    vec![76, nth(1, ins), nth(2, ins), s1]
                }
            }
            145 => {
                let s = nth(3, ins);
                let s1 = xa_be_x64_peep_copy_root(s, copy_m, 4);
                if (s1 == s) {
                    ins
                } else {
                    vec![145, nth(1, ins), nth(2, ins), s1]
                }
            }
            71 => {
                let v = nth(2, ins);
                let v1 = xa_be_x64_peep_copy_root(v, copy_m, 4);
                if (v1 == v) {
                    ins
                } else {
                    vec![71, nth(1, ins), v1]
                }
            }
            17 => {
                let v = nth(2, ins);
                let v0 = xa_be_x64_peep_copy_root(v, copy_m, 4);
                let v1 = (if (v0 == 11) { v } else { v0 });
                if (v1 == v) {
                    ins
                } else {
                    vec![17, nth(1, ins), v1]
                }
            }
            _ => {
                ins
            }
        }
    }
}

/// Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`.
pub fn xa_be_x64_peep_base_flags_on_def(lf: Val, d: Val) -> Val {
    if (lf.is_none() || al_eq(head(lf), sym("logic"))) {
        None
    } else {
        let __xar_case_k = head(lf);
        if __xar_case_k == sym("cmp-ri") || __xar_case_k == sym("test-ri") {
            if (nth(1, lf) == d) {
                None
            } else {
                lf
            }
        } else if __xar_case_k == sym("cmp-rr") || __xar_case_k == sym("test-rr") {
            if ((nth(1, lf) == d) || (nth(2, lf) == d)) {
                None
            } else {
                lf
            }
        } else {
            None
        }
    }
}

/// Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
/// modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
pub fn xa_be_x64_peep_flags_on_def(last_flags: Val, d: Val) -> Val {
    if (last_flags.is_none() || al_eq(head(last_flags), sym("logic"))) {
        None
    } else if al_eq(head(last_flags), sym("setcc")) {
        let b1 = xa_be_x64_peep_base_flags_on_def(nth(1, last_flags), d);
        if (nth(2, last_flags) == d) {
            b1
        } else {
            vec![sym("setcc"), b1, nth(2, last_flags), nth(3, last_flags)]
        }
    } else {
        xa_be_x64_peep_base_flags_on_def(last_flags, d)
    }
}

/// Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp).
pub fn xa_be_x64_peep_const_set(r: Val, v: Val, const_m: Val) -> Val {
    if ((r == 4) || (r == 5)) {
        const_m
    } else {
        cons(
            cons(r, v),
            (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(r, const_m, None) })
        )
    }
}

/// Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil.
pub fn xa_be_x64_peep_static_jcc(cc: Val, last_flags: Val, const_m: Val) -> Val {
    let lf = (if (last_flags.is_none() || const_m.is_none()) { None } else { (if al_eq(head(last_flags), sym("setcc")) { nth(1, last_flags) } else { last_flags }) });
    if lf.is_none() {
        None
    } else {
        let tag = head(lf);
        if ((al_eq(tag, sym("test-rr")) && (nth(1, lf) == nth(2, lf))) || al_eq(tag, sym("logic"))) {
            let k = xa_be_x64_peep_al_get((if al_eq(tag, sym("logic")) { tail(lf) } else { nth(1, lf) }), const_m);
            let k64 = (if numberp(k) { al_mod(k, 18446744073709551616i128) } else { k });
            if k64.is_none() {
                None
            } else if (k64 == 0) {
                match cc {
                    "e" => {
                        sym("taken")
                    }
                    "ne" => {
                        sym("not-taken")
                    }
                    _ => {
                        None
                    }
                }
            } else if (al_eq(k64, sym("nz")) || (numberp(k64) && (!(k64 == 0)))) {
                match cc {
                    "e" => {
                        sym("not-taken")
                    }
                    "ne" => {
                        sym("taken")
                    }
                    _ => {
                        None
                    }
                }
            } else {
                None
            }
        } else if al_eq(tag, sym("cmp-ri")) {
            let imm = nth(2, lf);
            let k = xa_be_x64_peep_al_get(nth(1, lf), const_m);
            if (al_eq(k, sym("nz")) && (imm == 0)) {
                match cc {
                    "e" => {
                        sym("not-taken")
                    }
                    "ne" => {
                        sym("taken")
                    }
                    _ => {
                        None
                    }
                }
            } else if (numberp(k) && al_truthy(&(xa_be_x64_i32_fits(k))) && al_truthy(&(xa_be_x64_i32_fits(imm)))) {
                match cc {
                    "e" => {
                        if (k == imm) {
                            sym("taken")
                        } else {
                            sym("not-taken")
                        }
                    }
                    "ne" => {
                        if (k == imm) {
                            sym("not-taken")
                        } else {
                            sym("taken")
                        }
                    }
                    "l" => {
                        if (k < imm) {
                            sym("taken")
                        } else {
                            sym("not-taken")
                        }
                    }
                    "le" => {
                        if (k <= imm) {
                            sym("taken")
                        } else {
                            sym("not-taken")
                        }
                    }
                    "g" => {
                        if (k > imm) {
                            sym("taken")
                        } else {
                            sym("not-taken")
                        }
                    }
                    "ge" => {
                        if (k >= imm) {
                            sym("taken")
                        } else {
                            sym("not-taken")
                        }
                    }
                    _ => {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
/// `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
pub fn xa_be_x64_peep_branch_consts(cc: Val, last_flags: Val, const_m: Val) -> Val {
    if last_flags.is_none() {
        cons(const_m, const_m)
    } else {
        let is_sc = al_eq(head(last_flags), sym("setcc"));
        let base_lf = (if al_truthy(&(is_sc)) { nth(1, last_flags) } else { last_flags });
        let inv = xa_be_x64_invert_cc(cc);
        let tk0 = if al_truthy(&(is_sc)) {
            {
                let sr = nth(2, last_flags);
                let scc = nth(3, last_flags);
                if (cc == scc) {
                    xa_be_x64_peep_const_set(sr, 1, const_m)
                } else if (inv == scc) {
                    xa_be_x64_peep_const_set(sr, 0, const_m)
                } else {
                    const_m
                }
            }
        } else {
            const_m
        };
        let fl0 = if al_truthy(&(is_sc)) {
            {
                let sr = nth(2, last_flags);
                let scc = nth(3, last_flags);
                if (cc == scc) {
                    xa_be_x64_peep_const_set(sr, 0, const_m)
                } else if (inv == scc) {
                    xa_be_x64_peep_const_set(sr, 1, const_m)
                } else {
                    const_m
                }
            }
        } else {
            const_m
        };
        if base_lf.is_none() {
            cons(tk0, fl0)
        } else {
            let tag = head(base_lf);
            if al_eq(tag, sym("cmp-ri")) {
                let r = nth(1, base_lf);
                let imm = nth(2, base_lf);
                if (cc == "e") {
                    cons(
                        xa_be_x64_peep_const_set(r, imm, tk0),
                        (if (imm == 0) { xa_be_x64_peep_const_set(r, sym("nz"), fl0) } else { fl0 })
                    )
                } else if (cc == "ne") {
                    cons(
                        (if (imm == 0) { xa_be_x64_peep_const_set(r, sym("nz"), tk0) } else { tk0 }),
                        xa_be_x64_peep_const_set(r, imm, fl0)
                    )
                } else {
                    cons(tk0, fl0)
                }
            } else if ((al_eq(tag, sym("test-rr")) && (nth(1, base_lf) == nth(2, base_lf))) ||
                al_eq(tag, sym("logic"))) {
                let r = (if al_eq(tag, sym("logic")) { tail(base_lf) } else { nth(1, base_lf) });
                if (cc == "e") {
                    cons(xa_be_x64_peep_const_set(r, 0, tk0), xa_be_x64_peep_const_set(r, sym("nz"), fl0))
                } else if (cc == "ne") {
                    cons(xa_be_x64_peep_const_set(r, sym("nz"), tk0), xa_be_x64_peep_const_set(r, 0, fl0))
                } else {
                    cons(tk0, fl0)
                }
            } else {
                cons(tk0, fl0)
            }
        }
    }
}

/// Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
/// provided RFLAGS is dead in `r1`.
pub fn xa_be_x64_peep_trim_dead_cmp(acc: Val, r1: Val, flag_m: Val) -> Val {
    if (pairp(acc) &&
        al_truthy(&({
            let op0 = head(head(acc));
            ((op0 == 10) || ((op0 == 13) || ((op0 == 22) || (op0 == 28))))
        })) &&
        al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, flag_m, 12)))) {
        tail(acc)
    } else {
        acc
    }
}

/// Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump.
pub fn xa_be_x64_peep_skip_dead_to_lbl(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 0) {
        xs
    } else {
        xa_be_x64_peep_skip_dead_to_lbl(tail(xs))
    }
}

/// Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
/// Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
pub fn xa_be_x64_peep_flag_sink_p(op: Val) -> Val {
    match op {
        9 | 10 | 11 | 12 | 13 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 31 | 32 | 33 | 59 | 60 | 69 | 91 | 163 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Allow straight-line copies and address calculations between a zero and its flag overwrite.
pub fn xa_be_x64_peep_flag_transp_p(op: Val) -> Val {
    match op {
        0 | 1 | 2 | 3 | 4 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 34 | 35 | 36 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 187 | 45 | 188 | 51 | 191 | 56 | 70 | 71 | 245 | 246 | 247 | 248 | 79 | 80 | 81 | 92 | 93 | 94 | 95 | 96 | 97 | 98 | 114 | 115 | 120 | 135 | 136 | 141 | 142 | 143 | 144 | 145 | 148 | 150 | 151 | 152 | 168 | 180 | 181 | 192 | 193 | 194 | 195 | 196 | 197 | 261 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall.
pub fn xa_be_x64_peep_flags_dead_next_p(rest: Val, flag_m: Val, fuel: Val) -> Val {
    if (rest.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_x64_peep_flag_sink_p(op))) {
            (!al_truthy(&(xa_peep_nop_p(ins))))
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            (
                (!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(tgt))
            )
        } else if al_truthy(&(xa_be_x64_peep_flag_transp_p(op))) {
            xa_be_x64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs.
pub fn xa_be_x64_peep_leading_lbl_p(xs: Val, target_lbl: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            if (nth(1, ins) == target_lbl) {
                true
            } else {
                xa_be_x64_peep_leading_lbl_p(tail(xs), target_lbl)
            }
        } else if ((op == 51) || (op == 191)) {
            xa_be_x64_peep_leading_lbl_p(tail(xs), target_lbl)
        } else {
            None
        }
    }
}

/// Strictly check whether ins1 unconditionally overwrites GPR d without reading d.
pub fn xa_be_x64_peep_overwrites_gpr_p(ins1: Val, d: Val) -> Val {
    let op1 = head(ins1);
    if (op1 == 1) {
        ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
    } else if (op1 == 4) {
        (nth(1, ins1) == d)
    } else if (op1 == 2) {
        ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
    } else if (op1 == 14) {
        ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
    } else if ((op1 == 27) || (op1 == 163)) {
        ((nth(1, ins1) == d) && (nth(2, ins1) == d))
    } else {
        None
    }
}

/// Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl.
pub fn xa_be_x64_peep_trim_acc_lbl(acc: Val, lbl: Val) -> Val {
    if acc.is_none() {
        acc
    } else {
        let p0 = head(acc);
        let op0 = head(p0);
        if ((op0 == 7) && (nth(1, p0) == lbl)) {
            xa_be_x64_peep_trim_acc_lbl(tail(acc), lbl)
        } else if ((op0 == 5) && (nth(2, p0) == lbl)) {
            xa_be_x64_peep_trim_acc_lbl(tail(acc), lbl)
        } else if ((op0 == 7) &&
            pairp(tail(acc)) &&
            (head(head(tail(acc))) == 5) &&
            (nth(2, head(tail(acc))) == lbl) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, p0))))) {
            cons(vec![5, xa_be_x64_invert_cc(nth(1, head(tail(acc)))), nth(1, p0)], tail(tail(acc)))
        } else {
            acc
        }
    }
}

/// Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch).
pub fn xa_be_x64_peep_single_gpr_def_p(op: Val) -> Val {
    match op {
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 183 | 138 | 207 | 139 | 141 | 143 | 148 | 261 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result.
pub fn xa_be_x64_peep_logic_op_p(op: Val) -> Val {
    ((op == 25) || ((op == 26) || ((op == 27) || ((op == 31) || ((op == 32) || (op == 33))))))
}

/// Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result.
pub fn xa_be_x64_peep_addsub_op_p(op: Val) -> Val {
    ((op == 11) || ((op == 12) || ((op == 23) || (op == 24))))
}

/// Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`.
pub fn xa_be_x64_peep_fold_lea_load(ins: Val, ins1: Val) -> Val {
    let r = nth(1, ins);
    let base = nth(2, ins);
    let disp = nth(3, ins);
    let op1 = head(ins1);
    if (((op1 == 40) ||
            (op1 == 42) ||
            (op1 == 44) ||
            (op1 == 187) ||
            (op1 == 120) ||
            (op1 == 246) ||
            (op1 == 247)) &&
        (nth(1, ins1) == r) &&
        (nth(2, ins1) == r) &&
        (!(nth(3, ins1) == r)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1))))) {
        let t4 = tail(tail(tail(tail(ins1))));
        let disp2 = (if pairp(t4) { head(t4) } else { 0 });
        let sum_2 = (disp + disp2);
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            if (sum_2 == 0) {
                vec![op1, r, base, nth(3, ins1)]
            } else {
                vec![op1, r, base, nth(3, ins1), sum_2]
            }
        } else {
            None
        }
    } else if (((op1 == 2) || (op1 == 38) || (op1 == 135) || (op1 == 143) || (op1 == 245) || (op1 == 261)) &&
        (nth(1, ins1) == r) &&
        (nth(2, ins1) == r)) {
        let sum_2 = (disp + nth(3, ins1));
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            vec![op1, r, base, sum_2]
        } else {
            None
        }
    } else if ((op1 == 148) && (nth(1, ins1) == r) && (nth(4, ins1) == 0)) {
        let b2 = nth(2, ins1);
        let i2 = nth(3, ins1);
        let sum_2 = (disp + nth(5, ins1));
        if (!al_truthy(&(xa_be_x64_i32_fits(sum_2)))) {
            None
        } else if ((i2 == r) &&
            (!(b2 == r)) &&
            (!((base & 7) == 4)) &&
            (!(((b2 == 5) || (base == 5)) && (sum_2 < 0)))) {
            vec![148, r, b2, base, 0, sum_2]
        } else if ((b2 == r) &&
            (!(i2 == r)) &&
            (!((i2 & 7) == 4)) &&
            (!(((base == 5) || (i2 == 5)) && (sum_2 < 0)))) {
            vec![148, r, base, i2, 0, sum_2]
        } else {
            None
        }
    } else {
        None
    }
}

/// Retarget an address calculation copied back to its base when the next instruction kills the temporary.
pub fn xa_be_x64_peep_fold_lea_copy(ins: Val, rest: Val) -> Val {
    let mv = head(rest);
    let tmp = nth(1, ins);
    let base = nth(2, ins);
    if ((head(mv) == 1) &&
        (nth(1, mv) == base) &&
        (nth(2, mv) == tmp) &&
        (!(base == tmp)) &&
        (!((base == 4) || (base == 5) || (tmp == 4) || (tmp == 5))) &&
        pairp(tail(rest))) {
        let kill = head(tail(rest));
        let k_op = head(kill);
        if (((k_op == 1) || (k_op == 4) || (k_op == 14)) &&
            (nth(1, kill) == tmp) &&
            ((k_op == 4) || (!(nth(2, kill) == tmp)))) {
            vec![14, base, base, nth(3, ins)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`).
pub fn xa_be_x64_peep_al_isect(a1: Val, a2: Val, acc: Val) -> Val {
    if (a1.is_none() || a2.is_none()) {
        acc
    } else {
        let p = head(a1);
        let hit = xa_be_x64_peep_al_get(head(p), a2);
        if ((!hit.is_none()) && (hit == tail(p))) {
            xa_be_x64_peep_al_isect(tail(a1), a2, cons(p, acc))
        } else {
            xa_be_x64_peep_al_isect(tail(a1), a2, acc)
        }
    }
}

/// Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both.
pub fn xa_be_x64_peep_copy_isect(cm1: Val, cm2: Val, acc: Val) -> Val {
    xa_be_x64_peep_al_isect(cm1, cm2, acc)
}

/// Extract the back-edge map from a bare map/nil or the peephole configuration vector.
pub fn xa_be_x64_peep_cfg_bm(cfg: Val) -> Val {
    if vecp(cfg) {
        cfg[0]
    } else {
        cfg
    }
}

/// Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join).
pub fn xa_be_x64_peep_record_edge_ex(tgt: Val, copy_m: Val, slot_m: Val, const_m: Val, back_m: Val, edge_cm: Val) -> Val {
    let bm = xa_be_x64_peep_cfg_bm(back_m);
    if (bm.is_none() || (!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || bm.contains_key(tgt)) {
        edge_cm
    } else {
        let prev = edge_cm.get(tgt);
        if prev.is_none() {
            map_put(edge_cm, tgt, vec![copy_m, slot_m, const_m])
        } else if (head(prev).is_none() && head(tail(prev)).is_none() && (nth(2, prev)).is_none()) {
            edge_cm
        } else {
            map_put(edge_cm, tgt, vec![
                xa_be_x64_peep_al_isect(head(prev), copy_m, None),
                xa_be_x64_peep_al_isect(head(tail(prev)), slot_m, None),
                xa_be_x64_peep_al_isect(nth(2, prev), const_m, None)
            ])
        }
    }
}

/// Backwards-compatible forward-edge recorder carrying `copy-m` only.
pub fn xa_be_x64_peep_record_edge(tgt: Val, copy_m: Val, back_m: Val, edge_cm: Val) -> Val {
    xa_be_x64_peep_record_edge_ex(tgt, copy_m, None, None, back_m, edge_cm)
}

/// Return true if key `r` is bound in constant-reg alist `al`.
pub fn xa_be_x64_peep_al_has_const_p(r: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == r) {
        true
    } else {
        xa_be_x64_peep_al_has_const_p(r, tail(al))
    }
}

/// Tail-recursively filter constant-reg binding `r` from `const-m`.
pub fn xa_be_x64_peep_al_del_const_loop(r: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_al_del_const_loop(r, tail(al), (if (head(p) == r) { acc } else { cons(p, acc) }))
    }
}

/// Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1.
// local
fn xa_be_x64_peep_find_const_reg(imm: Val, const_m: Val, forbid: Val) -> Val {
    if const_m.is_none() {
        -1
    } else if al_truthy(&({
        let r = head(head(const_m));
        (
            (r >= 0) &&
            ((!(r == 4)) && ((!(r == 5)) && ((!(r == forbid)) && (tail(head(const_m)) == imm))))
        )
    })) {
        head(head(const_m))
    } else {
        xa_be_x64_peep_find_const_reg(imm, tail(const_m), forbid)
    }
}

/// Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable.
// local
fn xa_be_x64_peep_swap_cc(cc: Val) -> Val {
    if (cc == "e") {
        "e"
    } else if (cc == "ne") {
        "ne"
    } else if (cc == "l") {
        "g"
    } else if (cc == "g") {
        "l"
    } else if (cc == "le") {
        "ge"
    } else if (cc == "ge") {
        "le"
    } else if (cc == "b") {
        "a"
    } else if (cc == "a") {
        "b"
    } else if (cc == "be") {
        "ae"
    } else if (cc == "ae") {
        "be"
    } else {
        None
    }
}

/// Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil.
// local
fn xa_be_x64_peep_try_swap_cmp(a: Val, b: Val, r1: Val, ref_m: Val, last_flags: Val) -> Val {
    if (!((!last_flags.is_none()) &&
        al_eq(head(last_flags), sym("cmp-rr")) &&
        (nth(1, last_flags) == b) &&
        (nth(2, last_flags) == a) &&
        pairp(r1))) {
        None
    } else {
        let nx = head(r1);
        let nop = head(nx);
        let scc = if ((nop == 140) || (nop == 5) || (nop == 6)) {
            xa_be_x64_peep_swap_cc(nth(1, nx))
        } else {
            None
        };
        if scc.is_none() {
            None
        } else if ((nop == 140) && al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)))) {
            cons(vec![140, scc, nth(2, nx)], tail(r1))
        } else if (((nop == 5) || (nop == 6)) &&
            al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8))) &&
            tail(ref_m).contains_key(nth(2, nx))) {
            cons(vec![nop, scc, nth(2, nx)], tail(r1))
        } else {
            None
        }
    }
}

/// Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent).
pub fn xa_be_x64_peep_al_del_const(r: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_const_p(r, al)))))) {
        al
    } else {
        xa_be_x64_peep_al_del_const_loop(r, al, acc)
    }
}

/// Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`.
pub fn xa_be_x64_peep_rt_sv_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (lbl.len() >= 6) {
            if (al_at(lbl, 0) == 114) {
                if (al_at(lbl, 1) == 116) {
                    if (al_at(lbl, 2) == 95) {
                        {
                            match al_at(lbl, 3) {
                                97 => {
                                    ((lbl == "rt_add2") || (lbl == "rt_add2_fold"))
                                }
                                98 => {
                                    (
                                        (lbl == "rt_b_vec_ref") ||
                                        (
                                            (lbl == "rt_b_at") ||
                                            (
                                                (lbl == "rt_b_cons") ||
                                                (
                                                    (lbl == "rt_b_equal") ||
                                                    (
                                                        (lbl == "rt_b_bytes_skip_ws") ||
                                                        (
                                                            (lbl == "rt_b_bytes_find_html_special") ||
                                                            (
                                                                (lbl == "rt_b_bytes_scan_atom") ||
                                                                (
                                                                    (lbl == "rt_b_bytes_find_byte") ||
                                                                    (
                                                                        (lbl == "rt_b_map_get") ||
                                                                        (
                                                                            (lbl == "rt_b_map_put") ||
                                                                            (
                                                                                (lbl == "rt_b_map_get_id_sub") ||
                                                                                (
                                                                                    (lbl == "rt_b_map_get_sym_raw") ||
                                                                                    (
                                                                                        (lbl == "rt_b_map_has_sym_raw") ||
                                                                                        ((lbl == "rt_b_map_get_str_sub") || ((lbl == "rt_b_reverse") || (lbl == "rt_b_substring")))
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
                                99 => {
                                    (lbl == "rt_cmp")
                                }
                                100 => {
                                    (lbl == "rt_div2")
                                }
                                101 => {
                                    (lbl == "rt_equal_bool")
                                }
                                102 => {
                                    (lbl == "rt_fbip_reverse")
                                }
                                109 => {
                                    ((lbl == "rt_mul2") || ((lbl == "rt_mod2") || (lbl == "rt_mul2_fold")))
                                }
                                110 => {
                                    (lbl == "rt_neg")
                                }
                                115 => {
                                    (
                                        (lbl == "rt_sub2") ||
                                        (
                                            (lbl == "rt_str_append2") ||
                                            ((lbl == "rt_sub2_fold") || ((lbl == "rt_str_range_to_sym") || (lbl == "rt_str_range_to_str")))
                                        )
                                    )
                                }
                                _ => {
                                    None
                                }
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
}

/// Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load.
pub fn xa_be_x64_peep_fold_leasib_load(ins: Val, ins1: Val) -> Val {
    let r = nth(1, ins);
    let base = nth(2, ins);
    let idx = nth(3, ins);
    let sc = nth(4, ins);
    let op1 = head(ins1);
    let sop = (if ((op1 == 2) && (sc == 3)) { 44 } else { (if ((op1 == 2) && (sc == 0)) { 187 } else { (if ((op1 == 135) && (sc == 2)) { 42 } else { (if ((op1 == 135) && (sc == 0)) { 247 } else { (if ((op1 == 261) && (sc == 2)) { 120 } else { (if ((op1 == 245) && (sc == 0)) { 246 } else { (if ((op1 == 38) && (sc == 0)) { 40 } else { 0 }) }) }) }) }) }) });
    if ((!(sop == 0)) &&
        (nth(1, ins1) == r) &&
        (nth(2, ins1) == r) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(base, idx)))) {
        let sum_2 = (nth(5, ins) + nth(3, ins1));
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!(((base == 5) || (idx == 5)) && (sum_2 < 0)))) {
            if (sum_2 == 0) {
                vec![sop, r, base, idx]
            } else {
                vec![sop, r, base, idx, sum_2]
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
/// precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
/// rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
// local
fn xa_be_x64_peep_pred_copy_p(d: i64, s: i64, xs: Val, copy_m: Val, back_m: Val) -> Val {
    if (xs.is_none() || (!vecp(back_m)) || (back_m.len() <= 1)) {
        None
    } else if al_truthy(&({
        let op = head(head(xs));
        ((op == 51) || (op == 191))
    })) {
        xa_be_x64_peep_pred_copy_p(d, s, tail(xs), copy_m, back_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let pm = back_m[1];
        if (!pm.is_none()) {
            if ((op == 7) || (op == 8) || (op == 0)) {
                {
                    let fact = pm.get(head(tail(ins)));
                    if pairp(fact) {
                        if al_eq(head(fact), sym("copy")) {
                            {
                                let fd = head(tail(fact));
                                let fs = tail(tail(fact));
                                (
                                    ((fd == d) && ((fs == s) || (xa_be_x64_peep_copy_root(fs, copy_m, 4) == s))) ||
                                    ((op == 0) && ((fs == d) && ((fd == s) || (xa_be_x64_peep_copy_root(fd, copy_m, 4) == s))))
                                )
                            }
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
    }
}

/// Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
/// overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
// local
fn xa_be_x64_peep_feeds_fx_guard_p(d: i64, xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 25) && ((nth(1, ins) == d) || (nth(2, ins) == d))) {
            true
        } else if (((op == 13) || (op == 31)) && (nth(1, ins) == d) && (nth(2, ins) == 7)) {
            true
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 75) ||
            (op == 186)) {
            None
        } else if al_truthy(&(xa_be_x64_peep_overwrites_gpr_p(ins, d))) {
            None
        } else {
            xa_be_x64_peep_feeds_fx_guard_p(d, tail(xs), al_wrap((fuel - 1)))
        }
    }
}

/// Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
/// exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
/// elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
/// True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
/// AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
/// after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
// local
fn xa_be_x64_peep_slot_multi_load_p(xs: Val, off: Val, cnt: Val) -> Val {
    if (cnt >= 2) {
        true
    } else if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if ((op == 2) && (nth(2, x) == 5) && (nth(3, x) == off)) {
            xa_be_x64_peep_slot_multi_load_p(tail(xs), off, al_wrap((cnt + 1)))
        } else {
            xa_be_x64_peep_slot_multi_load_p(tail(xs), off, cnt)
        }
    }
}

// local
fn xa_be_x64_peep_stk_r11_p(xs: Val, steps: Val, rem: Val, off: Val) -> Val {
    if (xs.is_none() || (steps <= 0)) {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if (op == 50) {
            xa_be_x64_peep_stk_r11_p(tail(xs), steps, rem, off)
        } else if (((op == 2) || (op == 38) || (op == 135)) &&
            (nth(1, x) == 11) &&
            (nth(2, x) == 5) &&
            numberp(nth(3, x)) &&
            (nth(3, x) >= 16)) {
            xa_be_x64_peep_slot_multi_load_p(rem, off, 0)
        } else if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
            None
        } else {
            xa_be_x64_peep_stk_r11_p(tail(xs), al_wrap((steps - 1)), rem, off)
        }
    }
}

pub fn xa_be_x64_peep_run_ex(xs: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins0 = head(xs);
        let ins = xa_be_x64_peep_subst_ins(ins0, copy_m);
        let r1 = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                xa_be_x64_peep_arm_0(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            }
            51 | 191 => {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
            1 => {
                xa_be_x64_peep_arm_1(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            }
            2 => {
                xa_be_x64_peep_arm_2(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            }
            _ => {
                xa_be_x64_peep_run_ex_tail(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            }
        }
    }
}

/// Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC.
pub fn xa_be_x64_peep_run_ex_tail(ins: Val, op: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    match op {
        3 => {
            let base = head(tail(ins));
            let off = nth(2, ins);
            let r = nth(3, ins);
            if (!(base == 5)) {
                let rc = (if const_m.is_none() { None } else { xa_be_x64_peep_al_get(r, const_m) });
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
                if (numberp(rc) && al_truthy(&(xa_be_x64_i32_fits(rc)))) {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(vec![142, base, off, rc], acc))
                } else {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
                }
            } else if ((off < 0) && (off >= safe_slot_min)) {
                let cached = (if slot_m.is_none() { None } else { xa_be_x64_peep_al_get(off, slot_m) });
                if ((!cached.is_none()) && (cached == r)) {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
                } else {
                    let sm0 = (if slot_m.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(off, 8, slot_m, None) });
                    let sm1 = if ((r == 5) || ((r == 11) && al_truthy(&(xa_be_x64_peep_stk_r11_p(acc, 6, r1, off))))) {
                        sm0
                    } else {
                        cons(cons(off, r), sm0)
                    };
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, sm1, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
                }
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        4 => {
            let r = head(tail(ins));
            let imm = nth(2, ins);
            let cur_k = (if const_m.is_none() { None } else { xa_be_x64_peep_al_get(r, const_m) });
            let cmov_k = if ((r == 11) &&
                    pairp(r1) &&
                    (head(head(r1)) == 76) &&
                    (nth(3, head(r1)) == 11) &&
                    (!const_m.is_none())) {
                {
                    let kr = xa_be_x64_peep_find_const_reg(imm, const_m, 11);
                    if ((kr >= 0) &&
                        (!(kr == nth(2, head(r1)))) &&
                        al_truthy(&(xa_be_x64_peep_dead_after_p(11, tail(r1), 8)))) {
                        kr
                    } else {
                        -1
                    }
                }
            } else {
                -1
            };
            if ((!cur_k.is_none()) && (cur_k == imm)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else if (cmov_k >= 0) {
                let cins = head(r1);
                xa_be_x64_peep_run_ex(cons(vec![76, nth(1, cins), nth(2, cins), cmov_k], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(r, copy_m, None) });
                let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(r, and_m, None) });
                let sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m);
                let km0 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(r, const_m, None) });
                let km1 = (if ((r == 4) || (r == 5)) { km0 } else { cons(cons(r, imm), km0) });
                if ((imm == 0) && al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8)))) {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, cons(sym("logic"), r), back_m, edge_cm, cons(vec![163, r, r], acc))
                } else {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, xa_be_x64_peep_flags_on_def(last_flags, r), back_m, edge_cm, cons(ins, acc))
                }
            }
        }
        5 => {
            xa_be_x64_peep_arm_5(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        6 => {
            let ecm1 = xa_be_x64_peep_record_edge_ex(nth(2, ins), copy_m, slot_m, const_m, back_m, edge_cm);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, ecm1, cons(ins, acc))
        }
        7 => {
            if al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, head(tail(ins))))) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else if (pairp(acc) &&
                (head(head(acc)) == 5) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(head(tail(ins))))) &&
                al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, nth(2, head(acc)))))) {
                let inv = vec![5, xa_be_x64_invert_cc(nth(1, head(acc))), head(tail(ins))];
                let ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm);
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(inv, tail(acc)))
            } else {
                let ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm);
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(ins, acc))
            }
        }
        8 => {
            let ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(ins, acc))
        }
        10 => {
            let r = head(tail(ins));
            let imm = nth(2, ins);
            if ((!last_flags.is_none()) &&
                al_eq(head(last_flags), sym("cmp-ri")) &&
                (nth(1, last_flags) == r) &&
                (nth(2, last_flags) == imm)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, vec![sym("cmp-ri"), r, imm], back_m, edge_cm, cons(ins, acc))
            }
        }
        13 => {
            let r = head(tail(ins));
            let imm = nth(2, ins);
            if ((!last_flags.is_none()) &&
                al_eq(head(last_flags), sym("test-ri")) &&
                (nth(1, last_flags) == r) &&
                (nth(2, last_flags) == imm)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, vec![sym("test-ri"), r, imm], back_m, edge_cm, cons(ins, acc))
            }
        }
        22 => {
            let a = head(tail(ins));
            let b = nth(2, ins);
            let bc = (if const_m.is_none() { None } else { xa_be_x64_peep_al_get(b, const_m) });
            let sw = if (numberp(bc) && al_truthy(&(xa_be_x64_i32_fits(bc)))) {
                None
            } else {
                xa_be_x64_peep_try_swap_cmp(a, b, r1, ref_m, last_flags)
            };
            if (numberp(bc) && al_truthy(&(xa_be_x64_i32_fits(bc)))) {
                xa_be_x64_peep_run_ex(cons(vec![10, a, bc], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else if ((!last_flags.is_none()) &&
                al_eq(head(last_flags), sym("cmp-rr")) &&
                (nth(1, last_flags) == a) &&
                (nth(2, last_flags) == b)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else if (!sw.is_none()) {
                xa_be_x64_peep_run_ex(cons(head(sw), tail(sw)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, vec![sym("cmp-rr"), a, b], back_m, edge_cm, cons(ins, acc))
            }
        }
        28 => {
            let a = head(tail(ins));
            let b = nth(2, ins);
            if ((!last_flags.is_none()) &&
                (a == b) &&
                al_eq(head(last_flags), sym("logic")) &&
                (tail(last_flags) == a)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else if ((!last_flags.is_none()) &&
                al_eq(head(last_flags), sym("test-rr")) &&
                (((nth(1, last_flags) == a) && (nth(2, last_flags) == b)) ||
                    ((nth(1, last_flags) == b) && (nth(2, last_flags) == a)))) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, vec![sym("test-rr"), a, b], back_m, edge_cm, cons(ins, acc))
            }
        }
        15 => {
            let r = head(tail(ins));
            let lbl = nth(2, ins);
            let fold = (
                pairp(r1) &&
                (
                    (head(head(r1)) == 2) &&
                    ((nth(1, head(r1)) == r) && ((nth(2, head(r1)) == r) && (nth(3, head(r1)) == 0)))
                )
            );
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(r, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(r, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(r, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
            xa_be_x64_peep_run_ex((if al_truthy(&(fold)) { tail(r1) } else { r1 }), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons((if al_truthy(&(fold)) { vec![16, r, lbl] } else { ins }), acc))
        }
        14 => {
            xa_be_x64_peep_arm_14(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        148 => {
            let fls = (if pairp(r1) { xa_be_x64_peep_fold_leasib_load(ins, head(r1)) } else { None });
            let d = (if fls.is_none() { head(tail(ins)) } else { nth(1, fls) });
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = if (fls.is_none() && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
                None
            } else {
                xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
            };
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
            xa_be_x64_peep_run_ex((if fls.is_none() { r1 } else { tail(r1) }), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons((if fls.is_none() { ins } else { fls }), acc))
        }
        145 => {
            xa_be_x64_peep_arm_145(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        _ => {
            xa_be_x64_peep_run_ex_tail_b(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
    }
}

/// Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
/// (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
pub fn xa_be_x64_fold_trunc_imm(v: Val, wty: Val) -> Val {
    if (wty == "i8") {
        let b = al_mod(v, 256);
        let u = (if (b < 0) { (b + 256) } else { b });
        if (u >= 128) {
            (u - 256)
        } else {
            u
        }
    } else if (wty == "i16") {
        let b = al_mod(v, 65536);
        let u = (if (b < 0) { (b + 65536) } else { b });
        if (u >= 32768) {
            (u - 65536)
        } else {
            u
        }
    } else if (wty == "i32") {
        let b = al_mod(v, 4294967296);
        let u = (if (b < 0) { (b + 4294967296) } else { b });
        if (u >= 2147483648) {
            (u - 4294967296)
        } else {
            u
        }
    } else {
        v
    }
}

/// True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits.
// local
fn xa_be_x64_peep_narrow_store_p(op: Val, w: Val) -> Val {
    (((op == 39) && (w >= 8)) || (((op == 144) && (w >= 16)) || ((op == 136) && (w >= 32))))
}

/// True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg.
// local
fn xa_be_x64_peep_dead_at_ret_p(d: Val) -> Val {
    (
        (!(d == 0)) &&
        (
            (!(d == 1)) &&
            (
                (!(d == 2)) &&
                (
                    (!(d == 8)) &&
                    (
                        (!(d == 3)) &&
                        (
                            (!(d == 4)) &&
                            ((!(d == 5)) && ((!(d == 12)) && ((!(d == 13)) && ((!(d == 14)) && (!(d == 15))))))
                        )
                    )
                )
            )
        )
    )
}

/// True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`.
// local
fn xa_be_x64_peep_dead_after_p(d: Val, xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 21) {
            xa_be_x64_peep_dead_at_ret_p(d)
        } else if (op == 4) {
            if (head(tail(ins)) == d) {
                true
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if (((op == 27) || (op == 163)) && (head(tail(ins)) == nth(2, ins))) {
            if (head(tail(ins)) == d) {
                true
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 1) ||
            (op == 2) ||
            (op == 14) ||
            (op == 38) ||
            (op == 135) ||
            (op == 143) ||
            (op == 245) ||
            (op == 261)) {
            if ((head(tail(ins)) == d) && (!(nth(2, ins) == d))) {
                true
            } else if (nth(2, ins) == d) {
                None
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 40) ||
            (op == 42) ||
            (op == 44) ||
            (op == 148) ||
            (op == 187) ||
            (op == 246) ||
            (op == 247)) {
            if ((head(tail(ins)) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d))) {
                true
            } else if ((nth(2, ins) == d) || (nth(3, ins) == d)) {
                None
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 10) ||
            (op == 11) ||
            (op == 12) ||
            (op == 13) ||
            (op == 31) ||
            (op == 32) ||
            (op == 33) ||
            (op == 34) ||
            (op == 35) ||
            (op == 36)) {
            if ((head(tail(ins)) == d) || (!(numberp(nth(2, ins))))) {
                None
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 39) || (op == 136) || (op == 144) || (op == 3)) {
            if ((head(tail(ins)) == d) || (nth(3, ins) == d)) {
                None
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else if (op == 150) {
            xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        } else if (op == 142) {
            if (head(tail(ins)) == d) {
                None
            } else {
                xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
            }
        } else {
            None
        }
    }
}

/// Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
/// substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
/// Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
// local
fn xa_be_x64_peep_tzcnt_coal(d: Val, s: Val, r: Val, rest: Val, fuel: i64, acc: Val) -> Val {
    if (rest.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if ((op == 21) && al_truthy(&(xa_be_x64_peep_dead_at_ret_p(d)))) {
            xa_rev_prepend(cons(ins, acc), tail(rest))
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 59) ||
            (op == 60)) {
            None
        } else if ((op == 4) && (!(head(tail(ins)) == r))) {
            if (head(tail(ins)) == d) {
                xa_rev_prepend(acc, rest)
            } else {
                xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
            }
        } else if (((op == 57) || (op == 58) || (op == 67)) &&
            (!(d == 1)) &&
            (!(r == 1)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
        } else if (((op == 34) || (op == 35) || (op == 36) || (op == 11) || (op == 12)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
        } else if ((op == 1) && (!(head(tail(ins)) == r)) && (!(head(tail(ins)) == d))) {
            let s2 = (if (nth(2, ins) == d) { r } else { nth(2, ins) });
            xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(vec![1, head(tail(ins)), s2], acc))
        } else if (((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            let s2 = (if (nth(2, ins) == d) { r } else { nth(2, ins) });
            xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(vec![op, head(tail(ins)), s2], acc))
        } else if (((op == 188) || (op == 45)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
            let sv = (if (nth(3, ins) == d) { r } else { nth(3, ins) });
            let nins = if pairp(tail(tail(tail(tail(ins))))) {
                vec![op, nth(1, ins), nth(2, ins), sv, nth(4, ins)]
            } else {
                vec![op, nth(1, ins), nth(2, ins), sv]
            };
            xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(nins, acc))
        } else if ((op == 148) && (!(head(tail(ins)) == r)) && (!(head(tail(ins)) == d))) {
            let b = (if (nth(2, ins) == d) { r } else { nth(2, ins) });
            let ix = (if (nth(3, ins) == d) { r } else { nth(3, ins) });
            if (ix == 4) {
                None
            } else {
                xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(vec![148, head(tail(ins)), b, ix, nth(4, ins), nth(5, ins)], acc))
            }
        } else {
            None
        }
    }
}

/// `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly.
pub fn xa_be_x64_peep_arm_145(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let w = head(tail(ins));
    let d = nth(2, ins);
    let s = nth(3, ins);
    let sk = xa_be_x64_peep_145_skip(w, d, s, r1, acc, ref_m);
    if (!sk.is_none()) {
        xa_be_x64_peep_run_ex((if al_eq(sk, sym("drop2")) { tail(r1) } else { r1 }), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if (pairp(r1) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        al_truthy(&(xa_be_x64_peep_narrow_store_p(head(head(r1)), w))) &&
        (nth(3, head(r1)) == d) &&
        (!(nth(1, head(r1)) == d))) {
        let st_ins = head(r1);
        let nst = vec![head(st_ins), nth(1, st_ins), nth(2, st_ins), s];
        if al_truthy(&(xa_be_x64_peep_dead_after_p(d, tail(r1), 4))) {
            xa_be_x64_peep_run_ex(cons(nst, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        } else {
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
            xa_be_x64_peep_run_ex(cons(nst, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
        }
    } else {
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    }
}

/// `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes.
pub fn xa_be_x64_peep_arm_189(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let d = head(tail(ins));
    let s = nth(2, ins);
    let coal = if (pairp(r1) &&
            (head(head(r1)) == 1) &&
            (nth(2, head(r1)) == d) &&
            al_truthy(&({
                let r = head(tail(head(r1)));
                ((!(r == d)) && ((!(r == 4)) && (!(r == 5))))
            }))) {
        xa_be_x64_peep_tzcnt_coal(d, s, head(tail(head(r1))), tail(r1), 12, None)
    } else {
        None
    };
    if (!coal.is_none()) {
        let r = head(tail(head(r1)));
        let acc0 = if ((!(d == s)) &&
                pairp(acc) &&
                (head(head(acc)) == 163) &&
                (head(tail(head(acc))) == d) &&
                (nth(2, head(acc)) == d)) {
            tail(acc)
        } else {
            acc
        };
        let acc1 = (if (r == s) { acc0 } else { cons(vec![163, r, r], acc0) });
        let cm1 = if copy_m.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_copy(r, xa_be_x64_peep_al_del_copy(d, copy_m, None), None)
        };
        let am1 = if and_m.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_and(r, xa_be_x64_peep_al_del_and(d, and_m, None), None)
        };
        let sm1 = if slot_m.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_slot_reg(r, xa_be_x64_peep_al_del_slot_reg(d, slot_m, None), None)
        };
        let km1 = if const_m.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_const(r, xa_be_x64_peep_al_del_const(d, const_m, None), None)
        };
        xa_be_x64_peep_run_ex(coal, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(vec![189, r, s], acc1))
    } else {
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = (if slot_m.is_none() { None } else { xa_be_x64_peep_al_del_slot_reg(d, slot_m, None) });
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
    }
}

/// Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
/// stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
/// when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
// local
fn xa_be_x64_peep_fold_shl_leasib(ins: Val, r1: Val, ref_m: Val) -> Val {
    let d = head(tail(ins));
    let k = nth(2, ins);
    if (r1.is_none() || (!numberp(k)) || (k < 1) || (k > 3) || (d == 4) || (d == 5)) {
        None
    } else {
        let ins1 = head(r1);
        let op1 = head(ins1);
        if ((op1 == 148) && (nth(4, ins1) == 0)) {
            let dst = nth(1, ins1);
            let b = nth(2, ins1);
            let i = nth(3, ins1);
            let disp = nth(5, ins1);
            let other = (if ((i == d) && (!(b == d))) { b } else { (if ((b == d) && (!(i == d))) { i } else { -1 }) });
            let r2 = tail(r1);
            if ((other >= 0) &&
                (!((other == 5) && (disp < 0))) &&
                ((dst == d) || al_truthy(&(xa_be_x64_peep_dead_after_p(d, r2, 8)))) &&
                al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r2, tail(ref_m), 16)))) {
                cons(vec![vec![148, dst, other, d, k, disp]], r2)
            } else {
                None
            }
        } else if (pairp(tail(r1)) &&
            (((op1 == 11) && (head(tail(ins1)) == d)) ||
                ((op1 == 14) && (nth(2, ins1) == d) && (!(head(tail(ins1)) == 4)) && (!(head(tail(ins1)) == 5))))) {
            let treg = head(tail(ins1));
            let imm = (if (op1 == 11) { nth(2, ins1) } else { nth(3, ins1) });
            let m1 = head(tail(r1));
            let skip_ld = (
                (head(m1) == 2) &&
                (
                    (nth(2, m1) == 5) &&
                    (
                        (!(head(tail(m1)) == d)) &&
                        ((!(head(tail(m1)) == treg)) && (pairp(tail(tail(r1))) && (head(head(tail(tail(r1)))) == 148)))
                    )
                )
            );
            let ins2 = (if al_truthy(&(skip_ld)) { head(tail(tail(r1))) } else { m1 });
            let r3 = (if al_truthy(&(skip_ld)) { tail(tail(tail(r1))) } else { tail(tail(r1)) });
            if (!((head(ins2) == 148) && (nth(4, ins2) == 0))) {
                None
            } else {
                let dst = nth(1, ins2);
                let b = nth(2, ins2);
                let i = nth(3, ins2);
                let sum_2 = (imm + nth(5, ins2));
                let other = (if ((i == treg) && (!(b == treg)) && (!(b == d))) { b } else { (if ((b == treg) && (!(i == treg)) && (!(i == d))) { i } else { -1 }) });
                if ((other >= 0) &&
                    al_truthy(&(xa_be_x64_i32_fits(sum_2))) &&
                    (!((other == 5) && (sum_2 < 0))) &&
                    ((!al_truthy(&(skip_ld))) || ((!(head(tail(m1)) == other)) && (!(head(tail(m1)) == dst)))) &&
                    ((dst == d) || al_truthy(&(xa_be_x64_peep_dead_after_p(d, r3, 8)))) &&
                    ((treg == d) || (dst == treg) || al_truthy(&(xa_be_x64_peep_dead_after_p(treg, r3, 8)))) &&
                    al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r3, tail(ref_m), 16)))) {
                    cons(
                        if al_truthy(&(skip_ld)) {
                            vec![m1, vec![148, dst, other, d, k, sum_2]]
                        } else {
                            vec![vec![148, dst, other, d, k, sum_2]]
                        },
                        r3
                    )
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
/// store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
// local
fn xa_be_x64_peep_u16_store_dead_mask_p(d: Val, xs: Val, ref_m: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 144) || (op == 39)) && (nth(3, ins) == d) && (!(nth(1, ins) == d))) {
            if al_truthy(&(xa_be_x64_peep_dead_after_p(d, tail(xs), 10))) {
                xa_be_x64_peep_flags_dead_next_p(tail(xs), tail(ref_m), 32)
            } else {
                None
            }
        } else if (((op == 14) || (op == 148)) &&
            (!(nth(1, ins) == d)) &&
            (!(nth(2, ins) == d)) &&
            ((op == 14) || (!(nth(3, ins) == d)))) {
            xa_be_x64_peep_u16_store_dead_mask_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`.
// local
fn xa_be_x64_peep_arm_24(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let d = head(tail(ins));
    let s = nth(2, ins);
    let a = if (copy_m.is_none() || (d == 4) || (d == 5)) {
        d
    } else {
        xa_be_x64_peep_copy_root(d, copy_m, 4)
    };
    let lf1 = if ((!(a == d)) && (!(a == 4)) && (!(a == 5)) && (!(s == d))) {
        vec![sym("cmp-rr"), a, s]
    } else {
        None
    };
    let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
    let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
    let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
}

/// `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store.
// local
fn xa_be_x64_peep_arm_143(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let d = head(tail(ins));
    let drop_mask = if (!(d == 4)) {
        if (!(d == 5)) {
            if pairp(r1) {
                if (head(head(r1)) == 31) {
                    if (head(tail(head(r1))) == d) {
                        if (nth(2, head(r1)) == 65535) {
                            xa_be_x64_peep_u16_store_dead_mask_p(d, tail(r1), ref_m, 3)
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
    };
    let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
    let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
    let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
    let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
    xa_be_x64_peep_run_ex((if al_truthy(&(drop_mask)) { tail(r1) } else { r1 }), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
}

/// `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`.
// local
fn xa_be_x64_peep_arm_34(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let fl = xa_be_x64_peep_fold_shl_leasib(ins, r1, ref_m);
    if (!fl.is_none()) {
        xa_be_x64_peep_run_ex(xa_append_fast(head(fl), tail(fl)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else {
        let d = head(tail(ins));
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
    }
}

/// Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms.
pub fn xa_be_x64_peep_run_ex_tail_b(ins: Val, op: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    match op {
        76 => {
            let d = nth(2, ins);
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
        }
        140 => {
            let d = nth(2, ins);
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let lf0 = xa_be_x64_peep_flags_on_def(last_flags, d);
            if (pairp(r1) && (head(head(r1)) == 141) && (nth(1, head(r1)) == d) && (!(d == 4)) && (!(d == 5))) {
                xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, vec![sym("setcc"), lf0, d, head(tail(ins))], back_m, edge_cm, cons(head(r1), cons(ins, acc)))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf0, back_m, edge_cm, cons(ins, acc))
            }
        }
        150 => {
            let off = head(tail(ins));
            let imm = nth(2, ins);
            if ((off == 224) && (imm == 0)) {
                if (!((xa_be_x64_peep_al_get(-1, const_m)).is_none())) {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
                } else {
                    xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, cons(cons(-1, true), const_m), last_flags, back_m, edge_cm, cons(ins, acc))
                }
            } else if ((off >= 217) && (off <= 231)) {
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        71 => {
            let off = head(tail(ins));
            let r = nth(2, ins);
            if ((off == 216) &&
                (r == 11) &&
                (!const_m.is_none()) &&
                (!(pairp(acc) && (head(head(acc)) == 4) && (head(tail(head(acc))) == 11))) &&
                al_truthy(&({
                    let kv = xa_be_x64_peep_al_get(11, const_m);
                    (numberp(kv) && ((!f64p(kv)) && ((kv >= 2) && (kv <= 8))))
                }))) {
                let kv = xa_be_x64_peep_al_get(11, const_m);
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(vec![150, 216, kv], acc))
            } else if ((off == 224) && (!const_m.is_none()) && (xa_be_x64_peep_al_get(r, const_m) == 0)) {
                let km1 = if (!((xa_be_x64_peep_al_get(-1, const_m)).is_none())) {
                    const_m
                } else {
                    cons(cons(-1, true), const_m)
                };
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else if ((off >= 217) && (off <= 231)) {
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        17 => {
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(11, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(11, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(11, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(11, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, 11);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
        }
        79 | 94 | 95 | 97 | 114 | 168 | 196 | 197 | 210 => {
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
        }
        41 | 43 | 45 | 188 | 211 | 248 => {
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
            if ((head(tail(ins)) == 5) || (nth(2, ins) == 5)) {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        142 => {
            let base = head(tail(ins));
            let off = nth(2, ins);
            if (!(base == 5)) {
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else if ((off < 0) && (off >= safe_slot_min)) {
                let sm1 = (if slot_m.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(off, 8, slot_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, sm1, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        39 | 136 | 144 | 96 | 98 | 115 => {
            if (!(head(tail(ins)) == 5)) {
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(-1, const_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
            } else {
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
            }
        }
        25 | 26 | 27 | 31 | 32 | 33 => {
            let d = head(tail(ins));
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let zself = ((op == 27) && (d == nth(2, ins)));
            let km0 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let km1 = (if (al_truthy(&(zself)) && (!(d == 4)) && (!(d == 5))) { cons(cons(d, 0), km0) } else { km0 });
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, (if al_truthy(&(xa_peep_nop_p(ins))) { None } else { cons(sym("logic"), d) }), back_m, edge_cm, cons((if al_truthy(&(zself)) { vec![163, d, d] } else { ins }), acc))
        }
        11 | 12 => {
            xa_be_x64_peep_arm_11_12(
                ins,
                op,
                r1,
                ref_m,
                safe_slot_min,
                has_jtbl_p,
                copy_m,
                and_m,
                slot_m,
                const_m,
                last_flags,
                back_m,
                edge_cm,
                acc
            )
        }
        143 => {
            xa_be_x64_peep_arm_143(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        16 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 56 | 70 | 80 | 84 | 93 | 120 | 132 | 135 | 141 | 261 => {
            let d = head(tail(ins));
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
        }
        77 => {
            let d = head(tail(ins));
            let s = nth(2, ins);
            let imm = nth(3, ins);
            let sc = if ((!(d == 4)) &&
                    (!(d == 5)) &&
                    (!(s == 4)) &&
                    (!(s == 5)) &&
                    (!((s & 7) == 4)) &&
                    al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8)))) {
                xa_be_x64_mul_lea_sc(imm)
            } else {
                0
            };
            if (sc > 0) {
                xa_be_x64_peep_run_ex(cons(vec![148, d, s, s, sc, 0], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            } else {
                let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
                let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
                let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
                let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
                xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
            }
        }
        189 => {
            xa_be_x64_peep_arm_189(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        34 => {
            xa_be_x64_peep_arm_34(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
        24 => {
            xa_be_x64_peep_arm_24(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, back_m, edge_cm, acc)
        }
        23 | 29 | 30 | 35 | 36 | 37 | 57 | 58 | 61 | 62 | 67 | 69 | 78 | 137 | 183 | 138 | 207 | 139 | 163 => {
            let d = head(tail(ins));
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km0 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            let km1 = if ((op == 163) && (d == nth(2, ins)) && (!(d == 4)) && (!(d == 5))) {
                cons(cons(d, 0), km0)
            } else {
                km0
            };
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
        }
        9 => {
            let tgt = head(tail(ins));
            let sv_hit = al_or(
                xa_be_x64_peep_rt_sv_p(tgt),
                || if vecp(back_m) {
                    if (back_m.len() > 3) {
                        {
                            let svm = back_m[3];
                            ((!svm.is_none()) && svm.contains_key(tgt))
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            );
            let km1 = (if al_truthy(&(sv_hit)) { vec![cons(-1, true)] } else { None });
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, km1, None, back_m, edge_cm, cons(ins, acc))
        }
        _ => {
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, edge_cm, cons(ins, acc))
        }
    }
}

/// `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records.
pub fn xa_be_x64_peep_arm_0(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let lbl = head(tail(ins));
    let fall_p = if pairp(acc) {
        {
            let pop = head(head(acc));
            (!((pop == 7) || (pop == 8) || (pop == 21) || (pop == 60)))
        }
    } else {
        None
    };
    let acc1 = xa_be_x64_peep_trim_acc_lbl(acc, lbl);
    let bm = xa_be_x64_peep_cfg_bm(back_m);
    if ((!al_truthy(&(has_jtbl_p))) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) &&
        (!head(ref_m).contains_key(lbl))) {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc1))
    } else if ((!bm.is_none()) &&
        (!bm.contains_key(lbl)) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) &&
        edge_cm.contains_key(lbl)) {
        let ec = edge_cm.get(lbl);
        let ec_cm = nth(0, ec);
        let ec_sm = nth(1, ec);
        let ec_km = nth(2, ec);
        let cm_in = (if al_truthy(&(fall_p)) { xa_be_x64_peep_al_isect(copy_m, ec_cm, None) } else { ec_cm });
        let sm_in = (if al_truthy(&(fall_p)) { xa_be_x64_peep_al_isect(slot_m, ec_sm, None) } else { ec_sm });
        let km_in = (if al_truthy(&(fall_p)) { xa_be_x64_peep_al_isect(const_m, ec_km, None) } else { ec_km });
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm_in, None, sm_in, km_in, None, back_m, edge_cm, cons(ins, acc1))
    } else if (vecp(back_m) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) &&
        (!back_m[2].contains_key(lbl))) {
        let fact = back_m[1].get(lbl);
        if (al_truthy(&(fall_p)) && pairp(fact) && al_eq(head(fact), sym("cold-clob"))) {
            let k = xa_be_x64_peep_kill_mask(tail(fact), copy_m, slot_m);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, head(k), None, tail(k), None, None, back_m, edge_cm, cons(ins, acc1))
        } else {
            let ps = (if (pairp(fact) && al_eq(head(fact), sym("slot"))) { tail(fact) } else { None });
            let sm_in = if (pairp(ps) &&
                    (head(ps) >= safe_slot_min) &&
                    ((!al_truthy(&(fall_p))) ||
                        al_truthy(&({
                            let h = xa_be_x64_peep_al_get(head(ps), slot_m);
                            ((!h.is_none()) && (h == tail(ps)))
                        })))) {
                vec![ps]
            } else {
                None
            };
            let pc = (if (pairp(fact) && al_eq(head(fact), sym("copy"))) { tail(fact) } else { None });
            let cm_in = if (pairp(pc) &&
                    ((!al_truthy(&(fall_p))) ||
                        al_truthy(&({
                            let h1 = xa_be_x64_peep_al_get(head(pc), copy_m);
                            let h2 = xa_be_x64_peep_al_get(tail(pc), copy_m);
                            (((!h1.is_none()) && (h1 == tail(pc))) || ((!h2.is_none()) && (h2 == head(pc))))
                        })))) {
                vec![pc]
            } else {
                None
            };
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm_in, None, sm_in, None, None, back_m, edge_cm, cons(ins, acc1))
        }
    } else {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, edge_cm, cons(ins, acc1))
    }
}

/// `(1 d s)` mov-rr arm: see earlier commit for full behavior comment.
pub fn xa_be_x64_peep_arm_1(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let d = head(tail(ins));
    let s = nth(2, ins);
    let sc = (if const_m.is_none() { None } else { xa_be_x64_peep_al_get(s, const_m) });
    let fcl = if (pairp(r1) && (!(d == 4)) && (!(d == 5)) && (!(d == s))) {
        xa_be_x64_peep_fold_lea_load(vec![14, d, s, 0], head(r1))
    } else {
        None
    };
    let cs = (if fcl.is_none() { xa_be_x64_peep_try_comm_swap(d, s, r1, ref_m) } else { None });
    if (d == s) {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if (!fcl.is_none()) {
        xa_be_x64_peep_run_ex(cons(fcl, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if (!cs.is_none()) {
        xa_be_x64_peep_run_ex(cons(cs, tail(tail(r1))), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((!(d == 4)) &&
        (!(d == 5)) &&
        (!(d == 11)) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        (!(s == 11)) &&
        (!(d == s)) &&
        pairp(r1) &&
        (head(head(r1)) == 2) &&
        (head(tail(head(r1))) == 11) &&
        (nth(2, head(r1)) == 5) &&
        numberp(nth(3, head(r1))) &&
        (nth(3, head(r1)) < 0) &&
        pairp(tail(r1)) &&
        al_truthy(&({
            let i2 = head(tail(r1));
            if ((head(i2) == 23) ||
                    (head(i2) == 25) ||
                    (head(i2) == 26) ||
                    (head(i2) == 27) ||
                    (head(i2) == 37)) {
                if (head(tail(i2)) == d) {
                    (if (nth(2, i2) == 11) { xa_be_x64_peep_dead_after_p(11, tail(tail(r1)), 10) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let ld = head(r1);
        let alu = head(tail(r1));
        let r3 = tail(tail(r1));
        xa_be_x64_peep_run_ex(cons(vec![2, d, 5, nth(3, ld)], cons(vec![head(alu), d, s], r3)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((s == 11) &&
        (!(d == 4)) &&
        (!(d == 5)) &&
        (!(d == 11)) &&
        pairp(r1) &&
        (head(head(r1)) == 33) &&
        (nth(1, head(r1)) == d) &&
        pairp(tail(r1)) &&
        (head(head(tail(r1))) == 190) &&
        al_truthy(&({
            let rmw = head(tail(r1));
            if (nth(3, rmw) == d) {
                if (!(nth(1, rmw) == d)) {
                    if (!(nth(2, rmw) == d)) {
                        if (!(nth(1, rmw) == 11)) {
                            if (!(nth(2, rmw) == 11)) {
                                if al_truthy(&(xa_be_x64_peep_dead_after_p(d, tail(tail(r1)), 6))) {
                                    xa_be_x64_peep_dead_after_p(11, tail(tail(r1)), 6)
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
        }))) {
        let xor_i = head(r1);
        let rmw = head(tail(r1));
        let nxor = vec![33, 11, nth(2, xor_i)];
        let nrmw = vec![190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), nth(5, rmw)];
        xa_be_x64_peep_run_ex(cons(nxor, cons(nrmw, tail(tail(r1)))), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((!(d == 4)) &&
        (!(d == 5)) &&
        pairp(r1) &&
        al_truthy(&(xa_be_x64_peep_overwrites_gpr_p(head(r1), d)))) {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if (pairp(r1) && (head(head(r1)) == 31) && (nth(1, head(r1)) == d)) {
        let ins1 = head(r1);
        let imm = nth(2, ins1);
        let r2 = tail(r1);
        let cur_and = (if and_m.is_none() { None } else { xa_be_x64_peep_al_get(d, and_m) });
        let next_cmp_p = if (!cur_and.is_none()) {
            if (head(cur_and) == s) {
                if (tail(cur_and) == imm) {
                    if pairp(r2) {
                        {
                            let op2 = head(head(r2));
                            (
                                ((op2 == 10) && (nth(1, head(r2)) == d)) ||
                                ((op2 == 22) && ((nth(1, head(r2)) == d) || (nth(2, head(r2)) == d)))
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
            }
        } else {
            None
        };
        if al_truthy(&(next_cmp_p)) {
            xa_be_x64_peep_run_ex(r2, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        } else {
            let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let am1 = cons(
                cons(d, cons(s, imm)),
                (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) })
            );
            let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
            let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
            xa_be_x64_peep_run_ex(r2, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, cons(sym("logic"), d), back_m, edge_cm, cons(ins1, cons(ins, acc)))
        }
    } else if ((!copy_m.is_none()) &&
        al_truthy(&({
            let c1 = xa_be_x64_peep_al_get(d, copy_m);
            let c2 = xa_be_x64_peep_al_get(s, copy_m);
            (((!c1.is_none()) && (c1 == s)) || ((!c2.is_none()) && (c2 == d)))
        }))) {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((!(d == 4)) &&
        (!(d == 5)) &&
        numberp(sc) &&
        al_truthy(&(xa_be_x64_i32_fits(sc))) &&
        (!(al_truthy(&(xa_be_x64_peep_feeds_fx_guard_p(d, r1, 4))))) &&
        (!(al_truthy(&(xa_be_x64_peep_pred_copy_p(d, s, r1, copy_m, back_m)))))) {
        xa_be_x64_peep_run_ex(cons(vec![4, d, sc], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((!(d == 4)) &&
        (!(s == 4)) &&
        (!(d == 5)) &&
        (!(s == 5)) &&
        pairp(r1) &&
        ((head(head(r1)) == 11) || (head(head(r1)) == 12)) &&
        (nth(1, head(r1)) == d) &&
        al_truthy(&({
            let disp = (if (head(head(r1)) == 11) { nth(2, head(r1)) } else { al_wrap((0 - nth(2, head(r1)))) });
            if al_truthy(&(xa_be_x64_i32_fits(disp))) {
                xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 16)
            } else {
                None
            }
        }))) {
        let disp = (if (head(head(r1)) == 11) { nth(2, head(r1)) } else { al_wrap((0 - nth(2, head(r1)))) });
        if (disp == 0) {
            xa_be_x64_peep_run_ex(cons(ins, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        } else {
            let cm_post = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            xa_be_x64_peep_run_ex(cons(vec![14, d, s, disp], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        }
    } else if ((!(d == 4)) &&
        (!(s == 4)) &&
        (!(d == 5)) &&
        (!(s == 5)) &&
        pairp(r1) &&
        (head(head(r1)) == 23) &&
        (nth(1, head(r1)) == d) &&
        al_truthy(&({
            let raw_r2 = nth(2, head(r1));
            let cm_d = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let r2 = xa_be_x64_peep_copy_root(raw_r2, cm_d, 4);
            if (!(raw_r2 == d)) {
                if (!(r2 == d)) {
                    if (!(r2 == 4)) {
                        if (!(r2 == 5)) {
                            if ((!((r2 & 7) == 4)) || (!((s & 7) == 4))) {
                                xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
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
        }))) {
        let cm_d = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let r2 = xa_be_x64_peep_copy_root(nth(2, head(r1)), cm_d, 4);
        let swp = ((r2 & 7) == 4);
        let lb = (if al_truthy(&(swp)) { r2 } else { s });
        let li = (if al_truthy(&(swp)) { s } else { r2 });
        xa_be_x64_peep_run_ex(cons(vec![148, d, lb, li, 0, 0], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if ((!(d == 4)) &&
        (!(s == 4)) &&
        (!(d == 5)) &&
        (!(s == 5)) &&
        (!((s & 7) == 4)) &&
        pairp(r1) &&
        (head(head(r1)) == 34) &&
        (nth(1, head(r1)) == d) &&
        (nth(2, head(r1)) == 1) &&
        al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)))) {
        xa_be_x64_peep_run_ex(cons(vec![148, d, s, s, 0, 0], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else {
        let cm0 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let cm1 = (if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) { cm0 } else { cons(cons(d, s), cm0) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    }
}

/// `(2 r base off)` load arm.
pub fn xa_be_x64_peep_arm_2(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let r = head(tail(ins));
    let base = nth(2, ins);
    let off = nth(3, ins);
    let sp_p = ((base == 5) && ((off < 0) && (off >= safe_slot_min)));
    let cached = if (al_truthy(&(sp_p)) && (!slot_m.is_none())) {
        xa_be_x64_peep_al_get(off, slot_m)
    } else {
        None
    };
    if ((!cached.is_none()) && (cached == r)) {
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else if (!cached.is_none()) {
        xa_be_x64_peep_run_ex(cons(vec![1, r, cached], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    } else {
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(r, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(r, and_m, None) });
        let sm0 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, if (al_truthy(&(sp_p)) && (!slot_m.is_none())) {
            xa_be_x64_peep_al_del_slot_off(off, slot_m, None)
        } else {
            slot_m
        });
        let sm1 = (if (al_truthy(&(sp_p)) && (!(r == 5))) { cons(cons(off, r), sm0) } else { sm0 });
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(r, const_m, None) });
        let lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    }
}

/// `(5 cc tgt)` jcc arm.
pub fn xa_be_x64_peep_arm_5(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let cc = head(tail(ins));
    let tgt = nth(2, ins);
    let jtbl_fn_p = if al_truthy(&(has_jtbl_p)) {
        has_jtbl_p
    } else {
        al_or(
            if vecp(back_m) {
                if (back_m.len() > 2) {
                    {
                        let r0 = back_m[2];
                        ((!r0.is_none()) && (r0.len() > 0))
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || (vecp(back_m) && ((back_m.len() > 4) && (!back_m[4].is_none())))
        )
    };
    let st_jcc = if ((!al_truthy(&(jtbl_fn_p))) && al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) {
        xa_be_x64_peep_static_jcc(cc, last_flags, const_m)
    } else {
        None
    };
    if al_eq(st_jcc, sym("not-taken")) {
        let acc1 = xa_be_x64_peep_trim_dead_cmp(acc, r1, tail(ref_m));
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, (if al_eq(acc1, acc) { last_flags } else { None }), back_m, edge_cm, acc1)
    } else if al_eq(st_jcc, sym("taken")) {
        if al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, tgt))) {
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        } else {
            let ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, const_m, back_m, edge_cm);
            xa_be_x64_peep_run_ex(xa_be_x64_peep_skip_dead_to_lbl(r1), ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(vec![7, tgt], acc))
        }
    } else {
        let r1s = (if al_truthy(&(has_jtbl_p)) { r1 } else { xa_be_x64_peep_skip_unref_lbls(r1, ref_m) });
        if al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, tgt))) {
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        } else if (pairp(r1s) &&
            (head(head(r1s)) == 7) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1s))))) &&
            al_truthy(&(xa_be_x64_peep_leading_lbl_p(tail(r1s), tgt)))) {
            let bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m);
            let tk_km = head(bc);
            let fl_km = tail(bc);
            let tgt2 = nth(1, head(r1s));
            let inv = vec![5, xa_be_x64_invert_cc(cc), tgt2];
            let drop_inv = xa_be_x64_peep_leading_lbl_p(tail(r1s), tgt2);
            let ecm1 = if al_truthy(&(drop_inv)) {
                edge_cm
            } else {
                xa_be_x64_peep_record_edge_ex(tgt2, copy_m, slot_m, fl_km, back_m, edge_cm)
            };
            xa_be_x64_peep_run_ex(tail(r1s), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, (if al_truthy(&(drop_inv)) { const_m } else { tk_km }), last_flags, back_m, ecm1, (if al_truthy(&(drop_inv)) { acc } else { cons(inv, acc) }))
        } else {
            let bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m);
            let tk_km = head(bc);
            let fl_km = tail(bc);
            let ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, tk_km, back_m, edge_cm);
            xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, fl_km, last_flags, back_m, ecm1, cons(ins, acc))
        }
    }
}

/// `(14 d base disp)` lea-disp arm.
pub fn xa_be_x64_peep_arm_14(ins: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let folded = if pairp(r1) {
        al_or(xa_be_x64_peep_fold_lea_copy(ins, r1), || xa_be_x64_peep_fold_lea_load(ins, head(r1)))
    } else {
        None
    };
    if (!folded.is_none()) {
        let r = nth(1, folded);
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(r, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(r, and_m, None) });
        let fp_esc = ((head(folded) == 148) && ((nth(2, folded) == 5) || (nth(3, folded) == 5)));
        let sm1 = (if al_truthy(&(fp_esc)) { None } else { xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m) });
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(r, const_m, None) });
        let lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
        xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(folded, acc))
    } else if (pairp(r1) &&
        al_truthy(&({
            let d = head(tail(ins));
            let base = nth(2, ins);
            let ins1 = head(r1);
            if (!(d == 4)) {
                if (!(d == 5)) {
                    if (!(base == 4)) {
                        if (!(base == 5)) {
                            if ((head(ins1) == 11) || (head(ins1) == 12)) {
                                if (nth(1, ins1) == d) {
                                    {
                                        let sum_2 = (nth(3, ins) + (if (head(ins1) == 11) { nth(2, ins1) } else { al_wrap((0 - nth(2, ins1))) }));
                                        if al_truthy(&(xa_be_x64_i32_fits(sum_2))) {
                                            xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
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
        }))) {
        let d = head(tail(ins));
        let base = nth(2, ins);
        let ins1 = head(r1);
        let sum_2 = (nth(3, ins) + (if (head(ins1) == 11) { nth(2, ins1) } else { al_wrap((0 - nth(2, ins1))) }));
        if ((sum_2 == 0) && (d == base)) {
            xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        } else if (sum_2 == 0) {
            let cm_post = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            xa_be_x64_peep_run_ex(cons(vec![1, d, base], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        } else {
            let cm_post = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            xa_be_x64_peep_run_ex(cons(vec![14, d, base, sum_2], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        }
    } else if (pairp(r1) &&
        (head(head(r1)) == 23) &&
        (nth(1, head(r1)) == head(tail(ins))) &&
        al_truthy(&({
            let d = head(tail(ins));
            let base = nth(2, ins);
            let raw_r2 = nth(2, head(r1));
            let cm_d = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
            let r2 = xa_be_x64_peep_copy_root(raw_r2, cm_d, 4);
            if (!(d == 4)) {
                if (!(d == 5)) {
                    if (!(base == 4)) {
                        if (!(base == 5)) {
                            if (!(raw_r2 == d)) {
                                if (!(r2 == d)) {
                                    if (!(r2 == 4)) {
                                        if (!(r2 == 5)) {
                                            if ((!((r2 & 7) == 4)) || (!((base & 7) == 4))) {
                                                xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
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
            } else {
                None
            }
        }))) {
        let d = head(tail(ins));
        let base = nth(2, ins);
        let cm_d = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let r2 = xa_be_x64_peep_copy_root(nth(2, head(r1)), cm_d, 4);
        let swp = ((r2 & 7) == 4);
        let lb = (if al_truthy(&(swp)) { r2 } else { base });
        let li = (if al_truthy(&(swp)) { base } else { r2 });
        xa_be_x64_peep_run_ex(cons(vec![148, d, lb, li, 0, nth(3, ins)], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_d, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
    } else {
        let d = head(tail(ins));
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
            None
        } else {
            xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        };
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        let lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    }
}

/// R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
/// True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
// local
fn xa_be_x64_pp_lead_lbl_p(xs: Val, tgt: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 0) && (nth(1, head(xs)) == tgt)) {
        true
    } else if ((head(head(xs)) == 0) ||
        (head(head(xs)) == 50) ||
        (head(head(xs)) == 51) ||
        (head(head(xs)) == 191)) {
        xa_be_x64_pp_lead_lbl_p(tail(xs), tgt)
    } else {
        None
    }
}

/// Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`.
// local
fn xa_be_x64_pp_ref_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let m1 = (if ((op == 5) || (op == 6)) { map_put(m, nth(2, ins), true) } else { (if ((op == 7) || (op == 8) || (op == 9) || (op == 47)) { map_put(m, nth(1, ins), true) } else { (if ((op == 15) || (op == 16) || (op == 180)) { map_put(m, nth(2, ins), true) } else { (if (op == 17) { map_put(m, nth(1, ins), true) } else { m }) }) }) });
        xa_be_x64_pp_ref_lbls(tail(xs), m1)
    }
}

/// Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
/// reference (15/16/17/180), or debug location anchor (50).
// local
fn xa_be_x64_pp_has_indirect_lbl_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let op = head(head(xs));
        ((op == 47) || ((op == 15) || ((op == 16) || ((op == 17) || ((op == 180) || (op == 50))))))
    })) {
        true
    } else {
        xa_be_x64_pp_has_indirect_lbl_p(tail(xs))
    }
}

// local
fn xa_be_x64_pp_skip_unref(xs: Val, ref_m: Val) -> Val {
    if (xs.is_none() || ref_m.is_none()) {
        xs
    } else if ((head(head(xs)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        (!(ref_m.contains_key(nth(1, head(xs)))))) {
        xa_be_x64_pp_skip_unref(tail(xs), ref_m)
    } else {
        xs
    }
}

/// R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
/// Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
/// copy, preserving exact IEEE-754 operand order and 128-bit exit states.
/// Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
/// `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
/// legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
/// Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
/// so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
/// and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
// local
fn xa_be_x64_pp_lbl_pos(xs: Val, i: i64, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_be_x64_pp_lbl_pos(tail(xs), al_wrap((i + 1)), if ((head(ins) == 0) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
                (!(m.contains_key(nth(1, ins))))) {
            map_put(m, nth(1, ins), i)
        } else {
            m
        })
    }
}

// local
fn xa_be_x64_pp_bk_hdrs(xs: Val, i: i64, lpos_m: Val, bm: Val) -> Val {
    if xs.is_none() {
        bm
    } else {
        let ins = head(xs);
        let op = head(ins);
        let tgt = (if ((op == 5) || (op == 6)) { nth(2, ins) } else { (if ((op == 7) || (op == 8)) { nth(1, ins) } else { None }) });
        let p = (if tgt.is_none() { None } else { lpos_m.get(tgt) });
        xa_be_x64_pp_bk_hdrs(tail(xs), al_wrap((i + 1)), lpos_m, (if (numberp(p) && (p < i)) { map_put(bm, tgt, true) } else { bm }))
    }
}

/// R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
/// Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
/// pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
// local
fn xa_be_x64_sw_leaf_reg_ok_p(r: i64, forbid_m: i64) -> bool {
    ((r >= 0) && ((r <= 15) && ((al_wrap((1 << (r & 63))) & forbid_m) == 0)))
}

/// Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1.
// local
fn xa_be_x64_sw_leaf_ins_rw(ins: Val, forbid_m: i64) -> i64 {
    let op = head(ins);
    if ((op == 3) || (op == 39) || (op == 136) || (op == 144)) {
        let r1 = nth(1, ins);
        let r3 = nth(3, ins);
        if (al_truthy(&(xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m))) &&
            al_truthy(&(xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m)))) {
            (al_wrap((1 << (r1 & 63))) | al_wrap((1 << (r3 & 63))))
        } else {
            -1
        }
    } else if ((op == 41) || (op == 43) || (op == 45) || (op == 188) || (op == 248)) {
        let r1 = nth(1, ins);
        let r2 = nth(2, ins);
        let r3 = nth(3, ins);
        if (al_truthy(&(xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m))) &&
            al_truthy(&(xa_be_x64_sw_leaf_reg_ok_p(r2, forbid_m))) &&
            al_truthy(&(xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m)))) {
            (al_wrap((1 << (r1 & 63))) | (al_wrap((1 << (r2 & 63))) | al_wrap((1 << (r3 & 63)))))
        } else {
            -1
        }
    } else {
        let pi = xa_be_x64_sw_pure_info(ins, true);
        if ((!pi.is_none()) && ((head(pi) & forbid_m) == 0) && ((tail(pi) & forbid_m) == 0)) {
            (head(pi) | tail(pi))
        } else {
            -1
        }
    }
}

// local
fn xa_be_x64_sw_leaf_blk(xs: Val, rem: i64, forbid_m: i64, rwm: i64, acc: Val, succs: Val) -> Val {
    let epi = xa_be_x64_sw_parse_epi(xs, 0);
    if ((!epi.is_none()) && (head(epi) == 21)) {
        vec![reverse(cons(vec![21], acc)), succs, rem, rwm]
    } else if (xs.is_none() || (rem <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) {
                vec![reverse(cons(vec![7, nth(1, ins)], acc)), cons(nth(1, ins), succs), rem, rwm]
            } else {
                None
            }
        } else if ((op == 7) || (op == 8)) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) {
                vec![reverse(cons(vec![7, nth(1, ins)], acc)), cons(nth(1, ins), succs), al_wrap((rem - 1)), rwm]
            } else {
                None
            }
        } else if ((op == 5) || (op == 6)) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) {
                xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, rwm, cons(vec![5, nth(1, ins), nth(2, ins)], acc), cons(nth(2, ins), succs))
            } else {
                None
            }
        } else if ((op == 51) || (op == 191)) {
            xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, rwm, acc, succs)
        } else {
            let irw = xa_be_x64_sw_leaf_ins_rw(ins, forbid_m);
            if (irw >= 0) {
                xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, (rwm | irw), cons(ins, acc), succs)
            } else {
                None
            }
        }
    }
}

// local
fn xa_be_x64_sw_leaf_wl(wl: Val, tails: Val, brem: i64, irem: i64, forbid_m: i64, rwm: i64, ord: Val, bm: Val) -> Val {
    if wl.is_none() {
        vec![sym("leaf-cfg"), reverse(ord), bm, rwm]
    } else if bm.contains_key(head(wl)) {
        xa_be_x64_sw_leaf_wl(tail(wl), tails, brem, irem, forbid_m, rwm, ord, bm)
    } else if (brem <= 0) {
        None
    } else {
        let lbl = head(wl);
        let tl = tails.get(lbl);
        if tl.is_none() {
            None
        } else {
            let br = xa_be_x64_sw_leaf_blk(tl, irem, forbid_m, rwm, None, None);
            if br.is_none() {
                None
            } else {
                xa_be_x64_sw_leaf_wl(xa_rev_prepend(nth(1, br), tail(wl)), tails, al_wrap((brem - 1)), nth(2, br), forbid_m, nth(3, br), cons(lbl, ord), map_put(bm, lbl, nth(0, br)))
            }
        }
    }
}

/// Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only).
pub fn xa_be_x64_sw_parse_leaf_cfg(root_lbl: Val, tails: Val, forbid_m: i64, win64_p: Val) -> Val {
    if (al_truthy(&(win64_p)) || tails.is_none() || (!tails.contains_key(root_lbl))) {
        None
    } else {
        xa_be_x64_sw_leaf_wl(vec![root_lbl], tails, 48, 360, (61496 | forbid_m), 0, None, HashMap::new())
    }
}

/// Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`.
pub fn xa_be_x64_sw_parse_leaf_cfg_ir(root_lbl: Val, ir: Val, forbid_m: i64, win64_p: Val) -> Val {
    xa_be_x64_sw_parse_leaf_cfg(root_lbl, xa_be_x64_sw_local_tails(ir, HashMap::new()), forbid_m, win64_p)
}

// local
fn xa_be_x64_sw_leaf_rmap(ord: Val, cmod: Val, m: Val) -> Val {
    if ord.is_none() {
        cons(m, cmod)
    } else {
        let lp = xa_cmod_label(".Lsw_", cmod);
        xa_be_x64_sw_leaf_rmap(tail(ord), tail(lp), map_put(m, head(ord), head(lp)))
    }
}

// local
fn xa_be_x64_sw_leaf_rw_blk(xs: Val, rm: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ni = (if ((op == 5) && rm.contains_key(nth(2, ins))) { vec![5, nth(1, ins), rm.get(nth(2, ins))] } else { (if ((op == 7) && rm.contains_key(nth(1, ins))) { vec![7, rm.get(nth(1, ins))] } else { ins }) });
        xa_be_x64_sw_leaf_rw_blk(tail(xs), rm, cons(ni, acc))
    }
}

// local
fn xa_be_x64_sw_leaf_emit_loop(ord: Val, bm: Val, rm: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let lbl = head(ord);
        let nlbl = rm.get(lbl);
        xa_be_x64_sw_leaf_emit_loop(tail(ord), bm, rm, xa_be_x64_sw_leaf_rw_blk(bm.get(lbl), rm, cons(vec![0, nlbl], acc)))
    }
}

pub fn xa_be_x64_sw_emit_leaf_cfg(spec: Val, slbl: Val, cmod: Val, stubs_acc: Val) -> Val {
    let ord = nth(1, spec);
    let bm = nth(2, spec);
    let rr = xa_be_x64_sw_leaf_rmap(tail(ord), cmod, map_put(HashMap::new(), head(ord), slbl));
    cons(xa_be_x64_sw_leaf_emit_loop(ord, bm, head(rr), stubs_acc), tail(rr))
}

/// Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
/// `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
/// sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
// local
fn xa_be_x64_pp_st32_disps(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        xa_be_x64_pp_st32_disps(tail(xs), (if (op == 136) { map_put(m, nth(2, ins), true) } else { (if (op == 43) { map_put(m, xa_idx_disp(ins), true) } else { m }) }))
    }
}

/// Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
/// when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
/// `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
// local
fn xa_be_x64_pp_try_movsxd_rm32(ins: Val, r1: Val, lt_m: Val, st32_m: Val, no_mv_ret_p: Val) -> Val {
    if ((!pairp(r1)) ||
        (nth(2, ins) == 5) ||
        ((!st32_m.is_none()) && st32_m.contains_key(nth(3, ins)))) {
        None
    } else {
        let nx = head(r1);
        let t0 = nth(1, ins);
        if ((head(nx) == 145) &&
            (nth(1, nx) == 32) &&
            (nth(3, nx) == t0) &&
            (!(t0 == 4)) &&
            (!(t0 == 5)) &&
            (!(nth(2, nx) == 4)) &&
            (!(nth(2, nx) == 5)) &&
            ((nth(2, nx) == t0) ||
                al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(t0, tail(r1), lt_m, no_mv_ret_p, 96))))) {
            cons(vec![vec![261, nth(2, nx), nth(2, ins), nth(3, ins)]], tail(r1))
        } else {
            None
        }
    }
}

/// Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`).
// local
fn xa_be_x64_pp_bt_lowmask(v: i64, m: i64, k: i64, c: i64, acc: i64) -> i64 {
    if (v > m) {
        acc
    } else {
        xa_be_x64_pp_bt_lowmask(al_wrap((v + 1)), m, k, c, (if ((v ^ k) < c) { (acc | al_wrap((1 << (v & 63)))) } else { acc }))
    }
}

/// Rule (28) helper: collapse small-modulus bitset membership test
///   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
///   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
///   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
///   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
// local
fn xa_be_x64_pp_try_bt_mask(ins: Val, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    let t0 = nth(1, ins);
    let s0 = nth(2, ins);
    if ((t0 == s0) || (t0 == 4) || (t0 == 5) || (s0 == 4) || (s0 == 5) || (!pairp(r1))) {
        None
    } else {
        let i1 = head(r1);
        let r2 = tail(r1);
        if (!((head(i1) == 31) &&
            (nth(1, i1) == t0) &&
            ((nth(2, i1) == 7) || (nth(2, i1) == 15)) &&
            pairp(r2))) {
            None
        } else {
            let m = nth(2, i1);
            let has_x = (
                (head(head(r2)) == 33) &&
                (
                    (nth(1, head(r2)) == t0) &&
                    (numberp(nth(2, head(r2))) && ((nth(2, head(r2)) >= 0) && (nth(2, head(r2)) <= m)))
                )
            );
            let k = (if al_truthy(&(has_x)) { nth(2, head(r2)) } else { 0 });
            let r3 = (if al_truthy(&(has_x)) { tail(r2) } else { r2 });
            if (!(pairp(r3) && pairp(tail(r3)))) {
                None
            } else {
                let ci = head(r3);
                let ji = head(tail(r3));
                let rest = tail(tail(r3));
                if (!((head(ci) == 10) &&
                    (nth(1, ci) == t0) &&
                    numberp(nth(2, ci)) &&
                    (nth(2, ci) >= 1) &&
                    (nth(2, ci) <= m) &&
                    ((head(ji) == 5) || (head(ji) == 6)) &&
                    ((nth(1, ji) == "b") || (nth(1, ji) == "ae")) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ji)))))) {
                    None
                } else {
                    let tgt = nth(2, ji);
                    let tl = lt_m.get(tgt);
                    let cc = nth(1, ji);
                    let ml = xa_be_x64_pp_bt_lowmask(0, m, k, nth(2, ci), 0);
                    let full = (if (m == 7) { 255 } else { 65535 });
                    let lim = (if (m == 7) { 16 } else { 4096 });
                    let mul = (if (m == 7) { 72340172838076673 } else { 281479271743489 });
                    let inv = (ml ^ full);
                    let use_inv = ((ml >= lim) && (inv < lim));
                    let fits = (if (ml < lim) { true } else { use_inv });
                    if (al_truthy(&(fits)) &&
                        (!tl.is_none()) &&
                        al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, 16))) &&
                        al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))) &&
                        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(t0, rest, lt_m, no_mv_ret_p, 64))) &&
                        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(t0, tl, lt_m, no_mv_ret_p, 64)))) {
                        let mask64 = al_wrap(((if al_truthy(&(use_inv)) { inv } else { ml }) * mul));
                        let ncc = (if al_truthy(&(use_inv)) { xa_be_x64_invert_cc(cc) } else { cc });
                        cons(vec![vec![5, ncc, tgt], vec![263, t0, s0], vec![4, t0, mask64]], rest)
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
/// after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
// local
fn xa_be_x64_pp_try_mov_st_cmp(ins: Val, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    let r = nth(1, ins);
    let s = nth(2, ins);
    if ((r == s) || (r == 4) || (r == 5) || (s == 4) || (s == 5) || (!pairp(r1))) {
        None
    } else {
        let i1 = head(r1);
        let op1 = head(i1);
        if ((((op1 == 10) && (nth(1, i1) == r)) ||
                (((op1 == 22) || (op1 == 28)) && ((nth(1, i1) == r) || (nth(2, i1) == r)))) &&
            al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, tail(r1), lt_m, no_mv_ret_p, 64)))) {
            let nci = if (op1 == 10) {
                vec![10, s, nth(2, i1)]
            } else {
                vec![
                    op1,
                    (if (nth(1, i1) == r) { s } else { nth(1, i1) }),
                    (if (nth(2, i1) == r) { s } else { nth(2, i1) })
                ]
            };
            cons(vec![nci], tail(r1))
        } else if (!pairp(tail(r1))) {
            None
        } else {
            let st = i1;
            let sop = op1;
            let ci = head(tail(r1));
            let cop = head(ci);
            let rest = tail(tail(r1));
            if ((((sop == 43) && (!(nth(1, st) == r)) && (!(nth(2, st) == r)) && (!(nth(3, st) == r))) ||
                    ((sop == 136) && (!(nth(1, st) == r)) && (!(nth(3, st) == r)))) &&
                (((cop == 10) && (nth(1, ci) == r)) ||
                    (((cop == 22) || (cop == 28)) && ((nth(1, ci) == r) || (nth(2, ci) == r)))) &&
                al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, rest, lt_m, no_mv_ret_p, 64)))) {
                let nci = if (cop == 10) {
                    vec![10, s, nth(2, ci)]
                } else {
                    vec![
                        cop,
                        (if (nth(1, ci) == r) { s } else { nth(1, ci) }),
                        (if (nth(2, ci) == r) { s } else { nth(2, ci) })
                    ]
                };
                cons(vec![nci, st], rest)
            } else {
                None
            }
        }
    }
}

/// Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
/// `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
/// eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
// local
fn xa_be_x64_pp_try_st32_fwd(ins: Val, op: i64, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    if (!pairp(r1)) {
        None
    } else {
        let nx = head(r1);
        let nop = head(nx);
        if ((op == 43) &&
            ((nop == 42) || (nop == 120)) &&
            (nth(2, nx) == nth(1, ins)) &&
            (nth(3, nx) == nth(2, ins)) &&
            (xa_idx_disp(nx) == xa_idx_disp(ins)) &&
            (!(nth(1, nx) == 4)) &&
            (!(nth(1, nx) == 5))) {
            let fwd = if ((nop == 42) ||
                    al_truthy(&(xa_be_x64_pp_hi32_dead_wl(nth(1, nx), tail(r1), None, HashMap::new(), lt_m, no_mv_ret_p, 128)))) {
                vec![56, nth(1, nx), nth(3, ins)]
            } else {
                vec![145, 32, nth(1, nx), nth(3, ins)]
            };
            cons(vec![fwd, ins], tail(r1))
        } else if ((op == 136) &&
            ((nop == 135) || (nop == 261)) &&
            (nth(2, nx) == nth(1, ins)) &&
            (nth(3, nx) == nth(2, ins)) &&
            (!(nth(1, nx) == 4)) &&
            (!(nth(1, nx) == 5))) {
            let fwd = if ((nop == 135) ||
                    al_truthy(&(xa_be_x64_pp_hi32_dead_wl(nth(1, nx), tail(r1), None, HashMap::new(), lt_m, no_mv_ret_p, 128)))) {
                vec![56, nth(1, nx), nth(3, ins)]
            } else {
                vec![145, 32, nth(1, nx), nth(3, ins)]
            };
            cons(vec![fwd, ins], tail(r1))
        } else {
            None
        }
    }
}

/// Rules (25), (26), (27), (28), (29), & (30) helper:
///   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
///   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
///   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
///        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
///   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
// local
fn xa_be_x64_pp_try_r25_26(ins: Val, op: i64, r1: Val, lt_m: Val, lpos_m: Val, cur_i: i64, no_mv_ret_p: Val) -> Val {
    if ((op == 43) || (op == 136)) {
        xa_be_x64_pp_try_st32_fwd(ins, op, r1, lt_m, no_mv_ret_p)
    } else if ((op == 1) && pairp(r1) && (head(head(r1)) == 31)) {
        xa_be_x64_pp_try_bt_mask(ins, r1, lt_m, no_mv_ret_p)
    } else if ((op == 1) &&
        pairp(r1) &&
        al_truthy(&({
            let o1 = head(head(r1));
            ((o1 == 10) || ((o1 == 22) || ((o1 == 28) || ((o1 == 43) || (o1 == 136)))))
        }))) {
        xa_be_x64_pp_try_mov_st_cmp(ins, r1, lt_m, no_mv_ret_p)
    } else if ((op == 4) &&
        ((nth(2, ins) == 0) || (nth(2, ins) == 1)) &&
        (!(nth(1, ins) == 4)) &&
        (!(nth(1, ins) == 5)) &&
        pairp(r1) &&
        pairp(tail(r1)) &&
        pairp(tail(tail(r1))) &&
        al_truthy(&({
            let d = nth(1, ins);
            let k1 = nth(2, ins);
            let ci = nth(0, r1);
            let cop = head(ci);
            let ti = nth(1, r1);
            let mi = nth(2, r1);
            if ((cop == 10) || (cop == 22) || (cop == 28)) {
                if (!(nth(1, ci) == d)) {
                    if ((cop == 10) || (!(nth(2, ci) == d))) {
                        if (head(ti) == 4) {
                            if (!(nth(1, ti) == d)) {
                                if (!(nth(1, ti) == 4)) {
                                    if (!(nth(1, ti) == 5)) {
                                        if (nth(2, ti) == (if (k1 == 0) { 1 } else { 0 })) {
                                            if (head(mi) == 76) {
                                                if (nth(2, mi) == d) {
                                                    if (nth(3, mi) == nth(1, ti)) {
                                                        if al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, mi)))) {
                                                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(tail(tail(r1))), 16))) {
                                                                xa_be_x64_pp_r2_dead_sr_p(nth(1, ti), tail(tail(tail(r1))), lt_m, no_mv_ret_p, 64)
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
        }))) {
        let d = nth(1, ins);
        let k1 = nth(2, ins);
        let ci = nth(0, r1);
        let cc = nth(1, nth(2, r1));
        let ncc = (if (k1 == 0) { cc } else { xa_be_x64_invert_cc(cc) });
        cons(vec![vec![141, d], vec![140, ncc, d], ci], tail(tail(tail(r1))))
    } else if (((op == 5) || (op == 6)) &&
        pairp(r1) &&
        (head(r1) == vec![51]) &&
        pairp(tail(r1)) &&
        (head(head(tail(r1))) == 0)) {
        cons(vec![ins], tail(r1))
    } else if ((op == 22) &&
        (nth(1, ins) == nth(2, ins)) &&
        pairp(r1) &&
        al_truthy(&({
            let nx = head(r1);
            if ((head(nx) == 5) || (head(nx) == 6)) {
                if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, nx)))) {
                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(r1), 16))) {
                        {
                            let tl = lt_m.get(nth(2, nx));
                            (if (!tl.is_none()) { xa_be_x64_pp_r2_flags_dead_p(tl, 16) } else { None })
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
        }))) {
        let cc = nth(1, head(r1));
        let tgt = nth(2, head(r1));
        if ((cc == "ne") || (cc == "l") || (cc == "g") || (cc == "b") || (cc == "a")) {
            cons(None, tail(r1))
        } else if ((cc == "e") || (cc == "le") || (cc == "ge") || (cc == "be") || (cc == "ae")) {
            cons(vec![vec![7, tgt]], tail(r1))
        } else {
            None
        }
    } else if ((!lpos_m.is_none()) &&
        ((op == 5) || (op == 6)) &&
        al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
        pairp(r1) &&
        ((head(head(r1)) == 7) || (head(head(r1)) == 8)) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1))))) &&
        al_truthy(&({
            let pm = head(lpos_m);
            let bm = tail(lpos_m);
            let p_out = pm.get(nth(2, ins));
            let p_bk = pm.get(nth(1, head(r1)));
            if numberp(p_out) {
                if numberp(p_bk) {
                    if (p_bk < cur_i) {
                        if (p_out > cur_i) {
                            true
                        } else {
                            if (p_out < p_bk) {
                                true
                            } else {
                                if (!(bm.contains_key(nth(2, ins)))) {
                                    true
                                } else {
                                    if (p_bk < p_out) {
                                        {
                                            let ot = lt_m.get(nth(2, ins));
                                            if pairp(ot) {
                                                if pairp(tail(ot)) {
                                                    if ((head(head(tail(ot))) == 7) || (head(head(tail(ot))) == 8)) {
                                                        {
                                                            let po2 = pm.get(nth(1, head(tail(ot))));
                                                            (numberp(po2) && (po2 < p_bk))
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
                                    } else {
                                        None
                                    }
                                }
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
        }))) {
        cons(
            vec![vec![7, nth(2, ins)], vec![5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1))]],
            tail(r1)
        )
    } else {
        None
    }
}

pub fn xa_be_x64_pp_try_r2_ex3(ins: Val, r1: Val, lt_m: Val, ref_m: Val, st32_m: Val, lpos_m: Val, cur_i: i64, no_mv_ret_p: Val) -> Val {
    let op = head(ins);
    let m25 = xa_be_x64_pp_try_r25_26(ins, op, r1, lt_m, lpos_m, cur_i, no_mv_ret_p);
    if (!m25.is_none()) {
        m25
    } else if (((op == 5) || (op == 6)) &&
        al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
        al_truthy(&({
            let r1s = xa_be_x64_pp_skip_unref(r1, ref_m);
            if pairp(r1s) {
                if ((head(head(r1s)) == 7) || (head(head(r1s)) == 8)) {
                    if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1s))))) {
                        xa_be_x64_pp_lead_lbl_p(tail(r1s), nth(2, ins))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let r1s = xa_be_x64_pp_skip_unref(r1, ref_m);
        cons(vec![vec![5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1s))]], tail(r1s))
    } else if ((op == 94) &&
        pairp(r1) &&
        ((head(head(r1)) == 90) || (head(head(r1)) == 262)) &&
        (nth(1, head(r1)) == nth(1, ins)) &&
        (nth(2, head(r1)) == nth(1, ins))) {
        cons(
            vec![
                if (head(head(r1)) == 262) {
                    vec![262, nth(1, ins), nth(2, ins), nth(3, head(r1))]
                } else {
                    vec![90, nth(1, ins), nth(2, ins)]
                }
            ],
            tail(r1)
        )
    } else if ((op == 152) &&
        (!(nth(1, ins) == nth(2, ins))) &&
        pairp(r1) &&
        ((head(head(r1)) == 90) || (head(head(r1)) == 262)) &&
        (nth(1, head(r1)) == nth(1, ins)) &&
        (nth(2, head(r1)) == nth(1, ins)) &&
        al_truthy(&(xa_be_x64_pp_xmm_hi_dead_m(al_wrap((1 << (nth(1, ins) & 63))), tail(r1), 32)))) {
        cons(
            vec![
                if (head(head(r1)) == 262) {
                    vec![262, nth(1, ins), nth(2, ins), nth(3, head(r1))]
                } else {
                    vec![90, nth(1, ins), nth(2, ins)]
                }
            ],
            tail(r1)
        )
    } else if (((op == 97) || (op == 95)) &&
        (!(nth(1, ins) == 15)) &&
        (!((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16))) &&
        pairp(r1) &&
        (head(head(r1)) == 152) &&
        (nth(1, head(r1)) == 15) &&
        (nth(2, head(r1)) == nth(1, ins)) &&
        pairp(tail(r1)) &&
        (head(head(tail(r1))) == 152) &&
        (nth(1, head(tail(r1))) == nth(1, ins)) &&
        (!(nth(2, head(tail(r1))) == 15)) &&
        (!(nth(2, head(tail(r1))) == nth(1, ins))) &&
        pairp(tail(tail(r1))) &&
        (nth(1, head(tail(tail(r1)))) == nth(1, ins)) &&
        (nth(2, head(tail(tail(r1)))) == 15) &&
        al_truthy(&({
            let xo = head(head(tail(tail(r1))));
            if (op == 97) {
                (
                    (xo == 86) ||
                    (
                        (xo == 87) ||
                        ((xo == 88) || ((xo == 89) || ((xo == 99) || ((xo == 100) || ((xo == 194) || (xo == 208))))))
                    )
                )
            } else {
                ((xo == 86) || ((xo == 87) || ((xo == 88) || (xo == 89))))
            }
        }))) {
        cons(vec![vec![op, 15, nth(2, ins), nth(3, ins)]], tail(r1))
    } else if ((op == 152) &&
        (nth(1, ins) == 15) &&
        (!(nth(2, ins) == 15)) &&
        pairp(r1) &&
        (head(r1) == vec![101, 15, 15]) &&
        (!((xa_be_x64_pp_drop_dup_x15(nth(2, ins), tail(r1), 6, None)).is_none()))) {
        let m = xa_be_x64_pp_drop_dup_x15(nth(2, ins), tail(r1), 6, None);
        cons(xa_append_fast(head(m), vec![vec![101, 15, 15], ins]), tail(m))
    } else if ((op == 152) &&
        (!(nth(1, ins) == 15)) &&
        (!(nth(2, ins) == 15)) &&
        pairp(r1) &&
        (head(head(r1)) == 101) &&
        (nth(1, head(r1)) == nth(1, ins)) &&
        (nth(2, head(r1)) == nth(1, ins)) &&
        pairp(tail(r1)) &&
        (head(head(tail(r1))) == 152) &&
        (nth(1, head(tail(r1))) == 15) &&
        (nth(2, head(tail(r1))) == nth(1, ins)) &&
        pairp(tail(tail(r1))) &&
        (head(head(tail(tail(r1)))) == 152) &&
        (nth(1, head(tail(tail(r1)))) == nth(1, ins)) &&
        (!(nth(2, head(tail(tail(r1)))) == 15)) &&
        (!(nth(2, head(tail(tail(r1)))) == nth(1, ins))) &&
        pairp(tail(tail(tail(r1)))) &&
        (head(head(tail(tail(tail(r1))))) == 100) &&
        (nth(1, head(tail(tail(tail(r1))))) == nth(1, ins)) &&
        (nth(2, head(tail(tail(tail(r1))))) == 15)) {
        cons(vec![vec![101, 15, 15], vec![152, 15, nth(2, ins)]], tail(tail(r1)))
    } else if ((op == 145) &&
        (nth(1, ins) == 32) &&
        pairp(r1) &&
        (head(r1) == vec![145, 32, nth(2, ins), nth(2, ins)])) {
        cons(vec![ins], tail(r1))
    } else if (((op == 120) || ((op == 145) && (nth(1, ins) == 32))) &&
        pairp(r1) &&
        al_truthy(&({
            let d = (if (op == 120) { nth(1, ins) } else { nth(2, ins) });
            (
                ((head(head(r1)) == 145) && ((nth(1, head(r1)) == 32) && (nth(3, head(r1)) == d))) ||
                (
                    ((head(head(r1)) == 3) || (head(head(r1)) == 136)) &&
                    (
                        pairp(tail(r1)) &&
                        (
                            (head(head(tail(r1))) == 145) &&
                            ((nth(1, head(tail(r1))) == 32) && (nth(3, head(tail(r1))) == d))
                        )
                    )
                )
            )
        }))) {
        let d = (if (op == 120) { nth(1, ins) } else { nth(2, ins) });
        if (head(head(r1)) == 145) {
            xa_be_x64_pp_try_fold_sext32_after(ins, head(r1), tail(r1), lt_m, no_mv_ret_p)
        } else {
            let st = head(r1);
            let nx = head(tail(r1));
            let d2 = nth(2, nx);
            let r3 = tail(tail(r1));
            if (d2 == d) {
                cons(vec![st, ins], r3)
            } else {
                cons(vec![vec![1, d2, d], st, ins], r3)
            }
        }
    } else if ((op == 135) &&
        (!((nth(2, ins) == 5) && (nth(3, ins) >= 16))) &&
        pairp(r1) &&
        (head(r1) == vec![145, 32, nth(1, ins), nth(1, ins)]) &&
        pairp(tail(r1))) {
        al_or(
            xa_be_x64_pp_try_drop_sext32(ins, tail(r1), lt_m, no_mv_ret_p),
            || xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p)
        )
    } else if ((op == 1) &&
        (!(nth(1, ins) == nth(2, ins))) &&
        pairp(r1) &&
        (head(r1) == vec![61, nth(1, ins)]) &&
        pairp(tail(r1)) &&
        (head(tail(r1)) == vec![28, nth(2, ins), nth(2, ins)]) &&
        pairp(tail(tail(r1))) &&
        (head(head(tail(tail(r1)))) == 140) &&
        ((nth(1, head(tail(tail(r1)))) == "s") || (nth(1, head(tail(tail(r1)))) == "l")) &&
        al_truthy(&({
            let neg = nth(1, ins);
            let x = nth(2, ins);
            let c = nth(2, head(tail(tail(r1))));
            let r4 = tail(tail(tail(r1)));
            if (!(c == x)) {
                if (!(c == neg)) {
                    if pairp(r4) {
                        if (head(r4) == vec![141, c]) {
                            if pairp(tail(r4)) {
                                if (head(tail(r4)) == vec![28, c, c]) {
                                    if pairp(tail(tail(r4))) {
                                        if (head(head(tail(tail(r4)))) == 1) {
                                            if (nth(2, head(tail(tail(r4)))) == x) {
                                                {
                                                    let dst = nth(1, head(tail(tail(r4))));
                                                    let r7 = tail(tail(tail(r4)));
                                                    if (!(dst == x)) {
                                                        if (!(dst == neg)) {
                                                            if (!(dst == c)) {
                                                                if pairp(r7) {
                                                                    if (head(r7) == vec![76, "ne", dst, neg]) {
                                                                        if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(r7), 16))) {
                                                                            if al_truthy(&(xa_be_x64_pp_r2_dead_p(c, tail(r7), lt_m, 40))) {
                                                                                xa_be_x64_pp_r2_dead_p(neg, tail(r7), lt_m, 40)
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
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let x = nth(2, ins);
        let r4 = tail(tail(tail(r1)));
        let dst = nth(1, head(tail(tail(r4))));
        let r8 = tail(tail(tail(tail(r4))));
        cons(vec![vec![76, "s", dst, x], vec![61, dst], vec![1, dst, x]], r8)
    } else if ((op == 14) &&
        (!(nth(1, ins) == nth(2, ins))) &&
        (!(nth(2, ins) == 4)) &&
        (nth(3, ins) >= -268435456) &&
        (nth(3, ins) <= 268435455)) {
        xa_be_x64_pp_try_lea_sib(ins, r1)
    } else if ((op == 1) &&
        (!(nth(1, ins) == nth(2, ins))) &&
        pairp(r1) &&
        al_truthy(&({
            let nx = head(r1);
            let nop = head(head(r1));
            let d = nth(1, ins);
            if (((nop == 22) && ((nth(1, nx) == d) || (nth(2, nx) == d))) ||
                    ((nop == 10) && (nth(1, nx) == d))) {
                xa_be_x64_pp_r2_dead_sr_p(d, tail(r1), lt_m, no_mv_ret_p, 96)
            } else {
                None
            }
        }))) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        let nx = head(r1);
        let nop = head(nx);
        if (nop == 10) {
            cons(vec![vec![10, s, nth(2, nx)]], tail(r1))
        } else {
            cons(
                vec![
                    vec![
                        22,
                        (if (nth(1, nx) == d) { s } else { nth(1, nx) }),
                        (if (nth(2, nx) == d) { s } else { nth(2, nx) })
                    ]
                ],
                tail(r1)
            )
        }
    } else if ((op == 120) &&
        al_truthy(&(xa_be_x64_pp_hi32_dead_wl(nth(1, ins), r1, None, HashMap::new(), lt_m, no_mv_ret_p, 128)))) {
        cons(vec![vec![42, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins)]], r1)
    } else if ((op == 145) &&
        (nth(1, ins) == 32) &&
        pairp(r1) &&
        al_truthy(&({
            let d = nth(2, ins);
            let s = nth(3, ins);
            let st = head(r1);
            let sop = head(st);
            if (!(d == 4)) {
                if (!(d == 5)) {
                    if (!(s == 4)) {
                        if (!(s == 5)) {
                            if (((sop == 43) && (nth(3, st) == d) && (!(nth(1, st) == d)) && (!(nth(2, st) == d))) ||
                                    ((sop == 136) && (nth(3, st) == d) && (!(nth(1, st) == d)))) {
                                xa_be_x64_pp_r2_dead_sr_p(d, tail(r1), lt_m, no_mv_ret_p, 96)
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
        }))) {
        let s = nth(3, ins);
        let st = head(r1);
        let sop = head(st);
        cons(
            vec![
                if (sop == 43) {
                    vec![43, nth(1, st), nth(2, st), s, xa_idx_disp(st)]
                } else {
                    vec![136, nth(1, st), nth(2, st), s]
                }
            ],
            tail(r1)
        )
    } else if ((op == 135) && pairp(r1) && (head(head(r1)) == 145) && (nth(1, head(r1)) == 32)) {
        xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p)
    } else if ((op == 1) && (!((xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p)).is_none()))) {
        xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p)
    } else if ((op == 140) &&
        al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
        pairp(r1) &&
        (head(r1) == vec![141, nth(2, ins)]) &&
        pairp(tail(r1)) &&
        (head(tail(r1)) == vec![28, nth(2, ins), nth(2, ins)])) {
        xa_be_x64_pp_try_setcc_cmov(nth(1, ins), nth(2, ins), tail(tail(r1)), lt_m, no_mv_ret_p)
    } else {
        None
    }
}

pub fn xa_be_x64_pp_try_r2_ex2(ins: Val, r1: Val, lt_m: Val, ref_m: Val, st32_m: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, None, 0, no_mv_ret_p)
}

pub fn xa_be_x64_pp_try_r2_ex(ins: Val, r1: Val, lt_m: Val, ref_m: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, None, None, 0, no_mv_ret_p)
}

pub fn xa_be_x64_pp_try_r2(ins: Val, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_try_r2_ex(ins, r1, lt_m, None, no_mv_ret_p)
}

/// Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
/// flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
/// 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
pub fn xa_be_x64_pp_r2_flags_dead_lt_p(xs: Val, lt_m: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else if al_truthy(&({
        let op = head(head(xs));
        (
            (op == 61) ||
            (
                (op == 21) ||
                (
                    (op == 9) ||
                    (
                        ((op == 34) || ((op == 35) || (op == 36))) &&
                        (numberp(nth(2, head(xs))) && ((nth(2, head(xs)) >= 1) && (nth(2, head(xs)) <= 63)))
                    )
                )
            )
        )
    })) {
        true
    } else if al_truthy(&({
        let op = head(head(xs));
        ((op == 7) || (op == 8))
    })) {
        let tl = (if lt_m.is_none() { None } else { lt_m.get(nth(1, head(xs))) });
        if tl.is_none() {
            None
        } else {
            xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, al_wrap((fuel - 1)))
        }
    } else if al_truthy(&({
        let op = head(head(xs));
        (
            (op == 0) ||
            (
                (op == 1) ||
                (
                    (op == 2) ||
                    (
                        (op == 3) ||
                        (
                            (op == 4) ||
                            (
                                (op == 14) ||
                                (
                                    (op == 19) ||
                                    (
                                        (op == 34) ||
                                        (
                                            (op == 35) ||
                                            (
                                                (op == 36) ||
                                                (
                                                    (op == 40) ||
                                                    (
                                                        (op == 41) ||
                                                        (
                                                            (op == 42) ||
                                                            (
                                                                (op == 43) ||
                                                                (
                                                                    (op == 44) ||
                                                                    (
                                                                        (op == 45) ||
                                                                        (
                                                                            (op == 51) ||
                                                                            (
                                                                                (op == 120) ||
                                                                                (
                                                                                    (op == 135) ||
                                                                                    (
                                                                                        (op == 136) ||
                                                                                        (
                                                                                            (op == 141) ||
                                                                                            (
                                                                                                (op == 143) ||
                                                                                                (
                                                                                                    (op == 145) ||
                                                                                                    (
                                                                                                        (op == 148) ||
                                                                                                        (
                                                                                                            (op == 187) ||
                                                                                                            (
                                                                                                                (op == 188) ||
                                                                                                                ((op == 191) || ((op == 245) || ((op == 246) || ((op == 247) || ((op == 248) || (op == 261))))))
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
    })) {
        xa_be_x64_pp_r2_flags_dead_lt_p(tail(xs), lt_m, al_wrap((fuel - 1)))
    } else {
        xa_be_x64_pp_flags_dead_p(xs, fuel)
    }
}

// local
fn xa_be_x64_pp_r2_flags_dead_p(xs: Val, fuel: i64) -> Val {
    xa_be_x64_pp_r2_flags_dead_lt_p(xs, None, fuel)
}

/// Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
/// (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
/// `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
// local
fn xa_be_x64_noreturn_rt0_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm == "rt_err_i32_rng") ||
            (
                (nm == "rt_err_u8_rng") ||
                (
                    (nm == "rt_prim_oob") ||
                    (
                        (nm == "rt_prim_oob_val") ||
                        (
                            (nm == "rt_div_zero") ||
                            (
                                (nm == "rt_sb_stack_err") ||
                                (
                                    (nm == "rt_gc_oom") ||
                                    (
                                        (nm == "rt_err_i64raw_ovf") ||
                                        (
                                            (nm == "rt_err_type") ||
                                            (
                                                (nm == "rt_err_type_val") ||
                                                (
                                                    (nm == "rt_err_not_num") ||
                                                    (
                                                        (nm == "rt_err_not_num_val") ||
                                                        (
                                                            (nm == "rt_err_pair") ||
                                                            (
                                                                (nm == "rt_err_pair_val") ||
                                                                (
                                                                    (nm == "rt_err_not_str") ||
                                                                    (
                                                                        (nm == "rt_err_not_str_val") ||
                                                                        (
                                                                            (nm == "rt_err_not_vec") ||
                                                                            (
                                                                                (nm == "rt_err_arity") ||
                                                                                (
                                                                                    (nm == "rt_err_notfn") ||
                                                                                    (
                                                                                        (nm == "rt_err_str_big") ||
                                                                                        ((nm == "rt_err_str_big_val") || ((nm == "rt_sb_cap_err") || (nm == "rt_sandbox_fuel_err")))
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

/// Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map).
// local
fn xa_be_x64_pp_r2_dead_wl(r: i64, xs: Val, wl: Val, seen: Val, lt_m: Val, single_ret_p: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        if wl.is_none() {
            true
        } else {
            xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, fuel)
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 2) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            ((op == 4) && (nth(1, ins) == r)) ||
            ((op == 1) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            ((op == 14) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            (((op == 135) || (op == 261)) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            (((op == 40) || (op == 42) || (op == 44) || (op == 120) || (op == 148)) &&
                (nth(1, ins) == r) &&
                (!(nth(2, ins) == r)) &&
                (!(nth(3, ins) == r))) ||
            ((op == 19) && (nth(1, ins) == r) && (!(r == 4))) ||
            (((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r)) ||
            ((op == 140) && (nth(2, ins) == r) && pairp(tail(xs)) && (head(tail(xs)) == vec![141, r]))) {
            if wl.is_none() {
                true
            } else {
                xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 19) && (!(nth(1, ins) == r)) && (!(r == 4))) {
            xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if (((op == 7) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
            if ((r == 4) || (r == 5)) {
                None
            } else if ((!(al_truthy(&(xa_be_x64_noreturn_rt0_p(nth(1, ins)))))) &&
                ((r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9))) {
                None
            } else if wl.is_none() {
                true
            } else {
                xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 7) || (op == 8)) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                let t1 = lt_m.get(lbl);
                if t1.is_none() {
                    None
                } else {
                    xa_be_x64_pp_r2_dead_wl(r, t1, wl, map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            }
        } else if (op == 0) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 50) || (op == 51) || (op == 191)) {
            xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if (op == 21) {
            if ((r == 6) ||
                (r == 7) ||
                (r == 9) ||
                (r == 10) ||
                (r == 11) ||
                (al_truthy(&(single_ret_p)) &&
                    ((r == 1) || (r == 8) || (al_eq(single_ret_p, sym("sr1")) && (r == 2))))) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                None
            }
        } else if (((op == 5) || (op == 6)) && (xa_list_len(wl) < 24)) {
            let lbl = nth(2, ins);
            if seen.contains_key(lbl) {
                xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            } else {
                let t1 = lt_m.get(lbl);
                if t1.is_none() {
                    None
                } else {
                    xa_be_x64_pp_r2_dead_wl(r, tail(xs), cons(t1, wl), map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            }
        } else if ((op == 5) || (op == 6) || (op == 9)) {
            None
        } else {
            let m = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((m >= 0) && ((m & al_wrap((1 << (r & 63)))) == 0)) {
                xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            } else {
                None
            }
        }
    }
}

// local
fn xa_be_x64_pp_r2_dead_p(r: i64, xs: Val, lt_m: Val, fuel: i64) -> Val {
    xa_be_x64_pp_r2_dead_wl(r, xs, None, HashMap::new(), lt_m, None, al_wrap((fuel * 3)))
}

pub fn xa_be_x64_pp_r2_dead_sr_p(r: i64, xs: Val, lt_m: Val, single_ret_p: Val, fuel: i64) -> Val {
    xa_be_x64_pp_r2_dead_wl(r, xs, None, HashMap::new(), lt_m, single_ret_p, al_wrap((fuel * 3)))
}

/// Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead.
// local
fn xa_be_x64_pp_drop_dup_x15(s: i64, xs: Val, fuel: i64, mid: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 152) &&
            (nth(1, ins) == 15) &&
            (nth(2, ins) == s) &&
            al_truthy(&(xa_be_x64_pp_xmm_hi_dead_m(32768, tail(xs), 16)))) {
            cons(mid, tail(xs))
        } else if (((op == 95) || (op == 97)) && (!(nth(1, ins) == 15)) && (!(nth(1, ins) == s))) {
            xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        } else if (((op == 86) ||
                (op == 87) ||
                (op == 88) ||
                (op == 89) ||
                (op == 90) ||
                (op == 94) ||
                (op == 99) ||
                (op == 100) ||
                (op == 101) ||
                (op == 102) ||
                (op == 152) ||
                (op == 194) ||
                (op == 208) ||
                (op == 209) ||
                (op == 262)) &&
            (!(nth(1, ins) == 15)) &&
            (!(nth(1, ins) == s))) {
            xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        } else if ((op == 96) || (op == 98)) {
            xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        } else {
            None
        }
    }
}

/// Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
/// succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
// local
fn xa_be_x64_pp_xmm_hi_dead_m(mk: i64, xs: Val, fuel: i64) -> Val {
    if (mk == 0) {
        true
    } else if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 95) || (op == 97)) {
            xa_be_x64_pp_xmm_hi_dead_m((mk & (65535 ^ al_wrap((1 << (nth(1, ins) & 63))))), tail(xs), al_wrap((fuel - 1)))
        } else if (op == 152) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let db = al_wrap((1 << (d & 63)));
            let sb = al_wrap((1 << (s & 63)));
            let mk1 = (if (!((mk & sb) == 0)) { (mk | db) } else { (mk & (65535 ^ db)) });
            xa_be_x64_pp_xmm_hi_dead_m(mk1, tail(xs), al_wrap((fuel - 1)))
        } else if ((op == 86) ||
            (op == 87) ||
            (op == 88) ||
            (op == 89) ||
            (op == 90) ||
            (op == 94) ||
            (op == 96) ||
            (op == 262)) {
            xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        } else if (op == 101) {
            let db = al_wrap((1 << (nth(1, ins) & 63)));
            xa_be_x64_pp_xmm_hi_dead_m((mk & (65535 ^ db)), tail(xs), al_wrap((fuel - 1)))
        } else if ((op == 99) || (op == 100) || (op == 102) || (op == 194) || (op == 208) || (op == 209)) {
            if (!((mk & (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))) == 0)) {
                None
            } else {
                xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
            }
        } else if (op == 98) {
            if (!((mk & al_wrap((1 << (nth(3, ins) & 63)))) == 0)) {
                None
            } else {
                xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 0) || (op == 50) || (op == 51) || (op == 191)) {
            xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged.
pub fn xa_be_x64_pp_r2_loop_ex3(xs: Val, lt_m: Val, ref_m: Val, st32_m: Val, lpos_m: Val, cur_i: i64, single_ret_p: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { None }), chg)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let dead_sc = if (head(ins) == 140) {
            if pairp(r1) {
                if (head(head(r1)) == 141) {
                    if (nth(2, ins) == nth(1, head(r1))) {
                        xa_be_x64_pp_r2_dead_sr_p(nth(2, ins), tail(r1), lt_m, single_ret_p, 40)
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
        };
        if al_truthy(&(dead_sc)) {
            xa_be_x64_pp_r2_loop_ex3(tail(r1), lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + 2)), single_ret_p, acc, true)
        } else {
            let m = xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, lpos_m, cur_i, single_ret_p);
            if (!m.is_none()) {
                xa_be_x64_pp_r2_loop_ex3(tail(m), lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + xa_be_x64_pp_r2_adv_cnt(xs, tail(m), 0))), single_ret_p, append(head(m), acc), true)
            } else {
                xa_be_x64_pp_r2_loop_ex3(r1, lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + 1)), single_ret_p, cons(ins, acc), chg)
            }
        }
    }
}

// local
fn xa_be_x64_pp_r2_adv_cnt(xs: Val, tail_2: Val, k: i64) -> i64 {
    if (xs.is_none() || al_eq(xs, tail_2)) {
        k
    } else {
        xa_be_x64_pp_r2_adv_cnt(tail(xs), tail_2, al_wrap((k + 1)))
    }
}

pub fn xa_be_x64_pp_r2_loop_ex2(xs: Val, lt_m: Val, ref_m: Val, st32_m: Val, single_ret_p: Val, acc: Val, chg: Val) -> Val {
    xa_be_x64_pp_r2_loop_ex3(xs, lt_m, ref_m, st32_m, None, 0, single_ret_p, acc, chg)
}

pub fn xa_be_x64_pp_r2_loop_ex(xs: Val, lt_m: Val, ref_m: Val, single_ret_p: Val, acc: Val, chg: Val) -> Val {
    xa_be_x64_pp_r2_loop_ex2(xs, lt_m, ref_m, None, single_ret_p, acc, chg)
}

pub fn xa_be_x64_pp_r2_loop(xs: Val, lt_m: Val, acc: Val, chg: Val) -> Val {
    xa_be_x64_pp_r2_loop_ex(xs, lt_m, None, None, acc, chg)
}

// local
fn xa_be_x64_hb_pure_op_p(op: i64) -> Val {
    (
        (op == 1) ||
        (
            (op == 2) ||
            (
                (op == 4) ||
                (
                    (op == 10) ||
                    (
                        (op == 11) ||
                        (
                            (op == 12) ||
                            (
                                (op == 13) ||
                                (
                                    (op == 14) ||
                                    (
                                        (op == 22) ||
                                        (
                                            (op == 23) ||
                                            (
                                                (op == 24) ||
                                                (
                                                    (op == 25) ||
                                                    (
                                                        (op == 26) ||
                                                        (
                                                            (op == 27) ||
                                                            (
                                                                (op == 28) ||
                                                                (
                                                                    (op == 263) ||
                                                                    (
                                                                        (op == 34) ||
                                                                        (
                                                                            (op == 35) ||
                                                                            (
                                                                                (op == 36) ||
                                                                                (
                                                                                    (op == 38) ||
                                                                                    (
                                                                                        (op == 40) ||
                                                                                        (
                                                                                            (op == 42) ||
                                                                                            (
                                                                                                (op == 44) ||
                                                                                                (
                                                                                                    (op == 61) ||
                                                                                                    (
                                                                                                        (op == 62) ||
                                                                                                        (
                                                                                                            (op == 120) ||
                                                                                                            (
                                                                                                                (op == 135) ||
                                                                                                                ((op == 140) || ((op == 141) || ((op == 143) || ((op == 261) || ((op == 145) || (op == 148))))))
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

/// Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them.
// local
fn xa_be_x64_hb_ind_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let m1 = (if ((op == 47) || (op == 17)) { map_put(m, nth(1, ins), true) } else { (if ((op == 15) || (op == 16) || (op == 180)) { map_put(m, nth(2, ins), true) } else { m }) });
        xa_be_x64_hb_ind_lbls(tail(xs), m1)
    }
}

/// Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
/// Returns `(list d s rev-P post-copy)` or nil.
// local
fn xa_be_x64_hb_match_hdr(lbl: Val, xs: Val, rem: i64, rev_p: Val, lt_m: Val, ref_m: Val, ind_m: Val, no_mv_ret_p: Val, unref_ok_p: Val) -> Val {
    if (xs.is_none() || (rem < 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 1) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5)) &&
            al_truthy(&(xa_be_x64_hb_p_ok(rev_p, nth(1, ins), nth(2, ins), lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p))) &&
            al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(nth(2, ins), tail(xs), lt_m, no_mv_ret_p, 96)))) {
            vec![nth(1, ins), nth(2, ins), rev_p, tail(xs)]
        } else if ((rem > 0) &&
            (al_truthy(&(xa_be_x64_hb_pure_op_p(op))) ||
                (op == 5) ||
                (op == 6) ||
                (op == 51) ||
                (op == 191) ||
                (al_truthy(&(unref_ok_p)) &&
                    (op == 0) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
                    (!(ref_m.contains_key(nth(1, ins)))) &&
                    (!(ind_m.contains_key(nth(1, ins))))))) {
            xa_be_x64_hb_match_hdr(lbl, tail(xs), al_wrap((rem - 1)), cons(ins, rev_p), lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_hb_p_ok(rev_p: Val, d: i64, s: i64, lbl: Val, lt_m: Val, ref_m: Val, ind_m: Val, no_mv_ret_p: Val, unref_ok_p: Val) -> Val {
    if rev_p.is_none() {
        true
    } else {
        let ins = head(rev_p);
        let op = head(ins);
        let dsm = (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))));
        if ((op == 51) || (op == 191)) {
            xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        } else if (al_truthy(&(unref_ok_p)) &&
            (op == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(ref_m.contains_key(nth(1, ins)))) &&
            (!(ind_m.contains_key(nth(1, ins))))) {
            xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        } else if ((op == 5) || (op == 6)) {
            let t0 = nth(2, ins);
            let txs = lt_m.get(t0);
            if ((!(t0 == lbl)) &&
                (!txs.is_none()) &&
                al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, txs, lt_m, no_mv_ret_p, 64)))) {
                xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_hb_pure_op_p(op))) {
            let m = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((m >= 0) && ((m & dsm) == 0)) {
                xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil.
// local
fn xa_be_x64_hb_match_bounce(xs: Val, d: i64, s: i64, lbl: Val, rem: i64, rev_q: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && (nth(2, ins) == lbl)) {
            vec![rev_q, ins, tail(xs)]
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == lbl)) {
            vec![rev_q, ins, tail(xs)]
        } else if ((rem > 0) &&
            al_truthy(&(xa_be_x64_hb_pure_op_p(op))) &&
            al_truthy(&({
                let m = xa_be_x64_ccw_ins_gpr_mask(ins);
                ((m >= 0) && ((m & (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))) == 0))
            }))) {
            xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, al_wrap((rem - 1)), cons(ins, rev_q))
        } else {
            None
        }
    }
}

/// True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site.
// local
fn xa_be_x64_hb_has_bounce_p(xs: Val, d: i64, s: i64, lbl: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        if ((head(ins) == 1) &&
            (nth(1, ins) == s) &&
            (nth(2, ins) == d) &&
            (!((xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, 2, None)).is_none()))) {
            true
        } else {
            xa_be_x64_hb_has_bounce_p(tail(xs), d, s, lbl)
        }
    }
}

/// Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site.
// local
fn xa_be_x64_hb_find(xs: Val, full_ir: Val, seen_any: i64, lt_m: Val, ref_m: Val, ind_m: Val, done_m: Val, no_mv_ret_p: Val, unref_ok_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        if ((head(ins) == 0) &&
            (seen_any > 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(ind_m.contains_key(nth(1, ins)))) &&
            (!(done_m.contains_key(nth(1, ins))))) {
            let lbl = nth(1, ins);
            let hm = xa_be_x64_hb_match_hdr(lbl, tail(xs), 5, None, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p);
            if ((!hm.is_none()) &&
                al_truthy(&(xa_be_x64_hb_has_bounce_p(full_ir, nth(0, hm), nth(1, hm), lbl)))) {
                cons(lbl, hm)
            } else {
                xa_be_x64_hb_find(tail(xs), full_ir, 1, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p)
            }
        } else {
            xa_be_x64_hb_find(tail(xs), full_ir, 1, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p)
        }
    }
}

/// Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
/// Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
// local
fn xa_be_x64_hb_rw_p(ps: Val, d: i64, s: i64, lbl: Val, k: i64, lt_m: Val, no_mv_ret_p: Val, p_acc: Val, stubs_acc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(p_acc), reverse(stubs_acc))
    } else {
        let ins = head(ps);
        let op = head(ins);
        if (((op == 5) || (op == 6)) &&
            (!(al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(s, lt_m.get(nth(2, ins)), lt_m, no_mv_ret_p, 64)))))) {
            let flbl = concat(".L", lbl.to_string(), "_r15hbf", k.to_string());
            if lt_m.contains_key(flbl) {
                None
            } else {
                let nins = vec![5, nth(1, ins), flbl];
                let st = vec![vec![7, nth(2, ins)], vec![1, s, d], vec![0, flbl]];
                xa_be_x64_hb_rw_p(tail(ps), d, s, lbl, al_wrap((k + 1)), lt_m, no_mv_ret_p, cons(nins, p_acc), xa_append_fast(st, stubs_acc))
            }
        } else {
            xa_be_x64_hb_rw_p(tail(ps), d, s, lbl, k, lt_m, no_mv_ret_p, cons(ins, p_acc), stubs_acc)
        }
    }
}

/// Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`.
// local
fn xa_be_x64_hb_rw_hdr(xs: Val, lbl: Val, lbl_in: Val, d: i64, s: i64, plen: i64, new_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((head(ins) == 0) && (nth(1, ins) == lbl)) {
            let after = xa_be_x64_hb_drop_n(tail(xs), al_wrap((plen + 1)));
            let hdr = xa_append_fast(vec![ins, vec![1, d, s], vec![51], vec![0, lbl_in]], new_p);
            xa_append_fast(reverse(acc), xa_append_fast(hdr, after))
        } else {
            xa_be_x64_hb_rw_hdr(tail(xs), lbl, lbl_in, d, s, plen, new_p, cons(ins, acc))
        }
    }
}

// local
fn xa_be_x64_hb_drop_n(xs: Val, n: i64) -> Val {
    if ((n <= 0) || xs.is_none()) {
        xs
    } else {
        xa_be_x64_hb_drop_n(tail(xs), al_wrap((n - 1)))
    }
}

/// Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`.
// local
fn xa_be_x64_hb_widen_ins(ins: Val) -> Val {
    let op = head(ins);
    if (op == 6) {
        vec![5, nth(1, ins), nth(2, ins)]
    } else if (op == 8) {
        vec![7, nth(1, ins)]
    } else {
        ins
    }
}

/// Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches.
// local
fn xa_be_x64_hb_rw_bounces(xs: Val, d: i64, s: i64, lbl: Val, lbl_in: Val, lt_m: Val, no_mv_ret_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((head(ins) == 1) && (nth(1, ins) == s) && (nth(2, ins) == d)) {
            let bm = xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, 2, None);
            if bm.is_none() {
                xa_be_x64_hb_rw_bounces(tail(xs), d, s, lbl, lbl_in, lt_m, no_mv_ret_p, cons(ins, acc))
            } else {
                let rev_q = nth(0, bm);
                let jins = nth(1, bm);
                let rest = nth(2, bm);
                let jop = head(jins);
                let nj = (if ((jop == 5) || (jop == 6)) { vec![5, nth(1, jins), lbl_in] } else { vec![7, lbl_in] });
                let need_sink = (
                    ((jop == 5) || (jop == 6)) &&
                    (!(al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(s, rest, lt_m, no_mv_ret_p, 64)))))
                );
                let a1 = xa_append_fast(rev_q, acc);
                let a2 = cons(nj, a1);
                let a3 = (if al_truthy(&(need_sink)) { cons(vec![1, s, d], a2) } else { a2 });
                xa_be_x64_hb_rw_bounces(rest, d, s, lbl, lbl_in, lt_m, no_mv_ret_p, a3)
            }
        } else {
            xa_be_x64_hb_rw_bounces(tail(xs), d, s, lbl, lbl_in, lt_m, no_mv_ret_p, cons(xa_be_x64_hb_widen_ins(ins), acc))
        }
    }
}

/// True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into.
// local
fn xa_be_x64_hb_ends_term_p(xs: Val, last_op: Val, last_arg: Val) -> Val {
    if xs.is_none() {
        if (last_op == 21) {
            true
        } else {
            if (last_op == 7) {
                true
            } else {
                if (last_op == 8) {
                    true
                } else {
                    (if (last_op == 9) { xa_be_x64_noreturn_rt_p(last_arg) } else { None })
                }
            }
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 50) ||
            (op == 51) ||
            (op == 191) ||
            ((op == 75) && (last_op == 9) && al_truthy(&(xa_be_x64_noreturn_rt_p(last_arg))))) {
            xa_be_x64_hb_ends_term_p(tail(xs), last_op, last_arg)
        } else {
            xa_be_x64_hb_ends_term_p(tail(xs), op, (if pairp(tail(ins)) { nth(1, ins) } else { None }))
        }
    }
}

// local
fn xa_be_x64_pp_r2_hdr_bounce_loop(ir: Val, no_mv_ret_p: Val, unref_ok_p: Val, done_m: Val, rem: i64) -> Val {
    if ((rem <= 0) || ir.is_none()) {
        ir
    } else {
        let lt_m = xa_be_x64_pp_lbl_tails(ir, HashMap::new());
        let ref_m = xa_be_x64_pp_ref_lbls(ir, HashMap::new());
        let ind_m = xa_be_x64_hb_ind_lbls(ir, HashMap::new());
        let hit = xa_be_x64_hb_find(ir, ir, 0, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p);
        if hit.is_none() {
            ir
        } else {
            let lbl = nth(0, hit);
            let d = nth(1, hit);
            let s = nth(2, hit);
            let rev_p = nth(3, hit);
            let lbl_in = concat(".L", lbl.to_string(), "_r15hb");
            if lt_m.contains_key(lbl_in) {
                xa_be_x64_pp_r2_hdr_bounce_loop(ir, no_mv_ret_p, unref_ok_p, map_put(done_m, lbl, true), al_wrap((rem - 1)))
            } else {
                let pr = xa_be_x64_hb_rw_p(reverse(rev_p), d, s, lbl, 0, lt_m, no_mv_ret_p, None, None);
                if (pr.is_none() || (pairp(tail(pr)) && (!(al_truthy(&(xa_be_x64_hb_ends_term_p(ir, -1, None))))))) {
                    xa_be_x64_pp_r2_hdr_bounce_loop(ir, no_mv_ret_p, unref_ok_p, map_put(done_m, lbl, true), al_wrap((rem - 1)))
                } else {
                    let ir1 = xa_be_x64_hb_rw_hdr(ir, lbl, lbl_in, d, s, xa_list_len(rev_p), head(pr), None);
                    let ir1b = (if tail(pr).is_none() { ir1 } else { xa_append_fast(ir1, tail(pr)) });
                    let lt1 = xa_be_x64_pp_lbl_tails(ir1b, HashMap::new());
                    let ir2 = xa_be_x64_hb_rw_bounces(ir1b, d, s, lbl, lbl_in, lt1, no_mv_ret_p, None);
                    xa_be_x64_pp_r2_hdr_bounce_loop(ir2, no_mv_ret_p, unref_ok_p, map_put(map_put(done_m, lbl, true), lbl_in, true), al_wrap((rem - 1)))
                }
            }
        }
    }
}

/// Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead.
// local
fn xa_be_x64_pp_try_mul2k1(ins: Val, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    if ((!(nth(1, ins) == nth(2, ins))) &&
        (!(nth(1, ins) == 4)) &&
        (!(nth(1, ins) == 5)) &&
        pairp(r1) &&
        (head(head(r1)) == 34) &&
        (nth(1, head(r1)) == nth(1, ins)) &&
        numberp(nth(2, head(r1))) &&
        (nth(2, head(r1)) >= 4) &&
        (nth(2, head(r1)) <= 16) &&
        pairp(tail(r1)) &&
        (head(head(tail(r1))) == 23) &&
        (nth(1, head(tail(r1))) == nth(2, ins)) &&
        (nth(2, head(tail(r1))) == nth(1, ins)) &&
        al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(tail(r1)), 16))) &&
        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(nth(1, ins), tail(tail(r1)), lt_m, no_mv_ret_p, 40)))) {
        cons(
            vec![vec![77, nth(2, ins), nth(2, ins), al_wrap((al_wrap((1 << (nth(2, head(r1)) & 63))) + 1))]],
            tail(tail(r1))
        )
    } else {
        None
    }
}

/// Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs.
// local
fn xa_be_x64_pp_cmov_scan(xs: Val, um: Val, cm: Val, no_mv_ret_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if ((op == 21) && rest.is_none()) {
            cons(um, cm)
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 18) ||
            (op == 19) ||
            (op == 21)) {
            None
        } else {
            let m = xa_be_x64_ccw_ins_gpr_mask(ins);
            if (m < 0) {
                None
            } else {
                let um1 = (um | m);
                let cm1 = if ((op == 4) &&
                        (nth(1, ins) == 11) &&
                        numberp(nth(2, ins)) &&
                        al_truthy(&(xa_be_x64_i32_fits(nth(2, ins)))) &&
                        pairp(rest) &&
                        (head(head(rest)) == 76) &&
                        (nth(3, head(rest)) == 11) &&
                        (!(nth(2, head(rest)) == 11)) &&
                        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(11, tail(rest), HashMap::new(), no_mv_ret_p, 48)))) {
                    {
                        let k = nth(2, ins);
                        map_put(cm, k, al_wrap(((if cm.contains_key(k) { cm.get(k) } else { 0 }) + 1)))
                    }
                } else {
                    cm
                };
                xa_be_x64_pp_cmov_scan(rest, um1, cm1, no_mv_ret_p)
            }
        }
    }
}

/// Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`.
// local
fn xa_be_x64_pp_cmov_assign(ks: Val, cm: Val, um: Val, cands: Val, fd_p: Val, krm: Val, inits: Val) -> Val {
    if (ks.is_none() || cands.is_none()) {
        cons(krm, inits)
    } else {
        let k = head(ks);
        if (cm.get(k) < 2) {
            xa_be_x64_pp_cmov_assign(tail(ks), cm, um, cands, fd_p, krm, inits)
        } else {
            let u = head(cands);
            if (!((um & al_wrap((1 << (u & 63)))) == 0)) {
                xa_be_x64_pp_cmov_assign(ks, cm, um, tail(cands), fd_p, krm, inits)
            } else {
                let init_i = (if ((k == 0) && al_truthy(&(fd_p))) { vec![163, u, u] } else { vec![4, u, k] });
                xa_be_x64_pp_cmov_assign(tail(ks), cm, um, tail(cands), fd_p, map_put(krm, k, u), cons(init_i, inits))
            }
        }
    }
}

/// Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`.
// local
fn xa_be_x64_pp_cmov_rw(xs: Val, krm: Val, no_mv_ret_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if ((op == 4) &&
            (nth(1, ins) == 11) &&
            krm.contains_key(nth(2, ins)) &&
            pairp(rest) &&
            (head(head(rest)) == 76) &&
            (nth(3, head(rest)) == 11) &&
            (!(nth(2, head(rest)) == 11)) &&
            al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(11, tail(rest), HashMap::new(), no_mv_ret_p, 48)))) {
            let ci = head(rest);
            let u = krm.get(nth(2, ins));
            xa_be_x64_pp_cmov_rw(tail(rest), krm, no_mv_ret_p, cons(vec![76, nth(1, ci), nth(2, ci), u], acc))
        } else {
            xa_be_x64_pp_cmov_rw(rest, krm, no_mv_ret_p, cons(ins, acc))
        }
    }
}

/// Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs.
// local
fn xa_be_x64_pp_hoist_cmov_consts(ir: Val, no_mv_ret_p: Val) -> Val {
    if (ir.is_none() || (!(head(head(ir)) == 0)) || tail(ir).is_none()) {
        ir
    } else {
        let hdr = head(ir);
        let body = tail(ir);
        let sc = xa_be_x64_pp_cmov_scan(body, 0, HashMap::new(), no_mv_ret_p);
        if (sc.is_none() || (tail(sc).len() == 0)) {
            ir
        } else {
            let cands = (if al_truthy(&(no_mv_ret_p)) { vec![9, 8, 10] } else { vec![9, 10] });
            let fd_p = xa_be_x64_pp_r2_flags_dead_p(body, 16);
            let asg = xa_be_x64_pp_cmov_assign(map_keys(tail(sc)), tail(sc), head(sc), cands, fd_p, HashMap::new(), None);
            if (head(asg).len() == 0) {
                ir
            } else {
                cons(hdr, xa_rev_prepend(tail(asg), xa_be_x64_pp_cmov_rw(body, head(asg), no_mv_ret_p, None)))
            }
        }
    }
}

/// R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
/// Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
/// flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
pub fn xa_be_x64_lv_fold_cmov_bool(ins: Val, rem: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let d = nth(1, ins);
    let k1 = nth(2, ins);
    if ((d == 4) ||
        (d == 5) ||
        (!((k1 == 0) || (k1 == 1))) ||
        out.is_none() ||
        tail(out).is_none() ||
        tail(tail(out)).is_none()) {
        None
    } else {
        let ci = nth(0, out);
        let cop = head(ci);
        let ti = nth(1, out);
        let top = head(ti);
        let mi = nth(2, out);
        let lmi = nth(2, out_lives);
        let treg = (if (top == 4) { nth(1, ti) } else { -1 });
        let k2 = (if (top == 4) { nth(2, ti) } else { -1 });
        if (((cop == 10) || (cop == 22) || (cop == 28)) &&
            (!(nth(1, ci) == d)) &&
            ((cop == 10) || (!(nth(2, ci) == d))) &&
            (treg >= 0) &&
            (!(treg == d)) &&
            (!(treg == 4)) &&
            (!(treg == 5)) &&
            (k2 == (if (k1 == 0) { 1 } else { 0 })) &&
            (head(mi) == 76) &&
            (nth(2, mi) == d) &&
            (nth(3, mi) == treg) &&
            al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, mi)))) &&
            ((lmi & 65536) == 0) &&
            ((lmi & al_wrap((1 << (treg & 63)))) == 0)) {
            let cc = nth(1, mi);
            let ncc = (if (k1 == 0) { cc } else { xa_be_x64_invert_cc(cc) });
            let tail_o0 = tail(tail(tail(out)));
            let tail_l0 = tail(tail(tail(out_lives)));
            let drop_sx = (pairp(tail_o0) && (head(tail_o0) == vec![145, 32, d, d]));
            let tail_o = (if al_truthy(&(drop_sx)) { tail(tail_o0) } else { tail_o0 });
            let tail_l = (if al_truthy(&(drop_sx)) { tail(tail_l0) } else { tail_l0 });
            let l_end = (if al_truthy(&(drop_sx)) { head(tail_l0) } else { lmi });
            let i3 = vec![141, d];
            let l3 = xa_be_x64_lv_step(i3, l_end, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let i2 = vec![140, ncc, d];
            let l2 = xa_be_x64_lv_step(i2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let l1 = xa_be_x64_lv_step(ci, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, l1, cons(ci, cons(i2, cons(i3, tail_o))), cons(l2, cons(l3, cons(l_end, tail_l)))]
        } else {
            None
        }
    }
}

/// R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
///   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
///   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
pub fn xa_be_x64_lv_fold_bt_mask(ins: Val, rem: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let treg = nth(1, ins);
    let sreg = nth(2, ins);
    if ((treg == sreg) || (treg == 4) || (treg == 5) || (sreg == 4) || (sreg == 5) || out.is_none()) {
        None
    } else {
        let i0 = nth(0, out);
        let o0 = head(i0);
        let l0 = nth(0, out_lives);
        if ((((o0 == 10) && (nth(1, i0) == treg)) ||
                (((o0 == 22) || (o0 == 28)) && ((nth(1, i0) == treg) || (nth(2, i0) == treg)))) &&
            ((l0 & al_wrap((1 << (treg & 63)))) == 0)) {
            let nci = if (o0 == 10) {
                vec![10, sreg, nth(2, i0)]
            } else {
                vec![
                    o0,
                    (if (nth(1, i0) == treg) { sreg } else { nth(1, i0) }),
                    (if (nth(2, i0) == treg) { sreg } else { nth(2, i0) })
                ]
            };
            let nl = xa_be_x64_lv_step(nci, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nl, cons(nci, tail(out)), out_lives]
        } else if (tail(out).is_none() || tail(tail(out)).is_none()) {
            None
        } else {
            let i1 = i0;
            let has_xor = (
                (head(nth(1, out)) == 33) &&
                (
                    (nth(1, nth(1, out)) == treg) &&
                    (numberp(nth(2, nth(1, out))) && pairp(tail(tail(tail(out)))))
                )
            );
            let kval = (if al_truthy(&(has_xor)) { nth(2, nth(1, out)) } else { 0 });
            let i_cmp = (if al_truthy(&(has_xor)) { nth(2, out) } else { nth(1, out) });
            let i_jcc = (if al_truthy(&(has_xor)) { nth(3, out) } else { nth(2, out) });
            let l_jcc = (if al_truthy(&(has_xor)) { nth(3, out_lives) } else { nth(2, out_lives) });
            let mval = if ((head(i1) == 31) && (nth(1, i1) == treg) && numberp(nth(2, i1))) {
                nth(2, i1)
            } else {
                -1
            };
            let cval = if ((head(i_cmp) == 10) && (nth(1, i_cmp) == treg) && numberp(nth(2, i_cmp))) {
                nth(2, i_cmp)
            } else {
                -1
            };
            let cc = (if (head(i_jcc) == 5) { nth(1, i_jcc) } else { "" });
            let l_tgt = if (head(i_jcc) == 5) {
                xa_be_x64_lv_tgt_in(nth(2, i_jcc), lbl_to_bid, live_in_m)
            } else {
                -1
            };
            let l_both = (if (l_tgt >= 0) { (l_jcc | l_tgt) } else { -1 });
            if (!(((mval == 7) || (mval == 15)) &&
                (kval >= 0) &&
                (kval <= mval) &&
                (cval >= 1) &&
                (cval <= mval) &&
                ((cc == "b") || (cc == "ae")) &&
                (l_both >= 0) &&
                ((l_both & 65536) == 0) &&
                ((l_both & al_wrap((1 << (treg & 63)))) == 0))) {
                None
            } else {
                let ml = xa_be_x64_pp_bt_lowmask(0, mval, kval, cval, 0);
                let full = (if (mval == 7) { 255 } else { 65535 });
                let lim = (if (mval == 7) { 16 } else { 4096 });
                let mul = (if (mval == 7) { 72340172838076673 } else { 281479271743489 });
                let inv = (ml ^ full);
                let use_inv = ((ml >= lim) && (inv < lim));
                let fits = (if (ml < lim) { true } else { use_inv });
                if (!al_truthy(&(fits))) {
                    None
                } else {
                    let mask = al_wrap(((if al_truthy(&(use_inv)) { inv } else { ml }) * mul));
                    let ncc = (if al_truthy(&(use_inv)) { xa_be_x64_invert_cc(cc) } else { cc });
                    let tail_o = (if al_truthy(&(has_xor)) { tail(tail(tail(tail(out)))) } else { tail(tail(tail(out))) });
                    let tail_l = if al_truthy(&(has_xor)) {
                        tail(tail(tail(tail(out_lives))))
                    } else {
                        tail(tail(tail(out_lives)))
                    };
                    let jnew = vec![5, ncc, nth(2, i_jcc)];
                    let lj = xa_be_x64_lv_step(jnew, l_jcc, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    let ibt = vec![263, treg, sreg];
                    let lbt = xa_be_x64_lv_step(ibt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    let imv = vec![4, treg, mask];
                    let lmv = xa_be_x64_lv_step(imv, lbt, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    vec![rem, lmv, cons(imv, cons(ibt, cons(jnew, tail_o))), cons(lbt, cons(lj, cons(l_jcc, tail_l)))]
                }
            }
        }
    }
}

pub fn xa_be_x64_pp_r2_pass_ex4(ir: Val, no_mv_ret_p: Val, unref_ok_p: Val, hb_lbl_ok_p: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let lt1 = xa_be_x64_pp_lbl_tails(ir, HashMap::new());
        let rf1 = if ((!al_truthy(&(unref_ok_p))) || al_truthy(&(xa_be_x64_pp_has_indirect_lbl_p(ir)))) {
            None
        } else {
            xa_be_x64_pp_ref_lbls(ir, HashMap::new())
        };
        let st1 = xa_be_x64_pp_st32_disps(ir, HashMap::new());
        let pm1 = xa_be_x64_pp_lbl_pos(ir, 0, HashMap::new());
        let lp1 = cons(pm1, xa_be_x64_pp_bk_hdrs(ir, 0, pm1, HashMap::new()));
        let r1 = xa_be_x64_pp_r2_loop_ex3(ir, lt1, rf1, st1, lp1, 0, no_mv_ret_p, None, None);
        let ir_mid = if (!al_truthy(&(tail(r1)))) {
            ir
        } else {
            {
                let ir1 = head(r1);
                let rf2 = if ((!al_truthy(&(unref_ok_p))) || al_truthy(&(xa_be_x64_pp_has_indirect_lbl_p(ir1)))) {
                    None
                } else {
                    xa_be_x64_pp_ref_lbls(ir1, HashMap::new())
                };
                let st2 = xa_be_x64_pp_st32_disps(ir1, HashMap::new());
                let pm2 = xa_be_x64_pp_lbl_pos(ir1, 0, HashMap::new());
                let lp2 = cons(pm2, xa_be_x64_pp_bk_hdrs(ir1, 0, pm2, HashMap::new()));
                let r2 = xa_be_x64_pp_r2_loop_ex3(ir1, xa_be_x64_pp_lbl_tails(ir1, HashMap::new()), rf2, st2, lp2, 0, no_mv_ret_p, None, None);
                if al_truthy(&(tail(r2))) {
                    head(r2)
                } else {
                    ir1
                }
            }
        };
        let ir_hb = xa_be_x64_pp_r2_hdr_bounce_loop(ir_mid, no_mv_ret_p, hb_lbl_ok_p, HashMap::new(), 4);
        let ir_hc = xa_be_x64_pp_hoist_cmov_consts(ir_hb, no_mv_ret_p);
        xa_be_x64_pp_hoist_bt_mask(ir_hc, no_mv_ret_p)
    }
}

pub fn xa_be_x64_pp_r2_pass_ex3(ir: Val, no_mv_ret_p: Val, unref_ok_p: Val) -> Val {
    xa_be_x64_pp_r2_pass_ex4(ir, no_mv_ret_p, unref_ok_p, unref_ok_p)
}

/// Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller).
pub fn xa_be_x64_pp_r2_pass_ex(ir: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_r2_pass_ex3(ir, no_mv_ret_p, None)
}

pub fn xa_be_x64_pp_r2_pass(ir: Val) -> Val {
    xa_be_x64_pp_r2_pass_ex3(ir, None, None)
}

/// Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
/// flags are dead; returns `(cons rev-emitted rest)` or nil.
// local
fn xa_be_x64_pp_try_setcc_cmov(cc: Val, c: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_scm_loop(cc, c, xs, 0, None, lt_m, no_mv_ret_p)
}

/// Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS).
// local
fn xa_be_x64_pp_scm_loop(cc: Val, c: i64, xs: Val, k: i64, mid: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 76) &&
            ((nth(1, ins) == "ne") || (nth(1, ins) == "e")) &&
            (!(nth(2, ins) == c)) &&
            (!(nth(3, ins) == c)) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(xs), 16)))) {
            let ecc = (if (nth(1, ins) == "ne") { cc } else { xa_be_x64_invert_cc(cc) });
            let c_dead = al_or(
                xa_be_x64_pp_overwrites_soon_sr_p(c, tail(xs), lt_m, 28, None),
                || xa_be_x64_pp_r2_dead_sr_p(c, tail(xs), lt_m, no_mv_ret_p, 40)
            );
            if al_truthy(&(c_dead)) {
                cons(cons(vec![76, ecc, nth(2, ins), nth(3, ins)], mid), tail(xs))
            } else {
                cons(
                    cons(
                        vec![76, ecc, nth(2, ins), nth(3, ins)],
                        xa_append_fast(mid, vec![vec![141, c], vec![140, cc, c]])
                    ),
                    tail(xs)
                )
            }
        } else if ((k < 2) &&
            (((op == 1) && (!(nth(1, ins) == c)) && (!(nth(2, ins) == c))) ||
                ((op == 4) && (!(nth(1, ins) == c))))) {
            xa_be_x64_pp_scm_loop(cc, c, tail(xs), al_wrap((k + 1)), cons(ins, mid), lt_m, no_mv_ret_p)
        } else {
            None
        }
    }
}

/// Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
/// the following instruction(s) produce bit-identical results & flags:
///   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
///   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
///   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
// local
fn xa_be_x64_pp_try_drop_sext32(ins: Val, r2: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    let r = nth(1, ins);
    let nx = head(r2);
    let nop = head(nx);
    let r3 = tail(r2);
    if ((nop == 31) && (nth(1, nx) == r) && (nth(2, nx) >= 0) && (nth(2, nx) <= 2147483647)) {
        cons(vec![ins], r2)
    } else if ((nx == vec![28, r, r]) && pairp(r3)) {
        let b = head(r3);
        let bop = head(head(r3));
        if (((bop == 5) || (bop == 6)) &&
            al_truthy(&({
                let cc = nth(1, b);
                let tgt = nth(2, b);
                let tl = lt_m.get(nth(2, b));
                al_or(
                    if (cc == "ne") {
                        if (!tl.is_none()) {
                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tl, 16))) {
                                if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(r3), 16))) {
                                    al_or(
                                        xa_be_x64_pp_dead_at_lbl_p(r, tgt, lt_m, None),
                                        || al_or(
                                            xa_be_x64_pp_lbl_overwrites_p(r, tgt, lt_m),
                                            || xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, 120)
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
                    },
                    || if (cc == "e") {
                        if (!tl.is_none()) {
                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tl, 16))) {
                                if al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r3), 16))) {
                                    xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r3), lt_m, 8, None)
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
                )
            }))) {
            cons(vec![ins], r2)
        } else if ((bop == 140) &&
            ((nth(1, b) == "e") || (nth(1, b) == "ne")) &&
            (nth(2, b) == r) &&
            pairp(tail(r3)) &&
            (head(tail(r3)) == vec![141, r]) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(tail(r3)), 16)))) {
            cons(vec![ins], r2)
        } else {
            None
        }
    } else if ((nop == 10) &&
        (nth(1, nx) == r) &&
        (nth(2, nx) >= 0) &&
        (nth(2, nx) <= 2147483647) &&
        pairp(r3) &&
        ((head(head(r3)) == 5) || (head(head(r3)) == 6)) &&
        ((nth(1, head(r3)) == "e") || (nth(1, head(r3)) == "ne"))) {
        let tgt = nth(2, head(r3));
        let tl = lt_m.get(tgt);
        if ((!tl.is_none()) &&
            al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, r3, lt_m, no_mv_ret_p, 40))) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(r3), 16))) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tl, 16)))) {
            cons(vec![ins], r2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`.
// local
fn xa_be_x64_pp_try_fold_sext32_after(ins: Val, nx: Val, r2: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    let op = head(ins);
    let d = (if (op == 120) { nth(1, ins) } else { nth(2, ins) });
    let d2 = nth(2, nx);
    if (d2 == d) {
        cons(vec![ins], r2)
    } else if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 40))) {
        if (op == 120) {
            let dp = xa_idx_disp(ins);
            cons(
                vec![
                    if (dp == 0) {
                        vec![120, d2, nth(2, ins), nth(3, ins)]
                    } else {
                        vec![120, d2, nth(2, ins), nth(3, ins), dp]
                    }
                ],
                r2
            )
        } else {
            cons(vec![vec![145, 32, d2, nth(3, ins)]], r2)
        }
    } else if (pairp(r2) &&
        (head(head(r2)) == 10) &&
        (nth(1, head(r2)) == d2) &&
        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d2, tail(r2), lt_m, no_mv_ret_p, 40)))) {
        cons(vec![vec![10, d, nth(2, head(r2))], ins], tail(r2))
    } else if (pairp(r2) &&
        (head(head(r2)) == 22) &&
        ((nth(1, head(r2)) == d2) || (nth(2, head(r2)) == d2)) &&
        al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d2, tail(r2), lt_m, no_mv_ret_p, 96)))) {
        let c1 = (if (nth(1, head(r2)) == d2) { d } else { nth(1, head(r2)) });
        let c2 = (if (nth(2, head(r2)) == d2) { d } else { nth(2, head(r2)) });
        cons(vec![vec![22, c1, c2], ins], tail(r2))
    } else {
        cons(vec![vec![1, d2, d], ins], r2)
    }
}

/// Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
/// `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
// local
fn xa_be_x64_pp_lea_sib_rw(idx: i64, base: i64, k: i64, m: Val) -> Val {
    let op = head(m);
    if (((op == 40) || (op == 42) || (op == 44) || (op == 120)) && (nth(3, m) == idx)) {
        let sc = (if (op == 40) { 1 } else { (if (op == 44) { 8 } else { 4 }) });
        let d2 = al_wrap((xa_idx_disp(m) + al_wrap((k * sc))));
        if ((d2 >= -2147483648) && (d2 <= 2147483647)) {
            vec![op, nth(1, m), nth(2, m), base, d2]
        } else {
            None
        }
    } else if (((op == 41) || (op == 43) || (op == 45)) && (nth(2, m) == idx)) {
        let sc = (if (op == 41) { 1 } else { (if (op == 45) { 8 } else { 4 }) });
        let d2 = al_wrap((xa_idx_disp(m) + al_wrap((k * sc))));
        if ((d2 >= -2147483648) && (d2 <= 2147483647)) {
            vec![op, nth(1, m), base, nth(3, m), d2]
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_be_x64_pp_try_lea_sib(ins: Val, r1: Val) -> Val {
    if r1.is_none() {
        None
    } else {
        let idx = nth(1, ins);
        let base = nth(2, ins);
        let k = nth(3, ins);
        let rw0 = xa_be_x64_pp_lea_sib_rw(idx, base, k, head(r1));
        if (!rw0.is_none()) {
            cons(vec![rw0, ins], tail(r1))
        } else if (al_truthy(&({
                let c0 = head(head(r1));
                ((c0 == 10) || ((c0 == 22) || ((c0 == 13) || (c0 == 28))))
            })) &&
            pairp(tail(r1)) &&
            al_truthy(&({
                let b0 = head(head(tail(r1)));
                ((b0 == 5) || (b0 == 6))
            })) &&
            pairp(tail(tail(r1)))) {
            let rw2 = xa_be_x64_pp_lea_sib_rw(idx, base, k, head(tail(tail(r1))));
            if (!rw2.is_none()) {
                cons(vec![rw2, head(tail(r1)), head(r1), ins], tail(tail(tail(r1))))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
/// (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
// local
fn xa_be_x64_pp_hi32_dead_wl(r: i64, xs: Val, wl: Val, seen: Val, lt_m: Val, single_ret_p: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        if wl.is_none() {
            true
        } else {
            xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, fuel)
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 2) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            ((op == 4) && (nth(1, ins) == r)) ||
            ((op == 1) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            ((op == 14) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            (((op == 135) || (op == 261)) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
            (((op == 40) || (op == 42) || (op == 44) || (op == 120) || (op == 148)) &&
                (nth(1, ins) == r) &&
                (!(nth(2, ins) == r)) &&
                (!(nth(3, ins) == r))) ||
            ((op == 19) && (nth(1, ins) == r) && (!(r == 4))) ||
            (((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r))) {
            if wl.is_none() {
                true
            } else {
                xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 19) && (!(nth(1, ins) == r))) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if ((op == 31) && (nth(1, ins) == r) && (nth(2, ins) >= 0) && (nth(2, ins) <= 2147483647)) {
            if wl.is_none() {
                true
            } else {
                xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 1) &&
            (nth(2, ins) == r) &&
            (!(nth(1, ins) == r)) &&
            pairp(tail(xs)) &&
            al_truthy(&({
                let nx = head(tail(xs));
                (
                    (head(nx) == 31) &&
                    ((nth(1, nx) == nth(1, ins)) && ((nth(2, nx) >= 0) && (nth(2, nx) <= 2147483647)))
                )
            }))) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if (((op == 32) || (op == 33)) &&
            (nth(1, ins) == r) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 2147483647) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(xs), 16)))) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if ((op == 263) && (nth(2, ins) == r) && (!(nth(1, ins) == r))) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if (((op == 43) && (nth(3, ins) == r) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r))) ||
            ((op == 136) && (nth(3, ins) == r) && (!(nth(1, ins) == r)))) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if ((((op == 10) && (nth(1, ins) == r) && (nth(2, ins) >= 0) && (nth(2, ins) <= 2147483647)) ||
                (ins == vec![28, r, r])) &&
            pairp(tail(xs)) &&
            al_truthy(&({
                let jc = head(tail(xs));
                if ((head(jc) == 5) || (head(jc) == 6)) {
                    if ((nth(1, jc) == "e") || (nth(1, jc) == "ne")) {
                        if (xa_list_len(wl) < 10) {
                            {
                                let tl = lt_m.get(nth(2, jc));
                                if (!tl.is_none()) {
                                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_p(tail(tail(xs)), 16))) {
                                        xa_be_x64_pp_r2_flags_dead_p(tl, 16)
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
            }))) {
            let lbl = nth(2, head(tail(xs)));
            let t1 = lt_m.get(lbl);
            if seen.contains_key(lbl) {
                xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            } else {
                xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), cons(t1, wl), map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if (((op == 7) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
            if ((r == 4) || (r == 5)) {
                None
            } else if ((!(al_truthy(&(xa_be_x64_noreturn_rt0_p(nth(1, ins)))))) &&
                ((r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9))) {
                None
            } else if wl.is_none() {
                true
            } else {
                xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 7) || (op == 8)) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                let t1 = lt_m.get(lbl);
                if t1.is_none() {
                    None
                } else {
                    xa_be_x64_pp_hi32_dead_wl(r, t1, wl, map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            }
        } else if (op == 0) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
            }
        } else if ((op == 50) || (op == 51) || (op == 191)) {
            xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        } else if (op == 21) {
            if ((r == 6) ||
                (r == 7) ||
                (r == 9) ||
                (r == 10) ||
                (r == 11) ||
                (al_truthy(&(single_ret_p)) &&
                    ((r == 1) || (r == 8) || (al_eq(single_ret_p, sym("sr1")) && (r == 2))))) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            } else {
                None
            }
        } else if (((op == 5) || (op == 6)) && (xa_list_len(wl) < 10)) {
            let lbl = nth(2, ins);
            if seen.contains_key(lbl) {
                xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            } else {
                let t1 = lt_m.get(lbl);
                if t1.is_none() {
                    None
                } else {
                    xa_be_x64_pp_hi32_dead_wl(r, tail(xs), cons(t1, wl), map_put(seen, lbl, true), lt_m, single_ret_p, al_wrap((fuel - 1)))
                }
            }
        } else if ((op == 5) || (op == 6) || (op == 9)) {
            None
        } else {
            let m = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((m >= 0) && ((m & al_wrap((1 << (r & 63)))) == 0)) {
                xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            } else {
                None
            }
        }
    }
}

