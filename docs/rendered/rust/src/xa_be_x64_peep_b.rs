// [Alien pure view (rust) | 177 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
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

/// `(11 d k)` / `(12 d k)` add-ri/sub-ri arm.
pub fn xa_be_x64_peep_arm_11_12(ins: Val, op: Val, r1: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, const_m: Val, last_flags: Val, back_m: Val, edge_cm: Val, acc: Val) -> Val {
    let d = head(tail(ins));
    let d_root = if (copy_m.is_none() || (d == 4) || (d == 5)) {
        d
    } else {
        xa_be_x64_peep_copy_root(d, copy_m, 4)
    };
    let disp0 = (if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) });
    if ((!(d == 4)) &&
        (!(d == 5)) &&
        pairp(r1) &&
        ((head(head(r1)) == 11) || (head(head(r1)) == 12)) &&
        (nth(1, head(r1)) == d) &&
        al_truthy(&({
            let op1 = head(head(r1));
            let d2 = (if (op1 == 11) { nth(2, head(r1)) } else { al_wrap((0 - nth(2, head(r1)))) });
            let delta = al_wrap((disp0 + d2));
            if (delta >= -2147483647) {
                if (delta <= 2147483647) {
                    xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let op1 = head(head(r1));
        let d2 = (if (op1 == 11) { nth(2, head(r1)) } else { al_wrap((0 - nth(2, head(r1)))) });
        let delta = al_wrap((disp0 + d2));
        if (delta == 0) {
            xa_be_x64_peep_run_ex(
                tail(r1),
                ref_m,
                safe_slot_min,
                has_jtbl_p,
                copy_m,
                and_m,
                slot_m,
                const_m,
                None,
                back_m,
                edge_cm,
                acc
            )
        } else {
            let folded = (if (delta > 0) { vec![11, d, delta] } else { vec![12, d, al_wrap((0 - delta))] });
            xa_be_x64_peep_run_ex(
                cons(folded, tail(r1)),
                ref_m,
                safe_slot_min,
                has_jtbl_p,
                copy_m,
                and_m,
                slot_m,
                const_m,
                None,
                back_m,
                edge_cm,
                acc
            )
        }
    } else if ((!(d_root == d)) &&
        (!(d_root == 4)) &&
        (!(d_root == 5)) &&
        (!(disp0 == 0)) &&
        al_truthy(&(xa_be_x64_i32_fits(disp0))) &&
        al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8)))) {
        let cm_post = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        xa_be_x64_peep_run_ex(
            cons(vec![14, d, d_root, disp0], r1),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm_post,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
        )
    } else {
        let cm1 = (if copy_m.is_none() { None } else { xa_be_x64_peep_al_del_copy(d, copy_m, None) });
        let am1 = (if and_m.is_none() { None } else { xa_be_x64_peep_al_del_and(d, and_m, None) });
        let sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        let km1 = (if const_m.is_none() { None } else { xa_be_x64_peep_al_del_const(d, const_m, None) });
        xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm1,
            am1,
            sm1,
            km1,
            None,
            back_m,
            edge_cm,
            cons(ins, acc)
        )
    }
}

/// Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`.
pub fn xa_be_x64_peep_run(xs: Val, ref_m: Val, safe_slot_min: Val, has_jtbl_p: Val, copy_m: Val, and_m: Val, slot_m: Val, last_flags: Val, acc: Val) -> Val {
    xa_be_x64_peep_run_ex(
        xs,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        None,
        last_flags,
        None,
        None,
        acc
    )
}

/// Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds.
pub fn xa_be_x64_fn_has_jtbl_or_fp_p(blks: Val, i: Val, n: Val, has_sw: Val, has_fp: Val) -> Val {
    if (i >= n) {
        cons(has_sw, has_fp)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let tm = xa_air_blk_term(blk);
        let sw1 = if al_truthy(&(has_sw)) {
            has_sw
        } else {
            ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "switch"))
        };
        let fp1 = if al_truthy(&(has_fp)) {
            has_fp
        } else {
            xa_be_x64_blk_has_fp_get_p(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)))
        };
        xa_be_x64_fn_has_jtbl_or_fp_p(blks, al_wrap((i + 1)), n, sw1, fp1)
    }
}

/// Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers.
pub fn xa_be_x64_blk_has_fp_get_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
        (al_eq(op, sym("l.fp.get")) || (op == "l.fp.get"))
    })) {
        true
    } else {
        xa_be_x64_blk_has_fp_get_p(insts, al_wrap((i + 1)), n)
    }
}

/// Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`.
pub fn xa_be_x64_peep_collect_data_lbls(d_new: Val, d_old: Val, ref_m: Val) -> Val {
    if (d_new.is_none() || al_eq(d_new, d_old)) {
        ref_m
    } else {
        let it = head(d_new);
        if (pairp(it) && (head(it) == 47)) {
            let l = nth(1, it);
            xa_be_x64_peep_collect_data_lbls(tail(d_new), d_old, (if ref_m.contains_key(l) { ref_m } else { map_put(ref_m, l, true) }))
        } else {
            xa_be_x64_peep_collect_data_lbls(tail(d_new), d_old, ref_m)
        }
    }
}

/// Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`.
pub fn xa_be_x64_collect_blk_arities(insts: Val, i: Val, n: Val, fn_lbl_map: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { (if symbolp(op0) { symbol_to_string(op0) } else { op0.to_string() }) });
        if ((op.len() > 0) && (al_at(op, 0) == 99) && ((op == "call") || (op == "call.u"))) {
            let cname = xa_air_v_callee_name(xa_air_inst_args(ins));
            let h = (if (cname.is_none() || fn_lbl_map.is_none()) { None } else { fn_lbl_map.get(cname) });
            if ((!h.is_none()) && numberp(nth(2, h)) && (nth(2, h) >= 0) && (nth(2, h) <= 5)) {
                xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, map_put(m, nth(0, h), nth(2, h)))
            } else {
                xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, m)
            }
        } else {
            xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, m)
        }
    }
}

/// Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function.
pub fn xa_be_x64_collect_fn_arities(blks: Val, i: Val, n: Val, fn_lbl_map: Val, m: Val) -> Val {
    if ((i >= n) || fn_lbl_map.is_none()) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let m1 = xa_be_x64_collect_blk_arities(insts, 0, xa_air_v_ninsts(insts), fn_lbl_map, m);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)
        } else {
            let top0 = xa_air_term_op(tm);
            let top = (if stringp(top0) { top0 } else { (if symbolp(top0) { symbol_to_string(top0) } else { top0.to_string() }) });
            if ((top.len() > 0) && (al_at(top, 0) == 116) && ((top == "tailcall") || (top == "tailcall.u"))) {
                let cname = xa_air_v_callee_name(xa_air_term_args(tm));
                let h = (if cname.is_none() { None } else { fn_lbl_map.get(cname) });
                if ((!h.is_none()) && numberp(nth(2, h)) && (nth(2, h) >= 0) && (nth(2, h) <= 5)) {
                    xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, map_put(m1, nth(0, h), nth(2, h)))
                } else {
                    xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)
                }
            } else {
                xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)
            }
        }
    }
}

/// Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
/// go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
/// and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
pub fn xa_be_x64_parcopy_fpo(fr: Val) -> Val {
    if al_truthy(&(xa_be_x64_fr_has_simd(fr))) {
        None
    } else if al_truthy(&(xa_be_x64_xmm_free_p(fr, 15))) {
        vec!["xmm15"]
    } else {
        vec![None]
    }
}

/// Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots.
pub fn xa_be_x64_resolve_parcopy_fr(pairs: Val, fr: Val) -> Val {
    xa_air_ra_resolve_parcopy_fp(pairs, "r11", xa_be_x64_parcopy_fpo(fr))
}

/// Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label.
// local
fn xa_be_x64_ext_lbl_refs(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 5) || (op == 6) || (op == 15) || (op == 16) || (op == 180)) {
            let l = nth(2, ins);
            xa_be_x64_ext_lbl_refs(tail(xs), map_put(m, l, al_wrap(((if m.contains_key(l) { m.get(l) } else { 0 }) + 1))))
        } else if ((op == 7) || (op == 8) || (op == 9) || (op == 17) || (op == 47)) {
            let l = nth(1, ins);
            xa_be_x64_ext_lbl_refs(tail(xs), map_put(m, l, al_wrap(((if m.contains_key(l) { m.get(l) } else { 0 }) + 1))))
        } else {
            xa_be_x64_ext_lbl_refs(tail(xs), m)
        }
    }
}

/// True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed.
// local
fn xa_be_x64_ext_has_indirect_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 60) {
        true
    } else {
        xa_be_x64_ext_has_indirect_p(tail(xs))
    }
}

/// Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value.
// local
fn xa_be_x64_ext_sext16(k: Val) -> Val {
    if (k >= 32768) {
        (k - 65536)
    } else {
        k
    }
}

/// True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix).
// local
fn xa_be_x64_ext_indep_ins_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if ((op == 51) || (op == 191)) {
        true
    } else if ((op == 1) ||
        (op == 2) ||
        (op == 14) ||
        (op == 22) ||
        (op == 26) ||
        (op == 28) ||
        (op == 38) ||
        (op == 135) ||
        (op == 143) ||
        (op == 245) ||
        (op == 261) ||
        (op == 263)) {
        ((!(head(tail(ins)) == r)) && (!(nth(2, ins) == r)))
    } else if ((op == 4) || (op == 10) || (op == 31) || (op == 141)) {
        (!(head(tail(ins)) == r))
    } else if (op == 140) {
        (!(nth(2, ins) == r))
    } else {
        None
    }
}

/// Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
/// `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
// local
fn xa_be_x64_ext_skip_u16(r: Val, xs: Val, lt_m: Val, lrc_m: Val, in_m: Val, pend_m: Val, fuel: i64, acc: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 10) && (head(tail(ins)) == r)) {
            if (pend_m.len() == 0) {
                cons(acc, xs)
            } else {
                None
            }
        } else if (op == 0) {
            let l = nth(1, ins);
            if (in_m.contains_key(l) &&
                (in_m.get(l) == (if lrc_m.contains_key(l) { lrc_m.get(l) } else { 0 }))) {
                xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in_m, (if pend_m.contains_key(l) { map_del(pend_m, l) } else { pend_m }), al_wrap((fuel - 1)), cons(ins, acc))
            } else {
                None
            }
        } else if ((op == 5) || (op == 6)) {
            let l = nth(2, ins);
            let in1 = map_put(in_m, l, al_wrap(((if in_m.contains_key(l) { in_m.get(l) } else { 0 }) + 1)));
            let dead_p = xa_be_x64_pp_dead_at_tgt_p(r, l, lt_m, true);
            let p1 = (if al_truthy(&(dead_p)) { pend_m } else { map_put(pend_m, l, true) });
            xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in1, p1, al_wrap((fuel - 1)), cons(ins, acc))
        } else if al_truthy(&(xa_be_x64_ext_indep_ins_p(ins, r))) {
            xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in_m, pend_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s.
// local
fn xa_be_x64_ext_try_u16_join(ins: Val, r1: Val, lt_m: Val, lrc_m: Val) -> Val {
    let r = head(tail(ins));
    if ((r == 4) ||
        (r == 5) ||
        r1.is_none() ||
        (!(head(head(r1)) == 31)) ||
        (!(head(tail(head(r1))) == r)) ||
        (!(nth(2, head(r1)) == 65535)) ||
        tail(r1).is_none() ||
        (!(al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))))) {
        None
    } else {
        let sk = xa_be_x64_ext_skip_u16(r, tail(r1), lt_m, lrc_m, HashMap::new(), HashMap::new(), 28, None);
        if sk.is_none() {
            None
        } else {
            let pre_rev = head(sk);
            let c2 = tail(sk);
            let ci = head(c2);
            if (!((head(ci) == 10) &&
                (head(tail(ci)) == r) &&
                numberp(nth(2, ci)) &&
                (nth(2, ci) >= 0) &&
                (nth(2, ci) <= 65535) &&
                pairp(tail(c2)) &&
                ((head(head(tail(c2))) == 5) || (head(head(tail(c2))) == 6)) &&
                ((head(tail(head(tail(c2)))) == "e") || (head(tail(head(tail(c2)))) == "ne")) &&
                al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(c2))), lt_m, true))) &&
                al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(c2)))), 16))))) {
                None
            } else {
                let sk1 = xa_be_x64_ext_sext16(nth(2, ci));
                let j1 = head(tail(c2));
                let r3 = tail(tail(c2));
                let mid = xa_append_fast(pre_rev, vec![ins]);
                if (al_truthy(&(xa_be_x64_pp_overwrites_soon_p(r, r3, lt_m, 12))) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(r3, 16)))) {
                    cons(cons(j1, cons(vec![10, r, sk1], mid)), r3)
                } else if (pairp(r3) &&
                    (head(head(r3)) == 10) &&
                    (head(tail(head(r3))) == r) &&
                    numberp(nth(2, head(r3))) &&
                    (nth(2, head(r3)) >= 0) &&
                    (nth(2, head(r3)) <= 65535) &&
                    pairp(tail(r3)) &&
                    ((head(head(tail(r3))) == 5) || (head(head(tail(r3))) == 6)) &&
                    ((head(tail(head(tail(r3)))) == "e") || (head(tail(head(tail(r3)))) == "ne")) &&
                    al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(r3))), lt_m, true))) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(r3)))), 16))) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(tail(r3)), 16))) &&
                    al_truthy(&(xa_be_x64_pp_overwrites_soon_p(r, tail(tail(r3)), lt_m, 16)))) {
                    cons(
                        cons(
                            head(tail(r3)),
                            cons(vec![10, r, xa_be_x64_ext_sext16(nth(2, head(r3)))], cons(j1, cons(vec![10, r, sk1], mid)))
                        ),
                        tail(tail(r3))
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
/// rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
// local
fn xa_be_x64_ext_scan_u16_pair(r1: Val, xs: Val, lt_m: Val, fuel: i64, acc: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if ((op == 143) &&
            (!(head(tail(ins)) == r1)) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            (!(nth(2, ins) == r1)) &&
            pairp(rest) &&
            (head(head(rest)) == 31) &&
            (head(tail(head(rest))) == head(tail(ins))) &&
            (nth(2, head(rest)) == 65535) &&
            pairp(tail(rest)) &&
            (head(head(tail(rest))) == 22) &&
            pairp(tail(tail(rest))) &&
            ((head(head(tail(tail(rest)))) == 5) || (head(head(tail(tail(rest)))) == 6)) &&
            ((head(tail(head(tail(tail(rest))))) == "e") || (head(tail(head(tail(tail(rest))))) == "ne"))) {
            let r2 = head(tail(ins));
            let cmpi = head(tail(rest));
            let jcc = head(tail(tail(rest)));
            let tail_2 = tail(tail(tail(rest)));
            let ca = head(tail(cmpi));
            let cb = nth(2, cmpi);
            if ((((ca == r1) && (cb == r2)) || ((ca == r2) && (cb == r1))) &&
                al_truthy(&(xa_be_x64_pp_flags_dead_p(tail_2, 16))) &&
                al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, jcc)), 16))) &&
                al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r1, nth(2, jcc), lt_m, true))) &&
                al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r2, nth(2, jcc), lt_m, true))) &&
                al_truthy(&(xa_be_x64_pp_overwrites_soon_p(r1, tail_2, lt_m, 16))) &&
                al_truthy(&(xa_be_x64_pp_overwrites_soon_p(r2, tail_2, lt_m, 16)))) {
                cons(cons(jcc, cons(cmpi, cons(ins, acc))), tail_2)
            } else {
                None
            }
        } else if ((op == 10) &&
            (head(tail(ins)) == r1) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 65535) &&
            pairp(rest) &&
            (head(head(rest)) == 140) &&
            ((head(tail(head(rest))) == "e") || (head(tail(head(rest))) == "ne")) &&
            (!(nth(2, head(rest)) == r1)) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(rest), 16)))) {
            xa_be_x64_ext_scan_u16_pair(r1, tail(rest), lt_m, al_wrap((fuel - 2)), cons(head(rest), cons(vec![10, r1, xa_be_x64_ext_sext16(nth(2, ins))], acc)))
        } else if (((op == 5) || (op == 6)) &&
            al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r1, nth(2, ins), lt_m, true)))) {
            xa_be_x64_ext_scan_u16_pair(r1, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else if al_truthy(&(xa_be_x64_ext_indep_ins_p(ins, r1))) {
            xa_be_x64_ext_scan_u16_pair(r1, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask.
// local
fn xa_be_x64_ext_try_u16_pair(ins: Val, r1: Val, lt_m: Val) -> Val {
    let r = head(tail(ins));
    if ((r == 4) ||
        (r == 5) ||
        r1.is_none() ||
        (!(head(head(r1)) == 31)) ||
        (!(head(tail(head(r1))) == r)) ||
        (!(nth(2, head(r1)) == 65535)) ||
        tail(r1).is_none() ||
        (!(al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))))) {
        None
    } else {
        xa_be_x64_ext_scan_u16_pair(r, tail(r1), lt_m, 24, vec![ins])
    }
}

/// Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies.
// local
fn xa_be_x64_ext_try_lea_mem(ins: Val, r1: Val, lt_m: Val) -> Val {
    if (r1.is_none() || (!(nth(4, ins) == 0))) {
        None
    } else {
        let tmp = nth(1, ins);
        let b = nth(2, ins);
        let ix = nth(3, ins);
        let d0 = nth(5, ins);
        let i1 = head(r1);
        let op1 = head(i1);
        let r2 = tail(r1);
        if ((tmp == 4) || (tmp == 5) || (ix == 4)) {
            None
        } else if ((op1 == 38) &&
            (nth(2, i1) == tmp) &&
            (!(tmp == b)) &&
            (!(tmp == ix)) &&
            (!(head(tail(i1)) == tmp)) &&
            (!(head(tail(i1)) == b)) &&
            (!(head(tail(i1)) == ix)) &&
            pairp(r2) &&
            (head(head(r2)) == 34) &&
            (head(tail(head(r2))) == head(tail(i1))) &&
            pairp(tail(r2)) &&
            (head(head(tail(r2))) == 38) &&
            (head(tail(head(tail(r2)))) == tmp) &&
            (nth(2, head(tail(r2))) == tmp) &&
            al_truthy(&(xa_be_x64_i32_fits((d0 + nth(3, i1))))) &&
            al_truthy(&(xa_be_x64_i32_fits((d0 + nth(3, head(tail(r2))))))) &&
            (!((b == 5) && (((d0 + nth(3, i1)) < 0) || ((d0 + nth(3, head(tail(r2)))) < 0))))) {
            cons(
                vec![
                    vec![40, tmp, b, ix, (d0 + nth(3, head(tail(r2))))],
                    head(r2),
                    vec![40, head(tail(i1)), b, ix, (d0 + nth(3, i1))]
                ],
                tail(tail(r2))
            )
        } else if (((op1 == 2) || (op1 == 38)) &&
            (nth(2, i1) == tmp) &&
            al_truthy(&(xa_be_x64_i32_fits((d0 + nth(3, i1))))) &&
            (!((b == 5) && ((d0 + nth(3, i1)) < 0))) &&
            ((head(tail(i1)) == tmp) || al_truthy(&(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, 12))))) {
            cons(vec![vec![(if (op1 == 2) { 187 } else { 40 }), head(tail(i1)), b, ix, (d0 + nth(3, i1))]], r2)
        } else if (((op1 == 3) || (op1 == 39)) &&
            (nth(1, i1) == tmp) &&
            (!(nth(3, i1) == tmp)) &&
            al_truthy(&(xa_be_x64_i32_fits((d0 + nth(2, i1))))) &&
            (!((b == 5) && ((d0 + nth(2, i1)) < 0))) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, 12)))) {
            cons(vec![vec![(if (op1 == 3) { 188 } else { 41 }), b, ix, nth(3, i1), (d0 + nth(2, i1))]], r2)
        } else {
            None
        }
    }
}

/// Linear pass for extended u16-mask elision and `lea` + indexed load/store folding.
// local
fn xa_be_x64_ext_u16_lea_loop(xs: Val, lt_m: Val, lrc_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 143) && (!((xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m)).is_none()))) {
            let m = xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m);
            xa_be_x64_ext_u16_lea_loop(tail(m), lt_m, lrc_m, append(head(m), acc))
        } else if ((op == 148) && (!((xa_be_x64_ext_try_lea_mem(ins, r1, lt_m)).is_none()))) {
            let m = xa_be_x64_ext_try_lea_mem(ins, r1, lt_m);
            xa_be_x64_ext_u16_lea_loop(tail(m), lt_m, lrc_m, append(head(m), acc))
        } else {
            xa_be_x64_ext_u16_lea_loop(r1, lt_m, lrc_m, cons(ins, acc))
        }
    }
}

/// Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding).
// local
fn xa_be_x64_ext_u16_pair_loop(xs: Val, lt_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 143) && (!((xa_be_x64_ext_try_u16_pair(ins, r1, lt_m)).is_none()))) {
            let m = xa_be_x64_ext_try_u16_pair(ins, r1, lt_m);
            xa_be_x64_ext_u16_pair_loop(tail(m), lt_m, append(head(m), acc))
        } else {
            xa_be_x64_ext_u16_pair_loop(r1, lt_m, cons(ins, acc))
        }
    }
}

/// Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative).
// local
fn xa_be_x64_ext_def_mask(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 3 | 5 | 6 | 7 | 8 | 10 | 13 | 18 | 20 | 21 | 22 | 28 | 263 | 39 | 41 | 43 | 45 | 50 | 51 | 71 | 75 | 136 | 142 | 144 | 186 | 188 | 190 | 191 | 210 | 211 | 248 => {
            0
        }
        17 => {
            2048
        }
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 138 | 207 | 139 | 141 | 143 | 148 | 163 | 183 | 187 | 189 | 245 | 246 | 247 | 261 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        76 | 140 | 145 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        52 => {
            4
        }
        63 | 64 | 65 | 66 | 238 => {
            5
        }
        _ => {
            65535
        }
    }
}

/// Clear bit `r` from a 16-bit GPR mask.
// local
fn xa_be_x64_ext_clr(m: Val, r: Val) -> Val {
    (m & (65535 ^ al_wrap((1 << (r & 63)))))
}

/// Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls).
// local
fn xa_be_x64_ext_step_u16m(ins: Val, u8: Val, u16: Val, lo: Val) -> Val {
    let op = head(ins);
    if ((op == 0) || (op == 9) || (op == 59) || (op == 60)) {
        vec![0, 0, 0]
    } else if ((op == 38) || (op == 40)) {
        let b = al_wrap((1 << (head(tail(ins)) & 63)));
        vec![(u8 | b), (u16 | b), (lo | b)]
    } else if ((op == 31) && numberp(nth(2, ins)) && (nth(2, ins) >= 0) && (nth(2, ins) <= 65535)) {
        let d = head(tail(ins));
        let b = al_wrap((1 << (d & 63)));
        let k = nth(2, ins);
        vec![
            (if (k <= 255) { (u8 | b) } else { xa_be_x64_ext_clr(u8, d) }),
            (u16 | b),
            (if (k <= 60000) { (lo | b) } else { xa_be_x64_ext_clr(lo, d) })
        ]
    } else if ((op == 34) && (nth(2, ins) == 8) && (!((u8 & al_wrap((1 << (head(tail(ins)) & 63)))) == 0))) {
        let d = head(tail(ins));
        let b = al_wrap((1 << (d & 63)));
        vec![xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d)]
    } else if ((op == 25) &&
        (!((u16 & al_wrap((1 << (head(tail(ins)) & 63)))) == 0)) &&
        (!((u16 & al_wrap((1 << (nth(2, ins) & 63)))) == 0))) {
        let d = head(tail(ins));
        vec![xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    } else if ((op == 33) &&
        (nth(2, ins) == 65535) &&
        (!((u16 & al_wrap((1 << (head(tail(ins)) & 63)))) == 0))) {
        let d = head(tail(ins));
        vec![xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    } else if ((op == 32) &&
        numberp(nth(2, ins)) &&
        (nth(2, ins) >= 0) &&
        (nth(2, ins) <= 65535) &&
        (!((u16 & al_wrap((1 << (head(tail(ins)) & 63)))) == 0))) {
        let d = head(tail(ins));
        vec![xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    } else if (op == 1) {
        let d = head(tail(ins));
        let s = nth(2, ins);
        let bd = al_wrap((1 << (d & 63)));
        let bs = al_wrap((1 << (s & 63)));
        vec![
            (if ((u8 & bs) == 0) { xa_be_x64_ext_clr(u8, d) } else { (u8 | bd) }),
            (if ((u16 & bs) == 0) { xa_be_x64_ext_clr(u16, d) } else { (u16 | bd) }),
            (if ((lo & bs) == 0) { xa_be_x64_ext_clr(lo, d) } else { (lo | bd) })
        ]
    } else if ((op == 14) &&
        numberp(nth(3, ins)) &&
        (nth(3, ins) >= 0) &&
        (nth(3, ins) <= 4096) &&
        (!((lo & al_wrap((1 << (nth(2, ins) & 63)))) == 0))) {
        let d = head(tail(ins));
        let b = al_wrap((1 << (d & 63)));
        vec![xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d)]
    } else {
        let km = (65535 ^ xa_be_x64_ext_def_mask(ins));
        vec![(u8 & km), (u16 & km), (lo & km)]
    }
}

/// Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16.
// local
fn xa_be_x64_ext_bs16_loop(xs: Val, lt_m: Val, lrc: Val, u8: Val, u16: Val, lo: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 28) &&
            (head(tail(ins)) == nth(2, ins)) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            (head(tail(head(r1))) == "s") &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 10) &&
            (head(tail(head(tail(r1)))) == head(tail(ins))) &&
            numberp(nth(2, head(tail(r1)))) &&
            (nth(2, head(tail(r1))) >= 0) &&
            (nth(2, head(tail(r1))) <= 60000) &&
            pairp(tail(tail(r1))) &&
            ((head(head(tail(tail(r1)))) == 5) || (head(head(tail(tail(r1)))) == 6)) &&
            (head(tail(head(tail(tail(r1))))) == "g")) {
            let b = al_wrap((1 << (head(tail(ins)) & 63)));
            xa_be_x64_ext_bs16_loop(tail(tail(tail(r1))), lt_m, lrc, u8, (u16 | b), (lo | b), cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc)))))
        } else if ((op == 10) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) >= 65535) &&
            (!((u16 & al_wrap((1 << (head(tail(ins)) & 63)))) == 0)) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            (head(tail(head(r1))) == "a") &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))) {
            xa_be_x64_ext_bs16_loop(tail(r1), lt_m, lrc, u8, u16, lo, acc)
        } else if ((op == 56) &&
            (!(head(tail(ins)) == nth(2, ins))) &&
            (!((xa_be_x64_ext_match_csum_fold(ins, r1, lrc)).is_none()))) {
            let mf = xa_be_x64_ext_match_csum_fold(ins, r1, lrc);
            let res = nth(0, mf);
            let oth = nth(1, mf);
            let has_cl = nth(4, mf);
            xa_be_x64_ext_bs16_loop(nth(2, mf), lt_m, lrc, (if al_truthy(&(has_cl)) { 0 } else { xa_be_x64_ext_clr(xa_be_x64_ext_clr(u8, res), oth) }), if al_truthy(&(has_cl)) {
                al_wrap((1 << (res & 63)))
            } else {
                (xa_be_x64_ext_clr(u16, oth) | al_wrap((1 << (res & 63))))
            }, (if al_truthy(&(has_cl)) { 0 } else { xa_be_x64_ext_clr(xa_be_x64_ext_clr(lo, res), oth) }), append(nth(3, mf), acc))
        } else if ((op == 1) &&
            (!(head(tail(ins)) == nth(2, ins))) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            (!((u16 & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) &&
            pairp(r1) &&
            (head(r1) == vec![35, head(tail(ins)), 8]) &&
            pairp(tail(r1)) &&
            (head(tail(r1)) == vec![34, nth(2, ins), 8]) &&
            pairp(tail(tail(r1))) &&
            (head(tail(tail(r1))) == vec![31, nth(2, ins), 65280]) &&
            pairp(tail(tail(tail(r1)))) &&
            (head(tail(tail(tail(r1)))) == vec![25, head(tail(ins)), nth(2, ins)]) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_p(nth(2, ins), tail(tail(tail(tail(r1)))), lt_m, 20))) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(tail(tail(tail(r1)))), 16)))) {
            let a = head(tail(ins));
            let v = nth(2, ins);
            xa_be_x64_ext_bs16_loop(tail(tail(tail(tail(r1)))), lt_m, lrc, xa_be_x64_ext_clr(u8, a), (u16 | al_wrap((1 << (a & 63)))), xa_be_x64_ext_clr(lo, a), cons(vec![35, a, 16], cons(vec![138, a], cons(vec![1, a, v], acc))))
        } else if ((op == 1) &&
            (!(head(tail(ins)) == nth(2, ins))) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            (!((u16 & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) &&
            pairp(r1) &&
            (head(r1) == vec![35, head(tail(ins)), 8]) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 1) &&
            (nth(2, head(tail(r1))) == nth(2, ins)) &&
            al_truthy(&({
                let a = head(tail(ins));
                let v = nth(2, ins);
                let b = head(tail(head(tail(r1))));
                let r3 = tail(tail(r1));
                if (!(b == a)) {
                    if (!(b == v)) {
                        if (!(b == 4)) {
                            if (!(b == 5)) {
                                if pairp(r3) {
                                    if (head(r3) == vec![34, b, 8]) {
                                        if pairp(tail(r3)) {
                                            if (head(tail(r3)) == vec![31, b, 65280]) {
                                                if pairp(tail(tail(r3))) {
                                                    if (head(tail(tail(r3))) == vec![25, a, b]) {
                                                        if al_truthy(&(xa_be_x64_pp_overwrites_soon_p(b, tail(tail(tail(r3))), lt_m, 20))) {
                                                            xa_be_x64_pp_flags_dead_p(tail(tail(tail(r3))), 16)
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
            let a = head(tail(ins));
            let v = nth(2, ins);
            let tail_2 = tail(tail(tail(tail(tail(r1)))));
            xa_be_x64_ext_bs16_loop(tail_2, lt_m, lrc, xa_be_x64_ext_clr(u8, a), (u16 | al_wrap((1 << (a & 63)))), xa_be_x64_ext_clr(lo, a), cons(vec![35, a, 16], cons(vec![138, a], cons(vec![1, a, v], acc))))
        } else {
            let st = xa_be_x64_ext_step_u16m(ins, u8, u16, lo);
            xa_be_x64_ext_bs16_loop(r1, lt_m, lrc, nth(0, st), nth(1, st), nth(2, st), cons(ins, acc))
        }
    }
}

/// Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`.
// local
fn xa_be_x64_ext_match_f16(xs: Val, dst: Val, src: Val) -> Val {
    if (pairp(xs) &&
        (head(xs) == vec![1, dst, src]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![31, dst, 65535]) &&
        pairp(tail(tail(xs))) &&
        (head(tail(tail(xs))) == vec![35, src, 16]) &&
        pairp(tail(tail(tail(xs)))) &&
        (head(tail(tail(tail(xs)))) == vec![23, dst, src])) {
        cons(
            vec![head(tail(tail(tail(xs)))), head(tail(tail(xs))), head(tail(xs)), head(xs)],
            tail(tail(tail(tail(xs))))
        )
    } else {
        None
    }
}

/// Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
/// and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
// local
fn xa_be_x64_ext_match_csum_fold(ins: Val, r1: Val, lrc: Val) -> Val {
    let d = head(tail(ins));
    let s = nth(2, ins);
    if (!(pairp(r1) &&
        (head(r1) == vec![35, s, 32]) &&
        pairp(tail(r1)) &&
        (head(tail(r1)) == vec![23, d, s]))) {
        None
    } else {
        let p0 = vec![head(tail(r1)), head(r1), ins];
        let m1 = xa_be_x64_ext_match_f16(tail(tail(r1)), s, d);
        if m1.is_none() {
            None
        } else {
            let m2 = xa_be_x64_ext_match_f16(tail(m1), d, s);
            if m2.is_none() {
                None
            } else {
                let m3 = xa_be_x64_ext_match_f16(tail(m2), s, d);
                if m3.is_none() {
                    None
                } else {
                    let acc0 = append(head(m3), append(head(m2), append(head(m1), p0)));
                    let t0 = tail(m3);
                    let has_x = (pairp(t0) && (head(t0) == vec![33, s, 65535]));
                    let acc1 = (if al_truthy(&(has_x)) { cons(head(t0), acc0) } else { acc0 });
                    let t1 = (if al_truthy(&(has_x)) { tail(t0) } else { t0 });
                    let has_cl = if al_truthy(&(has_x)) {
                        (
                            pairp(t1) &&
                            (
                                ((head(head(t1)) == 5) || (head(head(t1)) == 6)) &&
                                (
                                    (head(tail(head(t1))) == "ne") &&
                                    (
                                        pairp(tail(t1)) &&
                                        (
                                            (head(tail(t1)) == vec![4, s, 65535]) &&
                                            (
                                                pairp(tail(tail(t1))) &&
                                                (
                                                    (head(tail(tail(t1))) == vec![0, nth(2, head(t1))]) &&
                                                    ((if lrc.contains_key(nth(2, head(t1))) { lrc.get(nth(2, head(t1))) } else { 0 }) == 1)
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    } else {
                        None
                    };
                    if al_truthy(&(has_cl)) {
                        vec![
                            s,
                            d,
                            tail(tail(tail(t1))),
                            cons(head(tail(tail(t1))), cons(head(tail(t1)), cons(head(t1), acc1))),
                            true
                        ]
                    } else {
                        vec![s, d, t1, acc1, None]
                    }
                }
            }
        }
    }
}

/// Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
/// `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
// local
fn xa_be_x64_ext_try_zext32(ins: Val, r1: Val, lt_m: Val) -> Val {
    let m = head(tail(ins));
    if ((m == 4) || (m == 5) || (!(nth(2, ins) == 4294967295)) || r1.is_none()) {
        None
    } else {
        let i1 = head(r1);
        let r2 = tail(r1);
        if ((head(i1) == 1) &&
            (!(head(tail(i1)) == m)) &&
            (!(nth(2, i1) == m)) &&
            (!(head(tail(i1)) == 4)) &&
            (!(head(tail(i1)) == 5)) &&
            pairp(r2) &&
            (head(head(r2)) == 26) &&
            (head(tail(head(r2))) == head(tail(i1))) &&
            (nth(2, head(r2)) == m) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r2), 16)))) {
            let d = head(tail(i1));
            let s = nth(2, i1);
            let tail_2 = tail(r2);
            let p2 = xa_be_x64_ext_scan_zext32_second(m, tail_2, lt_m, 4, None);
            if (!p2.is_none()) {
                cons(xa_append_fast(head(p2), vec![vec![56, d, s]]), tail(p2))
            } else if al_truthy(&(xa_be_x64_pp_overwrites_soon_p(m, tail_2, lt_m, 12))) {
                cons(vec![vec![56, d, s]], tail_2)
            } else {
                None
            }
        } else if ((head(i1) == 26) &&
            (head(tail(i1)) == m) &&
            (!(nth(2, i1) == m)) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(r2, 16)))) {
            cons(vec![vec![56, m, nth(2, i1)]], r2)
        } else {
            None
        }
    }
}

/// Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`.
// local
fn xa_be_x64_ext_scan_zext32_second(m: Val, xs: Val, lt_m: Val, fuel: i64, acc: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if ((op == 26) &&
            (head(tail(ins)) == m) &&
            (!(nth(2, ins) == m)) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(rest, 16)))) {
            cons(cons(vec![56, m, nth(2, ins)], acc), rest)
        } else if (((op == 35) || (op == 34) || (op == 36) || (op == 11) || (op == 12)) &&
            (!(head(tail(ins)) == m))) {
            xa_be_x64_ext_scan_zext32_second(m, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else if (((op == 23) || (op == 24) || (op == 25) || (op == 27) || (op == 1)) &&
            (!(head(tail(ins)) == m)) &&
            (!(nth(2, ins) == m))) {
            xa_be_x64_ext_scan_zext32_second(m, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks.
// local
fn xa_be_x64_ext_zext_dup_loop(xs: Val, lt_m: Val, p_a: Val, p_b: Val, p_cc: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 4) && (!((xa_be_x64_ext_try_zext32(ins, r1, lt_m)).is_none()))) {
            let m = xa_be_x64_ext_try_zext32(ins, r1, lt_m);
            xa_be_x64_ext_zext_dup_loop(tail(m), lt_m, -1, -1, "", append(head(m), acc))
        } else if ((op == 22) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            al_truthy(&(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m)))) {
            let a = head(tail(ins));
            let b = nth(2, ins);
            let cc = head(tail(head(r1)));
            if ((a == p_a) &&
                (b == p_b) &&
                (cc == p_cc) &&
                al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))) {
                xa_be_x64_ext_zext_dup_loop(tail(r1), lt_m, p_a, p_b, p_cc, acc)
            } else {
                xa_be_x64_ext_zext_dup_loop(tail(r1), lt_m, a, b, cc, cons(head(r1), cons(ins, acc)))
            }
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 59) ||
            (op == 60)) {
            xa_be_x64_ext_zext_dup_loop(r1, lt_m, -1, -1, "", cons(ins, acc))
        } else {
            let dm = xa_be_x64_ext_def_mask(ins);
            let keep = (
                (p_a >= 0) &&
                (((dm & al_wrap((1 << (p_a & 63)))) == 0) && ((dm & al_wrap((1 << (p_b & 63)))) == 0))
            );
            xa_be_x64_ext_zext_dup_loop(r1, lt_m, (if al_truthy(&(keep)) { p_a } else { -1 }), (if al_truthy(&(keep)) { p_b } else { -1 }), (if al_truthy(&(keep)) { p_cc } else { "" }), cons(ins, acc))
        }
    }
}

/// Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
/// Fails closed if the function contains any indirect register jump (`op 60`).
pub fn xa_be_x64_pp_ext_pass(ir: Val) -> Val {
    if (ir.is_none() || al_truthy(&(xa_be_x64_ext_has_indirect_p(ir)))) {
        ir
    } else {
        let lt1 = xa_be_x64_pp_lbl_tails(ir, HashMap::new());
        let lrc1 = xa_be_x64_ext_lbl_refs(ir, HashMap::new());
        let ir1 = xa_be_x64_ext_u16_lea_loop(ir, lt1, lrc1, None);
        let lt2 = xa_be_x64_pp_lbl_tails(ir1, HashMap::new());
        let ir2 = xa_be_x64_ext_u16_pair_loop(ir1, lt2, None);
        let lt3 = xa_be_x64_pp_lbl_tails(ir2, HashMap::new());
        let lrc3 = xa_be_x64_ext_lbl_refs(ir2, HashMap::new());
        let ir3 = xa_be_x64_ext_bs16_loop(ir2, lt3, lrc3, 0, 0, 0, None);
        let lt4 = xa_be_x64_pp_lbl_tails(ir3, HashMap::new());
        xa_be_x64_ext_zext_dup_loop(ir3, lt4, -1, -1, "", None)
    }
}

/// Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
/// Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
// local
fn xa_be_x64_sp_scan_rbp(xs: Val, bad_m: Val, offs_m: Val) -> Val {
    if xs.is_none() {
        cons(bad_m, offs_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 2) && (nth(2, ins) == 5)) {
            if ((head(tail(ins)) == 5) || (head(tail(ins)) == 4)) {
                None
            } else {
                let off = nth(3, ins);
                xa_be_x64_sp_scan_rbp(tail(xs), (if ((off >= -8) || (!((off & 7) == 0))) { map_put(bad_m, off, true) } else { bad_m }), map_put(offs_m, off, al_wrap(((if offs_m.contains_key(off) { offs_m.get(off) } else { 0 }) + 1))))
            }
        } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
            if ((op == 3) && ((nth(3, ins) == 5) || (nth(3, ins) == 4))) {
                None
            } else {
                let off = nth(2, ins);
                xa_be_x64_sp_scan_rbp(tail(xs), (if ((off >= -8) || (!((off & 7) == 0))) { map_put(bad_m, off, true) } else { bad_m }), map_put(offs_m, off, al_wrap(((if offs_m.contains_key(off) { offs_m.get(off) } else { 0 }) + 1))))
            }
        } else if ((ins == vec![18, 5]) ||
            (ins == vec![19, 5]) ||
            (ins == vec![1, 5, 4]) ||
            (ins == vec![1, 4, 5])) {
            xa_be_x64_sp_scan_rbp(tail(xs), bad_m, offs_m)
        } else if (al_truthy(&(xa_be_x64_sp_mentions_reg_p(ins, 5))) ||
            al_truthy(&(xa_be_x64_sp_mentions_reg_p(ins, 4)))) {
            None
        } else {
            xa_be_x64_sp_scan_rbp(tail(xs), bad_m, offs_m)
        }
    }
}

/// True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops).
// local
fn xa_be_x64_sp_mentions_reg_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if ((op == 0) ||
        (op == 5) ||
        (op == 6) ||
        (op == 7) ||
        (op == 8) ||
        (op == 9) ||
        (op == 20) ||
        (op == 21) ||
        (op == 50) ||
        (op == 51) ||
        (op == 52) ||
        (op == 75) ||
        (op == 186) ||
        (op == 191)) {
        None
    } else if ((op == 1) ||
        (op == 2) ||
        (op == 14) ||
        (op == 22) ||
        (op == 23) ||
        (op == 24) ||
        (op == 25) ||
        (op == 26) ||
        (op == 27) ||
        (op == 28) ||
        (op == 29) ||
        (op == 30) ||
        (op == 37) ||
        (op == 38) ||
        (op == 56) ||
        (op == 69) ||
        (op == 77) ||
        (op == 78) ||
        (op == 135) ||
        (op == 139) ||
        (op == 143) ||
        (op == 245) ||
        (op == 261) ||
        (op == 163) ||
        (op == 189)) {
        ((nth(1, ins) == r) || (nth(2, ins) == r))
    } else if ((op == 3) ||
        (op == 39) ||
        (op == 72) ||
        (op == 73) ||
        (op == 74) ||
        (op == 136) ||
        (op == 144)) {
        ((nth(1, ins) == r) || (nth(3, ins) == r))
    } else if ((op == 4) ||
        (op == 10) ||
        (op == 11) ||
        (op == 12) ||
        (op == 13) ||
        (op == 15) ||
        (op == 16) ||
        (op == 18) ||
        (op == 19) ||
        (op == 31) ||
        (op == 32) ||
        (op == 33) ||
        (op == 34) ||
        (op == 35) ||
        (op == 36) ||
        (op == 57) ||
        (op == 58) ||
        (op == 61) ||
        (op == 62) ||
        (op == 63) ||
        (op == 64) ||
        (op == 65) ||
        (op == 66) ||
        (op == 238) ||
        (op == 67) ||
        (op == 70) ||
        (op == 137) ||
        (op == 138) ||
        (op == 207) ||
        (op == 141) ||
        (op == 142) ||
        (op == 183)) {
        (nth(1, ins) == r)
    } else if ((op == 40) ||
        (op == 41) ||
        (op == 42) ||
        (op == 43) ||
        (op == 44) ||
        (op == 45) ||
        (op == 120) ||
        (op == 148) ||
        (op == 187) ||
        (op == 188) ||
        (op == 190) ||
        (op == 246) ||
        (op == 247) ||
        (op == 248)) {
        ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
    } else if ((op == 76) || (op == 145)) {
        ((nth(2, ins) == r) || (nth(3, ins) == r))
    } else if ((op == 17) || (op == 140)) {
        (nth(2, ins) == r)
    } else {
        true
    }
}

/// Index instructions into a vector and map each local label `(0 L)` to its vector index.
// local
fn xa_be_x64_sp_index_ir(xs: Val, idx: Val, lbl_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(apply(vec, reverse(acc)), lbl_m)
    } else {
        let ins = head(xs);
        let lm1 = (if (head(ins) == 0) { map_put(lbl_m, nth(1, ins), idx) } else { lbl_m });
        xa_be_x64_sp_index_ir(tail(xs), al_wrap((idx + 1)), lm1, cons(ins, acc))
    }
}

/// Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls).
// local
fn xa_be_x64_sp_cs_defs(v: Val, i: Val, n: Val, save_off_m: Val, cnt_m: Val, idx_m: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, idx_m)
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if ((op == 9) || ((op == 2) && (nth(2, ins) == 5) && save_off_m.contains_key(nth(3, ins)))) {
            xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, cnt_m, idx_m)
        } else {
            let dm = (xa_be_x64_ext_def_mask(ins) & 61448);
            if (dm == 0) {
                xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, cnt_m, idx_m)
            } else {
                let c1 = xa_be_x64_sp_add_cs_bits(dm, cnt_m, vec![3, 12, 13, 14, 15]);
                let ix1 = xa_be_x64_sp_set_cs_idx(dm, i, idx_m, vec![3, 12, 13, 14, 15]);
                xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, c1, ix1)
            }
        }
    }
}

/// Increment def counts for callee-saved regs set in bitmask `dm`.
// local
fn xa_be_x64_sp_add_cs_bits(dm: Val, m: Val, rs: Val) -> Val {
    if rs.is_none() {
        m
    } else {
        let r = head(rs);
        xa_be_x64_sp_add_cs_bits(dm, if ((dm & al_wrap((1 << (r & 63)))) == 0) {
            m
        } else {
            map_put(m, r, al_wrap(((if m.contains_key(r) { m.get(r) } else { 0 }) + 1)))
        }, tail(rs))
    }
}

/// Record instruction index `i` for callee-saved regs set in bitmask `dm`.
// local
fn xa_be_x64_sp_set_cs_idx(dm: Val, i: Val, m: Val, rs: Val) -> Val {
    if rs.is_none() {
        m
    } else {
        let r = head(rs);
        xa_be_x64_sp_set_cs_idx(dm, i, (if ((dm & al_wrap((1 << (r & 63)))) == 0) { m } else { map_put(m, r, i) }), tail(rs))
    }
}

/// Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
/// any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
// local
fn xa_be_x64_sp_x_clean_p(v: Val, n: Val, lbl_m: Val, store_idx: Val, off: Val, xreg: Val, work: Val, vis: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let st = head(work);
        let i = head(st);
        let dirty = tail(st);
        let key = (al_wrap((i << 1)) | dirty);
        let rest = tail(work);
        if ((i < 0) || (i >= n) || (i == store_idx) || vis.contains_key(key)) {
            xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis)
        } else {
            let vis1 = map_put(vis, key, true);
            let ins = al_vec_ref(v, i);
            let op = head(ins);
            if ((dirty == 1) && (op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
                None
            } else if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
                None
            } else if (op == 21) {
                xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            } else if (((op == 7) || (op == 8)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
                xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            } else if ((op == 9) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
                xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            } else if ((op == 7) || (op == 8)) {
                let tgt = (if lbl_m.contains_key(nth(1, ins)) { lbl_m.get(nth(1, ins)) } else { -1 });
                if (tgt < 0) {
                    None
                } else {
                    xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(tgt, dirty), rest), vis1)
                }
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                    xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(al_wrap((i + 1)), dirty), rest), vis1)
                } else if lbl_m.contains_key(tgt) {
                    xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(lbl_m.get(tgt), dirty), cons(cons(al_wrap((i + 1)), dirty), rest)), vis1)
                } else {
                    None
                }
            } else {
                let writes_x = ((!(op == 9)) && (!((xa_be_x64_ext_def_mask(ins) & al_wrap((1 << (xreg & 63)))) == 0)));
                let d1 = (if al_truthy(&(writes_x)) { 1 } else { dirty });
                xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(al_wrap((i + 1)), d1), rest), vis1)
            }
        }
    }
}

/// Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
/// `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
// local
fn xa_be_x64_sp_check_add_slot(v: Val, n: Val, lbl_m: Val, lt_m: Val, off: Val, cs_cnt: Val, cs_idx: Val) -> Val {
    let st = xa_be_x64_sp_scan_slot_uses(v, 0, n, lt_m, off, -1, 0, -1, 0);
    if (st.is_none() || (!(nth(1, st) == 1)) || (nth(3, st) <= 0) || (nth(2, st) < 0)) {
        None
    } else {
        let sidx = nth(0, st);
        let base_r = nth(2, st);
        if ((sidx <= 0) ||
            (!((if cs_cnt.contains_key(base_r) { cs_cnt.get(base_r) } else { 0 }) == 1)) ||
            (cs_idx.get(base_r) >= sidx)) {
            None
        } else {
            let sins = al_vec_ref(v, sidx);
            let pins = al_vec_ref(v, al_wrap((sidx - 1)));
            if (!((head(sins) == 3) &&
                (nth(1, sins) == 5) &&
                (nth(2, sins) == off) &&
                (head(pins) == 14) &&
                (head(tail(pins)) == nth(3, sins)) &&
                (!(nth(2, pins) == 4)) &&
                (!(nth(2, pins) == 5)) &&
                (!(nth(2, pins) == base_r)) &&
                (!(head(tail(pins)) == 4)) &&
                (!(head(tail(pins)) == 5)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(3, pins)))) &&
                al_truthy(&(xa_be_x64_pp_overwrites_soon_p(
                    nth(3, sins),
                    xa_be_x64_sp_vec_tail(v, al_wrap((sidx + 1)), n, None),
                    lt_m,
                    32
                ))))) {
                None
            } else {
                let xr = nth(2, pins);
                let disp = nth(3, pins);
                if (((xr == 3) || (xr == 12) || (xr == 13) || (xr == 14) || (xr == 15)) &&
                    al_truthy(&(xa_be_x64_sp_x_clean_p(v, n, lbl_m, sidx, off, xr, vec![cons(al_wrap((sidx + 1)), 0)], HashMap::new())))) {
                    vec![sym("remat"), sidx, base_r, xr, disp]
                } else if ((nth(3, st) >= 2) &&
                    al_truthy(&(xa_be_x64_sp_x_clean_p(v, n, lbl_m, sidx, off, base_r, vec![cons(al_wrap((sidx + 1)), 0)], HashMap::new())))) {
                    vec![sym("fold"), sidx, base_r, xr, disp]
                } else {
                    None
                }
            }
        }
    }
}

/// Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks.
// local
fn xa_be_x64_sp_vec_tail(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if ((i >= n) || (xa_list_len(acc) >= 40)) {
        reverse(acc)
    } else {
        xa_be_x64_sp_vec_tail(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`.
// local
fn xa_be_x64_sp_scan_slot_uses(v: Val, i: Val, n: Val, lt_m: Val, off: Val, sidx: Val, scnt: Val, base_r: Val, lcnt: Val) -> Val {
    if (i >= n) {
        vec![sidx, scnt, base_r, lcnt]
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 1)), n, lt_m, off, i, al_wrap((scnt + 1)), base_r, lcnt)
        } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            None
        } else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
            if (al_wrap((i + 1)) >= n) {
                None
            } else {
                let nxt = al_vec_ref(v, al_wrap((i + 1)));
                let d = head(tail(ins));
                let b = nth(2, nxt);
                if ((head(nxt) == 23) &&
                    (head(tail(nxt)) == d) &&
                    (!(b == d)) &&
                    ((b == 3) || (b == 12) || (b == 13) || (b == 14) || (b == 15)) &&
                    ((base_r < 0) || (base_r == b)) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 2)), n, None), 40)))) {
                    xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 2)), n, lt_m, off, sidx, scnt, b, al_wrap((lcnt + 1)))
                } else {
                    None
                }
            }
        } else {
            xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 1)), n, lt_m, off, sidx, scnt, base_r, lcnt)
        }
    }
}

/// Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`).
// local
fn xa_be_x64_sp_collect_add_plans(ks: Val, bad_m: Val, cs_floor: Val, v: Val, n: Val, lbl_m: Val, lt_m: Val, cs_cnt: Val, cs_idx: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let off = head(ks);
        if ((off >= cs_floor) || bad_m.contains_key(off)) {
            xa_be_x64_sp_collect_add_plans(tail(ks), bad_m, cs_floor, v, n, lbl_m, lt_m, cs_cnt, cs_idx, acc)
        } else {
            let pl = xa_be_x64_sp_check_add_slot(v, n, lbl_m, lt_m, off, cs_cnt, cs_idx);
            xa_be_x64_sp_collect_add_plans(tail(ks), bad_m, cs_floor, v, n, lbl_m, lt_m, cs_cnt, cs_idx, (if pl.is_none() { acc } else { map_put(acc, off, pl) }))
        }
    }
}

/// Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list.
// local
fn xa_be_x64_sp_apply_add_plans(v: Val, i: Val, n: Val, plans: Val, sidx_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if sidx_m.contains_key(al_wrap((i + 1))) {
            let pl = sidx_m.get(al_wrap((i + 1)));
            let kind = nth(0, pl);
            let sins = al_vec_ref(v, al_wrap((i + 1)));
            if al_eq(kind, sym("remat")) {
                xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, acc)
            } else {
                xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons(sins, cons(vec![148, head(tail(ins)), nth(2, pl), nth(3, pl), 0, nth(4, pl)], acc)))
            }
        } else if ((op == 2) && (nth(2, ins) == 5) && plans.contains_key(nth(3, ins))) {
            let pl = plans.get(nth(3, ins));
            let kind = nth(0, pl);
            let d = head(tail(ins));
            if al_eq(kind, sym("remat")) {
                xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons(vec![148, d, nth(2, pl), nth(3, pl), 0, nth(4, pl)], acc))
            } else {
                xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons(ins, acc))
            }
        } else {
            xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 1)), n, plans, sidx_m, cons(ins, acc))
        }
    }
}

/// Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`.
// local
fn xa_be_x64_sp_plans_by_sidx(ks: Val, plans: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let pl = plans.get(head(ks));
        xa_be_x64_sp_plans_by_sidx(tail(ks), plans, map_put(acc, nth(1, pl), pl))
    }
}

/// Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR.
// local
fn xa_be_x64_remat_add_spills(ir: Val) -> Val {
    let sp = xa_be_x64_fcs_split_pro(ir, None);
    if sp.is_none() {
        ir
    } else {
        let saves = nth(1, sp);
        let sm = xa_be_x64_fcs_save_maps(saves, HashMap::new(), HashMap::new());
        let cs_floor = xa_be_x64_sp_min_off(saves, -8);
        let scan = xa_be_x64_sp_scan_rbp(nth(2, sp), HashMap::new(), HashMap::new());
        if scan.is_none() {
            ir
        } else {
            let ix = xa_be_x64_sp_index_ir(nth(2, sp), 0, HashMap::new(), None);
            let v = head(ix);
            let lbl_m = tail(ix);
            let n = v.len();
            let lt_m = xa_be_x64_pp_lbl_tails(nth(2, sp), HashMap::new());
            let cd = xa_be_x64_sp_cs_defs(v, 0, n, tail(sm), HashMap::new(), HashMap::new());
            let plans = xa_be_x64_sp_collect_add_plans(map_keys(tail(scan)), head(scan), cs_floor, v, n, lbl_m, lt_m, head(cd), tail(cd), HashMap::new());
            if (plans.len() == 0) {
                ir
            } else {
                let sidx_m = xa_be_x64_sp_plans_by_sidx(map_keys(plans), plans, HashMap::new());
                let nb = xa_be_x64_sp_apply_add_plans(v, 0, n, plans, sidx_m, None);
                xa_rev_prepend(nth(0, sp), nb)
            }
        }
    }
}

/// Minimum negative rbp offset among prologue `saves`, or `cur` when empty.
// local
fn xa_be_x64_sp_min_off(saves: Val, cur: Val) -> Val {
    if saves.is_none() {
        cur
    } else {
        let o = head(head(saves));
        xa_be_x64_sp_min_off(tail(saves), (if (o < cur) { o } else { cur }))
    }
}

/// Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue.
// local
fn xa_be_x64_sp_pro_nhr_info(pro_rev: Val, hdr: Val, sub_k: Val) -> Val {
    if pro_rev.is_none() {
        if (numberp(hdr) && ((hdr & -256) == 1515870720) && numberp(sub_k) && (sub_k >= 48)) {
            cons(hdr, sub_k)
        } else {
            None
        }
    } else {
        let ins = head(pro_rev);
        let op = head(ins);
        if (op == 20) {
            xa_be_x64_sp_pro_nhr_info(tail(pro_rev), nth(1, ins), sub_k)
        } else if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
            xa_be_x64_sp_pro_nhr_info(tail(pro_rev), hdr, nth(2, ins))
        } else {
            xa_be_x64_sp_pro_nhr_info(tail(pro_rev), hdr, sub_k)
        }
    }
}

/// Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
/// (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
// local
fn xa_be_x64_sp_all_framed_rets_p(xs: Val, lbl_m: Val, prev2: Val, prev1: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 60) {
            None
        } else if (((op == 7) || (op == 8)) &&
            (!(lbl_m.contains_key(nth(1, ins)))) &&
            (!(al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))))) {
            None
        } else if ((op == 21) && (!((prev2 == vec![1, 4, 5]) && (prev1 == vec![19, 5])))) {
            None
        } else {
            xa_be_x64_sp_all_framed_rets_p(tail(xs), lbl_m, prev1, ins)
        }
    }
}

/// BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
/// Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
// local
fn xa_be_x64_sp_def_before_use_p(v: Val, n: Val, lbl_m: Val, off: Val, work: Val, vis: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let i = head(work);
        let rest = tail(work);
        if ((i < 0) || (i >= n) || vis.contains_key(i)) {
            xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis)
        } else {
            let vis1 = map_put(vis, i, true);
            let ins = al_vec_ref(v, i);
            let op = head(ins);
            if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
                None
            } else if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
                None
            } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
                xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            } else if (op == 21) {
                xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            } else if (((op == 7) || (op == 8) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
                xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            } else if ((op == 7) || (op == 8)) {
                let tgt = (if lbl_m.contains_key(nth(1, ins)) { lbl_m.get(nth(1, ins)) } else { -1 });
                if (tgt < 0) {
                    None
                } else {
                    xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(tgt, rest), vis1)
                }
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                    xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(al_wrap((i + 1)), rest), vis1)
                } else if lbl_m.contains_key(tgt) {
                    xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(lbl_m.get(tgt), cons(al_wrap((i + 1)), rest)), vis1)
                } else {
                    None
                }
            } else {
                xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(al_wrap((i + 1)), rest), vis1)
            }
        }
    }
}

/// First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`.
// local
fn xa_be_x64_sp_free_save_slot(cands: Val, used_offs: Val, min_off: Val) -> Val {
    if cands.is_none() {
        None
    } else if ((head(cands) >= min_off) && (!used_offs.contains_key(head(cands)))) {
        head(cands)
    } else {
        xa_be_x64_sp_free_save_slot(tail(cands), used_offs, min_off)
    }
}

/// Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven.
// local
fn xa_be_x64_sp_pick_hot_slot(ks: Val, bad_m: Val, offs_m: Val, v: Val, n: Val, lbl_m: Val, best_off: Val, best_cnt: Val) -> Val {
    if ks.is_none() {
        best_off
    } else {
        let off = head(ks);
        let cnt = offs_m.get(off);
        if ((off < -48) &&
            (!bad_m.contains_key(off)) &&
            (cnt >= 4) &&
            (cnt > best_cnt) &&
            al_truthy(&(xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, vec![0], HashMap::new())))) {
            xa_be_x64_sp_pick_hot_slot(tail(ks), bad_m, offs_m, v, n, lbl_m, off, cnt)
        } else {
            xa_be_x64_sp_pick_hot_slot(tail(ks), bad_m, offs_m, v, n, lbl_m, best_off, best_cnt)
        }
    }
}

/// Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
/// before every `(1 4 5) (19 5) (21)` epilogue.
// local
fn xa_be_x64_sp_rewrite_body(xs: Val, off: Val, reg: Val, save_off: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((ins == vec![1, 4, 5]) &&
            pairp(tail(xs)) &&
            (head(tail(xs)) == vec![19, 5]) &&
            pairp(tail(tail(xs))) &&
            (head(tail(tail(xs))) == vec![21])) {
            xa_be_x64_sp_rewrite_body(tail(tail(tail(xs))), off, reg, save_off, cons(vec![21], cons(vec![19, 5], cons(vec![1, 4, 5], cons(vec![2, reg, 5, save_off], acc)))))
        } else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
            let d = head(tail(ins));
            xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, (if (d == reg) { acc } else { cons(vec![1, d, reg], acc) }))
        } else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            let s = nth(3, ins);
            xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, (if (s == reg) { acc } else { cons(vec![1, reg, s], acc) }))
        } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            let k = nth(3, ins);
            xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, cons(
                if ((k == 0) && al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(xs), 16)))) {
                    vec![163, reg, reg]
                } else {
                    vec![4, reg, k]
                },
                acc
            ))
        } else {
            xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, cons(ins, acc))
        }
    }
}

/// Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`.
// local
fn xa_be_x64_sp_patch_pro(pro_rev: Val, new_hdr: Val, save_off: Val, reg: Val, acc: Val) -> Val {
    if pro_rev.is_none() {
        cons(vec![3, 5, save_off, reg], reverse(acc))
    } else {
        let ins = head(pro_rev);
        xa_be_x64_sp_patch_pro(tail(pro_rev), new_hdr, save_off, reg, cons((if (head(ins) == 20) { vec![20, new_hdr] } else { ins }), acc))
    }
}

/// Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string.
// local
fn xa_be_x64_sp_cs_name(r: Val) -> Val {
    if (r == 3) {
        "rbx"
    } else if (r == 12) {
        "r12"
    } else if (r == 13) {
        "r13"
    } else if (r == 14) {
        "r14"
    } else if (r == 15) {
        "r15"
    } else {
        None
    }
}

/// Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`.
// local
fn xa_be_x64_sp_saves_to_named(saves: Val, acc: Val) -> Val {
    if saves.is_none() {
        acc
    } else {
        let sv = head(saves);
        xa_be_x64_sp_saves_to_named(tail(saves), cons(cons(xa_be_x64_sp_cs_name(tail(sv)), head(sv)), acc))
    }
}

/// Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`).
// local
fn xa_be_x64_sp_cleanup_reg(xs: Val, reg: Val, lt_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 2) &&
            (!(head(tail(ins)) == reg)) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            pairp(r1) &&
            (head(r1) == vec![1, reg, head(tail(ins))]) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_p(head(tail(ins)), tail(r1), lt_m, 12)))) {
            xa_be_x64_sp_cleanup_reg(tail(r1), reg, lt_m, cons(vec![2, reg, nth(2, ins), nth(3, ins)], acc))
        } else if ((ins == vec![1, 11, reg]) &&
            pairp(r1) &&
            (head(head(r1)) == 3) &&
            (nth(3, head(r1)) == 11) &&
            (!(nth(1, head(r1)) == 11)) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_p(11, tail(r1), lt_m, 12)))) {
            xa_be_x64_sp_cleanup_reg(tail(r1), reg, lt_m, cons(vec![3, nth(1, head(r1)), nth(2, head(r1)), reg], acc))
        } else if ((op == 1) &&
            (nth(2, ins) == reg) &&
            (!(head(tail(ins)) == reg)) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            pairp(r1) &&
            ((head(head(r1)) == 23) || (head(head(r1)) == 11)) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            ((head(head(r1)) == 11) || (!(nth(2, head(r1)) == head(tail(ins))))) &&
            pairp(tail(r1)) &&
            (head(tail(r1)) == vec![1, reg, head(tail(ins))]) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_p(head(tail(ins)), tail(tail(r1)), lt_m, 12)))) {
            xa_be_x64_sp_cleanup_reg(tail(tail(r1)), reg, lt_m, cons(vec![head(head(r1)), reg, nth(2, head(r1))], acc))
        } else {
            xa_be_x64_sp_cleanup_reg(r1, reg, lt_m, cons(ins, acc))
        }
    }
}

/// Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`.
// local
fn xa_be_x64_sp_find_free_cs(cands: Val, used_mask: Val) -> Val {
    if cands.is_none() {
        None
    } else if ((used_mask & al_wrap((1 << (head(cands) & 63)))) == 0) {
        head(cands)
    } else {
        xa_be_x64_sp_find_free_cs(tail(cands), used_mask)
    }
}

/// Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov).
// local
fn xa_be_x64_sp_used_cs_mask(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        if ((ins == vec![18, 5]) ||
            (ins == vec![19, 5]) ||
            (ins == vec![1, 5, 4]) ||
            (ins == vec![1, 4, 5]) ||
            (head(ins) == 20)) {
            xa_be_x64_sp_used_cs_mask(tail(xs), acc)
        } else {
            xa_be_x64_sp_used_cs_mask(tail(xs), (acc | xa_be_x64_crf_ins_cs_mask(ins)))
        }
    }
}

/// Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs).
// local
fn xa_be_x64_sp_saves_mask(saves: Val, acc: Val) -> Val {
    if saves.is_none() {
        acc
    } else {
        xa_be_x64_sp_saves_mask(tail(saves), (acc | al_wrap((1 << (tail(head(saves)) & 63)))))
    }
}

/// Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR.
// local
fn xa_be_x64_promote_one_spill(ir: Val) -> Val {
    let sp = xa_be_x64_fcs_split_pro(ir, None);
    if sp.is_none() {
        ir
    } else {
        let pro_rev = nth(0, sp);
        let saves = nth(1, sp);
        let body = nth(2, sp);
        let nhr_info = xa_be_x64_sp_pro_nhr_info(pro_rev, None, None);
        let ix = xa_be_x64_sp_index_ir(body, 0, HashMap::new(), None);
        if (nhr_info.is_none() ||
            (!(al_truthy(&(xa_be_x64_sp_all_framed_rets_p(body, tail(ix), None, None)))))) {
            ir
        } else {
            let used_cs = xa_be_x64_sp_used_cs_mask(body, xa_be_x64_sp_saves_mask(saves, 0));
            let free_r = xa_be_x64_sp_find_free_cs(vec![13, 12, 3, 14, 15], used_cs);
            if free_r.is_none() {
                ir
            } else {
                let scan = xa_be_x64_sp_scan_rbp(body, HashMap::new(), HashMap::new());
                if scan.is_none() {
                    ir
                } else {
                    let sm = xa_be_x64_fcs_save_maps(saves, HashMap::new(), HashMap::new());
                    let used_offs = xa_be_x64_sp_merge_keys(map_keys(tail(scan)), tail(sm));
                    let save_off = xa_be_x64_sp_free_save_slot(vec![-16, -24, -32, -40, -48], used_offs, al_wrap((-8 - tail(nhr_info))));
                    if save_off.is_none() {
                        ir
                    } else {
                        let hot_off = xa_be_x64_sp_pick_hot_slot(map_keys(tail(scan)), head(scan), tail(scan), head(ix), head(ix).len(), tail(ix), None, 0);
                        if hot_off.is_none() {
                            ir
                        } else {
                            let nsaves = cons(cons(save_off, free_r), saves);
                            let new_hdr = xa_be_x64_nhr_hdr_tag(xa_be_x64_sp_saves_to_named(nsaves, None));
                            let npro_rev = xa_be_x64_sp_patch_pro(pro_rev, new_hdr, save_off, free_r, None);
                            let nb0 = xa_be_x64_sp_rewrite_body(body, hot_off, free_r, save_off, None);
                            let nb1 = xa_be_x64_sp_cleanup_reg(nb0, free_r, xa_be_x64_pp_lbl_tails(nb0, HashMap::new()), None);
                            xa_rev_prepend(npro_rev, nb1)
                        }
                    }
                }
            }
        }
    }
}

/// Insert every key of list `ks` into map `m` with value `t`.
// local
fn xa_be_x64_sp_merge_keys(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_be_x64_sp_merge_keys(tail(ks), map_put(m, head(ks), true))
    }
}

/// Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`).
// local
fn xa_be_x64_sp_max_lbl(xs: Val, cur: Val) -> Val {
    if xs.is_none() {
        cur
    } else {
        let ins = head(xs);
        xa_be_x64_sp_max_lbl(tail(xs), if ((head(ins) == 0) && numberp(nth(1, ins)) && (nth(1, ins) > cur)) {
            nth(1, ins)
        } else {
            cur
        })
    }
}

/// True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
/// directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
// local
fn xa_be_x64_sp_trap_lbl_p(lbl: Val, lt_m: Val) -> Val {
    if al_truthy(&(xa_be_x64_noreturn_rt_p(lbl))) {
        true
    } else if (!lt_m.contains_key(lbl)) {
        None
    } else {
        let tail_2 = lt_m.get(lbl);
        if pairp(tail_2) {
            if ((head(head(tail_2)) == 7) || (head(head(tail_2)) == 9)) {
                xa_be_x64_noreturn_rt_p(nth(1, head(tail_2)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1.
// local
fn xa_be_x64_sp_single_cs_mask(cs_cnt: Val, rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let r = head(rs);
        xa_be_x64_sp_single_cs_mask(cs_cnt, tail(rs), if (cs_cnt.contains_key(r) && (cs_cnt.get(r) == 1)) {
            (acc | al_wrap((1 << (r & 63))))
        } else {
            acc
        })
    }
}

/// Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
/// ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
// local
fn xa_be_x64_sp_entry_tests(xs: Val, lt_m: Val, single_m: Val, seen_def: Val, src_of_cs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 0) {
            acc
        } else if ((op == 1) &&
            (!(head(tail(ins)) == nth(2, ins))) &&
            (!((single_m & al_wrap((1 << (head(tail(ins)) & 63)))) == 0))) {
            let cs = head(tail(ins));
            let src = nth(2, ins);
            let cb = al_wrap((1 << (cs & 63)));
            let sm1 = map_put(xa_be_x64_sp_drop_src_map(map_keys(src_of_cs), cb, src_of_cs), src, cs);
            xa_be_x64_sp_entry_tests(r1, lt_m, single_m, (seen_def | cb), sm1, acc)
        } else if ((op == 13) &&
            numberp(nth(2, ins)) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            (head(tail(head(r1))) == "ne") &&
            al_truthy(&(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m)))) {
            let r = head(tail(ins));
            let k = nth(2, ins);
            let cs = (if (!((seen_def & al_wrap((1 << (r & 63)))) == 0)) { r } else { (if src_of_cs.contains_key(r) { src_of_cs.get(r) } else { -1 }) });
            xa_be_x64_sp_entry_tests(tail(r1), lt_m, single_m, seen_def, src_of_cs, if (cs >= 0) {
                map_put(acc, cs, ((if acc.contains_key(cs) { acc.get(cs) } else { 0 }) | k))
            } else {
                acc
            })
        } else if ((op == 7) || (op == 8) || (op == 9) || (op == 21) || (op == 59) || (op == 60)) {
            acc
        } else if (((op == 5) || (op == 6)) && (!(al_truthy(&(xa_be_x64_sp_trap_lbl_p(nth(2, ins), lt_m)))))) {
            acc
        } else {
            let dm = xa_be_x64_ext_def_mask(ins);
            xa_be_x64_sp_entry_tests(r1, lt_m, single_m, (seen_def | (dm & single_m)), xa_be_x64_sp_drop_src_map(map_keys(src_of_cs), dm, src_of_cs), acc)
        }
    }
}

/// Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`.
// local
fn xa_be_x64_sp_drop_src_map(ks: Val, dm: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        xa_be_x64_sp_drop_src_map(tail(ks), dm, (if ((dm & al_wrap((1 << (k & 63)))) == 0) { m } else { map_del(m, k) }))
    }
}

/// Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`.
// local
fn xa_be_x64_sp_drop_dom_tests(xs: Val, lt_m: Val, proven: Val, seen_lbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 0) {
            xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, true, cons(ins, acc))
        } else if (al_truthy(&(seen_lbl)) &&
            (op == 13) &&
            proven.contains_key(head(tail(ins))) &&
            numberp(nth(2, ins)) &&
            ((proven.get(head(tail(ins))) & nth(2, ins)) == nth(2, ins)) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            (head(tail(head(r1))) == "ne") &&
            al_truthy(&(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m))) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))) {
            xa_be_x64_sp_drop_dom_tests(tail(r1), lt_m, proven, seen_lbl, acc)
        } else {
            xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, seen_lbl, cons(ins, acc))
        }
    }
}

/// Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block.
// local
fn xa_be_x64_drop_entry_dom_tests(ir: Val) -> Val {
    let sp = xa_be_x64_fcs_split_pro(ir, None);
    if sp.is_none() {
        ir
    } else {
        let body = nth(2, sp);
        let sm = xa_be_x64_fcs_save_maps(nth(1, sp), HashMap::new(), HashMap::new());
        let ix = xa_be_x64_sp_index_ir(body, 0, HashMap::new(), None);
        let cd = xa_be_x64_sp_cs_defs(head(ix), 0, head(ix).len(), tail(sm), HashMap::new(), HashMap::new());
        let single_m = xa_be_x64_sp_single_cs_mask(head(cd), vec![3, 12, 13, 14, 15], 0);
        let lt_m = xa_be_x64_pp_lbl_tails(body, HashMap::new());
        let proven = xa_be_x64_sp_entry_tests(body, lt_m, single_m, 0, HashMap::new(), HashMap::new());
        if (proven.len() == 0) {
            ir
        } else {
            xa_rev_prepend(nth(0, sp), xa_be_x64_sp_drop_dom_tests(body, lt_m, proven, None, None))
        }
    }
}

/// True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading).
// local
fn xa_be_x64_sp_lbl_ahead_p(lbl: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 0) && (nth(1, head(xs)) == lbl)) {
        true
    } else {
        xa_be_x64_sp_lbl_ahead_p(lbl, tail(xs))
    }
}

/// Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die.
// local
fn xa_be_x64_sp_thread_diamond(xs: Val, lt_m: Val, next_lbl: Val, ins_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) && ins_m.contains_key(nth(1, ins))) {
            let nlbl = ins_m.get(nth(1, ins));
            let i1 = head(r1);
            let i2 = head(tail(r1));
            let i3 = head(tail(tail(r1)));
            let i4 = head(tail(tail(tail(r1))));
            let i5 = head(tail(tail(tail(tail(r1)))));
            let i6 = head(tail(tail(tail(tail(tail(r1))))));
            let tail_2 = tail(tail(tail(tail(tail(tail(r1))))));
            xa_be_x64_sp_thread_diamond(tail_2, lt_m, next_lbl, map_del(ins_m, nth(1, ins)), cons(vec![0, nlbl], cons(i6, cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, cons(ins, acc)))))))))
        } else if ((op == 1) &&
            pairp(r1) &&
            (head(head(r1)) == 24) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 31) &&
            (head(tail(head(tail(r1)))) == head(tail(ins))) &&
            pairp(tail(tail(r1))) &&
            (head(head(tail(tail(r1)))) == 3) &&
            (nth(1, head(tail(tail(r1)))) == 5) &&
            (nth(3, head(tail(tail(r1)))) == nth(2, head(r1))) &&
            pairp(tail(tail(tail(r1)))) &&
            (head(head(tail(tail(tail(r1))))) == 10) &&
            (head(tail(head(tail(tail(tail(r1)))))) == head(tail(ins))) &&
            pairp(tail(tail(tail(tail(r1))))) &&
            ((head(head(tail(tail(tail(tail(r1)))))) == 5) || (head(head(tail(tail(tail(tail(r1)))))) == 6)) &&
            (head(tail(head(tail(tail(tail(tail(r1))))))) == "l")) {
            let a = nth(2, ins);
            let b = nth(2, head(r1));
            let m = nth(2, head(tail(r1)));
            let off = nth(2, head(tail(tail(r1))));
            let k = nth(2, head(tail(tail(tail(r1)))));
            let jcc = head(tail(tail(tail(tail(r1)))));
            let ljoin = nth(2, jcc);
            let jt = if ((!(a == b)) &&
                    (!(a == head(tail(ins)))) &&
                    (!(b == head(tail(ins)))) &&
                    (!(a == 5)) &&
                    (!(b == 5)) &&
                    (!ins_m.contains_key(ljoin)) &&
                    lt_m.contains_key(ljoin) &&
                    al_truthy(&(xa_be_x64_sp_lbl_ahead_p(ljoin, tail(tail(tail(tail(tail(r1))))))))) {
                lt_m.get(ljoin)
            } else {
                None
            };
            if (pairp(jt) &&
                pairp(tail(jt)) &&
                pairp(tail(tail(jt))) &&
                pairp(tail(tail(tail(jt)))) &&
                pairp(tail(tail(tail(tail(jt))))) &&
                pairp(tail(tail(tail(tail(tail(jt)))))) &&
                al_truthy(&({
                    let t1 = head(jt);
                    let t2 = head(tail(jt));
                    let t3 = head(tail(tail(jt)));
                    let t4 = head(tail(tail(tail(jt))));
                    let t5 = head(tail(tail(tail(tail(jt)))));
                    let t6 = head(tail(tail(tail(tail(tail(jt))))));
                    let after = tail(tail(tail(tail(tail(tail(jt))))));
                    if (head(t1) == 1) {
                        if (nth(2, t1) == a) {
                            if (head(t2) == 2) {
                                if (nth(2, t2) == 5) {
                                    if (nth(3, t2) == off) {
                                        if (!(head(tail(t2)) == head(tail(t1)))) {
                                            if (head(t3) == 24) {
                                                if (head(tail(t3)) == head(tail(t1))) {
                                                    if (nth(2, t3) == head(tail(t2))) {
                                                        if (head(t4) == 31) {
                                                            if (head(tail(t4)) == head(tail(t1))) {
                                                                if (nth(2, t4) == m) {
                                                                    if (head(t5) == 10) {
                                                                        if (head(tail(t5)) == head(tail(t1))) {
                                                                            if (nth(2, t5) == k) {
                                                                                if ((head(t6) == 5) || (head(t6) == 6)) {
                                                                                    if (head(tail(t6)) == "ge") {
                                                                                        if al_truthy(&(xa_be_x64_pp_overwrites_soon_p(head(tail(t1)), after, lt_m, 16))) {
                                                                                            if al_truthy(&(xa_be_x64_pp_overwrites_soon_p(head(tail(t2)), after, lt_m, 16))) {
                                                                                                xa_be_x64_pp_flags_dead_p(after, 16)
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
                let nlbl = next_lbl;
                xa_be_x64_sp_thread_diamond(tail(tail(tail(tail(tail(r1))))), lt_m, al_wrap((next_lbl + 1)), map_put(ins_m, ljoin, nlbl), cons(
                    vec![5, "l", nlbl],
                    cons(
                        head(tail(tail(tail(r1)))),
                        cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc))))
                    )
                ))
            } else {
                xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, cons(ins, acc))
            }
        } else {
            xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, cons(ins, acc))
        }
    }
}

/// Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
/// Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
// local
fn xa_be_x64_sp_reg_dead_bfs(v: Val, n: Val, lbl_m: Val, r: Val, save_off_m: Val, work: Val, vis: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let i = head(work);
        let rest = tail(work);
        if ((i < 0) || (i >= n) || vis.contains_key(i)) {
            xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis)
        } else {
            let vis1 = map_put(vis, i, true);
            let ins = al_vec_ref(v, i);
            let op = head(ins);
            if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
                None
            } else if (op == 21) {
                if ((r == 10) || (r == 11)) {
                    xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
                } else {
                    None
                }
            } else if (((op == 7) || (op == 8) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            } else if ((op == 7) || (op == 8)) {
                let tgt = (if lbl_m.contains_key(nth(1, ins)) { lbl_m.get(nth(1, ins)) } else { -1 });
                if (tgt < 0) {
                    None
                } else {
                    xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(tgt, rest), vis1)
                }
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                    xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
                } else if lbl_m.contains_key(tgt) {
                    xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(lbl_m.get(tgt), cons(al_wrap((i + 1)), rest)), vis1)
                } else {
                    None
                }
            } else if (op == 9) {
                if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
                    xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
                } else {
                    None
                }
            } else if (((op == 1) ||
                    (op == 2) ||
                    (op == 14) ||
                    (op == 38) ||
                    (op == 135) ||
                    (op == 143) ||
                    (op == 245) ||
                    (op == 261)) &&
                (head(tail(ins)) == r) &&
                (!(nth(2, ins) == r))) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            } else if (((op == 40) ||
                    (op == 42) ||
                    (op == 44) ||
                    (op == 120) ||
                    (op == 148) ||
                    (op == 187) ||
                    (op == 246) ||
                    (op == 247)) &&
                (head(tail(ins)) == r) &&
                (!(nth(2, ins) == r)) &&
                (!(nth(3, ins) == r))) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            } else if ((op == 4) && (head(tail(ins)) == r)) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            } else if (((op == 27) || (op == 163)) && (head(tail(ins)) == r) && (nth(2, ins) == r)) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            } else if ((ins == vec![1, 4, 5]) || (ins == vec![19, 5])) {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
            } else if (!((xa_be_x64_crf_ins_cs_mask(ins) & al_wrap((1 << (r & 63)))) == 0)) {
                None
            } else {
                xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
            }
        }
    }
}

/// Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
/// Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
// local
fn xa_be_x64_sp_post_polish(v: Val, i: Val, n: Val, lbl_m: Val, lt_m: Val, bad_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if ((op == 148) &&
            (nth(4, ins) == 0) &&
            (al_wrap((i + 5)) < n) &&
            al_truthy(&({
                let r = head(tail(ins));
                let b = nth(2, ins);
                let x = nth(3, ins);
                let d1 = nth(5, ins);
                let st1 = al_vec_ref(v, al_wrap((i + 1)));
                let addi = al_vec_ref(v, al_wrap((i + 2)));
                let zro = al_vec_ref(v, al_wrap((i + 3)));
                let lea2 = al_vec_ref(v, al_wrap((i + 4)));
                let st2 = al_vec_ref(v, al_wrap((i + 5)));
                if (head(st1) == 142) {
                    if (nth(1, st1) == r) {
                        if (nth(2, st1) == 0) {
                            if (head(addi) == 11) {
                                if (head(tail(addi)) == x) {
                                    if (head(zro) == 163) {
                                        if (head(tail(zro)) == nth(2, zro)) {
                                            if (!(head(tail(zro)) == r)) {
                                                if (head(lea2) == 148) {
                                                    if (head(tail(lea2)) == r) {
                                                        if (nth(4, lea2) == 0) {
                                                            if (nth(5, lea2) == 0) {
                                                                if (((nth(2, lea2) == x) && (nth(3, lea2) == b)) || ((nth(2, lea2) == b) && (nth(3, lea2) == x))) {
                                                                    if (head(st2) == 136) {
                                                                        if (nth(1, st2) == r) {
                                                                            if (nth(2, st2) == 0) {
                                                                                if (nth(3, st2) == head(tail(zro))) {
                                                                                    if (!(r == b)) {
                                                                                        if (!(r == x)) {
                                                                                            if ((x == 3) || (x == 12) || (x == 13) || (x == 14) || (x == 15)) {
                                                                                                if al_truthy(&(xa_be_x64_i32_fits((nth(2, addi) - d1)))) {
                                                                                                    if al_truthy(&(xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, x, None, vec![al_wrap((i + 6))], HashMap::new()))) {
                                                                                                        {
                                                                                                            let tl = xa_be_x64_sp_vec_tail(v, al_wrap((i + 6)), n, None);
                                                                                                            if al_truthy(&((if (nth(2, addi) == d1) { true } else { xa_be_x64_pp_overwrites_soon_p(r, tl, lt_m, 32) }))) {
                                                                                                                xa_be_x64_pp_flags_dead_p(tl, 16)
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
            let r = head(tail(ins));
            let d1 = nth(5, ins);
            let st1 = al_vec_ref(v, al_wrap((i + 1)));
            let d2 = nth(2, al_vec_ref(v, al_wrap((i + 2))));
            let zro = al_vec_ref(v, al_wrap((i + 3)));
            xa_be_x64_sp_post_polish(v, al_wrap((i + 6)), n, lbl_m, lt_m, bad_m, cons(vec![136, r, (d2 - d1), head(tail(zro))], cons(zro, cons(st1, cons(ins, acc)))))
        } else if ((!bad_m.is_none()) &&
            (op == 2) &&
            (nth(2, ins) == 5) &&
            (al_wrap((i + 5)) < n) &&
            al_truthy(&({
                let d = head(tail(ins));
                let off = nth(3, ins);
                let i1 = al_vec_ref(v, al_wrap((i + 1)));
                let i2 = al_vec_ref(v, al_wrap((i + 2)));
                let i3 = al_vec_ref(v, al_wrap((i + 3)));
                let i4 = al_vec_ref(v, al_wrap((i + 4)));
                let i5 = al_vec_ref(v, al_wrap((i + 5)));
                if (!bad_m.contains_key(off)) {
                    if (!(d == 11)) {
                        if (!(d == 4)) {
                            if (!(d == 5)) {
                                if (head(i1) == 31) {
                                    if (head(tail(i1)) == d) {
                                        if (head(i2) == 2) {
                                            if (nth(2, i2) == 5) {
                                                if (!(head(tail(i2)) == d)) {
                                                    if (!(head(tail(i2)) == 11)) {
                                                        if (head(i3) == 148) {
                                                            if (head(tail(i3)) == 11) {
                                                                if (nth(3, i3) == d) {
                                                                    if (!(nth(2, i3) == d)) {
                                                                        if (!(nth(2, i3) == 4)) {
                                                                            if (!(nth(2, i3) == 5)) {
                                                                                if (!(nth(2, i3) == 11)) {
                                                                                    if (head(i4) == 144) {
                                                                                        if (nth(1, i4) == 11) {
                                                                                            if (nth(3, i4) == head(tail(i2))) {
                                                                                                if (i5 == ins) {
                                                                                                    xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 6)), n, None), 16)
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
            let i1 = al_vec_ref(v, al_wrap((i + 1)));
            let i2 = al_vec_ref(v, al_wrap((i + 2)));
            let i3 = al_vec_ref(v, al_wrap((i + 3)));
            let i4 = al_vec_ref(v, al_wrap((i + 4)));
            xa_be_x64_sp_post_polish(v, al_wrap((i + 6)), n, lbl_m, lt_m, bad_m, cons(
                i4,
                cons(
                    vec![148, 11, nth(2, i3), 11, nth(4, i3), nth(5, i3)],
                    cons(i2, cons(vec![31, 11, nth(2, i1)], cons(vec![1, 11, d], cons(ins, acc))))
                )
            ))
        } else if ((op == 11) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            (!((xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m)).is_none()))) {
            let m = xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m);
            xa_be_x64_sp_post_polish(v, tail(m), n, lbl_m, lt_m, bad_m, append(head(m), acc))
        } else {
            xa_be_x64_sp_post_polish(v, al_wrap((i + 1)), n, lbl_m, lt_m, bad_m, cons(ins, acc))
        }
    }
}

/// Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp).
// local
fn xa_be_x64_sp_try_add_lea_fold(v: Val, i: Val, n: Val, lt_m: Val) -> Val {
    let ins = al_vec_ref(v, i);
    let r = head(tail(ins));
    let imm1 = nth(2, ins);
    if (!(al_truthy(&(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 1)), n, None), 16))))) {
        None
    } else {
        xa_be_x64_sp_scan_add_lea(v, al_wrap((i + 1)), n, r, imm1, lt_m, 5, None)
    }
}

/// Helper walk for `xa-be-x64-sp-try-add-lea-fold`.
// local
fn xa_be_x64_sp_scan_add_lea(v: Val, j: Val, n: Val, r: Val, imm1: Val, lt_m: Val, fuel: i64, acc: Val) -> Val {
    if ((j >= n) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(v, j);
        let op = head(ins);
        if ((op == 148) &&
            (head(tail(ins)) == r) &&
            (nth(4, ins) == 0) &&
            (((nth(3, ins) == r) && (!(nth(2, ins) == r))) || ((nth(2, ins) == r) && (!(nth(3, ins) == r)))) &&
            al_truthy(&({
                let b = (if (nth(3, ins) == r) { nth(2, ins) } else { nth(3, ins) });
                let d2 = (imm1 + nth(5, ins));
                (if al_truthy(&(xa_be_x64_i32_fits(d2))) { (!((b == 5) && (d2 < 0))) } else { None })
            }))) {
            let b = (if (nth(3, ins) == r) { nth(2, ins) } else { nth(3, ins) });
            cons(cons(vec![148, r, b, r, 0, (imm1 + nth(5, ins))], acc), al_wrap((j + 1)))
        } else if (((op == 4) || (op == 10) || (op == 11) || (op == 12)) && (!(head(tail(ins)) == r))) {
            xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else if ((op == 22) && (!(head(tail(ins)) == r)) && (!(nth(2, ins) == r))) {
            xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else if (((op == 5) || (op == 6)) && al_truthy(&(xa_be_x64_sp_trap_lbl_p(nth(2, ins), lt_m)))) {
            xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
/// entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
/// Fails closed if `ir` contains any indirect register jump (`op 60`).
pub fn xa_be_x64_framed_raw_opt(ir: Val, allow_p: Val) -> Val {
    if (ir.is_none() || (!al_truthy(&(allow_p))) || al_truthy(&(xa_be_x64_ext_has_indirect_p(ir)))) {
        ir
    } else {
        let ir1 = xa_be_x64_remat_add_spills(ir);
        let ir2 = xa_be_x64_promote_one_spill(ir1);
        let ir3 = xa_be_x64_drop_entry_dom_tests(ir2);
        let lt = xa_be_x64_pp_lbl_tails(ir3, HashMap::new());
        let mx = al_wrap((xa_be_x64_sp_max_lbl(ir3, 100000) + 1));
        let ir4 = xa_be_x64_sp_thread_diamond(ir3, lt, mx, HashMap::new(), None);
        let sp4 = xa_be_x64_fcs_split_pro(ir4, None);
        let sc4 = if sp4.is_none() {
            None
        } else {
            xa_be_x64_sp_scan_rbp(nth(2, sp4), HashMap::new(), HashMap::new())
        };
        let bad4 = (if sc4.is_none() { None } else { head(sc4) });
        let ix = xa_be_x64_sp_index_ir(ir4, 0, HashMap::new(), None);
        let lt4 = xa_be_x64_pp_lbl_tails(ir4, HashMap::new());
        xa_be_x64_sp_post_polish(head(ix), 0, head(ix).len(), tail(ix), lt4, bad4, None)
    }
}

/// Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die.
pub fn xa_be_x64_lv_fold_add_sib(d: Val, s: Val, o0: Val, l0: Val) -> Val {
    if ((d == 4) || (d == 5) || (s == 4) || (s == 5) || (!((l0 & 65536) == 0))) {
        None
    } else {
        let op0 = head(o0);
        let d_dead = ((l0 & al_wrap((1 << (d & 63)))) == 0);
        if (((op0 == 11) || (op0 == 12)) &&
            (nth(1, o0) == d) &&
            al_truthy(&({
                let dp = (if (op0 == 11) { nth(2, o0) } else { al_wrap((0 - nth(2, o0))) });
                xa_be_x64_i32_fits(dp)
            }))) {
            vec![148, d, d, s, 0, (if (op0 == 11) { nth(2, o0) } else { al_wrap((0 - nth(2, o0))) })]
        } else if ((op0 == 14) &&
            (nth(2, o0) == d) &&
            ((nth(1, o0) == d) || al_truthy(&(d_dead))) &&
            (!(nth(1, o0) == 4)) &&
            (!(nth(1, o0) == 5)) &&
            al_truthy(&(xa_be_x64_i32_fits(nth(3, o0))))) {
            vec![148, nth(1, o0), d, s, 0, nth(3, o0)]
        } else if (((op0 == 2) || (op0 == 38)) &&
            (nth(2, o0) == d) &&
            ((nth(1, o0) == d) || al_truthy(&(d_dead))) &&
            al_truthy(&(xa_be_x64_i32_fits(nth(3, o0))))) {
            let nop = (if (op0 == 2) { 187 } else { 40 });
            let dp = nth(3, o0);
            if (dp == 0) {
                vec![nop, nth(1, o0), d, s]
            } else {
                vec![nop, nth(1, o0), d, s, dp]
            }
        } else if (((op0 == 3) || (op0 == 39)) &&
            (nth(1, o0) == d) &&
            al_truthy(&(d_dead)) &&
            (!(nth(3, o0) == d)) &&
            al_truthy(&(xa_be_x64_i32_fits(nth(2, o0))))) {
            let nop = (if (op0 == 3) { 188 } else { 41 });
            let dp = nth(2, o0);
            if (dp == 0) {
                vec![nop, d, s, nth(3, o0)]
            } else {
                vec![nop, d, s, nth(3, o0), dp]
            }
        } else {
            None
        }
    }
}

/// Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op.
pub fn xa_be_x64_lv_fold_shl_add(a: Val, k: Val, o0: Val, l0: Val) -> Val {
    if ((!numberp(k)) || (k < 1) || (k > 3) || (a == 4) || (a == 5) || (!((l0 & 65536) == 0))) {
        None
    } else {
        let op0 = head(o0);
        let ad = ((l0 & al_wrap((1 << (a & 63)))) == 0);
        if (op0 == 23) {
            let d = nth(1, o0);
            let b = nth(2, o0);
            if ((d == 4) || (d == 5) || (b == 4) || (b == 5) || (d == b)) {
                None
            } else if (d == a) {
                vec![148, a, b, a, k, 0]
            } else if ((b == a) && al_truthy(&(ad))) {
                vec![148, d, d, a, k, 0]
            } else {
                None
            }
        } else if ((op0 == 148) && (nth(4, o0) == 0) && ((nth(1, o0) == a) || al_truthy(&(ad)))) {
            let b = nth(2, o0);
            let ix = nth(3, o0);
            let other = (if ((ix == a) && (!(b == a))) { b } else { (if ((b == a) && (!(ix == a))) { ix } else { -1 }) });
            if ((other < 0) || (other == 5)) {
                None
            } else {
                vec![148, nth(1, o0), other, a, k, nth(5, o0)]
            }
        } else if ((k == 3) && (op0 == 187) && ((nth(1, o0) == a) || al_truthy(&(ad)))) {
            let b = nth(2, o0);
            let ix = nth(3, o0);
            let dp = xa_idx_disp(o0);
            let other = (if ((ix == a) && (!(b == a))) { b } else { (if ((b == a) && (!(ix == a))) { ix } else { -1 }) });
            if ((other < 0) || (other == 5)) {
                None
            } else if (dp == 0) {
                vec![44, nth(1, o0), other, a]
            } else {
                vec![44, nth(1, o0), other, a, dp]
            }
        } else if ((k == 3) && (op0 == 188) && al_truthy(&(ad)) && (!(nth(3, o0) == a))) {
            let b = nth(1, o0);
            let ix = nth(2, o0);
            let dp = xa_idx_disp(o0);
            let other = (if ((ix == a) && (!(b == a))) { b } else { (if ((b == a) && (!(ix == a))) { ix } else { -1 }) });
            if ((other < 0) || (other == 5)) {
                None
            } else if (dp == 0) {
                vec![45, other, a, nth(3, o0)]
            } else {
                vec![45, other, a, nth(3, o0), dp]
            }
        } else {
            None
        }
    }
}

/// Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store.
pub fn xa_be_x64_lv_fold_leasib(ins: Val, o0: Val, l0: Val) -> Val {
    let d = nth(1, ins);
    let b = nth(2, ins);
    let ix = nth(3, ins);
    let sc = nth(4, ins);
    let dp1 = nth(5, ins);
    let op0 = head(o0);
    let d_dead = ((l0 & al_wrap((1 << (d & 63)))) == 0);
    if ((b == 5) || (ix == 4) || (ix == 5)) {
        None
    } else if (((op0 == 11) || (op0 == 12)) && (nth(1, o0) == d) && ((l0 & 65536) == 0)) {
        let sum_2 = (dp1 + (if (op0 == 11) { nth(2, o0) } else { al_wrap((0 - nth(2, o0))) }));
        if al_truthy(&(xa_be_x64_i32_fits(sum_2))) {
            vec![148, d, b, ix, sc, sum_2]
        } else {
            None
        }
    } else if ((op0 == 14) &&
        (nth(2, o0) == d) &&
        ((nth(1, o0) == d) || al_truthy(&(d_dead))) &&
        (!(nth(1, o0) == 4)) &&
        (!(nth(1, o0) == 5)) &&
        al_truthy(&(xa_be_x64_i32_fits((dp1 + nth(3, o0)))))) {
        vec![148, nth(1, o0), b, ix, sc, (dp1 + nth(3, o0))]
    } else if (((op0 == 2) || (op0 == 38) || (op0 == 135) || (op0 == 245) || (op0 == 261)) &&
        (nth(2, o0) == d) &&
        ((nth(1, o0) == d) || al_truthy(&(d_dead))) &&
        al_truthy(&(xa_be_x64_i32_fits((dp1 + nth(3, o0)))))) {
        let sum_2 = (dp1 + nth(3, o0));
        let nop = (if ((op0 == 2) && (sc == 3)) { 44 } else { (if ((op0 == 2) && (sc == 0)) { 187 } else { (if ((op0 == 38) && (sc == 0)) { 40 } else { (if ((op0 == 245) && (sc == 0)) { 246 } else { (if ((op0 == 135) && (sc == 2)) { 42 } else { (if ((op0 == 135) && (sc == 0)) { 247 } else { (if ((op0 == 261) && (sc == 2)) { 120 } else { 0 }) }) }) }) }) }) });
        if (nop == 0) {
            None
        } else if (sum_2 == 0) {
            vec![nop, nth(1, o0), b, ix]
        } else {
            vec![nop, nth(1, o0), b, ix, sum_2]
        }
    } else if (((op0 == 3) || (op0 == 39) || (op0 == 136)) &&
        (nth(1, o0) == d) &&
        al_truthy(&(d_dead)) &&
        (!(nth(3, o0) == d)) &&
        al_truthy(&(xa_be_x64_i32_fits((dp1 + nth(2, o0)))))) {
        let sum_2 = (dp1 + nth(2, o0));
        let nop = (if ((op0 == 3) && (sc == 3)) { 45 } else { (if ((op0 == 3) && (sc == 0)) { 188 } else { (if ((op0 == 39) && (sc == 0)) { 41 } else { (if ((op0 == 136) && (sc == 2)) { 43 } else { (if ((op0 == 136) && (sc == 0)) { 248 } else { 0 }) }) }) }) });
        if (nop == 0) {
            None
        } else if (sum_2 == 0) {
            vec![nop, b, ix, nth(3, o0)]
        } else {
            vec![nop, b, ix, nth(3, o0), sum_2]
        }
    } else {
        None
    }
}

/// Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision.
// local
fn xa_be_x64_lv_shl_cmp_jccs(r: Val, xs: Val, ls: Val, lbl_to_bid: Val, live_in_m: Val, jn: Val, acc: Val) -> Val {
    if ((jn > 0) &&
        pairp(xs) &&
        al_truthy(&({
            let x = head(xs);
            if ((head(x) == 5) || (head(x) == 6)) {
                if al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, x)))) {
                    {
                        let tin = xa_be_x64_lv_tgt_in(nth(2, x), lbl_to_bid, live_in_m);
                        ((tin >= 0) && ((tin & al_wrap((1 << (r & 63)))) == 0))
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        xa_be_x64_lv_shl_cmp_jccs(r, tail(xs), tail(ls), lbl_to_bid, live_in_m, al_wrap((jn - 1)), cons(head(xs), acc))
    } else {
        vec![acc, xs, ls]
    }
}

/// Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
/// every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
pub fn xa_be_x64_lv_shl_cmp_chain(r: Val, k: Val, mask: Val, xs: Val, ls: Val, lbl_to_bid: Val, live_in_m: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        if ((head(x) == 10) &&
            (nth(1, x) == r) &&
            al_truthy(&({
                let imm = nth(2, x);
                (numberp(imm) && ((imm >= 0) && ((imm & mask) == 0)))
            }))) {
            let ncmp = vec![10, r, (nth(2, x) >> (k & 63))];
            if ((lx & al_wrap((1 << (r & 63)))) == 0) {
                if (tail(xs).is_none() ||
                    (!((head(head(tail(xs))) == 5) || (head(head(tail(xs))) == 6))) ||
                    al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, head(tail(xs))))))) {
                    vec![cons(ncmp, acc), lx, tail(xs), tail(ls)]
                } else {
                    None
                }
            } else {
                let jr = xa_be_x64_lv_shl_cmp_jccs(r, tail(xs), tail(ls), lbl_to_bid, live_in_m, 2, cons(ncmp, acc));
                if al_eq(nth(1, jr), tail(xs)) {
                    None
                } else {
                    xa_be_x64_lv_shl_cmp_chain(r, k, mask, nth(1, jr), nth(2, jr), lbl_to_bid, live_in_m, al_wrap((n - 1)), nth(0, jr))
                }
            }
        } else {
            None
        }
    }
}

/// Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed.
// local
fn xa_be_x64_cc_stub_w(ins: Val) -> Val {
    let op = head(ins);
    match op {
        10 | 22 | 28 | 263 => {
            0
        }
        1 | 4 | 11 | 12 | 14 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 141 | 148 | 163 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        140 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        _ => {
            -1
        }
    }
}

/// Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`.
// local
fn xa_be_x64_cc_bridge(xs: Val, lim: Val, wmask: Val) -> Val {
    if (xs.is_none() || (lim < 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(head(tail(ins))))) {
                cons(head(tail(ins)), wmask)
            } else {
                None
            }
        } else if (lim == 0) {
            None
        } else {
            let w = xa_be_x64_cc_stub_w(ins);
            if (w < 0) {
                None
            } else {
                xa_be_x64_cc_bridge(tail(xs), al_wrap((lim - 1)), (wmask | w))
            }
        }
    }
}

/// Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`.
// local
fn xa_be_x64_cc_stub_end(xs: Val, lim: Val, wmask: Val) -> Val {
    if (xs.is_none() || (lim <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) {
            cons(nth(2, ins), wmask)
        } else if ((op == 7) && al_truthy(&(xa_be_x64_peep_local_lbl_p(head(tail(ins)))))) {
            cons(head(tail(ins)), wmask)
        } else {
            let w = xa_be_x64_cc_stub_w(ins);
            if (w < 0) {
                None
            } else {
                xa_be_x64_cc_stub_end(tail(xs), al_wrap((lim - 1)), (wmask | w))
            }
        }
    }
}

/// Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs.
// local
fn xa_be_x64_cc_scan(xs: Val, idx: Val, prev_nf: Val, pos_m: Val, nf_m: Val, jcnt_m: Val, bad_m: Val, br_m: Val, st_m: Val) -> Val {
    if xs.is_none() {
        vec![pos_m, nf_m, jcnt_m, bad_m, br_m, st_m]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 60) || (op == 46)) {
            None
        } else if (op == 0) {
            let lbl = head(tail(ins));
            let pm1 = map_put(pos_m, lbl, idx);
            let nf1 = (if al_truthy(&(prev_nf)) { map_put(nf_m, lbl, true) } else { nf_m });
            let st1 = if (al_truthy(&(prev_nf)) && al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl)))) {
                {
                    let se = xa_be_x64_cc_stub_end(r1, 8, 0);
                    if se.is_none() {
                        st_m
                    } else {
                        map_put(st_m, lbl, se)
                    }
                }
            } else {
                st_m
            };
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pm1, nf1, jcnt_m, bad_m, br_m, st1)
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            let jc1 = map_put(jcnt_m, tgt, al_wrap(((if jcnt_m.contains_key(tgt) { jcnt_m.get(tgt) } else { 0 }) + 1)));
            let br1 = if (al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) && (!br_m.contains_key(tgt))) {
                {
                    let b = xa_be_x64_cc_bridge(r1, 4, 0);
                    if b.is_none() {
                        br_m
                    } else {
                        map_put(br_m, tgt, b)
                    }
                }
            } else {
                br_m
            };
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jc1, bad_m, br1, st_m)
        } else if (op == 7) {
            let tgt = head(tail(ins));
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), true, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((if jcnt_m.contains_key(tgt) { jcnt_m.get(tgt) } else { 0 }) + 1))), bad_m, br_m, st_m)
        } else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), (op == 8), pos_m, nf_m, jcnt_m, map_put(bad_m, head(tail(ins)), true), br_m, st_m)
        } else if ((op == 15) || (op == 16)) {
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, map_put(bad_m, nth(2, ins), true), br_m, st_m)
        } else {
            xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), (op == 21), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m)
        }
    }
}

/// Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free.
// local
fn xa_be_x64_cc_fill(ks: Val, pos_m: Val, nf_m: Val, jcnt_m: Val, bad_m: Val, br_m: Val, st_m: Val, ref0: Val, pred_m: Val) -> Val {
    if ks.is_none() {
        pred_m
    } else {
        let lc = head(ks);
        let se = st_m.get(lc);
        let lr = head(se);
        let br = br_m.get(lc);
        if (nf_m.contains_key(lc) &&
            (jcnt_m.get(lc) == 1) &&
            (!bad_m.contains_key(lc)) &&
            (!ref0.contains_key(lc)) &&
            (!br.is_none()) &&
            (head(br) == lr) &&
            (jcnt_m.get(lr) == 1) &&
            (!bad_m.contains_key(lr)) &&
            (!ref0.contains_key(lr)) &&
            pos_m.contains_key(lr) &&
            pos_m.contains_key(lc) &&
            (pos_m.get(lr) < pos_m.get(lc))) {
            xa_be_x64_cc_fill(tail(ks), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, map_put(pred_m, lr, cons(sym("cold-clob"), (tail(se) | tail(br)))))
        } else {
            xa_be_x64_cc_fill(tail(ks), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, pred_m)
        }
    }
}

/// Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
/// `slot-m` and `copy-m` across unmodified registers.
pub fn xa_be_x64_peep_cold_clobs(xs: Val, ref0: Val, pred_m: Val) -> Val {
    let r0 = (if ref0.is_none() { HashMap::new() } else { ref0 });
    let pm = (if pred_m.is_none() { HashMap::new() } else { pred_m });
    let sc = xa_be_x64_cc_scan(xs, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    if (sc.is_none() || (sc[5].len() == 0)) {
        pm
    } else {
        xa_be_x64_cc_fill(map_keys(sc[5]), sc[0], sc[1], sc[2], sc[3], sc[4], sc[5], r0, pm)
    }
}

/// Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking).
// local
fn xa_be_x64_peep_cm_mask(mask: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_cm_mask(mask, tail(al), if (((mask & al_wrap((1 << (head(p) & 63)))) == 0) &&
                ((mask & al_wrap((1 << (tail(p) & 63)))) == 0)) {
            cons(p, acc)
        } else {
            acc
        })
    }
}

/// Filter `slot-m` dropping any entry cached in a GPR in `mask`.
// local
fn xa_be_x64_peep_sm_mask(mask: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        acc
    } else {
        let p = head(al);
        xa_be_x64_peep_sm_mask(mask, tail(al), (if ((mask & al_wrap((1 << (tail(p) & 63)))) == 0) { cons(p, acc) } else { acc }))
    }
}

/// Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`.
pub fn xa_be_x64_peep_kill_mask(mask: Val, cm: Val, sm: Val) -> Val {
    if (mask == 0) {
        cons(cm, sm)
    } else {
        cons(
            (if cm.is_none() { None } else { xa_be_x64_peep_cm_mask(mask, cm, None) }),
            (if sm.is_none() { None } else { xa_be_x64_peep_sm_mask(mask, sm, None) })
        )
    }
}

/// True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
/// immediately followed by `(75)` (`pause` unreachable trap tail).
pub fn xa_be_x64_trap_call_only_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 5) || (op == 6)) && (nth(2, ins) == "rt_prim_oob")) {
            None
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == "rt_prim_oob")) {
            None
        } else if ((op == 9) && (nth(1, ins) == "rt_prim_oob")) {
            if (pairp(r1) && (head(r1) == vec![75])) {
                xa_be_x64_trap_call_only_p(tail(r1))
            } else {
                None
            }
        } else {
            xa_be_x64_trap_call_only_p(r1)
        }
    }
}

/// Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`).
// local
fn xa_be_x64_trap_scan(xs: Val, mx: Val, framed: Val, prev: Val) -> Val {
    if xs.is_none() {
        cons(mx, framed)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let mx1 = (if ((op == 0) && numberp(nth(1, ins)) && (nth(1, ins) > mx)) { nth(1, ins) } else { mx });
        let fr1 = (if al_truthy(&(framed)) { framed } else { ((ins == vec![1, 5, 4]) && (prev == vec![18, 5])) });
        xa_be_x64_trap_scan(tail(xs), mx1, fr1, ins)
    }
}

/// Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched.
// local
fn xa_be_x64_trap_redir(xs: Val, stub_lbl: Val, hit: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), hit)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && (nth(2, ins) == "rt_prim_oob")) {
            xa_be_x64_trap_redir(tail(xs), stub_lbl, true, cons(vec![op, nth(1, ins), stub_lbl], acc))
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == "rt_prim_oob")) {
            xa_be_x64_trap_redir(tail(xs), stub_lbl, true, cons(vec![op, stub_lbl], acc))
        } else {
            xa_be_x64_trap_redir(tail(xs), stub_lbl, hit, cons(ins, acc))
        }
    }
}

/// Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
/// templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
pub fn xa_be_x64_peep_keep_call_trap(ir: Val, keep_call_trap_p: Val) -> Val {
    if (keep_call_trap_p.is_none() || al_truthy(&(xa_be_x64_trap_call_only_p(ir)))) {
        ir
    } else {
        let sc = xa_be_x64_trap_scan(ir, 10000, None, None);
        let stub_lbl = al_wrap((head(sc) + 1));
        let framed = tail(sc);
        let rd = xa_be_x64_trap_redir(ir, stub_lbl, None, None);
        let stub = if al_truthy(&(framed)) {
            vec![vec![0, stub_lbl], vec![9, "rt_prim_oob"], vec![75]]
        } else {
            vec![vec![0, stub_lbl], vec![18, 5], vec![1, 5, 4], vec![9, "rt_prim_oob"], vec![75]]
        };
        let out = (if al_truthy(&(tail(rd))) { xa_append_fast(head(rd), stub) } else { head(rd) });
        if al_truthy(&(xa_be_x64_trap_call_only_p(out))) {
            out
        } else {
            panic!("{}", "xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail");
        }
    }
}

/// Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`.
pub fn xa_be_x64_avx_v256_bin(op: Val, d: Val, s1: Val, s2: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("xor") {
        vec![113, d, s1, s2]
    } else if __xar_case_k == sym("add") {
        vec![172, d, s1, s2]
    } else if __xar_case_k == sym("sub") {
        vec![249, d, s1, s2]
    } else if __xar_case_k == sym("or") {
        vec![174, d, s1, s2]
    } else {
        vec![250, d, s1, s2]
    }
}

/// Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`.
pub fn xa_be_x64_avx_sc_bin(op: Val, d: Val, s: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("xor") {
        vec![27, d, s]
    } else if __xar_case_k == sym("add") {
        vec![23, d, s]
    } else if __xar_case_k == sym("sub") {
        vec![24, d, s]
    } else if __xar_case_k == sym("or") {
        vec![25, d, s]
    } else if __xar_case_k == sym("and") {
        vec![26, d, s]
    } else {
        vec![37, d, s]
    }
}

/// Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`).
pub fn xa_be_x64_avx_v256_bcast(y: Val, r: Val, acc: Val) -> Val {
    cons(vec![256, y, y], cons(vec![259, y, r], acc))
}

/// Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`.
pub fn xa_be_x64_avx_v256_bcast_imm(y: Val, k: Val, tmp: Val, acc: Val) -> Val {
    xa_be_x64_avx_v256_bcast(y, tmp, cons(vec![4, tmp, k], acc))
}

/// Insert integer `x` into ascending list `xs` (length <= 12).
// local
fn xa_be_x64_avx_ins_int(x: i64, xs: Val, rev_pfx: Val) -> Val {
    if (xs.is_none() || (x <= head(xs))) {
        xa_rev_prepend(rev_pfx, cons(x, xs))
    } else {
        xa_be_x64_avx_ins_int(x, tail(xs), cons(head(xs), rev_pfx))
    }
}

/// Sort a short integer list `xs` into ascending order.
// local
fn xa_be_x64_avx_sort_ints(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_x64_avx_sort_ints(tail(xs), xa_be_x64_avx_ins_int(head(xs), acc, None))
    }
}

/// True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`.
// local
fn xa_be_x64_avx_aff_eq_p(a: Val, b: Val) -> Val {
    (
        (nth(0, a) == nth(0, b)) &&
        (
            (nth(3, a) == nth(3, b)) &&
            (
                (xa_be_x64_avx_sort_ints(nth(1, a), None) == xa_be_x64_avx_sort_ints(nth(1, b), None)) &&
                (xa_be_x64_avx_sort_ints(nth(2, a), None) == xa_be_x64_avx_sort_ints(nth(2, b), None))
            )
        )
    )
}

/// Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`.
// local
fn xa_be_x64_avx_half_rs(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        cons(true, reverse(acc))
    } else if (tail(rs).is_none() || (!(head(rs) == head(tail(rs))))) {
        cons(None, None)
    } else {
        xa_be_x64_avx_half_rs(tail(tail(rs)), cons(head(rs), acc))
    }
}

/// Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even.
pub fn xa_be_x64_avx_aff_half(d: Val) -> Val {
    if (d.is_none() || (!((nth(0, d)).is_none())) || (!((nth(3, d) & 1) == 0))) {
        None
    } else {
        let hp = xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(nth(1, d), None), None);
        let hn = if al_truthy(&(head(hp))) {
            xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(nth(2, d), None), None)
        } else {
            cons(None, None)
        };
        if al_truthy(&(head(hn))) {
            let im = nth(3, d);
            let him = (if (im < 0) { al_wrap((0 - (al_wrap((0 - im)) >> 1))) } else { (im >> 1) });
            vec![None, tail(hp), tail(hn), him]
        } else {
            None
        }
    }
}

/// Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil.
pub fn xa_be_x64_avx_step2(o0: Val, o1: Val, o2: Val, o3: Val, d: Val) -> Val {
    let h = xa_be_x64_avx_aff_half(d);
    if h.is_none() {
        None
    } else {
        let c2 = xa_be_x64_avx_aff_comb(o0, h, 1);
        let c3 = xa_be_x64_avx_aff_comb(o1, h, 1);
        if ((!c2.is_none()) &&
            (!c3.is_none()) &&
            al_truthy(&(xa_be_x64_avx_aff_eq_p(c2, o2))) &&
            al_truthy(&(xa_be_x64_avx_aff_eq_p(c3, o3)))) {
            h
        } else {
            None
        }
    }
}

/// Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`.
pub fn xa_be_x64_avx_scale_y(y: Val, k: i64, acc: Val) -> Val {
    match k {
        2 => {
            cons(vec![172, y, y, y], acc)
        }
        3 => {
            cons(vec![172, y, y, 0], cons(vec![172, 0, y, y], acc))
        }
        4 => {
            cons(vec![172, y, y, y], cons(vec![172, y, y, y], acc))
        }
        _ => {
            acc
        }
    }
}

/// Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc.
// local
fn xa_be_x64_avx_fn_prescan(xs: Val, seen: Val, has_back: Val) -> Val {
    if xs.is_none() {
        has_back
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 60) || (op == 47)) {
            None
        } else if (op == 0) {
            let l = nth(1, ins);
            xa_be_x64_avx_fn_prescan(tail(xs), (if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) { map_put(seen, l, true) } else { seen }), has_back)
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            xa_be_x64_avx_fn_prescan(tail(xs), seen, if al_truthy(&(has_back)) {
                has_back
            } else {
                (if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) { seen.contains_key(tgt) } else { None })
            })
        } else if ((!(op == 7)) &&
            (!(op == 8)) &&
            (!(op == 9)) &&
            (!(op == 21)) &&
            (!(xa_be_x64_xs_class(op) == 0))) {
            None
        } else {
            xa_be_x64_avx_fn_prescan(tail(xs), seen, has_back)
        }
    }
}

/// True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`).
// local
fn xa_be_x64_avx_xmm_rep_p(rep: Val) -> Val {
    if rep.is_none() {
        None
    } else {
        let rk = xa_air_ra_rep_kind(rep);
        (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))
    }
}

/// True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register.
// local
fn xa_be_x64_avx_vrep_vec_xmm_p(v: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_be_x64_avx_xmm_rep_p(al_vec_ref(v, i)))) {
        true
    } else {
        xa_be_x64_avx_vrep_vec_xmm_p(v, al_wrap((i + 1)), n)
    }
}

/// True when any key in `ks` maps to an XMM/YMM rep in `m`.
// local
fn xa_be_x64_avx_vrep_map_xmm_p(m: Val, ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_avx_xmm_rep_p(m.get(head(ks))))) {
        true
    } else {
        xa_be_x64_avx_vrep_map_xmm_p(m, tail(ks))
    }
}

/// True when any return type in `rets` lives in an XMM/YMM register.
// local
fn xa_be_x64_avx_rets_xmm_p(rets: Val) -> Val {
    if rets.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_avx_xmm_rep_p(xa_air_ra_norm_rep(head(rets))))) {
        true
    } else {
        xa_be_x64_avx_rets_xmm_p(tail(rets))
    }
}

/// True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops.
// local
fn xa_be_x64_avx_fn_has_xmm_p(air_fn: Val, fr: Val) -> Val {
    let vm = (if fr.is_none() { None } else { xa_be_x64_fr_vrep_m(fr) });
    if (tail(xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), 0, 0)) > 0) {
        true
    } else {
        al_or(
            xa_be_x64_avx_rets_xmm_p(xa_air_fn_rets(air_fn)),
            || (if vm.is_none() { None } else { (if vecp(vm) { xa_be_x64_avx_vrep_vec_xmm_p(vm, 0, vm.len()) } else { xa_be_x64_avx_vrep_map_xmm_p(vm, map_keys(vm)) }) })
        )
    }
}

/// True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization.
pub fn xa_be_x64_avx_fn_ok_p(ir: Val, air_fn: Val, fr: Val, cmod: Val) -> Val {
    if (ir.is_none() ||
        air_fn.is_none() ||
        cmod.is_none() ||
        al_truthy(&(xa_cmod_sandbox_p(cmod))) ||
        al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) ||
        al_truthy(&(xa_be_x64_fr_has_simd(fr))) ||
        al_truthy(&(xa_be_x64_avx_fn_has_xmm_p(air_fn, fr))) ||
        al_truthy(&(xa_dws_ir_marked_p(ir)))) {
        None
    } else {
        let fname = xa_air_fn_name(air_fn);
        let attrs = xa_air_fn_attrs(air_fn);
        if ((stringp(fname) && (fname.len() >= 3) && al_truthy(&(string_eq_at(fname, 0, "rt_")))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "no-tc"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "isr"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "opt-size"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "no-loop-vec")))) {
            None
        } else {
            xa_be_x64_avx_fn_prescan(ir, HashMap::new(), None)
        }
    }
}

/// True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies).
// local
fn xa_be_x64_avx_body_uses_r_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 23 | 24 | 25 | 26 | 27 | 37 | 163 => {
            ((nth(1, ins) == r) || (nth(2, ins) == r))
        }
        4 | 11 | 12 | 31 | 32 | 33 | 34 | 35 | 61 | 62 | 183 => {
            (nth(1, ins) == r)
        }
        14 | 77 => {
            ((nth(1, ins) == r) || (nth(2, ins) == r))
        }
        148 => {
            ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
        }
        _ => {
            true
        }
    }
}

/// True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops).
// local
fn xa_be_x64_avx_list_uses_r_p(xs: Val, r: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_avx_body_uses_r_p(head(xs), r))) {
        true
    } else {
        xa_be_x64_avx_list_uses_r_p(tail(xs), r)
    }
}

/// Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
/// optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
/// Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
// local
fn xa_be_x64_avx_find_cnt_step(rev: Val, cnt: Val, inc_p: Val, fuel: i64, copy_r: Val, skipped: Val) -> Val {
    if (rev.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rev);
        let op = head(ins);
        if (al_truthy(&(inc_p)) &&
            (op == 11) &&
            (nth(1, ins) == cnt) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) > 0) &&
            (nth(2, ins) <= 131072)) {
            vec![nth(2, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        } else if (al_truthy(&(inc_p)) &&
            (op == 14) &&
            (nth(1, ins) == cnt) &&
            (nth(2, ins) == cnt) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) > 0) &&
            (nth(3, ins) <= 131072)) {
            vec![nth(3, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        } else if ((!al_truthy(&(inc_p))) &&
            (op == 12) &&
            (nth(1, ins) == cnt) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) > 0) &&
            (nth(2, ins) <= 131072)) {
            vec![nth(2, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        } else if ((!al_truthy(&(inc_p))) &&
            (op == 14) &&
            (nth(1, ins) == cnt) &&
            (nth(2, ins) == cnt) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) < 0) &&
            (nth(3, ins) >= -131072)) {
            vec![al_wrap((0 - nth(3, ins))), xa_rev_prepend(skipped, tail(rev)), copy_r]
        } else if ((copy_r < 0) &&
            (op == 1) &&
            (nth(2, ins) == cnt) &&
            (!(nth(1, ins) == cnt)) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (!(al_truthy(&(xa_be_x64_avx_list_uses_r_p(skipped, nth(1, ins))))))) {
            xa_be_x64_avx_find_cnt_step(tail(rev), cnt, inc_p, al_wrap((fuel - 1)), nth(1, ins), skipped)
        } else if al_truthy(&(xa_be_x64_avx_body_uses_r_p(ins, cnt))) {
            None
        } else {
            xa_be_x64_avx_find_cnt_step(tail(rev), cnt, inc_p, al_wrap((fuel - 1)), copy_r, cons(ins, skipped))
        }
    }
}

/// Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
/// Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
/// and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
pub fn xa_be_x64_avx_match_latch(rev_before_jcc: Val, jcc: Val) -> Val {
    if rev_before_jcc.is_none() {
        None
    } else {
        let cc = nth(1, jcc);
        let i0 = head(rev_before_jcc);
        let op0 = head(i0);
        let r0 = tail(rev_before_jcc);
        if (cc == "s") {
            if ((op0 == 11) &&
                (!(nth(1, i0) == 4)) &&
                (!(nth(1, i0) == 5)) &&
                numberp(nth(2, i0)) &&
                (nth(2, i0) > 0) &&
                (nth(2, i0) <= 131072)) {
                vec![sym("js"), nth(1, i0), nth(2, i0), None, reverse(r0), -1]
            } else if ((op0 == 28) && (nth(1, i0) == nth(2, i0)) && (!(nth(1, i0) == 4)) && (!(nth(1, i0) == 5))) {
                let f = xa_be_x64_avx_find_cnt_step(r0, nth(1, i0), true, 5, -1, None);
                if f.is_none() {
                    None
                } else {
                    vec![sym("js"), nth(1, i0), nth(0, f), None, reverse(nth(1, f)), nth(2, f)]
                }
            } else {
                None
            }
        } else if (cc == "l") {
            if ((op0 == 22) &&
                (!(nth(1, i0) == nth(2, i0))) &&
                (!(nth(1, i0) == 4)) &&
                (!(nth(1, i0) == 5)) &&
                (!(nth(2, i0) == 4)) &&
                (!(nth(2, i0) == 5))) {
                let cnt = nth(1, i0);
                let lr = nth(2, i0);
                let sp_ld = (
                    pairp(r0) &&
                    (
                        (head(head(r0)) == 2) &&
                        (
                            (nth(1, head(r0)) == lr) &&
                            ((nth(2, head(r0)) == 5) && (numberp(nth(3, head(r0))) && (nth(3, head(r0)) < 0)))
                        )
                    )
                );
                if al_truthy(&(sp_ld)) {
                    let f = xa_be_x64_avx_find_cnt_step(tail(r0), cnt, true, 5, -1, None);
                    if (f.is_none() || (nth(2, f) == lr)) {
                        None
                    } else {
                        vec![sym("jl-m"), cnt, nth(0, f), cons(nth(3, head(r0)), lr), reverse(nth(1, f)), nth(2, f)]
                    }
                } else {
                    let f = xa_be_x64_avx_find_cnt_step(r0, cnt, true, 5, -1, None);
                    if (f.is_none() || (nth(2, f) == lr)) {
                        None
                    } else {
                        vec![sym("jl-r"), cnt, nth(0, f), lr, reverse(nth(1, f)), nth(2, f)]
                    }
                }
            } else if ((op0 == 10) &&
                (!(nth(1, i0) == 4)) &&
                (!(nth(1, i0) == 5)) &&
                numberp(nth(2, i0)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, i0))))) {
                let f = xa_be_x64_avx_find_cnt_step(r0, nth(1, i0), true, 5, -1, None);
                if f.is_none() {
                    None
                } else {
                    vec![sym("jl-i"), nth(1, i0), nth(0, f), nth(2, i0), reverse(nth(1, f)), nth(2, f)]
                }
            } else {
                None
            }
        } else if ((cc == "g") &&
            (op0 == 12) &&
            (!(nth(1, i0) == 4)) &&
            (!(nth(1, i0) == 5)) &&
            numberp(nth(2, i0)) &&
            (nth(2, i0) > 0) &&
            (nth(2, i0) <= 131072)) {
            vec![sym("jg"), nth(1, i0), nth(2, i0), None, reverse(r0), -1]
        } else if ((cc == "ne") &&
            (op0 == 12) &&
            (!(nth(1, i0) == 4)) &&
            (!(nth(1, i0) == 5)) &&
            (nth(2, i0) == 1)) {
            vec![sym("jne1"), nth(1, i0), 1, None, reverse(r0), -1]
        } else {
            None
        }
    }
}

/// Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`.
// local
fn xa_be_x64_avx_intern(spec: Val, st: Val) -> Val {
    let nodes = head(st);
    let nid = head(tail(st));
    let nm = tail(tail(st));
    let hit = nm.get(spec);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        cons(nid, cons(cons(spec, nodes), cons(al_wrap((nid + 1)), map_put(nm, spec, nid))))
    }
}

/// Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`.
// local
fn xa_be_x64_avx_init_sym(r: Val, env: Val, nodes: Val, nm: Val) -> Val {
    if (r >= 16) {
        vec![xa_air_list_to_vec(reverse(env)), cons(nodes, cons(16, nm))]
    } else {
        let sp = vec![sym("init"), r];
        xa_be_x64_avx_init_sym(al_wrap((r + 1)), cons(r, env), cons(sp, nodes), map_put(nm, sp, r))
    }
}

/// Record upward-exposed read of GPR `r` (only if not yet in `def-m`).
// local
fn xa_be_x64_avx_read_bit(r: Val, def_m: Val, use_m: Val) -> Val {
    let b = al_wrap((1 << (r & 63)));
    if ((def_m & b) == 0) {
        (use_m | b)
    } else {
        use_m
    }
}

/// Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil.
// local
fn xa_be_x64_avx_sym_step(ins: Val, env: Val, st: Val, def_m: Val, use_m: Val, cnt: Val, lim_r: Val) -> Val {
    let op = head(ins);
    if ((op == 51) || (op == 191)) {
        vec![env, st, def_m, use_m]
    } else {
        let d = nth(1, ins);
        let bad_d = (
            (!numberp(d)) ||
            (
                (d < 0) ||
                ((d >= 16) || ((d == 4) || ((d == 5) || ((d == cnt) || (numberp(lim_r) && (d == lim_r))))))
            )
        );
        if al_truthy(&(bad_d)) {
            None
        } else {
            match op {
                1 => {
                    let s = nth(2, ins);
                    if ((s == 4) || (s == 5) || (s == cnt)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(s, def_m, use_m);
                        vec![vec_set(env, d, al_vec_ref(env, s)), st, (def_m | al_wrap((1 << (d & 63)))), u1]
                    }
                }
                4 => {
                    let k = nth(2, ins);
                    if ((!numberp(k)) || f64p(k)) {
                        None
                    } else {
                        let n = xa_be_x64_avx_intern(vec![sym("const"), k], st);
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
                    }
                }
                163 => {
                    if (!(d == nth(2, ins))) {
                        None
                    } else {
                        let n = xa_be_x64_avx_intern(vec![sym("const"), 0], st);
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
                    }
                }
                11 | 12 | 31 | 32 | 33 => {
                    let k = nth(2, ins);
                    if ((!numberp(k)) || f64p(k)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
                        let ck = xa_be_x64_avx_intern(vec![sym("const"), k], st);
                        let kop = {
                            match op {
                                11 => {
                                    sym("add")
                                }
                                12 => {
                                    sym("sub")
                                }
                                31 => {
                                    sym("and")
                                }
                                32 => {
                                    sym("or")
                                }
                                _ => {
                                    sym("xor")
                                }
                            }
                        };
                        let n = xa_be_x64_avx_intern(vec![kop, al_vec_ref(env, d), head(ck)], tail(ck));
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                    }
                }
                34 | 35 | 183 => {
                    let k = nth(2, ins);
                    if ((!numberp(k)) || (k < 0) || (k > 63)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
                        let sop = {
                            match op {
                                34 => {
                                    sym("shl")
                                }
                                35 => {
                                    sym("shr")
                                }
                                _ => {
                                    sym("ror")
                                }
                            }
                        };
                        if (k == 0) {
                            vec![env, st, (def_m | al_wrap((1 << (d & 63)))), u1]
                        } else {
                            let n = xa_be_x64_avx_intern(vec![sop, al_vec_ref(env, d), k], st);
                            vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                        }
                    }
                }
                61 | 62 => {
                    let u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
                    let n = xa_be_x64_avx_intern(vec![(if (op == 61) { sym("neg") } else { sym("not") }), al_vec_ref(env, d)], st);
                    vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                }
                23 | 24 | 25 | 26 | 27 | 37 => {
                    let s = nth(2, ins);
                    if ((s == 4) || (s == 5) || (s == cnt)) {
                        None
                    } else if ((op == 27) && (d == s)) {
                        let n = xa_be_x64_avx_intern(vec![sym("const"), 0], st);
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(s, def_m, xa_be_x64_avx_read_bit(d, def_m, use_m));
                        let bop = {
                            match op {
                                23 => {
                                    sym("add")
                                }
                                24 => {
                                    sym("sub")
                                }
                                25 => {
                                    sym("or")
                                }
                                26 => {
                                    sym("and")
                                }
                                27 => {
                                    sym("xor")
                                }
                                _ => {
                                    sym("mul")
                                }
                            }
                        };
                        let n = xa_be_x64_avx_intern(vec![bop, al_vec_ref(env, d), al_vec_ref(env, s)], st);
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                    }
                }
                14 => {
                    let b = nth(2, ins);
                    let dp = nth(3, ins);
                    if ((b == 4) || (b == 5) || (b == cnt) || (!numberp(dp)) || f64p(dp)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(b, def_m, use_m);
                        if (dp == 0) {
                            vec![vec_set(env, d, al_vec_ref(env, b)), st, (def_m | al_wrap((1 << (d & 63)))), u1]
                        } else {
                            let ck = xa_be_x64_avx_intern(vec![sym("const"), dp], st);
                            let n = xa_be_x64_avx_intern(vec![sym("add"), al_vec_ref(env, b), head(ck)], tail(ck));
                            vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                        }
                    }
                }
                77 => {
                    let s = nth(2, ins);
                    let k = nth(3, ins);
                    if ((s == 4) || (s == 5) || (s == cnt) || (!numberp(k)) || f64p(k)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(s, def_m, use_m);
                        let ck = xa_be_x64_avx_intern(vec![sym("const"), k], st);
                        let n = xa_be_x64_avx_intern(vec![sym("mul"), al_vec_ref(env, s), head(ck)], tail(ck));
                        vec![vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
                    }
                }
                148 => {
                    let b = nth(2, ins);
                    let ix = nth(3, ins);
                    let sc = nth(4, ins);
                    let dp = nth(5, ins);
                    if ((b == 4) ||
                        (b == 5) ||
                        (b == cnt) ||
                        (ix == 4) ||
                        (ix == 5) ||
                        (ix == cnt) ||
                        (!numberp(sc)) ||
                        (sc < 0) ||
                        (sc > 3) ||
                        (!numberp(dp)) ||
                        f64p(dp)) {
                        None
                    } else {
                        let u1 = xa_be_x64_avx_read_bit(ix, def_m, xa_be_x64_avx_read_bit(b, def_m, use_m));
                        let i1 = if (sc == 0) {
                            cons(al_vec_ref(env, ix), st)
                        } else {
                            xa_be_x64_avx_intern(vec![sym("shl"), al_vec_ref(env, ix), sc], st)
                        };
                        let s1 = xa_be_x64_avx_intern(vec![sym("add"), al_vec_ref(env, b), head(i1)], tail(i1));
                        let s2 = if (dp == 0) {
                            s1
                        } else {
                            {
                                let ck = xa_be_x64_avx_intern(vec![sym("const"), dp], tail(s1));
                                xa_be_x64_avx_intern(vec![sym("add"), head(s1), head(ck)], tail(ck))
                            }
                        };
                        vec![vec_set(env, d, head(s2)), tail(s2), (def_m | al_wrap((1 << (d & 63)))), u1]
                    }
                }
                _ => {
                    None
                }
            }
        }
    }
}

/// Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil.
// local
fn xa_be_x64_avx_sym_loop(xs: Val, env: Val, st: Val, def_m: Val, use_m: Val, cnt: Val, lim_r: Val) -> Val {
    if xs.is_none() {
        vec![env, xa_air_list_to_vec(reverse(head(st))), def_m, use_m]
    } else if (head(tail(st)) > 240) {
        None
    } else {
        let r = xa_be_x64_avx_sym_step(head(xs), env, st, def_m, use_m, cnt, lim_r);
        if r.is_none() {
            None
        } else {
            xa_be_x64_avx_sym_loop(tail(xs), nth(0, r), nth(1, r), nth(2, r), nth(3, r), cnt, lim_r)
        }
    }
}

/// Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`.
// local
fn xa_be_x64_avx_reg_masks(nodes: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let sp = al_vec_ref(nodes, i);
        let op = head(sp);
        let m = {
            let __xar_case_k = op;
            if __xar_case_k == sym("init") {
                al_wrap((1 << (nth(1, sp) & 63)))
            } else if __xar_case_k == sym("const") {
                0
            } else if __xar_case_k == sym("neg") || __xar_case_k == sym("not") || __xar_case_k == sym("shl") || __xar_case_k == sym("shr") || __xar_case_k == sym("ror") {
                nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc)
            } else {
                (nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc) | nth(al_wrap((al_wrap((i - 1)) - nth(2, sp))), acc))
            }
        };
        xa_be_x64_avx_reg_masks(nodes, al_wrap((i + 1)), n, cons(m, acc))
    }
}

/// Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms.
pub fn xa_be_x64_avx_aff_comb(a: Val, b: Val, sign: i64) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else {
        let ba = nth(0, a);
        let bb = nth(0, b);
        if (((sign < 0) && (!bb.is_none())) || ((!ba.is_none()) && (!bb.is_none()))) {
            None
        } else {
            let pa = nth(1, a);
            let na = nth(2, a);
            let ia = nth(3, a);
            let pb = (if (sign > 0) { nth(1, b) } else { nth(2, b) });
            let nb = (if (sign > 0) { nth(2, b) } else { nth(1, b) });
            let ib = (if (sign > 0) { nth(3, b) } else { (0 - nth(3, b)) });
            let isum = (ia + ib);
            let p = xa_append_fast(pa, pb);
            let ng = xa_append_fast(na, nb);
            if (al_truthy(&(xa_be_x64_i32_fits(isum))) && (al_wrap((xa_list_len(p) + xa_list_len(ng))) <= 12)) {
                vec![(if ba.is_none() { bb } else { ba }), p, ng, isum]
            } else {
                None
            }
        }
    }
}

/// Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`.
// local
fn xa_be_x64_avx_aff_tbl(nodes: Val, i: Val, n: Val, inv_m: Val, tbl: Val) -> Val {
    if (i >= n) {
        tbl
    } else {
        let sp = al_vec_ref(nodes, i);
        let op = head(sp);
        let v = {
            let __xar_case_k = op;
            if __xar_case_k == sym("init") {
                let r = nth(1, sp);
                if (!((inv_m & al_wrap((1 << (r & 63)))) == 0)) {
                    vec![None, vec![r], None, 0]
                } else {
                    vec![r, None, None, 0]
                }
            } else if __xar_case_k == sym("const") {
                if al_truthy(&(xa_be_x64_i32_fits(nth(1, sp)))) {
                    vec![None, None, None, nth(1, sp)]
                } else {
                    None
                }
            } else if __xar_case_k == sym("add") {
                xa_be_x64_avx_aff_comb(al_vec_ref(tbl, nth(1, sp)), al_vec_ref(tbl, nth(2, sp)), 1)
            } else if __xar_case_k == sym("sub") {
                xa_be_x64_avx_aff_comb(al_vec_ref(tbl, nth(1, sp)), al_vec_ref(tbl, nth(2, sp)), -1)
            } else {
                None
            }
        };
        xa_be_x64_avx_aff_tbl(nodes, al_wrap((i + 1)), n, inv_m, vec_set(tbl, i, v))
    }
}

/// Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil.
// local
fn xa_be_x64_avx_peel_red(nid: Val, r: Val, rop: Val, nodes: Val, rmasks: Val, terms: Val) -> Val {
    let sp = al_vec_ref(nodes, nid);
    let rbit = al_wrap((1 << (r & 63)));
    if (al_eq(head(sp), sym("init")) && (nth(1, sp) == r)) {
        terms
    } else if (!(al_eq(head(sp), rop))) {
        None
    } else {
        let a = nth(1, sp);
        let b = nth(2, sp);
        let ha = (!((al_vec_ref(rmasks, a) & rbit) == 0));
        let hb = (!((al_vec_ref(rmasks, b) & rbit) == 0));
        if (al_truthy(&(ha)) && (!al_truthy(&(hb)))) {
            xa_be_x64_avx_peel_red(a, r, rop, nodes, rmasks, cons(b, terms))
        } else if (al_truthy(&(hb)) && (!al_truthy(&(ha)))) {
            xa_be_x64_avx_peel_red(b, r, rop, nodes, rmasks, cons(a, terms))
        } else {
            None
        }
    }
}

/// Verify no bit in `bad-m` appears in any DAG node id of `nids`.
// local
fn xa_be_x64_avx_no_bits_p(nids: Val, rmasks: Val, bad_m: Val) -> Val {
    if nids.is_none() {
        true
    } else if (!((al_vec_ref(rmasks, head(nids)) & bad_m) == 0)) {
        None
    } else {
        xa_be_x64_avx_no_bits_p(tail(nids), rmasks, bad_m)
    }
}

/// Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`.
// local
fn xa_be_x64_avx_classify_loop(r: Val, state_m: Val, env: Val, nodes: Val, rmasks: Val, affs: Val, ivs: Val, accs: Val, acc_m: Val, u_want: Val) -> Val {
    if (r >= 16) {
        if (ivs.is_none() || accs.is_none() || (u_want < 1)) {
            None
        } else {
            vec![reverse(ivs), reverse(accs), acc_m, u_want]
        }
    } else if ((state_m & al_wrap((1 << (r & 63)))) == 0) {
        xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, ivs, accs, acc_m, u_want)
    } else {
        let nid = al_vec_ref(env, r);
        let af = al_vec_ref(affs, nid);
        if ((!af.is_none()) &&
            (nth(0, af) == r) &&
            (pairp(nth(1, af)) || pairp(nth(2, af)) || (!(nth(3, af) == 0)))) {
            xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, cons(cons(r, vec![None, nth(1, af), nth(2, af), nth(3, af)]), ivs), accs, acc_m, u_want)
        } else {
            let rop = head(al_vec_ref(nodes, nid));
            if (!(al_eq(rop, sym("xor")) ||
                al_eq(rop, sym("add")) ||
                al_eq(rop, sym("or")) ||
                al_eq(rop, sym("and")))) {
                None
            } else {
                let ts = xa_be_x64_avx_peel_red(nid, r, rop, nodes, rmasks, None);
                let nt = (if ts.is_none() { 0 } else { xa_list_len(ts) });
                if ((!((nt == 1) || (nt == 2) || (nt == 4))) || ((u_want > 0) && (!(nt == u_want)))) {
                    None
                } else {
                    xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, ivs, cons(vec![r, rop, ts], accs), (acc_m | al_wrap((1 << (r & 63)))), nt)
                }
            }
        }
    }
}

/// Verify no reduction register in `acc-m` appears inside any reduction term across `accs`.
// local
fn xa_be_x64_avx_accs_clean_p(accs: Val, rmasks: Val, acc_m: Val) -> Val {
    if accs.is_none() {
        true
    } else if (!(al_truthy(&(xa_be_x64_avx_no_bits_p(nth(2, head(accs)), rmasks, acc_m))))) {
        None
    } else {
        xa_be_x64_avx_accs_clean_p(tail(accs), rmasks, acc_m)
    }
}

/// Look up affine delta of IV register `r` in alist `ivs`, or nil.
// local
fn xa_be_x64_avx_iv_delta(r: Val, ivs: Val) -> Val {
    if ivs.is_none() {
        None
    } else if (head(head(ivs)) == r) {
        tail(head(ivs))
    } else {
        xa_be_x64_avx_iv_delta(r, tail(ivs))
    }
}

/// Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil.
// local
fn xa_be_x64_avx_make_iv_key(ts: Val, u: Val, affs: Val, ivs: Val) -> Val {
    let a0 = al_vec_ref(affs, nth(0, ts));
    let r = (if a0.is_none() { None } else { nth(0, a0) });
    let d = (if r.is_none() { None } else { xa_be_x64_avx_iv_delta(r, ivs) });
    if d.is_none() {
        None
    } else {
        let o0 = vec![None, nth(1, a0), nth(2, a0), nth(3, a0)];
        if (u == 1) {
            let o1 = xa_be_x64_avx_aff_comb(o0, d, 1);
            let o2 = xa_be_x64_avx_aff_comb(o1, d, 1);
            let o3 = xa_be_x64_avx_aff_comb(o2, d, 1);
            if (o1.is_none() || o2.is_none() || o3.is_none()) {
                None
            } else {
                vec![r, o0, o1, o2, o3]
            }
        } else if (u == 2) {
            let a1 = al_vec_ref(affs, nth(1, ts));
            if (a1.is_none() || (!(nth(0, a1) == r))) {
                None
            } else {
                let o1 = vec![None, nth(1, a1), nth(2, a1), nth(3, a1)];
                let o2 = xa_be_x64_avx_aff_comb(o0, d, 1);
                let o3 = xa_be_x64_avx_aff_comb(o1, d, 1);
                if (o2.is_none() || o3.is_none()) {
                    None
                } else {
                    vec![r, o0, o1, o2, o3]
                }
            }
        } else {
            let a1 = al_vec_ref(affs, nth(1, ts));
            let a2 = al_vec_ref(affs, nth(2, ts));
            let a3 = al_vec_ref(affs, nth(3, ts));
            if (a1.is_none() ||
                a2.is_none() ||
                a3.is_none() ||
                (!(nth(0, a1) == r)) ||
                (!(nth(0, a2) == r)) ||
                (!(nth(0, a3) == r))) {
                None
            } else {
                vec![
                    r,
                    o0,
                    vec![None, nth(1, a1), nth(2, a1), nth(3, a1)],
                    vec![None, nth(1, a2), nth(2, a2), nth(3, a2)],
                    vec![None, nth(1, a3), nth(2, a3), nth(3, a3)]
                ]
            }
        }
    }
}

/// True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts).
// local
fn xa_be_x64_avx_same_op_p(ts: Val, op: Val, imm: Val, nodes: Val) -> Val {
    if ts.is_none() {
        true
    } else {
        let sp = al_vec_ref(nodes, head(ts));
        if (al_eq(head(sp), op) && (imm.is_none() || (nth(2, sp) == imm))) {
            xa_be_x64_avx_same_op_p(tail(ts), op, imm, nodes)
        } else {
            None
        }
    }
}

/// Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
/// to match lane 0's operand op tags.
// local
fn xa_be_x64_avx_bin_children(ts: Val, comm_p: Val, nodes: Val) -> Val {
    let sp0 = al_vec_ref(nodes, head(ts));
    let a0 = nth(1, sp0);
    let b0 = nth(2, sp0);
    let op_a0 = head(al_vec_ref(nodes, a0));
    let op_b0 = head(al_vec_ref(nodes, b0));
    xa_be_x64_avx_bin_ch_loop(tail(ts), comm_p, op_a0, op_b0, nodes, vec![a0], vec![b0])
}

/// Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`.
// local
fn xa_be_x64_avx_bin_ch_loop(ts: Val, comm_p: Val, op_a0: Val, op_b0: Val, nodes: Val, as_: Val, bs: Val) -> Val {
    if ts.is_none() {
        cons(reverse(as_), reverse(bs))
    } else {
        let sp = al_vec_ref(nodes, head(ts));
        let a = nth(1, sp);
        let b = nth(2, sp);
        let swap = if al_truthy(&(comm_p)) {
            (
                (!(al_eq(head(al_vec_ref(nodes, a)), op_a0))) &&
                (al_eq(head(al_vec_ref(nodes, b)), op_a0) && al_eq(head(al_vec_ref(nodes, a)), op_b0))
            )
        } else {
            None
        };
        xa_be_x64_avx_bin_ch_loop(tail(ts), comm_p, op_a0, op_b0, nodes, cons((if al_truthy(&(swap)) { b } else { a }), as_), cons((if al_truthy(&(swap)) { a } else { b }), bs))
    }
}

/// True when every node id in `ts` equals `id0`.
// local
fn xa_be_x64_avx_all_eq_p(ts: Val, id0: Val) -> Val {
    if ts.is_none() {
        true
    } else if (head(ts) == id0) {
        xa_be_x64_avx_all_eq_p(tail(ts), id0)
    } else {
        None
    }
}

/// Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`.
// local
fn xa_be_x64_avx_dedup_item(key: Val, key_m: Val, items_rev: Val) -> Val {
    let hit = key_m.get(key);
    if (!hit.is_none()) {
        cons(hit, cons(key_m, items_rev))
    } else {
        let idx = key_m.len();
        cons(idx, cons(map_put(key_m, key, idx), cons(key, items_rev)))
    }
}

/// Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
/// Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
// local
fn xa_be_x64_avx_unify_wl(stk: Val, memo: Val, tdag_rev: Val, iv_m: Val, iv_rev: Val, ic_m: Val, ic_rev: Val, u: Val, nodes: Val, rmasks: Val, affs: Val, ivs: Val, state_m: Val) -> Val {
    if (xa_list_len(tdag_rev) > 96) {
        None
    } else if stk.is_none() {
        vec![xa_air_list_to_vec(reverse(tdag_rev)), reverse(iv_rev), reverse(ic_rev), memo]
    } else {
        let top = head(stk);
        let rest = tail(stk);
        if al_eq(head(top), sym("build")) {
            let b = tail(top);
            let ts = nth(0, b);
            let kind = nth(1, b);
            let op = nth(2, b);
            let imm = nth(3, b);
            let tid = xa_list_len(tdag_rev);
            let tnode = (if al_eq(kind, sym("un")) { vec![sym("un"), op, memo.get(nth(4, b))] } else { (if al_eq(kind, sym("sh")) { vec![sym("sh"), op, memo.get(nth(4, b)), imm] } else { {
                let la = memo.get(nth(4, b));
                let lb = memo.get(nth(5, b));
                vec![sym("bin"), op, la, lb]
            } }) });
            if memo.contains_key(ts) {
                xa_be_x64_avx_unify_wl(rest, memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
            } else {
                xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
            }
        } else {
            let ts = tail(top);
            if memo.contains_key(ts) {
                xa_be_x64_avx_unify_wl(rest, memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
            } else {
                let id0 = head(ts);
                let sp0 = al_vec_ref(nodes, id0);
                let op0 = head(sp0);
                let tid = xa_list_len(tdag_rev);
                let inv_leaf = if al_truthy(&(xa_be_x64_avx_all_eq_p(tail(ts), id0))) {
                    (
                        ((al_vec_ref(rmasks, id0) & state_m) == 0) &&
                        (al_eq(op0, sym("init")) || al_eq(op0, sym("const")))
                    )
                } else {
                    None
                };
                let ik = (if al_truthy(&(inv_leaf)) { None } else { xa_be_x64_avx_make_iv_key(ts, u, affs, ivs) });
                if al_truthy(&(inv_leaf)) {
                    let ckey = if al_eq(op0, sym("init")) {
                        cons(sym("reg"), nth(1, sp0))
                    } else {
                        cons(sym("imm"), nth(1, sp0))
                    };
                    let dd = xa_be_x64_avx_dedup_item(ckey, ic_m, ic_rev);
                    let tnode = vec![sym("inv"), head(dd)];
                    xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), iv_m, iv_rev, head(tail(dd)), tail(tail(dd)), u, nodes, rmasks, affs, ivs, state_m)
                } else if (!ik.is_none()) {
                    let dd = xa_be_x64_avx_dedup_item(ik, iv_m, iv_rev);
                    let tnode = vec![sym("iv"), head(dd)];
                    xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), head(tail(dd)), tail(tail(dd)), ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                } else if ((al_eq(op0, sym("neg")) || al_eq(op0, sym("not"))) &&
                    al_truthy(&(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes)))) {
                    let c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None);
                    xa_be_x64_avx_unify_wl(cons(
                        cons(sym("visit"), c1),
                        cons(cons(sym("build"), vec![ts, sym("un"), op0, None, c1, None]), rest)
                    ), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                } else if ((al_eq(op0, sym("shl")) || al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))) &&
                    al_truthy(&(xa_be_x64_avx_same_op_p(tail(ts), op0, nth(2, sp0), nodes)))) {
                    let c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None);
                    xa_be_x64_avx_unify_wl(cons(
                        cons(sym("visit"), c1),
                        cons(cons(sym("build"), vec![ts, sym("sh"), op0, nth(2, sp0), c1, None]), rest)
                    ), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                } else if ((al_eq(op0, sym("add")) ||
                        al_eq(op0, sym("sub")) ||
                        al_eq(op0, sym("xor")) ||
                        al_eq(op0, sym("or")) ||
                        al_eq(op0, sym("and")) ||
                        al_eq(op0, sym("mul"))) &&
                    al_truthy(&(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes)))) {
                    let comm = (!(al_eq(op0, sym("sub"))));
                    let ch = xa_be_x64_avx_bin_children(ts, comm, nodes);
                    xa_be_x64_avx_unify_wl(cons(
                        cons(sym("visit"), head(ch)),
                        cons(
                            cons(sym("visit"), tail(ch)),
                            cons(cons(sym("build"), vec![ts, sym("bin"), op0, None, head(ch), tail(ch)]), rest)
                        )
                    ), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                } else {
                    None
                }
            }
        }
    }
}

/// Extract operand `idx` from every DAG node in `ts`.
// local
fn xa_be_x64_avx_nth_child(ts: Val, idx: Val, nodes: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_avx_nth_child(tail(ts), idx, nodes, cons(nth(idx, al_vec_ref(nodes, head(ts))), acc))
    }
}

/// True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`.
// local
fn xa_be_x64_avx_all_ivs_used_p(ivs: Val, iv_vecs: Val) -> Val {
    if ivs.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_avx_iv_in_vecs_p(head(head(ivs)), iv_vecs))) {
        xa_be_x64_avx_all_ivs_used_p(tail(ivs), iv_vecs)
    } else {
        None
    }
}

/// True when GPR `r` appears as the base of any entry in `iv-vecs`.
// local
fn xa_be_x64_avx_iv_in_vecs_p(r: Val, iv_vecs: Val) -> Val {
    if iv_vecs.is_none() {
        None
    } else if (nth(0, head(iv_vecs)) == r) {
        true
    } else {
        xa_be_x64_avx_iv_in_vecs_p(r, tail(iv_vecs))
    }
}

/// Collect initial worklist `(visit ts)` for all reduction accumulators.
// local
fn xa_be_x64_avx_init_wl(accs: Val, acc: Val) -> Val {
    if accs.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_avx_init_wl(tail(accs), cons(cons(sym("visit"), nth(2, head(accs))), acc))
    }
}

/// Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`.
// local
fn xa_be_x64_avx_acc_roots(accs: Val, memo: Val, acc: Val) -> Val {
    if accs.is_none() {
        reverse(acc)
    } else {
        let a = head(accs);
        xa_be_x64_avx_acc_roots(tail(accs), memo, cons(vec![nth(0, a), nth(1, a), memo.get(nth(2, a))], acc))
    }
}

/// Allocate a `vec` of length `n` filled with `v` (Stage-0 safe).
// local
fn xa_be_x64_avx_mkvec(n: i64, v: Val, acc: Val) -> Val {
    if (n <= 0) {
        xa_air_list_to_vec(acc)
    } else {
        xa_be_x64_avx_mkvec(al_wrap((n - 1)), v, cons(v, acc))
    }
}

/// Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
/// Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
pub fn xa_be_x64_avx_analyze(latch: Val, exit_live: Val) -> Val {
    let kind = nth(0, latch);
    let cnt = nth(1, latch);
    let lim_r = (if al_eq(kind, sym("jl-r")) { nth(3, latch) } else { None });
    let copy_r = nth(5, latch);
    let body = nth(4, latch);
    let init = xa_be_x64_avx_init_sym(0, None, None, HashMap::new());
    let sym_2 = xa_be_x64_avx_sym_loop(body, nth(0, init), nth(1, init), 0, 0, cnt, lim_r);
    if sym_2.is_none() {
        None
    } else {
        let env = nth(0, sym_2);
        let nodes = nth(1, sym_2);
        let def_m = nth(2, sym_2);
        let use_m = nth(3, sym_2);
        let c_bit = (if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 });
        let c_bad = ((copy_r >= 0) && (!((use_m & c_bit) == 0)));
        let lm_r = (if al_eq(kind, sym("jl-m")) { tail(nth(3, latch)) } else { -1 });
        let lm_bad = (
            (lm_r >= 0) &&
            (!((((def_m | use_m) | (exit_live & 65535)) & al_wrap((1 << (lm_r & 63)))) == 0))
        );
        let eff_exit = ((exit_live & 65535) & (65535 ^ c_bit));
        let state_m = (def_m & (use_m | eff_exit));
        let inv_m = (use_m & (65535 ^ def_m));
        let nn = nodes.len();
        if (al_truthy(&(c_bad)) || al_truthy(&(lm_bad)) || (state_m == 0) || (nn < 17)) {
            None
        } else {
            let rmasks = xa_be_x64_avx_reg_masks(nodes, 0, nn, None);
            let affs = xa_be_x64_avx_aff_tbl(nodes, 0, nn, inv_m, xa_be_x64_avx_mkvec(nn, None, None));
            let cls = xa_be_x64_avx_classify_loop(0, state_m, env, nodes, rmasks, affs, None, None, 0, 0);
            if (cls.is_none() ||
                (!(al_truthy(&(xa_be_x64_avx_accs_clean_p(nth(1, cls), rmasks, nth(2, cls))))))) {
                None
            } else {
                let ivs = nth(0, cls);
                let accs = nth(1, cls);
                let u = nth(3, cls);
                let uni = xa_be_x64_avx_unify_wl(xa_be_x64_avx_init_wl(accs, None), HashMap::new(), None, HashMap::new(), None, HashMap::new(), None, u, nodes, rmasks, affs, ivs, state_m);
                if (uni.is_none() || (!(al_truthy(&(xa_be_x64_avx_all_ivs_used_p(ivs, nth(1, uni))))))) {
                    None
                } else {
                    let tdag = nth(0, uni);
                    let iv_vecs = nth(1, uni);
                    let inv_consts = nth(2, uni);
                    let acc_roots = xa_be_x64_avx_acc_roots(accs, nth(3, uni), None);
                    if (tdag.len() < 2) {
                        None
                    } else {
                        vec![tdag, iv_vecs, inv_consts, acc_roots, ivs, u, def_m, use_m]
                    }
                }
            }
        }
    }
}

/// Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`.
pub fn xa_be_x64_lf_count_refs(ir: Val, lh: Val, n: i64) -> i64 {
    if ir.is_none() {
        n
    } else {
        let ins = head(ir);
        let op = head(ins);
        let hit = (if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { (nth(2, ins) == lh) } else { (if ((op == 7) || (op == 8) || (op == 9) || (op == 47)) { (nth(1, ins) == lh) } else { None }) });
        xa_be_x64_lf_count_refs(tail(ir), lh, (if al_truthy(&(hit)) { al_wrap((n + 1)) } else { n }))
    }
}

/// True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`.
// local
fn xa_be_x64_lf_pre_idx_ok_p(acc: Val, cnt: Val, idx_r: Val) -> Val {
    if acc.is_none() {
        None
    } else {
        let ins = head(acc);
        let op = head(ins);
        if ((op == 51) ||
            (op == 191) ||
            (op == 5) ||
            (op == 6) ||
            (op == 10) ||
            (op == 22) ||
            (op == 28) ||
            (op == 263) ||
            (((op == 1) || (op == 4)) && (!(nth(1, ins) == idx_r)) && (!(nth(1, ins) == cnt)))) {
            xa_be_x64_lf_pre_idx_ok_p(tail(acc), cnt, idx_r)
        } else if ((op == 36) && (nth(1, ins) == idx_r) && (nth(2, ins) == 3) && pairp(tail(acc))) {
            let p = head(tail(acc));
            ((head(p) == 1) && ((nth(1, p) == idx_r) && (nth(2, p) == cnt)))
        } else {
            None
        }
    }
}

/// Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil.
// local
fn xa_be_x64_lf_alu_rw(ins: Val) -> Val {
    let op = head(ins);
    if (op == 1) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
            None
        } else {
            cons(al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))))
        }
    } else if (op == 4) {
        let d = nth(1, ins);
        if ((d == 4) || (d == 5)) {
            None
        } else {
            cons(0, al_wrap((1 << (d & 63))))
        }
    } else if ((op == 11) || (op == 12) || (op == 34) || (op == 35) || (op == 36) || (op == 183)) {
        let d = nth(1, ins);
        if ((d == 4) || (d == 5)) {
            None
        } else {
            cons(al_wrap((1 << (d & 63))), al_wrap((1 << (d & 63))))
        }
    } else if (op == 14) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
            None
        } else {
            cons(al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))))
        }
    } else if ((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
            None
        } else {
            cons((al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))), al_wrap((1 << (d & 63))))
        }
    } else if (op == 148) {
        let d = nth(1, ins);
        let b = nth(2, ins);
        let x = nth(3, ins);
        if ((d == 4) || (d == 5) || (b == 4) || (b == 5) || (x == 4) || (x == 5)) {
            None
        } else {
            cons((al_wrap((1 << (b & 63))) | al_wrap((1 << (x & 63)))), al_wrap((1 << (d & 63))))
        }
    } else if (op == 163) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
            None
        } else {
            cons(
                (if (d == s) { 0 } else { (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))) }),
                al_wrap((1 << (d & 63)))
            )
        }
    } else {
        None
    }
}

/// Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU.
// local
fn xa_be_x64_lf_seq_rw(xs: Val, lin: Val, rm: Val, wm: Val) -> Val {
    if xs.is_none() {
        vec![lin, rm, wm]
    } else {
        let rw = xa_be_x64_lf_alu_rw(head(xs));
        if rw.is_none() {
            None
        } else {
            let r = head(rw);
            let w = tail(rw);
            xa_be_x64_lf_seq_rw(tail(xs), (lin | (r & (wm ^ -1))), (rm | r), (wm | w))
        }
    }
}

/// Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`.
// local
fn xa_be_x64_lf_sink1(ins: Val, xs: Val, cnt: Val, moved: Val, acc: Val) -> Val {
    let d = nth(1, ins);
    let dm = al_wrap((1 << (d & 63)));
    let dwm = (dm | al_wrap((1 << (cnt & 63))));
    if xs.is_none() {
        cons(moved, reverse(cons(ins, acc)))
    } else {
        let nxt = head(xs);
        let rw = (if (head(nxt) == 14) { None } else { xa_be_x64_lf_alu_rw(nxt) });
        if ((!rw.is_none()) && ((head(rw) & dm) == 0) && ((tail(rw) & dwm) == 0)) {
            xa_be_x64_lf_sink1(ins, tail(xs), cnt, true, cons(nxt, acc))
        } else {
            cons(moved, xa_rev_prepend(cons(ins, acc), xs))
        }
    }
}

/// Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops.
// local
fn xa_be_x64_lf_norm_leas(xs: Val, cnt: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        let hoist_p = al_or(
            if (op == 14) {
                if (nth(2, ins) == cnt) {
                    {
                        let d = nth(1, ins);
                        let k = nth(3, ins);
                        (
                            ((d == cnt) && ((k == 256) || (k == 32))) ||
                            ((!(d == cnt)) && ((k == 64) || ((k == 128) || (k == 192))))
                        )
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || (
                (op == 11) &&
                (
                    (nth(1, ins) == cnt) &&
                    (numberp(nth(2, ins)) && ((nth(2, ins) == 256) || (nth(2, ins) == 32)))
                )
            )
        );
        if al_truthy(&(hoist_p)) {
            let sr = xa_be_x64_lf_sink1(ins, r1, cnt, None, None);
            if al_truthy(&(head(sr))) {
                xa_be_x64_lf_norm_leas(tail(sr), cnt, acc)
            } else {
                xa_be_x64_lf_norm_leas(r1, cnt, cons(ins, acc))
            }
        } else {
            xa_be_x64_lf_norm_leas(r1, cnt, cons(ins, acc))
        }
    }
}

/// Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`.
// local
fn xa_be_x64_lf_match_latch(orig_rev: Val, acc: Val) -> Val {
    let jcc = head(orig_rev);
    let r0 = tail(orig_rev);
    if (r0.is_none() || (!(((head(jcc) == 5) || (head(jcc) == 6)) && (nth(1, jcc) == "l")))) {
        None
    } else {
        let cmp = head(r0);
        let cop = head(cmp);
        let r1_raw = tail(r0);
        let cm = (if ((cop == 22) &&
            (!(nth(1, cmp) == nth(2, cmp))) &&
            (!(nth(1, cmp) == 4)) &&
            (!(nth(1, cmp) == 5)) &&
            (!(nth(2, cmp) == 4)) &&
            (!(nth(2, cmp) == 5))) { vec![sym("jl-r"), nth(1, cmp), nth(2, cmp)] } else { (if ((cop == 10) && (!(nth(1, cmp) == 4)) && (!(nth(1, cmp) == 5))) { vec![sym("jl-i"), nth(1, cmp), nth(2, cmp)] } else { None }) });
        if (cm.is_none() || r1_raw.is_none()) {
            None
        } else {
            let kind = nth(0, cm);
            let cnt = nth(1, cm);
            let lim = nth(2, cm);
            let r1 = reverse(xa_be_x64_lf_norm_leas(reverse(r1_raw), cnt, None));
            let i0 = head(r1);
            let has_u = if (head(i0) == 36) {
                if (nth(2, i0) == 3) {
                    if pairp(tail(r1)) {
                        {
                            let p = head(tail(r1));
                            (
                                (head(p) == 1) &&
                                (
                                    (nth(1, p) == nth(1, i0)) &&
                                    (
                                        (nth(2, p) == cnt) &&
                                        ((!(nth(1, i0) == cnt)) && ((!(nth(1, i0) == 4)) && (!(nth(1, i0) == 5))))
                                    )
                                )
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
            let idx_r = (if al_truthy(&(has_u)) { nth(1, i0) } else { -1 });
            let r2 = (if al_truthy(&(has_u)) { tail(tail(r1)) } else { r1 });
            if (r2.is_none() ||
                (al_truthy(&(has_u)) && (!(al_truthy(&(xa_be_x64_lf_pre_idx_ok_p(acc, cnt, idx_r))))))) {
                None
            } else {
                let st = head(r2);
                let sop = head(st);
                let step = (if ((sop == 14) && (nth(1, st) == cnt) && (nth(2, st) == cnt)) { nth(3, st) } else { (if ((sop == 11) && (nth(1, st) == cnt)) { nth(2, st) } else { 0 }) });
                if ((step == 256) || ((!al_truthy(&(has_u))) && (step == 32))) {
                    vec![kind, cnt, lim, idx_r, step, reverse(tail(r2))]
                } else {
                    None
                }
            }
        }
    }
}

/// Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil.
// local
fn xa_be_x64_lf_lane_hdr(xs: Val, j: i64, step: i64, cnt: Val, idx_r: Val) -> Val {
    if (pairp(xs) && ((head(head(xs)) == 51) || (head(head(xs)) == 191))) {
        xa_be_x64_lf_lane_hdr(tail(xs), j, step, cnt, idx_r)
    } else if (step == 32) {
        if xs.is_none() {
            None
        } else {
            let i0 = head(xs);
            if ((head(i0) == 187) && (nth(3, i0) == cnt)) {
                vec![nth(1, i0), nth(2, i0), al_wrap((xa_be_x64_avx_imm4(i0) - al_wrap((8 * j)))), -1, tail(xs)]
            } else {
                None
            }
        }
    } else if ((j == 0) && (idx_r >= 0)) {
        if xs.is_none() {
            None
        } else {
            let i0 = head(xs);
            if ((head(i0) == 187) && (nth(3, i0) == idx_r)) {
                vec![nth(1, i0), nth(2, i0), xa_be_x64_avx_imm4(i0), idx_r, tail(xs)]
            } else {
                None
            }
        }
    } else if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let o0 = head(i0);
        let ix = (if (j == 0) { (if ((o0 == 1) && (nth(2, i0) == cnt)) { nth(1, i0) } else { -1 }) } else { (if ((o0 == 14) && (nth(2, i0) == cnt) && (nth(3, i0) == al_wrap((64 * j)))) { nth(1, i0) } else { -1 }) });
        if ((ix >= 0) &&
            (!(ix == 4)) &&
            (!(ix == 5)) &&
            (!(ix == cnt)) &&
            (head(i1) == 36) &&
            (nth(1, i1) == ix) &&
            (nth(2, i1) == 3) &&
            (head(i2) == 187) &&
            (nth(3, i2) == ix)) {
            vec![nth(1, i2), nth(2, i2), xa_be_x64_avx_imm4(i2), ix, tail(tail(tail(xs)))]
        } else {
            None
        }
    }
}

/// Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted).
// local
fn xa_be_x64_avx_imm4(ins: Val) -> Val {
    if pairp(tail(tail(tail(tail(ins))))) {
        nth(4, ins)
    } else {
        0
    }
}

/// Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`).
// local
fn xa_be_x64_lf_take_lane(xs: Val, j: i64, step: i64, cnt: Val, idx_r: Val, acc: Val) -> Val {
    if xs.is_none() {
        if (j == 3) {
            cons(reverse(acc), None)
        } else {
            None
        }
    } else if ((j < 3) && (!((xa_be_x64_lf_lane_hdr(xs, al_wrap((j + 1)), step, cnt, idx_r)).is_none()))) {
        cons(reverse(acc), xs)
    } else if xa_be_x64_lf_alu_rw(head(xs)).is_none() {
        None
    } else {
        xa_be_x64_lf_take_lane(tail(xs), j, step, cnt, idx_r, cons(head(xs), acc))
    }
}

/// Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match.
// local
fn xa_be_x64_lf_split_lanes(body: Val, step: i64, cnt: Val, idx_r: Val) -> Val {
    let h0 = xa_be_x64_lf_lane_hdr(body, 0, step, cnt, idx_r);
    if h0.is_none() {
        None
    } else {
        let dst = nth(0, h0);
        let base = nth(1, h0);
        let disp = nth(2, h0);
        let ix0 = nth(3, h0);
        let t0 = xa_be_x64_lf_take_lane(nth(4, h0), 0, step, cnt, idx_r, None);
        if (t0.is_none() ||
            (base == 4) ||
            (base == 5) ||
            (base == cnt) ||
            (dst == 4) ||
            (dst == 5) ||
            (dst == base) ||
            (dst == cnt) ||
            (!al_truthy(&(xa_be_x64_i32_fits(disp))))) {
            None
        } else {
            let l0 = head(t0);
            let h1 = xa_be_x64_lf_lane_hdr(tail(t0), 1, step, cnt, idx_r);
            let t1 = if h1.is_none() {
                None
            } else {
                xa_be_x64_lf_take_lane(nth(4, h1), 1, step, cnt, idx_r, None)
            };
            let h2 = (if t1.is_none() { None } else { xa_be_x64_lf_lane_hdr(tail(t1), 2, step, cnt, idx_r) });
            let t2 = if h2.is_none() {
                None
            } else {
                xa_be_x64_lf_take_lane(nth(4, h2), 2, step, cnt, idx_r, None)
            };
            let h3 = (if t2.is_none() { None } else { xa_be_x64_lf_lane_hdr(tail(t2), 3, step, cnt, idx_r) });
            let t3 = if h3.is_none() {
                None
            } else {
                xa_be_x64_lf_take_lane(nth(4, h3), 3, step, cnt, idx_r, None)
            };
            if (t3.is_none() ||
                (!tail(t3).is_none()) ||
                (!((nth(0, h1) == dst) && (nth(1, h1) == base) && (nth(2, h1) == disp))) ||
                (!((nth(0, h2) == dst) && (nth(1, h2) == base) && (nth(2, h2) == disp))) ||
                (!((nth(0, h3) == dst) && (nth(1, h3) == base) && (nth(2, h3) == disp))) ||
                (!((l0 == head(t1)) && (l0 == head(t2)) && (l0 == head(t3))))) {
                None
            } else {
                let ixm = ((if (ix0 >= 0) { al_wrap((1 << (ix0 & 63))) } else { 0 }) | ((if (nth(3, h1) >= 0) { al_wrap((1 << (nth(3, h1) & 63))) } else { 0 }) | ((if (nth(3, h2) >= 0) { al_wrap((1 << (nth(3, h2) & 63))) } else { 0 }) | (if (nth(3, h3) >= 0) { al_wrap((1 << (nth(3, h3) & 63))) } else { 0 }))));
                vec![dst, base, disp, ixm, l0]
            }
        }
    }
}

/// Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`.
// local
fn xa_be_x64_lf_inv(ck: Val, nodes: Val, nn: Val, inv_m: Val, inv_rev: Val) -> Val {
    let hit = inv_m.get(ck);
    if (!hit.is_none()) {
        vec![tail(hit), nodes, nn, inv_m, inv_rev]
    } else {
        let idx = inv_m.len();
        vec![
            nn,
            cons(vec![sym("inv"), idx], nodes),
            al_wrap((nn + 1)),
            map_put(inv_m, ck, cons(idx, nn)),
            cons(ck, inv_rev)
        ]
    }
}

/// Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`).
// local
fn xa_be_x64_lf_src(r: Val, env: Val, lane_wmask: Val, nodes: Val, nn: Val, inv_m: Val, inv_rev: Val) -> Val {
    if env.contains_key(r) {
        vec![env.get(r), nodes, nn, inv_m, inv_rev]
    } else if ((!(r == 4)) && (!(r == 5)) && ((lane_wmask & al_wrap((1 << (r & 63)))) == 0)) {
        xa_be_x64_lf_inv(cons(sym("reg"), r), nodes, nn, inv_m, inv_rev)
    } else {
        None
    }
}

/// Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction.
// local
fn xa_be_x64_lf_build_prep(xs: Val, lane_wmask: Val, env: Val, nodes: Val, nn: Val, inv_m: Val, inv_rev: Val, pwm: Val, has_mul: Val) -> Val {
    if xs.is_none() {
        vec![None, env, nodes, inv_rev, pwm, has_mul]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 1) {
            let sr = xa_be_x64_lf_src(nth(2, ins), env, lane_wmask, nodes, nn, inv_m, inv_rev);
            if sr.is_none() {
                vec![xs, env, nodes, inv_rev, pwm, has_mul]
            } else {
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, sr)), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
            }
        } else if (op == 4) {
            let k = nth(2, ins);
            if (!(numberp(k) && (!f64p(k)))) {
                vec![xs, env, nodes, inv_rev, pwm, has_mul]
            } else {
                let ir = xa_be_x64_lf_inv(cons(sym("imm"), k), nodes, nn, inv_m, inv_rev);
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, ir)), nth(1, ir), nth(2, ir), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
            }
        } else if ((op == 163) && (nth(1, ins) == nth(2, ins))) {
            let ir = xa_be_x64_lf_inv(cons(sym("imm"), 0), nodes, nn, inv_m, inv_rev);
            xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, ir)), nth(1, ir), nth(2, ir), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
        } else if ((op == 11) || (op == 12) || (op == 14)) {
            let d = nth(1, ins);
            let s = (if (op == 14) { nth(2, ins) } else { d });
            let k = (if (op == 14) { nth(3, ins) } else { nth(2, ins) });
            let sr = if (numberp(k) && (!f64p(k))) {
                xa_be_x64_lf_src(s, env, lane_wmask, nodes, nn, inv_m, inv_rev)
            } else {
                None
            };
            if sr.is_none() {
                vec![xs, env, nodes, inv_rev, pwm, has_mul]
            } else if (k == 0) {
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(0, sr)), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (d & 63)))), has_mul)
            } else {
                let ir = xa_be_x64_lf_inv(cons(sym("imm"), k), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr));
                let bop = (if (op == 12) { sym("sub") } else { sym("add") });
                let nd = vec![sym("bin"), bop, nth(0, sr), nth(0, ir)];
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, ir)), cons(nd, nth(1, ir)), al_wrap((nth(2, ir) + 1)), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (d & 63)))), has_mul)
            }
        } else if ((op == 34) || (op == 35) || (op == 183)) {
            let d = nth(1, ins);
            let k = nth(2, ins);
            let sr = if ((k >= 1) && (k <= 63)) {
                xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev)
            } else {
                None
            };
            if sr.is_none() {
                vec![xs, env, nodes, inv_rev, pwm, has_mul]
            } else {
                let nd = vec![
                    sym("sh"),
                    {
                        match op {
                            34 => {
                                sym("shl")
                            }
                            35 => {
                                sym("shr")
                            }
                            _ => {
                                sym("ror")
                            }
                        }
                    },
                    nth(0, sr),
                    k
                ];
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, sr)), cons(nd, nth(1, sr)), al_wrap((nth(2, sr) + 1)), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (d & 63)))), has_mul)
            }
        } else if ((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let sa = xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev);
            let sb = if sa.is_none() {
                None
            } else {
                xa_be_x64_lf_src(s, env, lane_wmask, nth(1, sa), nth(2, sa), nth(3, sa), nth(4, sa))
            };
            if sb.is_none() {
                vec![xs, env, nodes, inv_rev, pwm, has_mul]
            } else {
                let nd = vec![
                    sym("bin"),
                    {
                        match op {
                            23 => {
                                sym("add")
                            }
                            24 => {
                                sym("sub")
                            }
                            25 => {
                                sym("or")
                            }
                            26 => {
                                sym("and")
                            }
                            27 => {
                                sym("xor")
                            }
                            _ => {
                                sym("mul")
                            }
                        }
                    },
                    nth(0, sa),
                    nth(0, sb)
                ];
                xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, sb)), cons(nd, nth(1, sb)), al_wrap((nth(2, sb) + 1)), nth(3, sb), nth(4, sb), (pwm | al_wrap((1 << (d & 63)))), (if al_truthy(&(has_mul)) { has_mul } else { (op == 37) }))
            }
        } else {
            vec![xs, env, nodes, inv_rev, pwm, has_mul]
        }
    }
}

/// Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`.
// local
fn xa_be_x64_lf_single_bit(m: i64, i: i64) -> i64 {
    if ((m <= 0) || (!((m & al_wrap((m - 1))) == 0))) {
        -1
    } else if (!((m & al_wrap((1 << (i & 63)))) == 0)) {
        i
    } else {
        xa_be_x64_lf_single_bit(m, al_wrap((i + 1)))
    }
}

/// Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil.
pub fn xa_be_x64_lf_analyze(orig_rev: Val, acc: Val, entry_live: Val, exit_live: Val, ref_cnt: i64) -> Val {
    if ((!(ref_cnt == 1)) || (!((entry_live & 65536) == 0)) || (!((exit_live & 65536) == 0))) {
        None
    } else {
        let lm = xa_be_x64_lf_match_latch(orig_rev, acc);
        if lm.is_none() {
            None
        } else {
            let kind = nth(0, lm);
            let cnt = nth(1, lm);
            let lim = nth(2, lm);
            let idx_r = nth(3, lm);
            let step = nth(4, lm);
            let sp = xa_be_x64_lf_split_lanes(nth(5, lm), step, cnt, idx_r);
            if sp.is_none() {
                None
            } else {
                let dst = nth(0, sp);
                let base = nth(1, sp);
                let disp = nth(2, sp);
                let ixm = nth(3, sp);
                let lane0 = nth(4, sp);
                let lrw = xa_be_x64_lf_seq_rw(lane0, 0, 0, 0);
                if lrw.is_none() {
                    None
                } else {
                    let lane_wm = (nth(2, lrw) | (ixm | al_wrap((1 << (dst & 63)))));
                    let lim_m = (if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 });
                    let fix_m = (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | lim_m));
                    if (!((lane_wm & fix_m) == 0)) {
                        None
                    } else {
                        let non_inv_wm = (lane_wm | (al_wrap((1 << (cnt & 63))) | (if (idx_r >= 0) { al_wrap((1 << (idx_r & 63))) } else { 0 })));
                        let pr = xa_be_x64_lf_build_prep(lane0, non_inv_wm, map_put(HashMap::new(), dst, 0), vec![vec![sym("ld")]], 1, HashMap::new(), None, (ixm | al_wrap((1 << (dst & 63)))), None);
                        let fold = nth(0, pr);
                        let env = nth(1, pr);
                        let nodes_rev = nth(2, pr);
                        let inv_rev = nth(3, pr);
                        let pwm = nth(4, pr);
                        let has_mul = nth(5, pr);
                        let frw = if ((!al_truthy(&(has_mul))) || fold.is_none()) {
                            None
                        } else {
                            xa_be_x64_lf_seq_rw(fold, 0, 0, 0)
                        };
                        if frw.is_none() {
                            None
                        } else {
                            let flin = nth(0, frw);
                            let fwm = nth(2, frw);
                            let k_out = xa_be_x64_lf_single_bit((pwm & flin), 0);
                            let dead_pm = (pwm & (((if (k_out >= 0) { al_wrap((1 << (k_out & 63))) } else { 0 }) | (if (idx_r >= 0) { al_wrap((1 << (idx_r & 63))) } else { 0 })) ^ -1));
                            let inv_consts = reverse(inv_rev);
                            let inv_rm = xa_be_x64_avx_inv_reg_mask(inv_consts, 0);
                            if ((k_out < 0) ||
                                (!env.contains_key(k_out)) ||
                                (!((dead_pm & exit_live) == 0)) ||
                                (!((fwm & inv_rm) == 0))) {
                                None
                            } else {
                                vec![
                                    kind,
                                    cnt,
                                    lim,
                                    idx_r,
                                    step,
                                    base,
                                    disp,
                                    xa_air_list_to_vec(reverse(nodes_rev)),
                                    inv_consts,
                                    k_out,
                                    env.get(k_out),
                                    fold,
                                    lane_wm,
                                    nth(1, lrw),
                                    inv_rm,
                                    dst,
                                    lane0
                                ]
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260.
pub fn xa_be_x64_chk_avx2_int_ok(op: Val, ins: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(ins))) {
        if (xa_list_len(ins) == {
                match op {
                    256 | 259 | 260 => {
                        3
                    }
                    257 => {
                        5
                    }
                    _ => {
                        4
                    }
                }
            }) {
            if al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) {
                if al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) {
                    {
                        match op {
                            249 | 250 | 251 | 252 | 264 => {
                                xa_be_x64_chk_reg_p(nth(3, ins))
                            }
                            253 | 254 | 255 | 265 => {
                                (
                                    numberp(nth(3, ins)) &&
                                    ((!(f64p(nth(3, ins)))) && ((nth(3, ins) >= 0) && (nth(3, ins) <= 255)))
                                )
                            }
                            257 => {
                                if al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))) {
                                    (numberp(nth(4, ins)) && ((!(f64p(nth(4, ins)))) && ((nth(4, ins) == 0) || (nth(4, ins) == 1))))
                                } else {
                                    None
                                }
                            }
                            258 => {
                                (numberp(nth(3, ins)) && ((!(f64p(nth(3, ins)))) && ((nth(3, ins) == 0) || (nth(3, ins) == 1))))
                            }
                            _ => {
                                true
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
}

/// Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`.
// local
fn xa_be_x64_st_peel_tail(r: Val, cnt: Val, idx_r: Val, copy_r: Val, n: i64) -> Val {
    if (r.is_none() || (n <= 0)) {
        vec![idx_r, copy_r, r]
    } else {
        let i0 = head(r);
        let op0 = head(i0);
        if ((idx_r < 0) &&
            (op0 == 36) &&
            (nth(2, i0) == 3) &&
            pairp(tail(r)) &&
            al_truthy(&({
                let p = head(tail(r));
                let ir = nth(1, i0);
                (
                    (head(p) == 1) &&
                    (
                        (nth(1, p) == ir) &&
                        (
                            (!(ir == cnt)) &&
                            (
                                (!(ir == 4)) &&
                                (
                                    (!(ir == 5)) &&
                                    ((!(ir == copy_r)) && ((nth(2, p) == cnt) || ((copy_r >= 0) && (nth(2, p) == copy_r))))
                                )
                            )
                        )
                    )
                )
            }))) {
            xa_be_x64_st_peel_tail(tail(tail(r)), cnt, nth(1, i0), copy_r, al_wrap((n - 1)))
        } else if ((copy_r < 0) &&
            (op0 == 1) &&
            (nth(2, i0) == cnt) &&
            al_truthy(&({
                let cr = nth(1, i0);
                ((!(cr == cnt)) && ((!(cr == 4)) && ((!(cr == 5)) && (!(cr == idx_r)))))
            }))) {
            xa_be_x64_st_peel_tail(tail(r), cnt, idx_r, nth(1, i0), al_wrap((n - 1)))
        } else {
            vec![idx_r, copy_r, r]
        }
    }
}

/// Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`.
// local
fn xa_be_x64_st_pre_ok_p(acc: Val, cnt: Val, idx_r: Val, copy_r: Val, lim_r: Val) -> Val {
    if ((idx_r < 0) && (copy_r < 0)) {
        true
    } else if acc.is_none() {
        None
    } else {
        let i0 = head(acc);
        let op0 = head(i0);
        if (al_truthy(&({
                match op0 {
                    5 | 6 | 10 | 22 | 28 | 263 | 51 | 191 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) ||
            ((lim_r >= 0) && (op0 == 2) && (nth(1, i0) == lim_r) && (nth(2, i0) == 5))) {
            xa_be_x64_st_pre_ok_p(tail(acc), cnt, idx_r, copy_r, lim_r)
        } else if ((idx_r >= 0) &&
            (op0 == 36) &&
            (nth(1, i0) == idx_r) &&
            (nth(2, i0) == 3) &&
            pairp(tail(acc)) &&
            al_truthy(&({
                let p = head(tail(acc));
                (
                    (head(p) == 1) &&
                    ((nth(1, p) == idx_r) && ((nth(2, p) == cnt) || ((copy_r >= 0) && (nth(2, p) == copy_r))))
                )
            }))) {
            xa_be_x64_st_pre_ok_p(tail(tail(acc)), cnt, -1, copy_r, lim_r)
        } else if ((copy_r >= 0) && (op0 == 1) && (nth(1, i0) == copy_r) && (nth(2, i0) == cnt)) {
            xa_be_x64_st_pre_ok_p(tail(acc), cnt, idx_r, -1, lim_r)
        } else {
            None
        }
    }
}

/// Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil.
// local
fn xa_be_x64_st_match_latch(orig_rev: Val, acc: Val) -> Val {
    let jcc = head(orig_rev);
    let r0 = tail(orig_rev);
    if (r0.is_none() || (!(((head(jcc) == 5) || (head(jcc) == 6)) && (nth(1, jcc) == "l")))) {
        None
    } else {
        let cmp = head(r0);
        let cop = head(cmp);
        let r1 = tail(r0);
        let cm = (if ((cop == 22) &&
            (!(nth(1, cmp) == nth(2, cmp))) &&
            (!(nth(1, cmp) == 4)) &&
            (!(nth(1, cmp) == 5)) &&
            (!(nth(2, cmp) == 4)) &&
            (!(nth(2, cmp) == 5))) { {
            let cnt = nth(1, cmp);
            let lr = nth(2, cmp);
            if (pairp(r1) &&
                (head(head(r1)) == 2) &&
                (nth(1, head(r1)) == lr) &&
                (nth(2, head(r1)) == 5) &&
                numberp(nth(3, head(r1))) &&
                (nth(3, head(r1)) < 0) &&
                (!(nth(3, head(r1)) == -8))) {
                vec![sym("jl-m"), cnt, cons(nth(3, head(r1)), lr), tail(r1)]
            } else {
                vec![sym("jl-r"), cnt, lr, r1]
            }
        } } else { (if ((cop == 10) &&
            (!(nth(1, cmp) == 4)) &&
            (!(nth(1, cmp) == 5)) &&
            numberp(nth(2, cmp)) &&
            al_truthy(&(xa_be_x64_i32_fits(nth(2, cmp))))) { vec![sym("jl-i"), nth(1, cmp), nth(2, cmp), r1] } else { None }) });
        if cm.is_none() {
            None
        } else {
            let kind = nth(0, cm);
            let cnt = nth(1, cm);
            let lim = nth(2, cm);
            let lim_r = (if al_eq(kind, sym("jl-m")) { tail(lim) } else { -1 });
            let pt = xa_be_x64_st_peel_tail(nth(3, cm), cnt, -1, -1, 2);
            let idx_r = nth(0, pt);
            let copy_r = nth(1, pt);
            if (((lim_r < 0) || ((!(lim_r == idx_r)) && (!(lim_r == copy_r)))) &&
                al_truthy(&(xa_be_x64_st_pre_ok_p(acc, cnt, idx_r, copy_r, lim_r)))) {
                vec![kind, cnt, lim, idx_r, copy_r, reverse(nth(2, pt))]
            } else {
                None
            }
        }
    }
}

/// Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call.
// local
fn xa_be_x64_st_slot_dead_p(xs: Val, off: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 51) || (op == 191)) {
            xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            true
        } else if ((op == 2) &&
            (nth(2, ins) == 5) &&
            ((nth(3, ins) >= al_wrap((off + 8))) || (al_wrap((nth(3, ins) + 8)) <= off))) {
            xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        } else if (al_truthy(&({
                match op {
                    1 | 3 | 4 | 11 | 12 | 14 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 61 | 62 | 77 | 142 | 148 | 163 | 183 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) &&
            (!(((op == 1) || (op == 14)) && (nth(2, ins) == 5))) &&
            (!((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))))) {
            xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`.
// local
fn xa_be_x64_st_slots_dead_p(ws: Val, after: Val, ir_all: Val, lh: Val, raw_hi: i64) -> Val {
    if ws.is_none() {
        true
    } else if (al_truthy(&(xa_be_x64_st_slot_dead_p(after, head(ws), 12))) ||
        ((raw_hi < 0) &&
            (head(ws) < raw_hi) &&
            al_truthy(&(xa_be_x64_st_slot_out_ok(ir_all, lh, head(ws), 0))))) {
        xa_be_x64_st_slots_dead_p(tail(ws), after, ir_all, lh, raw_hi)
    } else {
        None
    }
}

/// Copy length-`n` vector `v` into a fresh `vec`.
// local
fn xa_be_x64_avx_copy_vec(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_x64_avx_copy_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`.
// local
fn xa_be_x64_st_sym_step(ins: Val, s: Val, cnt: Val) -> Val {
    let op = head(ins);
    let env = s[0];
    let st = s[1];
    let dm = s[2];
    let um = s[3];
    let base = s[4];
    let tgd = s[5];
    let lds = s[6];
    let menv = s[7];
    let senv = s[8];
    let wsl = s[9];
    let nodes = head(st);
    let nn = head(tail(st));
    if ((op == 51) || (op == 191)) {
        s
    } else if (op == 1) {
        let d = nth(1, ins);
        let sr = nth(2, ins);
        if ((d == 4) || (d == 5) || (sr == 4) || (sr == 5)) {
            None
        } else {
            vec![
                vec_set(env, d, al_vec_ref(env, sr)),
                st,
                (dm | al_wrap((1 << (d & 63)))),
                xa_be_x64_avx_read_bit(sr, dm, um),
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
        }
    } else if (op == 3) {
        let off = nth(2, ins);
        let src = nth(3, ins);
        if ((!(nth(1, ins) == 5)) ||
            (off >= 0) ||
            (off == -8) ||
            (!((off & 7) == 0)) ||
            (src == 4) ||
            (src == 5)) {
            None
        } else {
            vec![
                env,
                st,
                dm,
                xa_be_x64_avx_read_bit(src, dm, um),
                base,
                tgd,
                lds,
                menv,
                map_put(senv, off, al_vec_ref(env, src)),
                (if senv.contains_key(off) { wsl } else { cons(off, wsl) })
            ]
        }
    } else if (op == 2) {
        let d = nth(1, ins);
        let off = nth(3, ins);
        if ((!(nth(2, ins) == 5)) || (d == 4) || (d == 5) || (!senv.contains_key(off))) {
            None
        } else {
            vec![
                vec_set(env, d, senv.get(off)),
                st,
                (dm | al_wrap((1 << (d & 63)))),
                um,
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
        }
    } else if (op == 187) {
        let d = nth(1, ins);
        let b = nth(2, ins);
        let ix = nth(3, ins);
        let nl = xa_list_len(lds);
        let bsp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, b))), nodes);
        let isp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, ix))), nodes);
        if ((nl >= 8) ||
            (d == 4) ||
            (d == 5) ||
            (b == 4) ||
            (b == 5) ||
            (b == cnt) ||
            (ix == 4) ||
            (ix == 5) ||
            (!(al_eq(head(bsp), sym("init")))) ||
            ((base >= 0) && (!(base == nth(1, bsp)))) ||
            (!(al_eq(head(isp), sym("bidx")) || al_eq(head(isp), sym("cnt"))))) {
            None
        } else {
            let is_t = al_eq(head(isp), sym("bidx"));
            if ((nl > 0) && (!(al_eq(is_t, tgd)))) {
                None
            } else {
                let n = xa_be_x64_avx_intern(vec![sym("ld"), nl], st);
                let u1 = xa_be_x64_avx_read_bit(b, dm, xa_be_x64_avx_read_bit(ix, dm, um));
                vec![
                    vec_set(env, d, head(n)),
                    tail(n),
                    (dm | al_wrap((1 << (d & 63)))),
                    u1,
                    nth(1, bsp),
                    is_t,
                    cons(cons((nth(1, isp) + xa_be_x64_avx_imm4(ins)), head(n)), lds),
                    (if (nl == 4) { xa_be_x64_avx_copy_vec(env, 0, 16, None) } else { menv }),
                    senv,
                    wsl
                ]
            }
        }
    } else if ((op == 11) || (op == 12) || (op == 14)) {
        let d = nth(1, ins);
        let sr = (if (op == 14) { nth(2, ins) } else { d });
        let k = (if (op == 14) { nth(3, ins) } else { nth(2, ins) });
        let ssp = if ((d == 4) || (d == 5) || (sr == 4) || (sr == 5) || (!numberp(k)) || f64p(k)) {
            None
        } else {
            nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, sr))), nodes)
        };
        if ssp.is_none() {
            None
        } else if (al_eq(head(ssp), sym("cnt")) || al_eq(head(ssp), sym("bidx"))) {
            let nc = (nth(1, ssp) + (if (op == 12) { (0 - k) } else { k }));
            if (!al_truthy(&(xa_be_x64_i32_fits(nc)))) {
                None
            } else {
                let n = xa_be_x64_avx_intern(vec![head(ssp), nc], st);
                vec![
                    vec_set(env, d, head(n)),
                    tail(n),
                    (dm | al_wrap((1 << (d & 63)))),
                    xa_be_x64_avx_read_bit(sr, dm, um),
                    base,
                    tgd,
                    lds,
                    menv,
                    senv,
                    wsl
                ]
            }
        } else if (d == cnt) {
            None
        } else {
            let r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, -1, None);
            if r.is_none() {
                None
            } else {
                vec![nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl]
            }
        }
    } else if ((op == 36) &&
        (nth(2, ins) == 3) &&
        (!(nth(1, ins) == 4)) &&
        (!(nth(1, ins) == 5)) &&
        (!(nth(1, ins) == cnt))) {
        let d = nth(1, ins);
        let dsp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, d))), nodes);
        if (al_eq(head(dsp), sym("cnt")) && ((nth(1, dsp) & 7) == 0)) {
            let n = xa_be_x64_avx_intern(vec![sym("bidx"), (nth(1, dsp) >> 3)], st);
            vec![
                vec_set(env, d, head(n)),
                tail(n),
                (dm | al_wrap((1 << (d & 63)))),
                xa_be_x64_avx_read_bit(d, dm, um),
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
        } else {
            None
        }
    } else {
        let r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, cnt, None);
        if r.is_none() {
            None
        } else {
            vec![nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl]
        }
    }
}

/// Run symbolic execution over all Mode 5 body instructions `xs`.
// local
fn xa_be_x64_st_sym_loop(xs: Val, s: Val, cnt: Val) -> Val {
    if xs.is_none() {
        s
    } else if (head(tail(s[1])) > 240) {
        None
    } else {
        let s1 = xa_be_x64_st_sym_step(head(xs), s, cnt);
        if s1.is_none() {
            None
        } else {
            xa_be_x64_st_sym_loop(tail(xs), s1, cnt)
        }
    }
}

/// Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`.
// local
fn xa_be_x64_st_check_lds(lds: Val, d0: Val, k: Val, ld0: Val, ld1: Val) -> Val {
    if lds.is_none() {
        cons(reverse(ld0), reverse(ld1))
    } else {
        let p = head(lds);
        if (!(head(p) == (d0 + al_wrap((8 * k))))) {
            None
        } else {
            xa_be_x64_st_check_lds(tail(lds), d0, al_wrap((k + 1)), (if (k < 4) { cons(tail(p), ld0) } else { ld0 }), (if (k >= 4) { cons(tail(p), ld1) } else { ld1 }))
        }
    }
}

/// Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency).
// local
fn xa_be_x64_st_masks(nodes: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let sp = al_vec_ref(nodes, i);
        let op = head(sp);
        let m = {
            let __xar_case_k = op;
            if __xar_case_k == sym("init") {
                cons(al_wrap((1 << (nth(1, sp) & 63))), 0)
            } else if __xar_case_k == sym("cnt") || __xar_case_k == sym("bidx") {
                cons(65536, 0)
            } else if __xar_case_k == sym("const") {
                cons(0, 0)
            } else if __xar_case_k == sym("ld") {
                cons(0, al_wrap((1 << (nth(1, sp) & 63))))
            } else if __xar_case_k == sym("neg") || __xar_case_k == sym("not") || __xar_case_k == sym("shl") || __xar_case_k == sym("shr") || __xar_case_k == sym("ror") {
                nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc)
            } else {
                let a = nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc);
                let b = nth(al_wrap((al_wrap((i - 1)) - nth(2, sp))), acc);
                cons((head(a) | head(b)), (tail(a) | tail(b)))
            }
        };
        xa_be_x64_st_masks(nodes, al_wrap((i + 1)), n, cons(m, acc))
    }
}

/// Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil.
// local
fn xa_be_x64_st_order_accs(r: Val, state_m: Val, env0: Val, masks: Val, vvec: Val) -> Val {
    if (r >= 16) {
        if ((vvec[0] >= 0) && (vvec[1] >= 0) && (vvec[2] >= 0) && (vvec[3] >= 0)) {
            vec![vvec[0], vvec[1], vvec[2], vvec[3]]
        } else {
            None
        }
    } else if ((state_m & al_wrap((1 << (r & 63)))) == 0) {
        xa_be_x64_st_order_accs(al_wrap((r + 1)), state_m, env0, masks, vvec)
    } else {
        let m = al_vec_ref(masks, al_vec_ref(env0, r));
        let k = xa_be_x64_lf_single_bit(tail(m), 0);
        if ((k >= 0) &&
            (k < 4) &&
            (al_vec_ref(vvec, k) < 0) &&
            ((head(m) & 65536) == 0) &&
            ((head(m) & state_m) == al_wrap((1 << (r & 63))))) {
            xa_be_x64_st_order_accs(al_wrap((r + 1)), state_m, env0, masks, vec_set(vvec, k, r))
        } else {
            None
        }
    }
}

/// Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`).
// local
fn xa_be_x64_st_unify_wl(stk: Val, memo: Val, tdag_rev: Val, ic_m: Val, ic_rev: Val, nodes: Val, bad_rm: Val, rts: Val) -> Val {
    if (xa_list_len(tdag_rev) > 64) {
        None
    } else if stk.is_none() {
        vec![xa_air_list_to_vec(reverse(tdag_rev)), reverse(ic_rev), memo.get(rts)]
    } else {
        let top = head(stk);
        let rest = tail(stk);
        if al_eq(head(top), sym("build")) {
            let b = tail(top);
            let ts = nth(0, b);
            let kind = nth(1, b);
            let op = nth(2, b);
            let tid = xa_list_len(tdag_rev);
            let tn = (if al_eq(kind, sym("un")) { vec![sym("un"), op, memo.get(nth(4, b))] } else { (if al_eq(kind, sym("sh")) { vec![sym("sh"), op, memo.get(nth(4, b)), nth(3, b)] } else { vec![sym("bin"), op, memo.get(nth(4, b)), memo.get(nth(5, b))] }) });
            xa_be_x64_st_unify_wl(rest, (if memo.contains_key(ts) { memo } else { map_put(memo, ts, tid) }), (if memo.contains_key(ts) { tdag_rev } else { cons(tn, tdag_rev) }), ic_m, ic_rev, nodes, bad_rm, rts)
        } else {
            let ts = tail(top);
            if memo.contains_key(ts) {
                xa_be_x64_st_unify_wl(rest, memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
            } else {
                let id0 = head(ts);
                let sp0 = al_vec_ref(nodes, id0);
                let op0 = head(sp0);
                let tid = xa_list_len(tdag_rev);
                if (al_truthy(&(xa_be_x64_avx_all_eq_p(tail(ts), id0))) &&
                    (al_eq(op0, sym("const")) ||
                        (al_eq(op0, sym("init")) && ((bad_rm & al_wrap((1 << (nth(1, sp0) & 63)))) == 0)))) {
                    let dd = xa_be_x64_avx_dedup_item(cons((if al_eq(op0, sym("init")) { sym("reg") } else { sym("imm") }), nth(1, sp0)), ic_m, ic_rev);
                    xa_be_x64_st_unify_wl(rest, map_put(memo, ts, tid), cons(vec![sym("inv"), head(dd)], tdag_rev), head(tail(dd)), tail(tail(dd)), nodes, bad_rm, rts)
                } else if al_truthy(&({
                    let is_sh = (al_eq(op0, sym("shl")) || (al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))));
                    if al_truthy(&((if al_truthy(&(is_sh)) { is_sh } else { (al_eq(op0, sym("neg")) || al_eq(op0, sym("not"))) }))) {
                        xa_be_x64_avx_same_op_p(tail(ts), op0, (if al_truthy(&(is_sh)) { nth(2, sp0) } else { None }), nodes)
                    } else {
                        None
                    }
                })) {
                    let is_sh = (al_eq(op0, sym("shl")) || (al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))));
                    let c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None);
                    xa_be_x64_st_unify_wl(cons(
                        cons(sym("visit"), c1),
                        cons(
                            cons(
                                sym("build"),
                                vec![
                                    ts,
                                    (if al_truthy(&(is_sh)) { sym("sh") } else { sym("un") }),
                                    op0,
                                    (if al_truthy(&(is_sh)) { nth(2, sp0) } else { None }),
                                    c1,
                                    None
                                ]
                            ),
                            rest
                        )
                    ), memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
                } else if ((al_eq(op0, sym("add")) ||
                        al_eq(op0, sym("sub")) ||
                        al_eq(op0, sym("xor")) ||
                        al_eq(op0, sym("or")) ||
                        al_eq(op0, sym("and")) ||
                        al_eq(op0, sym("mul"))) &&
                    al_truthy(&(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes)))) {
                    let ch = xa_be_x64_avx_bin_children(ts, (!(al_eq(op0, sym("sub")))), nodes);
                    xa_be_x64_st_unify_wl(cons(
                        cons(sym("visit"), head(ch)),
                        cons(
                            cons(sym("visit"), tail(ch)),
                            cons(cons(sym("build"), vec![ts, sym("bin"), op0, None, head(ch), tail(ch)]), rest)
                        )
                    ), memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
                } else {
                    None
                }
            }
        }
    }
}

/// Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`.
// local
fn xa_be_x64_st_dag_flags(tdag: Val, i: Val, n: Val, ha: Val, hl: Val, am: Val, lm: Val) -> Val {
    if (i >= n) {
        vec![ha, hl, am, lm]
    } else {
        let nd = al_vec_ref(tdag, i);
        let tag = head(nd);
        if (al_eq(tag, sym("ld")) || al_eq(tag, sym("acc")) || al_eq(tag, sym("inv"))) {
            xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, ha, hl, am, lm)
        } else if (al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) {
            let a = nth(2, nd);
            xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, vec_set(ha, i, al_vec_ref(ha, a)), vec_set(hl, i, al_vec_ref(hl, a)), am, lm)
        } else {
            let a = nth(2, nd);
            let b = nth(3, nd);
            let a1 = al_or(al_vec_ref(ha, a), || al_vec_ref(ha, b));
            let l1 = al_or(al_vec_ref(hl, a), || al_vec_ref(hl, b));
            let mp = al_eq(nth(1, nd), sym("mul"));
            xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, vec_set(ha, i, a1), vec_set(hl, i, l1), (if al_truthy(&(am)) { am } else { (if al_truthy(&(mp)) { a1 } else { None }) }), if al_truthy(&(lm)) {
                lm
            } else {
                (if al_truthy(&(mp)) { (if (!al_truthy(&(a1))) { l1 } else { None }) } else { None })
            })
        }
    }
}

/// Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil.
// local
fn xa_be_x64_st_extract_fold(tdag: Val, invs: Val, ha: Val, hl: Val, i: Val, n: Val, cur: Val, k_tid: Val, fops: Val) -> Val {
    if (i >= n) {
        if ((k_tid >= 0) && pairp(fops) && (cur == al_wrap((n - 1)))) {
            vec![k_tid, reverse(fops)]
        } else {
            None
        }
    } else if (!(al_truthy(&(al_vec_ref(ha, i))))) {
        xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, cur, k_tid, fops)
    } else {
        let nd = al_vec_ref(tdag, i);
        let tag = head(nd);
        if ((al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) && (nth(2, nd) == cur)) {
            xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, k_tid, cons(vec![nth(1, nd), (if al_eq(tag, sym("sh")) { nth(3, nd) } else { None })], fops))
        } else if al_eq(tag, sym("bin")) {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let b = nth(3, nd);
            let other = (if (a == cur) { b } else { (if ((b == cur) && (!(al_eq(op, sym("sub"))))) { a } else { -1 }) });
            if (other < 0) {
                None
            } else {
                let ond = al_vec_ref(tdag, other);
                if (al_eq(head(ond), sym("inv")) &&
                    al_truthy(&({
                        let ck = nth(nth(1, ond), invs);
                        if al_eq(head(ck), sym("reg")) {
                            true
                        } else {
                            al_or(xa_be_x64_i32_fits(tail(ck)), || (k_tid >= 0))
                        }
                    }))) {
                    xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, k_tid, cons(vec![op, nth(nth(1, ond), invs)], fops))
                } else if (al_truthy(&(al_vec_ref(hl, other))) && (k_tid < 0)) {
                    xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, other, cons(vec![op, sym("k")], fops))
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants.
// local
fn xa_be_x64_st_prune_prep(tdag: Val, invs: Val, i: Val, k_tid: Val, id_m: Val, p_rev: Val, ic_m: Val, ic_rev: Val) -> Val {
    if (i > k_tid) {
        vec![xa_air_list_to_vec(reverse(p_rev)), reverse(ic_rev), id_m.get(k_tid)]
    } else {
        let nd = al_vec_ref(tdag, i);
        let tag = head(nd);
        let nid = xa_list_len(p_rev);
        if al_eq(tag, sym("ld")) {
            xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, 0), cons(nd, p_rev), ic_m, ic_rev)
        } else if al_eq(tag, sym("inv")) {
            let dd = xa_be_x64_avx_dedup_item(nth(nth(1, nd), invs), ic_m, ic_rev);
            xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons(vec![sym("inv"), head(dd)], p_rev), head(tail(dd)), tail(tail(dd)))
        } else if ((al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) && id_m.contains_key(nth(2, nd))) {
            xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons(
                if al_eq(tag, sym("un")) {
                    vec![sym("un"), nth(1, nd), id_m.get(nth(2, nd))]
                } else {
                    vec![sym("sh"), nth(1, nd), id_m.get(nth(2, nd)), nth(3, nd)]
                },
                p_rev
            ), ic_m, ic_rev)
        } else if (al_eq(tag, sym("bin")) && id_m.contains_key(nth(2, nd)) && id_m.contains_key(nth(3, nd))) {
            xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons(vec![sym("bin"), nth(1, nd), id_m.get(nth(2, nd)), id_m.get(nth(3, nd))], p_rev), ic_m, ic_rev)
        } else {
            xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, id_m, p_rev, ic_m, ic_rev)
        }
    }
}

/// Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil.
// local
fn xa_be_x64_st_run_sym(body: Val, cnt: Val, idx_r: Val, copy_r: Val) -> Val {
    let init = xa_be_x64_avx_init_sym(0, None, None, HashMap::new());
    let n16 = xa_be_x64_avx_intern(vec![sym("cnt"), 0], nth(1, init));
    let n17 = xa_be_x64_avx_intern(vec![sym("bidx"), 0], tail(n16));
    let e0 = vec_set(nth(0, init), cnt, head(n16));
    let e1 = (if (copy_r >= 0) { vec_set(e0, copy_r, head(n16)) } else { e0 });
    xa_be_x64_st_sym_loop(body, vec![
        (if (idx_r >= 0) { vec_set(e1, idx_r, head(n17)) } else { e1 }),
        tail(n17),
        0,
        0,
        -1,
        None,
        None,
        None,
        HashMap::new(),
        None
    ], cnt)
}

/// Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil.
// local
fn xa_be_x64_st_pick_mode(u0: Val) -> Val {
    let tdag = nth(0, u0);
    let invs = nth(1, u0);
    let rtid = nth(2, u0);
    let nt = tdag.len();
    let fl = xa_be_x64_st_dag_flags(tdag, 2, nt, vec_set(xa_be_x64_avx_mkvec(nt, None, None), 1, true), vec_set(xa_be_x64_avx_mkvec(nt, None, None), 0, true), None, None);
    if ((!(al_truthy(&(nth(2, fl))))) && (nt >= 4)) {
        vec![sym("pure"), tdag, invs, rtid]
    } else if al_truthy(&(nth(3, fl))) {
        let ex = xa_be_x64_st_extract_fold(tdag, invs, nth(0, fl), nth(1, fl), 2, nt, 1, -1, None);
        if ex.is_none() {
            None
        } else {
            let pr = xa_be_x64_st_prune_prep(tdag, invs, 0, nth(0, ex), HashMap::new(), None, HashMap::new(), None);
            vec![sym("hyb"), nth(0, pr), nth(1, pr), nth(2, pr), nth(1, ex)]
        }
    } else {
        None
    }
}

/// Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
/// optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
pub fn xa_be_x64_st_analyze_x(orig_rev: Val, after_jcc: Val, acc: Val, entry_live: Val, exit_live: Val, ref_cnt: i64, ir_all: Val, lh: Val, raw_hi: i64) -> Val {
    let lm = if ((ref_cnt == 1) && ((entry_live & 65536) == 0) && ((exit_live & 65536) == 0)) {
        xa_be_x64_st_match_latch(orig_rev, acc)
    } else {
        None
    };
    if lm.is_none() {
        None
    } else {
        let kind = nth(0, lm);
        let cnt = nth(1, lm);
        let lim = nth(2, lm);
        let idx_r = nth(3, lm);
        let copy_r = nth(4, lm);
        let s = xa_be_x64_st_run_sym(nth(5, lm), cnt, idx_r, copy_r);
        if s.is_none() {
            None
        } else {
            let env = s[0];
            let nodes = xa_air_list_to_vec(reverse(head(s[1])));
            let nn = nodes.len();
            let dm = s[2];
            let um = s[3];
            let base = s[4];
            let tgd = s[5];
            let lds = reverse(s[6]);
            let nl = xa_list_len(lds);
            let menv = s[7];
            let csp = al_vec_ref(nodes, al_vec_ref(env, cnt));
            let want_st = al_wrap(((if al_truthy(&(tgd)) { 64 } else { 8 }) * nl));
            let lim_r = (if al_eq(kind, sym("jl-r")) { lim } else { (if al_eq(kind, sym("jl-m")) { tail(lim) } else { -1 }) });
            let skip_m = (48 | (al_wrap((1 << (cnt & 63))) | ((if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 }) | ((if (idx_r >= 0) { al_wrap((1 << (idx_r & 63))) } else { 0 }) | (if (lim_r >= 0) { al_wrap((1 << (lim_r & 63))) } else { 0 })))));
            let st_m = ((dm & (65535 ^ skip_m)) & (um | (exit_live & 65535)));
            let ldp = if ((nl == 4) || (nl == 8)) {
                xa_be_x64_st_check_lds(lds, head(head(lds)), 0, None, None)
            } else {
                None
            };
            if (ldp.is_none() ||
                (!(al_eq(head(csp), sym("cnt")))) ||
                (!(nth(1, csp) == want_st)) ||
                (base < 0) ||
                (!((dm & al_wrap((1 << (base & 63)))) == 0)) ||
                (al_eq(kind, sym("jl-r")) && (!((dm & al_wrap((1 << (lim & 63)))) == 0))) ||
                (al_eq(kind, sym("jl-m")) && (!((um & al_wrap((1 << (lim_r & 63)))) == 0))) ||
                (!al_truthy(&(xa_be_x64_i32_fits(head(head(lds)))))) ||
                ((nl == 8) && (!(al_truthy(&(xa_be_x64_i32_fits((head(head(lds)) + 32))))))) ||
                (!(al_truthy(&(xa_be_x64_st_slots_dead_p(s[9], after_jcc, ir_all, lh, raw_hi))))) ||
                (al_eq(kind, sym("jl-m")) && s[8].contains_key(head(lim)))) {
                None
            } else {
                let vs = xa_be_x64_st_order_accs(0, st_m, (if (nl == 8) { menv } else { env }), xa_be_x64_st_masks(nodes, 0, nn, None), vec![-1, -1, -1, -1]);
                if vs.is_none() {
                    None
                } else {
                    let ef = (if (nl == 8) { menv } else { env });
                    let bad_rm = (dm | skip_m);
                    let r0 = vec![
                        al_vec_ref(ef, nth(0, vs)),
                        al_vec_ref(ef, nth(1, vs)),
                        al_vec_ref(ef, nth(2, vs)),
                        al_vec_ref(ef, nth(3, vs))
                    ];
                    let u0 = xa_be_x64_st_unify_wl(vec![cons(sym("visit"), r0)], map_put(map_put(HashMap::new(), head(ldp), 0), vs, 1), vec![vec![sym("acc")], vec![sym("ld")]], HashMap::new(), None, nodes, bad_rm, r0);
                    let r1 = vec![
                        al_vec_ref(env, nth(0, vs)),
                        al_vec_ref(env, nth(1, vs)),
                        al_vec_ref(env, nth(2, vs)),
                        al_vec_ref(env, nth(3, vs))
                    ];
                    let u1 = if (u0.is_none() || (nl == 4)) {
                        u0
                    } else {
                        xa_be_x64_st_unify_wl(vec![cons(sym("visit"), r1)], map_put(map_put(HashMap::new(), tail(ldp), 0), r0, 1), vec![vec![sym("acc")], vec![sym("ld")]], HashMap::new(), None, nodes, bad_rm, r1)
                    };
                    let mode = (if ((!u1.is_none()) && (u0 == u1)) { xa_be_x64_st_pick_mode(u0) } else { None });
                    if mode.is_none() {
                        None
                    } else {
                        vec![
                            kind,
                            cnt,
                            lim,
                            idx_r,
                            copy_r,
                            want_st,
                            tgd,
                            (if (nl == 8) { 2 } else { 1 }),
                            base,
                            head(head(lds)),
                            vs,
                            mode,
                            xa_be_x64_avx_inv_reg_mask(nth(1, u0), 0)
                        ]
                    }
                }
            }
        }
    }
}

/// 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only).
pub fn xa_be_x64_st_analyze(orig_rev: Val, after_jcc: Val, acc: Val, entry_live: Val, exit_live: Val, ref_cnt: i64) -> Val {
    xa_be_x64_st_analyze_x(orig_rev, after_jcc, acc, entry_live, exit_live, ref_cnt, None, None, 0)
}

