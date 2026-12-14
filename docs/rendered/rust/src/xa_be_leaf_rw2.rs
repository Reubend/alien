// [Alien pure view (rust) | 133 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when operand o is `(imm-i v)`.
pub fn xa_be_leaf_rw_imm_p(o: Val, v: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("imm-i")) && (numberp(nth(1, o)) && (nth(1, o) == v))))
}

/// Instruction defining nm when its opcode is op, else nil.
pub fn xa_be_leaf_rw_dop(ref_: Val, nm: Val, op: Val) -> Val {
    let i = (if al_truthy(&(nm)) { xa_be_leaf_rw_dinst(ref_, nm) } else { None });
    if (al_truthy(&(i)) && (xa_be_leaf_rw_op(i) == op)) {
        i
    } else {
        None
    }
}

/// `(call.rt (sym s) args...)` symbol name of ins, or "".
pub fn xa_be_leaf_rw_rt_sym(ins: Val) -> Val {
    let a = xa_air_inst_args(ins);
    if ((xa_be_leaf_rw_op(ins) == "call.rt") &&
        pairp(a) &&
        pairp(head(a)) &&
        al_eq(head(head(a)), sym("imm-sym"))) {
        (nth(1, head(a))).to_string()
    } else {
        ""
    }
}

/// Operand i of ins.
pub fn xa_be_leaf_rw_arg(ins: Val, i: Val) -> Val {
    nth(i, xa_air_inst_args(ins))
}

/// Use sites of nm restricted to instructions.
pub fn xa_be_leaf_rw_inst_sites(ss: Val) -> Val {
    xa_be_leaf_rw_inst_sites_acc(ss, None)
}

pub fn xa_be_leaf_rw_inst_sites_acc(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        reverse(acc)
    } else if al_eq(nth(1, head(ss)), sym("inst")) {
        xa_be_leaf_rw_inst_sites_acc(tail(ss), cons(head(ss), acc))
    } else {
        xa_be_leaf_rw_inst_sites_acc(tail(ss), acc)
    }
}

/// True when the only reads of nm are the instructions/terminators whose identity is in allowed (a list of records).
pub fn xa_be_leaf_rw_uses_within_p(ref_: Val, nm: Val, allowed: Val) -> Val {
    xa_be_leaf_rw_sites_in_p(xa_be_leaf_rw_sites(ref_, nm), allowed)
}

pub fn xa_be_leaf_rw_sites_in_p(ss: Val, allowed: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_memq(nth(2, head(ss)), allowed))) {
        xa_be_leaf_rw_sites_in_p(tail(ss), allowed)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_memq(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(x, head(xs)) {
        true
    } else {
        xa_be_leaf_rw_memq(x, tail(xs))
    }
}

/// Block whose terminator is tm (by identity), or nil.
pub fn xa_be_leaf_rw_term_blk(ref_: Val, tm: Val) -> Val {
    xa_be_leaf_rw_term_blk_ns(ref_, ref_.get("order"), tm)
}

pub fn xa_be_leaf_rw_term_blk_ns(ref_: Val, ns: Val, tm: Val) -> Val {
    if ns.is_none() {
        None
    } else if al_eq(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(ns))), tm) {
        head(ns)
    } else {
        xa_be_leaf_rw_term_blk_ns(ref_, tail(ns), tm)
    }
}

/// True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
/// which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
/// terminator and matching edges, and scans `order` on multi-pred joins).
pub fn xa_be_leaf_rw_single_entry_p(ref_: Val, bn: Val, pb: Val, k: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let rs = xa_be_leaf_rw_refs_to(ref_, bn);
    if al_truthy(&(b)) {
        (
            xa_be_leaf_rb_params(b).is_none() &&
            (pairp(rs) && (tail(rs).is_none() && ((nth(0, head(rs)) == pb) && (nth(1, head(rs)) == k))))
        )
    } else {
        None
    }
}

/// Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
pub fn xa_be_leaf_rw_retype_param(ref_: Val, pn: Val, ty: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, pn);
    let b = (if al_truthy(&(d)) { xa_be_leaf_rw_blk(ref_, head(d)) } else { None });
    let r1 = if (al_truthy(&(b)) && (head(d) == head(ref_.get("order")))) {
        map_put(ref_, "params", xa_be_leaf_rw_retype_ps(ref_.get("params"), pn, ty))
    } else {
        ref_
    };
    if b.is_none() {
        r1
    } else {
        xa_be_leaf_rw_put_blk(
            r1,
            xa_be_leaf_rb_mk(
                head(d),
                xa_be_leaf_rw_retype_ps(xa_be_leaf_rb_params(b), pn, ty),
                xa_be_leaf_rb_insts(b),
                xa_be_leaf_rb_term(b),
                xa_be_leaf_rb_attrs(b)
            )
        )
    }
}

pub fn xa_be_leaf_rw_retype_ps(ps: Val, pn: Val, ty: Val) -> Val {
    xa_be_leaf_rw_retype_ps_acc(ps, pn, ty, None)
}

pub fn xa_be_leaf_rw_retype_ps_acc(ps: Val, pn: Val, ty: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (head(head(ps)) == pn) {
        xa_rev_prepend(acc, cons(vec![pn, ty, None], tail(ps)))
    } else {
        xa_be_leaf_rw_retype_ps_acc(tail(ps), pn, ty, cons(head(ps), acc))
    }
}

/// Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
pub fn xa_be_leaf_rw_retype_dst(ref_: Val, nm: Val, ty: Val, args: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, nm);
    let ins = tail(d);
    xa_be_leaf_rw_repl_inst(
        ref_,
        head(d),
        ins,
        xa_air_mk_inst(
            vec![vec![nm, ty]],
            xa_air_inst_op(ins),
            (if args.is_none() { xa_air_inst_args(ins) } else { args }),
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
    )
}

/// Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
/// reference (R10's enumeration). Returns the list.
pub fn xa_be_leaf_rw_pass_closure(ref_: Val, pset: Val) -> Val {
    let n = xa_be_leaf_rw_pass_step(ref_, tail(ref_.get("order")), pset);
    if (xa_list_len(n) == xa_list_len(pset)) {
        pset
    } else {
        xa_be_leaf_rw_pass_closure(ref_, n)
    }
}

pub fn xa_be_leaf_rw_pass_step(ref_: Val, ns: Val, pset: Val) -> Val {
    if ns.is_none() {
        pset
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let rs = xa_be_leaf_rw_refs_to(ref_, head(ns));
        xa_be_leaf_rw_pass_step(ref_, tail(ns), xa_be_leaf_rw_pass_ps(xa_be_leaf_rb_params(b), 0, rs, pset))
    }
}

pub fn xa_be_leaf_rw_pass_ps(ps: Val, j: Val, rs: Val, pset: Val) -> Val {
    if ps.is_none() {
        pset
    } else if (pairp(rs) &&
        (!(al_truthy(&(member(head(head(ps)), pset))))) &&
        al_truthy(&(xa_be_leaf_rw_all_args_in_p(rs, j, pset)))) {
        xa_be_leaf_rw_pass_ps(tail(ps), al_wrap((j + 1)), rs, cons(head(head(ps)), pset))
    } else {
        xa_be_leaf_rw_pass_ps(tail(ps), al_wrap((j + 1)), rs, pset)
    }
}

pub fn xa_be_leaf_rw_all_args_in_p(rs: Val, j: Val, pset: Val) -> Val {
    if rs.is_none() {
        true
    } else if al_truthy(&({
        let a = nth(j, nth(2, head(rs)));
        (if al_truthy(&(xa_be_leaf_rw_vname(a))) { member(xa_be_leaf_rw_vname(a), pset) } else { None })
    })) {
        xa_be_leaf_rw_all_args_in_p(tail(rs), j, pset)
    } else {
        None
    }
}

/// True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
pub fn xa_be_leaf_rw_edge_site_p(ref_: Val, s: Val, nm: Val, pset: Val) -> Val {
    if al_eq(nth(1, s), sym("term")) {
        if al_truthy(&(xa_be_leaf_rw_edge_args_ok_p(ref_, xa_be_leaf_iv_term_refs(nth(2, s)), nm, pset))) {
            (xa_be_leaf_rw_count_ops(xa_air_term_args(nth(2, s)), nm, 0) == xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(nth(2, s)), nm, 0))
        } else {
            None
        }
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_count_ref_args(rs: Val, nm: Val, n: Val) -> Val {
    if rs.is_none() {
        n
    } else {
        xa_be_leaf_rw_count_ref_args(tail(rs), nm, xa_be_leaf_rw_count_ops(nth(2, head(rs)), nm, n))
    }
}

pub fn xa_be_leaf_rw_edge_args_ok_p(ref_: Val, rs: Val, nm: Val, pset: Val) -> Val {
    if rs.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_edge_args_in_p(nth(2, head(rs)), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, nth(1, head(rs)))), nm, pset))) {
        xa_be_leaf_rw_edge_args_ok_p(ref_, tail(rs), nm, pset)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_edge_args_in_p(as_: Val, ps: Val, nm: Val, pset: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_var_p(head(as_), nm))) &&
        (!(al_truthy(&(member(head(head(ps)), pset)))))) {
        None
    } else {
        xa_be_leaf_rw_edge_args_in_p(tail(as_), tail(ps), nm, pset)
    }
}

/// Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
/// `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
/// `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
/// one parameter and exactly the two predecessors F and C.
pub fn xa_be_leaf_rw_r4_match(ref_: Val, hn: Val, q: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(h)) && (xa_be_leaf_rw_top(h) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(h))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let tt = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tt, "l.and");
    let w = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    let fn_ = (if al_truthy(&(ta)) { nth(1, nth(1, ta)) } else { None });
    let cn = (if al_truthy(&(ta)) { nth(1, nth(2, ta)) } else { None });
    let fb = (if al_truthy(&(fn_)) { xa_be_leaf_rw_blk(ref_, fn_) } else { None });
    let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
    if (al_truthy(&(w)) &&
        al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, w, q))) &&
        al_truthy(&(fb)) &&
        al_truthy(&(cb)) &&
        (!(fn_ == cn)) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, hn, 2))) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none()) {
        let fi = xa_be_leaf_rb_insts(fb);
        let ci2 = xa_be_leaf_rb_insts(cb);
        let ftm = xa_be_leaf_rb_term(fb);
        let ctm = xa_be_leaf_rb_term(cb);
        let x = if (pairp(fi) &&
                tail(fi).is_none() &&
                (xa_be_leaf_rw_op(head(fi)) == "l.sar") &&
                al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(fi), 1), 3))) &&
                al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(fi), 0)), q)))) {
            xa_be_leaf_rw_d0(head(fi))
        } else {
            None
        };
        let y = if (pairp(ci2) &&
                tail(ci2).is_none() &&
                al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
                (xa_be_leaf_rw_rt_sym(head(ci2)) == "rt_w1d_val_to_low_u64") &&
                (xa_list_len(xa_air_inst_args(head(ci2))) == 2) &&
                al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(ci2), 1), q)))) {
            xa_be_leaf_rw_d0(head(ci2))
        } else {
            None
        };
        let jn = xa_be_leaf_rw_jump_tgt(ftm, x);
        let jb = (if al_truthy(&(jn)) { xa_be_leaf_rw_blk(ref_, jn) } else { None });
        if (al_truthy(&(x)) &&
            al_truthy(&(y)) &&
            al_truthy(&(jn)) &&
            (jn == xa_be_leaf_rw_jump_tgt(ctm, y)) &&
            al_truthy(&(jb)) &&
            (xa_list_len(xa_be_leaf_rb_params(jb)) == 1) &&
            (xa_list_len(xa_be_leaf_rw_refs_to(ref_, jn)) == 2)) {
            vec![fn_, cn, jn, tt, c]
        } else {
            None
        }
    } else {
        None
    }
}

/// Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
pub fn xa_be_leaf_rw_jump_tgt(tm: Val, v: Val) -> Val {
    let ta = xa_air_term_args(tm);
    if (al_truthy(&(v)) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        pairp(ta) &&
        pairp(nth(2, head(ta))) &&
        (tail(nth(2, head(ta)))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_var_p(head(nth(2, head(ta))), v)))) {
        nth(1, head(ta))
    } else {
        None
    }
}

/// True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
pub fn xa_be_leaf_rw_word_of_p(ref_: Val, w: Val, q: Val) -> Val {
    if w.is_none() {
        None
    } else if (w == q) {
        true
    } else {
        let i = xa_be_leaf_rw_dop(ref_, w, "l.val.bits");
        (if al_truthy(&(i)) { xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), q) } else { None })
    }
}

/// Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
/// becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
pub fn xa_be_leaf_rw_r4_apply(ref_: Val, hn: Val, m: Val, word: Val) -> Val {
    let jn = nth(2, m);
    let jb = xa_be_leaf_rw_blk(ref_, jn);
    let pn = head(head(xa_be_leaf_rb_params(jb)));
    let r1 = xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(jn, None, xa_be_leaf_rb_insts(jb), xa_be_leaf_rb_term(jb), xa_be_leaf_rb_attrs(jb))
    );
    let r2 = xa_be_leaf_rw_set_term(
        r1,
        hn,
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, None]], None, None)
    );
    let r3 = xa_be_leaf_rw_rm_blks(r2, vec![nth(0, m), nth(1, m)]);
    xa_be_leaf_rw_log(xa_be_leaf_rw_subst(r3, pn, word), vec![sym("r4"), hn, jn])
}

/// Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
/// tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
/// head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
pub fn xa_be_leaf_rw_int_guard(ref_: Val, w: Val) -> Val {
    xa_be_leaf_rw_int_guard_ns(ref_, ref_.get("order"), w)
}

pub fn xa_be_leaf_rw_int_guard_ns(ref_: Val, ns: Val, w: Val) -> Val {
    if ns.is_none() {
        None
    } else {
        let m = xa_be_leaf_rw_int_guard_at(ref_, head(ns), w);
        if al_truthy(&(m)) {
            m
        } else {
            xa_be_leaf_rw_int_guard_ns(ref_, tail(ns), w)
        }
    }
}

pub fn xa_be_leaf_rw_int_guard_at(ref_: Val, hn: Val, w: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = (if (xa_be_leaf_rw_top(h) == "br") { xa_air_term_args(xa_be_leaf_rb_term(h)) } else { None });
    let g0 = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let gi = xa_be_leaf_rw_dop(ref_, g0, "l.eq");
    let tn = if (al_truthy(&(gi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(gi, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(gi, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tn, "l.and");
    let ok = if (al_truthy(&(ti)) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7))) &&
            al_truthy(&(xa_be_leaf_rw_word_eq_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)), w)))) {
        nth(1, nth(1, ta))
    } else {
        None
    };
    let n1 = (if al_truthy(&(ok)) { nth(1, nth(2, ta)) } else { None });
    let nb = (if al_truthy(&(n1)) { xa_be_leaf_rw_blk(ref_, n1) } else { None });
    let nta = if (al_truthy(&(nb)) && (xa_be_leaf_rw_top(nb) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(nb))
    } else {
        None
    };
    let g1 = (if al_truthy(&(nta)) { xa_be_leaf_rw_vname(head(nta)) } else { None });
    let g1i = xa_be_leaf_rw_dop(ref_, g1, "l.eq");
    let tr = (if al_truthy(&(nta)) { nth(1, nth(2, nta)) } else { None });
    let trb = (if al_truthy(&(tr)) { xa_be_leaf_rw_blk(ref_, tr) } else { None });
    if (al_truthy(&(g1i)) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), tn))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, 1), 6))) &&
        (nth(1, nth(1, nta)) == ok) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(1, nta))).is_none() &&
        (xa_be_leaf_rb_insts(nb) == vec![xa_be_leaf_rw_dinst(ref_, g1)]) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, n1, hn, 2))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, tr, n1, 2))) &&
        al_truthy(&(trb)) &&
        al_truthy(&(xa_be_leaf_rw_cold_p(trb))) &&
        xa_be_leaf_rb_insts(trb).is_none() &&
        al_truthy(&(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb)))) &&
        (xa_be_leaf_rw_nuses(ref_, g0) == 1) &&
        (xa_be_leaf_rw_nuses(ref_, g1) == 1)) {
        vec![hn, n1, tr, tn, g0, g1]
    } else {
        None
    }
}

/// True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
pub fn xa_be_leaf_rw_word_eq_p(ref_: Val, a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (a == b) {
        true
    } else {
        let ia = xa_be_leaf_rw_dop(ref_, a, "l.val.bits");
        let ib = xa_be_leaf_rw_dop(ref_, b, "l.val.bits");
        if al_truthy(&(ia)) {
            (if al_truthy(&(ib)) { (xa_be_leaf_rw_arg(ia, 0) == xa_be_leaf_rw_arg(ib, 0)) } else { None })
        } else {
            None
        }
    }
}

/// True when tm is exactly `(trap (sym type))`.
pub fn xa_be_leaf_rw_type_trap_p(tm: Val) -> Val {
    (
        (xa_air_term_op(tm).to_string() == "trap") &&
        (
            pairp(xa_air_term_args(tm)) &&
            (
                tail(xa_air_term_args(tm)).is_none() &&
                (xa_air_v_trap_kind_norm(head(xa_air_term_args(tm))) == "type")
            )
        )
    )
}

/// Delete, to a fixpoint, every pure instruction among names ns that became dead.
pub fn xa_be_leaf_rw_sweep(ref_: Val, ns: Val) -> Val {
    let r = xa_be_leaf_rw_sweep_pass(ref_, ns, None);
    if al_truthy(&(tail(r))) {
        xa_be_leaf_rw_sweep(head(r), ns)
    } else {
        head(r)
    }
}

pub fn xa_be_leaf_rw_sweep_pass(ref_: Val, ns: Val, chg: Val) -> Val {
    if ns.is_none() {
        cons(ref_, chg)
    } else {
        let i = xa_be_leaf_rw_dinst(ref_, head(ns));
        if (al_truthy(&(i)) &&
            al_truthy(&(xa_be_leaf_rw_pure_p(i))) &&
            al_truthy(&(xa_be_leaf_rw_all_dead_p(ref_, xa_be_x64_leaf_names(xa_air_inst_dsts(i), None))))) {
            xa_be_leaf_rw_sweep_pass(xa_be_leaf_rw_del_def(ref_, head(ns), sym("r10")), tail(ns), true)
        } else {
            xa_be_leaf_rw_sweep_pass(ref_, tail(ns), chg)
        }
    }
}

/// Every SSA name defined by an instruction in ref.
pub fn xa_be_leaf_rw_all_dsts(ref_: Val) -> Val {
    xa_be_leaf_rw_all_dsts_ns(ref_, ref_.get("order"), None)
}

pub fn xa_be_leaf_rw_all_dsts_ns(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else {
        xa_be_leaf_rw_all_dsts_ns(ref_, tail(ns), xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))), acc))
    }
}

/// True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
pub fn xa_be_leaf_rw_entry_pass_p(ref_: Val, pn: Val) -> Val {
    let en = head(ref_.get("order"));
    let j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, en)), pn, 0);
    if al_truthy(&(j)) {
        xa_be_leaf_rw_all_args_in_p(xa_be_leaf_rw_refs_to(ref_, en), j, vec![pn])
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_pidx(ps: Val, pn: Val, i: Val) -> Val {
    if ps.is_none() {
        None
    } else if (head(head(ps)) == pn) {
        i
    } else {
        xa_be_leaf_rw_pidx(tail(ps), pn, al_wrap((i + 1)))
    }
}

/// Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
/// `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
/// only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
/// `(words tags)` or 'fail.
pub fn xa_be_leaf_rw_u64_closure(ref_: Val, pset: Val, qs: Val, ws: Val, ts: Val) -> Val {
    if qs.is_none() {
        vec![ws, ts]
    } else {
        let r = xa_be_leaf_rw_u64_q(ref_, pset, head(qs), xa_be_leaf_rw_sites(ref_, head(qs)), ws, ts);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_u64_closure(ref_, pset, tail(qs), nth(0, r), nth(1, r))
        }
    }
}

pub fn xa_be_leaf_rw_u64_q(ref_: Val, pset: Val, q: Val, ss: Val, ws: Val, ts: Val) -> Val {
    if ss.is_none() {
        vec![ws, ts]
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(ins) } else { "" });
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, q, pset))) {
            xa_be_leaf_rw_u64_q(ref_, pset, q, tail(ss), ws, ts)
        } else if ((op == "call.rt") && (xa_be_leaf_rw_rt_sym(ins) == "rt_w1d_val_to_low_u64")) {
            xa_be_leaf_rw_u64_q(ref_, pset, q, tail(ss), ws, ts)
        } else if (op == "l.val.bits") {
            let tr = xa_be_leaf_rw_u64_w(ref_, xa_be_leaf_rw_d0(ins), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(ins)), ts);
            if al_eq(tr, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_u64_q(ref_, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), ws), tr)
            }
        } else {
            sym("fail")
        }
    }
}

pub fn xa_be_leaf_rw_u64_w(ref_: Val, w: Val, ss: Val, ts: Val) -> Val {
    if ss.is_none() {
        ts
    } else {
        let ins = nth(2, head(ss));
        let op = (if al_eq(nth(1, head(ss)), sym("inst")) { xa_be_leaf_rw_op(ins) } else { "" });
        if ((op == "l.and") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), w))) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 7))) &&
            al_truthy(&(xa_be_leaf_rw_tag_uses_ok_p(ref_, xa_be_leaf_rw_d0(ins))))) {
            xa_be_leaf_rw_u64_w(ref_, w, tail(ss), cons(xa_be_leaf_rw_d0(ins), ts))
        } else if ((op == "l.sar") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), w))) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 3)))) {
            xa_be_leaf_rw_u64_w(ref_, w, tail(ss), ts)
        } else {
            sym("fail")
        }
    }
}

pub fn xa_be_leaf_rw_tag_uses_ok_p(ref_: Val, tn: Val) -> Val {
    xa_be_leaf_rw_tag_sites_ok_p(xa_be_leaf_rw_sites(ref_, tn), tn)
}

pub fn xa_be_leaf_rw_tag_sites_ok_p(ss: Val, tn: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            if (xa_be_leaf_rw_op(i) == "l.eq") {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), tn))) {
                    al_or(
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0),
                        || xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 6)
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
    })) {
        xa_be_leaf_rw_tag_sites_ok_p(tail(ss), tn)
    } else {
        None
    }
}

/// Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
/// entry-guard head g0name.
pub fn xa_be_leaf_rw_diamond_heads(ref_: Val, q: Val, ns: Val, g0name: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let ta = (if (xa_be_leaf_rw_top(b) == "br") { xa_air_term_args(xa_be_leaf_rb_term(b)) } else { None });
        let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
        let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
        let ti = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
            xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)), "l.and")
        } else {
            None
        };
        let hit = if al_truthy(&(ti)) {
            if (!(c == g0name)) {
                xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)), q)
            } else {
                None
            }
        } else {
            None
        };
        xa_be_leaf_rw_diamond_heads(ref_, q, tail(ns), g0name, (if al_truthy(&(hit)) { cons(head(ns), acc) } else { acc }))
    }
}

/// Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
/// match exactly.
pub fn xa_be_leaf_rw_collapse_all(ref_: Val, qs: Val, g0name: Val) -> Val {
    if qs.is_none() {
        ref_
    } else {
        let r = xa_be_leaf_rw_collapse_q(ref_, head(qs), xa_be_leaf_rw_diamond_heads(ref_, head(qs), ref_.get("order"), g0name, None));
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_collapse_all(r, tail(qs), g0name)
        }
    }
}

pub fn xa_be_leaf_rw_collapse_q(ref_: Val, q: Val, heads: Val) -> Val {
    if heads.is_none() {
        ref_
    } else {
        let m = xa_be_leaf_rw_r4_match(ref_, head(heads), q);
        if m.is_none() {
            sym("fail")
        } else {
            xa_be_leaf_rw_collapse_q(xa_be_leaf_rw_r4_apply(ref_, head(heads), m, vec![sym("var"), q]), q, tail(heads))
        }
    }
}

/// True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
pub fn xa_be_leaf_rw_closure_empty_p(ref_: Val, qs: Val) -> Val {
    if qs.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_no_val_reads_p(xa_be_leaf_rw_sites(ref_, head(qs))))) {
        xa_be_leaf_rw_closure_empty_p(ref_, tail(qs))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_no_val_reads_p(ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if (al_eq(nth(1, head(ss)), sym("inst")) &&
        al_truthy(&(xa_be_x64_leaf_in_p(
            xa_be_leaf_rw_op(nth(2, head(ss))),
            vec!["l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx"]
        )))) {
        None
    } else {
        xa_be_leaf_rw_no_val_reads_p(tail(ss))
    }
}

/// Retype every name of qs (block or function parameters) to ty.
pub fn xa_be_leaf_rw_retype_all(ref_: Val, qs: Val, ty: Val) -> Val {
    if qs.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_retype_all(xa_be_leaf_rw_retype_param(ref_, head(qs), ty), tail(qs), ty)
    }
}

/// (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
/// pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
/// diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
/// tagged fallback tag).
pub fn xa_be_leaf_rw_r11_u64(ref_: Val, pn: Val) -> Val {
    let tg = ref_.get("tags").get(pn);
    let pset = if (((tg == "tagged-60-unsigned") || (tg == "tagged-61-signed")) &&
            al_truthy(&(xa_be_leaf_rw_entry_pass_p(ref_, pn)))) {
        xa_be_leaf_rw_pass_closure(ref_, vec![pn])
    } else {
        None
    };
    let cl = if al_truthy(&(pset)) {
        xa_be_leaf_rw_u64_closure(ref_, pset, pset, None, None)
    } else {
        sym("fail")
    };
    let g = (if al_eq(cl, sym("fail")) { None } else { xa_be_leaf_rw_u64_guard(ref_, pn, nth(0, cl)) });
    if (al_eq(cl, sym("fail")) || al_eq(g, sym("fail"))) {
        sym("fail")
    } else {
        let r1 = (if g.is_none() { ref_ } else { xa_be_leaf_rw_guard_fold_keep(ref_, g) });
        let r2 = xa_be_leaf_rw_collapse_all(r1, pset, (if al_truthy(&(g)) { nth(4, g) } else { None }));
        let r3 = if al_eq(r2, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_sweep(r2, xa_append_fast(
                xa_be_leaf_rw_tag_eqs(ref_, nth(1, cl), None),
                xa_append_fast(nth(1, cl), xa_be_leaf_rw_cdrs(nth(0, cl), None))
            ))
        };
        let r4 = (if al_eq(r3, sym("fail")) { sym("fail") } else { xa_be_leaf_rw_retype_all(r3, pset, "i64") });
        if (al_eq(r4, sym("fail")) || (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r4, pset)))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(r4, "tags", map_put(r4.get("tags"), pn, "raw-u64-mod")),
                    vec![sym("r11"), pn, "raw-u64-mod"]
                )
            )
        }
    }
}

pub fn xa_be_leaf_rw_cdrs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_leaf_rw_cdrs(tail(xs), cons(tail(head(xs)), acc))
    }
}

/// Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
pub fn xa_be_leaf_rw_tag_eqs(ref_: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_be_leaf_rw_tag_eqs(ref_, tail(ts), xa_append_fast(xa_be_leaf_rw_site_dsts(xa_be_leaf_rw_sites(ref_, head(ts))), acc))
    }
}

pub fn xa_be_leaf_rw_site_dsts(ss: Val) -> Val {
    xa_be_leaf_rw_site_dsts_acc(ss, None)
}

pub fn xa_be_leaf_rw_site_dsts_acc(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        reverse(acc)
    } else if al_eq(nth(1, head(ss)), sym("inst")) {
        xa_be_leaf_rw_site_dsts_acc(tail(ss), cons(xa_be_leaf_rw_d0(nth(2, head(ss))), acc))
    } else {
        xa_be_leaf_rw_site_dsts_acc(tail(ss), acc)
    }
}

/// The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
/// tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
pub fn xa_be_leaf_rw_u64_guard(ref_: Val, pn: Val, ws: Val) -> Val {
    xa_be_leaf_rw_u64_guard_ws(ref_, pn, ws, None)
}

pub fn xa_be_leaf_rw_u64_guard_ws(ref_: Val, pn: Val, ws: Val, found: Val) -> Val {
    if ws.is_none() {
        found
    } else {
        let g = (if (head(head(ws)) == pn) { xa_be_leaf_rw_int_guard(ref_, tail(head(ws))) } else { None });
        if (al_truthy(&(g)) && al_truthy(&(found)) && (!(nth(0, g) == nth(0, found)))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_u64_guard_ws(ref_, pn, tail(ws), (if al_truthy(&(g)) { g } else { found }))
        }
    }
}

/// Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
pub fn xa_be_leaf_rw_guard_fold_keep(ref_: Val, g: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, nth(0, g));
    if (h.is_none() || (!(xa_be_leaf_rw_top(h) == "br"))) {
        ref_
    } else {
        let ok = nth(1, xa_air_term_args(xa_be_leaf_rb_term(h)));
        let r1 = xa_be_leaf_rw_set_term(ref_, nth(0, g), xa_air_mk_term("jump", vec![ok], None, None));
        xa_be_leaf_rw_log(
            xa_be_leaf_rw_sweep(xa_be_leaf_rw_prune(r1), vec![nth(4, g), nth(3, g)]),
            vec![sym("guard"), nth(0, g)]
        )
    }
}

/// Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
/// reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
pub fn xa_be_leaf_rw_bool_closure(ref_: Val, pset: Val, qs: Val, acc: Val) -> Val {
    if qs.is_none() {
        acc
    } else {
        let r = xa_be_leaf_rw_bool_q(ref_, pset, head(qs), xa_be_leaf_rw_sites(ref_, head(qs)), acc);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_bool_closure(ref_, pset, tail(qs), r)
        }
    }
}

pub fn xa_be_leaf_rw_bool_q(ref_: Val, pset: Val, q: Val, ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, q, pset))) {
            xa_be_leaf_rw_bool_q(ref_, pset, q, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("term")) && (xa_air_term_op(ins).to_string() == "ret")) {
            xa_be_leaf_rw_bool_q(ref_, pset, q, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(ins) == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_truthy_sites_p(xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(ins)), xa_be_leaf_rw_d0(ins))))) {
            xa_be_leaf_rw_bool_q(ref_, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), acc))
        } else {
            sym("fail")
        }
    }
}

pub fn xa_be_leaf_rw_truthy_sites_p(ss: Val, w: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            if ((xa_be_leaf_rw_op(i) == "l.eq") || (xa_be_leaf_rw_op(i) == "l.ne")) {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7)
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
        xa_be_leaf_rw_truthy_sites_p(tail(ss), w)
    } else {
        None
    }
}

/// Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
/// words (R7 consumers).
pub fn xa_be_leaf_rw_truthy_rewrite(ref_: Val, ws: Val) -> Val {
    if ws.is_none() {
        ref_
    } else {
        let q = head(head(ws));
        let w = tail(head(ws));
        let r1 = xa_be_leaf_rw_truthy_sites(ref_, xa_be_leaf_rw_sites(ref_, w), q);
        xa_be_leaf_rw_truthy_rewrite(xa_be_leaf_rw_del_def(r1, w, sym("r7")), tail(ws))
    }
}

pub fn xa_be_leaf_rw_truthy_sites(ref_: Val, ss: Val, q: Val) -> Val {
    if ss.is_none() {
        ref_
    } else {
        let i = nth(2, head(ss));
        let ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            vec![vec![sym("var"), q], vec![sym("imm-i"), 0]],
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            xa_air_inst_attrs(i)
        );
        xa_be_leaf_rw_truthy_sites(xa_be_leaf_rw_repl_inst(ref_, nth(0, head(ss)), i, ni), tail(ss), q)
    }
}

/// (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
/// (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
/// (sort `val-bool`).
pub fn xa_be_leaf_rw_r11_bool(ref_: Val, pn: Val) -> Val {
    let tg = ref_.get("tags").get(pn);
    let pset = if ((tg == "val-bool-pending") && al_truthy(&(xa_be_leaf_rw_entry_pass_p(ref_, pn)))) {
        xa_be_leaf_rw_pass_closure(ref_, vec![pn])
    } else {
        None
    };
    let ws = if al_truthy(&(pset)) {
        xa_be_leaf_rw_bool_closure(ref_, pset, pset, None)
    } else {
        sym("fail")
    };
    if al_eq(ws, sym("fail")) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_truthy_rewrite(ref_, ws), pset, "i64");
        if (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r1, pset))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(map_put(r1, "tags", map_put(r1.get("tags"), pn, "raw-bool")), "vb", xa_be_leaf_rw_set_add(r1.get("vb"), pset)),
                    vec![sym("r11"), pn, "raw-bool"]
                )
            )
        }
    }
}

/// Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
pub fn xa_be_leaf_rw_bool_word_canon(ref_: Val, pset: Val, o: Val) -> Val {
    let wn = xa_be_leaf_rw_vname(o);
    let wi = (if al_truthy(&(wn)) { xa_be_leaf_rw_dop(ref_, wn, "l.val.bits") } else { None });
    let vn = (if al_truthy(&(wi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) } else { None });
    if vn.is_none() {
        None
    } else if al_truthy(&(member(vn, pset))) {
        vec![sym("var"), vn]
    } else {
        xa_be_leaf_rw_bool_const(ref_, vn)
    }
}

/// True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
/// equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
pub fn xa_be_leaf_rw_bool_word_ok_p(ref_: Val, pset: Val, ss: Val, w: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        let op = (if al_eq(nth(1, head(ss)), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let a0 = (if pairp(xa_air_inst_args(i)) { xa_be_leaf_rw_arg(i, 0) } else { None });
        let a1 = if (pairp(xa_air_inst_args(i)) && pairp(tail(xa_air_inst_args(i)))) {
            xa_be_leaf_rw_arg(i, 1)
        } else {
            None
        };
        if ((op == "l.eq") || (op == "l.ne")) {
            al_or(
                if al_truthy(&(xa_be_leaf_rw_var_p(a0, w))) {
                    al_or(
                        xa_be_leaf_rw_imm_p(a1, 7),
                        || (!((xa_be_leaf_rw_bool_word_canon(ref_, pset, a1)).is_none()))
                    )
                } else {
                    None
                },
                || if al_truthy(&(xa_be_leaf_rw_var_p(a1, w))) {
                    al_or(
                        xa_be_leaf_rw_imm_p(a0, 7),
                        || (!((xa_be_leaf_rw_bool_word_canon(ref_, pset, a0)).is_none()))
                    )
                } else {
                    None
                }
            )
        } else {
            None
        }
    })) {
        xa_be_leaf_rw_bool_word_ok_p(ref_, pset, tail(ss), w)
    } else {
        None
    }
}

/// Rewrite every truthiness or bool-eq read of words ws (`(q . w)`) to canonical `{0, 1}` comparisons and delete the
/// words (R7 consumers).
pub fn xa_be_leaf_rw_bool_words_rw(ref_: Val, pset: Val, ws: Val) -> Val {
    if ws.is_none() {
        ref_
    } else {
        let q = head(head(ws));
        let w = tail(head(ws));
        let r1 = xa_be_leaf_rw_bool_word_sites(ref_, pset, xa_be_leaf_rw_sites(ref_, w), q, w);
        xa_be_leaf_rw_bool_words_rw(xa_be_leaf_rw_del_def(r1, w, sym("r7")), pset, tail(ws))
    }
}

pub fn xa_be_leaf_rw_bool_word_sites(ref_: Val, pset: Val, ss: Val, q: Val, w: Val) -> Val {
    if ss.is_none() {
        ref_
    } else {
        let i = nth(2, head(ss));
        let a0 = xa_be_leaf_rw_arg(i, 0);
        let a1 = xa_be_leaf_rw_arg(i, 1);
        let na0 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a0, q, w);
        let na1 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a1, q, w);
        let ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            vec![na0, na1],
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            xa_air_inst_attrs(i)
        );
        xa_be_leaf_rw_bool_word_sites(xa_be_leaf_rw_repl_inst(ref_, nth(0, head(ss)), i, ni), pset, tail(ss), q, w)
    }
}

pub fn xa_be_leaf_rw_bool_op_rw(ref_: Val, pset: Val, o: Val, q: Val, w: Val) -> Val {
    if al_truthy(&(xa_be_leaf_rw_var_p(o, w))) {
        vec![sym("var"), q]
    } else if al_truthy(&(xa_be_leaf_rw_imm_p(o, 7))) {
        vec![sym("imm-i"), 0]
    } else if al_truthy(&({
        let c = xa_be_leaf_rw_bool_word_canon(ref_, pset, o);
        (if al_truthy(&(c)) { al_eq(head(c), sym("imm-i")) } else { None })
    })) {
        xa_be_leaf_rw_bool_word_canon(ref_, pset, o)
    } else {
        o
    }
}

/// Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
pub fn xa_be_leaf_rw_bool_closure_ext(ref_: Val, pset: Val, qs: Val, acc: Val) -> Val {
    if qs.is_none() {
        acc
    } else {
        let r = xa_be_leaf_rw_bool_q_ext(ref_, pset, head(qs), xa_be_leaf_rw_sites(ref_, head(qs)), acc);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_bool_closure_ext(ref_, pset, tail(qs), r)
        }
    }
}

pub fn xa_be_leaf_rw_bool_q_ext(ref_: Val, pset: Val, q: Val, ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, q, pset))) {
            xa_be_leaf_rw_bool_q_ext(ref_, pset, q, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("term")) && (xa_air_term_op(ins).to_string() == "ret")) {
            xa_be_leaf_rw_bool_q_ext(ref_, pset, q, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(ins) == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_bool_word_ok_p(ref_, pset, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(ins)), xa_be_leaf_rw_d0(ins))))) {
            xa_be_leaf_rw_bool_q_ext(ref_, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), acc))
        } else {
            sym("fail")
        }
    }
}

/// Pending `bool` parameters of ref.
pub fn xa_be_leaf_rw_pending_bool(ref_: Val, ps: Val) -> Val {
    xa_be_leaf_rw_pending_bool_acc(ref_, ps, None)
}

pub fn xa_be_leaf_rw_pending_bool_acc(ref_: Val, ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (ref_.get("tags").get(head(head(ps))) == "val-bool-pending") {
        xa_be_leaf_rw_pending_bool_acc(ref_, tail(ps), cons(head(head(ps)), acc))
    } else {
        xa_be_leaf_rw_pending_bool_acc(ref_, tail(ps), acc)
    }
}

pub fn xa_be_leaf_rw_all_entry_pass_p(ref_: Val, ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_entry_pass_p(ref_, head(ps)))) {
        xa_be_leaf_rw_all_entry_pass_p(ref_, tail(ps))
    } else {
        None
    }
}

/// (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
/// `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
pub fn xa_be_leaf_rw_r11_bool_joint(ref_: Val) -> Val {
    let bpend = xa_be_leaf_rw_pending_bool(ref_, ref_.get("params"));
    let pset = if (pairp(bpend) && al_truthy(&(xa_be_leaf_rw_all_entry_pass_p(ref_, bpend)))) {
        xa_be_leaf_rw_pass_closure(ref_, bpend)
    } else {
        None
    };
    let ws = if al_truthy(&(pset)) {
        xa_be_leaf_rw_bool_closure_ext(ref_, pset, pset, None)
    } else {
        sym("fail")
    };
    if al_eq(ws, sym("fail")) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_bool_words_rw(ref_, pset, ws), pset, "i64");
        if (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r1, pset))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(map_put(r1, "tags", xa_be_leaf_rw_tag_all(r1.get("tags"), bpend, "raw-bool")), "vb", xa_be_leaf_rw_set_add(r1.get("vb"), pset)),
                    vec![sym("r11"), bpend, "raw-bool"]
                )
            )
        }
    }
}

pub fn xa_be_leaf_rw_set_add(m: Val, xs: Val) -> Val {
    if xs.is_none() {
        if m.is_none() {
            HashMap::new()
        } else {
            m
        }
    } else {
        xa_be_leaf_rw_set_add(map_put((if m.is_none() { HashMap::new() } else { m }), head(xs), true), tail(xs))
    }
}

/// f64-typed operand check: an `f64` SSA value of ref.
pub fn xa_be_leaf_rw_f64_var_p(ref_: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if al_truthy(&(n)) {
        {
            let d = xa_be_leaf_rw_def(ref_, n);
            if d.is_none() {
                None
            } else if al_eq(tail(d), sym("param")) {
                ((xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, head(d))), n))).to_string() == "f64")
            } else {
                (xa_be_leaf_rw_dty(tail(d)) == "f64")
            }
        }
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_find_param(ps: Val, n: Val) -> Val {
    if ps.is_none() {
        None
    } else if (head(head(ps)) == n) {
        head(ps)
    } else {
        xa_be_leaf_rw_find_param(tail(ps), n)
    }
}

/// Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
/// `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
/// `b = call.rt rt_f64_box r`.
pub fn xa_be_leaf_rw_boxes(ref_: Val) -> Val {
    xa_be_leaf_rw_boxes_ns(ref_, ref_.get("order"), None)
}

pub fn xa_be_leaf_rw_boxes_ns(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_boxes_ns(ref_, tail(ns), xa_be_leaf_rw_boxes_is(ref_, head(ns), xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))), acc))
    }
}

pub fn xa_be_leaf_rw_boxes_is(ref_: Val, bn: Val, is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        let i = head(is);
        let op = xa_be_leaf_rw_op(i);
        if ((xa_be_leaf_rw_rt_sym(i) == "rt_f64_box") &&
            (xa_list_len(xa_air_inst_args(i)) == 2) &&
            al_truthy(&(xa_be_leaf_rw_f64_var_p(ref_, xa_be_leaf_rw_arg(i, 1))))) {
            xa_be_leaf_rw_boxes_is(ref_, bn, tail(is), cons(vec![xa_be_leaf_rw_d0(i), xa_be_leaf_rw_arg(i, 1), vec![i], bn], acc))
        } else if ((op == "l.alloc") &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 0), 16))) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 4312)))) {
            let m = xa_be_leaf_rw_box_tail(ref_, xa_be_leaf_rw_d0(i), tail(is), None);
            xa_be_leaf_rw_boxes_is(ref_, bn, tail(is), if al_truthy(&(m)) {
                cons(vec![nth(0, m), nth(1, m), cons(i, nth(2, m)), bn], acc)
            } else {
                acc
            })
        } else {
            xa_be_leaf_rw_boxes_is(ref_, bn, tail(is), acc)
        }
    }
}

pub fn xa_be_leaf_rw_box_tail(ref_: Val, p: Val, is: Val, st: Val) -> Val {
    if is.is_none() {
        None
    } else if (st.is_none() &&
        (xa_be_leaf_rw_op(head(is)) == "l.store") &&
        (xa_list_len(xa_air_inst_args(head(is))) == 4) &&
        al_truthy(&(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(head(is), 0), "f64"))) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(is), 1), p))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is), 2), 8))) &&
        al_truthy(&(xa_be_leaf_rw_f64_var_p(ref_, xa_be_leaf_rw_arg(head(is), 3))))) {
        xa_be_leaf_rw_box_tail(ref_, p, tail(is), head(is))
    } else if (al_truthy(&(st)) &&
        (xa_be_leaf_rw_op(head(is)) == "l.tag") &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(is), 0), p))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is), 1), 5))) &&
        (xa_be_leaf_rw_nuses(ref_, p) == 2)) {
        vec![xa_be_leaf_rw_d0(head(is)), xa_be_leaf_rw_arg(st, 3), vec![st, head(is)]]
    } else {
        xa_be_leaf_rw_box_tail(ref_, p, tail(is), st)
    }
}

/// Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
/// then promoted `f64` selects and block parameters to a fixpoint.
pub fn xa_be_leaf_rw_f64_admit(ref_: Val, fpend: Val, boxes: Val) -> Val {
    xa_be_leaf_rw_f64_promote(ref_, xa_be_leaf_rw_f64_admit_boxes(boxes, xa_be_leaf_rw_f64_admit_ps(fpend, HashMap::new())))
}

pub fn xa_be_leaf_rw_f64_admit_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_be_leaf_rw_f64_admit_ps(tail(ps), map_put(m, head(ps), vec![sym("var"), head(ps)]))
    }
}

pub fn xa_be_leaf_rw_f64_admit_boxes(bs: Val, m: Val) -> Val {
    if bs.is_none() {
        m
    } else {
        xa_be_leaf_rw_f64_admit_boxes(tail(bs), map_put(m, nth(0, head(bs)), nth(1, head(bs))))
    }
}

pub fn xa_be_leaf_rw_f64_promote(ref_: Val, adm: Val) -> Val {
    let adm1 = xa_be_leaf_rw_f64_promote_ns(ref_, ref_.get("order"), adm);
    if (adm1.len() == adm.len()) {
        adm
    } else {
        xa_be_leaf_rw_f64_promote(ref_, adm1)
    }
}

pub fn xa_be_leaf_rw_f64_promote_ns(ref_: Val, ns: Val, adm: Val) -> Val {
    if ns.is_none() {
        adm
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let adm1 = xa_be_leaf_rw_f64_promote_is(xa_be_leaf_rb_insts(b), adm);
        let a2 = if (head(ns) == head(ref_.get("order"))) {
            adm1
        } else {
            xa_be_leaf_rw_f64_promote_ps(xa_be_leaf_rb_params(b), 0, xa_be_leaf_rw_refs_to(ref_, head(ns)), adm1)
        };
        xa_be_leaf_rw_f64_promote_ns(ref_, tail(ns), a2)
    }
}

pub fn xa_be_leaf_rw_f64_promote_is(is: Val, adm: Val) -> Val {
    if is.is_none() {
        adm
    } else if ((xa_be_leaf_rw_op(head(is)) == "l.select") &&
        (xa_be_leaf_rw_dty(head(is)) == "val") &&
        (!adm.contains_key(xa_be_leaf_rw_d0(head(is)))) &&
        al_truthy(&(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is), 1)))) &&
        adm.contains_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is), 1))) &&
        al_truthy(&(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is), 2)))) &&
        adm.contains_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is), 2)))) {
        xa_be_leaf_rw_f64_promote_is(tail(is), map_put(adm, xa_be_leaf_rw_d0(head(is)), vec![sym("var"), xa_be_leaf_rw_d0(head(is))]))
    } else {
        xa_be_leaf_rw_f64_promote_is(tail(is), adm)
    }
}

pub fn xa_be_leaf_rw_f64_promote_ps(ps: Val, j: Val, rs: Val, adm: Val) -> Val {
    if ps.is_none() {
        adm
    } else if (pairp(rs) &&
        (xa_air_v_param_type(head(ps)).to_string() == "val") &&
        (!adm.contains_key(head(head(ps)))) &&
        al_truthy(&(xa_be_leaf_rw_all_args_in_p(rs, j, map_keys(adm))))) {
        xa_be_leaf_rw_f64_promote_ps(tail(ps), al_wrap((j + 1)), rs, map_put(adm, head(head(ps)), vec![sym("var"), head(head(ps))]))
    } else {
        xa_be_leaf_rw_f64_promote_ps(tail(ps), al_wrap((j + 1)), rs, adm)
    }
}

/// Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
/// `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
pub fn xa_be_leaf_rw_f64_trues(ref_: Val, adm: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else {
        xa_be_leaf_rw_f64_trues(ref_, adm, tail(ns), xa_be_leaf_rw_f64_trues_is(ref_, adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))), acc))
    }
}

pub fn xa_be_leaf_rw_f64_trues_is(ref_: Val, adm: Val, is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        xa_be_leaf_rw_f64_trues_is(ref_, adm, tail(is), if al_truthy(&(xa_be_leaf_rw_f64_true_p(ref_, adm, head(is)))) {
            cons(xa_be_leaf_rw_d0(head(is)), acc)
        } else {
            acc
        })
    }
}

pub fn xa_be_leaf_rw_f64_true_p(ref_: Val, adm: Val, i: Val) -> Val {
    if (xa_be_leaf_rw_op(i) == "l.eq") {
        {
            let t1 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)), "l.and");
            if al_truthy(&(t1)) {
                (if (al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 5))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, 1), 7)))) { {
                    let w = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, 0)), "l.val.bits");
                    if al_truthy(&(w)) {
                        xa_be_leaf_rw_f64_base_p(ref_, adm, xa_be_leaf_rw_arg(w, 0))
                    } else {
                        None
                    }
                } } else { (if (al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 216))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, 1), 248)))) { {
                    let h = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, 0)), "l.load");
                    (if al_truthy(&(h)) { xa_be_leaf_rw_hdr_load_p(ref_, adm, h) } else { None })
                } } else { None }) })
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
pub fn xa_be_leaf_rw_f64_base_p(ref_: Val, adm: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if n.is_none() {
        None
    } else if adm.contains_key(n) {
        true
    } else {
        let r = xa_be_leaf_rw_dop(ref_, n, "h.refine");
        if al_truthy(&(r)) {
            adm.contains_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(r, 0)))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_hdr_load_p(ref_: Val, adm: Val, h: Val) -> Val {
    if al_truthy(&(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, 0), "i64"))) {
        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 2), -5))) {
            if (xa_list_len(xa_air_inst_args(h)) == 3) {
                xa_be_leaf_rw_f64_base_p(ref_, adm, xa_be_leaf_rw_arg(h, 1))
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

pub fn xa_be_leaf_rw_pay_load_p(ref_: Val, adm: Val, h: Val) -> Val {
    if (xa_be_leaf_rw_op(h) == "l.load") {
        if al_truthy(&(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, 0), "f64"))) {
            if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 2), 3))) {
                if (xa_list_len(xa_air_inst_args(h)) == 3) {
                    xa_be_leaf_rw_f64_base_p(ref_, adm, xa_be_leaf_rw_arg(h, 1))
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

/// Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
/// parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
pub fn xa_be_leaf_rw_fold_trues(ref_: Val, trues: Val, fuel: Val) -> Val {
    let r1 = xa_be_leaf_rw_prune(xa_be_leaf_rw_fold_trues_ns(ref_, ref_.get("order"), trues));
    let trues1 = xa_be_leaf_rw_true_params(r1, tail(r1.get("order")), trues);
    if ((fuel <= 0) || (xa_list_len(trues1) == xa_list_len(trues))) {
        r1
    } else {
        xa_be_leaf_rw_fold_trues(r1, trues1, al_wrap((fuel - 1)))
    }
}

pub fn xa_be_leaf_rw_fold_trues_ns(ref_: Val, ns: Val, trues: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let ta = (if (xa_be_leaf_rw_top(b) == "br") { xa_air_term_args(xa_be_leaf_rb_term(b)) } else { None });
        let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
        xa_be_leaf_rw_fold_trues_ns(if (al_truthy(&(c)) && al_truthy(&(member(c, trues)))) {
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_set_term(ref_, head(ns), xa_air_mk_term("jump", vec![nth(1, ta)], None, None)),
                vec![sym("r11f"), head(ns)]
            )
        } else {
            ref_
        }, tail(ns), trues)
    }
}

pub fn xa_be_leaf_rw_true_params(ref_: Val, ns: Val, trues: Val) -> Val {
    if ns.is_none() {
        trues
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let rs = xa_be_leaf_rw_refs_to(ref_, head(ns));
        xa_be_leaf_rw_true_params(ref_, tail(ns), xa_be_leaf_rw_true_ps(xa_be_leaf_rb_params(b), 0, rs, trues))
    }
}

pub fn xa_be_leaf_rw_true_ps(ps: Val, j: Val, rs: Val, trues: Val) -> Val {
    if ps.is_none() {
        trues
    } else if (pairp(rs) &&
        (xa_air_v_param_type(head(ps)).to_string() == "b1") &&
        (!(al_truthy(&(member(head(head(ps)), trues))))) &&
        al_truthy(&(xa_be_leaf_rw_all_args_in_p(rs, j, trues)))) {
        xa_be_leaf_rw_true_ps(tail(ps), al_wrap((j + 1)), rs, cons(head(head(ps)), trues))
    } else {
        xa_be_leaf_rw_true_ps(tail(ps), al_wrap((j + 1)), rs, trues)
    }
}

/// Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
/// value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
/// `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
pub fn xa_be_leaf_rw_f64_sites(ref_: Val, adm: Val, trues: Val, a: Val, ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, a, map_keys(adm)))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("term")) &&
            (xa_air_term_op(i).to_string() == "ret") &&
            (ref_.get("cret") == "f64")) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), acc)
        } else if ((op == "l.select") &&
            adm.contains_key(xa_be_leaf_rw_d0(i)) &&
            (!(al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), a)))))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), acc)
        } else if ((op == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_tagword_ok_p(ref_, trues, xa_be_leaf_rw_d0(i))))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), cons(i, acc))
        } else if ((op == "h.refine") &&
            al_truthy(&(xa_be_leaf_rw_refine_ok_p(ref_, adm, trues, xa_be_leaf_rw_d0(i))))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), cons(i, acc))
        } else if ((op == "l.load") &&
            al_truthy(&(xa_be_leaf_rw_hdr_load_p(ref_, adm, i))) &&
            al_truthy(&(xa_be_leaf_rw_hdr_uses_ok_p(ref_, trues, xa_be_leaf_rw_d0(i))))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), cons(i, acc))
        } else if ((op == "l.load") && al_truthy(&(xa_be_leaf_rw_pay_load_p(ref_, adm, i)))) {
            xa_be_leaf_rw_f64_sites(ref_, adm, trues, a, tail(ss), cons(i, acc))
        } else {
            sym("fail")
        }
    }
}

/// A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
pub fn xa_be_leaf_rw_tagword_ok_p(ref_: Val, trues: Val, w: Val) -> Val {
    xa_be_leaf_rw_chain_ok_p(ref_, trues, xa_be_leaf_rw_sites(ref_, w), w, 7)
}

/// A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
pub fn xa_be_leaf_rw_hdr_uses_ok_p(ref_: Val, trues: Val, h: Val) -> Val {
    xa_be_leaf_rw_chain_ok_p(ref_, trues, xa_be_leaf_rw_sites(ref_, h), h, 248)
}

pub fn xa_be_leaf_rw_chain_ok_p(ref_: Val, trues: Val, ss: Val, w: Val, mask: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            if (xa_be_leaf_rw_op(i) == "l.and") {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), mask))) {
                        xa_be_leaf_rw_true_uses_ok_p(ref_, trues, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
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
        xa_be_leaf_rw_chain_ok_p(ref_, trues, tail(ss), w, mask)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_true_uses_ok_p(ref_: Val, trues: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if (al_eq(nth(1, head(ss)), sym("inst")) &&
        al_truthy(&(member(xa_be_leaf_rw_d0(nth(2, head(ss))), trues))) &&
        al_truthy(&(xa_be_leaf_rw_true_edge_uses_ok_p(ref_, trues, xa_be_leaf_rw_d0(nth(2, head(ss))))))) {
        xa_be_leaf_rw_true_uses_ok_p(ref_, trues, tail(ss))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_true_edge_uses_ok_p(ref_: Val, trues: Val, c: Val) -> Val {
    xa_be_leaf_rw_true_edge_sites_p(ref_, trues, xa_be_leaf_rw_sites(ref_, c), c)
}

pub fn xa_be_leaf_rw_true_edge_sites_p(ref_: Val, trues: Val, ss: Val, c: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, head(ss), c, trues))) {
        xa_be_leaf_rw_true_edge_sites_p(ref_, trues, tail(ss), c)
    } else {
        None
    }
}

/// An `h.refine` alias read only by header and payload loads.
pub fn xa_be_leaf_rw_refine_ok_p(ref_: Val, adm: Val, trues: Val, r: Val) -> Val {
    xa_be_leaf_rw_refine_sites_p(ref_, adm, trues, xa_be_leaf_rw_sites(ref_, r))
}

pub fn xa_be_leaf_rw_refine_sites_p(ref_: Val, adm: Val, trues: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            al_or(
                if al_truthy(&(xa_be_leaf_rw_hdr_load_p(ref_, adm, i))) {
                    if (xa_be_leaf_rw_op(i) == "l.load") {
                        xa_be_leaf_rw_hdr_uses_ok_p(ref_, trues, xa_be_leaf_rw_d0(i))
                    } else {
                        None
                    }
                } else {
                    None
                },
                || xa_be_leaf_rw_pay_load_p(ref_, adm, i)
            )
        } else {
            None
        }
    })) {
        xa_be_leaf_rw_refine_sites_p(ref_, adm, trues, tail(ss))
    } else {
        None
    }
}

/// Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
pub fn xa_be_leaf_rw_f64_classify(ref_: Val, adm: Val, trues: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let r = xa_be_leaf_rw_f64_sites(ref_, adm, trues, head(ks), xa_be_leaf_rw_sites(ref_, head(ks)), acc);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_f64_classify(ref_, adm, trues, tail(ks), r)
        }
    }
}

/// Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
pub fn xa_be_leaf_rw_f64_payload(ref_: Val, adm: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if adm.contains_key(n) {
        adm.get(n)
    } else {
        adm.get(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(xa_be_leaf_rw_dop(ref_, n, "h.refine"), 0)))
    }
}

/// Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
/// incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
/// payload, and admitted selects / parameters retyped to `f64`.
pub fn xa_be_leaf_rw_f64_apply(ref_: Val, adm: Val, trues: Val, boxes: Val, rule: Val) -> Val {
    let r1 = xa_be_leaf_rw_f64_payloads(ref_, adm, ref_.get("order"));
    let r2 = xa_be_leaf_rw_prune_true_params(r1, trues, tail(r1.get("order")));
    let r3 = xa_be_leaf_rw_f64_del_chains(r2, adm);
    let r4 = xa_be_leaf_rw_f64_del_boxes(r3, boxes);
    let r5 = xa_be_leaf_rw_f64_retype(r4, map_keys(adm));
    r5
}

pub fn xa_be_leaf_rw_f64_payloads(ref_: Val, adm: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_f64_payloads(xa_be_leaf_rw_f64_payloads_is(ref_, adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns)))), adm, tail(ns))
    }
}

pub fn xa_be_leaf_rw_f64_payloads_is(ref_: Val, adm: Val, is: Val) -> Val {
    if is.is_none() {
        ref_
    } else if al_truthy(&(xa_be_leaf_rw_pay_load_p(ref_, adm, head(is)))) {
        let f = xa_be_leaf_rw_d0(head(is));
        let pl = xa_be_leaf_rw_f64_payload(ref_, adm, xa_be_leaf_rw_arg(head(is), 1));
        xa_be_leaf_rw_f64_payloads_is(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, f, pl), f, sym("r11f")), adm, tail(is))
    } else {
        xa_be_leaf_rw_f64_payloads_is(ref_, adm, tail(is))
    }
}

pub fn xa_be_leaf_rw_prune_true_params(ref_: Val, trues: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_prune_true_params(xa_be_leaf_rw_prune_tps(ref_, head(ns), trues, 0), trues, tail(ns))
    }
}

pub fn xa_be_leaf_rw_prune_tps(ref_: Val, bn: Val, trues: Val, j: Val) -> Val {
    let ps = xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, bn));
    if (j >= xa_list_len(ps)) {
        ref_
    } else if (al_truthy(&(member(head(nth(j, ps)), trues))) &&
        (xa_be_leaf_rw_nuses(ref_, head(nth(j, ps))) == 0)) {
        let r = xa_be_leaf_rw_r10p(ref_, bn, j);
        if al_eq(r, sym("fail")) {
            ref_
        } else {
            xa_be_leaf_rw_prune_tps(r, bn, trues, j)
        }
    } else {
        xa_be_leaf_rw_prune_tps(ref_, bn, trues, al_wrap((j + 1)))
    }
}

/// Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
pub fn xa_be_leaf_rw_f64_del_chains(ref_: Val, adm: Val) -> Val {
    let r = xa_be_leaf_rw_f64_del_pass(ref_, adm, xa_be_leaf_rw_all_dsts(ref_), None);
    if al_truthy(&(tail(r))) {
        xa_be_leaf_rw_f64_del_chains(head(r), adm)
    } else {
        head(r)
    }
}

pub fn xa_be_leaf_rw_f64_del_pass(ref_: Val, adm: Val, ns: Val, chg: Val) -> Val {
    if ns.is_none() {
        cons(ref_, chg)
    } else {
        let i = xa_be_leaf_rw_dinst(ref_, head(ns));
        if (al_truthy(&(i)) &&
            (xa_be_leaf_rw_nuses(ref_, head(ns)) == 0) &&
            al_truthy(&(xa_be_leaf_rw_f64_chain_inst_p(ref_, adm, i)))) {
            xa_be_leaf_rw_f64_del_pass(xa_be_leaf_rw_del_def(ref_, head(ns), sym("r11f")), adm, tail(ns), true)
        } else {
            xa_be_leaf_rw_f64_del_pass(ref_, adm, tail(ns), chg)
        }
    }
}

pub fn xa_be_leaf_rw_f64_chain_inst_p(ref_: Val, adm: Val, i: Val) -> Val {
    let op = xa_be_leaf_rw_op(i);
    al_or(
        (if (op == "l.load") { xa_be_leaf_rw_hdr_load_p(ref_, adm, i) } else { None }),
        || if ((op == "h.refine") && adm.contains_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)))) {
            true
        } else {
            if ((op == "l.val.bits") && adm.contains_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)))) {
                true
            } else {
                if ((op == "l.and") || (op == "l.eq")) {
                    if al_truthy(&(xa_be_leaf_rw_pure_p(i))) {
                        {
                            let s = xa_be_leaf_rw_dinst(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)));
                            (if al_truthy(&(s)) { xa_be_leaf_rw_f64_chain_inst_p(ref_, adm, s) } else { None })
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    )
}

pub fn xa_be_leaf_rw_f64_del_boxes(ref_: Val, bs: Val) -> Val {
    if bs.is_none() {
        ref_
    } else {
        let b = xa_be_leaf_rw_box_named(xa_be_leaf_rw_boxes(ref_), nth(0, head(bs)));
        let r1 = (if al_truthy(&(b)) { xa_be_leaf_rw_subst(ref_, nth(0, b), nth(1, b)) } else { ref_ });
        let r2 = if al_truthy(&(b)) {
            xa_be_leaf_rw_del_insts(r1, nth(3, b), xa_be_leaf_rw_box_insts(r1, nth(3, b), nth(2, b)))
        } else {
            r1
        };
        xa_be_leaf_rw_f64_del_boxes(xa_be_leaf_rw_log(r2, vec![sym("r5f"), nth(0, head(bs))]), tail(bs))
    }
}

/// Box record named bn among bs, or nil.
pub fn xa_be_leaf_rw_box_named(bs: Val, bn: Val) -> Val {
    if bs.is_none() {
        None
    } else if (nth(0, head(bs)) == bn) {
        head(bs)
    } else {
        xa_be_leaf_rw_box_named(tail(bs), bn)
    }
}

/// Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
pub fn xa_be_leaf_rw_box_insts(ref_: Val, bn: Val, is: Val) -> Val {
    is
}

pub fn xa_be_leaf_rw_del_insts(ref_: Val, bn: Val, is: Val) -> Val {
    if is.is_none() {
        ref_
    } else {
        let b = xa_be_leaf_rw_blk(ref_, bn);
        xa_be_leaf_rw_del_insts(xa_be_leaf_rw_log(
            xa_be_leaf_rw_put_blk(
                ref_,
                xa_be_leaf_rb_mk(
                    bn,
                    xa_be_leaf_rb_params(b),
                    xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), head(is), None),
                    xa_be_leaf_rb_term(b),
                    xa_be_leaf_rb_attrs(b)
                )
            ),
            vec![sym("r5f"), bn, xa_be_leaf_rw_d0(head(is)), xa_be_leaf_rw_op(head(is))]
        ), bn, tail(is))
    }
}

pub fn xa_be_leaf_rw_f64_retype(ref_: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let d = xa_be_leaf_rw_def(ref_, head(ks));
        xa_be_leaf_rw_f64_retype((if d.is_none() { ref_ } else { (if al_eq(tail(d), sym("param")) { xa_be_leaf_rw_retype_param(ref_, head(ks), "f64") } else { (if (xa_be_leaf_rw_op(tail(d)) == "l.select") { xa_be_leaf_rw_retype_dst(ref_, head(ks), "f64", None) } else { ref_ }) }) }), tail(ks))
    }
}

/// Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
/// with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
/// under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
/// the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
/// its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
/// `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
pub fn xa_be_leaf_rw_f64_tx(ref_: Val, fpend: Val, rule: Val) -> Val {
    let boxes = xa_be_leaf_rw_boxes(ref_);
    let adm = xa_be_leaf_rw_f64_admit(ref_, fpend, boxes);
    let trues = xa_be_leaf_rw_f64_trues(ref_, adm, ref_.get("order"), None);
    if (fpend.is_none() && boxes.is_none()) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_fold_trues(ref_, trues, 16);
        let adm1 = xa_be_leaf_rw_f64_admit(r1, fpend, xa_be_leaf_rw_boxes(r1));
        let trues1 = xa_be_leaf_rw_true_params(r1, tail(r1.get("order")), trues);
        let cl = xa_be_leaf_rw_f64_classify(r1, adm1, trues1, map_keys(adm1), None);
        if (al_eq(cl, sym("fail")) ||
            (adm1.len() < adm.len()) ||
            (!(al_truthy(&(xa_be_leaf_rw_adm_sub_p(adm, adm1, map_keys(adm))))))) {
            sym("fail")
        } else {
            let r2 = xa_be_leaf_rw_f64_apply(r1, adm1, trues1, xa_be_leaf_rw_boxes(r1), rule);
            if ((!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r2, xa_be_leaf_rw_f64_live(r2, map_keys(adm1))))))) ||
                (!(al_truthy(&(xa_be_leaf_rw_boxes_gone_p(r2, boxes)))))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_dirty(
                    xa_be_leaf_rw_log(
                        map_put(r2, "tags", xa_be_leaf_rw_tag_all(r2.get("tags"), fpend, "raw-f64")),
                        vec![rule, fpend]
                    )
                )
            }
        }
    }
}

/// True when every key of ks (admitted in adm) is admitted in adm1.
pub fn xa_be_leaf_rw_adm_sub_p(adm: Val, adm1: Val, ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if adm1.contains_key(head(ks)) {
        xa_be_leaf_rw_adm_sub_p(adm, adm1, tail(ks))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_f64_live(ref_: Val, ks: Val) -> Val {
    xa_be_leaf_rw_f64_live_acc(ref_, ks, None)
}

pub fn xa_be_leaf_rw_f64_live_acc(ref_: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_leaf_rw_def(ref_, head(ks)))) {
        xa_be_leaf_rw_f64_live_acc(ref_, tail(ks), cons(head(ks), acc))
    } else {
        xa_be_leaf_rw_f64_live_acc(ref_, tail(ks), acc)
    }
}

pub fn xa_be_leaf_rw_boxes_gone_p(ref_: Val, bs: Val) -> Val {
    if bs.is_none() {
        true
    } else if (xa_be_leaf_rw_nuses(ref_, nth(0, head(bs))) > 0) {
        None
    } else {
        xa_be_leaf_rw_boxes_gone_p(ref_, tail(bs))
    }
}

pub fn xa_be_leaf_rw_tag_all(m: Val, ps: Val, tg: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_be_leaf_rw_tag_all(map_put(m, head(ps), tg), tail(ps), tg)
    }
}

/// (R11, joint `raw-f64` batch) over every pending `f64` parameter.
pub fn xa_be_leaf_rw_r11_f64(ref_: Val) -> Val {
    let fpend = xa_be_leaf_rw_pending_f64(ref_, ref_.get("params"));
    if fpend.is_none() {
        sym("fail")
    } else {
        xa_be_leaf_rw_f64_tx(ref_, fpend, sym("r11"))
    }
}

pub fn xa_be_leaf_rw_pending_f64(ref_: Val, ps: Val) -> Val {
    xa_be_leaf_rw_pending_f64_acc(ref_, ps, None)
}

pub fn xa_be_leaf_rw_pending_f64_acc(ref_: Val, ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (ref_.get("tags").get(head(head(ps))) == "f64-pending") {
        xa_be_leaf_rw_pending_f64_acc(ref_, tail(ps), cons(head(head(ps)), acc))
    } else {
        xa_be_leaf_rw_pending_f64_acc(ref_, tail(ps), acc)
    }
}

/// (R5f) Box-only transaction (no pending `f64` parameter).
pub fn xa_be_leaf_rw_r5f(ref_: Val) -> Val {
    if pairp(xa_be_leaf_rw_pending_f64(ref_, ref_.get("params"))) {
        sym("fail")
    } else {
        xa_be_leaf_rw_f64_tx(ref_, None, sym("r5f"))
    }
}

