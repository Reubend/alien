// [Alien pure view (rust) | 270 fns, 0 structs | 0 effectful]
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

/// True when the function carries the `loop-opt` attribute that enables this pass.
pub fn xa_air_opt_loop_enabled_p(fn_: Val) -> Val {
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt")
}

/// True when an operand is a block reference.
pub fn xa_air_opt_loop_ref_p(a: Val) -> Val {
    (pairp(a) && al_eq(head(a), sym("blk-ref")))
}

/// Integer value of an `imm-i` operand that is a 61-bit fixnum, or nil (a wider BigInt immediate, such as a 64-bit
/// magic multiplier of a divisibility test, is not a usable step or factor).
pub fn xa_air_opt_loop_imm(a: Val) -> Val {
    let v = (if (pairp(a) && al_eq(head(a), sym("imm-i")) && pairp(tail(a))) { nth(1, a) } else { None });
    if (numberp(v) && (!f64p(v)) && (v >= -1152921504606846976) && (v <= 1152921504606846975)) {
        v
    } else {
        None
    }
}

/// Instruction defining SSA value `vn` (validated against the blocks), or nil for parameters and unknown names.
pub fn xa_air_opt_loop_def(vn: Val, fx: Val) -> Val {
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    if site.is_none() {
        None
    } else {
        nth(1, site)
    }
}

/// Defining block id of SSA value `vn`, or nil.
pub fn xa_air_opt_loop_dblk(vn: Val, fx: Val) -> Val {
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    if site.is_none() {
        None
    } else {
        nth(0, site)
    }
}

/// Opcode string of the instruction defining operand `a`, or nil.
pub fn xa_air_opt_loop_def_op(a: Val, fx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), fx) } else { None });
    if ins.is_none() {
        None
    } else {
        xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    }
}

/// Operand list of the instruction defining operand `a`, or nil.
pub fn xa_air_opt_loop_def_args(a: Val, fx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), fx) } else { None });
    if ins.is_none() {
        None
    } else {
        xa_air_inst_args(ins)
    }
}

/// True when a fact list carries `(kind k)` for the kind string `k`.
pub fn xa_air_opt_loop_kind_p(facts: Val, k: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)).to_string() == "kind") &&
        pairp(tail(head(facts))) &&
        ((nth(1, head(facts))).to_string() == k)) {
        true
    } else {
        xa_air_opt_loop_kind_p(tail(facts), k)
    }
}

/// Index of the parameter named `vn` in a parameter list, or -1.
pub fn xa_air_opt_loop_param_idx(params: Val, vn: Val, k: i64) -> Val {
    if params.is_none() {
        -1
    } else if (nth(0, head(params)) == vn) {
        k
    } else {
        xa_air_opt_loop_param_idx(tail(params), vn, al_wrap((k + 1)))
    }
}

/// Fresh block name `base` + `sfx` + n not present in the block index or the `taken` map.
pub fn xa_air_opt_loop_fresh_blk(base: Val, sfx: Val, n: i64, blkidx: Val, taken: Val) -> Val {
    let cand = concat(base, concat(sfx, number_to_string(n)));
    if (blkidx.contains_key(cand) || taken.contains_key(cand)) {
        xa_air_opt_loop_fresh_blk(base, sfx, al_wrap((n + 1)), blkidx, taken)
    } else {
        cand
    }
}

/// Variable operands naming each parameter of a parameter list, in order.
pub fn xa_air_opt_loop_param_vars(params: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_param_vars(tail(params), cons(vec![sym("var"), nth(0, head(params))], acc))
    }
}

/// Number of code-emitting instructions (free re-tags and constants excluded) of the blocks `bids`.
pub fn xa_air_opt_loop_ninsts(bids: Val, blocks: Val, acc: i64) -> Val {
    if bids.is_none() {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, head(bids)));
        xa_air_opt_loop_ninsts(tail(bids), blocks, xa_air_opt_loop_ncost(insts, 0, insts.len(), acc))
    }
}

/// Adds the code-emitting instructions of insts[i..n) to a count.
pub fn xa_air_opt_loop_ncost(insts: Val, i: i64, n: i64, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_loop_ncost(insts, al_wrap((i + 1)), n, if al_truthy(&(xa_air_opt_licm_free_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))))) {
            acc
        } else {
            al_wrap((acc + 1))
        })
    }
}

/// Facts of a fact list without `len-of` entries (which would name values of another scope).
pub fn xa_air_opt_loop_local_facts(facts: Val, acc: Val) -> Val {
    if facts.is_none() {
        reverse(acc)
    } else if (pairp(head(facts)) && (head(head(facts)).to_string() == "len-of")) {
        xa_air_opt_loop_local_facts(tail(facts), acc)
    } else {
        xa_air_opt_loop_local_facts(tail(facts), cons(head(facts), acc))
    }
}

/// Block references of a terminator operand list (`blk-ref` operands and `sw-arm` targets), in order.
pub fn xa_air_opt_loop_refs(args: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let r = (if al_truthy(&(xa_air_opt_loop_ref_p(a))) { a } else { (if (pairp(a) && al_eq(head(a), sym("sw-arm"))) { nth(2, a) } else { None }) });
        xa_air_opt_loop_refs(tail(args), (if al_truthy(&(xa_air_opt_loop_ref_p(r))) { cons(r, acc) } else { acc }))
    }
}

/// Block references of a block's terminator.
pub fn xa_air_opt_loop_blk_refs(blk: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        None
    } else {
        xa_air_opt_loop_refs(xa_air_term_args(term), None)
    }
}

/// Block references among `refs` that target block `name`.
pub fn xa_air_opt_loop_refs_to(refs: Val, name: Val, acc: Val) -> Val {
    if refs.is_none() {
        reverse(acc)
    } else if (nth(1, head(refs)) == name) {
        xa_air_opt_loop_refs_to(tail(refs), name, cons(head(refs), acc))
    } else {
        xa_air_opt_loop_refs_to(tail(refs), name, acc)
    }
}

/// Edge arguments of the single edge from block `blk` to block `name`, or 'no when there is not exactly one.
pub fn xa_air_opt_loop_edge_args(blk: Val, name: Val) -> Val {
    let rs = xa_air_opt_loop_refs_to(xa_air_opt_loop_blk_refs(blk), name, None);
    if (pairp(rs) && tail(rs).is_none()) {
        nth(2, head(rs))
    } else {
        sym("no")
    }
}

/// Rewrites one block reference: its target renamed through `bmap`, and `extra` appended to its arguments when it
/// targets `ext-name`.
pub fn xa_air_opt_loop_rt_ref(r: Val, bmap: Val, ext_name: Val, extra: Val) -> Val {
    let args = (if (nth(1, r) == ext_name) { append(nth(2, r), extra) } else { nth(2, r) });
    vec![
        sym("blk-ref"),
        (if bmap.contains_key(nth(1, r)) { bmap.get(nth(1, r)) } else { nth(1, r) }),
        args
    ]
}

/// Rewrites the block references of a terminator operand list (see xa-air-opt-loop-rt-ref).
pub fn xa_air_opt_loop_rt_args(args: Val, bmap: Val, ext_name: Val, extra: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let na = (if al_truthy(&(xa_air_opt_loop_ref_p(a))) { xa_air_opt_loop_rt_ref(a, bmap, ext_name, extra) } else { (if (pairp(a) && al_eq(head(a), sym("sw-arm")) && al_truthy(&(xa_air_opt_loop_ref_p(nth(2, a))))) { vec![sym("sw-arm"), nth(1, a), xa_air_opt_loop_rt_ref(nth(2, a), bmap, ext_name, extra)] } else { a }) });
        xa_air_opt_loop_rt_args(tail(args), bmap, ext_name, extra, cons(na, acc))
    }
}

/// Terminator with its targets renamed through `bmap` and `extra` arguments appended on the edge to `ext-name`.
pub fn xa_air_opt_loop_rt_term(term: Val, bmap: Val, ext_name: Val, extra: Val) -> Val {
    if term.is_none() {
        term
    } else {
        xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_opt_loop_rt_args(xa_air_term_args(term), bmap, ext_name, extra, None),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
        )
    }
}

/// Block with a replaced instruction vector and terminator.
pub fn xa_air_opt_loop_with(blk: Val, insts: Val, term: Val) -> Val {
    xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        insts,
        term,
        xa_air_blk_attrs(blk)
    )
}

/// Block whose terminator is renamed through `bmap` (see xa-air-opt-loop-rt-term).
pub fn xa_air_opt_loop_retarget(blk: Val, bmap: Val, ext_name: Val, extra: Val) -> Val {
    xa_air_opt_loop_with(blk, xa_air_blk_insts(blk), xa_air_opt_loop_rt_term(xa_air_blk_term(blk), bmap, ext_name, extra))
}

/// `jump` terminator along block reference `r`.
pub fn xa_air_opt_loop_jump(r: Val) -> Val {
    xa_air_mk_term("jump", vec![r], None, None)
}

/// True when every successor of the blocks `bids` other than the header lies in the loop body.
pub fn xa_air_opt_loop_closed_p(bids: Val, h: Val, body: Val, blocks: Val, blkidx: Val) -> Val {
    if bids.is_none() {
        true
    } else if (head(bids) == h) {
        xa_air_opt_loop_closed_p(tail(bids), h, body, blocks, blkidx)
    } else if al_truthy(&(xa_air_opt_loop_refs_in_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), body, blkidx))) {
        xa_air_opt_loop_closed_p(tail(bids), h, body, blocks, blkidx)
    } else {
        None
    }
}

/// True when every block reference targets a body block.
pub fn xa_air_opt_loop_refs_in_p(refs: Val, body: Val, blkidx: Val) -> Val {
    if refs.is_none() {
        true
    } else if body.contains_key(blkidx.get(nth(1, head(refs)))) {
        xa_air_opt_loop_refs_in_p(tail(refs), body, blkidx)
    } else {
        None
    }
}

/// Function context #(blocks blkidx valtbl preds-m rpo idom hm rn), or nil when the function has no natural loop.
pub fn xa_air_opt_loop_fcx(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let pri = xa_air_opt_blks_pri(blocks, blkidx);
    let rpo = nth(1, pri);
    let idom = nth(2, pri);
    let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
    if (hm.len() == 0) {
        None
    } else {
        vec![
            blocks,
            blkidx,
            xa_air_fn_valtbl(fn_),
            nth(0, pri),
            rpo,
            idom,
            hm,
            xa_air_opt_build_rpo_num(rpo, 0, HashMap::new())
        ]
    }
}

/// True when a non-header block of `bids` is itself a loop header (the loop is not innermost).
pub fn xa_air_opt_loop_nested_p(bids: Val, h: Val, hm: Val) -> Val {
    if bids.is_none() {
        None
    } else if ((!(head(bids) == h)) && hm.contains_key(head(bids))) {
        true
    } else {
        xa_air_opt_loop_nested_p(tail(bids), h, hm)
    }
}

/// Canonical innermost loop of at most 24 body blocks (the strength-reduction, unrolling and vectorizer limit).
pub fn xa_air_opt_loop_rec(h: Val, fx: Val) -> Val {
    xa_air_opt_loop_rec_n(h, fx, 24)
}

/// Canonical innermost loop #(h body bids latch pre hname latch-args pre-args) of at most `lim` body blocks for header
/// `h`, or nil. `pre` is the unique outside predecessor, or 'entry for an entry-block header (which needs a preheader
/// before any rewrite).
pub fn xa_air_opt_loop_rec_n(h: Val, fx: Val, lim: i64) -> Val {
    let blocks = fx[0];
    let preds_m = fx[3];
    let latches = fx[6].get(h);
    let body = xa_air_opt_licm_body_wl(latches, map_put(HashMap::new(), h, true), preds_m, fx[7]);
    let bids = xa_air_opt_licm_body_order(fx[4], body, None);
    let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
    let hname = xa_air_blk_name(al_vec_ref(blocks, h));
    let pre = (if (h == 0) { (if outs.is_none() { sym("entry") } else { None }) } else { (if (pairp(outs) && tail(outs).is_none()) { head(outs) } else { None }) });
    let la = if (pairp(latches) && tail(latches).is_none()) {
        xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(latches)), hname)
    } else {
        sym("no")
    };
    let pa = (if numberp(pre) { xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname) } else { None });
    if (pre.is_none() ||
        al_eq(la, sym("no")) ||
        al_eq(pa, sym("no")) ||
        (xa_list_len(bids) > lim) ||
        al_truthy(&(xa_air_opt_loop_nested_p(bids, h, fx[6])))) {
        None
    } else {
        vec![h, body, bids, head(latches), pre, hname, la, pa]
    }
}

/// Incoming edge arguments for a parameter `u` of a non-header body block of `lp`, or nil.
pub fn xa_air_opt_loop_join_in_args(u: Val, lp: Val, fx: Val) -> Val {
    let site = if al_truthy(&(xa_air_opt_licm_var_p(u))) {
        xa_air_opt_licm_site(nth(1, u), fx[2], fx[0])
    } else {
        None
    };
    let m = (if (pairp(site) && (nth(1, site)).is_none()) { nth(0, site) } else { None });
    let mb = (if numberp(m) { al_vec_ref(fx[0], m) } else { None });
    let as_ = if (mb.is_none() || (m == lp[0]) || (!lp[1].contains_key(m))) {
        sym("no")
    } else {
        xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(mb), nth(1, u), 0), fx[3].get(m), fx[0], xa_air_blk_name(mb), None)
    };
    if (al_eq(as_, sym("no")) || as_.is_none()) {
        None
    } else {
        as_
    }
}

/// True when every operand of worklist `ws` equals `want`, directly or through non-header body joins of `lp`.
pub fn xa_air_opt_loop_inv_wl(ws: Val, want: Val, lp: Val, fx: Val, seen: Val, n: i64) -> Val {
    if ws.is_none() {
        true
    } else if (head(ws) == want) {
        xa_air_opt_loop_inv_wl(tail(ws), want, lp, fx, seen, n)
    } else if ((n > 16) || (!al_truthy(&(xa_air_opt_licm_var_p(head(ws)))))) {
        None
    } else if seen.contains_key(nth(1, head(ws))) {
        xa_air_opt_loop_inv_wl(tail(ws), want, lp, fx, seen, n)
    } else {
        let as_ = xa_air_opt_loop_join_in_args(head(ws), lp, fx);
        if as_.is_none() {
            None
        } else {
            xa_air_opt_loop_inv_wl(append(as_, tail(ws)), want, lp, fx, map_put(seen, nth(1, head(ws)), true), al_wrap((n + 1)))
        }
    }
}

/// True when header parameter `vn` (at index k) is passed back unchanged by the latch (directly or through
/// non-header body joins, as xa-air-opt-loop-fwd's merged latch).
pub fn xa_air_opt_loop_inv_param_p(vn: Val, lp: Val, fx: Val) -> Val {
    let k = xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), vn, 0);
    let la = (if (k < 0) { None } else { nth(k, lp[6]) });
    let want = vec![sym("var"), vn];
    if (k >= 0) {
        if (la == want) {
            true
        } else {
            xa_air_opt_loop_inv_wl(vec![la], want, lp, fx, HashMap::new(), 0)
        }
    } else {
        None
    }
}

/// Fresh materialization state over the `taken` name map.
pub fn xa_air_opt_loop_ms(taken: Val) -> Val {
    vec![None, taken, HashMap::new()]
}

/// Appends `(= (fresh dty) (op args...))` to the state: returns (operand . state).
pub fn xa_air_opt_loop_emit(ms: Val, base: Val, dty: Val, op: Val, args: Val, fx: Val) -> Val {
    let nn = xa_air_opt_licm_fresh(base, "_lv", 0, fx[2], ms[1]);
    cons(
        vec![sym("var"), nn],
        vec![
            cons(xa_air_mk_inst(vec![vec![nn, dty]], op, args, None, None, None), ms[0]),
            map_put(ms[1], nn, true),
            ms[2]
        ]
    )
}

/// Appends a two-destination instruction `(= (fresh1 dty1) (fresh2 dty2) (op args...))` to the state: returns
/// (list op1 op2 state).
pub fn xa_air_opt_loop_emit2(ms: Val, b1: Val, t1: Val, b2: Val, t2: Val, op: Val, args: Val, fx: Val) -> Val {
    let n1 = xa_air_opt_licm_fresh(b1, "_lv", 0, fx[2], ms[1]);
    let tk1 = map_put(ms[1], n1, true);
    let n2 = xa_air_opt_licm_fresh(b2, "_lv", 0, fx[2], tk1);
    vec![
        vec![sym("var"), n1],
        vec![sym("var"), n2],
        vec![
            cons(xa_air_mk_inst(vec![vec![n1, t1], vec![n2, t2]], op, args, None, None, None), ms[0]),
            map_put(tk1, n2, true),
            ms[2]
        ]
    ]
}

/// True when `(l.load (type i64) V (i off))` reads the immutable length word of a packed vector (off 3) or string
/// (off 6) whose kind V's facts prove.
pub fn xa_air_opt_loop_len_load_p(op: Val, args: Val, fx: Val) -> Val {
    if (op == "l.load") {
        if (xa_list_len(args) == 3) {
            if pairp(nth(0, args)) {
                if al_eq(head(nth(0, args)), sym("imm-type")) {
                    if ((nth(1, nth(0, args))).to_string() == "i64") {
                        if al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) {
                            {
                                let f = xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]);
                                let off = xa_air_opt_loop_imm(nth(2, args));
                                al_or(
                                    (if (off == 3) { xa_air_opt_licm_pvec_kind_p(f) } else { None }),
                                    || (if (off == 6) { xa_air_opt_loop_kind_p(f, "string") } else { None })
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
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a fact list carries `(len-of V)` where V is a proven packed vector or string that is loop invariant.
pub fn xa_air_opt_loop_len_fact_p(facts: Val, lp: Val, fx: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) && (head(head(facts)).to_string() == "len-of") && pairp(tail(head(facts)))) {
        let vn = nth(1, head(facts));
        let vf = xa_air_opt_licm_facts_of(vn, fx[2]);
        if ((al_truthy(&(xa_air_opt_licm_pvec_kind_p(vf))) ||
                al_truthy(&(xa_air_opt_loop_kind_p(vf, "string")))) &&
            al_truthy(&(xa_air_opt_loop_inv_p(vec![sym("var"), vn], lp, fx)))) {
            true
        } else {
            xa_air_opt_loop_len_fact_p(tail(facts), lp, fx)
        }
    } else {
        xa_air_opt_loop_len_fact_p(tail(facts), lp, fx)
    }
}

/// True when variable operand `n` of loop `lp` is the length word of a loop-invariant or length-stable
/// (xa-air-opt-loop-lenstable-p) packed vector or string (loaded or carrying a propagated `(len-of V)` fact), or that
/// word shifted left by 3 (the limit a raw tagged index is checked against).
pub fn xa_air_opt_loop_len_opnd_p(n: Val, lp: Val, fx: Val, d: i64) -> Val {
    let ni = xa_air_opt_loop_def(nth(1, n), fx);
    let nop = (if ni.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ni)) });
    let nargs = (if ni.is_none() { None } else { xa_air_inst_args(ni) });
    if al_truthy(&(xa_air_opt_loop_len_fact_p(xa_air_opt_licm_facts_of(nth(1, n), fx[2]), lp, fx))) {
        true
    } else if ni.is_none() {
        None
    } else if (al_truthy(&(xa_air_opt_loop_len_load_p(nop, nargs, fx))) ||
        al_truthy(&(xa_air_opt_loop_hoisted_len_p(nth(1, n), nop, nargs, lp, fx))) ||
        (!((xa_air_opt_loop_stable_len_hp(nop, nargs, lp, fx, xa_air_opt_loop_identity_am(lp, fx))).is_none()))) {
        true
    } else {
        if (d == 0) {
            if (xa_list_len(nargs) == 2) {
                if al_truthy(&(xa_air_opt_licm_var_p(nth(0, nargs)))) {
                    if al_truthy(&(if ((nop == "l.shl") && (xa_air_opt_loop_imm(nth(1, nargs)) == 3)) {
                            true
                        } else {
                            if (nop == "l.sub") {
                                {
                                    let k = xa_air_opt_loop_imm(nth(1, nargs));
                                    (numberp(k) && ((k >= 1) && (k <= 15)))
                                }
                            } else {
                                None
                            }
                        })) {
                        xa_air_opt_loop_len_opnd_p(nth(0, nargs), lp, fx, 1)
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
}

/// Materializes operand `a` at the loop entry: (operand . state), or nil when `a` varies in the loop.
pub fn xa_air_opt_loop_mat(a: Val, lp: Val, fx: Val, am: Val, ms: Val, d: i64) -> Val {
    if (!al_truthy(&(xa_air_opt_licm_var_p(a)))) {
        cons(a, ms)
    } else if (d > 6) {
        None
    } else if ms[2].contains_key(nth(1, a)) {
        cons(ms[2].get(nth(1, a)), ms)
    } else {
        xa_air_opt_loop_mat_var(nth(1, a), lp, fx, am, ms, d)
    }
}

/// Variable case of xa-air-opt-loop-mat: outside values stay, invariant header parameters map through `am`, and pure
/// or length-word instructions of the body are re-emitted over materialized operands.
pub fn xa_air_opt_loop_mat_var(vn: Val, lp: Val, fx: Val, am: Val, ms: Val, d: Val) -> Val {
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    if site.is_none() {
        None
    } else if (!(lp[1].contains_key(nth(0, site)))) {
        cons(vec![sym("var"), vn], ms)
    } else if (!((nth(1, site)).is_none())) {
        xa_air_opt_loop_mat_ins(nth(1, site), lp, fx, am, ms, d)
    } else if ((nth(0, site) == lp[0]) &&
        am.contains_key(vn) &&
        al_truthy(&(xa_air_opt_loop_inv_param_p(vn, lp, fx)))) {
        cons(am.get(vn), ms)
    } else {
        None
    }
}

/// True unless `(l.val.bits A)` reads a `val` not proven a non-pointer (by a fact or a dominating tag test) in a loop
/// with a safepoint (or an unknown or region op): the raw bits of a heap pointer taken at the loop entry go stale once
/// the loop moves the object, the rule LICM follows (xa-air-opt-licm-stable-p).
pub fn xa_air_opt_loop_bits_ok_p(op: Val, args: Val, lp: Val, fx: Val) -> Val {
    if (!(op == "l.val.bits")) {
        true
    } else {
        al_or(
            if pairp(args) {
                if al_truthy(&(xa_air_opt_licm_var_p(head(args)))) {
                    al_or(
                        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, head(args)), fx[2])),
                        || xa_air_opt_loop_imm_dom_p(nth(1, head(args)), lp, fx, lp[0], 0)
                    )
                } else {
                    None
                }
            } else {
                None
            },
            || {
                let blocks = fx[0];
                let sum_2 = xa_air_opt_licm_summary(
                    lp[2],
                    xa_air_opt_licm_bm_init(blocks, 0, blocks.len(), HashMap::new()),
                    blocks,
                    vec![None, None, None]
                );
                (!(al_truthy(&(nth(0, sum_2))) || al_truthy(&(nth(2, sum_2)))))
            }
        )
    }
}

/// True when a branch on a dominator of block `b` (at most 32 up) tests the low tag bits of the `val` named `an` against
/// 0 or 7 (an immediate, as the entry checks of an `i64` parameter do) and the loop header is reached only through its
/// true arm: the true block is the header entered from outside only from the branch, or a block other than the entry
/// (whose implicit function-entry edge no predecessor list shows) that the branch alone enters and that dominates the
/// header. A then never moves, so its raw bits are stable across safepoints.
pub fn xa_air_opt_loop_imm_dom_p(an: Val, lp: Val, fx: Val, b: i64, n: i64) -> Val {
    let d = xa_sb_get_val(b, fx[5]);
    let term = (if (numberp(d) && (!(d == b))) { xa_air_blk_term(al_vec_ref(fx[0], d)) } else { None });
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    let br = if (!term.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") {
            if (xa_list_len(args) == 3) {
                if al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) {
                    xa_air_opt_loop_ref_p(nth(2, args))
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
    let x = (if al_truthy(&(br)) { fx[1].get(nth(1, nth(1, args))) } else { None });
    let h = lp[0];
    if (numberp(x) &&
        (!(x == fx[1].get(nth(1, nth(2, args))))) &&
        al_truthy(&(xa_air_opt_loop_tag_test_p(nth(0, args), an, fx))) &&
        al_truthy(&(if (x == h) {
            (lp[4] == d)
        } else {
            if (!(x == 0)) {
                (if (fx[3].get(x) == vec![d]) { xa_air_v_dom_p(x, h, fx[5]) } else { None })
            } else {
                None
            }
        }))) {
        true
    } else if ((!numberp(d)) || (d == b) || (n >= 32)) {
        None
    } else {
        xa_air_opt_loop_imm_dom_p(an, lp, fx, d, al_wrap((n + 1)))
    }
}

/// True when operand `c` is `(l.eq (l.and (l.val.bits A) 7) k)` with k 0 or 7 and A the `val` named `an`.
pub fn xa_air_opt_loop_tag_test_p(c: Val, an: Val, fx: Val) -> Val {
    let ca = (if (xa_air_opt_loop_def_op(c, fx) == "l.eq") { xa_air_opt_loop_def_args(c, fx) } else { None });
    let k = xa_air_opt_loop_imm(nth(1, ca));
    let m = if (xa_air_opt_loop_def_op(nth(0, ca), fx) == "l.and") {
        xa_air_opt_loop_def_args(nth(0, ca), fx)
    } else {
        None
    };
    let w = (if (xa_air_opt_loop_imm(nth(1, m)) == 7) { nth(0, m) } else { None });
    let va = if (xa_air_opt_loop_def_op(w, fx) == "l.val.bits") {
        nth(0, xa_air_opt_loop_def_args(w, fx))
    } else {
        None
    };
    if ((k == 0) || (k == 7)) {
        (if al_truthy(&(xa_air_opt_licm_var_p(va))) { (nth(1, va) == an) } else { None })
    } else {
        None
    }
}

/// Instruction case of xa-air-opt-loop-mat (single non-`b1`, non-`ptr` result; total pure op or length word; raw
/// bits only of a proven non-pointer). The length word of a vector length-equal to a length-stable header parameter
/// reads that parameter's entry operand (xa-air-opt-loop-stable-len-hp). Equal re-emitted instructions are shared.
pub fn xa_air_opt_loop_mat_ins(ins: Val, lp: Val, fx: Val, am: Val, ms: Val, d: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let dsts = xa_air_inst_dsts(ins);
    let dty = (if (pairp(dsts) && tail(dsts).is_none()) { nth(1, head(dsts)) } else { None });
    let args = xa_air_inst_args(ins);
    if (!(stringp(dty) &&
        (!(dty == "b1")) &&
        (!(dty == "ptr")) &&
        al_truthy(&(xa_air_opt_loop_bits_ok_p(op, args, lp, fx))) &&
        (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) ||
            al_truthy(&(xa_air_opt_loop_len_load_p(op, args, fx))) ||
            (!((xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am)).is_none()))))) {
        None
    } else {
        let hp = xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am);
        let r = if hp.is_none() {
            xa_air_opt_loop_mat_args(args, lp, fx, am, ms, al_wrap((d + 1)), None)
        } else {
            cons(vec![nth(0, args), am.get(hp), nth(2, args)], ms)
        };
        if r.is_none() {
            None
        } else {
            let sig = concat("#", (vec![op, dty, head(r)]).to_string());
            let hit = tail(r)[2].get(sig);
            let e = if hit.is_none() {
                xa_air_opt_loop_emit(tail(r), nth(0, head(dsts)), dty, xa_air_inst_op(ins), head(r), fx)
            } else {
                cons(hit, tail(r))
            };
            let ms2 = tail(e);
            cons(
                head(e),
                vec![ms2[0], ms2[1], map_put(map_put(ms2[2], nth(0, head(dsts)), head(e)), sig, head(e))]
            )
        }
    }
}

/// Materializes an operand list: (operands . state), or nil when any operand varies.
pub fn xa_air_opt_loop_mat_args(args: Val, lp: Val, fx: Val, am: Val, ms: Val, d: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(reverse(acc), ms)
    } else {
        let r = xa_air_opt_loop_mat(head(args), lp, fx, am, ms, d);
        if r.is_none() {
            None
        } else {
            xa_air_opt_loop_mat_args(tail(args), lp, fx, am, tail(r), d, cons(head(r), acc))
        }
    }
}

/// True when operand `a` is loop invariant (a dry materialization succeeds).
pub fn xa_air_opt_loop_inv_p(a: Val, lp: Val, fx: Val) -> Val {
    (!((xa_air_opt_loop_mat(a, lp, fx, xa_air_opt_loop_identity_am(lp, fx), xa_air_opt_loop_ms(HashMap::new()), 0)).is_none()))
}

/// Parameter map sending each header parameter to itself (for invariance probes).
pub fn xa_air_opt_loop_identity_am(lp: Val, fx: Val) -> Val {
    xa_air_opt_loop_am_from(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), xa_air_opt_loop_param_vars(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), None), HashMap::new())
}

/// Map from each parameter name to the operand at the same position of `ops`.
pub fn xa_air_opt_loop_am_from(params: Val, ops: Val, m: Val) -> Val {
    if (params.is_none() || ops.is_none()) {
        m
    } else {
        xa_air_opt_loop_am_from(tail(params), tail(ops), map_put(m, nth(0, head(params)), head(ops)))
    }
}

/// Continue relation ("lt" "le" "gt" "ge" "ne") of a loop that stays on the true arm of a compare `op` (on its false arm
/// when `inv`), or nil.
pub fn xa_air_opt_loop_rel(op: Val, inv: Val) -> Val {
    if (op == "l.lt") {
        if al_truthy(&(inv)) {
            "ge"
        } else {
            "lt"
        }
    } else if (op == "l.le") {
        if al_truthy(&(inv)) {
            "gt"
        } else {
            "le"
        }
    } else if (op == "l.gt") {
        if al_truthy(&(inv)) {
            "le"
        } else {
            "gt"
        }
    } else if (op == "l.ge") {
        if al_truthy(&(inv)) {
            "lt"
        } else {
            "ge"
        }
    } else if (op == "l.ne") {
        if al_truthy(&(inv)) {
            None
        } else {
            "ne"
        }
    } else if (op == "l.eq") {
        if al_truthy(&(inv)) {
            "ne"
        } else {
            None
        }
    } else {
        None
    }
}

/// (Y . k) when operand `a` is `(l.add Y (i k))` (either order) with k in 1..2^20, else nil.
pub fn xa_air_opt_loop_goff(a: Val, fx: Val) -> Val {
    let args = if (xa_air_opt_loop_def_op(a, fx) == "l.add") {
        xa_air_opt_loop_def_args(a, fx)
    } else {
        None
    };
    let k0 = xa_air_opt_loop_imm(nth(1, args));
    let k1 = xa_air_opt_loop_imm(nth(0, args));
    let k = (if numberp(k0) { k0 } else { k1 });
    if ((xa_list_len(args) == 2) && numberp(k) && (k > 0) && (k <= 1048576)) {
        cons((if numberp(k0) { nth(0, args) } else { nth(1, args) }), k)
    } else {
        None
    }
}

/// (x l incl k eq) of continue relation `rel` over the compare operands (P Q): the loop runs while X + k < L (incl nil)
/// or X + k <= L (incl t), or while X != L (eq t), L invariant. Mode 0 accepts only the strict k = 0 forms.
pub fn xa_air_opt_loop_gform(rel: Val, ca: Val, lp: Val, fx: Val, gm: i64) -> Val {
    let pq = ((rel == "lt") || (rel == "le"));
    let ne = (rel == "ne");
    let qi = xa_air_opt_loop_inv_p(nth(1, ca), lp, fx);
    let a = if (al_truthy(&(pq)) || (al_truthy(&(ne)) && al_truthy(&(qi)))) {
        nth(0, ca)
    } else {
        nth(1, ca)
    };
    let l = if (al_truthy(&(pq)) || (al_truthy(&(ne)) && al_truthy(&(qi)))) {
        nth(1, ca)
    } else {
        nth(0, ca)
    };
    let incl = ((rel == "le") || (rel == "ge"));
    let ao = (if (al_truthy(&(ne)) || (gm == 0)) { None } else { xa_air_opt_loop_goff(a, fx) });
    if (((gm == 0) && (al_truthy(&(incl)) || al_truthy(&(ne)))) ||
        al_truthy(&(xa_air_opt_loop_inv_p(a, lp, fx)))) {
        None
    } else if (!(al_truthy(&(xa_air_opt_loop_inv_p(l, lp, fx))))) {
        None
    } else if ao.is_none() {
        vec![a, l, incl, 0, ne]
    } else {
        vec![head(ao), l, incl, tail(ao), None]
    }
}

/// Guard (cname x-opnd l-opnd t-ref e-ref inv-p gblk incl k eq) ending block `b` of loop `lp`: `br c A B` with c defined
/// in b, one arm T in the body entered only from b, the other E outside, and the loop continuing on T while X and L
/// satisfy the relation of xa-air-opt-loop-gform. inv-p marks continuing on the false arm: mode 0 accepts `l.lt X L`
/// or `l.gt L X`, or the inverted `l.ge X L` or `l.le L X` that `(if (>= i n) done ...)` lowers to; mode 1 adds
/// inclusive, offset (`(fx<= (fx+ i 4) n)`) and `l.eq`/`l.ne` guards. Else nil.
pub fn xa_air_opt_loop_guard_at(b: Val, lp: Val, fx: Val, gm: i64) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fx[0], b));
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!((!term.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
        (xa_list_len(args) == 3) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(0, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, args)))) &&
        (xa_air_opt_loop_dblk(nth(1, nth(0, args)), fx) == b))) {
        None
    } else {
        let a1 = fx[1].get(nth(1, nth(1, args)));
        let inv = (!lp[1].contains_key(a1));
        let ti = fx[1].get(nth(1, nth((if al_truthy(&(inv)) { 2 } else { 1 }), args)));
        let ei = fx[1].get(nth(1, nth((if al_truthy(&(inv)) { 1 } else { 2 }), args)));
        let tps = (if numberp(ti) { fx[3].get(ti) } else { None });
        let rel = xa_air_opt_loop_rel(xa_air_opt_loop_def_op(nth(0, args), fx), inv);
        let ca = xa_air_opt_loop_def_args(nth(0, args), fx);
        let f = if (stringp(rel) && (xa_list_len(ca) == 2)) {
            xa_air_opt_loop_gform(rel, ca, lp, fx, gm)
        } else {
            None
        };
        if ((!f.is_none()) &&
            numberp(ti) &&
            numberp(ei) &&
            lp[1].contains_key(ti) &&
            (!lp[1].contains_key(ei)) &&
            pairp(tps) &&
            tail(tps).is_none() &&
            (head(tps) == b)) {
            vec![
                nth(1, nth(0, args)),
                nth(0, f),
                nth(1, f),
                nth((if al_truthy(&(inv)) { 2 } else { 1 }), args),
                nth((if al_truthy(&(inv)) { 1 } else { 2 }), args),
                inv,
                b,
                nth(2, f),
                nth(3, f),
                nth(4, f)
            ]
        } else {
            None
        }
    }
}

/// Next block of the header's spine after body block `b` of loop `lp`: b ends in a branch with one arm outside the
/// body and the other entering a non-header block that b alone enters, which is returned; else nil.
pub fn xa_air_opt_loop_spine_next(b: Val, lp: Val, fx: Val) -> Val {
    let rs = xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b));
    let r1 = (if (xa_list_len(rs) == 2) { fx[1].get(nth(1, nth(0, rs))) } else { None });
    let r2 = (if (xa_list_len(rs) == 2) { fx[1].get(nth(1, nth(1, rs))) } else { None });
    let i1 = (numberp(r1) && lp[1].contains_key(r1));
    let i2 = (numberp(r2) && lp[1].contains_key(r2));
    let nx = (if (al_truthy(&(i1)) && (!al_truthy(&(i2)))) { r1 } else { (if (al_truthy(&(i2)) && (!al_truthy(&(i1)))) { r2 } else { None }) });
    let ps = (if numberp(nx) { fx[3].get(nx) } else { None });
    if (pairp(ps) && tail(ps).is_none() && (head(ps) == b) && (!(nx == lp[0]))) {
        nx
    } else {
        None
    }
}

/// Guard of loop `lp` at block `b` (xa-air-opt-loop-guard-at) or, in mode 2, at a block of the header's spine
/// (xa-air-opt-loop-spine-next, at most 4 deep), a deeper ordered guard beating the first `l.ne` one (`best`): the body
/// past the guard is entered only through its continuing arm, and earlier spine exits just leave the loop sooner.
pub fn xa_air_opt_loop_guard_sp(b: Val, lp: Val, fx: Val, gm: i64, n: i64, best: Val) -> Val {
    let g = xa_air_opt_loop_guard_at(b, lp, fx, (if (gm > 1) { 1 } else { gm }));
    let nx = (if ((gm < 2) || (n >= 4)) { None } else { xa_air_opt_loop_spine_next(b, lp, fx) });
    if (pairp(g) && (!(al_truthy(&(nth(9, g)))))) {
        g
    } else if nx.is_none() {
        if best.is_none() {
            g
        } else {
            best
        }
    } else {
        xa_air_opt_loop_guard_sp(nx, lp, fx, gm, al_wrap((n + 1)), (if best.is_none() { g } else { best }))
    }
}

/// True when operand `a` is the IV value X of parameter `p`: `(l.val.bits p)` for a tagged p, p itself otherwise.
pub fn xa_air_opt_loop_x_p(a: Val, p: Val, pval: Val, fx: Val) -> Val {
    if al_truthy(&(pval)) {
        (
            (xa_air_opt_loop_def_op(a, fx) == "l.val.bits") &&
            (head(xa_air_opt_loop_def_args(a, fx)) == vec![sym("var"), p])
        )
    } else {
        (a == vec![sym("var"), p])
    }
}

/// Step c of `(l.add X (i c))` or `(l.add (i c) X)` over the IV value of `p`, or nil (c > 0, below 2^20, a
/// multiple of 8 when p is tagged).
pub fn xa_air_opt_loop_add_step(op: Val, args: Val, p: Val, pval: Val, fx: Val) -> Val {
    let c0 = (if (xa_list_len(args) == 2) { xa_air_opt_loop_imm(nth(1, args)) } else { None });
    let c1 = (if (xa_list_len(args) == 2) { xa_air_opt_loop_imm(nth(0, args)) } else { None });
    let c = (if (numberp(c0) && al_truthy(&(xa_air_opt_loop_x_p(nth(0, args), p, pval, fx)))) { c0 } else { (if (numberp(c1) && al_truthy(&(xa_air_opt_loop_x_p(nth(1, args), p, pval, fx)))) { c1 } else { None }) });
    if (((op == "l.add") || (op == "l.add.ovf")) &&
        numberp(c) &&
        (c > 0) &&
        (c < 1048576) &&
        ((!al_truthy(&(pval))) || ((c & 7) == 0))) {
        c
    } else {
        None
    }
}

/// Step of a plain-add latch value `u` of the IV `p`: `(l.add X (i c))`, or `(l.fix.word w)` of one for tagged p.
pub fn xa_air_opt_loop_plain_step(u: Val, p: Val, pval: Val, fx: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_licm_var_p(u)))) {
        None
    } else if (!al_truthy(&(pval))) {
        if (xa_air_opt_loop_def_op(u, fx) == "l.add") {
            xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(u, fx), p, None, fx)
        } else {
            None
        }
    } else if (xa_air_opt_loop_def_op(u, fx) == "l.fix.word") {
        let w = head(xa_air_opt_loop_def_args(u, fx));
        if (xa_air_opt_loop_def_op(w, fx) == "l.add") {
            xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(w, fx), p, true, fx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Step `(c ovf-p slow-rs)` shared by every operand of worklist `ws` (walking non-header body joins of `lp`), each
/// operand a plain step (or, when `pval`, an overflow-merge step) with the same step `c`, or nil.
pub fn xa_air_opt_loop_join_iv(ws: Val, p: Val, pval: Val, lp: Val, fx: Val, c: Val, ovf: Val, rs: Val, seen: Val, n: i64) -> Val {
    if ws.is_none() {
        if numberp(c) {
            vec![c, ovf, rs]
        } else {
            None
        }
    } else if ((n > 16) || (!al_truthy(&(xa_air_opt_licm_var_p(head(ws)))))) {
        None
    } else {
        let a = head(ws);
        let c1 = xa_air_opt_loop_plain_step(a, p, pval, fx);
        let ov = if (numberp(c1) || (!al_truthy(&(pval)))) {
            None
        } else {
            xa_air_opt_loop_ovf_step(a, lp, p, fx)
        };
        if (numberp(c1) && (c.is_none() || (c == c1))) {
            xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, c1, ovf, rs, seen, n)
        } else if (pairp(ov) && (c.is_none() || (c == nth(0, ov)))) {
            xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, nth(0, ov), true, append(nth(1, ov), rs), seen, n)
        } else if seen.contains_key(nth(1, a)) {
            xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, c, ovf, rs, seen, n)
        } else {
            let nx = xa_air_opt_loop_join_in_args(a, lp, fx);
            if nx.is_none() {
                None
            } else {
                xa_air_opt_loop_join_iv(append(nx, tail(ws)), p, pval, lp, fx, c, ovf, rs, map_put(seen, nth(1, a), true), al_wrap((n + 1)))
            }
        }
    }
}

/// Classifies one incoming edge `q -> M` of an overflow-merge latch value: ('fast c flag) for `(l.fix.word w)` of a
/// `l.add.ovf` result, ('slow r flag) when q is reached only from the true arm of `br flag` in block r, else nil.
pub fn xa_air_opt_loop_ovf_edge(q: Val, mname: Val, j: Val, lp: Val, p: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, q), mname);
    let a = (if (al_eq(al, sym("no")) || (j >= xa_list_len(al))) { None } else { nth(j, al) });
    let w = if (xa_air_opt_loop_def_op(a, fx) == "l.fix.word") {
        head(xa_air_opt_loop_def_args(a, fx))
    } else {
        None
    };
    let wi = (if al_truthy(&(xa_air_opt_licm_var_p(w))) { xa_air_opt_loop_def(nth(1, w), fx) } else { None });
    let wds = (if wi.is_none() { None } else { xa_air_inst_dsts(wi) });
    let qps = fx[3].get(q);
    if ((!wi.is_none()) &&
        (xa_list_len(wds) == 2) &&
        (nth(0, head(wds)) == nth(1, w)) &&
        numberp(xa_air_opt_loop_add_step(xa_air_opt_licm_opstr(xa_air_inst_op(wi)), xa_air_inst_args(wi), p, true, fx)) &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(wi)) == "l.add.ovf")) {
        vec![
            sym("fast"),
            xa_air_opt_loop_add_step("l.add.ovf", xa_air_inst_args(wi), p, true, fx),
            nth(0, nth(1, wds))
        ]
    } else if (pairp(qps) && tail(qps).is_none() && lp[1].contains_key(head(qps)) && (!(head(qps) == lp[0]))) {
        xa_air_opt_loop_slow_edge(q, head(qps), blocks)
    } else {
        None
    }
}

/// ('slow r flag) when block r ends in `br flag Q X` whose true arm is block q and false arm another block.
pub fn xa_air_opt_loop_slow_edge(q: Val, r: Val, blocks: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(blocks, r));
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    let qn = xa_air_blk_name(al_vec_ref(blocks, q));
    if ((!term.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
        (xa_list_len(args) == 3) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(0, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, args)))) &&
        (nth(1, nth(1, args)) == qn) &&
        (!(nth(1, nth(2, args)) == qn))) {
        vec![sym("slow"), r, nth(1, nth(0, args))]
    } else {
        None
    }
}

/// Folds the edge classes of an overflow-merge latch value into (c flag slow-rs), or nil when inconsistent.
pub fn xa_air_opt_loop_ovf_fold(qs: Val, mname: Val, j: Val, lp: Val, p: Val, fx: Val, c: Val, flag: Val, rs: Val) -> Val {
    if qs.is_none() {
        if (numberp(c) && (!flag.is_none())) {
            vec![c, flag, rs]
        } else {
            None
        }
    } else {
        let e = if lp[1].contains_key(head(qs)) {
            xa_air_opt_loop_ovf_edge(head(qs), mname, j, lp, p, fx)
        } else {
            None
        };
        if e.is_none() {
            None
        } else if al_eq(nth(0, e), sym("fast")) {
            if ((c.is_none() || (c == nth(1, e))) && (flag.is_none() || (flag == nth(2, e)))) {
                xa_air_opt_loop_ovf_fold(tail(qs), mname, j, lp, p, fx, nth(1, e), nth(2, e), rs)
            } else {
                None
            }
        } else if (flag.is_none() || (flag == nth(2, e))) {
            xa_air_opt_loop_ovf_fold(tail(qs), mname, j, lp, p, fx, c, nth(2, e), cons(nth(1, e), rs))
        } else {
            None
        }
    }
}

/// Overflow-merge step (c slow-rs) of a tagged latch value `u` that is a body block parameter, or nil.
pub fn xa_air_opt_loop_ovf_step(u: Val, lp: Val, p: Val, fx: Val) -> Val {
    let site = if al_truthy(&(xa_air_opt_licm_var_p(u))) {
        xa_air_opt_licm_site(nth(1, u), fx[2], fx[0])
    } else {
        None
    };
    let m = (if (pairp(site) && (nth(1, site)).is_none()) { nth(0, site) } else { None });
    if (m.is_none() || (m == lp[0]) || (!lp[1].contains_key(m))) {
        None
    } else {
        let mblk = al_vec_ref(fx[0], m);
        let j = xa_air_opt_loop_param_idx(xa_air_blk_params(mblk), nth(1, u), 0);
        let r = xa_air_opt_loop_ovf_fold(fx[3].get(m), xa_air_blk_name(mblk), j, lp, p, fx, None, None, None);
        if r.is_none() {
            None
        } else {
            vec![nth(0, r), nth(2, r)]
        }
    }
}

/// Induction record #(pidx pname pval x l c t-ref e-ref form slow-rs cname inv-p gblk incl k eq) of a canonical loop with
/// a mode-0 header guard (xa-air-opt-loop-iv-x), or nil.
pub fn xa_air_opt_loop_iv(lp: Val, fx: Val) -> Val {
    xa_air_opt_loop_iv_x(lp, fx, 0)
}

/// Induction record of loop `lp` under guard mode `gm` (xa-air-opt-loop-guard-sp), or nil. A tagged IV must carry the
/// `fix` fact: its raw bits then never move under a GC, so every `(l.val.bits p)` agrees. inv-p marks an inverted
/// guard (exit on the true arm), gblk is the guard block; an `l.ne`/`l.eq` guard needs a power-of-two step.
pub fn xa_air_opt_loop_iv_x(lp: Val, fx: Val, gm: i64) -> Val {
    let g = xa_air_opt_loop_guard_sp(lp[0], lp, fx, gm, 0, None);
    let h = lp[0];
    let hps = xa_air_blk_params(al_vec_ref(fx[0], h));
    let x = (if g.is_none() { None } else { nth(1, g) });
    let xop = xa_air_opt_loop_def_op(x, fx);
    let pv = (if (!al_truthy(&(xa_air_opt_licm_var_p(x)))) { None } else { (if (xop == "l.val.bits") { head(xa_air_opt_loop_def_args(x, fx)) } else { x }) });
    let pn = (if al_truthy(&(xa_air_opt_licm_var_p(pv))) { nth(1, pv) } else { None });
    let k = (if pn.is_none() { -1 } else { xa_air_opt_loop_param_idx(hps, pn, 0) });
    let pty = (if (k < 0) { None } else { nth(1, nth(k, hps)) });
    let pval = (pty == "val");
    if ((k < 0) ||
        (!(al_truthy(&(pval)) || (pty == "i64"))) ||
        (al_truthy(&(pval)) &&
            (!((xop == "l.val.bits") && al_truthy(&(xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix"))))))) {
        None
    } else {
        let u = nth(k, lp[6]);
        let c1 = xa_air_opt_loop_plain_step(u, pn, pval, fx);
        let ov0 = if (numberp(c1) || (!al_truthy(&(pval)))) {
            None
        } else {
            xa_air_opt_loop_ovf_step(u, lp, pn, fx)
        };
        let jv = if (numberp(c1) || pairp(ov0) || (gm == 0)) {
            None
        } else {
            {
                let as_ = xa_air_opt_loop_join_in_args(u, lp, fx);
                if as_.is_none() {
                    None
                } else {
                    xa_air_opt_loop_join_iv(as_, pn, pval, lp, fx, None, None, None, HashMap::new(), 0)
                }
            }
        };
        let c = (if numberp(c1) { c1 } else { (if pairp(ov0) { nth(0, ov0) } else { (if pairp(jv) { nth(0, jv) } else { None }) }) });
        let ovp = (if pairp(ov0) { true } else { (if pairp(jv) { nth(1, jv) } else { None }) });
        let rs = (if pairp(ov0) { nth(1, ov0) } else { (if pairp(jv) { nth(2, jv) } else { None }) });
        if (al_truthy(&(nth(9, g))) && numberp(c) && (!((c & al_wrap((c - 1))) == 0))) {
            None
        } else if numberp(c) {
            vec![
                k,
                pn,
                pval,
                x,
                nth(2, g),
                c,
                nth(3, g),
                nth(4, g),
                (if al_truthy(&(ovp)) { sym("ovf") } else { sym("add") }),
                rs,
                nth(0, g),
                nth(5, g),
                nth(6, g),
                nth(7, g),
                nth(8, g),
                nth(9, g)
            ]
        } else {
            None
        }
    }
}

/// Adds fresh names for the parameters or instruction destinations `ds` to the value map: returns (vmap . taken).
pub fn xa_air_opt_loop_name_vals(ds: Val, fx: Val, vmap: Val, taken: Val) -> Val {
    if ds.is_none() {
        cons(vmap, taken)
    } else {
        let nn = xa_air_opt_licm_fresh(nth(0, head(ds)), "_lc", 0, fx[2], taken);
        xa_air_opt_loop_name_vals(tail(ds), fx, map_put(vmap, nth(0, head(ds)), vec![sym("var"), nn]), map_put(taken, nn, true))
    }
}

/// Adds fresh names for the destinations of insts[i..n) to the value map: returns (vmap . taken).
pub fn xa_air_opt_loop_name_insts(insts: Val, i: i64, n: i64, fx: Val, vmap: Val, taken: Val) -> Val {
    if (i >= n) {
        cons(vmap, taken)
    } else {
        let r = xa_air_opt_loop_name_vals(xa_air_inst_dsts(al_vec_ref(insts, i)), fx, vmap, taken);
        xa_air_opt_loop_name_insts(insts, al_wrap((i + 1)), n, fx, head(r), tail(r))
    }
}

/// Fresh block and value names for a clone of `blks` (block records): returns #(bmap vmap taken).
pub fn xa_air_opt_loop_name_blks(blks: Val, fx: Val, sfx: Val, bmap: Val, vmap: Val, taken: Val) -> Val {
    if blks.is_none() {
        vec![bmap, vmap, taken]
    } else {
        let blk = head(blks);
        let bn = xa_air_opt_loop_fresh_blk(xa_air_blk_name(blk), sfx, 0, fx[1], taken);
        let r1 = xa_air_opt_loop_name_vals(xa_air_blk_params(blk), fx, vmap, map_put(taken, bn, true));
        let insts = xa_air_blk_insts(blk);
        let r2 = xa_air_opt_loop_name_insts(insts, 0, insts.len(), fx, head(r1), tail(r1));
        xa_air_opt_loop_name_blks(tail(blks), fx, sfx, map_put(bmap, xa_air_blk_name(blk), bn), head(r2), tail(r2))
    }
}

/// Destinations or parameters renamed through the value map.
pub fn xa_air_opt_loop_ren_ds(ds: Val, vmap: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        xa_air_opt_loop_ren_ds(tail(ds), vmap, cons(
            (if vmap.contains_key(nth(0, d)) { cons(nth(1, vmap.get(nth(0, d))), tail(d)) } else { d }),
            acc
        ))
    }
}

/// Block parameters renamed through the value map, their `len-of` facts rewritten too.
pub fn xa_air_opt_loop_ren_params(ps: Val, vmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nn = (if vmap.contains_key(nth(0, p)) { nth(1, vmap.get(nth(0, p))) } else { nth(0, p) });
        xa_air_opt_loop_ren_params(tail(ps), vmap, cons(
            if pairp(tail(tail(p))) {
                vec![nn, nth(1, p), xa_air_opt_subst_facts(nth(2, p), vmap, None)]
            } else {
                cons(nn, tail(p))
            },
            acc
        ))
    }
}

/// Instructions of a cloned block: operands substituted and destinations renamed.
pub fn xa_air_opt_loop_ren_insts(insts: Val, i: i64, n: i64, vmap: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_opt_subst_inst(al_vec_ref(insts, i), vmap);
        xa_air_opt_loop_ren_insts(insts, al_wrap((i + 1)), n, vmap, cons(
            xa_air_mk_inst(
                xa_air_opt_loop_ren_ds(xa_air_inst_dsts(ins), vmap, None),
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Clone of one block under (bmap vmap): renamed parameters, instructions, edge arguments and in-loop targets.
pub fn xa_air_opt_loop_clone_blk(blk: Val, bmap: Val, vmap: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    xa_air_mk_blk(
        -1,
        bmap.get(xa_air_blk_name(blk)),
        xa_air_opt_loop_ren_params(xa_air_blk_params(blk), vmap, None),
        xa_air_opt_loop_ren_insts(insts, 0, insts.len(), vmap, None),
        xa_air_opt_loop_rt_term(xa_air_opt_subst_term(xa_air_blk_term(blk), vmap), bmap, None, None),
        xa_air_blk_attrs(blk)
    )
}

/// Clones the blocks `blks`: returns #(new-blocks bmap vmap taken), new blocks in the order of `blks`.
pub fn xa_air_opt_loop_clone(blks: Val, fx: Val, sfx: Val, taken: Val) -> Val {
    let nm = xa_air_opt_loop_name_blks(blks, fx, sfx, HashMap::new(), HashMap::new(), taken);
    vec![xa_air_opt_loop_clone_list(blks, nm[0], nm[1], None), nm[0], nm[1], nm[2]]
}

/// Tail-recursive list loop of xa-air-opt-loop-clone.
pub fn xa_air_opt_loop_clone_list(blks: Val, bmap: Val, vmap: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_clone_list(tail(blks), bmap, vmap, cons(xa_air_opt_loop_clone_blk(head(blks), bmap, vmap), acc))
    }
}

/// Current block records of `bids` from the working replacement map `rm` (falling back to the original blocks).
pub fn xa_air_opt_loop_cur_blks(bids: Val, rm: Val, blocks: Val, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_cur_blks(tail(bids), rm, blocks, cons(
            (if rm.contains_key(head(bids)) { rm.get(head(bids)) } else { al_vec_ref(blocks, head(bids)) }),
            acc
        ))
    }
}

/// Replaces, in a block list, the block named `name` by the block record `nblk`.
pub fn xa_air_opt_loop_replace_named(blks: Val, name: Val, nblk: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else if (xa_air_blk_name(head(blks)) == name) {
        xa_air_opt_loop_replace_named(tail(blks), name, nblk, cons(nblk, acc))
    } else {
        xa_air_opt_loop_replace_named(tail(blks), name, nblk, cons(head(blks), acc))
    }
}

/// Block named `name` in a block list, or nil.
pub fn xa_air_opt_loop_find_named(blks: Val, name: Val) -> Val {
    if blks.is_none() {
        None
    } else if (xa_air_blk_name(head(blks)) == name) {
        head(blks)
    } else {
        xa_air_opt_loop_find_named(tail(blks), name)
    }
}

/// Dispatch skeleton #(dname dparams am taken): fresh copies of the header parameters (facts kept) mapping each header
/// parameter name to its copy.
pub fn xa_air_opt_loop_disp(lp: Val, fx: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let dn = xa_air_opt_loop_fresh_blk(lp[5], "_lvd", 0, fx[1], taken);
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), map_put(taken, dn, true));
    let dps = xa_air_opt_loop_ren_params(hps, head(r), None);
    vec![
        dn,
        dps,
        xa_air_opt_loop_am_from(hps, xa_air_opt_loop_param_vars(dps, None), HashMap::new()),
        tail(r)
    ]
}

/// New function from the original blocks with replacements `rm` (id -> block) and appended blocks `extra`; the
/// preheader's edge to the header is redirected to the block named `dname`.
pub fn xa_air_opt_loop_assemble(fn_: Val, fx: Val, lp: Val, rm: Val, extra: Val, dname: Val) -> Val {
    let pre = lp[4];
    let pblk = (if rm.contains_key(pre) { rm.get(pre) } else { al_vec_ref(fx[0], pre) });
    let rm2 = map_put(rm, pre, xa_air_opt_loop_retarget(pblk, map_put(HashMap::new(), lp[5], dname), None, None));
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(fx[0], 0, fx[0].len(), rm2, extra, None))
    )
}

/// Tail-recursive block list builder of xa-air-opt-loop-assemble.
pub fn xa_air_opt_loop_blk_list(blocks: Val, i: i64, n: i64, rm: Val, extra: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_rev_prepend(acc, extra)
    } else {
        xa_air_opt_loop_blk_list(blocks, al_wrap((i + 1)), n, rm, extra, cons((if rm.contains_key(i) { rm.get(i) } else { al_vec_ref(blocks, i) }), acc))
    }
}

/// Dispatch block from a skeleton, the materialization state's instructions and a terminator.
pub fn xa_air_opt_loop_disp_blk(dk: Val, ms: Val, term: Val) -> Val {
    xa_air_mk_blk(-1, dk[0], dk[1], xa_air_list_to_vec(reverse(ms[0])), term, None)
}

/// Entry IV value B0 at the dispatch block: the raw bits of the entry operand of a tagged IV, the operand otherwise.
pub fn xa_air_opt_loop_b0(iv: Val, dk: Val, ms: Val, fx: Val) -> Val {
    let a0 = dk[2].get(iv[1]);
    if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", vec![a0], fx)
    } else {
        cons(a0, ms)
    }
}

/// Conjunction of `b1` operands as one `b1` value: zero-extended, and-ed (xa-air-opt-loop-fold), compared with 0.
/// Returns (operand . state).
pub fn xa_air_opt_loop_all(cs: Val, ms: Val, fx: Val) -> Val {
    if tail(cs).is_none() {
        cons(head(cs), ms)
    } else {
        let a = xa_air_opt_loop_fold("l.and", cs, ms, fx);
        xa_air_opt_loop_emit(tail(a), "lv_ok", "b1", "l.ne", vec![head(a), vec![sym("imm-i"), 0]], fx)
    }
}

/// Bitwise `op` (`l.and` or `l.or`) of the zero-extended `b1` operands `cs` (duplicates once) as one `i64` operand, each
/// extension and fold step placed right after the instruction of state `ms` that defines its operand (operands defined
/// outside `ms` fold first). Every flag of a dispatch then dies where it is made instead of all of them staying live,
/// and spilled, until one chain at the end; the value is the same (`and` / `or` are associative, commutative and
/// idempotent). Returns (operand . state).
pub fn xa_air_opt_loop_fold(op: Val, cs: Val, ms: Val, fx: Val) -> Val {
    let defs = xa_air_opt_loop_fold_defs(ms[0], HashMap::new());
    let s0 = xa_air_opt_loop_fold_outs(op, cs, defs, HashMap::new(), cons(None, vec![None, ms[1], ms[2]]), fx);
    xa_air_opt_loop_fold_walk(op, reverse(ms[0]), xa_air_opt_loop_fold_pend(cs, defs, HashMap::new()), head(s0), tail(s0), fx)
}

/// Map of every destination name of the instructions `insts`.
pub fn xa_air_opt_loop_fold_defs(insts: Val, m: Val) -> Val {
    if insts.is_none() {
        m
    } else {
        xa_air_opt_loop_fold_defs(tail(insts), xa_air_opt_loop_fold_ds(xa_air_inst_dsts(head(insts)), m))
    }
}

/// The map `m` with the names of destinations `ds` added.
pub fn xa_air_opt_loop_fold_ds(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_opt_loop_fold_ds(tail(ds), map_put(m, nth(0, head(ds)), true))
    }
}

/// Map of the variable operands of `cs` that `defs` defines (folded during the walk).
pub fn xa_air_opt_loop_fold_pend(cs: Val, defs: Val, m: Val) -> Val {
    if cs.is_none() {
        m
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(cs)))) && defs.contains_key(nth(1, head(cs)))) {
        xa_air_opt_loop_fold_pend(tail(cs), defs, map_put(m, nth(1, head(cs)), true))
    } else {
        xa_air_opt_loop_fold_pend(tail(cs), defs, m)
    }
}

/// Folds the operands of `cs` that `defs` does not define (each distinct one once, `seen` by text) into the pair
/// (acc . state), acc nil before the first. Returns the pair.
pub fn xa_air_opt_loop_fold_outs(op: Val, cs: Val, defs: Val, seen: Val, s: Val, fx: Val) -> Val {
    if cs.is_none() {
        s
    } else if (seen.contains_key(head(cs).to_string()) ||
        (al_truthy(&(xa_air_opt_licm_var_p(head(cs)))) && defs.contains_key(nth(1, head(cs))))) {
        xa_air_opt_loop_fold_outs(op, tail(cs), defs, seen, s, fx)
    } else {
        xa_air_opt_loop_fold_outs(op, tail(cs), defs, map_put(seen, head(cs).to_string(), true), xa_air_opt_loop_fold_one(op, head(cs), head(s), tail(s), fx), fx)
    }
}

/// Zero-extension of `c` folded into `acc` (nil: the extension itself becomes the accumulator). Returns (acc . state).
pub fn xa_air_opt_loop_fold_one(op: Val, c: Val, acc: Val, ms: Val, fx: Val) -> Val {
    let z = xa_air_opt_loop_emit(ms, "lv_z", "i64", "l.zext", vec![vec![sym("imm-type"), "i64"], c], fx);
    if acc.is_none() {
        z
    } else {
        xa_air_opt_loop_emit(tail(z), (if (op == "l.and") { "lv_a" } else { "lv_or" }), "i64", op, vec![acc, head(z)], fx)
    }
}

/// Forward walk of xa-air-opt-loop-fold over the instructions `insts` in order: each is re-emitted, then every pending
/// flag among its destinations is folded once. Returns (acc . state).
pub fn xa_air_opt_loop_fold_walk(op: Val, insts: Val, pend: Val, acc: Val, ms: Val, fx: Val) -> Val {
    if insts.is_none() {
        cons(acc, ms)
    } else {
        let r = xa_air_opt_loop_fold_dsts(op, xa_air_inst_dsts(head(insts)), pend, acc, vec![cons(head(insts), ms[0]), ms[1], ms[2]], fx);
        xa_air_opt_loop_fold_walk(op, tail(insts), r[0], r[1], r[2], fx)
    }
}

/// Folds the pending flags among destinations `ds` (removing them from `pend`): returns #(pend acc state).
pub fn xa_air_opt_loop_fold_dsts(op: Val, ds: Val, pend: Val, acc: Val, ms: Val, fx: Val) -> Val {
    if ds.is_none() {
        vec![pend, acc, ms]
    } else if pend.contains_key(nth(0, head(ds))) {
        let f = xa_air_opt_loop_fold_one(op, vec![sym("var"), nth(0, head(ds))], acc, ms, fx);
        xa_air_opt_loop_fold_dsts(op, tail(ds), map_del(pend, nth(0, head(ds))), head(f), tail(f), fx)
    } else {
        xa_air_opt_loop_fold_dsts(op, tail(ds), pend, acc, ms, fx)
    }
}

/// True when every latch block in `latches` passes `(var pname)` unchanged at parameter index `k` of header `hname`.
pub fn xa_air_opt_loop_all_latches_inv_p(latches: Val, hname: Val, pname: Val, k: i64, blocks: Val) -> Val {
    if latches.is_none() {
        true
    } else {
        let al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(latches)), hname);
        if ((!(al_eq(al, sym("no")))) && (k < xa_list_len(al)) && (nth(k, al) == vec![sym("var"), pname])) {
            xa_air_opt_loop_all_latches_inv_p(tail(latches), hname, pname, k, blocks)
        } else {
            None
        }
    }
}

/// Common variable name passed at parameter index `k` by all outside predecessors `outs` into `hname`, or nil.
pub fn xa_air_opt_loop_outs_same_var(outs: Val, hname: Val, k: i64, blocks: Val, cur: Val) -> Val {
    if outs.is_none() {
        cur
    } else {
        let al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(outs)), hname);
        let a = (if ((!(al_eq(al, sym("no")))) && (k < xa_list_len(al))) { nth(k, al) } else { None });
        if (al_truthy(&(xa_air_opt_licm_var_p(a))) && (cur.is_none() || (cur == nth(1, a)))) {
            xa_air_opt_loop_outs_same_var(tail(outs), hname, k, blocks, nth(1, a))
        } else {
            None
        }
    }
}

/// True when fact `f` is already present in `facts`.
pub fn xa_air_opt_loop_fact_mem_p(f: Val, facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (head(facts) == f) {
        true
    } else {
        xa_air_opt_loop_fact_mem_p(f, tail(facts))
    }
}

/// Merges propagatable facts (`fix`, `kind`, and dominating `len-of`) from `src-facts` into `dst-facts`.
pub fn xa_air_opt_loop_merge_facts(src_facts: Val, dst_facts: Val, pty: Val, h: Val, fx: Val, changed: Val) -> Val {
    if src_facts.is_none() {
        cons(dst_facts, changed)
    } else {
        let f = head(src_facts);
        let ok = (if al_truthy(&(xa_air_opt_loop_fact_mem_p(f, dst_facts))) { None } else { (if ((pty == "val") && (f.to_string() == "fix")) { true } else { (if ((pty == "val") && pairp(f) && (head(f).to_string() == "kind")) { true } else { (if ((pty == "i64") && pairp(f) && (head(f).to_string() == "len-of") && pairp(tail(f))) { {
            let vb = xa_air_opt_loop_dblk(nth(1, f), fx);
            (if numberp(vb) { xa_air_v_dom_p(vb, h, fx[5]) } else { None })
        } } else { None }) }) }) });
        xa_air_opt_loop_merge_facts(tail(src_facts), (if al_truthy(&(ok)) { cons(f, dst_facts) } else { dst_facts }), pty, h, fx, (if al_truthy(&(changed)) { changed } else { ok }))
    }
}

/// Propagates invariant facts into the parameters of one loop header `h`: returns (new-params extra-fm changed-p).
pub fn xa_air_opt_loop_prop_params(ps: Val, k: i64, h: Val, hname: Val, latches: Val, outs: Val, fx: Val, fm: Val, acc: Val, changed: Val) -> Val {
    if ps.is_none() {
        vec![reverse(acc), fm, changed]
    } else {
        let p = head(ps);
        let pn = nth(0, p);
        let pty = nth(1, p);
        let pfs = (if pairp(tail(tail(p))) { nth(2, p) } else { None });
        let src = if (((pty == "val") || (pty == "i64")) &&
                al_truthy(&(xa_air_opt_loop_all_latches_inv_p(latches, hname, pn, k, fx[0])))) {
            xa_air_opt_loop_outs_same_var(outs, hname, k, fx[0], None)
        } else {
            None
        };
        let sfs = (if src.is_none() { None } else { (if fm.contains_key(src) { fm.get(src) } else { xa_air_opt_licm_facts_of(src, fx[2]) }) });
        let mg = if sfs.is_none() {
            cons(pfs, None)
        } else {
            xa_air_opt_loop_merge_facts(sfs, pfs, pty, h, fx, None)
        };
        let np = (if al_truthy(&(tail(mg))) { vec![pn, pty, head(mg)] } else { p });
        let fm2 = (if al_truthy(&(tail(mg))) { map_put(fm, pn, head(mg)) } else { fm });
        xa_air_opt_loop_prop_params(tail(ps), al_wrap((k + 1)), h, hname, latches, outs, fx, fm2, cons(np, acc), (if al_truthy(&(changed)) { changed } else { tail(mg) }))
    }
}

/// Walks RPO headers (outer before inner) propagating invariant `kind`, `fix` and `len-of` facts across nested loops.
pub fn xa_air_opt_loop_prop_hdrs(rpo: Val, fx: Val, rm: Val, fm: Val, changed: Val) -> Val {
    if rpo.is_none() {
        cons(rm, changed)
    } else {
        let h = head(rpo);
        if (!fx[6].contains_key(h)) {
            xa_air_opt_loop_prop_hdrs(tail(rpo), fx, rm, fm, changed)
        } else {
            let blocks = fx[0];
            let latches = fx[6].get(h);
            let body = xa_air_opt_licm_body_wl(latches, map_put(HashMap::new(), h, true), fx[3], fx[7]);
            let outs = xa_air_opt_licm_outside_preds(fx[3].get(h), body, None);
            let hblk = al_vec_ref(blocks, h);
            let res = if outs.is_none() {
                None
            } else {
                xa_air_opt_loop_prop_params(xa_air_blk_params(hblk), 0, h, xa_air_blk_name(hblk), latches, outs, fx, fm, None, None)
            };
            if ((!res.is_none()) && al_truthy(&(nth(2, res)))) {
                let h2 = xa_air_mk_blk(
                    h,
                    xa_air_blk_name(hblk),
                    nth(0, res),
                    xa_air_blk_insts(hblk),
                    xa_air_blk_term(hblk),
                    xa_air_blk_attrs(hblk)
                );
                xa_air_opt_loop_prop_hdrs(tail(rpo), fx, map_put(rm, h, h2), nth(1, res), true)
            } else {
                xa_air_opt_loop_prop_hdrs(tail(rpo), fx, rm, (if res.is_none() { fm } else { nth(1, res) }), changed)
            }
        }
    }
}

/// Propagates invariant vector/string `kind`, `fix`, and dominating `len-of` facts across the nested loop headers of
/// `fn`, given its already built (non-nil) function context `fx`.
pub fn xa_air_opt_loop_prop_facts_fx(fn_: Val, fx: Val) -> Val {
    let r = xa_air_opt_loop_prop_hdrs(fx[4], fx, HashMap::new(), HashMap::new(), None);
    if (!al_truthy(&(tail(r)))) {
        fn_
    } else {
        xa_air_opt_opt_rebuild_or_noop(fn_, fx, head(r))
    }
}

/// Rebuilds `fn` from `fx` with replaced blocks `rm`.
pub fn xa_air_opt_opt_rebuild_or_noop(fn_: Val, fx: Val, rm: Val) -> Val {
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(fx[0], 0, fx[0].len(), rm, None, None))
    )
}

/// True when operand `a` is the untagged IV `u`: `(l.sar X 3)` for a tagged IV, `(var pn)` otherwise.
pub fn xa_air_opt_loop_u_p(a: Val, pn: Val, pval: Val, fx: Val) -> Val {
    if al_truthy(&(pval)) {
        if (xa_air_opt_loop_def_op(a, fx) == "l.sar") {
            if (nth(1, xa_air_opt_loop_def_args(a, fx)) == vec![sym("imm-i"), 3]) {
                xa_air_opt_loop_x_p(nth(0, xa_air_opt_loop_def_args(a, fx)), pn, true, fx)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        (a == vec![sym("var"), pn])
    }
}

/// True when operand `k` is a loop-invariant `i64` constant or variable.
pub fn xa_air_opt_loop_inv_i64_p(k: Val, lp: Val, fx: Val) -> Val {
    if numberp(xa_air_opt_loop_imm(k)) {
        true
    } else {
        if al_truthy(&(xa_air_opt_licm_var_p(k))) {
            if (xa_air_opt_licm_type_of(nth(1, k), fx[2]) == "i64") {
                xa_air_opt_loop_inv_p(k, lp, fx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Linear form (s S ts c), S dropped when s = 0, or nil past the small ranges the dispatch assumes (|s|, |k| <= 2^20,
/// |c| <= 2^32, at most 4 terms).
pub fn xa_air_opt_loop_lin_mk(s: i64, sv: Val, ts: Val, c: i64) -> Val {
    if ((s > 1048576) ||
        (s < -1048576) ||
        (c > 4294967296) ||
        (c < -4294967296) ||
        (xa_list_len(ts) > 4) ||
        (!al_truthy(&(xa_air_opt_loop_lin_small_p(ts))))) {
        None
    } else {
        vec![s, (if (s == 0) { None } else { sv }), ts, c]
    }
}

/// True when every term coefficient of `ts` lies in -2^20..2^20.
pub fn xa_air_opt_loop_lin_small_p(ts: Val) -> Val {
    if ts.is_none() {
        true
    } else if ((head(head(ts)) > 1048576) || (head(head(ts)) < -1048576)) {
        None
    } else {
        xa_air_opt_loop_lin_small_p(tail(ts))
    }
}

/// Term list `ts` with `(k . a)` added: k joins the coefficient of an equal operand (a zero sum drops the term).
pub fn xa_air_opt_loop_lin_t1(ts: Val, k: i64, a: Val, acc: Val) -> Val {
    if ts.is_none() {
        if (k == 0) {
            reverse(acc)
        } else {
            reverse(cons(cons(k, a), acc))
        }
    } else if (tail(head(ts)) == a) {
        xa_rev_prepend(
            acc,
            if (al_wrap((k + head(head(ts)))) == 0) {
                tail(ts)
            } else {
                cons(cons(al_wrap((k + head(head(ts)))), a), tail(ts))
            }
        )
    } else {
        xa_air_opt_loop_lin_t1(tail(ts), k, a, cons(head(ts), acc))
    }
}

/// Term list `ts` plus every term of `us` scaled by `k`.
pub fn xa_air_opt_loop_lin_ts(ts: Val, us: Val, k: i64) -> Val {
    if us.is_none() {
        ts
    } else {
        xa_air_opt_loop_lin_ts(xa_air_opt_loop_lin_t1(ts, al_wrap((k * head(head(us)))), tail(head(us)), None), tail(us), k)
    }
}

/// Linear form l1 + k*l2 (|k| at most 2^20), or nil when either is nil or both scale the base by different strides.
pub fn xa_air_opt_loop_lin_add(l1: Val, l2: Val, k: i64) -> Val {
    if (l1.is_none() ||
        l2.is_none() ||
        ((!(nth(0, l1) == 0)) && (!(nth(0, l2) == 0)) && (!(nth(1, l1) == nth(1, l2))))) {
        None
    } else {
        xa_air_opt_loop_lin_mk(al_wrap((nth(0, l1) + al_wrap((k * nth(0, l2))))), (if (nth(0, l1) == 0) { nth(1, l2) } else { nth(1, l1) }), xa_air_opt_loop_lin_ts(nth(2, l1), nth(2, l2), k), al_wrap((nth(3, l1) + al_wrap((k * nth(3, l2))))))
    }
}

/// Form (s y nil 0) when `l` is a pure multiple (s nil nil 0) of the base and `y` an invariant `i64` operand, else nil.
pub fn xa_air_opt_loop_lin_str(l: Val, y: Val, lp: Val, fx: Val) -> Val {
    if (pairp(l) &&
        (!(nth(0, l) == 0)) &&
        (nth(1, l)).is_none() &&
        (nth(2, l)).is_none() &&
        (nth(3, l) == 0) &&
        al_truthy(&(xa_air_opt_loop_inv_i64_p(y, lp, fx)))) {
        vec![nth(0, l), y, None, 0]
    } else {
        None
    }
}

/// Linear form (s S ts c) of `i64` operand `a` over IV base B (`b` 'u: untagged, 'x: raw tagged bits): s*B (times the
/// invariant stride S) + sum of k*t over the invariant terms (k . t) of ts + c, through sums, differences, shifts,
/// disjoint-bit `l.or`, and constant multiples, and a pure multiple of B times one invariant operand; else nil.
pub fn xa_air_opt_loop_lin(a: Val, b: Val, lp: Val, iv: Val, fx: Val, d: i64) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let args = xa_air_opt_loop_def_args(a, fx);
    let x = nth(0, args);
    let y = nth(1, args);
    let ky = xa_air_opt_loop_imm(y);
    let kx = xa_air_opt_loop_imm(x);
    let ka = xa_air_opt_loop_imm(a);
    if numberp(ka) {
        xa_air_opt_loop_lin_mk(0, None, None, ka)
    } else if al_truthy(&(if al_eq(b, sym("u")) {
        xa_air_opt_loop_u_p(a, iv[1], iv[2], fx)
    } else {
        xa_air_opt_loop_x_p(a, iv[1], true, fx)
    })) {
        vec![1, None, None, 0]
    } else if al_truthy(&(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
        vec![0, None, vec![cons(1, a)], 0]
    } else if ((d > 8) || (!(xa_list_len(args) == 2))) {
        None
    } else if ((op == "l.add") || (op == "l.sub")) {
        xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), (if (op == "l.add") { 1 } else { -1 }))
    } else if ((op == "l.or") && numberp(ky) && al_truthy(&(xa_air_opt_or_disjoint_p(x, ky, fx)))) {
        xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), xa_air_opt_loop_lin_mk(0, None, None, ky), 1)
    } else if ((op == "l.or") && numberp(kx) && al_truthy(&(xa_air_opt_or_disjoint_p(y, kx, fx)))) {
        xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), xa_air_opt_loop_lin_mk(0, None, None, kx), 1)
    } else if ((op == "l.shl") && numberp(ky) && (ky >= 0) && (ky <= 20)) {
        xa_air_opt_loop_lin_add(vec![0, None, None, 0], xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), al_wrap((1 << (ky & 63))))
    } else if (!(op == "l.mul")) {
        None
    } else if (numberp(ky) && (ky <= 1048576) && (ky >= -1048576)) {
        xa_air_opt_loop_lin_add(vec![0, None, None, 0], xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), ky)
    } else if (numberp(kx) && (kx <= 1048576) && (kx >= -1048576)) {
        xa_air_opt_loop_lin_add(vec![0, None, None, 0], xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), kx)
    } else {
        let s1 = xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), y, lp, fx);
        if s1.is_none() {
            xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), x, lp, fx)
        } else {
            s1
        }
    }
}

/// Linear form (xa-air-opt-loop-lin) of the subexpression `a` one level deeper.
pub fn xa_air_opt_loop_lin1(a: Val, b: Val, lp: Val, iv: Val, fx: Val, d: i64) -> Val {
    xa_air_opt_loop_lin(a, b, lp, iv, fx, al_wrap((d + 1)))
}

/// Index spec (l base sar) of bounds-check index `i`: its linear form (xa-air-opt-loop-lin) over the untagged IV
/// ('u), or for a tagged IV over its raw bits ('x), inside `(l.sar W 3)` (sar t) or raw (checked against the length
/// shifted left by 3); else nil.
pub fn xa_air_opt_loop_idx(i: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let l = xa_air_opt_loop_lin(i, sym("u"), lp, iv, fx, 0);
    let su = (if al_truthy(&(iv[2])) { xa_air_opt_loop_idx_sar_u(i, iv, fx) } else { None });
    let sa = xa_air_opt_loop_def_args(i, fx);
    if (!l.is_none()) {
        vec![l, sym("u"), None]
    } else if (!su.is_none()) {
        vec![su, sym("u"), None]
    } else if (!al_truthy(&(iv[2]))) {
        None
    } else if ((xa_air_opt_loop_def_op(i, fx) == "l.sar") && (nth(1, sa) == vec![sym("imm-i"), 3])) {
        let w = xa_air_opt_loop_lin(head(sa), sym("x"), lp, iv, fx, 0);
        if w.is_none() {
            None
        } else {
            vec![w, sym("x"), true]
        }
    } else {
        let w = xa_air_opt_loop_lin(i, sym("x"), lp, iv, fx, 0);
        if w.is_none() {
            None
        } else {
            vec![w, sym("x"), None]
        }
    }
}

/// Bounds check `(bid cname n-opnd spec)` of body block `b`: it ends in `br (l.ult I N) ...` defined in b, with I an
/// index of spec xa-air-opt-loop-idx (not a negative constant, which always wraps from the end) and N an invariant
/// length operand; else nil.
pub fn xa_air_opt_loop_check(b: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fx[0], b));
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    let c = if ((!term.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
            (xa_list_len(args) == 3) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, args))))) {
        nth(0, args)
    } else {
        None
    };
    let cop = if ((!c.is_none()) && (xa_air_opt_loop_dblk(nth(1, c), fx) == b)) {
        xa_air_opt_loop_def_op(c, fx)
    } else {
        ""
    };
    let ca = (if ((cop == "l.ult") || (cop == "l.ule")) { xa_air_opt_loop_def_args(c, fx) } else { None });
    let n = (if pairp(ca) { nth(1, ca) } else { None });
    let k0 = (if ((cop == "l.ule") && pairp(ca)) { xa_air_opt_loop_imm(nth(0, ca)) } else { None });
    let sp = (if (!pairp(ca)) { None } else { (if (cop == "l.ult") { xa_air_opt_loop_idx(nth(0, ca), lp, iv, fx) } else { (if (numberp(k0) && (k0 >= 1) && (k0 <= 15)) { vec![vec![0, None, None, al_wrap((k0 - 1))], sym("u"), None] } else { None }) }) });
    let n_ok = al_or(
        if al_truthy(&(xa_air_opt_licm_var_p(n))) {
            if al_truthy(&(xa_air_opt_loop_len_opnd_p(n, lp, fx, (if (cop == "l.ule") { 1 } else { 0 })))) {
                xa_air_opt_loop_inv_p(n, lp, fx)
            } else {
                None
            }
        } else {
            None
        },
        || if (cop == "l.ult") {
            {
                let kn = xa_air_opt_loop_imm(n);
                (numberp(kn) && (kn > 0))
            }
        } else {
            None
        }
    );
    if ((!sp.is_none()) &&
        al_truthy(&(n_ok)) &&
        ((!(nth(0, head(sp)) == 0)) || pairp(nth(2, head(sp))) || (nth(3, head(sp)) >= 0))) {
        vec![b, nth(1, c), n, sp]
    } else {
        None
    }
}

/// Bounds checks of the non-cold body blocks `bids` past the guard (dominated by its continuing arm, so the IV stays
/// below its limit there), at most 64. Cold negative-index wraparound blocks (e.g. `i + len <u len`) are skipped so
/// they never pollute the fast-path dispatch conjunction.
pub fn xa_air_opt_loop_checks(bids: Val, lp: Val, iv: Val, fx: Val, acc: Val) -> Val {
    if (bids.is_none() || (xa_list_len(acc) >= 64)) {
        reverse(acc)
    } else if ((head(bids) == lp[0]) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], head(bids))), "cold"))) ||
        (!(al_truthy(&(xa_air_v_dom_p(fx[1].get(nth(1, iv[6])), head(bids), fx[5])))))) {
        xa_air_opt_loop_checks(tail(bids), lp, iv, fx, acc)
    } else {
        let ck = xa_air_opt_loop_check(head(bids), lp, iv, fx);
        xa_air_opt_loop_checks(tail(bids), lp, iv, fx, (if ck.is_none() { acc } else { cons(ck, acc) }))
    }
}

/// Appends `(= (fresh dty) (op args...))` to the dispatch state #(good bad ms): returns (operand . state).
pub fn xa_air_opt_loop_semit(st: Val, base: Val, dty: Val, op: Val, args: Val, fx: Val) -> Val {
    let e = xa_air_opt_loop_emit(st[2], base, dty, op, args, fx);
    cons(head(e), vec![st[0], st[1], tail(e)])
}

/// Emits the test `(op a b)` into the dispatch state, its result joining the terms that must hold: returns the state.
pub fn xa_air_opt_loop_good(op: Val, a: Val, b: Val, st: Val, fx: Val) -> Val {
    let e = xa_air_opt_loop_semit(st, "lv_c", "b1", op, vec![a, b], fx);
    vec![cons(head(e), tail(e)[0]), tail(e)[1], tail(e)[2]]
}

/// Emits `(op a b)` with its signed-overflow flag (op `l.add.ovf`, `l.sub.ovf` or `l.mul.ovf`), the flag joining the
/// terms that must not hold: returns (result . state). Adding a zero constant emits nothing.
pub fn xa_air_opt_loop_ovf(op: Val, a: Val, b: Val, st: Val, fx: Val) -> Val {
    if ((op == "l.add.ovf") && (b == vec![sym("imm-i"), 0])) {
        cons(a, st)
    } else {
        let e = xa_air_opt_loop_emit2(st[2], "lv_r", "i64", "lv_o", "b1", op, vec![a, b], fx);
        cons(nth(0, e), vec![st[0], cons(nth(1, e), st[1]), nth(2, e)])
    }
}

/// Adds one term holding when no overflow flag of the state's `bad` list is set: returns the state (nil stays nil).
pub fn xa_air_opt_loop_nobad(st: Val, fx: Val) -> Val {
    if (st.is_none() || st[1].is_none()) {
        st
    } else {
        let o = xa_air_opt_loop_fold("l.or", st[1], st[2], fx);
        let e = xa_air_opt_loop_emit(tail(o), "lv_nov", "b1", "l.eq", vec![head(o), vec![sym("imm-i"), 0]], fx);
        vec![cons(head(e), st[0]), None, tail(e)]
    }
}

/// Effective exclusive IV limit L': L, else L - k (+ 1 when inclusive), wrapping for the short-trip test; with `ck` it
/// and L + c are redone overflow-checked, so `X + k` never wraps below L' + c. A constant L' is folded only inside the
/// fixnum range the compiler computes in. Returns (limit . state), or nil for a BigInt L or an out-of-range constant.
pub fn xa_air_opt_loop_leff(iv: Val, l: Val, st: Val, fx: Val, ck: Val) -> Val {
    let k = iv[14];
    let incl = iv[13];
    let lv = xa_air_opt_loop_imm(l);
    if ((k == 0) && (!al_truthy(&(incl)))) {
        cons(l, st)
    } else if numberp(lv) {
        if ((lv < al_wrap((-1152921504606846976 + k))) ||
            (al_truthy(&(incl)) && (k == 0) && (lv == 1152921504606846975))) {
            None
        } else {
            cons(
                vec![sym("imm-i"), al_wrap((al_wrap((lv - k)) + (if al_truthy(&(incl)) { 1 } else { 0 })))],
                st
            )
        }
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(l)))) {
        None
    } else {
        let lk = if (k == 0) {
            cons(l, st)
        } else {
            xa_air_opt_loop_op2(ck, "l.sub", l, vec![sym("imm-i"), k], st, fx)
        };
        let li = if al_truthy(&(incl)) {
            xa_air_opt_loop_op2(ck, "l.add", head(lk), vec![sym("imm-i"), 1], tail(lk), fx)
        } else {
            lk
        };
        if al_truthy(&(ck)) {
            cons(head(li), tail(xa_air_opt_loop_ovf("l.add.ovf", l, vec![sym("imm-i"), iv[5]], tail(li), fx)))
        } else {
            li
        }
    }
}

/// `(op a b)` into the dispatch state: overflow-checked (xa-air-opt-loop-ovf) when `ck`, else wrapping.
pub fn xa_air_opt_loop_op2(ck: Val, op: Val, a: Val, b: Val, st: Val, fx: Val) -> Val {
    if al_truthy(&(ck)) {
        xa_air_opt_loop_ovf(concat(op, ".ovf"), a, b, st, fx)
    } else {
        xa_air_opt_loop_semit(st, "lv_le", "i64", op, vec![a, b], fx)
    }
}

/// Materialized terms ((k . operand) ...) of the term list `ts` at the dispatch: (terms . state), or nil.
pub fn xa_air_opt_loop_mat_ts(ts: Val, lp: Val, fx: Val, am: Val, ms: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(reverse(acc), ms)
    } else {
        let r = xa_air_opt_loop_mat(tail(head(ts)), lp, fx, am, ms, 0);
        if r.is_none() {
            None
        } else {
            xa_air_opt_loop_mat_ts(tail(ts), lp, fx, am, tail(r), cons(cons(head(head(ts)), head(r)), acc))
        }
    }
}

/// Group list `gs` of (key cmin cmax) with the constant `c` joined to the group of `key` (a new one when absent).
pub fn xa_air_opt_loop_gput(gs: Val, key: Val, c: i64, acc: Val) -> Val {
    if gs.is_none() {
        reverse(cons(vec![key, c, c], acc))
    } else if (head(head(gs)) == key) {
        let g = head(gs);
        xa_rev_prepend(
            acc,
            cons(
                vec![
                    key,
                    (if (c < nth(1, g)) { c } else { nth(1, g) }),
                    (if (c > nth(2, g)) { c } else { nth(2, g) })
                ],
                tail(gs)
            )
        )
    } else {
        xa_air_opt_loop_gput(tail(gs), key, c, cons(head(gs), acc))
    }
}

/// Dispatch groups (key cmin cmax) of the checks `cks`: checks of one length N whose indices differ only in c share
/// the key (N base sar s S terms) of materialized operands. Returns (groups . ms), or nil.
pub fn xa_air_opt_loop_groups(cks: Val, lp: Val, fx: Val, am: Val, ms: Val, acc: Val) -> Val {
    if cks.is_none() {
        cons(acc, ms)
    } else {
        let sp = nth(3, head(cks));
        let l = nth(0, sp);
        let rn = xa_air_opt_loop_mat(nth(2, head(cks)), lp, fx, am, ms, 0);
        let rs = if (rn.is_none() || (nth(1, l)).is_none()) {
            rn
        } else {
            xa_air_opt_loop_mat(nth(1, l), lp, fx, am, tail(rn), 0)
        };
        let rt = if rs.is_none() {
            None
        } else {
            xa_air_opt_loop_mat_ts(nth(2, l), lp, fx, am, tail(rs), None)
        };
        if rt.is_none() {
            None
        } else {
            xa_air_opt_loop_groups(tail(cks), lp, fx, am, tail(rt), xa_air_opt_loop_gput(acc, vec![
                head(rn),
                nth(1, sp),
                nth(2, sp),
                nth(0, l),
                (if (nth(1, l)).is_none() { None } else { head(rs) }),
                head(rt)
            ], nth(3, l), None))
        }
    }
}

/// Sum of the materialized terms `ts` ((k . operand) ...) added to operand `acc` (nil when none yet), overflow-checked:
/// returns (operand-or-nil . state).
pub fn xa_air_opt_loop_tsum(ts: Val, acc: Val, st: Val, fx: Val) -> Val {
    if ts.is_none() {
        cons(acc, st)
    } else {
        let p = if (head(head(ts)) == 1) {
            cons(tail(head(ts)), st)
        } else {
            xa_air_opt_loop_ovf("l.mul.ovf", tail(head(ts)), vec![sym("imm-i"), head(head(ts))], st, fx)
        };
        let s = (if acc.is_none() { p } else { xa_air_opt_loop_ovf("l.add.ovf", acc, head(p), tail(p), fx) });
        xa_air_opt_loop_tsum(tail(ts), head(s), tail(s), fx)
    }
}

/// Group endpoint s*W + T + c (W the IV endpoint already times the stride, T the term sum or nil), shifted right by 3
/// under `sar`, overflow-checked: returns (operand . state), an immediate when s = 0 and T is nil.
pub fn xa_air_opt_loop_gend(w: Val, s: i64, tt: Val, c: i64, sar: Val, st: Val, fx: Val) -> Val {
    let p = if ((s == 0) || (s == 1)) {
        cons((if (s == 0) { None } else { w }), st)
    } else {
        xa_air_opt_loop_ovf("l.mul.ovf", w, vec![sym("imm-i"), s], st, fx)
    };
    let q = if (head(p).is_none() || tt.is_none()) {
        cons((if head(p).is_none() { tt } else { head(p) }), tail(p))
    } else {
        xa_air_opt_loop_ovf("l.add.ovf", head(p), tt, tail(p), fx)
    };
    let e = if head(q).is_none() {
        cons(
            vec![
                sym("imm-i"),
                (if (!al_truthy(&(sar))) { c } else { (if (c < 0) { -1 } else { al_wrap(al_div(c, 8)) }) })
            ],
            tail(q)
        )
    } else {
        xa_air_opt_loop_ovf("l.add.ovf", head(q), vec![sym("imm-i"), c], tail(q), fx)
    };
    if (al_truthy(&(sar)) && (!head(q).is_none())) {
        xa_air_opt_loop_semit(tail(e), "lv_ix", "i64", "l.sar", vec![head(e), vec![sym("imm-i"), 3]], fx)
    } else {
        e
    }
}

/// Dispatch terms of group `g` over the IV endpoints `ep` #(b0 xhi ulo uhi): S >= 0 for a stride S, lo = s*Wlo + T +
/// cmin >= 0 and hi = s*Whi + T + cmax < N (W the endpoints times S, swapped for s < 0; shifted right by 3 under sar),
/// exactly the conjunction of its checks. Returns the state, or nil for a negative constant endpoint.
pub fn xa_air_opt_loop_gcond(g: Val, ep: Val, st: Val, fx: Val) -> Val {
    let key = nth(0, g);
    let s = nth(3, key);
    let sv = nth(4, key);
    let bx = al_eq(nth(1, key), sym("x"));
    let st1 = if sv.is_none() {
        st
    } else {
        xa_air_opt_loop_good("l.ge", sv, vec![sym("imm-i"), 0], st, fx)
    };
    let w0 = if sv.is_none() {
        cons(al_vec_ref(ep, (if al_truthy(&(bx)) { 0 } else { 2 })), st1)
    } else {
        xa_air_opt_loop_ovf("l.mul.ovf", al_vec_ref(ep, (if al_truthy(&(bx)) { 0 } else { 2 })), sv, st1, fx)
    };
    let w1 = if sv.is_none() {
        cons(al_vec_ref(ep, (if al_truthy(&(bx)) { 1 } else { 3 })), tail(w0))
    } else {
        xa_air_opt_loop_ovf("l.mul.ovf", al_vec_ref(ep, (if al_truthy(&(bx)) { 1 } else { 3 })), sv, tail(w0), fx)
    };
    let tt = xa_air_opt_loop_tsum(nth(5, key), None, tail(w1), fx);
    let lo = xa_air_opt_loop_gend(head((if (s < 0) { w1 } else { w0 })), s, head(tt), nth(1, g), nth(2, key), tail(tt), fx);
    let hi = xa_air_opt_loop_gend(head((if (s < 0) { w0 } else { w1 })), s, head(tt), nth(2, g), nth(2, key), tail(lo), fx);
    let lv = xa_air_opt_loop_imm(head(lo));
    let hv = xa_air_opt_loop_imm(head(hi));
    let nv = xa_air_opt_loop_imm(nth(0, key));
    let st2 = if numberp(lv) {
        tail(hi)
    } else {
        xa_air_opt_loop_good("l.ge", head(lo), vec![sym("imm-i"), 0], tail(hi), fx)
    };
    if (numberp(lv) && (lv < 0)) {
        None
    } else if (numberp(hv) && numberp(nv)) {
        if (hv < nv) {
            st2
        } else {
            None
        }
    } else if numberp(hv) {
        xa_air_opt_loop_good("l.gt", nth(0, key), head(hi), st2, fx)
    } else {
        xa_air_opt_loop_good("l.lt", head(hi), nth(0, key), st2, fx)
    }
}

/// Dispatch terms of every group: returns the state or nil.
pub fn xa_air_opt_loop_gconds(gs: Val, ep: Val, st: Val, fx: Val) -> Val {
    if (gs.is_none() || st.is_none()) {
        st
    } else {
        xa_air_opt_loop_gconds(tail(gs), ep, xa_air_opt_loop_gcond(head(gs), ep, st, fx), fx)
    }
}

/// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < 8c`, L' of xa-air-opt-loop-leff) by the first
/// True when any check in `cks` has a constant positive length immediate `(i K)`.
// local
fn xa_air_opt_loop_has_clen_p(cks: Val) -> Val {
    if cks.is_none() {
        None
    } else if numberp(xa_air_opt_loop_imm(nth(2, head(cks)))) {
        true
    } else {
        xa_air_opt_loop_has_clen_p(tail(cks))
    }
}

/// True when a read-only loop (`wf` nil) merits a low short-trip cutoff (`mt = 2`): constant-length LUT checks
/// where eliminating invariant string checks also unlocks LICM hoisting of the LUT decode chain.
// local
fn xa_air_opt_loop_low_mt_p(cks: Val, wf: Val, lp: Val, iv: Val, fx: Val) -> Val {
    (if wf.is_none() { xa_air_opt_loop_has_clen_p(cks) } else { None })
}

/// Emit pure unsigned remainder `rd mod c` (`c > 1`, non-power-of-two) via Granlund-Montgomery `l.umulh`+shifts so
/// exact strided BCE works on every function regardless of whether its effect set carries `div`.
// local
fn xa_air_opt_loop_semit_urem(st: Val, rd: Val, c: i64, fx: Val) -> Val {
    let lp = xa_air_opt_ceil_log2_pair(c, 2, 1);
    let l = head(lp);
    let p_l = tail(lp);
    let s = al_wrap((l - 1));
    let p_s = al_div(p_l, 2);
    let w64 = 18446744073709551616i128;
    let p64s = (w64 * p_s);
    let r2 = (c - al_mod(p64s, c));
    let nworst = ((w64 - 1) - al_mod(w64, c));
    let q = if ((nworst * r2) < p64s) {
        {
            let t1 = xa_air_opt_loop_semit(st, "lv_um", "i64", "l.umulh", vec![rd, vec![sym("imm-i"), (al_div(p64s, c) + 1)]], fx);
            xa_air_opt_loop_semit(tail(t1), "lv_uq", "i64", "l.shr", vec![head(t1), vec![sym("imm-i"), s]], fx)
        }
    } else {
        {
            let m1 = (al_div((w64 * (p_l - c)), c) + 1);
            let t1 = xa_air_opt_loop_semit(st, "lv_um", "i64", "l.umulh", vec![rd, vec![sym("imm-i"), m1]], fx);
            let t2 = xa_air_opt_loop_semit(tail(t1), "lv_ud", "i64", "l.sub", vec![rd, head(t1)], fx);
            let t3 = xa_air_opt_loop_semit(tail(t2), "lv_uh", "i64", "l.shr", vec![head(t2), vec![sym("imm-i"), 1]], fx);
            let t4 = xa_air_opt_loop_semit(tail(t3), "lv_ua", "i64", "l.add", vec![head(t1), head(t3)], fx);
            xa_air_opt_loop_semit(tail(t4), "lv_uq", "i64", "l.shr", vec![head(t4), vec![sym("imm-i"), s]], fx)
        }
    };
    let qd = xa_air_opt_loop_semit(tail(q), "lv_qd", "i64", "l.mul", vec![head(q), vec![sym("imm-i"), c]], fx);
    xa_air_opt_loop_semit(tail(qd), "lv_rm", "i64", "l.sub", vec![rd, head(qd)], fx)
}

/// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < mt*c`, L' of xa-air-opt-loop-leff) by the first
/// `k` instructions; the IV spans B0 to its last value below L', exactly `L' - 1 - ((L' - 1 - B0) mod c)` for any
/// constant positive stride c (power-of-two via bitmask, non-power-of-two via pure Granlund-Montgomery `l.umulh`),
/// else `L' - 1` (tagged: & -8). `ok` conjoins `B0 < L'`, `L' + c > L'`, `B0 >= 0` and `(L' - B0) & (c - 1) = 0` under
/// an `l.ne`/`l.eq` guard (`k = 0`, `incl = nil`), every group test (xa-air-opt-loop-gcond) free of signed overflow,
/// and the writable plan's probes (`wf`). Returns nil when a term cannot be materialized.
pub fn xa_air_opt_loop_bce_cond(cks: Val, fcks: Val, wf: Val, lp: Val, iv: Val, fx: Val, dk: Val) -> Val {
    xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, true)
}

pub fn xa_air_opt_loop_bce_cond_ex(cks: Val, fcks: Val, wf: Val, lp: Val, iv: Val, fx: Val, dk: Val, trap_ok: Val) -> Val {
    let am = dk[2];
    let pval = iv[2];
    let c = iv[5];
    let b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(dk[3]), fx);
    let ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0);
    let mt = (if (xa_list_len(cks) >= 4) { 3 } else { (if al_truthy(&(xa_air_opt_loop_low_mt_p(cks, wf, lp, iv, fx))) { 2 } else { 8 }) });
    let le = if ml.is_none() {
        None
    } else {
        xa_air_opt_loop_leff(iv, head(ml), vec![None, None, tail(ml)], fx, None)
    };
    if (le.is_none() || al_truthy(&(xa_air_opt_loop_short_trip_p(head(le), iv, fx, c, mt)))) {
        None
    } else {
        let lim = head(le);
        let tc = xa_air_opt_loop_semit(tail(le), "lv_tc", "i64", "l.sub", vec![lim, head(b0)], fx);
        let sm = xa_air_opt_loop_semit(tail(tc), "lv_sm", "b1", "l.lt", vec![head(tc), vec![sym("imm-i"), al_wrap((mt * c))]], fx);
        let k = xa_list_len(tail(sm)[2][0]);
        let lc = xa_air_opt_loop_semit(xa_air_opt_loop_good("l.lt", head(b0), lim, tail(xa_air_opt_loop_leff(iv, head(ml), tail(sm), fx, true)), fx), "lv_lc", "i64", "l.add", vec![lim, vec![sym("imm-i"), c]], fx);
        let s2 = xa_air_opt_loop_good("l.gt", head(lc), lim, tail(lc), fx);
        let dv = if ((!al_truthy(&(iv[15]))) || (c == 1)) {
            cons(None, s2)
        } else {
            xa_air_opt_loop_semit(s2, "lv_dv", "i64", "l.and", vec![head(tc), vec![sym("imm-i"), al_wrap((c - 1))]], fx)
        };
        let s3b = if head(dv).is_none() {
            tail(dv)
        } else {
            xa_air_opt_loop_good("l.eq", head(dv), vec![sym("imm-i"), 0], tail(dv), fx)
        };
        let s3 = if (al_truthy(&(iv[15])) && iv[13].is_none() && (iv[14] == 0)) {
            xa_air_opt_loop_good("l.ge", head(b0), vec![sym("imm-i"), 0], s3b, fx)
        } else {
            s3b
        };
        let lim_t0 = {
            let lv = xa_air_opt_loop_imm(lim);
            if numberp(lv) {
                (al_mod(lv, 8) == 0)
            } else {
                xa_air_opt_tag0_i64_p(iv[4], fx)
            }
        };
        let t0_s8 = if al_truthy(&(pval)) {
            if (c == 8) {
                if (!al_truthy(&(iv[13]))) {
                    if (iv[14] == 0) {
                        (if (head(b0) == vec![sym("imm-i"), 0]) { lim_t0 } else { None })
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
        let lm1 = if al_truthy(&(t0_s8)) {
            None
        } else {
            xa_air_opt_loop_semit(s3, "lv_lm1", "i64", "l.sub", vec![lim, vec![sym("imm-i"), 1]], fx)
        };
        let p2 = ((!al_truthy(&(t0_s8))) && ((c > 1) && ((c & al_wrap((c - 1))) == 0)));
        let np2 = (
            (!al_truthy(&(t0_s8))) &&
            ((!al_truthy(&(p2))) && (c > (if al_truthy(&(pval)) { 8 } else { 1 })))
        );
        let rd = if (al_truthy(&(p2)) || al_truthy(&(np2))) {
            xa_air_opt_loop_semit(tail(lm1), "lv_rd", "i64", "l.sub", vec![head(lm1), head(b0)], fx)
        } else {
            lm1
        };
        let rm = (if al_truthy(&(p2)) { xa_air_opt_loop_semit(tail(rd), "lv_rm", "i64", "l.and", vec![head(rd), vec![sym("imm-i"), al_wrap((c - 1))]], fx) } else { (if al_truthy(&(np2)) { xa_air_opt_loop_semit_urem(tail(rd), head(rd), c, fx) } else { rd }) });
        let xhi = (if al_truthy(&(t0_s8)) { xa_air_opt_loop_semit(s3, "lv_xh", "i64", "l.sub", vec![lim, vec![sym("imm-i"), 8]], fx) } else { (if (al_truthy(&(p2)) || al_truthy(&(np2))) { xa_air_opt_loop_semit(tail(rm), "lv_xh", "i64", "l.sub", vec![head(lm1), head(rm)], fx) } else { (if al_truthy(&(pval)) { xa_air_opt_loop_semit(tail(lm1), "lv_xh", "i64", "l.and", vec![head(lm1), vec![sym("imm-i"), -8]], fx) } else { lm1 }) }) });
        let ulo = if al_truthy(&(pval)) {
            xa_air_opt_loop_semit(tail(xhi), "lv_ul", "i64", "l.sar", vec![head(b0), vec![sym("imm-i"), 3]], fx)
        } else {
            cons(head(b0), tail(xhi))
        };
        let uhi = if al_truthy(&(pval)) {
            xa_air_opt_loop_semit(tail(ulo), "lv_uh", "i64", "l.sar", vec![head(xhi), vec![sym("imm-i"), 3]], fx)
        } else {
            cons(head(xhi), tail(ulo))
        };
        let ep = vec![head(b0), head(xhi), head(ulo), head(uhi)];
        let gs = xa_air_opt_loop_groups(cks, lp, fx, am, tail(uhi)[2], None);
        let st0 = if gs.is_none() {
            None
        } else {
            xa_air_opt_loop_gconds(head(gs), ep, vec![tail(uhi)[0], tail(uhi)[1], tail(gs)], fx)
        };
        let st1 = if st0.is_none() {
            None
        } else {
            xa_air_opt_loop_ffi_conds(fcks, lp, iv, fx, am, ep, st0, HashMap::new())
        };
        let st = (if st1.is_none() { None } else { xa_air_opt_loop_nobad(st1, fx) });
        let wc = (if st.is_none() { None } else { (if wf.is_none() { cons(st[0], st[2]) } else { xa_air_opt_loop_wf_conds(wf, am, st[2], st[0], fx) }) });
        let ok = (if wc.is_none() { None } else { xa_air_opt_loop_all(head(wc), tail(wc), fx) });
        if ok.is_none() {
            None
        } else {
            vec![head(ok), head(sm), k, tail(ok)]
        }
    }
}

/// The first `k` elements of `xs` and the rest: (head . tail).
pub fn xa_air_opt_loop_split(xs: Val, k: i64, acc: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        cons(reverse(acc), xs)
    } else {
        xa_air_opt_loop_split(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Names of the values defined in the blocks `bids` (parameters and instruction destinations) as a set.
pub fn xa_air_opt_loop_defs(bids: Val, blocks: Val, m: Val) -> Val {
    if bids.is_none() {
        m
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        xa_air_opt_loop_defs(tail(bids), blocks, xa_air_opt_loop_dset_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), xa_air_opt_loop_dset(xa_air_blk_params(blk), m)))
    }
}

/// Adds the destination names of insts[i..n) to a set.
pub fn xa_air_opt_loop_dset_insts(insts: Val, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_opt_loop_dset_insts(insts, al_wrap((i + 1)), n, xa_air_opt_loop_dset(xa_air_inst_dsts(al_vec_ref(insts, i)), m))
    }
}

/// Adds the names of parameters or destinations to a set.
pub fn xa_air_opt_loop_dset(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_opt_loop_dset(tail(ds), map_put(m, nth(0, head(ds)), true))
    }
}

/// Adds to `acc` (a set) the names of `defs` read by the operands, edge arguments or `len-of` facts in `ops`.
pub fn xa_air_opt_loop_uses_ops(ops: Val, defs: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let a = head(ops);
        if al_truthy(&(xa_air_opt_loop_ref_p(a))) {
            xa_air_opt_loop_uses_ops(append(nth(2, a), tail(ops)), defs, acc)
        } else if (pairp(a) && al_eq(head(a), sym("sw-arm"))) {
            xa_air_opt_loop_uses_ops(cons(nth(2, a), tail(ops)), defs, acc)
        } else if (al_truthy(&(xa_air_opt_licm_var_p(a))) && defs.contains_key(nth(1, a))) {
            xa_air_opt_loop_uses_ops(tail(ops), defs, map_put(acc, nth(1, a), true))
        } else if (pairp(a) &&
            (head(a).to_string() == "len-of") &&
            pairp(tail(a)) &&
            defs.contains_key(nth(1, a))) {
            xa_air_opt_loop_uses_ops(tail(ops), defs, map_put(acc, nth(1, a), true))
        } else {
            xa_air_opt_loop_uses_ops(tail(ops), defs, acc)
        }
    }
}

/// Adds the uses of `defs` by insts[i..n) to a set.
pub fn xa_air_opt_loop_uses_insts(insts: Val, i: i64, n: i64, defs: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_loop_uses_insts(insts, al_wrap((i + 1)), n, defs, xa_air_opt_loop_uses_ops(xa_air_inst_facts(ins), defs, xa_air_opt_loop_uses_ops(xa_air_inst_args(ins), defs, acc)))
    }
}

/// Set of loop-defined names used by blocks outside the loop body (blocks b..nb-1).
pub fn xa_air_opt_loop_out_uses(blocks: Val, b: i64, nb: i64, body: Val, defs: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let acc1 = if body.contains_key(b) {
            acc
        } else {
            xa_air_opt_loop_uses_ops((if term.is_none() { None } else { xa_air_term_args(term) }), defs, xa_air_opt_loop_uses_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), defs, xa_air_opt_loop_uses_params(xa_air_blk_params(blk), defs, acc)))
        };
        xa_air_opt_loop_out_uses(blocks, al_wrap((b + 1)), nb, body, defs, acc1)
    }
}

/// Adds the uses of `defs` by the `len-of` facts of block parameters to a set.
pub fn xa_air_opt_loop_uses_params(ps: Val, defs: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_opt_loop_uses_params(tail(ps), defs, if pairp(tail(tail(head(ps)))) {
            xa_air_opt_loop_uses_ops(nth(2, head(ps)), defs, acc)
        } else {
            acc
        })
    }
}

/// Exit parameters for the loop values `us` used after the loop: returns (params subst taken) with fresh names, the
/// values' types and their facts minus `len-of`.
pub fn xa_air_opt_loop_exit_params(us: Val, fx: Val, taken: Val, ps: Val, subst: Val) -> Val {
    if us.is_none() {
        vec![reverse(ps), subst, taken]
    } else {
        let u = head(us);
        let nn = xa_air_opt_licm_fresh(u, "_lx", 0, fx[2], taken);
        let fs = xa_air_opt_loop_local_facts(xa_air_opt_licm_facts_of(u, fx[2]), None);
        xa_air_opt_loop_exit_params(tail(us), fx, map_put(taken, nn, true), cons(vec![nn, xa_air_opt_licm_type_of(u, fx[2]), fs], ps), map_put(subst, u, vec![sym("var"), nn]))
    }
}

/// Rewrites every block outside the loop body through `subst`, into the replacement map.
pub fn xa_air_opt_loop_subst_out(blocks: Val, b: i64, nb: i64, body: Val, subst: Val, rm: Val) -> Val {
    if (b >= nb) {
        rm
    } else {
        let blk = (if rm.contains_key(b) { rm.get(b) } else { al_vec_ref(blocks, b) });
        let one = xa_air_opt_apply_subst_blks(vec![blk], 0, 1, subst, None);
        xa_air_opt_loop_subst_out(blocks, al_wrap((b + 1)), nb, body, subst, (if body.contains_key(b) { rm } else { map_put(rm, b, one[0]) }))
    }
}

/// Exit SSA repair for versioning region `rg` = (set . ids): loop values used outside it become new parameters of
/// dedicated exit blocks entered only from `rg` (single guard-only exit fast path, or disjoint multi-exit LCSSA).
/// Returns (replacements . taken), or 'no when exits share outside blocks or have outside predecessors.
pub fn xa_air_opt_loop_lcssa(lp: Val, iv: Val, fx: Val, rg: Val, taken: Val, multi_ok: Val) -> Val {
    let blocks = fx[0];
    let h = iv[12];
    let defs = xa_air_opt_loop_defs(tail(rg), blocks, HashMap::new());
    let us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, blocks.len(), head(rg), defs, HashMap::new()));
    let en = nth(1, iv[7]);
    let ei = fx[1].get(en);
    let eps = fx[3].get(ei);
    if us.is_none() {
        cons(HashMap::new(), taken)
    } else if (pairp(eps) &&
        tail(eps).is_none() &&
        (head(eps) == h) &&
        al_truthy(&(xa_air_opt_loop_shut_p(tail(rg), h, head(rg), blocks, fx[1], defs))) &&
        al_truthy(&(xa_air_opt_loop_all_in_p(us, h, lp, fx)))) {
        let ep = xa_air_opt_loop_exit_params(us, fx, taken, None, HashMap::new());
        let eblk = al_vec_ref(blocks, ei);
        let rm0 = xa_air_opt_loop_subst_out(blocks, 0, blocks.len(), head(rg), nth(1, ep), HashMap::new());
        let e2 = rm0.get(ei);
        let hblk = al_vec_ref(blocks, h);
        cons(
            map_put(map_put(rm0, ei, xa_air_mk_blk(
                xa_air_blk_id(eblk),
                en,
                append(xa_air_blk_params(eblk), nth(0, ep)),
                xa_air_blk_insts(e2),
                xa_air_blk_term(e2),
                xa_air_blk_attrs(eblk)
            )), h, xa_air_opt_loop_retarget(hblk, HashMap::new(), en, xa_air_opt_loop_name_vars(us, None))),
            nth(2, ep)
        )
    } else if al_truthy(&(multi_ok)) {
        xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, taken)
    } else {
        sym("no")
    }
}

/// True when block `s` outside `rg-set` is a pure zero-use trap sink (no successors and uses no def of `defs`).
// local
fn xa_air_opt_loop_ztrap_p(s: i64, rg_set: Val, blocks: Val, defs: Val) -> Val {
    (
        (xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s))).is_none() &&
        ((xa_air_opt_loop_out_uses(blocks, s, al_wrap((s + 1)), rg_set, defs, HashMap::new())).len() == 0)
    )
}

/// Collect non-ztrap exit targets `(exit-id . pred-id)` from refs `refs` of region block `b`.
// local
fn xa_air_opt_loop_exits_refs(refs: Val, b: i64, rg_set: Val, blocks: Val, blkidx: Val, defs: Val, seen: Val, acc: Val) -> Val {
    if refs.is_none() {
        cons(seen, acc)
    } else {
        let s = blkidx.get(nth(1, head(refs)));
        if ((!numberp(s)) ||
            rg_set.contains_key(s) ||
            seen.contains_key(s) ||
            al_truthy(&(xa_air_opt_loop_ztrap_p(s, rg_set, blocks, defs)))) {
            xa_air_opt_loop_exits_refs(tail(refs), b, rg_set, blocks, blkidx, defs, seen, acc)
        } else {
            xa_air_opt_loop_exits_refs(tail(refs), b, rg_set, blocks, blkidx, defs, map_put(seen, s, true), cons(cons(s, b), acc))
        }
    }
}

/// Collect all unique non-ztrap outside exit blocks `(exit-id . pred-id)` leaving region `bids`.
// local
fn xa_air_opt_loop_exits_blks(bids: Val, rg_set: Val, blocks: Val, blkidx: Val, defs: Val, seen: Val, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        let b = head(bids);
        let r = xa_air_opt_loop_exits_refs(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)), b, rg_set, blocks, blkidx, defs, seen, acc);
        xa_air_opt_loop_exits_blks(tail(bids), rg_set, blocks, blkidx, defs, head(r), tail(r))
    }
}

/// BFS outside `rg-set` starting from `wl` (skipping ztraps), returning reachable block set or `'fail` if any block is in `used`.
// local
fn xa_air_opt_loop_exit_reach(wl: Val, rg_set: Val, blocks: Val, blkidx: Val, defs: Val, used: Val, acc: Val) -> Val {
    if wl.is_none() {
        acc
    } else {
        let b = head(wl);
        if ((!numberp(b)) ||
            rg_set.contains_key(b) ||
            acc.contains_key(b) ||
            al_truthy(&(xa_air_opt_loop_ztrap_p(b, rg_set, blocks, defs)))) {
            xa_air_opt_loop_exit_reach(tail(wl), rg_set, blocks, blkidx, defs, used, acc)
        } else if used.contains_key(b) {
            sym("fail")
        } else {
            let nw = xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)), blkidx, tail(wl));
            xa_air_opt_loop_exit_reach(nw, rg_set, blocks, blkidx, defs, used, map_put(acc, b, true))
        }
    }
}

/// Collect region `defs` used in blocks listed in `bids`.
// local
fn xa_air_opt_loop_uses_in_bids(bids: Val, blocks: Val, rg_set: Val, defs: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let b = head(bids);
        xa_air_opt_loop_uses_in_bids(tail(bids), blocks, rg_set, defs, xa_air_opt_loop_out_uses(blocks, b, al_wrap((b + 1)), rg_set, defs, acc))
    }
}

/// Substitute `subst` into every block in `bids` (starting from current replacement in `rm` or `blocks`).
// local
fn xa_air_opt_loop_subst_bids(bids: Val, blocks: Val, subst: Val, rm: Val) -> Val {
    if bids.is_none() {
        rm
    } else {
        let b = head(bids);
        let blk = (if rm.contains_key(b) { rm.get(b) } else { al_vec_ref(blocks, b) });
        let one = xa_air_opt_apply_subst_blks(vec![blk], 0, 1, subst, None);
        xa_air_opt_loop_subst_bids(tail(bids), blocks, subst, map_put(rm, b, one[0]))
    }
}

/// Verify no block outside `rg-set` and outside `covered` reads any value in `defs`.
// local
fn xa_air_opt_loop_uncovered_clean_p(blocks: Val, b: i64, nb: i64, rg_set: Val, covered: Val, defs: Val) -> Val {
    if (b >= nb) {
        true
    } else if (rg_set.contains_key(b) || covered.contains_key(b)) {
        xa_air_opt_loop_uncovered_clean_p(blocks, al_wrap((b + 1)), nb, rg_set, covered, defs)
    } else if ((xa_air_opt_loop_out_uses(blocks, b, al_wrap((b + 1)), rg_set, defs, HashMap::new())).len() > 0) {
        None
    } else {
        xa_air_opt_loop_uncovered_clean_p(blocks, al_wrap((b + 1)), nb, rg_set, covered, defs)
    }
}

/// Repair all dedicated exits in `exits` (`((ei . pi) ...)`), accumulating `(rm . taken)` or returning `'no`.
// local
fn xa_air_opt_loop_lcssa_multi_step(exits: Val, lp: Val, fx: Val, rg_set: Val, defs: Val, covered: Val, rm: Val, taken: Val) -> Val {
    if exits.is_none() {
        if al_truthy(&(xa_air_opt_loop_uncovered_clean_p(fx[0], 0, fx[0].len(), rg_set, covered, defs))) {
            cons(rm, taken)
        } else {
            sym("no")
        }
    } else {
        let blocks = fx[0];
        let ei = head(head(exits));
        let pi = tail(head(exits));
        let eps = fx[3].get(ei);
        if (!(pairp(eps) && tail(eps).is_none() && (head(eps) == pi) && rg_set.contains_key(pi))) {
            sym("no")
        } else {
            let reach = xa_air_opt_loop_exit_reach(vec![ei], rg_set, blocks, fx[1], defs, covered, HashMap::new());
            if al_eq(reach, sym("fail")) {
                sym("no")
            } else {
                let rbids = map_keys(reach);
                let cov2 = xa_air_opt_loop_put_all(rbids, covered);
                let us = map_keys(xa_air_opt_loop_uses_in_bids(rbids, blocks, rg_set, defs, HashMap::new()));
                if us.is_none() {
                    xa_air_opt_loop_lcssa_multi_step(tail(exits), lp, fx, rg_set, defs, cov2, rm, taken)
                } else if (!(al_truthy(&(xa_air_opt_loop_all_in_p(us, pi, lp, fx))))) {
                    sym("no")
                } else {
                    let ep = xa_air_opt_loop_exit_params(us, fx, taken, None, HashMap::new());
                    let rm1 = xa_air_opt_loop_subst_bids(rbids, blocks, nth(1, ep), rm);
                    let e2 = rm1.get(ei);
                    let en = xa_air_blk_name(e2);
                    let pblk = (if rm1.contains_key(pi) { rm1.get(pi) } else { al_vec_ref(blocks, pi) });
                    let rm2 = map_put(map_put(rm1, ei, xa_air_mk_blk(
                        xa_air_blk_id(e2),
                        en,
                        append(xa_air_blk_params(e2), nth(0, ep)),
                        xa_air_blk_insts(e2),
                        xa_air_blk_term(e2),
                        xa_air_blk_attrs(e2)
                    )), pi, xa_air_opt_loop_retarget(pblk, HashMap::new(), en, xa_air_opt_loop_name_vars(us, None)));
                    xa_air_opt_loop_lcssa_multi_step(tail(exits), lp, fx, rg_set, defs, cov2, rm2, nth(2, ep))
                }
            }
        }
    }
}

/// Add all keys in `ks` to set `m`.
// local
fn xa_air_opt_loop_put_all(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_opt_loop_put_all(tail(ks), map_put(m, head(ks), true))
    }
}

/// Multi-exit LCSSA driver for loops with multiple dedicated single-pred exits (e.g. early-exit search loops).
// local
fn xa_air_opt_loop_lcssa_multi(lp: Val, fx: Val, rg: Val, defs: Val, taken: Val) -> Val {
    let exits = xa_air_opt_loop_exits_blks(tail(rg), head(rg), fx[0], fx[1], defs, HashMap::new(), None);
    if exits.is_none() {
        sym("no")
    } else {
        xa_air_opt_loop_lcssa_multi_step(exits, lp, fx, head(rg), defs, HashMap::new(), HashMap::new(), taken)
    }
}

/// True when every successor of the region blocks `bids` but the guard block `g` lies in the region `set` or is a
/// terminal block reading no region value `defs` (a shared trap, which both copies may then enter).
pub fn xa_air_opt_loop_shut_p(bids: Val, g: i64, set_2: Val, blocks: Val, blkidx: Val, defs: Val) -> Val {
    if bids.is_none() {
        true
    } else if ((head(bids) == g) ||
        al_truthy(&(xa_air_opt_loop_shut_refs_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), set_2, blocks, blkidx, defs)))) {
        xa_air_opt_loop_shut_p(tail(bids), g, set_2, blocks, blkidx, defs)
    } else {
        None
    }
}

/// Successor test of xa-air-opt-loop-shut-p over the block references `refs`.
pub fn xa_air_opt_loop_shut_refs_p(refs: Val, set_2: Val, blocks: Val, blkidx: Val, defs: Val) -> Val {
    let s = (if refs.is_none() { None } else { blkidx.get(nth(1, head(refs))) });
    if refs.is_none() {
        true
    } else if (set_2.contains_key(s) ||
        (numberp(s) &&
            (xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s))).is_none() &&
            ((xa_air_opt_loop_out_uses(blocks, s, al_wrap((s + 1)), set_2, defs, HashMap::new())).len() == 0))) {
        xa_air_opt_loop_shut_refs_p(tail(refs), set_2, blocks, blkidx, defs)
    } else {
        None
    }
}

/// Variable operands of a name list.
pub fn xa_air_opt_loop_name_vars(ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_name_vars(tail(ns), cons(vec![sym("var"), head(ns)], acc))
    }
}

/// True when every name is defined in a body block of loop `lp` that dominates block `g`.
pub fn xa_air_opt_loop_all_in_p(ns: Val, g: Val, lp: Val, fx: Val) -> Val {
    let d = (if ns.is_none() { None } else { xa_air_opt_loop_dblk(head(ns), fx) });
    if ns.is_none() {
        true
    } else if (numberp(d) && lp[1].contains_key(d) && al_truthy(&(xa_air_v_dom_p(d, g, fx[5])))) {
        xa_air_opt_loop_all_in_p(tail(ns), g, lp, fx)
    } else {
        None
    }
}

/// Turns, in the cloned blocks, the terminator of the clone of each block id in `bids` from `br c A B` into a jump
/// along arm `arm` (1 = true arm, 2 = false arm).
pub fn xa_air_opt_loop_force(cblks: Val, bids: Val, blocks: Val, bmap: Val, arm: Val) -> Val {
    if bids.is_none() {
        cblks
    } else {
        let cn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, head(bids))));
        let cb = xa_air_opt_loop_find_named(cblks, cn);
        let term = xa_air_blk_term(cb);
        let br_p = ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br"));
        xa_air_opt_loop_force(if al_truthy(&(br_p)) {
            xa_air_opt_loop_replace_named(cblks, cn, xa_air_opt_loop_with(cb, xa_air_blk_insts(cb), xa_air_opt_loop_jump(nth(arm, xa_air_term_args(term)))), None)
        } else {
            cblks
        }, tail(bids), blocks, bmap, arm)
    }
}

/// Block ids of a check list.
pub fn xa_air_opt_loop_ck_bids(cks: Val, acc: Val) -> Val {
    if cks.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_ck_bids(tail(cks), cons(nth(0, head(cks)), acc))
    }
}

/// Loop BCE versioning of one canonical loop with at least one bounds check.
pub fn xa_air_opt_loop_bce(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    xa_air_opt_loop_bce_n(fn_, fx, lp, iv, 1)
}

/// Loop BCE/FFI versioning of one canonical loop with at least `mn` bounds or FFI guards: returns (new-fn . header-names)
/// or nil. When every inline setter of the loop qualifies (xa-air-opt-loop-wf-plan), the dispatch also proves their
/// containers writable and the clone drops their sandbox and ownership checks with the bounds and FFI checks.
pub fn xa_air_opt_loop_bce_n(fn_: Val, fx: Val, lp: Val, iv: Val, mn: i64) -> Val {
    let cks = xa_air_opt_loop_checks(lp[2], lp, iv, fx, None);
    let fcks = xa_air_opt_loop_ffi_checks(lp[2], lp, iv, fx, None);
    if (al_wrap((xa_list_len(cks) + xa_list_len(fcks))) < mn) {
        None
    } else {
        let rg = xa_air_opt_loop_region(lp, fx);
        let multi_ok = if (xa_list_len(cks) >= 2) {
            true
        } else {
            (if (xa_list_len(fcks) >= 2) { true } else { xa_air_opt_loop_has_clen_p(cks) })
        };
        let lc = xa_air_opt_loop_lcssa(lp, iv, fx, rg, HashMap::new(), multi_ok);
        if al_eq(lc, sym("no")) {
            None
        } else {
            let wf = xa_air_opt_loop_wf_plan(fx, lp, iv, cks, fcks);
            let dk = xa_air_opt_loop_disp(lp, fx, tail(lc));
            let cr = xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, true);
            if cr.is_none() {
                None
            } else {
                xa_air_opt_loop_bce_apply(fn_, fx, lp, iv, cks, fcks, head(lc), dk, cr, tail(rg), wf)
            }
        }
    }
}

/// Versioned region (set . ids): every block the header dominates when that subtree is small (its values are used
/// nowhere else, so cloning it needs no SSA repair), else the loop body plus the terminal exits entered only from it.
pub fn xa_air_opt_loop_region(lp: Val, fx: Val) -> Val {
    let dt = xa_air_opt_loop_domtree(fx[4], lp[0], fx, HashMap::new(), None, 0);
    if pairp(dt) {
        dt
    } else {
        xa_air_opt_loop_sinks(lp[2], lp, fx, lp[1], reverse(lp[2]))
    }
}

/// Blocks of `rpo` dominated by `h` as (set . ids), or nil above 40 blocks or 400 instructions.
pub fn xa_air_opt_loop_domtree(rpo: Val, h: Val, fx: Val, set_2: Val, rev: Val, ni: i64) -> Val {
    if ((xa_list_len(rev) > 40) || (ni > 400)) {
        None
    } else if rpo.is_none() {
        cons(set_2, reverse(rev))
    } else if al_truthy(&(xa_air_v_dom_p(h, head(rpo), fx[5]))) {
        xa_air_opt_loop_domtree(tail(rpo), h, fx, map_put(set_2, head(rpo), true), cons(head(rpo), rev), al_wrap((ni + (xa_air_blk_insts(al_vec_ref(fx[0], head(rpo)))).len())))
    } else {
        xa_air_opt_loop_domtree(tail(rpo), h, fx, set_2, rev, ni)
    }
}

/// Tail-recursive scan of xa-air-opt-loop-region over the body ids.
pub fn xa_air_opt_loop_sinks(bids: Val, lp: Val, fx: Val, set_2: Val, rev: Val) -> Val {
    if bids.is_none() {
        cons(set_2, reverse(rev))
    } else {
        let r = xa_air_opt_loop_sinks_refs(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], head(bids))), lp, fx, set_2, rev);
        xa_air_opt_loop_sinks(tail(bids), lp, fx, head(r), tail(r))
    }
}

/// Adds the terminal targets among `refs` whose predecessors all lie in the body to the region: returns (set . ids-rev).
/// A sink also reached from outside the body would stay reachable from the clone through that path.
pub fn xa_air_opt_loop_sinks_refs(refs: Val, lp: Val, fx: Val, set_2: Val, rev: Val) -> Val {
    if refs.is_none() {
        cons(set_2, rev)
    } else {
        let s = fx[1].get(nth(1, head(refs)));
        if (numberp(s) &&
            (!set_2.contains_key(s)) &&
            (xa_list_len(rev) < 160) &&
            (xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], s))).is_none() &&
            al_truthy(&(xa_air_opt_loop_all_in_set_p(fx[3].get(s), lp[1])))) {
            xa_air_opt_loop_sinks_refs(tail(refs), lp, fx, map_put(set_2, s, true), cons(s, rev))
        } else {
            xa_air_opt_loop_sinks_refs(tail(refs), lp, fx, set_2, rev)
        }
    }
}

/// True when every id of a list is in the set.
pub fn xa_air_opt_loop_all_in_set_p(ids: Val, set_2: Val) -> Val {
    if ids.is_none() {
        true
    } else if set_2.contains_key(head(ids)) {
        xa_air_opt_loop_all_in_set_p(tail(ids), set_2)
    } else {
        None
    }
}

/// Rewriting half of xa-air-opt-loop-bce: clones the loop (after the exit repair `rm`), forces the checks, the IV
/// overflow branches and the planned setter sites (`wf`) of the clone, and routes the preheader through the dispatch:
/// its first block sends short trips to the original loop, its second block (marked `lv-wdisp` under a writable plan,
/// for the ACR revocation xa-air-opt-loop-unforce-fn) picks the clone when every term `cr` holds.
/// Inside a BCE fast clone whose tagged fixnum IV `ivp` has proven no-overflow `iv + c` (`lim + c > lim` in dispatch),
/// emit `(= (iv_sar0 i64) (l.sar iv_x 3))` in cloned header `fh` and rewrite every `(l.sar (l.add y (i 8*K)) 3)`
/// (where `y` is `iv_x` or `(l.val.bits ivp)` and `0 < 8*K <= c`) to `(l.add iv_sar0 (i K))`, unlocking `l.loadx`/`l.storex`
/// immediate displacement folding in `xa-air-opt-l-idx-disp-fn`.
// local
fn xa_air_opt_loop_iv_sar_collect(blks: Val, ivp: Val, ivx: Val, c: i64, bits_m: Val, add_m: Val) -> Val {
    if blks.is_none() {
        cons(bits_m, add_m)
    } else {
        let insts = xa_air_blk_insts(head(blks));
        let r = xa_air_opt_loop_iv_sar_cinsts(insts, 0, insts.len(), ivp, ivx, c, bits_m, add_m);
        xa_air_opt_loop_iv_sar_collect(tail(blks), ivp, ivx, c, head(r), tail(r))
    }
}

// local
fn xa_air_opt_loop_iv_sar_cinsts(insts: Vec<Val>, i: i64, n: i64, ivp: Val, ivx: Val, c: i64, bits_m: Val, add_m: Val) -> Val {
    if (i >= n) {
        cons(bits_m, add_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!d0.is_none()) &&
            (op == "l.val.bits") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == ivp)) {
            xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, map_put(bits_m, d0, true), add_m)
        } else if ((!d0.is_none()) &&
            (op == "l.add") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&({
                let vn = xa_air_v_op_arg1(nth(0, as_));
                let m = xa_air_v_op_arg1(nth(1, as_));
                if ((vn == ivx) || bits_m.contains_key(vn)) {
                    if numberp(m) {
                        if (!f64p(m)) {
                            if al_truthy(&(xa_air_l_fixnum_fits(m))) {
                                ((m > 0) && ((m <= c) && ((m & 7) == 0)))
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
            xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, bits_m, map_put(add_m, d0, (xa_air_v_op_arg1(nth(1, as_)) >> 3)))
        } else {
            xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, bits_m, add_m)
        }
    }
}

// local
fn xa_air_opt_loop_iv_sar_rw_insts(insts: Vec<Val>, i: i64, n: i64, ivx: Val, sar0: Val, bits_m: Val, add_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (op == "l.sar") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
                        (
                            pairp(as_) &&
                            (
                                pairp(tail(as_)) &&
                                (
                                    tail(tail(as_)).is_none() &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                                        (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        let sn = (if al_truthy(&(ok)) { xa_air_v_op_arg1(nth(0, as_)) } else { None });
        let k = (if (!al_truthy(&(ok))) { None } else { (if add_m.contains_key(sn) { add_m.get(sn) } else { (if ((sn == ivx) || bits_m.contains_key(sn)) { 0 } else { None }) }) });
        let nins = if k.is_none() {
            ins
        } else {
            xa_air_mk_inst(
                ds,
                "l.add",
                vec![vec![sym("var"), sar0], vec![sym("imm-i"), k]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        };
        let chg1 = (if al_truthy(&(chg)) { chg } else { (!k.is_none()) });
        xa_air_opt_loop_iv_sar_rw_insts(insts, al_wrap((i + 1)), n, ivx, sar0, bits_m, add_m, (if al_truthy(&(chg)) { cons(nins, acc) } else { (if (!k.is_none()) { cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) }), chg1)
    }
}

/// Rewrite `(l.sar ... 3)` only in cloned blocks strictly dominated by the loop guard's continuing arm (`ok-blks`),
/// never in `fh`, pre-guard spine blocks, or loop-termination exit blocks where `iv >= lim` can wrap `iv + 8*K`.
// local
fn xa_air_opt_loop_iv_sar_rw_blks(blks: Val, fh: Val, ok_blks: Val, ivx: Val, sar0: Val, bits_m: Val, add_m: Val, acc: Val, chg: Val) -> Val {
    if blks.is_none() {
        cons(reverse(acc), chg)
    } else {
        let blk = head(blks);
        let bn = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        if ((bn == fh) || (!ok_blks.contains_key(bn))) {
            xa_air_opt_loop_iv_sar_rw_blks(tail(blks), fh, ok_blks, ivx, sar0, bits_m, add_m, cons(blk, acc), chg)
        } else {
            let r = xa_air_opt_loop_iv_sar_rw_insts(insts, 0, insts.len(), ivx, sar0, bits_m, add_m, None, None);
            let nblk = if al_truthy(&(tail(r))) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    bn,
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            };
            xa_air_opt_loop_iv_sar_rw_blks(tail(blks), fh, ok_blks, ivx, sar0, bits_m, add_m, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
        }
    }
}

/// Cloned block names whose original block in `rids` is dominated by the loop guard's continuing arm `ti`.
// local
fn xa_air_opt_loop_iv_sar_ok_blks(rids: Val, ti: Val, blocks: Val, idom: Val, bmap: Val, acc: Val) -> Val {
    if rids.is_none() {
        acc
    } else {
        let b = head(rids);
        let cn = if al_truthy(&(xa_air_v_dom_p(ti, b, idom))) {
            bmap.get(xa_air_blk_name(al_vec_ref(blocks, b)))
        } else {
            None
        };
        xa_air_opt_loop_iv_sar_ok_blks(tail(rids), ti, blocks, idom, bmap, (if cn.is_none() { acc } else { map_put(acc, cn, true) }))
    }
}

// local
fn xa_air_opt_loop_iv_sar_ins_hdr(blks: Val, fh: Val, ivx: Val, sar0: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(blks);
        if (!(xa_air_blk_name(blk) == fh)) {
            xa_air_opt_loop_iv_sar_ins_hdr(tail(blks), fh, ivx, sar0, cons(blk, acc))
        } else {
            let insts = xa_air_blk_insts(blk);
            let sins = xa_air_mk_inst(
                vec![vec![sar0, "i64"]],
                "l.sar",
                vec![vec![sym("var"), ivx], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let ninsts = xa_air_list_to_vec(reverse(cons(sins, xa_air_opt_gvn_prefix(insts, 0, insts.len(), None))));
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                fh,
                xa_air_blk_params(blk),
                ninsts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            );
            xa_air_opt_loop_iv_sar_ins_hdr(tail(blks), fh, ivx, sar0, cons(nblk, acc))
        }
    }
}

/// Locate block named `nm` in list `blks`, else nil.
// local
fn xa_air_opt_loop_find_blk(blks: Val, nm: Val) -> Val {
    if blks.is_none() {
        None
    } else if (xa_air_blk_name(head(blks)) == nm) {
        head(blks)
    } else {
        xa_air_opt_loop_find_blk(tail(blks), nm)
    }
}

/// Locate the first `(= (dst i64) (l.val.bits ivp))` destination name in `insts[i..n)`, else nil.
pub fn xa_air_opt_loop_find_ivx(insts: Vec<Val>, i: i64, n: i64, ivp: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == ivp)) {
            xa_air_v_dst_name(head(ds))
        } else {
            xa_air_opt_loop_find_ivx(insts, al_wrap((i + 1)), n, ivp)
        }
    }
}

// local
fn xa_air_opt_loop_fold_iv_sar(cblks: Val, fh: Val, iv: Val, fn_: Val, fx: Val, rids: Val, bmap: Val, taken: Val) -> Val {
    let pval = iv[2];
    let c = iv[5];
    let pidx = iv[0];
    let ti = fx[1].get(nth(1, iv[6]));
    let fblk = if (al_truthy(&(pval)) && (c > 8) && numberp(ti)) {
        xa_air_opt_loop_find_blk(cblks, fh)
    } else {
        None
    };
    let fps = (if fblk.is_none() { None } else { xa_air_blk_params(fblk) });
    let ivp = if (pairp(fps) && (pidx >= 0) && (pidx < xa_list_len(fps))) {
        xa_air_v_dst_name(nth(pidx, fps))
    } else {
        None
    };
    let ivx = if ivp.is_none() {
        None
    } else {
        {
            let fi = xa_air_blk_insts(fblk);
            xa_air_opt_loop_find_ivx(fi, 0, fi.len(), ivp)
        }
    };
    if (ivp.is_none() || ivx.is_none()) {
        cblks
    } else {
        let ok_blks = xa_air_opt_loop_iv_sar_ok_blks(rids, ti, fx[0], fx[5], bmap, HashMap::new());
        let col = if (ok_blks.len() == 0) {
            None
        } else {
            xa_air_opt_loop_iv_sar_collect(cblks, ivp, ivx, c, map_put(HashMap::new(), ivx, true), HashMap::new())
        };
        let bits_m = (if col.is_none() { None } else { head(col) });
        let add_m = (if col.is_none() { None } else { tail(col) });
        if (add_m.is_none() || (add_m.len() == 0)) {
            cblks
        } else {
            let sar0 = xa_air_opt_loop_fresh_blk("lv_s", "", 0, xa_air_fn_valtbl(fn_), taken);
            let rw = xa_air_opt_loop_iv_sar_rw_blks(cblks, fh, ok_blks, ivx, sar0, bits_m, add_m, None, None);
            if al_truthy(&(tail(rw))) {
                xa_air_opt_loop_iv_sar_ins_hdr(head(rw), fh, ivx, sar0, None)
            } else {
                cblks
            }
        }
    }
}

/// Stamp `"lv-bce-fh"` on BCE fast-clone header `fh` (whose dispatch proved `lim + c > lim` and `B0 < lim`).
// local
fn xa_air_opt_loop_tag_bce_fh(blks: Val, fh: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        let b1 = if (xa_air_blk_name(b) == fh) {
            xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                xa_air_blk_term(b),
                cons("lv-bce-fh", xa_air_blk_attrs(b))
            )
        } else {
            b
        };
        xa_air_opt_loop_tag_bce_fh(tail(blks), fh, cons(b1, acc))
    }
}

/// Emit dispatch blocks + fast clone for one BCE'd loop.
pub fn xa_air_opt_loop_bce_apply(fn_: Val, fx: Val, lp: Val, iv: Val, cks: Val, fcks: Val, rm: Val, dk: Val, cr: Val, rids: Val, wf: Val) -> Val {
    let blocks = fx[0];
    let ms = cr[3];
    let cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(rids, rm, blocks, None), fx, "_lf", ms[1]);
    let bmap = cl[1];
    let cb1 = xa_air_opt_loop_ffi_force(
        fcks,
        xa_air_opt_loop_force(cl[0], xa_air_opt_loop_ck_bids(cks, None), blocks, bmap, 1),
        blocks,
        bmap
    );
    let cb2 = xa_air_opt_loop_force(cb1, iv[9], blocks, bmap, 2);
    let hn = lp[5];
    let fh = bmap.get(hn);
    let cb3a = if wf.is_none() {
        cb2
    } else {
        xa_air_opt_loop_mark_fh(xa_air_opt_loop_wf_force(nth(0, wf), cb2, blocks, bmap, nth(3, wf)), fh)
    };
    let cb3b = xa_air_opt_loop_eq_to_u(cb3a, lp, iv, dk, fx, blocks, bmap, cl[2]);
    let cb3c = xa_air_opt_loop_fold_iv_sar(cb3b, fh, iv, fn_, fx, rids, bmap, cl[3]);
    let cb3d = xa_air_opt_loop_fold_cks_sar(cb3c, fh, bmap.get(nth(1, iv[6])), cks, cl[2], fx);
    let cb3 = xa_air_opt_loop_tag_bce_fh(cb3d, fh, None);
    let dps = xa_air_opt_loop_param_vars(dk[1], None);
    let sp = xa_air_opt_loop_split(reverse(ms[0]), cr[2], None);
    let tn = xa_air_opt_loop_fresh_blk(dk[0], "_t", 0, fx[1], cl[3]);
    let d0 = xa_air_mk_blk(
        -1,
        dk[0],
        dk[1],
        xa_air_list_to_vec(head(sp)),
        xa_air_mk_term(
            "br",
            vec![cr[1], vec![sym("blk-ref"), hn, dps], vec![sym("blk-ref"), tn, None]],
            None,
            None
        ),
        None
    );
    let d1 = xa_air_mk_blk(
        -1,
        tn,
        None,
        xa_air_list_to_vec(tail(sp)),
        xa_air_mk_term(
            "br",
            vec![cr[0], vec![sym("blk-ref"), fh, dps], vec![sym("blk-ref"), hn, dps]],
            None,
            None
        ),
        (if wf.is_none() { None } else { vec!["lv-wdisp"] })
    );
    cons(xa_air_opt_loop_assemble(fn_, fx, lp, rm, cons(d0, cons(d1, cb3)), dk[0]), vec![hn, fh])
}

/// True when `rtn` names a packed setter routine (`rt_fbip_*_vec_set`, `rt_b_*_vec_set` of the five packed kinds): it
/// stores in place and returns its vector, returns a copy of the same length, or raises.
pub fn xa_air_opt_loop_set_rt_p(rtn: Val) -> Val {
    (
        stringp(rtn) &&
        (
            (rtn == "rt_fbip_i64_vec_set") ||
            (
                (rtn == "rt_fbip_f64_vec_set") ||
                (
                    (rtn == "rt_fbip_i32_vec_set") ||
                    (
                        (rtn == "rt_fbip_f32_vec_set") ||
                        (
                            (rtn == "rt_fbip_u8_vec_set") ||
                            (
                                (rtn == "rt_fbip_u8_vec_set_u16") ||
                                (
                                    (rtn == "rt_fbip_u8_vec_set_u32") ||
                                    (
                                        (rtn == "rt_fbip_u8_vec_set_u56") ||
                                        (
                                            (rtn == "rt_b_i64_vec_set") ||
                                            (
                                                (rtn == "rt_b_f64_vec_set") ||
                                                (
                                                    (rtn == "rt_b_i32_vec_set") ||
                                                    (
                                                        (rtn == "rt_b_f32_vec_set") ||
                                                        (
                                                            (rtn == "rt_b_u8_vec_set") ||
                                                            (
                                                                (rtn == "rt_b_u8_vec_set_u16") ||
                                                                ((rtn == "rt_b_u8_vec_set_u32") || (rtn == "rt_b_u8_vec_set_u56"))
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

/// Arguments at parameter index `j` of the edges from the blocks `preds` into the block named `bname`, consed onto
/// `acc`, or 'no when an index is out of range or a predecessor has no single edge there.
pub fn xa_air_opt_loop_in_args(j: i64, preds: Val, blocks: Val, bname: Val, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(preds)), bname);
        if ((j < 0) || al_eq(al, sym("no")) || (j >= xa_list_len(al))) {
            sym("no")
        } else {
            xa_air_opt_loop_in_args(j, tail(preds), blocks, bname, cons(nth(j, al), acc))
        }
    }
}

/// Operands whose length the value `vn` of loop `lp` has (see xa-air-opt-loop-leneq-p), or 'no.
pub fn xa_air_opt_loop_leneq_srcs(vn: Val, lp: Val, fx: Val) -> Val {
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    let b = (if pairp(site) { nth(0, site) } else { None });
    let ins = (if pairp(site) { nth(1, site) } else { None });
    let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if (b.is_none() || (!lp[1].contains_key(b))) {
        sym("no")
    } else if ins.is_none() {
        if (b == lp[0]) {
            sym("no")
        } else {
            let blk = al_vec_ref(fx[0], b);
            xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0), fx[3].get(b), fx[0], xa_air_blk_name(blk), None)
        }
    } else if (((op == "h.refine") || (op == "l.copy")) && pairp(args)) {
        vec![head(args)]
    } else if ((op == "call.rt") &&
        (xa_list_len(args) >= 2) &&
        al_truthy(&(xa_air_opt_loop_set_rt_p(xa_air_v_callee_name(args))))) {
        vec![nth(1, args)]
    } else {
        sym("no")
    }
}

/// True when every operand of the worklist `ws` has the length of header parameter `pn` on every path of one
/// iteration: `pn` itself, or a value all of whose sources (xa-air-opt-loop-leneq-srcs) do. `seen` skips values already
/// expanded; at most 48 values are examined.
pub fn xa_air_opt_loop_leneq_p(ws: Val, pn: Val, lp: Val, fx: Val, seen: Val, n: i64) -> Val {
    if ws.is_none() {
        true
    } else if ((n > 48) || (!al_truthy(&(xa_air_opt_licm_var_p(head(ws)))))) {
        None
    } else if ((nth(1, head(ws)) == pn) || seen.contains_key(nth(1, head(ws)))) {
        xa_air_opt_loop_leneq_p(tail(ws), pn, lp, fx, seen, n)
    } else {
        let nx = xa_air_opt_loop_leneq_srcs(nth(1, head(ws)), lp, fx);
        if al_eq(nx, sym("no")) {
            None
        } else {
            xa_air_opt_loop_leneq_p(append(nx, tail(ws)), pn, lp, fx, map_put(seen, nth(1, head(ws)), true), al_wrap((n + 1)))
        }
    }
}

/// True when header parameter `pn` of loop `lp` holds a packed vector of one length on every iteration: it carries a
/// packed kind fact and its latch argument is length-equal to it (xa-air-opt-loop-leneq-p).
pub fn xa_air_opt_loop_lenstable_p(pn: Val, lp: Val, fx: Val) -> Val {
    let k = xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), pn, 0);
    if (k >= 0) {
        if al_truthy(&(xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(pn, fx[2])))) {
            xa_air_opt_loop_leneq_p(vec![nth(k, lp[6])], pn, lp, fx, HashMap::new(), 0)
        } else {
            None
        }
    } else {
        None
    }
}

/// Length-stable header parameter P of loop `lp` (xa-air-opt-loop-lenstable-p), covered by the parameter map `am`,
/// whose length the vector V of the load `(l.load (type i64) V (i 3))` (`op`, `args`) has on every path, else nil:
/// the word then materializes from P's entry. V is P or length-equal to it (xa-air-opt-loop-leneq-p), as a setter
/// chain's later updates are; every such value is a vector of P's packed kind (a setter returns its vector or a copy
/// of it, or raises), so offset 3 is its length word even when V itself carries no kind fact.
pub fn xa_air_opt_loop_stable_len_hp(op: Val, args: Val, lp: Val, fx: Val, am: Val) -> Val {
    if ((op == "l.load") &&
        (xa_list_len(args) == 3) &&
        pairp(nth(0, args)) &&
        al_eq(head(nth(0, args)), sym("imm-type")) &&
        ((nth(1, nth(0, args))).to_string() == "i64") &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) &&
        (xa_air_opt_loop_imm(nth(2, args)) == 3)) {
        xa_air_opt_loop_len_hp(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), nth(1, args), lp, fx, am)
    } else {
        None
    }
}

/// First header parameter of `ps` that `am` covers, that is length-stable, and that operand `v` is length-equal to.
pub fn xa_air_opt_loop_len_hp(ps: Val, v: Val, lp: Val, fx: Val, am: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&({
        let pn = nth(0, head(ps));
        if am.contains_key(pn) {
            if al_truthy(&(xa_air_opt_loop_lenstable_p(pn, lp, fx))) {
                xa_air_opt_loop_leneq_p(vec![v], pn, lp, fx, HashMap::new(), 0)
            } else {
                None
            }
        } else {
            None
        }
    })) {
        nth(0, head(ps))
    } else {
        xa_air_opt_loop_len_hp(tail(ps), v, lp, fx, am)
    }
}

/// Forcing map `m` with arm `arm` (1 true, 2 false) set for every block id of `ids`.
pub fn xa_air_opt_loop_fmap_arm(ids: Val, arm: Val, m: Val) -> Val {
    if ids.is_none() {
        m
    } else {
        xa_air_opt_loop_fmap_arm(tail(ids), arm, map_put(m, head(ids), arm))
    }
}

/// Forcing map `m` with the check block H and the probe block W of every site forced to their pass arm (1).
pub fn xa_air_opt_loop_fmap_sites(sites: Val, m: Val) -> Val {
    if sites.is_none() {
        m
    } else {
        xa_air_opt_loop_fmap_sites(tail(sites), map_put(map_put(m, nth(0, head(sites)), 1), nth(1, head(sites)), 1))
    }
}

/// Block ids of the block references `refs` pushed onto the worklist `wl`.
pub fn xa_air_opt_loop_ref_ids(refs: Val, blkidx: Val, wl: Val) -> Val {
    if refs.is_none() {
        wl
    } else {
        xa_air_opt_loop_ref_ids(tail(refs), blkidx, cons(blkidx.get(nth(1, head(refs))), wl))
    }
}

/// Blocks of the body set `body` reachable from the worklist `wl` when each block of the forcing map `fm` follows only
/// the forced arm of its `br`: a set.
pub fn xa_air_opt_loop_reach(wl: Val, fm: Val, blocks: Val, blkidx: Val, body: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if ((!numberp(head(wl))) || seen.contains_key(head(wl)) || (!body.contains_key(head(wl)))) {
        xa_air_opt_loop_reach(tail(wl), fm, blocks, blkidx, body, seen)
    } else {
        let b = head(wl);
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        let arm = fm.get(b);
        let refs = if (numberp(arm) &&
                (!term.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
                (xa_list_len(xa_air_term_args(term)) == 3)) {
            vec![nth(arm, xa_air_term_args(term))]
        } else {
            xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b))
        };
        xa_air_opt_loop_reach(xa_air_opt_loop_ref_ids(refs, blkidx, tail(wl)), fm, blocks, blkidx, body, map_put(seen, b, true))
    }
}

/// True when every instruction of insts[i..n) keeps a pwf proof (xa-air-pwf-safe-inst-p).
pub fn xa_air_opt_loop_safe_insts_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_pwf_safe_inst_p(al_vec_ref(insts, i)))) {
        xa_air_opt_loop_safe_insts_p(insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// True when every instruction of the blocks `ids` keeps a pwf proof.
pub fn xa_air_opt_loop_safe_blks_p(ids: Val, blocks: Val) -> Val {
    if ids.is_none() {
        true
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, head(ids)));
        xa_air_opt_loop_safe_insts_p(insts, 0, insts.len())
    })) {
        xa_air_opt_loop_safe_blks_p(tail(ids), blocks)
    } else {
        None
    }
}

/// The ids of `ids` in the set `rs`.
pub fn xa_air_opt_loop_in_set(ids: Val, rs: Val, acc: Val) -> Val {
    if ids.is_none() {
        reverse(acc)
    } else if rs.contains_key(head(ids)) {
        xa_air_opt_loop_in_set(tail(ids), rs, cons(head(ids), acc))
    } else {
        xa_air_opt_loop_in_set(tail(ids), rs, acc)
    }
}

/// Header parameter that the value `v` is on every path reachable under the forcing (the set `rs`), or nil: `v` itself
/// when it is a length-stable header parameter, else, for a parameter of a non-header body block, the one such
/// parameter that every reachable in-edge passes (at most 8 joins deep).
pub fn xa_air_opt_loop_ident(v: Val, lp: Val, fx: Val, rs: Val, n: i64) -> Val {
    let site = xa_air_opt_licm_site(v, fx[2], fx[0]);
    let b = (if pairp(site) { nth(0, site) } else { None });
    if (b.is_none() || (!((nth(1, site)).is_none())) || (n > 8)) {
        None
    } else if (b == lp[0]) {
        if al_truthy(&(xa_air_opt_loop_lenstable_p(v, lp, fx))) {
            v
        } else {
            None
        }
    } else if (!lp[1].contains_key(b)) {
        None
    } else {
        let blk = al_vec_ref(fx[0], b);
        let as_ = xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(blk), v, 0), xa_air_opt_loop_in_set(fx[3].get(b), rs, None), fx[0], xa_air_blk_name(blk), None);
        if (al_eq(as_, sym("no")) || as_.is_none()) {
            None
        } else {
            xa_air_opt_loop_ident_all(as_, lp, fx, rs, al_wrap((n + 1)), None)
        }
    }
}

/// Common header parameter (xa-air-opt-loop-ident) of the operands `as` (seeded by `hp`), or nil.
pub fn xa_air_opt_loop_ident_all(as_: Val, lp: Val, fx: Val, rs: Val, n: i64, hp: Val) -> Val {
    if as_.is_none() {
        hp
    } else {
        let h1 = if al_truthy(&(xa_air_opt_licm_var_p(head(as_)))) {
            xa_air_opt_loop_ident(nth(1, head(as_)), lp, fx, rs, n)
        } else {
            None
        };
        if (h1.is_none() || ((!hp.is_none()) && (!(h1 == hp)))) {
            None
        } else {
            xa_air_opt_loop_ident_all(tail(as_), lp, fx, rs, n, h1)
        }
    }
}

/// True when the string `s` is an element of the list `xs`.
pub fn xa_air_opt_loop_str_mem_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_air_opt_loop_str_mem_p(s, tail(xs))
    }
}

/// Distinct container header parameters of `sites` (xa-air-opt-loop-ident under the reachable set `rs`) consed onto
/// `acc`, or 'no when some container is not one or its latch argument is not that very parameter.
pub fn xa_air_opt_loop_wf_hps(sites: Val, lp: Val, fx: Val, rs: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        let hp = xa_air_opt_loop_ident(nth(4, head(sites)), lp, fx, rs, 0);
        let k = if hp.is_none() {
            -1
        } else {
            xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), hp, 0)
        };
        let la = (if (k < 0) { None } else { nth(k, lp[6]) });
        if (hp.is_none() ||
            (!al_truthy(&(xa_air_opt_licm_var_p(la)))) ||
            (!((if (nth(1, la) == hp) { hp } else { xa_air_opt_loop_ident(nth(1, la), lp, fx, rs, 0) }) == hp))) {
            sym("no")
        } else if al_truthy(&(xa_air_opt_loop_str_mem_p(hp, acc))) {
            xa_air_opt_loop_wf_hps(tail(sites), lp, fx, rs, acc)
        } else {
            xa_air_opt_loop_wf_hps(tail(sites), lp, fx, rs, cons(hp, acc))
        }
    }
}

/// Setter sites (pwf records `(h w p f v kind guards)`) of the body blocks `bids` consed onto `acc`, or 'no when one has
/// subtag guards (an unproven container kind) or a block outside the body set `body`.
pub fn xa_air_opt_loop_wf_sites(bids: Val, blocks: Val, preds: Val, defs: Val, uses: Val, blkidx: Val, body: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let s = xa_air_pwf_site(blocks, head(bids), preds, defs, uses, blkidx);
        if s.is_none() {
            xa_air_opt_loop_wf_sites(tail(bids), blocks, preds, defs, uses, blkidx, body, acc)
        } else if ((!((nth(6, s)).is_none())) ||
            (!(body.contains_key(nth(0, s)))) ||
            (!(body.contains_key(nth(2, s)))) ||
            (!(body.contains_key(nth(3, s))))) {
            sym("no")
        } else {
            xa_air_opt_loop_wf_sites(tail(bids), blocks, preds, defs, uses, blkidx, body, cons(s, acc))
        }
    }
}

/// Map from each site's check block H to the length of its trailing single-use sandbox test (xa-air-pwf-sb-tail),
/// which the forced clone drops.
pub fn xa_air_opt_loop_hdrop(sites: Val, blocks: Val, uses: Val, m: Val) -> Val {
    if sites.is_none() {
        m
    } else {
        let h = nth(0, head(sites));
        let hb = al_vec_ref(blocks, h);
        xa_air_opt_loop_hdrop(tail(sites), blocks, uses, map_put(m, h, xa_air_pwf_sb_tail(
            xa_air_blk_insts(hb),
            xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))),
            uses
        )))
    }
}

/// Writable-versioning plan (sites hps fmap hdrop) of a loop with bounds checks `cks`, or nil (see the section
/// header): the body's setter sites, their distinct container parameters, the forcing map and the check-block test
/// lengths (xa-air-opt-loop-hdrop).
pub fn xa_air_opt_loop_wf_plan(fx: Val, lp: Val, iv: Val, cks: Val, fcks: Val) -> Val {
    let blocks = fx[0];
    let nb = blocks.len();
    let blkidx = fx[1];
    let any = xa_air_pwf_any_probe_p(blocks, 0, nb);
    let preds = if al_truthy(&(any)) {
        head(xa_air_pwf_cfg(blocks, 0, nb, blkidx, HashMap::new(), HashMap::new()))
    } else {
        None
    };
    let uses = (if al_truthy(&(any)) { xa_air_pwf_uses(blocks, 0, nb, HashMap::new()) } else { None });
    let sites = if al_truthy(&(any)) {
        xa_air_opt_loop_wf_sites(lp[2], blocks, preds, xa_air_pwf_defs(blocks, 0, nb, None, 0, HashMap::new()), uses, blkidx, lp[1], None)
    } else {
        None
    };
    if (sites.is_none() || al_eq(sites, sym("no"))) {
        None
    } else {
        let fm = xa_air_opt_loop_fmap_sites(sites, xa_air_opt_loop_ffi_fmap(
            fcks,
            xa_air_opt_loop_fmap_arm(xa_air_opt_loop_ck_bids(cks, None), 1, xa_air_opt_loop_fmap_arm(iv[9], 2, HashMap::new()))
        ));
        let rs = xa_air_opt_loop_reach(vec![lp[0]], fm, blocks, blkidx, lp[1], HashMap::new());
        let hps = if al_truthy(&(xa_air_opt_loop_safe_blks_p(map_keys(rs), blocks))) {
            xa_air_opt_loop_wf_hps(sites, lp, fx, rs, None)
        } else {
            sym("no")
        };
        if (al_eq(hps, sym("no")) || hps.is_none()) {
            None
        } else {
            vec![sites, hps, fm, xa_air_opt_loop_hdrop(sites, blocks, uses, HashMap::new())]
        }
    }
}

/// Appends to the dispatch terms `terms` the writable plan's container terms: `sandbox != 2`, then per container
/// parameter `rt_w1d_vec_writable(obj) != 0` on its entry value (the setters' own probe). Returns (terms . state).
pub fn xa_air_opt_loop_wf_conds(wf: Val, am: Val, ms: Val, terms: Val, fx: Val) -> Val {
    let sb = xa_air_opt_loop_emit(ms, "lv_sb", "i64", "l.tc.load", vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]], fx);
    let cs = xa_air_opt_loop_emit(tail(sb), "lv_sbok", "b1", "l.ne", vec![head(sb), vec![sym("imm-i"), 2]], fx);
    xa_air_opt_loop_wr_conds(nth(1, wf), am, tail(cs), append(terms, vec![head(cs)]), fx)
}

/// Per-parameter ownership probes of xa-air-opt-loop-wf-conds over the container parameter names `hps`.
pub fn xa_air_opt_loop_wr_conds(hps: Val, am: Val, ms: Val, terms: Val, fx: Val) -> Val {
    if hps.is_none() {
        cons(terms, ms)
    } else {
        let vw = xa_air_opt_loop_emit(ms, "lv_vw", "i64", "l.val.bits", vec![am.get(head(hps))], fx);
        let ob = xa_air_opt_loop_emit(tail(vw), "lv_ob", "i64", "l.sub", vec![head(vw), vec![sym("imm-i"), 5]], fx);
        let ow = xa_air_opt_loop_emit(tail(ob), "lv_ow", "i64", "call.rt", vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], head(ob)], fx);
        let cw = xa_air_opt_loop_emit(tail(ow), "lv_wok", "b1", "l.ne", vec![head(ow), vec![sym("imm-i"), 0]], fx);
        xa_air_opt_loop_wr_conds(tail(hps), am, tail(cw), append(terms, vec![head(cw)]), fx)
    }
}

/// Cloned blocks `cblks` with every site of `sites` forced: its check block H jumps to its pass arm without its
/// trailing sandbox test (`hdrop`), and its probe block W, whose values are local guard computations only (pwf site
/// rule), becomes an empty jump to the in-place block P. The forced clone header is marked `lv-wfh`.
pub fn xa_air_opt_loop_wf_force(sites: Val, cblks: Val, blocks: Val, bmap: Val, hdrop: Val) -> Val {
    if sites.is_none() {
        cblks
    } else {
        let s = head(sites);
        let hn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, nth(0, s))));
        let wn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, nth(1, s))));
        let hb = xa_air_opt_loop_find_named(cblks, hn);
        let wb = xa_air_opt_loop_find_named(cblks, wn);
        let hi = xa_air_blk_insts(hb);
        let h2 = xa_air_opt_loop_with(hb, xa_air_pwf_take(hi, 0, al_wrap((hi.len() - hdrop.get(nth(0, s)))), None, None), xa_air_opt_loop_jump(nth(1, xa_air_term_args(xa_air_blk_term(hb)))));
        let w2 = xa_air_opt_loop_with(wb, xa_air_list_to_vec(None), xa_air_opt_loop_jump(nth(1, xa_air_term_args(xa_air_blk_term(wb)))));
        xa_air_opt_loop_wf_force(tail(sites), xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(cblks, hn, h2, None), wn, w2, None), blocks, bmap, hdrop)
    }
}

/// Cloned blocks with the fast header named `fh` carrying the `lv-wfh` mark (xa-air-opt-loop-unforce-fn).
pub fn xa_air_opt_loop_mark_fh(cblks: Val, fh: Val) -> Val {
    let b = xa_air_opt_loop_find_named(cblks, fh);
    xa_air_opt_loop_replace_named(cblks, fh, xa_air_mk_blk(
        xa_air_blk_id(b),
        fh,
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        cons("lv-wfh", xa_air_blk_attrs(b))
    ), None)
}

/// True when some block of `b..nb-1` carries the attribute `key`.
pub fn xa_air_opt_loop_attr_any_p(blocks: Val, b: i64, nb: i64, key: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), key))) {
        true
    } else {
        xa_air_opt_loop_attr_any_p(blocks, al_wrap((b + 1)), nb, key)
    }
}

/// The blocks `b..nb-1` with every `lv-wdisp` dispatch `br c F S` replaced by an unmarked `jump S` that keeps its
/// parameters and instructions, as a list: LICM or GVN may have placed values there that the original loop uses.
pub fn xa_air_opt_loop_unforce_blks(blocks: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        xa_air_opt_loop_unforce_blks(blocks, al_wrap((b + 1)), nb, cons(
            if (al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-wdisp"))) &&
                    (!term.is_none()) &&
                    (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
                    (xa_list_len(targs) == 3)) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_opt_loop_jump(nth(2, targs)),
                    None
                )
            } else {
                blk
            },
            acc
        ))
    }
}

/// Names of the `lv-wdisp` blocks of `b..nb-1` as a set.
pub fn xa_air_opt_loop_wdisp_names(blocks: Val, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp"))) {
        xa_air_opt_loop_wdisp_names(blocks, al_wrap((b + 1)), nb, map_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), true))
    } else {
        xa_air_opt_loop_wdisp_names(blocks, al_wrap((b + 1)), nb, m)
    }
}

/// True when instruction `ins` only computes its result (a pure op, a comparison, a load, a thread-context read, the
/// ownership probe or a CPU-feature query), so it can go once nothing uses that result.
pub fn xa_air_opt_loop_dead_op_p(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let k = xa_air_opt_licm_op_class(op);
    (
        al_eq(k, sym("pure")) ||
        (
            al_eq(k, sym("load")) ||
            (
                al_eq(k, sym("tc-load")) ||
                (
                    (op == "l.cpu.has") ||
                    (
                        (op == "l.eq") ||
                        (
                            (op == "l.ne") ||
                            (
                                (op == "l.lt") ||
                                (
                                    (op == "l.le") ||
                                    (
                                        (op == "l.gt") ||
                                        (
                                            (op == "l.ge") ||
                                            (
                                                (op == "l.ult") ||
                                                (
                                                    (op == "l.ule") ||
                                                    (
                                                        (op == "l.ugt") ||
                                                        (
                                                            (op == "l.uge") ||
                                                            ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_vec_writable"))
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

/// Use counts `uses` with one use of every variable operand of `args` taken back.
pub fn xa_air_opt_loop_unuse(args: Val, uses: Val) -> Val {
    if args.is_none() {
        uses
    } else if al_truthy(&(xa_air_opt_licm_var_p(head(args)))) {
        let c = uses.get(nth(1, head(args)));
        xa_air_opt_loop_unuse(tail(args), (if c.is_none() { uses } else { map_put(uses, nth(1, head(args)), al_wrap((c - 1))) }))
    } else {
        xa_air_opt_loop_unuse(tail(args), uses)
    }
}

/// Instructions insts[0..i] of a revoked dispatch, scanned last to first, minus those whose single result has no use
/// left and whose op only computes it (xa-air-opt-loop-dead-op-p): the dispatch tests die with its branch, a value
/// the loop uses stays. Returns (kept instructions in order . uses).
pub fn xa_air_opt_loop_dce_insts(insts: Val, i: i64, uses: Val, acc: Val) -> Val {
    if (i < 0) {
        cons(acc, uses)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { nth(0, head(ds)) } else { None });
        let c = (if dn.is_none() { None } else { uses.get(dn) });
        if ((!dn.is_none()) && (c.is_none() || (c <= 0)) && al_truthy(&(xa_air_opt_loop_dead_op_p(ins)))) {
            xa_air_opt_loop_dce_insts(insts, al_wrap((i - 1)), xa_air_opt_loop_unuse(xa_air_inst_args(ins), uses), acc)
        } else {
            xa_air_opt_loop_dce_insts(insts, al_wrap((i - 1)), uses, cons(ins, acc))
        }
    }
}

/// The blocks `b..nb-1` with the dead dispatch instructions of the blocks named in `rw` removed, as a list.
pub fn xa_air_opt_loop_dce_blks(blocks: Val, b: i64, nb: i64, rw: Val, uses: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        if (!rw.contains_key(xa_air_blk_name(blk))) {
            xa_air_opt_loop_dce_blks(blocks, al_wrap((b + 1)), nb, rw, uses, cons(blk, acc))
        } else {
            let insts = xa_air_blk_insts(blk);
            let r = xa_air_opt_loop_dce_insts(insts, al_wrap((insts.len() - 1)), uses, None);
            xa_air_opt_loop_dce_blks(blocks, al_wrap((b + 1)), nb, rw, tail(r), cons(xa_air_opt_loop_with(blk, xa_air_list_to_vec(head(r)), xa_air_blk_term(blk)), acc))
        }
    }
}

/// ACR revocation of the writable-versioned loops of AIR-L function `fn`: every `lv-wdisp` dispatch jumps straight to
/// its original, fully checked loop, the unreachable fast clones are removed, and so are the dispatch tests nothing
/// uses any more. The ACR pass calls this before it puts a preemption poll, a GC safepoint, at every cycle header, so
/// no forced store runs after a safepoint that follows its dispatch probe. A forced clone that is still reachable
/// afterwards is a compiler error (fail closed).
pub fn xa_air_opt_loop_unforce_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (!(al_truthy(&(xa_air_opt_loop_attr_any_p(blocks, 0, nb, "lv-wfh"))))) {
        fn_
    } else {
        let rw = xa_air_opt_loop_wdisp_names(blocks, 0, nb, HashMap::new());
        let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_air_opt_loop_unforce_blks(blocks, 0, nb, None))));
        let b1 = xa_air_fn_blocks(f1);
        let n1 = b1.len();
        let f2 = xa_air_opt_rebuild_fn(
            f1,
            xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, HashMap::new()), None))
        );
        if al_truthy(&(xa_air_opt_loop_attr_any_p(b1, 0, n1, "lv-wfh"))) {
            panic!("{}", concat("loop-opt: writable-versioned loop not revocable for ACR in ", xa_air_fn_name(fn_).to_string()));
        } else {
            f2
        }
    }
}

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
pub fn xa_air_opt_loop_lsr_cold_dom_p(b: i64, h: i64, blocks: Val, idom: Val, fuel: i64) -> Val {
    let at = xa_air_blk_attrs(al_vec_ref(blocks, b));
    let p = idom.get(b);
    if (al_truthy(&(xa_air_opt_licm_tag_p(at, "cold"))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(at, "pwf-cold")))) {
        true
    } else if ((b == h) || (fuel <= 0) || p.is_none() || (p == b)) {
        None
    } else {
        xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_wrap((fuel - 1)))
    }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
pub fn xa_air_opt_loop_lsr_csp_scan(blocks: Val, b: i64, nb: i64, i: i64, insts: Val, ni: i64) -> Val {
    if (i < ni) {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        if (!((op == "h.catch.enter") || (op == "h.arena.enter") || (op == "h.arena.exit"))) {
            xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni)
        } else {
            None
        }
    } else if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler"))))) {
            xa_air_opt_loop_lsr_csp_scan(blocks, al_wrap((b + 1)), nb, 0, is, is.len())
        } else {
            None
        }
    }
}

/// Caller-saved GPR clobber width (0..8); `csp-here` applies only in `cold` blocks of CSP-eligible fns.
pub fn xa_air_opt_loop_lsr_inst_clob(ins: Val, csp_here: Val) -> i64 {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
    if (c0 == 108) {
        if ((op == "l.store.wb") || (op == "l.alloc.fill") || (op == "l.memset") || (op == "l.sys")) {
            8
        } else if (op == "l.memcpy") {
            4
        } else if (op == "l.cpu.has") {
            3
        } else if (op == "l.isa") {
            let ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
            if (pairp(ka) && ((tail(ka) == "a64-hvc0") || (tail(ka) == "a64-smc0"))) {
                8
            } else {
                3
            }
        } else if ((op == "l.alloc") ||
            (op == "l.sdiv") ||
            (op == "l.udiv") ||
            (op == "l.srem") ||
            (op == "l.urem") ||
            (op == "l.mulh") ||
            (op == "l.umulh") ||
            (op == "l.cycles")) {
            2
        } else if ((op == "l.cas") ||
            (((op == "l.shl") || (op == "l.shr") || (op == "l.sar")) &&
                al_truthy(&({
                    let as_ = xa_air_inst_args(ins);
                    (pairp(as_) && (pairp(tail(as_)) && (!(al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))))))
                })))) {
            1
        } else {
            0
        }
    } else if (c0 == 118) {
        0
    } else if (c0 == 104) {
        let info = xa_air_op_info(op);
        if (info.is_none() || (!((nth(5, info) & 497) == 0))) {
            8
        } else {
            0
        }
    } else if (c0 == 99) {
        if ((op == "call.ext") || (op == "call.ext.raw") || (op == "call.clo")) {
            8
        } else if (op == "call.rt") {
            let as_ = xa_air_inst_args(ins);
            let nm = xa_air_v_callee_name(as_);
            let na = xa_list_len(as_);
            let nd = xa_list_len(xa_air_inst_dsts(ins));
            if ((nm == "rt_w1d_hash_seed") && (na == 1) && (nd == 1)) {
                0
            } else if (((nm == "rt_w1d_in_nursery") || (nm == "rt_w1d_vec_writable")) && (na == 2) && (nd == 1)) {
                1
            } else if (al_truthy(&(csp_here)) &&
                (!(al_truthy(&(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins))))))) {
                0
            } else {
                8
            }
        } else if (al_truthy(&(csp_here)) && ((op == "call") || (op == "call.u"))) {
            0
        } else {
            8
        }
    } else {
        8
    }
}

/// Maximum caller-saved GPR clobber width (0..8) across `bids`; computes function CSP eligibility lazily on cold blocks.
pub fn xa_air_opt_loop_lsr_clob(bids: Val, fn_: Val, blocks: Val, csp: Val, mx: i64, i: i64, insts: Val, ni: i64, csp_here: Val) -> i64 {
    if (mx >= 8) {
        8
    } else if (i < ni) {
        let k = xa_air_opt_loop_lsr_inst_clob(al_vec_ref(insts, i), csp_here);
        xa_air_opt_loop_lsr_clob(bids, fn_, blocks, csp, (if (k > mx) { k } else { mx }), al_wrap((i + 1)), insts, ni, csp_here)
    } else if bids.is_none() {
        mx
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
        let fa = xa_air_fn_attrs(fn_);
        let is = xa_air_blk_insts(blk);
        let csp1 = if (al_truthy(&(dc)) && al_eq(csp, sym("unk"))) {
            if (!(al_truthy(&(xa_air_opt_licm_tag_p(fa, "isr"))))) {
                if (!(al_truthy(&(xa_air_opt_licm_tag_p(fa, "acr-preempt"))))) {
                    xa_air_opt_loop_lsr_csp_scan(blocks, 0, blocks.len(), 0, None, 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            csp
        };
        xa_air_opt_loop_lsr_clob(tail(bids), fn_, blocks, csp1, mx, 0, is, is.len(), (if al_truthy(&(dc)) { csp1 } else { None }))
    }
}

/// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
pub fn xa_air_opt_loop_lsr_hdr_gp(ps: Val, n: i64) -> i64 {
    if ps.is_none() {
        n
    } else {
        xa_air_opt_loop_lsr_hdr_gp(tail(ps), (if al_eq(xa_air_opt_licm_rclass(nth(1, head(ps))), sym("gp")) { al_wrap((n + 1)) } else { n }))
    }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
pub fn xa_air_opt_loop_lsr_canon_var(vn: Val, fx: Val, d: i64) -> Val {
    let ins = (if (d >= 8) { None } else { xa_air_opt_loop_def(vn, fx) });
    if ins.is_none() {
        vn
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if (pairp(as_) &&
            al_truthy(&(xa_air_opt_licm_var_p(head(as_)))) &&
            ((op == "l.val.bits") || (op == "l.fix.word") || (op == "l.copy") || (op == "h.refine"))) {
            xa_air_opt_loop_lsr_canon_var(nth(1, head(as_)), fx, al_wrap((d + 1)))
        } else {
            vn
        }
    }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
pub fn xa_air_opt_loop_lsr_remat_p(ins: Val) -> Val {
    if (!ins.is_none()) {
        {
            let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
            let as_ = xa_air_inst_args(ins);
            al_or(
                if (op == "h.const") {
                    if pairp(as_) {
                        if pairp(head(as_)) {
                            {
                                let tg = head(head(as_));
                                (
                                    al_eq(tg, sym("imm-nil")) ||
                                    (
                                        al_eq(tg, sym("imm-t")) ||
                                        (
                                            al_eq(tg, sym("imm-i")) &&
                                            (
                                                numberp(nth(1, head(as_))) &&
                                                ((nth(1, head(as_)) >= -268435456) && (nth(1, head(as_)) < 268435456))
                                            )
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
                },
                || (if (op == "l.add") { xa_air_opt_licm_no_vars_p(as_) } else { None })
            )
        }
    } else {
        None
    }
}

/// Counts distinct meaningful live-through invariant `'gp` values read in non-cold-dominated blocks of `bids`.
pub fn xa_air_opt_loop_lsr_inv_gp(bids: Val, lp: Val, fx: Val, ops: Val, i: i64, insts: Val, ni: i64, inv: Val) -> i64 {
    if pairp(ops) {
        let a = head(ops);
        if al_truthy(&(xa_air_opt_licm_var_p(a))) {
            let u = xa_air_opt_loop_lsr_canon_var(nth(1, a), fx, 0);
            let vt = fx[2];
            let st = if ((!inv.contains_key(u)) &&
                    al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), sym("gp"))) {
                xa_air_opt_licm_site(u, vt, fx[0])
            } else {
                None
            };
            let add = (
                pairp(st) &&
                (
                    (!(lp[1].contains_key(nth(0, st)))) &&
                    (!(al_truthy(&(xa_air_opt_loop_lsr_remat_p(nth(1, st))))))
                )
            );
            xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, tail(ops), i, insts, ni, (if al_truthy(&(add)) { map_put(inv, u, true) } else { inv }))
        } else if (pairp(a) && al_eq(head(a), sym("blk-ref"))) {
            let tid = fx[1].get(nth(1, a));
            xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, if (numberp(tid) && lp[1].contains_key(tid)) {
                xa_append_fast(nth(2, a), tail(ops))
            } else {
                tail(ops)
            }, i, insts, ni, inv)
        } else if (pairp(a) && al_eq(head(a), sym("sw-arm"))) {
            xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, cons(nth(2, a), tail(ops)), i, insts, ni, inv)
        } else {
            xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, tail(ops), i, insts, ni, inv)
        }
    } else if (i < ni) {
        xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, xa_air_inst_args(al_vec_ref(insts, i)), al_wrap((i + 1)), insts, ni, inv)
    } else if bids.is_none() {
        inv.len()
    } else {
        let b = head(bids);
        let blocks = fx[0];
        if al_truthy(&(xa_air_opt_loop_lsr_cold_dom_p(b, lp[0], blocks, fx[5], 32))) {
            xa_air_opt_loop_lsr_inv_gp(tail(bids), lp, fx, None, 0, None, 0, inv)
        } else {
            let blk = al_vec_ref(blocks, b);
            let is = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            xa_air_opt_loop_lsr_inv_gp(tail(bids), lp, fx, (if tm.is_none() { None } else { xa_air_term_args(tm) }), 0, is, is.len(), inv)
        }
    }
}

/// Strength-reduction spec of `ins` for `mode` ('mul or 'shl), or nil: ('b K) for X*K / X<<s, ('s K) for (l.sar X 3)*K.
pub fn xa_air_opt_loop_sr_spec(ins: Val, lp: Val, iv: Val, fx: Val, mode: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if (!(pairp(ds) && tail(ds).is_none() && (nth(1, head(ds)) == "i64") && (xa_list_len(args) == 2))) {
        None
    } else if (al_eq(mode, sym("mul")) && (op == "l.mul")) {
        let r = xa_air_opt_loop_sr_mul(nth(0, args), nth(1, args), lp, iv, fx);
        if r.is_none() {
            xa_air_opt_loop_sr_mul(nth(1, args), nth(0, args), lp, iv, fx)
        } else {
            r
        }
    } else if (al_eq(mode, sym("shl")) && (op == "l.shl")) {
        let s = xa_air_opt_loop_imm(nth(1, args));
        if (numberp(s) && (s >= 1) && (s <= 30)) {
            xa_air_opt_loop_sr_mul(nth(0, args), vec![sym("imm-i"), xa_air_opt_pow2_val(s, 1)], lp, iv, fx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Multiplier spec of `x * k` (see xa-air-opt-loop-sr-spec), or nil.
pub fn xa_air_opt_loop_sr_mul(x: Val, k: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let pn = iv[1];
    let pval = iv[2];
    let kc = xa_air_opt_loop_imm(k);
    let xa = xa_air_opt_loop_def_args(x, fx);
    let kok = (numberp(kc) && ((kc < 2147483648) && ((kc > -2147483648) && ((!(kc == 0)) && (!(kc == 1))))));
    if al_truthy(&(xa_air_opt_loop_x_p(x, pn, pval, fx))) {
        if al_truthy(&(kok)) {
            vec![sym("b"), kc]
        } else if (al_truthy(&(xa_air_opt_licm_var_p(k))) &&
            (xa_air_opt_licm_type_of(nth(1, k), fx[2]) == "i64") &&
            al_truthy(&(xa_air_opt_loop_inv_p(k, lp, fx)))) {
            vec![sym("b"), k]
        } else {
            None
        }
    } else if (al_truthy(&(pval)) &&
        al_truthy(&(kok)) &&
        ((kc & 7) == 0) &&
        (xa_air_opt_loop_def_op(x, fx) == "l.sar") &&
        (nth(1, xa) == vec![sym("imm-i"), 3]) &&
        al_truthy(&(xa_air_opt_loop_x_p(nth(0, xa), pn, true, fx))) &&
        al_truthy(&(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) {
        vec![sym("s"), kc]
    } else {
        None
    }
}

/// True when header parameter `pn` carries the `fix` fact (tagged fixnum, raw bits a multiple of 8).
pub fn xa_air_opt_loop_fix_param_p(pn: Val, lp: Val, fx: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let k = xa_air_opt_loop_param_idx(hps, pn, 0);
    (if (k >= 0) { xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix") } else { None })
}

/// Fused scan of strength-reduction candidates (dst-name spec) over non-cold-dominated blocks of `bids`, up to `lim`.
pub fn xa_air_opt_loop_sr_cands(bids: Val, lp: Val, iv: Val, fx: Val, lim: i64, mode: Val, i: i64, insts: Val, ni: i64, acc: Val) -> Val {
    if (lim <= xa_list_len(acc)) {
        acc
    } else if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let sp = xa_air_opt_loop_sr_spec(ins, lp, iv, fx, mode);
        xa_air_opt_loop_sr_cands(bids, lp, iv, fx, lim, mode, al_wrap((i + 1)), insts, ni, (if sp.is_none() { acc } else { cons(vec![nth(0, head(xa_air_inst_dsts(ins))), sp], acc) }))
    } else if bids.is_none() {
        acc
    } else {
        let b = head(bids);
        let blocks = fx[0];
        if al_truthy(&(xa_air_opt_loop_lsr_cold_dom_p(b, lp[0], blocks, fx[5], 32))) {
            xa_air_opt_loop_sr_cands(tail(bids), lp, iv, fx, lim, mode, 0, None, 0, acc)
        } else {
            let is = xa_air_blk_insts(al_vec_ref(blocks, b));
            xa_air_opt_loop_sr_cands(tail(bids), lp, iv, fx, lim, mode, 0, is, is.len(), acc)
        }
    }
}

/// Emits entry value Q0 and step S of one candidate at the dispatch block: returns ((q0 s) . state).
pub fn xa_air_opt_loop_sr_init(cand: Val, b0: Val, lp: Val, iv: Val, fx: Val, am: Val, ms: Val) -> Val {
    let sp = nth(1, cand);
    let k = nth(1, sp);
    let c = iv[5];
    let cs = (if al_eq(nth(0, sp), sym("s")) { al_wrap(al_div(c, 8)) } else { c });
    let x0 = if al_eq(nth(0, sp), sym("s")) {
        xa_air_opt_loop_emit(ms, "lv_x0", "i64", "l.sar", vec![b0, vec![sym("imm-i"), 3]], fx)
    } else {
        cons(b0, ms)
    };
    let km = if numberp(k) {
        cons(vec![sym("imm-i"), k], tail(x0))
    } else {
        xa_air_opt_loop_mat(k, lp, fx, am, tail(x0), 0)
    };
    let q0 = xa_air_opt_loop_emit(tail(km), "lv_q0", "i64", "l.mul", vec![head(x0), head(km)], fx);
    let st = if numberp(k) {
        cons(vec![sym("imm-i"), al_wrap((cs * k))], tail(q0))
    } else {
        xa_air_opt_loop_emit(tail(q0), "lv_qs", "i64", "l.mul", vec![head(km), vec![sym("imm-i"), cs]], fx)
    };
    cons(vec![head(q0), head(st)], tail(st))
}

/// Emits Q0 and S for every candidate: returns (((q0 s) ...) . state).
pub fn xa_air_opt_loop_sr_inits(cands: Val, b0: Val, lp: Val, iv: Val, fx: Val, am: Val, ms: Val, acc: Val) -> Val {
    if cands.is_none() {
        cons(reverse(acc), ms)
    } else {
        let r = xa_air_opt_loop_sr_init(head(cands), b0, lp, iv, fx, am, ms);
        xa_air_opt_loop_sr_inits(tail(cands), b0, lp, iv, fx, am, tail(r), cons(head(r), acc))
    }
}

/// New header params (q i64), latch increments `(= (qn i64) (l.add q s))`, latch extra args, subst, and taken.
pub fn xa_air_opt_loop_sr_names(cands: Val, qs: Val, fx: Val, taken: Val, ps: Val, incs: Val, las: Val, subst: Val) -> Val {
    if cands.is_none() {
        vec![reverse(ps), reverse(incs), reverse(las), subst, taken]
    } else {
        let q = xa_air_opt_licm_fresh("lv_q", "_", 0, fx[2], taken);
        let qn = xa_air_opt_licm_fresh("lv_qn", "_", 0, fx[2], map_put(taken, q, true));
        xa_air_opt_loop_sr_names(tail(cands), tail(qs), fx, map_put(map_put(taken, q, true), qn, true), cons(vec![q, "i64"], ps), cons(
            xa_air_mk_inst(
                vec![vec![qn, "i64"]],
                "l.add",
                vec![vec![sym("var"), q], nth(1, head(qs))],
                None,
                None,
                None
            ),
            incs
        ), cons(vec![sym("var"), qn], las), map_put(subst, nth(0, head(cands)), vec![sym("var"), q]))
    }
}

/// Removes instructions whose single destination is in `dead` from insts[i..n).
pub fn xa_air_opt_loop_drop(insts: Val, i: i64, n: i64, dead: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_air_opt_loop_drop(insts, al_wrap((i + 1)), n, dead, if (pairp(ds) && tail(ds).is_none() && dead.contains_key(nth(0, head(ds)))) {
            acc
        } else {
            cons(ins, acc)
        })
    }
}

/// Strength reduction of one plain-add loop: admits `l.mul` up to `room`, then `l.shl` within x86-64 caller-saved GPR
/// headroom `7 - clob - gp_live` (keeps 1-cycle shifts when `gp_live >= 7` instead of assuming root sharing or 16 GPRs).
pub fn xa_air_opt_loop_lsr(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let gp_hps = xa_air_opt_loop_lsr_hdr_gp(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0);
    let room = if al_eq(iv[8], sym("add")) {
        (if (gp_hps < 8) { 2 } else { al_wrap((10 - gp_hps)) })
    } else {
        0
    };
    let clob = if (room > 0) {
        xa_air_opt_loop_lsr_clob(bids, fn_, blocks, sym("unk"), 0, 0, None, 0, None)
    } else {
        8
    };
    let gp_live = if (al_wrap((clob + gp_hps)) < 7) {
        al_wrap((gp_hps + xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, None, 0, None, 0, HashMap::new())))
    } else {
        8
    };
    let avail = al_wrap((al_wrap((7 - clob)) - gp_live));
    let shl_room = (if (avail <= 0) { 0 } else { (if (avail < room) { avail } else { room }) });
    let c1 = if (room > 0) {
        xa_air_opt_loop_sr_cands(bids, lp, iv, fx, room, sym("mul"), 0, None, 0, None)
    } else {
        None
    };
    let cands = reverse(
        if (xa_list_len(c1) < shl_room) {
            xa_air_opt_loop_sr_cands(bids, lp, iv, fx, shl_room, sym("shl"), 0, None, 0, c1)
        } else {
            c1
        }
    );
    if cands.is_none() {
        None
    } else {
        let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
        let b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(dk[3]), fx);
        let ir = xa_air_opt_loop_sr_inits(cands, head(b0), lp, iv, fx, dk[2], tail(b0), None);
        xa_air_opt_loop_lsr_apply(fn_, fx, lp, cands, dk, ir)
    }
}

/// Rewriting half of xa-air-opt-loop-lsr: adds Q header params and latch increments, drops candidates, substitutes uses.
pub fn xa_air_opt_loop_lsr_apply(fn_: Val, fx: Val, lp: Val, cands: Val, dk: Val, ir: Val) -> Val {
    let blocks = fx[0];
    let h = lp[0];
    let la = lp[3];
    let ms = tail(ir);
    let dead = xa_air_opt_loop_cand_set(cands, HashMap::new());
    let nm = xa_air_opt_loop_sr_names(cands, head(ir), fx, ms[1], None, None, None, HashMap::new());
    let hblk = al_vec_ref(blocks, h);
    let lblk = al_vec_ref(blocks, la);
    let lins = xa_air_blk_insts(lblk);
    let h2 = xa_air_mk_blk(
        h,
        xa_air_blk_name(hblk),
        append(xa_air_blk_params(hblk), nth(0, nm)),
        xa_air_blk_insts(hblk),
        xa_air_blk_term(hblk),
        xa_air_blk_attrs(hblk)
    );
    let l2 = xa_air_opt_loop_with(lblk, xa_air_list_to_vec(append(xa_air_opt_loop_drop(lins, 0, lins.len(), dead, None), nth(1, nm))), xa_air_opt_loop_rt_term(xa_air_blk_term(lblk), HashMap::new(), lp[5], nth(2, nm)));
    let rm = xa_air_opt_loop_drop_blks(lp[2], blocks, dead, map_put(map_put(HashMap::new(), la, l2), h, h2));
    let dterm = xa_air_opt_loop_jump(vec![
        sym("blk-ref"),
        lp[5],
        append(xa_air_opt_loop_param_vars(dk[1], None), xa_air_opt_loop_q0s(head(ir), None))
    ]);
    let dblk = xa_air_opt_loop_disp_blk(dk, vec![ms[0], nth(4, nm), ms[2]], dterm);
    let f1 = xa_air_opt_loop_assemble(fn_, fx, lp, rm, vec![dblk], dk[0]);
    let bs = xa_air_fn_blocks(f1);
    cons(
        xa_air_opt_rebuild_fn(f1, xa_air_opt_apply_subst_blks(bs, 0, bs.len(), nth(3, nm), None)),
        vec![lp[5]]
    )
}

/// Entry values Q0 of the candidate inits.
pub fn xa_air_opt_loop_q0s(inits: Val, acc: Val) -> Val {
    if inits.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_q0s(tail(inits), cons(nth(0, head(inits)), acc))
    }
}

/// Set of candidate destination names.
pub fn xa_air_opt_loop_cand_set(cands: Val, m: Val) -> Val {
    if cands.is_none() {
        m
    } else {
        xa_air_opt_loop_cand_set(tail(cands), map_put(m, nth(0, head(cands)), true))
    }
}

/// Drops the candidate instructions from every loop block into the replacement map (keeping prior replacements).
pub fn xa_air_opt_loop_drop_blks(bids: Val, blocks: Val, dead: Val, rm: Val) -> Val {
    if bids.is_none() {
        rm
    } else {
        let blk = (if rm.contains_key(head(bids)) { rm.get(head(bids)) } else { al_vec_ref(blocks, head(bids)) });
        let is = xa_air_blk_insts(blk);
        xa_air_opt_loop_drop_blks(tail(bids), blocks, dead, map_put(rm, head(bids), xa_air_opt_loop_with(blk, xa_air_list_to_vec(xa_air_opt_loop_drop(is, 0, is.len(), dead, None)), xa_air_blk_term(blk))))
    }
}

/// True when no loop block is `cold` (tiny hot loops only).
pub fn xa_air_opt_loop_no_cold_p(bids: Val, blocks: Val) -> Val {
    if bids.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, head(bids))), "cold"))) {
        None
    } else {
        xa_air_opt_loop_no_cold_p(tail(bids), blocks)
    }
}

/// Unroll factor of a canonical loop with induction record `iv`: 4, 2, or 0 when the loop is not a tiny pure loop.
pub fn xa_air_opt_loop_factor(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let n = xa_air_opt_loop_ninsts(bids, blocks, 0);
    let sum_2 = xa_air_opt_licm_summary(
        bids,
        xa_air_opt_licm_bm_init(blocks, 0, blocks.len(), HashMap::new()),
        blocks,
        vec![None, None, None]
    );
    xa_word_loop_unroll_factor(bids, blocks, n, sum_2, lp, fx)
}

/// Clones the loop `f` times: returns (copies . taken) with copies a list of #(blocks bmap vmap).
pub fn xa_air_opt_loop_copies(blks: Val, fx: Val, f: i64, taken: Val, acc: Val) -> Val {
    if (f <= 0) {
        cons(reverse(acc), taken)
    } else {
        let cl = xa_air_opt_loop_clone(blks, fx, "_lu", taken);
        xa_air_opt_loop_copies(blks, fx, al_wrap((f - 1)), cl[3], cons(cl, acc))
    }
}

/// Rewrites copy j of the unrolled body: its header ends in `br (l.lt X_j Lm) T_j H` for j = 0 and in a jump to T_j
/// otherwise, and its latch edge enters the header of the next copy (copy 0 after the last).
pub fn xa_air_opt_loop_unroll_copy(cl: Val, next_hn: Val, lp: Val, iv: Val, fx: Val, lm: Val, cu: Val) -> Val {
    let bmap = cl[1];
    let vmap = cl[2];
    let hn = bmap.get(lp[5]);
    let ln = bmap.get(xa_air_blk_name(al_vec_ref(fx[0], lp[3])));
    let hb = xa_air_opt_loop_find_named(cl[0], hn);
    let tref = nth((if al_truthy(&(iv[11])) { 2 } else { 1 }), xa_air_term_args(xa_air_blk_term(hb)));
    let hb2 = if cu.is_none() {
        xa_air_mk_blk(
            -1,
            xa_air_blk_name(hb),
            xa_word_loop_strip_range_params(xa_air_blk_params(hb), None),
            xa_air_blk_insts(hb),
            xa_air_opt_loop_jump(tref),
            xa_air_blk_attrs(hb)
        )
    } else {
        xa_air_opt_loop_unroll_head(hb, tref, lp, iv, vmap, lm, cu)
    };
    let b0 = xa_air_opt_loop_replace_named(cl[0], hn, hb2, None);
    let b1 = (if cu.is_none() { b0 } else { xa_air_opt_loop_move_tick(b0, hn, nth(1, tref)) });
    let lb = xa_air_opt_loop_find_named(b1, ln);
    xa_air_opt_loop_replace_named(b1, ln, xa_air_opt_loop_retarget(lb, map_put(HashMap::new(), hn, next_hn), None, None), None)
}

/// Attribute list without `loop-header` items.
pub fn xa_air_opt_loop_no_lh(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (head(attrs).to_string() == "loop-header") {
        xa_air_opt_loop_no_lh(tail(attrs), acc)
    } else {
        xa_air_opt_loop_no_lh(tail(attrs), cons(head(attrs), acc))
    }
}

/// Moves the `loop-header` mark of copy 0 from its header `hn` to its guard's true block `tn`: the sandbox fuel tick then runs
/// once per iteration, and a failing guard reaches the original header (which ticks) without a second tick. A header
/// without the mark leaves `blks` unchanged.
pub fn xa_air_opt_loop_move_tick(blks: Val, hn: Val, tn: Val) -> Val {
    let hb = xa_air_opt_loop_find_named(blks, hn);
    let tb = xa_air_opt_loop_find_named(blks, tn);
    if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(hb), "loop-header"))))) {
        blks
    } else {
        let h2 = xa_air_mk_blk(
            -1,
            xa_air_blk_name(hb),
            xa_air_blk_params(hb),
            xa_air_blk_insts(hb),
            xa_air_blk_term(hb),
            xa_air_opt_loop_no_lh(xa_air_blk_attrs(hb), None)
        );
        let t2 = xa_air_mk_blk(
            -1,
            tn,
            xa_air_blk_params(tb),
            xa_air_blk_insts(tb),
            xa_air_blk_term(tb),
            cons("loop-header", xa_air_opt_loop_no_lh(xa_air_blk_attrs(tb), None))
        );
        xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(blks, hn, h2, None), tn, t2, None)
    }
}

/// Header of copy 0: appends `(= (cu b1) (l.lt X_0 Lm))` and branches to T_0 or to the original header.
pub fn xa_air_opt_loop_unroll_head(hb: Val, tref: Val, lp: Val, iv: Val, vmap: Val, lm: Val, cu: Val) -> Val {
    let x = iv[3];
    let x0 = (if vmap.contains_key(nth(1, x)) { vmap.get(nth(1, x)) } else { x });
    let ci = xa_air_mk_inst(vec![vec![cu, "b1"]], "l.lt", vec![x0, lm], None, None, None);
    let insts = xa_air_blk_insts(hb);
    xa_air_opt_loop_with(hb, xa_air_opt_licm_vec_append(insts, 0, insts.len(), vec![ci], None), xa_air_mk_term(
        "br",
        vec![
            vec![sym("var"), cu],
            tref,
            vec![sym("blk-ref"), lp[5], xa_air_opt_loop_param_vars(xa_air_blk_params(hb), None)]
        ],
        None,
        None
    ))
}

/// Rewrites every copy (j = 0..f-1, `hs` the headers from copy j on, `h0` the header of copy 0) and concatenates
/// their blocks.
pub fn xa_air_opt_loop_unroll_all(cls: Val, hs: Val, h0: Val, lp: Val, iv: Val, fx: Val, lm: Val, cu: Val, j: i64, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let next = (if tail(hs).is_none() { h0 } else { nth(1, hs) });
        xa_air_opt_loop_unroll_all(tail(cls), tail(hs), h0, lp, iv, fx, lm, cu, al_wrap((j + 1)), append(
            acc,
            xa_air_opt_loop_unroll_copy(head(cls), next, lp, iv, fx, lm, (if (j == 0) { cu } else { None }))
        ))
    }
}

/// Copy header names of the clone list.
pub fn xa_air_opt_loop_copy_hns(cls: Val, hn: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_copy_hns(tail(cls), hn, cons(head(cls)[1].get(hn), acc))
    }
}

/// Unrolling of one tiny canonical loop: returns (new-fn . header-names) or nil.
pub fn xa_air_opt_loop_unroll(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    let f = xa_air_opt_loop_factor(lp, iv, fx);
    let k = al_wrap((al_wrap((f - 1)) * iv[5]));
    if ((f == 0) || (k >= 1048576)) {
        None
    } else {
        let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
        let ml = xa_air_opt_loop_mat(iv[4], lp, fx, dk[2], xa_air_opt_loop_ms(dk[3]), 0);
        if ml.is_none() {
            None
        } else {
            let lm = xa_air_opt_loop_emit(tail(ml), "lv_lm", "i64", "l.sub", vec![head(ml), vec![sym("imm-i"), k]], fx);
            let ok = xa_air_opt_loop_emit(tail(lm), "lv_uk", "b1", "l.lt", vec![head(lm), head(ml)], fx);
            xa_air_opt_loop_unroll_apply(fn_, fx, lp, iv, f, dk, head(lm), ok)
        }
    }
}

/// Rewriting half of xa-air-opt-loop-unroll: builds the copies, chains them, and dispatches on the wrap test.
pub fn xa_air_opt_loop_unroll_apply(fn_: Val, fx: Val, lp: Val, iv: Val, f: Val, dk: Val, lm: Val, ok: Val) -> Val {
    let blocks = fx[0];
    let ms = tail(ok);
    let cp = xa_air_opt_loop_copies(xa_air_opt_loop_cur_blks(lp[2], HashMap::new(), blocks, None), fx, f, ms[1], None);
    let cu = xa_air_opt_licm_fresh("lv_cu", "_", 0, fx[2], tail(cp));
    let hns = xa_air_opt_loop_copy_hns(head(cp), lp[5], None);
    let cblks = xa_air_opt_loop_unroll_all(head(cp), hns, head(hns), lp, iv, fx, lm, cu, 0, None);
    let dps = xa_air_opt_loop_param_vars(dk[1], None);
    let dterm = xa_air_mk_term(
        "br",
        vec![head(ok), vec![sym("blk-ref"), head(hns), dps], vec![sym("blk-ref"), lp[5], dps]],
        None,
        None
    );
    let dblk = xa_air_opt_loop_disp_blk(dk, ms, dterm);
    cons(
        xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), cons(dblk, cblks), dk[0]),
        cons(lp[5], hns)
    )
}

/// True when operand `a` (a variable, edge reference or switch arm, recursively) only reads values that dominate
/// position `i` of reachable block `b` (block parameters sit at position -1) and every edge matches its target's arity.
pub fn xa_air_opt_loop_dom_ops_p(ops: Val, b: Val, i: i64, fx: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        if al_truthy(&(xa_air_opt_loop_ref_p(a))) {
            if al_truthy(&(xa_air_opt_loop_arity_p(a, fx))) {
                xa_air_opt_loop_dom_ops_p(append(nth(2, a), tail(ops)), b, i, fx)
            } else {
                None
            }
        } else if (pairp(a) && al_eq(head(a), sym("sw-arm"))) {
            xa_air_opt_loop_dom_ops_p(cons(nth(2, a), tail(ops)), b, i, fx)
        } else if (!al_truthy(&(xa_air_opt_licm_var_p(a)))) {
            xa_air_opt_loop_dom_ops_p(tail(ops), b, i, fx)
        } else if al_truthy(&(xa_air_opt_loop_dom_use_p(fx[2].get(nth(1, a)), b, i, fx))) {
            xa_air_opt_loop_dom_ops_p(tail(ops), b, i, fx)
        } else {
            None
        }
    }
}

/// True when block reference `r` names an existing block and passes one argument of the right type per parameter.
pub fn xa_air_opt_loop_arity_p(r: Val, fx: Val) -> Val {
    let t0 = fx[1].get(nth(1, r));
    if numberp(t0) {
        if (xa_list_len(nth(2, r)) == xa_list_len(xa_air_blk_params(al_vec_ref(fx[0], t0)))) {
            xa_air_opt_loop_arg_types_p(nth(2, r), xa_air_blk_params(al_vec_ref(fx[0], t0)), fx)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every variable edge argument has its target parameter's type (immediates are not checked).
pub fn xa_air_opt_loop_arg_types_p(args: Val, ps: Val, fx: Val) -> Val {
    if (args.is_none() || ps.is_none()) {
        true
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(args)))) &&
        (!(xa_air_opt_licm_type_of(nth(1, head(args)), fx[2]) == nth(1, head(ps))))) {
        None
    } else {
        xa_air_opt_loop_arg_types_p(tail(args), tail(ps), fx)
    }
}

/// True when the value-table entry `e` of a used value defines it before position `i` of block `b` or in a dominator.
pub fn xa_air_opt_loop_dom_use_p(e: Val, b: Val, i: i64, fx: Val) -> Val {
    if pairp(e) {
        if numberp(nth(3, e)) {
            if numberp(nth(4, e)) {
                (if (nth(3, e) == b) { (nth(4, e) < i) } else { xa_air_v_dom_p(nth(3, e), b, fx[5]) })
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

/// True when every instruction and the terminator of reachable block `b` read only dominating values.
pub fn xa_air_opt_loop_dom_insts_p(insts: Val, i: i64, n: i64, b: Val, fx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        if al_truthy(&(xa_air_opt_loop_dom_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), b, i, fx))) {
            xa_air_opt_loop_dom_insts_p(insts, al_wrap((i + 1)), n, b, fx)
        } else {
            None
        }
    }
}

/// SSA safety net over the reachable blocks `rpo` of a rewritten function: every use is dominated by its definition.
pub fn xa_air_opt_loop_ssa_ok_p(rpo: Val, fx: Val) -> Val {
    if rpo.is_none() {
        true
    } else {
        let blk = al_vec_ref(fx[0], head(rpo));
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let term = xa_air_blk_term(blk);
        if al_truthy(&(xa_air_opt_loop_dom_insts_p(insts, 0, n, head(rpo), fx))) {
            if al_truthy(&(xa_air_opt_loop_dom_ops_p((if term.is_none() { None } else { xa_air_term_args(term) }), head(rpo), n, fx))) {
                xa_air_opt_loop_ssa_ok_p(tail(rpo), fx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when a rewritten function keeps SSA dominance on its reachable blocks (checked before it is accepted).
pub fn xa_air_opt_loop_fn_ok_p(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let pri = xa_air_opt_blks_pri(blocks, blkidx);
    let fx = vec![blocks, blkidx, xa_air_fn_valtbl(fn_), nth(0, pri), nth(1, pri), nth(2, pri), None, None];
    xa_air_opt_loop_ssa_ok_p(nth(1, pri), fx)
}

/// Applies transformation `kind` ('bce, 'lsr or 'unroll) to a canonical loop: (new-fn . header-names) or nil.
pub fn xa_air_opt_loop_apply(kind: Val, fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    if al_eq(kind, sym("bce")) {
        xa_air_opt_loop_bce(fn_, fx, lp, iv)
    } else if al_eq(kind, sym("lsr")) {
        xa_air_opt_loop_lsr(fn_, fx, lp, iv)
    } else {
        xa_air_opt_loop_unroll(fn_, fx, lp, iv)
    }
}

/// Marks `kind` done for every header name.
pub fn xa_air_opt_loop_mark(kind: Val, names: Val, done: Val) -> Val {
    if names.is_none() {
        done
    } else {
        xa_air_opt_loop_mark(kind, tail(names), map_put(done, concat(kind.to_string(), concat(":", head(names))), true))
    }
}

/// Gives an entry-block loop header a fresh empty preheader so the header has a unique outside predecessor.
pub fn xa_air_opt_loop_canon_entry(fn_: Val, fx: Val) -> Val {
    let blks = xa_air_opt_licm_vec_to_list(fx[0], al_wrap((fx[0].len() - 1)), None);
    xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_air_opt_licm_entry_pre(blks, None, fx[1], fx[2])))
}

/// Function `fn` with a fresh block O passing its parameters (copies of header h's, facts kept) on to h, entered instead
/// of h by the predecessors `ps`: the outside ones and all latches but one (that latch alone then closes an inner loop
/// nested in O's, as LLVM's loop-simplify separates nested loops), or every latch (O then is the only latch).
pub fn xa_air_opt_loop_fwd(fn_: Val, fx: Val, h: i64, ps: Val) -> Val {
    let blocks = fx[0];
    let hb = al_vec_ref(blocks, h);
    let on = xa_air_opt_loop_fresh_blk(xa_air_blk_name(hb), "_lo", 0, fx[1], HashMap::new());
    let r = xa_air_opt_loop_name_vals(xa_air_blk_params(hb), fx, HashMap::new(), map_put(HashMap::new(), on, true));
    let ops = xa_air_opt_loop_ren_params(xa_air_blk_params(hb), head(r), None);
    let ob = xa_air_mk_blk(
        -1,
        on,
        ops,
        xa_air_list_to_vec(None),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), xa_air_blk_name(hb), xa_air_opt_loop_param_vars(ops, None)]),
        None
    );
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(blocks, 0, blocks.len(), xa_air_opt_loop_fwd_rm(ps, blocks, map_put(HashMap::new(), xa_air_blk_name(hb), on), HashMap::new()), vec![ob], None))
    )
}

/// Replacement map retargeting, through `bm`, the edges of every block of `ps`.
pub fn xa_air_opt_loop_fwd_rm(ps: Val, blocks: Val, bm: Val, rm: Val) -> Val {
    if ps.is_none() {
        rm
    } else {
        xa_air_opt_loop_fwd_rm(tail(ps), blocks, bm, map_put(rm, head(ps), xa_air_opt_loop_retarget(al_vec_ref(blocks, head(ps)), bm, None, None)))
    }
}

/// True when block `tgt` is reachable from worklist `wl` without passing through blocks `s1` or `s2`.
pub fn xa_air_opt_loop_reaches_p(wl: Val, tgt: i64, s1: i64, s2: i64, fx: Val, seen: Val) -> Val {
    if wl.is_none() {
        None
    } else {
        let b = head(wl);
        if (!numberp(b)) {
            xa_air_opt_loop_reaches_p(tail(wl), tgt, s1, s2, fx, seen)
        } else if (b == tgt) {
            true
        } else if ((b == s1) || (b == s2) || seen.contains_key(b)) {
            xa_air_opt_loop_reaches_p(tail(wl), tgt, s1, s2, fx, seen)
        } else {
            xa_air_opt_loop_reaches_p(xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b)), fx[1], tail(wl)), tgt, s1, s2, fx, map_put(seen, b, true))
        }
    }
}

/// BCE of a loop of header `h` with the latches `ls`, rebuilt by xa-air-opt-loop-fwd: first with every latch merged
/// (the paths of one loop body), then (two latches) with each latch in turn, largest natural loop first, closing an
/// inner loop whose guard exit reaches the separated outer latch: (new-fn . header-names) or nil. `cs` lists
/// `(preds . outer-latch)` candidates; an inner loop needs at least `mn` (4) checks to pay for its per-outer-trip guard.
pub fn xa_air_opt_loop_sep_bce(cs: Val, fn_: Val, fx: Val, h: i64, mn: i64) -> Val {
    if cs.is_none() {
        None
    } else {
        let cand = head(cs);
        let f1 = xa_air_opt_loop_fwd(fn_, fx, h, head(cand));
        let fx1 = xa_air_opt_loop_fcx(f1);
        let lp = (if fx1.is_none() { None } else { xa_air_opt_loop_rec_n(h, fx1, 128) });
        let iv = (if ((!lp.is_none()) && numberp(lp[4])) { xa_air_opt_loop_iv_x(lp, fx1, 2) } else { None });
        let ok = if (!iv.is_none()) {
            if tail(cand).is_none() {
                true
            } else {
                xa_air_opt_loop_reaches_p(vec![fx1[1].get(nth(1, iv[7]))], tail(cand), h, lp[4], fx1, HashMap::new())
            }
        } else {
            None
        };
        let r = (if (!al_truthy(&(ok))) { None } else { xa_air_opt_loop_bce_n(f1, fx1, lp, iv, mn) });
        if r.is_none() {
            xa_air_opt_loop_sep_bce(tail(cs), fn_, fx, h, 4)
        } else {
            r
        }
    }
}

/// Candidate `(preds . outer-latch)` entries of xa-air-opt-loop-sep-bce for header `h` with latches `ls`: all latches
/// merged (`outer-latch` nil), then, for two latches only, each by decreasing natural-loop size with every other pred.
pub fn xa_air_opt_loop_sep_sets(ls: Val, fx: Val, h: i64) -> Val {
    cons(
        cons(ls, None),
        if pairp(tail(tail(ls))) {
            None
        } else {
            {
                let ord = xa_air_opt_loop_by_size(ls, fx, h, None);
                let ps = fx[3].get(h);
                vec![
                    cons(
                        xa_air_opt_licm_outside_preds(ps, map_put(HashMap::new(), nth(0, ord), true), None),
                        nth(1, ord)
                    ),
                    cons(
                        xa_air_opt_licm_outside_preds(ps, map_put(HashMap::new(), nth(1, ord), true), None),
                        nth(0, ord)
                    )
                ]
            }
        }
    )
}

/// Latches `ls` of header `h` by decreasing natural-loop size, inserted as (latch size) into `acc`.
pub fn xa_air_opt_loop_by_size(ls: Val, fx: Val, h: i64, acc: Val) -> Val {
    if ls.is_none() {
        xa_air_opt_loop_ck_bids(acc, None)
    } else {
        let sz = xa_air_opt_loop_ninsts(map_keys(xa_air_opt_licm_body_wl(vec![head(ls)], map_put(HashMap::new(), h, true), fx[3], fx[7])), fx[0], 0);
        xa_air_opt_loop_by_size(tail(ls), fx, h, xa_air_opt_loop_ins_desc(vec![head(ls), sz], acc, None))
    }
}

/// List `ps` of (latch size) with `x` inserted before the first entry of a smaller size.
pub fn xa_air_opt_loop_ins_desc(x: Val, ps: Val, acc: Val) -> Val {
    if (ps.is_none() || (nth(1, x) > nth(1, head(ps)))) {
        xa_rev_prepend(acc, cons(x, ps))
    } else {
        xa_air_opt_loop_ins_desc(x, tail(ps), cons(head(ps), acc))
    }
}

/// Tries `kind` on the headers `hdrs` (inner loops first): returns (fn done real-p), or nil when no header is left.
/// BCE takes loops of up to 128 blocks and guards down the header's spine, and 'mbce only multi-latch loops (2 to 4
/// latches, xa-air-opt-loop-sep-bce); strength reduction takes the mode-1 guards, unrolling only the mode-0 ones.
pub fn xa_air_opt_loop_try(kind: Val, hdrs: Val, fn_: Val, fx: Val, done: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let h = head(hdrs);
        let hn = xa_air_blk_name(al_vec_ref(fx[0], h));
        let bi = fx[1];
        let key = concat(kind.to_string(), concat(":", hn));
        let bce = (al_eq(kind, sym("bce")) || al_eq(kind, sym("mbce")));
        let skip = if done.contains_key(key) {
            true
        } else {
            al_or(
                if al_truthy(&(bce)) {
                    (bi.contains_key(concat(hn, "_lf0")) || bi.contains_key(concat(hn, "_lve0")))
                } else {
                    None
                },
                || (al_eq(kind, sym("unroll")) && bi.contains_key(concat(hn, "_lu0")))
            )
        };
        let ls = fx[6].get(h);
        let lp = if al_truthy(&(skip)) {
            None
        } else {
            xa_air_opt_loop_rec_n(h, fx, (if al_truthy(&(bce)) { 128 } else { 24 }))
        };
        let iv = if lp.is_none() {
            None
        } else {
            xa_air_opt_loop_iv_x(lp, fx, (if al_truthy(&(bce)) { 2 } else { (if al_eq(kind, sym("lsr")) { 1 } else { 0 }) }))
        };
        if al_truthy(&(skip)) {
            xa_air_opt_loop_try(kind, tail(hdrs), fn_, fx, map_put(done, key, true))
        } else if (al_eq(kind, sym("mbce")) && lp.is_none() && pairp(tail(ls)) && (xa_list_len(ls) <= 4)) {
            if (h == 0) {
                vec![xa_air_opt_loop_canon_entry(fn_, fx), done, None]
            } else {
                xa_air_opt_loop_took(kind, xa_air_opt_loop_sep_bce(xa_air_opt_loop_sep_sets(ls, fx, h), fn_, fx, h, 1), hdrs, fn_, fx, done, key)
            }
        } else if (iv.is_none() || al_eq(kind, sym("mbce"))) {
            xa_air_opt_loop_try(kind, tail(hdrs), fn_, fx, map_put(done, key, true))
        } else if al_eq(lp[4], sym("entry")) {
            vec![xa_air_opt_loop_canon_entry(fn_, fx), done, None]
        } else {
            xa_air_opt_loop_took(kind, xa_air_opt_loop_apply(kind, fn_, fx, lp, iv), hdrs, fn_, fx, done, key)
        }
    }
}

/// Outcome of xa-air-opt-loop-try for the rewrite `r` (or nil) of loop `key`: (fn done t) when it keeps SSA dominance
/// (xa-air-opt-loop-fn-ok-p), else the search goes on past the loop.
pub fn xa_air_opt_loop_took(kind: Val, r: Val, hdrs: Val, fn_: Val, fx: Val, done: Val, key: Val) -> Val {
    if (r.is_none() || (!al_truthy(&(xa_air_opt_loop_fn_ok_p(head(r)))))) {
        xa_air_opt_loop_try(kind, tail(hdrs), fn_, fx, map_put(done, key, true))
    } else {
        vec![head(r), xa_air_opt_loop_mark(kind, tail(r), map_put(done, key, true)), true]
    }
}

/// Runs `kind` until no loop is left, the budget is spent or the function has grown past 600 blocks: (fn done count).
pub fn xa_air_opt_loop_phase(kind: Val, fn_: Val, done: Val, cnt: i64, left: i64) -> Val {
    let r = xa_air_opt_loop_phase_c(kind, fn_, done, cnt, left, None);
    vec![nth(0, r), nth(1, r), nth(2, r)]
}

/// Function context of `fn` (xa-air-opt-loop-fcx), reusing `cache` `(fn0 . fx0)` when `fn` is still the very function
/// `fx0` was built for: a phase that rewrites nothing hands its context on, so a loop-carrying function whose loops no
/// phase transforms builds its CFG, RPO and dominator tables once instead of once per phase.
pub fn xa_air_opt_loop_fcx_c(fn_: Val, cache: Val) -> Val {
    if (pairp(cache) && al_eq(head(cache), fn_)) {
        tail(cache)
    } else {
        xa_air_opt_loop_fcx(fn_)
    }
}

/// xa-air-opt-loop-phase threading the context cache `cache` (or nil): (fn done count cache), the returned cache
/// holding the context of the returned function when one was built for it.
pub fn xa_air_opt_loop_phase_c(kind: Val, fn_: Val, done: Val, cnt: i64, left: i64, cache: Val) -> Val {
    let fx = if ((left <= 0) || (xa_air_fn_blocks(fn_).len() > 600)) {
        None
    } else {
        xa_air_opt_loop_fcx_c(fn_, cache)
    };
    if fx.is_none() {
        vec![fn_, done, cnt, (if (pairp(cache) && al_eq(head(cache), fn_)) { cache } else { None })]
    } else {
        let r = xa_air_opt_loop_try(kind, xa_air_opt_licm_headers(fx[4], fx[6], None), fn_, fx, done);
        if r.is_none() {
            vec![fn_, done, cnt, cons(fn_, fx)]
        } else {
            xa_air_opt_loop_phase_c(kind, nth(0, r), nth(1, r), (if al_truthy(&(nth(2, r))) { al_wrap((cnt + 1)) } else { cnt }), al_wrap((left - 1)), None)
        }
    }
}

/// Runs nested fact propagation, BCE, 128-bit SIMD vectorization (skipped for functions marked `no-loop-vec`; every
/// target, wasm32 SIMD128 included, lowers the vector ops), multi-latch BCE (only when vectorization, whose two-latch trace and SLP forms
/// serve those loops better, rewrote nothing), strength-reduction and unrolling phases: returns (fn count). Phases share
/// one function context while none of them rewrites the function (xa-air-opt-loop-fcx-c).
pub fn xa_air_opt_loop_phases(fn_: Val) -> Val {
    let fx0 = xa_air_opt_loop_fcx(fn_);
    let f0 = (if fx0.is_none() { fn_ } else { xa_air_opt_loop_prop_facts_fx(fn_, fx0) });
    let p1 = xa_air_opt_loop_phase_c(sym("bce"), f0, HashMap::new(), 0, 6, (if al_eq(f0, fn_) { cons(fn_, fx0) } else { None }));
    let f1a = (if (nth(2, p1) > 0) { xa_air_opt_l_fn_core(nth(0, p1)) } else { nth(0, p1) });
    let f1b = (if (nth(2, p1) > 0) { xa_word_l_bce_sar_fn(f1a) } else { f1a });
    let f1 = (if al_eq(f1b, f1a) { f1a } else { xa_air_opt_l_fn_core(f1b) });
    let no_vec = al_or(
        xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "no-loop-vec"),
        || xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "opt-size")
    );
    let pv = if al_truthy(&(no_vec)) {
        vec![f1, nth(1, p1), nth(2, p1)]
    } else {
        xa_air_opt_loop_vec_phase_all(f1, nth(1, p1), nth(2, p1), 4)
    };
    let vd = (nth(2, pv) > nth(2, p1));
    let f2 = (if al_truthy(&(vd)) { xa_air_opt_l_fn_core(nth(0, pv)) } else { nth(0, pv) });
    let pm = if al_truthy(&(vd)) {
        vec![f2, nth(1, pv), nth(2, pv), None]
    } else {
        xa_air_opt_loop_phase_c(sym("mbce"), f2, nth(1, pv), nth(2, pv), 6, nth(3, p1))
    };
    let f3 = (if (nth(2, pm) > nth(2, pv)) { xa_air_opt_l_fn_core(nth(0, pm)) } else { nth(0, pm) });
    let p2 = xa_air_opt_loop_phase_c(sym("lsr"), f3, nth(1, pm), nth(2, pm), 6, nth(3, pm));
    let p3 = xa_air_opt_loop_phase_c(sym("unroll"), nth(0, p2), nth(1, p2), nth(2, p2), 6, nth(3, p2));
    vec![nth(0, p3), nth(2, p3)]
}

/// Public AIR-L loop pass: loop BCE versioning, IV strength reduction and selective unrolling on `loop-opt`
/// functions, followed by the AIR-L core cleanup and LICM. Returns the input function unchanged when nothing applies.
pub fn xa_air_opt_loop_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb <= 1) || (nb > 800) || blkidx.is_none()) {
        fn_
    } else if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else if (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) {
        fn_
    } else if al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) {
        fn_
    } else if al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))) {
        fn_
    } else {
        let r = (if (nb > 400) { vec![fn_, 0] } else { xa_air_opt_loop_phases(fn_) });
        let f1 = (if (nth(1, r) == 0) { fn_ } else { xa_word_loop_post_opt(nth(0, r)) });
        let f2 = xa_air_opt_r3_ml_loop_fn(f1);
        if al_eq(f2, f1) {
            f1
        } else {
            xa_word_loop_post_opt(f2)
        }
    }
}

/// Applies xa-air-opt-loop-fn to every function of an AIR-L module record.
pub fn xa_air_opt_loop_mod(lmod: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_loop_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )
}

/// Tail-recursive function-list loop backing xa-air-opt-loop-mod.
pub fn xa_air_opt_loop_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_loop_fns(tail(fns), cons(xa_air_opt_loop_fn(head(fns)), acc))
    }
}

/// Unwrap loop-invariant header params and single-predecessor block params to their canonical incoming operand (depth <= 8).
pub fn xa_air_opt_lv_mmt_unwrap_inv(op: Val, lp: Val, fx: Val, d: i64) -> Val {
    if ((d >= 8) || (!al_truthy(&(xa_air_opt_licm_var_p(op))))) {
        op
    } else {
        let vn = nth(1, op);
        let blocks = fx[0];
        let site = xa_air_opt_licm_site(vn, fx[2], blocks);
        let bid = (if (pairp(site) && (nth(1, site)).is_none()) { nth(0, site) } else { -1 });
        let blk = (if (bid >= 0) { al_vec_ref(blocks, bid) } else { None });
        let k = (if blk.is_none() { -1 } else { xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0) });
        let preds = (if (k < 0) { None } else { fx[3].get(bid) });
        let pid = (if ((bid == lp[0]) && al_truthy(&(xa_air_opt_loop_inv_param_p(vn, lp, fx))) && numberp(lp[4])) { lp[4] } else { (if ((bid > 0) && pairp(preds) && tail(preds).is_none()) { head(preds) } else { -1 }) });
        let arg = if (pid < 0) {
            None
        } else {
            xa_air_opt_lv_uniq_refs_arg(
                xa_air_opt_loop_blk_refs(al_vec_ref(blocks, pid)),
                xa_air_blk_name(blk),
                k,
                None
            )
        };
        if (arg.is_none() || al_eq(arg, sym("many")) || (arg == op)) {
            op
        } else {
            xa_air_opt_lv_mmt_unwrap_inv(arg, lp, fx, al_wrap((d + 1)))
        }
    }
}

/// Whether untagged `i64` select operand `arg` matches compare operand `c` (untagged `i64` or tagged `8*x`).
pub fn xa_air_opt_lv_mmt_sel_same_p(arg: Val, c: Val, lp: Val, fx: Val) -> Val {
    if (arg == c) {
        true
    } else if (pairp(arg) &&
        al_eq(head(arg), sym("imm-i")) &&
        numberp(nth(1, arg)) &&
        (c == vec![sym("imm-i"), (8 * nth(1, arg))])) {
        true
    } else if ((xa_air_opt_loop_def_op(c, fx) == "l.shl") &&
        (xa_air_opt_loop_def_args(c, fx) == vec![arg, vec![sym("imm-i"), 3]])) {
        true
    } else if ((xa_air_opt_loop_def_op(arg, fx) == "l.sar") &&
        (nth(1, xa_air_opt_loop_def_args(arg, fx)) == vec![sym("imm-i"), 3])) {
        let sa = nth(0, xa_air_opt_loop_def_args(arg, fx));
        (
            (sa == c) ||
            (
                (xa_air_opt_loop_def_op(sa, fx) == "l.val.bits") &&
                (
                    (xa_air_opt_loop_def_op(c, fx) == "l.val.bits") &&
                    (xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(sa, fx)), lp, fx, 0) == xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(c, fx)), lp, fx, 0))
                )
            )
        )
    } else if ((xa_air_opt_loop_def_op(arg, fx) == "l.select") &&
        (xa_air_opt_loop_def_op(c, fx) == "l.val.bits")) {
        let sa = xa_air_opt_loop_def_args(arg, fx);
        let cv = head(xa_air_opt_loop_def_args(c, fx));
        let ca = if (xa_air_opt_loop_def_op(cv, fx) == "l.select") {
            xa_air_opt_loop_def_args(cv, fx)
        } else {
            None
        };
        if (xa_list_len(sa) == 3) {
            if (xa_list_len(ca) == 3) {
                if (nth(0, sa) == nth(0, ca)) {
                    if al_truthy(&(xa_air_opt_lv_mmt_val_pair_p(nth(1, sa), nth(1, ca), lp, fx))) {
                        xa_air_opt_lv_mmt_val_pair_p(nth(2, sa), nth(2, ca), lp, fx)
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

/// Whether untagged `i64` operand `u` represents the same value as tagged `val` operand `v`.
pub fn xa_air_opt_lv_mmt_val_pair_p(u: Val, v: Val, lp: Val, fx: Val) -> Val {
    if ((xa_air_opt_loop_def_op(v, fx) == "l.fix.word") &&
        al_truthy(&(xa_air_opt_lv_mmt_sel_same_p(u, head(xa_air_opt_loop_def_args(v, fx)), lp, fx)))) {
        true
    } else if ((xa_air_opt_loop_def_op(u, fx) == "l.sar") &&
        (nth(1, xa_air_opt_loop_def_args(u, fx)) == vec![sym("imm-i"), 3]) &&
        (xa_air_opt_loop_def_op(nth(0, xa_air_opt_loop_def_args(u, fx)), fx) == "l.val.bits") &&
        (xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(nth(0, xa_air_opt_loop_def_args(u, fx)), fx)), lp, fx, 0) == xa_air_opt_lv_mmt_unwrap_inv(v, lp, fx, 0))) {
        true
    } else if (pairp(u) &&
        al_eq(head(u), sym("imm-i")) &&
        numberp(nth(1, u)) &&
        (((xa_air_opt_loop_def_op(v, fx) == "h.const") && (head(xa_air_opt_loop_def_args(v, fx)) == u)) ||
            (al_truthy(&(xa_air_opt_licm_var_p(v))) &&
                al_truthy(&({
                    let ve = fx[2].get(nth(1, v));
                    let rg = (if pairp(ve) { xa_air_opt_bw_range_fact(nth(2, ve)) } else { None });
                    (pairp(rg) && ((head(rg) == nth(1, u)) && (tail(rg) == nth(1, u))))
                }))))) {
        true
    } else {
        None
    }
}

/// Resolves `i32` operand `b` (tagged `tag-p = t` or untagged `tag-p = nil`): diamond join parameter or `l.select`
/// becomes `('mm vop A B)` (depth `d` left; integer min/max is exact in either operand order), else an i32 map leaf.
pub fn xa_air_opt_lv_mmt_i32(b: Val, d: i64, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    if (!al_truthy(&(tag_p))) {
        let sl = xa_air_opt_lv_mmt_i32_sel(b, d, lp, iv, fx);
        if (!sl.is_none()) {
            sl
        } else {
            xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", 4, None, lp, iv, fx)
        }
    } else {
        let pa = if (xa_air_opt_loop_def_op(b, fx) == "l.val.bits") {
            head(xa_air_opt_loop_def_args(b, fx))
        } else {
            None
        };
        let hit = if ((d > 0) && al_truthy(&(xa_air_opt_licm_var_p(pa)))) {
            xa_air_opt_lv_find_bparam(lp[2], lp[0], fx[0], nth(1, pa))
        } else {
            None
        };
        let dm = (if (!hit.is_none()) { xa_air_opt_lv_mmt_dmd(head(hit), lp, fx) } else { (if ((d > 0) && (!pa.is_none()) && (xa_air_opt_loop_def_op(pa, fx) == "l.select")) { {
            let sa = xa_air_opt_loop_def_args(pa, fx);
            let cm = (if (xa_list_len(sa) == 3) { xa_air_opt_lv_mmt_cmp(nth(0, sa), fx) } else { None });
            if cm.is_none() {
                None
            } else {
                vec![nth(0, cm), nth(1, cm), nth(2, cm), nth(1, sa), nth(2, sa)]
            }
        } } else { None }) });
        if (!dm.is_none()) {
            xa_air_opt_lv_mmt_i32_dm(dm, d, lp, iv, fx)
        } else if (!hit.is_none()) {
            None
        } else {
            xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", 4, true, lp, iv, fx)
        }
    }
}

