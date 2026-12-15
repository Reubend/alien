// [Alien pure view (rust) | 157 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Read-only presence check for `r` in copy alist to avoid allocating when absent.
pub fn xa_be_a64_peep_al_has_copy_p(r: i64, al: XaBeA64RegPairList) -> bool {
    if al.is_none() {
        None
    } else if ((head(head(al)) == r) || (tail(head(al)) == r)) {
        true
    } else {
        xa_be_a64_peep_al_has_copy_p(r, tail(al))
    }
}

/// Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
pub fn xa_be_a64_peep_al_del_copy_loop(r: i64, al: XaBeA64RegPairList, peer: i64, acc: XaBeA64RegPairList) -> XaBeA64RegPairList {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if ((head(p) == r) || (tail(p) == r)) {
            let other = (if (head(p) == r) { tail(p) } else { head(p) });
            if (other == r) {
                xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            } else if (peer < 0) {
                xa_be_a64_peep_al_del_copy_loop(r, tail(al), other, acc)
            } else if (other == peer) {
                xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            } else {
                xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, cons(cons(other, peer), acc))
            }
        } else {
            xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, cons(p, acc))
        }
    }
}

/// Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent.
pub fn xa_be_a64_peep_al_del_copy(r: i64, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_al_has_copy_p(r, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_copy_loop(r, al, -1, acc)
    }
}

/// Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent.
pub fn xa_be_a64_peep_al_has_and_p(r: i64, al: Val) -> bool {
    if al.is_none() {
        None
    } else if al_truthy(&({
        let p = head(al);
        (
            (head(p) == r) ||
            ((head(tail(p)) == r) || (al_eq(nth(1, tail(p)), sym("orr-r")) && (nth(2, tail(p)) == r)))
        )
    })) {
        true
    } else {
        xa_be_a64_peep_al_has_and_p(r, tail(al))
    }
}

/// Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries).
pub fn xa_be_a64_peep_al_del_and_loop(r: i64, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if ((head(p) == r) ||
            (head(tail(p)) == r) ||
            (al_eq(nth(1, tail(p)), sym("orr-r")) && (nth(2, tail(p)) == r))) {
            xa_be_a64_peep_al_del_and_loop(r, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_and_loop(r, tail(al), cons(p, acc))
        }
    }
}

/// Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent).
pub fn xa_be_a64_peep_al_del_and(r: i64, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_al_has_and_p(r, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_and_loop(r, al, acc)
    }
}

/// Read-only presence check for register `r` in slot cache alist.
pub fn xa_be_a64_peep_al_has_slot_reg_p(r: i64, al: XaBeA64RegPairList) -> bool {
    if al.is_none() {
        None
    } else if (tail(head(al)) == r) {
        true
    } else {
        xa_be_a64_peep_al_has_slot_reg_p(r, tail(al))
    }
}

/// Tail-recursive filter removing slot-cache entries holding register `r`.
pub fn xa_be_a64_peep_al_del_slot_reg_loop(r: i64, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if (tail(p) == r) {
            xa_be_a64_peep_al_del_slot_reg_loop(r, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_slot_reg_loop(r, tail(al), cons(p, acc))
        }
    }
}

/// Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent).
pub fn xa_be_a64_peep_al_del_slot_reg(r: i64, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_al_has_slot_reg_p(r, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_slot_reg_loop(r, al, acc)
    }
}

/// Read-only presence check for offset `off` in slot cache alist.
pub fn xa_be_a64_peep_al_has_slot_off_p<V>(off: i64, al: XaBeA64Alist<i64, V>) -> bool {
    if al.is_none() {
        None
    } else if (head(head(al)) == off) {
        true
    } else {
        xa_be_a64_peep_al_has_slot_off_p(off, tail(al))
    }
}

/// Tail-recursive filter removing slot-cache entries for frame offset `off`.
pub fn xa_be_a64_peep_al_del_slot_off_loop<V>(off: i64, al: XaBeA64Alist<i64, V>, acc: XaBeA64Alist<i64, V>) -> XaBeA64Alist<i64, V> {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if (head(p) == off) {
            xa_be_a64_peep_al_del_slot_off_loop(off, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_slot_off_loop(off, tail(al), cons(p, acc))
        }
    }
}

/// Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent).
pub fn xa_be_a64_peep_al_del_slot_off<V>(off: i64, al: XaBeA64Alist<i64, V>, acc: XaBeA64Alist<i64, V>) -> XaBeA64Alist<i64, V> {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_al_has_slot_off_p(off, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_slot_off_loop(off, al, acc)
    }
}

/// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
pub fn xa_be_a64_peep_al_del_slot_overlap<V>(off: i64, w: i64, al: XaBeA64Alist<i64, V>, acc: XaBeA64Alist<i64, V>) -> XaBeA64Alist<i64, V> {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        let k = head(p);
        if ((al_wrap((k + w)) > off) && (k < al_wrap((off + w)))) {
            xa_be_a64_peep_al_del_slot_overlap(off, w, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_slot_overlap(off, w, tail(al), cons(p, acc))
        }
    }
}

/// Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list.
pub fn xa_be_a64_peep_count_refs(xs: Val, ref_m: Val) -> Val {
    if xs.is_none() {
        ref_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            let l = nth(1, ins);
            xa_be_a64_peep_count_refs(tail(xs), (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            let l = nth(2, ins);
            xa_be_a64_peep_count_refs(tail(xs), (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }))
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-str-x") {
            let l = nth(3, ins);
            xa_be_a64_peep_count_refs(tail(xs), (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }))
        } else {
            xa_be_a64_peep_count_refs(tail(xs), ref_m)
        }
    }
}

/// Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil.
pub fn xa_be_a64_peep_first_nonlbl_tail(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(head(xs)), sym("lbl")) {
        xa_be_a64_peep_first_nonlbl_tail(tail(xs))
    } else {
        xs
    }
}

/// Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
/// `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
pub fn xa_be_a64_peep_build_jmp_map_ex(xs: Val, jmp_m: Val, cond_m: Val, has_ft: Val) -> Val {
    if xs.is_none() {
        vec![jmp_m, cond_m, has_ft]
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            let l = nth(1, ins);
            let tl = xa_be_a64_peep_first_nonlbl_tail(r1);
            let nxt = (if tl.is_none() { None } else { head(tl) });
            let nop = (if nxt.is_none() { None } else { head(nxt) });
            if (pairp(r1) &&
                al_eq(head(head(r1)), sym("lbl")) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1))))) &&
                (!(nth(1, head(r1)) == l))) {
                xa_be_a64_peep_build_jmp_map_ex(r1, map_put(jmp_m, l, nth(1, head(r1))), cond_m, has_ft)
            } else if (al_eq(nop, sym("b")) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, nxt)))) &&
                (!(nth(1, nxt) == l))) {
                xa_be_a64_peep_build_jmp_map_ex(r1, map_put(jmp_m, l, nth(1, nxt)), cond_m, has_ft)
            } else if (al_eq(nop, sym("cbz")) || al_eq(nop, sym("cbnz"))) {
                let aft = tail(tl);
                let fl = if (pairp(aft) &&
                        al_eq(head(head(aft)), sym("lbl")) &&
                        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(aft)))))) {
                    nth(1, head(aft))
                } else {
                    None
                };
                xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, map_put(cond_m, l, vec![nop, nth(1, nxt), None, nth(2, nxt), fl]), has_ft)
            } else if (al_eq(nop, sym("tbz")) || al_eq(nop, sym("tbnz"))) {
                let aft = tail(tl);
                let fl = if (pairp(aft) &&
                        al_eq(head(head(aft)), sym("lbl")) &&
                        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(aft)))))) {
                    nth(1, head(aft))
                } else {
                    None
                };
                xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, map_put(cond_m, l, vec![nop, nth(1, nxt), nth(2, nxt), nth(3, nxt), fl]), has_ft)
            } else {
                xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft)
            }
        } else if ((!al_truthy(&(has_ft))) &&
            al_eq(op, sym("b")) &&
            al_truthy(&(xa_be_a64_peep_leading_lbl_p(r1, nth(1, ins))))) {
            xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, true)
        } else {
            xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft)
        }
    }
}

/// Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets.
pub fn xa_be_a64_peep_resolve_jmp(lbl: Val, jmp_m: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        lbl
    } else {
        let nxt = jmp_m.get(lbl);
        if (nxt.is_none() || (nxt == lbl)) {
            lbl
        } else {
            xa_be_a64_peep_resolve_jmp(nxt, jmp_m, al_wrap((fuel - 1)))
        }
    }
}

/// Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`.
// local
fn xa_be_a64_peep_thread_cond_tgt(op: Val, r: Val, bit: Val, l: Val, jmp_m: Val, cond_m: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || cond_m.is_none() || (!cond_m.contains_key(l))) {
        l
    } else {
        let ci = cond_m.get(l);
        let cop = nth(0, ci);
        let cr = nth(1, ci);
        let cbit = nth(2, ci);
        let ctgt = nth(3, ci);
        let cfl = nth(4, ci);
        if ((!(cr == r)) || (!(cbit == bit))) {
            l
        } else if (al_eq(op, cop) && al_truthy(&(xa_be_x64_peep_local_lbl_p(ctgt))) && (!(ctgt == l))) {
            let nl = if ((!jmp_m.is_none()) && jmp_m.contains_key(ctgt)) {
                xa_be_a64_peep_resolve_jmp(ctgt, jmp_m, 8)
            } else {
                ctgt
            };
            if (nl == l) {
                l
            } else {
                xa_be_a64_peep_thread_cond_tgt(op, r, bit, nl, jmp_m, cond_m, al_wrap((fuel - 1)))
            }
        } else if ((!cfl.is_none()) &&
            (!(cfl == l)) &&
            ((al_eq(op, sym("cbz")) && al_eq(cop, sym("cbnz"))) ||
                (al_eq(op, sym("cbnz")) && al_eq(cop, sym("cbz"))) ||
                (al_eq(op, sym("tbz")) && al_eq(cop, sym("tbnz"))) ||
                (al_eq(op, sym("tbnz")) && al_eq(cop, sym("tbz"))))) {
            let nl = if ((!jmp_m.is_none()) && jmp_m.contains_key(cfl)) {
                xa_be_a64_peep_resolve_jmp(cfl, jmp_m, 8)
            } else {
                cfl
            };
            if (nl == l) {
                l
            } else {
                xa_be_a64_peep_thread_cond_tgt(op, r, bit, nl, jmp_m, cond_m, al_wrap((fuel - 1)))
            }
        } else {
            l
        }
    }
}

/// Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`.
pub fn xa_be_a64_peep_rewrite_jmps_ex(xs: Val, jmp_m: Val, cond_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("b") {
            let l = nth(1, ins);
            let nl = if ((!jmp_m.is_none()) && jmp_m.contains_key(l)) {
                xa_be_a64_peep_resolve_jmp(l, jmp_m, 8)
            } else {
                l
            };
            if al_truthy(&(xa_be_a64_peep_leading_lbl_p(r1, nl))) {
                xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, acc)
            } else {
                xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons((if (nl == l) { ins } else { vec![sym("b"), nl] }), acc))
            }
        } else if __xar_case_k == sym("bcond") {
            let l = nth(2, ins);
            let nl = if ((!jmp_m.is_none()) && jmp_m.contains_key(l)) {
                xa_be_a64_peep_resolve_jmp(l, jmp_m, 8)
            } else {
                l
            };
            let nins = (if (nl == l) { ins } else { vec![sym("bcond"), nth(1, ins), nl] });
            xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            let r = nth(1, ins);
            let l = nth(2, ins);
            let l1 = if ((!jmp_m.is_none()) && jmp_m.contains_key(l)) {
                xa_be_a64_peep_resolve_jmp(l, jmp_m, 8)
            } else {
                l
            };
            let nl = xa_be_a64_peep_thread_cond_tgt(op, r, None, l1, jmp_m, cond_m, 4);
            let nins = (if (nl == l) { ins } else { vec![op, r, nl] });
            xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            let r = nth(1, ins);
            let bit = nth(2, ins);
            let l = nth(3, ins);
            let l1 = if ((!jmp_m.is_none()) && jmp_m.contains_key(l)) {
                xa_be_a64_peep_resolve_jmp(l, jmp_m, 8)
            } else {
                l
            };
            let nl = xa_be_a64_peep_thread_cond_tgt(op, r, bit, l1, jmp_m, cond_m, 4);
            let nins = (if (nl == l) { ins } else { vec![op, r, bit, nl] });
            xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        } else {
            xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(ins, acc))
        }
    }
}

/// Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`.
pub fn xa_be_a64_peep_thread_jmps(ir_list: Val) -> Val {
    let r = xa_be_a64_peep_build_jmp_map_ex(ir_list, HashMap::new(), HashMap::new(), None);
    let jm = nth(0, r);
    let cm = nth(1, r);
    let has_jm = (jm.len() > 0);
    let has_cm = (cm.len() > 0);
    if (al_truthy(&(has_jm)) || al_truthy(&(has_cm)) || al_truthy(&(nth(2, r)))) {
        xa_be_a64_peep_rewrite_jmps_ex(ir_list, (if al_truthy(&(has_jm)) { jm } else { None }), (if al_truthy(&(has_cm)) { cm } else { None }), None)
    } else {
        ir_list
    }
}

/// Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse.
pub fn xa_be_a64_peep_strip_unref_lbls_loop(xs: Val, ref_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("lbl")) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(ref_m.contains_key(nth(1, ins))))) {
            xa_be_a64_peep_strip_unref_lbls_loop(tail(xs), ref_m, acc)
        } else {
            xa_be_a64_peep_strip_unref_lbls_loop(tail(xs), ref_m, cons(ins, acc))
        }
    }
}

/// Check whether `xs` contains any unreferenced local `(lbl L)` entry.
pub fn xa_be_a64_peep_has_unref_lbl_p(xs: Val, ref_m: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("lbl")) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        (!(ref_m.contains_key(nth(1, head(xs)))))) {
        true
    } else {
        xa_be_a64_peep_has_unref_lbl_p(tail(xs), ref_m)
    }
}

/// Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path).
pub fn xa_be_a64_peep_strip_unref_lbls(xs: Val, ref_m: Val) -> Val {
    if al_truthy(&(xa_be_a64_peep_has_unref_lbl_p(xs, ref_m))) {
        xa_be_a64_peep_strip_unref_lbls_loop(xs, ref_m, None)
    } else {
        xs
    }
}

/// Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`.
pub fn xa_be_a64_peep_skip_unref_lbls(xs: Val, ref_m: Val) -> Val {
    if xs.is_none() {
        xs
    } else if (al_eq(head(head(xs)), sym("lbl")) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        (!(ref_m.contains_key(nth(1, head(xs)))))) {
        xa_be_a64_peep_skip_unref_lbls(tail(xs), ref_m)
    } else {
        xs
    }
}

/// Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary.
pub fn xa_be_a64_peep_flag_sink_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`).
pub fn xa_be_a64_peep_flag_reader_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        true
    } else {
        None
    }
}

/// Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead.
pub fn xa_be_a64_peep_flags_dead_next_p(rest: Val, flag_m: Val, fuel: Val) -> Val {
    if rest.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
            true
        } else if al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) {
            None
        } else if al_eq(op, sym("b")) {
            (
                (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(nth(1, ins)))
            )
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far"))) {
            if ((!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(nth(2, ins)))) {
                xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            if ((!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(3, ins)))))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(nth(3, ins)))) {
                xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("b-far")) || al_eq(op, sym("br"))) {
            None
        } else {
            xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
        }
    }
}

/// Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
/// Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
pub fn xa_be_a64_peep_flags_dead_blk_p(rest: Val, flag_m: Val, fuel: Val) -> Val {
    if (rest.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
            true
        } else if al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) {
            None
        } else if al_eq(op, sym("b")) {
            (
                (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(nth(1, ins)))
            )
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("br"))) {
            None
        } else {
            xa_be_a64_peep_flags_dead_blk_p(tail(rest), flag_m, al_wrap((fuel - 1)))
        }
    }
}

/// Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`.
// local
fn xa_be_a64_peep_flags_dead_or_jmp(rest: Val, fuel: Val) -> Val {
    if rest.is_none() {
        sym("dead")
    } else if (fuel <= 0) {
        sym("live")
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
            sym("dead")
        } else if al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) {
            sym("live")
        } else if al_eq(op, sym("b")) {
            let tgt = nth(1, ins);
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                cons(sym("jmp"), tgt)
            } else {
                sym("dead")
            }
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("br"))) {
            sym("live")
        } else {
            xa_be_a64_peep_flags_dead_or_jmp(tail(rest), al_wrap((fuel - 1)))
        }
    }
}

/// Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes).
// local
fn xa_be_a64_peep_flag_jmp_pass(fjmps: Val, flag_m: Val, rem: Val, changed: Val) -> Val {
    if fjmps.is_none() {
        cons(changed, cons(flag_m, rem))
    } else {
        let pr = head(fjmps);
        let l = head(pr);
        let tgt = tail(pr);
        if flag_m.contains_key(tgt) {
            xa_be_a64_peep_flag_jmp_pass(tail(fjmps), map_put(flag_m, l, true), rem, true)
        } else {
            xa_be_a64_peep_flag_jmp_pass(tail(fjmps), flag_m, cons(pr, rem), changed)
        }
    }
}

/// Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps.
// local
fn xa_be_a64_peep_flag_jmp_resolve(fjmps: Val, flag_m: Val, iters: Val) -> Val {
    if (fjmps.is_none() || (iters <= 0)) {
        flag_m
    } else {
        let r = xa_be_a64_peep_flag_jmp_pass(fjmps, flag_m, None, None);
        if al_truthy(&(head(r))) {
            xa_be_a64_peep_flag_jmp_resolve(tail(tail(r)), head(tail(r)), al_wrap((iters - 1)))
        } else {
            head(tail(r))
        }
    }
}

/// Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`.
pub fn xa_be_a64_peep_flags_dead_both_p(rest: Val, tgt: Val, flag_m: Val) -> Val {
    if al_truthy(&(xa_be_a64_peep_flags_dead_next_p(rest, flag_m, 16))) {
        ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt))
    } else {
        None
    }
}

/// Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
/// without reading any caller-saved GPR `x1..x17`.
pub fn xa_be_a64_peep_ret1_body_p(xs: Val, seen_clr: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("ret") {
            seen_clr
        } else if __xar_case_k == sym("lbl") {
            xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
        } else if __xar_case_k == sym("str-x") {
            if ((nth(1, ins) == 31) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
                xa_be_a64_peep_ret1_body_p(tail(xs), true, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            if (nth(1, ins) == 0) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
            if (((nth(1, ins) == 0) && (nth(2, ins) == 0)) ||
                ((nth(2, ins) == 29) && (nth(1, ins) >= 19) && (nth(1, ins) <= 28))) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("ldp-off") {
            if ((nth(3, ins) == 29) &&
                (nth(1, ins) >= 19) &&
                (nth(1, ins) <= 28) &&
                (nth(2, ins) >= 19) &&
                (nth(2, ins) <= 28)) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldp-d-off") {
            if (nth((if al_eq(op, sym("ldp-d-off")) { 3 } else { 2 }), ins) == 29) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("mov-rr") {
            if (((nth(1, ins) == 31) && (nth(2, ins) == 29)) ||
                ((nth(1, ins) == 0) && (nth(2, ins) >= 19) && (nth(2, ins) <= 28))) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("ldp-post") {
            if ((nth(1, ins) == 29) && (nth(2, ins) == 30) && (nth(3, ins) == 31)) {
                xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2.
pub fn xa_be_a64_peep_bump_ref(ref_m: Val, l: Val) -> Val {
    let c = ref_m.get(l);
    if c.is_none() {
        map_put(ref_m, l, 1)
    } else if (c == 1) {
        map_put(ref_m, l, 2)
    } else {
        ref_m
    }
}

/// Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels.
// local
fn xa_be_a64_peep_label_info_loop(xs: Val, ref_m: Val, flag_m: Val, fjmps: Val, ret1_m: Val, seen: Val, back_m: Val) -> Val {
    if xs.is_none() {
        vec![ref_m, xa_be_a64_peep_flag_jmp_resolve(fjmps, flag_m, 3), ret1_m, back_m]
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = head(tail(ins));
            let fd = xa_be_a64_peep_flags_dead_or_jmp(rest, 16);
            let fm1 = (if al_eq(fd, sym("dead")) { map_put(flag_m, l, true) } else { flag_m });
            let fj1 = (if pairp(fd) { cons(cons(l, tail(fd)), fjmps) } else { fjmps });
            let r1m = if al_truthy(&(xa_be_a64_peep_ret1_body_p(rest, None, 14))) {
                map_put(ret1_m, l, true)
            } else {
                ret1_m
            };
            xa_be_a64_peep_label_info_loop(rest, ref_m, fm1, fj1, r1m, map_put(seen, l, true), back_m)
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            let l = head(tail(ins));
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, if (seen.contains_key(l) && (!back_m.contains_key(l))) {
                map_put(back_m, l, true)
            } else {
                back_m
            })
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            let l = head(tail(ins));
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (if back_m.contains_key(l) { back_m } else { map_put(back_m, l, true) }))
        } else if __xar_case_k == sym("bl") {
            let l = head(tail(ins));
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (if back_m.contains_key(l) { back_m } else { map_put(back_m, l, true) }))
            } else {
                xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m)
            }
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
            let l = nth(2, ins);
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, if (seen.contains_key(l) && (!back_m.contains_key(l))) {
                map_put(back_m, l, true)
            } else {
                back_m
            })
        } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            let l = nth(2, ins);
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (if back_m.contains_key(l) { back_m } else { map_put(back_m, l, true) }))
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let l = nth(3, ins);
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, if (seen.contains_key(l) && (!back_m.contains_key(l))) {
                map_put(back_m, l, true)
            } else {
                back_m
            })
        } else if __xar_case_k == sym("adr-str-x") {
            let l = nth(3, ins);
            xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (if back_m.contains_key(l) { back_m } else { map_put(back_m, l, true) }))
        } else {
            xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m)
        }
    }
}

/// Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
/// single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
pub fn xa_be_a64_peep_label_info_ex(xs: Val, ref_m: Val, flag_m: Val, ret1_m: Val, seen: Val, back_m: Val) -> Val {
    xa_be_a64_peep_label_info_loop(xs, ref_m, flag_m, None, ret1_m, seen, back_m)
}

/// Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
pub fn xa_be_a64_peep_load_rx_info(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") {
        cons(sym("ldr-rx"), 3)
    } else if __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") {
        cons(sym("ldr-rw"), 2)
    } else if __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") {
        cons(sym("ldrsw-rx"), 2)
    } else if __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") {
        cons(sym("ldr-rh"), 1)
    } else if __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") {
        cons(sym("ldrsh-rx"), 1)
    } else if __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") {
        cons(sym("ldr-rb"), 0)
    } else if __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") {
        cons(sym("ldrsb-rx"), 0)
    } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") {
        cons(sym("ldr-rd"), 3)
    } else if __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-s") {
        cons(sym("ldr-rs"), 2)
    } else if __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") {
        cons(sym("ldr-rq"), 4)
    } else {
        None
    }
}

/// Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
pub fn xa_be_a64_peep_store_rx_info(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
        cons(sym("str-rx"), 3)
    } else if __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") {
        cons(sym("str-rw"), 2)
    } else if __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") {
        cons(sym("str-rh"), 1)
    } else if __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
        cons(sym("str-rb"), 0)
    } else if __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
        cons(sym("str-rd"), 3)
    } else if __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") {
        cons(sym("str-rs"), 2)
    } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
        cons(sym("str-rq"), 4)
    } else {
        None
    }
}

/// Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR).
pub fn xa_be_a64_peep_fp_rx_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        true
    } else {
        None
    }
}

/// Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil.
pub fn xa_be_a64_peep_load_wk(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        sym("x")
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") {
        sym("w")
    } else if __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") {
        sym("sw")
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") {
        sym("h")
    } else if __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") {
        sym("sh")
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") {
        sym("b")
    } else if __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") {
        sym("sb")
    } else {
        None
    }
}

/// Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil.
pub fn xa_be_a64_peep_fold_add_load(ins: Val, ins1: Val) -> Val {
    let op = head(ins);
    let rd = nth(1, ins);
    let base = nth(2, ins);
    let imm = nth(3, ins);
    let wk = xa_be_a64_peep_load_wk(head(ins1));
    if (wk.is_none() ||
        (!(rd < 31)) ||
        (!(base < 31)) ||
        (!(nth(1, ins1) == rd)) ||
        (!(nth(2, ins1) == rd))) {
        None
    } else {
        let delta = (if al_eq(op, sym("sub-i")) { (0 - imm) } else { imm });
        let sum_2 = (delta + nth(3, ins1));
        let sc = xa_be_a64_wk_scale(wk);
        if ((sum_2 >= 0) && (sum_2 <= al_wrap((4095 * sc))) && (al_mod(sum_2, sc) == 0)) {
            vec![xa_be_a64_ld_scaled_op(wk), rd, base, sum_2]
        } else if ((sum_2 >= -256) && (sum_2 <= 255)) {
            vec![xa_be_a64_ld_unscaled_op(wk), rd, base, sum_2]
        } else {
            None
        }
    }
}

/// Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`.
pub fn xa_be_a64_peep_invert_br(ins: Val, tgt: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("bcond") {
        let cc = nth(1, ins);
        if (xa_be_a64_cc_code(cc) >= 14) {
            None
        } else {
            vec![sym("bcond"), xa_be_a64_invert_cc(cc), tgt]
        }
    } else if __xar_case_k == sym("cbz") {
        vec![sym("cbnz"), nth(1, ins), tgt]
    } else if __xar_case_k == sym("cbnz") {
        vec![sym("cbz"), nth(1, ins), tgt]
    } else if __xar_case_k == sym("tbz") {
        vec![sym("tbnz"), nth(1, ins), nth(2, ins), tgt]
    } else if __xar_case_k == sym("tbnz") {
        vec![sym("tbz"), nth(1, ins), nth(2, ins), tgt]
    } else {
        None
    }
}

/// Extract the target label of a conditional branch instruction, or nil.
pub fn xa_be_a64_peep_br_tgt(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
        nth(2, ins)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        nth(3, ins)
    } else {
        None
    }
}

/// Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`.
pub fn xa_be_a64_peep_leading_lbl_p(xs: Val, target_lbl: Val) -> Val {
    if xs.is_none() {
        None
    } else if (!(al_eq(head(head(xs)), sym("lbl")))) {
        None
    } else if (nth(1, head(xs)) == target_lbl) {
        true
    } else {
        xa_be_a64_peep_leading_lbl_p(tail(xs), target_lbl)
    }
}

/// Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`.
pub fn xa_be_a64_peep_kills_gpr_p(ins: Val, d: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-ldr-w") || __xar_case_k == sym("adr-ldr-h") || __xar_case_k == sym("adr-ldr-b") || __xar_case_k == sym("adrp-lbl") || __xar_case_k == sym("adrp-add-lbl") || __xar_case_k == sym("adrp-ldr-lbl") || __xar_case_k == sym("cset") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        (nth(1, ins) == d)
    } else if __xar_case_k == sym("mov-fp-sp") {
        (d == 29)
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") {
        ((nth(1, ins) == d) && (!(nth(2, ins) == d)))
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        ((nth(1, ins) == d) && ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d))))
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        (
            (nth(1, ins) == d) &&
            ((!(nth(2, ins) == d)) && ((!(nth(3, ins) == d)) && (!(nth(4, ins) == d))))
        )
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") {
        (((nth(1, ins) == d) || (nth(2, ins) == d)) && (!(nth(3, ins) == d)))
    } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("adr-str-w") || __xar_case_k == sym("adr-str-h") || __xar_case_k == sym("adr-str-b") || __xar_case_k == sym("adrp-str-lbl") {
        ((nth(2, ins) == d) && (!(nth(1, ins) == d)))
    } else {
        None
    }
}

/// Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`.
pub fn xa_be_a64_peep_fold_mov_op(d: Val, s: Val, ins1: Val) -> Val {
    let op1 = head(ins1);
    let __xar_case_k = op1;
    if __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") {
        if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
            vec![op1, d, s]
        } else {
            None
        }
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") {
        if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
            vec![op1, d, s, nth(3, ins1)]
        } else {
            None
        }
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
            vec![op1, d, s, nth(3, ins1), nth(4, ins1)]
        } else {
            None
        }
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") {
        if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d))) {
            xa_be_leaf_keep_div_tag(
                ins1,
                vec![
                    op1,
                    d,
                    (if (nth(2, ins1) == d) { s } else { nth(2, ins1) }),
                    (if (nth(3, ins1) == d) { s } else { nth(3, ins1) })
                ]
            )
        } else {
            None
        }
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d))) {
            vec![
                op1,
                d,
                (if (nth(2, ins1) == d) { s } else { nth(2, ins1) }),
                (if (nth(3, ins1) == d) { s } else { nth(3, ins1) }),
                nth(4, ins1)
            ]
        } else {
            None
        }
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d) || (nth(4, ins1) == d))) {
            vec![
                op1,
                d,
                (if (nth(2, ins1) == d) { s } else { nth(2, ins1) }),
                (if (nth(3, ins1) == d) { s } else { nth(3, ins1) }),
                (if (nth(4, ins1) == d) { s } else { nth(4, ins1) })
            ]
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true when straight-line instruction `ins` definitely does not read GPR `d`.
pub fn xa_be_a64_peep_not_reads_gpr_p(ins: Val, d: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-ldr-w") || __xar_case_k == sym("adr-ldr-h") || __xar_case_k == sym("adr-ldr-b") || __xar_case_k == sym("adrp-lbl") || __xar_case_k == sym("adrp-add-lbl") || __xar_case_k == sym("adrp-ldr-lbl") || __xar_case_k == sym("cset") || __xar_case_k == sym("nop") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") {
        true
    } else if __xar_case_k == sym("mov-fp-sp") || __xar_case_k == sym("sub-sp") || __xar_case_k == sym("add-sp") {
        (!(d == 31))
    } else if __xar_case_k == sym("mov-sp-fp") {
        (!(d == 29))
    } else if __xar_case_k == sym("sub-sp-r") {
        ((!(d == 31)) && (!(nth(1, ins) == d)))
    } else if __xar_case_k == sym("movk") {
        (!(nth(1, ins) == d))
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        (!(nth(2, ins) == d))
    } else if __xar_case_k == sym("v-dup-gpr") {
        (!(nth(3, ins) == d))
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d)))
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        ((!(nth(2, ins) == d)) && ((!(nth(3, ins) == d)) && (!(nth(4, ins) == d))))
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("adr-str-w") || __xar_case_k == sym("adr-str-h") || __xar_case_k == sym("adr-str-b") || __xar_case_k == sym("adrp-str-lbl") {
        (!(nth(1, ins) == d))
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)))
    } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)))
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        ((!(nth(1, ins) == d)) && ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d))))
    } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
        (!(nth(2, ins) == d))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") {
        ((!(nth(1, ins) == d)) && ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d))))
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
        (!(nth(3, ins) == d))
    } else {
        None
    }
}

/// Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b).
pub fn xa_be_a64_peep_gpr_dead_in_p(xs: Val, d: Val, fuel: Val) -> Val {
    let tmp_p = ((d >= 12) && (d <= 17));
    if xs.is_none() {
        ((d == 16) || (d == 17))
    } else if (fuel <= 0) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, d))) {
            true
        } else if (al_truthy(&(tmp_p)) &&
            (al_eq(op, sym("bl")) ||
                al_eq(op, sym("ret")) ||
                (al_eq(op, sym("b")) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))))))) {
            true
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, d))) {
            xa_be_a64_peep_gpr_dead_in_p(tail(xs), d, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead.
pub fn xa_be_a64_peep_fold_mov_mem(d: Val, s: Val, ins1: Val, rest: Val) -> Val {
    if (!((d == 16) || (d == 17))) {
        None
    } else {
        let op1 = head(ins1);
        let __xar_case_k = op1;
        if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
            if ((nth(2, ins1) == d) && al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(rest, d, 4)))) {
                vec![op1, nth(1, ins1), s, nth(3, ins1)]
            } else {
                None
            }
        } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
            if (((nth(1, ins1) == d) || (nth(2, ins1) == d)) &&
                al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(rest, d, 4)))) {
                vec![
                    op1,
                    (if (nth(1, ins1) == d) { s } else { nth(1, ins1) }),
                    (if (nth(2, ins1) == d) { s } else { nth(2, ins1) }),
                    nth(3, ins1)
                ]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`.
pub fn xa_be_a64_peep_try_retarget(ins: Val, r1: Val) -> Val {
    if (!(pairp(r1) && al_eq(head(head(r1)), sym("mov-rr")) && pairp(tail(r1)))) {
        None
    } else {
        let rd = nth(1, ins);
        let mv = head(r1);
        let rd2 = nth(1, mv);
        let ms = nth(2, mv);
        if ((rd < 31) &&
            (!(rd == 29)) &&
            (ms == rd) &&
            (rd2 < 31) &&
            (!(rd2 == 29)) &&
            (!(rd2 == rd)) &&
            (!(al_truthy(&(xa_be_a64_in_list_p(head(ins), vec![sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")]))) &&
                (nth(2, ins) == 29) &&
                numberp(nth(3, ins)) &&
                (nth(3, ins) >= 16))) &&
            al_truthy(&(xa_be_a64_peep_kills_gpr_p(head(tail(r1)), rd)))) {
            cons(head(ins), cons(rd2, tail(tail(ins))))
        } else {
            None
        }
    }
}

/// True when `ins` unconditionally overwrites scalar FP register `d` without reading it.
pub fn xa_be_a64_peep_kills_fpr_p(ins: Val, d: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("fmov-di") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") {
        (nth(1, ins) == d)
    } else if __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") {
        ((nth(1, ins) == d) && (!(nth(2, ins) == d)))
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") {
        ((nth(1, ins) == d) && ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d))))
    } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") {
        (
            (nth(1, ins) == d) &&
            ((!(nth(2, ins) == d)) && ((!(nth(3, ins) == d)) && (!(nth(4, ins) == d))))
        )
    } else {
        None
    }
}

/// Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed.
pub fn xa_be_a64_peep_try_fp_retarget(ins: Val, r1: Val) -> Val {
    if (!(pairp(r1) && pairp(tail(r1)))) {
        None
    } else {
        let op = head(ins);
        let mv = head(r1);
        let mop = head(mv);
        let is_d = {
            let __xar_case_k = op;
            if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcvt-ds") {
                true
            } else {
                None
            }
        };
        let is_s = {
            let __xar_case_k = op;
            if __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcvt-sd") {
                true
            } else {
                None
            }
        };
        let ok_mv = al_or(
            (if al_truthy(&(is_d)) { al_eq(mop, sym("fmov-dd")) } else { None }),
            || (if al_truthy(&(is_s)) { al_eq(mop, sym("fmov-ss")) } else { None })
        );
        if (!al_truthy(&(ok_mv))) {
            None
        } else {
            let rd = nth(1, ins);
            let rd2 = nth(1, mv);
            let ms = nth(2, mv);
            if ((ms == rd) && (!(rd2 == rd)) && al_truthy(&(xa_be_a64_peep_kills_fpr_p(head(tail(r1)), rd)))) {
                cons(op, cons(rd2, tail(tail(ins))))
            } else {
                None
            }
        }
    }
}

/// Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`.
pub fn xa_be_a64_peep_fold_add_add(ins: Val, ins1: Val) -> Val {
    let op2 = head(ins1);
    if (!(al_eq(op2, sym("add-i")) || al_eq(op2, sym("sub-i")))) {
        None
    } else {
        let d = nth(1, ins);
        let base = nth(2, ins);
        if ((!(d < 29)) || (!(base < 29)) || (!(nth(1, ins1) == d)) || (!(nth(2, ins1) == d))) {
            None
        } else {
            let d1 = (if al_eq(head(ins), sym("sub-i")) { al_wrap((0 - nth(3, ins))) } else { nth(3, ins) });
            let d2 = (if al_eq(op2, sym("sub-i")) { al_wrap((0 - nth(3, ins1))) } else { nth(3, ins1) });
            let tot = al_wrap((d1 + d2));
            if (tot == 0) {
                if (d == base) {
                    sym("nop")
                } else {
                    vec![sym("mov-rr"), d, base]
                }
            } else if ((tot > 0) && (tot <= 4095)) {
                vec![sym("add-i"), d, base, tot]
            } else if ((tot < 0) && (tot >= -4095)) {
                vec![sym("sub-i"), d, base, al_wrap((0 - tot))]
            } else {
                None
            }
        }
    }
}

/// Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`.
pub fn xa_be_a64_peep_fold_mul_add_ex(ins: Val, ins1: Val, rest: Val) -> Val {
    let d = nth(1, ins);
    let op1 = head(ins1);
    if ((!(d < 31)) || (d == 29) || (!(al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r"))))) {
        None
    } else {
        let xd = nth(1, ins1);
        let a = nth(2, ins1);
        let b = nth(3, ins1);
        if ((!(xd < 31)) ||
            (xd == 29) ||
            (!((xd == d) || al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(rest, d, 16)))))) {
            None
        } else if al_eq(op1, sym("add-r")) {
            if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![sym("madd"), xd, nth(2, ins), nth(3, ins), b]
            } else if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![sym("madd"), xd, nth(2, ins), nth(3, ins), a]
            } else {
                None
            }
        } else if ((b == d) && (!(a == d)) && (a < 31)) {
            vec![sym("msub"), xd, nth(2, ins), nth(3, ins), a]
        } else {
            None
        }
    }
}

/// Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
pub fn xa_be_a64_peep_sh_op(op1: Val, sk: Val) -> Val {
    let __xar_case_k = op1;
    if __xar_case_k == sym("add-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("add-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("add-r-lsr")
        } else {
            sym("add-r-asr")
        }
    } else if __xar_case_k == sym("sub-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("sub-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("sub-r-lsr")
        } else {
            sym("sub-r-asr")
        }
    } else if __xar_case_k == sym("and-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("and-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("and-r-lsr")
        } else {
            sym("and-r-asr")
        }
    } else if __xar_case_k == sym("orr-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("orr-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("orr-r-lsr")
        } else {
            sym("orr-r-asr")
        }
    } else if __xar_case_k == sym("eor-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("eor-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("eor-r-lsr")
        } else {
            sym("eor-r-asr")
        }
    } else {
        None
    }
}

/// Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
pub fn xa_be_a64_peep_sh_cmp_op(op1: Val, sk: Val) -> Val {
    let __xar_case_k = op1;
    if __xar_case_k == sym("cmp-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("cmp-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("cmp-r-lsr")
        } else {
            sym("cmp-r-asr")
        }
    } else if __xar_case_k == sym("tst-r") {
        let __xar_case_k_2 = sk;
        if __xar_case_k_2 == sym("lsl") {
            sym("tst-r-lsl")
        } else if __xar_case_k_2 == sym("lsr") {
            sym("tst-r-lsr")
        } else {
            sym("tst-r-asr")
        }
    } else {
        None
    }
}

/// Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten).
pub fn xa_be_a64_peep_fold_shift_alu_core(ins: Val, ins1: Val, d_dead_p: Val) -> Val {
    let op0 = head(ins);
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let immr = nth(3, ins);
    let imms = nth(4, ins);
    let op1 = head(ins1);
    let sh_info = (if (al_eq(op0, sym("ubfm")) && (imms == 63)) { cons(sym("lsr"), immr) } else { (if (al_eq(op0, sym("sbfm")) && (imms == 63)) { cons(sym("asr"), immr) } else { (if (al_eq(op0, sym("ubfm")) && (immr >= 1) && (imms == al_wrap((immr - 1)))) { cons(sym("lsl"), al_wrap((64 - immr))) } else { None }) }) });
    if (sh_info.is_none() || (!(d < 31)) || (d == 29) || (!(rn < 31))) {
        None
    } else {
        let mop = xa_be_a64_peep_sh_op(op1, head(sh_info));
        if (!mop.is_none()) {
            let xd = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            if ((xd < 31) && (!(xd == 29)) && ((xd == d) || al_truthy(&(d_dead_p)))) {
                if (al_eq(op1, sym("sub-r")) &&
                    al_eq(head(sh_info), sym("lsl")) &&
                    (tail(sh_info) == 2) &&
                    (a == d) &&
                    (b == rn) &&
                    (!(d == rn))) {
                    vec![sym("add-r-lsl"), xd, rn, rn, 1]
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![mop, xd, a, rn, tail(sh_info)]
                } else if ((!(al_eq(op1, sym("sub-r")))) && (a == d) && (!(b == d)) && (b < 31)) {
                    vec![mop, xd, b, rn, tail(sh_info)]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            let cop = xa_be_a64_peep_sh_cmp_op(op1, head(sh_info));
            if ((!cop.is_none()) && al_truthy(&(d_dead_p))) {
                let a = nth(1, ins1);
                let b = nth(2, ins1);
                if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![cop, a, rn, tail(sh_info)]
                } else if (al_eq(op1, sym("tst-r")) && (a == d) && (!(b == d)) && (b < 31)) {
                    vec![cop, b, rn, tail(sh_info)]
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
/// when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
pub fn xa_be_a64_peep_fold_shift_alu_ex(ins: Val, ins1: Val, rest: Val) -> Val {
    let d = nth(1, ins);
    let op1 = head(ins1);
    let ov = ((!(al_eq(op1, sym("cmp-r")))) && ((!(al_eq(op1, sym("tst-r")))) && (nth(1, ins1) == d)));
    let dead_p = if al_truthy(&(ov)) {
        ov
    } else {
        (if (d < 31) { xa_be_a64_peep_gpr_dead_in_p(rest, d, 16) } else { None })
    };
    if al_truthy(&(dead_p)) {
        xa_be_a64_peep_fold_shift_alu_core(ins, ins1, dead_p)
    } else {
        None
    }
}

/// Tail-recursive filter removing extension-knowledge entries for register `r`.
pub fn xa_be_a64_peep_al_del_ext_loop(r: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        if (head(p) == r) {
            xa_be_a64_peep_al_del_ext_loop(r, tail(al), acc)
        } else {
            xa_be_a64_peep_al_del_ext_loop(r, tail(al), cons(p, acc))
        }
    }
}

/// Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent).
pub fn xa_be_a64_peep_al_del_ext(r: Val, al: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_x64_peep_al_has_slot_off_p(r, al)))))) {
        al
    } else {
        xa_be_a64_peep_al_del_ext_loop(r, al, acc)
    }
}

/// Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil.
pub fn xa_be_a64_peep_movz_ext(imm: Val, hw: Val) -> Val {
    if (!(hw == 0)) {
        None
    } else if (imm <= 1) {
        cons(sym("zext"), 0)
    } else if (imm <= 127) {
        cons(sym("zext"), 6)
    } else if (imm <= 255) {
        cons(sym("zext"), 7)
    } else if (imm <= 32767) {
        cons(sym("zext"), 14)
    } else {
        cons(sym("zext"), 15)
    }
}

/// Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil.
pub fn xa_be_a64_peep_movn_ext(imm: Val, hw: Val) -> Val {
    if (!(hw == 0)) {
        None
    } else if (imm <= 127) {
        cons(sym("sext"), 7)
    } else if (imm <= 32767) {
        cons(sym("sext"), 15)
    } else {
        cons(sym("sext"), 31)
    }
}

/// Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
/// lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
pub fn xa_be_a64_peep_cp_reg(r: Val, copy_m: Val) -> Val {
    if (copy_m.is_none() || (!(r < 31)) || (r == 29) || (r == 9)) {
        r
    } else {
        let s = xa_air_ra_alist_get_int(r, copy_m);
        if ((!s.is_none()) &&
            (s >= 0) &&
            (s <= 28) &&
            ((r == 16) || (r == 17) || ((!(s == 16)) && (!(s == 17))))) {
            s
        } else {
            r
        }
    }
}

/// Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
/// registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
/// save/reload plans keep exact register identity.
pub fn xa_be_a64_peep_copy_prop_fpd(ins: Val, copy_m: Val, fpd: Val) -> Val {
    if copy_m.is_none() {
        ins
    } else {
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("mov-rr") {
            let s = nth(2, ins);
            let ns = xa_be_a64_peep_cp_reg(s, copy_m);
            if (ns == s) {
                ins
            } else {
                vec![sym("mov-rr"), nth(1, ins), ns]
            }
        } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            let a = nth(1, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![op, na, nth(2, ins)]
            }
        } else if __xar_case_k == sym("ccmp-i") {
            let a = nth(1, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![sym("ccmp-i"), na, nth(2, ins), nth(3, ins), nth(4, ins)]
            }
        } else if __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            let a = nth(1, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![op, na, nth(2, ins), nth(3, ins)]
            }
        } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if ((na == a) && (nb == b)) {
                ins
            } else {
                vec![op, na, nb]
            }
        } else if __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if ((na == a) && (nb == b)) {
                ins
            } else {
                vec![op, na, nb, nth(3, ins)]
            }
        } else if __xar_case_k == sym("cmp-sp") {
            let b = nth(2, ins);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if (nb == b) {
                ins
            } else {
                vec![sym("cmp-sp"), nth(1, ins), nb]
            }
        } else if __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
            let a = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![op, nth(1, ins), na]
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
            let a = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![op, nth(1, ins), na, nth(3, ins)]
            }
        } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
            let a = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if (na == a) {
                ins
            } else {
                vec![op, nth(1, ins), na, nth(3, ins), nth(4, ins)]
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") {
            let a = nth(2, ins);
            let b = nth(3, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if ((na == a) && (nb == b)) {
                ins
            } else {
                xa_be_leaf_keep_div_tag(ins, vec![op, nth(1, ins), na, nb])
            }
        } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
            let a = nth(2, ins);
            let b = nth(3, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if ((na == a) && (nb == b)) {
                ins
            } else {
                vec![op, nth(1, ins), na, nb, nth(4, ins)]
            }
        } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
            let a = nth(2, ins);
            let b = nth(3, ins);
            let c = nth(4, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            let nc = xa_be_a64_peep_cp_reg(c, copy_m);
            if ((na == a) && (nb == b) && (nc == c)) {
                ins
            } else {
                vec![op, nth(1, ins), na, nb, nc]
            }
        } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let fp_base = al_or(xa_be_a64_peep_fpd_src_p(b, fpd), || (b == 17));
            let na = (if (al_truthy(&(fp_base)) && (!(a == 17))) { a } else { xa_be_a64_peep_cp_reg(a, copy_m) });
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            if ((na == a) && (nb == b)) {
                ins
            } else {
                vec![op, na, nb, nth(3, ins)]
            }
        } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let c = nth(3, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            let nb = xa_be_a64_peep_cp_reg(b, copy_m);
            let nc = xa_be_a64_peep_cp_reg(c, copy_m);
            if ((na == a) && (nb == b) && (nc == c)) {
                ins
            } else {
                vec![op, na, nb, nc, nth(4, ins)]
            }
        } else if __xar_case_k == sym("adr-str-x") {
            let a = nth(1, ins);
            let rd = nth(2, ins);
            let na = xa_be_a64_peep_cp_reg(a, copy_m);
            if ((na == a) || (na == rd)) {
                ins
            } else {
                vec![sym("adr-str-x"), na, rd, nth(3, ins)]
            }
        } else if __xar_case_k == sym("stp-off") {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let c = nth(3, ins);
            let fp_base = al_or(xa_be_a64_peep_fpd_src_p(c, fpd), || (c == 17));
            let na = (if (al_truthy(&(fp_base)) && (!(a == 17))) { a } else { xa_be_a64_peep_cp_reg(a, copy_m) });
            let nb = (if (al_truthy(&(fp_base)) && (!(b == 17))) { b } else { xa_be_a64_peep_cp_reg(b, copy_m) });
            let nc = xa_be_a64_peep_cp_reg(c, copy_m);
            if ((na == a) && (nb == b) && (nc == c)) {
                ins
            } else {
                vec![sym("stp-off"), na, nb, nc, nth(4, ins)]
            }
        } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
            let c = nth(3, ins);
            let nc = xa_be_a64_peep_cp_reg(c, copy_m);
            if (nc == c) {
                ins
            } else {
                vec![op, nth(1, ins), nth(2, ins), nc, nth(4, ins)]
            }
        } else {
            ins
        }
    }
}

/// Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown.
pub fn xa_be_a64_peep_join_ext(ea: Val, eb: Val) -> Val {
    if (ea.is_none() || eb.is_none()) {
        None
    } else {
        let ka = head(ea);
        let ba = tail(ea);
        let kb = head(eb);
        let bb = tail(eb);
        if (al_eq(ka, sym("zext")) && al_eq(kb, sym("zext"))) {
            cons(sym("zext"), (if (ba >= bb) { ba } else { bb }))
        } else if (al_eq(ka, sym("sext")) && al_eq(kb, sym("sext"))) {
            cons(sym("sext"), (if (ba >= bb) { ba } else { bb }))
        } else {
            let bz = (if al_eq(ka, sym("zext")) { ba } else { bb });
            let bs = (if al_eq(ka, sym("sext")) { ba } else { bb });
            let b1 = al_wrap((bz + 1));
            if (b1 <= 63) {
                cons(sym("sext"), (if (b1 >= bs) { b1 } else { bs }))
            } else {
                None
            }
        }
    }
}

/// Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`).
pub fn xa_be_a64_peep_reg_ext(r: Val, ext_m: Val) -> Val {
    if (r == 31) {
        cons(sym("zext"), 0)
    } else if ext_m.is_none() {
        None
    } else {
        xa_air_ra_alist_get_int(r, ext_m)
    }
}

/// Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil.
pub fn xa_be_a64_peep_op_ext(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-rx") {
        cons(sym("sext"), 7)
    } else if __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-rx") {
        cons(sym("sext"), 15)
    } else if __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-rx") {
        cons(sym("sext"), 31)
    } else if __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") {
        cons(sym("zext"), 7)
    } else if __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") {
        cons(sym("zext"), 15)
    } else if __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("udiv32") {
        cons(sym("zext"), 31)
    } else if __xar_case_k == sym("clz") {
        cons(sym("zext"), 6)
    } else if __xar_case_k == sym("cset") {
        cons(sym("zext"), 0)
    } else {
        None
    }
}

/// Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension).
pub fn xa_be_a64_peep_ext_redundant_p(ext_entry: Val, sxt_p: Val, imms: Val) -> Val {
    if ext_entry.is_none() {
        None
    } else {
        let ek = head(ext_entry);
        let eb = tail(ext_entry);
        if al_truthy(&(sxt_p)) {
            ((al_eq(ek, sym("sext")) && (eb <= imms)) || (al_eq(ek, sym("zext")) && (eb < imms)))
        } else {
            (al_eq(ek, sym("zext")) && (eb <= imms))
        }
    }
}

/// Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil.
pub fn xa_be_a64_peep_mem_info(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        vec![sym("x"), true, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") {
        vec![sym("x"), None, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") {
        vec![sym("d"), true, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    } else if __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") {
        vec![sym("d"), None, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    } else if __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") {
        vec![sym("q"), true, nth(1, ins), nth(2, ins), nth(3, ins), 16]
    } else if __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        vec![sym("q"), None, nth(1, ins), nth(2, ins), nth(3, ins), 16]
    } else {
        None
    }
}

/// Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil.
pub fn xa_be_a64_peep_try_pair_ldst(ins0: Val, ins1: Val) -> Val {
    let m0 = xa_be_a64_peep_mem_info(ins0);
    if m0.is_none() {
        None
    } else {
        let m1 = xa_be_a64_peep_mem_info(ins1);
        if m1.is_none() {
            None
        } else {
            let k0 = nth(0, m0);
            let ld0 = nth(1, m0);
            let rt0 = nth(2, m0);
            let rn0 = nth(3, m0);
            let o0 = nth(4, m0);
            let sz = nth(5, m0);
            let k1 = nth(0, m1);
            let ld1 = nth(1, m1);
            let rt1 = nth(2, m1);
            let rn1 = nth(3, m1);
            let o1 = nth(4, m1);
            if (!(al_eq(k0, k1) && al_eq(ld0, ld1) && (rn0 == rn1))) {
                None
            } else {
                let fwd = (o1 == al_wrap((o0 + sz)));
                let rev = ((!al_truthy(&(fwd))) && (o0 == al_wrap((o1 + sz))));
                if (!(al_truthy(&(fwd)) || al_truthy(&(rev)))) {
                    None
                } else {
                    let lo = (if al_truthy(&(fwd)) { o0 } else { o1 });
                    let rlo = (if al_truthy(&(fwd)) { rt0 } else { rt1 });
                    let rhi = (if al_truthy(&(fwd)) { rt1 } else { rt0 });
                    let ok_align = (al_mod(lo, sz) == 0);
                    let q = (if al_truthy(&(ok_align)) { al_div(lo, sz) } else { 999 });
                    let ok_range = if al_truthy(&(ok_align)) {
                        if (q >= -64) {
                            if (q <= 63) {
                                (if al_truthy(&(ld0)) { ld0 } else { ((!(rn0 == 28)) || (lo >= 232)) })
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let ok_regs = if al_truthy(&(ld0)) {
                        (
                            (!(rt0 == rt1)) &&
                            ((!(al_eq(k0, sym("x")))) || ((rt0 < 31) && ((rt1 < 31) && (!(rt0 == rn0)))))
                        )
                    } else {
                        true
                    };
                    if (al_truthy(&(ok_range)) && al_truthy(&(ok_regs))) {
                        let pop = {
                            let __xar_case_k = k0;
                            if __xar_case_k == sym("x") {
                                if al_truthy(&(ld0)) {
                                    sym("ldp-off")
                                } else {
                                    sym("stp-off")
                                }
                            } else if __xar_case_k == sym("d") {
                                if al_truthy(&(ld0)) {
                                    sym("ldp-d-off")
                                } else {
                                    sym("stp-d-off")
                                }
                            } else {
                                if al_truthy(&(ld0)) {
                                    sym("ldp-q-off")
                                } else {
                                    sym("stp-q-off")
                                }
                            }
                        };
                        vec![pop, rlo, rhi, rn0, q]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store.
pub fn xa_be_a64_peep_pure_reg_mid_p(mid: Val) -> Val {
    let op = head(mid);
    let __xar_case_k = op;
    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("mul") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
        ((nth(1, mid) < 31) && (!(nth(1, mid) == 29)))
    } else {
        None
    }
}

/// Check whether pure register op `mid` reads GPR `r`.
pub fn xa_be_a64_peep_mid_reads_p(mid: Val, r: Val) -> Val {
    let op = head(mid);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
        None
    } else if __xar_case_k == sym("movk") {
        (nth(1, mid) == r)
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") {
        (nth(2, mid) == r)
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        ((nth(2, mid) == r) || ((nth(3, mid) == r) || (nth(4, mid) == r)))
    } else {
        ((nth(2, mid) == r) || (nth(3, mid) == r))
    }
}

/// A pure register instruction can cross a load/store only if it preserves the base and transferred value.
// local
fn xa_be_a64_peep_mem_cross_p(mem: Val, mid: Val) -> Val {
    let d = head(tail(mid));
    let r = nth(2, mem);
    (
        (!(d == nth(3, mem))) &&
        (
            (!(al_eq(head(mem), sym("x")))) ||
            (
                (!(d == r)) &&
                ((!(al_truthy(&(nth(1, mem))))) || (!(al_truthy(&(xa_be_a64_peep_mid_reads_p(mid, r))))))
            )
        )
    )
}

/// Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops.
// local
fn xa_be_a64_peep_fp_mid_info(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 8, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 8, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 4, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 4, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 2, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 2, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 1, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 1, nth(1, ins), -1, sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 8, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 8, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 4, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 4, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") {
        if (nth(2, ins) == 29) {
            vec![true, nth(3, ins), 16, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        if (nth(2, ins) == 29) {
            vec![None, nth(3, ins), 16, nth(1, ins), -1, sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldp-off") {
        if (nth(3, ins) == 29) {
            vec![true, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("stp-off") {
        if (nth(3, ins) == 29) {
            vec![None, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("x")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldp-d-off") {
        if (nth(3, ins) == 29) {
            vec![true, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("stp-d-off") {
        if (nth(3, ins) == 29) {
            vec![None, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("ldp-q-off") {
        if (nth(3, ins) == 29) {
            vec![true, al_wrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), sym("f")]
        } else {
            None
        }
    } else if __xar_case_k == sym("stp-q-off") {
        if (nth(3, ins) == 29) {
            vec![None, al_wrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), sym("f")]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access).
// local
fn xa_be_a64_peep_mid_can_cross_p(mem: Val, mid: Val) -> Val {
    if al_truthy(&(xa_be_a64_peep_pure_reg_mid_p(mid))) {
        xa_be_a64_peep_mem_cross_p(mem, mid)
    } else if (nth(3, mem) == 29) {
        let fi = xa_be_a64_peep_fp_mid_info(mid);
        if fi.is_none() {
            None
        } else {
            let o0 = nth(4, mem);
            let sz0 = nth(5, mem);
            let mld = nth(0, fi);
            let mo = nth(1, fi);
            let mw = nth(2, fi);
            let mr1 = nth(3, fi);
            let mr2 = nth(4, fi);
            let mk = nth(5, fi);
            let k0 = (if al_eq(nth(0, mem), sym("x")) { sym("x") } else { sym("f") });
            let ld0 = nth(1, mem);
            let rt0 = nth(2, mem);
            if ((al_wrap((o0 + sz0)) <= mo) || (al_wrap((mo + mw)) <= o0)) {
                if ((!al_truthy(&(ld0))) || (!(al_eq(k0, sym("x")))) || (!(rt0 == 29))) {
                    if ((!al_truthy(&(mld))) || (!(al_eq(mk, sym("x")))) || ((!(mr1 == 29)) && (!(mr2 == 29)))) {
                        if (!(al_eq(k0, mk))) {
                            true
                        } else {
                            if al_truthy(&(ld0)) {
                                ((!(rt0 == mr1)) && (!(rt0 == mr2)))
                            } else {
                                ((!al_truthy(&(mld))) || ((!(rt0 == mr1)) && (!(rt0 == mr2))))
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
        }
    } else {
        None
    }
}

/// True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`).
// local
fn xa_be_a64_peep_mid_cand_p(m0: Val, mid: Val) -> Val {
    al_or(
        xa_be_a64_peep_pure_reg_mid_p(mid),
        || ((nth(3, m0) == 29) && (!xa_be_a64_peep_fp_mid_info(mid).is_none()))
    )
}

/// Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement).
// local
fn xa_be_a64_peep_pair_over_one(i0: Val, m0: Val, r1: Val) -> Val {
    let mid = head(r1);
    let i2 = head(tail(r1));
    let p = xa_be_a64_peep_try_pair_ldst(i0, i2);
    if p.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_peep_mid_can_cross_p(m0, mid))) {
        cons(tail(tail(r1)), vec![mid, p])
    } else if al_truthy(&(xa_be_a64_peep_mid_can_cross_p(xa_be_a64_peep_mem_info(i2), mid))) {
        cons(tail(tail(r1)), vec![p, mid])
    } else {
        None
    }
}

/// Pair across two middle instructions without swapping the two middle instructions.
// local
fn xa_be_a64_peep_pair_over_two(i0: Val, m0: Val, mid0: Val, r2: Val) -> Val {
    let mid1 = head(r2);
    let i3 = head(tail(r2));
    let p = xa_be_a64_peep_try_pair_ldst(i0, i3);
    if p.is_none() {
        None
    } else {
        let sink0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0);
        let m3 = xa_be_a64_peep_mem_info(i3);
        if (al_truthy(&(sink0)) && al_truthy(&(xa_be_a64_peep_mid_can_cross_p(m0, mid1)))) {
            cons(tail(tail(r2)), vec![mid0, mid1, p])
        } else if (al_truthy(&(sink0)) && al_truthy(&(xa_be_a64_peep_mid_can_cross_p(m3, mid1)))) {
            cons(tail(tail(r2)), vec![mid0, p, mid1])
        } else if (al_truthy(&(xa_be_a64_peep_mid_can_cross_p(m3, mid0))) &&
            al_truthy(&(xa_be_a64_peep_mid_can_cross_p(m3, mid1)))) {
            cons(tail(tail(r2)), vec![p, mid0, mid1])
        } else {
            None
        }
    }
}

/// Pair across three middle instructions without reordering the middle instructions.
// local
fn xa_be_a64_peep_pair_over_three(i0: Val, m0: Val, mid0: Val, mid1: Val, r3: Val) -> Val {
    let mid2 = head(r3);
    let i4 = head(tail(r3));
    let p = xa_be_a64_peep_try_pair_ldst(i0, i4);
    if p.is_none() {
        None
    } else {
        let s0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0);
        let s1 = (if al_truthy(&(s0)) { xa_be_a64_peep_mid_can_cross_p(m0, mid1) } else { None });
        let s2 = (if al_truthy(&(s1)) { xa_be_a64_peep_mid_can_cross_p(m0, mid2) } else { None });
        let m4 = xa_be_a64_peep_mem_info(i4);
        let h2 = xa_be_a64_peep_mid_can_cross_p(m4, mid2);
        let h1 = (if al_truthy(&(h2)) { xa_be_a64_peep_mid_can_cross_p(m4, mid1) } else { None });
        let h0 = (if al_truthy(&(h1)) { xa_be_a64_peep_mid_can_cross_p(m4, mid0) } else { None });
        if al_truthy(&(s2)) {
            cons(tail(tail(r3)), vec![mid0, mid1, mid2, p])
        } else if (al_truthy(&(s1)) && al_truthy(&(h2))) {
            cons(tail(tail(r3)), vec![mid0, mid1, p, mid2])
        } else if (al_truthy(&(s0)) && al_truthy(&(h1))) {
            cons(tail(tail(r3)), vec![mid0, p, mid1, mid2])
        } else if al_truthy(&(h0)) {
            cons(tail(tail(r3)), vec![p, mid0, mid1, mid2])
        } else {
            None
        }
    }
}

/// Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
/// and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
/// both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
// local
fn xa_be_a64_peep_pair_copy16(xs: Val, x16_ok: Val, x17_ok: Val) -> Val {
    if (!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))) && pairp(tail(tail(tail(xs)))))) {
        None
    } else {
        let i0 = nth(0, xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let m0 = xa_be_a64_peep_mem_info(i0);
        let m1 = xa_be_a64_peep_mem_info(i1);
        let m2 = xa_be_a64_peep_mem_info(i2);
        let m3 = xa_be_a64_peep_mem_info(i3);
        let treg = (if (!m0.is_none()) { nth(2, m0) } else { -1 });
        let otreg = (if (treg == 16) { 17 } else { 16 });
        let ot_ok = (if (otreg == 17) { x17_ok } else { x16_ok });
        if (al_truthy(&(ot_ok)) &&
            ((treg == 16) || (treg == 17)) &&
            (!m0.is_none()) &&
            (!m1.is_none()) &&
            (!m2.is_none()) &&
            (!m3.is_none()) &&
            al_eq(nth(0, m0), sym("x")) &&
            al_truthy(&(nth(1, m0))) &&
            (nth(2, m0) == treg) &&
            al_eq(nth(0, m1), sym("x")) &&
            (!(al_truthy(&(nth(1, m1))))) &&
            (nth(2, m1) == treg) &&
            al_eq(nth(0, m2), sym("x")) &&
            al_truthy(&(nth(1, m2))) &&
            (nth(2, m2) == treg) &&
            al_eq(nth(0, m3), sym("x")) &&
            (!(al_truthy(&(nth(1, m3))))) &&
            (nth(2, m3) == treg) &&
            (nth(3, m0) == nth(3, m2)) &&
            (nth(3, m1) == nth(3, m3)) &&
            (((nth(3, m0) == 28) && (nth(3, m1) == 29)) ||
                ((nth(3, m0) == 29) && (nth(3, m1) == 28)) ||
                ((nth(3, m0) == 29) &&
                    (nth(3, m1) == 29) &&
                    al_truthy(&({
                        let s0 = nth(4, m0);
                        let s1 = nth(4, m2);
                        let d0 = nth(4, m1);
                        let d1 = nth(4, m3);
                        (
                            ((al_wrap((s0 + 8)) <= d0) || (al_wrap((d0 + 8)) <= s0)) &&
                            (
                                ((al_wrap((s0 + 8)) <= d1) || (al_wrap((d1 + 8)) <= s0)) &&
                                (
                                    ((al_wrap((s1 + 8)) <= d0) || (al_wrap((d0 + 8)) <= s1)) &&
                                    ((al_wrap((s1 + 8)) <= d1) || (al_wrap((d1 + 8)) <= s1))
                                )
                            )
                        )
                    }))))) {
            let s0 = nth(4, m0);
            let s1 = nth(4, m2);
            let d0 = nth(4, m1);
            let d1 = nth(4, m3);
            let sfwd = (s1 == al_wrap((s0 + 8)));
            let srev = ((!al_truthy(&(sfwd))) && (s0 == al_wrap((s1 + 8))));
            let dfwd = (d1 == al_wrap((d0 + 8)));
            let drev = ((!al_truthy(&(dfwd))) && (d0 == al_wrap((d1 + 8))));
            let tail_2 = tail(tail(tail(tail(xs))));
            if ((al_truthy(&(dfwd)) || al_truthy(&(drev))) &&
                al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 8))) &&
                al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 8)))) {
                let dlo = (if al_truthy(&(dfwd)) { d0 } else { d1 });
                let dq = (if (al_mod(dlo, 8) == 0) { al_div(dlo, 8) } else { 999 });
                let dq_ok = (
                    (dq >= -64) &&
                    (
                        (dq <= 63) &&
                        (
                            ((!(nth(3, m1) == 28)) || (dlo >= 232)) &&
                            (!((nth(3, m1) == 29) && (dlo >= -16) && (dlo <= 8)))
                        )
                    )
                );
                if (!al_truthy(&(dq_ok))) {
                    None
                } else if (al_truthy(&(sfwd)) || al_truthy(&(srev))) {
                    let slo = (if al_truthy(&(sfwd)) { s0 } else { s1 });
                    let sq = (if (al_mod(slo, 8) == 0) { al_div(slo, 8) } else { 999 });
                    if ((sq >= -64) && (sq <= 63)) {
                        let lr0 = (if al_truthy(&(sfwd)) { 16 } else { 17 });
                        let lr1 = (if al_truthy(&(sfwd)) { 17 } else { 16 });
                        let sr0 = (if al_truthy(&(dfwd)) { 16 } else { 17 });
                        let sr1 = (if al_truthy(&(dfwd)) { 17 } else { 16 });
                        cons(
                            tail_2,
                            vec![vec![sym("ldp-off"), lr0, lr1, nth(3, m0), sq], vec![sym("stp-off"), sr0, sr1, nth(3, m1), dq]]
                        )
                    } else {
                        None
                    }
                } else if ((nth(3, m0) == 29) && (nth(3, m1) == 29)) {
                    let sr0 = (if al_truthy(&(dfwd)) { treg } else { otreg });
                    let sr1 = (if al_truthy(&(dfwd)) { otreg } else { treg });
                    let ld1 = vec![head(i2), otreg, 29, s1];
                    cons(tail_2, vec![i0, ld1, vec![sym("stp-off"), sr0, sr1, 29, dq]])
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

/// Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
/// using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
// local
fn xa_be_a64_peep_pair_st2imm(xs: Val, x17_ok: Val) -> Val {
    if (!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))) && pairp(tail(tail(tail(xs)))))) {
        None
    } else {
        let i0 = nth(0, xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let op0 = head(i0);
        let op2 = head(i2);
        if ((al_eq(op0, sym("movz")) || al_eq(op0, sym("movn"))) &&
            (nth(1, i0) == 16) &&
            (al_eq(op2, sym("movz")) || al_eq(op2, sym("movn"))) &&
            (nth(1, i2) == 16) &&
            (al_eq(head(i1), sym("str-x")) || al_eq(head(i1), sym("stur-x"))) &&
            (nth(1, i1) == 16) &&
            (al_eq(head(i3), sym("str-x")) || al_eq(head(i3), sym("stur-x"))) &&
            (nth(1, i3) == 16)) {
            let b = nth(2, i1);
            let o0 = nth(3, i1);
            let o1 = nth(3, i3);
            let fwd = (o1 == al_wrap((o0 + 8)));
            let rev = ((!al_truthy(&(fwd))) && (o0 == al_wrap((o1 + 8))));
            let lo = (if al_truthy(&(fwd)) { o0 } else { o1 });
            let q = if ((al_truthy(&(fwd)) || al_truthy(&(rev))) && (al_mod(lo, 8) == 0)) {
                al_div(lo, 8)
            } else {
                999
            };
            let tail_2 = tail(tail(tail(tail(xs))));
            if ((b == nth(2, i3)) &&
                (b < 31) &&
                (!(b == 16)) &&
                (!(b == 17)) &&
                (al_truthy(&(fwd)) || al_truthy(&(rev))) &&
                (q >= -64) &&
                (q <= 63) &&
                ((!(b == 28)) || (lo >= 232)) &&
                (!((b == 29) && (lo >= -16) && (lo <= 8)))) {
                if (i0 == i2) {
                    cons(tail_2, vec![i0, vec![sym("stp-off"), 16, 16, b, q]])
                } else if (al_truthy(&(x17_ok)) && al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 8)))) {
                    let rlo = (if al_truthy(&(fwd)) { 17 } else { 16 });
                    let rhi = (if al_truthy(&(fwd)) { 16 } else { 17 });
                    cons(tail_2, vec![vec![op0, 17, nth(2, i0), nth(3, i0)], i2, vec![sym("stp-off"), rlo, rhi, b, q]])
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

/// Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
/// When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
// local
fn xa_be_a64_peep_pair_at(xs: Val, fp_only: Val, x16_ok: Val, x17_ok: Val) -> Val {
    let i0 = head(xs);
    let st2 = (if al_truthy(&(fp_only)) { None } else { xa_be_a64_peep_pair_st2imm(xs, x17_ok) });
    if (!st2.is_none()) {
        st2
    } else {
        let m0 = xa_be_a64_peep_mem_info(i0);
        let r1 = tail(xs);
        if (m0.is_none() || r1.is_none() || (al_truthy(&(fp_only)) && (!(nth(3, m0) == 29)))) {
            None
        } else {
            let i1 = head(r1);
            let r2 = tail(r1);
            let p = xa_be_a64_peep_try_pair_ldst(i0, i1);
            if al_truthy(&(p)) {
                cons(r2, vec![p])
            } else if ((!al_truthy(&(fp_only))) && al_truthy(&(xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok)))) {
                xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok)
            } else if ((!al_truthy(&(fp_only))) && al_truthy(&(xa_be_a64_pair_gap1_store(xs, x17_ok)))) {
                xa_be_a64_pair_gap1_store(xs, x17_ok)
            } else if (pairp(r2) && al_truthy(&(xa_be_a64_peep_mid_cand_p(m0, i1)))) {
                al_or(
                    xa_be_a64_peep_pair_over_one(i0, m0, r1),
                    || if pairp(tail(r2)) {
                        if al_truthy(&(xa_be_a64_peep_mid_cand_p(m0, head(r2)))) {
                            al_or(
                                xa_be_a64_peep_pair_over_two(i0, m0, i1, r2),
                                || if pairp(tail(tail(r2))) {
                                    if al_truthy(&(xa_be_a64_peep_mid_cand_p(m0, head(tail(r2))))) {
                                        xa_be_a64_peep_pair_over_three(i0, m0, i1, head(r2), tail(r2))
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
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        }
    }
}

/// Scan for the first pair so pair-free functions can retain their original list.
// local
fn xa_be_a64_peep_has_pair_p(xs: Val, fp_only: Val, x16_ok: Val, x17_ok: Val) -> Val {
    if pairp(xs) {
        if pairp(tail(xs)) {
            al_or(
                xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok),
                || xa_be_a64_peep_has_pair_p(tail(xs), fp_only, x16_ok, x17_ok)
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`).
// local
fn xa_be_a64_peep_has_rq_p(xs: Val) -> Val {
    if pairp(xs) {
        if al_eq(head(head(xs)), sym("ldr-rq")) {
            true
        } else {
            (if al_eq(head(head(xs)), sym("str-rq")) { true } else { xa_be_a64_peep_has_rq_p(tail(xs)) })
        }
    } else {
        None
    }
}

/// Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`.
// local
fn xa_be_a64_peep_a16_kill(ks: Val, r: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else if ((head(ks) == r) || (m.get(head(ks)) == r)) {
        xa_be_a64_peep_a16_kill(tail(ks), r, map_del(m, head(ks)))
    } else {
        xa_be_a64_peep_a16_kill(tail(ks), r, m)
    }
}

/// Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`.
// local
fn xa_be_a64_peep_a16_step(ins: Val, m: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("add-i")) && (nth(3, ins) == 16)) {
        let rd = nth(1, ins);
        let rn = nth(2, ins);
        let m1 = xa_be_a64_peep_a16_kill(map_keys(m), rd, m);
        if ((rd < 28) &&
            (rn < 28) &&
            (!(rd == rn)) &&
            (!(rd == 16)) &&
            (!(rn == 16)) &&
            (!(rd == 17)) &&
            (!(rn == 17))) {
            map_put(m1, rd, rn)
        } else {
            m1
        }
    } else if al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op))) {
        xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m)
    } else if al_eq(op, sym("ldp-off")) {
        let m1 = xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m);
        xa_be_a64_peep_a16_kill(map_keys(m1), nth(2, ins), m1)
    } else if al_eq(op, sym("ldp-post")) {
        let m1 = xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m);
        let m2 = xa_be_a64_peep_a16_kill(map_keys(m1), nth(2, ins), m1);
        xa_be_a64_peep_a16_kill(map_keys(m2), nth(3, ins), m2)
    } else if al_eq(op, sym("stp-pre")) {
        xa_be_a64_peep_a16_kill(map_keys(m), nth(3, ins), m)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") {
            true
        } else {
            None
        }
    })) {
        m
    } else {
        HashMap::new()
    }
}

/// Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`.
// local
fn xa_be_a64_peep_try_pair_rq(i0: Val, i1: Val, a16: Val) -> Val {
    let op0 = head(i0);
    let op1 = head(i1);
    if (!(al_eq(op0, op1) &&
        (al_eq(op0, sym("ldr-rq")) || al_eq(op0, sym("str-rq"))) &&
        (nth(4, i0) == 0) &&
        (nth(4, i1) == 0))) {
        None
    } else {
        let ld_p = al_eq(op0, sym("ldr-rq"));
        let rt0 = nth(1, i0);
        let rn0 = nth(2, i0);
        let rm0 = nth(3, i0);
        let rt1 = nth(1, i1);
        let rn1 = nth(2, i1);
        let rm1 = nth(3, i1);
        let fwd = (a16.contains_key(rm1) && (a16.get(rm1) == rm0));
        let rev = ((!al_truthy(&(fwd))) && (a16.contains_key(rm0) && (a16.get(rm0) == rm1)));
        let boff = (if al_truthy(&(fwd)) { rm0 } else { rm1 });
        let rlo = (if al_truthy(&(fwd)) { rt0 } else { rt1 });
        let rhi = (if al_truthy(&(fwd)) { rt1 } else { rt0 });
        if ((al_truthy(&(fwd)) || al_truthy(&(rev))) &&
            (rn0 == rn1) &&
            (rn0 < 28) &&
            (!(rn0 == 16)) &&
            (!(rn0 == 17)) &&
            (boff < 28) &&
            (!(boff == 16)) &&
            (!(boff == 17)) &&
            ((!al_truthy(&(ld_p))) || (!(rt0 == rt1)))) {
            vec![
                vec![sym("add-r"), 16, rn0, boff],
                vec![(if al_truthy(&(ld_p)) { sym("ldp-q-off") } else { sym("stp-q-off") }), rlo, rhi, 16, 0]
            ]
        } else {
            None
        }
    }
}

/// Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
/// only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
// local
fn xa_be_a64_peep_pair_rq_loop(xs: Val, a16: Val, x16_ok: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let i0 = head(xs);
        let r1 = tail(xs);
        let tail_2 = (if pairp(r1) { tail(r1) } else { None });
        let pr = if (pairp(r1) &&
                (al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 16))) ||
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok, 16))))) {
            xa_be_a64_peep_try_pair_rq(i0, head(r1), a16)
        } else {
            None
        };
        if (!pr.is_none()) {
            xa_be_a64_peep_pair_rq_loop(tail_2, a16, x16_ok, xa_rev_prepend(pr, acc))
        } else {
            xa_be_a64_peep_pair_rq_loop(r1, xa_be_a64_peep_a16_step(i0, a16), x16_ok, cons(i0, acc))
        }
    }
}

/// True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite.
// local
fn xa_be_a64_peep_fpinit_cross_p(ins: Val, off: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("lbl")) ||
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
        al_eq(op, sym("bl")) ||
        al_eq(op, sym("blr")) ||
        al_eq(op, sym("br")) ||
        al_eq(op, sym("ret")) ||
        al_eq(op, sym("brk")) ||
        al_eq(op, sym("svc"))) {
        None
    } else if al_eq(op, sym("stp-off")) {
        if (nth(3, ins) == 29) {
            {
                let o = al_wrap((nth(4, ins) * 8));
                ((al_wrap((o + 16)) <= off) || (al_wrap((off + 8)) <= o))
            }
        } else {
            None
        }
    } else if (al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) {
        if (nth(2, ins) == 29) {
            {
                let o = nth(3, ins);
                ((al_wrap((o + 8)) <= off) || (al_wrap((off + 8)) <= o))
            }
        } else {
            None
        }
    } else if (al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) {
        if (nth(2, ins) == 29) {
            if (!(nth(1, ins) == 29)) {
                {
                    let o = nth(3, ins);
                    ((al_wrap((o + 8)) <= off) || (al_wrap((off + 8)) <= o))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if al_eq(op, sym("ldp-off")) {
        if (nth(3, ins) == 29) {
            if (!(nth(1, ins) == 29)) {
                if (!(nth(2, ins) == 29)) {
                    {
                        let o = al_wrap((nth(4, ins) * 8));
                        ((al_wrap((o + 16)) <= off) || (al_wrap((off + 8)) <= o))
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
    } else if al_truthy(&(xa_be_a64_peep_pure_reg_mid_p(ins))) {
        (!(nth(1, ins) == 29))
    } else {
        None
    }
}

/// Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
/// whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
// local
fn xa_be_a64_peep_fpinit_find(xs: Val, off: Val, fuel: Val, written_m: Val, pref_rev: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) == off) &&
            al_truthy(&({
                let rv = nth(1, ins);
                ((rv >= 0) && ((rv <= 31) && ((!(rv == 29)) && (!written_m.contains_key(rv)))))
            }))) {
            cons(nth(1, ins), xa_rev_prepend(pref_rev, tail(xs)))
        } else if al_truthy(&(xa_be_a64_peep_fpinit_cross_p(ins, off))) {
            let wm1 = (if al_eq(op, sym("ldp-off")) { map_put(map_put(written_m, nth(1, ins), true), nth(2, ins), true) } else { (if (al_eq(op, sym("ldur-x")) ||
                al_eq(op, sym("ldr-x")) ||
                al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op)))) { map_put(written_m, nth(1, ins), true) } else { written_m }) });
            xa_be_a64_peep_fpinit_find(tail(xs), off, al_wrap((fuel - 1)), wm1, cons(ins, pref_rev))
        } else {
            None
        }
    }
}

/// Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
/// `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
// local
fn xa_be_a64_peep_fold_dead_fp_init(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((!acc.is_none()) && al_eq(op, sym("lbl"))) ||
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
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk")) ||
            al_eq(op, sym("svc"))) {
            xa_rev_prepend(acc, xs)
        } else if (al_eq(op, sym("stp-off")) &&
            (nth(3, ins) == 29) &&
            ((nth(1, ins) == 16) || (nth(2, ins) == 16))) {
            let rt1 = nth(1, ins);
            let rt2 = nth(2, ins);
            let q = nth(4, ins);
            let o1 = al_wrap((q * 8));
            let o2 = al_wrap((o1 + 8));
            let h1 = if ((rt1 == 16) && (o1 < -8)) {
                xa_be_a64_peep_fpinit_find(r1, o1, 16, HashMap::new(), None)
            } else {
                None
            };
            let rt1n = (if h1.is_none() { rt1 } else { head(h1) });
            let r1a = (if h1.is_none() { r1 } else { tail(h1) });
            let h2 = if ((rt2 == 16) && (o2 < -8)) {
                xa_be_a64_peep_fpinit_find(r1a, o2, 16, HashMap::new(), None)
            } else {
                None
            };
            let rt2n = (if h2.is_none() { rt2 } else { head(h2) });
            let r1b = (if h2.is_none() { r1a } else { tail(h2) });
            if (h1.is_none() && h2.is_none()) {
                xa_be_a64_peep_fold_dead_fp_init(r1, cons(ins, acc))
            } else {
                xa_be_a64_peep_fold_dead_fp_init(r1b, cons(vec![sym("stp-off"), rt1n, rt2n, 29, q], acc))
            }
        } else {
            xa_be_a64_peep_fold_dead_fp_init(r1, cons(ins, acc))
        }
    }
}

/// True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
/// `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
// local
fn xa_be_a64_peep_epi_op_p(ins: Val) -> Val {
    let op = head(ins);
    (
        (ins == vec![sym("mov-rr"), 31, 29]) ||
        (
            (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) ||
            (
                (
                    al_eq(op, sym("ldp-off")) &&
                    (
                        (nth(3, ins) == 29) &&
                        ((nth(1, ins) >= 19) && ((nth(1, ins) <= 28) && ((nth(2, ins) >= 19) && (nth(2, ins) <= 28))))
                    )
                ) ||
                (
                    (
                        (al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
                        ((nth(2, ins) == 29) && ((nth(1, ins) >= 19) && (nth(1, ins) <= 28)))
                    ) ||
                    (
                        (
                            al_eq(op, sym("ldp-d-off")) &&
                            (
                                (nth(3, ins) == 29) &&
                                ((nth(1, ins) >= 8) && ((nth(1, ins) <= 15) && ((nth(2, ins) >= 8) && (nth(2, ins) <= 15))))
                            )
                        ) ||
                        (
                            (
                                (al_eq(op, sym("ldur-d")) || al_eq(op, sym("ldr-d"))) &&
                                ((nth(2, ins) == 29) && ((nth(1, ins) >= 8) && (nth(1, ins) <= 15)))
                            ) ||
                            (al_eq(op, sym("add-i")) && ((nth(1, ins) == 31) && (nth(2, ins) == 31)))
                        )
                    )
                )
            )
        )
    )
}

/// Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`.
// local
fn xa_be_a64_peep_epi_take(rev_pref: Val, acc: Val, n: Val) -> Val {
    if (rev_pref.is_none() || (n >= 12) || (!al_truthy(&(xa_be_a64_peep_epi_op_p(head(rev_pref)))))) {
        vec![n, acc, rev_pref]
    } else {
        xa_be_a64_peep_epi_take(tail(rev_pref), cons(head(rev_pref), acc), al_wrap((n + 1)))
    }
}

/// True when `ins` is a tail-mergeable return or external tail-call terminator.
// local
fn xa_be_a64_peep_epi_term_p(ins: Val) -> Val {
    let op = head(ins);
    (
        al_eq(op, sym("ret")) ||
        (
            al_eq(op, sym("b")) &&
            (stringp(nth(1, ins)) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))))
        )
    )
}

/// True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`).
// local
fn xa_be_a64_peep_epi_const_lbl_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (lbl == "rt_val_t") {
            true
        } else {
            if (lbl == "rt_val_empty_str") {
                true
            } else {
                if (lbl.len() >= 5) {
                    {
                        let p5 = (&lbl[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                        ((p5 == "xsym_") || ((p5 == "xstr_") || (p5 == "xbig_")))
                    }
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`.
// local
fn xa_be_a64_peep_has_mv_store_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        (
            pairp(ins) &&
            (
                (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
                ((nth(2, ins) == 28) && (nth(3, ins) == 216))
            )
        )
    })) {
        true
    } else {
        xa_be_a64_peep_has_mv_store_p(tail(xs))
    }
}

/// Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
/// Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
// local
fn xa_be_a64_peep_epi_mv_pref(rem: Val) -> Val {
    let s0 = head(rem);
    let r = nth(1, s0);
    let r1 = tail(rem);
    let has_ldr = (
        (r == 16) &&
        (
            pairp(r1) &&
            ((head(r1) == vec![sym("ldr-x"), 16, 29, 0]) || (head(r1) == vec![sym("ldur-x"), 16, 29, 0]))
        )
    );
    let r2 = (if al_truthy(&(has_ldr)) { tail(r1) } else { r1 });
    let has_cnt = (
        pairp(r2) &&
        (
            (head(r2) == vec![sym("str-x"), 16, 28, 216]) ||
            (head(r2) == vec![sym("stur-x"), 16, 28, 216])
        )
    );
    let r3 = (if al_truthy(&(has_cnt)) { tail(r2) } else { r2 });
    let has_mov = if al_truthy(&(has_cnt)) {
        (
            pairp(r3) &&
            (al_eq(head(head(r3)), sym("movz")) && ((nth(1, head(r3)) == 16) && (nth(3, head(r3)) == 0)))
        )
    } else {
        None
    };
    let p0 = vec![s0];
    let p1 = (if al_truthy(&(has_ldr)) { cons(head(r1), p0) } else { p0 });
    let p2 = (if al_truthy(&(has_cnt)) { cons(head(r2), p1) } else { p1 });
    let p3 = (if al_truthy(&(has_mov)) { cons(head(r3), p2) } else { p2 });
    let n = al_wrap((1 + al_wrap(((if al_truthy(&(has_ldr)) { 1 } else { 0 }) + al_wrap(((if al_truthy(&(has_cnt)) { 1 } else { 0 }) + (if al_truthy(&(has_mov)) { 1 } else { 0 })))))));
    cons(n, p3)
}

/// Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
/// returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
/// their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
// local
fn xa_be_a64_peep_epi_match(term: Val, rev_pref: Val, has_mv: Val) -> Val {
    if (pairp(rev_pref) && (head(rev_pref) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
        let tk = xa_be_a64_peep_epi_take(rev_pref, None, 0);
        let n = nth(0, tk);
        let core = nth(1, tk);
        let rem = nth(2, tk);
        let has_clr = (pairp(rem) && (head(rem) == vec![sym("str-x"), 31, 28, 224]));
        let is_mv_pub = if al_truthy(&(has_mv)) {
            (
                pairp(rem) &&
                (
                    al_eq(head(head(rem)), sym("str-x")) &&
                    ((nth(2, head(rem)) == 28) && ((nth(3, head(rem)) == 224) && (!(nth(1, head(rem)) == 31))))
                )
            )
        } else {
            None
        };
        if (n < 2) {
            None
        } else if al_truthy(&(is_mv_pub)) {
            let mv = xa_be_a64_peep_epi_mv_pref(rem);
            vec![al_wrap((n + head(mv))), None, cons(term, xa_append_fast(tail(mv), core))]
        } else {
            vec![n, has_clr, cons(term, core)]
        }
    } else if (al_eq(head(term), sym("ret")) &&
        pairp(rev_pref) &&
        (head(rev_pref) == vec![sym("str-x"), 31, 28, 224]) &&
        pairp(tail(rev_pref)) &&
        al_eq(head(head(tail(rev_pref))), sym("adr-ldr-x")) &&
        (nth(1, head(tail(rev_pref))) == 0) &&
        al_truthy(&(xa_be_a64_peep_epi_const_lbl_p(nth(2, head(tail(rev_pref))))))) {
        vec![2, None, vec![term, head(tail(rev_pref)), vec![sym("str-x"), 31, 28, 224]]]
    } else if (al_eq(head(term), sym("ret")) &&
        pairp(rev_pref) &&
        al_eq(head(head(rev_pref)), sym("adr-ldr-x")) &&
        (nth(1, head(rev_pref)) == 0) &&
        al_truthy(&(xa_be_a64_peep_epi_const_lbl_p(nth(2, head(rev_pref)))))) {
        vec![1, None, vec![term, head(rev_pref)]]
    } else {
        None
    }
}

/// Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order.
// local
fn xa_be_a64_peep_epi_scan(xs: Val, rev_pref: Val, lbls_m: Val, cnt_m: Val, order: Val, has_mv: Val) -> Val {
    if xs.is_none() {
        vec![lbls_m, cnt_m, reverse(order)]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_peep_epi_scan(tail(xs), None, map_put(lbls_m, nth(1, ins), true), cnt_m, order, has_mv)
        } else if al_truthy(&(xa_be_a64_peep_epi_term_p(ins))) {
            let mt = xa_be_a64_peep_epi_match(ins, rev_pref, has_mv);
            if mt.is_none() {
                xa_be_a64_peep_epi_scan(tail(xs), None, lbls_m, cnt_m, order, has_mv)
            } else {
                let has_clr = nth(1, mt);
                let key = nth(2, mt);
                let prev = cnt_m.get(key);
                let tot = al_wrap(((if prev.is_none() { 0 } else { head(prev) }) + 1));
                let clr = al_wrap(((if prev.is_none() { 0 } else { tail(prev) }) + (if al_truthy(&(has_clr)) { 1 } else { 0 })));
                let ord1 = (if prev.is_none() { cons(key, order) } else { order });
                xa_be_a64_peep_epi_scan(tail(xs), None, lbls_m, map_put(cnt_m, key, cons(tot, clr)), ord1, has_mv)
            }
        } else {
            xa_be_a64_peep_epi_scan(tail(xs), cons(ins, rev_pref), lbls_m, cnt_m, order, has_mv)
        }
    }
}

/// Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`.
// local
fn xa_be_a64_peep_epi_fresh_lbl(pfx: Val, lbls_m: Val, idx: Val) -> Val {
    let cand = concat(pfx, idx.to_string());
    if lbls_m.contains_key(cand) {
        xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, al_wrap((idx + 1)))
    } else {
        cons(cand, al_wrap((idx + 1)))
    }
}

/// Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`.
// local
fn xa_be_a64_peep_epi_plan(order: Val, cnt_m: Val, pfx: Val, lbls_m: Val, idx: Val, plan_m: Val) -> Val {
    if order.is_none() {
        plan_m
    } else {
        let key = head(order);
        let cc = cnt_m.get(key);
        let tot = head(cc);
        let clr = tail(cc);
        if (tot < 2) {
            xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lbls_m, idx, plan_m)
        } else {
            let f0 = xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, idx);
            let l0 = head(f0);
            let lm1 = map_put(lbls_m, l0, true);
            let idx1 = tail(f0);
            if (clr == tot) {
                xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, vec![sym("clr-only"), l0]))
            } else if (clr == 0) {
                xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, vec![sym("core-only"), l0]))
            } else if (clr == 1) {
                xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, vec![sym("one-clr"), l0]))
            } else {
                let f1 = xa_be_a64_peep_epi_fresh_lbl(pfx, lm1, idx1);
                let l1 = head(f1);
                xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, map_put(lm1, l1, true), tail(f1), map_put(plan_m, key, vec![sym("dual"), l0, l1]))
            }
        }
    }
}

/// Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`.
// local
fn xa_be_a64_peep_epi_rw(xs: Val, plan_m: Val, emitted_m: Val, acc: Val, chg: Val, has_mv: Val) -> Val {
    if xs.is_none() {
        cons(chg, reverse(acc))
    } else {
        let ins = head(xs);
        if al_truthy(&(xa_be_a64_peep_epi_term_p(ins))) {
            let mt = xa_be_a64_peep_epi_match(ins, acc, has_mv);
            let plan = (if mt.is_none() { None } else { plan_m.get(nth(2, mt)) });
            if plan.is_none() {
                xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(ins, acc), chg, has_mv)
            } else {
                let n = nth(0, mt);
                let has_clr = nth(1, mt);
                let key = nth(2, mt);
                let seq = tail(key);
                let base_core = xa_obj_bss_drop(acc, n);
                let base_clr = (if al_truthy(&(has_clr)) { tail(base_core) } else { base_core });
                let pk = nth(0, plan);
                let l0 = nth(1, plan);
                let done = emitted_m.contains_key(key);
                if al_eq(pk, sym("clr-only")) {
                    if al_truthy(&(done)) {
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(vec![sym("b"), l0], base_clr), true, has_mv)
                    } else {
                        let acc1 = cons(
                            ins,
                            xa_rev_prepend(seq, cons(vec![sym("str-x"), 31, 28, 224], cons(vec![sym("lbl"), l0], base_clr)))
                        );
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, true), acc1, true, has_mv)
                    }
                } else if al_eq(pk, sym("core-only")) {
                    if al_truthy(&(done)) {
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(vec![sym("b"), l0], base_core), true, has_mv)
                    } else {
                        let acc1 = cons(ins, xa_rev_prepend(seq, cons(vec![sym("lbl"), l0], base_core)));
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, true), acc1, true, has_mv)
                    }
                } else if al_eq(pk, sym("one-clr")) {
                    if al_truthy(&(has_clr)) {
                        let acc1 = cons(ins, xa_rev_prepend(seq, cons(vec![sym("lbl"), l0], base_core)));
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, acc1, true, has_mv)
                    } else {
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(vec![sym("b"), l0], base_core), true, has_mv)
                    }
                } else {
                    let l1 = nth(2, plan);
                    if (!al_truthy(&(has_clr))) {
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(vec![sym("b"), l1], base_core), true, has_mv)
                    } else if al_truthy(&(done)) {
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(vec![sym("b"), l0], base_clr), true, has_mv)
                    } else {
                        let acc1 = cons(
                            ins,
                            xa_rev_prepend(
                                seq,
                                cons(
                                    vec![sym("lbl"), l1],
                                    cons(vec![sym("str-x"), 31, 28, 224], cons(vec![sym("lbl"), l0], base_clr))
                                )
                            )
                        );
                        xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, true), acc1, true, has_mv)
                    }
                }
            }
        } else {
            xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(ins, acc), chg, has_mv)
        }
    }
}

/// Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil.
// local
fn xa_be_a64_peep_retblk_take(xs: Val, acc: Val, n: Val) -> Val {
    if (xs.is_none() || (n >= 12)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("ret")) {
            if (n >= 1) {
                cons(reverse(cons(ins, acc)), tail(xs))
            } else {
                None
            }
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") || __xar_case_k == sym("svc") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("bytes") || __xar_case_k == sym("zeros") || __xar_case_k == sym("u32") || __xar_case_k == sym("u64") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") || __xar_case_k == sym("air-mark") {
                true
            } else {
                None
            }
        })) {
            None
        } else {
            xa_be_a64_peep_retblk_take(tail(xs), cons(ins, acc), al_wrap((n + 1)))
        }
    }
}

/// Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`).
// local
fn xa_be_a64_peep_retblk_scan(xs: Val, dead_ft: Val, nonbr_m: Val, seen_m: Val, dup_m: Val) -> Val {
    if xs.is_none() {
        dup_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_truthy(&(dead_ft)) &&
            al_eq(op, sym("lbl")) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(nonbr_m.contains_key(nth(1, ins))))) {
            let tk = xa_be_a64_peep_retblk_take(r1, None, 0);
            if tk.is_none() {
                xa_be_a64_peep_retblk_scan(r1, None, nonbr_m, seen_m, dup_m)
            } else {
                let l = nth(1, ins);
                let body = head(tk);
                let first = seen_m.get(body);
                if first.is_none() {
                    xa_be_a64_peep_retblk_scan(tail(tk), true, nonbr_m, map_put(seen_m, body, l), dup_m)
                } else {
                    xa_be_a64_peep_retblk_scan(tail(tk), true, nonbr_m, seen_m, map_put(dup_m, l, first))
                }
            }
        } else {
            let dft1 = (
                al_eq(op, sym("b")) ||
                (
                    al_eq(op, sym("b-far")) ||
                    (al_eq(op, sym("ret")) || (al_eq(op, sym("brk")) || al_eq(op, sym("br"))))
                )
            );
            xa_be_a64_peep_retblk_scan(r1, dft1, nonbr_m, seen_m, dup_m)
        }
    }
}

/// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks.
// local
fn xa_be_a64_peep_retblk_rw(xs: Val, dup_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("lbl")) && dup_m.contains_key(nth(1, ins))) {
            let tk = xa_be_a64_peep_retblk_take(r1, None, 0);
            if tk.is_none() {
                xa_be_a64_peep_retblk_rw(r1, dup_m, cons(ins, acc))
            } else {
                xa_be_a64_peep_retblk_rw(tail(tk), dup_m, acc)
            }
        } else if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
            let hit = dup_m.get(nth(1, ins));
            xa_be_a64_peep_retblk_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, hit] }), acc))
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbnz-far"))) {
            let hit = dup_m.get(nth(2, ins));
            xa_be_a64_peep_retblk_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, nth(1, ins), hit] }), acc))
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far"))) {
            let hit = dup_m.get(nth(3, ins));
            xa_be_a64_peep_retblk_rw(r1, dup_m, cons((if hit.is_none() { ins } else { vec![op, nth(1, ins), nth(2, ins), hit] }), acc))
        } else {
            xa_be_a64_peep_retblk_rw(r1, dup_m, cons(ins, acc))
        }
    }
}

/// Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns).
// local
fn xa_be_a64_peep_dedup_ret_blks(xs: Val, bp_lbls: Val) -> Val {
    if ((xa_be_a64_ir_count_op_loop(xs, sym("ret"), 0) < 2) ||
        al_truthy(&(xa_be_a64_peep_has_op_p(xs, sym("br"))))) {
        xs
    } else {
        let nonbr0 = (if bp_lbls.is_none() { HashMap::new() } else { bp_lbls });
        let nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, nonbr0);
        let dup_m = xa_be_a64_peep_retblk_scan(xs, None, nonbr_m, HashMap::new(), HashMap::new());
        if (dup_m.len() == 0) {
            xs
        } else {
            xa_be_a64_peep_retblk_rw(xs, dup_m, None)
        }
    }
}

/// Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
/// and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
// local
fn xa_be_a64_peep_merge_epilogues_bp(xs: Val, bp_lbls: Val) -> Val {
    if ((!(pairp(xs) && al_eq(head(head(xs)), sym("lbl")) && stringp(head(tail(head(xs)))))) ||
        al_truthy(&(xa_be_a64_str_pfx_p(head(tail(head(xs))), "__xat_")))) {
        xs
    } else {
        let has_mv = xa_be_a64_peep_has_mv_store_p(xs);
        let sc = xa_be_a64_peep_epi_scan(xs, None, HashMap::new(), HashMap::new(), None, has_mv);
        let lbls_m = nth(0, sc);
        let cnt_m = nth(1, sc);
        let order = nth(2, sc);
        let xs1 = if (cnt_m.len() == 0) {
            xs
        } else {
            {
                let pfx = concat(".Ltm_", concat(head(tail(head(xs))), "_"));
                let plan_m = xa_be_a64_peep_epi_plan(order, cnt_m, pfx, lbls_m, 0, HashMap::new());
                if (plan_m.len() == 0) {
                    xs
                } else {
                    let rw = xa_be_a64_peep_epi_rw(xs, plan_m, HashMap::new(), None, None, has_mv);
                    if al_truthy(&(head(rw))) {
                        xa_be_a64_peep_strip_dead_blks(xa_be_a64_peep_thread_jmps_bp(tail(rw), bp_lbls))
                    } else {
                        xs
                    }
                }
            }
        };
        xa_be_a64_peep_dedup_ret_blks(xs1, bp_lbls)
    }
}

/// Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
/// Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
pub fn xa_be_a64_peep_pair_ldst_ex_bp(xs: Val, acc: Val, fp_only: Val, bp_lbls: Val) -> Val {
    let ue = (if al_truthy(&(fp_only)) { 3 } else { xa_be_a64_peep_regs1617_ue_loop(xs, None, None, 0) });
    let x16_ok = ((ue & 1) == 0);
    let x17_ok = ((ue & 2) == 0);
    let xs1 = if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_has_pair_p(xs, fp_only, x16_ok, x17_ok)))))) {
        xs
    } else {
        xa_be_a64_peep_pair_ldst_loop(xs, acc, fp_only, x16_ok, x17_ok)
    };
    let xs2 = if ((!(al_eq(xs1, xs))) && al_truthy(&(xa_be_a64_peep_has_pair_p(xs1, fp_only, x16_ok, x17_ok)))) {
        xa_be_a64_peep_pair_ldst_loop(xs1, None, fp_only, x16_ok, x17_ok)
    } else {
        xs1
    };
    let xs3 = if ((!al_truthy(&(fp_only))) && al_truthy(&(xa_be_a64_peep_has_rq_p(xs2)))) {
        xa_be_a64_peep_pair_rq_loop(xs2, HashMap::new(), (!(al_truthy(&(xa_be_a64_peep_x16_ue_p(xs2, None))))), None)
    } else {
        xs2
    };
    let xs4 = if ((!al_truthy(&(fp_only))) && acc.is_none()) {
        xa_be_a64_peep_fold_dead_fp_init(xs3, None)
    } else {
        xs3
    };
    if ((!al_truthy(&(fp_only))) && acc.is_none()) {
        xa_be_a64_peep_merge_epilogues_bp(xs4, bp_lbls)
    } else {
        xs4
    }
}

pub fn xa_be_a64_peep_pair_ldst_ex(xs: Val, acc: Val, fp_only: Val) -> Val {
    xa_be_a64_peep_pair_ldst_ex_bp(xs, acc, fp_only, None)
}

/// Emit each replacement in order and advance past its consumed instructions.
// local
fn xa_be_a64_peep_pair_ldst_loop(xs: Val, acc: Val, fp_only: Val, x16_ok: Val, x17_ok: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let paired = xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok);
        if paired.is_none() {
            xa_be_a64_peep_pair_ldst_loop(tail(xs), cons(head(xs), acc), fp_only, x16_ok, x17_ok)
        } else {
            xa_be_a64_peep_pair_ldst_loop(head(paired), xa_rev_prepend(tail(paired), acc), fp_only, x16_ok, x17_ok)
        }
    }
}

/// Return true when opcode `op` defines a single GPR in operand slot 1.
pub fn xa_be_a64_peep_single_gpr_def_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        true
    } else {
        None
    }
}

/// Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl.
pub fn xa_be_a64_peep_trim_acc_lbl(acc: Val, lbl: Val) -> Val {
    if acc.is_none() {
        acc
    } else {
        let p0 = head(acc);
        let op0 = head(p0);
        if (al_eq(op0, sym("b")) && (nth(1, p0) == lbl)) {
            xa_be_a64_peep_trim_acc_lbl(tail(acc), lbl)
        } else if ((al_eq(op0, sym("bcond")) ||
                al_eq(op0, sym("cbz")) ||
                al_eq(op0, sym("cbnz")) ||
                al_eq(op0, sym("tbz")) ||
                al_eq(op0, sym("tbnz"))) &&
            (xa_be_a64_peep_br_tgt(p0) == lbl)) {
            xa_be_a64_peep_trim_acc_lbl(tail(acc), lbl)
        } else if (al_eq(op0, sym("b")) &&
            pairp(tail(acc)) &&
            al_truthy(&({
                let p1 = head(tail(acc));
                let op1 = head(p1);
                (
                    (
                        al_eq(op1, sym("bcond")) ||
                        (
                            al_eq(op1, sym("cbz")) ||
                            (al_eq(op1, sym("cbnz")) || (al_eq(op1, sym("tbz")) || al_eq(op1, sym("tbnz"))))
                        )
                    ) &&
                    (xa_be_a64_peep_br_tgt(p1) == lbl)
                )
            }))) {
            let inv = xa_be_a64_peep_invert_br(head(tail(acc)), nth(1, p0));
            if (!inv.is_none()) {
                cons(inv, tail(tail(acc)))
            } else {
                acc
            }
        } else {
            acc
        }
    }
}

/// Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
/// or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
pub fn xa_be_a64_peep_fold_addr_rx(ins: Val, ins1: Val, rest: Val) -> Val {
    let op = head(ins);
    let rd = nth(1, ins);
    let rn = nth(2, ins);
    let rm = nth(3, ins);
    let sh = (if al_eq(op, sym("add-r-lsl")) { nth(4, ins) } else { 0 });
    if (!((rd < 31) &&
        (rn < 31) &&
        (rm < 31) &&
        (!(rd == 29)) &&
        (nth(2, ins1) == rd) &&
        (nth(3, ins1) == 0))) {
        None
    } else {
        let li = xa_be_a64_peep_load_rx_info(head(ins1));
        if ((!li.is_none()) &&
            al_truthy(&(if al_truthy(&(xa_be_a64_peep_fp_rx_op_p(head(li)))) {
                xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4)
            } else {
                (if (nth(1, ins1) == rd) { true } else { xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4) })
            }))) {
            if (sh == 0) {
                vec![head(li), nth(1, ins1), rn, rm, 0]
            } else if ((tail(li) > 0) && (sh == tail(li))) {
                vec![head(li), nth(1, ins1), rn, rm, 1]
            } else {
                None
            }
        } else {
            let si = xa_be_a64_peep_store_rx_info(head(ins1));
            if ((!si.is_none()) &&
                (al_truthy(&(xa_be_a64_peep_fp_rx_op_p(head(si)))) || (!(nth(1, ins1) == rd))) &&
                al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4)))) {
                if (sh == 0) {
                    vec![head(si), nth(1, ins1), rn, rm, 0]
                } else if ((tail(si) > 0) && (sh == tail(si))) {
                    vec![head(si), nth(1, ins1), rn, rm, 1]
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`.
pub fn xa_be_a64_peep_fold_mov_cmp_br(d: Val, s: Val, r1: Val, ret1_m: Val) -> Val {
    if (!((d >= 1) && (d <= 17) && pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1))))) {
        None
    } else {
        let ins1 = head(r1);
        let op1 = head(ins1);
        let ins2 = head(tail(r1));
        let ins3 = head(tail(tail(r1)));
        if ((al_eq(op1, sym("cmp-i")) || al_eq(op1, sym("tst-bm")) || al_eq(op1, sym("tst-bm0"))) &&
            (nth(1, ins1) == d) &&
            al_eq(head(ins2), sym("bcond")) &&
            ret1_m.contains_key(nth(2, ins2))) {
            let f3 = xa_be_a64_peep_fold_mov_op(d, s, ins3);
            if f3.is_none() {
                None
            } else {
                let i1p = if al_eq(op1, sym("cmp-i")) {
                    vec![sym("cmp-i"), s, nth(2, ins1)]
                } else {
                    vec![op1, s, nth(2, ins1), nth(3, ins1)]
                };
                cons(i1p, cons(ins2, cons(f3, tail(tail(tail(r1))))))
            }
        } else {
            None
        }
    }
}

/// Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`.
pub fn xa_be_a64_peep_rt_sv_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (lbl.len() >= 6) {
            if (al_at(lbl, 0) == 114) {
                if (al_at(lbl, 1) == 116) {
                    if (al_at(lbl, 2) == 95) {
                        {
                            match al_at(lbl, 3) {
                                97 => {
                                    (
                                        (lbl == "rt_add2") ||
                                        ((lbl == "rt_add2_fold") || ((lbl == "rt_alloc") || (lbl == "rt_alloc_slow")))
                                    )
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
                                                                                (lbl == "rt_b_map_get_raw") ||
                                                                                (
                                                                                    (lbl == "rt_b_map_get_sym_raw") ||
                                                                                    (
                                                                                        (lbl == "rt_b_map_get_id_sub") ||
                                                                                        (
                                                                                            (lbl == "rt_b_map_get_str_sub") ||
                                                                                            (
                                                                                                (lbl == "rt_b_map_has") ||
                                                                                                (
                                                                                                    (lbl == "rt_b_map_del") ||
                                                                                                    (
                                                                                                        (lbl == "rt_b_map_keys") ||
                                                                                                        (
                                                                                                            (lbl == "rt_b_make_map") ||
                                                                                                            (
                                                                                                                (lbl == "rt_b_reverse") ||
                                                                                                                (
                                                                                                                    (lbl == "rt_b_substring") ||
                                                                                                                    (
                                                                                                                        (lbl == "rt_b_lt") ||
                                                                                                                        (
                                                                                                                            (lbl == "rt_b_gt") ||
                                                                                                                            (
                                                                                                                                (lbl == "rt_b_le") ||
                                                                                                                                (
                                                                                                                                    (lbl == "rt_b_ge") ||
                                                                                                                                    (
                                                                                                                                        (lbl == "rt_b_num_eq") ||
                                                                                                                                        (
                                                                                                                                            (lbl == "rt_b_char_code_at") ||
                                                                                                                                            (
                                                                                                                                                (lbl == "rt_b_char_code") ||
                                                                                                                                                (
                                                                                                                                                    (lbl == "rt_b_int") ||
                                                                                                                                                    (
                                                                                                                                                        (lbl == "rt_b_string_ref") ||
                                                                                                                                                        (
                                                                                                                                                            (lbl == "rt_b_car") ||
                                                                                                                                                            (
                                                                                                                                                                (lbl == "rt_b_cdr") ||
                                                                                                                                                                (
                                                                                                                                                                    (lbl == "rt_b_bytes_concat") ||
                                                                                                                                                                    (
                                                                                                                                                                        (lbl == "rt_b_string_append") ||
                                                                                                                                                                        (
                                                                                                                                                                            (lbl == "rt_b_string_downcase") ||
                                                                                                                                                                            (
                                                                                                                                                                                (lbl == "rt_b_format_sexp") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (lbl == "rt_b_str") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (lbl == "rt_b_sym") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (lbl == "rt_b_len") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (lbl == "rt_b_length") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (lbl == "rt_b_nth") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (lbl == "rt_b_elt") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (lbl == "rt_b_member") ||
                                                                                                                                                                                                            ((lbl == "rt_b_append") || ((lbl == "rt_b_assoc") || (lbl == "rt_b_put")))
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
                                    ((lbl == "rt_fbip_reverse") || (lbl == "rt_fbip_map_put"))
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

/// Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected).
pub fn xa_be_a64_peep_csig_kill(d: Val, cmp_sig: Val) -> Val {
    if (cmp_sig.is_none() || ((!(d == nth(1, cmp_sig))) && (!(d == nth(2, cmp_sig))))) {
        cmp_sig
    } else {
        None
    }
}

/// Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked).
pub fn xa_be_a64_peep_fpd_set(d: Val, derived_p: Val, fpd: Val) -> Val {
    let bit = xa_be_a64_peep_gbit(d);
    if al_truthy(&(derived_p)) {
        (fpd | bit)
    } else {
        (fpd ^ (fpd & bit))
    }
}

/// True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`.
pub fn xa_be_a64_peep_fpd_src_p(r: Val, fpd: Val) -> Val {
    ((r == 29) || (!((fpd & xa_be_a64_peep_gbit(r)) == 0)))
}

/// True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
/// the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
pub fn xa_be_a64_peep_fpd_alu1_p(ins: Val, op: Val, fpd: Val, ssm: Val) -> Val {
    let s = nth(2, ins);
    if (!(s == 29)) {
        (!((fpd & xa_be_a64_peep_gbit(s)) == 0))
    } else if al_eq(op, sym("mov-rr")) {
        (0 >= ssm)
    } else if (al_eq(op, sym("add-i")) || al_eq(op, sym("adds-i"))) {
        (nth(3, ins) >= ssm)
    } else if (al_eq(op, sym("sub-i")) || al_eq(op, sym("subs-i"))) {
        (al_wrap((0 - nth(3, ins))) >= ssm)
    } else if (al_eq(op, sym("add-i12")) || al_eq(op, sym("adds-i12"))) {
        (al_wrap((nth(3, ins) * 4096)) >= ssm)
    } else if (al_eq(op, sym("sub-i12")) || al_eq(op, sym("subs-i12"))) {
        (al_wrap((0 - al_wrap((nth(3, ins) * 4096)))) >= ssm)
    } else {
        true
    }
}

/// Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
/// at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
pub fn xa_be_a64_peep_fpd_lbl_in(env: Val, l: Val) -> Val {
    let in0 = env[0].get(l);
    let in_ = (if in0.is_none() { 0 } else { in0 });
    let addr_p = env[3].contains_key(l);
    let in1 = if (al_truthy(&(addr_p)) || ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(l)))) && (!(l == env[4])))) {
        (in_ | env[1])
    } else {
        in_
    };
    if al_truthy(&(addr_p)) {
        (in1 | env[2])
    } else {
        in1
    }
}

/// Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
/// theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
pub fn xa_be_a64_peep_fpd_step(ins: Val, fpd: Val, env: Val, ssm: Val) -> Val {
    let op = head(ins);
    let esc = env[5];
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") {
        if al_truthy(&(esc)) {
            536870911
        } else {
            (fpd | xa_be_a64_peep_fpd_lbl_in(env, nth(1, ins)))
        }
    } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
        0
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        xa_be_a64_peep_fpd_set(nth(1, ins), xa_be_a64_peep_fpd_alu1_p(ins, op, fpd, ssm), fpd)
    } else if __xar_case_k == sym("movk") {
        xa_be_a64_peep_fpd_set(nth(1, ins), xa_be_a64_peep_fpd_src_p(nth(1, ins), fpd), fpd)
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") {
        xa_be_a64_peep_fpd_set(nth(1, ins), al_or(xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd), || xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd)), fpd)
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        xa_be_a64_peep_fpd_set(nth(1, ins), al_or(
            xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd),
            || al_or(xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd), || xa_be_a64_peep_fpd_src_p(nth(4, ins), fpd))
        ), fpd)
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("cset") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        xa_be_a64_peep_fpd_set(nth(1, ins), None, fpd)
    } else if __xar_case_k == sym("adr-str-x") {
        xa_be_a64_peep_fpd_set(nth(2, ins), None, fpd)
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        xa_be_a64_peep_fpd_set(nth(1, ins), esc, fpd)
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xa_be_a64_peep_fpd_set(nth(2, ins), esc, fpd)
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") {
        xa_be_a64_peep_fpd_set(nth(2, ins), esc, xa_be_a64_peep_fpd_set(nth(1, ins), esc, fpd))
    } else if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        if al_truthy(&(esc)) {
            (fpd | 262143)
        } else {
            (fpd ^ (fpd & 262143))
        }
    } else if __xar_case_k == sym("svc") {
        xa_be_a64_peep_fpd_set(0, esc, fpd)
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("zeros") || __xar_case_k == sym("bytes") || __xar_case_k == sym("u64") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
        fpd
    } else {
        536870911
    }
}

/// True when store `ins` addresses memory through a base or index register that may hold an x29-derived address.
pub fn xa_be_a64_peep_fpd_store_hit_p(ins: Val, fpd: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        (!((fpd & xa_be_a64_peep_gbit(nth(2, ins))) == 0))
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        (!((fpd & (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) == 0))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        (!((fpd & xa_be_a64_peep_gbit(nth(3, ins))) == 0))
    } else {
        None
    }
}

/// True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
/// x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
pub fn xa_be_a64_peep_fpd_esc_data_p(r: Val, b: Val, fpd: Val) -> Val {
    if (!((fpd & xa_be_a64_peep_gbit(r)) == 0)) {
        true
    } else if (!(r == 29)) {
        None
    } else {
        ((b == 29) || ((b == 31) || (!((fpd & xa_be_a64_peep_gbit(b)) == 0))))
    }
}

/// True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
/// `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
pub fn xa_be_a64_peep_fpd_escape_p(ins: Val, fpd: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(2, ins), fpd)
    } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        xa_be_a64_peep_fpd_esc_data_p(nth(2, ins), nth(3, ins), fpd)
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(3, ins), fpd)
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") {
        if (!((nth(1, ins) == 29) && (nth(2, ins) == 30) && (nth(3, ins) == 31))) {
            al_or(
                xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(3, ins), fpd),
                || xa_be_a64_peep_fpd_esc_data_p(nth(2, ins), nth(3, ins), fpd)
            )
        } else {
            None
        }
    } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("msr-sysreg") {
        xa_be_a64_peep_fpd_src_p(nth(1, ins), fpd)
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
        xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd)
    } else if __xar_case_k == sym("v-dup-gpr") {
        xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd)
    } else {
        None
    }
}

/// Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points.
pub fn xa_be_a64_peep_fpd_addr_lbls(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        xa_be_a64_peep_fpd_addr_lbls(tail(xs), {
            let __xar_case_k = head(ins);
            if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
                map_put(acc, nth(2, ins), true)
            } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
                map_put(acc, nth(1, ins), true)
            } else {
                acc
            }
        })
    }
}

/// Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth.
pub fn xa_be_a64_peep_fpd_join(r: Val, l: Val, fpd: Val) -> Val {
    let in_m = r[0];
    let old0 = in_m.get(l);
    let old = (if old0.is_none() { 0 } else { old0 });
    let new = (old | fpd);
    if (new == old) {
        r
    } else {
        vec![map_put(in_m, l, new), r[1], r[2], true]
    }
}

/// One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
/// and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
pub fn xa_be_a64_peep_fpd_scan(xs: Val, fpd: Val, env: Val, ssm: Val, r: Val) -> Val {
    if xs.is_none() {
        r
    } else {
        let ins = head(xs);
        if al_truthy(&(xa_be_a64_peep_fpd_escape_p(ins, fpd))) {
            None
        } else {
            xa_be_a64_peep_fpd_scan(tail(xs), xa_be_a64_peep_fpd_step(ins, fpd, env, ssm), env, ssm, if (fpd == 0) {
                r
            } else {
                {
                    let __xar_case_k = head(ins);
                    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
                        xa_be_a64_peep_fpd_join(r, nth(1, ins), fpd)
                    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
                        xa_be_a64_peep_fpd_join(r, nth(2, ins), fpd)
                    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
                        xa_be_a64_peep_fpd_join(r, nth(3, ins), fpd)
                    } else if __xar_case_k == sym("br") {
                        if ((r[1] | fpd) == r[1]) {
                            r
                        } else {
                            vec![r[0], (r[1] | fpd), r[2], true]
                        }
                    } else if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
                        if ((r[2] | fpd) == r[2]) {
                            r
                        } else {
                            vec![r[0], r[1], (r[2] | fpd), true]
                        }
                    } else {
                        r
                    }
                }
            })
        }
    }
}

/// Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
/// for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
pub fn xa_be_a64_peep_fpd_fix(xs: Val, env: Val, ssm: Val, iters: Val) -> Val {
    let r = xa_be_a64_peep_fpd_scan(xs, 0, env, ssm, vec![env[0], env[1], env[2], None]);
    if (r.is_none() || (al_truthy(&(r[3])) && (iters <= 0))) {
        vec![HashMap::new(), 536870911, 536870911, env[3], env[4], true]
    } else if (!al_truthy(&(r[3]))) {
        env
    } else {
        xa_be_a64_peep_fpd_fix(xs, vec![r[0], r[1], r[2], env[3], env[4], None], ssm, al_wrap((iters - 1)))
    }
}

/// Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`.
// local
fn xa_be_a64_peep_fpd_may_derive_p(xs: Val, ssm: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("cset") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("zeros") || __xar_case_k == sym("bytes") || __xar_case_k == sym("u64") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
            if ((nth(2, ins) == 29) &&
                (head(tail(ins)) < 29) &&
                al_truthy(&(xa_be_a64_peep_fpd_alu1_p(ins, op, 0, ssm)))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") {
            if ((head(tail(ins)) < 29) && ((nth(2, ins) == 29) || (nth(3, ins) == 29))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
            if ((head(tail(ins)) < 29) && ((nth(2, ins) == 29) || (nth(3, ins) == 29) || (nth(4, ins) == 29))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
            if ((head(tail(ins)) == 29) && ((nth(2, ins) == 29) || (nth(2, ins) == 31))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
            if ((nth(2, ins) == 29) && ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
            if ((nth(1, ins) == 29) && ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") {
            if ((!((head(tail(ins)) == 29) && (nth(2, ins) == 30) && (nth(3, ins) == 31))) &&
                ((head(tail(ins)) == 29) || (nth(2, ins) == 29)) &&
                ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("msr-sysreg") {
            if (head(tail(ins)) == 29) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
            if (nth(2, ins) == 29) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else if __xar_case_k == sym("v-dup-gpr") {
            if (nth(3, ins) == 29) {
                true
            } else {
                xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
            }
        } else {
            true
        }
    }
}

/// Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`).
pub fn xa_be_a64_peep_fpd_env(xs: Val, ssm: Val) -> Val {
    if ((ssm >= 0) || (!(al_truthy(&(xa_be_a64_peep_fpd_may_derive_p(xs, ssm)))))) {
        None
    } else {
        xa_be_a64_peep_fpd_fix(xs, vec![
            HashMap::new(),
            0,
            0,
            xa_be_a64_peep_fpd_addr_lbls(xs, HashMap::new()),
            (if (pairp(xs) && al_eq(head(head(xs)), sym("lbl"))) { nth(1, head(xs)) } else { None }),
            None
        ], ssm, 64)
    }
}

/// Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
/// when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
pub fn xa_be_a64_peep_fold_cset_bitop(ins: Val, ins1: Val, tail_2: Val, ext_m: Val) -> Val {
    let op1 = head(ins1);
    if (!(al_eq(head(ins), sym("cset")) &&
        (al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r"))) &&
        (xa_be_a64_cc_code(nth(2, ins)) < 14))) {
        None
    } else {
        let d = nth(1, ins);
        let cc = nth(2, ins);
        let xd = nth(1, ins1);
        let a = nth(2, ins1);
        let b = nth(3, ins1);
        let other = (if ((a == d) && (!(b == d))) { b } else { (if ((b == d) && (!(a == d))) { a } else { -1 }) });
        if ((d >= 0) &&
            (d <= 28) &&
            (xd >= 0) &&
            (xd <= 28) &&
            (other >= 0) &&
            (other <= 28) &&
            (xa_be_a64_peep_reg_ext(other, ext_m) == cons(sym("zext"), 0)) &&
            ((xd == d) || al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, d, 16))))) {
            if al_eq(op1, sym("and-r")) {
                vec![sym("csel"), xd, other, 31, cc]
            } else {
                vec![sym("csinc"), xd, other, 31, xa_be_a64_invert_cc(cc)]
            }
        } else {
            None
        }
    }
}

/// Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
/// 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
/// 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
pub fn xa_be_a64_peep_fold_cmp_1bit(r: Val, a: Val, r1: Val, flag_m: Val, x16_ok_p: Val, copy_m: Val) -> Val {
    if ((!al_truthy(&(x16_ok_p))) ||
        flag_m.is_none() ||
        (r < 0) ||
        (r > 28) ||
        (r == 16) ||
        (a < 0) ||
        (a > 4095) ||
        (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1)))))) {
        None
    } else {
        let b1 = nth(0, r1);
        let c2 = nth(1, r1);
        let b2 = nth(2, r1);
        let tail_2 = tail(tail(tail(r1)));
        if (!(al_eq(head(b1), sym("bcond")) &&
            ((nth(1, b1) == "eq") || (nth(1, b1) == "e")) &&
            al_eq(head(c2), sym("cmp-i")) &&
            (xa_be_a64_peep_cp_reg(nth(1, c2), copy_m) == r) &&
            (nth(2, c2) >= 0) &&
            (nth(2, c2) <= 4095) &&
            al_eq(head(b2), sym("bcond")))) {
            None
        } else {
            let b = nth(2, c2);
            let diff = (a ^ b);
            let k = (if (diff == 1) { 0 } else { xa_be_a64_imm_pow2_k(diff) });
            let hi = (a | b);
            let l1 = nth(2, b1);
            let cc2 = nth(1, b2);
            let l2 = nth(2, b2);
            if ((k < 0) || (k > 11) || (hi > 4095)) {
                None
            } else {
                let orr_ins = vec![sym("orr-bm"), 16, r, (al_wrap((64 - k)) & 63), 0];
                let cmp_ins = vec![sym("cmp-i"), 16, hi];
                if (((cc2 == "eq") || (cc2 == "e")) &&
                    (l1 == l2) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, l1, flag_m))) &&
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12)))) {
                    cons(orr_ins, cons(cmp_ins, cons(vec![sym("bcond"), "eq", l1], tail_2)))
                } else if ((cc2 == "ne") &&
                    al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail_2, l1))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, l2, flag_m))) &&
                    al_truthy(&(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12)))) {
                    cons(orr_ins, cons(cmp_ins, cons(vec![sym("bcond"), "ne", l2], tail_2)))
                } else {
                    None
                }
            }
        }
    }
}

/// True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond.
// local
fn xa_be_a64_peep_td_s_ok_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("v-mov") {
        true
    } else {
        None
    }
}

/// True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores).
// local
fn xa_be_a64_peep_td_t_ok_p(ins: Val, tgt: Val) -> Val {
    let op = head(ins);
    if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
            true
        } else {
            None
        }
    })) {
        None
    } else if (al_eq(op, sym("bcond")) ||
        al_eq(op, sym("cbz")) ||
        al_eq(op, sym("cbnz")) ||
        al_eq(op, sym("tbz")) ||
        al_eq(op, sym("tbnz"))) {
        (!(xa_be_a64_peep_br_tgt(ins) == tgt))
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
            ((nth(2, ins) == 29) || ((nth(2, ins) == 28) || (nth(2, ins) == 31)))
        } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
            ((nth(3, ins) == 29) || ((nth(3, ins) == 28) || (nth(3, ins) == 31)))
        } else {
            None
        }
    })) {
        None
    } else {
        true
    }
}

/// Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`.
// local
fn xa_be_a64_peep_td_take_s(xs: Val, tgt: Val, rem: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("b")) &&
        pairp(tail(xs)) &&
        al_eq(head(head(tail(xs))), sym("lbl")) &&
        (nth(1, head(tail(xs))) == tgt) &&
        (!(nth(1, head(xs)) == tgt))) {
        vec![reverse(acc), nth(1, head(xs)), tail(tail(xs))]
    } else if ((rem <= 0) || (!al_truthy(&(xa_be_a64_peep_td_s_ok_p(head(xs)))))) {
        None
    } else {
        xa_be_a64_peep_td_take_s(tail(xs), tgt, al_wrap((rem - 1)), cons(head(xs), acc))
    }
}

/// Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`.
// local
fn xa_be_a64_peep_td_match_seq(xs: Val, seq: Val) -> Val {
    if seq.is_none() {
        xs
    } else if (xs.is_none() || (!(head(xs) == head(seq)))) {
        sym("no")
    } else {
        xa_be_a64_peep_td_match_seq(tail(xs), tail(seq))
    }
}

/// Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`.
// local
fn xa_be_a64_peep_td_scan_t(xs: Val, br: Val, tgt: Val, seq_s: Val, ljoin: Val, rem: Val, t_acc: Val) -> Val {
    if (xs.is_none() || (rem <= 0) || (!(al_truthy(&(xa_be_a64_peep_td_t_ok_p(head(xs), tgt)))))) {
        None
    } else {
        let t1 = cons(head(xs), t_acc);
        let nxt = tail(xs);
        let aft = xa_be_a64_peep_td_match_seq(nxt, seq_s);
        if ((!(al_eq(aft, sym("no")))) &&
            ((pairp(aft) && al_eq(head(head(aft)), sym("b")) && (nth(1, head(aft)) == ljoin)) ||
                al_truthy(&(xa_be_a64_peep_leading_lbl_p(aft, ljoin))))) {
            if (!seq_s.is_none()) {
                cons(
                    xa_be_a64_peep_invert_br(br, tgt),
                    xa_append_fast(reverse(t1), cons(vec![sym("lbl"), tgt], nxt))
                )
            } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(ljoin))) {
                cons(xa_be_a64_peep_invert_br(br, ljoin), xa_append_fast(reverse(t1), aft))
            } else {
                None
            }
        } else {
            xa_be_a64_peep_td_scan_t(nxt, br, tgt, seq_s, ljoin, al_wrap((rem - 1)), t1)
        }
    }
}

/// True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
/// (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
// local
fn xa_be_a64_peep_td_s_no_x1617_ue_p(xs: Val, defd: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None);
        let u = (ud & 536870911);
        let d = (if al_eq(op, sym("movk")) { xa_be_a64_peep_gbit(nth(1, ins)) } else { (ud >> 29) });
        if ((ud == 536870911) || (!(((u & (defd ^ 536870911)) & 196608) == 0))) {
            None
        } else {
            xa_be_a64_peep_td_s_no_x1617_ue_p(tail(xs), (defd | d))
        }
    }
}

/// Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
/// `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
pub fn xa_be_a64_peep_fold_tail_diamond(br: Val, r1: Val, tgt: Val, ref_m: Val, back_m: Val) -> Val {
    if (ref_m.is_none() ||
        (!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) ||
        (!(ref_m.get(tgt) == 1)) ||
        back_m.contains_key(tgt) ||
        (xa_be_a64_peep_invert_br(br, tgt)).is_none()) {
        None
    } else {
        let sp = xa_be_a64_peep_td_take_s(r1, tgt, 4, None);
        if (sp.is_none() || (!(al_truthy(&(xa_be_a64_peep_td_s_no_x1617_ue_p(nth(0, sp), 0)))))) {
            None
        } else {
            xa_be_a64_peep_td_scan_t(nth(2, sp), br, tgt, nth(0, sp), nth(1, sp), 6, None)
        }
    }
}

/// True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads).
// local
fn xa_be_a64_post_idx11_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rq") {
        true
    } else {
        None
    }
}

/// True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest.
// local
fn xa_be_a64_post_idx11_pair_p(i0: Val, i1: Val) -> Val {
    if al_eq(head(i0), sym("add-i")) {
        if (nth(1, i0) == 16) {
            if (nth(3, i0) == 11) {
                if al_truthy(&({
                        let b = nth(2, i0);
                        ((b >= 0) && ((b <= 28) && (!(b == 16))))
                    })) {
                    if al_truthy(&(xa_be_a64_post_idx11_op_p(head(i1)))) {
                        if (nth(2, i1) == 16) {
                            if (nth(4, i1) == 0) {
                                if al_truthy(&({
                                        let idx = nth(3, i1);
                                        ((idx >= 0) && ((idx <= 28) && (!(idx == 16))))
                                    })) {
                                    (
                                        (!(al_truthy(&({
                                            let __xar_case_k = head(i1);
                                            if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") {
                                                true
                                            } else {
                                                None
                                            }
                                        })))) ||
                                        (!(nth(1, i1) == 16))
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
}

/// Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
/// Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
// local
fn xa_be_a64_post_idx11_run(xs: Val, idx: Val, cnt: Val, rev_out: Val) -> Val {
    if xs.is_none() {
        vec![cnt, rev_out, None]
    } else if (pairp(tail(xs)) &&
        al_truthy(&(xa_be_a64_post_idx11_pair_p(head(xs), head(tail(xs))))) &&
        (nth(3, head(tail(xs))) == idx)) {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let ni1 = vec![head(i1), nth(1, i1), nth(2, i0), 16, 0];
        let tail_2 = tail(tail(xs));
        let kills_idx = if al_truthy(&({
                let __xar_case_k = head(i1);
                if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") {
                    true
                } else {
                    None
                }
            })) {
            (nth(1, i1) == idx)
        } else {
            None
        };
        if al_truthy(&(kills_idx)) {
            vec![al_wrap((cnt + 1)), cons(ni1, rev_out), tail_2]
        } else {
            xa_be_a64_post_idx11_run(tail_2, idx, al_wrap((cnt + 1)), cons(ni1, rev_out))
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None);
        let u = (ud & 536870911);
        let d = (if al_eq(op, sym("movk")) { xa_be_a64_peep_gbit(nth(1, ins)) } else { (ud >> 29) });
        if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk")) ||
            al_eq(op, sym("svc")) ||
            (!(((u | d) & 65536) == 0)) ||
            (!((d & xa_be_a64_peep_gbit(idx)) == 0))) {
            vec![cnt, rev_out, xs]
        } else {
            xa_be_a64_post_idx11_run(tail(xs), idx, cnt, cons(ins, rev_out))
        }
    }
}

/// Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`).
pub fn xa_be_a64_post_share_idx11_blk(fwd: Val, lout: Val, acc: Val, chg: Val) -> Val {
    if fwd.is_none() {
        cons(chg, reverse(acc))
    } else if (pairp(tail(fwd)) && al_truthy(&(xa_be_a64_post_idx11_pair_p(head(fwd), head(tail(fwd)))))) {
        let idx = nth(3, head(tail(fwd)));
        let run = xa_be_a64_post_idx11_run(fwd, idx, 0, None);
        let cnt = nth(0, run);
        let rev_out = nth(1, run);
        let tail_2 = nth(2, run);
        if ((cnt >= 2) && al_truthy(&(xa_be_a64_post_x16_dead_blk_p(tail_2, lout)))) {
            xa_be_a64_post_share_idx11_blk(tail_2, lout, xa_append_fast(rev_out, cons(vec![sym("add-i"), 16, idx, 11], acc)), true)
        } else {
            xa_be_a64_post_share_idx11_blk(tail(fwd), lout, cons(head(fwd), acc), chg)
        }
    } else {
        xa_be_a64_post_share_idx11_blk(tail(fwd), lout, cons(head(fwd), acc), chg)
    }
}

/// True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`).
// local
fn xa_be_a64_post_cset_mid_ok_p(mid: Val, rbit: Val, extra_wbit: Val) -> Val {
    let op = head(mid);
    if (al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) ||
        al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) ||
        al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("adcs") || __xar_case_k == sym("adc") || __xar_case_k == sym("msr-sysreg") {
                true
            } else {
                None
            }
        }))) {
        None
    } else {
        let ud = xa_be_a64_peep_live_ud(mid, 477630463, 477626369, None);
        let u = (ud & 536870911);
        let d = (ud >> 29);
        ((((u | d) & rbit) == 0) && ((extra_wbit == 0) || ((d & extra_wbit) == 0)))
    }
}

/// Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
/// Returns `(cons new-br-op remaining-rev-without-def)` or nil.
// local
fn xa_be_a64_post_find_cset_def(rev_tail: Val, bop: Val, r: Val, rbit: Val, tgt: Val, fuel: Val, mids_fwd: Val) -> Val {
    if (rev_tail.is_none() || (fuel < 0)) {
        None
    } else {
        let ins = head(rev_tail);
        let op = head(ins);
        if (al_eq(op, sym("cset")) && (nth(1, ins) == r) && (xa_be_a64_cc_code(nth(2, ins)) < 14)) {
            let cc = (if al_eq(bop, sym("cbz")) { xa_be_a64_invert_cc(nth(2, ins)) } else { nth(2, ins) });
            cons(vec![sym("bcond"), cc, tgt], xa_rev_prepend(mids_fwd, tail(rev_tail)))
        } else if (al_eq(op, sym("and-bm")) &&
            (nth(1, ins) == r) &&
            (nth(4, ins) == 0) &&
            (nth(2, ins) < 31) &&
            (mids_fwd.is_none() ||
                ((nth(2, ins) >= 0) &&
                    (nth(2, ins) <= 28) &&
                    al_truthy(&(xa_be_a64_post_mids_no_write_p(mids_fwd, xa_be_a64_peep_gbit(nth(2, ins)))))))) {
            let bit = (al_wrap((64 - nth(3, ins))) & 63);
            cons(
                vec![(if al_eq(bop, sym("cbz")) { sym("tbz") } else { sym("tbnz") }), nth(2, ins), bit, tgt],
                xa_rev_prepend(mids_fwd, tail(rev_tail))
            )
        } else if ((fuel > 0) && al_truthy(&(xa_be_a64_post_cset_mid_ok_p(ins, rbit, 0)))) {
            xa_be_a64_post_find_cset_def(tail(rev_tail), bop, r, rbit, tgt, al_wrap((fuel - 1)), cons(ins, mids_fwd))
        } else {
            None
        }
    }
}

/// True when no instruction in `mids` writes any GPR in bitmask `wbit`.
// local
fn xa_be_a64_post_mids_no_write_p(mids: Val, wbit: Val) -> Val {
    if (mids.is_none() || (wbit == 0)) {
        true
    } else if al_truthy(&({
        let m = head(mids);
        let ud = xa_be_a64_peep_live_ud(m, 477630463, 477626369, None);
        let d = (if al_eq(head(m), sym("movk")) { xa_be_a64_peep_gbit(nth(1, m)) } else { (if (ud == 536870911) { 536870911 } else { (ud >> 29) }) });
        (!((d & wbit) == 0))
    })) {
        None
    } else {
        xa_be_a64_post_mids_no_write_p(tail(mids), wbit)
    }
}

/// True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function).
// local
fn xa_be_a64_post_flags_dead_ft_p(next_fwd: Val, flag_m: Val) -> Val {
    if next_fwd.is_none() {
        true
    } else if al_eq(head(head(next_fwd)), sym("lbl")) {
        let l = nth(1, head(next_fwd));
        if ((!flag_m.is_none()) && flag_m.contains_key(l)) {
            true
        } else {
            xa_be_a64_peep_flags_dead_blk_p(xa_be_a64_peep_first_nonlbl_tail(next_fwd), flag_m, 16)
        }
    } else {
        xa_be_a64_peep_flags_dead_blk_p(next_fwd, flag_m, 16)
    }
}

/// Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`.
// local
fn xa_be_a64_post_b1_step(ins: Val, b1m: Val) -> Val {
    let op = head(ins);
    let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None);
    let d = (if al_eq(op, sym("movk")) { xa_be_a64_peep_gbit(nth(1, ins)) } else { (if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) { ((ud >> 29) | 262144) } else { (if (ud == 536870911) { 536870911 } else { (ud >> 29) }) }) });
    let b1a = (b1m & (536870911 ^ d));
    if (al_eq(op, sym("cset")) && (nth(1, ins) < 29)) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("movz")) &&
        (nth(1, ins) < 29) &&
        (nth(3, ins) == 0) &&
        (nth(2, ins) >= 0) &&
        (nth(2, ins) <= 1)) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("and-bm")) && (nth(1, ins) < 29) && (nth(3, ins) == 0) && (nth(4, ins) == 0)) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("eor-bm")) &&
        (nth(1, ins) < 29) &&
        (nth(3, ins) == 0) &&
        (nth(4, ins) == 0) &&
        (nth(2, ins) < 29) &&
        (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("mov-rr")) &&
        (nth(1, ins) < 29) &&
        (nth(2, ins) < 29) &&
        (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("and-r")) &&
        (nth(1, ins) < 29) &&
        (((nth(2, ins) < 29) && (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0))) ||
            ((nth(3, ins) < 29) && (!((b1m & xa_be_a64_peep_gbit(nth(3, ins))) == 0))))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if ((al_eq(op, sym("orr-r")) || al_eq(op, sym("eor-r"))) &&
        (nth(1, ins) < 29) &&
        (nth(2, ins) < 29) &&
        (nth(3, ins) < 29) &&
        (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0)) &&
        (!((b1m & xa_be_a64_peep_gbit(nth(3, ins))) == 0))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("csel")) &&
        (nth(1, ins) < 29) &&
        ((nth(2, ins) == 31) ||
            ((nth(2, ins) < 29) && (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0)))) &&
        ((nth(3, ins) == 31) ||
            ((nth(3, ins) < 29) && (!((b1m & xa_be_a64_peep_gbit(nth(3, ins))) == 0))))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else if (al_eq(op, sym("csinc")) &&
        (nth(1, ins) < 29) &&
        (nth(3, ins) == 31) &&
        ((nth(2, ins) == 31) ||
            ((nth(2, ins) < 29) && (!((b1m & xa_be_a64_peep_gbit(nth(2, ins))) == 0))))) {
        (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    } else {
        b1a
    }
}

/// Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`.
// local
fn xa_be_a64_post_b1_mask(fwd: Val, n: Val, b1m: Val) -> Val {
    if (fwd.is_none() || (n <= 0)) {
        b1m
    } else {
        xa_be_a64_post_b1_mask(tail(fwd), al_wrap((n - 1)), xa_be_a64_post_b1_step(head(fwd), b1m))
    }
}

/// Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND).
// local
fn xa_be_a64_post_b1_meet(bm: Val, sid: Val, out: Val, chg: Val) -> Val {
    if (sid.is_none() || (sid < 0)) {
        cons(chg, bm)
    } else {
        let prev = bm.get(sid);
        if prev.is_none() {
            cons(true, map_put(bm, sid, out))
        } else if ((prev & out) == prev) {
            cons(chg, bm)
        } else {
            cons(true, map_put(bm, sid, (prev & out)))
        }
    }
}

/// Meet `out` into all local branch targets `tgts` via `lbl-m`.
// local
fn xa_be_a64_post_b1_meet_tgts(tgts: Val, lbl_m: Val, out: Val, bm: Val, chg: Val) -> Val {
    if tgts.is_none() {
        cons(chg, bm)
    } else {
        let sid = lbl_m.get(head(tgts));
        let r = xa_be_a64_post_b1_meet(bm, sid, out, chg);
        xa_be_a64_post_b1_meet_tgts(tail(tgts), lbl_m, out, tail(r), head(r))
    }
}

/// One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`.
// local
fn xa_be_a64_post_b1_sweep(bvec: Val, i: Val, n: Val, lbl_m: Val, bm: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(chg, bm)
    } else {
        let cur = bm.get(i);
        if cur.is_none() {
            xa_be_a64_post_b1_sweep(bvec, al_wrap((i + 1)), n, lbl_m, bm, chg)
        } else {
            let blk = al_vec_ref(bvec, i);
            let fwd = reverse(nth(1, blk));
            let out = xa_be_a64_post_b1_mask(fwd, xa_list_len(fwd), cur);
            let r1 = if (al_truthy(&(nth(6, blk))) && (al_wrap((i + 1)) < n)) {
                xa_be_a64_post_b1_meet(bm, al_wrap((i + 1)), out, chg)
            } else {
                cons(chg, bm)
            };
            let r2 = xa_be_a64_post_b1_meet_tgts(nth(4, blk), lbl_m, out, tail(r1), head(r1));
            xa_be_a64_post_b1_sweep(bvec, al_wrap((i + 1)), n, lbl_m, tail(r2), head(r2))
        }
    }
}

/// Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
/// fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
pub fn xa_be_a64_post_b1_solve(bvec: Val, lbl_m: Val, bm: Val, rem: Val) -> Val {
    if (rem <= 0) {
        None
    } else {
        let r = xa_be_a64_post_b1_sweep(bvec, 0, bvec.len(), lbl_m, bm, None);
        if al_truthy(&(head(r))) {
            xa_be_a64_post_b1_solve(bvec, lbl_m, tail(r), al_wrap((rem - 1)))
        } else {
            tail(r)
        }
    }
}

/// Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`.
// local
fn xa_be_a64_post_live_after(rev_ins: Val, live: Val, call_use_m: Val, acc: Val) -> Val {
    if rev_ins.is_none() {
        acc
    } else {
        let ins = head(rev_ins);
        let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, call_use_m);
        let u = (ud & 536870911);
        let d = (ud >> 29);
        let lprev = (u | (live & (536870911 ^ d)));
        xa_be_a64_post_live_after(tail(rev_ins), lprev, call_use_m, cons(live, acc))
    }
}

/// Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`.
// local
fn xa_be_a64_post_try_asr63_neg(i0: Val, i1: Val, i2: Val, la2: Val) -> Val {
    if (!(al_eq(head(i0), sym("sbfm")) &&
        (nth(3, i0) == 63) &&
        (nth(4, i0) == 63) &&
        al_eq(head(i1), sym("eor-r")) &&
        al_eq(head(i2), sym("sub-r")))) {
        None
    } else {
        let d = nth(1, i0);
        let s = nth(2, i0);
        let xd = nth(1, i1);
        let a = nth(2, i1);
        let b = nth(3, i1);
        let x = (if ((a == d) && (!(b == d))) { b } else { (if ((b == d) && (!(a == d))) { a } else { -1 }) });
        if ((d >= 0) &&
            (d <= 28) &&
            (s >= 0) &&
            (s <= 28) &&
            (xd >= 0) &&
            (xd <= 28) &&
            (x >= 0) &&
            (x <= 28) &&
            (!(xd == d)) &&
            (!(xd == s)) &&
            (nth(1, i2) == xd) &&
            (nth(2, i2) == xd) &&
            (nth(3, i2) == d) &&
            ((la2 & xa_be_a64_peep_gbit(d)) == 0)) {
            vec![vec![sym("eor-r-asr"), xd, x, s, 63], vec![sym("sub-r-asr"), xd, xd, s, 63]]
        } else {
            None
        }
    }
}

/// Intra-block exact-liveness fold of:
/// 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
/// 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
/// 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
// local
fn xa_be_a64_post_cset_bitop_loop(fwd: Val, lafts: Val, b1m: Val, acc: Val, chg: Val) -> Val {
    if fwd.is_none() {
        cons(chg, reverse(acc))
    } else if (pairp(tail(fwd)) &&
        al_eq(head(head(fwd)), sym("cset")) &&
        al_truthy(&({
            let op1 = head(head(tail(fwd)));
            (al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r")))
        }))) {
        let i0 = head(fwd);
        let i1 = head(tail(fwd));
        let d = nth(1, i0);
        let cc = nth(2, i0);
        let op1 = head(i1);
        let xd = nth(1, i1);
        let a = nth(2, i1);
        let b = nth(3, i1);
        let other = (if ((a == d) && (!(b == d))) { b } else { (if ((b == d) && (!(a == d))) { a } else { -1 }) });
        let la1 = head(tail(lafts));
        if ((d >= 0) &&
            (d <= 28) &&
            (xd >= 0) &&
            (xd <= 28) &&
            (other >= 0) &&
            (other <= 28) &&
            (xa_be_a64_cc_code(cc) < 14) &&
            (!((b1m & xa_be_a64_peep_gbit(other)) == 0)) &&
            ((xd == d) || ((la1 & xa_be_a64_peep_gbit(d)) == 0))) {
            let ni = if al_eq(op1, sym("and-r")) {
                vec![sym("csel"), xd, other, 31, cc]
            } else {
                vec![sym("csinc"), xd, other, 31, xa_be_a64_invert_cc(cc)]
            };
            let b1n = xa_be_a64_post_b1_step(ni, b1m);
            xa_be_a64_post_cset_bitop_loop(tail(tail(fwd)), tail(tail(lafts)), b1n, cons(ni, acc), true)
        } else {
            xa_be_a64_post_cset_bitop_loop(tail(fwd), tail(lafts), xa_be_a64_post_b1_step(i0, b1m), cons(i0, acc), chg)
        }
    } else if (pairp(tail(fwd)) &&
        pairp(tail(tail(fwd))) &&
        al_eq(head(head(fwd)), sym("sbfm")) &&
        al_truthy(&({
            let an = xa_be_a64_post_try_asr63_neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))));
            (!an.is_none())
        }))) {
        let an = xa_be_a64_post_try_asr63_neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))));
        let b1a = xa_be_a64_post_b1_step(nth(0, an), b1m);
        let b1b = xa_be_a64_post_b1_step(nth(1, an), b1a);
        xa_be_a64_post_cset_bitop_loop(tail(tail(tail(fwd))), tail(tail(tail(lafts))), b1b, cons(nth(1, an), cons(nth(0, an), acc)), true)
    } else if (pairp(tail(fwd)) &&
        (al_eq(head(head(fwd)), sym("ubfm")) || al_eq(head(head(fwd)), sym("sbfm"))) &&
        (nth(1, head(fwd)) >= 0) &&
        (nth(1, head(fwd)) <= 28) &&
        al_truthy(&({
            let d = nth(1, head(fwd));
            let la1 = head(tail(lafts));
            let dead_p = ((la1 & xa_be_a64_peep_gbit(d)) == 0);
            (!((xa_be_a64_peep_fold_shift_alu_core(head(fwd), head(tail(fwd)), dead_p)).is_none()))
        }))) {
        let d = nth(1, head(fwd));
        let dead_p = ((head(tail(lafts)) & xa_be_a64_peep_gbit(d)) == 0);
        let ni = xa_be_a64_peep_fold_shift_alu_core(head(fwd), head(tail(fwd)), dead_p);
        xa_be_a64_post_cset_bitop_loop(tail(tail(fwd)), tail(tail(lafts)), xa_be_a64_post_b1_step(ni, b1m), cons(ni, acc), true)
    } else {
        xa_be_a64_post_cset_bitop_loop(tail(fwd), tail(lafts), xa_be_a64_post_b1_step(head(fwd), b1m), cons(head(fwd), acc), chg)
    }
}

/// Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
/// 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
/// 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
/// 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
pub fn xa_be_a64_post_rw_blk_tail_ex(rev_ins: Val, lout: Val, b1_in: Val, next_fwd: Val, flag_m: Val, call_use_m: Val) -> Val {
    if (!(pairp(rev_ins) && pairp(tail(rev_ins)))) {
        cons(None, rev_ins)
    } else {
        let fwd0 = reverse(rev_ins);
        let lafts = xa_be_a64_post_live_after(rev_ins, lout, call_use_m, None);
        let cr = xa_be_a64_post_cset_bitop_loop(fwd0, lafts, b1_in, None, None);
        let chg0 = head(cr);
        let rev1 = (if al_truthy(&(chg0)) { reverse(tail(cr)) } else { rev_ins });
        let br = head(rev1);
        let bop = head(br);
        if (!pairp(tail(rev1))) {
            cons(chg0, rev1)
        } else if (al_eq(bop, sym("cbz")) || al_eq(bop, sym("cbnz"))) {
            let r = nth(1, br);
            let tgt = nth(2, br);
            let rbit = xa_be_a64_peep_gbit(r);
            if ((r >= 0) && (r <= 28) && ((lout & rbit) == 0)) {
                let hit = xa_be_a64_post_find_cset_def(tail(rev1), bop, r, rbit, tgt, 4, None);
                if hit.is_none() {
                    cons(chg0, rev1)
                } else {
                    cons(true, cons(head(hit), tail(hit)))
                }
            } else {
                cons(chg0, rev1)
            }
        } else if (al_eq(bop, sym("bcond")) &&
            ((nth(1, br) == "eq") || (nth(1, br) == "e") || (nth(1, br) == "ne")) &&
            (!flag_m.is_none()) &&
            pairp(tail(tail(rev1))) &&
            al_eq(head(head(tail(rev1))), sym("tst-r")) &&
            al_eq(head(head(tail(tail(rev1)))), sym("cset"))) {
            let tst = head(tail(rev1));
            let cs = head(tail(tail(rev1)));
            let d = nth(1, cs);
            let cc = nth(2, cs);
            let a = nth(1, tst);
            let b = nth(2, tst);
            let other = (if ((a == d) && (!(b == d))) { b } else { (if ((b == d) && (!(a == d))) { a } else { -1 }) });
            let tgt = nth(2, br);
            if ((d >= 0) &&
                (d <= 28) &&
                (other >= 0) &&
                (other <= 28) &&
                (xa_be_a64_cc_code(cc) < 14) &&
                ((lout & xa_be_a64_peep_gbit(d)) == 0) &&
                ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt)) &&
                al_truthy(&(xa_be_a64_post_flags_dead_ft_p(next_fwd, flag_m))) &&
                al_truthy(&({
                    let fwd1 = (if al_truthy(&(chg0)) { tail(cr) } else { fwd0 });
                    let b1m = xa_be_a64_post_b1_mask(fwd1, al_wrap((xa_list_len(fwd1) - 3)), b1_in);
                    (!((b1m & xa_be_a64_peep_gbit(other)) == 0))
                }))) {
                cons(true, cons(br, cons(vec![sym("ccmp-i"), other, 0, 4, cc], tail(tail(tail(rev1))))))
            } else {
                cons(chg0, rev1)
            }
        } else {
            cons(chg0, rev1)
        }
    }
}

