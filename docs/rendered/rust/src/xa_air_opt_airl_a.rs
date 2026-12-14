// [Alien pure view (rust) | 161 fns, 0 structs | 0 effectful]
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

/// Tag-0 & constant-i64 helpers
/// Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
pub fn xa_air_opt_l_op_tag0_p(opnd: Val, tag0_m: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("imm-i")) {
            (al_mod(nth(1, opnd), 8) == 0)
        } else if al_eq(tag, sym("var")) {
            tag0_m.contains_key(nth(1, opnd))
        } else {
            None
        }
    }
}

/// Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1.
pub fn xa_air_opt_u64_pow2_exp_loop(n: Val, p: Val, k: Val) -> Val {
    if (k > 63) {
        -1
    } else if (n == p) {
        k
    } else if (n < p) {
        -1
    } else {
        xa_air_opt_u64_pow2_exp_loop(n, (p * 2), al_wrap((k + 1)))
    }
}

/// Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction.
pub fn xa_air_opt_u64_pow2_exp(n: Val) -> Val {
    if ((!numberp(n)) || f64p(n) || (n < 2)) {
        -1
    } else {
        xa_air_opt_u64_pow2_exp_loop(n, 2, 1)
    }
}

/// Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis.
pub fn xa_air_opt_ceil_log2_pair(d: Val, p: Val, k: Val) -> Val {
    if (d < p) {
        cons(k, p)
    } else {
        xa_air_opt_ceil_log2_pair(d, (p * 2), al_wrap((k + 1)))
    }
}

/// Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding.
pub fn xa_air_opt_u64_wrap(n: Val) -> Val {
    if (n < 0) {
        (n + 18446744073709551616i128)
    } else {
        n
    }
}

/// Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range.
pub fn xa_air_opt_i64_wrap(n: Val) -> Val {
    if (n >= 9223372036854775808i128) {
        (n - 18446744073709551616i128)
    } else {
        n
    }
}

/// Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl.
pub fn xa_air_opt_fresh_var(pfx: Val, id: Val, valtbl: Val) -> Val {
    let cand = concat(pfx, number_to_string(id));
    if ((!valtbl.is_none()) && valtbl.contains_key(cand)) {
        xa_air_opt_fresh_var(pfx, al_wrap((id + 1)), valtbl)
    } else {
        cons(cand, al_wrap((id + 1)))
    }
}

/// Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns.
pub fn xa_air_opt_val_kind(opnd: Val, def_m: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("imm-nil")) {
            sym("k-nil")
        } else if (al_eq(tag, sym("imm-t")) ||
            al_eq(tag, sym("imm-sym")) ||
            al_eq(tag, sym("imm-i")) ||
            al_eq(tag, sym("imm-f")) ||
            al_eq(tag, sym("imm-str")) ||
            al_eq(tag, sym("imm-data"))) {
            sym("k-non-nil")
        } else if al_eq(tag, sym("var")) {
            let d = def_m.get(nth(1, opnd));
            if d.is_none() {
                None
            } else if al_eq(head(d), sym("const-nil")) {
                sym("k-nil")
            } else if (al_eq(head(d), sym("const-fix")) ||
                al_eq(head(d), sym("const-non-nil")) ||
                al_eq(head(d), sym("fix-word"))) {
                sym("k-non-nil")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test.
pub fn xa_air_opt_match_eq7_var(opstr: Val, args: Val) -> Val {
    if (((opstr == "l.eq") || (opstr == "l.ne")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none()) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
            (xa_air_v_op_arg1(a1) == 7)) {
            xa_air_v_op_arg1(a0)
        } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
            (xa_air_v_op_arg1(a0) == 7)) {
            xa_air_v_op_arg1(a1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map.
pub fn xa_air_opt_l_op_const_i64(opnd: Val, ci64_m: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("imm-i")) {
            cons(true, nth(1, opnd))
        } else if al_eq(tag, sym("var")) {
            xa_sb_get(nth(1, opnd), ci64_m)
        } else {
            None
        }
    }
}

/// Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift).
pub fn xa_air_opt_l_eval_bin(opstr: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xa_air_l_fixnum_fits(a))) && al_truthy(&(xa_air_l_fixnum_fits(b))))) {
        xa_air_opt_l_eval_bin64(opstr, a, b)
    } else if (opstr == "l.add") {
        let r = (a + b);
        cons(true, (if al_truthy(&(xa_air_l_fixnum_fits(r))) { r } else { xa_air_opt_kb_wrap(r) }))
    } else if (opstr == "l.sub") {
        let r = (a - b);
        cons(true, (if al_truthy(&(xa_air_l_fixnum_fits(r))) { r } else { xa_air_opt_kb_wrap(r) }))
    } else if (opstr == "l.mul") {
        let r = (a * b);
        cons(true, (if al_truthy(&(xa_air_l_fixnum_fits(r))) { r } else { xa_air_opt_kb_wrap(r) }))
    } else if (opstr == "l.and") {
        cons(true, (a & b))
    } else if (opstr == "l.or") {
        cons(true, (a | b))
    } else if (opstr == "l.xor") {
        cons(true, (a ^ b))
    } else if (opstr == "l.sar") {
        cons(true, (a >> ((b & 63) & 63)))
    } else if (opstr == "l.shr") {
        if (a >= 0) {
            cons(true, (a >> ((b & 63) & 63)))
        } else {
            xa_air_opt_l_eval_bin64(opstr, a, b)
        }
    } else if (opstr == "l.shl") {
        let s = (b & 63);
        if (s == 0) {
            cons(true, a)
        } else if (a == 0) {
            cons(true, 0)
        } else if (s > 60) {
            xa_air_opt_l_eval_bin64(opstr, a, b)
        } else {
            let r = (a * xa_air_opt_pow2_val(s, 1));
            if al_truthy(&(xa_air_l_fixnum_fits(r))) {
                cons(true, r)
            } else {
                xa_air_opt_l_eval_bin64(opstr, a, b)
            }
        }
    } else {
        None
    }
}

/// Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants.
pub fn xa_air_opt_l_eval_cmp(opstr: Val, a: Val, b: Val) -> Val {
    if (opstr == "l.eq") {
        cons(true, (a == b))
    } else if (opstr == "l.ne") {
        cons(true, (!(a == b)))
    } else if (opstr == "l.lt") {
        cons(true, (a < b))
    } else if (opstr == "l.le") {
        cons(true, (a <= b))
    } else if (opstr == "l.gt") {
        cons(true, (a > b))
    } else if (opstr == "l.ge") {
        cons(true, (a >= b))
    } else if (opstr == "l.ult") {
        cons(true, xa_air_opt_u64_lt(a, b))
    } else if (opstr == "l.ule") {
        cons(true, (if (a == b) { true } else { xa_air_opt_u64_lt(a, b) }))
    } else if (opstr == "l.ugt") {
        cons(true, xa_air_opt_u64_lt(b, a))
    } else if (opstr == "l.uge") {
        cons(true, (if (a == b) { true } else { xa_air_opt_u64_lt(b, a) }))
    } else {
        None
    }
}

/// Returns the static boolean truth value for reflexive integer comparisons (x op x).
pub fn xa_air_opt_l_same_cmp_truth(opstr: Val) -> Val {
    if ((opstr == "l.eq") ||
        (opstr == "l.le") ||
        (opstr == "l.ge") ||
        (opstr == "l.ule") ||
        (opstr == "l.uge")) {
        cons(true, true)
    } else if ((opstr == "l.ne") ||
        (opstr == "l.lt") ||
        (opstr == "l.gt") ||
        (opstr == "l.ult") ||
        (opstr == "l.ugt")) {
        cons(true, None)
    } else {
        None
    }
}

/// Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false.
pub fn xa_air_opt_l_b1_fold_inst(dsts: Val, src: Val, attrs: Val, truth_p: Val) -> Val {
    let rhs = if al_truthy(&(truth_p)) {
        vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]]
    } else {
        vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]]
    };
    xa_air_mk_inst(dsts, "l.eq", rhs, None, src, attrs)
}

/// Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits.
pub fn xa_air_opt_l_val_has_fix_p(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let ent = xa_air_v_val_entry(vn, valtbl);
        if ent.is_none() {
            None
        } else if al_truthy(&(xa_air_v_has_fact_p(nth(2, ent), "fix"))) {
            true
        } else {
            let op0 = nth(5, ent);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            if (op == "l.fix.word") {
                true
            } else {
                if ((op == "h.refine") || (op == "h.check")) {
                    xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, HashMap::new(), 0)
                } else {
                    None
                }
            }
        }
    }
}

/// Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction.
pub fn xa_air_opt_l_bin_op_p(opstr: Val) -> Val {
    if ((opstr.len() < 3) || (!(al_at(opstr, 0) == 108))) {
        None
    } else {
        let c2 = al_at(opstr, 2);
        if (c2 == 97) {
            ((opstr == "l.add") || (opstr == "l.and"))
        } else if (c2 == 109) {
            (opstr == "l.mul")
        } else if (c2 == 111) {
            (opstr == "l.or")
        } else if (c2 == 115) {
            ((opstr == "l.sub") || ((opstr == "l.shl") || ((opstr == "l.sar") || (opstr == "l.shr"))))
        } else if (c2 == 120) {
            (opstr == "l.xor")
        } else {
            None
        }
    }
}

/// Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes.
pub fn xa_air_opt_l_cmp_op_p(opstr: Val) -> Val {
    if ((opstr.len() < 3) || (!(al_at(opstr, 0) == 108))) {
        None
    } else {
        let c2 = al_at(opstr, 2);
        if (c2 == 101) {
            (opstr == "l.eq")
        } else if (c2 == 103) {
            ((opstr == "l.gt") || (opstr == "l.ge"))
        } else if (c2 == 108) {
            ((opstr == "l.lt") || (opstr == "l.le"))
        } else if (c2 == 110) {
            (opstr == "l.ne")
        } else if (c2 == 117) {
            ((opstr == "l.ult") || ((opstr == "l.ule") || ((opstr == "l.ugt") || (opstr == "l.uge"))))
        } else {
            None
        }
    }
}

/// Identify comparison results that the native backends already materialize as full-width 0 or 1.
pub fn xa_air_opt_l_cmp_result_p(op: Val, valtbl: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        {
            let def_op = (nth(5, xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl))).to_string();
            al_or(xa_air_opt_l_cmp_op_p(def_op), || (def_op == "l.fcmp"))
        }
    } else {
        None
    }
}

/// Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
/// including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
pub fn xa_air_opt_l_unmask_shift_count(op: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        op
    } else {
        let ent = xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl);
        if (!((nth(5, ent)).to_string() == "l.and")) {
            op
        } else {
            let blk = xa_air_v_blk_at(blocks, nth(3, ent));
            let ins = xa_air_v_inst_at(xa_air_blk_insts(blk), nth(4, ent));
            let args = xa_air_inst_args(ins);
            let a = nth(0, args);
            let b = nth(1, args);
            if (a == vec![sym("imm-i"), 63]) {
                b
            } else if (b == vec![sym("imm-i"), 63]) {
                a
            } else {
                op
            }
        }
    }
}

/// Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned.
pub fn xa_air_opt_remove_nearby_block(ord: Val, bid: Val, budget: Val, prefix: Val) -> Val {
    if (ord.is_none() || (budget == 0)) {
        None
    } else if (head(ord) == bid) {
        cons(true, xa_rev_prepend(prefix, tail(ord)))
    } else {
        xa_air_opt_remove_nearby_block(tail(ord), bid, al_wrap((budget - 1)), cons(head(ord), prefix))
    }
}

/// Recognize a hot single-block loop whose body can fall through to the condition.
/// Leave the exit immediately after the condition so the only loop branch is the backedge.
pub fn xa_air_opt_loop_layout_body(head_2: Val, ord: Val, blks: Val, bmap: Val) -> Val {
    let term = xa_air_blk_term(head_2);
    let args = xa_air_term_args(term);
    let take = nth(1, args);
    if ((xa_air_term_op(term).to_string() == "br") && xa_air_v_op_arg2(take).is_none()) {
        let body_id = bmap.get(xa_air_v_op_arg1(take));
        let exit_id = bmap.get(xa_air_v_op_arg1(nth(2, args)));
        let rest = if (body_id.is_none() || (body_id == 0)) {
            None
        } else {
            xa_air_opt_remove_nearby_block(ord, body_id, 8, None)
        };
        if (pairp(tail(rest)) && (head(tail(rest)) == exit_id)) {
            let body = xa_air_v_blk_at(blks, body_id);
            let attrs = xa_air_blk_attrs(body);
            let back = xa_air_blk_term(body);
            if (xa_air_blk_params(body).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "cold"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-header"))))) &&
                (xa_air_term_op(back).to_string() == "jump") &&
                (xa_air_v_op_arg1(head(xa_air_term_args(back))) == xa_air_blk_name(head_2))) {
                cons(body_id, tail(rest))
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

/// Rotate native block layout while leaving every CFG edge and its copies in place.
/// Record new loop-body alignment in the returned map for the x86-64 emitter.
pub fn xa_air_opt_loop_layout(ord: Val, blks: Val, bmap: Val, acc: Val, align_m: Val) -> Val {
    if ord.is_none() {
        cons(reverse(acc), align_m)
    } else {
        let bid = head(ord);
        let blk = xa_air_v_blk_at(blks, bid);
        let attrs = xa_air_blk_attrs(blk);
        let rot = if ((bid > 0) &&
                pairp(attrs) &&
                al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-header"))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "cold"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler")))))) {
            xa_air_opt_loop_layout_body(blk, tail(ord), blks, bmap)
        } else {
            None
        };
        if rot.is_none() {
            xa_air_opt_loop_layout(tail(ord), blks, bmap, cons(bid, acc), align_m)
        } else {
            let m = (if align_m.is_none() { HashMap::new() } else { align_m });
            xa_air_opt_loop_layout(tail(rot), blks, bmap, cons(bid, cons(head(rot), acc)), map_put(map_put(m, bid, sym("head")), head(rot), sym("body")))
        }
    }
}

/// Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits.
pub fn xa_air_opt_l_fact_fit61_p(f: Val) -> Val {
    if (f == "fix") {
        true
    } else if (pairp(f) && (head(f) == "range") && pairp(tail(f)) && pairp(tail(tail(f)))) {
        if al_truthy(&(xa_air_l_fixnum_fits(nth(1, f)))) {
            xa_air_l_fixnum_fits(nth(2, f))
        } else {
            None
        }
    } else {
        None
    }
}

/// Checks whether any fact in a list proves an i64 value fits in signed 61 bits.
pub fn xa_air_opt_l_facts_fit61_p(flist: Val) -> Val {
    if flist.is_none() {
        None
    } else if al_truthy(&(xa_air_opt_l_fact_fit61_p(head(flist)))) {
        true
    } else {
        xa_air_opt_l_facts_fit61_p(tail(flist))
    }
}

/// Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x.
pub fn xa_air_opt_l_op_fit61_p(opnd: Val, fit61_m: Val, valtbl: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("imm-i")) {
            xa_air_l_fixnum_fits(nth(1, opnd))
        } else if al_eq(tag, sym("var")) {
            let vn = nth(1, opnd);
            if fit61_m.contains_key(vn) {
                true
            } else {
                xa_air_opt_l_facts_fit61_p(xa_air_v_val_facts(vn, valtbl))
            }
        } else {
            None
        }
    }
}

/// Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding.
pub fn xa_air_opt_l_sr_kills_mem_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = op.to_string();
    let info = xa_air_op_info(op);
    if info.is_none() {
        true
    } else {
        let eff = xa_air_opt_inst_eff_with_info(ins, info);
        al_or(
            xa_air_v_any_call_op_p(opstr),
            || (
                (opstr == "h.mv.call") ||
                (
                    (opstr == "l.alloc.fill") ||
                    (
                        (opstr == "l.store") ||
                        (
                            (opstr == "l.storex") ||
                            (
                                (opstr == "l.store.wb") ||
                                (
                                    (opstr == "l.store.rel") ||
                                    (
                                        (opstr == "l.store.sc") ||
                                        (
                                            (opstr == "l.memcpy") ||
                                            (
                                                (opstr == "l.memset") ||
                                                (
                                                    (opstr == "l.tc.store") ||
                                                    (
                                                        (opstr == "v.store") ||
                                                        (
                                                            (opstr == "l.cas") ||
                                                            (
                                                                (opstr == "l.xchg") ||
                                                                (
                                                                    (opstr == "l.xadd") ||
                                                                    (
                                                                        (opstr == "l.sys") ||
                                                                        (
                                                                            (opstr == "h.arena.enter") ||
                                                                            (
                                                                                (opstr == "h.arena.exit") ||
                                                                                (
                                                                                    (opstr == "h.catch.enter") ||
                                                                                    ((opstr == "h.catch.exit") || ((!(opstr == "l.alloc")) && (!((eff & 130) == 0))))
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
}

/// Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant.
pub fn xa_air_opt_l_match_tag_valbits(x_op: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(x_op), sym("var")))) {
        None
    } else {
        let dx = def_m.get(xa_air_v_op_arg1(x_op));
        if ((!dx.is_none()) &&
            al_eq(head(dx), sym("val-bits")) &&
            al_eq(xa_air_v_op_tag(nth(1, dx)), sym("var"))) {
            let dv = def_m.get(xa_air_v_op_arg1(nth(1, dx)));
            if ((!dv.is_none()) && al_eq(head(dv), sym("tag"))) {
                cons(true, nth(2, dv))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit.
pub fn xa_air_opt_l_match_add_imm(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val) -> Val {
    if (((opstr == "l.add") || (opstr == "l.sub")) &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        numberp(tail(cb)) &&
        (!f64p(tail(cb)))) {
        let da = def_m.get(xa_air_v_op_arg1(a0));
        if ((!da.is_none()) && al_eq(head(da), sym("add-imm"))) {
            let d1 = nth(2, da);
            let k2 = tail(cb);
            let comb = (if (opstr == "l.add") { (d1 + k2) } else { (d1 - k2) });
            if ((comb >= -2147483648) && (comb <= 2147483647)) {
                vec![nth(1, da), comb]
            } else {
                None
            }
        } else {
            None
        }
    } else if ((opstr == "l.add") &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!ca.is_none()) &&
        numberp(tail(ca)) &&
        (!f64p(tail(ca)))) {
        let db = def_m.get(xa_air_v_op_arg1(a1));
        if ((!db.is_none()) && al_eq(head(db), sym("add-imm"))) {
            let comb = (nth(2, db) + tail(ca));
            if ((comb >= -2147483648) && (comb <= 2147483647)) {
                vec![nth(1, db), comb]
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

/// Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding.
pub fn xa_air_opt_l_match_f64_load(args: Val, valtbl: Val, def_m: Val, fstore_m: Val) -> Val {
    let mops = xa_air_v_mem_operands(args);
    let mty = nth(0, mops);
    let base_op = nth(1, mops);
    let off_op = nth(2, mops);
    if ((mty.is_none() || (mty.to_string() == "f64")) &&
        al_eq(xa_air_v_op_tag(base_op), sym("var")) &&
        al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))) {
        let bname = xa_air_v_op_arg1(base_op);
        let loff = xa_air_v_op_arg1(off_op);
        let dh = fstore_m.get(bname);
        if ((!dh.is_none()) && (loff == head(dh))) {
            tail(dh)
        } else {
            let dv = def_m.get(bname);
            if ((!dv.is_none()) &&
                al_eq(head(dv), sym("tag")) &&
                al_eq(xa_air_v_op_tag(nth(1, dv)), sym("var"))) {
                let th = fstore_m.get(xa_air_v_op_arg1(nth(1, dv)));
                if ((!th.is_none()) && ((loff + nth(2, dv)) == head(th))) {
                    tail(th)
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

/// Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding.
pub fn xa_air_opt_l_update_fstore(args: Val, valtbl: Val, alloc_m: Val) -> Val {
    if alloc_m.is_none() {
        None
    } else {
        let mops = xa_air_v_mem_operands(args);
        let mty = nth(0, mops);
        let base_op = nth(1, mops);
        let off_op = nth(2, mops);
        let val_op = nth(3, mops);
        if ((mty.is_none() || (mty.to_string() == "f64")) &&
            (!val_op.is_none()) &&
            ((xa_air_v_op_type(val_op, valtbl)).to_string() == "f64") &&
            al_eq(xa_air_v_op_tag(base_op), sym("var")) &&
            al_eq(xa_air_v_op_tag(off_op), sym("imm-i")) &&
            alloc_m.contains_key(xa_air_v_op_arg1(base_op))) {
            map_put(HashMap::new(), xa_air_v_op_arg1(base_op), cons(xa_air_v_op_arg1(off_op), val_op))
        } else {
            None
        }
    }
}

/// Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata.
pub fn xa_air_opt_l_copy_to_op(d0: Val, rep_op: Val, d0ty: Val, valtbl: Val, tag0_m: Val, ci64_m: Val, def_m: Val, fit61_m: Val, subst: Val) -> Val {
    let is_var = al_eq(xa_air_v_op_tag(rep_op), sym("var"));
    let same_ty = if al_truthy(&(is_var)) {
        ((xa_air_v_op_type(rep_op, valtbl)).to_string() == d0ty)
    } else {
        None
    };
    let is_i64_imm = ((d0ty == "i64") && al_eq(xa_air_v_op_tag(rep_op), sym("imm-i")));
    let is_f64_imm = ((d0ty == "f64") && al_eq(xa_air_v_op_tag(rep_op), sym("imm-f")));
    let can_subst = if al_truthy(&(same_ty)) {
        same_ty
    } else {
        (if al_truthy(&(is_i64_imm)) { is_i64_imm } else { is_f64_imm })
    };
    let nsubst = (if al_truthy(&(can_subst)) { map_put(subst, d0, rep_op) } else { subst });
    let ntag0 = if ((d0ty == "i64") && al_truthy(&(xa_air_opt_l_op_tag0_p(rep_op, tag0_m)))) {
        map_put(tag0_m, d0, true)
    } else {
        tag0_m
    };
    let rc = xa_air_opt_l_op_const_i64(rep_op, ci64_m);
    let nci64 = (if ((d0ty == "i64") && (!rc.is_none())) { map_put(ci64_m, d0, tail(rc)) } else { ci64_m });
    let ndef = if al_truthy(&(is_var)) {
        {
            let d = def_m.get(xa_air_v_op_arg1(rep_op));
            if d.is_none() {
                def_m
            } else {
                map_put(def_m, d0, d)
            }
        }
    } else {
        def_m
    };
    let nfit = if ((d0ty == "i64") && al_truthy(&(xa_air_opt_l_op_fit61_p(rep_op, fit61_m, valtbl)))) {
        map_put(fit61_m, d0, true)
    } else {
        fit61_m
    };
    vec![nsubst, ntag0, nci64, ndef, nfit]
}

/// Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
/// l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
pub fn xa_air_opt_l_emit_udivrem_sr(is_rem: Val, dsts: Val, a0: Val, d: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, tmp_id: Val, acc: Val) -> Val {
    let p2k = xa_air_opt_u64_pow2_exp(d);
    if (p2k >= 1) {
        let nins = if al_truthy(&(is_rem)) {
            xa_air_mk_inst(dsts, "l.and", vec![a0, vec![sym("imm-i"), (d - 1)]], facts, src, attrs)
        } else {
            xa_air_mk_inst(dsts, "l.shr", vec![a0, vec![sym("imm-i"), p2k]], facts, src, attrs)
        };
        cons(cons(nins, acc), tmp_id)
    } else {
        let lp = xa_air_opt_ceil_log2_pair(d, 2, 1);
        let l = head(lp);
        let p_l = tail(lp);
        let s = al_wrap((l - 1));
        let p_s = al_div(p_l, 2);
        let w64 = 18446744073709551616i128;
        let p64s = (w64 * p_s);
        let r2 = (d - al_mod(p64s, d));
        let nworst = ((w64 - 1) - al_mod(w64, d));
        let use_2op = ((nworst * r2) < p64s);
        let qr = if al_truthy(&(is_rem)) {
            xa_air_opt_fresh_var("_sr_q_", tmp_id, valtbl)
        } else {
            cons(None, tmp_id)
        };
        let qv = head(qr);
        let id1 = tail(qr);
        let q_dsts = (if al_truthy(&(is_rem)) { vec![vec![qv, "i64"]] } else { dsts });
        let q_facts = (if al_truthy(&(is_rem)) { None } else { facts });
        let q_attrs = (if al_truthy(&(is_rem)) { None } else { attrs });
        let qres = if al_truthy(&(use_2op)) {
            {
                let m2 = (al_div(p64s, d) + 1);
                let tr1 = xa_air_opt_fresh_var("_sr_t_", id1, valtbl);
                let t1 = head(tr1);
                let id2 = tail(tr1);
                let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.umulh", vec![a0, vec![sym("imm-i"), m2]], None, src, None);
                let i2 = xa_air_mk_inst(
                    q_dsts,
                    "l.shr",
                    vec![vec![sym("var"), t1], vec![sym("imm-i"), s]],
                    q_facts,
                    src,
                    q_attrs
                );
                cons(cons(i2, cons(i1, acc)), id2)
            }
        } else {
            {
                let m1 = (al_div((w64 * (p_l - d)), d) + 1);
                let tr1 = xa_air_opt_fresh_var("_sr_t_", id1, valtbl);
                let t1 = head(tr1);
                let tr2 = xa_air_opt_fresh_var("_sr_t_", tail(tr1), valtbl);
                let t2 = head(tr2);
                let tr3 = xa_air_opt_fresh_var("_sr_t_", tail(tr2), valtbl);
                let t3 = head(tr3);
                let tr4 = xa_air_opt_fresh_var("_sr_t_", tail(tr3), valtbl);
                let t4 = head(tr4);
                let id2 = tail(tr4);
                let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.umulh", vec![a0, vec![sym("imm-i"), m1]], None, src, None);
                let i2 = xa_air_mk_inst(vec![vec![t2, "i64"]], "l.sub", vec![a0, vec![sym("var"), t1]], None, src, None);
                let i3 = xa_air_mk_inst(
                    vec![vec![t3, "i64"]],
                    "l.shr",
                    vec![vec![sym("var"), t2], vec![sym("imm-i"), 1]],
                    None,
                    src,
                    None
                );
                let i4 = xa_air_mk_inst(
                    vec![vec![t4, "i64"]],
                    "l.add",
                    vec![vec![sym("var"), t1], vec![sym("var"), t3]],
                    None,
                    src,
                    None
                );
                let i5 = xa_air_mk_inst(
                    q_dsts,
                    "l.shr",
                    vec![vec![sym("var"), t4], vec![sym("imm-i"), s]],
                    q_facts,
                    src,
                    q_attrs
                );
                cons(cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, acc))))), id2)
            }
        };
        if (!al_truthy(&(is_rem))) {
            qres
        } else {
            let qdr = xa_air_opt_fresh_var("_sr_qd_", tail(qres), valtbl);
            let qd = head(qdr);
            let ir1 = xa_air_mk_inst(
                vec![vec![qd, "i64"]],
                "l.mul",
                vec![vec![sym("var"), qv], vec![sym("imm-i"), d]],
                None,
                src,
                None
            );
            let ir2 = xa_air_mk_inst(dsts, "l.sub", vec![a0, vec![sym("var"), qd]], facts, src, attrs);
            cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))
        }
    }
}

/// Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d.
pub fn xa_air_opt_sdiv_magic_loop(d: Val, anc: Val, p: Val, p2: Val) -> Val {
    let r = al_mod(p2, d);
    let e = (d - r);
    if ((p >= 127) || ((e * anc) < p2)) {
        cons(al_wrap((p - 64)), al_div((p2 + e), d))
    } else {
        xa_air_opt_sdiv_magic_loop(d, anc, al_wrap((p + 1)), (p2 * 2))
    }
}

/// Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor.
pub fn xa_air_opt_sdiv_magic(d: Val) -> Val {
    let h = 9223372036854775808i128;
    let anc = ((h - 1) - al_mod(h, d));
    xa_air_opt_sdiv_magic_loop(d, anc, 64, 18446744073709551616i128)
}

/// Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding.
pub fn xa_air_opt_trunc_sdiv(a: Val, d: Val) -> Val {
    if (a >= 0) {
        al_div(a, d)
    } else {
        (0 - al_div((0 - a), d))
    }
}

/// Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding.
pub fn xa_air_opt_trunc_srem(a: Val, d: Val) -> Val {
    if (a >= 0) {
        al_mod(a, d)
    } else {
        (0 - al_mod((0 - a), d))
    }
}

/// Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
/// sign-correction sequences (with a - q*d subtraction for remainder).
pub fn xa_air_opt_l_emit_sdivrem_sr(is_rem: Val, dsts: Val, a0: Val, d: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, tmp_id: Val, acc: Val) -> Val {
    let p2k = xa_air_opt_u64_pow2_exp(d);
    let qr = if al_truthy(&(is_rem)) {
        xa_air_opt_fresh_var("_sr_sq_", tmp_id, valtbl)
    } else {
        cons(None, tmp_id)
    };
    let qv = head(qr);
    let id1 = tail(qr);
    let q_dsts = (if al_truthy(&(is_rem)) { vec![vec![qv, "i64"]] } else { dsts });
    let q_facts = (if al_truthy(&(is_rem)) { None } else { facts });
    let q_attrs = (if al_truthy(&(is_rem)) { None } else { attrs });
    if (p2k >= 1) {
        let qres = if (p2k == 1) {
            {
                let tr1 = xa_air_opt_fresh_var("_sr_st_", id1, valtbl);
                let t1 = head(tr1);
                let tr2 = xa_air_opt_fresh_var("_sr_st_", tail(tr1), valtbl);
                let t2 = head(tr2);
                let id2 = tail(tr2);
                let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.shr", vec![a0, vec![sym("imm-i"), 63]], None, src, None);
                let i2 = xa_air_mk_inst(vec![vec![t2, "i64"]], "l.add", vec![a0, vec![sym("var"), t1]], None, src, None);
                let i3 = xa_air_mk_inst(
                    q_dsts,
                    "l.sar",
                    vec![vec![sym("var"), t2], vec![sym("imm-i"), 1]],
                    q_facts,
                    src,
                    q_attrs
                );
                cons(cons(i3, cons(i2, cons(i1, acc))), id2)
            }
        } else {
            {
                let tr1 = xa_air_opt_fresh_var("_sr_st_", id1, valtbl);
                let t1 = head(tr1);
                let tr2 = xa_air_opt_fresh_var("_sr_st_", tail(tr1), valtbl);
                let t2 = head(tr2);
                let tr3 = xa_air_opt_fresh_var("_sr_st_", tail(tr2), valtbl);
                let t3 = head(tr3);
                let id2 = tail(tr3);
                let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.sar", vec![a0, vec![sym("imm-i"), 63]], None, src, None);
                let i2 = xa_air_mk_inst(
                    vec![vec![t2, "i64"]],
                    "l.shr",
                    vec![vec![sym("var"), t1], vec![sym("imm-i"), al_wrap((64 - p2k))]],
                    None,
                    src,
                    None
                );
                let i3 = xa_air_mk_inst(vec![vec![t3, "i64"]], "l.add", vec![a0, vec![sym("var"), t2]], None, src, None);
                let i4 = xa_air_mk_inst(
                    q_dsts,
                    "l.sar",
                    vec![vec![sym("var"), t3], vec![sym("imm-i"), p2k]],
                    q_facts,
                    src,
                    q_attrs
                );
                cons(cons(i4, cons(i3, cons(i2, cons(i1, acc)))), id2)
            }
        };
        if (!al_truthy(&(is_rem))) {
            qres
        } else {
            let qdr = xa_air_opt_fresh_var("_sr_sqd_", tail(qres), valtbl);
            let qd = head(qdr);
            let ir1 = xa_air_mk_inst(
                vec![vec![qd, "i64"]],
                "l.shl",
                vec![vec![sym("var"), qv], vec![sym("imm-i"), p2k]],
                None,
                src,
                None
            );
            let ir2 = xa_air_mk_inst(dsts, "l.sub", vec![a0, vec![sym("var"), qd]], facts, src, attrs);
            cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))
        }
    } else {
        let mg = xa_air_opt_sdiv_magic(d);
        let s = head(mg);
        let ms = xa_air_opt_i64_wrap(tail(mg));
        let tr0 = xa_air_opt_fresh_var("_sr_sm_", id1, valtbl);
        let t0 = head(tr0);
        let id2 = tail(tr0);
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], "l.mulh", vec![a0, vec![sym("imm-i"), ms]], None, src, None);
        let acc0 = cons(i0, acc);
        let fix_pair = if (ms < 0) {
            {
                let tr1 = xa_air_opt_fresh_var("_sr_sm_", id2, valtbl);
                let t1 = head(tr1);
                let ia = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.add", vec![vec![sym("var"), t0], a0], None, src, None);
                vec![t1, cons(ia, acc0), tail(tr1)]
            }
        } else {
            vec![t0, acc0, id2]
        };
        let v1 = nth(0, fix_pair);
        let acc1 = nth(1, fix_pair);
        let id3 = nth(2, fix_pair);
        let sh_pair = if (s > 0) {
            {
                let tr2 = xa_air_opt_fresh_var("_sr_sm_", id3, valtbl);
                let t2 = head(tr2);
                let ish = xa_air_mk_inst(
                    vec![vec![t2, "i64"]],
                    "l.sar",
                    vec![vec![sym("var"), v1], vec![sym("imm-i"), s]],
                    None,
                    src,
                    None
                );
                vec![t2, cons(ish, acc1), tail(tr2)]
            }
        } else {
            vec![v1, acc1, id3]
        };
        let v2 = nth(0, sh_pair);
        let acc2 = nth(1, sh_pair);
        let id4 = nth(2, sh_pair);
        let trs = xa_air_opt_fresh_var("_sr_ss_", id4, valtbl);
        let ts = head(trs);
        let id5 = tail(trs);
        let isgn = xa_air_mk_inst(vec![vec![ts, "i64"]], "l.shr", vec![a0, vec![sym("imm-i"), 63]], None, src, None);
        let iq = xa_air_mk_inst(
            q_dsts,
            "l.add",
            vec![vec![sym("var"), v2], vec![sym("var"), ts]],
            q_facts,
            src,
            q_attrs
        );
        let qres = cons(cons(iq, cons(isgn, acc2)), id5);
        if (!al_truthy(&(is_rem))) {
            qres
        } else {
            let qdr = xa_air_opt_fresh_var("_sr_sqd_", tail(qres), valtbl);
            let qd = head(qdr);
            let ir1 = xa_air_mk_inst(
                vec![vec![qd, "i64"]],
                "l.mul",
                vec![vec![sym("var"), qv], vec![sym("imm-i"), d]],
                None,
                src,
                None
            );
            let ir2 = xa_air_mk_inst(dsts, "l.sub", vec![a0, vec![sym("var"), qd]], facts, src, attrs);
            cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))
        }
    }
}

/// Finds the b1 underlying an i64 zero-extension tested against a bit constant.
pub fn xa_air_opt_l_match_zext_b1(op: Val, a: Val, b: Val, ca: Val, cb: Val, def_m: Val) -> Val {
    if ((op == "l.eq") || (op == "l.ne")) {
        let rhs_const = ((!cb.is_none()) && al_eq(xa_air_v_op_tag(a), sym("var")));
        let lhs_const = ((!ca.is_none()) && al_eq(xa_air_v_op_tag(b), sym("var")));
        let d = (if al_truthy(&(rhs_const)) { def_m.get(xa_air_v_op_arg1(a)) } else { (if al_truthy(&(lhs_const)) { def_m.get(xa_air_v_op_arg1(b)) } else { None }) });
        let k = (if al_truthy(&(rhs_const)) { cb } else { ca });
        if (pairp(d) &&
            al_eq(head(d), sym("zext-b1")) &&
            (!k.is_none()) &&
            ((tail(k) == 0) || (tail(k) == 1))) {
            cons(nth(1, d), al_eq((op == "l.eq"), (tail(k) == 1)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit.
pub fn xa_air_opt_l_sr_acc(insts: Val, i: Val, ins: Val, acc: Val, chg: Val, new_chg: Val) -> Val {
    if al_truthy(&(chg)) {
        cons(ins, acc)
    } else if al_truthy(&(new_chg)) {
        cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None))
    } else {
        None
    }
}

/// Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
/// tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
pub fn xa_air_opt_l_sr_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext: Val, tmp_id: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            nth(0, ext),
            tmp_id,
            chg,
            ((!((nth(1, ext)).is_none())) && (nth(1, ext)).contains_key("__hcase__"))
        ]
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, subst) });
        let sub_chg = (!(al_eq(ins, orig)));
        let dsts = xa_air_inst_dsts(ins);
        let iop = xa_air_inst_op(ins);
        let iargs = xa_air_inst_args(ins);
        let ifacts = xa_air_inst_facts(ins);
        let isrc = xa_air_inst_src(ins);
        let iattrs = xa_air_inst_attrs(ins);
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        let fit61_m = nth(0, ext);
        let alloc_m = nth(1, ext);
        let fstore_m = nth(2, ext);
        if (!stringp(d0)) {
            xa_air_opt_l_sr_void_inst(
                insts,
                i,
                n,
                valtbl,
                blocks,
                tag0_m,
                ci64_m,
                cb1_m,
                not_b1_m,
                def_m,
                subst,
                ext,
                tmp_id,
                acc,
                chg,
                iop,
                iargs,
                ifacts,
                isrc,
                iattrs,
                ins,
                sub_chg,
                fit61_m,
                alloc_m,
                fstore_m
            )
        } else {
            let op = iop;
            let opstr = (if stringp(op) { op } else { op.to_string() });
            let olen = opstr.len();
            let c0 = (if (olen >= 3) { al_at(opstr, 0) } else { 0 });
            let c2 = (if (olen >= 3) { al_at(opstr, 2) } else { 0 });
            let args0 = iargs;
            let count0 = if ((c0 == 108) && (c2 == 115) && ((opstr == "l.shl") || (opstr == "l.shr") || (opstr == "l.sar"))) {
                nth(1, args0)
            } else {
                None
            };
            let count1 = (if count0.is_none() { None } else { xa_air_opt_l_unmask_shift_count(count0, valtbl, blocks) });
            let args = if al_eq(count0, count1) {
                args0
            } else {
                vec![head(args0), xa_air_opt_subst_op(count1, subst)]
            };
            let facts = ifacts;
            let attrs = iattrs;
            let sub_chg_2 = (if al_truthy(&(sub_chg)) { sub_chg } else { (!(al_eq(args, args0))) });
            let ins_2 = (if al_eq(args, args0) { ins } else { xa_air_mk_inst(dsts, op, args, facts, isrc, attrs) });
            let fstore1 = if ((!fstore_m.is_none()) && al_truthy(&(xa_air_opt_l_sr_kills_mem_p(ins_2)))) {
                None
            } else {
                fstore_m
            };
            let ext1 = (if al_eq(fstore1, fstore_m) { ext } else { vec![fit61_m, alloc_m, fstore1] });
            let acc_keep = xa_air_opt_l_sr_acc(insts, i, ins_2, acc, chg, sub_chg_2);
            let nchg_keep = (if al_truthy(&(chg)) { chg } else { sub_chg_2 });
            if (c0 == 104) {
                xa_air_opt_l_sr_high(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, opstr, c2, args, facts, isrc, attrs, ins_2, sub_chg_2, fit61_m, alloc_m, fstore1)
            } else if (!(c0 == 108)) {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
            } else if ((c2 == 118) && (opstr == "l.val.bits") && pairp(args)) {
                xa_air_opt_l_sr_val_bits(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, ins_2, fit61_m, alloc_m, fstore1)
            } else if ((c2 == 102) && (opstr == "l.fix.word") && pairp(args)) {
                xa_air_opt_l_sr_fix_word(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, args, facts, isrc, attrs, ins_2, sub_chg_2, fit61_m)
            } else if ((c2 == 97) && (opstr == "l.alloc")) {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, vec![
                    fit61_m,
                    map_put((if alloc_m.is_none() { HashMap::new() } else { alloc_m }), d0, true),
                    fstore1
                ], tmp_id, acc_keep, nchg_keep)
            } else if ((c2 == 116) &&
                (opstr == "l.tag") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
                let ndef = map_put(def_m, d0, vec![sym("tag"), nth(0, args), xa_air_v_op_arg1(nth(1, args))]);
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
            } else if ((c2 == 108) &&
                (opstr == "l.load") &&
                (!fstore1.is_none()) &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "f64") &&
                pairp(args)) {
                xa_air_opt_l_sr_f64_load(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, args, ins_2, fit61_m, fstore1)
            } else if ((c2 == 108) &&
                (opstr == "l.load") &&
                al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "i64"))) &&
                pairp(tail(tail(args))) &&
                al_truthy(&(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl)))) {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, vec![map_put(fit61_m, d0, true), alloc_m, fstore1], tmp_id, acc_keep, nchg_keep)
            } else if ((c2 == 108) && (opstr == "l.loadx") && pairp(args)) {
                let lxf0 = xa_air_opt_l_fold_loadx_inst(dsts, args, facts, isrc, attrs, ci64_m);
                let lxf = if lxf0.is_none() {
                    xa_word_l_fold_loadx_add(dsts, args, facts, isrc, attrs, def_m)
                } else {
                    lxf0
                };
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, (if lxf.is_none() { acc_keep } else { xa_air_opt_l_sr_acc(insts, i, lxf, acc, chg, true) }), (if al_truthy(&(nchg_keep)) { nchg_keep } else { (!lxf.is_none()) }))
            } else if ((c2 == 117) &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                ((opstr == "l.udiv") || (opstr == "l.urem") || (opstr == "l.umulh")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64")) {
                xa_air_opt_l_sr_unsigned_divrem(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            } else if ((c2 == 115) &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                ((opstr == "l.sdiv") || (opstr == "l.srem")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64")) {
                xa_air_opt_l_sr_signed_divrem(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            } else if ((xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xa_air_opt_l_bin_op_p(opstr)))) {
                xa_air_opt_l_sr_binop(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, ins_2, fit61_m, alloc_m, fstore1)
            } else if (((opstr == "l.add.ovf") || (opstr == "l.sub.ovf") || (opstr == "l.mul.ovf")) &&
                pairp(args) &&
                pairp(tail(args))) {
                xa_air_opt_l_sr_overflow(
                    insts,
                    i,
                    n,
                    valtbl,
                    blocks,
                    tag0_m,
                    ci64_m,
                    cb1_m,
                    not_b1_m,
                    def_m,
                    subst,
                    ext1,
                    tmp_id,
                    acc,
                    chg,
                    acc_keep,
                    nchg_keep,
                    opstr,
                    args,
                    d0,
                    dsts,
                    ins_2,
                    fit61_m,
                    alloc_m,
                    fstore1
                )
            } else if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_air_opt_l_cmp_op_p(opstr)))) {
                xa_air_opt_l_sr_compare(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, isrc, attrs, ins_2, fit61_m)
            } else if ((c2 == 115) &&
                (opstr == "l.select") &&
                pairp(args) &&
                pairp(tail(args)) &&
                pairp(tail(tail(args)))) {
                xa_air_opt_l_sr_select(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, ins_2, fit61_m, alloc_m, fstore1)
            } else if ((c2 == 122) &&
                (opstr == "l.zext") &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args)) {
                xa_air_opt_l_sr_zext(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            } else if ((c2 == 115) &&
                (opstr == "l.sext") &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args)) {
                xa_air_opt_l_sr_sext(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, args, fit61_m, alloc_m, fstore1)
            } else if ((xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args) &&
                ((opstr == "l.ctz") || (opstr == "l.not"))) {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, vec![(if (opstr == "l.ctz") { sym("ctz") } else { sym("not") }), nth(0, args)]), subst, ext1, tmp_id, acc_keep, nchg_keep)
            } else {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
            }
        }
    }
}

/// Records high-level constant definitions and marks blocks containing h.case.
// local
fn xa_air_opt_l_sr_high(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, op: Val, opstr: Val, c2: Val, args: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, sub_chg: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    if ((c2 == 99) && (opstr == "h.const") && pairp(args)) {
        let a0 = nth(0, args);
        let atag = xa_air_v_op_tag(a0);
        if (al_eq(atag, sym("imm-i")) && al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0))))) {
            let nval = xa_air_v_op_arg1(a0);
            let nfacts = xa_air_opt_facts_add(facts, "fix");
            let fchg = (!(nfacts == facts));
            let nins = (if al_truthy(&(fchg)) { xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs) } else { ins });
            let ndef = map_put(def_m, d0, vec![sym("const-fix"), nval]);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (if al_truthy(&(sub_chg)) { sub_chg } else { fchg })), (if al_truthy(&(nchg_keep)) { nchg_keep } else { fchg }))
        } else if al_eq(atag, sym("imm-nil")) {
            let ndef = map_put(def_m, d0, vec![sym("const-nil")]);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
        } else if (al_eq(atag, sym("imm-t")) ||
            al_eq(atag, sym("imm-sym")) ||
            al_eq(atag, sym("imm-i")) ||
            al_eq(atag, sym("imm-f")) ||
            al_eq(atag, sym("imm-str")) ||
            al_eq(atag, sym("imm-data"))) {
            let ndef = map_put(def_m, d0, vec![sym("const-non-nil")]);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
        } else {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
        }
    } else if ((c2 == 99) && (opstr == "h.case")) {
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, vec![
            fit61_m,
            map_put((if alloc_m.is_none() { HashMap::new() } else { alloc_m }), "__hcase__", true),
            fstore1
        ], tmp_id, acc_keep, nchg_keep)
    } else {
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    }
}

/// Folds fixnum and nil bit patterns and records facts for remaining l.val.bits.
// local
fn xa_air_opt_l_sr_val_bits(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, args: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let a0 = nth(0, args);
    let a0_is_var = al_eq(xa_air_v_op_tag(a0), sym("var"));
    let d = (if al_truthy(&(a0_is_var)) { def_m.get(xa_air_v_op_arg1(a0)) } else { None });
    if ((!d.is_none()) && al_eq(head(d), sym("fix-word"))) {
        let w_op = nth(1, d);
        let has_t0_attr = (if pairp(tail(tail(d))) { nth(2, d) } else { None });
        if (al_truthy(&(xa_air_opt_l_op_tag0_p(w_op, tag0_m))) || al_truthy(&(has_t0_attr))) {
            let cr = xa_air_opt_l_copy_to_op(d0, w_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
            let next = vec![nth(4, cr), alloc_m, fstore1];
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), next, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
        } else {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, map_put(tag0_m, d0, true), ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, vec![sym("val-bits"), a0]), subst, ext1, tmp_id, acc_keep, nchg_keep)
        }
    } else if ((!d.is_none()) &&
        al_eq(head(d), sym("select-val")) &&
        attrs.is_none() &&
        (!((xa_air_opt_l_fixword_tag0(nth(2, d), def_m, tag0_m)).is_none())) &&
        (!((xa_air_opt_l_fixword_tag0(nth(3, d), def_m, tag0_m)).is_none()))) {
        let c_op = nth(1, d);
        let wa = xa_air_opt_l_fixword_tag0(nth(2, d), def_m, tag0_m);
        let wb = xa_air_opt_l_fixword_tag0(nth(3, d), def_m, tag0_m);
        let nins = xa_air_mk_inst(dsts, "l.select", vec![c_op, wa, wb], facts, isrc, None);
        let ndef = map_put(def_m, d0, vec![sym("select-i64"), c_op, wa, wb]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, map_put(tag0_m, d0, true), ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if ((!d.is_none()) &&
        al_eq(head(d), sym("select-val")) &&
        attrs.is_none() &&
        al_truthy(&(xa_air_opt_l_diff_blk_p(nth(2, d), d0, valtbl))) &&
        al_truthy(&(xa_air_opt_l_diff_blk_p(nth(3, d), d0, valtbl)))) {
        let c_op = nth(1, d);
        let sa = nth(2, d);
        let sb = nth(3, d);
        let tr1 = xa_air_opt_fresh_var("_sr_vb_", tmp_id, valtbl);
        let t1 = head(tr1);
        let tr2 = xa_air_opt_fresh_var("_sr_vb_", tail(tr1), valtbl);
        let t2 = head(tr2);
        let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.val.bits", vec![sa], None, isrc, None);
        let i2 = xa_air_mk_inst(vec![vec![t2, "i64"]], "l.val.bits", vec![sb], None, isrc, None);
        let i3 = xa_air_mk_inst(
            dsts,
            "l.select",
            vec![c_op, vec![sym("var"), t1], vec![sym("var"), t2]],
            facts,
            isrc,
            None
        );
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        let nacc = cons(i3, cons(i2, cons(i1, acc0)));
        let is_fix = al_or(
            xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks),
            || if al_truthy(&(xa_air_opt_l_val_has_fix_p(sa, valtbl, blocks))) {
                xa_air_opt_l_val_has_fix_p(sb, valtbl, blocks)
            } else {
                None
            }
        );
        let ntag0 = (if al_truthy(&(is_fix)) { map_put(tag0_m, d0, true) } else { tag0_m });
        let ndef = map_put(map_put(map_put(def_m, t1, vec![sym("val-bits"), sa]), t2, vec![sym("val-bits"), sb]), d0, vec![sym("select-i64"), c_op, vec![sym("var"), t1], vec![sym("var"), t2]]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tail(tr2), nacc, true)
    } else if (((!d.is_none()) && al_eq(head(d), sym("const-fix"))) ||
        (!((xa_air_opt_l_hconst_fix(a0, valtbl, blocks)).is_none()))) {
        let kv = if ((!d.is_none()) && al_eq(head(d), sym("const-fix"))) {
            nth(1, d)
        } else {
            xa_air_opt_l_hconst_fix(a0, valtbl, blocks)
        };
        let w = (kv * 8);
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), w], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), w]);
        let nci64 = map_put(ci64_m, d0, w);
        let ntag0 = map_put(tag0_m, d0, true);
        let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(w))) { map_put(fit61_m, d0, true) } else { fit61_m });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if (al_eq(xa_air_v_op_tag(a0), sym("imm-nil")) ||
        ((!d.is_none()) && al_eq(head(d), sym("const-nil")))) {
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), 7], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), 7]);
        let nci64 = map_put(ci64_m, d0, 7);
        let nfit = map_put(fit61_m, d0, true);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if al_truthy(&(xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks))) {
        let rk = if al_truthy(&(a0_is_var)) {
            xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(a0), valtbl))
        } else {
            None
        };
        if (!rk.is_none()) {
            let w = (rk * 8);
            let nins = xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("imm-i"), w], vec![sym("imm-i"), 0]],
                facts,
                isrc,
                attrs
            );
            let nsubst = map_put(subst, d0, vec![sym("imm-i"), w]);
            let nci64 = map_put(ci64_m, d0, w);
            let ntag0 = map_put(tag0_m, d0, true);
            let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(w))) { map_put(fit61_m, d0, true) } else { fit61_m });
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        } else {
            let ntag0 = map_put(tag0_m, d0, true);
            let ndef = map_put(def_m, d0, vec![sym("val-bits"), a0]);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
        }
    } else {
        let ndef = map_put(def_m, d0, vec![sym("val-bits"), a0]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
    }
}

/// Cancels a proven fixnum bit round-trip or records the l.fix.word definition.
// local
fn xa_air_opt_l_sr_fix_word(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, op: Val, args: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, sub_chg: Val, fit61_m: Val) -> Val {
    let a0 = nth(0, args);
    let a0_is_var = al_eq(xa_air_v_op_tag(a0), sym("var"));
    let d = (if al_truthy(&(a0_is_var)) { def_m.get(xa_air_v_op_arg1(a0)) } else { None });
    if ((!d.is_none()) &&
        al_eq(head(d), sym("val-bits")) &&
        al_truthy(&(xa_air_opt_l_val_has_fix_p(nth(1, d), valtbl, blocks)))) {
        let x_op = nth(1, d);
        let cr = xa_air_opt_l_copy_to_op(d0, x_op, "val", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    } else if al_truthy(&(xa_air_opt_l_op_tag0_p(a0, tag0_m))) {
        let has_t0 = xa_air_opt_tags_has_p(attrs, "tag0");
        let nattrs = (if al_truthy(&(has_t0)) { attrs } else { xa_air_opt_attrs_set(attrs, "tag0", true) });
        let nins = (if al_truthy(&(has_t0)) { ins } else { xa_air_mk_inst(dsts, op, args, facts, isrc, nattrs) });
        let ndef = map_put(def_m, d0, vec![sym("fix-word"), a0, true]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (if al_truthy(&(sub_chg)) { sub_chg } else { (!al_truthy(&(has_t0))) })), (if al_truthy(&(nchg_keep)) { nchg_keep } else { (!al_truthy(&(has_t0))) }))
    } else {
        let ndef = map_put(def_m, d0, vec![sym("fix-word"), a0, xa_air_opt_kd_attr_true_p(attrs, "tag0")]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
    }
}

/// Forwards a tracked f64 box store to a matching load when available.
// local
fn xa_air_opt_l_sr_f64_load(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, args: Val, ins: Val, fit61_m: Val, fstore1: Val) -> Val {
    let fwd = xa_air_opt_l_match_f64_load(args, valtbl, def_m, fstore1);
    if fwd.is_none() {
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    } else {
        let cr = xa_air_opt_l_copy_to_op(d0, fwd, "f64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    }
}

/// Folds or lowers unsigned division and remainder by supported positive constants.
// local
fn xa_air_opt_l_sr_unsigned_divrem(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, opstr: Val, args: Val, facts: Val, isrc: Val, attrs: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
    let cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
    let d = (if cb.is_none() { None } else { tail(cb) });
    let d_ok = ((!d.is_none()) && (numberp(d) && ((!f64p(d)) && ((d > 0) && (d < 18446744073709551616i128)))));
    let is_rem = (opstr == "l.urem");
    if (opstr == "l.umulh") {
        xa_word_l_sr_umulh_step(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            acc_keep,
            nchg_keep,
            d0,
            dsts,
            a0,
            a1,
            ca,
            cb,
            facts,
            isrc,
            attrs,
            fit61_m,
            alloc_m,
            fstore1
        )
    } else if (!al_truthy(&(d_ok))) {
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    } else if ((!ca.is_none()) &&
        numberp(tail(ca)) &&
        (!f64p(tail(ca))) &&
        (xa_air_opt_u64_wrap(tail(ca)) >= 0) &&
        (xa_air_opt_u64_wrap(tail(ca)) < 18446744073709551616i128)) {
        let ua = xa_air_opt_u64_wrap(tail(ca));
        let urv = (if al_truthy(&(is_rem)) { al_mod(ua, d) } else { al_div(ua, d) });
        let rv = xa_air_opt_i64_wrap(urv);
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let ntag0 = (if (al_mod(rv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m });
        let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(rv))) { map_put(fit61_m, d0, true) } else { fit61_m });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if (d == 1) {
        if al_truthy(&(is_rem)) {
            let nins = xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                facts,
                isrc,
                attrs
            );
            let nsubst = map_put(subst, d0, vec![sym("imm-i"), 0]);
            let nci64 = map_put(ci64_m, d0, 0);
            let ntag0 = map_put(tag0_m, d0, true);
            let nfit = map_put(fit61_m, d0, true);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        } else {
            let nins = xa_air_mk_inst(dsts, "l.add", vec![a0, vec![sym("imm-i"), 0]], facts, isrc, attrs);
            let cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        }
    } else {
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        let sr = xa_air_opt_l_emit_udivrem_sr(is_rem, dsts, a0, d, facts, isrc, attrs, valtbl, tmp_id, acc0);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(sr), head(sr), true)
    }
}

/// Folds or lowers signed division and remainder by supported positive constants.
// local
fn xa_air_opt_l_sr_signed_divrem(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, opstr: Val, args: Val, facts: Val, isrc: Val, attrs: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
    let cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
    let d = (if cb.is_none() { None } else { xa_air_opt_i64_wrap(tail(cb)) });
    let d_ok = ((!d.is_none()) && (numberp(d) && ((!f64p(d)) && ((d > 0) && (d < 9223372036854775808i128)))));
    let is_rem = (opstr == "l.srem");
    if (!al_truthy(&(d_ok))) {
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    } else if ((!ca.is_none()) && numberp(tail(ca)) && (!f64p(tail(ca)))) {
        let sa = xa_air_opt_i64_wrap(tail(ca));
        let rv = (if al_truthy(&(is_rem)) { xa_air_opt_trunc_srem(sa, d) } else { xa_air_opt_trunc_sdiv(sa, d) });
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let ntag0 = (if (al_mod(rv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m });
        let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(rv))) { map_put(fit61_m, d0, true) } else { fit61_m });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if (d == 1) {
        if al_truthy(&(is_rem)) {
            let nins = xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                facts,
                isrc,
                attrs
            );
            let nsubst = map_put(subst, d0, vec![sym("imm-i"), 0]);
            let nci64 = map_put(ci64_m, d0, 0);
            let ntag0 = map_put(tag0_m, d0, true);
            let nfit = map_put(fit61_m, d0, true);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        } else {
            let nins = xa_air_mk_inst(dsts, "l.add", vec![a0, vec![sym("imm-i"), 0]], facts, isrc, attrs);
            let cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        }
    } else {
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        let sr = xa_air_opt_l_emit_sdivrem_sr(is_rem, dsts, a0, d, facts, isrc, attrs, valtbl, tmp_id, acc0);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(sr), head(sr), true)
    }
}

/// Tracks tag0, defining operations, and fit61 on binops left unchanged.
// local
fn xa_air_opt_l_sr_binop_facts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc_keep: Val, nchg_keep: Val, d0: Val, opstr: Val, fit61_m: Val, alloc_m: Val, fstore1: Val, a0: Val, a1: Val, ca: Val, cb: Val) -> Val {
    let is_t0 = (if (opstr == "l.shl") { al_or(
        if (!cb.is_none()) {
            (if al_truthy(&(xa_air_l_fixnum_fits(tail(cb)))) { ((tail(cb) & 63) >= 3) } else { None })
        } else {
            None
        },
        || xa_air_opt_l_op_tag0_p(a0, tag0_m)
    ) } else { (if ((opstr == "l.mul") || (opstr == "l.and")) { al_or(
        xa_air_opt_l_op_tag0_p(a0, tag0_m),
        || al_or(
            xa_air_opt_l_op_tag0_p(a1, tag0_m),
            || (
                ((!ca.is_none()) && (al_mod(tail(ca), 8) == 0)) ||
                ((!cb.is_none()) && (al_mod(tail(cb), 8) == 0))
            )
        )
    ) } else { (if ((opstr == "l.add") || (opstr == "l.sub") || (opstr == "l.or") || (opstr == "l.xor")) { if al_truthy(&(xa_air_opt_l_op_tag0_p(a0, tag0_m))) {
        xa_air_opt_l_op_tag0_p(a1, tag0_m)
    } else {
        None
    } } else { None }) }) });
    let ntag0 = (if al_truthy(&(is_t0)) { map_put(tag0_m, d0, true) } else { tag0_m });
    let ndef = (if ((opstr == "l.shl") && (!cb.is_none()) && al_truthy(&(xa_air_l_fixnum_fits(tail(cb))))) { {
        let sh = (tail(cb) & 63);
        if (sh == 3) {
            map_put(map_put(def_m, d0, vec![sym("shl"), a0, sh]), "!s3!", true)
        } else {
            map_put(def_m, d0, vec![sym("shl"), a0, sh])
        }
    } } else { (if ((opstr == "l.and") && def_m.contains_key("!s3!")) { {
        let as3 = xa_air_opt_l_match_and_shl3(a0, a1, ca, cb, def_m, valtbl);
        if as3.is_none() {
            xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl)
        } else {
            map_put(def_m, d0, as3)
        }
    } } else { (if ((opstr == "l.add") &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        numberp(tail(cb)) &&
        (!f64p(tail(cb))) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64")) { map_put(def_m, d0, vec![sym("add-imm"), a0, tail(cb)]) } else { (if ((opstr == "l.add") &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!ca.is_none()) &&
        numberp(tail(ca)) &&
        (!f64p(tail(ca))) &&
        ((xa_air_v_op_type(a1, valtbl)).to_string() == "i64")) { map_put(def_m, d0, vec![sym("add-imm"), a1, tail(ca)]) } else { (if ((opstr == "l.sub") &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        numberp(tail(cb)) &&
        (!f64p(tail(cb))) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64")) { map_put(def_m, d0, vec![sym("add-imm"), a0, (0 - tail(cb))]) } else { xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl) }) }) }) }) });
    let is_f61 = (if (opstr == "l.sar") { al_or(
        if (!cb.is_none()) {
            (if al_truthy(&(xa_air_l_fixnum_fits(tail(cb)))) { ((tail(cb) & 63) >= 3) } else { None })
        } else {
            None
        },
        || xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)
    ) } else { (if (opstr == "l.shr") { if (!cb.is_none()) {
        (if al_truthy(&(xa_air_l_fixnum_fits(tail(cb)))) { ((tail(cb) & 63) >= 4) } else { None })
    } else {
        None
    } } else { (if (opstr == "l.and") { if ((!ca.is_none()) && (tail(ca) >= 0) && (tail(ca) <= 1152921504606846975)) {
        true
    } else {
        if ((!cb.is_none()) && (tail(cb) >= 0) && (tail(cb) <= 1152921504606846975)) {
            true
        } else {
            if al_truthy(&(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))) {
                xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl)
            } else {
                None
            }
        }
    } } else { (if ((opstr == "l.or") || (opstr == "l.xor")) { if al_truthy(&(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))) {
        xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl)
    } else {
        None
    } } else { None }) }) }) });
    let nfit = (if al_truthy(&(is_f61)) { map_put(fit61_m, d0, true) } else { fit61_m });
    let next = (if al_eq(nfit, fit61_m) { ext1 } else { vec![nfit, alloc_m, fstore1] });
    xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)
}

/// Applies tag and shift rewrites before falling back to binop fact tracking.
// local
fn xa_air_opt_l_sr_binop_bits(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, opstr: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val, a0: Val, a1: Val, ca: Val, cb: Val) -> Val {
    if ((opstr == "l.and") &&
        (((!cb.is_none()) &&
                (tail(cb) == 7) &&
                (!((xa_air_opt_l_match_tag_valbits(a0, def_m)).is_none()))) ||
            ((!ca.is_none()) &&
                (tail(ca) == 7) &&
                (!((xa_air_opt_l_match_tag_valbits(a1, def_m)).is_none()))))) {
        let tv = if ((!cb.is_none()) && (tail(cb) == 7)) {
            xa_air_opt_l_match_tag_valbits(a0, def_m)
        } else {
            xa_air_opt_l_match_tag_valbits(a1, def_m)
        };
        let rv = tail(tv);
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let nfit = map_put(fit61_m, d0, true);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if ((opstr == "l.and") &&
        (((!cb.is_none()) &&
                (tail(cb) >= 0) &&
                (tail(cb) <= 7) &&
                al_truthy(&(xa_air_opt_l_op_tag0_p(a0, tag0_m)))) ||
            ((!ca.is_none()) &&
                (tail(ca) >= 0) &&
                (tail(ca) <= 7) &&
                al_truthy(&(xa_air_opt_l_op_tag0_p(a1, tag0_m)))))) {
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), 0]);
        let nci64 = map_put(ci64_m, d0, 0);
        let ntag0 = map_put(tag0_m, d0, true);
        let nfit = map_put(fit61_m, d0, true);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if ((opstr == "l.sar") &&
        (!cb.is_none()) &&
        (tail(cb) == 3) &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_truthy(&({
            let da0 = def_m.get(xa_air_v_op_arg1(a0));
            if (!da0.is_none()) {
                if al_eq(head(da0), sym("shl")) {
                    (if (nth(2, da0) == 3) { xa_air_opt_l_op_fit61_p(nth(1, da0), fit61_m, valtbl) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let x_op = nth(1, def_m.get(xa_air_v_op_arg1(a0)));
        let cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    } else if ((opstr == "l.sar") &&
        (!cb.is_none()) &&
        (tail(cb) == 3) &&
        (!((xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks)).is_none()))) {
        let mr = xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks);
        let nins = xa_air_mk_inst(dsts, "l.add", vec![head(mr), vec![sym("imm-i"), tail(mr)]], facts, isrc, attrs);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, vec![sym("add-imm"), head(mr), tail(mr)]), subst, vec![map_put(fit61_m, d0, true), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if ((opstr == "l.sar") &&
        (!cb.is_none()) &&
        (tail(cb) >= 1) &&
        (tail(cb) <= 63) &&
        attrs.is_none() &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_truthy(&({
            let da0 = def_m.get(xa_air_v_op_arg1(a0));
            if pairp(da0) {
                if al_eq(head(da0), sym("select-i64")) {
                    if al_truthy(&(xa_air_opt_l_sar_sel_arm_p(nth(2, da0), d0, def_m, valtbl))) {
                        xa_air_opt_l_sar_sel_arm_p(nth(3, da0), d0, def_m, valtbl)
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
        let da0 = def_m.get(xa_air_v_op_arg1(a0));
        let k = tail(cb);
        let c_op = nth(1, da0);
        let sa = nth(2, da0);
        let sb = nth(3, da0);
        let tr1 = xa_air_opt_fresh_var("_sr_ss_", tmp_id, valtbl);
        let t1 = head(tr1);
        let tr2 = xa_air_opt_fresh_var("_sr_ss_", tail(tr1), valtbl);
        let t2 = head(tr2);
        let i1 = xa_air_mk_inst(vec![vec![t1, "i64"]], "l.sar", vec![sa, vec![sym("imm-i"), k]], None, isrc, None);
        let i2 = xa_air_mk_inst(vec![vec![t2, "i64"]], "l.sar", vec![sb, vec![sym("imm-i"), k]], None, isrc, None);
        let i3 = xa_air_mk_inst(
            dsts,
            "l.select",
            vec![c_op, vec![sym("var"), t1], vec![sym("var"), t2]],
            facts,
            isrc,
            None
        );
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        let nacc = cons(i3, cons(i2, cons(i1, acc0)));
        let nfit = if (k >= 3) {
            map_put(map_put(map_put(fit61_m, t1, true), t2, true), d0, true)
        } else {
            fit61_m
        };
        let ndef = map_put(def_m, d0, vec![sym("select-i64"), c_op, vec![sym("var"), t1], vec![sym("var"), t2]]);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, vec![nfit, alloc_m, fstore1], tail(tr2), nacc, true)
    } else if (!((xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs)).is_none())) {
        xa_air_opt_r2_emit_mul_reassoc(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            d0,
            dsts,
            facts,
            isrc,
            attrs,
            ins,
            fit61_m,
            alloc_m,
            fstore1,
            xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs)
        )
    } else if ((opstr == "l.mul") &&
        (((!cb.is_none()) && (xa_air_opt_r2_pow2_exp64(tail(cb)) >= 1)) ||
            ((!ca.is_none()) && (xa_air_opt_r2_pow2_exp64(tail(ca)) >= 1)))) {
        let right_p = ((!cb.is_none()) && (xa_air_opt_r2_pow2_exp64(tail(cb)) >= 1));
        let x_op = (if al_truthy(&(right_p)) { a0 } else { a1 });
        let k = xa_air_opt_r2_pow2_exp64((if al_truthy(&(right_p)) { tail(cb) } else { tail(ca) }));
        let nins = xa_air_mk_inst(dsts, "l.shl", vec![x_op, vec![sym("imm-i"), k]], facts, isrc, attrs);
        let is_t0 = (if (k >= 3) { true } else { xa_air_opt_l_op_tag0_p(x_op, tag0_m) });
        let ntag0 = (if al_truthy(&(is_t0)) { map_put(tag0_m, d0, true) } else { tag0_m });
        let ndef = {
            let d1 = map_put(def_m, d0, vec![sym("shl"), x_op, k]);
            if (k == 3) {
                map_put(d1, "!s3!", true)
            } else {
                d1
            }
        };
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if (!((xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m)).is_none())) {
        xa_air_opt_l_sr_mul_k(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl),
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            d0,
            dsts,
            facts,
            isrc,
            attrs,
            xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m)
        )
    } else if (!((xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m)).is_none())) {
        let br = xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m);
        let bk = head(br);
        let bx = nth(1, br);
        let bv = nth(2, br);
        if al_eq(bk, sym("const")) {
            let nins = xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("imm-i"), bv], vec![sym("imm-i"), 0]],
                facts,
                isrc,
                attrs
            );
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (if (al_mod(bv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m }), map_put(ci64_m, d0, bv), cb1_m, not_b1_m, def_m, map_put(subst, d0, vec![sym("imm-i"), bv]), vec![
                (if al_truthy(&(xa_air_l_fixnum_fits(bv))) { map_put(fit61_m, d0, true) } else { fit61_m }),
                alloc_m,
                fstore1
            ], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        } else if al_eq(bk, sym("copy")) {
            let cr = xa_air_opt_l_copy_to_op(d0, bx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
        } else {
            let nins = xa_air_mk_inst(dsts, opstr, vec![bx, vec![sym("imm-i"), bv]], facts, isrc, attrs);
            let ndef = xa_air_opt_l_sr_record_bit_def(
                def_m,
                d0,
                opstr,
                bx,
                vec![sym("imm-i"), bv],
                None,
                cons(true, bv),
                valtbl
            );
            let nt0 = if (((opstr == "l.shl") && (bv >= 3)) || ((opstr == "l.and") && (al_mod(bv, 8) == 0))) {
                map_put(tag0_m, d0, true)
            } else {
                tag0_m
            };
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nt0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        }
    } else if (!((xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl)).is_none())) {
        let cm = xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl);
        let w_op = tail(cm);
        let tr = xa_air_opt_fresh_var("_sr_bt_", tmp_id, valtbl);
        let tv = head(tr);
        let i1 = xa_air_mk_inst(
            vec![vec![tv, "i64"]],
            (if al_eq(head(cm), sym("set-low0")) { "l.add" } else { "l.sub" }),
            vec![w_op, vec![sym("imm-i"), 1]],
            None,
            isrc,
            None
        );
        let i2 = xa_air_mk_inst(dsts, opstr, vec![w_op, vec![sym("var"), tv]], facts, isrc, attrs);
        let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(tr), cons(i2, cons(i1, acc0)), true)
    } else {
        xa_air_opt_l_sr_binop_facts(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, opstr, fit61_m, alloc_m, fstore1, a0, a1, ca, cb)
    }
}

/// Folds raw integer binops and applies algebraic identities and reassociation first.
// local
fn xa_air_opt_l_sr_binop(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, opstr: Val, args: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let ca = if al_truthy(&(xa_air_opt_r2_hoisted_op_p(a0))) {
        None
    } else {
        xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks)
    };
    let cb = if al_truthy(&(xa_air_opt_r2_hoisted_op_p(a1))) {
        None
    } else {
        xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks)
    };
    let cfold = if ((!ca.is_none()) && (!cb.is_none()) && (!al_truthy(&(xa_air_opt_r2_hoisted_var_p(d0))))) {
        xa_air_opt_l_eval_bin(opstr, tail(ca), tail(cb))
    } else {
        None
    };
    let add_re = if (cfold.is_none() && ((opstr == "l.add") || (opstr == "l.sub"))) {
        xa_air_opt_l_match_add_imm(opstr, a0, a1, ca, cb, def_m)
    } else {
        None
    };
    if (!cfold.is_none()) {
        let rv = tail(cfold);
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let ntag0 = (if (al_mod(rv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m });
        let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(rv))) { map_put(fit61_m, d0, true) } else { fit61_m });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if (((opstr == "l.mul") &&
            (((!ca.is_none()) && (tail(ca) == 0)) || ((!cb.is_none()) && (tail(cb) == 0)))) ||
        ((opstr == "l.and") &&
            (((!ca.is_none()) && (tail(ca) == 0)) || ((!cb.is_none()) && (tail(cb) == 0)))) ||
        (((opstr == "l.sub") || (opstr == "l.xor")) &&
            al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            (xa_air_v_op_arg1(a0) == xa_air_v_op_arg1(a1)))) {
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), 0]);
        let nci64 = map_put(ci64_m, d0, 0);
        let ntag0 = map_put(tag0_m, d0, true);
        let nfit = map_put(fit61_m, d0, true);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else if ((((opstr == "l.add") || (opstr == "l.sub") || (opstr == "l.or") || (opstr == "l.xor")) &&
            (!cb.is_none()) &&
            (tail(cb) == 0)) ||
        (((opstr == "l.shl") || (opstr == "l.sar") || (opstr == "l.shr")) &&
            (!cb.is_none()) &&
            al_truthy(&(xa_air_l_fixnum_fits(tail(cb)))) &&
            ((tail(cb) & 63) == 0)) ||
        ((opstr == "l.mul") && (!cb.is_none()) && (tail(cb) == 1)) ||
        ((opstr == "l.and") && (!cb.is_none()) && (tail(cb) == -1)) ||
        (((opstr == "l.and") || (opstr == "l.or")) &&
            al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            (xa_air_v_op_arg1(a0) == xa_air_v_op_arg1(a1)))) {
        let cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    } else if ((((opstr == "l.add") || (opstr == "l.or") || (opstr == "l.xor")) &&
            (!ca.is_none()) &&
            (tail(ca) == 0)) ||
        ((opstr == "l.mul") && (!ca.is_none()) && (tail(ca) == 1)) ||
        ((opstr == "l.and") && (!ca.is_none()) && (tail(ca) == -1))) {
        let cr = xa_air_opt_l_copy_to_op(d0, a1, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    } else if (!add_re.is_none()) {
        let x_op = nth(0, add_re);
        let comb = nth(1, add_re);
        if (comb == 0) {
            let cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
        } else {
            let use_sub = ((comb < 0) && (comb >= -2147483647));
            let nins = if al_truthy(&(use_sub)) {
                xa_air_mk_inst(dsts, "l.sub", vec![x_op, vec![sym("imm-i"), (0 - comb)]], facts, isrc, attrs)
            } else {
                xa_air_mk_inst(dsts, "l.add", vec![x_op, vec![sym("imm-i"), comb]], facts, isrc, attrs)
            };
            let is_t0 = (if al_truthy(&(xa_air_opt_l_op_tag0_p(x_op, tag0_m))) { (al_mod(comb, 8) == 0) } else { None });
            let ntag0 = (if al_truthy(&(is_t0)) { map_put(tag0_m, d0, true) } else { tag0_m });
            let ndef = map_put(def_m, d0, vec![sym("add-imm"), x_op, comb]);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        }
    } else {
        xa_air_opt_l_sr_binop_bits(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1, a0, a1, ca, cb)
    }
}

/// Folds integer comparisons and tracks direct or negated b1 equivalents.
// local
fn xa_air_opt_l_sr_compare(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, opstr: Val, args: Val, isrc: Val, attrs: Val, ins: Val, fit61_m: Val) -> Val {
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
    let cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
    let res = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (xa_air_v_op_arg1(a0) == xa_air_v_op_arg1(a1))) { xa_air_opt_l_same_cmp_truth(opstr) } else { (if ((!ca.is_none()) &&
        (!cb.is_none()) &&
        al_truthy(&(xa_air_l_fixnum_fits(tail(ca)))) &&
        al_truthy(&(xa_air_l_fixnum_fits(tail(cb))))) { xa_air_opt_l_eval_cmp(opstr, tail(ca), tail(cb)) } else { None }) });
    if (!res.is_none()) {
        let truth = tail(res);
        let nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (if al_truthy(&(truth)) { sym("true") } else { sym("false") })), not_b1_m, def_m, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    } else {
        let zb = xa_air_opt_l_match_zext_b1(opstr, a0, a1, ca, cb, def_m);
        let eq7v = (if zb.is_none() { xa_air_opt_match_eq7_var(opstr, args) } else { None });
        let vb = (if eq7v.is_none() { None } else { def_m.get(eq7v) });
        let sel_op = if ((!vb.is_none()) &&
                al_eq(head(vb), sym("val-bits")) &&
                al_eq(xa_air_v_op_tag(nth(1, vb)), sym("var"))) {
            def_m.get(xa_air_v_op_arg1(nth(1, vb)))
        } else {
            None
        };
        let shl3_r = if (zb.is_none() && sel_op.is_none() && (opstr.len() == 4) && def_m.contains_key("!s3!")) {
            xa_air_opt_l_sr_cmp_shl3(opstr, a0, a1, ca, cb, attrs, def_m, fit61_m, valtbl, blocks)
        } else {
            None
        };
        let def_m1 = (if pairp(shl3_r) { head(shl3_r) } else { def_m });
        let shl3 = (if pairp(shl3_r) { tail(shl3_r) } else { None });
        let as3 = if (zb.is_none() && sel_op.is_none() && shl3.is_none() && def_m.contains_key("!s3!")) {
            xa_air_opt_l_match_cmp_and_shl3(opstr, a0, a1, ca, cb, def_m)
        } else {
            None
        };
        if (pairp(zb) && al_truthy(&(tail(zb)))) {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, map_put(subst, d0, head(zb)), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
        } else if pairp(zb) {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, map_put(not_b1_m, d0, head(zb)), def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
        } else if ((!sel_op.is_none()) &&
            (al_eq(head(sel_op), sym("const-nil")) ||
                al_eq(head(sel_op), sym("const-non-nil")) ||
                al_eq(head(sel_op), sym("const-fix")))) {
            let is_nil_val = al_eq(head(sel_op), sym("const-nil"));
            let truth = al_eq((opstr == "l.eq"), is_nil_val);
            let nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (if al_truthy(&(truth)) { sym("true") } else { sym("false") })), not_b1_m, def_m, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
        } else if ((!sel_op.is_none()) &&
            al_eq(head(sel_op), sym("select-bool")) &&
            al_eq(xa_air_v_op_tag(nth(1, sel_op)), sym("var"))) {
            let flag_op = nth(1, sel_op);
            let t_is_nil = nth(2, sel_op);
            let is_eq = (opstr == "l.eq");
            if al_eq(is_eq, t_is_nil) {
                let cr = xa_air_opt_l_copy_to_op(d0, flag_op, "b1", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
            } else {
                xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, map_put(not_b1_m, d0, flag_op), def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
            }
        } else if (pairp(shl3) && al_eq(head(shl3), sym("const"))) {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (if al_truthy(&(tail(shl3))) { sym("true") } else { sym("false") })), not_b1_m, def_m1, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, xa_air_opt_l_b1_fold_inst(dsts, isrc, None, tail(shl3)), acc, chg, true), true)
        } else if (pairp(shl3) && al_eq(head(shl3), sym("cmp"))) {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, xa_air_mk_inst(dsts, nth(1, shl3), vec![nth(2, shl3), nth(3, shl3)], None, isrc, None), acc, chg, true), true)
        } else if pairp(as3) {
            let tr = xa_air_opt_fresh_var("_sr_as_", tmp_id, valtbl);
            let tv = head(tr);
            let i1 = xa_air_mk_inst(
                vec![vec![tv, "i64"]],
                "l.and",
                vec![nth(0, as3), vec![sym("imm-i"), nth(1, as3)]],
                None,
                isrc,
                None
            );
            let i2 = xa_air_mk_inst(dsts, opstr, vec![vec![sym("var"), tv], vec![sym("imm-i"), 0]], None, isrc, None);
            let acc1 = xa_air_opt_l_sr_acc(insts, i, i1, acc, chg, true);
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tail(tr), cons(i2, acc1), true)
        } else {
            xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tmp_id, acc_keep, nchg_keep)
        }
    }
}

/// Eliminates constant selects or records boolean and fit61 facts about their arms.
// local
fn xa_air_opt_l_sr_select(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, args: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let c_op = nth(0, args);
    let cv = if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
        cb1_m.get(xa_air_v_op_arg1(c_op))
    } else {
        None
    };
    if (!cv.is_none()) {
        let arm = (if al_eq(cv, sym("true")) { nth(1, args) } else { nth(2, args) });
        let cr = xa_air_opt_l_copy_to_op(d0, arm, xa_air_v_dst_type(head(dsts)).to_string(), valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), vec![nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true), true)
    } else {
        let dty = xa_air_v_dst_type(head(dsts)).to_string();
        let tk = xa_air_opt_val_kind(nth(1, args), def_m);
        let fk = xa_air_opt_val_kind(nth(2, args), def_m);
        let ndef = (if ((!tk.is_none()) && (!fk.is_none()) && (!(al_eq(tk, fk)))) { map_put(def_m, d0, vec![sym("select-bool"), c_op, al_eq(tk, sym("k-nil"))]) } else { (if (dty == "i64") { map_put(def_m, d0, vec![sym("select-i64"), c_op, nth(1, args), nth(2, args)]) } else { (if (dty == "val") { map_put(def_m, d0, vec![sym("select-val"), c_op, nth(1, args), nth(2, args)]) } else { def_m }) }) });
        let nfit = if ((dty == "i64") &&
                al_truthy(&(xa_air_opt_l_op_fit61_p(nth(1, args), fit61_m, valtbl))) &&
                al_truthy(&(xa_air_opt_l_op_fit61_p(nth(2, args), fit61_m, valtbl)))) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        };
        let next = (if al_eq(nfit, fit61_m) { ext1 } else { vec![nfit, alloc_m, fstore1] });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)
    }
}

/// Folds zero-extended b1 constants and tracks the width of narrow extensions.
// local
fn xa_air_opt_l_sr_zext(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, args: Val, facts: Val, isrc: Val, attrs: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let s_op = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { nth(1, args) } else { head(args) });
    let cv = if ((!s_op.is_none()) && al_eq(xa_air_v_op_tag(s_op), sym("var"))) {
        cb1_m.get(xa_air_v_op_arg1(s_op))
    } else {
        None
    };
    if cv.is_none() {
        let sty = (if s_op.is_none() { None } else { (xa_air_v_op_type(s_op, valtbl)).to_string() });
        let is_small = ((sty == "b1") || ((sty == "i8") || ((sty == "i16") || (sty == "i32"))));
        let nfit = (if al_truthy(&(is_small)) { map_put(fit61_m, d0, true) } else { fit61_m });
        let ndef = if ((sty == "b1") && al_eq(xa_air_v_op_tag(s_op), sym("var"))) {
            map_put(def_m, d0, vec![sym("zext-b1"), s_op])
        } else {
            def_m
        };
        let next = (if al_eq(nfit, fit61_m) { ext1 } else { vec![nfit, alloc_m, fstore1] });
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)
    } else {
        let rv = (if al_eq(cv, sym("true")) { 1 } else { 0 });
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let nfit = map_put(fit61_m, d0, true);
        xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, vec![nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true)
    }
}

/// Marks narrow sign extensions as fitting within a signed fixnum.
// local
fn xa_air_opt_l_sr_sext(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc_keep: Val, nchg_keep: Val, d0: Val, args: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let s_op = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { nth(1, args) } else { head(args) });
    let sty = (if s_op.is_none() { None } else { (xa_air_v_op_type(s_op, valtbl)).to_string() });
    let is_small = ((sty == "i8") || ((sty == "i16") || (sty == "i32")));
    let nfit = (if al_truthy(&(is_small)) { map_put(fit61_m, d0, true) } else { fit61_m });
    let next = (if al_eq(nfit, fit61_m) { ext1 } else { vec![nfit, alloc_m, fstore1] });
    xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, next, tmp_id, acc_keep, nchg_keep)
}

/// Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps.
pub fn xa_air_opt_l_sr_term(term: Val, not_b1_m: Val, cb1_m: Val) -> Val {
    let t1 = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br") && (not_b1_m.len() > 0)) {
        {
            let args = xa_air_term_args(term);
            let c_op = nth(0, args);
            if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
                let orig_c = not_b1_m.get(xa_air_v_op_arg1(c_op));
                if orig_c.is_none() {
                    term
                } else {
                    xa_air_mk_term(
                        "br",
                        vec![orig_c, nth(2, args), nth(1, args)],
                        xa_air_term_src(term),
                        xa_air_term_attrs(term)
                    )
                }
            } else {
                term
            }
        }
    } else {
        term
    };
    xa_air_opt_cfold_term(t1, cb1_m)
}

/// Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local.
pub fn xa_air_opt_l_sr_rpo_loop(rpo: Val, blocks: Val, valtbl: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, fit61_m: Val, subst: Val, tmp_id: Val, blks_m: Val, cfg_chg: Val, has_hcase: Val) -> Val {
    if rpo.is_none() {
        vec![subst, blks_m, cfg_chg, has_hcase]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let bparams = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let orig_term = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        let ir = xa_air_opt_l_sr_insts(insts, 0, insts.len(), valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, vec![fit61_m, None, None], tmp_id, None, None);
        let ir1 = tail(ir);
        let nt0 = head(ir1);
        let ir2 = tail(ir1);
        let nci = head(ir2);
        let ir3 = tail(ir2);
        let ncb1 = head(ir3);
        let ir4 = tail(ir3);
        let nnotb1 = head(ir4);
        let ir5 = tail(ir4);
        let ndef = head(ir5);
        let ir6 = tail(ir5);
        let nsubst = head(ir6);
        let ir7 = tail(ir6);
        let nfit = head(ir7);
        let ir8 = tail(ir7);
        let ntmp = head(ir8);
        let ir9 = tail(ir8);
        let ichg = head(ir9);
        let nhcase = (if al_truthy(&(has_hcase)) { has_hcase } else { head(tail(ir9)) });
        let term0 = (if (nsubst.len() == 0) { orig_term } else { xa_air_opt_subst_term(orig_term, nsubst) });
        let nterm = xa_air_opt_l_sr_term(term0, nnotb1, ncb1);
        let tchg = (!(al_eq(nterm, term0)));
        let bchg = (if al_truthy(&(ichg)) { ichg } else { (!(al_eq(nterm, orig_term))) });
        let nblks_m = if al_truthy(&(bchg)) {
            map_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, nth(0, ir), nterm, battrs))
        } else {
            blks_m
        };
        xa_air_opt_l_sr_rpo_loop(tail(rpo), blocks, valtbl, nt0, nci, ncb1, nnotb1, ndef, nfit, nsubst, ntmp, nblks_m, (if al_truthy(&(cfg_chg)) { cfg_chg } else { tchg }), nhcase)
    }
}

/// Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
/// Returns (blocks changed rpo-pair has-hcase).
pub fn xa_air_opt_l_sr_with_rpo_opt(blocks: Val, valtbl: Val, blkidx: Val, has_hnd: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 0) {
        vec![blocks, None, None, None]
    } else {
        let rpo_pair = if (nb == 1) {
            cons(vec![0], map_put(HashMap::new(), 0, 0))
        } else {
            xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd)
        };
        let rpo = head(rpo_pair);
        let rr = xa_air_opt_l_sr_rpo_loop(rpo, blocks, valtbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), 0, HashMap::new(), None, None);
        let subst = nth(0, rr);
        let blks_m = nth(1, rr);
        let cfg_chg = nth(2, rr);
        let has_hcase = nth(3, rr);
        if ((blks_m.len() == 0) && (subst.len() == 0)) {
            vec![blocks, None, rpo_pair, has_hcase]
        } else {
            let blks0 = if (blks_m.len() == 0) {
                blocks
            } else {
                xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
            };
            let all_vis = (xa_air_opt_rn_count(tail(rpo_pair)) == nb);
            let blks1 = if ((subst.len() == 0) || al_truthy(&(all_vis))) {
                blks0
            } else {
                xa_air_opt_apply_subst_blks(blks0, 0, blks0.len(), subst, None)
            };
            vec![blks1, true, (if al_truthy(&(cfg_chg)) { None } else { rpo_pair }), has_hcase]
        }
    }
}

/// Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions.
pub fn xa_air_opt_l_sr_with_rpo(blocks: Val, valtbl: Val, blkidx: Val) -> Val {
    let nb = blocks.len();
    xa_air_opt_l_sr_with_rpo_opt(blocks, valtbl, blkidx, (if (nb <= 1) { None } else { xa_air_opt_has_handler_p(blocks, 0, nb) }))
}

/// Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`.
pub fn xa_air_opt_l_sr_core(blocks: Val, valtbl: Val, blkidx: Val) -> Val {
    let sr = xa_air_opt_l_sr_with_rpo(blocks, valtbl, blkidx);
    cons(nth(0, sr), nth(1, sr))
}

/// Standalone AIR-L strength-reduction and algebraic-simplification pass on a function.
pub fn xa_air_opt_l_sr(fn_: Val) -> Val {
    let sr = xa_air_opt_l_sr_core(xa_air_fn_blocks(fn_), xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_));
    if tail(sr).is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, head(sr))
    }
}

/// True when some entry block parameter of `ps` has type `"val"`.
// local
fn xa_air_pwf_ptw_val_param_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (xa_air_v_param_type(head(ps)).to_string() == "val") {
        true
    } else {
        xa_air_pwf_ptw_val_param_p(tail(ps))
    }
}

/// Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants.
// local
fn xa_air_pwf_ptw_elig_p(fn_: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let nl = nm.len();
    let at = xa_air_fn_attrs(fn_);
    let bs = xa_air_fn_blocks(fn_);
    if vecp(bs) {
        if (bs.len() >= 1) {
            if al_truthy(&(xa_air_v_has_attr_p(at, "loop-opt"))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-calls"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                                if (!al_truthy(&(xa_air_ptw_forbid_attr_p(fn_)))) {
                                    if (!((nl >= 5) && al_truthy(&(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))) {
                                        xa_air_pwf_ptw_val_param_p(xa_air_blk_params(bs[0]))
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

/// Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets.
// local
fn xa_air_pwf_ptw_scan_insts(insts: Val, i: Val, n: Val, fb: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(fb, cs)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        if (op == "call.rt") {
            let k = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
            xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, (if al_truthy(&(fb)) { fb } else { ((!k.is_none()) && (!(al_eq(k, sym("strbuf"))))) }), cs)
        } else if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "h.clo.new")) {
            let cn = xa_air_v_callee_name(args);
            xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, fb, (if stringp(cn) { cons(cn, cs) } else { cs }))
        } else {
            xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, fb, cs)
        }
    }
}

/// Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets.
// local
fn xa_air_pwf_ptw_scan_blks(blks: Val, b: Val, nb: Val, fb: Val, cs: Val) -> Val {
    if (b >= nb) {
        cons(fb, cs)
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        let ir = xa_air_pwf_ptw_scan_insts(ins, 0, xa_air_v_ninsts(ins), fb, cs);
        let term = xa_air_blk_term(blk);
        let cn = if ((!term.is_none()) && al_truthy(&(xa_air_v_call_op_p(xa_air_term_op(term).to_string())))) {
            xa_air_v_callee_name(xa_air_term_args(term))
        } else {
            None
        };
        xa_air_pwf_ptw_scan_blks(blks, al_wrap((b + 1)), nb, head(ir), (if stringp(cn) { cons(cn, tail(ir)) } else { tail(ir) }))
    }
}

/// Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`.
// local
fn xa_air_pwf_ptw_add_rev(cs: Val, caller: Val, rev: Val) -> Val {
    if cs.is_none() {
        rev
    } else {
        let c = head(cs);
        let old = rev.get(c);
        xa_air_pwf_ptw_add_rev(tail(cs), caller, map_put(rev, c, cons(caller, (if old.is_none() { None } else { old }))))
    }
}

/// Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts).
// local
fn xa_air_pwf_ptw_scan_all(fns: Val, all_m: Val, rev: Val, seeds: Val) -> Val {
    if fns.is_none() {
        vec![all_m, rev, seeds]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let am = map_put(all_m, nm, true);
        if (!al_truthy(&(xa_air_pwf_ptw_elig_p(fn_)))) {
            xa_air_pwf_ptw_scan_all(tail(fns), am, rev, seeds)
        } else {
            let bs = xa_air_fn_blocks(fn_);
            let sr = xa_air_pwf_ptw_scan_blks(bs, 0, bs.len(), None, None);
            xa_air_pwf_ptw_scan_all(tail(fns), am, xa_air_pwf_ptw_add_rev(tail(sr), nm, rev), (if al_truthy(&(head(sr))) { cons(nm, seeds) } else { seeds }))
        }
    }
}

/// Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`.
// local
fn xa_air_pwf_ptw_bfs(wl: Val, rev: Val, all_m: Val, flm0: Val, sel: Val) -> Val {
    if wl.is_none() {
        sel
    } else {
        let x = head(wl);
        let tw = concat(x, "__pwf");
        if (sel.contains_key(x) || all_m.contains_key(tw) || (!((xa_sb_get(tw, flm0)).is_none()))) {
            xa_air_pwf_ptw_bfs(tail(wl), rev, all_m, flm0, sel)
        } else {
            xa_air_pwf_ptw_bfs(xa_rev_prepend(rev.get(x), tail(wl)), rev, all_m, flm0, map_put(sel, x, true))
        }
    }
}

/// Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order.
// local
fn xa_air_pwf_ptw_part(fns: Val, sel: Val, pacc: Val, racc: Val) -> Val {
    if fns.is_none() {
        cons(reverse(pacc), reverse(racc))
    } else {
        let fn_ = head(fns);
        if sel.contains_key(xa_air_fn_name(fn_)) {
            xa_air_pwf_ptw_part(tail(fns), sel, cons(fn_, pacc), racc)
        } else {
            xa_air_pwf_ptw_part(tail(fns), sel, pacc, cons(fn_, racc))
        }
    }
}

/// True when unique-param list `pu` names a packed-vector base type (or external `!any`).
// local
fn xa_air_pwf_pu_pvec_p(pu: Val) -> Val {
    if (!pairp(pu)) {
        None
    } else {
        let x = head(pu);
        if (stringp(x) &&
            ((x == "i64-vec") ||
                (x == "f64-vec") ||
                (x == "i32-vec") ||
                (x == "f32-vec") ||
                (x == "u8-vec") ||
                (x == "!any"))) {
            true
        } else {
            xa_air_pwf_pu_pvec_p(tail(pu))
        }
    }
}

/// True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`.
// local
fn xa_air_pwf_utbl_ks_p(ks: Val, utbl: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let ent = xa_sb_get_val(head(ks), utbl);
        if (pairp(ent) && al_truthy(&(xa_air_pwf_pu_pvec_p(head(ent))))) {
            true
        } else {
            xa_air_pwf_utbl_ks_p(tail(ks), utbl)
        }
    }
}

/// True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules).
pub fn xa_air_pwf_utbl_pvec_p(utbl: Val) -> Val {
    if (!al_truthy(&(xa_uq_utbl_nonempty_p(utbl)))) {
        None
    } else {
        xa_air_pwf_utbl_ks_p(if al_truthy(&(xa_sb_has_p(" ?saw_fnmeta", utbl))) {
            xa_sb_get_val(" ?uq_pfns", utbl)
        } else {
            map_keys(utbl)
        }, utbl)
    }
}

/// Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`.
// local
fn xa_air_pwf_ptw_fn_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_pwf_ptw_fn_map(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))
    }
}

/// Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`.
// local
fn xa_air_pwf_ptw_mark_cs(cs: Val, nm: Val, twm: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let c = head(cs);
        xa_air_pwf_ptw_mark_cs(tail(cs), nm, twm, (if twm.contains_key(c) { map_put(map_put(acc, nm, true), c, true) } else { acc }))
    }
}

/// Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops).
// local
fn xa_air_pwf_ptw_chained(fns: Val, twm: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        if (!twm.contains_key(nm)) {
            xa_air_pwf_ptw_chained(tail(fns), twm, acc)
        } else {
            let bs = xa_air_fn_blocks(fn_);
            let sr = xa_air_pwf_ptw_scan_blks(bs, 0, bs.len(), None, None);
            xa_air_pwf_ptw_chained(tail(fns), twm, xa_air_pwf_ptw_mark_cs(tail(sr), nm, twm, acc))
        }
    }
}

/// Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
/// kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
// local
fn xa_air_pwf_ptw_filter_mark(fns: Val, all_m: Val, keep: Val, prem: Val, macc: Val, tacc: Val) -> Val {
    if fns.is_none() {
        cons(reverse(macc), reverse(tacc))
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        if all_m.contains_key(nm) {
            xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, cons((if keep.contains_key(concat(nm, "__pwf")) { fn_ } else { prem.get(nm) }), macc), tacc)
        } else if (!keep.contains_key(nm)) {
            xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, macc, tacc)
        } else {
            let at = xa_air_fn_attrs(fn_);
            let nl = nm.len();
            let fn1 = if ((xa_air_v_get_attr(at, "ipa-owner")).is_none() &&
                    (nl > 5) &&
                    al_truthy(&(string_eq_at(nm, al_wrap((nl - 5)), "__pwf")))) {
                xa_air_mk_fn(
                    nm,
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    xa_air_fn_blocks(fn_),
                    xa_air_fn_valtbl(fn_),
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    cons(
                        vec![
                            "ipa-owner",
                            (&nm[0..al_wrap((nl - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                        ],
                        at
                    )
                )
            } else {
                fn_
            };
            xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, cons(fn1, macc), cons(fn1, tacc))
        }
    }
}

/// Set of newly emitted twin names in `fns` (names absent from `all-m`).
// local
fn xa_air_pwf_ptw_twin_set(fns: Val, all_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let nm = xa_air_fn_name(head(fns));
        xa_air_pwf_ptw_twin_set(tail(fns), all_m, (if all_m.contains_key(nm) { acc } else { map_put(acc, nm, true) }))
    }
}

/// Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`.
pub fn xa_air_pwf_ptw_tag(lfns: Val, acc: Val) -> Val {
    if lfns.is_none() {
        reverse(acc)
    } else {
        xa_air_pwf_ptw_tag(tail(lfns), cons(cons(sym("ptw-l"), head(lfns)), acc))
    }
}

/// True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal.
pub fn xa_qs_marker_p(hd: Val) -> Val {
    if symbolp(hd) {
        if (!hd.is_none()) {
            {
                let s = hd.to_string();
                ((s == "__xa_vec_lit") || (s == "__xa_map_lit"))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
/// `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
pub fn xa_air_m4b_wproof_route(cmod: Val, top_fn: Val, prof: Val, chk: Val) -> Val {
    let sr = xa_air_l_scan_cmod(cmod, top_fn, None);
    let sigs = (if al_truthy(&(xa_air_err_p(sr))) { panic!("{}", tail(sr)) } else { nth(0, tail(sr)) });
    let hd = xa_air_m4b_lower_defs_par(nth(1, tail(sr)), sigs, top_fn, xa_air_l_cmod_pure_clo_p(cmod, true));
    let hf0 = if (al_truthy(&(xa_cmod_o2_p(cmod))) &&
            (!(al_truthy(&(xa_air_m4b_no_inline_p(cmod, prof))))) &&
            (!al_truthy(&(xa_air_wproof_module_proposals_p(cmod))))) {
        xa_air_opt_h_known_clo_local(head(hd))
    } else {
        head(hd)
    };
    let hf = xa_air_l_tag_mod_locals(hf0, cmod, top_fn, None);
    xa_air_m4b_finish_hmod_par(cmod, top_fn, prof, hf, tail(hd), chk)
}

/// Record all `var` names appearing in operand list `ops` into `used-m`.
// local
fn xa_air_dbp_mark_ops(ops: Val, used_m: Val) -> Val {
    if ops.is_none() {
        used_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("var")) {
            xa_air_dbp_mark_ops(tail(ops), map_put(used_m, xa_air_v_op_arg1(op), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_dbp_mark_ops(xa_append_fast(nth(2, op), tail(ops)), used_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_dbp_mark_ops(cons(nth(2, op), tail(ops)), used_m)
        } else {
            xa_air_dbp_mark_ops(tail(ops), used_m)
        }
    }
}

/// Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`.
// local
fn xa_air_dbp_inst_tgts_ops(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            xa_air_dbp_inst_tgts_ops(xa_append_fast(nth(2, op), tail(ops)), map_put(m, xa_air_v_op_arg1(op).to_string(), true))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_dbp_inst_tgts_ops(cons(nth(2, op), tail(ops)), m)
        } else {
            xa_air_dbp_inst_tgts_ops(tail(ops), m)
        }
    }
}

/// Scan all instructions of `blks` collecting instruction-referenced block names into `m`.
// local
fn xa_air_dbp_inst_tgts_blks(blks: Val, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        let m1 = xa_air_dbp_inst_tgts_is(insts, 0, insts.len(), m);
        xa_air_dbp_inst_tgts_blks(blks, al_wrap((b + 1)), nb, m1)
    }
}

/// Scan instructions `i..n-1` for instruction-level `blk-ref` targets.
// local
fn xa_air_dbp_inst_tgts_is(insts: Val, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_dbp_inst_tgts_is(insts, al_wrap((i + 1)), n, xa_air_dbp_inst_tgts_ops(xa_air_inst_args(al_vec_ref(insts, i)), m))
    }
}

/// Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used.
// local
fn xa_air_dbp_mark_facts(stk: Val, used_m: Val) -> Val {
    if stk.is_none() {
        used_m
    } else {
        let x = head(stk);
        let r = tail(stk);
        if stringp(x) {
            xa_air_dbp_mark_facts(r, map_put(used_m, x, true))
        } else if (symbolp(x) && (!x.is_none())) {
            xa_air_dbp_mark_facts(r, map_put(used_m, x.to_string(), true))
        } else if pairp(x) {
            xa_air_dbp_mark_facts(cons(head(x), cons(tail(x), r)), used_m)
        } else {
            xa_air_dbp_mark_facts(r, used_m)
        }
    }
}

/// Mark all var names in `insts` args and relational facts.
// local
fn xa_air_dbp_mark_insts(insts: Val, i: i64, n: i64, used_m: Val) -> Val {
    if (i >= n) {
        used_m
    } else {
        let ins = al_vec_ref(insts, i);
        let __th_1 = used_m;
        let __th_2 = xa_air_dbp_mark_ops(xa_air_inst_args(ins), __th_1);
        let __th_3 = xa_air_dbp_mark_facts(xa_air_inst_facts(ins), __th_2);
        xa_air_dbp_mark_insts(insts, al_wrap((i + 1)), n, __th_3)
    }
}

/// Mark param facts of `ps` into `used-m`.
// local
fn xa_air_dbp_mark_pfacts(ps: Val, used_m: Val) -> Val {
    if ps.is_none() {
        used_m
    } else {
        xa_air_dbp_mark_pfacts(tail(ps), xa_air_dbp_mark_facts(xa_air_v_param_facts(head(ps)), used_m))
    }
}

/// Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only.
// local
fn xa_air_dbp_mark_bref(targs: Val, bps: Val, used_m: Val) -> Val {
    if targs.is_none() {
        used_m
    } else {
        let a = head(targs);
        let pn = (if pairp(bps) { xa_air_v_param_name(head(bps)) } else { None });
        let self_id = ((!pn.is_none()) && (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn)));
        xa_air_dbp_mark_bref(tail(targs), (if pairp(bps) { tail(bps) } else { None }), (if al_truthy(&(self_id)) { used_m } else { xa_air_dbp_mark_ops(vec![a], used_m) }))
    }
}

/// Record non-self-identity var uses across terminator operands `ops`.
// local
fn xa_air_dbp_mark_term(ops: Val, blkidx: Val, blks: Val, used_m: Val) -> Val {
    if ops.is_none() {
        used_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let tbi = blkidx.get(xa_air_v_op_arg1(op).to_string());
            let bps = (if tbi.is_none() { None } else { xa_air_blk_params(al_vec_ref(blks, tbi)) });
            xa_air_dbp_mark_term(tail(ops), blkidx, blks, xa_air_dbp_mark_bref(nth(2, op), bps, used_m))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_dbp_mark_term(cons(nth(2, op), tail(ops)), blkidx, blks, used_m)
        } else {
            xa_air_dbp_mark_term(tail(ops), blkidx, blks, xa_air_dbp_mark_ops(vec![op], used_m))
        }
    }
}

/// Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts).
// local
fn xa_air_dbp_used_blks(blks: Val, b: i64, nb: i64, blkidx: Val, used_m: Val) -> Val {
    if (b >= nb) {
        used_m
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let u0 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), used_m);
        let u1 = xa_air_dbp_mark_insts(insts, 0, insts.len(), u0);
        let tm = xa_air_blk_term(blk);
        let u2 = (if tm.is_none() { u1 } else { xa_air_dbp_mark_term(xa_air_term_args(tm), blkidx, blks, u1) });
        xa_air_dbp_used_blks(blks, al_wrap((b + 1)), nb, blkidx, u2)
    }
}

/// Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param.
// local
fn xa_air_dbp_plan(blks: Val, b: i64, nb: i64, used_m: Val, inst_tgts: Val, drop_m: Val) -> Val {
    if (b >= nb) {
        drop_m
    } else {
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let bps = xa_air_blk_params(blk);
        if (bps.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            inst_tgts.contains_key(bn)) {
            xa_air_dbp_plan(blks, al_wrap((b + 1)), nb, used_m, inst_tgts, drop_m)
        } else {
            let kr = xa_air_dbp_keep_list(bps, used_m, None, None);
            xa_air_dbp_plan(blks, al_wrap((b + 1)), nb, used_m, inst_tgts, (if al_truthy(&(tail(kr))) { map_put(drop_m, bn, head(kr)) } else { drop_m }))
        }
    }
}

/// Build parallel keep-flags list for `ps` against `used-m`.
// local
fn xa_air_dbp_keep_list(ps: Val, used_m: Val, acc: Val, any_drop: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), any_drop)
    } else {
        let k = (!used_m.get(xa_air_v_param_name(head(ps))).is_none());
        xa_air_dbp_keep_list(tail(ps), used_m, cons(k, acc), (if al_truthy(&(any_drop)) { any_drop } else { (!al_truthy(&(k))) }))
    }
}

/// Filter list `xs` by parallel boolean list `ks`.
// local
fn xa_air_dbp_filter(xs: Val, ks: Val, acc: Val) -> Val {
    if (xs.is_none() || ks.is_none()) {
        reverse(acc)
    } else {
        xa_air_dbp_filter(tail(xs), tail(ks), (if al_truthy(&(head(ks))) { cons(head(xs), acc) } else { acc }))
    }
}

/// Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`.
// local
fn xa_air_dbp_rw_bref(op: Val, drop_m: Val) -> Val {
    let tbn = xa_air_v_op_arg1(op).to_string();
    let ks = drop_m.get(tbn);
    if ks.is_none() {
        cons(op, None)
    } else {
        cons(vec![sym("blk-ref"), xa_air_v_op_arg1(op), xa_air_dbp_filter(nth(2, op), ks, None)], true)
    }
}

/// Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`.
// local
fn xa_air_dbp_rw_ops(ops: Val, drop_m: Val, acc: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), chg)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let rr = xa_air_dbp_rw_bref(op, drop_m);
            xa_air_dbp_rw_ops(tail(ops), drop_m, cons(head(rr), acc), (if al_truthy(&(chg)) { chg } else { tail(rr) }))
        } else if al_eq(tg, sym("sw-arm")) {
            let rr = if al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref")) {
                xa_air_dbp_rw_bref(nth(2, op), drop_m)
            } else {
                cons(nth(2, op), None)
            };
            xa_air_dbp_rw_ops(tail(ops), drop_m, cons((if al_truthy(&(tail(rr))) { vec![sym("sw-arm"), nth(1, op), head(rr)] } else { op }), acc), (if al_truthy(&(chg)) { chg } else { tail(rr) }))
        } else {
            xa_air_dbp_rw_ops(tail(ops), drop_m, cons(op, acc), chg)
        }
    }
}

/// Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers.
pub fn xa_air_opt_drop_dead_bp_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if (nb <= 1) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let used_m = xa_air_dbp_used_blks(blks, 0, nb, blkidx, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new()));
        let drop_m = xa_air_dbp_plan(blks, 1, nb, used_m, inst_tgts, HashMap::new());
        if (drop_m.len() == 0) {
            fn_
        } else {
            let nblks = xa_air_dbp_rw_blks(blks, 0, nb, drop_m, None);
            xa_air_opt_rebuild_fn(fn_, nblks)
        }
    }
}

/// Rebuild all blocks applying `drop-m` to block params and terminator edges.
// local
fn xa_air_dbp_rw_blks(blks: Val, b: i64, nb: i64, drop_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let ks = drop_m.get(bn);
        let nbp = if ks.is_none() {
            xa_air_blk_params(blk)
        } else {
            xa_air_dbp_filter(xa_air_blk_params(blk), ks, None)
        };
        let tm = xa_air_blk_term(blk);
        let tr = if tm.is_none() {
            cons(None, None)
        } else {
            xa_air_dbp_rw_ops(xa_air_term_args(tm), drop_m, None, None)
        };
        let ntm = if al_truthy(&(tail(tr))) {
            xa_air_mk_term(xa_air_term_op(tm), head(tr), xa_air_term_src(tm), xa_air_term_attrs(tm))
        } else {
            tm
        };
        xa_air_dbp_rw_blks(blks, al_wrap((b + 1)), nb, drop_m, cons(
            if ((!ks.is_none()) || al_truthy(&(tail(tr)))) {
                xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, xa_air_blk_insts(blk), ntm, xa_air_blk_attrs(blk))
            } else {
                blk
            },
            acc
        ))
    }
}

/// Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`.
pub fn xa_air_uiv_in_edges(blks: Val, b: i64, nb: i64, hname: Val, pos: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        xa_air_uiv_in_edges(blks, al_wrap((b + 1)), nb, hname, pos, xa_air_uiv_in_ops(targs, b, hname, pos, acc))
    }
}

/// Collect incoming edges to target block `hname` from terminator operands `ops`.
// local
fn xa_air_uiv_in_ops(ops: Val, b: i64, hname: Val, pos: i64, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == hname)) {
            xa_air_uiv_in_ops(tail(ops), b, hname, pos, cons(cons(b, nth(pos, nth(2, op))), acc))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_uiv_in_ops(cons(nth(2, op), tail(ops)), b, hname, pos, acc)
        } else {
            xa_air_uiv_in_ops(tail(ops), b, hname, pos, acc)
        }
    }
}

/// True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
/// or is a constant immediate multiple of 8 (proven fit61).
// local
fn xa_air_uiv_fix_bits_p(opnd: Val, valtbl: Val, blks: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        (
            numberp(k) &&
            (
                (!f64p(k)) &&
                ((al_mod(k, 8) == 0) && ((k >= -4611686018427387904) && (k <= 4611686018427387903)))
            )
        )
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        let site = xa_air_opt_licm_site(vn, valtbl, blks);
        if (!site.is_none()) {
            if (!((nth(1, site)).is_none())) {
                {
                    let ins = nth(1, site);
                    let args = xa_air_inst_args(ins);
                    if (xa_air_inst_op(ins).to_string() == "l.val.bits") {
                        if pairp(args) {
                            if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
                                xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix")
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
}

/// Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
/// returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
// local
fn xa_air_uiv_check_uses(blks: Val, nb: i64, iv: Val, iv_bits: Val, back_var: Val, valtbl: Val) -> Val {
    xa_air_uiv_chk_blks(blks, 0, nb, iv, iv_bits, back_var, valtbl, None, None, None, None)
}

/// Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`.
// local
fn xa_air_uiv_chk_blks(blks: Val, b: i64, nb: i64, iv: Val, iv_bits: Val, back_var: Val, valtbl: Val, step_op: Val, sub8_m: Val, cmps: Val, sars: Val) -> Val {
    if (b >= nb) {
        if ((!step_op.is_none()) && (pairp(sub8_m) || pairp(sars))) {
            vec![step_op, sub8_m, cmps, sars]
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_uiv_chk_insts(insts, 0, insts.len(), iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars);
        if ir.is_none() {
            None
        } else {
            let tm = xa_air_blk_term(blk);
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if al_truthy(&(xa_air_uiv_ops_mention_p(targs, iv, iv_bits))) {
                None
            } else {
                xa_air_uiv_chk_blks(blks, al_wrap((b + 1)), nb, iv, iv_bits, back_var, valtbl, nth(0, ir), nth(1, ir), nth(2, ir), nth(3, ir))
            }
        }
    }
}

/// True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`).
// local
fn xa_air_uiv_ops_mention_p(ops: Val, v1: Val, v2: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        ((xa_air_v_op_arg1(head(ops)) == v1) || (xa_air_v_op_arg1(head(ops)) == v2))) {
        true
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        xa_air_uiv_ops_mention_p(xa_append_fast(nth(2, head(ops)), tail(ops)), v1, v2)
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_uiv_ops_mention_p(cons(nth(2, head(ops)), tail(ops)), v1, v2)
    } else {
        xa_air_uiv_ops_mention_p(tail(ops), v1, v2)
    }
}

/// Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use.
// local
fn xa_air_uiv_chk_insts(insts: Val, i: i64, n: i64, iv: Val, iv_bits: Val, back_var: Val, valtbl: Val, blks: Val, step_op: Val, sub8_m: Val, cmps: Val, sars: Val) -> Val {
    if (i >= n) {
        vec![step_op, sub8_m, cmps, sars]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let has_iv = xa_air_uiv_ops_mention_p(args, iv, "__none__");
        let has_b = xa_air_uiv_ops_mention_p(args, iv_bits, "__none__");
        if ((!al_truthy(&(has_iv))) && (!al_truthy(&(has_b)))) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars)
        } else if (al_truthy(&(has_iv)) &&
            (!al_truthy(&(has_b))) &&
            al_truthy(&(one)) &&
            (d0 == iv_bits) &&
            (op == "l.val.bits")) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars)
        } else if al_truthy(&(has_iv)) {
            None
        } else if (al_truthy(&(one)) &&
            ((op == "l.gt") || (op == "l.ge") || (op == "l.lt") || (op == "l.le")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, args)) == iv_bits) &&
            al_truthy(&(xa_air_uiv_fix_bits_p(nth(1, args), valtbl, blks)))) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cons(cons(d0, nth(1, args)), cmps), sars)
        } else if (al_truthy(&(one)) &&
            (((op == "l.sub") &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, args)) == iv_bits) &&
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, args)) == 8)) ||
                ((op == "l.add") &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, args)) == iv_bits) &&
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, args)) == iv_bits)))) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, cons(cons(d0, (if (op == "l.add") { sym("dbl") } else { sym("sub1") })), sub8_m), cmps, sars)
        } else if (al_truthy(&(one)) &&
            (op == "l.sar") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, args)) == iv_bits) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, args)) == 3)) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, cons(d0, sars))
        } else if (al_truthy(&(one)) &&
            ((op == "l.add") || (op == "l.sub")) &&
            step_op.is_none() &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, args)) == iv_bits) &&
            al_truthy(&(xa_air_uiv_fix_bits_p(nth(1, args), valtbl, blks))) &&
            al_truthy(&({
                let bsite = xa_air_opt_licm_site(back_var, valtbl, blks);
                (
                    (!bsite.is_none()) &&
                    (
                        (!((nth(1, bsite)).is_none())) &&
                        (
                            ((xa_air_inst_op(nth(1, bsite))).to_string() == "l.fix.word") &&
                            (
                                pairp(xa_air_inst_args(nth(1, bsite))) &&
                                (
                                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(nth(1, bsite)))), sym("var")) &&
                                    (xa_air_v_op_arg1(head(xa_air_inst_args(nth(1, bsite)))) == d0)
                                )
                            )
                        )
                    )
                )
            }))) {
            xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, cons(d0, nth(1, args)), sub8_m, cmps, sars)
        } else {
            None
        }
    }
}

/// Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil.
// local
fn xa_air_uiv_sub8_kind(vn: Val, sub8_m: Val) -> Val {
    if sub8_m.is_none() {
        None
    } else if (head(head(sub8_m)) == vn) {
        tail(head(sub8_m))
    } else {
        xa_air_uiv_sub8_kind(vn, tail(sub8_m))
    }
}

// local
fn xa_air_uiv_sub8_names(sub8_m: Val, acc: Val) -> Val {
    if sub8_m.is_none() {
        acc
    } else {
        xa_air_uiv_sub8_names(tail(sub8_m), cons(head(head(sub8_m)), acc))
    }
}

/// Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses).
// local
fn xa_air_uiv_check_sub8s(blks: Val, b: i64, nb: i64, sub8_m: Val, sar_m: Val) -> Val {
    if (b >= nb) {
        sar_m
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_uiv_chk_sub8_insts(insts, 0, insts.len(), sub8_m, sar_m);
        if r.is_none() {
            None
        } else {
            let tm = xa_air_blk_term(blk);
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if al_truthy(&(xa_air_uiv_any_in_ops_p(targs, xa_air_uiv_sub8_names(sub8_m, None)))) {
                None
            } else {
                xa_air_uiv_check_sub8s(blks, al_wrap((b + 1)), nb, sub8_m, r)
            }
        }
    }
}

/// True when any variable name in list `vs` appears in operand list `ops`.
// local
fn xa_air_uiv_any_in_ops_p(ops: Val, vs: Val) -> Val {
    if vs.is_none() {
        None
    } else if al_truthy(&(xa_air_uiv_ops_mention_p(ops, head(vs), "__none__"))) {
        true
    } else {
        xa_air_uiv_any_in_ops_p(ops, tail(vs))
    }
}

/// Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`.
// local
fn xa_air_uiv_chk_sub8_insts(insts: Val, i: i64, n: i64, sub8_m: Val, sar_m: Val) -> Val {
    if (i >= n) {
        sar_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let snames = xa_air_uiv_sub8_names(sub8_m, None);
        if (!(al_truthy(&(xa_air_uiv_any_in_ops_p(args, snames))))) {
            xa_air_uiv_chk_sub8_insts(insts, al_wrap((i + 1)), n, sub8_m, sar_m)
        } else if (pairp(dsts) &&
            tail(dsts).is_none() &&
            (op == "l.sar") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (!((xa_air_uiv_sub8_kind(xa_air_v_op_arg1(nth(0, args)), sub8_m)).is_none())) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, args)) == 3)) {
            xa_air_uiv_chk_sub8_insts(insts, al_wrap((i + 1)), n, sub8_m, map_put(sar_m, xa_air_v_dst_name(head(dsts)), xa_air_uiv_sub8_kind(xa_air_v_op_arg1(nth(0, args)), sub8_m)))
        } else {
            None
        }
    }
}

/// Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`).
// local
fn xa_air_uiv_count_ops(ops: Val, vn: Val, acc: i64) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(op) == vn)) {
            xa_air_uiv_count_ops(tail(ops), vn, al_wrap((acc + 1)))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_uiv_count_ops(xa_append_fast(nth(2, op), tail(ops)), vn, acc)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_uiv_count_ops(cons(nth(2, op), tail(ops)), vn, acc)
        } else {
            xa_air_uiv_count_ops(tail(ops), vn, acc)
        }
    }
}

/// Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`.
// local
fn xa_air_uiv_single_use_p(blks: Val, b: i64, nb: i64, vn: Val, allow_dst: Val, want_tc: i64, tc: i64) -> Val {
    if (b >= nb) {
        (tc == want_tc)
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_uiv_su_insts(insts, 0, insts.len(), vn, allow_dst))))) {
            None
        } else {
            let tm = xa_air_blk_term(blk);
            let add_c = (if tm.is_none() { 0 } else { xa_air_uiv_count_ops(xa_air_term_args(tm), vn, 0) });
            if (al_wrap((tc + add_c)) > want_tc) {
                None
            } else {
                xa_air_uiv_single_use_p(blks, al_wrap((b + 1)), nb, vn, allow_dst, want_tc, al_wrap((tc + add_c)))
            }
        }
    }
}

/// Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`.
// local
fn xa_air_uiv_su_insts(insts: Val, i: i64, n: i64, vn: Val, allow_dst: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        if (al_truthy(&(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__"))) &&
            (allow_dst.is_none() || (!(d0 == allow_dst)))) {
            None
        } else {
            xa_air_uiv_su_insts(insts, al_wrap((i + 1)), n, vn, allow_dst)
        }
    }
}

/// Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil.
// local
fn xa_air_uiv_src_rng(src: Val, valtbl: Val) -> Val {
    if al_eq(head(src), sym("imm")) {
        cons(tail(src), tail(src))
    } else if (al_eq(head(src), sym("pre-val")) && al_eq(xa_air_v_op_tag(tail(src)), sym("var"))) {
        xa_air_opt_kb_param_rng(xa_air_v_val_facts(xa_air_v_op_arg1(tail(src)), valtbl))
    } else {
        None
    }
}

/// True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry.
// local
fn xa_air_uiv_has_dbl_p(sub8_m: Val) -> Val {
    if sub8_m.is_none() {
        None
    } else if al_eq(tail(head(sub8_m)), sym("dbl")) {
        true
    } else {
        xa_air_uiv_has_dbl_p(tail(sub8_m))
    }
}

/// Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`).
// local
fn xa_air_uiv_nowrap_p(iv_fs: Val, step_src: Val, valtbl: Val, has_dbl: Val) -> Val {
    let ir = xa_air_opt_kb_param_rng(iv_fs);
    let sr = xa_air_uiv_src_rng(step_src, valtbl);
    (
        pairp(ir) &&
        (
            pairp(sr) &&
            (
                ((head(ir) - 1) >= -576460752303423488) &&
                (
                    ((head(ir) + head(sr)) >= -576460752303423488) &&
                    (
                        ((tail(ir) + tail(sr)) <= 576460752303423487) &&
                        (
                            ((head(ir) - tail(sr)) >= -576460752303423488) &&
                            (
                                ((tail(ir) - head(sr)) <= 576460752303423487) &&
                                (
                                    (!al_truthy(&(has_dbl))) ||
                                    ((head(ir) >= -576460752303423487) && (tail(ir) <= 576460752303423487))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
/// loop-invariant block param passed unchanged on the back-edge!).
// local
fn xa_air_uiv_inv_src(opnd: Val, pre_bid: Val, hbid: Val, blks: Val, valtbl: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        cons(sym("imm"), al_div(xa_air_v_op_arg1(opnd), 8))
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        let site = xa_air_opt_licm_site(vn, valtbl, blks);
        if (site.is_none() || (nth(1, site)).is_none()) {
            None
        } else {
            let ins = nth(1, site);
            let src_op = head(xa_air_inst_args(ins));
            let sbid = nth(0, site);
            if (!(al_eq(xa_air_v_op_tag(src_op), sym("var")))) {
                None
            } else if (sbid == pre_bid) {
                cons(sym("pre-bits"), vn)
            } else {
                let svn = xa_air_v_op_arg1(src_op);
                let hblk = al_vec_ref(blks, hbid);
                let hps = xa_air_blk_params(hblk);
                let idx = xa_air_uiv_bp_idx(hps, svn, 0);
                if (idx < 0) {
                    None
                } else {
                    let eds = xa_air_uiv_in_edges(blks, 0, blks.len(), xa_air_blk_name(hblk).to_string(), idx, None);
                    if ((xa_list_len(eds) == 2) &&
                        (head(nth(0, eds)) == pre_bid) &&
                        al_eq(xa_air_v_op_tag(tail(nth(1, eds))), sym("var")) &&
                        (xa_air_v_op_arg1(tail(nth(1, eds))) == svn)) {
                        cons(sym("pre-val"), tail(nth(0, eds)))
                    } else {
                        None
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Return 0-based index of parameter `nm` in `ps`, or -1 if absent.
// local
fn xa_air_uiv_bp_idx(ps: Val, nm: Val, i: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == nm) {
        i
    } else {
        xa_air_uiv_bp_idx(tail(ps), nm, al_wrap((i + 1)))
    }
}

/// Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`.
// local
fn xa_air_uiv_emit_pre(src: Val, pfx: Val, pre_rev: Val) -> Val {
    if al_eq(head(src), sym("imm")) {
        cons(vec![sym("imm-i"), tail(src)], pre_rev)
    } else if al_eq(head(src), sym("pre-bits")) {
        let un = concat(pfx, "_u");
        let i1 = xa_air_mk_inst(
            vec![vec![un, "i64"]],
            "l.sar",
            vec![vec![sym("var"), tail(src)], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        cons(vec![sym("var"), un], cons(i1, pre_rev))
    } else {
        let bn = concat(pfx, "_b");
        let un = concat(pfx, "_u");
        let i1 = xa_air_mk_inst(vec![vec![bn, "i64"]], "l.val.bits", vec![tail(src)], None, None, None);
        let i2 = xa_air_mk_inst(
            vec![vec![un, "i64"]],
            "l.sar",
            vec![vec![sym("var"), bn], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        cons(vec![sym("var"), un], cons(i2, cons(i1, pre_rev)))
    }
}

/// Rewrite instructions of one block for unboxed IV `iv_u`.
// local
fn xa_air_uiv_rw_insts(insts: Val, i: i64, n: i64, iv_bits: Val, iv_u: Val, add_var: Val, step_u: Val, back_var: Val, sub8_m: Val, sar_m: Val, cmp_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        if (al_truthy(&(one)) &&
            ((d0 == iv_bits) || (d0 == back_var) || (!((xa_air_uiv_sub8_kind(d0, sub8_m)).is_none())))) {
            xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, acc)
        } else if (al_truthy(&(one)) && (d0 == add_var)) {
            let nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                vec![vec![sym("var"), iv_u], step_u],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        } else if (al_truthy(&(one)) && (!sar_m.get(d0).is_none())) {
            let sk = sar_m.get(d0);
            let nins = (if al_eq(sk, sym("id")) { xa_air_mk_inst(
                dsts,
                "l.or",
                vec![vec![sym("var"), iv_u], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            ) } else { (if al_eq(sk, sym("dbl")) { xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("var"), iv_u], vec![sym("var"), iv_u]],
                None,
                xa_air_inst_src(ins),
                None
            ) } else { xa_air_mk_inst(
                dsts,
                "l.sub",
                vec![vec![sym("var"), iv_u], vec![sym("imm-i"), 1]],
                None,
                xa_air_inst_src(ins),
                None
            ) }) });
            xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        } else if (al_truthy(&(one)) && (!cmp_m.get(d0).is_none())) {
            let nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                vec![vec![sym("var"), iv_u], cmp_m.get(d0)],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        } else {
            xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(ins, acc))
        }
    }
}

/// Replace element at 0-based index `pos` in list `xs` with `v`.
pub fn xa_air_uiv_set_nth(xs: Val, pos: i64, v: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pos == 0) {
        xa_air_uiv_set_nth(tail(xs), -1, v, cons(v, acc))
    } else {
        xa_air_uiv_set_nth(tail(xs), al_wrap((pos - 1)), v, cons(head(xs), acc))
    }
}

/// Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`.
// local
fn xa_air_uiv_rw_term(tm: Val, hname: Val, pos: i64, new_op: Val) -> Val {
    if tm.is_none() {
        tm
    } else {
        xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_uiv_rw_tops(xa_air_term_args(tm), hname, pos, new_op, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    }
}

/// Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`.
// local
fn xa_air_uiv_rw_one_bref(op: Val, hname: Val, pos: i64, new_op: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(op), sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == hname)) {
        vec![sym("blk-ref"), xa_air_v_op_arg1(op), xa_air_uiv_set_nth(nth(2, op), pos, new_op, None)]
    } else {
        op
    }
}

/// Rewrite terminator operand list `ops` updating edges targeting `hname`.
// local
fn xa_air_uiv_rw_tops(ops: Val, hname: Val, pos: i64, new_op: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons(xa_air_uiv_rw_one_bref(op, hname, pos, new_op), acc))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons(vec![sym("sw-arm"), nth(1, op), xa_air_uiv_rw_one_bref(nth(2, op), hname, pos, new_op)], acc))
        } else {
            xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons(op, acc))
        }
    }
}

/// Collect all variable names referenced inside relational facts across `fn` (params + insts).
pub fn xa_air_uiv_fact_refs(fn_: Val, blks: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let __th_1 = acc;
        let __th_2 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), __th_1);
        let __th_3 = xa_air_uiv_fact_refs_is(insts, 0, insts.len(), __th_2);
        xa_air_uiv_fact_refs(fn_, blks, al_wrap((b + 1)), nb, __th_3)
    }
}

/// Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`.
// local
fn xa_air_uiv_fact_refs_is(insts: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_uiv_fact_refs_is(insts, al_wrap((i + 1)), n, xa_air_dbp_mark_facts(xa_air_inst_facts(al_vec_ref(insts, i)), acc))
    }
}

/// True when none of the variable names in `vs` appear in fact-reference map `fm`.
// local
fn xa_air_uiv_no_fact_refs_p(vs: Val, fm: Val) -> Val {
    if vs.is_none() {
        true
    } else if fm.contains_key(head(vs)) {
        None
    } else {
        xa_air_uiv_no_fact_refs_p(tail(vs), fm)
    }
}

/// Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`.
// local
fn xa_air_uiv_add_id_sars(sars: Val, m: Val) -> Val {
    if sars.is_none() {
        m
    } else {
        xa_air_uiv_add_id_sars(tail(sars), map_put(m, head(sars), sym("id")))
    }
}

/// Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`.
// local
fn xa_air_uiv_try_param(fn_: Val, blks: Val, hbid: Val, pre_bid: Val, pos: i64, valtbl: Val) -> Val {
    let hblk = al_vec_ref(blks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let p = nth(pos, xa_air_blk_params(hblk));
    let iv = xa_air_v_param_name(p);
    let iv_fs = xa_air_v_param_facts(p);
    let eds = xa_air_uiv_in_edges(blks, 0, blks.len(), hname, pos, None);
    if (!((xa_air_v_param_type(p).to_string() == "val") &&
        al_truthy(&(xa_air_v_has_fact_p(iv_fs, "fix"))) &&
        (!(valtbl.contains_key(concat("uiv_", iv)))) &&
        (xa_list_len(eds) == 2) &&
        (head(nth(0, eds)) == pre_bid) &&
        al_eq(xa_air_v_op_tag(tail(nth(1, eds))), sym("var")))) {
        None
    } else {
        let init_op = tail(nth(0, eds));
        let back_bid = head(nth(1, eds));
        let back_var = xa_air_v_op_arg1(tail(nth(1, eds)));
        let hinsts = xa_air_blk_insts(hblk);
        let iv_bits = xa_air_uiv_find_vbits(hinsts, 0, hinsts.len(), iv);
        if (iv_bits.is_none() ||
            (!(al_truthy(&(xa_air_uiv_single_use_p(blks, 0, blks.len(), back_var, None, 1, 0)))))) {
            None
        } else {
            let ur = xa_air_uiv_check_uses(blks, blks.len(), iv, iv_bits, back_var, valtbl);
            if ur.is_none() {
                None
            } else {
                let add_var = head(nth(0, ur));
                let step_op = tail(nth(0, ur));
                let sub8_m = nth(1, ur);
                let cmps = nth(2, ur);
                let sars = nth(3, ur);
                let sar_m0 = xa_air_uiv_check_sub8s(blks, 0, blks.len(), sub8_m, HashMap::new());
                let sar_m = (if sar_m0.is_none() { None } else { xa_air_uiv_add_id_sars(sars, sar_m0) });
                let step_src = xa_air_uiv_inv_src(step_op, pre_bid, hbid, blks, valtbl);
                let lim_r = xa_air_uiv_build_cmps(cmps, pre_bid, hbid, blks, valtbl, None);
                let frefs = xa_air_uiv_fact_refs(fn_, blks, 0, blks.len(), xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new()));
                if (sar_m.is_none() ||
                    step_src.is_none() ||
                    lim_r.is_none() ||
                    (!(al_truthy(&(xa_air_uiv_nowrap_p(iv_fs, step_src, valtbl, xa_air_uiv_has_dbl_p(sub8_m)))))) ||
                    (!(al_truthy(&(xa_air_uiv_no_fact_refs_p(cons(iv, cons(iv_bits, cons(add_var, cons(back_var, xa_air_uiv_sub8_names(sub8_m, None))))), frefs))))) ||
                    (!(al_truthy(&(xa_air_uiv_fresh_names_p(iv, tail(lim_r), valtbl))))) ||
                    (!(al_truthy(&(xa_air_uiv_single_use_p(blks, 0, blks.len(), add_var, back_var, 0, 0)))))) {
                    None
                } else {
                    xa_air_uiv_apply(fn_, blks, hbid, pre_bid, back_bid, pos, iv, iv_bits, init_op, add_var, step_src, back_var, sub8_m, sar_m, lim_r)
                }
            }
        }
    }
}

/// Verify none of the synthesized `uiv*` temp names already exist in `valtbl`.
// local
fn xa_air_uiv_fresh_names_p(iv: Val, lims: Val, valtbl: Val) -> Val {
    if (!(valtbl.contains_key(concat("uivi_", concat(iv, "_b"))))) {
        if (!(valtbl.contains_key(concat("uivi_", concat(iv, "_u"))))) {
            if (!(valtbl.contains_key(concat("uivs_", concat(iv, "_b"))))) {
                if (!(valtbl.contains_key(concat("uivs_", concat(iv, "_u"))))) {
                    xa_air_uiv_fresh_lims_p(iv, lims, 0, valtbl)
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

/// Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`.
// local
fn xa_air_uiv_fresh_lims_p(iv: Val, lims: Val, k: i64, valtbl: Val) -> Val {
    if lims.is_none() {
        true
    } else {
        let pfx = concat("uivl_", concat(iv, concat("_", k.to_string())));
        if (valtbl.contains_key(concat(pfx, "_b")) || valtbl.contains_key(concat(pfx, "_u"))) {
            None
        } else {
            xa_air_uiv_fresh_lims_p(iv, tail(lims), al_wrap((k + 1)), valtbl)
        }
    }
}

/// Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`.
pub fn xa_air_uiv_find_vbits(insts: Val, i: i64, n: i64, iv: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            (xa_air_v_op_arg1(head(args)) == iv)) {
            xa_air_v_dst_name(head(dsts))
        } else {
            xa_air_uiv_find_vbits(insts, al_wrap((i + 1)), n, iv)
        }
    }
}

/// Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`.
// local
fn xa_air_uiv_build_cmps(cmps: Val, pre_bid: Val, hbid: Val, blks: Val, valtbl: Val, acc: Val) -> Val {
    if cmps.is_none() {
        cons(true, reverse(acc))
    } else {
        let src = xa_air_uiv_inv_src(tail(head(cmps)), pre_bid, hbid, blks, valtbl);
        if src.is_none() {
            None
        } else {
            xa_air_uiv_build_cmps(tail(cmps), pre_bid, hbid, blks, valtbl, cons(cons(head(head(cmps)), src), acc))
        }
    }
}

/// Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets.
// local
fn xa_air_uiv_apply(fn_: Val, blks: Val, hbid: Val, pre_bid: Val, back_bid: Val, pos: Val, iv: Val, iv_bits: Val, init_op: Val, add_var: Val, step_src: Val, back_var: Val, sub8_m: Val, sar_m: Val, lim_r: Val) -> Val {
    let hblk = al_vec_ref(blks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let pblk = al_vec_ref(blks, pre_bid);
    let pinsts = xa_air_blk_insts(pblk);
    let iv_u = concat("uiv_", iv);
    let r0 = xa_air_uiv_emit_pre(cons(sym("pre-val"), init_op), concat("uivi_", iv), xa_air_opt_gvn_prefix(pinsts, 0, pinsts.len(), None));
    let init_u = head(r0);
    let r1 = xa_air_uiv_emit_pre(step_src, concat("uivs_", iv), tail(r0));
    let step_u = head(r1);
    let r2 = xa_air_uiv_emit_lims(tail(lim_r), iv, 0, tail(r1), HashMap::new());
    let pre_insts = xa_air_list_to_vec(reverse(head(r2)));
    let cmp_m = tail(r2);
    let nb = blks.len();
    let nblks = xa_air_uiv_rw_blks(blks, 0, nb, hbid, pre_bid, back_bid, hname, pos, pre_insts, init_u, iv_u, iv_bits, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, None);
    xa_air_opt_l_fn_pre(xa_air_opt_rebuild_fn(fn_, nblks))
}

/// Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names.
// local
fn xa_air_uiv_emit_lims(lims: Val, iv: Val, k: i64, pre_rev: Val, cmp_m: Val) -> Val {
    if lims.is_none() {
        cons(pre_rev, cmp_m)
    } else {
        let r = xa_air_uiv_emit_pre(tail(head(lims)), concat("uivl_", concat(iv, concat("_", k.to_string()))), pre_rev);
        xa_air_uiv_emit_lims(tail(lims), iv, al_wrap((k + 1)), tail(r), map_put(cmp_m, head(head(lims)), head(r)))
    }
}

/// Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges.
// local
fn xa_air_uiv_rw_blks(blks: Val, b: i64, nb: i64, hbid: Val, pre_bid: Val, back_bid: Val, hname: Val, pos: Val, pre_insts: Val, init_u: Val, iv_u: Val, iv_bits: Val, add_var: Val, step_u: Val, back_var: Val, sub8_m: Val, sar_m: Val, cmp_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let nbp = if (b == hbid) {
            xa_air_uiv_set_nth(xa_air_blk_params(blk), pos, vec![iv_u, "i64", None], None)
        } else {
            xa_air_blk_params(blk)
        };
        let nins = if (b == pre_bid) {
            pre_insts
        } else {
            xa_air_uiv_rw_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, None)
        };
        let tm = xa_air_blk_term(blk);
        let ntm = (if (b == pre_bid) { xa_air_uiv_rw_term(tm, hname, pos, init_u) } else { (if (b == back_bid) { xa_air_uiv_rw_term(tm, hname, pos, vec![sym("var"), add_var]) } else { tm }) });
        xa_air_uiv_rw_blks(blks, al_wrap((b + 1)), nb, hbid, pre_bid, back_bid, hname, pos, pre_insts, init_u, iv_u, iv_bits, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, nins, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

/// Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`).
pub fn xa_air_opt_unbox_tag_iv_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if (nb < 3) {
        fn_
    } else {
        xa_air_uiv_scan_blks(fn_, blks, 1, nb, xa_air_fn_valtbl(fn_), xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new()))
    }
}

/// Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV.
// local
fn xa_air_uiv_scan_blks(fn_: Val, blks: Val, b: i64, nb: i64, valtbl: Val, inst_tgts: Val) -> Val {
    if (b >= nb) {
        fn_
    } else {
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let pblk = al_vec_ref(blks, al_wrap((b - 1)));
        let ptm = xa_air_blk_term(pblk);
        let pre_ok = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                (
                    (!inst_tgts.contains_key(bn)) &&
                    (
                        (!ptm.is_none()) &&
                        (
                            (xa_air_term_op(ptm).to_string() == "jump") &&
                            (
                                pairp(xa_air_term_args(ptm)) &&
                                (xa_air_v_op_arg1(head(xa_air_term_args(ptm))).to_string() == bn)
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        let hit = if al_truthy(&(pre_ok)) {
            xa_air_uiv_scan_ps(fn_, blks, b, al_wrap((b - 1)), 0, xa_list_len(xa_air_blk_params(blk)), valtbl)
        } else {
            None
        };
        if hit.is_none() {
            xa_air_uiv_scan_blks(fn_, blks, al_wrap((b + 1)), nb, valtbl, inst_tgts)
        } else {
            hit
        }
    }
}

/// Try unboxing each parameter `p..np-1` of header `hbid`.
// local
fn xa_air_uiv_scan_ps(fn_: Val, blks: Val, hbid: Val, pre_bid: Val, p: i64, np: i64, valtbl: Val) -> Val {
    if (p >= np) {
        None
    } else {
        let r = xa_air_uiv_try_param(fn_, blks, hbid, pre_bid, p, valtbl);
        if r.is_none() {
            xa_air_uiv_scan_ps(fn_, blks, hbid, pre_bid, al_wrap((p + 1)), np, valtbl)
        } else {
            r
        }
    }
}

/// Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length.
// local
fn xa_air_ipa_lr_lpres_insts(insts: Val, i: i64, n: i64, fname: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let keep = (if (!al_truthy(&(one))) { None } else { (if (((op == "l.copy") || (op == "h.refine")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { st.contains_key(xa_air_v_op_arg1(head(args))) } else { (if ((op == "call.rt") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            al_truthy(&(xa_air_ipa_lr_set_rt_p(xa_air_v_op_arg1(head(args)).to_string()))) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) { st.contains_key(xa_air_v_op_arg1(nth(1, args))) } else { (if (((op == "call") || (op == "call.u")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(args)).to_string() == fname) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) { st.contains_key(xa_air_v_op_arg1(nth(1, args))) } else { None }) }) }) });
        let st1 = (if al_truthy(&(keep)) { map_put(st, d0, true) } else { (if d0.is_none() { st } else { (if st.contains_key(d0) { map_del(st, d0) } else { st }) }) });
        xa_air_ipa_lr_lpres_insts(insts, al_wrap((i + 1)), n, fname, st1)
    }
}

// local
fn xa_air_ipa_lr_lpres_edge(ref_: Val, blks: Val, blkidx: Val, st: Val, bmap: Val) -> Val {
    if (!(pairp(ref_) && al_eq(head(ref_), sym("blk-ref")))) {
        bmap
    } else {
        let ti = blkidx.get(nth(1, ref_));
        let eargs = nth(2, ref_);
        if ti.is_none() {
            bmap
        } else {
            xa_air_ipa_lr_lpres_merge_bps(ti, xa_air_blk_params(al_vec_ref(blks, ti)), eargs, st, 0, bmap)
        }
    }
}

// local
fn xa_air_ipa_lr_lpres_merge_bps(ti: Val, bps: Val, eargs: Val, st: Val, j: i64, bmap: Val) -> Val {
    if bps.is_none() {
        bmap
    } else {
        let k = concat(ti.to_string(), ":", j.to_string());
        let ok = (
            pairp(eargs) &&
            (
                al_eq(xa_air_v_op_tag(head(eargs)), sym("var")) &&
                st.contains_key(xa_air_v_op_arg1(head(eargs)))
            )
        );
        let cur = bmap.get(k);
        let nv = (if al_eq(cur, sym("bad")) { sym("bad") } else { (if al_truthy(&(ok)) { sym("ok") } else { sym("bad") }) });
        xa_air_ipa_lr_lpres_merge_bps(ti, tail(bps), (if pairp(eargs) { tail(eargs) } else { None }), st, al_wrap((j + 1)), map_put(bmap, k, nv))
    }
}

// local
fn xa_air_ipa_lr_lpres_load_bps(ti: Val, bps: Val, j: i64, bmap: Val, st: Val) -> Val {
    if bps.is_none() {
        st
    } else {
        let pn = xa_air_v_param_name(head(bps));
        let v = bmap.get(concat(ti.to_string(), ":", j.to_string()));
        let st1 = (if al_eq(v, sym("ok")) { map_put(st, pn, true) } else { (if st.contains_key(pn) { map_del(st, pn) } else { st }) });
        xa_air_ipa_lr_lpres_load_bps(ti, tail(bps), al_wrap((j + 1)), bmap, st1)
    }
}

// local
fn xa_air_ipa_lr_lpres_pass(rpo: Val, idom: Val, blks: Val, blkidx: Val, fname: Val, p0nm: Val, bmap: Val, ex_m: Val, ok_p: Val, ret_seen: Val) -> Val {
    if (rpo.is_none() || (!al_truthy(&(ok_p)))) {
        vec![ok_p, bmap, ret_seen]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
            vec![None, bmap, None]
        } else {
            let dom_st = if (b == 0) {
                if al_eq(bmap.get("0:0"), sym("bad")) {
                    HashMap::new()
                } else {
                    map_put(HashMap::new(), p0nm, true)
                }
            } else {
                {
                    let d = idom.get(b);
                    if d.is_none() {
                        HashMap::new()
                    } else {
                        let s = ex_m.get(d);
                        if s.is_none() {
                            HashMap::new()
                        } else {
                            s
                        }
                    }
                }
            };
            let st0 = if (b == 0) {
                dom_st
            } else {
                xa_air_ipa_lr_lpres_load_bps(b, xa_air_blk_params(blk), 0, bmap, dom_st)
            };
            let insts = xa_air_blk_insts(blk);
            let st1 = xa_air_ipa_lr_lpres_insts(insts, 0, insts.len(), fname, st0);
            let ex1 = map_put(ex_m, b, st1);
            let term = xa_air_blk_term(blk);
            let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
            let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
            if ((top == "jump") && pairp(targs)) {
                xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, xa_air_ipa_lr_lpres_edge(head(targs), blks, blkidx, st1, bmap), ex1, true, ret_seen)
            } else if ((top == "br") && (xa_list_len(targs) >= 3)) {
                let bm1 = xa_air_ipa_lr_lpres_edge(nth(1, targs), blks, blkidx, st1, bmap);
                let bm2 = xa_air_ipa_lr_lpres_edge(nth(2, targs), blks, blkidx, st1, bm1);
                xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bm2, ex1, true, ret_seen)
            } else if (top == "ret") {
                let rok = (
                    pairp(targs) &&
                    (
                        tail(targs).is_none() &&
                        (
                            al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
                            st1.contains_key(xa_air_v_op_arg1(head(targs)))
                        )
                    )
                );
                xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, rok, true)
            } else if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(targs) &&
                pairp(tail(targs)) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                (xa_air_v_op_arg1(head(targs)).to_string() == fname) &&
                al_eq(xa_air_v_op_tag(nth(1, targs)), sym("var")) &&
                st1.contains_key(xa_air_v_op_arg1(nth(1, targs)))) {
                xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, ret_seen)
            } else if ((top == "trap") || (top == "unreachable")) {
                xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, ret_seen)
            } else {
                vec![None, bmap, None]
            }
        }
    }
}

// local
fn xa_air_ipa_lr_lpres_fp(rpo: Val, idom: Val, blks: Val, blkidx: Val, fname: Val, p0nm: Val, bmap: Val, rem: i64) -> Val {
    if (rem <= 0) {
        None
    } else {
        let r = xa_air_ipa_lr_lpres_pass(rpo, idom, blks, blkidx, fname, p0nm, bmap, HashMap::new(), true, None);
        if (!(al_truthy(&(nth(0, r))))) {
            None
        } else if (nth(1, r) == bmap) {
            nth(2, r)
        } else {
            xa_air_ipa_lr_lpres_fp(rpo, idom, blks, blkidx, fname, p0nm, nth(1, r), al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_ipa_lr_lpres(fns: Val, pris: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let blks = xa_air_fn_blocks(fn_);
        let pi = pris.get(nm);
        let b0 = (if (blks.len() > 0) { blks[0] } else { None });
        let ps = (if b0.is_none() { None } else { xa_air_blk_params(b0) });
        let p0 = (if pairp(ps) { head(ps) } else { None });
        let ok = if (!pi.is_none()) {
            if ((nth(3, pi)).len() == 0) {
                if (!p0.is_none()) {
                    if al_truthy(&(xa_air_dp_vec_kind_p(xa_air_v_param_facts(p0)))) {
                        xa_air_ipa_lr_lpres_fp(nth(0, pi), nth(1, pi), blks, xa_air_fn_blkidx(fn_), nm, xa_air_v_param_name(p0), HashMap::new(), 8)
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
        xa_air_ipa_lr_lpres(tail(fns), pris, (if al_truthy(&(ok)) { map_put(acc, nm, 0) } else { acc }))
    }
}

/// Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values.
pub fn xa_air_ipa_lr_stamp_insts(insts: Val, i: i64, n: i64, rlen: Val, rrng: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let fs0 = xa_air_inst_facts(ins);
        let is_dc = (
            pairp(dsts) &&
            (
                tail(dsts).is_none() &&
                (
                    ((op == "call") || (op == "call.u")) &&
                    (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                )
            )
        );
        let tgt = (if al_truthy(&(is_dc)) { xa_air_v_op_arg1(head(args)).to_string() } else { None });
        let lv = if (al_truthy(&(is_dc)) &&
                al_truthy(&(xa_air_dp_vec_kind_p(fs0))) &&
                xa_air_dp_len_is_fact(fs0).is_none()) {
            rlen.get(tgt)
        } else {
            None
        };
        let add_l = (pairp(lv) && al_eq(head(lv), sym("len")));
        let fs1 = (if al_truthy(&(add_l)) { cons(vec!["len-is", tail(lv)], fs0) } else { fs0 });
        let rv = if (al_truthy(&(is_dc)) && al_truthy(&(xa_air_v_has_fact_p(fs1, "fix")))) {
            rrng.get(tgt)
        } else {
            None
        };
        let rr = if pairp(rv) {
            {
                let rlo = (if head(rv).is_none() { -1152921504606846976 } else { head(rv) });
                let rhi = (if tail(rv).is_none() { 1152921504606846975 } else { tail(rv) });
                if ((rlo <= rhi) && ((rlo > -1152921504606846976) || (rhi < 1152921504606846975))) {
                    xa_air_ipa_lr_add_rng(fs1, rlo, rhi)
                } else {
                    cons(fs1, None)
                }
            }
        } else {
            cons(fs1, None)
        };
        let ichg = (if al_truthy(&(add_l)) { add_l } else { tail(rr) });
        let nins = if al_truthy(&(ichg)) {
            xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args,
                head(rr),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        let nacc = (if al_truthy(&(chg)) { cons(nins, acc) } else { (if al_truthy(&(ichg)) { cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        xa_air_ipa_lr_stamp_insts(insts, al_wrap((i + 1)), n, rlen, rrng, nacc, (if al_truthy(&(chg)) { chg } else { ichg }))
    }
}

/// Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`.
pub fn xa_air_ipa_lr_narrow_inter(ks: Val, m_old: Val, m_new: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        let k = head(ks);
        let ov = m_old.get(k);
        let nv = m_new.get(k);
        if (ov.is_none() || al_eq(ov, sym("bot"))) {
            xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, out)
        } else if (nv.is_none() || al_eq(nv, sym("bot"))) {
            xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, ov))
        } else if al_eq(nv, sym("top")) {
            xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, ov))
        } else if al_eq(ov, sym("top")) {
            xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, nv))
        } else if (pairp(ov) && pairp(nv)) {
            let lo = (if head(ov).is_none() { head(nv) } else { (if head(nv).is_none() { head(ov) } else { (if (head(nv) > head(ov)) { head(nv) } else { head(ov) }) }) });
            let hi = (if tail(ov).is_none() { tail(nv) } else { (if tail(nv).is_none() { tail(ov) } else { (if (tail(nv) < tail(ov)) { tail(nv) } else { tail(ov) }) }) });
            if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
                xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, cons(lo, hi)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
/// value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
/// (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
/// block the entry jumps to, so only the identity and proof rules can keep its box.
pub fn xa_air_sroa_st_bx_src_a() -> Val {
    let hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let rb = concat("      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n");
    let e1 = concat("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n", rb);
    let e2 = concat("      (jump k v0))\n    (block k ((v val");
    concat("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n", hd, "    (block entry ((x f64) (c b1))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n", e2, " ((kind f64))))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n", "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (ret b)))\n", "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (p val) (h.cons b v))\n      (ret p)))\n", "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (e b1) (h.eq b v))\n      (br e y n))\n", "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n", "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n", "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val) (w val ((kind f64))))\n", e2, "))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n")
}

/// Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
/// or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
/// value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
/// (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
pub fn xa_air_sroa_st_bx_src_b() -> Val {
    let hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let arms = concat("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n", "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n");
    let chain = concat("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n", "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n", "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n");
    concat("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n", hd, arms, "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n", "      (ret o)))\n", "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n", hd, arms, "    (block j ((p val))\n      (ret p)))\n", "  (func bx_alias ((x f64)) -> (f64)\n", hd, "    (block entry ((x f64))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n", "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n", "  (func bx_chain ((x f64)) -> (f64)\n", hd, chain, "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n", "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n", "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n", "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((p val) (w val ((kind f64))) (c b1))\n", "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n", "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n", chain)
}

/// Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`.
pub fn xa_air_sroa_st_bx_chain(i: Val, n: Val, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        xa_air_sroa_st_bx_chain(al_wrap((i + 1)), n, concat(acc, "      (= (u", i.to_string(), " f64) (h.f64.unbox b", (al_wrap((i - 1))).to_string(), "))\n      (= (b", i.to_string(), " val) (h.f64.box u", i.to_string(), ") (facts (kind f64)))\n"))
    }
}

/// Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
/// deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
/// unique).
pub fn xa_air_sroa_st_bx_src_c() -> Val {
    let hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n", xa_air_sroa_st_bx_chain(1, 65, ""), "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n", "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n", "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n")
}

/// Instruction `op` of function `fname` reads variable `vn` in some operand.
pub fn xa_air_sroa_st_reads_p(m: Val, fname: Val, op: Val, vn: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if (!fn_.is_none()) {
        xa_air_sroa_st_reads_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), op, vn)
    } else {
        None
    }
}

/// Block walk of `xa-air-sroa-st-reads-p`.
pub fn xa_air_sroa_st_reads_blks(blocks: Val, b: Val, nb: Val, op: Val, vn: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_sroa_st_reads_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, op, vn))) {
        true
    } else {
        xa_air_sroa_st_reads_blks(blocks, al_wrap((b + 1)), nb, op, vn)
    }
}

/// Instruction walk of `xa-air-sroa-st-reads-p`.
pub fn xa_air_sroa_st_reads_insts(insts: Val, i: Val, op: Val, vn: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if (((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == op) &&
        al_truthy(&(xa_air_v_in_list_p(vec![sym("var"), vn], xa_air_inst_args(al_vec_ref(insts, i)))))) {
        true
    } else {
        xa_air_sroa_st_reads_insts(insts, al_wrap((i + 1)), op, vn)
    }
}

/// Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
/// xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
/// and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
// local
fn xa_air_sroa_st_bx_src_d() -> Val {
    let hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n", "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n", "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n", "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n", "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n", "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n", "    (block done ((r val))\n      (ret r)))\n")
}

/// Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
/// tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
/// only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
// local
fn xa_air_sroa_st_bx_src_e() -> Val {
    let hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let ex = "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n";
    concat("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n", "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n", "    (block exit ((z val))\n      (ret z)))\n")
}

/// Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names.
pub fn xa_air_sroa_bx_selftest() -> Val {
    let pr = xa_air_parse_str(concat("(air-module st_bx\n", xa_air_sroa_st_bx_src_a(), xa_air_sroa_st_bx_src_b(), xa_air_sroa_st_bx_src_c(), xa_air_sroa_st_bx_src_d(), xa_air_sroa_st_bx_src_e(), ")\n"));
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("bx-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let m = xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_sroa_st_map(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        );
        let v0 = xa_air_verify_mod(m0);
        let v1 = xa_air_verify_mod(m);
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v0).is_none()), "bx-fixture-verify"),
                xa_air_opt_licm_st_check((!head(v1).is_none()), "bx-out-verify"),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "bx_fwd", "h.f64.box") == 0) &&
                        (xa_air_sroa_st_n(m, "bx_fwd", "h.f64.unbox") == 0)
                    ),
                    "bx-unbox-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_rebox", "h.f64.box") == 0) {
                        if (xa_air_sroa_st_n(m, "bx_rebox", "h.f64.unbox") == 0) {
                            xa_air_sroa_st_reads_p(m, "bx_rebox", "call.rt", "v")
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    "bx-rebox-replaced"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "bx_ret", "h.f64.box") == 1), "bx-returned-kept"),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "bx_cons", "h.f64.box") == 1), "bx-consed-kept"),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_eq", "h.f64.box") == 1) {
                        xa_air_sroa_st_reads_p(m, "bx_eq", "h.eq", "b")
                    } else {
                        None
                    },
                    "bx-identity-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "bx_unproven", "h.f64.box") == 1) &&
                        (xa_air_sroa_st_n(m, "bx_unproven", "h.f64.unbox") == 1)
                    ),
                    "bx-unproven-kept"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "bx_join", "h.f64.box") == 0), "bx-join-replaced"),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_join_ret", "h.f64.box") == 2),
                    "bx-join-escape-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_alias", "h.f64.unbox") == 0),
                    "bx-alias-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "bx_chain", "h.f64.box") == 0) &&
                        (xa_air_sroa_st_n(m, "bx_chain", "h.f64.unbox") == 0)
                    ),
                    "bx-chain-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "bx_retarget", "h.f64.box") == 0) &&
                        (
                            (xa_air_sroa_st_n(m, "bx_retarget", "h.f64.unbox") == 2) &&
                            (!(al_truthy(&(xa_air_sroa_st_reads_p(m, "bx_retarget", "h.f64.unbox", "b")))))
                        )
                    ),
                    "bx-unbox-retargeted"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_loaded", "h.f64.box") == 1) {
                        if al_truthy(&(xa_air_sroa_st_reads_p(m, "bx_loaded", "h.f64.unbox", "b"))) {
                            xa_air_sroa_st_reads_p(m, "bx_loaded", "call.rt", "b")
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    "bx-loaded-rebox-kept"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_deep", "h.f64.box") == 0) {
                        xa_air_sroa_st_reads_p(m, "bx_deep", "call.rt", "b0")
                    } else {
                        None
                    },
                    "bx-deep-chain-resolved"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_unique", "h.f64.box") == 2),
                    "bx-unique-param-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "bx_noattr"), xa_air_opt_licm_st_find_fn(m0, "bx_noattr")),
                    "bx-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "bx_dead_efp", "h.f64.box") == 1), "bx-dead-efp-kept"),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_dead_cyc_efp", "h.f64.box") == 1),
                    "bx-dead-cyc-efp-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_refine_win", "h.f64.box") == 1),
                    "bx-refine-win-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_param_win", "h.f64.box") == 1),
                    "bx-param-win-kept"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_efp_fset", "h.f64.box") == 0) {
                        xa_air_sroa_st_reads_p(m, "bx_efp_fset", "call.rt", "p")
                    } else {
                        None
                    },
                    "bx-efp-fset-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_f1_alias_kind", "h.f64.box") == 1),
                    "bx-f1-alias-kind-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_f2_pair_tag5", "h.f64.box") == 1),
                    "bx-f2-pair-tag5-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_f3_nofacts_tag2", "h.f64.box") == 1),
                    "bx-f3-nofacts-tag2-kept"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "bx_f4_trans", "h.f64.box") == 1) {
                        xa_air_sroa_st_reads_p(m, "bx_f4_trans", "l.load", "w")
                    } else {
                        None
                    },
                    "bx-f4-trans-inner-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "bx_f6_lane_alias", "h.f64.box") == 0),
                    "bx-f6-lane-alias-forwarded"
                )
            ],
            None
        )
    }
}

/// Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling.
// local
fn xa_air_opt_st_scan_iv_src() -> Val {
    concat("(air-module st_scan_iv (attrs privileged)\n", "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n", "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n", "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n", "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n", "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n", "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n", "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n", "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n", "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n", "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n", "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n", "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n", "    (block miss () (ret (i -3)))\n", "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n", "    (block ok ((v2 i64)) (ret v2)))\n", "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n", "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n", "    (block ret0 () (ret (i 0)))\n", "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n", "    (block t2 () (ret (i 1)))\n", "    (block f2 () (ret (i 2))))\n", "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n", "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n", "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n", "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n", "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n", "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n", "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2))))\n", "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n", "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n", "    (block b1 () (br c2 t1 f1))\n", "    (block b2 () (ret (i 0)))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2)))))\n")
}

/// Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX.
// local
fn xa_air_opt_st_srng_binop_checks() -> Val {
    let p62 = 4611686018427387904;
    let n62 = -4611686018427387904;
    let imax = 9223372036854775807;
    let imin = -9223372036854775808;
    vec![
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(None, cons(0, p62), cons(0, (p62 - 1))) == cons(0, imax)),
            "srng-add-2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(None, cons(0, p62), cons(0, p62))).is_none(),
            "srng-add-2p62-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(None, cons(n62, 0), cons(n62, 0)) == cons(imin, 0)),
            "srng-add-n2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(None, cons(imin, 0), cons(-1, 0))).is_none(),
            "srng-add-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(true, cons(-1, -1), cons(imin, imin)) == cons(imax, imax)),
            "srng-sub-imin-ok"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(true, cons(0, 0), cons(imin, imin))).is_none(),
            "srng-sub-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(true, cons(-2, 0), cons(0, imax))).is_none(),
            "srng-sub-imax-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(None, cons(10, 5), cons(0, 1))).is_none(),
            "srng-inv-lo-hi-reject"
        )
    ]
}

/// Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling.
pub fn xa_air_opt_st_scan_iv_selftest() -> Val {
    let pr = xa_air_parse_str(xa_air_opt_st_scan_iv_src());
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("scan-iv-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let v0 = xa_air_verify_mod_opts(m0, true);
        let lo = xa_air_opt_l_mod(m0);
        let m = (if al_truthy(&(xa_air_err_p(lo))) { None } else { tail(lo) });
        let v1 = (if m.is_none() { vec![None, None] } else { xa_air_verify_mod_opts(m, true) });
        let f_cse = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_i2p_cse") });
        let f_sp = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_i2p_sp") });
        let f_bce = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_iv_bce") });
        let f_neg = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_iv_neg_keep") });
        let f_ctz = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_ctz_nn") });
        let f_gjt = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_gvn_le_jt") });
        let f_u4 = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_scan_u4") });
        let f_vol = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_scan_vol_keep") });
        let f_irr = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_irred_keep") });
        let f_same = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_same_tgt_keep") });
        let f_attr = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "si_gvn_attr_keep") });
        xa_air_opt_licm_st_fails(
            append(
                vec![
                    xa_air_opt_licm_st_check((!head(v0).is_none()), "scan-iv-in-verify"),
                    xa_air_opt_licm_st_check((!head(v1).is_none()), "scan-iv-out-verify"),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_cse)) { (xa_air_opt_st_count_op(f_cse, "l.i64.to.ptr") == 1) } else { None }),
                        "scan-iv-i2p-cse"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_sp)) { (xa_air_opt_st_count_op(f_sp, "l.i64.to.ptr") == 2) } else { None }),
                        "scan-iv-i2p-sp-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_bce)) { (xa_air_opt_st_count_op(f_bce, "l.ugt") == 0) } else { None }),
                        "scan-iv-bce-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_neg)) { (xa_air_opt_st_count_op(f_neg, "l.ugt") == 1) } else { None }),
                        "scan-iv-neg-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_ctz)) { (xa_air_opt_st_count_op(f_ctz, "l.lt") == 0) } else { None }),
                        "scan-iv-ctz-nn-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_gjt)) { (xa_air_opt_st_count_op(f_gjt, "l.le") == 1) } else { None }),
                        "scan-iv-gvn-le-jt"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_u4)) { (xa_air_opt_st_count_op(f_u4, "l.load") == 10) } else { None }),
                        "scan-iv-unroll4"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_vol)) { (xa_air_opt_st_count_op(f_vol, "l.load") == 1) } else { None }),
                        "scan-iv-vol-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_irr)) { (xa_air_opt_st_count_op(f_irr, "l.ugt") == 1) } else { None }),
                        "scan-iv-irred-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_same)) { (xa_air_opt_st_count_op(f_same, "l.lt") == 1) } else { None }),
                        "scan-iv-same-tgt-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (if al_truthy(&(f_attr)) { (xa_air_opt_st_count_op(f_attr, "l.le") == 2) } else { None }),
                        "scan-iv-gvn-attr-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            vec![
                                vec![0, "fn"],
                                vec![5, "e", 10],
                                vec![4, 0, 1],
                                vec![21],
                                vec![4, 0, 99],
                                vec![21],
                                vec![0, 10],
                                vec![4, 0, 2],
                                vec![21]
                            ],
                            None
                        ) == vec![vec![0, "fn"], vec![5, "e", 10], vec![4, 0, 1], vec![21], vec![0, 10], vec![4, 0, 2], vec![21]]),
                        "x64-ddb-unlabeled-bs"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            vec![
                                vec![0, "fn"],
                                vec![5, "e", 100000],
                                vec![0, 1],
                                vec![4, 0, 1],
                                vec![21],
                                vec![4, 0, 99],
                                vec![21],
                                vec![0, 100000],
                                vec![4, 0, 2],
                                vec![21]
                            ],
                            None
                        ) == vec![
                            vec![0, "fn"],
                            vec![5, "e", 100000],
                            vec![0, 1],
                            vec![4, 0, 1],
                            vec![21],
                            vec![0, 100000],
                            vec![4, 0, 2],
                            vec![21]
                        ]),
                        "x64-ddb-unlabeled-map"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            vec![vec![0, "fn"], vec![4, 0, 1], vec![21], vec![0, 70000], vec![4, 0, 7], vec![21]],
                            map_put(HashMap::new(), 70000, true)
                        ) == vec![vec![0, "fn"], vec![4, 0, 1], vec![21], vec![0, 70000], vec![4, 0, 7], vec![21]]),
                        "x64-ddb-ref0-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        {
                            let p = xa_air_parse_str(concat("(air-module o2fold ", "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) ", "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) ", "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) ", "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) ", "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) ", "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))"));
                            let hm = (if head(p).is_none() { None } else { tail(p) });
                            let fs = if hm.is_none() {
                                None
                            } else {
                                xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), HashMap::new())
                            };
                            let fc = (if fs.is_none() { None } else { xa_air_opt_st_find_fn_loop(fs, "c") });
                            let vr = (if fs.is_none() { None } else { xa_air_verify_mod(xa_air_mk_mod("o2fold", None, fs, None)) });
                            if (!fc.is_none()) {
                                if (!vr.is_none()) {
                                    if al_truthy(&(head(vr))) {
                                        ((xa_air_opt_st_count_callee(fc, "m") == 0) && (xa_air_opt_st_count_callee(fc, "l") == 0))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        },
                        "o2-interpass-fold-3hop-verified"
                    ),
                    xa_air_opt_st_hcheck_bp_check()
                ],
                xa_air_opt_st_srng_binop_checks()
            ),
            append(
                xa_air_opt_su_selftest(),
                append(xa_air_opt_kd_selftest(), append(xa_air_opt_kd_rem_selftest(), xa_air_opt_r496_selftest()))
            )
        )
    }
}

/// Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`.
// local
fn xa_air_opt_st_hcheck_bp_check() -> Val {
    xa_air_opt_licm_st_check(
        {
            let p = xa_air_parse_str(concat("(air-module o2hchk ", "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) ", "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) ", "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) ", "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) ", "(block bad () (trap (sym type))) ", "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) ", "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) ", "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) ", "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) ", "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))"));
            let hm = (if head(p).is_none() { None } else { tail(p) });
            let fs = if hm.is_none() {
                None
            } else {
                xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), HashMap::new())
            };
            let fl = (if fs.is_none() { None } else { xa_air_opt_st_find_fn_loop(fs, "lp") });
            let bid = (if fl.is_none() { None } else { xa_air_fn_blkidx(fl).get("body_0") });
            let b0 = (if numberp(bid) { al_vec_ref(xa_air_fn_blocks(fl), bid) } else { None });
            let vr = (if fs.is_none() { None } else { xa_air_verify_mod(xa_air_mk_mod("o2hchk", None, fs, None)) });
            if (!b0.is_none()) {
                if (!vr.is_none()) {
                    if al_truthy(&(head(vr))) {
                        ((xa_air_opt_st_count_callee(fl, "h") == 0) && (xa_list_len(xa_air_blk_params(b0)) == 3))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        },
        "o2-hcheck-hrefine-kind-bp-kept"
    )
}

/// W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
/// its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
/// substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
/// address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
/// peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
pub fn xa_air_wproof_selftest() -> Val {
    let site = "      (tailcall (sym __air_u_f) a b d))";
    let w1 = vec![vec![0, "w12", cons(1, vec![cons(1, 1)])]];
    let w2 = vec![vec![0, "w12", cons(2, vec![cons(1, 1)])]];
    let tw = vec![cons(0, cons(1, vec![cons(1, 1)]))];
    let f_ok = xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", site));
    let f3 = xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site));
    let w3 = vec![vec![0, "w3", cons(1, vec![cons(1, 1)])]];
    let cs = vec![
        cons("pos", xa_air_wproof_st_case_p(f_ok, w1, None, true, None)),
        cons(
            "other-value",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "polarity",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "bad ok", "", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons("constant", xa_air_wproof_st_case_p(f_ok, w2, None, None, "f")),
        cons(
            "substitution",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "kill",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "      (= (k val) (call (sym g) a))\n", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "no-clause",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_strip(xa_air_wproof_st_attach(f_ok, w1)),
                None,
                true,
                None,
                "f"
            )
        ),
        cons(
            "user-name",
            {
                let l = xa_air_wproof_l_check(f_ok);
                (
                    (xa_air_wproof_st_callee(l, "ok") == "__air_u_f") &&
                    (xa_air_wproof_verify_mod(vec![f_ok], None)).is_none()
                )
            }
        ),
        cons("w3-twin", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w3, None, true, None)),
        cons("w3-checked", xa_air_wproof_st_case_p(f3, w3, None, None, "f")),
        cons("w3-constant", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w2, None, None, "f")),
        cons(
            "w3-peer",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_twin(f3, vec![cons(0, cons(1, vec![cons(2, 1)]))]),
                w3,
                None,
                None,
                "f"
            )
        ),
        cons(
            "partners",
            (
                (xa_air_wproof_partner("__air_u_f") == "f") &&
                (xa_air_wproof_partner("__air_lamu_f_f64") == "__air_lam_f_f64")
            )
        ),
        cons(
            "u2",
            pairp(
                xa_air_wproof_verify_mod(
                    vec![
                        xa_air_wproof_st_fn(
                            xa_air_wproof_st_src(
                                "s",
                                "ok bad",
                                "      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
                                "      (ret k))"
                            )
                        ),
                        xa_air_wproof_st_callee_twin()
                    ],
                    None
                )
            )
        ),
        cons(
            "cert-parse",
            (head(xa_air_parse_str(
                xa_air_wproof_st_src(
                    "s",
                    "ok bad",
                    "      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
                    "      (ret k))"
                )
            ))).is_none()
        ),
        cons("bounds", xa_air_wproof_st_bounds_p()),
        cons("peer-drop", xa_air_wproof_st_peer_drop_p()),
        cons("ipa-partner", xa_air_wproof_ipa_st_p())
    ];
    xa_air_wproof_st_fails(cs, None)
}

/// Labels of the failing `(label . ok)` cases of `cs`.
pub fn xa_air_wproof_st_fails(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if al_truthy(&(tail(head(cs)))) {
        xa_air_wproof_st_fails(tail(cs), acc)
    } else {
        xa_air_wproof_st_fails(tail(cs), cons(head(head(cs)), acc))
    }
}

