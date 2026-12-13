// [Alien pure view (rust) | 237 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Normalizes an AIR opcode (string or symbol) to its string spelling.
pub fn xa_air_opt_licm_opstr(op: Val) -> Val {
    if stringp(op) {
        op
    } else {
        op.to_string()
    }
}

/// Linear string membership over a short constant list.
pub fn xa_air_opt_licm_str_in_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_air_opt_licm_str_in_p(s, tail(xs))
    }
}

/// Total, effect-free, non-trapping opcodes whose speculative execution in a preheader is always safe.
pub fn xa_air_opt_licm_pure_ops() -> Val {
    vec![
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.neg",
        "l.not",
        "l.mulh",
        "l.umulh",
        "l.select",
        "l.zext",
        "l.sext",
        "l.trunc",
        "l.val.bits",
        "l.fix.word",
        "l.fadd",
        "l.fsub",
        "l.fmul",
        "l.fdiv",
        "l.fsqrt",
        "l.ffloor",
        "l.fceil",
        "l.ftrunc",
        "l.fma",
        "l.fmsub",
        "l.fmin",
        "l.fmax",
        "l.cvt.i64.f64",
        "l.cvt.f64.i64",
        "l.cvt.f32.f64",
        "l.cvt.f64.f32",
        "l.bitcast",
        "l.popcnt",
        "l.clz",
        "l.ctz",
        "l.bswap",
        "l.rotr32",
        "l.ptr.add",
        "l.ptr.from.i64",
        "l.i64.to.ptr",
        "l.ptr.to.i64",
        "l.sym.addr",
        "h.const"
    ]
}

/// True when an AIR fact list proves a packed typed vector kind (whose +8 length word is immutable forever).
pub fn xa_air_opt_licm_pvec_kind_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) && (head(head(facts)) == "kind") && pairp(tail(head(facts)))) {
        let k = nth(1, head(facts));
        if ((k == "i64-vec") ||
            (k == "f64-vec") ||
            (k == "i32-vec") ||
            (k == "f32-vec") ||
            (k == "u8-vec")) {
            true
        } else {
            xa_air_opt_licm_pvec_kind_p(tail(facts))
        }
    } else {
        xa_air_opt_licm_pvec_kind_p(tail(facts))
    }
}

/// True when `l.tc.load` reads the immutable process-wide `sandbox` slot.
pub fn xa_air_opt_licm_sandbox_tc_p(op: Val, args: Val) -> Val {
    (
        (op == "l.tc.load") &&
        (
            pairp(args) &&
            (
                pairp(tail(args)) &&
                (al_eq(head(nth(1, args)), sym("imm-sym")) && ((nth(1, nth(1, args))).to_string() == "sandbox"))
            )
        )
    )
}

/// True when `l.load` reads an immutable length word: offset 3 (+8 untagged) of a `val` with proven packed-vector
/// kind, or offset 6 (+8 under the string tag) of a `val` with proven string kind.
pub fn xa_air_opt_licm_vec_len_args_p(args: Val, valtbl: Val) -> Val {
    if pairp(args) {
        if pairp(tail(args)) {
            if pairp(tail(tail(args))) {
                if al_eq(head(nth(0, args)), sym("imm-type")) {
                    if ((nth(1, nth(0, args))).to_string() == "i64") {
                        if al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) {
                            if al_eq(head(nth(2, args)), sym("imm-i")) {
                                if numberp(nth(1, nth(2, args))) {
                                    {
                                        let off = nth(1, nth(2, args));
                                        let facts = xa_air_opt_licm_facts_of(nth(1, nth(1, args)), valtbl);
                                        if (off == 3) {
                                            xa_air_opt_licm_pvec_kind_p(facts)
                                        } else if (off == 6) {
                                            xa_air_opt_licm_str_kind_p(facts)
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
}

/// True when an AIR fact list proves a string (whose +8 length word never changes once the object is a string).
pub fn xa_air_opt_licm_str_kind_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "kind") &&
        pairp(tail(head(facts))) &&
        (nth(1, head(facts)) == "string")) {
        true
    } else {
        xa_air_opt_licm_str_kind_p(tail(facts))
    }
}

/// Classifies an opcode as 'pure, 'div (traps only on a zero divisor), 'load (may fault), 'tc-load or nil.
pub fn xa_air_opt_licm_op_class(op: Val) -> Val {
    if al_truthy(&(xa_air_opt_licm_str_in_p(op, xa_air_opt_licm_pure_ops()))) {
        sym("pure")
    } else if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) {
        sym("div")
    } else if ((op == "l.load") || (op == "l.load.imm")) {
        sym("load")
    } else if (op == "l.tc.load") {
        sym("tc-load")
    } else {
        None
    }
}

/// Free re-tags that cost no machine work; like constants they move only to feed another hoisted instruction.
pub fn xa_air_opt_licm_free_op_p(op: Val) -> Val {
    ((op == "h.const") || ((op == "l.val.bits") || (op == "l.fix.word")))
}

/// True when an operand is an SSA variable reference.
pub fn xa_air_opt_licm_var_p(opnd: Val) -> Val {
    (pairp(opnd) && al_eq(head(opnd), sym("var")))
}

/// True when an operand list holds no SSA variable reference (an all-immediate constant computation).
pub fn xa_air_opt_licm_no_vars_p(args: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_licm_var_p(head(args)))) {
        None
    } else {
        xa_air_opt_licm_no_vars_p(tail(args))
    }
}

/// Bit mask of an integer type narrower than 64 bits, 0 for `i64` (full width) and -1 for any other type.
pub fn xa_air_opt_licm_width_mask(dty: Val) -> Val {
    if (dty == "i8") {
        255
    } else if (dty == "i16") {
        65535
    } else if (dty == "i32") {
        4294967295
    } else if (dty == "i64") {
        0
    } else {
        -1
    }
}

/// True when the divisor operand of a `dty` division is an integer immediate that stays non-zero after truncation
/// to the `dty` width (so `(i 256)` divides an `i8` by zero and is rejected). Non-integer types, float immediates
/// and narrow-type immediates outside +-2^32 are conservatively rejected.
pub fn xa_air_opt_licm_nonzero_imm_p(opnd: Val, dty: Val) -> Val {
    let mask = xa_air_opt_licm_width_mask(dty);
    let n = if (pairp(opnd) && al_eq(head(opnd), sym("imm-i")) && pairp(tail(opnd))) {
        nth(1, opnd)
    } else {
        None
    };
    if ((!numberp(n)) || f64p(n) || (mask == -1)) {
        None
    } else if (mask == 0) {
        (!(n == 0))
    } else if ((n < -4294967296) || (n > 4294967296)) {
        None
    } else {
        (!((n & mask) == 0))
    }
}

/// True when an item list (attributes, facts) contains a bare or keyed entry named `key`.
pub fn xa_air_opt_licm_tag_p(items: Val, key: Val) -> Val {
    if (!pairp(items)) {
        None
    } else if ((if pairp(head(items)) { head(head(items)) } else { head(items) }).to_string() == key) {
        true
    } else {
        xa_air_opt_licm_tag_p(tail(items), key)
    }
}

/// Fact list of an SSA value from the value table, or nil.
pub fn xa_air_opt_licm_facts_of(vn: Val, valtbl: Val) -> Val {
    let e = (if valtbl.is_none() { None } else { valtbl.get(vn) });
    if pairp(e) {
        nth(2, e)
    } else {
        None
    }
}

/// Type of an SSA value from the value table, or nil.
pub fn xa_air_opt_licm_type_of(vn: Val, valtbl: Val) -> Val {
    let e = (if valtbl.is_none() { None } else { valtbl.get(vn) });
    if pairp(e) {
        nth(1, e)
    } else {
        None
    }
}

/// True when every fact of `need` also appears in `have` (structural equality).
pub fn xa_air_opt_licm_facts_sub_p(need: Val, have: Val) -> Val {
    if need.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_list_has_eq_p(have, head(need)))) {
        xa_air_opt_licm_facts_sub_p(tail(need), have)
    } else {
        None
    }
}

/// True when a fact list proves its value a non-pointer word (fixnum, or tag 0 / tag 7 immediate).
pub fn xa_air_opt_licm_nonptr_facts_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (head(facts) == "fix") {
        true
    } else if (head(facts) == vec!["tag", 0]) {
        true
    } else if (head(facts) == vec!["tag", 7]) {
        true
    } else {
        xa_air_opt_licm_nonptr_facts_p(tail(facts))
    }
}

/// Fresh name `base` + `sfx` + n (n >= 0) not present in valtbl or the `taken` map.
pub fn xa_air_opt_licm_fresh(base: Val, sfx: Val, n: i64, valtbl: Val, taken: Val) -> Val {
    let cand = concat(base, concat(sfx, number_to_string(n)));
    if (valtbl.contains_key(cand) || taken.contains_key(cand)) {
        xa_air_opt_licm_fresh(base, sfx, al_wrap((n + 1)), valtbl, taken)
    } else {
        cand
    }
}

/// Fresh block name `pfx` + n not present in the block-name index.
pub fn xa_air_opt_licm_fresh_blk(pfx: Val, n: i64, blkidx: Val) -> Val {
    let cand = concat(pfx, number_to_string(n));
    if blkidx.contains_key(cand) {
        xa_air_opt_licm_fresh_blk(pfx, al_wrap((n + 1)), blkidx)
    } else {
        cand
    }
}

/// True when an instruction defines a word that is never a heap pointer: `l.fix.word`, or `h.const` of an integer
/// or nil immediate.
pub fn xa_air_opt_licm_nonptr_def_p(op: Val, args: Val) -> Val {
    if (op == "l.fix.word") {
        true
    } else if (op == "h.const") {
        let a = (if pairp(args) { head(args) } else { None });
        (pairp(a) && (al_eq(head(a), sym("imm-i")) || al_eq(head(a), sym("imm-nil"))))
    } else {
        None
    }
}

/// True when some id in a successor list is at or before block `b` (every CFG cycle has such an edge).
pub fn xa_air_opt_licm_any_le_p(ss: Val, b: i64) -> Val {
    if ss.is_none() {
        None
    } else if (head(ss) <= b) {
        true
    } else {
        xa_air_opt_licm_any_le_p(tail(ss), b)
    }
}

/// Cheap necessary condition for a natural loop: some terminator edge retreats in block order.
pub fn xa_air_opt_licm_has_retreat_p(blocks: Val, b: i64, nb: i64, blkidx: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_opt_licm_any_le_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b))) {
        true
    } else {
        xa_air_opt_licm_has_retreat_p(blocks, al_wrap((b + 1)), nb, blkidx)
    }
}

/// Adds the backedges `b -> s` (s dominates b) of one block to the header -> latches map.
pub fn xa_air_opt_licm_be_succs(ss: Val, b: Val, idom: Val, hm: Val) -> Val {
    if ss.is_none() {
        hm
    } else if al_truthy(&(xa_air_v_dom_p(head(ss), b, idom))) {
        let h = head(ss);
        xa_air_opt_licm_be_succs(tail(ss), b, idom, map_put(hm, h, cons(b, hm.get(h))))
    } else {
        xa_air_opt_licm_be_succs(tail(ss), b, idom, hm)
    }
}

/// Collects the header -> latches map over all reachable blocks in RPO.
pub fn xa_air_opt_licm_backedges(rpo: Val, blocks: Val, blkidx: Val, idom: Val, hm: Val) -> Val {
    if rpo.is_none() {
        hm
    } else {
        let b = head(rpo);
        xa_air_opt_licm_backedges(tail(rpo), blocks, blkidx, idom, xa_air_opt_licm_be_succs(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b, idom, hm))
    }
}

/// Loop headers in reverse RPO, so inner loops are processed before the loops that contain them.
pub fn xa_air_opt_licm_headers(rpo: Val, hm: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else if hm.contains_key(head(rpo)) {
        xa_air_opt_licm_headers(tail(rpo), hm, cons(head(rpo), acc))
    } else {
        xa_air_opt_licm_headers(tail(rpo), hm, acc)
    }
}

/// Pushes the reachable predecessors of a block onto a worklist.
pub fn xa_air_opt_licm_push_preds(ps: Val, rn: Val, wl: Val) -> Val {
    if ps.is_none() {
        wl
    } else if rn.contains_key(head(ps)) {
        xa_air_opt_licm_push_preds(tail(ps), rn, cons(head(ps), wl))
    } else {
        xa_air_opt_licm_push_preds(tail(ps), rn, wl)
    }
}

/// Grows a loop body backwards from its latches, stopping at blocks already in the body (the header first).
pub fn xa_air_opt_licm_body_wl(wl: Val, body: Val, preds_m: Val, rn: Val) -> Val {
    if wl.is_none() {
        body
    } else if body.contains_key(head(wl)) {
        xa_air_opt_licm_body_wl(tail(wl), body, preds_m, rn)
    } else {
        let b = head(wl);
        xa_air_opt_licm_body_wl(xa_air_opt_licm_push_preds(preds_m.get(b), rn, tail(wl)), map_put(body, b, true), preds_m, rn)
    }
}

/// Body blocks in RPO order.
pub fn xa_air_opt_licm_body_order(rpo: Val, body: Val, acc: Val) -> Val {
    if rpo.is_none() {
        reverse(acc)
    } else if body.contains_key(head(rpo)) {
        xa_air_opt_licm_body_order(tail(rpo), body, cons(head(rpo), acc))
    } else {
        xa_air_opt_licm_body_order(tail(rpo), body, acc)
    }
}

/// Predecessors of the header that lie outside the loop body (reachable or not).
pub fn xa_air_opt_licm_outside_preds(ps: Val, body: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if body.contains_key(head(ps)) {
        xa_air_opt_licm_outside_preds(tail(ps), body, acc)
    } else {
        xa_air_opt_licm_outside_preds(tail(ps), body, cons(head(ps), acc))
    }
}

/// Folds one opcode into a loop summary `(sp mem bar call)`: safepoint/alloc, memory write/call/volatile, region
/// barrier, and any call (including the safepoint-free raw C calls, which still clobber every caller-saved register).
/// A three-element summary (the counted-loop pass's) reads its missing `call` slot as nil.
pub fn xa_air_opt_licm_sum_op(op: Val, sum_2: Val) -> Val {
    let info = xa_air_op_info(op);
    let call = al_or(
        nth(3, sum_2),
        || (
            (op.len() >= 4) &&
            (
                (al_at(op, 0) == 99) &&
                ((al_at(op, 1) == 97) && ((al_at(op, 2) == 108) && (al_at(op, 3) == 108)))
            )
        )
    );
    if info.is_none() {
        vec![nth(0, sum_2), nth(1, sum_2), true, call]
    } else {
        let eff = nth(4, info);
        let fl = nth(5, info);
        let sp = ((!((fl & 1) == 0)) || (!((eff & 28) == 0)));
        let mem = ((!((eff & 130) == 0)) || (!((fl & 514) == 0)));
        let bar = (!((fl & 480) == 0));
        vec![
            (if al_truthy(&(sp)) { sp } else { nth(0, sum_2) }),
            (if al_truthy(&(mem)) { mem } else { nth(1, sum_2) }),
            (if al_truthy(&(bar)) { bar } else { nth(2, sum_2) }),
            call
        ]
    }
}

/// Folds every instruction of one block into a loop summary (`rt_w1d_hash_seed` is an inline pure read).
pub fn xa_air_opt_licm_sum_insts(insts: Val, i: i64, n: i64, sum_2: Val) -> Val {
    if (i >= n) {
        sum_2
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        xa_air_opt_licm_sum_insts(insts, al_wrap((i + 1)), n, if ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_hash_seed")) {
            sum_2
        } else {
            xa_air_opt_licm_sum_op(op, sum_2)
        })
    }
}

/// Summary `(sp mem bar call hot-call)` of all loop body blocks; a terminator with effects counts as a barrier, and
/// `hot-call` marks a call outside the `cold` blocks (whose calls save the caller-saved registers around themselves).
pub fn xa_air_opt_licm_summary(bids: Val, bm: Val, blocks: Val, sum_2: Val) -> Val {
    if bids.is_none() {
        sum_2
    } else {
        let b = head(bids);
        let insts = bm.get(b);
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let tinfo = if term.is_none() {
            None
        } else {
            xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(term)))
        };
        let tbar = (tinfo.is_none() || (!(nth(4, tinfo) == 0)));
        let s1 = xa_air_opt_licm_sum_insts(insts, 0, insts.len(), vec![nth(0, sum_2), nth(1, sum_2), nth(2, sum_2), None]);
        let hot = al_or(
            nth(4, sum_2),
            || if al_truthy(&(nth(3, s1))) {
                (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")))))
            } else {
                None
            }
        );
        xa_air_opt_licm_summary(tail(bids), bm, blocks, vec![
            nth(0, s1),
            nth(1, s1),
            (if al_truthy(&(tbar)) { tbar } else { nth(2, s1) }),
            al_or(nth(3, sum_2), || nth(3, s1)),
            hot
        ])
    }
}

/// Edge-argument lists of every `blk-ref` / `sw-arm` operand of a terminator that targets block `hname`.
pub fn xa_air_opt_licm_refs_to(args: Val, hname: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        let r = (if (pairp(a) && al_eq(head(a), sym("blk-ref"))) { a } else { (if (pairp(a) && al_eq(head(a), sym("sw-arm"))) { nth(2, a) } else { None }) });
        if (pairp(r) && al_eq(head(r), sym("blk-ref")) && (nth(1, r) == hname)) {
            xa_air_opt_licm_refs_to(tail(args), hname, cons(nth(2, r), acc))
        } else {
            xa_air_opt_licm_refs_to(tail(args), hname, acc)
        }
    }
}

/// Edge-argument lists of every edge from the blocks `bids` into the header `hname`.
pub fn xa_air_opt_licm_edge_args(bids: Val, blocks: Val, hname: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, head(bids)));
        xa_air_opt_licm_edge_args(tail(bids), blocks, hname, (if term.is_none() { acc } else { xa_air_opt_licm_refs_to(xa_air_term_args(term), hname, acc) }))
    }
}

/// True when argument `k` of every edge-argument list is exactly the variable `pname`.
pub fn xa_air_opt_licm_all_pass_p(arg_lists: Val, k: i64, pname: Val) -> Val {
    if arg_lists.is_none() {
        true
    } else if (nth(k, head(arg_lists)) == vec![sym("var"), pname]) {
        xa_air_opt_licm_all_pass_p(tail(arg_lists), k, pname)
    } else {
        None
    }
}

/// True when argument `k` of every edge-argument list equals the operand `x`.
pub fn xa_air_opt_licm_all_same_p(arg_lists: Val, k: i64, x: Val) -> Val {
    if arg_lists.is_none() {
        true
    } else if (nth(k, head(arg_lists)) == x) {
        xa_air_opt_licm_all_same_p(tail(arg_lists), k, x)
    } else {
        None
    }
}

/// Maps each header parameter that every latch passes back unchanged to its preheader value: the variable on every
/// preheader edge (same type, facts holding at `pre`), or the parameter itself for a new entry preheader.
pub fn xa_air_opt_licm_inv_params(params: Val, k: i64, latch_args: Val, pre_args: Val, entry_p: Val, pre: Val, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val, ps: Val) -> Val {
    if params.is_none() {
        ps
    } else {
        let p = head(params);
        let pn = nth(0, p);
        let pass = xa_air_opt_licm_all_pass_p(latch_args, k, pn);
        let x = (if (!al_truthy(&(pass))) { None } else { (if al_truthy(&(entry_p)) { vec![sym("var"), pn] } else { (if pre_args.is_none() { None } else { nth(k, head(pre_args)) }) }) });
        let ok = if (!x.is_none()) {
            if al_truthy(&(entry_p)) {
                entry_p
            } else {
                if al_truthy(&(xa_air_opt_licm_var_p(x))) {
                    if al_truthy(&(xa_air_opt_licm_all_same_p(pre_args, k, x))) {
                        if (xa_air_opt_licm_type_of(nth(1, x), valtbl) == nth(1, p)) {
                            xa_air_opt_licm_facts_at_pre_p(nth(2, p), nth(1, x), pre, blocks, blkidx, preds_m, idom, valtbl)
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
        };
        xa_air_opt_licm_inv_params(tail(params), al_wrap((k + 1)), latch_args, pre_args, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl, (if al_truthy(&(ok)) { map_put(ps, pn, x) } else { ps }))
    }
}

/// Loop context: (vec body hoist-overrides param-subst valtbl blocks sp mem jump-p merged blkidx call hot-call), where
/// `merged` maps every hoisted duplicate merged so far (section 6b) to the operand of the copy that replaced it, `call`
/// marks a loop with any call and `hot-call` one with a call outside its `cold` blocks.
/// Loop context with optional immutable-string in-bounds context `cstr-cx` (`(cons ib-m slen-m)`).
pub fn xa_air_opt_licm_mk_cx_ex(body: Val, ovr: Val, ps: Val, valtbl: Val, blocks: Val, sp: Val, mem: Val, jump_p: Val, merged: Val, blkidx: Val, call: Val, hot_call: Val, cstr_cx: Val) -> Val {
    vec![body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call, cstr_cx]
}

pub fn xa_air_opt_licm_mk_cx(body: Val, ovr: Val, ps: Val, valtbl: Val, blocks: Val, sp: Val, mem: Val, jump_p: Val, merged: Val, blkidx: Val, call: Val, hot_call: Val) -> Val {
    vec![body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call, None]
}

/// Name `vn` resolved through the merged-duplicate map (at most 64 hops, as xa-air-opt-subst-resolve).
pub fn xa_air_opt_licm_resolve(vn: Val, merged: Val, k: i64) -> Val {
    if ((k >= 64) || (!merged.contains_key(vn))) {
        vn
    } else {
        xa_air_opt_licm_resolve(nth(1, merged.get(vn)), merged, al_wrap((k + 1)))
    }
}

/// True when a block parameter list declares `vn`.
pub fn xa_air_opt_licm_param_has_p(params: Val, vn: Val) -> Val {
    if params.is_none() {
        None
    } else if (nth(0, head(params)) == vn) {
        true
    } else {
        xa_air_opt_licm_param_has_p(tail(params), vn)
    }
}

/// Validated definition site `(blk inst-or-nil)` of `vn`: the value-table coordinates, accepted only when the
/// parameter list or instruction found there in the original blocks really defines `vn`; nil otherwise.
pub fn xa_air_opt_licm_site(vn: Val, valtbl: Val, blocks: Val) -> Val {
    let e = (if valtbl.is_none() { None } else { valtbl.get(vn) });
    if (!(pairp(e) &&
        numberp(nth(3, e)) &&
        numberp(nth(4, e)) &&
        (nth(3, e) >= 0) &&
        (nth(3, e) < blocks.len()))) {
        None
    } else {
        let blk = al_vec_ref(blocks, nth(3, e));
        let i = nth(4, e);
        if (i < 0) {
            if al_truthy(&(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), vn))) {
                vec![nth(3, e), None]
            } else {
                None
            }
        } else if (i >= xa_air_blk_insts(blk).len()) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(blk), i);
            if al_truthy(&(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(ins), vn))) {
                vec![nth(3, e), ins]
            } else {
                None
            }
        }
    }
}

/// Defining block of `vn`: the preheader it was hoisted into, else its validated site, else nil (loop variant).
pub fn xa_air_opt_licm_dblk(vn: Val, cx: Val) -> Val {
    if cx[1].contains_key(vn) {
        cx[1].get(vn)
    } else {
        let site = xa_air_opt_licm_site(vn, cx[3], cx[4]);
        if site.is_none() {
            None
        } else {
            nth(0, site)
        }
    }
}

/// True when `vn` is defined outside the loop body.
pub fn xa_air_opt_licm_outside_p(vn: Val, cx: Val) -> Val {
    let db = xa_air_opt_licm_dblk(vn, cx);
    (numberp(db) && (!cx[0].contains_key(db)))
}

/// True when the instruction defining `vn` yields a non-pointer word (see xa-air-opt-licm-nonptr-def-p).
pub fn xa_air_opt_licm_nonptr_vn_p(vn: Val, cx: Val) -> Val {
    let site = xa_air_opt_licm_site(vn, cx[3], cx[4]);
    let ins = (if site.is_none() { None } else { nth(1, site) });
    if (!ins.is_none()) {
        xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
    } else {
        None
    }
}

/// Rewrites one operand through the merged-duplicate and invariant-parameter maps, or returns 'no when it is not
/// loop invariant.
pub fn xa_air_opt_licm_map_opnd(a: Val, cx: Val, sel: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_licm_var_p(a)))) {
        a
    } else {
        let vn0 = nth(1, a);
        let merged = cx[8];
        let vn = (if (merged.len() == 0) { vn0 } else { xa_air_opt_licm_resolve(vn0, merged, 0) });
        let a1 = (if al_eq(vn, vn0) { a } else { vec![sym("var"), vn] });
        let ps = cx[2];
        if ps.contains_key(vn) {
            ps.get(vn)
        } else if sel.contains_key(vn) {
            a1
        } else if al_truthy(&(xa_air_opt_licm_outside_p(vn, cx))) {
            a1
        } else {
            sym("no")
        }
    }
}

/// Rewrites an operand list for the preheader, or returns 'no when any operand varies inside the loop.
pub fn xa_air_opt_licm_map_args(args: Val, cx: Val, sel: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let m = xa_air_opt_licm_map_opnd(head(args), cx, sel);
        if al_eq(m, sym("no")) {
            sym("no")
        } else {
            xa_air_opt_licm_map_args(tail(args), cx, sel, cons(m, acc))
        }
    }
}

/// True when every `len-of` fact names a value available in the preheader.
pub fn xa_air_opt_licm_facts_ok_p(facts: Val, cx: Val, sel: Val) -> Val {
    if facts.is_none() {
        true
    } else if (pairp(head(facts)) && (head(head(facts)) == "len-of")) {
        let vn = nth(1, head(facts));
        if (sel.contains_key(vn) ||
            (al_truthy(&(xa_air_opt_licm_outside_p(vn, cx))) && (!cx[2].contains_key(vn)))) {
            xa_air_opt_licm_facts_ok_p(tail(facts), cx, sel)
        } else {
            None
        }
    } else {
        xa_air_opt_licm_facts_ok_p(tail(facts), cx, sel)
    }
}

/// True when an operand of type `val` is a proven non-pointer, so its raw bits survive a moving GC.
pub fn xa_air_opt_licm_stable_p(orig: Val, mapped: Val, cx: Val) -> Val {
    let valtbl = cx[3];
    if (!al_truthy(&(xa_air_opt_licm_var_p(mapped)))) {
        true
    } else {
        if (!(xa_air_opt_licm_type_of(nth(1, mapped), valtbl) == "val")) {
            true
        } else {
            al_or(
                xa_air_opt_licm_nonptr_vn_p(nth(1, mapped), cx),
                || al_or(
                    xa_air_opt_licm_nonptr_vn_p(nth(1, orig), cx),
                    || al_or(
                        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, orig), valtbl)),
                        || xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, mapped), valtbl))
                    )
                )
            )
        }
    }
}

/// True when every original/mapped operand pair is GC-stable (see xa-air-opt-licm-stable-p).
pub fn xa_air_opt_licm_all_stable_p(origs: Val, mapped: Val, cx: Val) -> Val {
    if origs.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_licm_stable_p(head(origs), head(mapped), cx))) {
        xa_air_opt_licm_all_stable_p(tail(origs), tail(mapped), cx)
    } else {
        None
    }
}

/// True when the opcode class and loop summary allow executing the instruction once in the preheader.
pub fn xa_air_opt_licm_class_ok_p(cls: Val, args: Val, dty: Val, cx: Val, prefix_ok: Val) -> Val {
    if al_eq(cls, sym("pure")) {
        true
    } else if al_eq(cls, sym("div")) {
        if pairp(args) {
            (if pairp(tail(args)) { xa_air_opt_licm_nonzero_imm_p(nth(1, args), dty) } else { None })
        } else {
            None
        }
    } else if al_eq(cls, sym("load")) {
        if al_truthy(&(prefix_ok)) {
            (if al_truthy(&(cx[7])) { ((!al_truthy(&(cx[5]))) && (!al_truthy(&(cx[6])))) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// The preheader copy of a loop-invariant instruction (operands rewritten through invariant parameters), or nil.
/// The cheap destination test runs before the opcode classification.
pub fn xa_air_opt_licm_cand(ins: Val, cx: Val, sel: Val, prefix_ok: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { head(dsts) } else { None });
    let dty = (if pairp(d0) { nth(1, d0) } else { None });
    if ((!stringp(dty)) || (dty == "b1") || ((dty == "ptr") && al_truthy(&(cx[5])))) {
        None
    } else {
        xa_air_opt_licm_cand_op(ins, dsts, dty, xa_air_opt_licm_opstr(xa_air_inst_op(ins)), cx, sel, prefix_ok)
    }
}

/// Second half of xa-air-opt-licm-cand for a single-result, non-`b1` instruction with opcode string `op`.
/// Also hoists `(l.tc.load i64 sandbox)` when the loop has no non-nogc calls (so sandbox mode cannot toggle),
/// and immutable length words (xa-air-opt-licm-vec-len-args-p) of invariant packed vectors and strings: from the
/// header's load prefix, or from any block of a loop without calls outside its cold blocks (across a hot call the
/// moved length would only trade the load from the object for a reload of its spill slot).
pub fn xa_air_opt_licm_cand_op(ins: Val, dsts: Val, dty: Val, op: Val, cx: Val, sel: Val, prefix_ok: Val) -> Val {
    let cls = xa_air_opt_licm_op_class(op);
    let args = xa_air_inst_args(ins);
    let hs_p = (
        (op == "call.rt") &&
        (
            (dty == "i64") &&
            ((xa_list_len(args) == 1) && (xa_air_v_callee_name(args) == "rt_w1d_hash_seed"))
        )
    );
    let sb_p = if (!al_truthy(&(cx[5]))) {
        (if al_eq(cls, sym("tc-load")) { xa_air_opt_licm_sandbox_tc_p(op, args) } else { None })
    } else {
        None
    };
    let vl_p = if (op == "l.load") {
        if (dty == "i64") {
            if al_truthy(&(xa_air_opt_licm_vec_len_args_p(args, cx[3]))) {
                (
                    (!al_truthy(&(cx[11]))) ||
                    (
                        (xa_list_len(args) == 3) &&
                        (al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, args)) == 6))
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
    };
    let clx_p = if (op == "l.loadx") {
        if (dty == "i8") {
            if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile"))))) {
                xa_air_opt_licm_cstr_loadx_ok_p(args, cx)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if ((cls.is_none() && (!al_truthy(&(hs_p))) && (!al_truthy(&(clx_p)))) ||
        ((!al_truthy(&(hs_p))) &&
            (!al_truthy(&(sb_p))) &&
            (!al_truthy(&(vl_p))) &&
            (!al_truthy(&(clx_p))) &&
            (!(al_truthy(&(xa_air_opt_licm_class_ok_p(cls, args, dty, cx, prefix_ok)))))) ||
        (!(al_truthy(&(xa_air_opt_licm_facts_ok_p(xa_air_inst_facts(ins), cx, sel)))))) {
        None
    } else {
        let nargs = xa_air_opt_licm_map_args(args, cx, sel, None);
        if al_eq(nargs, sym("no")) {
            None
        } else if (al_truthy(&(vl_p)) &&
            (!(al_truthy(&(xa_air_opt_licm_vec_len_args_p(nargs, cx[3]))))) &&
            (!(cx[2].contains_key(nth(1, nth(1, args)))))) {
            None
        } else if ((!al_truthy(&(hs_p))) &&
            (!al_truthy(&(sb_p))) &&
            (!al_truthy(&(vl_p))) &&
            (!al_truthy(&(clx_p))) &&
            al_truthy(&(cx[5])) &&
            (!(dty == "val")) &&
            (!(al_truthy(&(xa_air_opt_licm_all_stable_p(args, nargs, cx)))))) {
            None
        } else {
            xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                nargs,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        }
    }
}

/// True when an instruction cannot fault or have effects, so a later header load may still be hoisted past it.
pub fn xa_air_opt_licm_prefix_safe_p(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let info = xa_air_op_info(op);
    (
        (!info.is_none()) &&
        ((nth(4, info) == 0) && (!(al_eq(xa_air_opt_licm_op_class(op), sym("load")))))
    )
}

/// Walks one body block's instructions, collecting preheader copies of invariant instructions in order.
/// State `st` is (list sel-rev sel-set want-set late-set); `skip-p` marks a cold block (only constant computations
/// considered). `want-set` collects the `f64` constants that move on their own (xa-air-opt-licm-fconst-p) out of a
/// non-cold block of a loop without calls or safepoints, `late-set` the length loads moved from outside the header's
/// load prefix; both kinds are optional under the register budget (xa-air-opt-licm-budget).
pub fn xa_air_opt_licm_sel_insts(insts: Val, i: i64, n: i64, cx: Val, st: Val, prefix_ok: Val, skip_p: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let const_p = xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins));
        let c = if (al_truthy(&(skip_p)) && (!al_truthy(&(const_p)))) {
            None
        } else {
            xa_air_opt_licm_cand(ins, cx, nth(1, st), prefix_ok)
        };
        let dn = (if c.is_none() { None } else { nth(0, head(xa_air_inst_dsts(ins))) });
        let want = xa_air_opt_licm_want_p(c, skip_p, cx);
        let late = (
            (!c.is_none()) &&
            (
                (!al_truthy(&(prefix_ok))) &&
                al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(c))), sym("load"))
            )
        );
        let st1 = if c.is_none() {
            st
        } else {
            vec![
                cons(c, nth(0, st)),
                map_put(nth(1, st), dn, true),
                (if al_truthy(&(want)) { map_put(nth(2, st), dn, true) } else { nth(2, st) }),
                (if al_truthy(&(late)) { map_put(nth(3, st), dn, true) } else { nth(3, st) })
            ]
        };
        let pok = if al_truthy(&(prefix_ok)) {
            (if (!c.is_none()) { true } else { xa_air_opt_licm_prefix_safe_p(ins) })
        } else {
            None
        };
        xa_air_opt_licm_sel_insts(insts, al_wrap((i + 1)), n, cx, st1, pok, skip_p)
    }
}

/// True for an `f64` constant materialization `(l.bitcast (type f64) (i bits))`: a two-instruction immediate load on
/// x86-64 (`movabs` + `movq`) that a loop repeats on every iteration unless it moves to the preheader.
pub fn xa_air_opt_licm_fconst_p(ins: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    if pairp(dsts) {
        if (nth(1, head(dsts)) == "f64") {
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.bitcast") {
                xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins))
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

/// Walks the loop body in RPO; only the header starts with an open load prefix.
pub fn xa_air_opt_licm_sel_blks(bids: Val, hdr: Val, bm: Val, blocks: Val, cx: Val, st: Val) -> Val {
    if bids.is_none() {
        st
    } else {
        let b = head(bids);
        let insts = bm.get(b);
        let cold = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold");
        xa_air_opt_licm_sel_blks(tail(bids), hdr, bm, blocks, cx, xa_air_opt_licm_sel_insts(insts, 0, insts.len(), cx, st, (b == hdr), cold))
    }
}

/// Adds the variable operands of an instruction to a name set.
pub fn xa_air_opt_licm_add_uses(args: Val, need: Val) -> Val {
    if args.is_none() {
        need
    } else if al_truthy(&(xa_air_opt_licm_var_p(head(args)))) {
        xa_air_opt_licm_add_uses(tail(args), map_put(need, nth(1, head(args)), true))
    } else {
        xa_air_opt_licm_add_uses(tail(args), need)
    }
}

/// Adds the variables named by `len-of` facts to a name set (a hoisted fact must keep its referent dominating it).
pub fn xa_air_opt_licm_add_fact_uses(facts: Val, need: Val) -> Val {
    if facts.is_none() {
        need
    } else if (pairp(head(facts)) && (head(head(facts)) == "len-of") && pairp(tail(head(facts)))) {
        xa_air_opt_licm_add_fact_uses(tail(facts), map_put(need, nth(1, head(facts)), true))
    } else {
        xa_air_opt_licm_add_fact_uses(tail(facts), need)
    }
}

/// Cost filter over the selection in reverse order (users before defs): constants and free re-tags stay only when a
/// kept instruction uses them as an operand or `len-of` fact, or when they are wanted on their own (`want`, see
/// xa-air-opt-licm-sel-insts). Loads are never free, since dropping one would let a later kept load move ahead of it.
/// Returns the kept instructions in original order.
pub fn xa_air_opt_licm_keep(sel_rev: Val, need: Val, acc: Val, want: Val) -> Val {
    if sel_rev.is_none() {
        acc
    } else {
        let ins = head(sel_rev);
        let args = xa_air_inst_args(ins);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let dn = nth(0, head(xa_air_inst_dsts(ins)));
        let free = if (!(al_eq(xa_air_opt_licm_op_class(op), sym("load")))) {
            if (!(al_eq(xa_air_opt_licm_op_class(op), sym("tc-load")))) {
                if al_truthy(&(al_or(xa_air_opt_licm_no_vars_p(args), || xa_air_opt_licm_free_op_p(op)))) {
                    (!want.contains_key(dn))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (al_truthy(&(free)) && (!need.contains_key(dn))) {
            xa_air_opt_licm_keep(tail(sel_rev), need, acc, want)
        } else {
            xa_air_opt_licm_keep(tail(sel_rev), xa_air_opt_licm_add_fact_uses(xa_air_inst_facts(ins), xa_air_opt_licm_add_uses(args, need)), cons(ins, acc), want)
        }
    }
}

/// Copies the instructions of a block whose single destination is not in the hoisted set.
pub fn xa_air_opt_licm_drop_insts(insts: Val, i: i64, n: i64, hs: Val, acc: Val, changed: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(changed)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            insts
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let hit = (pairp(dsts) && (tail(dsts).is_none() && hs.contains_key(nth(0, head(dsts)))));
        xa_air_opt_licm_drop_insts(insts, al_wrap((i + 1)), n, hs, (if al_truthy(&(hit)) { acc } else { cons(ins, acc) }), (if al_truthy(&(changed)) { changed } else { hit }))
    }
}

/// Removes hoisted instructions from every body block in the block -> instructions map.
pub fn xa_air_opt_licm_drop_blks(bids: Val, bm: Val, hs: Val) -> Val {
    if bids.is_none() {
        bm
    } else {
        let insts = bm.get(head(bids));
        xa_air_opt_licm_drop_blks(tail(bids), map_put(bm, head(bids), xa_air_opt_licm_drop_insts(insts, 0, insts.len(), hs, None, None)), hs)
    }
}

/// Appends a list to the elements of a vector, returning a new vector.
pub fn xa_air_opt_licm_vec_append(v: Val, i: i64, n: i64, tail_2: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(xa_rev_prepend(acc, tail_2))
    } else {
        xa_air_opt_licm_vec_append(v, al_wrap((i + 1)), n, tail_2, cons(al_vec_ref(v, i), acc))
    }
}

/// Loop analysis for header `h` (9-arg wrapper without dominator-guard fact recovery).
pub fn xa_air_opt_licm_loop_info(h: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, bm: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, None, bm, blocks, blkidx, valtbl)
}

/// Loop analysis for header `h` with dominator tree `idom`: `(body bids pre ps sp mem call hot-call)`.
pub fn xa_air_opt_licm_loop_info_dom(h: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, idom: Val, bm: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let body = xa_air_opt_licm_body_wl(hm.get(h), map_put(HashMap::new(), h, true), preds_m, rn);
    let bids = xa_air_opt_licm_body_order(rpo, body, None);
    let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
    let entry_p = (h == 0);
    let pre = (if al_truthy(&(entry_p)) { (if outs.is_none() { sym("entry") } else { None }) } else { (if (pairp(outs) && tail(outs).is_none()) { head(outs) } else { None }) });
    let sum_2 = xa_air_opt_licm_summary(bids, bm, blocks, vec![None, None, None, None, None]);
    let hblk = al_vec_ref(blocks, h);
    let hname = xa_air_blk_name(hblk);
    let latch_args = xa_air_opt_licm_edge_args(hm.get(h), blocks, hname, None);
    let pre_args = (if numberp(pre) { xa_air_opt_licm_edge_args(vec![pre], blocks, hname, None) } else { None });
    let ps = if (pre.is_none() || al_truthy(&(nth(2, sum_2)))) {
        HashMap::new()
    } else {
        xa_air_opt_licm_inv_params(xa_air_blk_params(hblk), 0, latch_args, pre_args, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl, HashMap::new())
    };
    vec![
        body,
        bids,
        (if al_truthy(&(nth(2, sum_2))) { None } else { pre }),
        ps,
        nth(0, sum_2),
        nth(1, sum_2),
        nth(3, sum_2),
        nth(4, sum_2)
    ]
}

/// True when the preheader's terminator is an unconditional `jump` (so its only successor is the header).
pub fn xa_air_opt_licm_pre_jump_p(pre: Val, blocks: Val) -> Val {
    if al_eq(pre, sym("entry")) {
        true
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, pre));
        ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "jump"))
    }
}

/// True when any instruction in list `xs` references SSA var `vn`.
// local
fn xa_air_opt_licm_list_uses_p(xs: Val, vn: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_air_opt_licm_args_use_p(xa_air_inst_args(head(xs)), vn))) {
        true
    } else {
        xa_air_opt_licm_list_uses_p(tail(xs), vn)
    }
}

/// True when operand list `args` mentions SSA var `vn`.
// local
fn xa_air_opt_licm_args_use_p(args: Val, vn: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(args)))) && (nth(1, head(args)) == vn)) {
        true
    } else {
        xa_air_opt_licm_args_use_p(tail(args), vn)
    }
}

/// Appends `kept` to preheader vector `pv`, placing it before a final `b1` compare that feeds `blk`'s `br` so
/// backend `cmp + br` fusion is never split by hoisted instructions.
// local
fn xa_air_opt_licm_append_pre(pv: Val, blk: Val, kept: Val) -> Val {
    let n = pv.len();
    let tm = xa_air_blk_term(blk);
    let br_var = if ((n > 0) &&
            (!tm.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") &&
            pairp(xa_air_term_args(tm)) &&
            al_truthy(&(xa_air_opt_licm_var_p(head(xa_air_term_args(tm)))))) {
        nth(1, head(xa_air_term_args(tm)))
    } else {
        None
    };
    let last = (if br_var.is_none() { None } else { al_vec_ref(pv, al_wrap((n - 1))) });
    let ldsts = (if last.is_none() { None } else { xa_air_inst_dsts(last) });
    let keep_last = (
        (!br_var.is_none()) &&
        (
            pairp(ldsts) &&
            (
                tail(ldsts).is_none() &&
                (
                    (nth(0, head(ldsts)) == br_var) &&
                    (
                        ((nth(1, head(ldsts))).to_string() == "b1") &&
                        (!(al_truthy(&(xa_air_opt_licm_list_uses_p(kept, br_var)))))
                    )
                )
            )
        )
    );
    if al_truthy(&(keep_last)) {
        xa_air_opt_licm_vec_append(pv, 0, al_wrap((n - 1)), xa_append_fast(kept, vec![last]), None)
    } else {
        xa_air_opt_licm_vec_append(pv, 0, n, kept, None)
    }
}

/// Processes one loop. State `gs` is (vec bm overrides entry-hoisted count merged); returns the updated state.
pub fn xa_air_opt_licm_one(h: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, idom: Val, blocks: Val, blkidx: Val, valtbl: Val, gs: Val) -> Val {
    let bm = gs[0];
    let dm = gs[1];
    let li = xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, idom, bm, blocks, blkidx, valtbl);
    let pre = nth(2, li);
    if pre.is_none() {
        gs
    } else {
        let cstr_cx = xa_air_opt_licm_cstr_ctx(pre, nth(1, li), preds_m, blocks, bm);
        let cx = xa_air_opt_licm_mk_cx_ex(nth(0, li), dm, nth(3, li), valtbl, blocks, nth(4, li), nth(5, li), xa_air_opt_licm_pre_jump_p(pre, blocks), gs[4], blkidx, nth(6, li), nth(7, li), cstr_cx);
        let st = xa_air_opt_licm_sel_blks(nth(1, li), h, bm, blocks, cx, vec![None, HashMap::new(), HashMap::new(), HashMap::new()]);
        let kept = xa_air_opt_licm_keep(nth(0, st), HashMap::new(), None, nth(2, st));
        if kept.is_none() {
            gs
        } else {
            let dd = xa_air_opt_licm_dedupe(kept, HashMap::new(), HashMap::new(), HashMap::new(), None);
            let nomv = if (gs.len() > 5) {
                (if al_truthy(&(gs[5])) { (!al_truthy(&(cx[11]))) } else { None })
            } else {
                None
            };
            let late1 = if al_truthy(&(nomv)) {
                xa_air_opt_licm_drop_vl_late(nth(0, dd), nth(3, st), cx[3])
            } else {
                nth(3, st)
            };
            xa_air_opt_licm_commit(pre, nth(1, li), dd, xa_air_opt_licm_optional(nth(0, dd), nth(2, st), late1), bm, cx, gs)
        }
    }
}

/// Removes immutable vector/string length loads from the optional `late` set in call-free `sv-nomv` loops.
// local
fn xa_air_opt_licm_drop_vl_late(insts: Val, late: Val, valtbl: Val) -> Val {
    if (insts.is_none() || (late.len() == 0)) {
        late
    } else {
        let ins = head(insts);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if pairp(ds) { nth(0, head(ds)) } else { None });
        let is_vl = if (!dn.is_none()) {
            if late.contains_key(dn) {
                if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.load") {
                    xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_air_opt_licm_drop_vl_late(tail(insts), (if al_truthy(&(is_vl)) { map_del(late, dn) } else { late }), valtbl)
    }
}

/// Names of the optional moves of a deduplicated kept list: the new-kind length loads (`late`) and the wanted `f64`
/// constants (`want`) that no other kept instruction reads (after merging, so a constant whose duplicate is read is
/// not optional), i.e. those the original cost model would have left in the loop.
pub fn xa_air_opt_licm_optional(kept: Val, want: Val, late: Val) -> Val {
    let need = xa_air_opt_licm_need_set(kept, HashMap::new());
    xa_air_opt_licm_optional_loop(map_keys(want), need, if (late.len() == 0) {
        HashMap::new()
    } else {
        xa_air_opt_licm_name_set(map_keys(late), HashMap::new())
    })
}

/// Adds every wanted constant not in `need` to the optional set.
pub fn xa_air_opt_licm_optional_loop(ws: Val, need: Val, opt: Val) -> Val {
    if ws.is_none() {
        opt
    } else if need.contains_key(head(ws)) {
        xa_air_opt_licm_optional_loop(tail(ws), need, opt)
    } else {
        xa_air_opt_licm_optional_loop(tail(ws), need, map_put(opt, head(ws), true))
    }
}

/// Names read (as operands or `len-of` facts) by the instructions of a list.
pub fn xa_air_opt_licm_need_set(insts: Val, need: Val) -> Val {
    if insts.is_none() {
        need
    } else {
        xa_air_opt_licm_need_set(tail(insts), xa_air_opt_licm_add_fact_uses(xa_air_inst_facts(head(insts)), xa_air_opt_licm_add_uses(xa_air_inst_args(head(insts)), need)))
    }
}

/// Applies one loop's budgeted hoist (xa-air-opt-licm-budget over the merged list `dd` of xa-air-opt-licm-dedupe,
/// with the optional names `opt`): drops the moved instructions and their merged duplicates from the body, appends
/// the moved ones to the preheader (or records them for the new entry preheader), points their def-block overrides at
/// it and records the merges.
pub fn xa_air_opt_licm_commit(pre: Val, bids: Val, dd: Val, opt: Val, bm: Val, cx: Val, gs: Val) -> Val {
    let groups = nth(2, dd);
    let opt1 = xa_air_opt_licm_trim_opt(nth(0, dd), groups, nth(1, dd), opt, bids, bm, cx);
    let us = xa_air_opt_licm_budget(nth(0, dd), groups, nth(1, dd), opt1, bids, bm, cx);
    if us.is_none() {
        gs
    } else {
        let names = xa_air_opt_licm_dst_names(us, groups, None);
        let bm1 = xa_air_opt_licm_drop_blks(bids, bm, xa_air_opt_licm_name_set(names, HashMap::new()));
        let merged = xa_air_opt_licm_merge_kept(us, groups, gs[4]);
        let cnt = al_wrap((gs[3] + xa_list_len(names)));
        if al_eq(pre, sym("entry")) {
            vec![bm1, gs[1], us, cnt, merged, (if (gs.len() > 5) { gs[5] } else { None })]
        } else {
            let pv = bm1.get(pre);
            vec![
                map_put(bm1, pre, xa_air_opt_licm_append_pre(pv, al_vec_ref(cx[4], pre), us)),
                xa_air_opt_licm_move_names(names, pre, gs[1]),
                gs[2],
                cnt,
                merged,
                (if (gs.len() > 5) { gs[5] } else { None })
            ]
        }
    }
}

/// Runs xa-air-opt-licm-one over the headers (inner loops first, the entry loop last).
pub fn xa_air_opt_licm_loops(hdrs: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, idom: Val, blocks: Val, blkidx: Val, valtbl: Val, gs: Val) -> Val {
    if hdrs.is_none() {
        gs
    } else {
        xa_air_opt_licm_loops(tail(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, xa_air_opt_licm_one(head(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, gs))
    }
}

/// Initial block -> instructions map.
// !unique: bm: !map, -> !map
pub fn xa_air_opt_licm_bm_init(blocks: Val, b: i64, nb: i64, bm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        bm
    } else {
        xa_air_opt_licm_bm_init(blocks, al_wrap((b + 1)), nb, map_put(bm, b, xa_air_blk_insts(al_vec_ref(blocks, b))))
    }
}

/// Rebuilds the block vector from the instruction map (blocks whose instructions did not change are reused).
pub fn xa_air_opt_licm_blks_from_bm(blocks: Val, b: i64, nb: i64, bm: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = bm.get(b);
        let nblk = if al_eq(insts, xa_air_blk_insts(blk)) {
            blk
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                insts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        };
        xa_air_opt_licm_blks_from_bm(blocks, al_wrap((b + 1)), nb, bm, cons(nblk, acc))
    }
}

/// Renames the old entry parameters to fresh names: returns `(new-params subst taken)`.
pub fn xa_air_opt_licm_rename_params(params: Val, valtbl: Val, taken: Val, subst: Val, acc: Val) -> Val {
    if params.is_none() {
        vec![reverse(acc), subst, taken]
    } else {
        let p = head(params);
        let pn = nth(0, p);
        let nn = xa_air_opt_licm_fresh(pn, "_lh", 0, valtbl, taken);
        xa_air_opt_licm_rename_params(tail(params), valtbl, map_put(taken, nn, true), map_put(subst, pn, vec![sym("var"), nn]), cons(cons(nn, tail(p)), acc))
    }
}

/// Variable operands passing each entry parameter unchanged (the new preheader's jump arguments).
pub fn xa_air_opt_licm_param_vars(params: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_licm_param_vars(tail(params), cons(vec![sym("var"), nth(0, head(params))], acc))
    }
}

/// Creates the entry preheader holding `kept`: the new block 0 takes the function parameters and jumps to the old
/// entry, whose parameters (and every use of them) are renamed. Returns the new block list.
pub fn xa_air_opt_licm_entry_pre(blks: Val, kept: Val, blkidx: Val, valtbl: Val) -> Val {
    let old = head(blks);
    let params = xa_air_blk_params(old);
    let rn = xa_air_opt_licm_rename_params(params, valtbl, HashMap::new(), HashMap::new(), None);
    let renamed = xa_air_mk_blk(
        xa_air_blk_id(old),
        xa_air_blk_name(old),
        nth(0, rn),
        xa_air_blk_insts(old),
        xa_air_blk_term(old),
        xa_air_blk_attrs(old)
    );
    let bv = xa_air_list_to_vec(cons(renamed, tail(blks)));
    let sv = xa_air_opt_apply_subst_blks(bv, 0, bv.len(), nth(1, rn), None);
    let pname = xa_air_opt_licm_fresh_blk("licm_pre", 0, blkidx);
    let pterm = xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), xa_air_blk_name(old), xa_air_opt_licm_param_vars(params, None)]],
        None,
        None
    );
    let pblk = xa_air_mk_blk(-1, pname, params, xa_air_list_to_vec(kept), pterm, None);
    cons(pblk, xa_air_opt_licm_vec_to_list(sv, al_wrap((sv.len() - 1)), None))
}

/// Converts a vector to a list.
pub fn xa_air_opt_licm_vec_to_list(v: Val, i: i64, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_air_opt_licm_vec_to_list(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), acc))
    }
}

/// Full analysis and rewrite of a multi-block function known to contain a retreating edge.
pub fn xa_air_opt_licm_run(fn_: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let nb = blocks.len();
    let pri = xa_air_opt_blks_pri(blocks, blkidx);
    let preds_m = nth(0, pri);
    let rpo = nth(1, pri);
    let idom = nth(2, pri);
    let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
    if (hm.len() == 0) {
        fn_
    } else {
        let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
        let gs = xa_air_opt_licm_loops(xa_air_opt_licm_headers(rpo, hm, None), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, vec![
            xa_air_opt_licm_bm_init(blocks, 0, nb, HashMap::new()),
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "sv-nomv")
        ]);
        if (gs[3] == 0) {
            fn_
        } else {
            let blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, gs[0], None);
            let blks2 = (if gs[2].is_none() { blks } else { xa_air_opt_licm_entry_pre(blks, gs[2], blkidx, valtbl) });
            let bv = xa_air_list_to_vec(blks2);
            let merged = gs[4];
            xa_air_opt_rebuild_fn(
                fn_,
                if (merged.len() == 0) {
                    bv
                } else {
                    xa_air_opt_apply_subst_blks(bv, 0, bv.len(), merged, None)
                }
            )
        }
    }
}

/// Zero-alloc scan for `h.case` in one block's instruction vector.
// local
fn xa_air_opt_licm_insts_hcase_p(insts: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let op = xa_air_inst_op(al_vec_ref(insts, i));
        if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            true
        } else {
            xa_air_opt_licm_insts_hcase_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Zero-alloc scan for `h.case` across blocks `b..nb-1` (avoids allocating `iota` list in `xa-air-opt-licm-fn`).
// local
fn xa_air_opt_licm_blks_hcase_p(blocks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_licm_insts_hcase_p(is, 0, is.len())
    })) {
        true
    } else {
        xa_air_opt_licm_blks_hcase_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Public AIR-L LICM entry point: hoists loop-invariant, speculation-safe instructions into loop preheaders.
/// Returns the input function unchanged when nothing moves; skips handler and `h.case` functions entirely.
pub fn xa_air_opt_licm_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if (nb <= 1) {
        fn_
    } else if blkidx.is_none() {
        fn_
    } else if (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) {
        fn_
    } else if al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) {
        fn_
    } else if al_truthy(&(xa_air_opt_licm_blks_hcase_p(blocks, 0, nb))) {
        fn_
    } else {
        xa_air_opt_licm_run(fn_, blocks, blkidx, xa_air_fn_valtbl(fn_))
    }
}

/// Block id list `[i, n)` in descending construction order (reversed back to ascending).
pub fn xa_air_opt_licm_iota(i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_opt_licm_iota(al_wrap((i + 1)), n, cons(i, acc))
    }
}

/// Applies xa-air-opt-licm-fn to every function of an AIR-L module record (verification is the caller's job).
pub fn xa_air_opt_licm_mod(lmod: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_licm_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )
}

/// Tail-recursive function-list loop backing xa-air-opt-licm-mod.
pub fn xa_air_opt_licm_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_licm_fns(tail(fns), cons(xa_air_opt_licm_fn(head(fns)), acc))
    }
}

/// Merge key of a hoisted instruction: opcode, preheader operands (GVN fragments, xa-air-opt-gvn-arith-key), result
/// type, facts and attributes; nil (never merged) when an operand is neither a variable nor a plain immediate.
pub fn xa_air_opt_licm_dd_key(ins: Val) -> Val {
    let k = xa_air_opt_gvn_arith_key(
        xa_air_inst_args(ins),
        concat(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "|")
    );
    let ty = nth(1, head(xa_air_inst_dsts(ins)));
    let facts = xa_air_inst_facts(ins);
    let attrs = xa_air_inst_attrs(ins);
    if k.is_none() {
        None
    } else {
        concat(k, "|", (if stringp(ty) { ty } else { format_sexp(ty) }), "|", (if facts.is_none() { "" } else { format_sexp(facts) }), "|", (if attrs.is_none() { "" } else { format_sexp(attrs) }))
    }
}

/// Merges identical instructions of the kept list in order (operands first rewritten through the merges so far):
/// returns `(unique subst groups)`, where `subst` maps each merged duplicate to `(var first-copy)` and `groups` maps a
/// first copy to its duplicates. Both copies compute the same invariant value in the same preheader.
pub fn xa_air_opt_licm_dedupe(kept: Val, seen: Val, subst: Val, groups: Val, acc: Val) -> Val {
    if kept.is_none() {
        vec![reverse(acc), subst, groups]
    } else {
        let ins = (if (subst.len() == 0) { head(kept) } else { xa_air_opt_subst_inst(head(kept), subst) });
        let dn = nth(0, head(xa_air_inst_dsts(ins)));
        let key = xa_air_opt_licm_dd_key(ins);
        let first = (if key.is_none() { None } else { seen.get(key) });
        if first.is_none() {
            xa_air_opt_licm_dedupe(tail(kept), (if key.is_none() { seen } else { map_put(seen, key, dn) }), subst, groups, cons(ins, acc))
        } else {
            xa_air_opt_licm_dedupe(tail(kept), seen, map_put(subst, dn, vec![sym("var"), first]), map_put(groups, first, cons(dn, groups.get(first))), acc)
        }
    }
}

/// Destination names of the moved instructions `us` followed by their merged duplicates (from `groups`).
pub fn xa_air_opt_licm_dst_names(us: Val, groups: Val, acc: Val) -> Val {
    if us.is_none() {
        acc
    } else {
        let dn = nth(0, head(xa_air_inst_dsts(head(us))));
        xa_air_opt_licm_dst_names(tail(us), groups, cons(dn, xa_append_fast(groups.get(dn), acc)))
    }
}

/// Name set of a list of names.
pub fn xa_air_opt_licm_name_set(names: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        xa_air_opt_licm_name_set(tail(names), map_put(m, head(names), true))
    }
}

/// Points the def-block overrides of every name at the preheader `pre`.
pub fn xa_air_opt_licm_move_names(names: Val, pre: Val, dm: Val) -> Val {
    if names.is_none() {
        dm
    } else {
        xa_air_opt_licm_move_names(tail(names), pre, map_put(dm, head(names), pre))
    }
}

/// Adds the duplicates of every moved instruction of `us` to the function-wide merge map (duplicate -> `(var copy)`).
pub fn xa_air_opt_licm_merge_kept(us: Val, groups: Val, merged: Val) -> Val {
    if us.is_none() {
        merged
    } else {
        let dn = nth(0, head(xa_air_inst_dsts(head(us))));
        xa_air_opt_licm_merge_kept(tail(us), groups, xa_air_opt_licm_merge_dups(groups.get(dn), dn, merged))
    }
}

/// Maps each duplicate name to `(var dn)`.
pub fn xa_air_opt_licm_merge_dups(dups: Val, dn: Val, merged: Val) -> Val {
    if dups.is_none() {
        merged
    } else {
        xa_air_opt_licm_merge_dups(tail(dups), dn, map_put(merged, head(dups), vec![sym("var"), dn]))
    }
}

/// Peak live-value caps of a loop for optional moves: x86-64 keeps hot-loop values in its 8 caller-saved GPRs (the
/// 3 callee-saved root registers serve values live across calls, and cold calls save caller-saved registers around
/// themselves), and has 15 SysV XMMs but only 6 on Win64, so both caps keep a margin on every target.
pub fn xa_air_opt_licm_gp_cap() -> i64 {
    9
}

/// FP register cap (see xa-air-opt-licm-gp-cap).
pub fn xa_air_opt_licm_fp_cap() -> i64 {
    8
}

/// Register class of a value type: 'fp for floats and SIMD vectors, nil for `b1` (flags) and unknown types, 'gp else.
pub fn xa_air_opt_licm_rclass(ty: Val) -> Val {
    if pairp(ty) {
        sym("fp")
    } else if (!stringp(ty)) {
        None
    } else if ((ty == "f64") || (ty == "f32")) {
        sym("fp")
    } else if (ty == "b1") {
        None
    } else {
        sym("gp")
    }
}

/// Variable names read by terminator operands: the condition and every edge argument (a worklist, so edge argument
/// lists are scanned without recursion).
pub fn xa_air_opt_licm_term_vars(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        if al_truthy(&(xa_air_opt_licm_var_p(a))) {
            xa_air_opt_licm_term_vars(tail(args), cons(nth(1, a), acc))
        } else if (pairp(a) && al_eq(head(a), sym("blk-ref"))) {
            xa_air_opt_licm_term_vars(xa_append_fast(nth(2, a), tail(args)), acc)
        } else if (pairp(a) &&
            al_eq(head(a), sym("sw-arm")) &&
            pairp(nth(2, a)) &&
            al_eq(head(nth(2, a)), sym("blk-ref"))) {
            xa_air_opt_licm_term_vars(xa_append_fast(nth(2, nth(2, a)), tail(args)), acc)
        } else {
            xa_air_opt_licm_term_vars(tail(args), acc)
        }
    }
}

/// True when an instruction moves out of the loop (its single destination is in the hoisted set `hs`).
pub fn xa_air_opt_licm_moved_p(ins: Val, hs: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    (pairp(dsts) && (tail(dsts).is_none() && hs.contains_key(nth(0, head(dsts)))))
}

/// Names of a destination or parameter list.
pub fn xa_air_opt_licm_dst_list(dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        acc
    } else {
        xa_air_opt_licm_dst_list(tail(dsts), cons(nth(0, head(dsts)), acc))
    }
}

/// Forward scan of a block's staying instructions: names read before any definition in the block are added to
/// `uses` (resolved through the merge map `msub`), destinations to `defs`. Returns `(uses defs)`.
pub fn xa_air_opt_licm_lv_insts(insts: Val, i: i64, n: i64, hs: Val, msub: Val, uses: Val, defs: Val) -> Val {
    if (i >= n) {
        vec![uses, defs]
    } else {
        let ins = al_vec_ref(insts, i);
        if al_truthy(&(xa_air_opt_licm_moved_p(ins, hs))) {
            xa_air_opt_licm_lv_insts(insts, al_wrap((i + 1)), n, hs, msub, uses, defs)
        } else {
            xa_air_opt_licm_lv_insts(insts, al_wrap((i + 1)), n, hs, msub, xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, uses, defs), xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), defs))
        }
    }
}

/// Adds the names of `vs` (resolved through `msub`) that `defs` does not define to `uses`.
pub fn xa_air_opt_licm_lv_add_uses(vs: Val, msub: Val, uses: Val, defs: Val) -> Val {
    if vs.is_none() {
        uses
    } else {
        let v = xa_air_opt_licm_resolve(head(vs), msub, 0);
        xa_air_opt_licm_lv_add_uses(tail(vs), msub, (if defs.contains_key(v) { uses } else { map_put(uses, v, true) }), defs)
    }
}

/// Liveness summary `(vec uses defs succs exits)` of block `b` with the instructions of `hs` moved out: the names it
/// reads before defining them, its parameters and staying destinations, and its successor ids inside and outside the
/// loop `body`.
pub fn xa_air_opt_licm_lv_blk(b: Val, bm: Val, blocks: Val, blkidx: Val, body: Val, hs: Val, msub: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let insts = bm.get(b);
    let term = xa_air_blk_term(blk);
    let r = xa_air_opt_licm_lv_insts(insts, 0, insts.len(), hs, msub, HashMap::new(), xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(blk), None), HashMap::new()));
    let uses = xa_air_opt_licm_lv_add_uses((if term.is_none() { None } else { xa_air_opt_licm_term_vars(xa_air_term_args(term), None) }), msub, nth(0, r), nth(1, r));
    let ss = xa_air_opt_blk_succs_opt(blk, blkidx, None);
    vec![
        uses,
        nth(1, r),
        xa_air_opt_licm_lv_split(ss, body, true, None),
        xa_air_opt_licm_lv_split(ss, body, None, None)
    ]
}

/// Successor ids inside (`in-p`) or outside the loop body.
pub fn xa_air_opt_licm_lv_split(ss: Val, body: Val, in_p: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if al_eq(body.contains_key(head(ss)), in_p) {
        xa_air_opt_licm_lv_split(tail(ss), body, in_p, cons(head(ss), acc))
    } else {
        xa_air_opt_licm_lv_split(tail(ss), body, in_p, acc)
    }
}

/// Liveness summaries of the body blocks `bids` (map id -> summary), plus the exit blocks' read-before-definition
/// sets under 'exit keys (map id -> uses), one level of the code after the loop.
pub fn xa_air_opt_licm_lv_sums(bids: Val, bm: Val, blocks: Val, blkidx: Val, body: Val, hs: Val, msub: Val, sums: Val) -> Val {
    if bids.is_none() {
        sums
    } else {
        let s = xa_air_opt_licm_lv_blk(head(bids), bm, blocks, blkidx, body, hs, msub);
        xa_air_opt_licm_lv_sums(tail(bids), bm, blocks, blkidx, body, hs, msub, xa_air_opt_licm_lv_exits(s[3], bm, blocks, blkidx, body, msub, map_put(sums, head(bids), s)))
    }
}

/// Records the read-before-definition set of every exit block not yet summarized (negative key -1 - id).
pub fn xa_air_opt_licm_lv_exits(es: Val, bm: Val, blocks: Val, blkidx: Val, body: Val, msub: Val, sums: Val) -> Val {
    if es.is_none() {
        sums
    } else if sums.contains_key(al_wrap((-1 - head(es)))) {
        xa_air_opt_licm_lv_exits(tail(es), bm, blocks, blkidx, body, msub, sums)
    } else {
        xa_air_opt_licm_lv_exits(tail(es), bm, blocks, blkidx, body, msub, map_put(sums, al_wrap((-1 - head(es))), (xa_air_opt_licm_lv_blk(head(es), bm, blocks, blkidx, body, HashMap::new(), msub))[0]))
    }
}

/// Adds every key of `src` to the set `dst` unless `minus` holds it.
pub fn xa_air_opt_licm_lv_union(ks: Val, src: Val, minus: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else if (minus.contains_key(head(ks)) || dst.contains_key(head(ks))) {
        xa_air_opt_licm_lv_union(tail(ks), src, minus, dst)
    } else {
        xa_air_opt_licm_lv_union(tail(ks), src, minus, map_put(dst, head(ks), true))
    }
}

/// Live-out set of a block: the live-in sets of its body successors and the uses of its exit blocks.
pub fn xa_air_opt_licm_lv_out(succs: Val, exits: Val, sums: Val, lin: Val, acc: Val) -> Val {
    if (!succs.is_none()) {
        let li = lin.get(head(succs));
        xa_air_opt_licm_lv_out(tail(succs), exits, sums, lin, if li.is_none() {
            acc
        } else {
            xa_air_opt_licm_lv_union(map_keys(li), li, HashMap::new(), acc)
        })
    } else if (!exits.is_none()) {
        let eu = sums.get(al_wrap((-1 - head(exits))));
        xa_air_opt_licm_lv_out(None, tail(exits), sums, lin, if eu.is_none() {
            acc
        } else {
            xa_air_opt_licm_lv_union(map_keys(eu), eu, HashMap::new(), acc)
        })
    } else {
        acc
    }
}

/// One backward pass over the body (`rbids`, reverse RPO): live-in = uses + (live-out - defs). Returns
/// `(lin changed)`; sets only grow, so a size change is a change.
pub fn xa_air_opt_licm_lv_pass(rbids: Val, sums: Val, lin: Val, chg: Val) -> Val {
    if rbids.is_none() {
        vec![lin, chg]
    } else {
        let b = head(rbids);
        let s = sums.get(b);
        let old = lin.get(b);
        let out = xa_air_opt_licm_lv_out(s[2], s[3], sums, lin, HashMap::new());
        let li = xa_air_opt_licm_lv_union(map_keys(out), out, s[1], xa_air_opt_licm_lv_union(map_keys(s[0]), s[0], HashMap::new(), HashMap::new()));
        let grew = (old.is_none() || (!(li.len() == old.len())));
        xa_air_opt_licm_lv_pass(tail(rbids), sums, map_put(lin, b, li), (if al_truthy(&(chg)) { chg } else { grew }))
    }
}

/// Iterates xa-air-opt-licm-lv-pass to a fixpoint (at most 24 passes).
pub fn xa_air_opt_licm_lv_fix(rbids: Val, sums: Val, lin: Val, k: i64) -> Val {
    let r = xa_air_opt_licm_lv_pass(rbids, sums, lin, None);
    if ((!(al_truthy(&(nth(1, r))))) || (k >= 24)) {
        nth(0, r)
    } else {
        xa_air_opt_licm_lv_fix(rbids, sums, nth(0, r), al_wrap((k + 1)))
    }
}

/// Pressure counters `(vec live gp fp gpk fpk)` after making the names `vs` (resolved through `msub`) live.
pub fn xa_air_opt_licm_pk_add(vs: Val, msub: Val, valtbl: Val, pk: Val) -> Val {
    if vs.is_none() {
        pk
    } else {
        let v = xa_air_opt_licm_resolve(head(vs), msub, 0);
        xa_air_opt_licm_pk_add(tail(vs), msub, valtbl, if pk[0].contains_key(v) {
            pk
        } else {
            {
                let c = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(v, valtbl));
                vec![
                    map_put(pk[0], v, true),
                    (if al_eq(c, sym("gp")) { al_wrap((pk[1] + 1)) } else { pk[1] }),
                    (if al_eq(c, sym("fp")) { al_wrap((pk[2] + 1)) } else { pk[2] }),
                    pk[3],
                    pk[4]
                ]
            }
        })
    }
}

/// Pressure counters after killing the destinations `ds` (not live above their definition).
pub fn xa_air_opt_licm_pk_kill(ds: Val, valtbl: Val, pk: Val) -> Val {
    if ds.is_none() {
        pk
    } else {
        xa_air_opt_licm_pk_kill(tail(ds), valtbl, if (!pk[0].contains_key(head(ds))) {
            pk
        } else {
            {
                let c = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(head(ds), valtbl));
                vec![
                    map_del(pk[0], head(ds)),
                    (if al_eq(c, sym("gp")) { al_wrap((pk[1] - 1)) } else { pk[1] }),
                    (if al_eq(c, sym("fp")) { al_wrap((pk[2] - 1)) } else { pk[2] }),
                    pk[3],
                    pk[4]
                ]
            }
        })
    }
}

/// Records the current counts in the peaks.
pub fn xa_air_opt_licm_pk_mark(pk: Val) -> Val {
    vec![
        pk[0],
        pk[1],
        pk[2],
        (if (pk[1] > pk[3]) { pk[1] } else { pk[3] }),
        (if (pk[2] > pk[4]) { pk[2] } else { pk[4] })
    ]
}

/// Backward walk over a block's staying instructions from index `i`, measuring the live counts above each one.
pub fn xa_air_opt_licm_pk_back(insts: Val, i: i64, hs: Val, msub: Val, valtbl: Val, pk: Val) -> Val {
    if (i < 0) {
        pk
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_licm_pk_back(insts, al_wrap((i - 1)), hs, msub, valtbl, if al_truthy(&(xa_air_opt_licm_moved_p(ins, hs))) {
            pk
        } else {
            xa_air_opt_licm_pk_mark(xa_air_opt_licm_pk_add(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, valtbl, xa_air_opt_licm_pk_kill(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), valtbl, pk)))
        })
    }
}

/// Peak GP/FP live counts `(gp . fp)` over the non-cold body blocks, from each block's live-out set backwards.
pub fn xa_air_opt_licm_pk_blks(bids: Val, bm: Val, blocks: Val, sums: Val, lin: Val, hs: Val, msub: Val, valtbl: Val, gpk: i64, fpk: i64) -> Val {
    if bids.is_none() {
        cons(gpk, fpk)
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_opt_licm_pk_blks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, gpk, fpk)
        } else {
            let s = sums.get(b);
            let out = xa_air_opt_licm_lv_out(s[2], s[3], sums, lin, HashMap::new());
            let term = xa_air_blk_term(blk);
            let pk0 = xa_air_opt_licm_pk_mark(xa_air_opt_licm_pk_add(map_keys(out), HashMap::new(), valtbl, xa_air_opt_licm_pk_add((if term.is_none() { None } else { xa_air_opt_licm_term_vars(xa_air_term_args(term), None) }), msub, valtbl, vec![HashMap::new(), 0, 0, 0, 0])));
            let insts = bm.get(b);
            let pk = xa_air_opt_licm_pk_back(insts, al_wrap((insts.len() - 1)), hs, msub, valtbl, pk0);
            xa_air_opt_licm_pk_blks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, (if (pk[3] > gpk) { pk[3] } else { gpk }), (if (pk[4] > fpk) { pk[4] } else { fpk }))
        }
    }
}

/// Peak register pressure `(gp . fp)` of a loop whose instructions named in `hs` move out: a backward liveness
/// fixpoint over the body (an invariant read anywhere in the loop is live around the whole cycle) and the largest
/// number of simultaneously live GP and FP values at any point of a non-cold block.
pub fn xa_air_opt_licm_pressure(bids: Val, bm: Val, blocks: Val, blkidx: Val, body: Val, hs: Val, msub: Val, valtbl: Val) -> Val {
    let amap = xa_air_opt_licm_alias_map(bids, bm, blocks, hs, msub);
    let sums = xa_air_opt_licm_lv_sums(bids, bm, blocks, blkidx, body, hs, amap, HashMap::new());
    let lin = xa_air_opt_licm_lv_fix(reverse(bids), sums, HashMap::new(), 0);
    xa_air_opt_licm_pk_blks(bids, bm, blocks, sums, lin, hs, amap, valtbl, 0, 0)
}

/// Indices (from the front) of the last `want` optional instructions of `rev` (the moved list reversed, `i` the index
/// of its head) whose register class is `cls` and whose value the loop still reads (`need`), latest first.
pub fn xa_air_opt_licm_victims(rev: Val, i: i64, cls: Val, want: i64, opt: Val, need: Val, valtbl: Val, acc: Val) -> Val {
    if (rev.is_none() || (want <= 0)) {
        acc
    } else {
        let dn = nth(0, head(xa_air_inst_dsts(head(rev))));
        let hit = (
            opt.contains_key(dn) &&
            (
                need.contains_key(dn) &&
                al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(dn, valtbl)), cls)
            )
        );
        xa_air_opt_licm_victims(tail(rev), al_wrap((i - 1)), cls, (if al_truthy(&(hit)) { al_wrap((want - 1)) } else { want }), opt, need, valtbl, (if al_truthy(&(hit)) { map_put(acc, i, true) } else { acc }))
    }
}

/// True when an instruction reads a name of the set `dropped`.
pub fn xa_air_opt_licm_reads_p(args: Val, dropped: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(args)))) && dropped.contains_key(nth(1, head(args)))) {
        true
    } else {
        xa_air_opt_licm_reads_p(tail(args), dropped)
    }
}

/// True when a fact list carries a `(len-of vn)` naming a value in `dropped`.
pub fn xa_air_opt_licm_facts_read_p(facts: Val, dropped: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "len-of") &&
        pairp(tail(head(facts))) &&
        dropped.contains_key(nth(1, head(facts)))) {
        true
    } else {
        xa_air_opt_licm_facts_read_p(tail(facts), dropped)
    }
}

/// True when an instruction names a value in `dropped` as an operand or through a `len-of` fact: a moved
/// instruction must never name a value that stays in the loop, which would not dominate it.
pub fn xa_air_opt_licm_uses_dropped_p(ins: Val, dropped: Val) -> Val {
    al_or(
        xa_air_opt_licm_reads_p(xa_air_inst_args(ins), dropped),
        || xa_air_opt_licm_facts_read_p(xa_air_inst_facts(ins), dropped)
    )
}

/// The moved list without the instructions whose index is in `idx` and every later instruction that reads a dropped
/// value (an instruction can move only with all its moved operands).
pub fn xa_air_opt_licm_drop_idx(us: Val, i: i64, idx: Val, dropped: Val, acc: Val) -> Val {
    if us.is_none() {
        reverse(acc)
    } else {
        let ins = head(us);
        let drop = (if idx.contains_key(i) { true } else { xa_air_opt_licm_uses_dropped_p(ins, dropped) });
        xa_air_opt_licm_drop_idx(tail(us), al_wrap((i + 1)), idx, if al_truthy(&(drop)) {
            map_put(dropped, nth(0, head(xa_air_inst_dsts(ins))), true)
        } else {
            dropped
        }, (if al_truthy(&(drop)) { acc } else { cons(ins, acc) }))
    }
}

/// Register-pressure budget over the merged hoist list `us`: the loop's peak GP and FP pressure with `us` and its
/// duplicates moved out (xa-air-opt-licm-pressure) is compared with the caps, and for each register over a cap the
/// latest optional move (`opt`: a new-kind length load or a constant moved on its own) of that class whose value the
/// loop reads stays in the loop instead (each one moved back frees a register around the whole cycle), together with
/// every later move reading it. The other moves always happen: an invariant chain moved out saves its work on every
/// iteration even when its result is spilled (one reload per use). Loops over the size bound
/// (xa-air-opt-licm-small-p) drop every optional move without measuring: their pressure is high and one saved load
/// is little next to their body. Returns the instructions to move, in order.
pub fn xa_air_opt_licm_budget(us: Val, groups: Val, subst: Val, opt: Val, bids: Val, bm: Val, cx: Val) -> Val {
    if (us.is_none() || (opt.len() == 0)) {
        us
    } else if (!(al_truthy(&(xa_air_opt_licm_small_hot_p(bids, bm, cx[4], 0, 0))))) {
        xa_air_opt_licm_drop_opt(us, opt, HashMap::new(), None)
    } else {
        xa_air_opt_licm_budget_measure(us, groups, subst, opt, bids, bm, cx)
    }
}

/// True for a loop of at most 32 blocks and 320 instructions, the size the pressure liveness is computed for.
pub fn xa_air_opt_licm_small_p(bids: Val, bm: Val, nb: i64, ni: i64) -> Val {
    if ((nb > 32) || (ni > 320)) {
        None
    } else if bids.is_none() {
        true
    } else {
        xa_air_opt_licm_small_p(tail(bids), bm, al_wrap((nb + 1)), al_wrap((ni + bm.get(head(bids)).len())))
    }
}

/// The moved list without optional instructions (retaining immutable `(kind string)` length loads) and their dependents.
pub fn xa_air_opt_licm_drop_opt(us: Val, opt: Val, dropped: Val, acc: Val) -> Val {
    if us.is_none() {
        reverse(acc)
    } else {
        let ins = head(us);
        let dn = nth(0, head(xa_air_inst_dsts(ins)));
        let slen_p = if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.load") {
            {
                let as_ = xa_air_inst_args(ins);
                (
                    (xa_list_len(as_) == 3) &&
                    (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, as_)) == 6))
                )
            }
        } else {
            None
        };
        let drop = if (opt.contains_key(dn) && (!al_truthy(&(slen_p)))) {
            true
        } else {
            xa_air_opt_licm_uses_dropped_p(ins, dropped)
        };
        xa_air_opt_licm_drop_opt(tail(us), opt, (if al_truthy(&(drop)) { map_put(dropped, dn, true) } else { dropped }), (if al_truthy(&(drop)) { acc } else { cons(ins, acc) }))
    }
}

/// Measuring half of xa-air-opt-licm-budget for a small loop.
pub fn xa_air_opt_licm_budget_measure(us: Val, groups: Val, subst: Val, opt: Val, bids: Val, bm: Val, cx: Val) -> Val {
    let us0 = if (al_truthy(&(cx[5])) && (xa_air_opt_licm_cnt_opt_dconst(us, opt, HashMap::new()) > 2)) {
        xa_air_opt_licm_drop_opt_dconst(us, opt, HashMap::new(), None)
    } else {
        us
    };
    let valtbl = cx[3];
    let msub = xa_air_opt_licm_merge_subst(subst, cx[8]);
    let hs = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_names(us0, groups, None), HashMap::new());
    let pk = xa_air_opt_licm_pressure(bids, bm, cx[4], cx[9], cx[0], hs, msub, valtbl);
    let gpx = al_wrap((head(pk) - xa_air_opt_licm_gp_cap()));
    let fpx = al_wrap((tail(pk) - xa_air_opt_licm_fp_cap()));
    if ((gpx <= 0) && (fpx <= 0)) {
        us0
    } else {
        let need = xa_air_opt_licm_loop_reads(bids, bm, hs, msub, cx[4], HashMap::new());
        let rev = reverse(us0);
        let top = al_wrap((xa_list_len(us0) - 1));
        let vi = xa_air_opt_licm_victims(rev, top, sym("fp"), fpx, opt, need, valtbl, xa_air_opt_licm_victims(rev, top, sym("gp"), gpx, opt, need, valtbl, HashMap::new()));
        if (vi.len() == 0) {
            us0
        } else {
            xa_air_opt_licm_drop_idx(us0, 0, vi, HashMap::new(), None)
        }
    }
}

/// Names read (resolved through `msub`) by the staying instructions and terminators of the non-cold body blocks.
pub fn xa_air_opt_licm_loop_reads(bids: Val, bm: Val, hs: Val, msub: Val, blocks: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let insts = bm.get(head(bids));
        let term = xa_air_blk_term(blk);
        xa_air_opt_licm_loop_reads(tail(bids), bm, hs, msub, blocks, if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            acc
        } else {
            xa_air_opt_licm_lv_add_uses((if term.is_none() { None } else { xa_air_opt_licm_term_vars(xa_air_term_args(term), None) }), msub, xa_air_opt_licm_reads_insts(insts, 0, insts.len(), hs, msub, acc), HashMap::new())
        })
    }
}

/// Adds the names read by a block's staying instructions to `acc`.
pub fn xa_air_opt_licm_reads_insts(insts: Val, i: i64, n: i64, hs: Val, msub: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_licm_reads_insts(insts, al_wrap((i + 1)), n, hs, msub, if al_truthy(&(xa_air_opt_licm_moved_p(ins, hs))) {
            acc
        } else {
            xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, acc, HashMap::new())
        })
    }
}

/// The merge map of this loop's duplicates (`subst`) layered over the function-wide one.
pub fn xa_air_opt_licm_merge_subst(subst: Val, merged: Val) -> Val {
    if (subst.len() == 0) {
        merged
    } else {
        xa_air_opt_licm_merge_subst_loop(map_keys(subst), subst, merged)
    }
}

/// Tail-recursive key loop backing xa-air-opt-licm-merge-subst.
pub fn xa_air_opt_licm_merge_subst_loop(ks: Val, subst: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_opt_licm_merge_subst_loop(tail(ks), subst, map_put(m, head(ks), subst.get(head(ks))))
    }
}

/// True when an operand is `(var name)`.
pub fn xa_air_opt_licm_sink_var_is_p(op: Val, name: Val) -> Val {
    (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == name))
}

/// True when an operand is the integer immediate `(i k)`.
pub fn xa_air_opt_licm_sink_imm_is_p(op: Val, k: Val) -> Val {
    (al_eq(xa_air_v_op_tag(op), sym("imm-i")) && (xa_air_v_op_arg1(op) == k))
}

/// Single destination `(name type ...)` of an instruction, or nil.
pub fn xa_air_opt_licm_sink_dst(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) && tail(ds).is_none()) {
        head(ds)
    } else {
        None
    }
}

/// Box triple starting at insts[j] (see the section header): returns `(R . P)`, the box and its raw pointer, or nil.
pub fn xa_air_opt_licm_sink_box_at(insts: Vec<Val>, j: i64, n: i64) -> Val {
    let a = (if (al_wrap((j + 3)) > n) { None } else { al_vec_ref(insts, j) });
    let ad = (if a.is_none() { None } else { xa_air_opt_licm_sink_dst(a) });
    let aa = (if ad.is_none() { None } else { xa_air_inst_args(a) });
    if (!((!ad.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(a)) == "l.alloc") &&
        (xa_air_v_dst_type(ad).to_string() == "ptr") &&
        xa_air_inst_facts(a).is_none() &&
        (xa_list_len(aa) == 2) &&
        al_truthy(&(xa_air_opt_licm_sink_imm_is_p(head(aa), 16))) &&
        al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, aa), 4312))))) {
        None
    } else {
        let p = xa_air_v_dst_name(ad);
        let s = al_vec_ref(insts, al_wrap((j + 1)));
        let sa = xa_air_inst_args(s);
        let tg = al_vec_ref(insts, al_wrap((j + 2)));
        let td = xa_air_opt_licm_sink_dst(tg);
        let ta = xa_air_inst_args(tg);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(s)) == "l.store") &&
            xa_air_inst_dsts(s).is_none() &&
            (xa_list_len(sa) == 4) &&
            al_eq(xa_air_v_op_tag(head(sa)), sym("imm-type")) &&
            (xa_air_v_op_arg1(head(sa)).to_string() == "f64") &&
            al_truthy(&(xa_air_opt_licm_sink_var_is_p(nth(1, sa), p))) &&
            al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(2, sa), 8))) &&
            (!td.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(tg)) == "l.tag") &&
            (xa_air_v_dst_type(td).to_string() == "val") &&
            (xa_list_len(ta) == 2) &&
            al_truthy(&(xa_air_opt_licm_sink_var_is_p(head(ta), p))) &&
            al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, ta), 5)))) {
            cons(xa_air_v_dst_name(td), p)
        } else {
            None
        }
    }
}

/// True for an op that opens, closes or dispatches a region the sinking pass must not cross (`h.case`, catch, arena).
pub fn xa_air_opt_licm_sink_bad_op_p(opstr: Val) -> Val {
    al_or(
        string_eq_at(opstr, 0, "h.case"),
        || al_or(string_eq_at(opstr, 0, "h.catch"), || string_eq_at(opstr, 0, "h.arena"))
    )
}

/// Adds every `ptr`-typed destination of dsts to pm (name -> defining block b).
pub fn xa_air_opt_licm_sink_pdefs(dsts: Val, b: i64, pm: Val) -> Val {
    if (!pairp(dsts)) {
        pm
    } else if (xa_air_v_dst_type(head(dsts)).to_string() == "ptr") {
        xa_air_opt_licm_sink_pdefs(tail(dsts), b, map_put(pm, xa_air_v_dst_name(head(dsts)), b))
    } else {
        xa_air_opt_licm_sink_pdefs(tail(dsts), b, pm)
    }
}

/// Scan of insts[i..n) of block b; st = `(cands bad pm)`: prepends `(R P b j)` for each box triple to cands, records
/// `ptr` definitions in pm, and sets bad on a region op or a `young` fact.
pub fn xa_air_opt_licm_sink_scan_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, st: Val) -> Val {
    if ((i >= n) || al_truthy(&(nth(1, st)))) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let opstr = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let bx = if al_truthy(&(xa_air_opt_licm_sink_alloc_op_p(opstr))) {
            xa_air_opt_licm_sink_box_at(insts, i, n)
        } else {
            None
        };
        xa_air_opt_licm_sink_scan_insts(insts, al_wrap((i + 1)), n, b, vec![
            (if bx.is_none() { nth(0, st) } else { cons(vec![head(bx), tail(bx), b, i], nth(0, st)) }),
            al_or(
                if (opstr.len() > 2) {
                    (if (al_at(opstr, 0) == 104) { xa_air_opt_licm_sink_bad_op_p(opstr) } else { None })
                } else {
                    None
                },
                || xa_air_opt_licm_tag_p(xa_air_inst_facts(ins), "young")
            ),
            xa_air_opt_licm_sink_pdefs(xa_air_inst_dsts(ins), b, nth(2, st))
        ])
    }
}

/// True for the `l.alloc` opcode, tested by length and third character before the string comparison.
pub fn xa_air_opt_licm_sink_alloc_op_p(opstr: Val) -> Val {
    ((opstr.len() == 7) && ((al_at(opstr, 2) == 97) && (opstr == "l.alloc")))
}

/// True when insts[i..n) hold a box triple (see xa-air-opt-licm-sink-box-at).
pub fn xa_air_opt_licm_sink_has_box_insts_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if (al_truthy(&(xa_air_opt_licm_sink_alloc_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))))) &&
        (!((xa_air_opt_licm_sink_box_at(insts, i, n)).is_none()))) {
        true
    } else {
        xa_air_opt_licm_sink_has_box_insts_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when some block of blocks[b..nb) holds a box triple: the cheap gate before the full scan.
pub fn xa_air_opt_licm_sink_has_box_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_licm_sink_has_box_insts_p(insts, 0, insts.len())
    })) {
        true
    } else {
        xa_air_opt_licm_sink_has_box_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when a parameter list carries a `young` fact.
pub fn xa_air_opt_licm_sink_young_params_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_v_param_facts(head(ps)), "young"))) {
        true
    } else {
        xa_air_opt_licm_sink_young_params_p(tail(ps))
    }
}

/// Function-wide scan of blocks[b..nb) (see xa-air-opt-licm-sink-scan-insts); block parameters add `ptr`
/// definitions and `young` facts.
pub fn xa_air_opt_licm_sink_scan(blocks: Vec<Val>, b: i64, nb: i64, st: Val) -> Val {
    if ((b >= nb) || al_truthy(&(nth(1, st)))) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let st1 = vec![
            nth(0, st),
            xa_air_opt_licm_sink_young_params_p(ps),
            xa_air_opt_licm_sink_pdefs(ps, b, nth(2, st))
        ];
        xa_air_opt_licm_sink_scan(blocks, al_wrap((b + 1)), nb, xa_air_opt_licm_sink_scan_insts(insts, 0, insts.len(), b, st1))
    }
}

/// Operands naming the referents of the `len-of` facts of a fact list, prepended to acc.
pub fn xa_air_opt_licm_sink_fact_ops(facts: Val, acc: Val) -> Val {
    if (!pairp(facts)) {
        acc
    } else if (pairp(head(facts)) && (head(head(facts)).to_string() == "len-of") && pairp(tail(head(facts)))) {
        xa_air_opt_licm_sink_fact_ops(tail(facts), cons(vec![sym("var"), nth(1, head(facts))], acc))
    } else {
        xa_air_opt_licm_sink_fact_ops(tail(facts), acc)
    }
}

/// Records the reads in block b of the names of `want` among operands ops (nested `blk-ref` and `sw-arm` arguments
/// included) into um (name -> list of reading blocks), and flags a `ptr` of pm read outside its defining block.
/// Returns `(um . bad)`.
pub fn xa_air_opt_licm_sink_ops(ops: Val, b: i64, want: Val, pm: Val, um: Val, bad: Val) -> Val {
    if ops.is_none() {
        cons(um, bad)
    } else {
        let op = head(ops);
        if (!pairp(op)) {
            xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, um, bad)
        } else if al_eq(head(op), sym("var")) {
            let v = nth(1, op);
            xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, (if want.contains_key(v) { map_put(um, v, cons(b, um.get(v))) } else { um }), (if al_truthy(&(bad)) { bad } else { (pm.contains_key(v) && (!(pm.get(v) == b))) }))
        } else if al_eq(head(op), sym("blk-ref")) {
            xa_air_opt_licm_sink_ops(xa_rev_prepend(nth(2, op), tail(ops)), b, want, pm, um, bad)
        } else if al_eq(head(op), sym("sw-arm")) {
            xa_air_opt_licm_sink_ops(cons(nth(2, op), tail(ops)), b, want, pm, um, bad)
        } else {
            xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, um, bad)
        }
    }
}

/// xa-air-opt-licm-sink-ops over the operands and `len-of` facts of insts[i..n) of block b; st = `(um . bad)`.
pub fn xa_air_opt_licm_sink_use_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, want: Val, pm: Val, st: Val) -> Val {
    if ((i >= n) || al_truthy(&(tail(st)))) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_licm_sink_use_insts(insts, al_wrap((i + 1)), n, b, want, pm, xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)), b, want, pm, head(st), None))
    }
}

/// Reads of the `want` names over every block's parameter facts, instructions and terminator; st = `(um . bad)`.
pub fn xa_air_opt_licm_sink_uses(blocks: Vec<Val>, b: i64, nb: i64, want: Val, pm: Val, st: Val) -> Val {
    if ((b >= nb) || al_truthy(&(tail(st)))) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let st1 = xa_air_opt_licm_sink_use_insts(insts, 0, insts.len(), b, want, pm, xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), b, want, pm, head(st), None));
        let st2 = if (al_truthy(&(tail(st1))) || term.is_none()) {
            st1
        } else {
            xa_air_opt_licm_sink_ops(xa_air_term_args(term), b, want, pm, head(st1), None)
        };
        xa_air_opt_licm_sink_uses(blocks, al_wrap((b + 1)), nb, want, pm, st2)
    }
}

/// Operands naming the `len-of` referents of a parameter list's facts, prepended to acc.
pub fn xa_air_opt_licm_sink_pfact_ops(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_opt_licm_sink_pfact_ops(tail(ps), xa_air_opt_licm_sink_fact_ops(xa_air_v_param_facts(head(ps)), acc))
    }
}

/// Nearest common dominator of block d and the blocks of us (all reachable), or -1.
pub fn xa_air_opt_licm_sink_nca(d: i64, us: Val, idom: Val, rn: Val, fuel: i64) -> i64 {
    if (us.is_none() || (d < 0)) {
        d
    } else if (xa_air_opt_rn_get(rn, head(us))).is_none() {
        -1
    } else {
        xa_air_opt_licm_sink_nca(xa_air_opt_jt_isect(d, head(us), idom, rn, fuel), tail(us), idom, rn, fuel)
    }
}

/// True when a worklist walk over successors from wl reaches block d without entering block b: some cycle through d
/// avoids b.
pub fn xa_air_opt_licm_sink_cyc_p(wl: Val, d: i64, b: i64, seen: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    if wl.is_none() {
        None
    } else if (head(wl) == d) {
        true
    } else if ((head(wl) == b) || seen.contains_key(head(wl))) {
        xa_air_opt_licm_sink_cyc_p(tail(wl), d, b, seen, blocks, blkidx)
    } else {
        xa_air_opt_licm_sink_cyc_p(xa_rev_prepend(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, head(wl)), blkidx, None), tail(wl)), d, b, map_put(seen, head(wl), true), blocks, blkidx)
    }
}

/// Sink target of box candidate c = `(R P b j)` under the use map um: the nearest common dominator D of R's reading
/// blocks when P has exactly its store and tag reads, D lies strictly below b, D can take the box at its top (no raw
/// pointer bits live there: D is not in the set unsafe, see xa-air-pwf-gc-unsafe), some hot path from b avoids
/// D, and every cycle through D passes through b; else -1.
pub fn xa_air_opt_licm_sink_target(c: Val, um: Val, idom: Val, rn: Val, blocks: Vec<Val>, blkidx: Val, fuel: i64, unsafe_: Val) -> i64 {
    let us = um.get(nth(0, c));
    let b = nth(2, c);
    let d = if (us.is_none() ||
            (!(al_truthy(&(xa_air_opt_licm_sink_ptr_ok_p(c, um))))) ||
            (xa_air_opt_rn_get(rn, head(us))).is_none()) {
        -1
    } else {
        xa_air_opt_licm_sink_nca(head(us), tail(us), idom, rn, fuel)
    };
    if ((d < 0) || (d == b) || (xa_air_opt_rn_get(rn, b)).is_none() || unsafe_.contains_key(d)) {
        -1
    } else if (!(al_truthy(&(xa_air_opt_jt_dom_p(b, d, idom, fuel))))) {
        -1
    } else if (!(al_truthy(&(xa_air_opt_licm_sink_entry_ok_p(al_vec_ref(blocks, d), nth(0, c)))))) {
        -1
    } else if (!(al_truthy(&(xa_air_opt_licm_sink_avoid_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), d, b, HashMap::new(), blocks, blkidx))))) {
        -1
    } else if al_truthy(&(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, d), blkidx, None), d, b, HashMap::new(), blocks, blkidx))) {
        -1
    } else {
        d
    }
}

/// True when the raw pointer of candidate c has exactly its two reads (the store and the tag), both in c's block.
pub fn xa_air_opt_licm_sink_ptr_ok_p(c: Val, um: Val) -> Val {
    let pu = um.get(nth(1, c));
    ((xa_list_len(pu) == 2) && ((head(pu) == nth(2, c)) && (nth(1, pu) == nth(2, c))))
}

/// True when block blk can receive box r at its top: no parameter fact and no instruction of its pinned `h.refine`
/// prefix reads r (the triple goes after that prefix).
pub fn xa_air_opt_licm_sink_entry_ok_p(blk: Val, r: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let k = xa_air_opt_licm_sink_pfx(insts, 0, insts.len());
    let w = map_put(HashMap::new(), r, true);
    (
        ((head(xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), 0, w, HashMap::new(), HashMap::new(), None))).get(r)).is_none() &&
        ((head(xa_air_opt_licm_sink_use_insts(insts, 0, k, 0, w, HashMap::new(), cons(HashMap::new(), None)))).get(r)).is_none()
    )
}

/// True when some hot path from the successors wl of block b avoids block d and either returns to b or leaves the
/// function through a `ret` or tail call: only then does moving b's box into d save allocations. `cold` blocks and
/// paths ending in a trap do not count, since they rarely run; when every hot path from b passes through d, the box
/// is still made on (nearly) every run of b, and moving it would only reorder the code.
pub fn xa_air_opt_licm_sink_avoid_p(wl: Val, d: i64, b: i64, seen: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    if wl.is_none() {
        None
    } else if (head(wl) == b) {
        true
    } else if ((head(wl) == d) || seen.contains_key(head(wl))) {
        xa_air_opt_licm_sink_avoid_p(tail(wl), d, b, seen, blocks, blkidx)
    } else {
        let blk = al_vec_ref(blocks, head(wl));
        let ss = if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            None
        } else {
            xa_air_opt_blk_succs_opt(blk, blkidx, None)
        };
        if (ss.is_none() &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))))) &&
            al_truthy(&(xa_air_opt_licm_sink_ret_p(blk)))) {
            true
        } else {
            xa_air_opt_licm_sink_avoid_p(xa_rev_prepend(ss, tail(wl)), d, b, map_put(seen, head(wl), true), blocks, blkidx)
        }
    }
}

/// True when a block leaves the function normally (`ret` or a tail call), not through a trap.
pub fn xa_air_opt_licm_sink_ret_p(blk: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    (if (top == "ret") { true } else { string_eq_at(top, 0, "tailcall") })
}

/// rm (block -> index -> count of instructions removed from that index) with n instructions removed at block b, index i.
pub fn xa_air_opt_licm_sink_rm_add(rm: Val, b: i64, i: i64, n: i64) -> Val {
    map_put(rm, b, map_put({
        let bm = rm.get(b);
        if bm.is_none() {
            HashMap::new()
        } else {
            bm
        }
    }, i, n))
}

/// Targets of the candidates, in order: `(c . d)` with d the block c's box moves to, -2 when the box is deleted (each
/// of its reads is a forwarded unboxing read, set fw, or it has none) and -1 when it stays.
pub fn xa_air_opt_licm_sink_targets(cands: Val, um: Val, fw: Val, idom: Val, rn: Val, blocks: Vec<Val>, blkidx: Val, fuel: i64, unsafe_: Val, acc: Val) -> Val {
    if cands.is_none() {
        reverse(acc)
    } else {
        let c = head(cands);
        let r = nth(0, c);
        let d = (if ((fw.contains_key(r) || um.get(r).is_none()) &&
            al_truthy(&(xa_air_opt_licm_sink_ptr_ok_p(c, um)))) { -2 } else { (if fw.contains_key(r) { -1 } else { xa_air_opt_licm_sink_target(c, um, idom, rn, blocks, blkidx, fuel, unsafe_) }) });
        xa_air_opt_licm_sink_targets(tail(cands), um, fw, idom, rn, blocks, blkidx, fuel, unsafe_, cons(cons(c, d), acc))
    }
}

/// Allocation index -> batch leader index of the coalesced allocation runs of insts (xa-air-opt-l-scan-coalesce): the
/// allocations of one batch share one heap-limit check. An allocation outside every batch has no entry.
pub fn xa_air_opt_licm_sink_leaders(insts: Vec<Val>) -> Val {
    let n = insts.len();
    xa_air_opt_licm_sink_leaders_loop(0, n, xa_air_opt_l_scan_coalesce(insts, 0, n, -1, None, 0, None), -1, HashMap::new())
}

/// Tail-recursive walk backing xa-air-opt-licm-sink-leaders over the batch map bm (leader -> size, follower -> member).
pub fn xa_air_opt_licm_sink_leaders_loop(i: i64, n: i64, bm: Val, ld: i64, acc: Val) -> Val {
    let v = (if (bm.is_none() || (i >= n)) { None } else { bm.get(i) });
    if (i >= n) {
        acc
    } else if v.is_none() {
        xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, ld, acc)
    } else if al_eq(v, sym("member")) {
        xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, ld, map_put(acc, i, ld))
    } else {
        xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, i, map_put(acc, i, i))
    }
}

/// Per-block maps of the targets tg: `(tm . lms)`, tm block -> allocation index -> target and lms block -> batch
/// leaders (xa-air-opt-licm-sink-leaders).
pub fn xa_air_opt_licm_sink_tmaps(tg: Val, blocks: Vec<Val>, tm: Val, lms: Val) -> Val {
    if tg.is_none() {
        cons(tm, lms)
    } else {
        let c = head(head(tg));
        let b = nth(2, c);
        let bm = tm.get(b);
        xa_air_opt_licm_sink_tmaps(tail(tg), blocks, map_put(tm, b, map_put((if bm.is_none() { HashMap::new() } else { bm }), nth(3, c), tail(head(tg)))), if lms.contains_key(b) {
            lms
        } else {
            map_put(lms, b, xa_air_opt_licm_sink_leaders(xa_air_blk_insts(al_vec_ref(blocks, b))))
        })
    }
}

/// Allocation indices among ks whose batch leader in lm is ld, prepended to acc.
pub fn xa_air_opt_licm_sink_batch_of(ks: Val, lm: Val, ld: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if (lm.get(head(ks)) == ld) {
        xa_air_opt_licm_sink_batch_of(tail(ks), lm, ld, cons(head(ks), acc))
    } else {
        xa_air_opt_licm_sink_batch_of(tail(ks), lm, ld, acc)
    }
}

/// True when every allocation index of ks is a candidate box that is deleted or also moves to d (index -> target map bt).
pub fn xa_air_opt_licm_sink_batch_with_p(ks: Val, d: i64, bt: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&({
        let x = bt.get(head(ks));
        ((!x.is_none()) && ((x == d) || (x == -2)))
    })) {
        xa_air_opt_licm_sink_batch_with_p(tail(ks), d, bt)
    } else {
        None
    }
}

/// True when block d surely runs less often than block b: d is `cold`, ends in a trap, or lies off every cycle while b
/// is on one (a loop exit; every cycle through d would pass through b).
pub fn xa_air_opt_licm_sink_colder_p(b: i64, d: i64, blocks: Vec<Val>, blkidx: Val) -> Val {
    let blk = al_vec_ref(blocks, d);
    al_or(
        xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"),
        || if ((xa_air_opt_blk_succs_opt(blk, blkidx, None)).is_none() &&
                (!al_truthy(&(xa_air_opt_licm_sink_ret_p(blk))))) {
            true
        } else {
            if al_truthy(&(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b, -1, HashMap::new(), blocks, blkidx))) {
                (!(al_truthy(&(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(blk, blkidx, None), d, -1, HashMap::new(), blocks, blkidx)))))
            } else {
                None
            }
        }
    )
}

/// Batch rule for moving candidate c's box to d: kept when the box is not coalesced with another allocation of its
/// block (leaders lm), when d surely runs less often (xa-air-opt-licm-sink-colder-p), or when its whole batch is deleted
/// or moves to d (block target map bt). Otherwise the move would split the batch: the block keeps its heap-limit check
/// and d pays a second one on each run that still takes it.
pub fn xa_air_opt_licm_sink_batch_ok_p(c: Val, d: i64, lm: Val, bt: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    let ld = lm.get(nth(3, c));
    let ks = (if ld.is_none() { None } else { xa_air_opt_licm_sink_batch_of(map_keys(lm), lm, ld, None) });
    if tail(ks).is_none() {
        true
    } else {
        al_or(
            xa_air_opt_licm_sink_colder_p(nth(2, c), d, blocks, blkidx),
            || xa_air_opt_licm_sink_batch_with_p(ks, d, bt)
        )
    }
}

/// Plan of the moves and deletions over the targets tg: `(rm . ins)`, rm removing each moved or deleted triple (see
/// xa-air-opt-licm-sink-rm-add) and ins mapping each target block to its reversed list of arriving triples (allocation
/// marks stripped), in candidate order; tms = `(tm . lms)` from xa-air-opt-licm-sink-tmaps.
pub fn xa_air_opt_licm_sink_plan(tg: Val, tms: Val, blocks: Vec<Val>, blkidx: Val, rm: Val, ins: Val) -> Val {
    if tg.is_none() {
        cons(rm, ins)
    } else {
        let c = head(head(tg));
        let d = tail(head(tg));
        let b = nth(2, c);
        let j = nth(3, c);
        if (d == -2) {
            xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, xa_air_opt_licm_sink_rm_add(rm, b, j, 3), ins)
        } else if ((d < 0) ||
            (!(al_truthy(&(xa_air_opt_licm_sink_batch_ok_p(c, d, tail(tms).get(b), head(tms).get(b), blocks, blkidx)))))) {
            xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, rm, ins)
        } else {
            let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
            let tri = vec![
                xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, j)),
                al_vec_ref(insts, al_wrap((j + 1))),
                al_vec_ref(insts, al_wrap((j + 2)))
            ];
            xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, xa_air_opt_licm_sink_rm_add(rm, b, j, 3), map_put(ins, d, cons(tri, ins.get(d))))
        }
    }
}

/// Number of leading pinned instructions (such as `h.refine`) of insts[i..n).
pub fn xa_air_opt_licm_sink_pfx(insts: Vec<Val>, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xa_air_r1_pinned_inst_p(al_vec_ref(insts, i))))) {
        xa_air_opt_licm_sink_pfx(insts, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// insts[i..n), reversed onto acc, without the instructions bm (index -> count) removes and with the triples tris (in
/// order) placed at index k (after the refinement prefix). Allocation marks are stripped for recoalescing.
pub fn xa_air_opt_licm_sink_rw_insts(insts: Vec<Val>, i: i64, n: i64, bm: Val, k: i64, tris: Val, acc: Val) -> Val {
    let cnt = (if (bm.is_none() || (i >= n)) { None } else { bm.get(i) });
    if (i == k) {
        xa_air_opt_licm_sink_rw_insts(insts, i, n, bm, -1, None, xa_air_opt_licm_sink_push_tris(tris, acc))
    } else if (i >= n) {
        acc
    } else if (!cnt.is_none()) {
        xa_air_opt_licm_sink_rw_insts(insts, al_wrap((i + cnt)), n, bm, k, tris, acc)
    } else {
        xa_air_opt_licm_sink_rw_insts(insts, al_wrap((i + 1)), n, bm, k, tris, cons(xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i)), acc))
    }
}

/// Prepends the instructions of the triples tris, in order, to the reversed list acc.
pub fn xa_air_opt_licm_sink_push_tris(tris: Val, acc: Val) -> Val {
    if tris.is_none() {
        acc
    } else {
        let t3 = head(tris);
        xa_air_opt_licm_sink_push_tris(tail(tris), cons(nth(2, t3), cons(nth(1, t3), cons(nth(0, t3), acc))))
    }
}

/// Rewritten block: the instructions bm removes dropped, arriving triples placed after its refinement prefix, and its
/// allocation batches recomputed.
pub fn xa_air_opt_licm_sink_rw_blk(blk: Val, bm: Val, tris: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let n = insts.len();
    let k = (if tris.is_none() { -1 } else { xa_air_opt_licm_sink_pfx(insts, 0, n) });
    let ni = xa_air_list_to_vec(reverse(xa_air_opt_licm_sink_rw_insts(insts, 0, n, bm, k, tris, None)));
    head(xa_air_opt_l_coalesce_blk(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
    ))
}

/// Applies `(rm . ins)` to blocks[b..nb): only the blocks losing or gaining instructions change.
pub fn xa_air_opt_licm_sink_apply(blocks: Vec<Val>, b: i64, nb: i64, rm: Val, ins: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let bm = rm.get(b);
        let tris = reverse(ins.get(b));
        xa_air_opt_licm_sink_apply(blocks, al_wrap((b + 1)), nb, rm, ins, cons(
            if ((!bm.is_none()) || (!tris.is_none())) {
                xa_air_opt_licm_sink_rw_blk(blk, bm, tris)
            } else {
                blk
            },
            acc
        ))
    }
}

/// Name set of the boxes and raw pointers of the candidates.
pub fn xa_air_opt_licm_sink_want(cands: Val, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        xa_air_opt_licm_sink_want(tail(cands), map_put(map_put(acc, nth(0, head(cands)), true), nth(1, head(cands)), true))
    }
}

/// Box -> raw payload operand map of the candidates whose stored value is an SSA variable.
pub fn xa_air_opt_licm_sink_xmap(cands: Val, blocks: Vec<Val>, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        let c = head(cands);
        let x = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        );
        xa_air_opt_licm_sink_xmap(tail(cands), blocks, (if al_eq(xa_air_v_op_tag(x), sym("var")) { map_put(acc, nth(0, c), x) } else { acc }))
    }
}

/// Box R of xm an instruction unboxes, `(= (U f64) (l.load (type f64) R (i 3)))` (or `l.load.imm`), or nil.
pub fn xa_air_opt_licm_sink_unbox_of(ins: Val, xm: Val) -> Val {
    let ds = xa_air_opt_licm_sink_dst(ins);
    let args = (if ds.is_none() { None } else { xa_air_inst_args(ins) });
    let op = (if ds.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    if (((op == "l.load") || (op == "l.load.imm")) &&
        (xa_air_v_dst_type(ds).to_string() == "f64") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
        (xa_air_v_op_arg1(head(args)).to_string() == "f64") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(2, args), 3))) &&
        xm.contains_key(xa_air_v_op_arg1(nth(1, args)))) {
        xa_air_v_op_arg1(nth(1, args))
    } else {
        None
    }
}

/// Unboxing-read scan of insts[i..n) of block b: prepends `(R U b i)` to acc for each read U of a box R of xm.
pub fn xa_air_opt_licm_sink_fwd_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, xm: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let r = xa_air_opt_licm_sink_unbox_of(ins, xm);
        xa_air_opt_licm_sink_fwd_insts(insts, al_wrap((i + 1)), n, b, xm, if r.is_none() {
            acc
        } else {
            cons(vec![r, xa_air_v_dst_name(xa_air_opt_licm_sink_dst(ins)), b, i], acc)
        })
    }
}

/// xa-air-opt-licm-sink-fwd-insts over blocks[b..nb).
pub fn xa_air_opt_licm_sink_fwd(blocks: Vec<Val>, b: i64, nb: i64, xm: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_licm_sink_fwd(blocks, al_wrap((b + 1)), nb, xm, xa_air_opt_licm_sink_fwd_insts(insts, 0, insts.len(), b, xm, acc))
    }
}

/// Number of reads of each box among the unboxing reads rs, as a box -> count map.
pub fn xa_air_opt_licm_sink_fwd_counts(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_air_opt_licm_sink_fwd_counts(tail(rs), map_put(acc, head(head(rs)), {
            let k = acc.get(head(head(rs)));
            if k.is_none() {
                1
            } else {
                al_wrap((k + 1))
            }
        }))
    }
}

/// Forwarding plan over the unboxing reads rs: `(fw subst rm)`. A box every read of which (per the use map um) is an
/// unboxing read joins fw; each of its reads is removed in rm and its result maps to the raw payload in subst (exact:
/// the box is immutable and holds those very bits), so the box itself becomes dead. A box with any other read keeps its
/// reads: forwarding them would only stretch the raw value's live range, across calls included.
pub fn xa_air_opt_licm_sink_fwd_plan(rs: Val, cnt: Val, um: Val, xm: Val, st: Val) -> Val {
    if rs.is_none() {
        st
    } else {
        let r = head(rs);
        let box_ = nth(0, r);
        xa_air_opt_licm_sink_fwd_plan(tail(rs), cnt, um, xm, if (cnt.get(box_) == xa_list_len(um.get(box_))) {
            vec![
                map_put(nth(0, st), box_, true),
                map_put(nth(1, st), nth(1, r), xm.get(box_)),
                xa_air_opt_licm_sink_rm_add(nth(2, st), nth(2, r), nth(3, r), 1)
            ]
        } else {
            st
        })
    }
}

/// Candidates whose raw pointer has exactly its store and tag reads (xa-air-opt-licm-sink-ptr-ok-p) and whose payload
/// is not tainted: only such a box holds its payload for good and has no alias, so it may move, die or be forwarded.
pub fn xa_air_opt_licm_sink_clean_cands(cands: Val, um: Val, tm: Val, blocks: Vec<Val>, acc: Val) -> Val {
    if cands.is_none() {
        reverse(acc)
    } else {
        let c = head(cands);
        let x = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        );
        xa_air_opt_licm_sink_clean_cands(tail(cands), um, tm, blocks, if (al_truthy(&(xa_air_opt_licm_sink_ptr_ok_p(c, um))) &&
                (!(al_truthy(&(xa_air_pwf_gc_tainted_opnd_p(x, tm)))))) {
            cons(c, acc)
        } else {
            acc
        })
    }
}

/// Analysis and rewrite of a function with box candidates (see the section header). Only clean candidates count
/// (xa-air-opt-licm-sink-clean-cands); memo edges that need not carry a box pass nil (xa-air-pwf-memo-run), then
/// xa-air-opt-licm-sink-finish forwards, deletes and moves boxes. No new allocation lands where raw pointer bits are
/// live (xa-air-pwf-gc-unsafe).
pub fn xa_air_opt_licm_sink_run(fn_: Val, blocks0: Vec<Val>, nb: i64, cands0: Val, pm: Val) -> Val {
    let blkidx = xa_air_fn_blkidx(fn_);
    let us0 = xa_air_opt_licm_sink_uses(blocks0, 0, nb, xa_air_opt_licm_sink_want(cands0, HashMap::new()), pm, cons(HashMap::new(), None));
    if al_truthy(&(tail(us0))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks0, blkidx);
        let tm = xa_air_pwf_gc_taint(
            blocks0,
            nb,
            xa_air_pwf_gc_np_blks(blocks0, 0, nb, HashMap::new()),
            valtbl,
            blkidx,
            HashMap::new()
        );
        let unsafe_ = if (tm.len() == 0) {
            HashMap::new()
        } else {
            xa_air_pwf_gc_unsafe(nth(1, pri), blocks0, blkidx, tm)
        };
        let cands = xa_air_opt_licm_sink_clean_cands(cands0, head(us0), tm, blocks0, None);
        let blocks = if cands.is_none() {
            blocks0
        } else {
            xa_air_pwf_memo_run(blocks0, nb, cands, blkidx, valtbl, unsafe_)
        };
        let us = if al_eq(blocks, blocks0) {
            us0
        } else {
            xa_air_opt_licm_sink_uses(blocks, 0, nb, xa_air_opt_licm_sink_want(cands, HashMap::new()), pm, cons(HashMap::new(), None))
        };
        if (cands.is_none() || al_truthy(&(tail(us)))) {
            fn_
        } else {
            xa_air_opt_licm_sink_finish(fn_, blocks, (!(al_eq(blocks, blocks0))), nb, cands, head(us), pri, unsafe_)
        }
    }
}

/// Rewrite stage of xa-air-opt-licm-sink-run over blocks (memo edges already applied, memo-p when that changed
/// them) and the use map um: a box read only by unboxing reads is deleted with its reads forwarded to the raw payload
/// (xa-air-opt-licm-sink-fwd-plan), then the other boxes are deleted (no read) or moved. The rewrite is kept only when
/// every reachable use is still dominated by its definition (xa-air-opt-loop-fn-ok-p, a structural net).
pub fn xa_air_opt_licm_sink_finish(fn_: Val, blocks: Vec<Val>, memo_p: Val, nb: i64, cands: Val, um: Val, pri: Val, unsafe_: Val) -> Val {
    let blkidx = xa_air_fn_blkidx(fn_);
    let xm = xa_air_opt_licm_sink_xmap(cands, blocks, HashMap::new());
    let rs = xa_air_opt_licm_sink_fwd(blocks, 0, nb, xm, None);
    let fp = xa_air_opt_licm_sink_fwd_plan(rs, xa_air_opt_licm_sink_fwd_counts(rs, HashMap::new()), um, xm, vec![HashMap::new(), HashMap::new(), HashMap::new()]);
    let rn = xa_air_opt_build_rpo_num(nth(1, pri), 0, HashMap::new());
    let tg = xa_air_opt_licm_sink_targets(cands, um, nth(0, fp), nth(2, pri), rn, blocks, blkidx, al_wrap((nb + 2)), unsafe_, None);
    let pl = xa_air_opt_licm_sink_plan(tg, xa_air_opt_licm_sink_tmaps(tg, blocks, HashMap::new(), HashMap::new()), blocks, blkidx, nth(2, fp), HashMap::new());
    if ((head(pl).len() == 0) && (!al_truthy(&(memo_p)))) {
        fn_
    } else {
        let nfn = xa_air_opt_rebuild_fn_bi(
            fn_,
            xa_air_opt_apply_subst_blks(
                xa_air_opt_licm_sink_apply(blocks, 0, nb, head(pl), tail(pl), None),
                0,
                nb,
                nth(1, fp),
                None
            ),
            blkidx
        );
        if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
            nfn
        } else {
            fn_
        }
    }
}

/// Public cold-path `f64` box sinking over one function (see the section header): returns the rewritten function,
/// or fn itself when it is not `loop-opt`, has no box triple, or nothing changes.
pub fn xa_air_opt_licm_sink_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let st = if ((nb <= 1) ||
            xa_air_fn_blkidx(fn_).is_none() ||
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))))) ||
            (!(al_truthy(&(xa_air_opt_licm_sink_has_box_p(blocks, 0, nb)))))) {
        None
    } else {
        xa_air_opt_licm_sink_scan(blocks, 0, nb, vec![None, None, HashMap::new()])
    };
    if (st.is_none() ||
        (nth(0, st)).is_none() ||
        al_truthy(&(nth(1, st))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        xa_air_opt_licm_sink_run(fn_, blocks, nb, reverse(nth(0, st)), nth(2, st))
    }
}

/// Self-test assertion: nil on pass, the check name on failure.
pub fn xa_air_opt_licm_st_check(ok: Val, name: Val) -> Val {
    if al_truthy(&(ok)) {
        None
    } else {
        name
    }
}

/// Failing check names of a self-test result list, in order.
pub fn xa_air_opt_licm_st_fails(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if head(xs).is_none() {
        xa_air_opt_licm_st_fails(tail(xs), acc)
    } else {
        xa_air_opt_licm_st_fails(tail(xs), cons(head(xs), acc))
    }
}

/// Function record named `fname` in a module's function list, or nil.
pub fn xa_air_opt_licm_st_find_fn_loop(fns: Val, fname: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)) == fname) {
        head(fns)
    } else {
        xa_air_opt_licm_st_find_fn_loop(tail(fns), fname)
    }
}

/// Function record named `fname` in an AIR module, or nil.
pub fn xa_air_opt_licm_st_find_fn(mod_: Val, fname: Val) -> Val {
    xa_air_opt_licm_st_find_fn_loop(xa_air_mod_funcs(mod_), fname)
}

/// True when an instruction vector defines `dn`.
pub fn xa_air_opt_licm_st_insts_def_p(insts: Val, i: i64, n: i64, dn: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(al_vec_ref(insts, i)), dn))) {
        true
    } else {
        xa_air_opt_licm_st_insts_def_p(insts, al_wrap((i + 1)), n, dn)
    }
}

/// Name of the block defining SSA value `dn` (parameter or instruction) among blocks `b..nb-1`, or nil.
pub fn xa_air_opt_licm_st_def_loop(blocks: Val, b: i64, nb: i64, dn: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), dn))) ||
            al_truthy(&(xa_air_opt_licm_st_insts_def_p(insts, 0, insts.len(), dn)))) {
            xa_air_blk_name(blk)
        } else {
            xa_air_opt_licm_st_def_loop(blocks, al_wrap((b + 1)), nb, dn)
        }
    }
}

/// Name of the block defining SSA value `dn` in a function, or nil.
pub fn xa_air_opt_licm_st_def_blk(fn_: Val, dn: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_opt_licm_st_def_loop(blocks, 0, blocks.len(), dn)
}

/// Positive fixtures: simple, entry-header, nested, constant-divisor, header-load and fixnum-bits hoisting.
pub fn xa_air_opt_licm_st_pos_src() -> Val {
    concat("  (func licm_simple ((n i64) (k i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((n i64) (k i64))\n", "      (= (k3 i64) (l.mul k (i 3)))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (kk i64) (l.mul k (i 7)))\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (t1 i64) (l.add kk k3))\n", "      (= (q5 i64) (l.sdiv t1 (i 5)))\n", "      (= (t2 i64) (l.add acc q5))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 t2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_entry ((i i64) (n i64) (a i64) (acc i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((i i64) (n i64) (a i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (a2 i64) (l.mul a a))\n", "      (= (a3 i64) (l.add a2 (i 5)))\n", "      (= (s i64) (l.add acc a3))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (entry i2 n a s)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_nested ((n i64) (m i64) (k i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (m i64) (k i64))\n", "      (jump (oh (i 0) (i 0))))\n", "    (block oh ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c opre done))\n", "    (block opre ()\n", "      (jump (ih (i 0) acc)))\n", "    (block ih ((j i64) (acc2 i64)) (attrs loop-header)\n", "      (= (c2 b1) (l.lt j m))\n", "      (br c2 ibody olatch))\n", "    (block ibody ()\n", "      (= (kk i64) (l.mul k (i 9)))\n", "      (= (ik i64) (l.mul i kk))\n", "      (= (s i64) (l.add acc2 ik))\n", "      (= (j2 i64) (l.add j (i 1)))\n", "      (jump (ih j2 s)))\n", "    (block olatch ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (oh i2 acc2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_load ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (q ptr) (l.ptr.add p (i 16)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (w i64) (l.load (type i64) q (i 0)))\n", "      (= (s i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 s)))\n", "    (block done ()\n", "      (ret acc)))\n")
}

/// Negative fixtures: guarded/zero division, loads across a store or call, missing preheader, GC-moved pointer bits.
pub fn xa_air_opt_licm_st_neg_src() -> Val {
    concat("  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n", "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n", "  (func licm_div ((n i64) (d i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((n i64) (d i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c chk done))\n", "    (block chk ()\n", "      (= (nz b1) (l.ne d (i 0)))\n", "      (br nz dv skip))\n", "    (block dv ()\n", "      (= (qd i64) (l.sdiv n d))\n", "      (= (q0 i64) (l.sdiv n (i 0)))\n", "      (= (s i64) (l.add qd q0))\n", "      (jump (lt s)))\n", "    (block skip ()\n", "      (jump (lt acc)))\n", "    (block lt ((a2 i64))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_store ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read write div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (l.store (type i64) p (i 8) i)\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_call ((x val) (fx val (fix)) (n i64)) -> (i64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((x val) (fx val (fix)) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) x (i 7)))\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (xb i64) (l.val.bits x))\n", "      (= (xm i64) (l.and xb (i 4095)))\n", "      (= (fb i64) (l.val.bits fx))\n", "      (= (fm i64) (l.sar fb (i 3)))\n", "      (= (r val) (call helper x))\n", "      (= (s1 i64) (l.add acc xm))\n", "      (= (s2 i64) (l.add s1 fm))\n", "      (= (s i64) (l.add s2 ln))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 s)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_nopre ((n i64) (k i64) (f b1)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (k i64) (f b1))\n", "      (br f a b))\n", "    (block a ()\n", "      (jump (hdr (i 0))))\n", "    (block b ()\n", "      (jump (hdr (i 1))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (kk i64) (l.mul k (i 7)))\n", "      (= (i2 i64) (l.add i kk))\n", "      (= (c b1) (l.lt i2 n))\n", "      (br c (hdr i2) done))\n", "    (block done ()\n", "      (ret i)))\n")
}

/// Round-2 regression fixtures: narrow divisors that truncate to zero, a hoisted `len-of` fact whose referent is a
/// free re-tag, and an all-immediate header load ahead of a variable header load.
pub fn xa_air_opt_licm_st_r2_src() -> Val {
    concat("  (func licm_divw ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (q8 i8) (l.sdiv x8 (i 256)))\n", "      (= (q16 i16) (l.udiv x16 (i 65536)))\n", "      (= (q32 i32) (l.srem x32 (i 4294967296)))\n", "      (= (q8n i8) (l.urem x8 (i -256)))\n", "      (= (q8ok i8) (l.sdiv x8 (i 3)))\n", "      (= (q64ok i64) (l.sdiv x64 (i 4294967296)))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_lenof ((x val) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x val) (k i64) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (xb i64) (l.val.bits x))\n", "      (= (y i64) (l.and k (i 7)) (facts (len-of xb)))\n", "      (= (i2 i64) (l.add i y))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_ldimm ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (g i64) (l.load (type i64) (data licm_d) (i 0)))\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n")
}

/// Round-3 fixtures: `f64` constants moved on their own (and kept in loops with calls), merged duplicates, length
/// words of packed vectors and strings moved from body blocks (kept across hot calls and for non-length offsets), and
/// a register-pressure-bound loop whose optional length load stays.
pub fn xa_air_opt_licm_st_r3_src() -> Val {
    concat("  (func licm_fc ((n i64) (x f64)) -> (f64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (x f64))\n", "      (jump (hdr (i 0) x)))\n", "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a1 f64) (l.fmul acc k1))\n", "      (= (c2 b1) (l.lt i (i 7)))\n", "      (br c2 two (lt a1)))\n", "    (block two ()\n", "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a2 f64) (l.fadd a1 k2))\n", "      (jump (lt a2)))\n", "    (block lt ((a3 f64))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a3)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_fc_call ((n i64) (v val) (x f64)) -> (f64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((n i64) (v val) (x f64))\n", "      (jump (hdr (i 0) x)))\n", "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (kc f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a1 f64) (l.fmul acc kc))\n", "      (= (r val) (call helper v))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a1)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_len ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (lv i64) (l.load (type i64) v (i 3)))\n", "      (= (ls i64) (l.load (type i64) s (i 6)))\n", "      (= (dw i64) (l.load (type i64) w (i 11)))\n", "      (= (t1 i64) (l.add lv ls))\n", "      (= (t2 i64) (l.add t1 dw))\n", "      (= (a2 i64) (l.add acc t2))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_len_call ((v val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((v val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (lc i64) (l.load (type i64) v (i 3)))\n", "      (= (r val) (call helper v))\n", "      (= (a2 i64) (l.add acc lc))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", xa_air_opt_licm_st_press_src())
}

/// A loop carrying nine `i64` values next to an invariant vector: its optional length load would push the GP pressure
/// past the cap (xa-air-opt-licm-gp-cap), so it stays in the body.
pub fn xa_air_opt_licm_st_press_src() -> Val {
    concat("  (func licm_press ((v val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n", "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lp i64) (l.load (type i64) v (i 3)))\n", "      (= (b2 i64) (l.add b lp))\n", "      (= (c2 i64) (l.add c b))\n", "      (= (d2 i64) (l.add d c))\n", "      (= (e2 i64) (l.add e d))\n", "      (= (f2 i64) (l.add f e))\n", "      (= (g2 i64) (l.add g f))\n", "      (= (h2 i64) (l.add h g))\n", "      (= (j2 i64) (l.add j h))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n", "    (block done ()\n", "      (ret j)))\n")
}

/// Round-3 checks over the transformed module `m`.
pub fn xa_air_opt_licm_st_r3_checks(m: Val) -> Val {
    let fc = xa_air_opt_licm_st_find_fn(m, "licm_fc");
    vec![
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fc", "k1", "entry"), "licm-fconst-hoisted"),
        xa_air_opt_licm_st_check(((!fc.is_none()) && (xa_air_opt_licm_st_def_blk(fc, "k2")).is_none()), "licm-fconst-merged"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fc_call", "kc", "body"), "licm-fconst-call-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "lv", "entry"), "licm-vlen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "ls", "entry"), "licm-slen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "dw", "body"), "licm-vdata-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "t1", "entry"), "licm-vlen-user"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len_call", "lc", "body"), "licm-vlen-hot-call"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press", "lp", "body"), "licm-budget-keeps")
    ]
}

/// Round-4 fixtures (budget drops and `len-of` facts): a moved instruction whose only link to a length load the
/// budget leaves in the loop is a `(len-of ..)` fact, once under register pressure and once in a loop over the size
/// bound; and an `f64` constant whose merged duplicate a moved addition reads, under FP pressure.
pub fn xa_air_opt_licm_st_r4_src() -> Val {
    concat("  (func licm_press_lenof ((v val ((kind string))) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind string))) (k i64) (n i64))\n", "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n", "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lp i64) (l.load (type i64) v (i 6)))\n", "      (= (y i64) (l.add k (i 7)) (facts (len-of lp)))\n", "      (= (b2 i64) (l.add b lp))\n", "      (= (c2 i64) (l.add c y))\n", "      (= (d2 i64) (l.add d c))\n", "      (= (e2 i64) (l.add e d))\n", "      (= (f2 i64) (l.add f e))\n", "      (= (g2 i64) (l.add g f))\n", "      (= (h2 i64) (l.add h g))\n", "      (= (j2 i64) (l.add j h))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n", "    (block done ()\n", "      (ret j)))\n", "  (func licm_big_lenof ((v val ((kind f64-vec))) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (k i64) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lq i64) (l.load (type i64) v (i 3)))\n", "      (= (yq i64) (l.add k (i 7)) (facts (len-of lq)))\n", "      (= (a2 i64) (l.add acc yq))\n", "      (jump (c0)))\n", xa_air_opt_licm_st_chain(0, 65, ""), "    (block c65 ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", xa_air_opt_licm_st_fdup_src())
}

/// Blocks `c<k>` .. `c<n-1>` of a straight chain, each jumping to the next (so `c<n>` closes it).
pub fn xa_air_opt_licm_st_chain(k: i64, n: i64, acc: Val) -> Val {
    if (k >= n) {
        acc
    } else {
        xa_air_opt_licm_st_chain(al_wrap((k + 1)), n, concat(acc, "    (block c", k.to_string(), " ()\n      (jump (c", (al_wrap((k + 1))).to_string(), ")))\n"))
    }
}

/// Nine `f64` values carried around a loop that reads a constant twice: once by itself, once through an invariant
/// addition; the merged constant is read by a moved instruction, so it is not an optional move.
pub fn xa_air_opt_licm_st_fdup_src() -> Val {
    concat("  (func licm_fdup ((x f64) (n i64)) -> (f64)\n", "    (attrs (effects div))\n", "    (block entry ((x f64) (n i64))\n", "      (jump (hdr (i 0) x x x x x x x x x)))\n", "    (block hdr ((i i64) (p0 f64) (p1 f64) (p2 f64) (p3 f64) (p4 f64) (p5 f64) (p6 f64) (p7 f64) (p8 f64))\n", "      (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (q0 f64) (l.fmul p0 k1))\n", "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (fa f64) (l.fadd x k2))\n", "      (= (q1 f64) (l.fadd p1 fa))\n", "      (= (q2 f64) (l.fadd p2 p1))\n", "      (= (q3 f64) (l.fadd p3 p2))\n", "      (= (q4 f64) (l.fadd p4 p3))\n", "      (= (q5 f64) (l.fadd p5 p4))\n", "      (= (q6 f64) (l.fadd p6 p5))\n", "      (= (q7 f64) (l.fadd p7 p6))\n", "      (= (q8 f64) (l.fadd p8 p7))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 q0 q1 q2 q3 q4 q5 q6 q7 q8)))\n", "    (block done ()\n", "      (ret p8)))\n", xa_air_opt_licm_st_cstr_src())
}

/// Round-4 checks over the transformed module `m`.
pub fn xa_air_opt_licm_st_r4_checks(m: Val) -> Val {
    vec![
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "lp", "body"), "licm-press-lenof-victim"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "y", "body"), "licm-press-lenof-fact"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "lq", "body"), "licm-big-lenof-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "yq", "body"), "licm-big-lenof-fact"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fdup", "fa", "entry"), "licm-fdup-merged-need"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_ok", "b", "pre"), "licm-cstr-ok-hoists"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_both", "b", "body"), "licm-cstr-both-arms-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_pre0", "b", "body"), "licm-cstr-pre0-stays")
    ]
}

/// AIR-L GVN fixtures for arithmetic: a duplicate untag in one block, a dominating add reused by a later block, a
/// duplicate kept across a call (raw bits die at a barrier), a pre-loop untag recomputed inside a loop and an untag a
/// `cold` block recomputes rather than stretching the hot one across the hot path.
pub fn xa_air_opt_licm_st_gvn_src() -> Val {
    concat("(air-module licm_gvn_st (attrs privileged)\n", "  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n", "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n", "  (func g_dup ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (= (s1 i64) (l.sar x (i 3)))\n", "      (= (s2 i64) (l.sar x (i 3)))\n", "      (= (a1 i64) (l.add x (i 8)))\n", "      (= (m i64) (l.mul s1 s2))\n", "      (br f yes no))\n", "    (block yes ()\n", "      (= (a2 i64) (l.add x (i 8)))\n", "      (= (r1 i64) (l.add a2 m))\n", "      (ret r1))\n", "    (block no ()\n", "      (= (r2 i64) (l.add a1 m))\n", "      (ret r2)))\n", "  (func g_call ((x i64) (v val)) -> (i64)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((x i64) (v val))\n", "      (= (s1 i64) (l.shl x (i 3)))\n", "      (= (r val) (call helper v))\n", "      (= (s2 i64) (l.shl x (i 3)))\n", "      (= (tt i64) (l.add s1 s2))\n", "      (ret tt)))\n", "  (func g_loop ((x i64) (n i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x i64) (n i64))\n", "      (= (s0 i64) (l.sar x (i 2)))\n", "      (jump (hdr (i 0) s0)))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (s3 i64) (l.sar x (i 2)))\n", "      (= (a2 i64) (l.xor acc s3))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func g_cold ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (= (s1 i64) (l.sar x (i 3)))\n", "      (= (n1 i64) (l.neg x))\n", "      (= (f1 f64) (l.cvt.f64.i64 x))\n", "      (br f hot slow))\n", "    (block hot ()\n", "      (= (h1 i64) (l.cvt.i64.f64 f1))\n", "      (= (h2 i64) (l.add s1 n1))\n", "      (= (h3 i64) (l.add h2 h1))\n", "      (ret h3))\n", "    (block slow () (attrs cold)\n", "      (= (s2 i64) (l.sar x (i 3)))\n", "      (= (n2 i64) (l.neg x))\n", "      (= (f2 f64) (l.cvt.f64.i64 x))\n", "      (= (k2 i64) (l.cvt.i64.f64 f2))\n", "      (= (r1 i64) (l.add s2 n2))\n", "      (= (r i64) (l.add r1 k2))\n", "      (ret r))))\n")
}

/// Runs the GVN fixtures through the AIR-L pipeline: returns failing check names (nil on success).
pub fn xa_air_opt_licm_gvn_selftest() -> Val {
    let pr = xa_air_parse_str(xa_air_opt_licm_st_gvn_src());
    let lr = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_l_mod(tail(pr)) });
    let m = (if al_truthy(&(xa_air_err_p(lr))) { None } else { tail(lr) });
    let v = (if m.is_none() { None } else { head(xa_air_verify_mod_opts(m, true)) });
    let fd = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "g_dup") });
    let fc = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "g_call") });
    let fl = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "g_loop") });
    let fk = (if m.is_none() { None } else { xa_air_opt_licm_st_find_fn(m, "g_cold") });
    if m.is_none() {
        vec!["gvn-arith-parse"]
    } else {
        xa_air_opt_licm_st_fails(vec![
            xa_air_opt_licm_st_check((!v.is_none()), "gvn-arith-verify"),
            xa_air_opt_licm_st_check(((!fd.is_none()) && (xa_air_opt_st_count_op(fd, "l.sar") == 1)), "gvn-arith-same-blk"),
            xa_air_opt_licm_st_check(((!fd.is_none()) && (xa_air_opt_licm_st_def_blk(fd, "a2")).is_none()), "gvn-arith-dom"),
            xa_air_opt_licm_st_check(((!fc.is_none()) && (xa_air_opt_st_count_op(fc, "l.shl") == 2)), "gvn-arith-barrier"),
            xa_air_opt_licm_st_check(((!fl.is_none()) && (xa_air_opt_st_count_op(fl, "l.sar") == 2)), "gvn-arith-loop-hdr"),
            xa_air_opt_licm_st_check(((!fk.is_none()) && (xa_air_opt_st_count_op(fk, "l.sar") == 2)), "gvn-arith-cold"),
            xa_air_opt_licm_st_check((
                (!fk.is_none()) &&
                (
                    (xa_air_opt_st_count_op(fk, "l.neg") == 2) &&
                    (xa_air_opt_st_count_op(fk, "l.cvt.f64.i64") == 2)
                )
            ), "gvn-arith-cold-1arg")
        ], None)
    }
}

/// Parses, hoists and verifies the privileged fixture module, returning `(fn-or-nil verify-ok)` lookups by name.
pub fn xa_air_opt_licm_st_mod() -> Val {
    let src = concat("(air-module licm_st (attrs privileged) (data licm_d string \"abcdefgh\")\n", concat(xa_air_opt_licm_st_pos_src(), concat(xa_air_opt_licm_st_neg_src(), concat(xa_air_opt_licm_st_r2_src(), concat(xa_air_opt_licm_st_r3_src(), concat(xa_air_opt_licm_st_r4_src(), ")\n"))))));
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        None
    } else {
        let m = xa_air_opt_licm_mod(tail(pr));
        let v0 = xa_air_verify_mod_opts(tail(pr), true);
        let v1 = xa_air_verify_mod_opts(m, true);
        vec![m, (!head(v0).is_none()), (!head(v1).is_none())]
    }
}

/// True when SSA value `dn` of function `fname` is defined in a block named `bname` (nil `bname`: any block 0).
pub fn xa_air_opt_licm_st_at_p(m: Val, fname: Val, dn: Val, bname: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    (
        (!fn_.is_none()) &&
        (xa_air_opt_licm_st_def_blk(fn_, dn) == (if bname.is_none() { xa_air_blk_name(xa_air_fn_blocks(fn_)[0]) } else { bname }))
    )
}

/// Round-2 checks over the transformed module `m`: truncated-zero divisors stay, non-zero ones move, a `len-of`
/// referent moves with its user, and an immediate header load stays ordered before the variable load it precedes.
pub fn xa_air_opt_licm_st_r2_checks(m: Val) -> Val {
    vec![
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8", "body"), "licm-div-i8-256"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q16", "body"), "licm-div-i16-65536"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q32", "body"), "licm-div-i32-2^32"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8n", "body"), "licm-div-i8-neg256"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8ok", "entry"), "licm-div-i8-3"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q64ok", "entry"), "licm-div-i64-2^32"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_lenof", "y", "entry"), "licm-lenof-user"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_lenof", "xb", "entry"), "licm-lenof-referent"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_ldimm", "g", "entry"), "licm-ldimm-kept"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_ldimm", "ln", "entry"), "licm-ldimm-next")
    ]
}

/// Runs the LICM self-test: positive hoists land in the expected preheaders, every negative stays put, and the
/// transformed module passes the privileged AIR verifier. Returns nil on success or a list of failing check names.
pub fn xa_air_opt_licm_selftest() -> Val {
    let r = xa_air_opt_licm_st_mod();
    if r.is_none() {
        vec!["licm-parse"]
    } else {
        let m = nth(0, r);
        let entry_fn = xa_air_opt_licm_st_find_fn(m, "licm_entry");
        let checks = vec![
            xa_air_opt_licm_st_check(nth(1, r), "licm-fixture-verify"),
            xa_air_opt_licm_st_check(nth(2, r), "licm-out-verify"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "kk", "entry"), "licm-simple-kk"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "t1", "entry"), "licm-simple-t1"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "q5", "entry"), "licm-simple-div5"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "c", "hdr"), "licm-simple-b1-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "i2", "body"), "licm-simple-iv-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_entry", "a3", None), "licm-entry-a3"),
            xa_air_opt_licm_st_check(((!entry_fn.is_none()) && (!(xa_air_blk_name(xa_air_fn_blocks(entry_fn)[0]) == "entry"))), "licm-entry-preheader"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nested", "kk", "entry"), "licm-nested-outer"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nested", "ik", "opre"), "licm-nested-inner"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "ln", "entry"), "licm-load-hdr"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "q", "entry"), "licm-ptr-add"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "w", "body"), "licm-load-body-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_div", "qd", "dv"), "licm-div-guarded"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_div", "q0", "dv"), "licm-div-zero"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_store", "ln", "hdr"), "licm-load-store"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "ln", "hdr"), "licm-load-call"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "xm", "body"), "licm-gc-ptr-bits"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "fm", "entry"), "licm-gc-fix-bits"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nopre", "kk", "hdr"), "licm-no-preheader")
        ];
        append(
            xa_air_opt_licm_st_fails(append(
                checks,
                append(
                    xa_air_opt_licm_st_r2_checks(m),
                    append(xa_air_opt_licm_st_r3_checks(m), xa_air_opt_licm_st_r4_checks(m))
                )
            ), None),
            append(xa_air_opt_licm_gvn_selftest(), xa_air_opt_licm_sink_selftest())
        )
    }
}

/// True if every instruction in pure header `insts` is a single-dst trap-free scalar op safe to duplicate on entry.
// local
fn xa_air_opt_l_hdr_pure_insts_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            ((op == "l.val.bits") ||
                (op == "l.fix.word") ||
                (op == "h.const") ||
                (op == "l.add") ||
                (op == "l.sub") ||
                (op == "l.and") ||
                (op == "l.or") ||
                (op == "l.xor") ||
                (op == "l.shl") ||
                (op == "l.shr") ||
                (op == "l.sar") ||
                (op == "l.lt") ||
                (op == "l.le") ||
                (op == "l.gt") ||
                (op == "l.ge") ||
                (op == "l.eq") ||
                (op == "l.ne") ||
                (op == "l.ult") ||
                (op == "l.ule") ||
                (op == "l.ugt") ||
                (op == "l.uge"))) {
            xa_air_opt_l_hdr_pure_insts_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Clones pure header instructions with fresh SSA dst names and param/def substitution `sm`, returning `(vec . sm)`.
// local
fn xa_air_opt_l_hdr_clone_insts(insts: Val, i: Val, n: Val, dpfx: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), sm)
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let onm = xa_air_v_dst_name(d0);
        let nnm = concat(dpfx, i.to_string());
        let nargs = xa_air_opt_l_fd_subst_ops(xa_air_inst_args(ins), sm, None);
        let nins = xa_air_mk_inst(
            vec![vec![nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_opt_l_hdr_clone_insts(insts, al_wrap((i + 1)), n, dpfx, map_put(sm, onm, vec![sym("var"), nnm]), cons(nins, acc))
    }
}

/// Checks if block `b-body` (with 0 params) ends with a Tier-1 sandbox guard `(tc.load sandbox == 2) -> trap`
/// preceded only by pure trap-free scalar ops (`xa-air-opt-l-hdr-pure-insts-p`).
// local
fn xa_air_opt_l_hdr_sb_body_p(blocks: Val, blkidx: Val, b_body: Val) -> Val {
    if (b_body.is_none() || (b_body <= 0)) {
        None
    } else {
        let blk = al_vec_ref(blocks, b_body);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let term = xa_air_blk_term(blk);
        if ((!xa_air_blk_params(blk).is_none()) ||
            (ni < 2) ||
            (ni > 8) ||
            term.is_none() ||
            (!(xa_air_term_op(term).to_string() == "br")) ||
            (!(al_truthy(&(xa_air_opt_l_hdr_pure_insts_p(insts, 0, al_wrap((ni - 2)))))))) {
            None
        } else {
            let i0 = al_vec_ref(insts, al_wrap((ni - 2)));
            let i1 = al_vec_ref(insts, al_wrap((ni - 1)));
            let d0s = xa_air_inst_dsts(i0);
            let d1s = xa_air_inst_dsts(i1);
            let vsb = (if (pairp(d0s) && tail(d0s).is_none()) { xa_air_v_dst_name(head(d0s)) } else { None });
            let veq = (if (pairp(d1s) && tail(d1s).is_none()) { xa_air_v_dst_name(head(d1s)) } else { None });
            let ta = xa_air_term_args(term);
            let c0 = nth(0, ta);
            let bt = nth(1, ta);
            let bf = nth(2, ta);
            if (!vsb.is_none()) {
                if (!veq.is_none()) {
                    if al_truthy(&(xa_air_opt_l_sbpos_tc_sb_p(
                            xa_air_inst_op(i0).to_string(),
                            xa_air_inst_args(i0),
                            xa_air_inst_attrs(i0)
                        ))) {
                        if (xa_air_inst_op(i1).to_string() == "l.eq") {
                            if (xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), 2) == vsb) {
                                if al_eq(xa_air_v_op_tag(c0), sym("var")) {
                                    if (xa_air_v_op_arg1(c0) == veq) {
                                        if al_eq(xa_air_v_op_tag(bt), sym("blk-ref")) {
                                            if al_eq(xa_air_v_op_tag(bf), sym("blk-ref")) {
                                                xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, blkidx.get(xa_air_v_op_arg1(bt)))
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
    }
}

/// True if `b-exit` is a 0-inst 0-param `(ret v)` block safe to clone onto the peeled 0-trip exit edge.
// local
fn xa_air_opt_l_hdr_simple_ret_p(blocks: Val, b_exit: Val) -> Val {
    if (b_exit.is_none() || (b_exit <= 0)) {
        None
    } else {
        let blk = al_vec_ref(blocks, b_exit);
        let tm = xa_air_blk_term(blk);
        (
            xa_air_blk_params(blk).is_none() &&
            (
                (xa_air_blk_insts(blk).len() == 0) &&
                (
                    (!tm.is_none()) &&
                    ((xa_air_term_op(tm).to_string() == "ret") && (xa_list_len(xa_air_term_args(tm)) == 1))
                )
            )
        )
    }
}

/// W13B: 0-trip-safe 1-hop counted-loop sandbox peeling: when pure loop header `B_hdr` has mixed `sb=nil`/`sb=t`
/// preds and branches to a 0-inst `ret` exit vs a sandbox-checked loop body, peel `B_pre_hdr -> (ret | B_pre_sb -> B_hdr)`.
pub fn xa_air_opt_l_sbpos_try_split_hdr(rpo: Val, blocks: Val, preds: Val, in_m: Val, out_m: Val, blkidx: Val, info: Val, nb: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let b = head(rpo);
        let st = in_m.get(b);
        let ps = preds.get(b);
        if ((b == 0) ||
            st.is_none() ||
            al_truthy(&(nth(0, st))) ||
            al_eq(ps, sym("handler")) ||
            (!pairp(ps)) ||
            (!pairp(tail(ps)))) {
            xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
        } else {
            let blk = al_vec_ref(blocks, b);
            let bn = xa_air_blk_name(blk);
            let insts = xa_air_blk_insts(blk);
            let ni = insts.len();
            let term = xa_air_blk_term(blk);
            let hnm = concat("__sbhdr_", nb.to_string());
            let pnm = concat("__sbpre_", nb.to_string());
            let tnm = concat("__sbtrp_", nb.to_string());
            let enm = concat("__sbex_", nb.to_string());
            let hpfx = concat("__sbh_", nb.to_string(), "_");
            let ppfx = concat("__sbp_", nb.to_string(), "_");
            let dpfx = concat("__sbd_", nb.to_string(), "_");
            let vsb = concat("__sbv_", nb.to_string());
            let veq = concat("__sbe_", nb.to_string());
            if ((ni > 8) ||
                term.is_none() ||
                (!(xa_air_term_op(term).to_string() == "br")) ||
                blkidx.contains_key(hnm) ||
                blkidx.contains_key(pnm) ||
                blkidx.contains_key(tnm) ||
                blkidx.contains_key(enm) ||
                al_truthy(&(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, hpfx, hpfx.len(), vsb, veq))) ||
                al_truthy(&(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, ppfx, ppfx.len(), vsb, veq))) ||
                al_truthy(&(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, dpfx, dpfx.len(), vsb, veq))) ||
                (!(al_truthy(&(xa_air_opt_l_hdr_pure_insts_p(insts, 0, ni))))) ||
                (xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None)).is_none()) {
                xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
            } else {
                let ta = xa_air_term_args(term);
                let c_op = nth(0, ta);
                let bt_op = nth(1, ta);
                let bf_op = nth(2, ta);
                let bt = if al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) {
                    blkidx.get(xa_air_v_op_arg1(bt_op))
                } else {
                    None
                };
                let bf = if al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) {
                    blkidx.get(xa_air_v_op_arg1(bf_op))
                } else {
                    None
                };
                let body_t = if (!(bt == b)) {
                    if (!(bf == b)) {
                        if (!(bt == bf)) {
                            if xa_air_v_op_arg2(bt_op).is_none() {
                                if xa_air_v_op_arg2(bf_op).is_none() {
                                    if al_truthy(&(xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bt))) {
                                        xa_air_opt_l_hdr_simple_ret_p(blocks, bf)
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
                let body_f = if (!al_truthy(&(body_t))) {
                    if (!(bt == b)) {
                        if (!(bf == b)) {
                            if (!(bt == bf)) {
                                if xa_air_v_op_arg2(bt_op).is_none() {
                                    if xa_air_v_op_arg2(bf_op).is_none() {
                                        if al_truthy(&(xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bf))) {
                                            xa_air_opt_l_hdr_simple_ret_p(blocks, bt)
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
                if (!(al_truthy(&(body_t)) || al_truthy(&(body_f)))) {
                    xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
                } else {
                    let b_ex = (if al_truthy(&(body_t)) { bf } else { bt });
                    let bps = xa_air_blk_params(blk);
                    let hp = xa_air_opt_l_sbpos_mk_pre_params(bps, hpfx, 0, None, None);
                    let pp = xa_air_opt_l_sbpos_mk_pre_params(bps, ppfx, 0, None, None);
                    let sm0 = xa_air_opt_l_fd_subst_map(bps, tail(hp), HashMap::new());
                    let cl = xa_air_opt_l_hdr_clone_insts(insts, 0, ni, dpfx, sm0, None);
                    let c_pre = xa_air_opt_subst_op(c_op, tail(cl));
                    let ex_tm = xa_air_blk_term(al_vec_ref(blocks, b_ex));
                    let ex_ret = xa_air_opt_subst_op(head(xa_air_term_args(ex_tm)), tail(cl));
                    let ref_sb = vec![sym("blk-ref"), pnm, tail(hp)];
                    let ref_ex = vec![sym("blk-ref"), enm, None];
                    let b_phdr = xa_air_mk_blk(
                        nb,
                        hnm,
                        head(hp),
                        head(cl),
                        xa_air_mk_term(
                            "br",
                            vec![
                                c_pre,
                                (if al_truthy(&(body_t)) { ref_sb } else { ref_ex }),
                                (if al_truthy(&(body_t)) { ref_ex } else { ref_sb })
                            ],
                            None,
                            None
                        ),
                        None
                    );
                    let b_psb = xa_air_mk_blk(
                        al_wrap((nb + 1)),
                        pnm,
                        head(pp),
                        xa_air_list_to_vec(
                            vec![
                                xa_air_mk_inst(
                                    vec![vec![vsb, "i64"]],
                                    "l.tc.load",
                                    vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
                                    None,
                                    None,
                                    None
                                ),
                                xa_air_mk_inst(
                                    vec![vec![veq, "b1"]],
                                    "l.eq",
                                    vec![vec![sym("var"), vsb], vec![sym("imm-i"), 2]],
                                    None,
                                    None,
                                    None
                                )
                            ]
                        ),
                        xa_air_mk_term(
                            "br",
                            vec![vec![sym("var"), veq], vec![sym("blk-ref"), tnm, None], vec![sym("blk-ref"), bn, tail(pp)]],
                            None,
                            None
                        ),
                        None
                    );
                    let b_trp = xa_air_mk_blk(
                        al_wrap((nb + 2)),
                        tnm,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "cap"]], None, None),
                        vec!["cold"]
                    );
                    let b_pex = xa_air_mk_blk(
                        al_wrap((nb + 3)),
                        enm,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("ret", vec![ex_ret], xa_air_term_src(ex_tm), xa_air_term_attrs(ex_tm)),
                        None
                    );
                    let bm0 = xa_air_opt_l_sbpos_redir_preds(ps, b, hnm, blocks, out_m, blkidx, info, HashMap::new());
                    let merged = xa_air_opt_h_merge_blks(blocks, 0, nb, bm0, None);
                    xa_air_opt_l_append_blks(merged, 0, nb, vec![b_phdr, b_psb, b_trp, b_pex], None)
                }
            }
        }
    }
}

/// Return `(idx . ln)` when variable `cn` is defined as `(l.ult (var idx) (var ln))`, else nil.
// local
fn xa_air_ni_ult_pair(cn: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(cn, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.ult") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        } else {
            None
        }
    }
}

/// True when `v` is defined in `blk` as `(l.add (var a) (var b))` (either order).
// local
fn xa_air_ni_def_add_in_p(v: Val, a: Val, b: Val, blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let n = insts.len();
    xa_air_ni_def_add_loop(insts, 0, n, v, a, b)
}

// local
fn xa_air_ni_def_add_loop(insts: Vec<Val>, i: i64, n: i64, v: Val, a: Val, b: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_name(head(ds)) == v) &&
            (xa_air_inst_op(ins).to_string() == "l.add") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_truthy(&({
                let x = xa_air_v_op_arg1(nth(0, as_));
                let y = xa_air_v_op_arg1(nth(1, as_));
                (((x == a) && (y == b)) || ((x == b) && (y == a)))
            }))) {
            true
        } else {
            xa_air_ni_def_add_loop(insts, al_wrap((i + 1)), n, v, a, b)
        }
    }
}

/// True when block `p1` contains ONLY `idx2 = l.add idx ln` and `c1 = l.ult idx2 ln` (zero side effects)
/// and ends with `br c1 (jnm idx2) oob` (`oob != jnm`).
// local
fn xa_air_ni_neg_step_p(p1: Val, idx: Val, ln: Val, jnm: Val, valtbl: Val, blocks: Val) -> Val {
    let tm = xa_air_blk_term(p1);
    let insts = xa_air_blk_insts(p1);
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br")) || (!(insts.len() == 2))) {
        None
    } else {
        let as_ = xa_air_term_args(tm);
        if ((!pairp(as_)) ||
            (!pairp(tail(as_))) ||
            (!pairp(tail(tail(as_)))) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))))) {
            None
        } else {
            let cn = xa_air_v_op_arg1(nth(0, as_));
            let up = xa_air_ni_ult_pair(cn, valtbl, blocks);
            let tr = nth(1, as_);
            let fr = nth(2, as_);
            let ta = (if al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) { xa_air_v_op_arg2(tr) } else { None });
            let i0 = insts[0];
            let i1 = insts[1];
            let d0 = {
                let ds = xa_air_inst_dsts(i0);
                if (pairp(ds) && tail(ds).is_none()) {
                    xa_air_v_dst_name(head(ds))
                } else {
                    None
                }
            };
            let d1 = {
                let ds = xa_air_inst_dsts(i1);
                if (pairp(ds) && tail(ds).is_none()) {
                    xa_air_v_dst_name(head(ds))
                } else {
                    None
                }
            };
            if (!up.is_none()) {
                if (tail(up) == ln) {
                    if al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) {
                        if (xa_air_v_op_arg1(tr) == jnm) {
                            if pairp(ta) {
                                if tail(ta).is_none() {
                                    if al_eq(xa_air_v_op_tag(head(ta)), sym("var")) {
                                        if (xa_air_v_op_arg1(head(ta)) == head(up)) {
                                            if al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) {
                                                if (!(xa_air_v_op_arg1(fr) == jnm)) {
                                                    if (((d0 == head(up)) && (d1 == cn)) || ((d1 == head(up)) && (d0 == cn))) {
                                                        xa_air_ni_def_add_in_p(head(up), idx, ln, p1)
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
        }
    }
}

/// Check if `(p0, p1)` forms a normalized-index join into `jblk` (`((jidx i64))`); returns `(list idx ln jidx)` or nil.
// local
fn xa_air_ni_try_join_pair(p0_id: Val, p1_id: Val, jblk: Val, pred_cnt: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let p0 = al_vec_ref(blocks, p0_id);
    let p1 = al_vec_ref(blocks, p1_id);
    let tm0 = xa_air_blk_term(p0);
    let jnm = xa_air_blk_name(jblk);
    let p1nm = xa_air_blk_name(p1);
    if (tm0.is_none() || (!(xa_air_term_op(tm0).to_string() == "br")) || (!(pred_cnt.get(p1_id) == 1))) {
        None
    } else {
        let as_ = xa_air_term_args(tm0);
        if ((!pairp(as_)) ||
            (!pairp(tail(as_))) ||
            (!pairp(tail(tail(as_)))) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))))) {
            None
        } else {
            let up = xa_air_ni_ult_pair(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks);
            let tr = nth(1, as_);
            let fr = nth(2, as_);
            let ta = (if al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) { xa_air_v_op_arg2(tr) } else { None });
            if ((!up.is_none()) &&
                al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
                (xa_air_v_op_arg1(tr) == jnm) &&
                pairp(ta) &&
                tail(ta).is_none() &&
                al_eq(xa_air_v_op_tag(head(ta)), sym("var")) &&
                (xa_air_v_op_arg1(head(ta)) == head(up)) &&
                al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
                (xa_air_v_op_arg1(fr) == p1nm) &&
                xa_air_v_op_arg2(fr).is_none() &&
                al_truthy(&(xa_air_ni_neg_step_p(p1, head(up), tail(up), jnm, valtbl, blocks)))) {
                vec![head(up), tail(up), xa_air_v_dst_name(head(xa_air_blk_params(jblk)))]
            } else {
                None
            }
        }
    }
}

/// Scan all blocks for 2-pred normalized-index joins `bid -> (list idx ln jidx)`.
// local
fn xa_air_ni_scan_joins(blocks: Vec<Val>, b: i64, nb: i64, preds_m: Val, pred_cnt: Val, blkidx: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let pr = if (pairp(ps) &&
                tail(ps).is_none() &&
                (xa_air_v_dst_type(head(ps)).to_string() == "i64") &&
                (pred_cnt.get(b) == 2)) {
            preds_m.get(b)
        } else {
            None
        };
        let hit = if (pairp(pr) && pairp(tail(pr)) && tail(tail(pr)).is_none()) {
            {
                let h0 = xa_air_ni_try_join_pair(nth(0, pr), nth(1, pr), blk, pred_cnt, blocks, blkidx, valtbl);
                if (!h0.is_none()) {
                    h0
                } else {
                    xa_air_ni_try_join_pair(nth(1, pr), nth(0, pr), blk, pred_cnt, blocks, blkidx, valtbl)
                }
            }
        } else {
            None
        };
        xa_air_ni_scan_joins(blocks, al_wrap((b + 1)), nb, preds_m, pred_cnt, blkidx, valtbl, (if hit.is_none() { acc } else { map_put(acc, b, hit) }))
    }
}

/// Return `(sar-src)` when `v` is defined as `(l.sar (var x) (i 3))`, else nil.
// local
fn xa_air_ni_sar3_src(v: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(v, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.sar") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_v_op_arg1(nth(0, as_))
        } else {
            None
        }
    }
}

/// True when `v` of type `T` (`"i32"`) is mathematically guaranteed to fit signed `i32`.
// local
fn xa_air_ni_val_fits_p(v: Val, ty: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(v, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if (!((xa_air_inst_op(ins).to_string() == "l.trunc") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))) {
            None
        } else {
            let src = xa_air_v_op_arg1(nth(1, as_));
            let ss = xa_air_opt_licm_site(src, valtbl, blocks);
            let sins = (if pairp(ss) { nth(1, ss) } else { None });
            if sins.is_none() {
                None
            } else {
                let sop = xa_air_inst_op(sins).to_string();
                let sas = xa_air_inst_args(sins);
                if (ty == "i32") {
                    al_or(
                        if (sop == "l.sext") {
                            if pairp(sas) {
                                if pairp(tail(sas)) {
                                    if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) {
                                        {
                                            let st = xa_air_v_val_type(xa_air_v_op_arg1(nth(1, sas)), valtbl);
                                            al_or(
                                                xa_air_v_type_is_p(st, "i32"),
                                                || al_or(xa_air_v_type_is_p(st, "i16"), || xa_air_v_type_is_p(st, "i8"))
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
                        },
                        || al_or(
                            if (sop == "l.zext") {
                                if pairp(sas) {
                                    if pairp(tail(sas)) {
                                        if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) {
                                            {
                                                let st = xa_air_v_val_type(xa_air_v_op_arg1(nth(1, sas)), valtbl);
                                                al_or(xa_air_v_type_is_p(st, "i16"), || xa_air_v_type_is_p(st, "i8"))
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
                            },
                            || if (sop == "l.sar") {
                                if pairp(sas) {
                                    if pairp(tail(sas)) {
                                        if al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) {
                                            if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) {
                                                if (xa_air_v_op_arg1(nth(1, sas)) == 3) {
                                                    {
                                                        let ms = xa_air_opt_licm_site(xa_air_v_op_arg1(nth(0, sas)), valtbl, blocks);
                                                        let mi = (if pairp(ms) { nth(1, ms) } else { None });
                                                        if (!mi.is_none()) {
                                                            if (xa_air_inst_op(mi).to_string() == "l.and") {
                                                                if pairp(xa_air_inst_args(mi)) {
                                                                    if pairp(tail(xa_air_inst_args(mi))) {
                                                                        if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(mi))), sym("imm-i")) {
                                                                            {
                                                                                let m = xa_air_v_op_arg1(nth(1, xa_air_inst_args(mi)));
                                                                                (numberp(m) && ((!f64p(m)) && ((m >= 0) && (m <= 2147483640))))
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
                        )
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Canonical source key for a truncated value `v` (used to verify `B_fast` and `ptw_cv` store the exact same value).
// local
fn xa_air_ni_trunc_key(v: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(v, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        concat("v:", v)
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.trunc") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let src = xa_air_v_op_arg1(nth(1, as_));
            let s3 = xa_air_ni_sar3_src(src, valtbl, blocks);
            if s3.is_none() {
                concat("t:", src)
            } else {
                concat("s3:", s3)
            }
        } else {
            concat("v:", v)
        }
    }
}

/// Extract `(base . k)` if `v` is defined by `(l.add (var base) (imm-i k))`, else nil.
// local
fn xa_air_ni_addk(v: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(v, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        } else {
            None
        }
    }
}

/// True when `ci` and `idx` denote the exact same i64 index expression (same var, same `sar3`, or same `l.add base k`).
// local
fn xa_air_ni_same_idx_p(ci: Val, idx: Val, valtbl: Val, blocks: Val) -> Val {
    if (ci == idx) {
        true
    } else {
        al_or(
            {
                let s1 = xa_air_ni_sar3_src(ci, valtbl, blocks);
                let s2 = xa_air_ni_sar3_src(idx, valtbl, blocks);
                ((!s1.is_none()) && (s1 == s2))
            },
            || {
                let a1 = xa_air_ni_addk(ci, valtbl, blocks);
                let a2 = xa_air_ni_addk(idx, valtbl, blocks);
                ((!a1.is_none()) && (a1 == a2))
            }
        )
    }
}

/// Inspect `B_fast` for a single pure `l.storex` using `idx` (or `idx = base + k` folded into `disp = disp0 + k*sc`).
// local
fn xa_air_ni_fast_store(blk: Val, idx: Val, valtbl: Val, blocks: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ak = xa_air_ni_addk(idx, valtbl, blocks);
    xa_air_ni_fast_store_loop(insts, 0, insts.len(), idx, ak, None)
}

// local
fn xa_air_ni_fast_store_loop(insts: Vec<Val>, i: i64, n: i64, idx: Val, ak: Val, found: Val) -> Val {
    if (i >= n) {
        found
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (op == "l.storex") {
            if ((!found.is_none()) ||
                (!(xa_list_len(as_) == 6)) ||
                (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var"))))) {
                None
            } else {
                let iv = xa_air_v_op_arg1(nth(2, as_));
                let sc = xa_air_v_op_arg1(nth(3, as_));
                let dp = xa_air_v_op_arg1(nth(4, as_));
                let ndp = (if (iv == idx) { dp } else { (if (pairp(ak) && (iv == head(ak)) && numberp(sc) && numberp(dp) && numberp(tail(ak))) { (dp - (tail(ak) * sc)) } else { None }) });
                if ndp.is_none() {
                    None
                } else {
                    xa_air_ni_fast_store_loop(insts, al_wrap((i + 1)), n, idx, ak, vec![
                        i,
                        (xa_air_v_op_arg1(nth(0, as_))).to_string(),
                        xa_air_v_op_arg1(nth(1, as_)),
                        sc,
                        ndp,
                        xa_air_v_op_arg1(nth(5, as_))
                    ])
                }
            }
        } else if ((op == "l.sar") || (op == "l.trunc") || (op == "l.and") || (op == "l.val.bits")) {
            if al_truthy(&(xa_air_ni_ops_has_var_p(as_, idx))) {
                None
            } else {
                xa_air_ni_fast_store_loop(insts, al_wrap((i + 1)), n, idx, ak, found)
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_ni_ops_has_var_p(as_: Val, v: Val) -> Val {
    if as_.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) && (xa_air_v_op_arg1(head(as_)) == v)) {
        true
    } else {
        xa_air_ni_ops_has_var_p(tail(as_), v)
    }
}

/// Verify `ptw_st` matches `B_fast`'s `(ty base sc disp val)` store and exact same terminator.
// local
fn xa_air_ni_check_ptw_st(st_blk: Val, bi_nm: Val, f_info: Val, f_term: Val, valtbl: Val, blocks: Val) -> Val {
    let insts = xa_air_blk_insts(st_blk);
    let tm = xa_air_blk_term(st_blk);
    if (insts.len() == 1) {
        if (!tm.is_none()) {
            if (!f_term.is_none()) {
                if (xa_air_term_op(tm).to_string() == xa_air_term_op(f_term).to_string()) {
                    if (xa_air_term_args(tm) == xa_air_term_args(f_term)) {
                        {
                            let ins = insts[0];
                            let as_ = xa_air_inst_args(ins);
                            (
                                (xa_air_inst_op(ins).to_string() == "l.storex") &&
                                (
                                    (xa_list_len(as_) == 6) &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                                        (
                                            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == nth(1, f_info)) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                                (
                                                    (xa_air_v_op_arg1(nth(1, as_)) == nth(2, f_info)) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                                                        (
                                                            (xa_air_v_op_arg1(nth(2, as_)) == bi_nm) &&
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
                                                                (
                                                                    (xa_air_v_op_arg1(nth(3, as_)) == nth(3, f_info)) &&
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
                                                                        (
                                                                            (xa_air_v_op_arg1(nth(4, as_)) == nth(4, f_info)) &&
                                                                            (
                                                                                al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) &&
                                                                                (xa_air_ni_trunc_key(xa_air_v_op_arg1(nth(5, as_)), valtbl, blocks) == xa_air_ni_trunc_key(nth(5, f_info), valtbl, blocks))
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

/// True when every instruction in `blk` is strictly pure (zero memory/call/trap side effects).
// local
fn xa_air_ni_blk_pure_p(blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    xa_air_ni_blk_pure_loop(insts, 0, insts.len())
}

// local
fn xa_air_ni_blk_pure_loop(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if ((op == "l.sar") ||
            (op == "l.ult") ||
            (op == "l.lt") ||
            (op == "l.add") ||
            (op == "l.val.bits") ||
            (op == "l.trunc") ||
            (op == "l.sext") ||
            (op == "l.zext") ||
            (op == "l.eq")) {
            xa_air_ni_blk_pure_loop(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when `ng-blk`'s branch condition `cn` is literally `(l.lt (var ci) (i 0))`.
// local
fn xa_air_ni_lt0_p(cn: Val, ci: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(cn, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        (
            (xa_air_inst_op(ins).to_string() == "l.lt") &&
            (
                (xa_list_len(as_) == 2) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (
                        (xa_air_v_op_arg1(nth(0, as_)) == ci) &&
                        (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 0))
                    )
                )
            )
        )
    }
}

/// True when `cv-blk`'s branch condition `cn` is literally `(l.eq sx iv)` where `sx = (l.sext i64 tr)` and
/// `tr = (l.trunc i32 iv)` (exact i32 roundtrip range check on the stored value `st-val`).
// local
fn xa_air_ni_i32_rok_p(cn: Val, st_val: Val, valtbl: Val, blocks: Val) -> Val {
    let site = xa_air_opt_licm_site(cn, valtbl, blocks);
    if (site.is_none() || (nth(1, site)).is_none()) {
        None
    } else {
        let ins = nth(1, site);
        let as_ = xa_air_inst_args(ins);
        if (!((xa_air_inst_op(ins).to_string() == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))) {
            None
        } else {
            let v0 = xa_air_v_op_arg1(nth(0, as_));
            let v1 = xa_air_v_op_arg1(nth(1, as_));
            let s0 = xa_air_opt_licm_site(v0, valtbl, blocks);
            let i0 = (if pairp(s0) { nth(1, s0) } else { None });
            let s1 = xa_air_opt_licm_site(v1, valtbl, blocks);
            let i1 = (if pairp(s1) { nth(1, s1) } else { None });
            let sxi = (if ((!i0.is_none()) && (xa_air_inst_op(i0).to_string() == "l.sext")) { cons(i0, v1) } else { (if ((!i1.is_none()) && (xa_air_inst_op(i1).to_string() == "l.sext")) { cons(i1, v0) } else { None }) });
            let sx_as = (if sxi.is_none() { None } else { xa_air_inst_args(head(sxi)) });
            let tr_nm = if (pairp(sx_as) && pairp(tail(sx_as)) && al_eq(xa_air_v_op_tag(nth(1, sx_as)), sym("var"))) {
                xa_air_v_op_arg1(nth(1, sx_as))
            } else {
                None
            };
            let ts = (if tr_nm.is_none() { None } else { xa_air_opt_licm_site(tr_nm, valtbl, blocks) });
            let ti = (if pairp(ts) { nth(1, ts) } else { None });
            let tas = (if ti.is_none() { None } else { xa_air_inst_args(ti) });
            (
                (!tr_nm.is_none()) &&
                (
                    (tr_nm == st_val) &&
                    (
                        (!ti.is_none()) &&
                        (
                            (xa_air_inst_op(ti).to_string() == "l.trunc") &&
                            (
                                (xa_list_len(tas) == 2) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("var")) &&
                                    (xa_air_v_op_arg1(nth(1, tas)) == tail(sxi))
                                )
                            )
                        )
                    )
                )
            )
        }
    }
}

/// Verify `ptw_neg -> ptw_ng2 -> ptw_cv -> ptw_st` tail matches `B_fast` (shared by 2-hop `B_cold` and direct `ptw_neg`).
// local
fn xa_air_ni_ptw_neg_tail_ok_p(ng_blk: Val, ci: Val, ln: Val, cv_id0: Val, f_info: Val, f_term: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let ng_tm = xa_air_blk_term(ng_blk);
    let ng_as = (if ng_tm.is_none() { None } else { xa_air_term_args(ng_tm) });
    let ng2_id = if (al_truthy(&(xa_air_ni_blk_pure_p(ng_blk))) &&
            (!ng_tm.is_none()) &&
            (xa_air_term_op(ng_tm).to_string() == "br") &&
            pairp(ng_as) &&
            pairp(tail(ng_as)) &&
            al_eq(xa_air_v_op_tag(nth(0, ng_as)), sym("var")) &&
            al_truthy(&(xa_air_ni_lt0_p(xa_air_v_op_arg1(nth(0, ng_as)), ci, valtbl, blocks))) &&
            al_eq(xa_air_v_op_tag(nth(1, ng_as)), sym("blk-ref"))) {
        blkidx.get(xa_air_v_op_arg1(nth(1, ng_as)))
    } else {
        None
    };
    let ng2_blk = (if ng2_id.is_none() { None } else { al_vec_ref(blocks, ng2_id) });
    let ng2_tm = (if ng2_blk.is_none() { None } else { xa_air_blk_term(ng2_blk) });
    let ng2_as = (if ng2_tm.is_none() { None } else { xa_air_term_args(ng2_tm) });
    let cv_id = (if (!cv_id0.is_none()) { cv_id0 } else { (if ((!ng2_tm.is_none()) &&
        (xa_air_term_op(ng2_tm).to_string() == "br") &&
        pairp(ng2_as) &&
        pairp(tail(ng2_as)) &&
        al_eq(xa_air_v_op_tag(nth(1, ng2_as)), sym("blk-ref"))) { blkidx.get(xa_air_v_op_arg1(nth(1, ng2_as))) } else { None }) });
    if (ng2_blk.is_none() || cv_id.is_none()) {
        None
    } else {
        let cv_blk = al_vec_ref(blocks, cv_id);
        let cv_ps = xa_air_blk_params(cv_blk);
        let bi_nm = (if (pairp(cv_ps) && tail(cv_ps).is_none()) { xa_air_v_dst_name(head(cv_ps)) } else { None });
        let cv_tm = xa_air_blk_term(cv_blk);
        let cv_op = (if cv_tm.is_none() { "" } else { xa_air_term_op(cv_tm).to_string() });
        let cv_as = (if cv_tm.is_none() { None } else { xa_air_term_args(cv_tm) });
        let st_id = (if ((cv_op == "br") &&
            pairp(cv_as) &&
            pairp(tail(cv_as)) &&
            al_eq(xa_air_v_op_tag(nth(0, cv_as)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, cv_as)), sym("blk-ref")) &&
            al_truthy(&(xa_air_ni_val_fits_p(nth(5, f_info), nth(1, f_info), valtbl, blocks)))) { blkidx.get(xa_air_v_op_arg1(nth(1, cv_as))) } else { (if ((cv_op == "jump") && pairp(cv_as) && al_eq(xa_air_v_op_tag(nth(0, cv_as)), sym("blk-ref"))) { blkidx.get(xa_air_v_op_arg1(nth(0, cv_as))) } else { None }) });
        let st_blk = (if st_id.is_none() { None } else { al_vec_ref(blocks, st_id) });
        if (!st_blk.is_none()) {
            if (!bi_nm.is_none()) {
                if al_truthy(&(xa_air_ni_blk_pure_p(cv_blk))) {
                    if al_truthy(&(xa_air_ni_neg_step_p(ng2_blk, ci, ln, xa_air_blk_name(cv_blk), valtbl, blocks))) {
                        if al_truthy(&(xa_air_ni_check_ptw_st(st_blk, bi_nm, f_info, f_term, valtbl, blocks))) {
                            if (cv_op == "jump") {
                                true
                            } else {
                                {
                                    let st_as = xa_air_inst_args(xa_air_blk_insts(st_blk)[0]);
                                    xa_air_ni_i32_rok_p(xa_air_v_op_arg1(nth(0, cv_as)), xa_air_v_op_arg1(nth(5, st_as)), valtbl, blocks)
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
}

/// Verify cold PTW fallback chain (`B_cold -> ptw_neg -> ...` OR direct `ptw_neg -> ...`) is strictly pure & matches `B_fast`.
// local
fn xa_air_ni_ptw_cold_ok_p(c_blk: Val, idx: Val, ln: Val, f_info: Val, f_term: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let tm = xa_air_blk_term(c_blk);
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!al_truthy(&(xa_air_ni_blk_pure_p(c_blk))))) {
        None
    } else {
        let as_ = xa_air_term_args(tm);
        if ((!pairp(as_)) ||
            (!pairp(tail(as_))) ||
            (!pairp(tail(tail(as_)))) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))))) {
            None
        } else {
            let cn = xa_air_v_op_arg1(nth(0, as_));
            let up = xa_air_ni_ult_pair(cn, valtbl, blocks);
            if ((!up.is_none()) &&
                (tail(up) == ln) &&
                al_truthy(&(xa_air_ni_same_idx_p(head(up), idx, valtbl, blocks))) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("blk-ref"))) {
                let cv_id = blkidx.get(xa_air_v_op_arg1(nth(1, as_)));
                let ng_id = blkidx.get(xa_air_v_op_arg1(nth(2, as_)));
                if (!cv_id.is_none()) {
                    if (!ng_id.is_none()) {
                        xa_air_ni_ptw_neg_tail_ok_p(al_vec_ref(blocks, ng_id), head(up), ln, cv_id, f_info, f_term, blocks, blkidx, valtbl)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if al_truthy(&(xa_air_ni_lt0_p(cn, idx, valtbl, blocks))) {
                xa_air_ni_ptw_neg_tail_ok_p(c_blk, idx, ln, None, f_info, f_term, blocks, blkidx, valtbl)
            } else {
                None
            }
        }
    }
}

/// Rewrite index (and canonical `disp`) of `l.storex` at `si` in `blk` to `jidx`.
// local
fn xa_air_ni_rw_fast_blk(blk: Val, si: i64, jidx: Val, disp: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ins = al_vec_ref(insts, si);
    let as_ = xa_air_inst_args(ins);
    let nas = vec![
        nth(0, as_),
        nth(1, as_),
        vec![sym("var"), jidx],
        nth(3, as_),
        vec![sym("imm-i"), disp],
        nth(5, as_)
    ];
    let nins = xa_air_mk_inst(
        None,
        "l.storex",
        nas,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
    );
    let ninsts = xa_air_list_to_vec(xa_air_ni_vec_set_list(insts, 0, insts.len(), si, nins, None));
    xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ninsts,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
    )
}

// local
fn xa_air_ni_vec_set_list(v: Vec<Val>, i: i64, n: i64, si: i64, nv: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_ni_vec_set_list(v, al_wrap((i + 1)), n, si, nv, cons((if (i == si) { nv } else { al_vec_ref(v, i) }), acc))
    }
}

/// RPO dominator walk rewriting dominated `*-vec-ref` diamonds and `*-vec-set` fast+ptw_neg pairs.
// local
fn xa_air_ni_rpo(rpo: Val, blocks: Val, blkidx: Val, pred_cnt: Val, idom: Val, valtbl: Val, join_m: Val, env_m: Val, edits: Val) -> Val {
    if rpo.is_none() {
        edits
    } else {
        let b = head(rpo);
        let blk = (if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) });
        let id = (if (b > 0) { idom.get(b) } else { None });
        let env0 = if id.is_none() {
            HashMap::new()
        } else {
            {
                let ev = env_m.get(id);
                if ev.is_none() {
                    HashMap::new()
                } else {
                    ev
                }
            }
        };
        let jh = join_m.get(b);
        let env = if jh.is_none() {
            env0
        } else {
            map_put(env0, concat(number_to_string((nth(0, jh)).len()), ":", nth(0, jh), ":", nth(1, jh)), nth(2, jh))
        };
        let tm = xa_air_blk_term(blk);
        let nedits = if ((env.len() == 0) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            edits
        } else {
            {
                let as_ = xa_air_term_args(tm);
                if ((!pairp(as_)) ||
                    (!pairp(tail(as_))) ||
                    (!pairp(tail(tail(as_)))) ||
                    (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))))) {
                    edits
                } else {
                    let up = xa_air_ni_ult_pair(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks);
                    let jidx = if up.is_none() {
                        None
                    } else {
                        env.get(concat(number_to_string(head(up).len()), ":", head(up), ":", tail(up)))
                    };
                    let tr = nth(1, as_);
                    let fr = nth(2, as_);
                    if jidx.is_none() {
                        edits
                    } else if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
                        al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
                        xa_air_v_op_arg2(fr).is_none() &&
                        al_truthy(&({
                            let ta = xa_air_v_op_arg2(tr);
                            let fid = blkidx.get(xa_air_v_op_arg1(fr));
                            if pairp(ta) {
                                if tail(ta).is_none() {
                                    if al_eq(xa_air_v_op_tag(head(ta)), sym("var")) {
                                        if (xa_air_v_op_arg1(head(ta)) == head(up)) {
                                            if (!fid.is_none()) {
                                                if (pred_cnt.get(fid) == 1) {
                                                    xa_air_ni_neg_step_p(al_vec_ref(blocks, fid), head(up), tail(up), xa_air_v_op_arg1(tr), valtbl, blocks)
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
                        let nt = xa_air_mk_term(
                            "jump",
                            vec![vec![sym("blk-ref"), xa_air_v_op_arg1(tr), vec![vec![sym("var"), jidx]]]],
                            xa_air_term_src(tm),
                            xa_air_term_attrs(tm)
                        );
                        map_put(edits, b, xa_air_mk_blk(
                            b,
                            xa_air_blk_name(blk),
                            xa_air_blk_params(blk),
                            xa_air_blk_insts(blk),
                            nt,
                            xa_air_blk_attrs(blk)
                        ))
                    } else if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
                        xa_air_v_op_arg2(tr).is_none() &&
                        al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
                        xa_air_v_op_arg2(fr).is_none()) {
                        let tid = blkidx.get(xa_air_v_op_arg1(tr));
                        let fid = blkidx.get(xa_air_v_op_arg1(fr));
                        let fblk = if ((!tid.is_none()) && (pred_cnt.get(tid) == 1) && (!edits.contains_key(tid))) {
                            al_vec_ref(blocks, tid)
                        } else {
                            None
                        };
                        let cblk = (if ((!fid.is_none()) && (pred_cnt.get(fid) == 1)) { al_vec_ref(blocks, fid) } else { None });
                        let finfo = if ((!fblk.is_none()) && (!cblk.is_none())) {
                            xa_air_ni_fast_store(fblk, head(up), valtbl, blocks)
                        } else {
                            None
                        };
                        if ((!finfo.is_none()) &&
                            al_truthy(&(xa_air_ni_ptw_cold_ok_p(cblk, head(up), tail(up), finfo, xa_air_blk_term(fblk), blocks, blkidx, valtbl)))) {
                            let nt = xa_air_mk_term(
                                "jump",
                                vec![vec![sym("blk-ref"), xa_air_v_op_arg1(tr), None]],
                                xa_air_term_src(tm),
                                xa_air_term_attrs(tm)
                            );
                            map_put(map_put(edits, tid, xa_air_ni_rw_fast_blk(fblk, nth(0, finfo), jidx, nth(4, finfo))), b, xa_air_mk_blk(
                                b,
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                xa_air_blk_insts(blk),
                                nt,
                                xa_air_blk_attrs(blk)
                            ))
                        } else {
                            edits
                        }
                    } else {
                        edits
                    }
                }
            }
        };
        xa_air_ni_rpo(tail(rpo), blocks, blkidx, pred_cnt, idom, valtbl, join_m, map_put(env_m, b, env), nedits)
    }
}

/// Public entry: Normalized-index domination over `-O2` functions.
pub fn xa_air_opt_l_norm_idx_fn(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 4) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-opt"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "no-tc"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "noguard")))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let join_m = xa_air_ni_scan_joins(blocks, 0, nb, preds_m, pred_cnt, blkidx, valtbl, HashMap::new());
        if (join_m.len() == 0) {
            fn_
        } else {
            let edits = xa_air_ni_rpo(rpo, blocks, blkidx, pred_cnt, idom, valtbl, join_m, HashMap::new(), HashMap::new());
            if (edits.len() == 0) {
                fn_
            } else {
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn_bi(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None), blkidx))
            }
        }
    }
}

/// Stamp `"fix"` onto any `val` param whose closed-world KD seed is a singleton tagged-fixnum constant `(w . w)` with `(w & 7) == 0`.
// local
fn xa_air_opt_kd_stamp_fix_ps(ps: Val, tup: Val, acc: Val, chg: Val) -> Val {
    if (ps.is_none() || tup.is_none()) {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let iv = head(tup);
        let fs = xa_air_v_param_facts(p);
        let add_p = (
            pairp(iv) &&
            (
                (xa_air_v_param_type(p).to_string() == "val") &&
                (
                    (head(iv) == tail(iv)) &&
                    ((xa_air_opt_kb_and(head(iv), 7) == 0) && (!(al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))))))
                )
            )
        );
        let np = if al_truthy(&(add_p)) {
            vec![xa_air_v_param_name(p), xa_air_v_param_type(p), cons("fix", fs)]
        } else {
            p
        };
        xa_air_opt_kd_stamp_fix_ps(tail(ps), tail(tup), cons(np, acc), (if al_truthy(&(chg)) { chg } else { add_p }))
    }
}

/// Sync proven singleton-fixnum KD entry seeds onto `fn` and entry-block params when entry has no internal predecessors.
pub fn xa_air_opt_kd_stamp_fix_fn(fn_: Val, tup: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((nb == 0) ||
        al_truthy(&(xa_air_opt_h_inline_entry_has_pred_p(blks, 0, nb, xa_air_fn_blkidx(fn_))))) {
        fn_
    } else {
        let b0 = blks[0];
        let fp = xa_air_opt_kd_stamp_fix_ps(xa_air_fn_params(fn_), tup, None, None);
        let bp = xa_air_opt_kd_stamp_fix_ps(xa_air_blk_params(b0), tup, None, None);
        if ((!al_truthy(&(tail(fp)))) && (!al_truthy(&(tail(bp))))) {
            fn_
        } else {
            let nb0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                head(bp),
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            );
            let nblks = xa_air_opt_h_merge_blks(blks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
            let fn1 = xa_air_mk_fn(
                xa_air_fn_name(fn_),
                head(fp),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                nblks,
                HashMap::new(),
                None,
                HashMap::new(),
                xa_air_fn_attrs(fn_)
            );
            xa_air_opt_rebuild_fn(fn1, nblks)
        }
    }
}

