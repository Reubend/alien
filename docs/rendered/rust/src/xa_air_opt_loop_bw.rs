// [Alien pure view (rust) | 236 fns, 0 structs | 0 effectful]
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

/// Function context #(blocks blkidx valtbl preds rpo idom nil rpo-num) in the layout of xa-air-opt-loop-fcx, so the
/// loop pass's definition and immediate helpers apply to it.
pub fn xa_air_opt_bw_cx(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let pri = xa_air_opt_blks_pri(blocks, blkidx);
    vec![
        blocks,
        blkidx,
        xa_air_fn_valtbl(fn_),
        nth(0, pri),
        nth(1, pri),
        nth(2, pri),
        None,
        xa_air_opt_build_rpo_num(nth(1, pri), 0, HashMap::new())
    ]
}

/// Block record of block id `b`.
pub fn xa_air_opt_bw_blk(b: i64, cx: Val) -> Val {
    al_vec_ref(cx[0], b)
}

/// Block id of the target of operand `r` when it is a `blk-ref`, else nil.
pub fn xa_air_opt_bw_rid(r: Val, cx: Val) -> Val {
    if al_truthy(&(xa_air_opt_loop_ref_p(r))) {
        cx[1].get(nth(1, r))
    } else {
        None
    }
}

/// True when block id `b` carries the `cold` attribute.
pub fn xa_air_opt_bw_cold_p(b: Val, cx: Val) -> Val {
    if numberp(b) {
        xa_air_opt_licm_tag_p(xa_air_blk_attrs(xa_air_opt_bw_blk(b, cx)), "cold")
    } else {
        None
    }
}

/// `(root . k)` when |k| < 2^20, else nil.
pub fn xa_air_opt_bw_lk(root: Val, k: Val) -> Val {
    if ((k < 1048576) && (k > -1048576)) {
        cons(root, k)
    } else {
        None
    }
}

/// `(root . k)` of integer operand `a` read as `root + k` (wrapping) through `l.add`/`l.sub` of constants and the
/// `l.val.bits` of a `tag0` `l.fix.word` (see the section notes), |k| < 2^20: root is an SSA name, `(bits x)` for the
/// raw word of a non-pointer value x (one root however many `l.val.bits x` compute it), or nil for a constant.
pub fn xa_air_opt_bw_lin(a: Val, cx: Val, k: Val, d: i64) -> Val {
    let c = xa_air_opt_loop_imm(a);
    if (!c.is_none()) {
        xa_air_opt_bw_lk(None, (k + c))
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(a)))) {
        None
    } else if (d > 8) {
        xa_air_opt_bw_lk(nth(1, a), k)
    } else {
        let op = xa_air_opt_loop_def_op(a, cx);
        let as_ = xa_air_opt_loop_def_args(a, cx);
        let n = xa_list_len(as_);
        let c1 = (if (n == 2) { xa_air_opt_loop_imm(nth(1, as_)) } else { None });
        let c0 = (if (n == 2) { xa_air_opt_loop_imm(nth(0, as_)) } else { None });
        if ((op == "l.add") && numberp(c1) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_))))) {
            xa_air_opt_bw_lin(nth(0, as_), cx, (k + c1), al_wrap((d + 1)))
        } else if ((op == "l.add") && numberp(c0) && al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_))))) {
            xa_air_opt_bw_lin(nth(1, as_), cx, (k + c0), al_wrap((d + 1)))
        } else if ((op == "l.sub") && numberp(c1) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_))))) {
            xa_air_opt_bw_lin(nth(0, as_), cx, (k - c1), al_wrap((d + 1)))
        } else if ((op == "l.or") && numberp(c1) && al_truthy(&(xa_air_opt_or_disjoint_p(nth(0, as_), c1, cx)))) {
            xa_air_opt_bw_lin(nth(0, as_), cx, (k + c1), al_wrap((d + 1)))
        } else if ((op == "l.or") && numberp(c0) && al_truthy(&(xa_air_opt_or_disjoint_p(nth(1, as_), c0, cx)))) {
            xa_air_opt_bw_lin(nth(1, as_), cx, (k + c0), al_wrap((d + 1)))
        } else if ((op == "l.val.bits") && (n == 1) && al_truthy(&(xa_air_opt_bw_tag0_fw_p(nth(0, as_), cx)))) {
            xa_air_opt_bw_lin(head(xa_air_opt_loop_def_args(nth(0, as_), cx)), cx, k, al_wrap((d + 1)))
        } else if ((op == "l.val.bits") &&
            (n == 1) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
            al_truthy(&(xa_air_opt_bw_nonptr_p(nth(1, nth(0, as_)), cx)))) {
            xa_air_opt_bw_lk(vec![sym("bits"), nth(1, nth(0, as_))], k)
        } else {
            xa_air_opt_bw_lk(nth(1, a), k)
        }
    }
}

/// True when operand `a` is defined by an `l.fix.word` with `(attr tag0 t)`, whose input has clear low three bits,
/// so the word equals that input (without the attribute the backend emits `and -8`, which changes the low bits).
pub fn xa_air_opt_bw_tag0_fw_p(a: Val, cx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), cx) } else { None });
    if (!ins.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") {
            if (xa_list_len(xa_air_inst_args(ins)) == 1) {
                xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0")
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

/// True when `val` value `vn` is a proven non-pointer word (a fixnum or immediate fact, or an `l.fix.word` or integer
/// or nil `h.const` definition): a moving GC changes a pointer's bits, so only such a value has one `(bits x)` root.
pub fn xa_air_opt_bw_nonptr_p(vn: Val, cx: Val) -> Val {
    let ins = xa_air_opt_loop_def(vn, cx);
    al_or(
        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(vn, cx[2])),
        || if (!ins.is_none()) {
            xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        } else {
            None
        }
    )
}

/// True when the facts of SSA value `vn` prove a packed vector, whose element count at +3 never changes, or a
/// dominator of block `b` proves a packed or plain vector by a subtag test (xa-air-opt-bw-kind-dom-p). A `(kind vec)`
/// fact alone does not do: it also holds for a raw struct (subtags 120 and 152), whose word at +3 is no length.
pub fn xa_air_opt_bw_vec_p(vn: Val, b: i64, cx: Val) -> Val {
    al_or(
        xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(vn, cx[2])),
        || xa_air_opt_bw_kind_dom_p(xa_air_opt_bw_unref(vn, cx, 0), b, cx, 64)
    )
}

/// Root of SSA name `vn` through `h.refine` copies.
pub fn xa_air_opt_bw_unref(vn: Val, cx: Val, d: i64) -> Val {
    let r = vec![sym("var"), vn];
    if ((d < 8) &&
        (xa_air_opt_loop_def_op(r, cx) == "h.refine") &&
        al_truthy(&(xa_air_opt_licm_var_p(head(xa_air_opt_loop_def_args(r, cx)))))) {
        xa_air_opt_bw_unref(nth(1, head(xa_air_opt_loop_def_args(r, cx))), cx, al_wrap((d + 1)))
    } else {
        vn
    }
}

/// True when operand `a` is the constant `k`.
pub fn xa_air_opt_bw_imm_is_p(a: Val, k: Val) -> Val {
    (xa_air_opt_loop_imm(a) == k)
}

/// True when `b1` operand `c` tests that the value whose root is `vr` has a vector subtag:
/// `(l.eq (l.and (l.load i64 V -5) 248) K)` (either operand order) with K one of 56 88 104 136 184 248.
pub fn xa_air_opt_bw_subtag_test_p(c: Val, vr: Val, cx: Val) -> Val {
    let as_ = (if (xa_air_opt_loop_def_op(c, cx) == "l.eq") { xa_air_opt_loop_def_args(c, cx) } else { None });
    let k = (if (!(xa_list_len(as_) == 2)) { None } else { (if numberp(xa_air_opt_loop_imm(nth(1, as_))) { xa_air_opt_loop_imm(nth(1, as_)) } else { xa_air_opt_loop_imm(nth(0, as_)) }) });
    let x = (if numberp(xa_air_opt_loop_imm(nth(1, as_))) { nth(0, as_) } else { nth(1, as_) });
    let ms = if (xa_air_opt_loop_def_op(x, cx) == "l.and") {
        xa_air_opt_loop_def_args(x, cx)
    } else {
        None
    };
    let ld = (if (!(xa_list_len(ms) == 2)) { None } else { (if al_truthy(&(xa_air_opt_bw_imm_is_p(nth(1, ms), 248))) { nth(0, ms) } else { (if al_truthy(&(xa_air_opt_bw_imm_is_p(nth(0, ms), 248))) { nth(1, ms) } else { None }) }) });
    let la = if (xa_air_opt_loop_def_op(ld, cx) == "l.load") {
        xa_air_opt_loop_def_args(ld, cx)
    } else {
        None
    };
    if al_truthy(&(xa_air_opt_licm_str_in_p(k.to_string(), vec!["56", "88", "104", "136", "184", "248"]))) {
        if (xa_list_len(la) == 3) {
            if pairp(nth(0, la)) {
                if ((nth(1, nth(0, la))).to_string() == "i64") {
                    if al_truthy(&(xa_air_opt_licm_var_p(nth(1, la)))) {
                        if al_truthy(&(xa_air_opt_bw_imm_is_p(nth(2, la), -5))) {
                            (xa_air_opt_bw_unref(nth(1, nth(1, la)), cx, 0) == vr)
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

/// True when a dominator of block `b` (up to `n` steps) ends in a `br` whose true arm is the next block down the
/// dominator chain, entered from nowhere else, on a subtag test (xa-air-opt-bw-subtag-test-p) of the value rooted `vr`:
/// a value's kind never changes, so it is then a vector at `b`.
pub fn xa_air_opt_bw_kind_dom_p(vr: Val, b: i64, cx: Val, n: i64) -> Val {
    let p = cx[5].get(b);
    let tm = (if (p.is_none() || (p == b)) { None } else { xa_air_blk_term(xa_air_opt_bw_blk(p, cx)) });
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (tm.is_none() || (n <= 0)) {
        None
    } else if ((xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") &&
        (xa_list_len(as_) == 3) &&
        (xa_air_opt_bw_rid(nth(1, as_), cx) == b) &&
        (!(xa_air_opt_bw_rid(nth(2, as_), cx) == b)) &&
        (cx[3].get(b) == vec![p]) &&
        al_truthy(&(xa_air_opt_bw_subtag_test_p(nth(0, as_), vr, cx)))) {
        true
    } else {
        xa_air_opt_bw_kind_dom_p(vr, p, cx, al_wrap((n - 1)))
    }
}

/// True when operand `o` names the slow path of an inline packed-vector setter, `rt_fbip_<kind>_vec_set`, whose
/// result is as long as its first argument (`<kind>-vec-set` keeps the length) or which does not return.
pub fn xa_air_opt_bw_lset_p(o: Val) -> Val {
    if pairp(o) {
        if al_eq(head(o), sym("imm-sym")) {
            xa_air_opt_licm_str_in_p(
                (nth(1, o)).to_string(),
                vec![
                    "rt_fbip_f64_vec_set",
                    "rt_fbip_i64_vec_set",
                    "rt_fbip_i32_vec_set",
                    "rt_fbip_f32_vec_set",
                    "rt_fbip_u8_vec_set",
                    "rt_fbip_u8_vec_set_u16",
                    "rt_fbip_u8_vec_set_u32",
                    "rt_fbip_u8_vec_set_u56"
                ]
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Length root of SSA name `vn`: the value whose element count it shares, through `h.refine` copies, setter slow
/// paths (xa-air-opt-bw-lset-p) and block parameters whose incoming values all share one root; `vn` itself
/// otherwise. A parameter met again while it is being resolved (`stk`) keeps its own name, so a loop-carried vector
/// is its own root. The root of every value a parameter receives dominates each edge into it, so between the root's
/// definition and any use of the parameter the root is never redefined without the parameter being set again.
pub fn xa_air_opt_bw_lroot(vn: Val, cx: Val, d: i64, stk: Val) -> Val {
    let p = xa_air_opt_bw_peel(vn, cx, 0);
    if ((d > 6) || al_truthy(&(xa_air_opt_licm_str_in_p(p, stk)))) {
        p
    } else if (xa_air_opt_loop_def_op(vec![sym("var"), p], cx)).is_none() {
        xa_air_opt_bw_plroot(p, cx, d, stk)
    } else {
        p
    }
}

/// Name `vn` past `h.refine` copies and setter slow paths (the steps of xa-air-opt-bw-lroot through instructions).
pub fn xa_air_opt_bw_peel(vn: Val, cx: Val, d: i64) -> Val {
    let r = vec![sym("var"), vn];
    let op = (if (d > 16) { None } else { xa_air_opt_loop_def_op(r, cx) });
    let as_ = (if op.is_none() { None } else { xa_air_opt_loop_def_args(r, cx) });
    if ((op == "h.refine") && al_truthy(&(xa_air_opt_licm_var_p(head(as_))))) {
        xa_air_opt_bw_peel(nth(1, head(as_)), cx, al_wrap((d + 1)))
    } else if ((op == "call.rt") &&
        al_truthy(&(xa_air_opt_bw_lset_p(head(as_)))) &&
        pairp(tail(as_)) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_))))) {
        xa_air_opt_bw_peel(nth(1, nth(1, as_)), cx, al_wrap((d + 1)))
    } else {
        vn
    }
}

/// Length root of block parameter `vn` (xa-air-opt-bw-lroot): the root all its incoming values share, else `vn`. A
/// parameter of the entry block is its own root: the function's arguments reach it too, along no edge, and a self
/// tail call can make the entry block a loop header whose only edges are back edges (functions with handler blocks,
/// also entered along no edge, never reach this pass).
pub fn xa_air_opt_bw_plroot(vn: Val, cx: Val, d: i64, stk: Val) -> Val {
    let b = xa_air_opt_loop_dblk(vn, cx);
    let blk = (if (numberp(b) && (!(b == 0))) { xa_air_opt_bw_blk(b, cx) } else { None });
    let j = (if blk.is_none() { None } else { xa_air_opt_bw_pidx(xa_air_blk_params(blk), vn, 0) });
    let args = if j.is_none() {
        None
    } else {
        xa_air_opt_bw_in_args(cx[3].get(b), xa_air_blk_name(blk), j, cx, None)
    };
    let ns = (if args.is_none() { None } else { xa_air_opt_bw_peel_all(args, cx, None) });
    let r = if ns.is_none() {
        None
    } else {
        xa_air_opt_bw_lroot_all(ns, cx, al_wrap((d + 1)), cons(vn, stk), None)
    };
    if stringp(r) {
        r
    } else {
        vn
    }
}

/// Distinct names (xa-air-opt-bw-peel) of the operands `as`, onto `acc`; nil when one is not an SSA name.
pub fn xa_air_opt_bw_peel_all(as_: Val, cx: Val, acc: Val) -> Val {
    if as_.is_none() {
        acc
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(head(as_))))) {
        None
    } else {
        let p = xa_air_opt_bw_peel(nth(1, head(as_)), cx, 0);
        xa_air_opt_bw_peel_all(tail(as_), cx, (if al_truthy(&(xa_air_opt_licm_str_in_p(p, acc))) { acc } else { cons(p, acc) }))
    }
}

/// Index of parameter `vn` in the `(name type ...)` entries `ps`, counting from `j`, or nil.
pub fn xa_air_opt_bw_pidx(ps: Val, vn: Val, j: i64) -> Val {
    if ps.is_none() {
        None
    } else if (head(head(ps)) == vn) {
        j
    } else {
        xa_air_opt_bw_pidx(tail(ps), vn, al_wrap((j + 1)))
    }
}

/// Operands the edges from the predecessor blocks `ps` into block `bn` pass at parameter `j`, onto `acc`; nil when
/// a predecessor's terminator is not a `jump` or `br` or an edge passes no such operand.
pub fn xa_air_opt_bw_in_args(ps: Val, bn: Val, j: i64, cx: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let tm = xa_air_blk_term(xa_air_opt_bw_blk(head(ps), cx));
        let op = (if tm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(tm)) });
        let xs = if ((op == "jump") || (op == "br")) {
            xa_air_opt_bw_edge_args(xa_air_term_args(tm), bn, j, None)
        } else {
            None
        };
        if (xs.is_none() || al_truthy(&(xa_air_opt_bw_any_nil_p(xs)))) {
            None
        } else {
            xa_air_opt_bw_in_args(tail(ps), bn, j, cx, xa_append_fast(xs, acc))
        }
    }
}

/// Operand `j` of every `blk-ref` operand of `os` targeting block `bn`, onto `acc` (nil for a missing operand).
pub fn xa_air_opt_bw_edge_args(os: Val, bn: Val, j: i64, acc: Val) -> Val {
    if (!pairp(os)) {
        acc
    } else if (al_truthy(&(xa_air_opt_loop_ref_p(head(os)))) && (nth(1, head(os)) == bn)) {
        xa_air_opt_bw_edge_args(tail(os), bn, j, cons((if (j < xa_list_len(nth(2, head(os)))) { nth(j, nth(2, head(os))) } else { None }), acc))
    } else {
        xa_air_opt_bw_edge_args(tail(os), bn, j, acc)
    }
}

/// True when some element of list `xs` is nil.
pub fn xa_air_opt_bw_any_nil_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if head(xs).is_none() {
        true
    } else {
        xa_air_opt_bw_any_nil_p(tail(xs))
    }
}

/// Length root shared by every SSA name of `ns`, else nil.
pub fn xa_air_opt_bw_lroot_all(ns: Val, cx: Val, d: i64, stk: Val, r: Val) -> Val {
    if ns.is_none() {
        r
    } else {
        let x = xa_air_opt_bw_lroot(head(ns), cx, d, stk);
        if (r.is_none() || (x == r)) {
            xa_air_opt_bw_lroot_all(tail(ns), cx, d, stk, x)
        } else {
            None
        }
    }
}

/// True when the facts of SSA value `vn` prove an immutable string, whose byte length at +6 never changes.
pub fn xa_air_opt_bw_str_p(vn: Val, cx: Val) -> Val {
    xa_air_opt_licm_str_kind_p(xa_air_opt_licm_facts_of(vn, cx[2]))
}

/// Length root (xa-air-opt-bw-lroot) of S when operand `n` is `(l.load (type i64) S (i 6))` and that root is a string
/// proven by its facts (xa-air-opt-bw-str-p), so `n` is its byte length; else nil.
pub fn xa_air_opt_bw_str_count(n: Val, cx: Val) -> Val {
    let as_ = xa_air_opt_loop_def_args(n, cx);
    let vr = if ((xa_air_opt_loop_def_op(n, cx) == "l.load") &&
            (xa_list_len(as_) == 3) &&
            pairp(nth(0, as_)) &&
            al_eq(head(nth(0, as_)), sym("imm-type")) &&
            ((nth(1, nth(0, as_))).to_string() == "i64") &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) &&
            (xa_air_opt_loop_imm(nth(2, as_)) == 6)) {
        xa_air_opt_bw_lroot(nth(1, nth(1, as_)), cx, 0, None)
    } else {
        None
    };
    if (stringp(vr) && al_truthy(&(xa_air_opt_bw_str_p(vr, cx)))) {
        vr
    } else {
        None
    }
}

/// Length root (xa-air-opt-bw-lroot) of V when operand `n` is `(l.load (type i64) V (i 3))` and that root is a vector
/// proven at block `b` (xa-air-opt-bw-vec-p), so `n` is its element count; else nil.
pub fn xa_air_opt_bw_count(n: Val, b: i64, cx: Val) -> Val {
    let as_ = xa_air_opt_loop_def_args(n, cx);
    let vr = if ((xa_air_opt_loop_def_op(n, cx) == "l.load") &&
            (xa_list_len(as_) == 3) &&
            pairp(nth(0, as_)) &&
            al_eq(head(nth(0, as_)), sym("imm-type")) &&
            ((nth(1, nth(0, as_))).to_string() == "i64") &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) &&
            (xa_air_opt_loop_imm(nth(2, as_)) == 3)) {
        xa_air_opt_bw_lroot(nth(1, nth(1, as_)), cx, 0, None)
    } else {
        None
    };
    if (stringp(vr) && al_truthy(&(xa_air_opt_bw_vec_p(vr, b, cx)))) {
        vr
    } else {
        None
    }
}

/// `(V . lk)` of bound operand `n` of a check in block `b`: lk 'r/'rs for the raw length of a vector/string, 't/'ts for
/// that count shifted left by 3 (the bound of a tagged index). Nil for any other bound.
pub fn xa_air_opt_bw_bound(n: Val, b: i64, cx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(n, cx);
    let as_ = xa_air_opt_loop_def_args(n, cx);
    if ((op == "l.shl") && (xa_list_len(as_) == 2) && (xa_air_opt_loop_imm(nth(1, as_)) == 3)) {
        let v = xa_air_opt_bw_count(nth(0, as_), b, cx);
        if (!v.is_none()) {
            cons(v, true)
        } else {
            let sv = xa_air_opt_bw_str_count(nth(0, as_), cx);
            if sv.is_none() {
                None
            } else {
                cons(sv, sym("ts"))
            }
        }
    } else if ((op == "l.sub") && (xa_list_len(as_) == 2) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_))))) {
        let k = xa_air_opt_loop_imm(nth(1, as_));
        let v = xa_air_opt_bw_count(nth(0, as_), b, cx);
        if (numberp(k) &&
            (k >= 1) &&
            (k <= 15) &&
            (!v.is_none()) &&
            al_truthy(&(xa_air_opt_bw_ule_dom_p(v, k, b, cx, 16)))) {
            cons(v, k)
        } else {
            None
        }
    } else {
        let v = xa_air_opt_bw_count(n, b, cx);
        if (!v.is_none()) {
            cons(v, sym("r"))
        } else {
            let sv = xa_air_opt_bw_str_count(n, cx);
            if sv.is_none() {
                None
            } else {
                cons(sv, sym("rs"))
            }
        }
    }
}

/// `(form root k)` of the index `a` of a check against a bound of shape `lk`: 't a tagged root + k (for 't/'ts bounds),
/// 's an untagged `(l.sar root+k 3)` (including `(l.add (l.sar W 3) d)` -> `root + (k + 8*d)` for |d| <= 131071),
/// 'p a raw root + k, 'c a constant k in [0, 2^31). Nil otherwise.
pub fn xa_air_opt_bw_form(a: Val, lk: Val, cx: Val) -> Val {
    let l = xa_air_opt_bw_lin(a, cx, 0, 0);
    if l.is_none() {
        None
    } else if (al_eq(lk, true) || al_eq(lk, sym("ts"))) {
        if head(l).is_none() {
            None
        } else {
            vec![true, head(l), tail(l)]
        }
    } else if head(l).is_none() {
        if ((tail(l) >= 0) && (tail(l) < 2147483648)) {
            vec![sym("c"), None, tail(l)]
        } else {
            None
        }
    } else {
        let r = vec![sym("var"), head(l)];
        let d = tail(l);
        let as_ = xa_air_opt_loop_def_args(r, cx);
        let w = if (numberp(d) &&
                (d >= -131071) &&
                (d <= 131071) &&
                (xa_air_opt_loop_def_op(r, cx) == "l.sar") &&
                (xa_list_len(as_) == 2) &&
                (xa_air_opt_loop_imm(nth(1, as_)) == 3)) {
            xa_air_opt_bw_lin(nth(0, as_), cx, al_wrap((d * 8)), 0)
        } else {
            None
        };
        if ((!w.is_none()) && (!head(w).is_none()) && (tail(w) >= -1048576) && (tail(w) <= 1048576)) {
            vec![sym("s"), head(w), tail(w)]
        } else {
            vec![sym("p"), head(l), tail(l)]
        }
    }
}

/// Bounds-check site of block `b`: its `br` tests `(l.ult A L)` defined in `b`, with a cold false arm and a non-cold
/// true arm, L a bound of xa-air-opt-bw-bound and A an index of xa-air-opt-bw-form. Returns
/// (b cname t-ref f-ref V lk form root k lname) or nil.
pub fn xa_air_opt_bw_site(b: i64, cx: Val) -> Val {
    let tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let ok = if (!tm.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") {
            if (xa_list_len(as_) == 3) {
                if al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) {
                    if numberp(xa_air_opt_bw_rid(nth(1, as_), cx)) {
                        if al_truthy(&(xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(nth(2, as_), cx), cx))) {
                            (
                                (!(al_truthy(&(xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(nth(1, as_), cx), cx))))) &&
                                (
                                    (xa_air_opt_loop_dblk(nth(1, nth(0, as_)), cx) == b) &&
                                    (xa_air_opt_loop_def_op(nth(0, as_), cx) == "l.ult")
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
    };
    let ca = (if al_truthy(&(ok)) { xa_air_opt_loop_def_args(nth(0, as_), cx) } else { None });
    let bd = if ((xa_list_len(ca) == 2) && al_truthy(&(xa_air_opt_licm_var_p(nth(1, ca))))) {
        xa_air_opt_bw_bound(nth(1, ca), b, cx)
    } else {
        None
    };
    let fm = (if bd.is_none() { None } else { xa_air_opt_bw_form(nth(0, ca), tail(bd), cx) });
    if fm.is_none() {
        None
    } else {
        vec![
            b,
            nth(1, nth(0, as_)),
            nth(1, as_),
            nth(2, as_),
            head(bd),
            tail(bd),
            nth(0, fm),
            nth(1, fm),
            nth(2, fm),
            nth(1, nth(1, ca))
        ]
    }
}

/// Group key of site `s`: the members of one group share the vector, the bound shape, the index form and the root.
/// Every part is length-prefixed (xa-air-opt-bw-kpart), so distinct parts never spell one key whatever the names hold.
pub fn xa_air_opt_bw_key(s: Val) -> Val {
    concat(xa_air_opt_bw_kpart(nth(4, s)), xa_air_opt_bw_kpart((nth(5, s)).to_string()), xa_air_opt_bw_kpart((nth(6, s)).to_string()), xa_air_opt_bw_kroot(nth(7, s)))
}

/// Sign key of site `s`: one per root over the byte offsets of a tagged root ('t, 's) or the element offsets of a raw
/// root ('p); nil for a constant index, which needs no lower bound.
pub fn xa_air_opt_bw_skey(s: Val) -> Val {
    if (al_eq(nth(6, s), true) || al_eq(nth(6, s), sym("s"))) {
        concat("B", xa_air_opt_bw_kroot(nth(7, s)))
    } else if al_eq(nth(6, s), sym("p")) {
        concat("E", xa_air_opt_bw_kroot(nth(7, s)))
    } else {
        None
    }
}

/// String `x` as a key part: its length, a colon, then `x`, so a concatenation of parts parses back uniquely.
pub fn xa_air_opt_bw_kpart(x: Val) -> Val {
    concat(number_to_string(x.len()), ":", x)
}

/// Index root `r` as a key part: `C` for none (a constant index), `V` and the part of an SSA name, `B` and the part of
/// the value of a `(bits x)` root.
pub fn xa_air_opt_bw_kroot(r: Val) -> Val {
    if r.is_none() {
        "C"
    } else if stringp(r) {
        concat("V", xa_air_opt_bw_kpart(r))
    } else {
        concat("B", xa_air_opt_bw_kpart((nth(1, r)).to_string()))
    }
}

/// True when every block of `ps` is one of the block ids `ok` or is cold.
pub fn xa_air_opt_bw_cold_preds_p(ps: Val, ok: Val, cx: Val) -> Val {
    if ps.is_none() {
        true
    } else if (al_truthy(&(xa_air_opt_int_in_list_p(head(ps), ok))) ||
        al_truthy(&(xa_air_opt_bw_cold_p(head(ps), cx)))) {
        xa_air_opt_bw_cold_preds_p(tail(ps), ok, cx)
    } else {
        None
    }
}

/// Target block id of block `b`'s terminator when it is a plain `jump`, else nil.
pub fn xa_air_opt_bw_jump_to(b: i64, cx: Val) -> Val {
    let tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((!tm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "jump") &&
        (xa_list_len(as_) == 1)) {
        xa_air_opt_bw_rid(nth(0, as_), cx)
    } else {
        None
    }
}

/// True when block `b` carries no attribute.
pub fn xa_air_opt_bw_bare_p(b: i64, cx: Val) -> Val {
    (xa_air_blk_attrs(xa_air_opt_bw_blk(b, cx))).is_none()
}

/// Join of the two non-cold arms `x`, `y` of the branch ending block `b`: a diamond whose arms, each entered only from
/// `b`, jump to one block J, or a triangle whose arm entered only from `b` jumps to the other arm J. J is neither `b`
/// nor `h`, has no attribute and no non-cold predecessor but the diamond's. Nil otherwise.
pub fn xa_air_opt_bw_join(b: i64, x: i64, y: i64, h: i64, cx: Val) -> Val {
    let jx = xa_air_opt_bw_jump_to(x, cx);
    let jy = xa_air_opt_bw_jump_to(y, cx);
    let sx = (if (cx[3].get(x) == vec![b]) { xa_air_opt_bw_bare_p(x, cx) } else { None });
    let sy = (if (cx[3].get(y) == vec![b]) { xa_air_opt_bw_bare_p(y, cx) } else { None });
    let jp = (if (al_truthy(&(sx)) && al_truthy(&(sy)) && numberp(jx) && (jx == jy)) { cons(jx, vec![x, y]) } else { (if (al_truthy(&(sx)) && (jx == y)) { cons(y, vec![b, x]) } else { (if (al_truthy(&(sy)) && (jy == x)) { cons(x, vec![b, y]) } else { None }) }) });
    if ((!jp.is_none()) &&
        (!(head(jp) == b)) &&
        (!(head(jp) == h)) &&
        al_truthy(&(xa_air_opt_bw_bare_p(head(jp), cx))) &&
        al_truthy(&(xa_air_opt_bw_cold_preds_p(cx[3].get(head(jp)), tail(jp), cx)))) {
        head(jp)
    } else {
        None
    }
}

/// Next hot-spine block after block `b` (never the head `h`): its sole non-cold successor (a jump target, or the
/// non-cold arm of a branch whose other arm is cold) when that block has no attributes and every other predecessor is
/// cold, or the join of a two-armed diamond or triangle (xa-air-opt-bw-join). Nil otherwise.
pub fn xa_air_opt_bw_next(b: i64, h: i64, cx: Val) -> Val {
    let tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
    let op = (if tm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(tm)) });
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let x = if ((op == "br") && (xa_list_len(as_) == 3)) {
        xa_air_opt_bw_rid(nth(1, as_), cx)
    } else {
        None
    };
    let y = if ((op == "br") && (xa_list_len(as_) == 3)) {
        xa_air_opt_bw_rid(nth(2, as_), cx)
    } else {
        None
    };
    let cx1 = xa_air_opt_bw_cold_p(x, cx);
    let cy = xa_air_opt_bw_cold_p(y, cx);
    let r = (if ((op == "jump") && (xa_list_len(as_) == 1)) { xa_air_opt_bw_rid(nth(0, as_), cx) } else { (if (x.is_none() || y.is_none() || (x == y)) { None } else { (if (al_truthy(&(cy)) && (!al_truthy(&(cx1)))) { x } else { (if (al_truthy(&(cx1)) && (!al_truthy(&(cy)))) { y } else { None }) }) }) });
    if (numberp(r) &&
        (!(r == b)) &&
        (!(r == h)) &&
        al_truthy(&(xa_air_opt_bw_bare_p(r, cx))) &&
        al_truthy(&(xa_air_opt_bw_cold_preds_p(cx[3].get(r), vec![b], cx)))) {
        r
    } else if (r.is_none() &&
        numberp(x) &&
        numberp(y) &&
        (!(x == y)) &&
        (!al_truthy(&(cx1))) &&
        (!al_truthy(&(cy)))) {
        xa_air_opt_bw_join(b, x, y, h, cx)
    } else {
        None
    }
}

/// Blocks of the hot spine from block `b` below head `h`, in order, within `nlim` blocks and `ilim` instructions.
pub fn xa_air_opt_bw_spine(b: i64, h: i64, cx: Val, nlim: i64, ilim: i64, acc: Val) -> Val {
    let nx = (if ((nlim <= 1) || (ilim <= 0)) { None } else { xa_air_opt_bw_next(b, h, cx) });
    if nx.is_none() {
        reverse(cons(b, acc))
    } else {
        xa_air_opt_bw_spine(nx, h, cx, al_wrap((nlim - 1)), al_wrap((ilim - (xa_air_blk_insts(xa_air_opt_bw_blk(nx, cx))).len())), cons(b, acc))
    }
}

/// Sites of the spine blocks `bs`, in order.
pub fn xa_air_opt_bw_sites(bs: Val, cx: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let s = xa_air_opt_bw_site(head(bs), cx);
        xa_air_opt_bw_sites(tail(bs), cx, (if s.is_none() { acc } else { cons(s, acc) }))
    }
}

/// True when SSA value `vn` is available at the end of block `h`: defined in a block that dominates `h`.
pub fn xa_air_opt_bw_avail_p(vn: Val, h: i64, cx: Val) -> Val {
    let d = (if stringp(vn) { xa_air_opt_loop_dblk(vn, cx) } else { None });
    (if numberp(d) { xa_air_v_dom_p(d, h, cx[5]) } else { None })
}

/// True when index root `r` (an SSA name or `(bits x)`) is available at the end of block `h`.
pub fn xa_air_opt_bw_root_avail_p(r: Val, h: i64, cx: Val) -> Val {
    xa_air_opt_bw_avail_p((if pairp(r) { nth(1, r) } else { r }), h, cx)
}

/// True when a guard at the end of head block `h` can evaluate member site `s`: its root is available there (or it
/// has none), and so is its bound, or else its vector/string, proven there too, whose count the guard then reads.
pub fn xa_air_opt_bw_elig_p(s: Val, h: i64, cx: Val) -> Val {
    if al_truthy(&((if (nth(7, s)).is_none() { true } else { xa_air_opt_bw_root_avail_p(nth(7, s), h, cx) }))) {
        if al_truthy(&(if (!(numberp(nth(5, s)))) {
                true
            } else {
                xa_air_opt_bw_ule_dom_p(nth(4, s), nth(5, s), h, cx, 16)
            })) {
            al_or(
                xa_air_opt_bw_avail_p(nth(9, s), h, cx),
                || if al_truthy(&(xa_air_opt_bw_avail_p(nth(4, s), h, cx))) {
                    if (al_eq(nth(5, s), sym("rs")) || al_eq(nth(5, s), sym("ts"))) {
                        xa_air_opt_bw_str_p(nth(4, s), cx)
                    } else {
                        xa_air_opt_bw_vec_p(nth(4, s), h, cx)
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
}

/// Groups of the eligible sites `ss` as `(key . members)` in first-seen key order, members in spine order.
pub fn xa_air_opt_bw_groups(ss: Val, h: i64, cx: Val, gm: Val, keys: Val) -> Val {
    if ss.is_none() {
        xa_air_opt_bw_group_list(reverse(keys), gm, None)
    } else if (!((head(head(ss)) == h) || al_truthy(&(xa_air_opt_bw_elig_p(head(ss), h, cx))))) {
        xa_air_opt_bw_groups(tail(ss), h, cx, gm, keys)
    } else {
        let k = xa_air_opt_bw_key(head(ss));
        let old = gm.get(k);
        xa_air_opt_bw_groups(tail(ss), h, cx, map_put(gm, k, cons(head(ss), (if old.is_none() { None } else { old }))), (if old.is_none() { cons(k, keys) } else { keys }))
    }
}

/// `(key . members)` pairs of the grouped sites, members back in spine order.
pub fn xa_air_opt_bw_group_list(keys: Val, gm: Val, acc: Val) -> Val {
    if keys.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_bw_group_list(tail(keys), gm, cons(cons(head(keys), reverse(gm.get(head(keys)))), acc))
    }
}

/// Member of `ss` with the greatest offset (the first such), or `best`.
pub fn xa_air_opt_bw_top(ss: Val, best: Val) -> Val {
    if ss.is_none() {
        best
    } else if (best.is_none() || (nth(8, head(ss)) > nth(8, best))) {
        xa_air_opt_bw_top(tail(ss), head(ss))
    } else {
        xa_air_opt_bw_top(tail(ss), best)
    }
}

/// `(hi top-site)` conditions of the groups `gs`, skipping a group whose top member is the head check itself.
pub fn xa_air_opt_bw_hconds(gs: Val, hs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        let top = xa_air_opt_bw_top(tail(head(gs)), None);
        xa_air_opt_bw_hconds(tail(gs), hs, if (top.is_none() || ((head(top) == head(hs)) && (nth(8, top) == nth(8, hs)))) {
            acc
        } else {
            cons(vec![sym("hi"), top], acc)
        })
    }
}

/// Map sign key -> `(least-offset site . greatest offset)` over the members of groups `gs`, keys listed in `ord`.
pub fn xa_air_opt_bw_smap(ss: Val, sm: Val, ord: Val) -> Val {
    if ss.is_none() {
        cons(sm, ord)
    } else {
        let s = head(ss);
        let sk = xa_air_opt_bw_skey(s);
        let old = (if sk.is_none() { None } else { sm.get(sk) });
        if sk.is_none() {
            xa_air_opt_bw_smap(tail(ss), sm, ord)
        } else if old.is_none() {
            xa_air_opt_bw_smap(tail(ss), map_put(sm, sk, cons(s, nth(8, s))), cons(sk, ord))
        } else {
            xa_air_opt_bw_smap(tail(ss), map_put(sm, sk, cons(
                (if (nth(8, s) < nth(8, head(old))) { s } else { head(old) }),
                (if (nth(8, s) > tail(old)) { nth(8, s) } else { tail(old) })
            )), ord)
        }
    }
}

/// Members of groups `gs`, concatenated.
pub fn xa_air_opt_bw_members(gs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        xa_air_opt_bw_members(tail(gs), xa_append_fast(tail(head(gs)), acc))
    }
}

/// `(sign site)` conditions for the sign keys `ks` of map `sm`, skipping a key the head check covers (same key, offset
/// no greater than the least) or the root's range facts prove non-negative over the key's offsets.
pub fn xa_air_opt_bw_sconds(ks: Val, sm: Val, hs: Val, cx: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let e = sm.get(head(ks));
        let s = head(e);
        let hk = xa_air_opt_bw_skey(hs);
        let cov = if ((hk == head(ks)) && (nth(8, hs) <= nth(8, s))) {
            true
        } else {
            xa_air_opt_bw_nonneg_p(nth(7, s), nth(8, s), tail(e), cx)
        };
        xa_air_opt_bw_sconds(tail(ks), sm, hs, cx, (if al_truthy(&(cov)) { acc } else { cons(vec![sym("sign"), s], acc) }))
    }
}

/// Guard conditions of the groups `gs` under head site `hs`: one compare each on the hot path.
pub fn xa_air_opt_bw_conds(gs: Val, hs: Val, cx: Val) -> Val {
    let sm = xa_air_opt_bw_smap(xa_air_opt_bw_members(gs, None), HashMap::new(), None);
    reverse(xa_air_opt_bw_sconds(reverse(tail(sm)), head(sm), hs, cx, xa_air_opt_bw_hconds(gs, hs, None)))
}

/// Hot-path compares saved by guarding the groups `gs`: their members, less the head check that stays, less the guard.
pub fn xa_air_opt_bw_gain(gs: Val, hs: Val, cx: Val) -> Val {
    ((xa_list_len(xa_air_opt_bw_members(gs, None)) - 1) - xa_list_len(xa_air_opt_bw_conds(gs, hs, cx)))
}

/// Groups to guard: the head group, then each later group in spine order that raises the gain without a sign test of
/// another root (xa-air-opt-bw-foreign-sign-p).
pub fn xa_air_opt_bw_pick(gs: Val, inc: Val, hs: Val, cx: Val) -> Val {
    if gs.is_none() {
        reverse(inc)
    } else {
        let with = xa_append_fast(inc, vec![head(gs)]);
        xa_air_opt_bw_pick(tail(gs), if ((xa_air_opt_bw_gain(with, hs, cx) > xa_air_opt_bw_gain(inc, hs, cx)) &&
                (!(al_truthy(&(xa_air_opt_bw_foreign_sign_p(xa_air_opt_bw_conds(with, hs, cx), xa_air_opt_bw_skey(hs))))))) {
            with
        } else {
            inc
        }, hs, cx)
    }
}

/// True when the conditions `cs` test the sign of a root other than the head's (sign key `hk`). Negative indices are
/// legitimate (a typed read wraps them, and code reads lane -1 of an unused slot), so such a test can fail on the hot
/// path every time, running the guard and then the whole original region; the head's own root reaches the region
/// only after its check has proven it non-negative, so only offsets below the head's can fail there.
pub fn xa_air_opt_bw_foreign_sign_p(cs: Val, hk: Val) -> Val {
    if cs.is_none() {
        None
    } else if (al_eq(head(head(cs)), sym("sign")) && (!(xa_air_opt_bw_skey(nth(1, head(cs))) == hk))) {
        true
    } else {
        xa_air_opt_bw_foreign_sign_p(tail(cs), hk)
    }
}

/// `(lo . hi)` of a `(range LO HI)` fact in `fs`, or nil.
pub fn xa_air_opt_bw_range_fact(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        numberp(nth(1, head(fs))) &&
        numberp(nth(2, head(fs)))) {
        cons(nth(1, head(fs)), nth(2, head(fs)))
    } else {
        xa_air_opt_bw_range_fact(tail(fs))
    }
}

/// `(lo . hi)` when both lie within +-2^62, else nil.
pub fn xa_air_opt_bw_rok(lo: Val, hi: Val) -> Val {
    if (numberp(lo) &&
        numberp(hi) &&
        (lo <= hi) &&
        (lo >= -4611686018427387904) &&
        (hi <= 4611686018427387904)) {
        cons(lo, hi)
    } else {
        None
    }
}

/// Exact interval `(lo . hi)` of integer operand `a`: constants; the `l.val.bits` of a fixnum with a `(range LO HI)`
/// fact (eight times its range) or an `i64` with one; `l.add`, and `l.shl`/`l.mul`/`l.sar` of a non-negative interval
/// by a small constant. Nil when unbounded or beyond +-2^62.
pub fn xa_air_opt_bw_rng(a: Val, cx: Val, d: i64) -> Val {
    let c = xa_air_opt_loop_imm(a);
    if (!c.is_none()) {
        xa_air_opt_bw_rok(c, c)
    } else if ((!al_truthy(&(xa_air_opt_licm_var_p(a)))) || (d > 6)) {
        None
    } else {
        let op = xa_air_opt_loop_def_op(a, cx);
        let as_ = xa_air_opt_loop_def_args(a, cx);
        let fs = xa_air_opt_licm_facts_of(nth(1, a), cx[2]);
        if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_))))) {
            xa_air_opt_bw_bits_rng(nth(1, nth(0, as_)), cx)
        } else if (!xa_air_opt_bw_range_fact(fs).is_none()) {
            if (xa_air_opt_licm_type_of(nth(1, a), cx[2]) == "i64") {
                let r = xa_air_opt_bw_range_fact(fs);
                xa_air_opt_bw_rok(head(r), tail(r))
            } else {
                None
            }
        } else if (xa_list_len(as_) == 2) {
            xa_air_opt_bw_rng2(op, nth(0, as_), nth(1, as_), cx, d)
        } else {
            None
        }
    }
}

/// Interval of the raw word of fixnum value `x`: eight times its `(range LO HI)` fact, or nil.
pub fn xa_air_opt_bw_bits_rng(x: Val, cx: Val) -> Val {
    let vf = xa_air_opt_licm_facts_of(x, cx[2]);
    let r = if al_truthy(&(xa_air_opt_licm_tag_p(vf, "fix"))) {
        xa_air_opt_bw_range_fact(vf)
    } else {
        None
    };
    if r.is_none() {
        None
    } else {
        xa_air_opt_bw_rok((8 * head(r)), (8 * tail(r)))
    }
}

/// Binary step of xa-air-opt-bw-rng.
pub fn xa_air_opt_bw_rng2(op: Val, x: Val, y: Val, cx: Val, d: i64) -> Val {
    let rx = xa_air_opt_bw_rng(x, cx, al_wrap((d + 1)));
    let c = xa_air_opt_loop_imm(y);
    let ry = (if rx.is_none() { None } else { xa_air_opt_bw_rng(y, cx, al_wrap((d + 1))) });
    if (rx.is_none() || ry.is_none()) {
        None
    } else if (op == "l.add") {
        xa_air_opt_bw_rok((head(rx) + head(ry)), (tail(rx) + tail(ry)))
    } else if (c.is_none() || (head(rx) < 0) || (c < 0)) {
        None
    } else if ((op == "l.shl") && (c <= 16)) {
        xa_air_opt_bw_rok((head(rx) * xa_air_opt_kb_pow2(c)), (tail(rx) * xa_air_opt_kb_pow2(c)))
    } else if ((op == "l.mul") && (c < 1048576)) {
        xa_air_opt_bw_rok((head(rx) * c), (tail(rx) * c))
    } else if ((op == "l.sar") && (c < 63)) {
        xa_air_opt_bw_rok(xa_air_opt_kb_sar(head(rx), c), xa_air_opt_kb_sar(tail(rx), c))
    } else {
        None
    }
}

/// True when the range facts prove `root + kmin >= 0` with `root + kmax` below 2^62, so no offset of the key wraps.
pub fn xa_air_opt_bw_nonneg_p(root: Val, kmin: Val, kmax: Val, cx: Val) -> Val {
    let r = (if stringp(root) { xa_air_opt_bw_rng(vec![sym("var"), root], cx, 0) } else { (if pairp(root) { xa_air_opt_bw_bits_rng(nth(1, root), cx) } else { None }) });
    ((!r.is_none()) && (((head(r) + kmin) >= 0) && ((tail(r) + kmax) < 4611686018427387904)))
}

/// Successor block ids of block `b`.
pub fn xa_air_opt_bw_succs(b: i64, cx: Val) -> Val {
    xa_air_opt_blk_succs(xa_air_opt_bw_blk(b, cx), cx[1])
}

/// Blocks reached from work list `wl` without passing merge block `m`: `(rset . xset)`, rset holding the blocks with
/// successors and xset the successor-free ones. Nil when the walk meets head `h` or exceeds 320 blocks.
pub fn xa_air_opt_bw_walk(wl: Val, h: i64, m: i64, cx: Val, rset: Val, xset: Val, n: i64) -> Val {
    if wl.is_none() {
        cons(rset, xset)
    } else if (n > 320) {
        None
    } else if ((head(wl) == m) || rset.contains_key(head(wl)) || xset.contains_key(head(wl))) {
        xa_air_opt_bw_walk(tail(wl), h, m, cx, rset, xset, n)
    } else if (head(wl) == h) {
        None
    } else {
        let ss = xa_air_opt_bw_succs(head(wl), cx);
        if ss.is_none() {
            xa_air_opt_bw_walk(tail(wl), h, m, cx, rset, map_put(xset, head(wl), true), al_wrap((n + 1)))
        } else {
            xa_air_opt_bw_walk(xa_append_fast(ss, tail(wl)), h, m, cx, map_put(rset, head(wl), true), xset, al_wrap((n + 1)))
        }
    }
}

/// True when every block of `ps` is in `rset`.
pub fn xa_air_opt_bw_preds_in_p(ps: Val, rset: Val) -> Val {
    if ps.is_none() {
        true
    } else if rset.contains_key(head(ps)) {
        xa_air_opt_bw_preds_in_p(tail(ps), rset)
    } else {
        None
    }
}

/// Splits the successor-free blocks `xs`: one that reads a value the region defines (`dm`) joins the region when only
/// region blocks precede it, one that reads none stays a shared exit. `(rset . shared)`, or nil when a block that
/// reads a region value has another predecessor.
pub fn xa_air_opt_bw_absorb(xs: Val, cx: Val, rset: Val, dm: Val, shared: Val) -> Val {
    if xs.is_none() {
        cons(rset, shared)
    } else if (xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(head(xs), cx), dm)).is_none() {
        xa_air_opt_bw_absorb(tail(xs), cx, rset, dm, cons(head(xs), shared))
    } else if al_truthy(&(xa_air_opt_bw_preds_in_p(cx[3].get(head(xs)), rset))) {
        xa_air_opt_bw_absorb(tail(xs), cx, map_put(rset, head(xs), true), dm, shared)
    } else {
        None
    }
}

/// True when instruction vector `insts` from `i` holds no catch, case or arena instruction.
pub fn xa_air_opt_bw_plain_insts_p(insts: Vec<Val>, i: i64) -> Val {
    if (i >= insts.len()) {
        true
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        if ((op == "h.case") ||
            al_truthy(&(string_eq_at(op, 0, "h.catch"))) ||
            al_truthy(&(string_eq_at(op, 0, "h.arena")))) {
            None
        } else {
            xa_air_opt_bw_plain_insts_p(insts, al_wrap((i + 1)))
        }
    }
}

/// True when attribute list `as` holds only `cold`.
pub fn xa_air_opt_bw_cold_only_p(as_: Val) -> Val {
    if as_.is_none() {
        true
    } else if (head(as_).to_string() == "cold") {
        xa_air_opt_bw_cold_only_p(tail(as_))
    } else {
        None
    }
}

/// True when each region block of `bs` has no attribute but `cold`, does not end in a `switch` and holds no catch,
/// case or arena instruction.
pub fn xa_air_opt_bw_region_ok_p(bs: Val, cx: Val) -> Val {
    if bs.is_none() {
        true
    } else {
        let blk = xa_air_opt_bw_blk(head(bs), cx);
        let tm = xa_air_blk_term(blk);
        if al_truthy(&(xa_air_opt_bw_cold_only_p(xa_air_blk_attrs(blk)))) {
            if (!((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "switch"))) {
                if al_truthy(&(xa_air_opt_bw_plain_insts_p(xa_air_blk_insts(blk), 0))) {
                    xa_air_opt_bw_region_ok_p(tail(bs), cx)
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

/// True when no block of `rset` dominates block `b` (walking its immediate dominators up to the entry).
pub fn xa_air_opt_bw_idoms_clear_p(b: i64, rset: Val, idom: Val, n: i64) -> Val {
    let p = idom.get(b);
    if ((n <= 0) || p.is_none() || (p == b)) {
        (n > 0)
    } else if rset.contains_key(p) {
        None
    } else {
        xa_air_opt_bw_idoms_clear_p(p, rset, idom, al_wrap((n - 1)))
    }
}

/// Blocks reachable from work list `wl` without entering head `h` or a block of `rset`, as `(seen . zset)` (maps to
/// t), zset holding the region blocks the walk reached; nil when more than `n` would have to be visited.
pub fn xa_air_opt_bw_after(wl: Val, h: i64, cx: Val, rset: Val, seen: Val, zset: Val, n: i64) -> Val {
    if wl.is_none() {
        cons(seen, zset)
    } else if (n <= 0) {
        None
    } else if ((head(wl) == h) || seen.contains_key(head(wl)) || zset.contains_key(head(wl))) {
        xa_air_opt_bw_after(tail(wl), h, cx, rset, seen, zset, n)
    } else if rset.contains_key(head(wl)) {
        xa_air_opt_bw_after(tail(wl), h, cx, rset, seen, map_put(zset, head(wl), true), n)
    } else {
        xa_air_opt_bw_after(xa_append_fast(xa_air_opt_bw_succs(head(wl), cx), tail(wl)), h, cx, rset, map_put(seen, head(wl), true), zset, al_wrap((n - 1)))
    }
}

/// Map of every SSA name the blocks `bs` define (parameters and instruction results) to t, built in-place via `!map`.
// !unique: acc: !map, -> !map
pub fn xa_air_opt_bw_defs(bs: Val, cx: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if bs.is_none() {
        acc
    } else {
        let blk = xa_air_opt_bw_blk(head(bs), cx);
        xa_air_opt_bw_defs(tail(bs), cx, xa_air_opt_bw_def_insts(xa_air_blk_insts(blk), 0, xa_air_opt_bw_put_names(xa_air_blk_params(blk), acc)))
    }
}

/// `acc` with the names of the `(name type ...)` entries `ds` mapped to t.
// !unique: acc: !map, -> !map
pub fn xa_air_opt_bw_put_names(ds: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ds.is_none() {
        acc
    } else {
        xa_air_opt_bw_put_names(tail(ds), map_put(acc, head(head(ds)), true))
    }
}

/// `acc` with the destinations of instructions `insts` from `i` mapped to t.
// !unique: acc: !map, -> !map
pub fn xa_air_opt_bw_def_insts(insts: Vec<Val>, i: i64, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= insts.len()) {
        acc
    } else {
        xa_air_opt_bw_def_insts(insts, al_wrap((i + 1)), xa_air_opt_bw_put_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))
    }
}

/// `acc` (a list) extended with the names of `dm` that operand `o` mentions, through block arguments, switch arms and
/// `len-of` fact operands.
pub fn xa_air_opt_bw_op_uses(o: Val, dm: Val, acc: Val) -> Val {
    if (!pairp(o)) {
        acc
    } else if al_eq(head(o), sym("var")) {
        if dm.contains_key(nth(1, o)) {
            cons(nth(1, o), acc)
        } else {
            acc
        }
    } else if al_eq(head(o), sym("blk-ref")) {
        xa_air_opt_bw_ops_uses(nth(2, o), dm, acc)
    } else if al_eq(head(o), sym("sw-arm")) {
        xa_air_opt_bw_op_uses(nth(2, o), dm, acc)
    } else if al_eq(head(o), sym("imm-fact")) {
        xa_air_opt_bw_fact_uses(tail(o), dm, acc)
    } else {
        acc
    }
}

/// xa-air-opt-bw-op-uses over the operand list `os`.
pub fn xa_air_opt_bw_ops_uses(os: Val, dm: Val, acc: Val) -> Val {
    if (!pairp(os)) {
        acc
    } else {
        xa_air_opt_bw_ops_uses(tail(os), dm, xa_air_opt_bw_op_uses(head(os), dm, acc))
    }
}

/// `acc` extended with the names of `dm` that `len-of` facts in `fs` mention.
pub fn xa_air_opt_bw_fact_uses(fs: Val, dm: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-of") &&
        pairp(tail(head(fs))) &&
        dm.contains_key(nth(1, head(fs)))) {
        xa_air_opt_bw_fact_uses(tail(fs), dm, cons(nth(1, head(fs)), acc))
    } else {
        xa_air_opt_bw_fact_uses(tail(fs), dm, acc)
    }
}

/// `acc` extended with the names of `dm` that instructions `insts` from `i` read (operands and `len-of` facts).
pub fn xa_air_opt_bw_insts_uses(insts: Vec<Val>, i: i64, dm: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_bw_insts_uses(insts, al_wrap((i + 1)), dm, xa_air_opt_bw_fact_uses(xa_air_inst_facts(ins), dm, xa_air_opt_bw_ops_uses(xa_air_inst_args(ins), dm, acc)))
    }
}

/// Names of `dm` that block `blk` reads: instruction operands, `len-of` facts of its parameters and instructions, and
/// its terminator's operands.
pub fn xa_air_opt_bw_blk_uses(blk: Val, dm: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    xa_air_opt_bw_insts_uses(xa_air_blk_insts(blk), 0, dm, xa_air_opt_bw_param_uses(xa_air_blk_params(blk), dm, (if tm.is_none() { None } else { xa_air_opt_bw_ops_uses(xa_air_term_args(tm), dm, None) })))
}

/// `acc` extended with the names of `dm` that `len-of` facts of parameters `ps` mention.
pub fn xa_air_opt_bw_param_uses(ps: Val, dm: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_opt_bw_param_uses(tail(ps), dm, xa_air_opt_bw_fact_uses(xa_air_v_param_facts(head(ps)), dm, acc))
    }
}

/// Live-out values of the region: the names of `dm` read by the blocks `bs` (outside `rset`), in first-seen order.
/// Nil (failure) when a shared exit of `shared`, or a block merge block `m` does not dominate, reads one, or when a
/// live-out is a raw `ptr`. Only blocks reachable from `m` without passing the head, and the shared exits, can read
/// a region value (each read is dominated by its definition), so `bs` lists just those.
pub fn xa_air_opt_bw_liveouts(bs: Val, cx: Val, rset: Val, shared: Val, m: i64, dm: Val, seen: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(true, reverse(acc))
    } else if rset.contains_key(head(bs)) {
        xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, seen, acc)
    } else {
        let us = xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(head(bs), cx), dm);
        if us.is_none() {
            xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, seen, acc)
        } else if (al_truthy(&(xa_air_opt_int_in_list_p(head(bs), shared))) ||
            (!(al_truthy(&(xa_air_v_dom_p(m, head(bs), cx[5])))))) {
            cons(None, None)
        } else {
            let r = xa_air_opt_bw_add_new(us, seen, acc, cx);
            if r.is_none() {
                cons(None, None)
            } else {
                xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, head(r), tail(r))
            }
        }
    }
}

/// True when the live-outs `los` hold more than 6 `f64` values, or when they and the `f64` values live across the
/// region (defined in head block `h` or a dominator of it and read in `af`, the merge block and what it reaches)
/// number more than 10. Every such value stays live through both copies of the region, so where the vector registers
/// are that crowded the register allocator spills on the hot path, costing more than the saved compares.
pub fn xa_air_opt_bw_f64_crowded_p(los: Val, af: Val, h: i64, cx: Val) -> Val {
    let nf = xa_air_opt_bw_nf64(los, cx, 0);
    (
        (nf > 6) ||
        (al_wrap((nf + (xa_air_opt_bw_f64_in(map_keys(af), xa_air_opt_bw_doms(h, cx, HashMap::new()), cx, HashMap::new())).len())) > 10)
    )
}

/// Map (to t) of block `b` and its dominators.
pub fn xa_air_opt_bw_doms(b: i64, cx: Val, acc: Val) -> Val {
    let p = cx[5].get(b);
    if (p.is_none() || (p == b) || acc.contains_key(p)) {
        map_put(acc, b, true)
    } else {
        xa_air_opt_bw_doms(p, cx, map_put(acc, b, true))
    }
}

/// Map (to t) of the `f64` SSA names the blocks `bs` read that a block of `in` defines, added to `acc`.
pub fn xa_air_opt_bw_f64_in(bs: Val, in_: Val, cx: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        let blk = xa_air_opt_bw_blk(head(bs), cx);
        let tm = xa_air_blk_term(blk);
        xa_air_opt_bw_f64_in(tail(bs), in_, cx, xa_air_opt_bw_f64_insts(xa_air_blk_insts(blk), 0, in_, cx, (if tm.is_none() { acc } else { xa_air_opt_bw_f64_ops(xa_air_term_args(tm), in_, cx, acc) })))
    }
}

/// xa-air-opt-bw-f64-in over the operands of instructions `insts` from `i`.
pub fn xa_air_opt_bw_f64_insts(insts: Vec<Val>, i: i64, in_: Val, cx: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        xa_air_opt_bw_f64_insts(insts, al_wrap((i + 1)), in_, cx, xa_air_opt_bw_f64_ops(xa_air_inst_args(al_vec_ref(insts, i)), in_, cx, acc))
    }
}

/// xa-air-opt-bw-f64-in over the operand list `os`, through block arguments and switch arms.
pub fn xa_air_opt_bw_f64_ops(os: Val, in_: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(os)) {
        acc
    } else {
        xa_air_opt_bw_f64_ops(tail(os), in_, cx, xa_air_opt_bw_f64_op(head(os), in_, cx, acc))
    }
}

/// xa-air-opt-bw-f64-in of operand `o`.
pub fn xa_air_opt_bw_f64_op(o: Val, in_: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(o)) {
        acc
    } else if al_eq(head(o), sym("var")) {
        let d = xa_air_opt_loop_dblk(nth(1, o), cx);
        if ((!(acc.contains_key(nth(1, o)))) &&
            numberp(d) &&
            in_.contains_key(d) &&
            ((xa_air_opt_licm_type_of(nth(1, o), cx[2])).to_string() == "f64")) {
            map_put(acc, nth(1, o), true)
        } else {
            acc
        }
    } else if al_eq(head(o), sym("blk-ref")) {
        xa_air_opt_bw_f64_ops(nth(2, o), in_, cx, acc)
    } else if al_eq(head(o), sym("sw-arm")) {
        xa_air_opt_bw_f64_ops(tail(tail(o)), in_, cx, acc)
    } else {
        acc
    }
}

/// Number of `f64` names in `los`.
pub fn xa_air_opt_bw_nf64(los: Val, cx: Val, acc: i64) -> Val {
    if los.is_none() {
        acc
    } else if ((xa_air_opt_licm_type_of(head(los), cx[2])).to_string() == "f64") {
        xa_air_opt_bw_nf64(tail(los), cx, al_wrap((acc + 1)))
    } else {
        xa_air_opt_bw_nf64(tail(los), cx, acc)
    }
}

/// `(seen . acc)` with the unseen names of `us` added to both, or nil when one is a raw `ptr`.
pub fn xa_air_opt_bw_add_new(us: Val, seen: Val, acc: Val, cx: Val) -> Val {
    if us.is_none() {
        cons(seen, acc)
    } else if seen.contains_key(head(us)) {
        xa_air_opt_bw_add_new(tail(us), seen, acc, cx)
    } else if ((xa_air_opt_licm_type_of(head(us), cx[2])).to_string() == "ptr") {
        None
    } else {
        xa_air_opt_bw_add_new(tail(us), map_put(seen, head(us), true), cons(head(us), acc), cx)
    }
}

/// Last site of `ss` whose group key is one of the guarded groups `gs`, or `best`.
pub fn xa_air_opt_bw_last(ss: Val, gs: Val, best: Val) -> Val {
    if ss.is_none() {
        best
    } else if al_truthy(&(xa_air_opt_bw_gkey_in_p(xa_air_opt_bw_key(head(ss)), gs))) {
        xa_air_opt_bw_last(tail(ss), gs, head(ss))
    } else {
        xa_air_opt_bw_last(tail(ss), gs, best)
    }
}

/// True when `k` keys one of the groups `gs`.
pub fn xa_air_opt_bw_gkey_in_p(k: Val, gs: Val) -> Val {
    if gs.is_none() {
        None
    } else if (head(head(gs)) == k) {
        true
    } else {
        xa_air_opt_bw_gkey_in_p(k, tail(gs))
    }
}

/// Map of the member blocks of groups `gs` other than head `h` to t.
pub fn xa_air_opt_bw_mem_set(ss: Val, h: i64, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if (head(head(ss)) == h) {
        xa_air_opt_bw_mem_set(tail(ss), h, acc)
    } else {
        xa_air_opt_bw_mem_set(tail(ss), h, map_put(acc, head(head(ss)), true))
    }
}

/// Versioning plan of head check block `h`: #(h head-site conds merge rset shared live-outs members recheck), or nil
/// when no group selection saves a compare or no merge block among the first 4 spine blocks past the last member
/// closes a valid region. `recheck` is nil, or `(region-block-names . region-defs)` for xa-air-opt-bw-zcheck-blks.
pub fn xa_air_opt_bw_plan(h: i64, cx: Val) -> Val {
    let bs = xa_air_opt_bw_spine(h, h, cx, 192, 1600, None);
    let ss = xa_air_opt_bw_sites(bs, cx, None);
    let hs = head(ss);
    let gs = if (hs.is_none() || (!(head(hs) == h)) || tail(ss).is_none()) {
        None
    } else {
        xa_air_opt_bw_groups(ss, h, cx, HashMap::new(), None)
    };
    let h0 = (if gs.is_none() { None } else { xa_air_opt_bw_head_group(gs, xa_air_opt_bw_key(hs)) });
    let inc = if h0.is_none() {
        None
    } else {
        xa_air_opt_bw_pick(xa_air_opt_bw_other_groups(gs, head(h0), None), vec![h0], hs, cx)
    };
    let last = if (inc.is_none() || (xa_air_opt_bw_gain(inc, hs, cx) < 1)) {
        None
    } else {
        xa_air_opt_bw_last(ss, inc, None)
    };
    let after = if (last.is_none() || (head(last) == h)) {
        None
    } else {
        tail(xa_air_opt_bw_from(bs, head(last)))
    };
    if (last.is_none() || (head(last) == h)) {
        None
    } else {
        xa_air_opt_bw_try_ms((if after.is_none() { vec![xa_air_opt_bw_rid(nth(2, last), cx)] } else { after }), 4, h, hs, inc, xa_air_opt_bw_members(inc, None), al_wrap((24 + al_wrap((24 * xa_air_opt_bw_gain(inc, hs, cx))))), cx, None)
    }
}

/// Suffix of list `bs` starting at element `b`.
pub fn xa_air_opt_bw_from(bs: Val, b: i64) -> Val {
    if bs.is_none() {
        None
    } else if (head(bs) == b) {
        bs
    } else {
        xa_air_opt_bw_from(tail(bs), b)
    }
}

/// First valid region plan over the merge candidates `ms` (at most `n` of them) whose region holds at most `ilim`
/// instructions (a budget the plan's gain scales, bounding the code each saved compare duplicates), preferring one
/// that needs no recheck (xa-air-opt-bw-zcheck-blks) to `alt`, the first one that does.
pub fn xa_air_opt_bw_try_ms(ms: Val, n: i64, h: i64, hs: Val, inc: Val, mems: Val, ilim: i64, cx: Val, alt: Val) -> Val {
    if (ms.is_none() || (n <= 0) || (!numberp(head(ms)))) {
        alt
    } else {
        let pl = xa_air_opt_bw_plan_region(h, hs, inc, head(ms), mems, ilim, cx);
        if pl.is_none() {
            xa_air_opt_bw_try_ms(tail(ms), al_wrap((n - 1)), h, hs, inc, mems, ilim, cx, alt)
        } else if pl[8].is_none() {
            pl
        } else {
            xa_air_opt_bw_try_ms(tail(ms), al_wrap((n - 1)), h, hs, inc, mems, ilim, cx, (if alt.is_none() { pl } else { alt }))
        }
    }
}

/// The group of `gs` keyed `k`, or nil.
pub fn xa_air_opt_bw_head_group(gs: Val, k: Val) -> Val {
    if gs.is_none() {
        None
    } else if (head(head(gs)) == k) {
        head(gs)
    } else {
        xa_air_opt_bw_head_group(tail(gs), k)
    }
}

/// Groups of `gs` other than the one keyed `k`, in order.
pub fn xa_air_opt_bw_other_groups(gs: Val, k: Val, acc: Val) -> Val {
    if gs.is_none() {
        reverse(acc)
    } else if (head(head(gs)) == k) {
        xa_air_opt_bw_other_groups(tail(gs), k, acc)
    } else {
        xa_air_opt_bw_other_groups(tail(gs), k, cons(head(gs), acc))
    }
}

/// Region half of xa-air-opt-bw-plan for head `h`, head site `hs`, groups `inc` with members `mems` and merge block
/// `m`: the region is everything reached from the head's true arm before `m`, at most `ilim` instructions. Only
/// region blocks may precede `m`, and no region block may dominate `h`, so values the original copy reads from earlier
/// region blocks are never taken from around a loop. The original copy may have other entries (a shared slow path
/// from above the head); when one is reachable from `m` without passing `h`, the plan asks the rounds to recheck the
/// versioned function (xa-air-opt-bw-zcheck-blks) before keeping it. At most 16 live-outs, and few `f64` ones where the
/// vector registers are crowded (xa-air-opt-bw-f64-crowded-p).
pub fn xa_air_opt_bw_plan_region(h: i64, hs: Val, inc: Val, m: i64, mems: Val, ilim: i64, cx: Val) -> Val {
    let w = xa_air_opt_bw_walk(vec![xa_air_opt_bw_rid(nth(2, hs), cx)], h, m, cx, HashMap::new(), HashMap::new(), 0);
    let wk = (if w.is_none() { None } else { map_keys(head(w)) });
    let w_ok = ((!w.is_none()) && (xa_air_opt_bw_ninsts(wk, cx, 0) <= ilim));
    let dm = (if al_truthy(&(w_ok)) { xa_air_opt_bw_defs(wk, cx, HashMap::new()) } else { None });
    let ab = if al_truthy(&(w_ok)) {
        xa_air_opt_bw_absorb(map_keys(tail(w)), cx, head(w), dm, None)
    } else {
        None
    };
    let rset = (if ab.is_none() { None } else { head(ab) });
    let same_rset = ((!ab.is_none()) && (rset.len() == head(w).len()));
    let rl = (if ab.is_none() { None } else { (if al_truthy(&(same_rset)) { wk } else { map_keys(rset) }) });
    let ok = if (!ab.is_none()) {
        if al_truthy(&(xa_air_opt_bw_preds_in_p(cx[3].get(m), rset))) {
            if al_truthy(&((if al_truthy(&(same_rset)) { same_rset } else { (xa_air_opt_bw_ninsts(rl, cx, 0) <= ilim) }))) {
                if al_truthy(&(xa_air_opt_bw_mems_in_p(mems, rset, h))) {
                    if al_truthy(&(xa_air_opt_bw_region_ok_p(rl, cx))) {
                        xa_air_opt_bw_idoms_clear_p(h, rset, cx[5], cx[0].len())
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
    let af = if al_truthy(&(ok)) {
        xa_air_opt_bw_after(xa_air_opt_bw_succs(m, cx), h, cx, rset, map_put(HashMap::new(), m, true), HashMap::new(), cx[0].len())
    } else {
        None
    };
    let dr = (if af.is_none() { None } else { (if al_truthy(&(same_rset)) { dm } else { xa_air_opt_bw_defs(rl, cx, HashMap::new()) }) });
    let lo = if af.is_none() {
        None
    } else {
        xa_air_opt_bw_liveouts(xa_append_fast(tail(ab), map_keys(head(af))), cx, rset, tail(ab), m, dr, HashMap::new(), None)
    };
    if (lo.is_none() ||
        (!al_truthy(&(head(lo)))) ||
        (xa_list_len(tail(lo)) > 16) ||
        al_truthy(&(xa_air_opt_bw_f64_crowded_p(tail(lo), head(af), h, cx)))) {
        None
    } else {
        vec![
            h,
            hs,
            xa_air_opt_bw_conds(inc, hs, cx),
            m,
            rset,
            tail(ab),
            tail(lo),
            xa_air_opt_bw_mem_set(mems, h, HashMap::new()),
            (if (tail(af).len() == 0) { None } else { cons(xa_air_opt_bw_blk_names_of(rl, cx, None), dr) })
        ]
    }
}

/// Names of the block ids `bs`.
pub fn xa_air_opt_bw_blk_names_of(bs: Val, cx: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_air_opt_bw_blk_names_of(tail(bs), cx, cons(xa_air_blk_name(xa_air_opt_bw_blk(head(bs), cx)), acc))
    }
}

/// True when, in the versioned function of context `cx`, every use in the original region blocks named `rns` of a
/// value the region defines (map `dm`) is dominated by its definition. Plans whose merge block can reach region
/// blocks again (a shared slow path entering the region from above the head, run on a later loop trip) need this:
/// since no region block dominates the head, a definition that dominates a use here also ran after the last hot copy
/// before it, so no original block reads a value that only the hot copy computed.
pub fn xa_air_opt_bw_zcheck_blks(rns: Val, dm: Val, cx: Val) -> Val {
    if rns.is_none() {
        true
    } else {
        let b = cx[1].get(head(rns));
        let us = (if numberp(b) { xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(b, cx), dm) } else { None });
        if numberp(b) {
            if al_truthy(&(xa_air_opt_bw_zuses_ok(us, b, cx))) {
                xa_air_opt_bw_zcheck_blks(tail(rns), dm, cx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when the definition of each SSA name of `us` dominates block `b`.
pub fn xa_air_opt_bw_zuses_ok(us: Val, b: i64, cx: Val) -> Val {
    if us.is_none() {
        true
    } else {
        let d = xa_air_opt_loop_dblk(head(us), cx);
        if numberp(d) {
            if al_truthy(&(xa_air_v_dom_p(d, b, cx[5]))) {
                xa_air_opt_bw_zuses_ok(tail(us), b, cx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Total instruction count of the blocks `bs`.
pub fn xa_air_opt_bw_ninsts(bs: Val, cx: Val, acc: i64) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_air_opt_bw_ninsts(tail(bs), cx, al_wrap((acc + (xa_air_blk_insts(xa_air_opt_bw_blk(head(bs), cx))).len())))
    }
}

/// True when every member site of `ss` other than the head `h` lies in `rset`.
pub fn xa_air_opt_bw_mems_in_p(ss: Val, rset: Val, h: i64) -> Val {
    if ss.is_none() {
        true
    } else if ((head(head(ss)) == h) || rset.contains_key(head(head(ss)))) {
        xa_air_opt_bw_mems_in_p(tail(ss), rset, h)
    } else {
        None
    }
}

/// Next head check after the blocks of RPO list `rpo`: the first non-cold site block not listed in `failed` (block
/// names) whose plan exists. Returns `(plan . failed)`, the failed set extended with every head tried in vain.
pub fn xa_air_opt_bw_find(rpo: Val, cx: Val, failed: Val, budget: i64) -> Val {
    if (rpo.is_none() || (budget <= 0)) {
        cons(None, failed)
    } else {
        let b = head(rpo);
        let nm = xa_air_blk_name(xa_air_opt_bw_blk(b, cx));
        let try_ = (
            (!failed.contains_key(nm)) &&
            ((!(al_truthy(&(xa_air_opt_bw_cold_p(b, cx))))) && (!((xa_air_opt_bw_site(b, cx)).is_none())))
        );
        let pl = (if al_truthy(&(try_)) { xa_air_opt_bw_plan(b, cx) } else { None });
        if (!pl.is_none()) {
            cons(pl, failed)
        } else if al_truthy(&(try_)) {
            xa_air_opt_bw_find(tail(rpo), cx, map_put(failed, nm, true), al_wrap((budget - 1)))
        } else {
            xa_air_opt_bw_find(tail(rpo), cx, failed, budget)
        }
    }
}

/// True when no key in map `m` starts with `pfx` (O(|m|) unordered `map-fold`, zero `map-keys` sort).
pub fn xa_air_opt_bw_pfx_free_m(m: Val, pfx: String) -> bool {
    al_map_fold((|ok, k, _v| {
        if (al_truthy(&(ok)) &&
            al_truthy(&(string_eq_at((if stringp(k) { k } else { k.to_string() }), 0, pfx)))) {
            None
        } else {
            ok
        }
    }), true, m)
}

/// Prefix `bw<k>#` that starts no block name and no SSA name of the function, from `k` up. When `fresh` (the function
/// held no name starting `bw` before round 0, so only the rounds' own `bw<j>#` names, j < k, can start so), `bw<k>#`
/// itself without a scan.
pub fn xa_air_opt_bw_pick_pfx(k: i64, cx: Val, fresh: Val) -> Val {
    let pfx = concat("bw", k.to_string(), "#");
    if (al_truthy(&(fresh)) ||
        (al_truthy(&(xa_air_opt_bw_pfx_free_m(cx[1], pfx))) &&
            al_truthy(&(xa_air_opt_bw_pfx_free_m(cx[2], pfx))))) {
        pfx
    } else {
        xa_air_opt_bw_pick_pfx(al_wrap((k + 1)), cx, None)
    }
}

/// Operand `o` with SSA names renamed through `vren` (name -> operand) and block names through `bren` (name -> name),
/// through block arguments, switch arms and `len-of` fact operands.
pub fn xa_air_opt_bw_ren_op(o: Val, vren: Val, bren: Val) -> Val {
    if (!pairp(o)) {
        o
    } else if al_eq(head(o), sym("var")) {
        let h = vren.get(nth(1, o));
        if h.is_none() {
            o
        } else {
            h
        }
    } else if al_eq(head(o), sym("blk-ref")) {
        let nb = bren.get(nth(1, o));
        vec![
            sym("blk-ref"),
            (if nb.is_none() { nth(1, o) } else { nb }),
            xa_air_opt_bw_ren_ops(nth(2, o), vren, bren, None)
        ]
    } else if al_eq(head(o), sym("sw-arm")) {
        cons(sym("sw-arm"), cons(nth(1, o), xa_air_opt_bw_ren_ops(tail(tail(o)), vren, bren, None)))
    } else if al_eq(head(o), sym("imm-fact")) {
        cons(sym("imm-fact"), xa_air_opt_bw_ren_facts(tail(o), vren, None))
    } else {
        o
    }
}

/// xa-air-opt-bw-ren-op over the operand list `os`.
pub fn xa_air_opt_bw_ren_ops(os: Val, vren: Val, bren: Val, acc: Val) -> Val {
    if (!pairp(os)) {
        reverse(acc)
    } else {
        xa_air_opt_bw_ren_ops(tail(os), vren, bren, cons(xa_air_opt_bw_ren_op(head(os), vren, bren), acc))
    }
}

/// Facts `fs` with the value named by each `len-of` fact renamed through `vren`.
pub fn xa_air_opt_bw_ren_facts(fs: Val, vren: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-of") &&
        pairp(tail(head(fs))) &&
        vren.contains_key(nth(1, head(fs)))) {
        xa_air_opt_bw_ren_facts(tail(fs), vren, cons(vec![head(head(fs)), nth(1, vren.get(nth(1, head(fs))))], acc))
    } else {
        xa_air_opt_bw_ren_facts(tail(fs), vren, cons(head(fs), acc))
    }
}

/// `(name type ...)` entries `ds` renamed through `vren` (their facts too).
pub fn xa_air_opt_bw_ren_defs(ds: Val, vren: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let h = vren.get(head(d));
        let nm = (if h.is_none() { head(d) } else { nth(1, h) });
        xa_air_opt_bw_ren_defs(tail(ds), vren, cons(
            if pairp(tail(tail(d))) {
                vec![nm, nth(1, d), xa_air_opt_bw_ren_facts(nth(2, d), vren, None)]
            } else {
                vec![nm, nth(1, d)]
            },
            acc
        ))
    }
}

/// Instructions `insts` from `i` with destinations, operands and `len-of` facts renamed through `vren`/`bren`.
pub fn xa_air_opt_bw_ren_insts(insts: Vec<Val>, i: i64, vren: Val, bren: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_bw_ren_insts(insts, al_wrap((i + 1)), vren, bren, cons(
            xa_air_mk_inst(
                xa_air_opt_bw_ren_defs(xa_air_inst_dsts(ins), vren, None),
                xa_air_inst_op(ins),
                xa_air_opt_bw_ren_ops(xa_air_inst_args(ins), vren, bren, None),
                xa_air_opt_bw_ren_facts(xa_air_inst_facts(ins), vren, None),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Terminator operands `as` renamed through `vren`/`bren`, each edge to merge block `mname` given the extra arguments
/// `extra` after its own.
pub fn xa_air_opt_bw_ren_targs(as_: Val, vren: Val, bren: Val, mname: Val, extra: Val, acc: Val) -> Val {
    if (!pairp(as_)) {
        reverse(acc)
    } else if (al_truthy(&(xa_air_opt_loop_ref_p(head(as_)))) && (nth(1, head(as_)) == mname)) {
        xa_air_opt_bw_ren_targs(tail(as_), vren, bren, mname, extra, cons(
            vec![
                sym("blk-ref"),
                mname,
                xa_append_fast(xa_air_opt_bw_ren_ops(nth(2, head(as_)), vren, bren, None), extra)
            ],
            acc
        ))
    } else {
        xa_air_opt_bw_ren_targs(tail(as_), vren, bren, mname, extra, cons(xa_air_opt_bw_ren_op(head(as_), vren, bren), acc))
    }
}

/// Terminator `tm` renamed through xa-air-opt-bw-ren-targs.
pub fn xa_air_opt_bw_ren_term(tm: Val, vren: Val, bren: Val, mname: Val, extra: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_bw_ren_targs(xa_air_term_args(tm), vren, bren, mname, extra, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    }
}

/// `(insts . operand)` of the word `root + k` (the root itself when k is 0) emitted as `gname` (a `(bits x)` root as
/// `gname`b first), insts reversed onto `acc`.
pub fn xa_air_opt_bw_g_add(root: Val, k: Val, gname: Val, acc: Val) -> Val {
    let acc1 = if pairp(root) {
        cons(
            xa_air_mk_inst(
                vec![vec![concat(gname, "b"), "i64"]],
                "l.val.bits",
                vec![vec![sym("var"), nth(1, root)]],
                None,
                None,
                None
            ),
            acc
        )
    } else {
        acc
    };
    let r = (if pairp(root) { vec![sym("var"), concat(gname, "b")] } else { vec![sym("var"), root] });
    if (k == 0) {
        cons(acc1, r)
    } else {
        cons(
            cons(
                xa_air_mk_inst(vec![vec![gname, "i64"]], "l.add", vec![r, vec![sym("imm-i"), k]], None, None, None),
                acc1
            ),
            vec![sym("var"), gname]
        )
    }
}

/// `(insts . operand)` of site `s`'s bound at head `h`: its own bound when available there, else the count word of its
/// vector (+3) or string (+6) (shifted left by 3 for a 't/'ts bound) emitted as `gname` and `gname`s.
pub fn xa_air_opt_bw_g_bound(s: Val, h: i64, cx: Val, gname: Val, acc: Val) -> Val {
    if al_truthy(&(xa_air_opt_bw_avail_p(nth(9, s), h, cx))) {
        cons(acc, vec![sym("var"), nth(9, s)])
    } else {
        let lk = nth(5, s);
        let off = (if (al_eq(lk, sym("rs")) || al_eq(lk, sym("ts"))) { 6 } else { 3 });
        let ld = xa_air_mk_inst(
            vec![vec![gname, "i64"]],
            "l.load",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), nth(4, s)], vec![sym("imm-i"), off]],
            None,
            None,
            None
        );
        let op2 = if (al_eq(lk, true) || al_eq(lk, sym("ts"))) {
            "l.shl"
        } else {
            (if numberp(lk) { "l.sub" } else { None })
        };
        if op2.is_none() {
            cons(cons(ld, acc), vec![sym("var"), gname])
        } else {
            cons(
                cons(
                    xa_air_mk_inst(
                        vec![vec![concat(gname, "s"), "i64"]],
                        op2,
                        vec![vec![sym("var"), gname], vec![sym("imm-i"), (if numberp(lk) { lk } else { 3 })]],
                        None,
                        None,
                        None
                    ),
                    cons(ld, acc)
                ),
                vec![sym("var"), concat(gname, "s")]
            )
        }
    }
}

/// Instructions of guard condition `cd` at head `h` with fresh names `gp`<...>, ending in the `b1` named `gp`c:
/// `(hi s)` is `A(kmax) <u L` of site s, `(sign s)` is `root + kmin >= 0`.
pub fn xa_air_opt_bw_g_insts(cd: Val, h: i64, cx: Val, gp: Val) -> Val {
    let s = nth(1, cd);
    let form = nth(6, s);
    let cn = concat(gp, "c");
    let ix = (if al_eq(form, sym("c")) { cons(None, vec![sym("imm-i"), nth(8, s)]) } else { (if al_eq(head(cd), sym("sign")) { xa_air_opt_bw_g_add(nth(7, s), nth(8, s), concat(gp, "a"), None) } else { (if al_eq(form, sym("s")) { {
        let a = xa_air_opt_bw_g_add(nth(7, s), nth(8, s), concat(gp, "a"), None);
        cons(
            cons(
                xa_air_mk_inst(
                    vec![vec![concat(gp, "x"), "i64"]],
                    "l.sar",
                    vec![tail(a), vec![sym("imm-i"), 3]],
                    None,
                    None,
                    None
                ),
                head(a)
            ),
            vec![sym("var"), concat(gp, "x")]
        )
    } } else { xa_air_opt_bw_g_add(nth(7, s), nth(8, s), concat(gp, "a"), None) }) }) });
    if al_eq(head(cd), sym("sign")) {
        reverse(
            cons(
                xa_air_mk_inst(
                    vec![vec![cn, "b1"]],
                    "l.ge",
                    vec![tail(ix), vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                ),
                head(ix)
            )
        )
    } else {
        let bd = xa_air_opt_bw_g_bound(s, h, cx, concat(gp, "n"), head(ix));
        reverse(
            cons(
                xa_air_mk_inst(vec![vec![cn, "b1"]], "l.ult", vec![tail(ix), tail(bd)], None, None, None),
                head(bd)
            )
        )
    }
}

/// Guard blocks `gpfx`<i> for conditions `cds` (numbered from `i`): each tests one condition and falls back to the
/// head's original true arm `tref`; the last enters the hot copy through `hot`. Returns the blocks in order.
pub fn xa_air_opt_bw_g_blocks(cds: Val, i: i64, h: i64, cx: Val, gpfx: Val, tref: Val, hot: Val, acc: Val) -> Val {
    if cds.is_none() {
        reverse(acc)
    } else {
        let gp = concat(gpfx, i.to_string());
        let next = if tail(cds).is_none() {
            hot
        } else {
            vec![sym("blk-ref"), concat(gpfx, (al_wrap((i + 1))).to_string()), None]
        };
        let blk = xa_air_mk_blk(
            -1,
            gp,
            None,
            xa_air_list_to_vec(xa_air_opt_bw_g_insts(head(cds), h, cx, gp)),
            xa_air_mk_term("br", vec![vec![sym("var"), concat(gp, "c")], next, tref], None, None),
            None
        );
        xa_air_opt_bw_g_blocks(tail(cds), al_wrap((i + 1)), h, cx, gpfx, tref, hot, cons(blk, acc))
    }
}

/// Hot copy of region block `blk`: names renamed through `vren`/`bren`, a member's check (`mem-p`) folded to a jump to
/// its true arm, edges to merge block `mname` extended with `extra` (the copies of the live-out values).
pub fn xa_air_opt_bw_clone_blk(blk: Val, mem_p: Val, vren: Val, bren: Val, mname: Val, extra: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let ntm = if al_truthy(&(mem_p)) {
        xa_air_mk_term(
            "jump",
            xa_air_opt_bw_ren_targs(vec![nth(1, xa_air_term_args(tm))], vren, bren, mname, extra, None),
            xa_air_term_src(tm),
            None
        )
    } else {
        xa_air_opt_bw_ren_term(tm, vren, bren, mname, extra)
    };
    xa_air_mk_blk(
        -1,
        bren.get(xa_air_blk_name(blk)),
        xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
        xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None),
        ntm,
        xa_air_blk_attrs(blk)
    )
}

/// Original region block `blk`, now the cold fallback: edges to merge block `mname` pass the live-out values `extra`.
pub fn xa_air_opt_bw_cold_blk(blk: Val, mname: Val, extra: Val) -> Val {
    let as_ = xa_air_blk_attrs(blk);
    xa_air_mk_blk(
        -1,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        xa_air_opt_bw_ren_term(xa_air_blk_term(blk), HashMap::new(), HashMap::new(), mname, extra),
        (if al_truthy(&(xa_air_opt_licm_tag_p(as_, "cold"))) { as_ } else { cons("cold", as_) })
    )
}

/// Block `blk` outside the region with live-out reads renamed through `mren` (unchanged when `mren` is empty).
pub fn xa_air_opt_bw_out_blk(blk: Val, mren: Val) -> Val {
    if (mren.len() == 0) {
        blk
    } else {
        xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), mren, None),
            xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, mren, HashMap::new(), None),
            xa_air_opt_bw_ren_term(xa_air_blk_term(blk), mren, HashMap::new(), "", None),
            xa_air_blk_attrs(blk)
        )
    }
}

/// Rename maps `(vren . bren)` sending each name defined in, and each block of, the region blocks `bs` to its `cp`
/// prefixed copy.
pub fn xa_air_opt_bw_ren_maps(bs: Val, cx: Val, cp: Val, vren: Val, bren: Val) -> Val {
    if bs.is_none() {
        cons(vren, bren)
    } else {
        let blk = xa_air_opt_bw_blk(head(bs), cx);
        let dm = xa_air_opt_bw_defs(vec![head(bs)], cx, HashMap::new());
        xa_air_opt_bw_ren_maps(tail(bs), cx, cp, xa_air_opt_bw_pfx_vars(map_keys(dm), cp, vren), map_put(bren, xa_air_blk_name(blk), concat(cp, xa_air_blk_name(blk))))
    }
}

/// `vren` with each name of `ns` sent to `(var cp<name>)`.
pub fn xa_air_opt_bw_pfx_vars(ns: Val, cp: Val, vren: Val) -> Val {
    if ns.is_none() {
        vren
    } else {
        xa_air_opt_bw_pfx_vars(tail(ns), cp, map_put(vren, head(ns), vec![sym("var"), concat(cp, head(ns))]))
    }
}

/// Facts `fs` of a live-out minus the allocation-site facts (`young`, `unique`, `noescape`) a merged parameter cannot
/// keep and the `len-of` facts naming a value of `dm` (the region's definitions) that `mren` does not rename.
pub fn xa_air_opt_bw_merge_facts(fs: Val, mren: Val, dm: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else if al_truthy(&({
        let k = (if pairp(head(fs)) { head(head(fs)) } else { head(fs) }).to_string();
        (
            (k == "young") ||
            (
                (k == "unique") ||
                (
                    (k == "noescape") ||
                    (
                        (k == "len-of") &&
                        (
                            pairp(head(fs)) &&
                            (
                                pairp(tail(head(fs))) &&
                                (dm.contains_key(nth(1, head(fs))) && (!(mren.contains_key(nth(1, head(fs))))))
                            )
                        )
                    )
                )
            )
        )
    })) {
        xa_air_opt_bw_merge_facts(tail(fs), mren, dm, acc)
    } else {
        xa_air_opt_bw_merge_facts(tail(fs), mren, dm, cons(head(fs), acc))
    }
}

/// Merge parameters `(mp<v> type facts)` for the live-out values `los`. A `len-of` fact naming a value the region
/// defines (`dm`) that is no live-out is dropped: that value does not dominate the merge block, and a live-out it names
/// is renamed to its own merge parameter.
pub fn xa_air_opt_bw_merge_params(los: Val, mp: Val, cx: Val, mren: Val, dm: Val, acc: Val) -> Val {
    if los.is_none() {
        reverse(acc)
    } else {
        let vn = head(los);
        xa_air_opt_bw_merge_params(tail(los), mp, cx, mren, dm, cons(
            vec![
                concat(mp, vn),
                xa_air_opt_licm_type_of(vn, cx[2]),
                xa_air_opt_bw_ren_facts(xa_air_opt_bw_merge_facts(xa_air_opt_licm_facts_of(vn, cx[2]), mren, dm, None), mren, None)
            ],
            acc
        ))
    }
}

/// Operands `(var x)` for each name of `ns` renamed through `ren` (identity when absent).
pub fn xa_air_opt_bw_var_ops(ns: Val, ren: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_bw_var_ops(tail(ns), ren, cons(
            {
                let h = ren.get(head(ns));
                if h.is_none() {
                    vec![sym("var"), head(ns)]
                } else {
                    h
                }
            },
            acc
        ))
    }
}

/// Region blocks the hot copy reaches from work list `wl` (a map `acc` of block ids): every successor in `rset`, but only
/// the true arm of a member check (`mems`), whose other arm the copy folds away.
pub fn xa_air_opt_bw_hot_set(wl: Val, rset: Val, mems: Val, cx: Val, acc: Val) -> Val {
    if wl.is_none() {
        acc
    } else if (acc.contains_key(head(wl)) || (!rset.contains_key(head(wl)))) {
        xa_air_opt_bw_hot_set(tail(wl), rset, mems, cx, acc)
    } else if mems.contains_key(head(wl)) {
        let tm = xa_air_blk_term(xa_air_opt_bw_blk(head(wl), cx));
        xa_air_opt_bw_hot_set(cons(xa_air_opt_bw_rid(nth(1, xa_air_term_args(tm)), cx), tail(wl)), rset, mems, cx, map_put(acc, head(wl), true))
    } else {
        xa_air_opt_bw_hot_set(xa_append_fast(xa_air_opt_bw_succs(head(wl), cx), tail(wl)), rset, mems, cx, map_put(acc, head(wl), true))
    }
}

/// Hot copies of the region blocks of `blocks` from block `b` on, in order, members (`mems`) folded.
pub fn xa_air_opt_bw_clones(blocks: Vec<Val>, b: i64, rset: Val, mems: Val, vren: Val, bren: Val, mname: Val, extra: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        reverse(acc)
    } else {
        xa_air_opt_bw_clones(blocks, al_wrap((b + 1)), rset, mems, vren, bren, mname, extra, if rset.contains_key(b) {
            cons(
                xa_air_opt_bw_clone_blk(al_vec_ref(blocks, b), mems.contains_key(b), vren, bren, mname, extra),
                acc
            )
        } else {
            acc
        })
    }
}

/// `acc` with the elements of `xs` consed on in order, so that the final reverse keeps their order.
pub fn xa_air_opt_bw_rev_onto(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_bw_rev_onto(tail(xs), cons(head(xs), acc))
    }
}

/// Blocks of the versioned function from block `b` on: head `h` with terminator `hterm` followed by the guard blocks
/// and the hot copy (`after`), merge block `m` with the new parameters `mps`, every other block with its live-out reads
/// renamed through `mren`, and last the region blocks as cold fallbacks (`colds`, reversed), out of the hot code's way.
pub fn xa_air_opt_bw_assemble(blocks: Vec<Val>, b: i64, h: i64, hterm: Val, after: Val, rset: Val, m: i64, mps: Val, mname: Val, extra: Val, mren: Val, acc: Val, colds: Val) -> Val {
    if (b >= blocks.len()) {
        xa_air_opt_bw_rev_onto(acc, reverse(colds))
    } else {
        let blk = al_vec_ref(blocks, b);
        if rset.contains_key(b) {
            xa_air_opt_bw_assemble(blocks, al_wrap((b + 1)), h, hterm, after, rset, m, mps, mname, extra, mren, acc, cons(xa_air_opt_bw_cold_blk(blk, mname, extra), colds))
        } else {
            xa_air_opt_bw_assemble(blocks, al_wrap((b + 1)), h, hterm, after, rset, m, mps, mname, extra, mren, (if (b == h) { xa_air_opt_bw_rev_onto(after, cons(
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    hterm,
                    xa_air_blk_attrs(blk)
                ),
                acc
            )) } else { (if (b == m) { {
                let ob = xa_air_opt_bw_out_blk(blk, mren);
                cons(
                    xa_air_mk_blk(
                        -1,
                        xa_air_blk_name(ob),
                        xa_append_fast(xa_air_blk_params(ob), mps),
                        xa_air_blk_insts(ob),
                        xa_air_blk_term(ob),
                        xa_air_blk_attrs(ob)
                    ),
                    acc
                )
            } } else { cons(xa_air_opt_bw_out_blk(blk, mren), acc) }) }), colds)
        }
    }
}

/// Names of the blocks `bs`.
pub fn xa_air_opt_bw_blk_names(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_air_opt_bw_blk_names(tail(bs), cons(xa_air_blk_name(head(bs)), acc))
    }
}

/// Applies plan `pl` (xa-air-opt-bw-plan) of round `k` to `fn` with context `cx` (`fresh` as in
/// xa-air-opt-bw-pick-pfx). Returns `(new-fn . names)`, names being the head and guard blocks, which later rounds must
/// not take as heads again.
pub fn xa_air_opt_bw_apply(fn_: Val, cx: Val, pl: Val, k: i64, fresh: Val) -> Val {
    let h = pl[0];
    let hs = pl[1];
    let m = pl[3];
    let rset = pl[4];
    let los = pl[6];
    let blocks = cx[0];
    let pfx = xa_air_opt_bw_pick_pfx(k, cx, fresh);
    let rm = xa_air_opt_bw_ren_maps(map_keys(rset), cx, concat(pfx, "c"), HashMap::new(), HashMap::new());
    let mren = xa_air_opt_bw_pfx_vars(los, concat(pfx, "m"), HashMap::new());
    let mname = xa_air_blk_name(al_vec_ref(blocks, m));
    let hot_ref = head(xa_air_opt_bw_ren_targs(vec![nth(2, hs)], head(rm), tail(rm), "", None, None));
    let gbs = xa_air_opt_bw_g_blocks(pl[2], 1, h, cx, concat(pfx, "g"), nth(2, hs), hot_ref, None);
    let htm = xa_air_blk_term(al_vec_ref(blocks, h));
    let hterm = xa_air_mk_term(
        "br",
        vec![
            vec![sym("var"), nth(1, hs)],
            (if gbs.is_none() { hot_ref } else { vec![sym("blk-ref"), concat(pfx, "g1"), None] }),
            nth(3, hs)
        ],
        xa_air_term_src(htm),
        xa_air_term_attrs(htm)
    );
    let hot = xa_air_opt_bw_clones(blocks, 0, xa_air_opt_bw_hot_set(vec![xa_air_opt_bw_rid(nth(2, hs), cx)], rset, pl[7], cx, HashMap::new()), pl[7], head(rm), tail(rm), mname, xa_air_opt_bw_var_ops(los, head(rm), None), None);
    let all = xa_air_opt_bw_assemble(blocks, 0, h, hterm, xa_append_fast(gbs, hot), rset, m, xa_air_opt_bw_merge_params(los, concat(pfx, "m"), cx, mren, head(rm), None), mname, xa_air_opt_bw_var_ops(los, HashMap::new(), None), mren, None, None);
    cons(
        xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(all)),
        cons(xa_air_blk_name(al_vec_ref(blocks, h)), xa_air_opt_bw_blk_names(gbs, None))
    )
}

/// `m` with each string of `xs` mapped to t.
pub fn xa_air_opt_bw_put_strs(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_air_opt_bw_put_strs(tail(xs), map_put(m, head(xs), true))
    }
}

/// Rounds of xa-air-opt-bw-fn from round `n` while the block count stays within `cap`: each versions the region of the
/// first head in RPO (skipping the blocks named in `failed`) whose plan saves a compare. `fresh` is nil in round 0 and
/// computed there (xa-air-opt-bw-pick-pfx); `cx0` is the context of `fn` when a recheck already computed it, else nil.
pub fn xa_air_opt_bw_rounds(fn_: Val, n: i64, cap: i64, failed: Val, fresh: Val, cx0: Val) -> Val {
    if ((n >= 24) || (xa_air_fn_blocks(fn_).len() > cap)) {
        fn_
    } else {
        let cx = (if cx0.is_none() { xa_air_opt_bw_cx(fn_) } else { cx0 });
        let fr = xa_air_opt_bw_find(cx[4], cx, failed, 256);
        let fr0 = (if (head(fr).is_none() || (n > 0)) { fresh } else { if al_truthy(&(xa_air_opt_bw_pfx_free_m(cx[1], "bw"))) {
            xa_air_opt_bw_pfx_free_m(cx[2], "bw")
        } else {
            None
        } });
        if head(fr).is_none() {
            fn_
        } else {
            let pl = head(fr);
            let ar = xa_air_opt_bw_apply(fn_, cx, pl, n, fr0);
            let zc = pl[8];
            let cx2 = (if zc.is_none() { None } else { xa_air_opt_bw_cx(head(ar)) });
            if (zc.is_none() || al_truthy(&(xa_air_opt_bw_zcheck_blks(head(zc), tail(zc), cx2)))) {
                xa_air_opt_bw_rounds(head(ar), al_wrap((n + 1)), cap, xa_air_opt_bw_put_strs(tail(ar), tail(fr)), fr0, cx2)
            } else {
                xa_air_opt_bw_rounds(fn_, al_wrap((n + 1)), cap, map_put(tail(fr), xa_air_blk_name(xa_air_opt_bw_blk(pl[0], cx)), true), fr0, cx)
            }
        }
    }
}

/// Cleanup of a versioned function: xa-air-opt-l-fn-core without its known-bits, dominator-propagation and guard
/// positioning passes, which already ran on the code the copies came from. Strength reduction, jump threading,
/// block-parameter elimination with jump merging, GVN, diamond fusion, pruning, DCE and allocation coalescing merge
/// each hot copy's straight-line blocks and share the guard's index words with it.
pub fn xa_air_opt_bw_tidy(fn_: Val) -> Val {
    let blocks0 = xa_air_fn_blocks(fn_);
    let valtbl0 = xa_air_fn_valtbl(fn_);
    let blkidx0 = xa_air_fn_blkidx(fn_);
    let sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, None);
    let hc = nth(3, sr);
    let tr = xa_air_opt_l_jump_thread_core_opt(nth(0, sr), hc);
    let sc = xa_air_opt_l_simp_cfg_core(
        head(tr),
        blocks0,
        blkidx0,
        valtbl0,
        (if (al_truthy(&(tail(tr))) || al_truthy(&(hc))) { None } else { nth(2, sr) }),
        hc,
        hc
    );
    let gv = xa_air_opt_gvn_jt(nth(0, sc), nth(1, sc), nth(3, sc), None, valtbl0, None, hc);
    let tr1 = if al_truthy(&(nth(2, gv))) {
        xa_air_opt_l_jump_thread_core_opt(head(gv), hc)
    } else {
        cons(head(gv), None)
    };
    let fd = xa_air_opt_l_fuse_diamonds_core(head(tr1), nth(1, sc), None, hc);
    let pr = xa_air_opt_prune_unreachable_with_rpo(
        head(fd),
        nth(1, sc),
        (if (al_truthy(&(tail(tr1))) || al_truthy(&(tail(fd)))) { None } else { nth(3, gv) })
    );
    let dr = xa_air_opt_dce_after_prune(pr, hc);
    let cr = xa_air_opt_l_coalesce_blks(head(dr), 0, head(dr).len(), None, None);
    xa_air_opt_rebuild_fn_bi(fn_, head(cr), nth(1, pr))
}

/// True when instructions `insts` below index `i` define `cn` by an `l.ult`.
pub fn xa_air_opt_bw_ult_def_p(insts: Vec<Val>, i: i64, cn: Val) -> Val {
    let ds = (if (i < 0) { None } else { xa_air_inst_dsts(al_vec_ref(insts, i)) });
    if (i < 0) {
        None
    } else if (pairp(ds) && (head(head(ds)) == cn)) {
        (xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))) == "l.ult")
    } else {
        xa_air_opt_bw_ult_def_p(insts, al_wrap((i - 1)), cn)
    }
}

/// True when at least `k` blocks of `blocks` from `b` on end in a `br` on an `l.ult` of their own, the shape of every
/// bounds check: a cheap filter before the pass computes any CFG facts.
pub fn xa_air_opt_bw_has_checks_p(blocks: Vec<Val>, b: i64, k: i64) -> Val {
    if (k <= 0) {
        true
    } else if (b >= blocks.len()) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let hit = if (!tm.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") {
                if pairp(as_) {
                    if al_truthy(&(xa_air_opt_licm_var_p(head(as_)))) {
                        xa_air_opt_bw_ult_def_p(xa_air_blk_insts(blk), al_wrap((xa_air_blk_insts(blk).len() - 1)), nth(1, head(as_)))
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
        xa_air_opt_bw_has_checks_p(blocks, al_wrap((b + 1)), (if al_truthy(&(hit)) { al_wrap((k - 1)) } else { k }))
    }
}

/// Straight-line bounds-check window coalescing of one `loop-opt` AIR-L function (see the section notes). A function
/// with exception handlers, under 3 or over 3000 blocks, or fewer than two bounds-check shaped branches is returned
/// unchanged, a versioned one after xa-air-opt-bw-tidy.
pub fn xa_air_opt_bw_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 3) ||
        (nb > 3000) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(al_truthy(&(xa_air_opt_bw_has_checks_p(blocks, 0, 2))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let r = xa_air_opt_bw_rounds(fn_, 0, al_wrap((al_wrap((nb * 4)) + 256)), HashMap::new(), None, None);
        if al_eq(r, fn_) {
            fn_
        } else {
            xa_air_opt_bw_tidy(r)
        }
    }
}

/// Rebase arm `name` of a tagged f64 read at index word `w` against count `n`, entering `ld` (or the shared trap).
pub fn xa_air_opt_bw_st_rb(name: Val, w: Val, ld: Val) -> Val {
    concat("    (block ", name, " () (attrs cold)\n", "      (= (", name, "r i64) (l.sar ", w, " (i 3)))\n      (= (", name, "s i64) (l.add ", name, "r n))\n", "      (= (", name, "k b1) (l.ult ", name, "s n))\n      (= (", name, "o i64) (l.shl ", name, "s (i 3)))\n", "      (br ", name, "k (", ld, " ", name, "o) oob))\n")
}

/// Read of lane word `w` of `v` in block `blk`: its check `cname`, then the load block `ld` (parameter `p`) holding `x`.
pub fn xa_air_opt_bw_st_rd(blk: Val, w: Val, cname: Val, ld: Val, p: Val, x: Val, body: Val) -> Val {
    concat("      (= (", cname, " b1) (l.ult ", w, " l))\n      (br ", cname, " (", ld, " ", w, ") ", blk, "rb))\n", xa_air_opt_bw_st_rb(concat(blk, "rb"), w, ld), "    (block ", ld, " ((", p, " i64))\n      (= (", x, " f64) (l.loadx (type f64) v ", p, " (i 1) (i 11)))\n", body)
}

/// Header and entry block of window fixture `name`: f64 vector `v`, fixnum base `b`, its word `w`, the count `n` and
/// the tagged bound `l`.
pub fn xa_air_opt_bw_st_hd(name: Val) -> Val {
    concat("  (func ", name, " ((v val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n", "      (= (l i64) (l.shl n (i 3)))\n")
}

/// Window fixtures: `bw_xyz` reads lanes b, b+1, b+2 (versioned: two hot checks), `bw_two` lanes b, b+1 (kept: no
/// compare to save), `bw_desc` lanes b+2, b+1, b (versioned with a sign test), and `bw_join` lanes b, b+1, b+2 whose
/// middle read has a slow arm joining after the window, so the merge point must move past that join.
pub fn xa_air_opt_bw_st_src() -> Val {
    let tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
    concat(xa_air_opt_bw_st_hd("bw_xyz"), xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n"), xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"), tl, xa_air_opt_bw_st_hd("bw_two"), xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (t1 f64) (l.fadd x0 x1))\n      (ret t1))\n"), tl, xa_air_opt_bw_st_hd("bw_desc"), "      (= (w2 i64) (l.add w (i 16)))\n", xa_air_opt_bw_st_rd("entry", "w2", "c2", "ld2", "p2", "x2", "      (= (w1 i64) (l.add w (i 8)))\n"), xa_air_opt_bw_st_rd("ld2", "w1", "c1", "ld1", "p1", "x1", ""), xa_air_opt_bw_st_rd("ld1", "w", "c0", "ld0", "p0", "x0", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"), tl, xa_air_opt_bw_st_hd("bw_join"), xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), "      (= (c1 b1) (l.ult w1 l))\n      (br c1 (ld1 w1) sl1))\n", "    (block sl1 () (attrs cold)\n      (= (z f64) (l.bitcast (type f64) (i 0)))\n      (jump jn z))\n", "    (block ld1 ((p1 i64))\n      (= (x1 f64) (l.loadx (type f64) v p1 (i 1) (i 11)))\n      (= (w2 i64) (l.add w (i 16)))\n", xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (jump jn t0))\n"), "    (block jn ((y f64))\n      (= (t1 f64) (l.fadd x0 y))\n      (ret t1))\n", tl)
}

/// Soundness fixtures, three-lane windows: `bw_rv` over a value with only a `(kind vec)` fact (a raw struct has no
/// length at +3), `bw_ft` whose first word is the `l.val.bits` of an `l.fix.word` without `tag0` (`and -8`, so not
/// the raw word `r` the other lanes add to) and `bw_ft0` the same with `tag0`, and `bw_pb` taking the bits of a value
/// that may be a pointer through two `l.val.bits` (a moving GC may change them in between, so no shared root).
pub fn xa_air_opt_bw_st_src2() -> Val {
    let tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
    let nl = "      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n";
    concat(xa_air_opt_bw_st_fhd("bw_rv", "(v val ((kind vec))) (b val (fix))"), "      (= (w i64) (l.val.bits b))\n", nl, xa_air_opt_bw_st_lanes("w", "w"), tl, xa_air_opt_bw_st_fhd("bw_ft", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r))\n      (= (u i64) (l.val.bits f))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl, xa_air_opt_bw_st_fhd("bw_ft0", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r) (attr tag0 t))\n      (= (u i64) (l.val.bits f))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl, xa_air_opt_bw_st_fhd("bw_pb", "(v val ((kind f64-vec))) (q val)"), "      (= (u i64) (l.val.bits q))\n      (= (r i64) (l.val.bits q))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl)
}

/// Header and entry block line of fixture `name` with parameters `ps`.
pub fn xa_air_opt_bw_st_fhd(name: Val, ps: Val) -> Val {
    concat("  (func ", name, " (", ps, ") -> (f64)\n    (attrs (effects read trap noreturn) loop-opt)\n    (block entry (", ps, ")\n")
}

/// Fixture `bw_ent` (Opus R113): the entry block is the header of a self-tail loop whose back edge passes `v` for `u`,
/// so `u` holds the caller's vector on the first trip. Lanes b and b+1 of `v` and lane b+2 of `u` must not form one
/// window, whose guard would test b+2 against `v`'s count and drop `u`'s own check.
pub fn xa_air_opt_bw_st_src3() -> Val {
    concat("  (func bw_ent ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n", xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n"), "      (= (m i64) (l.load (type i64) u (i 3)))\n      (= (k i64) (l.shl m (i 3)))\n", "      (= (c2 b1) (l.ult w2 k))\n      (br c2 (ld2 w2) urb))\n", "    (block urb () (attrs cold)\n      (= (urbr i64) (l.sar w2 (i 3)))\n      (= (urbs i64) (l.add urbr m))\n", "      (= (urbk b1) (l.ult urbs m))\n      (= (urbo i64) (l.shl urbs (i 3)))\n      (br urbk (ld2 urbo) oob))\n", "    (block ld2 ((p2 i64))\n      (= (x2 f64) (l.loadx (type f64) u p2 (i 1) (i 11)))\n", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (= (c3 b1) (l.lt w (i 0)))\n", "      (br c3 back done))\n    (block back ()\n      (jump entry v v b))\n    (block done ()\n      (ret t1))\n", "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n")
}

/// Diamond string float load steps `i`..7 at constant offsets 1+8*i (cold arms join with no shared trap block).
pub fn xa_air_opt_bw_st_abs_rds(i: i64, acc: Val) -> Val {
    if (i >= 8) {
        acc
    } else {
        let k = i.to_string();
        xa_air_opt_bw_st_abs_rds(al_wrap((i + 1)), concat(acc, "      (= (c", k, " b1) (l.ult (i ", (al_wrap((1 + al_wrap((i * 8))))).to_string(), ") n))\n", "      (br c", k, " ld", k, " sl", k, "))\n", "    (block ld", k, " ()\n      (= (x", k, " f64) (l.load (type f64) s (i ", (al_wrap((15 + al_wrap((i * 8))))).to_string(), ")))\n      (jump jn", k, " x", k, "))\n", "    (block sl", k, " () (attrs cold)\n      (= (z", k, " f64) (l.bitcast (type f64) (i 0)))\n      (jump jn", k, " z", k, "))\n", "    (block jn", k, " ((v", k, " f64))\n"))
    }
}

/// Fixture `bw_abs`: 8 diamond string float loads with no shared trap block before a branch into an absorbed return
/// block reading 7 live-out f64 values; `m = ld7` is the recheck fallback once `jn7` and `done` fail f64 crowding, so
/// `same-rset` must keep the absorbed block in `rl` for `zcheck-blks` to reject it before `jn0` versions the tail.
pub fn xa_air_opt_bw_st_src4() -> Val {
    concat("  (func bw_abs ((s val ((kind string)))) -> (f64)\n", "    (attrs (effects read) loop-opt)\n", "    (block entry ((s val ((kind string))))\n      (= (n i64) (l.load (type i64) s (i 6)))\n", xa_air_opt_bw_st_abs_rds(0, ""), "      (= (eq7 b1) (l.fcmp (sym oeq) v7 v7))\n      (br eq7 (done v7) alt))\n", "    (block alt ()\n      (= (za f64) (l.bitcast (type f64) (i 0)))\n      (jump done za))\n", "    (block done ((vy f64))\n", "      (= (s0 f64) (l.fadd v0 v1))\n      (= (s1 f64) (l.fadd s0 v2))\n      (= (s2 f64) (l.fadd s1 v3))\n", "      (= (s3 f64) (l.fadd s2 v4))\n      (= (s4 f64) (l.fadd s3 v5))\n      (= (s5 f64) (l.fadd s4 v6))\n", "      (= (s6 f64) (l.fadd s5 vy))\n      (ret s6)))\n")
}

/// Blocks reading lane words `w0`, `w`+8 and `w`+16 of `v` from the entry block on and returning their sum.
pub fn xa_air_opt_bw_st_lanes(w0: Val, w: Val) -> Val {
    concat(xa_air_opt_bw_st_rd("entry", w0, "c0", "ld0", "p0", "x0", concat("      (= (w1 i64) (l.add ", w, " (i 8)))\n")), xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", concat("      (= (w2 i64) (l.add ", w, " (i 16)))\n")), xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"))
}

/// Unit checks: names holding the old separator spell distinct keys, a `(bits x)` root differs from an SSA name
/// spelled as its printed form, a merge parameter drops a `len-of` fact naming a region value that is no live-out, and
/// a `len-of` fact operand (`imm-fact`) counts as a use and is renamed.
pub fn xa_air_opt_bw_st_units() -> Val {
    let s1 = vec![0, "c", None, None, "a|wt", sym("w"), true, "b", 0, "l"];
    let s2 = vec![0, "c", None, None, "a", sym("w"), true, "wt|b", 0, "l"];
    let s3 = vec![0, "c", None, None, "a", sym("w"), true, vec![sym("bits"), "x"], 0, "l"];
    let s4 = vec![0, "c", None, None, "a", sym("w"), true, (vec![sym("bits"), "x"]).to_string(), 0, "l"];
    let dm = map_put(map_put(HashMap::new(), "x", true), "y", true);
    let mren = map_put(HashMap::new(), "y", vec![sym("var"), "mpy"]);
    vec![
        xa_air_opt_licm_st_check((!(xa_air_opt_bw_key(s1) == xa_air_opt_bw_key(s2))), "bw-key-injective"),
        xa_air_opt_licm_st_check((!(xa_air_opt_bw_key(s3) == xa_air_opt_bw_key(s4))), "bw-key-bits-root"),
        xa_air_opt_licm_st_check((!(xa_air_opt_bw_skey(s3) == xa_air_opt_bw_skey(s4))), "bw-skey-bits-root"),
        xa_air_opt_licm_st_check(
            (xa_air_opt_bw_merge_facts(vec![vec!["len-of", "x"], vec!["len-of", "y"], vec!["len-of", "z"]], mren, dm, None) == vec![vec!["len-of", "y"], vec!["len-of", "z"]]),
            "bw-merge-drops-region-len-of"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_bw_op_uses(vec![sym("imm-fact"), vec!["len-of", "x"]], dm, None) == vec!["x"]),
            "bw-imm-fact-use"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_bw_ren_op(vec![sym("imm-fact"), vec!["len-of", "y"]], mren, HashMap::new()) == vec![sym("imm-fact"), vec!["len-of", "mpy"]]),
            "bw-imm-fact-ren"
        )
    ]
}

/// Count of `op` instructions in the non-cold blocks of function `fname` of module `m`, or -1 when it is missing.
pub fn xa_air_opt_bw_st_hot(m: Val, fname: Val, op: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        -1
    } else {
        xa_air_opt_bw_st_hot_blks(xa_air_fn_blocks(fn_), 0, op, 0)
    }
}

/// Loop of xa-air-opt-bw-st-hot over the blocks from `b`.
pub fn xa_air_opt_bw_st_hot_blks(blocks: Vec<Val>, b: i64, op: Val, acc: i64) -> Val {
    if (b >= blocks.len()) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        xa_air_opt_bw_st_hot_blks(blocks, al_wrap((b + 1)), op, if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            acc
        } else {
            xa_air_opt_loop_st_nop_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), op, acc)
        })
    }
}

/// Module `m` with xa-air-opt-bw-fn applied to every function.
pub fn xa_air_opt_bw_st_mod(m: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_air_opt_bw_st_fns(xa_air_mod_funcs(m), None),
        xa_air_mod_attrs(m)
    )
}

/// xa-air-opt-bw-fn over the functions `fns`.
pub fn xa_air_opt_bw_st_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_bw_st_fns(tail(fns), cons(xa_air_opt_bw_fn(head(fns)), acc))
    }
}

/// Window self-test (part of xa-air-opt-lv-selftest): the fixtures verify before and after the pass, three reads keep
/// two hot checks (the head's and one guard), two reads stay as they were, a descending window adds a sign test, a
/// window whose slow arm joins later still verifies, the soundness fixtures (xa-air-opt-bw-st-src2) keep all three
/// checks but `bw_ft0`, `bw_ent` keeps all three (xa-air-opt-bw-st-src3), `bw_abs` rejects the invalid absorbed-exit
/// fallback and versions its 7-load tail to 3 hot checks (xa-air-opt-bw-st-src4), and the unit checks hold
/// (xa-air-opt-bw-st-units). Returns the failing check names.
pub fn xa_air_opt_bw_selftest() -> Val {
    let pr = xa_air_parse_str(concat("(air-module bw_st (attrs privileged)\n", xa_air_opt_bw_st_src(), xa_air_opt_bw_st_src2(), xa_air_opt_bw_st_src3(), xa_air_opt_bw_st_src4(), ")\n"));
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("bw-parse: ", tail(pr).to_string())]
    } else {
        let m = xa_air_opt_bw_st_mod(tail(pr));
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check(
                    (!((head(xa_air_verify_mod_opts(tail(pr), true))).is_none())),
                    "bw-fixture-verify"
                ),
                xa_air_opt_licm_st_check((!((head(xa_air_verify_mod_opts(m, true))).is_none())), "bw-out-verify"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(tail(pr), "bw_xyz", "l.ult") == 3), "bw-xyz-before"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_xyz", "l.ult") == 2), "bw-xyz-two-hot-checks"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_two", "l.ult") == 2), "bw-two-kept"),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "bw_two", "l.ult") == 4), "bw-two-unversioned"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_desc", "l.ult") == 1), "bw-desc-one-ult"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_desc", "l.ge") == 1), "bw-desc-sign"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_join", "l.ult") == 2), "bw-join-versioned"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_rv", "l.ult") == 3), "bw-rv-kind-vec-kept"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_ft", "l.ult") == 3), "bw-ft-untagged-kept"),
                xa_air_opt_licm_st_check((xa_air_opt_bw_st_hot(m, "bw_ft0", "l.ult") == 2), "bw-ft0-tag0-versioned"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_bw_st_hot(m, "bw_pb", "l.ult") == 3),
                    "bw-pb-pointer-bits-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_bw_st_hot(m, "bw_ent", "l.ult") == 3),
                    "bw-ent-entry-param-own-root"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_bw_st_hot(m, "bw_abs", "l.ult") == 3),
                    "bw-abs-safe-tail-versioned"
                )
            ],
            xa_air_opt_licm_st_fails(xa_air_opt_bw_st_units(), None)
        )
    }
}

/// True when `op` is a pure privileged address-computation op safe to duplicate across unroll steps (never `l.alloca` or I/O).
// local
fn xa_air_opt_su_priv_addr_op_p(op: Val) -> Val {
    (
        (op == "l.ptr.add") ||
        (
            (op == "l.ptr.to.i64") ||
            ((op == "l.i64.to.ptr") || ((op == "l.sym.addr") || (op == "l.val.from.i64")))
        )
    )
}

/// True when `ins` is a pure scalar/address op or plain non-volatile/non-atomic `l.load` safe to clone across steps.
// local
fn xa_air_opt_su_inst_ok_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let attrs = xa_air_inst_attrs(ins);
    let facts = xa_air_inst_facts(ins);
    let ds = xa_air_inst_dsts(ins);
    let info = xa_air_op_info(op);
    if pairp(ds) {
        if tail(ds).is_none() {
            if facts.is_none() {
                if attrs.is_none() {
                    if (!info.is_none()) {
                        if (nth(0, info) == "l") {
                            if ((nth(4, info) & 510) == 0) {
                                if ((nth(5, info) & 1007) == 0) {
                                    if al_truthy(&((if ((nth(5, info) & 1024) == 0) { true } else { xa_air_opt_su_priv_addr_op_p(op) }))) {
                                        (!(op == "l.tc.load"))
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
}

/// Constant non-negative byte offset (`0..1048576`) of `(l.add g c)` or `(l.load ty ptr c)` for disp8 unroll sizing.
// local
fn xa_air_opt_su_inst_off(ins: Val, g: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    if ((op == "l.add") && pairp(as_) && pairp(tail(as_))) {
        let a = head(as_);
        let b = nth(1, as_);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            (xa_air_v_op_arg1(a) == g) &&
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(b)) &&
            (!f64p(xa_air_v_op_arg1(b))) &&
            (xa_air_v_op_arg1(b) >= 0)) {
            if (xa_air_v_op_arg1(b) > 1048576) {
                1048576
            } else {
                xa_air_v_op_arg1(b)
            }
        } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
            (xa_air_v_op_arg1(b) == g) &&
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(a)) &&
            (!f64p(xa_air_v_op_arg1(a))) &&
            (xa_air_v_op_arg1(a) >= 0)) {
            if (xa_air_v_op_arg1(a) > 1048576) {
                1048576
            } else {
                xa_air_v_op_arg1(a)
            }
        } else {
            0
        }
    } else if ((op == "l.load") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        pairp(tail(tail(as_))) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(nth(2, as_))) &&
        (!(f64p(xa_air_v_op_arg1(nth(2, as_))))) &&
        (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
        let k = xa_air_v_op_arg1(nth(2, as_));
        if (k > 1048576) {
            1048576
        } else {
            k
        }
    } else {
        0
    }
}

/// Checks all instructions of body `B` for scan-unroll eligibility and records max constant byte offset (`>= 0`).
// local
fn xa_air_opt_su_body_scan(insts: Vec<Val>, i: i64, n: i64, g: Val, max_off: i64) -> Val {
    if (i >= n) {
        max_off
    } else {
        let ins = al_vec_ref(insts, i);
        if (!al_truthy(&(xa_air_opt_su_inst_ok_p(ins)))) {
            -1
        } else {
            let off = xa_air_opt_su_inst_off(ins, g);
            xa_air_opt_su_body_scan(insts, al_wrap((i + 1)), n, g, (if (off > max_off) { off } else { max_off }))
        }
    }
}

/// Checks a single simple operand (non-blk-ref) against `def-set` and `g`.
// local
fn xa_air_opt_su_simple_ok_p(op: Val, def_set: Val, g: Val, allow_g: Val) -> Val {
    if (pairp(op) && al_eq(head(op), sym("var"))) {
        let vn = nth(1, op);
        if (!def_set.contains_key(vn)) {
            (if al_truthy(&(allow_g)) { allow_g } else { (!(vn == g)) })
        } else {
            None
        }
    } else {
        true
    }
}

/// Tail-recursively checks a flat list of simple operands against `def-set` and `g`.
// local
fn xa_air_opt_su_simple_list_ok_p(xs: Val, def_set: Val, g: Val, allow_g: Val) -> Val {
    if (!pairp(xs)) {
        true
    } else if (!(al_truthy(&(xa_air_opt_su_simple_ok_p(head(xs), def_set, g, allow_g))))) {
        None
    } else {
        xa_air_opt_su_simple_list_ok_p(tail(xs), def_set, g, allow_g)
    }
}

/// Tail-recursively checks an instruction or terminator operand list (including `blk-ref` and `sw-arm` arg lists).
// local
fn xa_air_opt_su_ops_ok_p(ops: Val, def_set: Val, g: Val, allow_g: Val) -> Val {
    if (!pairp(ops)) {
        true
    } else {
        let o = head(ops);
        let ok = (if (!pairp(o)) { true } else { (if al_eq(head(o), sym("blk-ref")) { xa_air_opt_su_simple_list_ok_p(nth(2, o), def_set, g, allow_g) } else { (if al_eq(head(o), sym("sw-arm")) { {
            let br = nth(2, o);
            if (pairp(br) && al_eq(head(br), sym("blk-ref"))) {
                xa_air_opt_su_simple_list_ok_p(nth(2, br), def_set, g, allow_g)
            } else {
                true
            }
        } } else { xa_air_opt_su_simple_ok_p(o, def_set, g, allow_g) }) }) });
        if al_truthy(&(ok)) {
            xa_air_opt_su_ops_ok_p(tail(ops), def_set, g, allow_g)
        } else {
            None
        }
    }
}

/// Checks all instructions of one block for disallowed external uses of loop-local SSA names or `g`.
// local
fn xa_air_opt_su_blk_uses_ok_p(insts: Vec<Val>, i: i64, n: i64, def_set: Val, g: Val, allow_g: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_opt_su_ops_ok_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set, g, allow_g))) {
        xa_air_opt_su_blk_uses_ok_p(insts, al_wrap((i + 1)), n, def_set, g, allow_g)
    } else {
        None
    }
}

/// Verifies no block outside `{h, b, l}` uses any value in `def-set`, and every external use of `g` lies in `dom(e)`.
// local
fn xa_air_opt_su_ext_ok_p(blocks: Vec<Val>, i: i64, nb: i64, h: Val, b: Val, l: Val, e: Val, idom: Val, def_set: Val, g: Val) -> Val {
    if (i >= nb) {
        true
    } else if ((i == h) || (i == b) || (i == l)) {
        xa_air_opt_su_ext_ok_p(blocks, al_wrap((i + 1)), nb, h, b, l, e, idom, def_set, g)
    } else {
        let blk = al_vec_ref(blocks, i);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let allow_g = xa_air_v_dom_p(e, i, idom);
        if (al_truthy(&(xa_air_opt_su_blk_uses_ok_p(insts, 0, insts.len(), def_set, g, allow_g))) &&
            (tm.is_none() ||
                al_truthy(&(xa_air_opt_su_ops_ok_p(xa_air_term_args(tm), def_set, g, allow_g))))) {
            xa_air_opt_su_ext_ok_p(blocks, al_wrap((i + 1)), nb, h, b, l, e, idom, def_set, g)
        } else {
            None
        }
    }
}

/// Collects all single-dst SSA names defined in `insts[i..n)` into set `m`.
// local
fn xa_air_opt_su_add_defs(insts: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(insts, i));
        xa_air_opt_su_add_defs(insts, al_wrap((i + 1)), n, (if pairp(ds) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

/// Checks every predecessor of `h` other than `l` is not dominated by `h` (so `l` is the sole backedge).
// local
fn xa_air_opt_su_sole_be_p(ps: Val, h: Val, l: Val, idom: Val) -> Val {
    if ps.is_none() {
        true
    } else if (head(ps) == l) {
        xa_air_opt_su_sole_be_p(tail(ps), h, l, idom)
    } else if al_truthy(&(xa_air_v_dom_p(h, head(ps), idom))) {
        None
    } else {
        xa_air_opt_su_sole_be_p(tail(ps), h, l, idom)
    }
}

/// Recognizes a 3-block counted early-exit scan loop `(H, B, L)` at header `h`, returning a plan vector or nil.
// local
fn xa_air_opt_su_match(h: i64, blocks: Val, blkidx: Val, pred_cnt: Val, preds_m: Val, idom: Val) -> Val {
    let hblk = al_vec_ref(blocks, h);
    let hattrs = xa_air_blk_attrs(hblk);
    let hparams = xa_air_blk_params(hblk);
    let hinsts = xa_air_blk_insts(hblk);
    let htm = xa_air_blk_term(hblk);
    if (!((h > 0) &&
        al_truthy(&(xa_air_opt_tags_has_p(hattrs, "loop-header"))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(hattrs, "cold"))))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(hattrs, "handler"))))) &&
        pairp(hparams) &&
        tail(hparams).is_none() &&
        (xa_air_v_param_type(head(hparams)).to_string() == "i64") &&
        xa_air_v_param_facts(head(hparams)).is_none() &&
        (hinsts.len() == 1) &&
        (!htm.is_none()) &&
        (xa_air_term_op(htm).to_string() == "br"))) {
        None
    } else {
        let g = xa_air_v_param_name(head(hparams));
        let hi0 = hinsts[0];
        let hop = xa_air_inst_op(hi0).to_string();
        let has = xa_air_inst_args(hi0);
        let hds = xa_air_inst_dsts(hi0);
        let htargs = xa_air_term_args(htm);
        let inv_h = ((hop == "l.gt") || (hop == "l.ge"));
        let ok_h = if al_truthy(&((if (hop == "l.le") { true } else { (if (hop == "l.lt") { true } else { inv_h }) }))) {
            if xa_air_inst_attrs(hi0).is_none() {
                if xa_air_inst_facts(hi0).is_none() {
                    if pairp(hds) {
                        if tail(hds).is_none() {
                            if pairp(has) {
                                if pairp(tail(has)) {
                                    if al_eq(xa_air_v_op_tag(head(has)), sym("var")) {
                                        if (xa_air_v_op_arg1(head(has)) == g) {
                                            if al_eq(xa_air_v_op_tag(nth(1, has)), sym("imm-i")) {
                                                if al_truthy(&({
                                                        let lim = xa_air_v_op_arg1(nth(1, has));
                                                        (
                                                            numberp(lim) &&
                                                            ((!f64p(lim)) && ((lim >= -4611686018427387904) && (lim <= 4611686018427387903)))
                                                        )
                                                    })) {
                                                    (
                                                        al_eq(xa_air_v_op_tag(head(htargs)), sym("var")) &&
                                                        (xa_air_v_op_arg1(head(htargs)) == xa_air_v_dst_name(head(hds)))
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let bref = if al_truthy(&(ok_h)) {
            (if al_truthy(&(inv_h)) { nth(2, htargs) } else { nth(1, htargs) })
        } else {
            None
        };
        let bid = if (al_truthy(&(bref)) &&
                al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) &&
                xa_air_v_op_arg2(bref).is_none()) {
            blkidx.get(xa_air_v_op_arg1(bref))
        } else {
            None
        };
        if (bid.is_none() || (bid == h) || (!(pred_cnt.get(bid) == 1))) {
            None
        } else {
            xa_air_opt_su_match_body(h, bid, g, hop, xa_air_v_op_arg1(nth(1, has)), inv_h, blocks, blkidx, pred_cnt, preds_m, idom)
        }
    }
}

/// Completes scan-loop pattern matching on body `b`, latch `l`, and early-exit `e`.
// local
fn xa_air_opt_su_match_body(h: i64, b: i64, g: Val, hop: Val, lim: Val, inv_h: Val, blocks: Val, blkidx: Val, pred_cnt: Val, preds_m: Val, idom: Val) -> Val {
    let bblk = al_vec_ref(blocks, b);
    let binsts = xa_air_blk_insts(bblk);
    let bn = binsts.len();
    let btm = xa_air_blk_term(bblk);
    let battrs = xa_air_blk_attrs(bblk);
    let max_off = if (xa_air_blk_params(bblk).is_none() &&
            (bn >= 1) &&
            (bn <= 16) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "cold"))))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "loop-header"))))) &&
            (!btm.is_none()) &&
            (xa_air_term_op(btm).to_string() == "br")) {
        xa_air_opt_su_body_scan(binsts, 0, bn, g, 0)
    } else {
        -1
    };
    if (max_off < 0) {
        None
    } else {
        let btargs = xa_air_term_args(btm);
        let t1 = nth(1, btargs);
        let f1 = nth(2, btargs);
        let tid1 = if (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) && xa_air_v_op_arg2(t1).is_none()) {
            blkidx.get(xa_air_v_op_arg1(t1))
        } else {
            None
        };
        let fid1 = if (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) && xa_air_v_op_arg2(f1).is_none()) {
            blkidx.get(xa_air_v_op_arg1(f1))
        } else {
            None
        };
        let hname = xa_air_blk_name(al_vec_ref(blocks, h));
        let l_t = if (!tid1.is_none()) {
            if (!(tid1 == h)) {
                if (!(tid1 == b)) {
                    if (pred_cnt.get(tid1) == 1) {
                        xa_air_opt_su_latch_step(al_vec_ref(blocks, tid1), hname, g)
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
        let l_f = if (!al_truthy(&(l_t))) {
            if (!fid1.is_none()) {
                if (!(fid1 == h)) {
                    if (!(fid1 == b)) {
                        if (pred_cnt.get(fid1) == 1) {
                            xa_air_opt_su_latch_step(al_vec_ref(blocks, fid1), hname, g)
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
        let step = (if al_truthy(&(l_t)) { l_t } else { l_f });
        let l_on_t = (!l_t.is_none());
        let l = (if al_truthy(&(l_on_t)) { tid1 } else { fid1 });
        let eeref = (if al_truthy(&(l_on_t)) { f1 } else { t1 });
        let e = if (al_truthy(&(step)) && al_eq(xa_air_v_op_tag(eeref), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(eeref))
        } else {
            None
        };
        if (step.is_none() ||
            e.is_none() ||
            (e == h) ||
            (e == b) ||
            (e == l) ||
            (!(pred_cnt.get(e) == 1)) ||
            (!(al_truthy(&(xa_air_opt_su_sole_be_p(preds_m.get(h), h, l, idom)))))) {
            None
        } else {
            let uf = (if ((bn <= 12) && (((3 * step) + max_off) <= 127)) { 4 } else { (if ((step + max_off) <= 127) { 2 } else { 0 }) });
            let defs0 = xa_air_opt_su_add_defs(xa_air_blk_insts(al_vec_ref(blocks, h)), 0, 1, HashMap::new());
            let bdefs = xa_air_opt_su_add_defs(binsts, 0, bn, HashMap::new());
            let defs1 = xa_air_opt_su_add_defs(binsts, 0, bn, defs0);
            let defs2 = xa_air_opt_su_add_defs(xa_air_blk_insts(al_vec_ref(blocks, l)), 0, 1, defs1);
            let bc = head(btargs);
            let bc_in_b = (al_eq(xa_air_v_op_tag(bc), sym("var")) && bdefs.contains_key(xa_air_v_op_arg1(bc)));
            if ((uf == 0) ||
                (!al_truthy(&(bc_in_b))) ||
                (!(al_truthy(&(xa_air_opt_su_blk_uses_ok_p(binsts, 0, bn, defs0, "", true))))) ||
                (!(al_truthy(&(xa_air_opt_su_ops_ok_p(btargs, defs0, "", true))))) ||
                (!(al_truthy(&(xa_air_opt_su_ops_ok_p(xa_air_v_op_arg2(eeref), defs1, "", true))))) ||
                (!(al_truthy(&(xa_air_opt_su_ext_ok_p(blocks, 0, blocks.len(), h, b, l, e, idom, defs2, g)))))) {
                None
            } else {
                vec![h, b, l, e, g, hop, lim, inv_h, step, l_on_t, eeref, uf]
            }
        }
    }
}

/// Returns positive step `S <= 64` if block `lblk` is a clean single-instruction latch `g2 = g + S; jump (hname g2)`.
// local
fn xa_air_opt_su_latch_step(lblk: Val, hname: Val, g: Val) -> Val {
    let li = xa_air_blk_insts(lblk);
    let ltm = xa_air_blk_term(lblk);
    let lattrs = xa_air_blk_attrs(lblk);
    if (!(xa_air_blk_params(lblk).is_none() &&
        (li.len() == 1) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(lattrs, "cold"))))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(lattrs, "handler"))))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(lattrs, "loop-header"))))) &&
        (!ltm.is_none()) &&
        (xa_air_term_op(ltm).to_string() == "jump"))) {
        None
    } else {
        let ins = li[0];
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let op = xa_air_inst_op(ins).to_string();
        let tref = head(xa_air_term_args(ltm));
        let ta = (if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) { xa_air_v_op_arg2(tref) } else { None });
        if ((op == "l.add") &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) &&
            (xa_air_v_op_arg1(tref) == hname) &&
            pairp(ta) &&
            tail(ta).is_none() &&
            al_eq(xa_air_v_op_tag(head(ta)), sym("var")) &&
            (xa_air_v_op_arg1(head(ta)) == xa_air_v_dst_name(head(ds)))) {
            let a = head(as_);
            let b = nth(1, as_);
            if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (xa_air_v_op_arg1(a) == g) &&
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
                numberp(xa_air_v_op_arg1(b)) &&
                (!f64p(xa_air_v_op_arg1(b))) &&
                (xa_air_v_op_arg1(b) > 0) &&
                (xa_air_v_op_arg1(b) <= 64)) {
                xa_air_v_op_arg1(b)
            } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
                (xa_air_v_op_arg1(b) == g) &&
                al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
                numberp(xa_air_v_op_arg1(a)) &&
                (!f64p(xa_air_v_op_arg1(a))) &&
                (xa_air_v_op_arg1(a) > 0) &&
                (xa_air_v_op_arg1(a) <= 64)) {
                xa_air_v_op_arg1(a)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Picks a fresh `su#<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
fn xa_air_opt_su_fresh_pfx(k: i64, names: Val) -> Val {
    let pfx = concat("su#", k.to_string(), "#");
    if al_truthy(&(xa_air_opt_su_pfx_free_p(names, pfx))) {
        pfx
    } else {
        xa_air_opt_su_fresh_pfx(al_wrap((k + 1)), names)
    }
}

/// True when no string in `names` begins with `pfx`.
// local
fn xa_air_opt_su_pfx_free_p(names: Val, pfx: Val) -> Val {
    if names.is_none() {
        true
    } else if ((head(names).len() >= pfx.len()) &&
        ((&head(names)[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)) {
        None
    } else {
        xa_air_opt_su_pfx_free_p(tail(names), pfx)
    }
}

/// Clones body instructions `insts[i..n)` for unroll step `j` with `delta = j * step`, folding `g + c` directly.
/// Cloned defs use `spfx ++ "v#" ++ dn` and pass temporaries use `spfx ++ "t#*"`, so names never collide.
// local
fn xa_air_opt_su_clone_insts(insts: Vec<Val>, i: i64, n: i64, g: Val, g_u: Val, delta: i64, spfx: Val, sm: Val, acc: Val, off_v: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), sm)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let dn = xa_air_v_dst_name(head(ds));
        let ndn = concat(spfx, "v#", dn);
        let nds = vec![vec![ndn, xa_air_v_dst_type(head(ds)), None]];
        let as_ = xa_air_inst_args(ins);
        let sm1 = map_put(sm, dn, vec![sym("var"), ndn]);
        if ((delta > 0) &&
            (op == "l.add") &&
            (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            ((al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                    (xa_air_v_op_arg1(head(as_)) == g) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(nth(1, as_))) &&
                    (!(f64p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= -1048576) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == g) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(head(as_))) &&
                    (!f64p(xa_air_v_op_arg1(head(as_)))) &&
                    (xa_air_v_op_arg1(head(as_)) >= -1048576) &&
                    (xa_air_v_op_arg1(head(as_)) <= 1048576)))) {
            let c = if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) {
                xa_air_v_op_arg1(head(as_))
            } else {
                xa_air_v_op_arg1(nth(1, as_))
            };
            let nins = xa_air_mk_inst(
                nds,
                "l.add",
                vec![vec![sym("var"), g_u], vec![sym("imm-i"), (c + delta)]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_opt_su_clone_insts(insts, al_wrap((i + 1)), n, g, g_u, delta, spfx, sm1, cons(nins, acc), off_v)
        } else {
            let uses_g = ((delta > 0) && (!(al_truthy(&(xa_air_opt_su_ops_ok_p(as_, HashMap::new(), g, None))))));
            let need_off = (if al_truthy(&(uses_g)) { off_v.is_none() } else { None });
            let ov = (if al_truthy(&(need_off)) { concat(spfx, "t#g") } else { off_v });
            let acc0 = if al_truthy(&(need_off)) {
                cons(
                    xa_air_mk_inst(
                        vec![vec![ov, "i64", None]],
                        "l.add",
                        vec![vec![sym("var"), g_u], vec![sym("imm-i"), delta]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                )
            } else {
                acc
            };
            let sm_cur = map_put(sm, g, vec![sym("var"), (if (delta > 0) { ov } else { g_u })]);
            let nas = xa_air_opt_subst_ops(as_, sm_cur, None);
            let nins = xa_air_mk_inst(nds, op, nas, None, xa_air_inst_src(ins), None);
            xa_air_opt_su_clone_insts(insts, al_wrap((i + 1)), n, g, g_u, delta, spfx, sm1, cons(nins, acc0), ov)
        }
    }
}

/// Builds unrolled step blocks `step_0..step_{U-1}` and early-exit stubs `exit_0..exit_{U-1}` in order.
// local
fn xa_air_opt_su_build_steps(j: i64, uf: i64, plan: Val, pfx: Val, g_u: Val, bblk: Val, ename: Val, acc: Val) -> Val {
    if (j >= uf) {
        reverse(acc)
    } else {
        let g = al_at(plan, 4);
        let step = al_at(plan, 8);
        let l_on_t = al_at(plan, 9);
        let eeref = al_at(plan, 10);
        let delta = al_wrap((j * step));
        let spfx = concat(pfx, j.to_string(), "#");
        let bname = concat(spfx, "b");
        let exname = concat(spfx, "ex");
        let next_name = if (al_wrap((j + 1)) < uf) {
            concat(pfx, (al_wrap((j + 1))).to_string(), "#b")
        } else {
            concat(pfx, "lat")
        };
        let binsts = xa_air_blk_insts(bblk);
        let cr = xa_air_opt_su_clone_insts(binsts, 0, binsts.len(), g, g_u, delta, spfx, HashMap::new(), None, None);
        let bcond = head(xa_air_term_args(xa_air_blk_term(bblk)));
        let nbcond = xa_air_opt_subst_op(bcond, tail(cr));
        let nref = vec![sym("blk-ref"), next_name, None];
        let exref = vec![sym("blk-ref"), exname, None];
        let bterm = xa_air_mk_term(
            "br",
            (if al_truthy(&(l_on_t)) { vec![nbcond, nref, exref] } else { vec![nbcond, exref, nref] }),
            xa_air_term_src(xa_air_blk_term(bblk)),
            None
        );
        let sblk = xa_air_mk_blk(0, bname, None, head(cr), bterm, None);
        let ge_nm = (if (delta == 0) { g_u } else { concat(spfx, "t#ge") });
        let ex_insts = if (delta == 0) {
            vec![]
        } else {
            vec![
                xa_air_mk_inst(
                    vec![vec![ge_nm, "i64", None]],
                    "l.add",
                    vec![vec![sym("var"), g_u], vec![sym("imm-i"), delta]],
                    None,
                    None,
                    None
                )
            ]
        };
        let ee_args0 = xa_air_opt_subst_ops(
            xa_air_v_op_arg2(eeref),
            map_put(HashMap::new(), g, vec![sym("var"), ge_nm]),
            None
        );
        let ex_term = xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), ename, xa_append_fast(ee_args0, vec![vec![sym("var"), ge_nm]])]],
            None,
            None
        );
        let exblk = xa_air_mk_blk(0, exname, None, ex_insts, ex_term, None);
        xa_air_opt_su_build_steps(al_wrap((j + 1)), uf, plan, pfx, g_u, bblk, ename, cons(exblk, cons(sblk, acc)))
    }
}

/// Retargets `blk-ref`s naming `old-name` to `new-name` inside terminator operand list `ops`.
// local
fn xa_air_opt_su_retarget_ops(ops: Val, old_name: Val, new_name: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        xa_air_opt_su_retarget_ops(tail(ops), old_name, new_name, cons(
            (if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (xa_air_v_op_arg1(o) == old_name)) { vec![sym("blk-ref"), new_name, xa_air_v_op_arg2(o)] } else { (if (al_eq(xa_air_v_op_tag(o), sym("sw-arm")) &&
                al_eq(xa_air_v_op_tag(nth(2, o)), sym("blk-ref")) &&
                (xa_air_v_op_arg1(nth(2, o)) == old_name)) { vec![sym("sw-arm"), nth(1, o), vec![sym("blk-ref"), new_name, xa_air_v_op_arg2(nth(2, o))]] } else { o }) }),
            acc
        ))
    }
}

/// Rewrites original blocks: entries to `h` -> `hu`, `b`'s early exit passes `g`, `e` gains param `g-ee`, `dom(e)` uses `g-ee`.
// local
fn xa_air_opt_su_rw_blks(blocks: Vec<Val>, i: i64, nb: i64, plan: Val, idom: Val, hname: Val, huname: Val, ename: Val, g_ee: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, i);
        let h = al_at(plan, 0);
        let b = al_at(plan, 1);
        let l = al_at(plan, 2);
        let e = al_at(plan, 3);
        let g = al_at(plan, 4);
        let l_on_t = al_at(plan, 9);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let dom_e = xa_air_v_dom_p(e, i, idom);
        let sm_e = (if al_truthy(&(dom_e)) { map_put(HashMap::new(), g, vec![sym("var"), g_ee]) } else { None });
        let insts1 = if al_truthy(&(dom_e)) {
            xa_air_opt_subst_insts_if_changed(insts, 0, insts.len(), sm_e)
        } else {
            insts
        };
        let params1 = if (i == e) {
            xa_append_fast(xa_air_blk_params(blk), vec![vec![g_ee, "i64", None]])
        } else {
            xa_air_blk_params(blk)
        };
        let tm1 = (if tm.is_none() { None } else { (if (i == b) { {
            let ta = xa_air_term_args(tm);
            let eeref = (if al_truthy(&(l_on_t)) { nth(2, ta) } else { nth(1, ta) });
            let neeref = vec![sym("blk-ref"), ename, xa_append_fast(xa_air_v_op_arg2(eeref), vec![vec![sym("var"), g]])];
            let nta = if al_truthy(&(l_on_t)) {
                vec![nth(0, ta), nth(1, ta), neeref]
            } else {
                vec![nth(0, ta), neeref, nth(2, ta)]
            };
            xa_air_mk_term("br", nta, xa_air_term_src(tm), xa_air_term_attrs(tm))
        } } else { {
            let t0 = (if al_truthy(&(dom_e)) { xa_air_opt_subst_term(tm, sm_e) } else { tm });
            if (i == l) {
                t0
            } else {
                xa_air_mk_term(
                    xa_air_term_op(t0),
                    xa_air_opt_su_retarget_ops(xa_air_term_args(t0), hname, huname, None),
                    xa_air_term_src(t0),
                    xa_air_term_attrs(t0)
                )
            }
        } }) });
        let nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), params1, insts1, tm1, xa_air_blk_attrs(blk));
        xa_air_opt_su_rw_blks(blocks, al_wrap((i + 1)), nb, plan, idom, hname, huname, ename, g_ee, cons(nblk, acc))
    }
}

/// Applies one scan-loop unroll plan `plan` to function `fn` and returns the rebuilt function.
// local
fn xa_air_opt_su_apply(fn_: Val, plan: Val, idom: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let h = al_at(plan, 0);
    let b = al_at(plan, 1);
    let e = al_at(plan, 3);
    let hop = al_at(plan, 5);
    let lim = al_at(plan, 6);
    let inv_h = al_at(plan, 7);
    let step = al_at(plan, 8);
    let uf = al_at(plan, 11);
    let hblk = al_vec_ref(blocks, h);
    let bblk = al_vec_ref(blocks, b);
    let eblk = al_vec_ref(blocks, e);
    let hname = xa_air_blk_name(hblk);
    let ename = xa_air_blk_name(eblk);
    let names = xa_append_fast(map_keys(xa_air_fn_valtbl(fn_)), map_keys(xa_air_fn_blkidx(fn_)));
    let pfx = xa_air_opt_su_fresh_pfx(0, names);
    let huname = concat(pfx, "hdr");
    let g_u = concat(pfx, "gu");
    let c_u = concat(pfx, "cu");
    let g_ee = concat(pfx, "gee");
    let ulim = (lim - ((uf - 1) * step));
    let h_insts = vec![
        xa_air_mk_inst(
            vec![vec![c_u, "b1", None]],
            hop,
            vec![vec![sym("var"), g_u], vec![sym("imm-i"), ulim]],
            None,
            None,
            None
        )
    ];
    let s0ref = vec![sym("blk-ref"), concat(pfx, "0#b"), None];
    let tref = vec![sym("blk-ref"), hname, vec![vec![sym("var"), g_u]]];
    let h_term = xa_air_mk_term(
        "br",
        if al_truthy(&(inv_h)) {
            vec![vec![sym("var"), c_u], tref, s0ref]
        } else {
            vec![vec![sym("var"), c_u], s0ref, tref]
        },
        None,
        None
    );
    let hublk = xa_air_mk_blk(0, huname, vec![vec![g_u, "i64", None]], h_insts, h_term, vec!["loop-header"]);
    let lat_g = concat(pfx, "gn");
    let latblk = xa_air_mk_blk(
        0,
        concat(pfx, "lat"),
        None,
        vec![
            xa_air_mk_inst(
                vec![vec![lat_g, "i64", None]],
                "l.add",
                vec![vec![sym("var"), g_u], vec![sym("imm-i"), al_wrap((uf * step))]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), huname, vec![vec![sym("var"), lat_g]]]],
            None,
            None
        ),
        None
    );
    let steps = xa_air_opt_su_build_steps(0, uf, plan, pfx, g_u, bblk, ename, None);
    let orig_rw = xa_air_opt_su_rw_blks(blocks, 0, nb, plan, idom, hname, huname, ename, g_ee, None);
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_list_to_vec(xa_append_fast(orig_rw, cons(hublk, xa_append_fast(steps, vec![latblk]))))
    )
}

/// Finds the first eligible counted early-exit scan loop in `blocks[i..nb)`.
// local
fn xa_air_opt_su_find(i: i64, nb: i64, blocks: Val, blkidx: Val, pred_cnt: Val, preds_m: Val, idom: Val) -> Val {
    if (i >= nb) {
        None
    } else {
        let p = xa_air_opt_su_match(i, blocks, blkidx, pred_cnt, preds_m, idom);
        if (!p.is_none()) {
            p
        } else {
            xa_air_opt_su_find(al_wrap((i + 1)), nb, blocks, blkidx, pred_cnt, preds_m, idom)
        }
    }
}

/// True when no instruction in `blocks[b..nb)` is an abnormal control-flow op (`h.case` or `h.catch.enter`).
// local
fn xa_air_opt_su_no_abn_blks_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_su_no_abn_insts_p(insts, 0, insts.len()))) {
            xa_air_opt_su_no_abn_blks_p(blocks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

/// Scans `insts[i..n)` rejecting `h.case` and `h.catch.enter`.
// local
fn xa_air_opt_su_no_abn_insts_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if ((op == "h.case") || (op == "h.catch.enter")) {
            None
        } else {
            xa_air_opt_su_no_abn_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// O(nb) zero-alloc precheck: true iff some non-entry block matches the minimal `xa-air-opt-su-match` header shape
/// (1 plain `i64` param, 1 instruction, `loop-header` attr, `br` terminator). Avoids `blks-pri` on 99% of functions.
// local
fn xa_air_opt_su_has_cand_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        if (pairp(ps) &&
            tail(ps).is_none() &&
            (xa_air_blk_insts(blk).len() == 1) &&
            al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "loop-header"))) &&
            al_truthy(&({
                let ty = xa_air_v_param_type(head(ps));
                ((if stringp(ty) { ty } else { ty.to_string() }) == "i64")
            }))) {
            true
        } else {
            xa_air_opt_su_has_cand_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Unrolls small counted early-exit scan loops (2x or 4x with exact tail) in AIR-L function `fn`.
pub fn xa_air_opt_l_unroll_scan_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 5) ||
        (!(al_truthy(&(xa_air_opt_su_has_cand_p(blocks, 1, nb))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        (!(al_truthy(&(xa_air_opt_su_no_abn_blks_p(blocks, 0, nb)))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let idom = nth(2, pri);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let plan = xa_air_opt_su_find(1, nb, blocks, blkidx, pred_cnt, preds_m, idom);
        if plan.is_none() {
            fn_
        } else {
            xa_air_opt_su_apply(fn_, plan, idom)
        }
    }
}

/// Fixtures for scan-loop unrolling soundness & edge cases (name collision `g`/`ge`, 2x fallback, inverted `l.gt`, `l.alloca` reject).
// local
fn xa_air_opt_su_st_src() -> Val {
    concat("(air-module su_st (attrs privileged)\n", "  (func su_name_clash ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (g i64) (l.load (type i64) p iv)) (= (ge i64) (l.add g (i 1)))\n", "      (= (z b1) (l.eq ge (i 1))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_u2_fb ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 320))) (br c body (dn (i -1))))\n", "    (block body () (= (q ptr) (l.ptr.add p iv)) (= (w i64) (l.load (type i64) q (i 24)))\n", "      (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 40))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_inv_gt ((b i64) (init i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64) (init i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr init)))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.gt iv (i 256))) (br c (dn (i -1)) body))\n", "    (block body () (= (w i64) (l.load (type i64) p iv)) (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_alloca_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (sp ptr) (l.alloca (i 8))) (= (w i64) (l.load (type i64) p iv))\n", "      (= (pi i64) (l.ptr.to.i64 sp)) (= (o i64) (l.and w pi)) (= (z b1) (l.eq o (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r))))\n")
}

/// Unit & IR checks for scan-loop unrolling (body var `g`/`ge` hygiene, 2x fallback, inverted `l.gt`, `l.alloca` reject).
pub fn xa_air_opt_su_selftest() -> Val {
    let pr = xa_air_parse_str(xa_air_opt_su_st_src());
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("su-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let v0 = xa_air_verify_mod_opts(m0, true);
        let lo = xa_air_opt_l_mod(m0);
        let m = (if al_truthy(&(xa_air_err_p(lo))) { None } else { tail(lo) });
        let v1 = (if m.is_none() { vec![None, None] } else { xa_air_verify_mod_opts(m, true) });
        let f_cl = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "su_name_clash") });
        let f_u2 = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "su_u2_fb") });
        let f_inv = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "su_inv_gt") });
        let f_al = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "su_alloca_keep") });
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v0).is_none()), "su-in-verify"),
                xa_air_opt_licm_st_check((!head(v1).is_none()), "su-out-verify"),
                xa_air_opt_licm_st_check(
                    if al_truthy(&(f_cl)) {
                        (xa_air_opt_loop_st_n(m, "su_name_clash", "l.load") == 5)
                    } else {
                        None
                    },
                    "su-name-clash-u4"
                ),
                xa_air_opt_licm_st_check(
                    (if al_truthy(&(f_u2)) { (xa_air_opt_loop_st_n(m, "su_u2_fb", "l.load") == 3) } else { None }),
                    "su-u2-fallback"
                ),
                xa_air_opt_licm_st_check(
                    (if al_truthy(&(f_inv)) { (xa_air_opt_loop_st_n(m, "su_inv_gt", "l.load") == 5) } else { None }),
                    "su-inv-gt-u4"
                ),
                xa_air_opt_licm_st_check(
                    if al_truthy(&(f_al)) {
                        (xa_air_opt_loop_st_n(m, "su_alloca_keep", "l.load") == 1)
                    } else {
                        None
                    },
                    "su-alloca-kept"
                )
            ],
            None
        )
    }
}

/// Signed 64-bit interval endpoints (`MIN64` and `MAX64`).
// local
fn xa_air_opt_kd_min64() -> Val {
    -9223372036854775808
}

// local
fn xa_air_opt_kd_max64() -> Val {
    9223372036854775807
}

/// Construct a normalized signed 64-bit interval `(lo . hi)`, or `nil` for unknown/top.
// local
fn xa_air_opt_kd_mk(lo: Val, hi: Val) -> Val {
    let mn = xa_air_opt_kd_min64();
    let mx = xa_air_opt_kd_max64();
    if (lo > hi) {
        None
    } else if ((lo <= mn) && (hi >= mx)) {
        None
    } else {
        cons((if (lo < mn) { mn } else { lo }), (if (hi > mx) { mx } else { hi }))
    }
}

/// Least upper bound (union) of two intervals.
// local
fn xa_air_opt_kd_join(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else {
        xa_air_opt_kd_mk((if (head(a) < head(b)) { head(a) } else { head(b) }), (if (tail(a) > tail(b)) { tail(a) } else { tail(b) }))
    }
}

/// Greatest lower bound (intersection) of two intervals (for branch refinement).
// local
fn xa_air_opt_kd_meet(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        let lo = (if (head(a) > head(b)) { head(a) } else { head(b) });
        let hi = (if (tail(a) < tail(b)) { tail(a) } else { tail(b) });
        if (lo > hi) {
            None
        } else {
            xa_air_opt_kd_mk(lo, hi)
        }
    }
}

/// True when interval `a` is contained in interval `b` (`a <= b` in the interval lattice).
// local
fn xa_air_opt_kd_le_p(a: Val, b: Val) -> Val {
    if b.is_none() {
        true
    } else if a.is_none() {
        None
    } else {
        ((head(a) >= head(b)) && (tail(a) <= tail(b)))
    }
}

/// Interval of an AIR operand under `rng-m`: integer/nil immediates are point intervals, SSA vars read `rng-m`.
// local
fn xa_air_opt_kd_opnd(op: Val, rng_m: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if al_eq(tag, sym("var")) {
        rng_m.get(xa_air_v_op_arg1(op))
    } else if al_eq(tag, sym("imm-i")) {
        let c = xa_air_v_op_arg1(op);
        if (numberp(c) && (!f64p(c))) {
            let w = xa_air_opt_kb_wrap(c);
            cons(w, w)
        } else {
            None
        }
    } else if al_eq(tag, sym("imm-nil")) {
        cons(7, 7)
    } else {
        None
    }
}

/// Fast scan checking whether any block in `blocks[b..nb)` contains an `l.sdiv`/`l.udiv`/`l.srem`/`l.urem`.
// local
fn xa_air_opt_kd_has_div_insts(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) {
            true
        } else {
            xa_air_opt_kd_has_div_insts(insts, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_opt_kd_has_div_blks(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_kd_has_div_insts(insts, 0, insts.len()))) {
            true
        } else {
            xa_air_opt_kd_has_div_blks(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Predecessor count map across all reachable blocks `rpo` (counting every `blk-ref`/`sw-arm` terminator target).
// local
fn xa_air_opt_kd_pred_args(args: Val, blkidx: Val, pm: Val) -> Val {
    if args.is_none() {
        pm
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { nth(2, a) } else { None }) });
        let s = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(bref))
        } else {
            None
        };
        xa_air_opt_kd_pred_args(tail(args), blkidx, if s.is_none() {
            pm
        } else {
            map_put(pm, s, al_wrap(((if pm.contains_key(s) { pm.get(s) } else { 0 }) + 1)))
        })
    }
}

// local
fn xa_air_opt_kd_preds(rpo: Val, blocks: Val, blkidx: Val, pm: Val) -> Val {
    if rpo.is_none() {
        pm
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, head(rpo)));
        xa_air_opt_kd_preds(tail(rpo), blocks, blkidx, (if term.is_none() { pm } else { xa_air_opt_kd_pred_args(xa_air_term_args(term), blkidx, pm) }))
    }
}

/// Apply an alist of single-predecessor branch refinements `((var . rng) ...)` onto `rng-m` (intersection).
// local
fn xa_air_opt_kd_apply_refs(refs: Val, rng_m: Val) -> Val {
    if refs.is_none() {
        rng_m
    } else {
        let e = head(refs);
        let v = head(e);
        let nr = xa_air_opt_kd_meet(rng_m.get(v), tail(e));
        xa_air_opt_kd_apply_refs(tail(refs), (if nr.is_none() { rng_m } else { map_put(rng_m, v, nr) }))
    }
}

/// Binary arithmetic/bitwise/shift interval transfer function for `xa-air-opt-kd-xfer`.
// local
fn xa_air_opt_kd_binop(opstr: Val, o0: Val, o1: Val, rng_m: Val) -> Val {
    let ra = xa_air_opt_kd_opnd(o0, rng_m);
    let rb = xa_air_opt_kd_opnd(o1, rng_m);
    let ca = (if (pairp(ra) && (head(ra) == tail(ra))) { head(ra) } else { None });
    let cb = (if (pairp(rb) && (head(rb) == tail(rb))) { head(rb) } else { None });
    let mn = xa_air_opt_kd_min64();
    let mx = xa_air_opt_kd_max64();
    if ((opstr == "l.add") || (opstr == "l.sub")) {
        if (ra.is_none() || rb.is_none()) {
            None
        } else {
            let sub_p = (opstr == "l.sub");
            let lo = (if al_truthy(&(sub_p)) { (head(ra) - tail(rb)) } else { (head(ra) + head(rb)) });
            let hi = (if al_truthy(&(sub_p)) { (tail(ra) - head(rb)) } else { (tail(ra) + tail(rb)) });
            if ((lo >= mn) && (hi <= mx)) {
                xa_air_opt_kd_mk(lo, hi)
            } else {
                None
            }
        }
    } else if (opstr == "l.mul") {
        if (ra.is_none() || rb.is_none()) {
            None
        } else {
            let p1 = (head(ra) * head(rb));
            let p2 = (head(ra) * tail(rb));
            let p3 = (tail(ra) * head(rb));
            let p4 = (tail(ra) * tail(rb));
            let lo = (if (p1 < p2) { (if (p1 < p3) { (if (p1 < p4) { p1 } else { p4 }) } else { (if (p3 < p4) { p3 } else { p4 }) }) } else { (if (p2 < p3) { (if (p2 < p4) { p2 } else { p4 }) } else { (if (p3 < p4) { p3 } else { p4 }) }) });
            let hi = (if (p1 > p2) { (if (p1 > p3) { (if (p1 > p4) { p1 } else { p4 }) } else { (if (p3 > p4) { p3 } else { p4 }) }) } else { (if (p2 > p3) { (if (p2 > p4) { p2 } else { p4 }) } else { (if (p3 > p4) { p3 } else { p4 }) }) });
            if ((lo >= mn) && (hi <= mx)) {
                xa_air_opt_kd_mk(lo, hi)
            } else {
                None
            }
        }
    } else if (opstr == "l.and") {
        if ((!cb.is_none()) && (cb >= 0)) {
            xa_air_opt_kd_mk(0, (if (pairp(ra) && (head(ra) >= 0) && (tail(ra) < cb)) { tail(ra) } else { cb }))
        } else if ((!ca.is_none()) && (ca >= 0)) {
            xa_air_opt_kd_mk(0, (if (pairp(rb) && (head(rb) >= 0) && (tail(rb) < ca)) { tail(rb) } else { ca }))
        } else if ((!cb.is_none()) && (cb < 0) && pairp(ra) && (head(ra) >= 0)) {
            let lo = (head(ra) - (-1 - cb));
            xa_air_opt_kd_mk((if (lo < 0) { 0 } else { lo }), tail(ra))
        } else if ((!ca.is_none()) && (ca < 0) && pairp(rb) && (head(rb) >= 0)) {
            let lo = (head(rb) - (-1 - ca));
            xa_air_opt_kd_mk((if (lo < 0) { 0 } else { lo }), tail(rb))
        } else if (pairp(ra) && pairp(rb) && (head(ra) >= 0) && (head(rb) >= 0)) {
            xa_air_opt_kd_mk(0, (if (tail(ra) < tail(rb)) { tail(ra) } else { tail(rb) }))
        } else {
            None
        }
    } else if ((opstr == "l.shl") && (!cb.is_none()) && pairp(ra)) {
        let k = xa_air_opt_kb_shcount(cb);
        let p = xa_air_opt_kb_pow2(k);
        let lo = (head(ra) * p);
        let hi = (tail(ra) * p);
        if ((lo >= mn) && (hi <= mx)) {
            xa_air_opt_kd_mk(lo, hi)
        } else {
            None
        }
    } else if ((opstr == "l.sar") && (!cb.is_none())) {
        let k = xa_air_opt_kb_shcount(cb);
        let la = (if ra.is_none() { mn } else { head(ra) });
        let ha = (if ra.is_none() { mx } else { tail(ra) });
        xa_air_opt_kd_mk(xa_air_opt_kb_sar(la, k), xa_air_opt_kb_sar(ha, k))
    } else if ((opstr == "l.shr") && (!cb.is_none())) {
        let k = xa_air_opt_kb_shcount(cb);
        if (k == 0) {
            ra
        } else if (pairp(ra) && (head(ra) >= 0)) {
            xa_air_opt_kd_mk(xa_air_opt_kb_shr(head(ra), k), xa_air_opt_kb_shr(tail(ra), k))
        } else {
            xa_air_opt_kd_mk(0, xa_air_opt_kb_shr(-1, k))
        }
    } else if (((opstr == "l.or") || (opstr == "l.xor")) &&
        pairp(ra) &&
        pairp(rb) &&
        (head(ra) >= 0) &&
        (head(rb) >= 0)) {
        let hm = (if (tail(ra) > tail(rb)) { tail(ra) } else { tail(rb) });
        let cv = xa_air_opt_kb_cover(hm);
        if (cv <= mx) {
            xa_air_opt_kd_mk((if (opstr == "l.or") { (if (head(ra) > head(rb)) { head(ra) } else { head(rb) }) } else { 0 }), cv)
        } else {
            None
        }
    } else {
        None
    }
}

/// Static truth ('true, 'false, or nil) of signed comparison `ra op rb`.
// local
fn xa_air_opt_kd_cmp_eval(opstr: Val, ra: Val, rb: Val) -> Val {
    if (ra.is_none() || rb.is_none()) {
        None
    } else {
        let la = head(ra);
        let ha = tail(ra);
        let lb = head(rb);
        let hb = tail(rb);
        if (opstr == "l.lt") {
            if (ha < lb) {
                sym("true")
            } else if (la >= hb) {
                sym("false")
            } else {
                None
            }
        } else if (opstr == "l.le") {
            if (ha <= lb) {
                sym("true")
            } else if (la > hb) {
                sym("false")
            } else {
                None
            }
        } else if (opstr == "l.gt") {
            if (la > hb) {
                sym("true")
            } else if (ha <= lb) {
                sym("false")
            } else {
                None
            }
        } else if (opstr == "l.ge") {
            if (la >= hb) {
                sym("true")
            } else if (ha < lb) {
                sym("false")
            } else {
                None
            }
        } else if (opstr == "l.eq") {
            if ((la == ha) && (lb == hb) && (la == lb)) {
                sym("true")
            } else if ((ha < lb) || (hb < la)) {
                sym("false")
            } else {
                None
            }
        } else if (opstr == "l.ne") {
            if ((ha < lb) || (hb < la)) {
                sym("true")
            } else if ((la == ha) && (lb == hb) && (la == lb)) {
                sym("false")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Flip a comparison opcode when swapping operands (`k op v` -> `v flip(op) k`).
// local
fn xa_air_opt_kd_flip_cmp(opstr: Val) -> Val {
    if (opstr == "l.lt") {
        "l.gt"
    } else if (opstr == "l.le") {
        "l.ge"
    } else if (opstr == "l.gt") {
        "l.lt"
    } else if (opstr == "l.ge") {
        "l.le"
    } else {
        opstr
    }
}

/// Compute `(true-rng . false-rng)` bounds on variable `v` implied by `v op k`.
// local
fn xa_air_opt_kd_cmp_bounds(opstr: Val, k: Val) -> Val {
    let mn = xa_air_opt_kd_min64();
    let mx = xa_air_opt_kd_max64();
    if (opstr == "l.lt") {
        cons((if (k > mn) { xa_air_opt_kd_mk(mn, (k - 1)) } else { None }), xa_air_opt_kd_mk(k, mx))
    } else if (opstr == "l.le") {
        cons(xa_air_opt_kd_mk(mn, k), (if (k < mx) { xa_air_opt_kd_mk((k + 1), mx) } else { None }))
    } else if (opstr == "l.gt") {
        cons((if (k < mx) { xa_air_opt_kd_mk((k + 1), mx) } else { None }), xa_air_opt_kd_mk(mn, k))
    } else if (opstr == "l.ge") {
        cons(xa_air_opt_kd_mk(k, mx), (if (k > mn) { xa_air_opt_kd_mk(mn, (k - 1)) } else { None }))
    } else if (opstr == "l.eq") {
        cons(cons(k, k), None)
    } else if (opstr == "l.ne") {
        cons(None, cons(k, k))
    } else {
        cons(None, None)
    }
}

/// Check whether `(l.sub a p)` is the exact non-negative remainder `a - trunc(a / b) * b` with `a >= 0, b >= 1`.
// local
fn xa_air_opt_kd_rem_rng(a: Val, p: Val, mul_m: Val, div_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(p), sym("var")))) {
        None
    } else {
        let mp = mul_m.get(xa_air_v_op_arg1(p));
        if mp.is_none() {
            None
        } else {
            let x = head(mp);
            let y = tail(mp);
            let dx = (if al_eq(xa_air_v_op_tag(x), sym("var")) { div_m.get(xa_air_v_op_arg1(x)) } else { None });
            let dy = if (dx.is_none() && al_eq(xa_air_v_op_tag(y), sym("var"))) {
                div_m.get(xa_air_v_op_arg1(y))
            } else {
                None
            };
            let de = (if (!dx.is_none()) { dx } else { dy });
            let bop = (if (!dx.is_none()) { y } else { x });
            if ((!de.is_none()) && (a == nth(0, de)) && (bop == nth(1, de))) {
                xa_air_opt_kd_mk(0, (nth(2, de) - 1))
            } else {
                None
            }
        }
    }
}

/// True when the FIRST matching `key` entry in `attrs` enables boolean flag `key` (exact first-entry
/// lookup matching backend `xa-be-{x64,a64}-attr-flag-p` so `(attr tag0 nil) (attr tag0 t)` returns nil).
pub fn xa_air_opt_kd_attr_true_p(attrs: Val, key: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a).to_string() == key)) {
            (pairp(tail(a)) && (!head(tail(a)).is_none()))
        } else if ((!pairp(a)) && (a.to_string() == key)) {
            true
        } else {
            xa_air_opt_kd_attr_true_p(tail(attrs), key)
        }
    }
}

/// Step one instruction in block `b`, updating state vec:
///   0: rng-m (global def ranges)  1: loc-rng (with block refs)  2: fold-m  3: cmp-m
///   4: vbits-m (word -> alias vars: l.val.bits src & l.fix.word tag0 dsts)  5: div-m  6: mul-m  7: div-rw-m
// local
fn xa_air_opt_kd_add_alias(m: Val, k: Val, v: Val) -> Val {
    map_put(m, k, cons(v, m.get(k)))
}

// local
fn xa_air_opt_kd_add_ref_aliases(as_: Val, r: Val, acc: Val) -> Val {
    if as_.is_none() {
        acc
    } else {
        xa_air_opt_kd_add_ref_aliases(tail(as_), r, cons(cons(head(as_), r), acc))
    }
}

// local
fn xa_air_opt_kd_step_inst(ins: Val, valtbl: Val, st: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
    let dty = (if dn.is_none() { "" } else { xa_air_v_dst_type(head(dsts)).to_string() });
    let opstr = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let rng_m = st[0];
    let loc_rng = st[1];
    let fold_m = st[2];
    let cmp_m = st[3];
    let vbits_m = st[4];
    let div_m = st[5];
    let mul_m = st[6];
    let div_rw_m = st[7];
    if dn.is_none() {
        st
    } else if ((dty == "b1") &&
        pairp(args) &&
        pairp(tail(args)) &&
        ((opstr == "l.lt") ||
            (opstr == "l.le") ||
            (opstr == "l.gt") ||
            (opstr == "l.ge") ||
            (opstr == "l.eq") ||
            (opstr == "l.ne")) &&
        al_truthy(&({
            let t0 = (xa_air_v_op_type(nth(0, args), valtbl)).to_string();
            let t1 = (xa_air_v_op_type(nth(1, args), valtbl)).to_string();
            (((t0 == "i64") || (t0 == "val")) && ((t1 == "i64") || (t1 == "val")))
        }))) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let ra = xa_air_opt_kd_opnd(a0, loc_rng);
        let rb = xa_air_opt_kd_opnd(a1, loc_rng);
        let tv = xa_air_opt_kd_cmp_eval(opstr, ra, rb);
        let nf = (if tv.is_none() { fold_m } else { map_put(fold_m, dn, tv) });
        let nc = map_put(cmp_m, dn, vec![opstr, a0, a1]);
        vec![rng_m, loc_rng, nf, nc, vbits_m, div_m, mul_m, div_rw_m]
    } else if ((dty == "i64") &&
        ((opstr == "l.sdiv") || (opstr == "l.udiv")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64")) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let ra = xa_air_opt_kd_opnd(a0, loc_rng);
        let rb = xa_air_opt_kd_opnd(a1, loc_rng);
        if (pairp(ra) && pairp(rb) && (head(ra) >= 0) && (head(rb) >= 1)) {
            let qr = xa_air_opt_kd_mk(al_div(head(ra), tail(rb)), al_div(tail(ra), head(rb)));
            let u32_p = ((tail(ra) <= 4294967295) && (tail(rb) <= 4294967295));
            let nr0 = (if qr.is_none() { rng_m } else { map_put(rng_m, dn, qr) });
            let nr1 = (if qr.is_none() { loc_rng } else { map_put(loc_rng, dn, qr) });
            vec![
                nr0,
                nr1,
                fold_m,
                cmp_m,
                vbits_m,
                map_put(div_m, dn, vec![a0, a1, tail(rb)]),
                mul_m,
                map_put(div_rw_m, dn, xa_air_opt_kd_drw(opstr, u32_p, ra, rb, dn, valtbl))
            ]
        } else {
            st
        }
    } else if ((dty == "i64") &&
        ((opstr == "l.srem") || (opstr == "l.urem")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64")) {
        xa_air_opt_kd_rem_st(
            st,
            dn,
            opstr,
            xa_air_opt_kd_opnd(nth(0, args), loc_rng),
            xa_air_opt_kd_opnd(nth(1, args), loc_rng),
            valtbl
        )
    } else if ((dty == "i64") || (dty == "val")) {
        let rem_r = if ((opstr == "l.sub") && pairp(args) && pairp(tail(args))) {
            xa_air_opt_kd_rem_rng(nth(0, args), nth(1, args), mul_m, div_m)
        } else {
            None
        };
        let rv = (if (!rem_r.is_none()) { rem_r } else { (if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_air_opt_l_bin_op_p(opstr)))) { xa_air_opt_kd_binop(opstr, nth(0, args), nth(1, args), loc_rng) } else { (if ((opstr == "l.val.bits") || (opstr == "h.refine")) { xa_air_opt_kd_opnd(head(args), loc_rng) } else { (if (opstr == "l.fix.word") { {
            let r0 = xa_air_opt_kd_opnd(head(args), loc_rng);
            if r0.is_none() {
                None
            } else if al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) {
                r0
            } else if (head(r0) >= 0) {
                let lo = (head(r0) - 7);
                xa_air_opt_kd_mk((if (lo < 0) { 0 } else { lo }), tail(r0))
            } else {
                None
            }
        } } else { (if ((opstr == "h.const") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
            al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))) { {
            let w = (8 * xa_air_v_op_arg1(head(args)));
            cons(w, w)
        } } else { (if ((opstr == "l.zext") && pairp(args) && pairp(tail(args))) { {
            let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl));
            if (w > 0) {
                xa_air_opt_kd_mk(0, (xa_air_opt_kb_pow2(w) - 1))
            } else {
                None
            }
        } } else { (if ((opstr == "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) { {
            let cv = if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
                fold_m.get(xa_air_v_op_arg1(head(args)))
            } else {
                None
            };
            if al_eq(cv, sym("true")) {
                xa_air_opt_kd_opnd(nth(1, args), loc_rng)
            } else if al_eq(cv, sym("false")) {
                xa_air_opt_kd_opnd(nth(2, args), loc_rng)
            } else {
                xa_air_opt_kd_join(xa_air_opt_kd_opnd(nth(1, args), loc_rng), xa_air_opt_kd_opnd(nth(2, args), loc_rng))
            }
        } } else { None }) }) }) }) }) }) });
        let nvb = (if ((opstr == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { xa_air_opt_kd_add_alias(vbits_m, dn, xa_air_v_op_arg1(head(args))) } else { (if ((opstr == "l.fix.word") &&
            al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { xa_air_opt_kd_add_alias(vbits_m, xa_air_v_op_arg1(head(args)), dn) } else { vbits_m }) });
        let nmul = if ((opstr == "l.mul") &&
                pairp(args) &&
                pairp(tail(args)) &&
                ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                        div_m.contains_key(xa_air_v_op_arg1(nth(0, args)))) ||
                    (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                        div_m.contains_key(xa_air_v_op_arg1(nth(1, args)))))) {
            map_put(mul_m, dn, cons(nth(0, args), nth(1, args)))
        } else {
            mul_m
        };
        let nr0 = (if rv.is_none() { rng_m } else { map_put(rng_m, dn, rv) });
        let nr1 = (if rv.is_none() { loc_rng } else { map_put(loc_rng, dn, rv) });
        vec![nr0, nr1, fold_m, cmp_m, nvb, div_m, nmul, div_rw_m]
    } else {
        st
    }
}

/// Walk all instructions of one block.
// local
fn xa_air_opt_kd_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        xa_air_opt_kd_insts(insts, al_wrap((i + 1)), n, valtbl, xa_air_opt_kd_step_inst(al_vec_ref(insts, i), valtbl, st))
    }
}

/// Evaluate edge argument intervals under `loc-rng` (returns list of intervals, or `'top` if all nil).
// local
fn xa_air_opt_kd_arg_rngs(args: Val, loc_rng: Val, acc: Val, any: Val) -> Val {
    if args.is_none() {
        if al_truthy(&(any)) {
            reverse(acc)
        } else {
            sym("top")
        }
    } else {
        let r = xa_air_opt_kd_opnd(head(args), loc_rng);
        xa_air_opt_kd_arg_rngs(tail(args), loc_rng, cons(r, acc), (if al_truthy(&(any)) { any } else { (!r.is_none()) }))
    }
}

/// Record one outgoing edge `bref` from block at RPO rank `r` into `pend-m` (forward) or `bpend-m` (back),
/// and propagate single-predecessor branch refinements `srefs` into `ref-m`. Returns `(pend-m bpend-m ref-m)`.
// local
fn xa_air_opt_kd_record_edge(bref: Val, r: Val, rn: Val, blkidx: Val, pred_m: Val, back_m: Val, spec_m: Val, blocks: Val, loc_rng: Val, srefs: Val, pend_m: Val, bpend_m: Val, ref_m: Val) -> Val {
    let s = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
        blkidx.get(xa_air_v_op_arg1(bref))
    } else {
        None
    };
    if s.is_none() {
        vec![pend_m, bpend_m, ref_m]
    } else {
        let rs = xa_air_opt_rn_get(rn, s);
        let args = xa_air_v_op_arg2(bref);
        let evs = (if args.is_none() { None } else { xa_air_opt_kd_arg_rngs(args, loc_rng, None, None) });
        if (rs.is_none() || (rs <= r)) {
            vec![pend_m, map_put(bpend_m, s, cons(evs, bpend_m.get(s))), ref_m]
        } else {
            let sblk = al_vec_ref(blocks, s);
            let can_ref = (
                ((if pred_m.contains_key(s) { pred_m.get(s) } else { 0 }) == 1) &&
                (
                    (!back_m.contains_key(s)) &&
                    (
                        (!spec_m.contains_key(s)) &&
                        (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(sblk), "handler")))))
                    )
                )
            );
            let nref = (if (al_truthy(&(can_ref)) && (!srefs.is_none())) { map_put(ref_m, s, srefs) } else { ref_m });
            vec![map_put(pend_m, s, cons(evs, pend_m.get(s))), bpend_m, nref]
        }
    }
}

/// Compute `(t-refs . f-refs)` from branch condition `c` under `cmp-m`, `vbits-m`, and `loc-rng`.
/// Single orientation choice ensures `(v, k, nop)` never mixes operands when both sides have point ranges.
// local
fn xa_air_opt_kd_br_refs(c: Val, cmp_m: Val, vbits_m: Val, loc_rng: Val, cur_refs: Val) -> Val {
    let ce = (if al_eq(xa_air_v_op_tag(c), sym("var")) { cmp_m.get(xa_air_v_op_arg1(c)) } else { None });
    if ce.is_none() {
        cons(cur_refs, cur_refs)
    } else {
        let op = nth(0, ce);
        let a0 = nth(1, ce);
        let a1 = nth(2, ce);
        let r0 = xa_air_opt_kd_opnd(a0, loc_rng);
        let r1 = xa_air_opt_kd_opnd(a1, loc_rng);
        let c0 = (if (pairp(r0) && (head(r0) == tail(r0))) { head(r0) } else { None });
        let c1 = (if (pairp(r1) && (head(r1) == tail(r1))) { head(r1) } else { None });
        let orient = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) && (!c1.is_none())) { vec![xa_air_v_op_arg1(a0), c1, op] } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) && (!c0.is_none())) { vec![xa_air_v_op_arg1(a1), c0, xa_air_opt_kd_flip_cmp(op)] } else { None }) });
        if orient.is_none() {
            cons(cur_refs, cur_refs)
        } else {
            let v = nth(0, orient);
            let k = nth(1, orient);
            let nop = nth(2, orient);
            let bs = xa_air_opt_kd_cmp_bounds(nop, k);
            let tr = head(bs);
            let fr = tail(bs);
            let vb = vbits_m.get(v);
            let trs0 = (if tr.is_none() { cur_refs } else { cons(cons(v, tr), cur_refs) });
            let trs = if ((!tr.is_none()) && (!vb.is_none())) {
                xa_air_opt_kd_add_ref_aliases(vb, tr, trs0)
            } else {
                trs0
            };
            let frs0 = (if fr.is_none() { cur_refs } else { cons(cons(v, fr), cur_refs) });
            let frs = if ((!fr.is_none()) && (!vb.is_none())) {
                xa_air_opt_kd_add_ref_aliases(vb, fr, frs0)
            } else {
                frs0
            };
            cons(trs, frs)
        }
    }
}

/// Record all live outgoing edges of `term`.
// local
fn xa_air_opt_kd_edges_all(args: Val, r: Val, rn: Val, blkidx: Val, pred_m: Val, back_m: Val, spec_m: Val, blocks: Val, loc_rng: Val, cur_refs: Val, pend_m: Val, bpend_m: Val, ref_m: Val) -> Val {
    if args.is_none() {
        vec![pend_m, bpend_m, ref_m]
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { nth(2, a) } else { None }) });
        let er = if bref.is_none() {
            vec![pend_m, bpend_m, ref_m]
        } else {
            xa_air_opt_kd_record_edge(bref, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
        };
        xa_air_opt_kd_edges_all(tail(args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, nth(0, er), nth(1, er), nth(2, er))
    }
}

// local
fn xa_air_opt_kd_edges(term: Val, r: Val, rn: Val, blkidx: Val, pred_m: Val, back_m: Val, spec_m: Val, blocks: Val, loc_rng: Val, fold_m: Val, cmp_m: Val, vbits_m: Val, cur_refs: Val, pend_m: Val, bpend_m: Val, ref_m: Val) -> Val {
    if term.is_none() {
        vec![pend_m, bpend_m, ref_m]
    } else {
        let op = xa_air_term_op(term).to_string();
        let args = xa_air_term_args(term);
        if ((op == "br") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            let cv = if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
                fold_m.get(xa_air_v_op_arg1(head(args)))
            } else {
                None
            };
            if al_eq(cv, sym("true")) {
                xa_air_opt_kd_record_edge(nth(1, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
            } else if al_eq(cv, sym("false")) {
                xa_air_opt_kd_record_edge(nth(2, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
            } else {
                let brs = xa_air_opt_kd_br_refs(head(args), cmp_m, vbits_m, loc_rng, cur_refs);
                let tloc = xa_air_opt_kd_apply_refs(head(brs), loc_rng);
                let floc = xa_air_opt_kd_apply_refs(tail(brs), loc_rng);
                let e1 = xa_air_opt_kd_record_edge(nth(1, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, tloc, head(brs), pend_m, bpend_m, ref_m);
                xa_air_opt_kd_record_edge(nth(2, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, floc, tail(brs), nth(0, e1), nth(1, e1), nth(2, e1))
            }
        } else {
            xa_air_opt_kd_edges_all(args, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
        }
    }
}

/// Join incoming edge argument tuples `edges` into one list of intervals per block parameter.
// local
fn xa_air_opt_kd_join_col(edges: Val, acc: Val) -> Val {
    if edges.is_none() {
        acc
    } else if acc.is_none() {
        None
    } else {
        xa_air_opt_kd_join_col(tail(edges), xa_air_opt_kd_join(acc, head(head(edges))))
    }
}

// local
fn xa_air_opt_kd_join_edges(params: Val, edges: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let j = (if edges.is_none() { None } else { xa_air_opt_kd_join_col(tail(edges), head(head(edges))) });
        xa_air_opt_kd_join_edges(tail(params), (if edges.is_none() { None } else { xa_air_opt_kb_tails(edges, None) }), cons(j, acc))
    }
}

/// Bind a list of parameter intervals `pvals` into `rng-m`.
// local
fn xa_air_opt_kd_bind_params(params: Val, pvals: Val, rng_m: Val) -> Val {
    if (params.is_none() || pvals.is_none()) {
        rng_m
    } else {
        let v = head(pvals);
        xa_air_opt_kd_bind_params(tail(params), tail(pvals), (if v.is_none() { rng_m } else { map_put(rng_m, xa_air_v_param_name(head(params)), v) }))
    }
}

/// Single RPO walk for `xa-air-opt-kd-fn`; returns `(rng-m fold-m div-rw-m live-m seen-hdr-m bpend-m pend-m)`.
// local
fn xa_air_opt_kd_walk(rpo: Val, blocks: Val, blkidx: Val, rn: Val, valtbl: Val, pred_m: Val, back_m: Val, spec_m: Val, hdr_in_m: Val, st: Val, pend_m: Val, bpend_m: Val, ref_m: Val, live_m: Val, seen_hdr_m: Val) -> Val {
    if rpo.is_none() {
        vec![st[0], st[2], st[7], live_m, seen_hdr_m, bpend_m, pend_m]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let edges = pend_m.get(b);
        let seeded0 = ((b == 0) && hdr_in_m.contains_key(0));
        let special = if ((b == 0) && (!al_truthy(&(seeded0)))) {
            true
        } else {
            if spec_m.contains_key(b) {
                true
            } else {
                xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")
            }
        };
        let is_hdr = ((!al_truthy(&(special))) && back_m.contains_key(b));
        if ((!al_truthy(&(special))) &&
            (!al_truthy(&(seeded0))) &&
            edges.is_none() &&
            (!al_truthy(&(is_hdr)))) {
            xa_air_opt_kd_walk(tail(rpo), blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st, pend_m, bpend_m, ref_m, live_m, seen_hdr_m)
        } else {
            let params = xa_air_blk_params(blk);
            let pvals = (if params.is_none() { None } else { (if al_truthy(&(special)) { None } else { (if ((al_truthy(&(is_hdr)) || al_truthy(&(seeded0))) && hdr_in_m.contains_key(b)) { hdr_in_m.get(b) } else { (if (edges.is_none() || al_truthy(&(xa_air_opt_kb_any_top_p(edges)))) { None } else { xa_air_opt_kd_join_edges(params, edges, None) }) }) }) });
            let nseen = (if al_truthy(&(is_hdr)) { map_put(seen_hdr_m, b, pvals) } else { seen_hdr_m });
            let rng1 = xa_air_opt_kd_bind_params(params, pvals, st[0]);
            let cur_refs = ref_m.get(b);
            let loc1 = xa_air_opt_kd_apply_refs(cur_refs, rng1);
            let st0 = vec![rng1, loc1, st[2], st[3], st[4], st[5], st[6], st[7]];
            let insts = xa_air_blk_insts(blk);
            let st1 = xa_air_opt_kd_insts(insts, 0, insts.len(), valtbl, st0);
            let er = xa_air_opt_kd_edges(xa_air_blk_term(blk), xa_air_opt_rn_get(rn, b), rn, blkidx, pred_m, back_m, spec_m, blocks, st1[1], st1[2], st1[3], st1[4], cur_refs, pend_m, bpend_m, ref_m);
            xa_air_opt_kd_walk(tail(rpo), blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st1, nth(0, er), nth(1, er), nth(2, er), map_put(live_m, b, true), nseen)
        }
    }
}

/// Widen one header parameter from `old` to `joined` at pass `step` (1..3: exact join so multi-mode FSMs wake up,
/// 4..5: widen moving ends keeping >=0, 6+: top).
// local
fn xa_air_opt_kd_widen_one(old: Val, j: Val, step: i64) -> Val {
    if al_truthy(&(xa_air_opt_kd_le_p(j, old))) {
        old
    } else if (j.is_none() || (step >= 6)) {
        None
    } else if (old.is_none() || (step <= 3)) {
        j
    } else {
        let nlo = (if (head(j) >= head(old)) { head(old) } else { (if (head(j) >= 0) { 0 } else { xa_air_opt_kd_min64() }) });
        let nhi = (if (tail(j) <= tail(old)) { tail(old) } else { xa_air_opt_kd_max64() });
        xa_air_opt_kd_mk(nlo, nhi)
    }
}

/// Check whether all parameters of one header converged (`joined <= seed`), building widened tuple if not.
// local
fn xa_air_opt_kd_check_hdr_ps(params: Val, seed: Val, bvals: Val, step: i64, acc: Val, ok: Val) -> Val {
    if params.is_none() {
        cons(ok, reverse(acc))
    } else {
        let s0 = (if pairp(seed) { head(seed) } else { None });
        let j0 = (if pairp(bvals) { xa_air_opt_kd_join(s0, head(bvals)) } else { s0 });
        let ok1 = (if al_truthy(&(ok)) { xa_air_opt_kd_le_p(j0, s0) } else { None });
        let w = xa_air_opt_kd_widen_one(s0, j0, step);
        xa_air_opt_kd_check_hdr_ps(tail(params), (if pairp(seed) { tail(seed) } else { None }), (if pairp(bvals) { tail(bvals) } else { None }), step, cons(w, acc), ok1)
    }
}

/// Verify all loop headers in `hdrs` against ALL incoming edges (forward `pend-m`, back `bpend-m`, and
/// entry seed `entry-seed` when `h == 0`); returns `(all-ok . next-hdr-m)`.
// local
fn xa_air_opt_kd_check_hdrs(hdrs: Val, blocks: Val, seen_hdr_m: Val, bpend_m: Val, pend_m: Val, entry_seed: Val, step: i64, next_m: Val, ok: Val) -> Val {
    if hdrs.is_none() {
        cons(ok, next_m)
    } else {
        let h = head(hdrs);
        let blk = al_vec_ref(blocks, h);
        let params = xa_air_blk_params(blk);
        let fedges = pend_m.get(h);
        let bedges = bpend_m.get(h);
        let all0 = xa_append_fast(fedges, bedges);
        let all_edges = (if ((h == 0) && (!entry_seed.is_none())) { cons(entry_seed, all0) } else { all0 });
        if (params.is_none() || all_edges.is_none()) {
            xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, next_m, ok)
        } else if al_truthy(&(xa_air_opt_kb_any_top_p(all_edges))) {
            let seed = seen_hdr_m.get(h);
            let all_top = xa_air_opt_kd_all_nil_p(seed);
            let zeros = xa_air_opt_kd_nils(params, None);
            xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, map_put(next_m, h, zeros), (if al_truthy(&(ok)) { all_top } else { None }))
        } else {
            let seed = seen_hdr_m.get(h);
            let aj = xa_air_opt_kd_join_edges(params, all_edges, None);
            let cr = xa_air_opt_kd_check_hdr_ps(params, seed, aj, step, None, true);
            xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, map_put(next_m, h, tail(cr)), (if al_truthy(&(ok)) { head(cr) } else { None }))
        }
    }
}

// local
fn xa_air_opt_kd_all_nil_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!head(xs).is_none()) {
        None
    } else {
        xa_air_opt_kd_all_nil_p(tail(xs))
    }
}

// local
fn xa_air_opt_kd_nils(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_kd_nils(tail(xs), cons(None, acc))
    }
}

/// Bounded fixed-point driver (up to 9 walks; returns nil conservatively if any header does not reach a
/// verified post-fixed-point across all forward, back, and entry-seed edges).
// local
fn xa_air_opt_kd_fp(rpo: Val, blocks: Val, blkidx: Val, rn: Val, valtbl: Val, pred_m: Val, back_m: Val, spec_m: Val, entry_seed: Val, hdr_in_m: Val, step: i64) -> Val {
    let st0 = vec![
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    ];
    let wr = xa_air_opt_kd_walk(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st0, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    if (back_m.len() == 0) {
        wr
    } else {
        let init_m = (if entry_seed.is_none() { HashMap::new() } else { map_put(HashMap::new(), 0, entry_seed) });
        let cr = xa_air_opt_kd_check_hdrs(map_keys(back_m), blocks, nth(4, wr), nth(5, wr), nth(6, wr), entry_seed, step, init_m, true);
        if al_truthy(&(head(cr))) {
            wr
        } else if (step >= 9) {
            None
        } else {
            xa_air_opt_kd_fp(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, entry_seed, tail(cr), al_wrap((step + 1)))
        }
    }
}

/// Rewrite instructions of one live block from verified `xa-air-opt-kd-fp` output.
// local
fn xa_air_opt_kd_rw_insts(insts: Vec<Val>, i: i64, n: i64, rng_m: Val, fold_m: Val, div_rw_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let opstr = xa_air_inst_op(ins).to_string();
        let tv = (if dn.is_none() { None } else { fold_m.get(dn) });
        let drw = (if dn.is_none() { None } else { div_rw_m.get(dn) });
        let rv = (if dn.is_none() { None } else { rng_m.get(dn) });
        let nins = (if dn.is_none() { None } else { (if (!tv.is_none()) { xa_air_opt_l_b1_fold_inst(
            dsts,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins),
            al_eq(tv, sym("true"))
        ) } else { (if (!drw.is_none()) { xa_air_opt_kd_div_rw(ins, opstr, drw) } else { (if ((xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
            pairp(rv) &&
            (head(rv) == tail(rv)) &&
            al_truthy(&(xa_air_l_fixnum_fits(head(rv)))) &&
            (al_truthy(&(xa_air_opt_kb_int_op_p(opstr))) || (opstr == "l.val.bits")) &&
            (!(al_truthy(&(xa_air_opt_kb_const_form_p(ins, head(rv))))))) { xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), head(rv)], vec![sym("imm-i"), 0]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) } else { None }) }) }) });
        xa_air_opt_kd_rw_insts(insts, al_wrap((i + 1)), n, rng_m, fold_m, div_rw_m, if pairp(nins) {
            xa_append_fast(nins, acc)
        } else {
            cons((if nins.is_none() { ins } else { nins }), acc)
        }, (if al_truthy(&(chg)) { chg } else { (!nins.is_none()) }))
    }
}

// local
fn xa_air_opt_kd_rw_blks(rpo: Val, blocks: Val, live_m: Val, rng_m: Val, fold_m: Val, div_rw_m: Val, blks_m: Val, folded: Val) -> Val {
    if rpo.is_none() {
        cons(blks_m, folded)
    } else {
        let b = head(rpo);
        if (!live_m.contains_key(b)) {
            xa_air_opt_kd_rw_blks(tail(rpo), blocks, live_m, rng_m, fold_m, div_rw_m, blks_m, folded)
        } else {
            let blk = al_vec_ref(blocks, b);
            let insts = xa_air_blk_insts(blk);
            let ni = xa_air_opt_kd_rw_insts(insts, 0, insts.len(), rng_m, fold_m, div_rw_m, None, None);
            let term = xa_air_blk_term(blk);
            let nterm = xa_air_opt_cfold_term(term, fold_m);
            let tchg = (!(al_eq(nterm, term)));
            xa_air_opt_kd_rw_blks(tail(rpo), blocks, live_m, rng_m, fold_m, div_rw_m, if (ni.is_none() && (!al_truthy(&(tchg)))) {
                blks_m
            } else {
                map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    (if ni.is_none() { insts } else { ni }),
                    nterm,
                    xa_air_blk_attrs(blk)
                ))
            }, (if al_truthy(&(folded)) { folded } else { tchg }))
        }
    }
}

/// Public entry: range-aware division narrowing + floor-div sign-adjust folding + branch-refined constant folding.
/// Optional `entry-seed` (list of initial parameter intervals for verified non-escaping `mod-local` functions) seeds block 0.
pub fn xa_air_opt_kd_fn_seeded(fn_: Val, entry_seed: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb == 0) ||
        ((!(al_truthy(&(xa_air_opt_kd_has_div_blks(blocks, 0, nb))))) &&
            (entry_seed.is_none() || (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) || (nb > 128)))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let blkidx = xa_air_fn_blkidx(fn_);
        let has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb);
        let rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd);
        let rpo = head(rr);
        let rn = tail(rr);
        let back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, HashMap::new());
        let spec_m = xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, HashMap::new());
        let pred_m = xa_air_opt_kd_preds(rpo, blocks, blkidx, HashMap::new());
        let hdr0 = (if entry_seed.is_none() { HashMap::new() } else { map_put(HashMap::new(), 0, entry_seed) });
        let wr = xa_air_opt_kd_fp(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, entry_seed, hdr0, 1);
        if (wr.is_none() ||
            (entry_seed.is_none() && ((nth(1, wr)).len() == 0) && ((nth(2, wr)).len() == 0))) {
            fn_
        } else {
            let rw = xa_air_opt_kd_rw_blks(rpo, blocks, nth(3, wr), nth(0, wr), nth(1, wr), nth(2, wr), HashMap::new(), None);
            if (head(rw).len() == 0) {
                fn_
            } else if al_truthy(&(tail(rw))) {
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn_bi(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(rw), None), blkidx))
            } else {
                xa_air_opt_rebuild_fn_bi(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(rw), None), blkidx)
            }
        }
    }
}

pub fn xa_air_opt_kd_fn(fn_: Val) -> Val {
    xa_air_opt_kd_fn_seeded(fn_, None)
}

/// Match constant multipliers `2^k - 1` (`sub`), `2^k + 1` (`add`), or `(2^k - 1) * 8` (`sub8`) for `k in 2..16`.
pub fn xa_air_opt_l_mul_k_shape(c: Val) -> Val {
    if ((!numberp(c)) || f64p(c) || (c <= 2) || (c > 524280)) {
        None
    } else if al_truthy(&({
        let k = xa_air_opt_pow2_exp((c + 1));
        ((k >= 2) && (k <= 16))
    })) {
        vec![sym("sub"), xa_air_opt_pow2_exp((c + 1))]
    } else if al_truthy(&({
        let k = xa_air_opt_pow2_exp((c - 1));
        ((k >= 2) && (k <= 16))
    })) {
        vec![sym("add"), xa_air_opt_pow2_exp((c - 1))]
    } else if ((al_mod(c, 8) == 0) &&
        al_truthy(&({
            let k = xa_air_opt_pow2_exp((al_div(c, 8) + 1));
            ((k >= 2) && (k <= 16))
        }))) {
        vec![sym("sub8"), xa_air_opt_pow2_exp((al_div(c, 8) + 1))]
    } else {
        None
    }
}

/// Match `l.mul` by `2^k +/- 1` or tagged `(l.sar tag0_y 3) * (8 * C)`:
///   - `C = 2^k - 1`: returns `("l.sub" y k t)` (replaces sar+mul with `(y << k) - y`)
///   - general `C` fitting signed 32-bit (`|C| > 1`): returns `("l.mul" y C t)` (drops `asr 3` + shrinks imm64 -> imm32!)
///   - plain `2^k +/- 1`: returns `("l.sub"/"l.add" x k tag0-p)`.
pub fn xa_air_opt_l_match_mul_k(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val, tag0_m: Val) -> Val {
    if (!(opstr == "l.mul")) {
        None
    } else {
        let right_p = ((!cb.is_none()) && ca.is_none());
        let left_p = ((!ca.is_none()) && cb.is_none());
        let x_op = (if al_truthy(&(right_p)) { a0 } else { (if al_truthy(&(left_p)) { a1 } else { None }) });
        let c = (if al_truthy(&(right_p)) { tail(cb) } else { (if al_truthy(&(left_p)) { tail(ca) } else { 0 }) });
        let sh = (if x_op.is_none() { None } else { xa_air_opt_l_mul_k_shape(c) });
        if ((!sh.is_none()) && al_eq(head(sh), sym("sub8"))) {
            let dx = if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
                def_m.get(xa_air_v_op_arg1(x_op))
            } else {
                None
            };
            if (pairp(dx) &&
                al_eq(head(dx), sym("sar")) &&
                (nth(2, dx) == 3) &&
                al_truthy(&(xa_air_opt_l_op_tag0_p(nth(1, dx), tag0_m)))) {
                vec!["l.sub", nth(1, dx), nth(1, sh), true]
            } else {
                None
            }
        } else if (!sh.is_none()) {
            vec![
                (if al_eq(head(sh), sym("sub")) { "l.sub" } else { "l.add" }),
                x_op,
                nth(1, sh),
                xa_air_opt_l_op_tag0_p(x_op, tag0_m)
            ]
        } else if ((!x_op.is_none()) &&
            numberp(c) &&
            (!f64p(c)) &&
            (al_mod(c, 8) == 0) &&
            al_truthy(&({
                let q = al_div(c, 8);
                if (!(q == 0)) {
                    (if (!(q == 1)) { (if (!(q == -1)) { xa_air_opt_kb_imm32_p(q) } else { None }) } else { None })
                } else {
                    None
                }
            }))) {
            let dx = if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
                def_m.get(xa_air_v_op_arg1(x_op))
            } else {
                None
            };
            if (pairp(dx) &&
                al_eq(head(dx), sym("sar")) &&
                (nth(2, dx) == 3) &&
                al_truthy(&(xa_air_opt_l_op_tag0_p(nth(1, dx), tag0_m)))) {
                vec!["l.mul", nth(1, dx), al_div(c, 8), true]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Emit the strength-reduced `l.mul` rewrite matched by `xa-air-opt-l-match-mul-k` and resume `xa-air-opt-l-sr-insts`.
pub fn xa_air_opt_l_sr_mul_k(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, d0: Val, dsts: Val, facts: Val, isrc: Val, attrs: Val, mk: Val) -> Val {
    let nt0 = (if al_truthy(&(nth(3, mk))) { map_put(tag0_m, d0, true) } else { tag0_m });
    if (nth(0, mk) == "l.mul") {
        let nins = xa_air_mk_inst(dsts, "l.mul", vec![nth(1, mk), vec![sym("imm-i"), nth(2, mk)]], facts, isrc, attrs);
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    } else {
        let tr = xa_air_opt_fresh_var("_sr_mk_", tmp_id, valtbl);
        let tv = head(tr);
        let i1 = xa_air_mk_inst(
            vec![vec![tv, "i64"]],
            "l.shl",
            vec![nth(1, mk), vec![sym("imm-i"), nth(2, mk)]],
            None,
            isrc,
            None
        );
        let i2 = xa_air_mk_inst(dsts, nth(0, mk), vec![vec![sym("var"), tv], nth(1, mk)], facts, isrc, attrs);
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tail(tr),
            cons(i2, cons(i1, acc0)),
            true
        )
    }
}

/// Call-free natural-loop non-imm32 constant hoisting (`xa-air-opt-l-hoist-imm64-fn`):
/// Hoists up to 2 repeated or multi-insn non-imm32 `imm-i` constants (`> 32-bit`) out of call-free loops into the
/// loop preheader (never crossing a GC safepoint).
// local
fn xa_air_opt_lh_blk_safe_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i)))) {
        None
    } else {
        xa_air_opt_lh_blk_safe_p(insts, al_wrap((i + 1)), n)
    }
}

pub fn xa_air_opt_lh_loop_safe_p(bids: Val, bm: Val) -> Val {
    if bids.is_none() {
        true
    } else if al_truthy(&({
        let iv = bm.get(head(bids));
        (!(al_truthy(&(xa_air_opt_lh_blk_safe_p(iv, 0, iv.len())))))
    })) {
        None
    } else {
        xa_air_opt_lh_loop_safe_p(tail(bids), bm)
    }
}

/// Hoist non-imm32 constants from 64-bit multiplies and wrapping ALU (`l.add`/`l.sub`/`l.xor`): keeps
/// 1-insn AArch64 bitmask immediates (`and-bm`) and `tag0` bitmask proofs from `l.fix.word` untouched.
// local
fn xa_air_opt_lh_op_ok_p(op: Val) -> Val {
    (
        (op == "l.umulh") ||
        (
            (op == "l.mulh") ||
            ((op == "l.mul") || ((op == "l.add") || ((op == "l.sub") || (op == "l.xor"))))
        )
    )
}

// local
fn xa_air_opt_lh_count_insts(insts: Vec<Val>, i: i64, n: i64, cnt_m: Val, ks: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, ks)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_air_opt_lh_op_ok_p(op))) &&
            pairp(dsts) &&
            (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
            pairp(args) &&
            pairp(tail(args)) &&
            (!((op == "l.add") && (nth(1, args) == vec![sym("imm-i"), 0]))) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let c = xa_air_v_op_arg1(nth(1, args));
            if (numberp(c) && (!f64p(c)) && (!al_truthy(&(xa_air_opt_kb_imm32_p(c))))) {
                let w = (if ((op == "l.umulh") || (op == "l.mulh") || (op == "l.mul")) { 6 } else { 2 });
                let prev = (if cnt_m.contains_key(c) { cnt_m.get(c) } else { 0 });
                let nks = (if (prev == 0) { cons(c, ks) } else { ks });
                xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, map_put(cnt_m, c, al_wrap((prev + w))), nks)
            } else {
                xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, cnt_m, ks)
            }
        } else {
            xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, cnt_m, ks)
        }
    }
}

// local
fn xa_air_opt_lh_count_blks(bids: Val, bm: Val, cnt_m: Val, ks: Val) -> Val {
    if bids.is_none() {
        cons(cnt_m, ks)
    } else {
        let iv = bm.get(head(bids));
        let r = xa_air_opt_lh_count_insts(iv, 0, iv.len(), cnt_m, ks);
        xa_air_opt_lh_count_blks(tail(bids), bm, head(r), tail(r))
    }
}

// local
fn xa_air_opt_lh_pick_best(ks: Val, cnt_m: Val, taken: Val, best_k: Val, best_w: i64) -> Val {
    if ks.is_none() {
        best_k
    } else {
        let k = head(ks);
        let w = cnt_m.get(k);
        if ((!taken.contains_key(k)) && (w > best_w)) {
            xa_air_opt_lh_pick_best(tail(ks), cnt_m, taken, k, w)
        } else {
            xa_air_opt_lh_pick_best(tail(ks), cnt_m, taken, best_k, best_w)
        }
    }
}

// local
fn xa_air_opt_lh_pick_n(ks: Val, cnt_m: Val, valtbl: Val, rem: i64, id: i64, km: Val, ins_acc: Val) -> Val {
    if (rem <= 0) {
        vec![km, reverse(ins_acc), id]
    } else {
        let bk = xa_air_opt_lh_pick_best(ks, cnt_m, km, None, 1);
        if bk.is_none() {
            vec![km, reverse(ins_acc), id]
        } else {
            let fr = xa_air_opt_fresh_var("_lhk_", id, valtbl);
            let vn = head(fr);
            let mi = xa_air_mk_inst(
                vec![vec![vn, "i64"]],
                "l.add",
                vec![vec![sym("imm-i"), bk], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            xa_air_opt_lh_pick_n(ks, cnt_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), cons(mi, ins_acc))
        }
    }
}

// local
fn xa_air_opt_lh_rw_insts(insts: Vec<Val>, i: i64, n: i64, km: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let hit = if al_truthy(&(xa_air_opt_lh_op_ok_p(op))) {
            (
                pairp(dsts) &&
                (
                    (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                    (
                        pairp(args) &&
                        (
                            pairp(tail(args)) &&
                            (
                                (!((op == "l.add") && (nth(1, args) == vec![sym("imm-i"), 0]))) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                                    km.contains_key(xa_air_v_op_arg1(nth(1, args)))
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        if al_truthy(&(hit)) {
            let vn = km.get(xa_air_v_op_arg1(nth(1, args)));
            let nargs = cons(nth(0, args), cons(vec![sym("var"), vn], tail(tail(args))));
            let nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                nargs,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_opt_lh_rw_insts(insts, al_wrap((i + 1)), n, km, cons(nins, acc), true)
        } else {
            xa_air_opt_lh_rw_insts(insts, al_wrap((i + 1)), n, km, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_opt_lh_rw_blks(bids: Val, bm: Val, km: Val) -> Val {
    if bids.is_none() {
        bm
    } else {
        let b = head(bids);
        let iv = bm.get(b);
        let nv = xa_air_opt_lh_rw_insts(iv, 0, iv.len(), km, None, None);
        xa_air_opt_lh_rw_blks(tail(bids), (if nv.is_none() { bm } else { map_put(bm, b, nv) }), km)
    }
}

/// Zero-alloc pre-check: true when `insts` contains an `l.mul`/`l.mulh`/`l.umulh` with a non-imm32 `imm-i` operand.
// local
fn xa_air_opt_lh_insts_cand_p(insts: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        if (al_truthy(&(xa_air_opt_lh_op_ok_p(op))) &&
            al_truthy(&({
                let args = xa_air_inst_args(ins);
                if pairp(args) {
                    if pairp(tail(args)) {
                        if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) {
                            {
                                let c = xa_air_v_op_arg1(nth(1, args));
                                (numberp(c) && ((!f64p(c)) && (!al_truthy(&(xa_air_opt_kb_imm32_p(c))))))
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
            true
        } else {
            xa_air_opt_lh_insts_cand_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Zero-alloc pre-check across blocks `b..nb-1` before running RPO/dominator analysis for imm64 loop hoisting.
// local
fn xa_air_opt_lh_has_cand_p(blocks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_lh_insts_cand_p(is, 0, is.len())
    })) {
        true
    } else {
        xa_air_opt_lh_has_cand_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Hoist up to 2 non-imm32 constants from call-free natural loops into loop preheaders.
pub fn xa_air_opt_l_hoist_imm64_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb <= 1) ||
        blkidx.is_none() ||
        (!(al_truthy(&(xa_air_opt_lh_has_cand_p(blocks, 0, nb))))) ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
        if (hm.len() == 0) {
            fn_
        } else {
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let res = xa_air_opt_lh_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, None);
            if (!(al_truthy(&(nth(3, res))))) {
                fn_
            } else {
                let blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, nth(0, res), None);
                let blks2 = if (nth(1, res)).is_none() {
                    blks
                } else {
                    xa_air_opt_licm_entry_pre(blks, nth(1, res), blkidx, valtbl)
                };
                xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(blks2))
            }
        }
    }
}

// local
fn xa_air_opt_lh_loops(hdrs: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, blocks: Val, blkidx: Val, valtbl: Val, bm: Val, entry_ins: Val, id: i64, chg: Val) -> Val {
    if hdrs.is_none() {
        vec![bm, entry_ins, id, chg]
    } else {
        let h = head(hdrs);
        let li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
        let bids = nth(1, li);
        let pre = nth(2, li);
        if (pre.is_none() ||
            (numberp(pre) && hm.contains_key(pre)) ||
            (!(al_truthy(&(xa_air_opt_lh_loop_safe_p(bids, bm)))))) {
            xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, chg)
        } else {
            let cr = xa_air_opt_lh_count_blks(bids, bm, HashMap::new(), None);
            let pr = xa_air_opt_lh_pick_n(tail(cr), head(cr), valtbl, 4, id, HashMap::new(), None);
            let km = nth(0, pr);
            let pins = nth(1, pr);
            if pins.is_none() {
                xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, nth(2, pr), chg)
            } else {
                let bm1 = xa_air_opt_lh_rw_blks(bids, bm, km);
                if al_eq(pre, sym("entry")) {
                    xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), nth(2, pr), true)
                } else {
                    let pv = bm1.get(pre);
                    let npv = xa_air_opt_licm_vec_append(pv, 0, pv.len(), pins, None);
                    xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, nth(2, pr), true)
                }
            }
        }
    }
}

