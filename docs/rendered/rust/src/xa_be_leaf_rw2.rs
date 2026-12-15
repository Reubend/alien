// [Alien pure view (rust) | 296 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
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

/// Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
/// congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
pub fn xa_be_leaf_rw_int_guard_n1(ref_: Val, nb: Val, nta: Val, tn: Val, w: Val) -> Val {
    let g1 = (if al_truthy(&(nta)) { xa_be_leaf_rw_vname(head(nta)) } else { None });
    let g1i = xa_be_leaf_rw_dop(ref_, g1, "l.eq");
    let is = xa_be_leaf_rb_insts(nb);
    if (g1i.is_none() ||
        (!(al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, 1), 6))))) ||
        (!(xa_be_leaf_rw_nuses(ref_, g1) == 1))) {
        None
    } else if (al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), tn))) && (is == vec![g1i])) {
        cons(g1, None)
    } else if ((xa_list_len(is) == 3) && (nth(2, is) == g1i)) {
        let i0 = nth(0, is);
        let i1 = nth(1, is);
        let w2 = xa_be_leaf_rw_d0(i0);
        let t2 = xa_be_leaf_rw_d0(i1);
        if ((xa_be_leaf_rw_op(i0) == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_word_eq_p(ref_, w2, w))) &&
            (xa_be_leaf_rw_op(i1) == "l.and") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), w2))) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i1, 1), 7))) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), t2))) &&
            (xa_be_leaf_rw_nuses(ref_, w2) == 1) &&
            (xa_be_leaf_rw_nuses(ref_, t2) == 1)) {
            cons(g1, vec![w2, t2])
        } else {
            None
        }
    } else {
        None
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
    let m1 = (if al_truthy(&(nta)) { xa_be_leaf_rw_int_guard_n1(ref_, nb, nta, tn, w) } else { None });
    let tr = (if al_truthy(&(nta)) { nth(1, nth(2, nta)) } else { None });
    let trb = (if al_truthy(&(tr)) { xa_be_leaf_rw_blk(ref_, tr) } else { None });
    if (al_truthy(&(m1)) &&
        (nth(1, nth(1, nta)) == ok) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(1, nta))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, n1, hn, 2))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, tr, n1, 2))) &&
        al_truthy(&(trb)) &&
        al_truthy(&(xa_be_leaf_rw_cold_p(trb))) &&
        xa_be_leaf_rb_insts(trb).is_none() &&
        al_truthy(&(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb))))) {
        vec![hn, n1, tr, tn, g0, head(m1)]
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
/// True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
/// or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
/// worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
pub fn xa_be_leaf_rw_bool_sel_op_p(ref_: Val, pset: Val, o: Val, w: Val) -> Val {
    xa_be_leaf_rw_bool_sel_op_wl(ref_, pset, w, vec![cons(o, 3)], HashMap::new())
}

pub fn xa_be_leaf_rw_bool_sel_op_wl(ref_: Val, pset: Val, w: Val, wl: Val, seen: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let o = head(head(wl));
        let depth = tail(head(wl));
        let rest = tail(wl);
        if (al_truthy(&(xa_be_leaf_rw_var_p(o, w))) ||
            al_truthy(&(xa_be_leaf_rw_imm_p(o, 7))) ||
            al_truthy(&(xa_be_leaf_rw_imm_p(o, 15))) ||
            (!((xa_be_leaf_rw_bool_word_canon(ref_, pset, o)).is_none()))) {
            xa_be_leaf_rw_bool_sel_op_wl(ref_, pset, w, rest, seen)
        } else if (depth <= 0) {
            None
        } else {
            let sn = xa_be_leaf_rw_vname(o);
            let si = if (al_truthy(&(sn)) && (!seen.contains_key(sn)) && (xa_be_leaf_rw_nuses(ref_, sn) == 1)) {
                xa_be_leaf_rw_dop(ref_, sn, "l.select")
            } else {
                None
            };
            if (al_truthy(&(si)) &&
                (xa_be_leaf_rw_dty(si) == "i64") &&
                (!(al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, 0), w)))))) {
                let d1 = al_wrap((depth - 1));
                xa_be_leaf_rw_bool_sel_op_wl(ref_, pset, w, cons(cons(xa_be_leaf_rw_arg(si, 1), d1), cons(cons(xa_be_leaf_rw_arg(si, 2), d1), rest)), map_put(seen, sn, true))
            } else {
                None
            }
        }
    }
}

/// True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
/// whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
pub fn xa_be_leaf_rw_bool_word_ok_p(ref_: Val, pset: Val, ss: Val, w: Val) -> Val {
    xa_be_leaf_rw_bool_word_ok_wl(ref_, pset, vec![vec![ss, w, 4]])
}

pub fn xa_be_leaf_rw_bool_word_ok_wl(ref_: Val, pset: Val, wl: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let item = head(wl);
        let ss = nth(0, item);
        let w = nth(1, item);
        let depth = nth(2, item);
        let rest = tail(wl);
        if ss.is_none() {
            xa_be_leaf_rw_bool_word_ok_wl(ref_, pset, rest)
        } else if (depth < 0) {
            None
        } else {
            let i = nth(2, head(ss));
            let op = (if al_eq(nth(1, head(ss)), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
            let as_ = (if al_eq(nth(1, head(ss)), sym("inst")) { xa_air_inst_args(i) } else { None });
            let a0 = (if pairp(as_) { head(as_) } else { None });
            let a1 = (if (pairp(as_) && pairp(tail(as_))) { nth(1, as_) } else { None });
            let a2 = (if (pairp(as_) && pairp(tail(as_)) && pairp(tail(tail(as_)))) { nth(2, as_) } else { None });
            let tail_2 = cons(vec![tail(ss), w, depth], rest);
            if (((op == "l.eq") || (op == "l.ne")) &&
                ((al_truthy(&(xa_be_leaf_rw_var_p(a0, w))) &&
                        (al_truthy(&(xa_be_leaf_rw_imm_p(a1, 7))) ||
                            al_truthy(&(xa_be_leaf_rw_imm_p(a1, 15))) ||
                            (!((xa_be_leaf_rw_bool_word_canon(ref_, pset, a1)).is_none())))) ||
                    (al_truthy(&(xa_be_leaf_rw_var_p(a1, w))) &&
                        (al_truthy(&(xa_be_leaf_rw_imm_p(a0, 7))) ||
                            al_truthy(&(xa_be_leaf_rw_imm_p(a0, 15))) ||
                            (!((xa_be_leaf_rw_bool_word_canon(ref_, pset, a0)).is_none())))))) {
                xa_be_leaf_rw_bool_word_ok_wl(ref_, pset, tail_2)
            } else if ((op == "l.select") &&
                (xa_be_leaf_rw_dty(i) == "i64") &&
                (!(al_truthy(&(xa_be_leaf_rw_var_p(a0, w))))) &&
                al_truthy(&(xa_be_leaf_rw_bool_sel_op_p(ref_, pset, a1, w))) &&
                al_truthy(&(xa_be_leaf_rw_bool_sel_op_p(ref_, pset, a2, w)))) {
                let d = xa_be_leaf_rw_d0(i);
                xa_be_leaf_rw_bool_word_ok_wl(ref_, pset, cons(vec![xa_be_leaf_rw_sites(ref_, d), d, al_wrap((depth - 1))], tail_2))
            } else {
                None
            }
        }
    }
}

/// Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
/// the `l.val.bits` words (R7/R7b consumers).
pub fn xa_be_leaf_rw_bool_words_rw(ref_: Val, pset: Val, ws: Val) -> Val {
    if ws.is_none() {
        ref_
    } else {
        let q = head(head(ws));
        let w = tail(head(ws));
        let r1 = xa_be_leaf_rw_bool_word_sites(ref_, pset, xa_be_leaf_rw_sites(ref_, w), q, w, 4);
        xa_be_leaf_rw_bool_words_rw(xa_be_leaf_rw_del_def(r1, w, sym("r7")), pset, tail(ws))
    }
}

pub fn xa_be_leaf_rw_bool_word_sites(ref_: Val, pset: Val, ss: Val, q: Val, w: Val, depth: Val) -> Val {
    xa_be_leaf_rw_bool_word_sites_wl(ref_, pset, vec![vec![ss, q, w, depth]])
}

pub fn xa_be_leaf_rw_bool_word_sites_wl(ref_: Val, pset: Val, wl: Val) -> Val {
    if wl.is_none() {
        ref_
    } else {
        let item = head(wl);
        let ss = nth(0, item);
        let q = nth(1, item);
        let w = nth(2, item);
        let depth = nth(3, item);
        let rest = tail(wl);
        if (ss.is_none() || (depth < 0)) {
            xa_be_leaf_rw_bool_word_sites_wl(ref_, pset, rest)
        } else {
            let bn = nth(0, head(ss));
            let i = nth(2, head(ss));
            let op = xa_be_leaf_rw_op(i);
            let tail_2 = cons(vec![tail(ss), q, w, depth], rest);
            if (op == "l.select") {
                let d = xa_be_leaf_rw_d0(i);
                let ci = xa_be_leaf_rw_dinst(ref_, d);
                let a0 = xa_be_leaf_rw_arg(ci, 0);
                let a1 = xa_be_leaf_rw_arg(ci, 1);
                let a2 = xa_be_leaf_rw_arg(ci, 2);
                let r0 = xa_be_leaf_rw_bool_sel_sib_rw(ref_, pset, a1, q, w, 3);
                let r0b = xa_be_leaf_rw_bool_sel_sib_rw(r0, pset, a2, q, w, 3);
                let na1 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a1, q, w);
                let na2 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a2, q, w);
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ci),
                    xa_air_inst_op(ci),
                    vec![a0, na1, na2],
                    xa_air_inst_facts(ci),
                    xa_air_inst_src(ci),
                    xa_air_inst_attrs(ci)
                );
                let r1 = xa_be_leaf_rw_repl_inst(r0b, bn, ci, ni);
                xa_be_leaf_rw_bool_word_sites_wl(r1, pset, cons(vec![xa_be_leaf_rw_sites(r1, d), d, d, al_wrap((depth - 1))], tail_2))
            } else {
                let d = xa_be_leaf_rw_d0(i);
                let ci = xa_be_leaf_rw_dinst(ref_, d);
                if ci.is_none() {
                    xa_be_leaf_rw_bool_word_sites_wl(ref_, pset, tail_2)
                } else {
                    let a0 = xa_be_leaf_rw_arg(ci, 0);
                    let a1 = xa_be_leaf_rw_arg(ci, 1);
                    let na0 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a0, q, w);
                    let na1 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a1, q, w);
                    let ni = xa_air_mk_inst(
                        xa_air_inst_dsts(ci),
                        xa_air_inst_op(ci),
                        vec![na0, na1],
                        xa_air_inst_facts(ci),
                        xa_air_inst_src(ci),
                        xa_air_inst_attrs(ci)
                    );
                    xa_be_leaf_rw_bool_word_sites_wl(xa_be_leaf_rw_repl_inst(ref_, bn, ci, ni), pset, tail_2)
                }
            }
        }
    }
}

/// Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist).
pub fn xa_be_leaf_rw_bool_sel_sib_rw(ref_: Val, pset: Val, o: Val, q: Val, w: Val, depth: Val) -> Val {
    xa_be_leaf_rw_bool_sel_sib_wl(ref_, pset, q, w, vec![cons(o, depth)], HashMap::new())
}

pub fn xa_be_leaf_rw_bool_sel_sib_wl(ref_: Val, pset: Val, q: Val, w: Val, wl: Val, seen: Val) -> Val {
    if wl.is_none() {
        ref_
    } else {
        let o = head(head(wl));
        let depth = tail(head(wl));
        let rest = tail(wl);
        let sn = if ((depth > 0) &&
                (!(al_truthy(&(xa_be_leaf_rw_var_p(o, w))))) &&
                (xa_be_leaf_rw_bool_word_canon(ref_, pset, o)).is_none()) {
            xa_be_leaf_rw_vname(o)
        } else {
            None
        };
        let si = if (al_truthy(&(sn)) && (!seen.contains_key(sn))) {
            xa_be_leaf_rw_dop(ref_, sn, "l.select")
        } else {
            None
        };
        if (si.is_none() || (!(xa_be_leaf_rw_dty(si) == "i64"))) {
            xa_be_leaf_rw_bool_sel_sib_wl(ref_, pset, q, w, rest, seen)
        } else {
            let sbn = head(xa_be_leaf_rw_def(ref_, sn));
            let a0 = xa_be_leaf_rw_arg(si, 0);
            let a1 = xa_be_leaf_rw_arg(si, 1);
            let a2 = xa_be_leaf_rw_arg(si, 2);
            let na1 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a1, q, w);
            let na2 = xa_be_leaf_rw_bool_op_rw(ref_, pset, a2, q, w);
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(si),
                xa_air_inst_op(si),
                vec![a0, na1, na2],
                xa_air_inst_facts(si),
                xa_air_inst_src(si),
                xa_air_inst_attrs(si)
            );
            let r1 = xa_be_leaf_rw_repl_inst(ref_, sbn, si, ni);
            let d1 = al_wrap((depth - 1));
            xa_be_leaf_rw_bool_sel_sib_wl(r1, pset, q, w, cons(cons(a1, d1), cons(cons(a2, d1), rest)), map_put(seen, sn, true))
        }
    }
}

pub fn xa_be_leaf_rw_bool_op_rw(ref_: Val, pset: Val, o: Val, q: Val, w: Val) -> Val {
    if al_truthy(&(xa_be_leaf_rw_var_p(o, w))) {
        vec![sym("var"), q]
    } else if al_truthy(&(xa_be_leaf_rw_imm_p(o, 7))) {
        vec![sym("imm-i"), 0]
    } else if al_truthy(&(xa_be_leaf_rw_imm_p(o, 15))) {
        vec![sym("imm-i"), 1]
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

/// Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
/// initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
/// in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
/// Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
pub fn xa_be_leaf_rw_r5s_info(ref_: Val, abn: Val, p: Val) -> Val {
    let ai = xa_be_leaf_rw_dop(ref_, p, "l.alloc");
    let a0 = (if al_truthy(&(ai)) { xa_be_leaf_rw_arg(ai, 0) } else { None });
    let a1 = (if al_truthy(&(ai)) { xa_be_leaf_rw_arg(ai, 1) } else { None });
    let sz = (if (pairp(a0) && al_eq(head(a0), sym("imm-i"))) { nth(1, a0) } else { -1 });
    let hdr = (if (pairp(a1) && al_eq(head(a1), sym("imm-i"))) { nth(1, a1) } else { None });
    if (!(al_truthy(&(ai)) &&
        al_truthy(&(hdr)) &&
        ((hdr == 6152) || ((hdr & 248) == 104)) &&
        (sz >= 16) &&
        (sz <= 64) &&
        ((sz & 7) == 0))) {
        None
    } else {
        let is = xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, abn));
        let tail_2 = xa_be_leaf_rw_r5s_after(is, p);
        let sc = if al_truthy(&(tail_2)) {
            xa_be_leaf_rw_r5s_scan(tail_2, p, sz, HashMap::new(), None)
        } else {
            None
        };
        let nu = xa_be_leaf_rw_nuses(ref_, p);
        if (al_truthy(&(sc)) && al_truthy(&(nth(0, sc))) && (nu == al_wrap((xa_list_len(nth(3, sc)) + 1)))) {
            vec![nth(0, sc), nth(1, sc), hdr, nth(2, sc), nth(3, sc), nth(4, sc), ai]
        } else if (al_truthy(&(sc)) && (nth(0, sc)).is_none() && (nu == xa_list_len(nth(3, sc)))) {
            vec![None, 0, hdr, nth(2, sc), nth(3, sc), None, ai]
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5s_after(is: Val, p: Val) -> Val {
    if is.is_none() {
        None
    } else if (xa_be_leaf_rw_d0(head(is)) == p) {
        tail(is)
    } else {
        xa_be_leaf_rw_r5s_after(tail(is), p)
    }
}

pub fn xa_be_leaf_rw_r5s_scan(is: Val, p: Val, sz: Val, fmap: Val, sts: Val) -> Val {
    if is.is_none() {
        vec![None, 0, fmap, reverse(sts), None]
    } else {
        let i = head(is);
        let op = xa_be_leaf_rw_op(i);
        if ((op == "l.store") && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), p)))) {
            let ta = xa_be_leaf_rw_arg(i, 0);
            let ty = (if (pairp(ta) && al_eq(head(ta), sym("imm-type"))) { (nth(1, ta)).to_string() } else { "" });
            let oa = xa_be_leaf_rw_arg(i, 2);
            let off = (if (pairp(oa) && al_eq(head(oa), sym("imm-i"))) { nth(1, oa) } else { -1 });
            let vop = xa_be_leaf_rw_arg(i, 3);
            if (al_truthy(&(member(ty, vec!["i64", "val", "f64"]))) &&
                (off >= 8) &&
                (off < sz) &&
                ((off & 7) == 0) &&
                (!fmap.contains_key(off))) {
                xa_be_leaf_rw_r5s_scan(tail(is), p, sz, map_put(fmap, off, cons(ty, vop)), cons(i, sts))
            } else {
                None
            }
        } else if ((op == "l.tag") && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), p)))) {
            let tb = xa_be_leaf_rw_arg(i, 1);
            let tbits = (if (pairp(tb) && al_eq(head(tb), sym("imm-i"))) { nth(1, tb) } else { -1 });
            if ((tbits == 1) || (tbits == 5)) {
                vec![xa_be_leaf_rw_d0(i), tbits, fmap, reverse(sts), i]
            } else {
                None
            }
        } else {
            xa_be_leaf_rw_r5s_scan(tail(is), p, sz, fmap, sts)
        }
    }
}

/// True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
/// `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
/// and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
pub fn xa_be_leaf_rw_r5s_immut_p(ref_: Val, b: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if al_truthy(&(al_or(
                (if (op == "l.load") { xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), b) } else { None }),
                || if (op == "l.val.bits") {
                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), b))) {
                        xa_be_leaf_rw_r5s_w_ok_p(xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            ))) {
            xa_be_leaf_rw_r5s_immut_p(ref_, b, tail(ss))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5s_w_ok_p(w: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let as_ = (if al_eq(kind, sym("inst")) { xa_air_inst_args(i) } else { None });
        let a0 = (if pairp(as_) { head(as_) } else { None });
        let a1 = (if (pairp(as_) && pairp(tail(as_))) { nth(1, as_) } else { None });
        if al_truthy(&(al_or(
                if (op == "l.and") {
                    al_or(
                        (if al_truthy(&(xa_be_leaf_rw_var_p(a0, w))) { xa_be_leaf_rw_imm_p(a1, 7) } else { None }),
                        || (if al_truthy(&(xa_be_leaf_rw_var_p(a1, w))) { xa_be_leaf_rw_imm_p(a0, 7) } else { None })
                    )
                } else {
                    None
                },
                || if ((op == "l.eq") || (op == "l.ne")) {
                    al_or(
                        if al_truthy(&(xa_be_leaf_rw_var_p(a0, w))) {
                            (pairp(a1) && al_eq(head(a1), sym("imm-i")))
                        } else {
                            None
                        },
                        || if al_truthy(&(xa_be_leaf_rw_var_p(a1, w))) {
                            (pairp(a0) && al_eq(head(a0), sym("imm-i")))
                        } else {
                            None
                        }
                    )
                } else {
                    None
                }
            ))) {
            xa_be_leaf_rw_r5s_w_ok_p(w, tail(ss))
        } else {
            None
        }
    }
}

/// Symbol name of `(h.const (imm-sym S))` defining `v`, or nil.
pub fn xa_be_leaf_rw_sym_const(ref_: Val, o: Val) -> Val {
    let vn = xa_be_leaf_rw_vname(o);
    let wi = (if al_truthy(&(vn)) { xa_be_leaf_rw_dop(ref_, vn, "l.val.bits") } else { None });
    let sv = (if al_truthy(&(wi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) } else { vn });
    let ci = (if al_truthy(&(sv)) { xa_be_leaf_rw_dop(ref_, sv, "h.const") } else { None });
    let a0 = (if al_truthy(&(ci)) { xa_be_leaf_rw_arg(ci, 0) } else { None });
    if (pairp(a0) && al_eq(head(a0), sym("imm-sym"))) {
        (nth(1, a0)).to_string()
    } else {
        None
    }
}

/// Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`.
pub fn xa_be_leaf_rw_r5s_fold_symeq(ref_: Val, v: Val) -> Val {
    xa_be_leaf_rw_r5s_fsy_w(ref_, xa_be_leaf_rw_sites(ref_, v))
}

pub fn xa_be_leaf_rw_r5s_fsy_w(ref_: Val, ss: Val) -> Val {
    if ss.is_none() {
        ref_
    } else {
        let s = head(ss);
        let i = nth(2, s);
        if (al_eq(nth(1, s), sym("inst")) && (xa_be_leaf_rw_op(i) == "l.val.bits")) {
            xa_be_leaf_rw_r5s_fsy_w(xa_be_leaf_rw_r5s_fsy_c(ref_, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i))), tail(ss))
        } else {
            xa_be_leaf_rw_r5s_fsy_w(ref_, tail(ss))
        }
    }
}

pub fn xa_be_leaf_rw_r5s_fsy_c(ref_: Val, ss: Val) -> Val {
    if ss.is_none() {
        ref_
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if ((op == "l.eq") || (op == "l.ne")) {
            let s0 = xa_be_leaf_rw_sym_const(ref_, xa_be_leaf_rw_arg(i, 0));
            let s1 = xa_be_leaf_rw_sym_const(ref_, xa_be_leaf_rw_arg(i, 1));
            if (al_truthy(&(s0)) && al_truthy(&(s1))) {
                let eqp = (s0 == s1);
                let kv = (if (op == "l.eq") { (if al_truthy(&(eqp)) { 1 } else { 0 }) } else { (if al_truthy(&(eqp)) { 0 } else { 1 }) });
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(i),
                    "l.eq",
                    vec![vec![sym("imm-i"), kv], vec![sym("imm-i"), 1]],
                    xa_air_inst_facts(i),
                    xa_air_inst_src(i),
                    xa_air_inst_attrs(i)
                );
                xa_be_leaf_rw_r5s_fsy_c(xa_be_leaf_rw_repl_inst(ref_, nth(0, s), i, ni), tail(ss))
            } else {
                xa_be_leaf_rw_r5s_fsy_c(ref_, tail(ss))
            }
        } else {
            xa_be_leaf_rw_r5s_fsy_c(ref_, tail(ss))
        }
    }
}

/// Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`).
pub fn xa_be_leaf_rw_r5s_fwd_sites(ref_: Val, idom: Val, abi: Val, b: Val, tbits: Val, hdr: Val, fmap: Val, ss: Val, chg: Val) -> Val {
    if ss.is_none() {
        cons(ref_, chg)
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let bi = xa_be_leaf_iv_bidx(ref_.get("an"), bn);
        let dom_p = (if al_truthy(&(bi)) { xa_be_leaf_iv_dom_p(idom, abi, bi) } else { None });
        if (al_truthy(&(dom_p)) &&
            (op == "l.load") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), b)))) {
            let ta = xa_be_leaf_rw_arg(i, 0);
            let ty = (if (pairp(ta) && al_eq(head(ta), sym("imm-type"))) { (nth(1, ta)).to_string() } else { "" });
            let oa = xa_be_leaf_rw_arg(i, 2);
            let off = (if (pairp(oa) && al_eq(head(oa), sym("imm-i"))) { al_wrap((nth(1, oa) + tbits)) } else { -1 });
            let dn = xa_be_leaf_rw_d0(i);
            let rep = (if ((off == 0) && (ty == "i64")) { vec![sym("imm-i"), hdr] } else { (if (fmap.contains_key(off) && (head(fmap.get(off)) == ty)) { tail(fmap.get(off)) } else { None }) });
            if rep.is_none() {
                xa_be_leaf_rw_r5s_fwd_sites(ref_, idom, abi, b, tbits, hdr, fmap, tail(ss), chg)
            } else {
                let r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, dn, rep), dn, sym("r5s"));
                let rv = xa_be_leaf_rw_vname(rep);
                let r2 = (if (al_truthy(&(rv)) && (ty == "val")) { xa_be_leaf_rw_r5s_fold_symeq(r1, rv) } else { r1 });
                xa_be_leaf_rw_r5s_fwd_sites(r2, idom, abi, b, tbits, hdr, fmap, tail(ss), true)
            }
        } else if (al_truthy(&(dom_p)) &&
            (op == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), b)))) {
            let res = xa_be_leaf_rw_r5s_fold_tag(ref_, xa_be_leaf_rw_d0(i), tbits);
            xa_be_leaf_rw_r5s_fwd_sites(head(res), idom, abi, b, tbits, hdr, fmap, tail(ss), (if al_truthy(&(chg)) { chg } else { tail(res) }))
        } else {
            xa_be_leaf_rw_r5s_fwd_sites(ref_, idom, abi, b, tbits, hdr, fmap, tail(ss), chg)
        }
    }
}

pub fn xa_be_leaf_rw_r5s_fold_tag(ref_: Val, w: Val, tbits: Val) -> Val {
    xa_be_leaf_rw_r5s_ft_a(ref_, xa_be_leaf_rw_sites(ref_, w), tbits, None)
}

pub fn xa_be_leaf_rw_r5s_ft_a(ref_: Val, ss: Val, tbits: Val, chg: Val) -> Val {
    if ss.is_none() {
        cons(ref_, chg)
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if ((op == "l.and") && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7)))) {
            let r1 = xa_be_leaf_rw_r5s_ft_eq(ref_, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)), tbits, chg);
            xa_be_leaf_rw_r5s_ft_a(head(r1), tail(ss), tbits, tail(r1))
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            pairp(xa_be_leaf_rw_arg(i, 1)) &&
            al_eq(head(xa_be_leaf_rw_arg(i, 1)), sym("imm-i")) &&
            (!(al_mod(nth(1, xa_be_leaf_rw_arg(i, 1)), 8) == tbits))) {
            let kv = (if (op == "l.eq") { 0 } else { 1 });
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(i),
                "l.eq",
                vec![vec![sym("imm-i"), kv], vec![sym("imm-i"), 1]],
                xa_air_inst_facts(i),
                xa_air_inst_src(i),
                xa_air_inst_attrs(i)
            );
            xa_be_leaf_rw_r5s_ft_a(xa_be_leaf_rw_repl_inst(ref_, nth(0, s), i, ni), tail(ss), tbits, true)
        } else {
            xa_be_leaf_rw_r5s_ft_a(ref_, tail(ss), tbits, chg)
        }
    }
}

pub fn xa_be_leaf_rw_r5s_ft_eq(ref_: Val, ss: Val, tbits: Val, chg: Val) -> Val {
    if ss.is_none() {
        cons(ref_, chg)
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if (((op == "l.eq") || (op == "l.ne")) &&
            pairp(xa_be_leaf_rw_arg(i, 1)) &&
            al_eq(head(xa_be_leaf_rw_arg(i, 1)), sym("imm-i"))) {
            let k = nth(1, xa_be_leaf_rw_arg(i, 1));
            let eqp = (k == tbits);
            let kv = (if (op == "l.eq") { (if al_truthy(&(eqp)) { 1 } else { 0 }) } else { (if al_truthy(&(eqp)) { 0 } else { 1 }) });
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(i),
                "l.eq",
                vec![vec![sym("imm-i"), kv], vec![sym("imm-i"), 1]],
                xa_air_inst_facts(i),
                xa_air_inst_src(i),
                xa_air_inst_attrs(i)
            );
            xa_be_leaf_rw_r5s_ft_eq(xa_be_leaf_rw_repl_inst(ref_, nth(0, s), i, ni), tail(ss), tbits, true)
        } else {
            xa_be_leaf_rw_r5s_ft_eq(ref_, tail(ss), tbits, chg)
        }
    }
}

/// (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
/// header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
/// once `b` has zero remaining uses.
pub fn xa_be_leaf_rw_r5s(ref_: Val, p: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, p);
    let abn = (if (al_truthy(&(d)) && (!(al_eq(tail(d), sym("param"))))) { head(d) } else { None });
    let info = (if al_truthy(&(abn)) { xa_be_leaf_rw_r5s_info(ref_, abn, p) } else { None });
    if info.is_none() {
        sym("fail")
    } else {
        let b = nth(0, info);
        let tbits = nth(1, info);
        let hdr = nth(2, info);
        let fmap = nth(3, info);
        let sts = nth(4, info);
        let ti = nth(5, info);
        let ai = nth(6, info);
        if b.is_none() {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_del_insts(ref_, abn, xa_append_fast(sts, vec![ai])),
                    vec![sym("r5s"), p]
                )
            )
        } else {
            let bss = xa_be_leaf_rw_sites(ref_, b);
            if (!(al_truthy(&(xa_be_leaf_rw_r5s_immut_p(ref_, b, bss))))) {
                sym("fail")
            } else {
                let ra = xa_be_leaf_rw_an(ref_);
                let ref1 = head(ra);
                let an = tail(ra);
                let abi = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_iv_bidx(an, abn) });
                if abi.is_none() {
                    sym("fail")
                } else {
                    let fw = xa_be_leaf_rw_r5s_fwd_sites(ref1, an.get("idom"), abi, b, tbits, hdr, fmap, bss, None);
                    let r1 = head(fw);
                    let chg = tail(fw);
                    let dead_p = (xa_be_leaf_rw_nuses(r1, b) == 0);
                    let r2 = if al_truthy(&(dead_p)) {
                        xa_be_leaf_rw_del_insts(r1, abn, cons(ti, xa_append_fast(sts, vec![ai])))
                    } else {
                        r1
                    };
                    if (al_truthy(&(chg)) || al_truthy(&(dead_p))) {
                        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, vec![sym("r5s"), p]))
                    } else {
                        sym("fail")
                    }
                }
            }
        }
    }
}

/// Insert new block `blk` into `ref` immediately after `after` in block order.
pub fn xa_be_leaf_rw_add_blk(ref_: Val, after: Val, blk: Val) -> Val {
    let r1 = xa_be_leaf_rw_put_blk(ref_, blk);
    map_put(r1, "order", xa_be_leaf_rw_splice(r1.get("order"), after, vec![after, xa_be_leaf_rb_name(blk)]))
}

/// Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil.
pub fn xa_be_leaf_rw_r5u64a_big(ref_: Val, n: Val) -> Val {
    let hi = (if al_truthy(&(n)) { xa_be_leaf_rw_dop(ref_, n, "h.const") } else { None });
    let a0 = (if al_truthy(&(hi)) { xa_be_leaf_rw_arg(hi, 0) } else { None });
    let bigs = ref_.get("bigs");
    if (pairp(a0) &&
        al_eq(head(a0), sym("imm-data")) &&
        mapp(bigs) &&
        bigs.contains_key((nth(1, a0)).to_string())) {
        bigs.get((nth(1, a0)).to_string())
    } else {
        None
    }
}

/// Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`.
pub fn xa_be_leaf_rw_r5u64a_imm(v: Val) -> Val {
    vec![sym("imm-i"), head(xa_be_leaf_iv_word(v))]
}

/// True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`.
pub fn xa_be_leaf_rw_r5u64a_uconst(ref_: Val, n: Val) -> Val {
    let b = xa_be_leaf_rw_r5u64a_big(ref_, n);
    if (al_truthy(&(b)) && (b >= 0) && (b <= 18446744073709551615i128)) {
        b
    } else {
        None
    }
}

/// True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`.
pub fn xa_be_leaf_rw_r5u64a_sconst(ref_: Val, n: Val) -> Val {
    let b = xa_be_leaf_rw_r5u64a_big(ref_, n);
    if (al_truthy(&(b)) && (b >= -9223372036854775808) && (b <= 9223372036854775807)) {
        b
    } else {
        None
    }
}

/// True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil.
pub fn xa_be_leaf_rw_r5u64a_fx_rng(an: Val, bn: Val, n: Val) -> Val {
    let av = xa_be_leaf_rw_av(an, bn, vec![sym("var"), n]);
    if al_truthy(&(xa_be_leaf_iv_z(av))) {
        cons(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(av), 8), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(av), 8))
    } else {
        None
    }
}

/// Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil.
pub fn xa_be_leaf_rw_r5u64a_head(ref_: Val, hn: Val) -> Val {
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
    let mv = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    let fn_ = (if al_truthy(&(ta)) { nth(1, nth(1, ta)) } else { None });
    let cn = (if al_truthy(&(ta)) { nth(1, nth(2, ta)) } else { None });
    if (al_truthy(&(mv)) &&
        al_truthy(&(fn_)) &&
        al_truthy(&(cn)) &&
        (!(fn_ == cn)) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none()) {
        vec![fn_, cn, c, tt, mv]
    } else {
        None
    }
}

/// Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil.
pub fn xa_be_leaf_rw_r5u64a_cold_call(ref_: Val, cb: Val) -> Val {
    let cis = if (al_truthy(&(cb)) &&
            al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
            (xa_be_leaf_rw_top(cb) == "jump") &&
            al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb)))) {
        xa_be_leaf_rb_insts(cb)
    } else {
        None
    };
    let call = (if (pairp(cis) && tail(cis).is_none()) { head(cis) } else { (if (pairp(cis) &&
        pairp(tail(cis)) &&
        tail(tail(cis)).is_none() &&
        (xa_be_leaf_rw_op(head(cis)) == "h.const")) { nth(1, cis) } else { None }) });
    let rsym = if (al_truthy(&(call)) && (xa_list_len(xa_air_inst_args(call)) == 3)) {
        xa_be_leaf_rw_rt_sym(call)
    } else {
        ""
    };
    let jn = if al_truthy(&(call)) {
        xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call))
    } else {
        None
    };
    let a = (if al_truthy(&(jn)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, 1)) } else { None });
    let b = (if al_truthy(&(jn)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, 2)) } else { None });
    if (al_truthy(&(a)) &&
        al_truthy(&(b)) &&
        al_truthy(&(xa_be_x64_leaf_in_p(rsym, vec!["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"])))) {
        vec![rsym, a, b, jn]
    } else {
        None
    }
}

/// True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting).
pub fn xa_be_leaf_rw_r5u64a_same_cold_p(ref_: Val, c2: Val, csig: Val) -> Val {
    let s2 = xa_be_leaf_rw_r5u64a_cold_call(ref_, xa_be_leaf_rw_blk(ref_, c2));
    if al_truthy(&(s2)) {
        if (nth(0, s2) == nth(0, csig)) {
            if (nth(1, s2) == nth(1, csig)) {
                if (nth(3, s2) == nth(3, csig)) {
                    if (nth(2, s2) == nth(2, csig)) {
                        true
                    } else {
                        {
                            let k1 = xa_be_leaf_rw_u64_const(ref_, nth(2, csig));
                            let k2 = xa_be_leaf_rw_u64_const(ref_, nth(2, s2));
                            if al_truthy(&(k1)) {
                                (if al_truthy(&(k2)) { (nth(1, k1) == nth(1, k2)) } else { None })
                            } else {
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
}

/// True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`.
pub fn xa_be_leaf_rw_r5u64a_defs_in_p(ref_: Val, bs: Val, inm: Val) -> Val {
    if bs.is_none() {
        true
    } else {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref_, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(bs))), inm))) {
            xa_be_leaf_rw_r5u64a_defs_in_p(ref_, tail(bs), inm)
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref_: Val, is: Val, inm: Val) -> Val {
    if is.is_none() {
        true
    } else {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_ds_in_p(ref_, xa_air_inst_dsts(head(is)), inm))) {
            xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref_, tail(is), inm)
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_ds_in_p(ref_: Val, ds: Val, inm: Val) -> Val {
    if ds.is_none() {
        true
    } else {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_sites(ref_, xa_air_v_dst_name(head(ds))), inm))) {
            xa_be_leaf_rw_r5u64a_ds_in_p(ref_, tail(ds), inm)
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_ss_in_p(ss: Val, inm: Val) -> Val {
    if ss.is_none() {
        true
    } else if inm.contains_key(nth(0, head(ss))) {
        xa_be_leaf_rw_r5u64a_ss_in_p(tail(ss), inm)
    } else {
        None
    }
}

/// Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
/// path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
pub fn xa_be_leaf_rw_r5u64a_fblks(ref_: Val, hn: Val, fn_: Val, cn: Val, jn: Val, csig: Val, wl: Val, seen: Val, colds: Val, fuel: Val) -> Val {
    if wl.is_none() {
        let fs = map_keys(seen);
        let cs = map_keys(colds);
        let inm = xa_be_leaf_rw_set_add(seen, cs);
        if al_truthy(&(xa_be_leaf_rw_r5u64a_defs_in_p(ref_, fs, inm))) {
            cons(fs, cs)
        } else {
            None
        }
    } else if (fuel <= 0) {
        None
    } else {
        let bn = head(wl);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        if (b.is_none() ||
            (!(al_truthy(&(xa_be_leaf_rw_r5u64a_preds_in_p(xa_be_leaf_rw_refs_to(ref_, bn), hn, seen)))))) {
            None
        } else {
            let top = xa_be_leaf_rw_top(b);
            let ta = xa_air_term_args(xa_be_leaf_rb_term(b));
            let nx = (if (top == "jump") { vec![head(ta)] } else { (if (top == "br") { vec![nth(1, ta), nth(2, ta)] } else { None }) });
            if nx.is_none() {
                None
            } else {
                let w1 = xa_be_leaf_rw_r5u64a_step_nx(ref_, nx, cn, jn, csig, seen, colds, tail(wl));
                if al_eq(w1, sym("bad")) {
                    None
                } else {
                    xa_be_leaf_rw_r5u64a_fblks(ref_, hn, fn_, cn, jn, csig, nth(0, w1), nth(1, w1), nth(2, w1), al_wrap((fuel - 1)))
                }
            }
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_preds_in_p(rs: Val, hn: Val, seen: Val) -> Val {
    if rs.is_none() {
        true
    } else if ((nth(0, head(rs)) == hn) || seen.contains_key(nth(0, head(rs)))) {
        xa_be_leaf_rw_r5u64a_preds_in_p(tail(rs), hn, seen)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_step_nx(ref_: Val, refs: Val, cn: Val, jn: Val, csig: Val, seen: Val, colds: Val, wl: Val) -> Val {
    if refs.is_none() {
        vec![wl, seen, colds]
    } else {
        let r = head(refs);
        let t0 = (if (pairp(r) && al_eq(head(r), sym("blk-ref"))) { nth(1, r) } else { None });
        let as_ = (if al_truthy(&(t0)) { nth(2, r) } else { None });
        if t0.is_none() {
            sym("bad")
        } else if ((t0 == cn) && as_.is_none()) {
            xa_be_leaf_rw_r5u64a_step_nx(ref_, tail(refs), cn, jn, csig, seen, colds, wl)
        } else if (as_.is_none() && al_truthy(&(xa_be_leaf_rw_r5u64a_same_cold_p(ref_, t0, csig)))) {
            xa_be_leaf_rw_r5u64a_step_nx(ref_, tail(refs), cn, jn, csig, seen, map_put(colds, t0, true), wl)
        } else if ((t0 == jn) && pairp(as_) && tail(as_).is_none()) {
            xa_be_leaf_rw_r5u64a_step_nx(ref_, tail(refs), cn, jn, csig, seen, colds, wl)
        } else if (as_.is_none() && seen.contains_key(t0)) {
            xa_be_leaf_rw_r5u64a_step_nx(ref_, tail(refs), cn, jn, csig, seen, colds, wl)
        } else if as_.is_none() {
            xa_be_leaf_rw_r5u64a_step_nx(ref_, tail(refs), cn, jn, csig, map_put(seen, t0, true), colds, cons(t0, wl))
        } else {
            sym("bad")
        }
    }
}

/// Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
/// predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
pub fn xa_be_leaf_rw_r5u64a_rsort(ref_: Val, rsym: Val, b: Val) -> Val {
    if (rsym == "rt_add2") {
        sym("s")
    } else if ((rsym == "rt_sub2") && (xa_be_leaf_rw_r5u64a_big(ref_, b)).is_none()) {
        sym("s")
    } else {
        sym("u")
    }
}

pub fn xa_be_leaf_rw_r5u64a_closed_dia_p(ref_: Val, hn: Val, cblks: Val, jn: Val, fblks: Val, cm: Val, st: Val) -> Val {
    let okm = xa_be_leaf_rw_set_add(xa_be_leaf_rw_set_add(map_put(HashMap::new(), hn, true), fblks), cblks);
    if al_truthy(&(xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref_, cblks, okm))) {
        xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref_, xa_be_leaf_rw_refs_to(ref_, jn), okm, cm, st)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref_: Val, rs: Val, okm: Val, cm: Val, st: Val) -> Val {
    if rs.is_none() {
        true
    } else {
        let r = head(rs);
        let p = nth(0, r);
        let as_ = nth(2, r);
        let vn = (if (pairp(as_) && tail(as_).is_none()) { xa_be_leaf_rw_vname(head(as_)) } else { None });
        if al_truthy(&(if okm.contains_key(p) {
                true
            } else {
                if al_truthy(&(vn)) {
                    (
                        (cm.contains_key(vn) && al_eq(cm.get(vn), st)) ||
                        (
                            (al_eq(st, sym("s")) && (!((xa_be_leaf_rw_r5u64a_sconst(ref_, vn)).is_none()))) ||
                            (al_eq(st, sym("u")) && (!((xa_be_leaf_rw_r5u64a_uconst(ref_, vn)).is_none())))
                        )
                    )
                } else {
                    None
                }
            })) {
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref_, tail(rs), okm, cm, st)
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref_: Val, cs: Val, okm: Val) -> Val {
    if cs.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_refs_to(ref_, head(cs)), okm))) {
        xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref_, tail(cs), okm)
    } else {
        None
    }
}

/// True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line).
pub fn xa_be_leaf_rw_r5u64a_in_br_dia_p(ref_: Val, hn: Val, b: Val) -> Val {
    if al_truthy(&(xa_be_leaf_rw_cold_p(b))) {
        xa_be_leaf_rw_r5u64a_any_br_pred_p(ref_, xa_be_leaf_rw_refs_to(ref_, hn))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_any_br_pred_p(ref_: Val, rs: Val) -> Val {
    if rs.is_none() {
        None
    } else if (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref_, nth(0, head(rs)))) == "br") {
        true
    } else {
        xa_be_leaf_rw_r5u64a_any_br_pred_p(ref_, tail(rs))
    }
}

/// Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
/// `(kind sort hn call-inst dst nil a b extra)` or nil.
pub fn xa_be_leaf_rw_r5u64a_sline(ref_: Val, an: Val, tch: Val, cm: Val, hn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, hn);
    let is = if (al_truthy(&(b)) && (!(al_truthy(&(xa_be_leaf_rw_r5u64a_in_br_dia_p(ref_, hn, b)))))) {
        xa_be_leaf_rb_insts(b)
    } else {
        None
    };
    xa_be_leaf_rw_r5u64a_sl_is(ref_, an, tch, cm, hn, is)
}

pub fn xa_be_leaf_rw_r5u64a_sl_is(ref_: Val, an: Val, tch: Val, cm: Val, hn: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else {
        let i = head(is);
        let rsym = (if (xa_list_len(xa_air_inst_args(i)) == 3) { xa_be_leaf_rw_rt_sym(i) } else { "" });
        let dn = if al_truthy(&(xa_be_x64_leaf_in_p(rsym, vec!["rt_div2", "rt_sub2", "rt_add2"]))) {
            xa_be_leaf_rw_d0(i)
        } else {
            None
        };
        if (dn.is_none() || cm.contains_key(dn)) {
            xa_be_leaf_rw_r5u64a_sl_is(ref_, an, tch, cm, hn, tail(is))
        } else {
            let a = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 1));
            let b = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 2));
            let au = if al_truthy(&(a)) {
                (
                    (cm.contains_key(a) && al_eq(cm.get(a), sym("u"))) ||
                    (!((xa_be_leaf_rw_r5u64a_uconst(ref_, a)).is_none()))
                )
            } else {
                None
            };
            let bu = (if al_truthy(&(b)) { (cm.contains_key(b) && al_eq(cm.get(b), sym("u"))) } else { None });
            let ar = (if al_truthy(&(a)) { xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a) } else { None });
            let br = (if al_truthy(&(b)) { xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b) } else { None });
            let ab = (if al_truthy(&(a)) { xa_be_leaf_rw_r5u64a_big(ref_, a) } else { None });
            let bb = (if al_truthy(&(b)) { xa_be_leaf_rw_r5u64a_big(ref_, b) } else { None });
            if ((rsym == "rt_div2") && al_truthy(&(au)) && (al_truthy(&(bu)) || al_truthy(&(br)))) {
                vec![
                    sym("sl-udiv"),
                    sym("u"),
                    hn,
                    i,
                    dn,
                    None,
                    a,
                    b,
                    cons((if al_truthy(&(bu)) { sym("u") } else { sym("fx") }), true)
                ]
            } else if ((rsym == "rt_sub2") &&
                al_truthy(&(ar)) &&
                al_truthy(&(bb)) &&
                ((head(ar) - bb) >= 0) &&
                ((tail(ar) - bb) <= 18446744073709551615i128)) {
                vec![sym("sl-usub"), sym("u"), hn, i, dn, None, a, b, bb]
            } else if ((rsym == "rt_add2") && al_truthy(&(ab)) && (ab == -9223372036854775808) && al_truthy(&(bu))) {
                vec![sym("sl-sadd"), sym("s"), hn, i, dn, None, b, a, ab]
            } else if ((rsym == "rt_add2") &&
                al_truthy(&(bb)) &&
                (bb == -9223372036854775808) &&
                cm.contains_key(a) &&
                al_eq(cm.get(a), sym("u"))) {
                vec![sym("sl-sadd"), sym("s"), hn, i, dn, None, a, b, bb]
            } else {
                xa_be_leaf_rw_r5u64a_sl_is(ref_, an, tch, cm, hn, tail(is))
            }
        }
    }
}

/// True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`).
pub fn xa_be_leaf_rw_r5u64a_wop_p(ref_: Val, o: Val, v: Val) -> Val {
    if (!pairp(o)) {
        None
    } else if al_eq(head(o), sym("var")) {
        xa_be_leaf_rw_word_of_p(ref_, nth(1, o), v)
    } else if (al_eq(head(o), sym("imm-i")) && numberp(nth(1, o))) {
        let hi = xa_be_leaf_rw_dop(ref_, v, "h.const");
        let a0 = (if al_truthy(&(hi)) { xa_be_leaf_rw_arg(hi, 0) } else { None });
        if pairp(a0) {
            if al_eq(head(a0), sym("imm-i")) {
                if numberp(nth(1, a0)) {
                    if al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a0)))) {
                        (nth(1, o) == (8 * nth(1, a0)))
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

/// True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`).
pub fn xa_be_leaf_rw_r5u64a_rop_p(ref_: Val, o: Val, v: Val) -> Val {
    if (!pairp(o)) {
        None
    } else if al_eq(head(o), sym("var")) {
        let si = xa_be_leaf_rw_dop(ref_, nth(1, o), "l.sar");
        if al_truthy(&(si)) {
            if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, xa_be_leaf_rw_arg(si, 0), v)
            } else {
                None
            }
        } else {
            None
        }
    } else if (al_eq(head(o), sym("imm-i")) && numberp(nth(1, o))) {
        let hi = xa_be_leaf_rw_dop(ref_, v, "h.const");
        let a0 = (if al_truthy(&(hi)) { xa_be_leaf_rw_arg(hi, 0) } else { None });
        if pairp(a0) {
            if al_eq(head(a0), sym("imm-i")) {
                if numberp(nth(1, a0)) {
                    (if al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a0)))) { (nth(1, o) == nth(1, a0)) } else { None })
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

/// True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`.
pub fn xa_be_leaf_rw_r5u64a_fixconst_p(ref_: Val, v: Val) -> Val {
    let hi = xa_be_leaf_rw_dop(ref_, v, "h.const");
    let a0 = (if al_truthy(&(hi)) { xa_be_leaf_rw_arg(hi, 0) } else { None });
    if pairp(a0) {
        if al_eq(head(a0), sym("imm-i")) {
            (if numberp(nth(1, a0)) { xa_be_leaf_iv_fix_p(nth(1, a0)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`.
pub fn xa_be_leaf_rw_r5u64a_mv_ok_p(ref_: Val, an: Val, hn: Val, mv: Val, a: Val, b: Val) -> Val {
    let oi = xa_be_leaf_rw_dop(ref_, mv, "l.or");
    if (al_truthy(&(oi)) && (xa_list_len(xa_air_inst_args(oi)) == 2)) {
        let o0 = xa_be_leaf_rw_arg(oi, 0);
        let o1 = xa_be_leaf_rw_arg(oi, 1);
        al_or(
            if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, a))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, b)
            } else {
                None
            },
            || if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, b))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, a)
            } else {
                None
            }
        )
    } else if (al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, vec![sym("var"), mv], a))) &&
        ((!((xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b)).is_none())) ||
            al_truthy(&(xa_be_leaf_rw_r5u64a_fixconst_p(ref_, b))))) {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, vec![sym("var"), mv], b))) &&
        ((!((xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a)).is_none())) ||
            al_truthy(&(xa_be_leaf_rw_r5u64a_fixconst_p(ref_, a))))) {
        true
    } else {
        None
    }
}

/// True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`.
pub fn xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_: Val, q: Val, a: Val, b: Val) -> Val {
    let qi = (if al_truthy(&(q)) { xa_be_leaf_rw_dop(ref_, q, "l.sdiv") } else { None });
    if al_truthy(&(qi)) {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_rop_p(ref_, xa_be_leaf_rw_arg(qi, 0), a))) {
            xa_be_leaf_rw_r5u64a_rop_p(ref_, xa_be_leaf_rw_arg(qi, 1), b)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`.
pub fn xa_be_leaf_rw_r5u64a_sdiv_of_p(ref_: Val, q: Val, a: Val, b: Val) -> Val {
    let qi = (if al_truthy(&(q)) { xa_be_leaf_rw_dinst(ref_, q) } else { None });
    if qi.is_none() {
        None
    } else if (xa_be_leaf_rw_op(qi) == "l.sdiv") {
        xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_, q, a, b)
    } else if (xa_be_leaf_rw_op(qi) == "l.add") {
        al_or(
            xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 0)), a, b),
            || xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 1)), a, b)
        )
    } else if (xa_be_leaf_rw_op(qi) == "l.select") {
        let q1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 1));
        let q2 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 2));
        al_or(
            xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_, q2, a, b),
            || xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref_, q1, a, b)
        )
    } else {
        None
    }
}

/// True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`.
pub fn xa_be_leaf_rw_r5u64a_fval_ok_p(ref_: Val, vout: Val, rsym: Val, a: Val, b: Val) -> Val {
    let vn = xa_be_leaf_rw_vname(vout);
    let fi = xa_be_leaf_rw_dop(ref_, vn, "l.fix.word");
    let rw = (if al_truthy(&(fi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) } else { None });
    let ri = (if al_truthy(&(rw)) { xa_be_leaf_rw_dinst(ref_, rw) } else { None });
    let rop = (if al_truthy(&(ri)) { xa_be_leaf_rw_op(ri) } else { "" });
    if ri.is_none() {
        None
    } else if ((rsym == "rt_add2") && ((rop == "l.add.ovf") || (rop == "l.add"))) {
        let o0 = xa_be_leaf_rw_arg(ri, 0);
        let o1 = xa_be_leaf_rw_arg(ri, 1);
        al_or(
            if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, a))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, b)
            } else {
                None
            },
            || if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, b))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, a)
            } else {
                None
            }
        )
    } else if ((rsym == "rt_sub2") && ((rop == "l.sub.ovf") || (rop == "l.sub"))) {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, xa_be_leaf_rw_arg(ri, 0), a))) {
            xa_be_leaf_rw_r5u64a_wop_p(ref_, xa_be_leaf_rw_arg(ri, 1), b)
        } else {
            None
        }
    } else if ((rsym == "rt_mul2") && ((rop == "l.mul.ovf") || (rop == "l.mul"))) {
        let o0 = xa_be_leaf_rw_arg(ri, 0);
        let o1 = xa_be_leaf_rw_arg(ri, 1);
        al_or(
            if al_truthy(&(xa_be_leaf_rw_r5u64a_rop_p(ref_, o0, a))) {
                xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, b)
            } else {
                None
            },
            || al_or(
                if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, a))) {
                    xa_be_leaf_rw_r5u64a_rop_p(ref_, o1, b)
                } else {
                    None
                },
                || al_or(
                    if al_truthy(&(xa_be_leaf_rw_r5u64a_rop_p(ref_, o0, b))) {
                        xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, a)
                    } else {
                        None
                    },
                    || if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, b))) {
                        xa_be_leaf_rw_r5u64a_rop_p(ref_, o1, a)
                    } else {
                        None
                    }
                )
            )
        )
    } else if (rsym == "rt_div2") {
        if ((rop == "l.shl") && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, 1), 3)))) {
            xa_be_leaf_rw_r5u64a_sdiv_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, 0)), a, b)
        } else if ((rop == "l.and") && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, 1), -8)))) {
            let si = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, 0)), "l.sar");
            let k = if (al_truthy(&(si)) &&
                    pairp(xa_be_leaf_rw_arg(si, 1)) &&
                    al_eq(head(xa_be_leaf_rw_arg(si, 1)), sym("imm-i"))) {
                nth(1, xa_be_leaf_rw_arg(si, 1))
            } else {
                -1
            };
            let bc = xa_be_leaf_rw_u64_const(ref_, b);
            if al_truthy(&(si)) {
                if al_truthy(&(bc)) {
                    if (k >= 1) {
                        if (k <= 60) {
                            if (nth(1, bc) == xa_be_leaf_iv_pow2(k)) {
                                xa_be_leaf_rw_r5u64a_wop_p(ref_, xa_be_leaf_rw_arg(si, 0), a)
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

/// True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
/// passes the matching fixnum computation on `(a, b)`.
pub fn xa_be_leaf_rw_r5u64a_fblks_ok_p(ref_: Val, fblks: Val, jn: Val, rsym: Val, a: Val, b: Val) -> Val {
    if fblks.is_none() {
        true
    } else {
        let blk = xa_be_leaf_rw_blk(ref_, head(fblks));
        if al_truthy(&(blk)) {
            if al_truthy(&(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(blk), (rsym == "rt_div2")))) {
                if al_truthy(&(xa_be_leaf_rw_r5u64a_frefs_ok_p(ref_, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(blk)), jn, rsym, a, b))) {
                    xa_be_leaf_rw_r5u64a_fblks_ok_p(ref_, tail(fblks), jn, rsym, a, b)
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

pub fn xa_be_leaf_rw_r5u64a_fis_ok_p(is: Val, div_p: Val) -> Val {
    if is.is_none() {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_pure_p(head(is)))) ||
        (al_truthy(&(div_p)) &&
            ((xa_be_leaf_rw_op(head(is)) == "l.sdiv") || (xa_be_leaf_rw_op(head(is)) == "l.srem")))) {
        xa_be_leaf_rw_r5u64a_fis_ok_p(tail(is), div_p)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_frefs_ok_p(ref_: Val, rs: Val, jn: Val, rsym: Val, a: Val, b: Val) -> Val {
    if rs.is_none() {
        true
    } else if (nth(1, head(rs)) == jn) {
        if pairp(nth(2, head(rs))) {
            if (tail(nth(2, head(rs)))).is_none() {
                if al_truthy(&(xa_be_leaf_rw_r5u64a_fval_ok_p(ref_, head(nth(2, head(rs))), rsym, a, b))) {
                    xa_be_leaf_rw_r5u64a_frefs_ok_p(ref_, tail(rs), jn, rsym, a, b)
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
        xa_be_leaf_rw_r5u64a_frefs_ok_p(ref_, tail(rs), jn, rsym, a, b)
    }
}

/// True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`.
pub fn xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(ref_: Val, fb: Val, fc: Val, rsym: Val, a: Val, b: Val) -> Val {
    let fci = xa_be_leaf_rw_dinst(ref_, xa_be_leaf_rw_vname(fc));
    let fop = (if al_truthy(&(fci)) { xa_be_leaf_rw_op(fci) } else { "" });
    let exp = xa_be_leaf_rw_r5u64a_cmp_op(rsym, None);
    let flp = (if (exp == "l.lt") { "l.gt" } else { (if (exp == "l.le") { "l.ge" } else { (if (exp == "l.gt") { "l.lt" } else { (if (exp == "l.ge") { "l.le" } else { (if (exp == "l.eq") { "l.eq" } else { None }) }) }) }) });
    if al_truthy(&(fci)) {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(fb), None))) {
            if (xa_list_len(xa_air_inst_args(fci)) == 2) {
                {
                    let o0 = xa_be_leaf_rw_arg(fci, 0);
                    let o1 = xa_be_leaf_rw_arg(fci, 1);
                    al_or(
                        if (fop == exp) {
                            al_or(
                                if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, a))) {
                                    xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, b)
                                } else {
                                    None
                                },
                                || if al_truthy(&(xa_be_leaf_rw_r5u64a_rop_p(ref_, o0, a))) {
                                    xa_be_leaf_rw_r5u64a_rop_p(ref_, o1, b)
                                } else {
                                    None
                                }
                            )
                        } else {
                            None
                        },
                        || if (fop == flp) {
                            al_or(
                                if al_truthy(&(xa_be_leaf_rw_r5u64a_wop_p(ref_, o0, b))) {
                                    xa_be_leaf_rw_r5u64a_wop_p(ref_, o1, a)
                                } else {
                                    None
                                },
                                || if al_truthy(&(xa_be_leaf_rw_r5u64a_rop_p(ref_, o0, b))) {
                                    xa_be_leaf_rw_r5u64a_rop_p(ref_, o1, a)
                                } else {
                                    None
                                }
                            )
                        } else {
                            None
                        }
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
}

/// Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
/// Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
pub fn xa_be_leaf_rw_r5u64a_arith(ref_: Val, an: Val, tch: Val, cm: Val, hn: Val) -> Val {
    let hd = xa_be_leaf_rw_r5u64a_head(ref_, hn);
    if hd.is_none() {
        xa_be_leaf_rw_r5u64a_sline(ref_, an, tch, cm, hn)
    } else {
        let fn_ = nth(0, hd);
        let cn = nth(1, hd);
        let mv = nth(4, hd);
        let cb = xa_be_leaf_rw_blk(ref_, cn);
        let csig = xa_be_leaf_rw_r5u64a_cold_call(ref_, cb);
        let rsym = (if al_truthy(&(csig)) { nth(0, csig) } else { "" });
        let a = (if al_truthy(&(csig)) { nth(1, csig) } else { None });
        let b = (if al_truthy(&(csig)) { nth(2, csig) } else { None });
        let jn = (if al_truthy(&(csig)) { nth(3, csig) } else { None });
        let jb = (if al_truthy(&(jn)) { xa_be_leaf_rw_blk(ref_, jn) } else { None });
        let jps = (if al_truthy(&(jb)) { xa_be_leaf_rb_params(jb) } else { None });
        let jp = if (pairp(jps) && tail(jps).is_none() && (xa_air_v_param_type(head(jps)).to_string() == "val")) {
            xa_air_v_param_name(head(jps))
        } else {
            None
        };
        let fres = if (al_truthy(&(jp)) && al_truthy(&(xa_be_leaf_rw_r5u64a_mv_ok_p(ref_, an, hn, mv, a, b)))) {
            xa_be_leaf_rw_r5u64a_fblks(ref_, hn, fn_, cn, jn, csig, vec![fn_], map_put(HashMap::new(), fn_, true), map_put(HashMap::new(), cn, true), 8)
        } else {
            None
        };
        let fblks = (if al_truthy(&(fres)) { head(fres) } else { None });
        let cblks = (if al_truthy(&(fres)) { tail(fres) } else { None });
        if (fres.is_none() ||
            (!(al_truthy(&(xa_be_leaf_rw_r5u64a_fblks_ok_p(ref_, fblks, jn, rsym, a, b))))) ||
            (!(al_truthy(&(xa_be_leaf_rw_r5u64a_closed_dia_p(ref_, hn, cblks, jn, fblks, cm, xa_be_leaf_rw_r5u64a_rsort(ref_, rsym, b))))))) {
            if csig.is_none() {
                xa_be_leaf_rw_r5u64a_sline(ref_, an, tch, cm, hn)
            } else {
                None
            }
        } else {
            let dead = xa_append_fast(cblks, fblks);
            let au = (
                (cm.contains_key(a) && al_eq(cm.get(a), sym("u"))) ||
                (!((xa_be_leaf_rw_r5u64a_uconst(ref_, a)).is_none()))
            );
            let bu = (cm.contains_key(b) && al_eq(cm.get(b), sym("u")));
            let as_ = (cm.contains_key(a) && al_eq(cm.get(a), sym("s")));
            let ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a);
            let br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b);
            let ab = xa_be_leaf_rw_r5u64a_big(ref_, a);
            let bb = xa_be_leaf_rw_r5u64a_big(ref_, b);
            let bc = xa_be_leaf_rw_u64_const(ref_, b);
            if ((rsym == "rt_div2") && al_truthy(&(au)) && (al_truthy(&(bu)) || al_truthy(&(br)))) {
                vec![
                    sym("udiv"),
                    sym("u"),
                    hn,
                    jn,
                    jp,
                    dead,
                    a,
                    b,
                    cons((if al_truthy(&(bu)) { sym("u") } else { sym("fx") }), true)
                ]
            } else if ((rsym == "rt_sub2") &&
                al_truthy(&(ar)) &&
                al_truthy(&(bb)) &&
                ((head(ar) - bb) >= 0) &&
                ((tail(ar) - bb) <= 18446744073709551615i128)) {
                vec![sym("usub"), sym("u"), hn, jn, jp, dead, a, b, bb]
            } else if ((rsym == "rt_mul2") && cm.contains_key(a) && al_eq(cm.get(a), sym("u")) && al_truthy(&(br))) {
                vec![
                    sym("umul"),
                    sym("u"),
                    hn,
                    jn,
                    jp,
                    dead,
                    a,
                    b,
                    (if (head(br) >= 0) { sym("nn") } else { sym("chk") })
                ]
            } else if ((rsym == "rt_mul2") && al_truthy(&(bu)) && al_truthy(&(ar))) {
                vec![
                    sym("umul"),
                    sym("u"),
                    hn,
                    jn,
                    jp,
                    dead,
                    b,
                    a,
                    (if (head(ar) >= 0) { sym("nn") } else { sym("chk") })
                ]
            } else if ((rsym == "rt_add2") && al_truthy(&(ab)) && (ab == -9223372036854775808) && al_truthy(&(bu))) {
                vec![sym("sadd"), sym("s"), hn, jn, jp, dead, b, a, ab]
            } else if ((rsym == "rt_add2") &&
                al_truthy(&(bb)) &&
                (bb == -9223372036854775808) &&
                cm.contains_key(a) &&
                al_eq(cm.get(a), sym("u"))) {
                vec![sym("sadd"), sym("s"), hn, jn, jp, dead, a, b, bb]
            } else if ((rsym == "rt_sub2") && al_truthy(&(as_)) && al_truthy(&(bc)) && (nth(1, bc) == 1)) {
                vec![sym("ssub1"), sym("s"), hn, jn, jp, dead, a, b, 1]
            } else {
                None
            }
        }
    }
}

/// Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown).
pub fn xa_be_leaf_rw_r5u64a_cmp_op(rsym: Val, uns_p: Val) -> Val {
    if (rsym == "rt_b_lt") {
        if al_truthy(&(uns_p)) {
            "l.ult"
        } else {
            "l.lt"
        }
    } else if (rsym == "rt_b_le") {
        if al_truthy(&(uns_p)) {
            "l.ule"
        } else {
            "l.le"
        }
    } else if (rsym == "rt_b_gt") {
        if al_truthy(&(uns_p)) {
            "l.ugt"
        } else {
            "l.gt"
        }
    } else if (rsym == "rt_b_ge") {
        if al_truthy(&(uns_p)) {
            "l.uge"
        } else {
            "l.ge"
        }
    } else if (rsym == "rt_b_num_eq") {
        "l.eq"
    } else {
        None
    }
}

/// Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
/// Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
pub fn xa_be_leaf_rw_r5u64a_cmp(ref_: Val, an: Val, cm: Val, hn: Val) -> Val {
    let hd = xa_be_leaf_rw_r5u64a_head(ref_, hn);
    if hd.is_none() {
        None
    } else {
        let fn_ = nth(0, hd);
        let cn = nth(1, hd);
        let mv = nth(4, hd);
        let fb = xa_be_leaf_rw_blk(ref_, fn_);
        let cb = xa_be_leaf_rw_blk(ref_, cn);
        if (!(al_truthy(&(fb)) &&
            al_truthy(&(cb)) &&
            (!al_truthy(&(xa_be_leaf_rw_cold_p(fb)))) &&
            al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, hn, 2))) &&
            al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb))) &&
            al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb))) &&
            (xa_be_leaf_rw_top(fb) == "br") &&
            (xa_be_leaf_rw_top(cb) == "br"))) {
            None
        } else {
            let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
            let cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
            let cis = xa_be_leaf_rb_insts(cb);
            let nc = xa_list_len(cis);
            let i0 = (if (nc == 3) { nth(0, cis) } else { (if ((nc == 4) && (xa_be_leaf_rw_op(nth(0, cis)) == "h.const")) { nth(1, cis) } else { None }) });
            let i1 = (if (nc == 3) { nth(1, cis) } else { (if (nc == 4) { nth(2, cis) } else { None }) });
            let i2 = (if (nc == 3) { nth(2, cis) } else { (if (nc == 4) { nth(3, cis) } else { None }) });
            let rsym = if (al_truthy(&(i0)) && (xa_list_len(xa_air_inst_args(i0)) == 3)) {
                xa_be_leaf_rw_rt_sym(i0)
            } else {
                ""
            };
            let ok_cold = if al_truthy(&(i0)) {
                if (nth(1, fta) == nth(1, cta)) {
                    if (nth(2, fta) == nth(2, cta)) {
                        if (xa_be_leaf_rw_op(i1) == "l.val.bits") {
                            if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), xa_be_leaf_rw_d0(i0)))) {
                                if (xa_be_leaf_rw_op(i2) == "l.ne") {
                                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 0), xa_be_leaf_rw_d0(i1)))) {
                                        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 1), 7))) {
                                            xa_be_leaf_rw_var_p(head(cta), xa_be_leaf_rw_d0(i2))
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
            };
            let a = (if al_truthy(&(ok_cold)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 1)) } else { None });
            let b = (if al_truthy(&(ok_cold)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 2)) } else { None });
            if (!(al_truthy(&(a)) &&
                al_truthy(&(b)) &&
                al_truthy(&(xa_be_leaf_rw_r5u64a_cmp_op(rsym, true))) &&
                al_truthy(&(xa_be_leaf_rw_r5u64a_mv_ok_p(ref_, an, hn, mv, a, b))) &&
                al_truthy(&(xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(ref_, fb, head(fta), rsym, a, b))))) {
                None
            } else {
                let au = (cm.contains_key(a) && al_eq(cm.get(a), sym("u")));
                let bu = (cm.contains_key(b) && al_eq(cm.get(b), sym("u")));
                let as_ = (cm.contains_key(a) && al_eq(cm.get(a), sym("s")));
                let bs = (cm.contains_key(b) && al_eq(cm.get(b), sym("s")));
                let ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a);
                let br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b);
                if ((al_truthy(&(au)) || al_truthy(&(bu))) &&
                    (al_truthy(&(au)) || (al_truthy(&(ar)) && (head(ar) >= 0))) &&
                    (al_truthy(&(bu)) || (al_truthy(&(br)) && (head(br) >= 0)))) {
                    let lop = xa_be_leaf_rw_r5u64a_cmp_op(rsym, true);
                    let rb = (if (al_truthy(&(au)) && (!al_truthy(&(bu))) && (rsym == "rt_b_ge")) { cons(sym("f"), a) } else { (if (al_truthy(&(au)) && (!al_truthy(&(bu))) && (rsym == "rt_b_lt")) { cons(true, a) } else { None }) });
                    vec![
                        sym("ucmp"),
                        lop,
                        hn,
                        fn_,
                        cn,
                        a,
                        b,
                        (if al_truthy(&(au)) { sym("raw") } else { sym("fx") }),
                        (if al_truthy(&(bu)) { sym("raw") } else { sym("fx") }),
                        nth(1, fta),
                        nth(2, fta),
                        rb
                    ]
                } else if ((al_truthy(&(as_)) || al_truthy(&(bs))) &&
                    (al_truthy(&(as_)) || al_truthy(&(ar))) &&
                    (al_truthy(&(bs)) || al_truthy(&(br)))) {
                    vec![
                        sym("scmp"),
                        xa_be_leaf_rw_r5u64a_cmp_op(rsym, None),
                        hn,
                        fn_,
                        cn,
                        a,
                        b,
                        (if al_truthy(&(as_)) { sym("raw") } else { sym("fx") }),
                        (if al_truthy(&(bs)) { sym("raw") } else { sym("fx") }),
                        nth(1, fta),
                        nth(2, fta),
                        None
                    ]
                } else {
                    None
                }
            }
        }
    }
}

/// Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params.
pub fn xa_be_leaf_rw_r5u64a_grow(ref_: Val, an: Val, tch: Val, cm: Val, am: Val) -> Val {
    let r1 = xa_be_leaf_rw_r5u64a_grow_ar(ref_, an, tch, ref_.get("order"), cm, am);
    let cm1 = head(r1);
    let am1 = tail(r1);
    let cm2 = xa_be_leaf_rw_r5u64a_grow_ps(ref_, tail(ref_.get("order")), cm1);
    if (cm2.len() == cm.len()) {
        cons(cm2, am1)
    } else {
        xa_be_leaf_rw_r5u64a_grow(ref_, an, tch, cm2, am1)
    }
}

pub fn xa_be_leaf_rw_r5u64a_grow_ar(ref_: Val, an: Val, tch: Val, ns: Val, cm: Val, am: Val) -> Val {
    if ns.is_none() {
        cons(cm, am)
    } else {
        let m = xa_be_leaf_rw_r5u64a_arith(ref_, an, tch, cm, head(ns));
        if (al_truthy(&(m)) && (!(cm.contains_key(nth(4, m))))) {
            xa_be_leaf_rw_r5u64a_grow_ar(ref_, an, tch, tail(ns), map_put(cm, nth(4, m), nth(1, m)), map_put(am, nth(4, m), m))
        } else {
            xa_be_leaf_rw_r5u64a_grow_ar(ref_, an, tch, tail(ns), cm, am)
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_grow_ps(ref_: Val, ns: Val, cm: Val) -> Val {
    if ns.is_none() {
        cm
    } else {
        let bn = head(ns);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let ps = xa_be_leaf_rb_params(b);
        let rs = (if pairp(ps) { xa_be_leaf_rw_refs_to(ref_, bn) } else { None });
        xa_be_leaf_rw_r5u64a_grow_ps(ref_, tail(ns), (if pairp(rs) { xa_be_leaf_rw_r5u64a_gp(ref_, ps, 0, rs, cm) } else { cm }))
    }
}

pub fn xa_be_leaf_rw_r5u64a_gp(ref_: Val, ps: Val, j: Val, rs: Val, cm: Val) -> Val {
    if ps.is_none() {
        cm
    } else {
        let pn = xa_air_v_param_name(head(ps));
        let st = if ((xa_air_v_param_type(head(ps)).to_string() == "val") && (!cm.contains_key(pn))) {
            xa_be_leaf_rw_r5u64a_pargs_sort(ref_, rs, j, cm, None, None)
        } else {
            None
        };
        xa_be_leaf_rw_r5u64a_gp(ref_, tail(ps), al_wrap((j + 1)), rs, (if al_truthy(&(st)) { map_put(cm, pn, st) } else { cm }))
    }
}

pub fn xa_be_leaf_rw_r5u64a_pargs_sort(ref_: Val, rs: Val, j: Val, cm: Val, cur: Val, has_cm: Val) -> Val {
    if rs.is_none() {
        if al_truthy(&(has_cm)) {
            cur
        } else {
            None
        }
    } else {
        let a = nth(j, nth(2, head(rs)));
        let vn = xa_be_leaf_rw_vname(a);
        if (al_truthy(&(vn)) && cm.contains_key(vn)) {
            let s = cm.get(vn);
            if (cur.is_none() || al_eq(cur, s)) {
                xa_be_leaf_rw_r5u64a_pargs_sort(ref_, tail(rs), j, cm, s, true)
            } else {
                None
            }
        } else if (al_truthy(&(vn)) &&
            (cur.is_none() || al_eq(cur, sym("s"))) &&
            al_truthy(&(xa_be_leaf_rw_r5u64a_sconst(ref_, vn)))) {
            xa_be_leaf_rw_r5u64a_pargs_sort(ref_, tail(rs), j, cm, sym("s"), has_cm)
        } else if (al_truthy(&(vn)) &&
            (cur.is_none() || al_eq(cur, sym("u"))) &&
            al_truthy(&(xa_be_leaf_rw_r5u64a_uconst(ref_, vn)))) {
            xa_be_leaf_rw_r5u64a_pargs_sort(ref_, tail(rs), j, cm, sym("u"), has_cm)
        } else {
            None
        }
    }
}

/// Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors.
pub fn xa_be_leaf_rw_r5u64a_cmps(ref_: Val, an: Val, cm: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        let m = xa_be_leaf_rw_r5u64a_cmp(ref_, an, cm, head(ns));
        xa_be_leaf_rw_r5u64a_cmps(ref_, an, cm, tail(ns), (if al_truthy(&(m)) { cons(m, acc) } else { acc }))
    }
}

/// Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
/// arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
/// heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
pub fn xa_be_leaf_rw_r5u64a_owned(am: Val, ks: Val, cmps: Val) -> Val {
    let r1 = xa_be_leaf_rw_r5u64a_own_ar(am, ks, HashMap::new(), HashMap::new(), HashMap::new());
    xa_be_leaf_rw_r5u64a_own_cmp(cmps, nth(0, r1), nth(1, r1), nth(2, r1), HashMap::new())
}

pub fn xa_be_leaf_rw_r5u64a_own_ar(am: Val, ks: Val, delm: Val, slm: Val, hdm: Val) -> Val {
    if ks.is_none() {
        vec![delm, slm, hdm]
    } else {
        let d = am.get(head(ks));
        if d.is_none() {
            xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), delm, slm, hdm)
        } else if (al_eq(nth(0, d), sym("sl-udiv")) ||
            al_eq(nth(0, d), sym("sl-usub")) ||
            al_eq(nth(0, d), sym("sl-sadd"))) {
            xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), delm, map_put(slm, nth(4, d), true), hdm)
        } else {
            xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), xa_be_leaf_rw_set_add(delm, nth(5, d)), slm, map_put(hdm, nth(2, d), true))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_own_cmp(cs: Val, delm: Val, slm: Val, hdm: Val, cmpm: Val) -> Val {
    if cs.is_none() {
        vec![delm, slm, hdm, cmpm]
    } else {
        let c = head(cs);
        xa_be_leaf_rw_r5u64a_own_cmp(tail(cs), map_put(map_put(delm, nth(3, c), true), nth(4, c), true), slm, map_put(hdm, nth(2, c), true), map_put(map_put(cmpm, nth(3, c), c), nth(4, c), c))
    }
}

/// True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
/// `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
pub fn xa_be_leaf_rw_r5u64a_bref_ok_p(ref_: Val, cm: Val, vs: Val, v: Val, bref: Val, rebox_ok: Val) -> Val {
    let tb = xa_be_leaf_rw_blk(ref_, nth(1, bref));
    if al_truthy(&(tb)) {
        xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, nth(2, bref), xa_be_leaf_rb_params(tb), rebox_ok)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_bargs_ok_p(cm: Val, vs: Val, v: Val, as_: Val, ps: Val, rebox_ok: Val) -> Val {
    if as_.is_none() {
        true
    } else if ps.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(as_), v))) {
        let pn = xa_air_v_param_name(head(ps));
        if al_truthy(&(if (cm.contains_key(pn) && al_eq(cm.get(pn), vs)) {
                true
            } else {
                (if al_truthy(&(rebox_ok)) { (!cm.contains_key(pn)) } else { None })
            })) {
            xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, tail(as_), tail(ps), rebox_ok)
        } else {
            None
        }
    } else {
        xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, tail(as_), tail(ps), rebox_ok)
    }
}

/// True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`.
pub fn xa_be_leaf_rw_r5u64a_term_ok_p(ref_: Val, cm: Val, vs: Val, v: Val, tm: Val) -> Val {
    let op = xa_air_term_op(tm).to_string();
    if (!(op == "ret")) {
        xa_be_leaf_rw_r5u64a_tops_ok_p(ref_, cm, vs, v, xa_air_term_args(tm))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r5u64a_tops_ok_p(ref_: Val, cm: Val, vs: Val, v: Val, os: Val) -> Val {
    if os.is_none() {
        true
    } else if (!pairp(head(os))) {
        xa_be_leaf_rw_r5u64a_tops_ok_p(ref_, cm, vs, v, tail(os))
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(os), v))) {
        None
    } else if al_eq(head(head(os)), sym("blk-ref")) {
        if al_truthy(&(xa_be_leaf_rw_r5u64a_bref_ok_p(ref_, cm, vs, v, head(os), None))) {
            xa_be_leaf_rw_r5u64a_tops_ok_p(ref_, cm, vs, v, tail(os))
        } else {
            None
        }
    } else if al_eq(head(head(os)), sym("sw-arm")) {
        xa_be_leaf_rw_r5u64a_tops_ok_p(ref_, cm, vs, v, xa_append_fast(tail(tail(head(os))), tail(os)))
    } else {
        xa_be_leaf_rw_r5u64a_tops_ok_p(ref_, cm, vs, v, tail(os))
    }
}

/// True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard.
pub fn xa_be_leaf_rw_r5u64a_tag_ok_p(ref_: Val, delm: Val, hdm: Val, tnm: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if al_truthy(&(if delm.contains_key(bn) {
                true
            } else {
                if (op == "l.eq") {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0))) {
                        xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            })) {
            xa_be_leaf_rw_r5u64a_tag_ok_p(ref_, delm, hdm, tnm, tail(ss))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm: Val, hdm: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if (delm.contains_key(nth(0, head(ss))) ||
        (al_eq(nth(1, head(ss)), sym("term")) && hdm.contains_key(nth(0, head(ss))))) {
        xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, tail(ss))
    } else {
        None
    }
}

/// True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
/// a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
pub fn xa_be_leaf_rw_r5u64a_uses_ok_p(ref_: Val, cm: Val, own: Val, v: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let delm = nth(0, own);
        let slm = nth(1, own);
        let hdm = nth(2, own);
        let cmpm = nth(3, own);
        let vs = cm.get(v);
        if al_truthy(&((if (al_eq(kind, sym("term")) && cmpm.contains_key(bn)) { {
                let c = cmpm.get(bn);
                let rb = nth(11, c);
                if al_truthy(&(xa_be_leaf_rw_r5u64a_bref_ok_p(ref_, cm, vs, v, nth(9, c), (if al_truthy(&(rb)) { (al_eq(head(rb), true) && (tail(rb) == v)) } else { None })))) {
                    xa_be_leaf_rw_r5u64a_bref_ok_p(ref_, cm, vs, v, nth(10, c), (if al_truthy(&(rb)) { (al_eq(head(rb), sym("f")) && (tail(rb) == v)) } else { None }))
                } else {
                    None
                }
            } } else { (if delm.contains_key(bn) { true } else { (if (al_eq(kind, sym("inst")) && slm.contains_key(xa_be_leaf_rw_d0(i))) { true } else { (if (al_eq(kind, sym("inst")) && (op == "l.val.bits")) { xa_be_leaf_rw_r5u64a_w_ok_p(ref_, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i))) } else { (if al_eq(kind, sym("term")) { xa_be_leaf_rw_r5u64a_term_ok_p(ref_, cm, vs, v, i) } else { None }) }) }) }) }))) {
            xa_be_leaf_rw_r5u64a_uses_ok_p(ref_, cm, own, v, tail(ss))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_w_ok_p(ref_: Val, delm: Val, hdm: Val, w: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if al_truthy(&(if delm.contains_key(bn) {
                true
            } else {
                al_or(
                    if (op == "l.and") {
                        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))) {
                            if (!((xa_be_leaf_rw_int_guard(ref_, w)).is_none())) {
                                true
                            } else {
                                xa_be_leaf_rw_r5u64a_tag_ok_p(ref_, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || if (op == "l.or") {
                        xa_be_leaf_rw_r5u64a_or_ok_p(ref_, delm, hdm, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
                    } else {
                        None
                    }
                )
            })) {
            xa_be_leaf_rw_r5u64a_w_ok_p(ref_, delm, hdm, w, tail(ss))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_or_ok_p(ref_: Val, delm: Val, hdm: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let kind = nth(1, s);
        let i = nth(2, s);
        let op = (if al_eq(kind, sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        if al_truthy(&(if delm.contains_key(bn) {
                true
            } else {
                if (op == "l.and") {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))) {
                        xa_be_leaf_rw_r5u64a_tag_ok_p(ref_, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            })) {
            xa_be_leaf_rw_r5u64a_or_ok_p(ref_, delm, hdm, tail(ss))
        } else {
            None
        }
    }
}

/// Prune `cm` to the greatest closed subset whose producers and consumers are all admitted.
pub fn xa_be_leaf_rw_r5u64a_prune(ref_: Val, an: Val, tch: Val, cm: Val, am: Val) -> Val {
    let cmps = xa_be_leaf_rw_r5u64a_cmps(ref_, an, cm, ref_.get("order"), None);
    let own = xa_be_leaf_rw_r5u64a_owned(am, map_keys(cm), cmps);
    let cm1 = xa_be_leaf_rw_r5u64a_keep(ref_, an, tch, cm, am, own, map_keys(cm), HashMap::new());
    if (cm1.len() == cm.len()) {
        vec![cm1, am, cmps]
    } else {
        xa_be_leaf_rw_r5u64a_prune(ref_, an, tch, cm1, am)
    }
}

pub fn xa_be_leaf_rw_r5u64a_keep(ref_: Val, an: Val, tch: Val, cm: Val, am: Val, own: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        let prod_ok = if am.contains_key(v) {
            (!((xa_be_leaf_rw_r5u64a_arith(ref_, an, tch, map_del(cm, v), nth(2, am.get(v)))).is_none()))
        } else {
            {
                let d = xa_be_leaf_rw_def(ref_, v);
                let b = if (al_truthy(&(d)) && al_eq(tail(d), sym("param"))) {
                    xa_be_leaf_rw_blk(ref_, head(d))
                } else {
                    None
                };
                let j = (if al_truthy(&(b)) { xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, 0) } else { None });
                if al_truthy(&(j)) {
                    al_eq(xa_be_leaf_rw_r5u64a_pargs_sort(ref_, xa_be_leaf_rw_refs_to(ref_, head(d)), j, cm, None, None), cm.get(v))
                } else {
                    None
                }
            }
        };
        xa_be_leaf_rw_r5u64a_keep(ref_, an, tch, cm, am, own, tail(ks), if (al_truthy(&(prod_ok)) &&
                al_truthy(&(xa_be_leaf_rw_r5u64a_uses_ok_p(ref_, cm, own, v, xa_be_leaf_rw_sites(ref_, v))))) {
            map_put(acc, v, cm.get(v))
        } else {
            acc
        })
    }
}

/// Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`.
pub fn xa_be_leaf_rw_r5u64a_raw(ref_: Val, pfx: Val, n: Val, kind: Val) -> Val {
    if al_eq(kind, sym("raw")) {
        vec![ref_, vec![sym("var"), n], None]
    } else if al_eq(kind, sym("uconst")) {
        vec![ref_, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_uconst(ref_, n)), None]
    } else if al_eq(kind, sym("sconst")) {
        vec![ref_, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_sconst(ref_, n)), None]
    } else {
        let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(pfx, "_w"), concat(pfx, "_u")], None);
        let wn = nth(0, head(fr));
        let un = nth(1, head(fr));
        vec![
            tail(fr),
            vec![sym("var"), un],
            vec![
                xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", vec![vec![sym("var"), n]]),
                xa_be_leaf_rw_mk(un, "i64", "l.sar", vec![vec![sym("var"), wn], vec![sym("imm-i"), 3]])
            ]
        ]
    }
}

/// Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed).
pub fn xa_be_leaf_rw_r5u64a_apply_cmps(ref_: Val, cm: Val, cmps: Val) -> Val {
    if cmps.is_none() {
        ref_
    } else {
        let c = head(cmps);
        let lop = nth(1, c);
        let hn = nth(2, c);
        let fn_ = nth(3, c);
        let cn = nth(4, c);
        let a = nth(5, c);
        let b = nth(6, c);
        let ak = nth(7, c);
        let bk = nth(8, c);
        let tr0 = nth(9, c);
        let fr0 = nth(10, c);
        let rb = nth(11, c);
        let hb = xa_be_leaf_rw_blk(ref_, hn);
        if hb.is_none() {
            xa_be_leaf_rw_r5u64a_apply_cmps(ref_, cm, tail(cmps))
        } else {
            let ra = xa_be_leaf_rw_r5u64a_raw(ref_, concat(hn, "_ca"), a, ak);
            let rb0 = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), concat(hn, "_cb"), b, bk);
            let fr1 = xa_be_leaf_rw_fresh(nth(0, rb0), concat(hn, "_cc"));
            let cnm = head(fr1);
            let r0 = tail(fr1);
            let is = xa_append_fast(
                nth(2, ra),
                xa_append_fast(nth(2, rb0), vec![xa_be_leaf_rw_mk(cnm, "b1", lop, vec![nth(1, ra), nth(1, rb0)])])
            );
            let tr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(r0, cm, hn, tr0, (if (al_truthy(&(rb)) && al_eq(head(rb), true)) { tail(rb) } else { None }));
            let fr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(head(tr_rb), cm, hn, fr0, (if (al_truthy(&(rb)) && al_eq(head(rb), sym("f"))) { tail(rb) } else { None }));
            let r1 = xa_be_leaf_rw_put_blk(
                head(fr_rb),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), is),
                    xa_air_mk_term("br", vec![vec![sym("var"), cnm], tail(tr_rb), tail(fr_rb)], None, None),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            let r2 = xa_be_leaf_rw_rm_blks(r1, vec![fn_, cn]);
            xa_be_leaf_rw_r5u64a_apply_cmps(r2, cm, tail(cmps))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_maybe_rebox(ref_: Val, cm: Val, hn: Val, bref: Val, uv: Val) -> Val {
    let tb = (if al_truthy(&(uv)) { xa_be_leaf_rw_blk(ref_, nth(1, bref)) } else { None });
    let ps = (if al_truthy(&(tb)) { xa_be_leaf_rb_params(tb) } else { None });
    if (uv.is_none() ||
        (!(al_truthy(&(xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, nth(2, bref), ps, uv)))))) {
        cons(ref_, bref)
    } else {
        let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(hn, "_rbx"), concat(hn, "_rbs"), concat(hn, "_rbf")], None);
        let rbn = nth(0, head(fr));
        let sh = nth(1, head(fr));
        let fx = nth(2, head(fr));
        let nargs = xa_be_leaf_rw_r5u64a_subst_as(cm, nth(2, bref), ps, uv, vec![sym("var"), fx], None);
        let rblk = xa_be_leaf_rb_mk(
            rbn,
            None,
            vec![
                xa_be_leaf_rw_mk(sh, "i64", "l.shl", vec![vec![sym("var"), uv], vec![sym("imm-i"), 3]]),
                xa_be_leaf_rw_mk(fx, "val", "l.fix.word", vec![vec![sym("var"), sh]])
            ],
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), nth(1, bref), nargs]], None, None),
            None
        );
        let r1 = xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(tail(fr), hn, rblk), vec![sym("r6ok"), rbn]);
        cons(r1, vec![sym("blk-ref"), rbn, None])
    }
}

pub fn xa_be_leaf_rw_r5u64a_needs_rebox_p(cm: Val, as_: Val, ps: Val, v: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        None
    } else if (al_truthy(&(xa_be_leaf_rw_var_p(head(as_), v))) &&
        (!cm.contains_key(xa_air_v_param_name(head(ps))))) {
        true
    } else {
        xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, tail(as_), tail(ps), v)
    }
}

pub fn xa_be_leaf_rw_r5u64a_subst_as(cm: Val, as_: Val, ps: Val, v: Val, rep: Val, acc: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        xa_rev_prepend(acc, as_)
    } else {
        let hit = if al_truthy(&(xa_be_leaf_rw_var_p(head(as_), v))) {
            (!cm.contains_key(xa_air_v_param_name(head(ps))))
        } else {
            None
        };
        xa_be_leaf_rw_r5u64a_subst_as(cm, tail(as_), tail(ps), v, rep, cons((if al_truthy(&(hit)) { rep } else { head(as_) }), acc))
    }
}

/// Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`.
pub fn xa_be_leaf_rw_r5u64a_apply_ar(ref_: Val, cm: Val, am: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let d = am.get(head(ks));
        if d.is_none() {
            xa_be_leaf_rw_r5u64a_apply_ar(ref_, cm, am, tail(ks))
        } else {
            xa_be_leaf_rw_r5u64a_apply_ar(xa_be_leaf_rw_r5u64a_one_ar(ref_, cm, d), cm, am, tail(ks))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64a_one_ar(ref_: Val, cm: Val, d: Val) -> Val {
    let kind = nth(0, d);
    let hn = nth(2, d);
    let jn = nth(3, d);
    let jp = nth(4, d);
    let dead = nth(5, d);
    let a = nth(6, d);
    let b = nth(7, d);
    let ex = nth(8, d);
    let hb = xa_be_leaf_rw_blk(ref_, hn);
    if hb.is_none() {
        ref_
    } else if (al_eq(kind, sym("sl-udiv")) || al_eq(kind, sym("sl-usub")) || al_eq(kind, sym("sl-sadd"))) {
        xa_be_leaf_rw_r5u64a_one_sl(ref_, cm, kind, hn, jn, jp, a, b, ex, hb)
    } else if al_eq(kind, sym("udiv")) {
        let bk = head(ex);
        let need_g = tail(ex);
        let ra = xa_be_leaf_rw_r5u64a_raw(ref_, concat(hn, "_da"), a, (if cm.contains_key(a) { sym("raw") } else { sym("uconst") }));
        let rb = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), concat(hn, "_db"), b, (if al_eq(bk, sym("u")) { sym("raw") } else { sym("fx") }));
        if (!al_truthy(&(need_g))) {
            let fr = xa_be_leaf_rw_fresh(nth(0, rb), concat(hn, "_dv"));
            let dn = head(fr);
            let is = xa_append_fast(
                nth(2, ra),
                xa_append_fast(
                    nth(2, rb),
                    vec![xa_be_leaf_rw_mk(dn, "i64", "l.udiv", vec![nth(1, ra), nth(1, rb)])]
                )
            );
            let r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), is),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), dn]]]], None, None),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_rm_blks(r1, dead),
                vec![sym("r5u64add"), hn, dn, "l.udiv", sym("add")]
            )
        } else {
            let fr = xa_be_leaf_rw_freshes(
                nth(0, rb),
                vec![concat(hn, "_dc"), concat(hn, "_dv"), concat(hn, "_dok"), concat(hn, "_dbl")],
                None
            );
            let dc = nth(0, head(fr));
            let dn = nth(1, head(fr));
            let okn = nth(2, head(fr));
            let bln = nth(3, head(fr));
            let his = xa_append_fast(
                nth(2, ra),
                xa_append_fast(
                    nth(2, rb),
                    vec![
                        xa_be_leaf_rw_mk(
                            dc,
                            "b1",
                            (if al_eq(bk, sym("u")) { "l.ne" } else { "l.gt" }),
                            vec![nth(1, rb), vec![sym("imm-i"), 0]]
                        )
                    ]
                )
            );
            let r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), dc], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            let okb = xa_be_leaf_rb_mk(
                okn,
                None,
                vec![xa_be_leaf_rw_mk(dn, "i64", "l.udiv", vec![nth(1, ra), nth(1, rb)])],
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), dn]]]], None, None),
                None
            );
            let blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"]);
            let r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), vec![sym("r6ok"), okn]), okn, blb),
                vec![sym("r8"), bln]
            );
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_rm_blks(r2, dead),
                vec![sym("r5u64add"), okn, dn, "l.udiv", sym("add")]
            )
        }
    } else if al_eq(kind, sym("usub")) {
        let ra = xa_be_leaf_rw_r5u64a_raw(ref_, concat(hn, "_sa"), a, sym("fx"));
        let fr = xa_be_leaf_rw_fresh(nth(0, ra), concat(hn, "_sb"));
        let dn = head(fr);
        let is = xa_append_fast(
            nth(2, ra),
            vec![xa_be_leaf_rw_mk(dn, "i64", "l.sub", vec![nth(1, ra), xa_be_leaf_rw_r5u64a_imm(ex)])]
        );
        let r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), is),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), dn]]]], None, None),
                xa_be_leaf_rb_attrs(hb)
            )
        );
        xa_be_leaf_rw_rm_blks(r1, dead)
    } else if al_eq(kind, sym("sadd")) {
        let fr = xa_be_leaf_rw_fresh(ref_, concat(hn, "_ad"));
        let dn = head(fr);
        let is = vec![xa_be_leaf_rw_mk(dn, "i64", "l.add", vec![xa_be_leaf_rw_r5u64a_imm(ex), vec![sym("var"), a]])];
        let r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), is),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), dn]]]], None, None),
                xa_be_leaf_rb_attrs(hb)
            )
        );
        xa_be_leaf_rw_rm_blks(r1, dead)
    } else if al_eq(kind, sym("umul")) {
        let rb = xa_be_leaf_rw_r5u64a_raw(ref_, concat(hn, "_mb"), b, sym("fx"));
        let fr = xa_be_leaf_rw_freshes(
            nth(0, rb),
            vec![
                concat(hn, "_mh"),
                concat(hn, "_mc"),
                concat(hn, "_mg"),
                concat(hn, "_mp"),
                concat(hn, "_mok1"),
                concat(hn, "_mok"),
                concat(hn, "_mbl")
            ],
            None
        );
        let mh = nth(0, head(fr));
        let mc = nth(1, head(fr));
        let mg = nth(2, head(fr));
        let mp = nth(3, head(fr));
        let ok1 = nth(4, head(fr));
        let okn = nth(5, head(fr));
        let bln = nth(6, head(fr));
        let blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"]);
        let okb = xa_be_leaf_rb_mk(
            okn,
            None,
            vec![xa_be_leaf_rw_mk(mp, "i64", "l.mul", vec![vec![sym("var"), a], nth(1, rb)])],
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), mp]]]], None, None),
            None
        );
        if al_eq(ex, sym("chk")) {
            let his = xa_append_fast(
                nth(2, rb),
                vec![xa_be_leaf_rw_mk(mg, "b1", "l.ge", vec![nth(1, rb), vec![sym("imm-i"), 0]])]
            );
            let r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), mg], vec![sym("blk-ref"), ok1, None], vec![sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            let o1b = xa_be_leaf_rb_mk(
                ok1,
                None,
                vec![
                    xa_be_leaf_rw_mk(mh, "i64", "l.umulh", vec![vec![sym("var"), a], nth(1, rb)]),
                    xa_be_leaf_rw_mk(mc, "b1", "l.eq", vec![vec![sym("var"), mh], vec![sym("imm-i"), 0]])
                ],
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), mc], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                    None,
                    None
                ),
                None
            );
            let r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(
                    xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, o1b), vec![sym("r6ok"), ok1]), ok1, okb),
                    vec![sym("r6ok"), okn]
                ), okn, blb),
                vec![sym("r8"), bln]
            );
            xa_be_leaf_rw_rm_blks(r2, dead)
        } else {
            let his = xa_append_fast(
                nth(2, rb),
                vec![
                    xa_be_leaf_rw_mk(mh, "i64", "l.umulh", vec![vec![sym("var"), a], nth(1, rb)]),
                    xa_be_leaf_rw_mk(mc, "b1", "l.eq", vec![vec![sym("var"), mh], vec![sym("imm-i"), 0]])
                ]
            );
            let r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), mc], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            let r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), vec![sym("r6ok"), okn]), okn, blb),
                vec![sym("r8"), bln]
            );
            xa_be_leaf_rw_rm_blks(r2, dead)
        }
    } else if al_eq(kind, sym("ssub1")) {
        let fr = xa_be_leaf_rw_freshes(
            ref_,
            vec![concat(hn, "_sd"), concat(hn, "_so"), concat(hn, "_sok"), concat(hn, "_sbl")],
            None
        );
        let sd = nth(0, head(fr));
        let so = nth(1, head(fr));
        let okn = nth(2, head(fr));
        let bln = nth(3, head(fr));
        let oi = xa_air_mk_inst(
            vec![vec![sd, "i64"], vec![so, "b1"]],
            "l.sub.ovf",
            vec![vec![sym("var"), a], vec![sym("imm-i"), 1]],
            None,
            None,
            None
        );
        let r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), vec![oi]),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), so], vec![sym("blk-ref"), bln, None], vec![sym("blk-ref"), okn, None]],
                    None,
                    None
                ),
                xa_be_leaf_rb_attrs(hb)
            )
        );
        let okb = xa_be_leaf_rb_mk(
            okn,
            None,
            None,
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), sd]]]], None, None),
            None
        );
        let blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"]);
        let r2 = xa_be_leaf_rw_log(
            xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), vec![sym("r6ok"), okn]), okn, blb),
            vec![sym("r8"), bln]
        );
        xa_be_leaf_rw_rm_blks(r2, dead)
    } else {
        ref_
    }
}

/// Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
/// replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
pub fn xa_be_leaf_rw_r5u64a_one_sl(ref_: Val, cm: Val, kind: Val, _hn: Val, call_i: Val, jp: Val, a: Val, b: Val, ex: Val, _hb: Val) -> Val {
    let df = xa_be_leaf_rw_def(ref_, jp);
    let hn = (if (al_truthy(&(df)) && (!(al_eq(tail(df), sym("param"))))) { head(df) } else { None });
    let hb = (if al_truthy(&(hn)) { xa_be_leaf_rw_blk(ref_, hn) } else { None });
    let sp = if al_truthy(&(hb)) {
        xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(hb), call_i, None)
    } else {
        None
    };
    if sp.is_none() {
        ref_
    } else {
        let pre = head(sp);
        let post = tail(tail(sp));
        if al_eq(kind, sym("sl-usub")) {
            let r0 = xa_be_leaf_rw_log(ref_, vec![sym("r5u64a"), hn, jp, "call.rt"]);
            let ra = xa_be_leaf_rw_r5u64a_raw(r0, concat(hn, "_sa"), a, sym("fx"));
            let ni = xa_be_leaf_rw_mk(jp, "i64", "l.sub", vec![nth(1, ra), xa_be_leaf_rw_r5u64a_imm(ex)]);
            xa_be_leaf_rw_put_blk(
                nth(0, ra),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(pre, xa_append_fast(nth(2, ra), cons(ni, post))),
                    xa_be_leaf_rb_term(hb),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
        } else if al_eq(kind, sym("sl-sadd")) {
            let r0 = xa_be_leaf_rw_log(ref_, vec![sym("r5u64a"), hn, jp, "call.rt"]);
            let ni = xa_be_leaf_rw_mk(jp, "i64", "l.add", vec![xa_be_leaf_rw_r5u64a_imm(ex), vec![sym("var"), a]]);
            xa_be_leaf_rw_put_blk(
                r0,
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(pre, cons(ni, post)),
                    xa_be_leaf_rb_term(hb),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
        } else if al_eq(kind, sym("sl-udiv")) {
            let bk = head(ex);
            let need_g = tail(ex);
            let ra = xa_be_leaf_rw_r5u64a_raw(ref_, concat(hn, "_da"), a, (if cm.contains_key(a) { sym("raw") } else { sym("uconst") }));
            let rb = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), concat(hn, "_db"), b, (if al_eq(bk, sym("u")) { sym("raw") } else { sym("fx") }));
            let ni = xa_be_leaf_rw_mk(jp, "i64", "l.udiv", vec![nth(1, ra), nth(1, rb)]);
            if (!al_truthy(&(need_g))) {
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_log(
                        xa_be_leaf_rw_put_blk(
                            nth(0, rb),
                            xa_be_leaf_rb_mk(
                                hn,
                                xa_be_leaf_rb_params(hb),
                                xa_append_fast(pre, xa_append_fast(nth(2, ra), xa_append_fast(nth(2, rb), cons(ni, post)))),
                                xa_be_leaf_rb_term(hb),
                                xa_be_leaf_rb_attrs(hb)
                            )
                        ),
                        vec![sym("r5u64a"), hn, jp, "call.rt"]
                    ),
                    vec![sym("r5u64add"), hn, jp, "l.udiv", sym("add")]
                )
            } else {
                let fr = xa_be_leaf_rw_freshes(
                    nth(0, rb),
                    vec![concat(hn, "_dc"), concat(hn, "_dok"), concat(hn, "_dbl")],
                    None
                );
                let dc = nth(0, head(fr));
                let okn = nth(1, head(fr));
                let bln = nth(2, head(fr));
                let his = xa_append_fast(
                    pre,
                    xa_append_fast(
                        nth(2, ra),
                        xa_append_fast(
                            nth(2, rb),
                            vec![
                                xa_be_leaf_rw_mk(
                                    dc,
                                    "b1",
                                    (if al_eq(bk, sym("u")) { "l.ne" } else { "l.gt" }),
                                    vec![nth(1, rb), vec![sym("imm-i"), 0]]
                                )
                            ]
                        )
                    )
                );
                let r1 = xa_be_leaf_rw_put_blk(
                    tail(fr),
                    xa_be_leaf_rb_mk(
                        hn,
                        xa_be_leaf_rb_params(hb),
                        his,
                        xa_air_mk_term(
                            "br",
                            vec![vec![sym("var"), dc], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                            None,
                            None
                        ),
                        xa_be_leaf_rb_attrs(hb)
                    )
                );
                let okb = xa_be_leaf_rb_mk(okn, None, cons(ni, post), xa_be_leaf_rb_term(hb), None);
                let blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"]);
                let r2 = xa_be_leaf_rw_log(
                    xa_be_leaf_rw_add_blk(xa_be_leaf_rw_add_blk(r1, hn, okb), okn, blb),
                    vec![sym("r9g"), hn, okn, bln, jp]
                );
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_log(r2, vec![sym("r5u64a"), okn, jp, "call.rt"]),
                    vec![sym("r5u64add"), okn, jp, "l.udiv", sym("add")]
                )
            }
        } else {
            ref_
        }
    }
}

/// Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`.
pub fn xa_be_leaf_rw_r5u64a_edges(ref_: Val, cm: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let bn = head(ns);
        let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, bn));
        let ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_r5u64a_eops(ref_, cm, xa_air_term_args(tm), None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        xa_be_leaf_rw_r5u64a_edges(xa_be_leaf_rw_set_term(ref_, bn, ntm), cm, tail(ns))
    }
}

pub fn xa_be_leaf_rw_r5u64a_eops(ref_: Val, cm: Val, os: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref"))) {
        let b = xa_be_leaf_rw_blk(ref_, nth(1, head(os)));
        xa_be_leaf_rw_r5u64a_eops(ref_, cm, tail(os), cons(
            vec![
                sym("blk-ref"),
                nth(1, head(os)),
                xa_be_leaf_rw_r5u64a_eargs(ref_, cm, nth(2, head(os)), xa_be_leaf_rb_params(b), None)
            ],
            acc
        ))
    } else {
        xa_be_leaf_rw_r5u64a_eops(ref_, cm, tail(os), cons(head(os), acc))
    }
}

pub fn xa_be_leaf_rw_r5u64a_eargs(ref_: Val, cm: Val, as_: Val, ps: Val, acc: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        reverse(acc)
    } else {
        let a = head(as_);
        let pn = xa_air_v_param_name(head(ps));
        let vn = (if cm.contains_key(pn) { xa_be_leaf_rw_vname(a) } else { None });
        let bv = if (al_truthy(&(vn)) && (!cm.contains_key(vn))) {
            xa_be_leaf_rw_r5u64a_big(ref_, vn)
        } else {
            None
        };
        xa_be_leaf_rw_r5u64a_eargs(ref_, cm, tail(as_), tail(ps), cons((if al_truthy(&(bv)) { xa_be_leaf_rw_r5u64a_imm(bv) } else { a }), acc))
    }
}

pub fn xa_be_leaf_rw_r5u64a_retype(ref_: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let d = xa_be_leaf_rw_def(ref_, head(ks));
        xa_be_leaf_rw_r5u64a_retype(if (al_truthy(&(d)) && al_eq(tail(d), sym("param"))) {
            xa_be_leaf_rw_retype_param(ref_, head(ks), "i64")
        } else {
            ref_
        }, tail(ks))
    }
}

/// Fold exempt `int` guards on every `v` in `ks`.
pub fn xa_be_leaf_rw_r5u64a_guards(ref_: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref_, head(ks)), None);
        let gs = xa_be_leaf_rw_r5u64_guards(ref_, ws, None);
        xa_be_leaf_rw_r5u64a_guards(xa_be_leaf_rw_fold_guards(ref_, gs), tail(ks))
    }
}

/// Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`.
pub fn xa_be_leaf_rw_r5u64a_sweep(ref_: Val, ks: Val) -> Val {
    let ws = xa_be_leaf_rw_r5u64a_all_words(ref_, ks, None);
    let ors = xa_be_leaf_rw_r5u64a_op_uses(ref_, ws, "l.or", None);
    let ands = xa_be_leaf_rw_r5u64a_op_uses(ref_, xa_append_fast(ors, ws), "l.and", None);
    let eqs = xa_be_leaf_rw_r5u64a_op_uses(ref_, ands, "l.eq", None);
    xa_be_leaf_rw_sweep(ref_, xa_append_fast(eqs, xa_append_fast(ands, xa_append_fast(ors, ws))))
}

pub fn xa_be_leaf_rw_r5u64a_all_words(ref_: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_leaf_rw_r5u64a_all_words(ref_, tail(ks), xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref_, head(ks)), acc))
    }
}

pub fn xa_be_leaf_rw_r5u64a_op_uses(ref_: Val, vs: Val, op: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xa_be_leaf_rw_r5u64a_op_uses(ref_, tail(vs), op, xa_be_leaf_rw_r5u64a_ou_ss(xa_be_leaf_rw_sites(ref_, head(vs)), op, acc))
    }
}

pub fn xa_be_leaf_rw_r5u64a_ou_ss(ss: Val, op: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if (al_eq(nth(1, head(ss)), sym("inst")) && (xa_be_leaf_rw_op(nth(2, head(ss))) == op)) {
        let d = xa_be_leaf_rw_d0(nth(2, head(ss)));
        xa_be_leaf_rw_r5u64a_ou_ss(tail(ss), op, (if al_truthy(&(member(d, acc))) { acc } else { cons(d, acc) }))
    } else {
        xa_be_leaf_rw_r5u64a_ou_ss(tail(ss), op, acc)
    }
}

/// True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`.
pub fn xa_be_leaf_rw_r5u64a_bails_ok_p(ref_: Val) -> Val {
    let rt = xa_be_leaf_rw_touched_res(xa_be_leaf_rw_dirty(ref_));
    let r1 = head(rt);
    let tch = tail(rt);
    xa_be_leaf_rw_r5u64a_bo_ns(r1, r1.get("order"), tch)
}

pub fn xa_be_leaf_rw_r5u64a_bo_ns(ref_: Val, ns: Val, tch: Val) -> Val {
    if ns.is_none() {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(ns)))))) &&
        tch.contains_key(head(ns))) {
        None
    } else {
        xa_be_leaf_rw_r5u64a_bo_ns(ref_, tail(ns), tch)
    }
}

/// (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
/// `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
/// to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
pub fn xa_be_leaf_rw_r5u64a(ref_: Val) -> Val {
    if (ref_.get("bigs").len() == 0) {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        if al_eq(an, sym("fail")) {
            sym("fail")
        } else {
            let rt = xa_be_leaf_rw_touched_res(ref1);
            let ref2 = head(rt);
            let tch = tail(rt);
            let gr = xa_be_leaf_rw_r5u64a_grow(ref2, an, tch, HashMap::new(), HashMap::new());
            let pr = if (head(gr).len() == 0) {
                None
            } else {
                xa_be_leaf_rw_r5u64a_prune(ref2, an, tch, head(gr), tail(gr))
            };
            let cm = (if al_truthy(&(pr)) { nth(0, pr) } else { HashMap::new() });
            let am = (if al_truthy(&(pr)) { nth(1, pr) } else { HashMap::new() });
            let cmps = (if al_truthy(&(pr)) { nth(2, pr) } else { None });
            if (cm.len() == 0) {
                sym("fail")
            } else {
                let ks = map_keys(cm);
                let r1 = xa_be_leaf_rw_r5u64a_guards(ref2, ks);
                let r2 = xa_be_leaf_rw_r5u64a_apply_cmps(r1, cm, cmps);
                let r3 = xa_be_leaf_rw_r5u64a_apply_ar(r2, cm, am, ks);
                let r4 = xa_be_leaf_rw_r5u64a_edges(r3, cm, r3.get("order"));
                let r5 = xa_be_leaf_rw_r5u64a_retype(r4, ks);
                let r6 = xa_be_leaf_rw_r5u64a_sweep(r5, ks);
                if ((!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r6, ks))))) ||
                    ((!al_truthy(&(xa_be_leaf_rw_r5u64a_bails_ok_p(r6)))) &&
                        al_truthy(&(xa_be_leaf_ub_has_mem_op_p(r6, r6.get("order")))))) {
                    sym("fail")
                } else {
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r6, vec![sym("r5u64a"), ks]))
                }
            }
        }
    }
}

/// Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
/// edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
pub fn xa_be_leaf_rw_ptr_closure(ref_: Val, pset: Val, qs: Val, acc: Val) -> Val {
    if qs.is_none() {
        acc
    } else {
        let r = xa_be_leaf_rw_ptr_q(ref_, pset, head(qs), xa_be_leaf_rw_sites(ref_, head(qs)), acc);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_ptr_closure(ref_, pset, tail(qs), r)
        }
    }
}

pub fn xa_be_leaf_rw_ptr_q(ref_: Val, pset: Val, q: Val, ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, q, pset))) {
            xa_be_leaf_rw_ptr_q(ref_, pset, q, tail(ss), acc)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(ins) == "l.val.bits") &&
            (xa_list_len(xa_air_inst_args(ins)) == 1) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), q))) &&
            (xa_be_leaf_rw_dty(ins) == "i64")) {
            xa_be_leaf_rw_ptr_q(ref_, pset, q, tail(ss), cons(cons(nth(0, s), ins), acc))
        } else {
            sym("fail")
        }
    }
}

/// Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`.
pub fn xa_be_leaf_rw_ptr_words(ref_: Val, ws: Val) -> Val {
    if ws.is_none() {
        ref_
    } else {
        let bn = head(head(ws));
        let ins = tail(head(ws));
        let ni = xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.shl",
            vec![xa_be_leaf_rw_arg(ins, 0), vec![sym("imm-i"), 3]],
            None,
            xa_air_inst_src(ins),
            None
        );
        xa_be_leaf_rw_ptr_words(xa_be_leaf_rw_repl_inst(ref_, bn, ins, ni), tail(ws))
    }
}

/// True when every name of qs is a block or function parameter of type `val`.
pub fn xa_be_leaf_rw_val_params_p(ref_: Val, qs: Val) -> Val {
    if qs.is_none() {
        true
    } else if al_truthy(&({
        let d = xa_be_leaf_rw_def(ref_, head(qs));
        let b = if (pairp(d) && al_eq(tail(d), sym("param"))) {
            xa_be_leaf_rw_blk(ref_, head(d))
        } else {
            None
        };
        let p = if al_truthy(&(b)) {
            xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(b), head(qs))
        } else {
            None
        };
        (if al_truthy(&(p)) { (xa_air_v_param_type(p).to_string() == "val") } else { None })
    })) {
        xa_be_leaf_rw_val_params_p(ref_, tail(qs))
    } else {
        None
    }
}

/// Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
/// or `(l.sar w (i 3))`.
pub fn xa_be_leaf_rw_ptr_deref_p(ref_: Val, ws: Val) -> Val {
    if ws.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_untag3_p(xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(tail(head(ws))))))) {
        true
    } else {
        xa_be_leaf_rw_ptr_deref_p(ref_, tail(ws))
    }
}

pub fn xa_be_leaf_rw_untag3_p(ss: Val) -> Val {
    if ss.is_none() {
        None
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            if ((xa_be_leaf_rw_op(i) == "l.shr") || (xa_be_leaf_rw_op(i) == "l.sar")) {
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 3)
            } else {
                None
            }
        } else {
            None
        }
    })) {
        true
    } else {
        xa_be_leaf_rw_untag3_p(tail(ss))
    }
}

/// Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
/// immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
/// tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
pub fn xa_be_leaf_rw_ptr_free_p(ref_: Val, ws: Val) -> Val {
    if ws.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_ptr_free_ss(xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(tail(head(ws))))))) {
        xa_be_leaf_rw_ptr_free_p(ref_, tail(ws))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_ptr_free_ss(ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            al_or(
                if ((xa_be_leaf_rw_op(i) == "l.shr") || (xa_be_leaf_rw_op(i) == "l.sar")) {
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 3)
                } else {
                    None
                },
                || if al_truthy(&(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(i)))) {
                    al_or(
                        xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, 0)),
                        || xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, 1))
                    )
                } else {
                    None
                }
            )
        } else {
            None
        }
    })) {
        xa_be_leaf_rw_ptr_free_ss(tail(ss))
    } else {
        None
    }
}

/// (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
/// its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
/// parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
/// carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
/// profitability filters, fails the transaction.
pub fn xa_be_leaf_rw_r11_ptr(ref_: Val, pn: Val) -> Val {
    let tg = ref_.get("tags").get(pn);
    let pset = if ((tg == "tagged-56-ptr") && al_truthy(&(xa_be_leaf_rw_entry_pass_p(ref_, pn)))) {
        xa_be_leaf_rw_pass_closure(ref_, vec![pn])
    } else {
        None
    };
    let ws = if (al_truthy(&(pset)) && al_truthy(&(xa_be_leaf_rw_val_params_p(ref_, pset)))) {
        xa_be_leaf_rw_ptr_closure(ref_, pset, pset, None)
    } else {
        sym("fail")
    };
    if (al_eq(ws, sym("fail")) ||
        (!(al_truthy(&(xa_be_leaf_rw_ptr_deref_p(ref_, ws))) ||
            al_truthy(&(xa_be_leaf_rw_ptr_free_p(ref_, ws)))))) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_ptr_words(ref_, ws), pset, "i64");
        if (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r1, pset))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(r1, "tags", map_put(r1.get("tags"), pn, "raw-ptr56")),
                    vec![sym("r11"), pn, "raw-ptr56"]
                )
            )
        }
    }
}

/// `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
/// and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
pub fn xa_be_leaf_rw_shift_src(ref_: Val, w: Val, op: Val, amax: Val) -> Val {
    let i = xa_be_leaf_rw_dop(ref_, w, op);
    let k = (if al_truthy(&(i)) { xa_be_leaf_rw_arg(i, 1) } else { None });
    let x = (if al_truthy(&(i)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)) } else { None });
    if (al_truthy(&(x)) &&
        (xa_list_len(xa_air_inst_args(i)) == 2) &&
        (xa_be_leaf_rw_dty(i) == "i64") &&
        (xa_be_leaf_rw_ty(ref_, x) == "i64") &&
        pairp(k) &&
        al_eq(head(k), sym("imm-i")) &&
        numberp(nth(1, k)) &&
        (nth(1, k) >= 1) &&
        (nth(1, k) <= amax)) {
        cons(x, nth(1, k))
    } else {
        None
    }
}

/// `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil.
pub fn xa_be_leaf_rw_shl_src(ref_: Val, w: Val) -> Val {
    xa_be_leaf_rw_shift_src(ref_, w, "l.shl", 62)
}

/// `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil.
pub fn xa_be_leaf_rw_sar_src(ref_: Val, w: Val) -> Val {
    xa_be_leaf_rw_shift_src(ref_, w, "l.sar", 3)
}

/// Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil.
pub fn xa_be_leaf_rw_imm_s(o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1, o))) {
        head(xa_be_leaf_iv_word(nth(1, o)))
    } else {
        None
    }
}

/// Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil.
pub fn xa_be_leaf_rw_shamt(o: Val) -> Val {
    if (pairp(o) &&
        al_eq(head(o), sym("imm-i")) &&
        numberp(nth(1, o)) &&
        (nth(1, o) >= 1) &&
        (nth(1, o) <= 63)) {
        nth(1, o)
    } else {
        None
    }
}

/// True when the signed view of x at block bn lies in [lo, hi].
pub fn xa_be_leaf_rw_src_in_p(an: Val, bn: Val, x: Val, lo: Val, hi: Val) -> Val {
    let v = xa_be_leaf_rw_av(an, bn, vec![sym("var"), x]);
    ((!(al_eq(v, sym("bot")))) && ((xa_be_leaf_iv_lo(v) >= lo) && (xa_be_leaf_iv_hi(v) <= hi)))
}

/// Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
/// `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
/// where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
/// 'ceil, giving `(imm . (imm-i k'))`; else nil.
pub fn xa_be_leaf_rw_r12_opnd(ref_: Val, an: Val, bn: Val, o: Val, a: Val, lo: Val, rd: Val) -> Val {
    let xs = xa_be_leaf_rw_shl_src(ref_, xa_be_leaf_rw_vname(o));
    let m = xa_be_leaf_iv_pow2(a);
    let sw = xa_be_leaf_rw_imm_s(o);
    if (al_truthy(&(xs)) &&
        (tail(xs) == a) &&
        al_truthy(&(xa_be_leaf_rw_src_in_p(an, bn, head(xs), lo, (xa_be_leaf_iv_pow2(al_wrap((63 - a))) - 1))))) {
        cons(sym("src"), vec![sym("var"), head(xs)])
    } else if (sw.is_none() || ((lo >= 0) && (sw < 0))) {
        None
    } else if al_eq(rd, sym("floor")) {
        cons(sym("imm"), vec![sym("imm-i"), xa_be_leaf_iv_fdiv(sw, m)])
    } else if al_eq(rd, sym("ceil")) {
        cons(sym("imm"), vec![sym("imm-i"), (0 - xa_be_leaf_iv_fdiv((0 - sw), m))])
    } else if (al_mod(sw, m) == 0) {
        cons(sym("imm"), vec![sym("imm-i"), al_div(sw, m)])
    } else {
        None
    }
}

/// Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
/// (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
/// `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
pub fn xa_be_leaf_rw_r12_round(op: Val, right_p: Val) -> Val {
    if ((op == "l.eq") || (op == "l.ne")) {
        sym("exact")
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.lt", "l.ult", "l.ge", "l.uge"]))) {
        if al_truthy(&(right_p)) {
            sym("ceil")
        } else {
            sym("floor")
        }
    } else {
        if al_truthy(&(right_p)) {
            sym("floor")
        } else {
            sym("ceil")
        }
    }
}

/// True when every variable operand of os has AIR type `i64`.
pub fn xa_be_leaf_rw_i64_opnds_p(ref_: Val, os: Val) -> Val {
    if os.is_none() {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_vname(head(os)))) &&
        (!(xa_be_leaf_rw_ty(ref_, xa_be_leaf_rw_vname(head(os))) == "i64"))) {
        None
    } else {
        xa_be_leaf_rw_i64_opnds_p(ref_, tail(os))
    }
}

/// Shift a of the first shift-word operand of a compare, or nil.
pub fn xa_be_leaf_rw_r12_cmp_a(ref_: Val, os: Val) -> Val {
    if os.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_shl_src(ref_, xa_be_leaf_rw_vname(head(os))))) {
        tail(xa_be_leaf_rw_shl_src(ref_, xa_be_leaf_rw_vname(head(os))))
    } else {
        xa_be_leaf_rw_r12_cmp_a(ref_, tail(os))
    }
}

/// R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
/// the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
/// analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
/// name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
/// read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
/// `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
/// keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
/// decide identically.
pub fn xa_be_leaf_rw_keep_an(ref_: Val) -> Val {
    ref_
}

/// Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0.
pub fn xa_be_leaf_rw_r12_set(ref_: Val, bn: Val, ins: Val, nm: Val, op: Val, x: Val, k: Val) -> Val {
    xa_be_leaf_rw_keep_an(if (k == 0) {
        xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, nm, vec![sym("var"), x]), nm, sym("r12"))
    } else {
        xa_be_leaf_rw_log(
            xa_be_leaf_rw_repl_inst(
                ref_,
                bn,
                ins,
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), x], vec![sym("imm-i"), k]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            ),
            vec![sym("r12"), bn, nm]
        )
    })
}

/// Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
/// for an immediate multiple of 2^a, else nil.
pub fn xa_be_leaf_rw_r12_dopnd(ref_: Val, o: Val, a: Val) -> Val {
    let xs = xa_be_leaf_rw_shl_src(ref_, xa_be_leaf_rw_vname(o));
    if (al_truthy(&(xs)) &&
        (tail(xs) == a) &&
        (xa_be_leaf_rw_nuses(ref_, xa_be_leaf_rw_vname(o)) == 1)) {
        vec![sym("var"), head(xs)]
    } else if (al_truthy(&(xa_be_leaf_rw_imm_s(o))) &&
        (al_mod(xa_be_leaf_rw_imm_s(o), xa_be_leaf_iv_pow2(a)) == 0)) {
        vec![sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(o), xa_be_leaf_iv_pow2(a))]
    } else {
        None
    }
}

/// True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
/// `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
pub fn xa_be_leaf_rw_sar_a_uses_p(ss: Val, nm: Val, a: Val, g: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let i = nth(2, head(ss));
        if al_eq(nth(1, head(ss)), sym("inst")) {
            al_or(
                if ((xa_be_leaf_rw_op(i) == "l.sar") || (xa_be_leaf_rw_op(i) == "l.shr")) {
                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), nm))) {
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), a)
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if al_truthy(&(g)) {
                    if al_truthy(&(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(i), vec!["l.add", "l.sub", "l.and", "l.or", "l.xor"]))) {
                        (xa_be_leaf_rw_dty(i) == "i64")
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
    })) {
        xa_be_leaf_rw_sar_a_uses_p(tail(ss), nm, a, g)
    } else {
        None
    }
}

/// Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
/// when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
/// as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
pub fn xa_be_leaf_rw_r12_yfold(ref_: Val, o: Val, a: Val) -> Val {
    let y = xa_be_leaf_rw_vname(o);
    let si = (if al_truthy(&(y)) { xa_be_leaf_rw_shift_src(ref_, y, "l.sar", 63) } else { None });
    let hi = if (al_truthy(&(y)) && si.is_none()) {
        xa_be_leaf_rw_shift_src(ref_, y, "l.shr", 63)
    } else {
        None
    };
    if al_truthy(&(si)) {
        vec!["l.sar", head(si), xa_be_leaf_iv_min(63, al_wrap((tail(si) + a)))]
    } else if (al_truthy(&(hi)) && (al_wrap((tail(hi) + a)) <= 63)) {
        vec!["l.shr", head(hi), al_wrap((tail(hi) + a))]
    } else {
        None
    }
}

/// Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
/// `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
pub fn xa_be_leaf_rw_r12_mask(o: Val, a: Val) -> Val {
    let sw = xa_be_leaf_rw_imm_s(o);
    if (al_truthy(&(sw)) &&
        (sw >= 0) &&
        (al_mod(sw, xa_be_leaf_iv_pow2(a)) == 0) &&
        (al_div(sw, xa_be_leaf_iv_pow2(a)) < xa_be_leaf_iv_pow2(al_wrap((64 - a))))) {
        al_div(sw, xa_be_leaf_iv_pow2(a))
    } else {
        None
    }
}

/// (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
/// `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
/// with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
/// `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
/// present). Applied only when every read of the result is a right shift by a or another distribution candidate.
pub fn xa_be_leaf_rw_r12_dist(ref_: Val, bn: Val, ins: Val, nm: Val, op: Val, g: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    let a0 = xa_be_leaf_rw_r12_cmp_a(ref_, as_);
    let a = (if al_truthy(&(a0)) { a0 } else { (if ((op == "l.and") &&
        (al_truthy(&(xa_be_leaf_rw_r12_mask(nth(0, as_), 3))) ||
            al_truthy(&(xa_be_leaf_rw_r12_mask(nth(1, as_), 3))))) { 3 } else { None }) });
    let p = (if al_truthy(&(a)) { xa_be_leaf_rw_r12_dopnd(ref_, nth(0, as_), a) } else { None });
    let q = (if al_truthy(&(a)) { xa_be_leaf_rw_r12_dopnd(ref_, nth(1, as_), a) } else { None });
    let fy = (if (a.is_none() || (!al_truthy(&(g))) || (!(op == "l.and"))) { None } else { (if (p.is_none() &&
        pairp(q) &&
        al_eq(head(q), sym("imm-i")) &&
        al_truthy(&(xa_be_leaf_rw_r12_mask(nth(1, as_), a)))) { cons(0, xa_be_leaf_rw_r12_yfold(ref_, nth(0, as_), a)) } else { (if (q.is_none() &&
        pairp(p) &&
        al_eq(head(p), sym("imm-i")) &&
        al_truthy(&(xa_be_leaf_rw_r12_mask(nth(0, as_), a)))) { cons(1, xa_be_leaf_rw_r12_yfold(ref_, nth(1, as_), a)) } else { None }) }) });
    let ss = xa_be_leaf_rw_sites(ref_, nm);
    if (a.is_none() || (!pairp(ss)) || (!(al_truthy(&(xa_be_leaf_rw_sar_a_uses_p(ss, nm, a, g)))))) {
        sym("fail")
    } else if (al_truthy(&(p)) &&
        al_truthy(&(q)) &&
        (al_eq(head(p), sym("var")) || al_eq(head(q), sym("var")))) {
        xa_be_leaf_rw_r12_dist_emit(ref_, bn, ins, nm, op, a, p, q, None, g)
    } else if (al_truthy(&(fy)) && al_truthy(&(tail(fy)))) {
        xa_be_leaf_rw_r12_dist_mask(ref_, bn, ins, nm, a, head(fy), tail(fy), (if (head(fy) == 0) { q } else { p }))
    } else {
        sym("fail")
    }
}

/// Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
/// its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
/// that starts the next R12g pass).
pub fn xa_be_leaf_rw_r12_dist_emit(ref_: Val, bn: Val, ins: Val, nm: Val, op: Val, a: Val, p: Val, q: Val, pre: Val, g: Val) -> Val {
    let fr = xa_be_leaf_rw_fresh(ref_, concat(nm, "_r12t"));
    let tn = head(fr);
    let r1 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_repl_inst_many(
            tail(fr),
            bn,
            ins,
            xa_append_fast(
                pre,
                vec![
                    xa_be_leaf_rw_mk(tn, "i64", op, vec![p, q]),
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.shl",
                        vec![vec![sym("var"), tn], vec![sym("imm-i"), a]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    )
                ]
            )
        ),
        vec![sym("r12"), bn, nm]
    );
    if al_truthy(&(g)) {
        xa_be_leaf_rw_keep_an(r1)
    } else {
        xa_be_leaf_rw_dirty(r1)
    }
}

/// Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order.
pub fn xa_be_leaf_rw_r12_dist_mask(ref_: Val, bn: Val, ins: Val, nm: Val, a: Val, side: Val, fold: Val, m: Val) -> Val {
    let fr = xa_be_leaf_rw_fresh(ref_, concat(nm, "_r12y"));
    let yn = head(fr);
    let yi = xa_be_leaf_rw_mk(
        yn,
        "i64",
        nth(0, fold),
        vec![vec![sym("var"), nth(1, fold)], vec![sym("imm-i"), nth(2, fold)]]
    );
    if (side == 0) {
        xa_be_leaf_rw_r12_dist_emit(tail(fr), bn, ins, nm, "l.and", a, vec![sym("var"), yn], m, vec![yi], true)
    } else {
        xa_be_leaf_rw_r12_dist_emit(tail(fr), bn, ins, nm, "l.and", a, m, vec![sym("var"), yn], vec![yi], true)
    }
}

/// (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
/// `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
/// drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
/// `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
/// or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
/// compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
/// rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
/// `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
/// `x -> x * 2^a` is then exact and strictly monotonic in both views.
pub fn xa_be_leaf_rw_r12(ref_: Val, nm: Val) -> Val {
    xa_be_leaf_rw_r12_opt(ref_, nm, None)
}

/// R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
/// further distribution candidates).
pub fn xa_be_leaf_rw_r12_opt(ref_: Val, nm: Val, g: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let d = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_rw_def(ref1, nm) });
    let ins = (if (pairp(d) && (!(al_eq(tail(d), sym("param"))))) { tail(d) } else { None });
    let bn = (if al_truthy(&(ins)) { head(d) } else { None });
    let op = (if al_truthy(&(ins)) { xa_be_leaf_rw_op(ins) } else { "" });
    let two = if al_truthy(&(ins)) {
        (
            (xa_list_len(xa_air_inst_args(ins)) == 2) &&
            (xa_be_leaf_rw_dty(ins) == (if al_truthy(&(xa_be_leaf_iv_cmp_op_p(op))) { "b1" } else { "i64" }))
        )
    } else {
        None
    };
    let b = (if al_truthy(&(two)) { xa_be_leaf_rw_shamt(xa_be_leaf_rw_arg(ins, 1)) } else { None });
    let w = (if al_truthy(&(two)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ins, 0)) } else { None });
    if (al_truthy(&(b)) &&
        al_truthy(&(w)) &&
        ((op == "l.sar") || (op == "l.shr")) &&
        al_truthy(&(xa_be_leaf_rw_shl_src(ref1, w)))) {
        let xs = xa_be_leaf_rw_shl_src(ref1, w);
        let x = head(xs);
        let a = tail(xs);
        let hi = (xa_be_leaf_iv_pow2(al_wrap((63 - a))) - 1);
        if (!(al_truthy(&(xa_be_leaf_rw_src_in_p(an, bn, x, (if (op == "l.sar") { (0 - xa_be_leaf_iv_pow2(al_wrap((63 - a)))) } else { 0 }), hi))))) {
            sym("fail")
        } else if (a >= b) {
            xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_wrap((a - b)))
        } else {
            xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, op, x, al_wrap((b - a)))
        }
    } else if (al_truthy(&(b)) &&
        al_truthy(&(w)) &&
        (op == "l.shl") &&
        al_truthy(&(xa_be_leaf_rw_sar_src(ref1, w)))) {
        let xs = xa_be_leaf_rw_sar_src(ref1, w);
        let x = head(xs);
        let a = tail(xs);
        let v = xa_be_leaf_rw_av(an, bn, vec![sym("var"), x]);
        if (al_eq(v, sym("bot")) || (!al_truthy(&(xa_be_leaf_iv_z(v))))) {
            sym("fail")
        } else if (b >= a) {
            xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_wrap((b - a)))
        } else {
            xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.sar", x, al_wrap((a - b)))
        }
    } else if (al_truthy(&(two)) &&
        ((op == "l.add") ||
            (op == "l.sub") ||
            (al_truthy(&(g)) && al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.and", "l.or", "l.xor"])))))) {
        xa_be_leaf_rw_r12_dist(ref1, bn, ins, nm, op, g)
    } else if (al_truthy(&(two)) &&
        al_truthy(&(xa_be_leaf_iv_cmp_op_p(op))) &&
        al_truthy(&(xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins)))) &&
        al_truthy(&(xa_be_leaf_rw_i64_opnds_p(ref1, xa_air_inst_args(ins))))) {
        let a = xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins));
        let lo = if al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.ult", "l.ule", "l.ugt", "l.uge"]))) {
            0
        } else {
            (0 - xa_be_leaf_iv_pow2(al_wrap((63 - a))))
        };
        let p = xa_be_leaf_rw_r12_opnd(ref1, an, bn, xa_be_leaf_rw_arg(ins, 0), a, lo, xa_be_leaf_rw_r12_round(op, None));
        let q = xa_be_leaf_rw_r12_opnd(ref1, an, bn, xa_be_leaf_rw_arg(ins, 1), a, lo, xa_be_leaf_rw_r12_round(op, true));
        if (al_truthy(&(p)) &&
            al_truthy(&(q)) &&
            (al_eq(head(p), sym("src")) || al_eq(head(q), sym("src")))) {
            xa_be_leaf_rw_keep_an(xa_be_leaf_rw_log(
                xa_be_leaf_rw_repl_inst(
                    ref1,
                    bn,
                    ins,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        xa_air_inst_op(ins),
                        vec![tail(p), tail(q)],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                ),
                vec![sym("r12"), bn, nm]
            ))
        } else {
            sym("fail")
        }
    } else {
        sym("fail")
    }
}

/// True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8.
pub fn xa_be_leaf_rw_imm8_p(o: Val) -> Val {
    if al_truthy(&(xa_be_leaf_rw_imm_s(o))) {
        (al_mod(xa_be_leaf_rw_imm_s(o), 8) == 0)
    } else {
        None
    }
}

/// `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8.
pub fn xa_be_leaf_rw_iv8_step(ins: Val) -> Val {
    let op = xa_be_leaf_rw_op(ins);
    let as_ = xa_air_inst_args(ins);
    let a0 = (if pairp(as_) { head(as_) } else { None });
    let a1 = (if (pairp(as_) && pairp(tail(as_))) { nth(1, as_) } else { None });
    if ((!(xa_be_leaf_rw_dty(ins) == "i64")) || (!(xa_list_len(as_) == 2))) {
        None
    } else if ((op == "l.add") &&
        al_truthy(&(xa_be_leaf_rw_vname(a0))) &&
        al_truthy(&(xa_be_leaf_rw_imm8_p(a1)))) {
        cons(xa_be_leaf_rw_vname(a0), xa_be_leaf_rw_imm_s(a1))
    } else if ((op == "l.add") &&
        al_truthy(&(xa_be_leaf_rw_vname(a1))) &&
        al_truthy(&(xa_be_leaf_rw_imm8_p(a0)))) {
        cons(xa_be_leaf_rw_vname(a1), xa_be_leaf_rw_imm_s(a0))
    } else if ((op == "l.sub") &&
        al_truthy(&(xa_be_leaf_rw_vname(a0))) &&
        al_truthy(&(xa_be_leaf_rw_imm8_p(a1)))) {
        cons(xa_be_leaf_rw_vname(a0), (0 - xa_be_leaf_rw_imm_s(a1)))
    } else {
        None
    }
}

/// Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
/// `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
/// `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
/// overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
pub fn xa_be_leaf_rw_iv8_close(ref_: Val, an: Val, work: Val, st: Val, fuel: Val) -> Val {
    if work.is_none() {
        st
    } else if (fuel <= 0) {
        sym("fail")
    } else if (nth(0, st)).contains_key(head(work)) {
        xa_be_leaf_rw_iv8_close(ref_, an, tail(work), st, fuel)
    } else {
        let n = head(work);
        let st1 = vec![map_put(nth(0, st), n, true), nth(1, st), nth(2, st), nth(3, st)];
        let r = xa_be_leaf_rw_iv8_def(ref_, an, n, st1);
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            let u = xa_be_leaf_rw_iv8_uses(ref_, n, xa_be_leaf_rw_sites(ref_, n), head(r), tail(r));
            if al_eq(u, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_iv8_close(ref_, an, xa_append_fast(head(u), tail(work)), tail(u), al_wrap((fuel - 1)))
            }
        }
    }
}

/// Definition obligations of member n: `(new-work . st)` or 'fail.
pub fn xa_be_leaf_rw_iv8_def(ref_: Val, an: Val, n: Val, st: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, n);
    if d.is_none() {
        sym("fail")
    } else if al_eq(tail(d), sym("param")) {
        let bn = head(d);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let ps = xa_be_leaf_rb_params(b);
        let j = xa_be_leaf_rw_pidx(ps, n, 0);
        let p = (if al_truthy(&(j)) { nth(j, ps) } else { None });
        if (j.is_none() ||
            (bn == head(ref_.get("order"))) ||
            (!(xa_air_v_param_type(p).to_string() == "i64"))) {
            sym("fail")
        } else {
            let w = xa_be_leaf_rw_iv8_ins(ref_, an, xa_be_leaf_rw_refs_to(ref_, bn), j, None);
            if al_eq(w, sym("fail")) {
                sym("fail")
            } else {
                cons(w, vec![nth(0, st), nth(1, st), cons(cons(bn, j), nth(2, st)), nth(3, st)])
            }
        }
    } else {
        let bn = head(d);
        let ins = tail(d);
        let yc = xa_be_leaf_rw_iv8_step(ins);
        let v = if al_truthy(&(yc)) {
            xa_be_leaf_rw_av(an, bn, vec![sym("var"), head(yc)])
        } else {
            sym("bot")
        };
        if (al_eq(v, sym("bot")) ||
            ((xa_be_leaf_iv_lo(v) + tail(yc)) < xa_be_leaf_iv_smin()) ||
            ((xa_be_leaf_iv_hi(v) + tail(yc)) > xa_be_leaf_iv_smax())) {
            sym("fail")
        } else {
            cons(vec![head(yc)], vec![nth(0, st), cons(cons(bn, ins), nth(1, st)), nth(2, st), nth(3, st)])
        }
    }
}

/// Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail.
pub fn xa_be_leaf_rw_iv8_ins(ref_: Val, an: Val, rs: Val, j: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let a = nth(j, nth(2, head(rs)));
        let y = xa_be_leaf_rw_vname(a);
        let xs = (if al_truthy(&(y)) { xa_be_leaf_rw_shl_src(ref_, y) } else { None });
        if al_truthy(&(xa_be_leaf_rw_imm8_p(a))) {
            xa_be_leaf_rw_iv8_ins(ref_, an, tail(rs), j, acc)
        } else if (al_truthy(&(xs)) &&
            (tail(xs) == 3) &&
            al_truthy(&(xa_be_leaf_rw_src_in_p(an, nth(0, head(rs)), head(xs), (0 - xa_be_leaf_iv_pow2(60)), (xa_be_leaf_iv_pow2(60) - 1))))) {
            xa_be_leaf_rw_iv8_ins(ref_, an, tail(rs), j, acc)
        } else if (al_truthy(&(y)) && (!al_truthy(&(xs)))) {
            xa_be_leaf_rw_iv8_ins(ref_, an, tail(rs), j, cons(y, acc))
        } else {
            sym("fail")
        }
    }
}

/// Read obligations of member n over its sites ss: `(new-work . st)` or 'fail.
pub fn xa_be_leaf_rw_iv8_uses(ref_: Val, n: Val, ss: Val, work: Val, st: Val) -> Val {
    if ss.is_none() {
        cons(work, st)
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(ins) } else { "" });
        if ((op == "l.sar") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n))) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 3))) &&
            (xa_list_len(xa_air_inst_args(ins)) == 2) &&
            (xa_be_leaf_rw_dty(ins) == "i64")) {
            xa_be_leaf_rw_iv8_uses(ref_, n, tail(ss), work, vec![nth(0, st), nth(1, st), nth(2, st), cons(xa_be_leaf_rw_d0(ins), nth(3, st))])
        } else if ((op == "l.add") &&
            al_truthy(&(xa_be_leaf_rw_iv8_step(ins))) &&
            (head(xa_be_leaf_rw_iv8_step(ins)) == n) &&
            (xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), n, 0) == 1)) {
            xa_be_leaf_rw_iv8_uses(ref_, n, tail(ss), cons(xa_be_leaf_rw_d0(ins), work), st)
        } else if ((op == "l.sub") &&
            al_truthy(&(xa_be_leaf_rw_iv8_step(ins))) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n)))) {
            xa_be_leaf_rw_iv8_uses(ref_, n, tail(ss), cons(xa_be_leaf_rw_d0(ins), work), st)
        } else if (al_eq(nth(1, s), sym("term")) &&
            (xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, 0) == xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, 0))) {
            xa_be_leaf_rw_iv8_uses(ref_, n, tail(ss), xa_be_leaf_rw_iv8_targets(ref_, xa_be_leaf_iv_term_refs(ins), n, work), st)
        } else {
            sym("fail")
        }
    }
}

/// Parameter names receiving n through the block references rs.
pub fn xa_be_leaf_rw_iv8_targets(ref_: Val, rs: Val, n: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_rw_iv8_targets(ref_, tail(rs), n, xa_be_leaf_rw_iv8_tgt_ps(nth(2, head(rs)), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, nth(1, head(rs)))), n, acc))
    }
}

pub fn xa_be_leaf_rw_iv8_tgt_ps(as_: Val, ps: Val, n: Val, acc: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        acc
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(as_), n))) {
        xa_be_leaf_rw_iv8_tgt_ps(tail(as_), tail(ps), n, cons(head(head(ps)), acc))
    } else {
        xa_be_leaf_rw_iv8_tgt_ps(tail(as_), tail(ps), n, acc)
    }
}

/// Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged.
pub fn xa_be_leaf_rw_iv8_arg(ref_: Val, a: Val) -> Val {
    let xs = if al_truthy(&(xa_be_leaf_rw_vname(a))) {
        xa_be_leaf_rw_shl_src(ref_, xa_be_leaf_rw_vname(a))
    } else {
        None
    };
    if al_truthy(&(xa_be_leaf_rw_imm8_p(a))) {
        vec![sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(a), 8)]
    } else if (al_truthy(&(xs)) && (tail(xs) == 3)) {
        vec![sym("var"), head(xs)]
    } else {
        a
    }
}

pub fn xa_be_leaf_rw_iv8_nth(ref_: Val, xs: Val, j: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (j == 0) {
        xa_rev_prepend(acc, cons(xa_be_leaf_rw_iv8_arg(ref_, head(xs)), tail(xs)))
    } else {
        xa_be_leaf_rw_iv8_nth(ref_, tail(xs), al_wrap((j - 1)), cons(head(xs), acc))
    }
}

pub fn xa_be_leaf_rw_iv8_ops(ref_: Val, os: Val, bn: Val, j: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")) && (nth(1, head(os)) == bn)) {
        xa_be_leaf_rw_iv8_ops(ref_, tail(os), bn, j, cons(vec![sym("blk-ref"), bn, xa_be_leaf_rw_iv8_nth(ref_, nth(2, head(os)), j, None)], acc))
    } else if (pairp(head(os)) &&
        al_eq(head(head(os)), sym("sw-arm")) &&
        pairp(nth(2, head(os))) &&
        (nth(1, nth(2, head(os))) == bn)) {
        xa_be_leaf_rw_iv8_ops(ref_, tail(os), bn, j, cons(
            vec![
                sym("sw-arm"),
                nth(1, head(os)),
                vec![sym("blk-ref"), bn, xa_be_leaf_rw_iv8_nth(ref_, nth(2, nth(2, head(os))), j, None)]
            ],
            acc
        ))
    } else {
        xa_be_leaf_rw_iv8_ops(ref_, tail(os), bn, j, cons(head(os), acc))
    }
}

/// Descale argument j of every reference to member parameter block bn (over its predecessors pns).
pub fn xa_be_leaf_rw_iv8_edges(ref_: Val, pns: Val, bn: Val, j: Val) -> Val {
    if pns.is_none() {
        ref_
    } else {
        let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(pns)));
        xa_be_leaf_rw_iv8_edges(xa_be_leaf_rw_set_term(
            ref_,
            head(pns),
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_be_leaf_rw_iv8_ops(ref_, xa_air_term_args(tm), bn, j, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        ), tail(pns), bn, j)
    }
}

pub fn xa_be_leaf_rw_iv8_params(ref_: Val, ps: Val) -> Val {
    if ps.is_none() {
        ref_
    } else {
        let bn = head(head(ps));
        let pr = ref_.get("preds");
        let pns = (if pr.contains_key(bn) { map_keys(pr.get(bn)) } else { None });
        xa_be_leaf_rw_iv8_params(xa_be_leaf_rw_iv8_edges(ref_, pns, bn, tail(head(ps))), tail(ps))
    }
}

pub fn xa_be_leaf_rw_iv8_adds(ref_: Val, as_: Val) -> Val {
    if as_.is_none() {
        ref_
    } else {
        let bn = head(head(as_));
        let ins = tail(head(as_));
        let nas = xa_be_leaf_rw_iv8_ops_imm(xa_air_inst_args(ins), None);
        xa_be_leaf_rw_iv8_adds(xa_be_leaf_rw_repl_inst(
            ref_,
            bn,
            ins,
            xa_air_mk_inst(xa_air_inst_dsts(ins), xa_air_inst_op(ins), nas, None, xa_air_inst_src(ins), None)
        ), tail(as_))
    }
}

pub fn xa_be_leaf_rw_iv8_ops_imm(os: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_leaf_rw_imm8_p(head(os)))) {
        xa_be_leaf_rw_iv8_ops_imm(tail(os), cons(vec![sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(head(os)), 8)], acc))
    } else {
        xa_be_leaf_rw_iv8_ops_imm(tail(os), cons(head(os), acc))
    }
}

pub fn xa_be_leaf_rw_iv8_cons(ref_: Val, cs: Val) -> Val {
    if cs.is_none() {
        ref_
    } else {
        let ins = xa_be_leaf_rw_dinst(ref_, head(cs));
        let m = xa_be_leaf_rw_arg(ins, 0);
        xa_be_leaf_rw_iv8_cons(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, head(cs), m), head(cs), sym("r13")), tail(cs))
    }
}

/// (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
/// only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
/// names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
/// (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
pub fn xa_be_leaf_rw_r13(ref_: Val, q: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let st = if al_eq(an, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_rw_iv8_close(ref1, an, vec![q], vec![HashMap::new(), None, None, None], 64)
    };
    if (al_eq(st, sym("fail")) || (nth(3, st)).is_none() || (nth(2, st)).is_none()) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_iv8_params(ref1, nth(2, st));
        let r2 = xa_be_leaf_rw_iv8_adds(r1, nth(1, st));
        let r3 = xa_be_leaf_rw_iv8_cons(r2, nth(3, st));
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, vec![sym("r13"), q]))
    }
}

/// Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
/// parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
/// every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
/// a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
pub fn xa_be_leaf_rw_r14_close(ref_: Val, work: Val, st: Val, fuel: Val) -> Val {
    if work.is_none() {
        st
    } else if (fuel <= 0) {
        sym("fail")
    } else if (nth(0, st)).contains_key(head(work)) {
        xa_be_leaf_rw_r14_close(ref_, tail(work), st, fuel)
    } else {
        let n = head(work);
        let d = xa_be_leaf_rw_def(ref_, n);
        let bn = (if (pairp(d) && al_eq(tail(d), sym("param"))) { head(d) } else { None });
        let j = if al_truthy(&(bn)) {
            xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, bn)), n, 0)
        } else {
            None
        };
        if (j.is_none() || (bn == head(ref_.get("order"))) || (!(xa_be_leaf_rw_ty(ref_, n) == "val"))) {
            sym("fail")
        } else {
            let ins = xa_be_leaf_rw_r14_ins(ref_, xa_be_leaf_rw_refs_to(ref_, bn), j, None);
            let us = if al_eq(ins, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r14_uses(ref_, n, xa_be_leaf_rw_sites(ref_, n), None, nth(2, st))
            };
            if al_eq(us, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r14_close(ref_, xa_append_fast(ins, xa_append_fast(head(us), tail(work))), vec![map_put(nth(0, st), n, cons(bn, j)), cons(n, nth(1, st)), tail(us)], al_wrap((fuel - 1)))
            }
        }
    }
}

/// Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
/// argument is not a `val` variable.
pub fn xa_be_leaf_rw_r14_ins(ref_: Val, rs: Val, j: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let a = nth(j, nth(2, head(rs)));
        let y = xa_be_leaf_rw_vname(a);
        let d = (if al_truthy(&(y)) { xa_be_leaf_rw_def(ref_, y) } else { None });
        if (y.is_none() || (!(xa_be_leaf_rw_ty(ref_, y) == "val"))) {
            sym("fail")
        } else if (pairp(d) && al_eq(tail(d), sym("param")) && (!(head(d) == head(ref_.get("order"))))) {
            xa_be_leaf_rw_r14_ins(ref_, tail(rs), j, cons(y, acc))
        } else {
            xa_be_leaf_rw_r14_ins(ref_, tail(rs), j, acc)
        }
    }
}

/// Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail.
pub fn xa_be_leaf_rw_r14_uses(ref_: Val, n: Val, ss: Val, work: Val, ws: Val) -> Val {
    if ss.is_none() {
        cons(work, ws)
    } else {
        let s = head(ss);
        let ins = nth(2, s);
        if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(ins) == "l.val.bits") &&
            (xa_list_len(xa_air_inst_args(ins)) == 1) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n))) &&
            (xa_be_leaf_rw_dty(ins) == "i64") &&
            (!(al_truthy(&(xa_be_leaf_rw_r14_cmp_read_p(xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(ins)))))))) {
            xa_be_leaf_rw_r14_uses(ref_, n, tail(ss), work, cons(cons(nth(0, s), ins), ws))
        } else if (al_eq(nth(1, s), sym("term")) &&
            (!(xa_air_term_op(ins).to_string() == "switch")) &&
            (xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, 0) == xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, 0))) {
            xa_be_leaf_rw_r14_uses(ref_, n, tail(ss), xa_be_leaf_rw_iv8_targets(ref_, xa_be_leaf_iv_term_refs(ins), n, work), ws)
        } else {
            sym("fail")
        }
    }
}

/// True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
/// interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
pub fn xa_be_leaf_rw_r14_cmp_read_p(ss: Val) -> Val {
    if ss.is_none() {
        None
    } else if (al_eq(nth(1, head(ss)), sym("inst")) &&
        al_truthy(&(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(nth(2, head(ss))))))) {
        true
    } else {
        xa_be_leaf_rw_r14_cmp_read_p(tail(ss))
    }
}

/// Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
/// 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
/// sits at that slot, targets bn and has an argument j.
pub fn xa_be_leaf_rw_r14_set_arg(ref_: Val, pbn: Val, bn: Val, slot: Val, j: Val, o: Val) -> Val {
    let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, pbn));
    let op = xa_air_term_op(tm).to_string();
    let ta = xa_air_term_args(tm);
    let r = (if (op == "jump") { xa_be_leaf_rw_r14_args(ta, 0, bn, slot, j, o, None, 0) } else { (if (((op == "br") || (op == "switch")) && pairp(ta)) { {
        let rr = xa_be_leaf_rw_r14_args(tail(ta), (if (op == "br") { 1 } else { 3 }), bn, slot, j, o, None, 0);
        cons(cons(head(ta), head(rr)), tail(rr))
    } } else { cons(None, 0) }) });
    if (!(tail(r) == 1)) {
        sym("fail")
    } else {
        xa_be_leaf_rw_set_term(
            ref_,
            pbn,
            xa_air_mk_term(xa_air_term_op(tm), head(r), xa_air_term_src(tm), xa_air_term_attrs(tm))
        )
    }
}

/// Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
/// slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
pub fn xa_be_leaf_rw_r14_args(as_: Val, k: Val, bn: Val, slot: Val, j: Val, o: Val, acc: Val, hit: Val) -> Val {
    if as_.is_none() {
        cons(reverse(acc), hit)
    } else if (pairp(head(as_)) && al_eq(head(head(as_)), sym("blk-ref"))) {
        let ok = ((k == slot) && ((nth(1, head(as_)) == bn) && (j < xa_list_len(nth(2, head(as_))))));
        xa_be_leaf_rw_r14_args(tail(as_), al_wrap((k + 1)), bn, slot, j, o, cons(
            if al_truthy(&(ok)) {
                vec![sym("blk-ref"), bn, xa_be_leaf_rw_r14_nth(nth(2, head(as_)), j, o, None)]
            } else {
                head(as_)
            },
            acc
        ), (if al_truthy(&(ok)) { al_wrap((hit + 1)) } else { hit }))
    } else if (pairp(head(as_)) &&
        al_eq(head(head(as_)), sym("sw-arm")) &&
        pairp(tail(tail(head(as_)))) &&
        pairp(nth(2, head(as_))) &&
        al_eq(head(nth(2, head(as_))), sym("blk-ref"))) {
        let br = nth(2, head(as_));
        let ok = ((k == slot) && ((nth(1, br) == bn) && (j < xa_list_len(nth(2, br)))));
        xa_be_leaf_rw_r14_args(tail(as_), al_wrap((k + 1)), bn, slot, j, o, cons(
            if al_truthy(&(ok)) {
                vec![
                    sym("sw-arm"),
                    nth(1, head(as_)),
                    vec![sym("blk-ref"), bn, xa_be_leaf_rw_r14_nth(nth(2, br), j, o, None)]
                ]
            } else {
                head(as_)
            },
            acc
        ), (if al_truthy(&(ok)) { al_wrap((hit + 1)) } else { hit }))
    } else {
        xa_be_leaf_rw_r14_args(tail(as_), k, bn, slot, j, o, cons(head(as_), acc), hit)
    }
}

pub fn xa_be_leaf_rw_r14_nth(xs: Val, j: Val, o: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (j == 0) {
        xa_rev_prepend(acc, cons(o, tail(xs)))
    } else {
        xa_be_leaf_rw_r14_nth(tail(xs), al_wrap((j - 1)), o, cons(head(xs), acc))
    }
}

/// Append instructions is to the end of block bn (before its terminator).
pub fn xa_be_leaf_rw_append_insts(ref_: Val, bn: Val, is: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_append_fast(xa_be_leaf_rb_insts(b), is),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    )
}

/// Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
/// is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
/// low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
/// w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
/// form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
pub fn xa_be_leaf_rw_r14_raw(ref_: Val, an: Val, pbn: Val, y: Val) -> Val {
    let fi = xa_be_leaf_rw_dop(ref_, y, "l.fix.word");
    let w0 = xa_be_leaf_rw_r14_fixw(ref_, y);
    let w = if (al_truthy(&(w0)) &&
            ((!(al_truthy(&(xa_be_x64_attr_flag_p(xa_air_inst_attrs(fi), "tag0"))))) ||
                al_truthy(&(xa_be_leaf_rw_r14_z_p(ref_, an, y, w0))))) {
        w0
    } else {
        None
    };
    let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(y, "_r14w"), concat(y, "_r14r")], None);
    let wn = nth(0, head(fr));
    let tn = nth(1, head(fr));
    if al_truthy(&(xa_be_leaf_rw_r14_const(ref_, y))) {
        cons(ref_, vec![sym("imm-i"), xa_be_leaf_rw_r14_const(ref_, y)])
    } else if al_truthy(&(w)) {
        cons(
            xa_be_leaf_rw_append_insts(tail(fr), pbn, vec![xa_be_leaf_rw_mk(tn, "i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]])]),
            vec![sym("var"), tn]
        )
    } else {
        cons(
            xa_be_leaf_rw_append_insts(tail(fr), pbn, vec![
                xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", vec![vec![sym("var"), y]]),
                xa_be_leaf_rw_mk(tn, "i64", "l.sar", vec![vec![sym("var"), wn], vec![sym("imm-i"), 3]])
            ]),
            vec![sym("var"), tn]
        )
    }
}

/// The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
/// `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
pub fn xa_be_leaf_rw_r14_fixw(ref_: Val, y: Val) -> Val {
    let fi = (if al_truthy(&(y)) { xa_be_leaf_rw_dop(ref_, y, "l.fix.word") } else { None });
    let w = if (al_truthy(&(fi)) && (xa_list_len(xa_air_inst_args(fi)) == 1)) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0))
    } else {
        None
    };
    if (al_truthy(&(w)) && (xa_be_leaf_rw_ty(ref_, w) == "i64")) {
        w
    } else {
        None
    }
}

/// True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
/// with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
pub fn xa_be_leaf_rw_r14_z_p(ref_: Val, an: Val, y: Val, w: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, y);
    al_or(
        xa_be_leaf_rw_r14_zs_p(ref_, w),
        || if al_truthy(&(an)) {
            if (!(al_eq(an, sym("fail")))) {
                if pairp(d) {
                    if (!(al_eq(xa_be_leaf_rw_av(an, head(d), vec![sym("var"), w]), sym("bot")))) {
                        xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, head(d), vec![sym("var"), w]))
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
}

/// Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
/// `(l.shl x (i k))` with `3 <= k <= 63`.
pub fn xa_be_leaf_rw_r14_zs_p(ref_: Val, w: Val) -> Val {
    let ai = xa_be_leaf_rw_dop(ref_, w, "l.and");
    let si = xa_be_leaf_rw_shift_src(ref_, w, "l.shl", 63);
    al_or(
        (if al_truthy(&(si)) { (tail(si) >= 3) } else { None }),
        || if al_truthy(&(ai)) {
            if (xa_list_len(xa_air_inst_args(ai)) == 2) {
                if (xa_be_leaf_rw_dty(ai) == "i64") {
                    al_or(
                        xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, 0)),
                        || xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, 1))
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
    )
}

pub fn xa_be_leaf_rw_r14_m8_p(o: Val) -> Val {
    let v = xa_be_leaf_rw_imm_s(o);
    (if al_truthy(&(v)) { (al_mod(v, 8) == 0) } else { None })
}

/// True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
/// analysis is then needed by `xa-be-leaf-rw-r14-raw`).
pub fn xa_be_leaf_rw_r14_need_an_p(ref_: Val, mem: Val, ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_r14_need_rs(ref_, mem, xa_be_leaf_rw_refs_to(ref_, head(mem.get(head(ms)))), tail(mem.get(head(ms)))))) {
        true
    } else {
        xa_be_leaf_rw_r14_need_an_p(ref_, mem, tail(ms))
    }
}

pub fn xa_be_leaf_rw_r14_need_rs(ref_: Val, mem: Val, rs: Val, j: Val) -> Val {
    if rs.is_none() {
        None
    } else {
        let y = xa_be_leaf_rw_vname(nth(j, nth(2, head(rs))));
        let w = if (al_truthy(&(y)) && (!mem.contains_key(y))) {
            xa_be_leaf_rw_r14_fixw(ref_, y)
        } else {
            None
        };
        al_or(
            if al_truthy(&(w)) {
                if al_truthy(&(xa_be_x64_attr_flag_p(xa_air_inst_attrs(xa_be_leaf_rw_dop(ref_, y, "l.fix.word")), "tag0"))) {
                    (!(al_truthy(&(xa_be_leaf_rw_r14_zs_p(ref_, w)))))
                } else {
                    None
                }
            } else {
                None
            },
            || xa_be_leaf_rw_r14_need_rs(ref_, mem, tail(rs), j)
        )
    }
}

/// The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil.
pub fn xa_be_leaf_rw_r14_const(ref_: Val, y: Val) -> Val {
    let i = xa_be_leaf_rw_dop(ref_, y, "h.const");
    let a = (if al_truthy(&(i)) { xa_be_leaf_rw_arg(i, 0) } else { None });
    if (pairp(a) && al_eq(head(a), sym("imm-i")) && al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a))))) {
        nth(1, a)
    } else {
        None
    }
}

/// Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
/// deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
pub fn xa_be_leaf_rw_r14_edges(ref_: Val, an: Val, mem: Val, ms: Val) -> Val {
    if ms.is_none() {
        ref_
    } else {
        let bj = mem.get(head(ms));
        let r1 = xa_be_leaf_rw_r14_refs(ref_, an, mem, head(bj), xa_be_leaf_rw_refs_to(ref_, head(bj)), tail(bj));
        if al_eq(r1, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_r14_edges(r1, an, mem, tail(ms))
        }
    }
}

/// Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched.
pub fn xa_be_leaf_rw_r14_refs(ref_: Val, an: Val, mem: Val, bn: Val, rs: Val, j: Val) -> Val {
    if rs.is_none() {
        ref_
    } else {
        let r = head(rs);
        let y = xa_be_leaf_rw_vname(nth(j, nth(2, r)));
        if mem.contains_key(y) {
            xa_be_leaf_rw_r14_refs(ref_, an, mem, bn, tail(rs), j)
        } else {
            let rr = xa_be_leaf_rw_r14_raw(ref_, an, nth(0, r), y);
            let r1 = xa_be_leaf_rw_r14_set_arg(head(rr), nth(0, r), bn, nth(1, r), j, tail(rr));
            let yi = (if al_eq(r1, sym("fail")) { None } else { xa_be_leaf_rw_dinst(r1, y) });
            if al_eq(r1, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r14_refs(if (al_truthy(&(yi)) &&
                        (xa_be_leaf_rw_nuses(r1, y) == 0) &&
                        al_truthy(&(xa_be_leaf_rw_pure_p(yi)))) {
                    xa_be_leaf_rw_del_def(r1, y, sym("r14"))
                } else {
                    r1
                }, an, mem, bn, tail(rs), j)
            }
        }
    }
}

/// (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
/// only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
/// fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
/// its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
/// clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
pub fn xa_be_leaf_rw_r14(ref_: Val, q: Val) -> Val {
    let st = xa_be_leaf_rw_r14_close(ref_, vec![q], vec![HashMap::new(), None, None], 64);
    if (al_eq(st, sym("fail")) ||
        (nth(1, st)).is_none() ||
        (!(al_truthy(&(xa_be_leaf_rw_r14_closed_p(ref_, nth(1, st), nth(1, st)))))) ||
        (!(al_truthy(&(xa_be_leaf_rw_r14_loop_p(ref_, nth(0, st), nth(1, st)))))) ||
        (!(al_truthy(&(xa_be_leaf_rw_r14_masked_p(ref_, nth(0, st), nth(1, st))))))) {
        sym("fail")
    } else {
        let ra = if al_truthy(&(xa_be_leaf_rw_r14_need_an_p(ref_, nth(0, st), nth(1, st)))) {
            xa_be_leaf_rw_an(ref_)
        } else {
            None
        };
        let ref1 = (if al_truthy(&(ra)) { head(ra) } else { ref_ });
        let an = (if al_truthy(&(ra)) { tail(ra) } else { None });
        let r1 = xa_be_leaf_rw_r14_edges(ref1, an, nth(0, st), nth(1, st));
        let r2 = (if al_eq(r1, sym("fail")) { sym("fail") } else { xa_be_leaf_rw_ptr_words(r1, nth(2, st)) });
        let r3 = if al_eq(r2, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_retype_all(r2, nth(1, st), "i64")
        };
        if (al_eq(r3, sym("fail")) || (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r3, nth(1, st))))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, vec![sym("r14"), q]))
        }
    }
}

/// True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
/// their tagged carriers, where the raw form only adds rescaling).
pub fn xa_be_leaf_rw_r14_loop_p(ref_: Val, mem: Val, ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_ub_cyclic_p(ref_, head(mem.get(head(ms)))))) {
        true
    } else {
        xa_be_leaf_rw_r14_loop_p(ref_, mem, tail(ms))
    }
}

/// Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
/// `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
/// whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
/// in raw form, so it stays tagged).
pub fn xa_be_leaf_rw_r14_masked_p(ref_: Val, mem: Val, ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r14_masked_rs(ref_, mem, xa_be_leaf_rw_refs_to(ref_, head(mem.get(head(ms)))), tail(mem.get(head(ms)))))) {
        xa_be_leaf_rw_r14_masked_p(ref_, mem, tail(ms))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r14_masked_rs(ref_: Val, mem: Val, rs: Val, j: Val) -> Val {
    if rs.is_none() {
        true
    } else {
        let y = xa_be_leaf_rw_vname(nth(j, nth(2, head(rs))));
        let fi = (if al_truthy(&(y)) { xa_be_leaf_rw_dop(ref_, y, "l.fix.word") } else { None });
        let wn = (if al_truthy(&(fi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) } else { None });
        let ai = (if al_truthy(&(wn)) { xa_be_leaf_rw_dop(ref_, wn, "l.and") } else { None });
        let ok = if mem.contains_key(y) {
            true
        } else {
            if (!(al_truthy(&(xa_be_leaf_ub_cyclic_p(ref_, nth(0, head(rs))))))) {
                true
            } else {
                al_or(
                    if al_truthy(&(ai)) {
                        al_or(
                            xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, 1), 0),
                            || xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, 0), 0)
                        )
                    } else {
                        None
                    },
                    || if al_truthy(&(wn)) {
                        if al_truthy(&(xa_be_leaf_rw_shl_src(ref_, wn))) {
                            (tail(xa_be_leaf_rw_shl_src(ref_, wn)) == 3)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            }
        };
        (if al_truthy(&(ok)) { xa_be_leaf_rw_r14_masked_rs(ref_, mem, tail(rs), j) } else { None })
    }
}

/// True when every edge read of each member of ms passes it only into members of pset.
pub fn xa_be_leaf_rw_r14_closed_p(ref_: Val, ms: Val, pset: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r14_edges_in_p(ref_, head(ms), xa_be_leaf_rw_sites(ref_, head(ms)), pset))) {
        xa_be_leaf_rw_r14_closed_p(ref_, tail(ms), pset)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r14_edges_in_p(ref_: Val, n: Val, ss: Val, pset: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_eq(nth(1, head(ss)), sym("inst")) {
        xa_be_leaf_rw_r14_edges_in_p(ref_, n, tail(ss), pset)
    } else if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, head(ss), n, pset))) {
        xa_be_leaf_rw_r14_edges_in_p(ref_, n, tail(ss), pset)
    } else {
        None
    }
}

