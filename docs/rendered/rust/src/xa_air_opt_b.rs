// [Alien pure view (rust) | 202 fns, 0 structs | 0 effectful]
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

/// Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false.
pub fn xa_air_opt_h_facts_disjoint_p(flist: Val, kind: Val) -> Val {
    if flist.is_none() {
        None
    } else if al_truthy(&(xa_air_opt_h_fact_disjoint_p(head(flist), kind))) {
        true
    } else {
        xa_air_opt_h_facts_disjoint_p(tail(flist), kind)
    }
}

/// Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true.
pub fn xa_air_opt_h_facts_is_nil_p(flist: Val) -> Val {
    (xa_air_opt_h_facts_known_tag(flist) == 7)
}

/// Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false.
pub fn xa_air_opt_h_facts_non_nil_p(flist: Val) -> Val {
    al_or(
        xa_air_opt_list_has_eq_p(flist, "non-nil"),
        || {
            let tg = xa_air_opt_h_facts_known_tag(flist);
            ((tg >= 0) && (!(tg == 7)))
        }
    )
}

/// Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
/// `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
/// dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
pub fn xa_air_opt_h_note_cond_src(cond_m: Val, opstr: Val, d0: Val, args: Val) -> Val {
    if (!(stringp(d0) && pairp(args))) {
        cond_m
    } else {
        let n = opstr.len();
        if ((n == 4) &&
            (opstr == "h.eq") &&
            pairp(tail(args)) &&
            (al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) ||
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))) {
            map_put(cond_m, d0, vec![sym("eq"), nth(0, args), nth(1, args)])
        } else if ((n == 10) && (opstr == "l.val.bits") && tail(args).is_none()) {
            map_put(cond_m, d0, vec![sym("bits"), head(args)])
        } else if ((n == 5) && (opstr == "l.and")) {
            let vk = xa_air_opt_l_kgf_var_imm(args);
            let src = (if (pairp(vk) && (tail(vk) == 7)) { cond_m.get(head(vk)) } else { None });
            if (pairp(src) && al_eq(head(src), sym("bits"))) {
                map_put(cond_m, d0, vec![sym("lowtag"), nth(1, src)])
            } else {
                cond_m
            }
        } else {
            cond_m
        }
    }
}

/// `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil.
pub fn xa_air_opt_h_lowtag_test(cond_m: Val, args: Val) -> Val {
    let vk = xa_air_opt_l_kgf_var_imm(args);
    let src = (if pairp(vk) { cond_m.get(head(vk)) } else { None });
    if (pairp(src) && al_eq(head(src), sym("lowtag"))) {
        cons(nth(1, src), tail(vk))
    } else {
        None
    }
}

/// Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
/// paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
pub fn xa_air_opt_h_facts_inst_class(opstr: Val, dsts: Val, args: Val, cond_m: Val) -> Val {
    if (!(pairp(dsts) && pairp(args))) {
        None
    } else if ((opstr == "h.check") && pairp(tail(args))) {
        sym("check")
    } else if ((opstr == "h.is") && pairp(tail(args))) {
        sym("is")
    } else if (opstr == "h.null?") {
        sym("null")
    } else if (((opstr == "l.eq") || (opstr == "l.ne")) && pairp(xa_air_opt_h_lowtag_test(cond_m, args))) {
        sym("lowtag")
    } else {
        None
    }
}

/// `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
/// raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
pub fn xa_air_opt_h_facts_test_spec(class: Val, opstr: Val, args: Val, cond_m: Val) -> Val {
    if al_eq(class, sym("is")) {
        cons(nth(1, args), xa_air_v_op_arg1(nth(0, args)))
    } else if al_eq(class, sym("lowtag")) {
        let lt = xa_air_opt_h_lowtag_test(cond_m, args);
        cons(head(lt), cons(tail(lt), (opstr == "l.eq")))
    } else {
        cons(nth(0, args), None)
    }
}

/// Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
/// either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
pub fn xa_air_opt_h_facts_test_truth(class: Val, xf: Val, kind: Val) -> Val {
    if al_eq(class, sym("is")) {
        if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xf, kind))) {
            true
        } else if al_truthy(&(xa_air_opt_h_facts_disjoint_p(xf, kind))) {
            None
        } else {
            sym("unknown")
        }
    } else if al_eq(class, sym("lowtag")) {
        let tg = xa_air_opt_h_facts_known_tag(xf);
        if (tg < 0) {
            sym("unknown")
        } else if al_truthy(&(tail(kind))) {
            (tg == head(kind))
        } else {
            (!(tg == head(kind)))
        }
    } else if al_truthy(&(xa_air_opt_h_facts_is_nil_p(xf))) {
        true
    } else if al_truthy(&(xa_air_opt_h_facts_non_nil_p(xf))) {
        None
    } else {
        sym("unknown")
    }
}

/// Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
/// unfolded raw low-tag test records nothing.
pub fn xa_air_opt_h_facts_test_source(class: Val, cond_m: Val, d0: Val, x_op: Val, kind: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(x_op), sym("var")))) {
        cond_m
    } else if al_eq(class, sym("is")) {
        map_put(cond_m, d0, vec![sym("is"), kind, xa_air_v_op_arg1(x_op)])
    } else if al_eq(class, sym("null")) {
        map_put(cond_m, d0, vec![sym("null"), xa_air_v_op_arg1(x_op)])
    } else {
        cond_m
    }
}

/// Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m)
pub fn xa_air_opt_dce_rpo_loop_u(blocks: Val, rev_rpo: Val, uses_m: Val, rem_iters: Val, any_changed: Val) -> Val {
    if (rem_iters <= 0) {
        cons(blocks, any_changed)
    } else {
        let nb = blocks.len();
        let res = xa_air_opt_dce_rev_rpo_blks(rev_rpo, blocks, uses_m, HashMap::new(), None);
        let blks_m = nth(0, res);
        let uses1 = nth(1, res);
        let chg = nth(2, res);
        if chg.is_none() {
            cons(blocks, any_changed)
        } else {
            let nblocks = xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None);
            if ((nb <= 1) || (rem_iters <= 1)) {
                cons(nblocks, true)
            } else {
                xa_air_opt_dce_rpo_loop_u(nblocks, rev_rpo, uses1, al_wrap((rem_iters - 1)), true)
            }
        }
    }
}

/// Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop.
pub fn xa_air_opt_dce_rpo_loop(blocks: Val, rev_rpo: Val, rem_iters: Val, any_changed: Val) -> Val {
    if (rem_iters <= 0) {
        cons(blocks, any_changed)
    } else {
        let uses_m = xa_air_opt_count_uses_blks(blocks, 0, blocks.len(), HashMap::new());
        xa_air_opt_dce_rpo_loop_u(blocks, rev_rpo, uses_m, rem_iters, any_changed)
    }
}

/// Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
/// reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
pub fn xa_air_opt_dce_with_rpo(blocks: Val, blkidx: Val, rpo_opt: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 0) {
        cons(blocks, None)
    } else {
        let rpo = (if (nb == 1) { vec![0] } else { (if (!rpo_opt.is_none()) { rpo_opt } else { head(xa_air_opt_blks_rpo(blocks, blkidx)) }) });
        let rev_rpo = (if (nb == 1) { rpo } else { reverse(rpo) });
        if ((xa_list_len(rpo) == nb) &&
            (!(al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))))) &&
            (!(al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))))) {
            xa_air_opt_dce_live_blks(rev_rpo, blocks)
        } else {
            let dr = xa_air_opt_dce_rpo_loop(blocks, rev_rpo, 1, None);
            if tail(dr).is_none() {
                cons(blocks, None)
            } else {
                cons(head(dr), true)
            }
        }
    }
}

/// Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep.
// local
// !unique: live: !map, -> !map
fn xa_air_opt_dce_live_ops(wl: Val, live: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if wl.is_none() {
        live
    } else {
        let op = head(wl);
        let rem = tail(wl);
        if (!pairp(op)) {
            xa_air_opt_dce_live_ops(rem, live)
        } else {
            let tag = head(op);
            if al_eq(tag, sym("var")) {
                xa_air_opt_dce_live_ops(rem, map_put(live, head(tail(op)), 1))
            } else if al_eq(tag, sym("blk-ref")) {
                let args = nth(2, op);
                xa_air_opt_dce_live_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), live)
            } else if al_eq(tag, sym("sw-arm")) {
                let bref = nth(2, op);
                if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                    let args = nth(2, bref);
                    xa_air_opt_dce_live_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), live)
                } else {
                    xa_air_opt_dce_live_ops(rem, live)
                }
            } else {
                xa_air_opt_dce_live_ops(rem, live)
            }
        }
    }
}

/// Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
/// In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
// local
// !unique: live: !map
fn xa_air_opt_dce_live_sweep(blocks: Val, todo: Val, live: HashMap<Val, Val>, edits: Val, b: Val, insts: Val, i: Val, acc: Val, changed: Val, dst_tail: Val) -> Val {
    if (i >= 0) {
        let ins = al_vec_ref(insts, i);
        let first = al_eq(dst_tail, sym("start"));
        let dsts = (if al_truthy(&(first)) { xa_air_inst_dsts(ins) } else { dst_tail });
        let unused = (pairp(dsts) && (!live.contains_key(head(head(dsts)))));
        if (al_truthy(&(unused)) && pairp(tail(dsts))) {
            xa_air_opt_dce_live_sweep(blocks, todo, live, edits, b, insts, i, acc, changed, tail(dsts))
        } else if (al_truthy(&(unused)) && al_truthy(&(xa_air_opt_dce_dead_effects_p(ins, first)))) {
            xa_air_opt_dce_live_sweep(blocks, todo, live, edits, b, insts, al_wrap((i - 1)), if al_truthy(&(changed)) {
                acc
            } else {
                xa_air_opt_dce_copy_suffix(insts, al_wrap((i + 1)), al_wrap((insts.len() - 1)), None)
            }, true, sym("start"))
        } else {
            xa_air_opt_dce_live_sweep(blocks, todo, xa_air_opt_dce_live_ops(xa_air_inst_args(ins), live), edits, b, insts, al_wrap((i - 1)), (if al_truthy(&(changed)) { cons(ins, acc) } else { None }), changed, sym("start"))
        }
    } else {
        let next_edits = if al_truthy(&(changed)) {
            {
                let blk = al_vec_ref(blocks, b);
                map_put(edits, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(acc),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
            }
        } else {
            edits
        };
        if todo.is_none() {
            if (next_edits.len() == 0) {
                cons(blocks, None)
            } else {
                cons(xa_air_opt_h_merge_blks(blocks, 0, blocks.len(), next_edits, None), true)
            }
        } else {
            let next_b = head(todo);
            let blk = al_vec_ref(blocks, next_b);
            let next_insts = xa_air_blk_insts(blk);
            let term = xa_air_blk_term(blk);
            xa_air_opt_dce_live_sweep(blocks, tail(todo), (if term.is_none() { live } else { xa_air_opt_dce_live_ops(xa_air_term_args(term), live) }), next_edits, next_b, next_insts, al_wrap((next_insts.len() - 1)), None, None, sym("start"))
        }
    }
}

/// Start the reverse SSA sweep with no open block and a private mark set.
// local
fn xa_air_opt_dce_live_blks(rev_rpo: Val, blocks: Val) -> Val {
    xa_air_opt_dce_live_sweep(blocks, rev_rpo, HashMap::new(), HashMap::new(), -1, None, -1, None, None, sym("start"))
}

/// DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available.
pub fn xa_air_opt_dce_after_prune(pr: Val, exceptional: Val) -> Val {
    let blocks = nth(0, pr);
    let nb = blocks.len();
    let rpo = nth(3, pr);
    if ((!al_truthy(&(exceptional))) && (nb == 1)) {
        xa_air_opt_dce_live_blks(vec![0], blocks)
    } else if ((!al_truthy(&(exceptional))) && pairp(rpo) && (xa_list_len(rpo) == nb)) {
        xa_air_opt_dce_live_blks(reverse(rpo), blocks)
    } else {
        xa_air_opt_dce_with_rpo(blocks, nth(1, pr), rpo)
    }
}

/// Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`.
pub fn xa_air_opt_dce_core(blocks: Val, blkidx: Val) -> Val {
    xa_air_opt_dce_with_rpo(blocks, blkidx, None)
}

/// Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified.
pub fn xa_air_opt_dce_fn(fn_: Val) -> Val {
    let dr = xa_air_opt_dce_core(xa_air_fn_blocks(fn_), xa_air_fn_blkidx(fn_));
    if tail(dr).is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, head(dr))
    }
}

/// Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil.
pub fn xa_air_opt_l_fmm_pred(args: Val) -> Val {
    let p = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        xa_air_v_op_arg1(head(args)).to_string()
    } else {
        ""
    };
    if ((p == "olt") || (p == "lt") || (p == "<")) {
        "olt"
    } else if ((p == "ogt") || (p == "gt") || (p == ">")) {
        "ogt"
    } else {
        None
    }
}

/// The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil.
pub fn xa_air_opt_l_fmm_def(insts: Val, i: i64, c: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && (head(head(ds)).to_string() == c.to_string())) {
            if (xa_air_inst_op(ins).to_string() == "l.fcmp") {
                ins
            } else {
                None
            }
        } else {
            xa_air_opt_l_fmm_def(insts, al_wrap((i - 1)), c)
        }
    }
}

/// Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1.
pub fn xa_air_opt_l_fmm_diff(xs: Val, ys: Val, i: i64, k: i64) -> i64 {
    if (xs.is_none() && ys.is_none()) {
        k
    } else if (xs.is_none() || ys.is_none()) {
        -1
    } else if (head(xs) == head(ys)) {
        xa_air_opt_l_fmm_diff(tail(xs), tail(ys), al_wrap((i + 1)), k)
    } else if (k >= 0) {
        -1
    } else {
        xa_air_opt_l_fmm_diff(tail(xs), tail(ys), al_wrap((i + 1)), i)
    }
}

/// `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil.
pub fn xa_air_opt_l_fmm_sel(pred: Val, x: Val, y: Val, tv: Val, fv: Val) -> Val {
    if ((tv == x) && (fv == y)) {
        vec![(if (pred == "olt") { "l.fmin" } else { "l.fmax" }), x, y]
    } else if ((tv == y) && (fv == x)) {
        vec![(if (pred == "olt") { "l.fmax" } else { "l.fmin" }), y, x]
    } else {
        None
    }
}

/// Copy of operand list `xs` with position `k` replaced by `op`.
pub fn xa_air_opt_l_fmm_put(xs: Val, k: i64, op: Val, i: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_fmm_put(tail(xs), k, op, al_wrap((i + 1)), cons((if (i == k) { op } else { head(xs) }), acc))
    }
}

/// `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
/// position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
pub fn xa_air_opt_l_fmm_path(xs: Val, ys: Val) -> Val {
    let k1 = xa_air_opt_l_fmm_diff(xs, ys, 0, -1);
    if (k1 < 0) {
        None
    } else {
        let a = nth(k1, xs);
        let b = nth(k1, ys);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(b), sym("blk-ref")) &&
            (xa_air_v_op_arg1(a) == xa_air_v_op_arg1(b))) {
            let k2 = xa_air_opt_l_fmm_diff(xa_air_v_op_arg2(a), xa_air_v_op_arg2(b), 0, -1);
            if (k2 < 0) {
                None
            } else {
                vec![xs, k1, k2]
            }
        } else {
            vec![xs, k1, -1]
        }
    }
}

/// The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`.
pub fn xa_air_opt_l_fmm_at(xs: Val, p: Val) -> Val {
    if (nth(2, p) < 0) {
        nth(nth(1, p), xs)
    } else {
        nth(nth(2, p), xa_air_v_op_arg2(nth(nth(1, p), xs)))
    }
}

/// Operand list `xs` with the operand at path `p` replaced by `op`.
pub fn xa_air_opt_l_fmm_set(xs: Val, p: Val, op: Val) -> Val {
    let k1 = nth(1, p);
    let k2 = nth(2, p);
    if (k2 < 0) {
        xa_air_opt_l_fmm_put(xs, k1, op, 0, None)
    } else {
        let r = nth(k1, xs);
        xa_air_opt_l_fmm_put(xs, k1, vec![
            sym("blk-ref"),
            xa_air_v_op_arg1(r),
            xa_air_opt_l_fmm_put(xa_air_v_op_arg2(r), k2, op, 0, None)
        ], 0, None)
    }
}

/// The empty, parameterless and attribute-free block the argument-free target `r` names, or nil.
pub fn xa_air_opt_l_fmm_arm(r: Val, blocks: Val, blkidx: Val) -> Val {
    let bi = (if xa_air_v_op_arg2(r).is_none() { blkidx.get(xa_air_v_op_arg1(r)) } else { None });
    if bi.is_none() {
        None
    } else {
        let b = al_vec_ref(blocks, bi);
        if (xa_air_blk_params(b).is_none() &&
            (xa_air_blk_insts(b).len() == 0) &&
            xa_air_blk_attrs(b).is_none() &&
            (!xa_air_blk_term(b).is_none())) {
            b
        } else {
            None
        }
    }
}

/// `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
/// comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
pub fn xa_air_opt_l_fmm_shape(r1: Val, r2: Val, term: Val, blocks: Val, blkidx: Val) -> Val {
    if (xa_air_v_op_arg1(r1) == xa_air_v_op_arg1(r2)) {
        let p = xa_air_opt_l_fmm_path(vec![r1], vec![r2]);
        if p.is_none() {
            None
        } else {
            vec!["jump", None, xa_air_term_src(term), vec![r1], vec![r2], p]
        }
    } else {
        let b1 = xa_air_opt_l_fmm_arm(r1, blocks, blkidx);
        let b2 = (if b1.is_none() { None } else { xa_air_opt_l_fmm_arm(r2, blocks, blkidx) });
        let t1 = (if b2.is_none() { None } else { xa_air_blk_term(b1) });
        let t2 = (if b2.is_none() { None } else { xa_air_blk_term(b2) });
        let op = (if b2.is_none() { "" } else { xa_air_term_op(t1).to_string() });
        if ((!b2.is_none()) &&
            (op == xa_air_term_op(t2).to_string()) &&
            ((op == "ret") || (op == "jump") || (op == "tailcall") || (op == "tailcall.u")) &&
            (xa_air_term_attrs(t1) == xa_air_term_attrs(t2))) {
            let p = xa_air_opt_l_fmm_path(xa_air_term_args(t1), xa_air_term_args(t2));
            if p.is_none() {
                None
            } else {
                vec![op, xa_air_term_attrs(t1), xa_air_term_src(t1), xa_air_term_args(t1), xa_air_term_args(t2), p]
            }
        } else {
            None
        }
    }
}

/// Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
/// `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
pub fn xa_air_opt_l_fmm_dest(xs: Val, p: Val, blocks: Val, blkidx: Val) -> Val {
    if (nth(2, p) < 0) {
        None
    } else {
        let bi = blkidx.get(xa_air_v_op_arg1(nth(nth(1, p), xs)));
        if bi.is_none() {
            None
        } else {
            xa_air_v_param_name(nth(nth(2, p), xa_air_blk_params(al_vec_ref(blocks, bi))))
        }
    }
}

/// Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to.
pub fn xa_air_opt_l_fmm_flow_args(as_: Val, tparams: Val, n: Val, acc: Val) -> Val {
    if ((!pairp(as_)) || (!pairp(tparams))) {
        acc
    } else {
        xa_air_opt_l_fmm_flow_args(tail(as_), tail(tparams), n, if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) && (xa_air_v_op_arg1(head(as_)) == n)) {
            cons(xa_air_v_param_name(head(tparams)), acc)
        } else {
            acc
        })
    }
}

/// Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to.
pub fn xa_air_opt_l_fmm_flow_refs(ops: Val, n: Val, blocks: Val, blkidx: Val, acc: Val) -> Val {
    if (!pairp(ops)) {
        acc
    } else {
        let o = head(ops);
        let bi = (if al_eq(xa_air_v_op_tag(o), sym("blk-ref")) { blkidx.get(xa_air_v_op_arg1(o)) } else { None });
        xa_air_opt_l_fmm_flow_refs(tail(ops), n, blocks, blkidx, if bi.is_none() {
            acc
        } else {
            xa_air_opt_l_fmm_flow_args(xa_air_v_op_arg2(o), xa_air_blk_params(al_vec_ref(blocks, bi)), n, acc)
        })
    }
}

/// Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to.
pub fn xa_air_opt_l_fmm_flows(blocks: Val, b: i64, nb: i64, n: Val, blkidx: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_opt_l_fmm_flows(blocks, al_wrap((b + 1)), nb, n, blkidx, if tm.is_none() {
            acc
        } else {
            xa_air_opt_l_fmm_flow_refs(xa_air_term_args(tm), n, blocks, blkidx, acc)
        })
    }
}

/// True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
/// a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
pub fn xa_air_opt_l_fmm_carried_p(wl: Val, seen: Val, blocks: Val, blkidx: Val, xn: Val, yn: Val, fuel: i64) -> Val {
    if wl.is_none() {
        None
    } else if seen.contains_key(head(wl)) {
        xa_air_opt_l_fmm_carried_p(tail(wl), seen, blocks, blkidx, xn, yn, fuel)
    } else if ((head(wl) == xn) || (head(wl) == yn) || (fuel <= 0)) {
        true
    } else {
        xa_air_opt_l_fmm_carried_p(xa_air_opt_l_fmm_flows(blocks, 0, blocks.len(), head(wl), blkidx, tail(wl)), map_put(seen, head(wl), true), blocks, blkidx, xn, yn, al_wrap((fuel - 1)))
    }
}

/// Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
/// value travels once its `br` becomes a select.
pub fn xa_air_opt_l_fmm_reach(wl: Val, seen: Val, blocks: Val, blkidx: Val, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        seen
    } else if seen.contains_key(head(wl)) {
        xa_air_opt_l_fmm_reach(tail(wl), seen, blocks, blkidx, fuel)
    } else {
        xa_air_opt_l_fmm_reach(xa_air_opt_l_fmm_flows(blocks, 0, blocks.len(), head(wl), blkidx, tail(wl)), map_put(seen, head(wl), true), blocks, blkidx, al_wrap((fuel - 1)))
    }
}

/// The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
/// parameter, an unknown name or a stale entry.
pub fn xa_air_opt_l_fmm_def_inst(n: Val, blocks: Val, valtbl: Val) -> Val {
    let ve = valtbl.get(n);
    let bi = (if pairp(ve) { nth(3, ve) } else { None });
    let ii = (if pairp(ve) { nth(4, ve) } else { None });
    let insts = if (numberp(bi) && numberp(ii) && (bi >= 0) && (bi < blocks.len()) && (ii >= 0)) {
        xa_air_blk_insts(al_vec_ref(blocks, bi))
    } else {
        None
    };
    let ins = (if ((!insts.is_none()) && (ii < insts.len())) { al_vec_ref(insts, ii) } else { None });
    let ds = (if ins.is_none() { None } else { xa_air_inst_dsts(ins) });
    if (pairp(ds) && (head(head(ds)).to_string() == n.to_string())) {
        ins
    } else {
        None
    }
}

/// Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name.
pub fn xa_air_opt_l_fmm_base(n: Val, blocks: Val, valtbl: Val, k: i64) -> Val {
    let ins = (if (k > 0) { xa_air_opt_l_fmm_def_inst(n, blocks, valtbl) } else { None });
    let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let a = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if (((op == "h.refine") || (op == "l.copy")) &&
        pairp(a) &&
        al_eq(xa_air_v_op_tag(head(a)), sym("var"))) {
        xa_air_opt_l_fmm_base(xa_air_v_op_arg1(head(a)), blocks, valtbl, al_wrap((k - 1)))
    } else {
        n
    }
}

/// Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
/// constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
pub fn xa_air_opt_l_fmm_imm(op: Val) -> Val {
    let v = if (pairp(op) && al_eq(xa_air_v_op_tag(op), sym("imm-i"))) {
        xa_air_v_op_arg1(op)
    } else {
        None
    };
    if (numberp(v) && (v < 268435456) && (v > -268435456)) {
        v
    } else {
        None
    }
}

/// Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
/// root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
/// constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
/// constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
/// (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
pub fn xa_air_opt_l_fmm_lin(op: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64) -> Val {
    head(xa_air_opt_l_fmm_lin_m(op, blocks, blkidx, valtbl, fuel, HashMap::new()))
}

/// xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
/// unknown).
pub fn xa_air_opt_l_fmm_lin_m(op: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, memo: Val) -> Val {
    let c = xa_air_opt_l_fmm_imm(op);
    if (!c.is_none()) {
        cons(vec![None, 0, c], memo)
    } else if ((fuel <= 0) || (!pairp(op)) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        cons(None, memo)
    } else {
        xa_air_opt_l_fmm_lin_memo(xa_air_v_op_arg1(op), blocks, blkidx, valtbl, fuel, memo)
    }
}

/// `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
/// is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
pub fn xa_air_opt_l_fmm_lin_memo(n: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, memo: Val) -> Val {
    let hit = memo.get(n);
    if (!hit.is_none()) {
        cons((if al_eq(hit, sym("none")) { None } else { hit }), memo)
    } else {
        let r = xa_air_opt_l_fmm_lin_name(n, blocks, blkidx, valtbl, al_wrap((fuel - 1)), map_put(memo, n, sym("none")));
        cons(head(r), map_put(tail(r), n, (if head(r).is_none() { sym("none") } else { head(r) })))
    }
}

/// `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param).
pub fn xa_air_opt_l_fmm_lin_name(n: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, memo: Val) -> Val {
    let ins = xa_air_opt_l_fmm_def_inst(n, blocks, valtbl);
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let a = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ins.is_none() {
        xa_air_opt_l_fmm_lin_param(n, blocks, blkidx, valtbl, fuel, memo)
    } else if ((o == "l.val.bits") || (o == "l.fix.word") || (o == "h.refine") || (o == "l.copy")) {
        xa_air_opt_l_fmm_lin_m(head(a), blocks, blkidx, valtbl, fuel, memo)
    } else if (o == "h.const") {
        let k = xa_air_opt_l_fmm_imm(head(a));
        cons(
            (if k.is_none() { None } else { xa_air_opt_l_fmm_lin_ok(vec![None, 0, al_wrap((8 * k))]) }),
            memo
        )
    } else if ((o == "l.add") || (o == "l.sub") || (o == "l.mul") || (o == "l.shl") || (o == "l.sar")) {
        xa_air_opt_l_fmm_lin_bin(o, a, blocks, blkidx, valtbl, fuel, memo)
    } else {
        cons(None, memo)
    }
}

/// `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms).
pub fn xa_air_opt_l_fmm_lin_bin(o: Val, a: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, memo: Val) -> Val {
    let p = xa_air_opt_l_fmm_lin_m(head(a), blocks, blkidx, valtbl, fuel, memo);
    let q = xa_air_opt_l_fmm_lin_m(nth(1, a), blocks, blkidx, valtbl, fuel, tail(p));
    cons(xa_air_opt_l_fmm_lin_ok(xa_air_opt_l_fmm_lin_arith(o, head(p), head(q))), tail(q))
}

/// Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
/// else nil.
pub fn xa_air_opt_l_fmm_lin_ok(l: Val) -> Val {
    if (pairp(l) &&
        (nth(1, l) < 268435456) &&
        (nth(1, l) > -268435456) &&
        (nth(2, l) < 268435456) &&
        (nth(2, l) > -268435456)) {
        l
    } else {
        None
    }
}

/// Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
/// products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
/// both terms exactly.
pub fn xa_air_opt_l_fmm_lin_arith(o: Val, p: Val, q: Val) -> Val {
    if (p.is_none() || q.is_none()) {
        None
    } else if (o == "l.add") {
        xa_air_opt_l_fmm_lin_sum(p, q, 1)
    } else if (o == "l.sub") {
        xa_air_opt_l_fmm_lin_sum(p, q, -1)
    } else if ((o == "l.mul") && head(q).is_none()) {
        vec![head(p), al_wrap((nth(1, p) * nth(2, q))), al_wrap((nth(2, p) * nth(2, q)))]
    } else if ((o == "l.mul") && head(p).is_none()) {
        vec![head(q), al_wrap((nth(1, q) * nth(2, p))), al_wrap((nth(2, q) * nth(2, p)))]
    } else if ((!head(q).is_none()) || (nth(2, q) < 0) || (nth(2, q) > 28)) {
        None
    } else if (o == "l.shl") {
        vec![
            head(p),
            al_wrap((nth(1, p) * al_wrap((1 << (nth(2, q) & 63))))),
            al_wrap((nth(2, p) * al_wrap((1 << (nth(2, q) & 63)))))
        ]
    } else if ((o == "l.sar") &&
        (al_mod(nth(1, p), al_wrap((1 << (nth(2, q) & 63)))) == 0) &&
        (al_mod(nth(2, p), al_wrap((1 << (nth(2, q) & 63)))) == 0)) {
        vec![
            head(p),
            al_wrap(al_div(nth(1, p), al_wrap((1 << (nth(2, q) & 63))))),
            al_wrap(al_div(nth(2, p), al_wrap((1 << (nth(2, q) & 63)))))
        ]
    } else {
        None
    }
}

/// Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil.
pub fn xa_air_opt_l_fmm_lin_sum(p: Val, q: Val, s: i64) -> Val {
    if head(q).is_none() {
        vec![head(p), nth(1, p), al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    } else if head(p).is_none() {
        vec![head(q), al_wrap((s * nth(1, q))), al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    } else if (head(p) == head(q)) {
        let k = al_wrap((nth(1, p) + al_wrap((s * nth(1, q)))));
        vec![(if (k == 0) { None } else { head(p) }), k, al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    } else {
        None
    }
}

/// `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
/// block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
pub fn xa_air_opt_l_fmm_lin_param(n: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, memo: Val) -> Val {
    let ve = valtbl.get(n);
    let bi = (if pairp(ve) { nth(3, ve) } else { None });
    let root = vec![n, (if (pairp(ve) && al_truthy(&(xa_air_v_type_is_p(nth(1, ve), "val")))) { 8 } else { 1 }), 0];
    let tb = (if (numberp(bi) && (bi >= 0) && (bi < blocks.len())) { al_vec_ref(blocks, bi) } else { None });
    if (tb.is_none() || al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header")))) {
        cons(root, memo)
    } else {
        let u = xa_air_opt_l_fmm_lin_in(blocks, 0, blocks.len(), tb, n, blkidx, valtbl, fuel, cons(sym("none"), memo));
        cons(
            (if (al_eq(head(u), sym("none")) || al_eq(head(u), sym("mixed"))) { root } else { head(u) }),
            tail(u)
        )
    }
}

/// Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
/// block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
/// once one differs.
pub fn xa_air_opt_l_fmm_lin_in(blocks: Val, b: i64, nb: i64, tb: Val, n: Val, blkidx: Val, valtbl: Val, fuel: i64, st: Val) -> Val {
    if ((b >= nb) || al_eq(head(st), sym("mixed"))) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let ops = if (tm.is_none() || al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))) {
            None
        } else {
            xa_air_opt_l_fmm_edge_args(xa_air_term_args(tm), xa_air_blk_name(tb), xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), n, 0), None)
        };
        xa_air_opt_l_fmm_lin_in(blocks, al_wrap((b + 1)), nb, tb, n, blkidx, valtbl, fuel, xa_air_opt_l_fmm_lin_join(ops, blocks, blkidx, valtbl, fuel, st))
    }
}

/// Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in).
pub fn xa_air_opt_l_fmm_lin_join(ops: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, st: Val) -> Val {
    if ((!pairp(ops)) || al_eq(head(st), sym("mixed"))) {
        st
    } else {
        let r = xa_air_opt_l_fmm_lin_m(head(ops), blocks, blkidx, valtbl, fuel, tail(st));
        let l = head(r);
        let acc = head(st);
        xa_air_opt_l_fmm_lin_join(tail(ops), blocks, blkidx, valtbl, fuel, cons(
            (if l.is_none() { sym("mixed") } else { (if al_eq(acc, sym("none")) { l } else { (if (acc == l) { acc } else { sym("mixed") }) }) }),
            tail(r)
        ))
    }
}

/// Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1.
pub fn xa_air_opt_l_fmm_param_pos(ps: Val, n: Val, i: i64) -> i64 {
    if (!pairp(ps)) {
        -1
    } else if (xa_air_v_param_name(head(ps)) == n) {
        i
    } else {
        xa_air_opt_l_fmm_param_pos(tail(ps), n, al_wrap((i + 1)))
    }
}

/// Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`.
pub fn xa_air_opt_l_fmm_edge_args(ops: Val, name: Val, k: i64, acc: Val) -> Val {
    if ((!pairp(ops)) || (k < 0)) {
        acc
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(ops)) == name) &&
        (k < xa_list_len(xa_air_v_op_arg2(head(ops))))) {
        xa_air_opt_l_fmm_edge_args(tail(ops), name, k, cons(nth(k, xa_air_v_op_arg2(head(ops))), acc))
    } else {
        xa_air_opt_l_fmm_edge_args(tail(ops), name, k, acc)
    }
}

/// Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
/// `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
pub fn xa_air_opt_l_fmm_iv_step(r: Val, k0: i64, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let ve = valtbl.get(r);
    let bi = (if pairp(ve) { nth(3, ve) } else { None });
    let tb = (if (numberp(bi) && (bi >= 0) && (bi < blocks.len())) { al_vec_ref(blocks, bi) } else { None });
    let pos = (if tb.is_none() { -1 } else { xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), r, 0) });
    let ins = if (pos < 0) {
        None
    } else {
        xa_air_opt_l_fmm_all_in(blocks, 0, blocks.len(), xa_air_blk_name(tb), pos, None)
    };
    let st = xa_air_opt_l_fmm_steps(ins, r, k0, blocks, blkidx, valtbl, sym("none"));
    if (al_eq(st, sym("none")) || al_eq(st, sym("mixed")) || (st == 0)) {
        None
    } else {
        st
    }
}

/// Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`.
pub fn xa_air_opt_l_fmm_all_in(blocks: Val, b: i64, nb: i64, name: Val, k: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_opt_l_fmm_all_in(blocks, al_wrap((b + 1)), nb, name, k, if tm.is_none() {
            acc
        } else {
            xa_air_opt_l_fmm_edge_args(xa_air_term_args(tm), name, k, acc)
        })
    }
}

/// Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`.
pub fn xa_air_opt_l_fmm_steps(ops: Val, r: Val, k0: i64, blocks: Val, blkidx: Val, valtbl: Val, acc: Val) -> Val {
    if ((!pairp(ops)) || al_eq(acc, sym("mixed"))) {
        acc
    } else {
        let l = xa_air_opt_l_fmm_lin(head(ops), blocks, blkidx, valtbl, 24);
        xa_air_opt_l_fmm_steps(tail(ops), r, k0, blocks, blkidx, valtbl, (if (l.is_none() || (!(head(l) == r))) { acc } else { (if ((!(nth(1, l) == k0)) || (!(al_mod(nth(2, l), k0) == 0))) { sym("mixed") } else { (if (al_eq(acc, sym("none")) || (acc == al_wrap(al_div(nth(2, l), k0)))) { al_wrap(al_div(nth(2, l), k0)) } else { sym("mixed") }) }) }))
    }
}

/// Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
/// l.loadx / l.storex), or nil.
pub fn xa_air_opt_l_fmm_addr(ins: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let o = xa_air_inst_op(ins).to_string();
    let a = xa_air_inst_args(ins);
    if (((o == "l.load") || (o == "l.store")) && (!((xa_air_opt_l_fmm_imm(nth(2, a))).is_none()))) {
        vec![None, 0, xa_air_opt_l_fmm_imm(nth(2, a))]
    } else if ((o == "l.loadx") || (o == "l.storex")) {
        let l = xa_air_opt_l_fmm_lin(nth(2, a), blocks, blkidx, valtbl, 24);
        let s = xa_air_opt_l_fmm_imm(nth(3, a));
        let d = xa_air_opt_l_fmm_imm(nth(4, a));
        if (l.is_none() || s.is_none() || d.is_none()) {
            None
        } else {
            xa_air_opt_l_fmm_lin_ok(vec![head(l), al_wrap((nth(1, l) * s)), al_wrap((al_wrap((nth(2, l) * s)) + d))])
        }
    } else {
        None
    }
}

/// Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
/// from index `i` whose stored value (its last operand) is a name of set `vals`.
pub fn xa_air_opt_l_fmm_blk_stores(insts: Vec<Val>, i: i64, blocks: Val, blkidx: Val, vals: Val, valtbl: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let a = xa_air_inst_args(ins);
        let v = if (((op == "l.store") || (op == "l.storex")) && pairp(a) && pairp(tail(a))) {
            head(reverse(a))
        } else {
            None
        };
        xa_air_opt_l_fmm_blk_stores(insts, al_wrap((i + 1)), blocks, blkidx, vals, valtbl, if ((!v.is_none()) &&
                al_eq(xa_air_v_op_tag(v), sym("var")) &&
                vals.contains_key(xa_air_v_op_arg1(v)) &&
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("var"))) {
            cons(
                vec![
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(nth(1, a)), blocks, valtbl, 8),
                    xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
                ],
                acc
            )
        } else {
            acc
        })
    }
}

/// xa-air-opt-l-fmm-blk-stores over blocks b..nb-1.
pub fn xa_air_opt_l_fmm_mem_scan(blocks: Val, b: i64, nb: i64, blkidx: Val, vals: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_l_fmm_mem_scan(blocks, al_wrap((b + 1)), nb, blkidx, vals, valtbl, xa_air_opt_l_fmm_blk_stores(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, blocks, blkidx, vals, valtbl, acc))
    }
}

/// `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
/// instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
pub fn xa_air_opt_l_fmm_loads(wl: Val, seen: Val, blocks: Val, blkidx: Val, valtbl: Val, fuel: i64, acc: Val) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        acc
    } else if (head(wl).is_none() || seen.contains_key(head(wl))) {
        xa_air_opt_l_fmm_loads(tail(wl), seen, blocks, blkidx, valtbl, fuel, acc)
    } else {
        let ins = xa_air_opt_l_fmm_def_inst(head(wl), blocks, valtbl);
        let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let a = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        let ld = (
            ((op == "l.load") || (op == "l.loadx")) &&
            (pairp(tail(a)) && al_eq(xa_air_v_op_tag(nth(1, a)), sym("var")))
        );
        xa_air_opt_l_fmm_loads(xa_air_opt_l_fmm_var_names(a, tail(wl)), map_put(seen, head(wl), true), blocks, blkidx, valtbl, al_wrap((fuel - 1)), if al_truthy(&(ld)) {
            cons(
                vec![
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(nth(1, a)), blocks, valtbl, 8),
                    xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
                ],
                acc
            )
        } else {
            acc
        })
    }
}

/// Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`.
pub fn xa_air_opt_l_fmm_var_names(ops: Val, acc: Val) -> Val {
    if (!pairp(ops)) {
        acc
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) {
        xa_air_opt_l_fmm_var_names(tail(ops), cons(xa_air_v_op_arg1(head(ops)), acc))
    } else {
        xa_air_opt_l_fmm_var_names(tail(ops), acc)
    }
}

/// True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
/// `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
pub fn xa_air_opt_l_fmm_lag_p(st: Val, ld: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let sa = nth(1, st);
    let la = nth(1, ld);
    let r = (if pairp(sa) { head(sa) } else { None });
    let k = (if pairp(sa) { nth(1, sa) } else { 0 });
    let ve = (if r.is_none() { None } else { valtbl.get(r) });
    let dlt = if ((!r.is_none()) &&
            (head(st) == head(ld)) &&
            pairp(la) &&
            (head(la) == r) &&
            (nth(1, la) == k) &&
            (!(k == 0))) {
        xa_air_opt_l_fmm_iv_step(r, (if (pairp(ve) && al_truthy(&(xa_air_v_type_is_p(nth(1, ve), "val")))) { 8 } else { 1 }), blocks, blkidx, valtbl)
    } else {
        None
    };
    let u = (if dlt.is_none() { 0 } else { al_wrap((k * dlt)) });
    let d = (if dlt.is_none() { 0 } else { al_wrap((nth(2, sa) - nth(2, la))) });
    ((!(u == 0)) && ((al_mod(d, u) == 0) && (al_wrap(al_div(d, u)) >= 1)))
}

/// True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p.
pub fn xa_air_opt_l_fmm_any_lag_p(sts: Val, lds: Val, all_lds: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    if (!pairp(sts)) {
        None
    } else if (!pairp(lds)) {
        xa_air_opt_l_fmm_any_lag_p(tail(sts), all_lds, all_lds, blocks, blkidx, valtbl)
    } else if al_truthy(&(xa_air_opt_l_fmm_lag_p(head(sts), head(lds), blocks, blkidx, valtbl))) {
        true
    } else {
        xa_air_opt_l_fmm_any_lag_p(sts, tail(lds), all_lds, blocks, blkidx, valtbl)
    }
}

/// True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
/// an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
/// (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
/// before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
/// is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
pub fn xa_air_opt_l_fmm_mem_carried_p(blocks: Val, blkidx: Val, valtbl: Val, dst: Val, x: Val, y: Val) -> Val {
    let vals = xa_air_opt_l_fmm_reach(vec![dst], HashMap::new(), blocks, blkidx, 64);
    let sts = xa_air_opt_l_fmm_mem_scan(blocks, 0, blocks.len(), blkidx, vals, valtbl, None);
    let lds = if pairp(sts) {
        xa_air_opt_l_fmm_loads(xa_air_opt_l_fmm_var_names(vec![x, y], None), HashMap::new(), blocks, blkidx, valtbl, 96, None)
    } else {
        None
    };
    xa_air_opt_l_fmm_any_lag_p(sts, lds, lds, blocks, blkidx, valtbl)
}

/// `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil.
pub fn xa_air_opt_l_fmm_match(blk: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let targs = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        xa_air_term_args(term)
    } else {
        None
    };
    let shp = if (pairp(targs) &&
            (xa_list_len(targs) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))) {
        xa_air_opt_l_fmm_shape(nth(1, targs), nth(2, targs), term, blocks, blkidx)
    } else {
        None
    };
    let insts = xa_air_blk_insts(blk);
    let ci = if shp.is_none() {
        None
    } else {
        xa_air_opt_l_fmm_def(insts, al_wrap((insts.len() - 1)), xa_air_v_op_arg1(nth(0, targs)))
    };
    let cargs = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
    let pred = if (ci.is_none() || (!(xa_list_len(cargs) == 3))) {
        None
    } else {
        xa_air_opt_l_fmm_pred(cargs)
    };
    let tv = (if pred.is_none() { None } else { xa_air_opt_l_fmm_at(nth(3, shp), nth(5, shp)) });
    let fv = (if pred.is_none() { None } else { xa_air_opt_l_fmm_at(nth(4, shp), nth(5, shp)) });
    if ((!pred.is_none()) &&
        al_eq(xa_air_v_op_tag(tv), sym("var")) &&
        al_eq(xa_air_v_op_tag(fv), sym("var")) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(tv, valtbl), "f64"))) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(fv, valtbl), "f64")))) {
        let sel = xa_air_opt_l_fmm_sel(pred, nth(1, cargs), nth(2, cargs), tv, fv);
        let dst = if sel.is_none() {
            None
        } else {
            xa_air_opt_l_fmm_dest(nth(3, shp), nth(5, shp), blocks, blkidx)
        };
        if sel.is_none() {
            None
        } else if ((!dst.is_none()) &&
            al_truthy(&(xa_air_opt_l_fmm_carried_p(vec![dst], HashMap::new(), blocks, blkidx, xa_air_v_op_arg1(nth(1, cargs)), xa_air_v_op_arg1(nth(2, cargs)), 64)))) {
            None
        } else if ((!dst.is_none()) &&
            al_truthy(&(xa_air_opt_l_fmm_mem_carried_p(blocks, blkidx, valtbl, dst, nth(1, cargs), nth(2, cargs))))) {
            None
        } else {
            vec![sel, shp, ci]
        }
    } else {
        None
    }
}

/// Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
/// the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
pub fn xa_air_opt_l_fmm_rewrite(blk: Val, m: Val, nm: Val) -> Val {
    let sel = nth(0, m);
    let shp = nth(1, m);
    let insts = xa_air_blk_insts(blk);
    let si = xa_air_mk_inst(
        vec![vec![nm, "f64"]],
        nth(0, sel),
        vec![nth(1, sel), nth(2, sel)],
        None,
        xa_air_inst_src(nth(2, m)),
        None
    );
    xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_licm_vec_append(insts, 0, insts.len(), vec![si], None),
        xa_air_mk_term(
            nth(0, shp),
            xa_air_opt_l_fmm_set(nth(3, shp), nth(5, shp), vec![sym("var"), nm]),
            nth(2, shp),
            nth(1, shp)
        ),
        xa_air_blk_attrs(blk)
    )
}

/// First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index.
pub fn xa_air_opt_l_fmm_fresh(n: i64, valtbl: Val, blkidx: Val) -> Val {
    let nm = concat("fmm_", n.to_string());
    if ((!valtbl.get(nm).is_none()) || (!blkidx.get(nm).is_none())) {
        xa_air_opt_l_fmm_fresh(al_wrap((n + 1)), valtbl, blkidx)
    } else {
        cons(nm, n)
    }
}

/// Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`.
pub fn xa_air_opt_l_fmm_scan(blocks: Val, b: i64, nb: i64, valtbl: Val, blkidx: Val, n: i64, acc: Val, changed: Val) -> Val {
    if (b >= nb) {
        cons(reverse(acc), changed)
    } else {
        let blk = al_vec_ref(blocks, b);
        let m = xa_air_opt_l_fmm_match(blk, blocks, blkidx, valtbl);
        if m.is_none() {
            xa_air_opt_l_fmm_scan(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, n, cons(blk, acc), changed)
        } else {
            let nr = xa_air_opt_l_fmm_fresh(n, valtbl, blkidx);
            xa_air_opt_l_fmm_scan(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, al_wrap((tail(nr) + 1)), cons(xa_air_opt_l_fmm_rewrite(blk, m, head(nr)), acc), true)
        }
    }
}

/// Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
/// xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
/// two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
/// each `l.fcmp` the `br` was its only use of.
pub fn xa_air_opt_l_fminmax_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    if (blocks.len() <= 1) {
        fn_
    } else {
        let r = xa_air_opt_l_fmm_scan(blocks, 0, blocks.len(), xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), 0, None, None);
        if tail(r).is_none() {
            fn_
        } else {
            xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn_, xa_air_list_to_vec(head(r)), xa_air_fn_blkidx(fn_))))
        }
    }
}

/// Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps.
// !unique: pm: !map, -> !map
pub fn xa_air_opt_l_dp_count_ops(args: Val, blkidx: Val, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(args)) {
        pm
    } else {
        let o = head(args);
        let tag = xa_air_v_op_tag(o);
        let bref = (if al_eq(tag, sym("sw-arm")) { xa_air_v_op_arg2(o) } else { o });
        let tname = if (pairp(bref) && al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))) {
            xa_air_v_op_arg1(bref)
        } else {
            None
        };
        let tid = (if tname.is_none() { None } else { blkidx.get(tname) });
        xa_air_opt_l_dp_count_ops(tail(args), blkidx, if tid.is_none() {
            pm
        } else {
            {
                let c = pm.get(tid);
                map_put(pm, tid, al_wrap(((if c.is_none() { 0 } else { c }) + 1)))
            }
        })
    }
}

/// Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`.
// !unique: pm: !map, -> !map
pub fn xa_air_opt_l_dp_count_insts(insts: Vec<Val>, i: i64, n: i64, blkidx: Val, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        pm
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        xa_air_opt_l_dp_count_insts(insts, al_wrap((i + 1)), n, blkidx, if ((op.len() > 1) && (al_at(op, 0) == 104) && ((op == "h.case") || (op == "h.catch.enter"))) {
            xa_air_opt_l_dp_count_ops(xa_air_inst_args(ins), blkidx, pm)
        } else {
            pm
        })
    }
}

/// Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist.
// !unique: pm: !map, -> !map
pub fn xa_air_opt_l_dp_pred_counts_noh(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        pm
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let pm1: HashMap<Val, Val> = (if (b == 0) { map_put(pm, 0, 2) } else { pm }); // !unique
        xa_air_opt_l_dp_pred_counts_noh(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { pm1 } else { xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1) }))
    }
}

/// Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2.
// !unique: pm: !map, -> !map
pub fn xa_air_opt_l_dp_pred_counts(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        pm
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let pm1: HashMap<Val, Val> = xa_air_opt_l_dp_count_insts(insts, 0, insts.len(), blkidx, if ((b == 0) || al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))) {
            map_put(pm, b, 2)
        } else {
            pm
        }); // !unique
        xa_air_opt_l_dp_pred_counts(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { pm1 } else { xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1) }))
    }
}

/// True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`).
pub fn xa_air_opt_l_dp_after_p(vx: Val, vy: Val, valtbl: Val, rpo_pos: Val) -> Val {
    let ex = xa_air_v_val_entry(vx, valtbl);
    let ey = xa_air_v_val_entry(vy, valtbl);
    if (ex.is_none() || ey.is_none()) {
        None
    } else {
        let rx = xa_air_opt_rn_get(rpo_pos, nth(3, ex));
        let ry = xa_air_opt_rn_get(rpo_pos, nth(3, ey));
        (
            (!rx.is_none()) &&
            ((!ry.is_none()) && ((rx > ry) || ((rx == ry) && (nth(4, ex) > nth(4, ey)))))
        )
    }
}

/// True when SSA var `v` has plain `i64` type and no special refinement facts.
pub fn xa_air_opt_l_dp_plain_i64_p(v: Val, valtbl: Val) -> Val {
    let e = xa_air_v_val_entry(v, valtbl);
    if (!e.is_none()) {
        (if al_truthy(&(xa_air_v_type_is_p(nth(1, e), "i64"))) { (nth(2, e)).is_none() } else { None })
    } else {
        None
    }
}

/// Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil.
pub fn xa_air_opt_l_dp_eq_pair(a: Val, b: Val, valtbl: Val, rpo_pos: Val) -> Val {
    let ta = xa_air_v_op_tag(a);
    let tb = xa_air_v_op_tag(b);
    if (al_eq(ta, sym("var")) &&
        al_eq(tb, sym("imm-i")) &&
        al_truthy(&({
            let k = xa_air_v_op_arg1(b);
            (if numberp(k) { (if (!f64p(k)) { xa_air_l_fixnum_fits(k) } else { None }) } else { None })
        })) &&
        al_truthy(&(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl)))) {
        cons(xa_air_v_op_arg1(a), b)
    } else if (al_eq(tb, sym("var")) &&
        al_eq(ta, sym("imm-i")) &&
        al_truthy(&({
            let k = xa_air_v_op_arg1(a);
            (if numberp(k) { (if (!f64p(k)) { xa_air_l_fixnum_fits(k) } else { None }) } else { None })
        })) &&
        al_truthy(&(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl)))) {
        cons(xa_air_v_op_arg1(b), a)
    } else if (al_eq(ta, sym("var")) &&
        al_eq(tb, sym("var")) &&
        al_truthy(&({
            let va = xa_air_v_op_arg1(a);
            let vb = xa_air_v_op_arg1(b);
            if (!(va == vb)) {
                if al_truthy(&(xa_air_opt_l_dp_plain_i64_p(va, valtbl))) {
                    xa_air_opt_l_dp_plain_i64_p(vb, valtbl)
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let va = xa_air_v_op_arg1(a);
        let vb = xa_air_v_op_arg1(b);
        if al_truthy(&(xa_air_opt_l_dp_after_p(va, vb, valtbl, rpo_pos))) {
            cons(va, b)
        } else if al_truthy(&(xa_air_opt_l_dp_after_p(vb, va, valtbl, rpo_pos))) {
            cons(vb, a)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.).
pub fn xa_air_opt_l_dp_noncall_nogc_p(op: Val, attrs: Val) -> Val {
    if (op == "h.refine") {
        true
    } else {
        if (!al_truthy(&(xa_air_opt_gvn_special_attrs_p(attrs)))) {
            if (op.len() >= 3) {
                if ((al_at(op, 0) == 108) || (al_at(op, 0) == 118)) {
                    if (al_at(op, 1) == 46) {
                        {
                            let info = xa_air_op_info(op);
                            (
                                (!info.is_none()) &&
                                (
                                    (nth(0, info) == "l") &&
                                    (
                                        ((nth(4, info) & 156) == 0) &&
                                        (
                                            ((nth(5, info) & 193) == 0) &&
                                            ((!(op == "l.gc.check")) && ((!(op == "l.store.wb")) && (!(op == "l.sys"))))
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
    }
}

/// True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute.
pub fn xa_air_opt_l_dp_nogc_call_p(op: Val, attrs: Val) -> Val {
    if (op == "call.rt") {
        if pairp(attrs) {
            if al_truthy(&({
                    let ng = xa_air_v_get_attr(attrs, "nogc");
                    ((!ng.is_none()) && (!tail(ng).is_none()))
                })) {
                (
                    ((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28) == 0) &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint")))))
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
}

/// Key for pure `l.ptr.add` (base var + offset var/imm) or nil.
pub fn xa_air_opt_l_dp_ptr_key(args: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        None
    } else {
        let a = head(args);
        let b = nth(1, args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            None
        } else {
            let bn = xa_air_v_op_arg1(a);
            let tb = xa_air_v_op_tag(b);
            if al_eq(tb, sym("var")) {
                concat("v", bn.len().to_string(), ":", bn, xa_air_v_op_arg1(b))
            } else if al_eq(tb, sym("imm-i")) {
                concat("i", xa_air_v_op_arg1(b).to_string(), ":", bn)
            } else {
                None
            }
        }
    }
}

/// Key for pure `l.add` of an `i64` var and a small integer immediate, else nil.
pub fn xa_air_opt_l_dp_add_key(args: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        None
    } else {
        let a = head(args);
        let b = nth(1, args);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(b)) &&
            (!f64p(xa_air_v_op_arg1(b)))) {
            concat(xa_air_v_op_arg1(b).to_string(), ":", xa_air_v_op_arg1(a))
        } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(a)) &&
            (!f64p(xa_air_v_op_arg1(a)))) {
            concat(xa_air_v_op_arg1(a).to_string(), ":", xa_air_v_op_arg1(b))
        } else {
            None
        }
    }
}

/// Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`.
pub fn xa_air_opt_l_dp_subst_inst(ins: Val, gsubst: Val, lsubst: Val) -> Val {
    let i1 = (if (gsubst.len() == 0) { ins } else { xa_air_opt_subst_inst(ins, gsubst) });
    if (lsubst.len() == 0) {
        i1
    } else {
        xa_air_opt_subst_inst(i1, lsubst)
    }
}

/// Applies both `gsubst` and `lsubst` to terminator `term`.
pub fn xa_air_opt_l_dp_subst_term(term: Val, gsubst: Val, lsubst: Val) -> Val {
    let t1 = (if (gsubst.len() == 0) { term } else { xa_air_opt_subst_term(term, gsubst) });
    if (lsubst.len() == 0) {
        t1
    } else {
        xa_air_opt_subst_term(t1, lsubst)
    }
}

/// Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`.
pub fn xa_air_opt_l_dp_add_meta(d0: Val, args: Val, ubnd: Val, zext32: Val, add1: Val) -> Val {
    let a = head(args);
    let b = nth(1, args);
    let av = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
    let bv = (if al_eq(xa_air_v_op_tag(b), sym("var")) { xa_air_v_op_arg1(b) } else { None });
    let ai = (if al_eq(xa_air_v_op_tag(a), sym("imm-i")) { xa_air_v_op_arg1(a) } else { None });
    let bi = (if al_eq(xa_air_v_op_tag(b), sym("imm-i")) { xa_air_v_op_arg1(b) } else { None });
    let base_v = (if ((!av.is_none()) && numberp(bi) && (!f64p(bi))) { av } else { (if ((!bv.is_none()) && numberp(ai) && (!f64p(ai))) { bv } else { None }) });
    let c_imm = (if ((!av.is_none()) && numberp(bi) && (!f64p(bi))) { bi } else { (if ((!bv.is_none()) && numberp(ai) && (!f64p(ai))) { ai } else { None }) });
    let ub0 = (if base_v.is_none() { None } else { ubnd.get(base_v) });
    let ubnd1 = if ((!ub0.is_none()) && (c_imm >= 0) && ((ub0 + c_imm) <= 4294967295)) {
        map_put(ubnd, d0, (ub0 + c_imm))
    } else {
        ubnd
    };
    let add1_1 = if ((!base_v.is_none()) && (c_imm == 1) && zext32.contains_key(base_v)) {
        map_put(add1, d0, base_v)
    } else {
        add1
    };
    cons(ubnd1, add1_1)
}

/// True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded).
pub fn xa_air_opt_l_dp_u32_op_p(op: Val, args: Val, valtbl: Val) -> Val {
    al_or(
        if (op == "l.zext") {
            if pairp(args) {
                if pairp(tail(args)) {
                    {
                        let sty = (xa_air_v_op_type(nth(1, args), valtbl)).to_string();
                        ((sty == "i32") || ((sty == "i16") || ((sty == "i8") || (sty == "b1"))))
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
        || if (op == "l.and") {
            if pairp(args) {
                if pairp(tail(args)) {
                    {
                        let b = nth(1, args);
                        (
                            al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
                            (
                                numberp(xa_air_v_op_arg1(b)) &&
                                (
                                    (!f64p(xa_air_v_op_arg1(b))) &&
                                    ((xa_air_v_op_arg1(b) >= 0) && (xa_air_v_op_arg1(b) <= 4294967295))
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
    )
}

/// Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`.
// local
fn xa_air_opt_l_dp_empty_st() -> Val {
    vec![
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    ]
}

/// True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`).
// local
fn xa_air_opt_l_dp_blk_nogc_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let attrs = xa_air_inst_attrs(ins);
        if (al_truthy(&(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))) ||
            al_truthy(&(xa_air_opt_l_dp_nogc_call_p(op, attrs)))) {
            xa_air_opt_l_dp_blk_nogc_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls).
// local
fn xa_air_opt_l_dp_fn_nogc_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_l_dp_blk_nogc_p(insts, 0, insts.len()))) {
            xa_air_opt_l_dp_fn_nogc_p(blocks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

/// Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
/// and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
// local
fn xa_air_opt_l_dp_pure_st(st: Val, nogc_notc_p: Val) -> Val {
    let pm = al_at(st, 4);
    let am = al_at(st, 5);
    let pm1 = (if al_truthy(&(nogc_notc_p)) { pm } else { (if (pm.len() == 0) { pm } else { xa_air_opt_dp_keep_ptr_inv2(pm) }) });
    let am1 = (if al_truthy(&(nogc_notc_p)) { am } else { (if (am.len() == 0) { am } else { xa_air_opt_dp_keep_vl(am) }) });
    vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), pm1, am1, al_at(st, 6), al_at(st, 7)]
}

/// True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate.
pub fn xa_air_opt_l_dp_i64_op_p(opnd: Val, valtbl: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        xa_air_opt_kb_word_p(xa_air_v_op_arg1(opnd))
    } else if al_eq(tg, sym("var")) {
        xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(opnd), valtbl), "i64")
    } else {
        None
    }
}

/// Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil.
pub fn xa_air_opt_l_dp_op_srng(opnd: Val, srng: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if al_truthy(&(xa_air_opt_kb_word_p(k))) {
            cons(k, k)
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        srng.get(xa_air_v_op_arg1(opnd))
    } else {
        None
    }
}

/// Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts).
pub fn xa_air_opt_l_dp_srng_tighten(srng: Val, vn: Val, nlo: Val, nhi: Val) -> Val {
    if (nlo.is_none() && nhi.is_none()) {
        srng
    } else {
        let old = srng.get(vn);
        let olo = (if old.is_none() { None } else { head(old) });
        let ohi = (if old.is_none() { None } else { tail(old) });
        let lo = (if olo.is_none() { nlo } else { (if nlo.is_none() { olo } else { (if (nlo > olo) { nlo } else { olo }) }) });
        let hi = (if ohi.is_none() { nhi } else { (if nhi.is_none() { ohi } else { (if (nhi < ohi) { nhi } else { ohi }) }) });
        if ((!lo.is_none()) && (!hi.is_none()) && (lo > hi)) {
            srng
        } else if ((!old.is_none()) && (lo == olo) && (hi == ohi)) {
            srng
        } else {
            map_put(srng, vn, cons(lo, hi))
        }
    }
}

/// Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
/// Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
// local
fn xa_air_opt_l_dp_srng_shift(old: Val, delta: Val) -> Val {
    if (old.is_none() || (!al_truthy(&(xa_air_opt_kb_word_p(delta))))) {
        None
    } else {
        let olo = head(old);
        let ohi = tail(old);
        if (((!olo.is_none()) && (!al_truthy(&(xa_air_opt_kb_word_p(olo))))) ||
            ((!ohi.is_none()) && (!al_truthy(&(xa_air_opt_kb_word_p(ohi))))) ||
            ((!olo.is_none()) && (!ohi.is_none()) && (olo > ohi))) {
            None
        } else if (delta == 0) {
            old
        } else if (delta < 0) {
            if ((!olo.is_none()) && (olo >= (-9223372036854775808 - delta))) {
                let lo = (olo + delta);
                let hi = (if ohi.is_none() { (9223372036854775807 + delta) } else { (ohi + delta) });
                if (lo <= hi) {
                    cons(lo, hi)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            if ((!ohi.is_none()) && (ohi <= (9223372036854775807 - delta))) {
                let lo = (if olo.is_none() { (-9223372036854775808 + delta) } else { (olo + delta) });
                let hi = (ohi + delta);
                if (lo <= hi) {
                    cons(lo, hi)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`).
pub fn xa_air_opt_l_dp_srng_inst(d0: Val, op: Val, args: Val, valtbl: Val, srng: Val) -> Val {
    let c2 = if ((op.len() >= 5) && (al_at(op, 0) == 108) && (al_at(op, 1) == 46)) {
        al_at(op, 2)
    } else {
        0
    };
    if (!((c2 == 97) ||
        (c2 == 115) ||
        (c2 == 122) ||
        (c2 == 99) ||
        (c2 == 112) ||
        (c2 == 110) ||
        (c2 == 118))) {
        srng
    } else if (op == "l.val.bits") {
        if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            let vn = xa_air_v_op_arg1(head(args));
            let fs = xa_air_v_val_facts(vn, valtbl);
            let rg = (if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) { xa_air_opt_kb_param_rng(fs) } else { None });
            if ((!rg.is_none()) &&
                ((head(rg) * 8) >= -9223372036854775808) &&
                ((tail(rg) * 8) <= 9223372036854775807)) {
                map_put(srng, d0, cons((head(rg) * 8), (tail(rg) * 8)))
            } else {
                srng
            }
        } else {
            srng
        }
    } else if ((op == "l.ctz") || (op == "l.clz") || (op == "l.popcnt")) {
        map_put(srng, d0, cons(0, 64))
    } else if ((op == "l.neg") && pairp(args)) {
        let old = xa_air_opt_l_dp_op_srng(head(args), srng);
        if ((!old.is_none()) &&
            (!head(old).is_none()) &&
            (!tail(old).is_none()) &&
            (head(old) > -9223372036854775808)) {
            map_put(srng, d0, cons((0 - tail(old)), (0 - head(old))))
        } else {
            srng
        }
    } else if (!(pairp(args) && pairp(tail(args)))) {
        srng
    } else if ((op == "l.add") || (op == "l.sub")) {
        let a = head(args);
        let b = nth(1, args);
        let sub_p = (op == "l.sub");
        let ta = xa_air_v_op_tag(a);
        let tb = xa_air_v_op_tag(b);
        if (al_eq(ta, sym("imm-i")) &&
            al_eq(tb, sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a)))) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b))))) {
            let v = xa_air_opt_kb_wrap(
                if al_truthy(&(sub_p)) {
                    (xa_air_v_op_arg1(a) - xa_air_v_op_arg1(b))
                } else {
                    (xa_air_v_op_arg1(a) + xa_air_v_op_arg1(b))
                }
            );
            map_put(srng, d0, cons(v, v))
        } else if (al_eq(ta, sym("var")) &&
            al_eq(tb, sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b))))) {
            let k = xa_air_v_op_arg1(b);
            let r = if (al_truthy(&(sub_p)) && (k == -9223372036854775808)) {
                None
            } else {
                xa_air_opt_l_dp_srng_shift(srng.get(xa_air_v_op_arg1(a)), (if al_truthy(&(sub_p)) { (0 - k) } else { k }))
            };
            if r.is_none() {
                srng
            } else {
                map_put(srng, d0, r)
            }
        } else if ((!al_truthy(&(sub_p))) &&
            al_eq(tb, sym("var")) &&
            al_eq(ta, sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a))))) {
            let r = xa_air_opt_l_dp_srng_shift(srng.get(xa_air_v_op_arg1(b)), xa_air_v_op_arg1(a));
            if r.is_none() {
                srng
            } else {
                map_put(srng, d0, r)
            }
        } else if (al_eq(ta, sym("var")) && al_eq(tb, sym("var"))) {
            let r = xa_air_opt_l_dp_srng_binop(sub_p, srng.get(xa_air_v_op_arg1(a)), srng.get(xa_air_v_op_arg1(b)));
            if r.is_none() {
                srng
            } else {
                map_put(srng, d0, r)
            }
        } else {
            srng
        }
    } else if (op == "l.and") {
        let a = head(args);
        let b = nth(1, args);
        let k = (if (al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b)))) &&
            (xa_air_v_op_arg1(b) >= 0)) { xa_air_v_op_arg1(b) } else { (if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a)))) &&
            (xa_air_v_op_arg1(a) >= 0)) { xa_air_v_op_arg1(a) } else { None }) });
        if k.is_none() {
            srng
        } else {
            map_put(srng, d0, cons(0, k))
        }
    } else if (op == "l.zext") {
        let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl));
        if (w > 0) {
            map_put(srng, d0, cons(0, (xa_air_opt_kb_pow2(w) - 1)))
        } else {
            srng
        }
    } else if (op == "l.sext") {
        let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl));
        if (w > 0) {
            let h = xa_air_opt_kb_pow2(al_wrap((w - 1)));
            map_put(srng, d0, cons((0 - h), (h - 1)))
        } else {
            srng
        }
    } else if ((op == "l.shl") &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
        let k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)));
        let old = srng.get(xa_air_v_op_arg1(head(args)));
        if ((!old.is_none()) && (!head(old).is_none()) && (!tail(old).is_none()) && (k <= 62)) {
            let p2 = xa_air_opt_kb_pow2(k);
            let lo = (head(old) * p2);
            let hi = (tail(old) * p2);
            if ((lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
                map_put(srng, d0, cons(lo, hi))
            } else {
                srng
            }
        } else {
            srng
        }
    } else if ((op == "l.sar") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
        let k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)));
        let old = xa_air_opt_l_dp_op_srng(head(args), srng);
        let lo0 = (if ((!old.is_none()) && (!head(old).is_none())) { head(old) } else { -9223372036854775808 });
        let hi0 = (if ((!old.is_none()) && (!tail(old).is_none())) { tail(old) } else { 9223372036854775807 });
        map_put(srng, d0, cons(xa_air_dp_sar_exact(lo0, k), xa_air_dp_sar_exact(hi0, k)))
    } else if ((op == "l.shr") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
        let k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)));
        if (k >= 1) {
            let old = xa_air_opt_l_dp_op_srng(head(args), srng);
            let nn = ((!old.is_none()) && ((!head(old).is_none()) && (head(old) >= 0)));
            let nlo = (if al_truthy(&(nn)) { xa_air_opt_kb_shr(head(old), k) } else { 0 });
            let nhi = if (al_truthy(&(nn)) && (!tail(old).is_none())) {
                xa_air_opt_kb_shr(tail(old), k)
            } else {
                (xa_air_opt_kb_pow2(al_wrap((64 - k))) - 1)
            };
            map_put(srng, d0, cons(nlo, nhi))
        } else {
            srng
        }
    } else {
        srng
    }
}

/// Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil.
pub fn xa_air_opt_l_dp_eval_srng_cmp(op: Val, a: Val, b: Val, srng: Val) -> Val {
    let ra = xa_air_opt_l_dp_op_srng(a, srng);
    let rb = xa_air_opt_l_dp_op_srng(b, srng);
    if (ra.is_none() && rb.is_none()) {
        None
    } else {
        let alo = (if ra.is_none() { None } else { head(ra) });
        let ahi = (if ra.is_none() { None } else { tail(ra) });
        let blo = (if rb.is_none() { None } else { head(rb) });
        let bhi = (if rb.is_none() { None } else { tail(rb) });
        let nn = ((!alo.is_none()) && ((alo >= 0) && ((!blo.is_none()) && (blo >= 0))));
        let sop = (if (al_truthy(&(nn)) && (op == "l.ult")) { "l.lt" } else { (if (al_truthy(&(nn)) && (op == "l.ule")) { "l.le" } else { (if (al_truthy(&(nn)) && (op == "l.ugt")) { "l.gt" } else { (if (al_truthy(&(nn)) && (op == "l.uge")) { "l.ge" } else { op }) }) }) });
        if (sop == "l.lt") {
            if ((!ahi.is_none()) && (!blo.is_none()) && (ahi < blo)) {
                sym("true")
            } else if ((!alo.is_none()) && (!bhi.is_none()) && (alo >= bhi)) {
                sym("false")
            } else {
                None
            }
        } else if (sop == "l.le") {
            if ((!ahi.is_none()) && (!blo.is_none()) && (ahi <= blo)) {
                sym("true")
            } else if ((!alo.is_none()) && (!bhi.is_none()) && (alo > bhi)) {
                sym("false")
            } else {
                None
            }
        } else if (sop == "l.gt") {
            if ((!alo.is_none()) && (!bhi.is_none()) && (alo > bhi)) {
                sym("true")
            } else if ((!ahi.is_none()) && (!blo.is_none()) && (ahi <= blo)) {
                sym("false")
            } else {
                None
            }
        } else if (sop == "l.ge") {
            if ((!alo.is_none()) && (!bhi.is_none()) && (alo >= bhi)) {
                sym("true")
            } else if ((!ahi.is_none()) && (!blo.is_none()) && (ahi < blo)) {
                sym("false")
            } else {
                None
            }
        } else if ((sop == "l.eq") || (sop == "l.ne")) {
            let eqp = (sop == "l.eq");
            if ((!alo.is_none()) &&
                (!ahi.is_none()) &&
                (!blo.is_none()) &&
                (!bhi.is_none()) &&
                (alo == ahi) &&
                (blo == bhi) &&
                (alo == blo)) {
                if al_truthy(&(eqp)) {
                    sym("true")
                } else {
                    sym("false")
                }
            } else if (((!ahi.is_none()) && (!blo.is_none()) && (ahi < blo)) ||
                ((!bhi.is_none()) && (!alo.is_none()) && (bhi < alo))) {
                if al_truthy(&(eqp)) {
                    sym("false")
                } else {
                    sym("true")
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Logical negation of a comparison opcode string for false-edge refinement.
pub fn xa_air_opt_l_dp_neg_cmp(op: Val) -> Val {
    if (op == "l.lt") {
        "l.ge"
    } else if (op == "l.ge") {
        "l.lt"
    } else if (op == "l.le") {
        "l.gt"
    } else if (op == "l.gt") {
        "l.le"
    } else if (op == "l.ult") {
        "l.uge"
    } else if (op == "l.uge") {
        "l.ult"
    } else if (op == "l.ule") {
        "l.ugt"
    } else if (op == "l.ugt") {
        "l.ule"
    } else if (op == "l.eq") {
        "l.ne"
    } else if (op == "l.ne") {
        "l.eq"
    } else {
        ""
    }
}

/// Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`.
pub fn xa_air_opt_l_dp_srng_edge(cinfo: Val, pol: Val, valtbl: Val, srng: Val) -> Val {
    let a = nth(1, cinfo);
    let b = nth(2, cinfo);
    let ra = xa_air_opt_l_dp_op_srng(a, srng);
    let rb = xa_air_opt_l_dp_op_srng(b, srng);
    if ((ra.is_none() && rb.is_none()) ||
        (!(al_truthy(&(xa_air_opt_l_dp_i64_op_p(a, valtbl))) &&
            al_truthy(&(xa_air_opt_l_dp_i64_op_p(b, valtbl)))))) {
        srng
    } else {
        let op0 = head(cinfo);
        let op = (if al_truthy(&(pol)) { op0 } else { xa_air_opt_l_dp_neg_cmp(op0) });
        let av = if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
                al_truthy(&(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl)))) {
            xa_air_v_op_arg1(a)
        } else {
            None
        };
        let bv = if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
                al_truthy(&(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl)))) {
            xa_air_v_op_arg1(b)
        } else {
            None
        };
        let alo = (if ra.is_none() { None } else { head(ra) });
        let ahi = (if ra.is_none() { None } else { tail(ra) });
        let blo = (if rb.is_none() { None } else { head(rb) });
        let bhi = (if rb.is_none() { None } else { tail(rb) });
        if (op == "l.lt") {
            let s1 = if (al_truthy(&(av)) && (!bhi.is_none()) && (bhi > -9223372036854775808)) {
                xa_air_opt_l_dp_srng_tighten(srng, av, None, (bhi - 1))
            } else {
                srng
            };
            if (al_truthy(&(bv)) && (!alo.is_none()) && (alo < 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + 1), None)
            } else {
                s1
            }
        } else if (op == "l.le") {
            let s1 = if (al_truthy(&(av)) && (!bhi.is_none())) {
                xa_air_opt_l_dp_srng_tighten(srng, av, None, bhi)
            } else {
                srng
            };
            if (al_truthy(&(bv)) && (!alo.is_none())) {
                xa_air_opt_l_dp_srng_tighten(s1, bv, alo, None)
            } else {
                s1
            }
        } else if (op == "l.gt") {
            xa_air_opt_l_dp_srng_edge(vec!["l.lt", b, a], true, valtbl, srng)
        } else if (op == "l.ge") {
            xa_air_opt_l_dp_srng_edge(vec!["l.le", b, a], true, valtbl, srng)
        } else if (op == "l.ult") {
            let s1 = if (al_truthy(&(av)) &&
                    (!blo.is_none()) &&
                    (blo >= 0) &&
                    (!bhi.is_none()) &&
                    (bhi >= 1) &&
                    (bhi <= 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(srng, av, 0, (bhi - 1))
            } else {
                srng
            };
            if (al_truthy(&(bv)) &&
                (!alo.is_none()) &&
                (alo >= 0) &&
                (!blo.is_none()) &&
                (blo >= 0) &&
                (alo < 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + 1), None)
            } else {
                s1
            }
        } else if (op == "l.ule") {
            let s1 = if (al_truthy(&(av)) &&
                    (!blo.is_none()) &&
                    (blo >= 0) &&
                    (!bhi.is_none()) &&
                    (bhi >= 0) &&
                    (bhi <= 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(srng, av, 0, bhi)
            } else {
                srng
            };
            if (al_truthy(&(bv)) && (!alo.is_none()) && (alo >= 0) && (!blo.is_none()) && (blo >= 0)) {
                xa_air_opt_l_dp_srng_tighten(s1, bv, alo, None)
            } else {
                s1
            }
        } else if (op == "l.ugt") {
            let s1 = if (al_truthy(&(bv)) &&
                    (!alo.is_none()) &&
                    (alo >= 0) &&
                    (!ahi.is_none()) &&
                    (ahi >= 1) &&
                    (ahi <= 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(srng, bv, 0, (ahi - 1))
            } else {
                srng
            };
            if (al_truthy(&(av)) &&
                (!alo.is_none()) &&
                (alo >= 0) &&
                (!blo.is_none()) &&
                (blo >= 0) &&
                (blo < 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(s1, av, (blo + 1), None)
            } else {
                s1
            }
        } else if (op == "l.uge") {
            let s1 = if (al_truthy(&(bv)) &&
                    (!alo.is_none()) &&
                    (alo >= 0) &&
                    (!ahi.is_none()) &&
                    (ahi >= 0) &&
                    (ahi <= 9223372036854775807)) {
                xa_air_opt_l_dp_srng_tighten(srng, bv, 0, ahi)
            } else {
                srng
            };
            if (al_truthy(&(av)) && (!alo.is_none()) && (alo >= 0) && (!blo.is_none()) && (blo >= 0)) {
                xa_air_opt_l_dp_srng_tighten(s1, av, blo, None)
            } else {
                s1
            }
        } else if (op == "l.eq") {
            let s1 = if (al_truthy(&(av)) && (!rb.is_none())) {
                xa_air_opt_l_dp_srng_tighten(srng, av, blo, bhi)
            } else {
                srng
            };
            if (al_truthy(&(bv)) && (!ra.is_none())) {
                xa_air_opt_l_dp_srng_tighten(s1, bv, alo, ahi)
            } else {
                s1
            }
        } else {
            srng
        }
    }
}

/// Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`.
// local
fn xa_air_opt_l_dp_sub_key(args: Val) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
        let k = xa_air_v_op_arg1(nth(1, args));
        if (al_truthy(&(xa_air_opt_kb_word_p(k))) && (k > -9223372036854775808)) {
            concat((0 - k).to_string(), ":", xa_air_v_op_arg1(head(args)))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge).
// local
fn xa_air_opt_l_dp_all_entry_or_be_p(ps: Val, from_b: Val, tid: Val, idom: Val) -> Val {
    if ps.is_none() {
        true
    } else if ((head(ps) == from_b) || al_truthy(&(xa_air_v_dom_p(tid, head(ps), idom)))) {
        xa_air_opt_l_dp_all_entry_or_be_p(tail(ps), from_b, tid, idom)
    } else {
        None
    }
}

/// True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`.
pub fn xa_air_opt_l_dp_loop_entry_p(from_b: Val, tid: Val, preds_m: Val, idom: Val) -> Val {
    if (idom.get(tid) == from_b) {
        {
            let ps = preds_m.get(tid);
            if pairp(ps) {
                if (!(al_truthy(&(xa_air_v_dom_p(tid, from_b, idom))))) {
                    xa_air_opt_l_dp_all_entry_or_be_p(ps, from_b, tid, idom)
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

/// Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
/// and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
pub fn xa_air_opt_l_dp_insts(insts: Vec<Val>, i: i64, n: i64, st: Val, gsubst: Val, valtbl: Val, no_tc_p: Val, blocks: Val, shl3_bad: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            st,
            gsubst,
            chg,
            shl3_bad
        ]
    } else {
        let lsubst = al_at(st, 0);
        let ubnd = al_at(st, 1);
        let zext32 = al_at(st, 2);
        let add1 = al_at(st, 3);
        let ptr_m = al_at(st, 4);
        let add_m = al_at(st, 5);
        let cmp_m = al_at(st, 6);
        let srng = al_at(st, 7);
        let orig = al_vec_ref(insts, i);
        let ins = xa_air_opt_l_dp_subst_inst(orig, gsubst, lsubst);
        let sub_chg = (if al_truthy(&(chg)) { chg } else { (!(al_eq(orig, ins))) });
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty0 = (if al_truthy(&(one)) { xa_air_v_param_type(head(dsts)) } else { "" });
        let dty = (if stringp(dty0) { dty0 } else { dty0.to_string() });
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let facts = xa_air_inst_facts(ins);
        let has_ptr = (ptr_m.len() > 0);
        let has_add = (add_m.len() > 0);
        let keep_ptr = if (al_truthy(&(has_ptr)) || al_truthy(&(has_add))) {
            xa_air_opt_l_dp_noncall_nogc_p(op, attrs)
        } else {
            true
        };
        let keep_add = if al_truthy(&(keep_ptr)) {
            keep_ptr
        } else {
            (if al_truthy(&(no_tc_p)) { xa_air_opt_l_dp_nogc_call_p(op, attrs) } else { None })
        };
        let ptr_m0a = if ((!al_truthy(&(has_ptr))) || al_truthy(&(keep_ptr))) {
            ptr_m
        } else {
            xa_air_opt_dp_keep_ptr_inv2(ptr_m)
        };
        let ref_src = (if (al_truthy(&(one)) &&
            (op == "h.refine") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { xa_air_v_op_arg1(head(args)) } else { (if (al_truthy(&(one)) &&
            (dty == "val") &&
            (op == "call.rt") &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            al_truthy(&({
                let rtn = xa_air_v_callee_name(args);
                al_or(
                    xa_air_opt_dp_len_pres_rt_p(rtn),
                    || (
                        ((rtn == "rt_fbip_vec_set") || (rtn == "rt_b_vec_set")) &&
                        ptr_m0a.contains_key(concat("s104:", xa_air_opt_dp_ref_get(xa_air_v_op_arg1(nth(1, args)), ptr_m0a)))
                    )
                )
            }))) { xa_air_v_op_arg1(nth(1, args)) } else { None }) });
        let ptr_m0 = if ref_src.is_none() {
            ptr_m0a
        } else {
            {
                let p0 = map_put(ptr_m0a, concat("ref:", d0), xa_air_opt_dp_ref_get(ref_src, ptr_m0a));
                let lb = (if (op == "h.refine") { ptr_m0a.get(concat("lbv:", ref_src)) } else { None });
                if lb.is_none() {
                    p0
                } else {
                    map_put(p0, concat("lbv:", d0), lb)
                }
            }
        };
        let add_m0 = if ((!al_truthy(&(has_add))) || al_truthy(&(keep_add))) {
            add_m
        } else {
            xa_air_opt_dp_keep_vl(add_m)
        };
        let srng1 = if (al_truthy(&(one)) && (dty == "i64")) {
            xa_air_opt_l_dp_srng_inst(d0, op, args, valtbl, srng)
        } else {
            srng
        };
        let dp_ex = if (al_truthy(&(one)) && (dty == "i64")) {
            xa_air_opt_dp_track_i64(d0, op, args, valtbl, ptr_m0, srng1)
        } else {
            None
        };
        let ptr_m1a = (if dp_ex.is_none() { ptr_m0 } else { head(dp_ex) });
        let ptr_m1 = if al_truthy(&(one)) {
            xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, ptr_m1a)
        } else {
            ptr_m1a
        };
        let srng2 = (if dp_ex.is_none() { srng1 } else { tail(dp_ex) });
        let fsub = xa_air_opt_dp_fast_sub(one, op, dty, args, facts, attrs, valtbl, ptr_m1, add_m0);
        let keep_acc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        if (!fsub.is_none()) {
            let ft = head(fsub);
            let fv = tail(fsub);
            if al_eq(ft, sym("imm")) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, map_put(srng2, d0, cons(fv, fv))], map_put(gsubst, d0, vec![sym("imm-i"), fv]), valtbl, no_tc_p, blocks, shl3_bad, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else if al_eq(ft, sym("hit")) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2], map_put(gsubst, d0, vec![sym("var"), fv]), valtbl, no_tc_p, blocks, shl3_bad, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, map_put(add_m0, fv, d0), cmp_m, srng2], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
            }
        } else if (al_truthy(&(one)) &&
            (op == "l.i64.to.ptr") &&
            (dty == "ptr") &&
            facts.is_none() &&
            attrs.is_none() &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            let pk = concat("pfi:", xa_air_v_op_arg1(head(args)));
            let hit = ptr_m1.get(pk);
            if (!hit.is_none()) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng], map_put(gsubst, d0, vec![sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, map_put(ptr_m1, pk, d0), add_m0, cmp_m, srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
            }
        } else if (al_truthy(&(one)) &&
            (op == "l.ptr.add") &&
            (dty == "ptr") &&
            facts.is_none() &&
            attrs.is_none()) {
            let pk = xa_air_opt_l_dp_ptr_key(args);
            let hit = (if pk.is_none() { None } else { ptr_m1.get(pk) });
            if (!hit.is_none()) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng], map_put(gsubst, d0, vec![sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![
                    lsubst,
                    ubnd,
                    zext32,
                    add1,
                    (if pk.is_none() { ptr_m1 } else { map_put(ptr_m1, pk, d0) }),
                    add_m0,
                    cmp_m,
                    srng
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
            }
        } else if (al_truthy(&(one)) &&
            ((op == "l.add") || (op == "l.sub")) &&
            (dty == "i64") &&
            facts.is_none() &&
            attrs.is_none()) {
            let ak = (if (op == "l.add") { xa_air_opt_l_dp_add_key(args) } else { xa_air_opt_l_dp_sub_key(args) });
            let hit = (if ak.is_none() { None } else { add_m0.get(ak) });
            if (!hit.is_none()) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2], map_put(gsubst, d0, vec![sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                let am = if (op == "l.add") {
                    xa_air_opt_l_dp_add_meta(d0, args, ubnd, zext32, add1)
                } else {
                    cons(ubnd, add1)
                };
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![
                    lsubst,
                    head(am),
                    zext32,
                    tail(am),
                    ptr_m1,
                    (if ak.is_none() { add_m0 } else { map_put(add_m0, ak, d0) }),
                    cmp_m,
                    srng2
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
            }
        } else if (al_truthy(&(one)) &&
            (dty == "i64") &&
            al_truthy(&(xa_air_opt_l_dp_u32_op_p(op, args, valtbl)))) {
            xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, map_put(zext32, d0, true), add1, ptr_m1, add_m0, cmp_m, srng2], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        } else if (al_truthy(&(one)) && (dty == "b1") && pairp(args) && pairp(tail(args))) {
            let a0 = head(args);
            let a1 = nth(1, args);
            let ub_hit = if (ubnd.len() > 0) {
                if ((op == "l.ugt") || (op == "l.ule")) {
                    if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                        if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) {
                            {
                                let u = ubnd.get(xa_air_v_op_arg1(a0));
                                let m = xa_air_v_op_arg1(a1);
                                ((!u.is_none()) && (numberp(m) && ((!f64p(m)) && (m >= u))))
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
            let i64_cmp = if (!al_truthy(&(ub_hit))) {
                if al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) {
                    if al_truthy(&(xa_air_opt_l_cmp_op_p(op))) {
                        if al_truthy(&(xa_air_opt_l_dp_i64_op_p(a0, valtbl))) {
                            xa_air_opt_l_dp_i64_op_p(a1, valtbl)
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
            let sev0 = if (al_truthy(&(i64_cmp)) &&
                    ((srng.len() > 0) ||
                        (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))))) {
                xa_air_opt_l_dp_eval_srng_cmp(op, a0, a1, srng)
            } else {
                None
            };
            let sev = (if (!sev0.is_none()) { sev0 } else { (if (al_truthy(&(i64_cmp)) &&
                (op == "l.ult") &&
                al_truthy(&(xa_air_opt_dp_eval_rel_ult(a0, a1, ptr_m1)))) { sym("true") } else { (if (al_truthy(&(i64_cmp)) &&
                (op == "l.ult") &&
                (srng.len() > 0) &&
                al_truthy(&(xa_air_dp_ult_nonneg_add_p(a0, a1, srng, blocks, valtbl)))) { sym("false") } else { None }) }) });
            let shl3_p = if (al_truthy(&(ub_hit)) || (!sev.is_none())) {
                cons(shl3_bad, None)
            } else {
                xa_air_opt_dp_cmp_shl3_lazy(op, a0, a1, attrs, ptr_m1, blocks, shl3_bad)
            };
            let shl3_bad1 = head(shl3_p);
            let shl3_rw = tail(shl3_p);
            if al_truthy(&(ub_hit)) {
                let truth = (op == "l.ule");
                let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth);
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![
                    lsubst,
                    ubnd,
                    zext32,
                    add1,
                    ptr_m1,
                    add_m0,
                    map_put(cmp_m, d0, cons(sym("const"), truth)),
                    srng
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else if (!sev.is_none()) {
                let truth = al_eq(sev, sym("true"));
                let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth);
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![
                    lsubst,
                    ubnd,
                    zext32,
                    add1,
                    ptr_m1,
                    add_m0,
                    map_put(cmp_m, d0, cons(sym("const"), truth)),
                    srng
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else if (!shl3_rw.is_none()) {
                let nins = xa_air_mk_inst(
                    dsts,
                    nth(0, shl3_rw),
                    vec![nth(1, shl3_rw), nth(2, shl3_rw)],
                    facts,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, shl3_rw), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else if ((add1.len() > 0) &&
                ((op == "l.ge") || (op == "l.lt")) &&
                attrs.is_none() &&
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                add1.contains_key(xa_air_v_op_arg1(a1))) {
                let yv = add1.get(xa_air_v_op_arg1(a1));
                let nop = (if (op == "l.ge") { "l.gt" } else { "l.le" });
                let nins = xa_air_mk_inst(dsts, nop, vec![a0, vec![sym("var"), yv]], facts, xa_air_inst_src(ins), attrs);
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![
                    lsubst,
                    ubnd,
                    zext32,
                    add1,
                    ptr_m1,
                    add_m0,
                    map_put(cmp_m, d0, vec![nop, a0, vec![sym("var"), yv]]),
                    srng
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else if al_truthy(&(i64_cmp)) {
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, vec![op, a0, a1]), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, keep_acc, sub_chg)
            } else {
                let st1 = if (al_eq(ptr_m1, ptr_m) && al_eq(add_m0, add_m) && al_eq(srng2, srng)) {
                    st
                } else {
                    vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2]
                };
                xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, st1, gsubst, valtbl, no_tc_p, blocks, shl3_bad1, keep_acc, sub_chg)
            }
        } else {
            let st1 = if (al_eq(ptr_m1, ptr_m) && al_eq(add_m0, add_m) && al_eq(srng2, srng)) {
                st
            } else {
                vec![lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2]
            };
            xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, st1, gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        }
    }
}

/// Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments.
pub fn xa_air_opt_l_dp_subst_bref(bref: Val, from: Val, rep: Val) -> Val {
    if (from.is_none() ||
        (!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))) ||
        xa_air_v_op_arg2(bref).is_none()) {
        bref
    } else {
        let sm = map_put(HashMap::new(), from, rep);
        let oargs = xa_air_v_op_arg2(bref);
        let nargs = xa_air_opt_subst_ops(oargs, sm, None);
        if (nargs == oargs) {
            bref
        } else {
            vec![sym("blk-ref"), xa_air_v_op_arg1(bref), nargs]
        }
    }
}

/// Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
/// or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
pub fn xa_air_opt_l_dp_push_edge(from_b: Val, bref: Val, cfg: Val, st: Val, in_m: Val) -> Val {
    let blocks = al_at(cfg, 0);
    let blkidx = al_at(cfg, 1);
    let pred_cnt = al_at(cfg, 2);
    let preds_m = al_at(cfg, 3);
    let idom = al_at(cfg, 4);
    let has_hnd = al_at(cfg, 7);
    let tname = xa_air_v_op_arg1(bref);
    let tid = blkidx.get(tname);
    let pc = (if tid.is_none() { None } else { pred_cnt.get(tid) });
    if ((!pc.is_none()) &&
        (pc == 1) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")))))) {
        let ps = xa_air_blk_params(al_vec_ref(blocks, tid));
        let ea = xa_air_v_op_arg2(bref);
        let st1 = if (pairp(ps) && pairp(ea)) {
            {
                let pm1 = xa_air_opt_dp_bind_rel(ps, ea, 0, None, tname, blocks, al_at(st, 4), al_at(st, 4));
                let sr1 = xa_air_opt_l_dp_bind_params(ps, ea, al_at(st, 7), al_at(st, 7));
                vec_set((if al_eq(pm1, al_at(st, 4)) { st } else { vec_set(st, 4, pm1) }), 7, sr1)
            }
        } else {
            st
        };
        map_put(in_m, tid, st1)
    } else if ((!al_truthy(&(has_hnd))) &&
        (!tid.is_none()) &&
        (tid > 0) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))))) &&
        al_truthy(&(xa_air_opt_l_dp_loop_entry_p(from_b, tid, preds_m, idom)))) {
        let pst = xa_air_opt_l_dp_pure_st(st, al_at(cfg, 9));
        let ps = xa_air_blk_params(al_vec_ref(blocks, tid));
        let ea = xa_air_v_op_arg2(bref);
        let bps = xa_air_opt_l_dp_back_preds(preds_m.get(tid), from_b, None);
        let pm1 = if (pairp(ps) && pairp(ea) && pairp(bps)) {
            xa_air_opt_dp_bind_rel(ps, ea, 0, bps, tname, blocks, al_at(pst, 4), al_at(pst, 4))
        } else {
            al_at(pst, 4)
        };
        let lsrng = xa_air_opt_l_dp_loop_srng(from_b, tid, cfg, al_at(pst, 7), al_at(pst, 6));
        map_put(in_m, tid, vec_set((if al_eq(pm1, al_at(pst, 4)) { pst } else { vec_set(pst, 4, pm1) }), 7, lsrng))
    } else {
        in_m
    }
}

/// O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`.
// local
fn xa_air_opt_l_dp_edge_wants_p(from_b: Val, bref: Val, cfg: Val) -> bool {
    let tid = (al_at(cfg, 1)).get(xa_air_v_op_arg1(bref));
    let pc = (if tid.is_none() { None } else { (al_at(cfg, 2)).get(tid) });
    (
        (!tid.is_none()) &&
        (
            (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(al_at(cfg, 0), tid)), "handler"))))) &&
            (
                ((!pc.is_none()) && (pc == 1)) ||
                ((!(al_truthy(&(al_at(cfg, 7))))) && ((tid > 0) && ((al_at(cfg, 4)).get(tid) == from_b)))
            )
        )
    )
}

/// Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
/// and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
pub fn xa_air_opt_l_dp_term(from_b: Val, term0: Val, st: Val, gsubst: Val, cfg: Val, in_m: Val) -> Val {
    if term0.is_none() {
        vec![term0, in_m, None]
    } else {
        let lsubst = al_at(st, 0);
        let srng = al_at(st, 7);
        let valtbl = al_at(cfg, 5);
        let rpo_pos = al_at(cfg, 6);
        let term = xa_air_opt_l_dp_subst_term(term0, gsubst, lsubst);
        let op = xa_air_term_op(term).to_string();
        let args = xa_air_term_args(term);
        let tchg0 = (!(al_eq(term, term0)));
        if ((op == "jump") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))) {
            vec![term, xa_air_opt_l_dp_push_edge(from_b, head(args), cfg, st, in_m), tchg0]
        } else if ((op == "br") &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args))) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref"))) {
            let cn = xa_air_v_op_arg1(head(args));
            let cinfo = (al_at(st, 6)).get(cn);
            let tref = nth(1, args);
            let fref = nth(2, args);
            let tn = xa_air_v_op_arg1(tref);
            let fn_ = xa_air_v_op_arg1(fref);
            if (pairp(cinfo) && al_eq(head(cinfo), sym("const"))) {
                let picked = (if al_truthy(&(tail(cinfo))) { tref } else { fref });
                let nt = xa_air_mk_term("jump", vec![picked], xa_air_term_src(term), xa_air_term_attrs(term));
                vec![nt, xa_air_opt_l_dp_push_edge(from_b, picked, cfg, st, in_m), true]
            } else if (tn == fn_) {
                if (xa_air_v_op_arg2(tref) == xa_air_v_op_arg2(fref)) {
                    let nt = xa_air_mk_term("jump", vec![tref], xa_air_term_src(term), xa_air_term_attrs(term));
                    vec![nt, xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st, in_m), true]
                } else {
                    vec![term, xa_air_opt_l_dp_push_edge(from_b, vec![sym("blk-ref"), tn, None], cfg, st, in_m), tchg0]
                }
            } else if (pairp(cinfo) && ((head(cinfo) == "l.eq") || (head(cinfo) == "l.ne"))) {
                let eq_on_true = (head(cinfo) == "l.eq");
                let ep = xa_air_opt_l_dp_eq_pair(nth(1, cinfo), nth(2, cinfo), valtbl, rpo_pos);
                let ntref = if (al_truthy(&(eq_on_true)) && (!ep.is_none())) {
                    xa_air_opt_l_dp_subst_bref(tref, head(ep), tail(ep))
                } else {
                    tref
                };
                let nfref = if ((!al_truthy(&(eq_on_true))) && (!ep.is_none())) {
                    xa_air_opt_l_dp_subst_bref(fref, head(ep), tail(ep))
                } else {
                    fref
                };
                let nt = if (al_eq(ntref, tref) && al_eq(nfref, fref)) {
                    term
                } else {
                    xa_air_mk_term("br", vec![head(args), ntref, nfref], xa_air_term_src(term), xa_air_term_attrs(term))
                };
                let wt = xa_air_opt_l_dp_edge_wants_p(from_b, ntref, cfg);
                let wf = xa_air_opt_l_dp_edge_wants_p(from_b, nfref, cfg);
                let pm104 = if ((al_truthy(&(wt)) && al_truthy(&(eq_on_true))) ||
                        (al_truthy(&(wf)) && (!al_truthy(&(eq_on_true))))) {
                    xa_air_opt_dp_sub104_edge(cinfo, al_at(st, 4))
                } else {
                    al_at(st, 4)
                };
                let in1 = if (!al_truthy(&(wt))) {
                    in_m
                } else {
                    {
                        let sr_t = xa_air_opt_l_dp_srng_edge_shl(cinfo, true, valtbl, al_at(st, 4), srng);
                        let s0 = vec_set(vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), true))), 7, sr_t);
                        let st_t0 = if (al_truthy(&(eq_on_true)) && (!(al_eq(pm104, al_at(st, 4))))) {
                            vec_set(s0, 4, pm104)
                        } else {
                            s0
                        };
                        let st_t = if (al_truthy(&(eq_on_true)) && (!ep.is_none())) {
                            vec_set(st_t0, 0, map_put(lsubst, head(ep), tail(ep)))
                        } else {
                            st_t0
                        };
                        xa_air_opt_l_dp_push_edge(from_b, ntref, cfg, st_t, in_m)
                    }
                };
                let in2 = if (!al_truthy(&(wf))) {
                    in1
                } else {
                    {
                        let sr_f = xa_air_opt_l_dp_srng_edge_shl(cinfo, None, valtbl, al_at(st, 4), srng);
                        let s0 = vec_set(vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), None))), 7, sr_f);
                        let st_f0 = if ((!al_truthy(&(eq_on_true))) && (!(al_eq(pm104, al_at(st, 4))))) {
                            vec_set(s0, 4, pm104)
                        } else {
                            s0
                        };
                        let st_f = if ((!al_truthy(&(eq_on_true))) && (!ep.is_none())) {
                            vec_set(st_f0, 0, map_put(lsubst, head(ep), tail(ep)))
                        } else {
                            st_f0
                        };
                        xa_air_opt_l_dp_push_edge(from_b, nfref, cfg, st_f, in1)
                    }
                };
                vec![nt, in2, (if al_truthy(&(tchg0)) { tchg0 } else { (!(al_eq(nt, term))) })]
            } else if pairp(cinfo) {
                let wt = xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg);
                let wf = xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg);
                let in1 = if (!al_truthy(&(wt))) {
                    in_m
                } else {
                    {
                        let sr_t = xa_air_opt_l_dp_srng_edge_shl(cinfo, true, valtbl, al_at(st, 4), srng);
                        let pm_t = xa_air_opt_dp_rel_edge(cinfo, true, al_at(st, 4), sr_t);
                        let ub_t = if (((head(cinfo) == "l.ult") || (head(cinfo) == "l.ule")) &&
                                al_eq(xa_air_v_op_tag(nth(1, cinfo)), sym("var")) &&
                                al_eq(xa_air_v_op_tag(nth(2, cinfo)), sym("imm-i")) &&
                                al_truthy(&(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(nth(1, cinfo)), valtbl)))) {
                            {
                                let vn = xa_air_v_op_arg1(nth(1, cinfo));
                                let k = xa_air_v_op_arg1(nth(2, cinfo));
                                let u = (if ((head(cinfo) == "l.ult") && numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 4294967295)) { (k - 1) } else { (if ((head(cinfo) == "l.ule") && numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 4294967294)) { k } else { -1 }) });
                                if (u >= 0) {
                                    map_put(al_at(st, 1), vn, u)
                                } else {
                                    al_at(st, 1)
                                }
                            }
                        } else {
                            al_at(st, 1)
                        };
                        let st_t = vec![
                            al_at(st, 0),
                            ub_t,
                            al_at(st, 2),
                            al_at(st, 3),
                            pm_t,
                            al_at(st, 5),
                            map_put(al_at(st, 6), cn, cons(sym("const"), true)),
                            sr_t
                        ];
                        xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st_t, in_m)
                    }
                };
                let in2 = if (!al_truthy(&(wf))) {
                    in1
                } else {
                    {
                        let sr_f = xa_air_opt_l_dp_srng_edge_shl(cinfo, None, valtbl, al_at(st, 4), srng);
                        let pm_f = xa_air_opt_dp_rel_edge(cinfo, None, al_at(st, 4), sr_f);
                        let st_f = vec![
                            al_at(st, 0),
                            al_at(st, 1),
                            al_at(st, 2),
                            al_at(st, 3),
                            pm_f,
                            al_at(st, 5),
                            map_put(al_at(st, 6), cn, cons(sym("const"), None)),
                            sr_f
                        ];
                        xa_air_opt_l_dp_push_edge(from_b, fref, cfg, st_f, in1)
                    }
                };
                vec![term, in2, tchg0]
            } else {
                let in1 = if (!(al_truthy(&(xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg))))) {
                    in_m
                } else {
                    xa_air_opt_l_dp_push_edge(from_b, tref, cfg, vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), true))), in_m)
                };
                let in2 = if (!(al_truthy(&(xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg))))) {
                    in1
                } else {
                    xa_air_opt_l_dp_push_edge(from_b, fref, cfg, vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), None))), in1)
                };
                vec![term, in2, tchg0]
            }
        } else {
            vec![term, in_m, tchg0]
        }
    }
}

/// RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`.
pub fn xa_air_opt_l_dp_rpo(rpo: Val, cfg: Val, in_m: Val, exit_m: Val, pure_m: Val, gsubst: Val, edits: Val, cfg_chg: Val, shl3_bad: Val) -> Val {
    if rpo.is_none() {
        vec![edits, cfg_chg]
    } else {
        let b = head(rpo);
        let blocks = al_at(cfg, 0);
        let idom = al_at(cfg, 4);
        let valtbl = al_at(cfg, 5);
        let no_tc_p = al_at(cfg, 8);
        let blk = al_vec_ref(blocks, b);
        let st00 = in_m.get(b);
        let id0 = if (st00.is_none() &&
                (b > 0) &&
                (!(al_truthy(&(al_at(cfg, 7))))) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))))) {
            idom.get(b)
        } else {
            None
        };
        let pst = (if id0.is_none() { None } else { exit_m.get(id0) });
        let st_p0 = (if pst.is_none() { None } else { pure_m.get(id0) });
        let st_p = if (pst.is_none() || (!st_p0.is_none())) {
            st_p0
        } else {
            xa_air_opt_l_dp_pure_st(pst, al_at(cfg, 9))
        };
        let pure_m1 = (if ((!pst.is_none()) && st_p0.is_none()) { map_put(pure_m, id0, st_p) } else { pure_m });
        let st0 = (if (!st00.is_none()) { st00 } else { (if (!st_p.is_none()) { {
            let bps = xa_air_blk_params(blk);
            let ps = (if bps.is_none() { None } else { (al_at(cfg, 3)).get(b) });
            let pc = (if ps.is_none() { None } else { (al_at(cfg, 2)).get(b) });
            let pm1 = if (pairp(bps) && pairp(ps) && (!pc.is_none()) && (pc == xa_list_len(ps))) {
                xa_air_opt_dp_join_refs(
                    bps,
                    0,
                    ps,
                    xa_air_blk_name(blk),
                    blocks,
                    exit_m,
                    al_at(st_p, 4),
                    al_at(st_p, 5)
                )
            } else {
                al_at(st_p, 4)
            };
            if al_eq(pm1, al_at(st_p, 4)) {
                st_p
            } else {
                vec_set(st_p, 4, pm1)
            }
        } } else { xa_air_opt_l_dp_empty_st() }) });
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_opt_l_dp_insts(insts, 0, insts.len(), st0, gsubst, valtbl, no_tc_p, blocks, shl3_bad, None, None);
        let st1 = nth(1, ir);
        let gsubst1 = nth(2, ir);
        let tr = xa_air_opt_l_dp_term(b, xa_air_blk_term(blk), st1, gsubst1, cfg, in_m);
        let bchg = al_or(nth(3, ir), || nth(2, tr));
        let nt = nth(0, tr);
        let fc = (
            (!xa_air_blk_term(blk).is_none()) &&
            (!(xa_air_term_op(xa_air_blk_term(blk)).to_string() == xa_air_term_op(nt).to_string()))
        );
        let nedits = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nt,
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_opt_l_dp_rpo(tail(rpo), cfg, nth(1, tr), map_put(exit_m, b, st1), pure_m1, gsubst1, nedits, (if al_truthy(&(cfg_chg)) { cfg_chg } else { fc }), nth(4, ir))
    }
}

/// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`.
pub fn xa_air_opt_l_dom_prop_core_rel(fn_: Val, rel_seed: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb == 0) ||
        ((nb == 1) && (xa_air_blk_insts(blocks[0]).len() < 2)) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-opt"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "no-tc"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "noguard")))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let has_hnd = (if (nb <= 1) { None } else { xa_air_opt_has_handler_p(blocks, 0, nb) });
        let pri = if (nb <= 1) {
            vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
        } else {
            xa_air_opt_blks_pri(blocks, blkidx)
        };
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let no_tc_p = xa_air_v_has_attr_p(attrs, "no-tc");
        let nogc_notc_p = (if al_truthy(&(no_tc_p)) { xa_air_opt_l_dp_fn_nogc_p(blocks, 0, nb) } else { None });
        let cfg = vec![blocks, blkidx, pred_cnt, preds_m, idom, valtbl, rpo_pos, has_hnd, no_tc_p, nogc_notc_p];
        let in0 = if rel_seed.is_none() {
            HashMap::new()
        } else {
            map_put(HashMap::new(), 0, vec_set(xa_air_opt_l_dp_empty_st(), 4, rel_seed))
        };
        let res = xa_air_opt_l_dp_rpo(rpo, cfg, in0, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, sym("unset"));
        let edits = nth(0, res);
        if (edits.len() == 0) {
            fn_
        } else {
            let nfn = xa_air_opt_rebuild_fn_bi(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None), blkidx);
            if al_truthy(&(nth(1, res))) {
                xa_air_opt_l_cfg_dce(nfn)
            } else {
                nfn
            }
        }
    }
}

/// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`).
pub fn xa_air_opt_l_dom_prop_core(fn_: Val) -> Val {
    xa_air_opt_l_dom_prop_core_rel(fn_, None)
}

/// (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.)
pub fn xa_air_opt_l_dom_prop_fn(fn_: Val) -> Val {
    xa_air_opt_l_norm_idx_fn(xa_air_opt_l_dom_prop_core(fn_))
}

/// True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
/// `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
pub fn xa_air_opt_tag0_i64_p(y: Val, fx: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_licm_var_p(y)))) {
        None
    } else {
        let op = xa_air_opt_loop_def_op(y, fx);
        let as_ = xa_air_opt_loop_def_args(y, fx);
        let n = xa_list_len(as_);
        if ((op == "l.val.bits") && (n == 1) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_))))) {
            xa_air_opt_tags_has_p(xa_air_opt_licm_facts_of(nth(1, nth(0, as_)), fx[2]), "fix")
        } else if ((op == "l.shl") && (n == 2)) {
            let k = xa_air_opt_loop_imm(nth(1, as_));
            (numberp(k) && ((k >= 3) && (k <= 60)))
        } else if ((op == "l.and") && (n == 2)) {
            let k1 = xa_air_opt_loop_imm(nth(1, as_));
            let k0 = xa_air_opt_loop_imm(nth(0, as_));
            ((numberp(k1) && (al_mod(k1, 8) == 0)) || (numberp(k0) && (al_mod(k0, 8) == 0)))
        } else {
            None
        }
    }
}

/// Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks.
pub fn xa_air_opt_low20(m: Val) -> Val {
    let r = al_mod(m, 1048576);
    if (r < 0) {
        (r + 1048576)
    } else {
        r
    }
}

/// True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
/// (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
/// so `(l.or x c) === (l.add x c)` with zero carry or overflow.
pub fn xa_air_opt_or_disjoint_p(x: Val, c: Val, fx: Val) -> Val {
    if ((!numberp(c)) || (c < 0) || (c >= 1048576) || (!al_truthy(&(xa_air_opt_licm_var_p(x))))) {
        None
    } else {
        let op = xa_air_opt_loop_def_op(x, fx);
        let args = xa_air_opt_loop_def_args(x, fx);
        let n = xa_list_len(args);
        let k1 = (if (n == 2) { xa_air_opt_loop_imm(nth(1, args)) } else { None });
        let k0 = (if (n == 2) { xa_air_opt_loop_imm(nth(0, args)) } else { None });
        if ((op == "l.shl") && numberp(k1) && (k1 >= 1) && (k1 <= 20)) {
            let extra = (if al_truthy(&(xa_air_opt_tag0_i64_p(nth(0, args), fx))) { 3 } else { 0 });
            let tz = al_wrap((k1 + extra));
            (c < al_wrap((1 << ((if (tz > 20) { 20 } else { tz }) & 63))))
        } else if ((op == "l.and") && numberp(k1)) {
            ((xa_air_opt_low20(k1) & c) == 0)
        } else if ((op == "l.and") && numberp(k0)) {
            ((xa_air_opt_low20(k0) & c) == 0)
        } else {
            None
        }
    }
}

/// True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`.
pub fn xa_air_ipa_fix_term_site_p(term: Val, cands: Val, caller_nm: Val) -> Val {
    if (!term.is_none()) {
        if (xa_air_term_op(term).to_string() == "tailcall") {
            {
                let targs = xa_air_term_args(term);
                if pairp(targs) {
                    if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) {
                        {
                            let cn = xa_air_v_op_arg1(head(targs)).to_string();
                            ((!(cn == caller_nm)) && cands.contains_key(cn))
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

/// Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`.
pub fn xa_air_ipa_fix_rw_term(term: Val, caller_nm: Val, blks: Val, vt: Val, inc_m: Val, cands: Val, st: Val) -> Val {
    if (term.is_none() || (!(xa_air_term_op(term).to_string() == "tailcall"))) {
        vec![term, st, None]
    } else {
        let args = xa_air_term_args(term);
        let attrs = xa_air_term_attrs(term);
        let cn = if (pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "unique")))))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let ent = (if (cn.is_none() || (cn == caller_nm)) { None } else { cands.get(cn) });
        if ((!ent.is_none()) &&
            (xa_list_len(tail(args)) == xa_list_len(xa_air_fn_params(head(ent)))) &&
            al_truthy(&(xa_air_ipa_fix_args_ok_p(tail(args), 0, tail(ent), blks, vt, inc_m)))) {
            let cl_m = nth(0, st);
            let fm = nth(1, st);
            let clones = nth(2, st);
            let cnt = nth(3, st);
            let existing = cl_m.get(cn);
            if (!existing.is_none()) {
                vec![
                    xa_air_mk_term(
                        "tailcall",
                        cons(vec![sym("imm-sym"), existing], tail(args)),
                        xa_air_term_src(term),
                        attrs
                    ),
                    st,
                    true
                ]
            } else if (cnt >= 64) {
                vec![term, st, None]
            } else {
                let new_nm = xa_air_ipa_fix_fresh_name(cn, 0, fm);
                let cfn = xa_air_ipa_fix_make_clone(head(ent), tail(ent), new_nm);
                let nst = vec![map_put(cl_m, cn, new_nm), map_put(fm, new_nm, cfn), cons(cfn, clones), al_wrap((cnt + 1))];
                vec![
                    xa_air_mk_term(
                        "tailcall",
                        cons(vec![sym("imm-sym"), new_nm], tail(args)),
                        xa_air_term_src(term),
                        attrs
                    ),
                    nst,
                    true
                ]
            }
        } else {
            vec![term, st, None]
        }
    }
}

/// Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets.
// local
fn xa_air_opt_mtc_blks_ok(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, blkidx: Val, dk: Val, cname: Val, ni: i64, tcs: Val) -> Val {
    if (b >= nb) {
        if pairp(tcs) {
            cons(ni, tcs)
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let k = insts.len();
        let ni1 = al_wrap((ni + k));
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(tm)) });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tc_p = (
            ((top == "tailcall") || (top == "tailcall.u")) &&
            (
                pairp(tas) &&
                (
                    al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) &&
                    (!(xa_air_v_op_arg1(head(tas)).to_string() == cname))
                )
            )
        );
        let tm_ok = if (!tm.is_none()) {
            if al_truthy(&(xa_air_opt_h_inline_data_ok_p(tas, dk))) {
                if al_truthy(&(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))) {
                    if xa_air_term_attrs(tm).is_none() {
                        if (top == "jump") {
                            true
                        } else {
                            if (top == "br") {
                                true
                            } else {
                                if (top == "switch") {
                                    true
                                } else {
                                    al_or(
                                        xa_air_opt_nonuser_trap_p(top, tas),
                                        || if al_truthy(&(tc_p)) {
                                            tc_p
                                        } else {
                                            if (top == "ret") {
                                                (if (xa_list_len(tas) == 1) { xa_air_opt_licm_var_p(head(tas)) } else { None })
                                            } else {
                                                None
                                            }
                                        }
                                    )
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
        };
        if ((ni1 <= 16) &&
            al_truthy(&(tm_ok)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl))) &&
            al_truthy(&(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk)))) &&
            al_truthy(&(xa_air_opt_ll_insts_ok_p(insts, 0, k, valtbl, dk, cname, true)))) {
            xa_air_opt_mtc_blks_ok(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, dk, cname, ni1, if al_truthy(&(tc_p)) {
                cons(cons(b, xa_air_v_op_arg1(head(tas)).to_string()), tcs)
            } else {
                tcs
            })
        } else {
            None
        }
    }
}

/// Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts).
// local
fn xa_air_opt_mtc_cands(fns: Val, dk: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let attrs = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let size_p = al_or(xa_air_v_has_attr_p(attrs, "opt-size"), || xa_air_v_has_attr_p(attrs, "wasm-compact"));
        let ok0 = if (!al_truthy(&(size_p))) {
            if al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) {
                            if (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) {
                                if (xa_air_fn_caps(fn_) == 0) {
                                    if (nb >= 2) {
                                        if (nb <= 4) {
                                            if (xa_list_len(xa_air_blk_params(blocks[0])) == xa_list_len(xa_air_fn_params(fn_))) {
                                                xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn_))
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
        let r = if al_truthy(&(ok0)) {
            xa_air_opt_mtc_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), dk, nm, 0, None)
        } else {
            None
        };
        xa_air_opt_mtc_cands(tail(fns), dk, (if r.is_none() { acc } else { map_put(acc, nm, cons(fn_, tail(r))) }))
    }
}

/// True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists.
// local
fn xa_air_opt_mtc_back_ok_p(tcs: Val, caller_nm: Val, caller_params: Val, bblocks: Val, bvt: Val, hit: Val) -> Val {
    if tcs.is_none() {
        hit
    } else {
        let e = head(tcs);
        if (tail(e) == caller_nm) {
            let tas = xa_air_term_args(xa_air_blk_term(al_vec_ref(bblocks, head(e))));
            if al_truthy(&(xa_air_opt_ll_args_ok_p(tail(tas), caller_params, bvt, bblocks))) {
                xa_air_opt_mtc_back_ok_p(tail(tcs), caller_nm, caller_params, bblocks, bvt, true)
            } else {
                None
            }
        } else {
            xa_air_opt_mtc_back_ok_p(tail(tcs), caller_nm, caller_params, bblocks, bvt, hit)
        }
    }
}

/// Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`.
// local
fn xa_air_opt_mtc_clone_blks(cblocks: Vec<Val>, b: i64, nb: i64, vren: Val, bren: Val, caller_nm: Val, hdr_nm: Val, caller_params: Val, pfx: Val, call_src: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(cblocks, b);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
        let tas = xa_air_term_args(tm);
        let tsrc = {
            let s = xa_air_term_src(tm);
            if s.is_none() {
                call_src
            } else {
                s
            }
        };
        let insts0 = xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None);
        let back_p = (
            ((top == "tailcall") || (top == "tailcall.u")) &&
            (
                pairp(tas) &&
                (
                    al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(tas)).to_string() == caller_nm)
                )
            )
        );
        if al_truthy(&(back_p)) {
            let rargs = xa_air_opt_bw_ren_ops(tail(tas), vren, bren, None);
            let pa = xa_air_opt_ll_prep_args(
                rargs,
                caller_params,
                concat(pfx, concat("b", b.to_string())),
                0,
                tsrc,
                None,
                None
            );
            let insts1 = if tail(pa).is_none() {
                insts0
            } else {
                xa_air_opt_licm_vec_append(insts0, 0, insts0.len(), tail(pa), None)
            };
            let ntm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), hdr_nm, head(pa)]], tsrc, None);
            let nblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
                insts1,
                ntm,
                xa_air_blk_attrs(blk)
            );
            xa_air_opt_mtc_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, caller_nm, hdr_nm, caller_params, pfx, call_src, cons(nblk, acc))
        } else {
            let ntm = xa_air_opt_bw_ren_term(tm, vren, bren, "", None);
            let nblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
                insts0,
                ntm,
                xa_air_blk_attrs(blk)
            );
            xa_air_opt_mtc_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, caller_nm, hdr_nm, caller_params, pfx, call_src, cons(nblk, acc))
        }
    }
}

/// Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`.
// local
fn xa_air_opt_mtc_find_site(b: i64, nb: i64, anm: Val, arets: Val, aparams: Val, blocks: Vec<Val>, vt: Val, cands: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let top = if (tm.is_none() || (!xa_air_term_attrs(tm).is_none())) {
            ""
        } else {
            xa_air_opt_licm_opstr(xa_air_term_op(tm))
        };
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (((top == "tailcall") || (top == "tailcall.u")) &&
            pairp(tas) &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) {
            let bnm = xa_air_v_op_arg1(head(tas)).to_string();
            let ent = (if (bnm == anm) { None } else { cands.get(bnm) });
            let bfn = (if ent.is_none() { None } else { head(ent) });
            if ((!bfn.is_none()) &&
                (arets == xa_air_fn_rets(bfn)) &&
                (al_wrap((nb + xa_air_fn_blocks(bfn).len())) <= 160) &&
                al_truthy(&(xa_air_opt_ll_args_ok_p(tail(tas), xa_air_fn_params(bfn), vt, blocks))) &&
                al_truthy(&(xa_air_opt_mtc_back_ok_p(tail(ent), anm, aparams, xa_air_fn_blocks(bfn), xa_air_fn_valtbl(bfn), None)))) {
                cons(b, bfn)
            } else {
                xa_air_opt_mtc_find_site(al_wrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)
            }
        } else {
            xa_air_opt_mtc_find_site(al_wrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)
        }
    }
}

/// Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader.
// local
fn xa_air_opt_mtc_apply(fn_: Val, b: i64, bfn: Val) -> Val {
    let blocks0 = xa_air_fn_blocks(fn_);
    let nb0 = blocks0.len();
    let fn_pre = xa_air_opt_rebuild_fn(
        fn_,
        xa_air_list_to_vec(
            xa_air_opt_licm_entry_pre(
                xa_air_opt_licm_vec_to_list(blocks0, al_wrap((nb0 - 1)), None),
                None,
                xa_air_fn_blkidx(fn_),
                xa_air_fn_valtbl(fn_)
            )
        )
    );
    let blocks = xa_air_fn_blocks(fn_pre);
    let nb = blocks.len();
    let b1 = al_wrap((b + 1));
    let hdr_nm = xa_air_blk_name(blocks[1]);
    let pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(fn_pre), xa_air_fn_valtbl(fn_pre));
    let blk = al_vec_ref(blocks, b1);
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    let tsrc = xa_air_term_src(tm);
    let cblocks = xa_air_fn_blocks(bfn);
    let cnb = cblocks.len();
    let rm = xa_air_opt_ll_ren_maps(cblocks, 0, cnb, pfx, HashMap::new(), HashMap::new());
    let vren = head(rm);
    let bren = tail(rm);
    let centry = bren.get(xa_air_blk_name(cblocks[0]));
    let pa = xa_air_opt_ll_prep_args(tail(xa_air_term_args(tm)), xa_air_fn_params(bfn), pfx, 0, tsrc, None, None);
    let ninsts = if tail(pa).is_none() {
        insts
    } else {
        xa_air_opt_licm_vec_append(insts, 0, insts.len(), tail(pa), None)
    };
    let ntm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), centry, head(pa)]], tsrc, None);
    let nblk = xa_air_mk_blk(-1, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk));
    let cblks = xa_air_opt_mtc_clone_blks(cblocks, 0, cnb, vren, bren, xa_air_fn_name(fn_), hdr_nm, xa_air_fn_params(fn_), pfx, tsrc, None);
    xa_air_opt_ll_merge_eff(
        xa_air_opt_rebuild_fn(fn_pre, xa_air_opt_ll_splice_blks(blocks, 0, nb, b1, nblk, cblks, None)),
        bfn
    )
}

/// Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`.
// local
fn xa_air_opt_mtc_map_fns(fns: Val, cands: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let attrs = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let size_p = al_or(xa_air_v_has_attr_p(attrs, "opt-size"), || xa_air_v_has_attr_p(attrs, "wasm-compact"));
        let hit = if ((!al_truthy(&(size_p))) &&
                al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) &&
                (xa_air_fn_caps(fn_) == 0) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body"))))) &&
                (!(al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))))) &&
                (xa_list_len(xa_air_blk_params(blocks[0])) == xa_list_len(xa_air_fn_params(fn_)))) {
            xa_air_opt_mtc_find_site(0, nb, xa_air_fn_name(fn_), xa_air_fn_rets(fn_), xa_air_fn_params(fn_), blocks, xa_air_fn_valtbl(fn_), cands)
        } else {
            None
        };
        xa_air_opt_mtc_map_fns(tail(fns), cands, cons((if hit.is_none() { fn_ } else { xa_air_opt_mtc_apply(fn_, head(hit), tail(hit)) }), acc))
    }
}

/// Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops.
pub fn xa_air_opt_h_fuse_mutual_tc_fns(fns: Val, data_kinds: Val) -> Val {
    let dk = map_put(map_put(data_kinds, sym("trap-ok"), true), sym("rt-ok"), true);
    let cands = xa_air_opt_mtc_cands(fns, dk, HashMap::new());
    if (cands.len() == 0) {
        fns
    } else {
        xa_air_opt_mtc_map_fns(fns, cands, None)
    }
}

/// True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block).
// local
fn xa_air_lv_fs_has_lf_p(s: Val, i: i64, n: i64) -> Val {
    if (al_wrap((i + 3)) > n) {
        None
    } else if ((al_at(s, i) == 95) &&
        (al_at(s, al_wrap((i + 1))) == 108) &&
        (al_at(s, al_wrap((i + 2))) == 102)) {
        true
    } else {
        xa_air_lv_fs_has_lf_p(s, al_wrap((i + 1)), n)
    }
}

/// Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported.
// local
fn xa_air_lv_fs_vop(op: Val) -> Val {
    if (op == "l.fadd") {
        "v.add"
    } else if (op == "l.fsub") {
        "v.sub"
    } else if (op == "l.fmul") {
        "v.mul"
    } else if (op == "l.fdiv") {
        "v.div"
    } else if (op == "l.fmin") {
        "v.min"
    } else if (op == "l.fmax") {
        "v.max"
    } else if (op == "l.fsqrt") {
        "v.sqrt"
    } else {
        None
    }
}

/// Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil.
// local
fn xa_air_lv_fs_pidx(ps: Val, vnm: Val, i: i64) -> Val {
    if ps.is_none() {
        None
    } else if (xa_air_v_param_name(head(ps)) == vnm) {
        i
    } else {
        xa_air_lv_fs_pidx(tail(ps), vnm, al_wrap((i + 1)))
    }
}

/// True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant).
// local
fn xa_air_lv_fs_invs_ok_p(ps: Val, sargs: Val) -> Val {
    if (ps.is_none() && sargs.is_none()) {
        true
    } else if (ps.is_none() || sargs.is_none()) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(sargs)), sym("var")) &&
        (xa_air_v_op_arg1(head(sargs)) == xa_air_v_param_name(head(ps)))) {
        xa_air_lv_fs_invs_ok_p(tail(ps), tail(sargs))
    } else {
        None
    }
}

/// Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil.
// local
fn xa_air_lv_fs_check_f64(opnd: Val, bdefs: Val, hset: Val, vt: Val, invs: Val, inv_ord: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(opnd);
        if (!bdefs.get(nm).is_none()) {
            cons(invs, inv_ord)
        } else if (!hset.get(nm).is_none()) {
            None
        } else if (!((xa_air_v_op_type(opnd, vt)).to_string() == "f64")) {
            None
        } else if (!invs.get(nm).is_none()) {
            cons(invs, inv_ord)
        } else {
            cons(map_put(invs, nm, true), cons(nm, inv_ord))
        }
    }
}

/// Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
/// Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
// local
fn xa_air_lv_fs_scan_body(insts: Vec<Val>, i: i64, n: i64, iv_bits: Val, bdefs: Val, vt: Val, hset: Val, invs: Val, inv_ord: Val, nlds: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (ds.is_none() || pairp(tail(ds))) {
            None
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let dt = xa_air_v_param_type(head(ds)).to_string();
            if (i == al_wrap((n - 1))) {
                if ((op == "l.fcmp") &&
                    (nlds >= 1) &&
                    (xa_list_len(as_) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym"))) {
                    let pr = (xa_air_v_op_arg1(nth(0, as_))).to_string();
                    let r1 = if ((pr == "olt") || (pr == "ogt") || (pr == "oeq")) {
                        xa_air_lv_fs_check_f64(nth(1, as_), bdefs, hset, vt, invs, inv_ord)
                    } else {
                        None
                    };
                    let r2 = if r1.is_none() {
                        None
                    } else {
                        xa_air_lv_fs_check_f64(nth(2, as_), bdefs, hset, vt, head(r1), tail(r1))
                    };
                    if r2.is_none() {
                        None
                    } else {
                        vec![reverse(tail(r2)), dn, pr, nth(1, as_), nth(2, as_)]
                    }
                } else {
                    None
                }
            } else if ((op == "l.loadx") &&
                (dt == "f64") &&
                (xa_list_len(as_) == 5) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                (hset.get(xa_air_v_op_arg1(nth(1, as_)))).is_none() &&
                (bdefs.get(xa_air_v_op_arg1(nth(1, as_)))).is_none() &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(2, as_)) == iv_bits) &&
                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(3, as_)) == 1) &&
                al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(4, as_)) == 11)) {
                xa_air_lv_fs_scan_body(insts, al_wrap((i + 1)), n, iv_bits, map_put(bdefs, dn, true), vt, hset, invs, inv_ord, al_wrap((nlds + 1)))
            } else if ((dt == "f64") && (!xa_air_lv_fs_vop(op).is_none())) {
                let r1 = if pairp(as_) {
                    xa_air_lv_fs_check_f64(nth(0, as_), bdefs, hset, vt, invs, inv_ord)
                } else {
                    None
                };
                let r2 = (if r1.is_none() { None } else { (if (op == "l.fsqrt") { (if tail(as_).is_none() { r1 } else { None }) } else { (if (pairp(tail(as_)) && tail(tail(as_)).is_none()) { xa_air_lv_fs_check_f64(nth(1, as_), bdefs, hset, vt, head(r1), tail(r1)) } else { None }) }) });
                if r2.is_none() {
                    None
                } else {
                    xa_air_lv_fs_scan_body(insts, al_wrap((i + 1)), n, iv_bits, map_put(bdefs, dn, true), vt, hset, head(r2), tail(r2), nlds)
                }
            } else {
                None
            }
        }
    }
}

/// Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`.
// local
fn xa_air_lv_fs_find_preds(blocks: Vec<Val>, b: i64, nb: i64, tgt: Val, skip_bi: i64, cnt: i64, last: i64) -> Val {
    if (b >= nb) {
        cons(cnt, last)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let hit = if (!(b == skip_bi)) {
            (if (!tm.is_none()) { xa_air_pwf_names_blk_p(xa_air_term_args(tm), tgt) } else { None })
        } else {
            None
        };
        xa_air_lv_fs_find_preds(blocks, al_wrap((b + 1)), nb, tgt, skip_bi, (if al_truthy(&(hit)) { al_wrap((cnt + 1)) } else { cnt }), (if al_truthy(&(hit)) { b } else { last }))
    }
}

/// Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`.
// local
fn xa_air_lv_fs_step_ok_p(sblk: Val, hdr_nm: Val, hps: Val, iv_bits: Val) -> Val {
    let sis = xa_air_blk_insts(sblk);
    let stm = xa_air_blk_term(sblk);
    if (pairp(xa_air_blk_params(sblk)) ||
        (!(sis.len() == 2)) ||
        stm.is_none() ||
        (!(xa_air_term_op(stm).to_string() == "jump"))) {
        None
    } else {
        let i0 = sis[0];
        let i1 = sis[1];
        let d0 = (if pairp(xa_air_inst_dsts(i0)) { xa_air_v_dst_name(head(xa_air_inst_dsts(i0))) } else { None });
        let d1 = (if pairp(xa_air_inst_dsts(i1)) { xa_air_v_dst_name(head(xa_air_inst_dsts(i1))) } else { None });
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let bref = head(xa_air_term_args(stm));
        let bargs = xa_air_v_op_arg2(bref);
        if (xa_air_inst_op(i0).to_string() == "l.add") {
            if (xa_list_len(a0) == 2) {
                if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var")) {
                    if (xa_air_v_op_arg1(nth(0, a0)) == iv_bits) {
                        if al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) {
                            if (xa_air_v_op_arg1(nth(1, a0)) == 8) {
                                if (xa_air_inst_op(i1).to_string() == "l.fix.word") {
                                    if (xa_list_len(a1) == 1) {
                                        if al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) {
                                            if (xa_air_v_op_arg1(nth(0, a1)) == d0) {
                                                if (xa_air_v_op_arg1(bref) == hdr_nm) {
                                                    if pairp(bargs) {
                                                        if al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) {
                                                            if (xa_air_v_op_arg1(head(bargs)) == d1) {
                                                                xa_air_lv_fs_invs_ok_p(tail(hps), tail(bargs))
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
    }
}

/// Match a single versioned fast loop header `hbi`; returns spec list or nil.
// local
fn xa_air_lv_fs_match_hdr(blocks: Vec<Val>, hbi: i64, nb: i64, blkidx: Val, vt: Val) -> Val {
    let hblk = al_vec_ref(blocks, hbi);
    let hnm = xa_air_blk_name(hblk);
    let hps = xa_air_blk_params(hblk);
    let his = xa_air_blk_insts(hblk);
    let htm = xa_air_blk_term(hblk);
    if ((!(al_truthy(&(xa_air_lv_fs_has_lf_p(hnm, 0, hnm.len()))))) ||
        hps.is_none() ||
        (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_v_param_facts(head(hps)), "fix"))))) ||
        htm.is_none() ||
        (!(xa_air_term_op(htm).to_string() == "br")) ||
        (his.len() < 2) ||
        (his.len() > 3)) {
        None
    } else {
        let iv_nm = xa_air_v_param_name(head(hps));
        let hi0 = his[0];
        let hi_last = al_vec_ref(his, al_wrap((his.len() - 1)));
        let iv_bits = if ((xa_air_inst_op(hi0).to_string() == "l.val.bits") &&
                pairp(xa_air_inst_dsts(hi0)) &&
                pairp(xa_air_inst_args(hi0)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(hi0))), sym("var")) &&
                (xa_air_v_op_arg1(head(xa_air_inst_args(hi0))) == iv_nm)) {
            xa_air_v_dst_name(head(xa_air_inst_dsts(hi0)))
        } else {
            None
        };
        let lim_pair = if (his.len() == 3) {
            {
                let hi1 = his[1];
                if ((xa_air_inst_op(hi1).to_string() == "l.val.bits") &&
                    pairp(xa_air_inst_dsts(hi1)) &&
                    pairp(xa_air_inst_args(hi1)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(hi1))), sym("var"))) {
                    let pidx = xa_air_lv_fs_pidx(hps, xa_air_v_op_arg1(head(xa_air_inst_args(hi1))), 0);
                    if numberp(pidx) {
                        cons(xa_air_v_dst_name(head(xa_air_inst_dsts(hi1))), pidx)
                    } else {
                        cons(xa_air_v_dst_name(head(xa_air_inst_dsts(hi1))), head(xa_air_inst_args(hi1)))
                    }
                } else {
                    None
                }
            }
        } else {
            cons(None, None)
        };
        let la = xa_air_inst_args(hi_last);
        let c_nm = if pairp(xa_air_inst_dsts(hi_last)) {
            xa_air_v_dst_name(head(xa_air_inst_dsts(hi_last)))
        } else {
            None
        };
        let hta = xa_air_term_args(htm);
        let lt_ok = (
            (!iv_bits.is_none()) &&
            (
                (!lim_pair.is_none()) &&
                (
                    (xa_air_inst_op(hi_last).to_string() == "l.lt") &&
                    (
                        (xa_list_len(la) == 2) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(nth(0, la)) == iv_bits) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) &&
                                    (
                                        (head(lim_pair).is_none() || (xa_air_v_op_arg1(nth(1, la)) == head(lim_pair))) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, hta)), sym("var")) &&
                                            ((xa_air_v_op_arg1(nth(0, hta)) == c_nm) && (xa_air_v_op_arg2(nth(1, hta))).is_none())
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(lt_ok))) {
            None
        } else {
            let bbi = blkidx.get(xa_air_v_op_arg1(nth(1, hta)));
            let bblk = (if bbi.is_none() { None } else { al_vec_ref(blocks, bbi) });
            let btm = (if bblk.is_none() { None } else { xa_air_blk_term(bblk) });
            let hset = xa_air_opt_ll_ren_ps(hps, "", HashMap::new());
            if (bblk.is_none() ||
                pairp(xa_air_blk_params(bblk)) ||
                btm.is_none() ||
                (!(xa_air_term_op(btm).to_string() == "br")) ||
                (xa_air_blk_insts(bblk).len() > 24)) {
                None
            } else {
                let bta = xa_air_term_args(btm);
                let tbi = blkidx.get(xa_air_v_op_arg1(nth(1, bta)));
                let fbi = blkidx.get(xa_air_v_op_arg1(nth(2, bta)));
                let t_step = if (!tbi.is_none()) {
                    if (xa_air_v_op_arg2(nth(1, bta))).is_none() {
                        xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, tbi), hnm, hps, iv_bits)
                    } else {
                        None
                    }
                } else {
                    None
                };
                let f_step = if (!fbi.is_none()) {
                    if (xa_air_v_op_arg2(nth(2, bta))).is_none() {
                        xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, fbi), hnm, hps, iv_bits)
                    } else {
                        None
                    }
                } else {
                    None
                };
                let sbi = (if (al_truthy(&(f_step)) && (!al_truthy(&(t_step)))) { fbi } else { (if (al_truthy(&(t_step)) && (!al_truthy(&(f_step)))) { tbi } else { -1 }) });
                let exit_on_true = (if al_truthy(&(f_step)) { (!al_truthy(&(t_step))) } else { None });
                if (sbi < 0) {
                    None
                } else {
                    let pr = xa_air_lv_fs_find_preds(blocks, 0, nb, hnm, sbi, 0, -1);
                    let sc = if (head(pr) == 1) {
                        xa_air_lv_fs_scan_body(xa_air_blk_insts(bblk), 0, xa_air_blk_insts(bblk).len(), iv_bits, HashMap::new(), vt, hset, HashMap::new(), None, 0)
                    } else {
                        None
                    };
                    if ((!sc.is_none()) &&
                        al_eq(xa_air_v_op_tag(nth(0, bta)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, bta)) == nth(1, sc))) {
                        let hit_bi = (if al_truthy(&(exit_on_true)) { tbi } else { fbi });
                        let hit_blk = (if hit_bi.is_none() { None } else { al_vec_ref(blocks, hit_bi) });
                        let hit_tm = (if hit_blk.is_none() { None } else { xa_air_blk_term(hit_blk) });
                        let dir_ret = (
                            (!hit_blk.is_none()) &&
                            (
                                xa_air_blk_params(hit_blk).is_none() &&
                                (
                                    (xa_air_blk_insts(hit_blk).len() == 0) &&
                                    (
                                        (!hit_tm.is_none()) &&
                                        (
                                            (xa_air_term_op(hit_tm).to_string() == "ret") &&
                                            (
                                                xa_air_term_attrs(hit_tm).is_none() &&
                                                (
                                                    (xa_list_len(xa_air_term_args(hit_tm)) == 1) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(hit_tm))), sym("var")) &&
                                                        (xa_air_v_op_arg1(head(xa_air_term_args(hit_tm))) == iv_nm)
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        );
                        vec![hbi, bbi, tail(pr), nth(1, la), tail(lim_pair), exit_on_true, sc, dir_ret]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`.
// local
fn xa_air_lv_fs_emit_bcasts(invs: Val, pfx: Val, k: i64, acc: Val, vm: Val) -> Val {
    if invs.is_none() {
        cons(acc, vm)
    } else {
        let nm = head(invs);
        let vn = concat(pfx, concat("bc", k.to_string()));
        let vty = vec![sym("vec"), "f64", 2];
        let ins = xa_air_mk_inst(
            vec![vec![vn, vty]],
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], vec![sym("var"), nm]],
            None,
            None,
            None
        );
        xa_air_lv_fs_emit_bcasts(tail(invs), pfx, al_wrap((k + 1)), cons(ins, acc), map_put(vm, nm, vec![sym("var"), vn]))
    }
}

/// Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var.
// local
fn xa_air_lv_fs_emit_vbody(binsts: Vec<Val>, i: i64, n: i64, pfx: Val, off_nm: Val, vm: Val, acc: Val) -> Val {
    let ins = al_vec_ref(binsts, i);
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    let vty = vec![sym("vec"), "f64", 2];
    if (i == al_wrap((n - 1))) {
        let pr = (xa_air_v_op_arg1(nth(0, as_))).to_string();
        let va = vm.get(xa_air_v_op_arg1(nth(1, as_)));
        let vb = vm.get(xa_air_v_op_arg1(nth(2, as_)));
        let mnm = concat(pfx, "vm");
        let cmp = (if (pr == "olt") { xa_air_mk_inst(vec![vec![mnm, vty]], "v.cmpgt", vec![vb, va], None, None, None) } else { (if (pr == "ogt") { xa_air_mk_inst(vec![vec![mnm, vty]], "v.cmpgt", vec![va, vb], None, None, None) } else { xa_air_mk_inst(vec![vec![mnm, vty]], "v.cmpeq", vec![va, vb], None, None, None) }) });
        cons(cons(cmp, acc), mnm)
    } else {
        let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        let vn = concat(pfx, concat("v", i.to_string()));
        let nins = if (op == "l.loadx") {
            xa_air_mk_inst(
                vec![vec![vn, vty]],
                "v.load",
                vec![vec![sym("imm-type"), vty], nth(1, as_), vec![sym("var"), off_nm]],
                None,
                None,
                None
            )
        } else {
            {
                let vop = xa_air_lv_fs_vop(op);
                let va = vm.get(xa_air_v_op_arg1(nth(0, as_)));
                xa_air_mk_inst(
                    vec![vec![vn, vty]],
                    vop,
                    (if (op == "l.fsqrt") { vec![va] } else { vec![va, vm.get(xa_air_v_op_arg1(nth(1, as_)))] }),
                    None,
                    None,
                    None
                )
            }
        };
        xa_air_lv_fs_emit_vbody(binsts, al_wrap((i + 1)), n, pfx, off_nm, map_put(vm, dn, vec![sym("var"), vn]), cons(nins, acc))
    }
}

/// Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`.
// local
fn xa_air_lv_fs_redir_ops(ops: Val, old_nm: Val, new_nm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        xa_air_lv_fs_redir_ops(tail(ops), old_nm, new_nm, cons(
            if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (xa_air_v_op_arg1(o) == old_nm)) {
                vec![sym("blk-ref"), new_nm, xa_air_v_op_arg2(o)]
            } else {
                o
            },
            acc
        ))
    }
}

/// Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`.
// local
fn xa_air_lv_fs_clone_ps(hps: Val, pfx: Val, i: i64, pacc: Val, vacc: Val) -> Val {
    if hps.is_none() {
        cons(reverse(pacc), reverse(vacc))
    } else {
        let p = head(hps);
        let nm = concat(pfx, i.to_string());
        let fs = xa_air_v_param_facts(p);
        let pd = if fs.is_none() {
            vec![nm, xa_air_v_param_type(p)]
        } else {
            vec![nm, xa_air_v_param_type(p), fs]
        };
        xa_air_lv_fs_clone_ps(tail(hps), pfx, al_wrap((i + 1)), cons(pd, pacc), cons(vec![sym("var"), nm], vacc))
    }
}

/// Check whether two AIR block-param lists share exact arity and parameter types.
// local
fn xa_air_lv_fs_ptys_match_p(ps1: Val, ps2: Val) -> Val {
    if (ps1.is_none() && ps2.is_none()) {
        true
    } else if (ps1.is_none() || ps2.is_none()) {
        None
    } else if (xa_air_v_param_type(head(ps1)) == xa_air_v_param_type(head(ps2))) {
        xa_air_lv_fs_ptys_match_p(tail(ps1), tail(ps2))
    } else {
        None
    }
}

/// Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`.
// local
fn xa_air_lv_fs_apply(fn_: Val, spec: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let hbi = nth(0, spec);
    let bbi = nth(1, spec);
    let pbi = nth(2, spec);
    let lim_op = nth(3, spec);
    let lim_pidx = nth(4, spec);
    let exit_on_true = nth(5, spec);
    let sc = nth(6, spec);
    let dir_ret = nth(7, spec);
    let hblk = al_vec_ref(blocks, hbi);
    let hnm = xa_air_blk_name(hblk);
    let hps = xa_air_blk_params(hblk);
    let binsts = xa_air_blk_insts(al_vec_ref(blocks, bbi));
    let pblk = al_vec_ref(blocks, pbi);
    let ptm = xa_air_blk_term(pblk);
    let tail_nm = if (al_truthy(&(dir_ret)) &&
            (xa_air_term_op(ptm).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(ptm)) == 3)) {
        {
            let ta1 = nth(1, xa_air_term_args(ptm));
            let ta2 = nth(2, xa_air_term_args(ptm));
            let alt = (if (xa_air_v_op_arg1(ta1) == hnm) { ta2 } else { ta1 });
            let anm = (if al_eq(xa_air_v_op_tag(alt), sym("blk-ref")) { xa_air_v_op_arg1(alt) } else { None });
            let abi = (if anm.is_none() { None } else { xa_air_fn_blkidx(fn_).get(anm) });
            let ablk = (if abi.is_none() { None } else { al_vec_ref(blocks, abi) });
            if ((!ablk.is_none()) &&
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(ablk), "loop-header"))) &&
                (xa_air_v_op_arg2(ta1) == xa_air_v_op_arg2(ta2)) &&
                al_truthy(&(xa_air_lv_fs_ptys_match_p(xa_air_blk_params(ablk), hps)))) {
                anm
            } else {
                hnm
            }
        }
    } else {
        hnm
    };
    let pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(fn_), xa_air_fn_valtbl(fn_));
    let pre_nm = concat(pfx, "pre");
    let vh_nm = concat(pfx, "vh");
    let vb_nm = concat(pfx, "vb");
    let vs_nm = concat(pfx, "vs");
    let vhit_nm = concat(pfx, "hit");
    let pp = xa_air_lv_fs_clone_ps(hps, concat(pfx, "pp"), 0, None, None);
    let vp = xa_air_lv_fs_clone_ps(hps, concat(pfx, "vp"), 0, None, None);
    let lim_b_nm = concat(pfx, "lb");
    let lim2_nm = concat(pfx, "l2");
    let pre_i0 = (if numberp(lim_pidx) { vec![
        xa_air_mk_inst(
            vec![vec![lim_b_nm, "i64"]],
            "l.val.bits",
            vec![nth(lim_pidx, tail(pp))],
            None,
            None,
            None
        )
    ] } else { (if pairp(lim_pidx) { vec![xa_air_mk_inst(vec![vec![lim_b_nm, "i64"]], "l.val.bits", vec![lim_pidx], None, None, None)] } else { None }) });
    let lim_src = (if (!lim_pidx.is_none()) { vec![sym("var"), lim_b_nm] } else { lim_op });
    let pre_i1 = cons(
        xa_air_mk_inst(
            vec![vec![lim2_nm, "i64"]],
            "l.sub",
            vec![lim_src, vec![sym("imm-i"), 8]],
            None,
            None,
            None
        ),
        pre_i0
    );
    let bc = xa_air_lv_fs_emit_bcasts(nth(0, sc), pfx, 0, pre_i1, HashMap::new());
    let pre_blk = xa_air_mk_blk(
        -1,
        pre_nm,
        head(pp),
        xa_air_list_to_vec(reverse(head(bc))),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), vh_nm, tail(pp)]], None, None),
        None
    );
    let vi_nm = concat(pfx, "vi");
    let vc_nm = concat(pfx, "vc");
    let vh_blk = xa_air_mk_blk(
        -1,
        vh_nm,
        head(vp),
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(vec![vec![vi_nm, "i64"]], "l.val.bits", vec![head(tail(vp))], None, None, None),
                xa_air_mk_inst(
                    vec![vec![vc_nm, "b1"]],
                    "l.lt",
                    vec![vec![sym("var"), vi_nm], vec![sym("var"), lim2_nm]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), vc_nm],
                vec![sym("blk-ref"), vb_nm, None],
                vec![sym("blk-ref"), tail_nm, tail(vp)]
            ],
            None,
            None
        ),
        vec!["loop-header"]
    );
    let off_nm = concat(pfx, "of");
    let msk_nm = concat(pfx, "mk");
    let hit_nm = concat(pfx, "ht");
    let vb0 = vec![
        xa_air_mk_inst(
            vec![vec![off_nm, "i64"]],
            "l.add",
            vec![vec![sym("var"), vi_nm], vec![sym("imm-i"), 11]],
            None,
            None,
            None
        )
    ];
    let vbr = xa_air_lv_fs_emit_vbody(binsts, 0, binsts.len(), pfx, off_nm, tail(bc), vb0);
    let vb_is = reverse(
        cons(
            xa_air_mk_inst(
                vec![vec![hit_nm, "b1"]],
                "l.ne",
                vec![vec![sym("var"), msk_nm], vec![sym("imm-i"), (if al_truthy(&(exit_on_true)) { 0 } else { 3 })]],
                None,
                None,
                None
            ),
            cons(
                xa_air_mk_inst(
                    vec![vec![msk_nm, "i64"]],
                    "v.movemask",
                    vec![vec![sym("imm-type"), vec![sym("vec"), "f64", 2]], vec![sym("var"), tail(vbr)]],
                    None,
                    None,
                    None
                ),
                head(vbr)
            )
        )
    );
    let hit_tgt = if al_truthy(&(dir_ret)) {
        vec![sym("blk-ref"), vhit_nm, None]
    } else {
        vec![sym("blk-ref"), hnm, tail(vp)]
    };
    let vb_blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(vb_is),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), hit_nm], hit_tgt, vec![sym("blk-ref"), vs_nm, None]],
            None,
            None
        ),
        None
    );
    let vn_nm = concat(pfx, "vn");
    let vnv_nm = concat(pfx, "nv");
    let vs_blk = xa_air_mk_blk(
        -1,
        vs_nm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![vn_nm, "i64"]],
                    "l.add",
                    vec![vec![sym("var"), vi_nm], vec![sym("imm-i"), 16]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![vnv_nm, "val"]],
                    "l.fix.word",
                    vec![vec![sym("var"), vn_nm]],
                    vec!["fix"],
                    None,
                    vec![vec!["tag0", true]]
                )
            ]
        ),
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), vh_nm, cons(vec![sym("var"), vnv_nm], tail(tail(vp)))]],
            None,
            None
        ),
        None
    );
    let hl0_nm = concat(pfx, "h0");
    let his0_nm = concat(pfx, "hc");
    let hd_nm = concat(pfx, "hd");
    let hr_nm = concat(pfx, "hr");
    let hrv_nm = concat(pfx, "hv");
    let vhit_blk = if (!al_truthy(&(dir_ret))) {
        None
    } else {
        xa_air_mk_blk(
            -1,
            vhit_nm,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![hl0_nm, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), msk_nm], vec![sym("imm-i"), 1]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![his0_nm, "b1"]],
                        "l.ne",
                        vec![vec![sym("var"), hl0_nm], vec![sym("imm-i"), (if al_truthy(&(exit_on_true)) { 0 } else { 1 })]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![hd_nm, "i64"]],
                        "l.select",
                        vec![vec![sym("var"), his0_nm], vec![sym("imm-i"), 0], vec![sym("imm-i"), 8]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![hr_nm, "i64"]],
                        "l.add",
                        vec![vec![sym("var"), vi_nm], vec![sym("var"), hd_nm]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![hrv_nm, "val"]],
                        "l.fix.word",
                        vec![vec![sym("var"), hr_nm]],
                        vec!["fix"],
                        None,
                        vec![vec!["tag0", true]]
                    )
                ]
            ),
            xa_air_mk_term("ret", vec![vec![sym("var"), hrv_nm]], None, None),
            None
        )
    };
    let npblk = xa_air_mk_blk(
        -1,
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        xa_air_blk_insts(pblk),
        xa_air_mk_term(
            xa_air_term_op(ptm),
            xa_air_lv_fs_redir_ops(xa_air_term_args(ptm), hnm, pre_nm, None),
            xa_air_term_src(ptm),
            xa_air_term_attrs(ptm)
        ),
        xa_air_blk_attrs(pblk)
    );
    let extra = if al_truthy(&(dir_ret)) {
        vec![pre_blk, vh_blk, vb_blk, vs_blk, vhit_blk]
    } else {
        vec![pre_blk, vh_blk, vb_blk, vs_blk]
    };
    let nfn = xa_air_opt_rebuild_fn(fn_, xa_air_opt_ll_splice_blks(blocks, 0, nb, pbi, npblk, extra, None));
    if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
        if al_truthy(&(dir_ret)) {
            xa_air_opt_l_cfg_dce(nfn)
        } else {
            nfn
        }
    } else {
        fn_
    }
}

/// Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it.
// local
fn xa_air_lv_fs_scan(blocks: Vec<Val>, i: i64, nb: i64, blkidx: Val, vt: Val) -> Val {
    if (i >= nb) {
        None
    } else {
        let sp = xa_air_lv_fs_match_hdr(blocks, i, nb, blkidx, vt);
        if (!sp.is_none()) {
            sp
        } else {
            xa_air_lv_fs_scan(blocks, al_wrap((i + 1)), nb, blkidx, vt)
        }
    }
}

/// Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions.
pub fn xa_air_opt_lv_f64_search_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (nb < 4) {
        fn_
    } else {
        let sp = xa_air_lv_fs_scan(blocks, 0, nb, xa_air_fn_blkidx(fn_), xa_air_fn_valtbl(fn_));
        if sp.is_none() {
            fn_
        } else {
            xa_air_lv_fs_apply(fn_, sp)
        }
    }
}

/// Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization.
pub fn xa_air_opt_loop_vec_phase_all(fn_: Val, done: Val, cnt: Val, lim: Val) -> Val {
    let pv0 = xa_air_opt_loop_vec_phase(fn_, done, cnt, lim);
    if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(nth(0, pv0)), "acr-preempt"))) {
        pv0
    } else {
        let fs = xa_air_opt_lv_f64_search_fn(nth(0, pv0));
        if al_eq(fs, nth(0, pv0)) {
            pv0
        } else {
            vec![fs, nth(1, pv0), al_wrap((nth(2, pv0) + 1))]
        }
    }
}

/// True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
/// (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
// local
fn xa_air_l_inl_insts_ok_p(insts: Vec<Val>, i: i64, n: i64, vt: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let info = xa_air_op_info(op);
        if ((!info.is_none()) &&
            (!al_truthy(&(xa_air_v_any_call_op_p(op)))) &&
            (!((op.len() >= 2) && (al_at(op, 0) == 118) && (al_at(op, 1) == 46))) &&
            (!(op == "l.alloca")) &&
            (!(op == "l.clo.self")) &&
            ((nth(4, info) & 158) == 0) &&
            ((nth(5, info) & 193) == 0) &&
            (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))) &&
            (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))))) {
            xa_air_l_inl_insts_ok_p(insts, al_wrap((i + 1)), n, vt)
        } else {
            None
        }
    }
}

/// Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1.
// local
fn xa_air_l_inl_blks_ok(blocks: Vec<Val>, b: i64, nb: i64, vt: Val, blkidx: Val, ni: i64, nret: i64) -> Val {
    if (b >= nb) {
        if (nret >= 1) {
            ni
        } else {
            -1
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let k = insts.len();
        let ni1 = al_wrap((ni + k));
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tm_ok = if (!tm.is_none()) {
            if xa_air_term_attrs(tm).is_none() {
                if al_truthy(&(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))) {
                    if (top == "jump") {
                        true
                    } else {
                        if (top == "br") {
                            true
                        } else {
                            if (top == "switch") {
                                true
                            } else {
                                al_or(
                                    xa_air_opt_nonuser_trap_p(top, tas),
                                    || if (top == "ret") {
                                        (if (xa_list_len(tas) == 1) { xa_air_opt_licm_var_p(head(tas)) } else { None })
                                    } else {
                                        None
                                    }
                                )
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
        };
        if ((ni1 <= 120) &&
            al_truthy(&(tm_ok)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt))) &&
            al_truthy(&(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk)))) &&
            al_truthy(&(xa_air_l_inl_insts_ok_p(insts, 0, k, vt)))) {
            xa_air_l_inl_blks_ok(blocks, al_wrap((b + 1)), nb, vt, blkidx, ni1, (if (top == "ret") { al_wrap((nret + 1)) } else { nret }))
        } else {
            -1
        }
    }
}

/// Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
/// Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
// local
fn xa_air_l_inl_cands(fns: Val, cnts: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let attrs = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let sites = {
            let c = cnts.get(nm);
            if c.is_none() {
                0
            } else {
                c
            }
        };
        let ok0 = if ((sites == 1) || ((sites == 2) && (nb <= 8))) {
            if (xa_air_fn_caps(fn_) == 0) {
                if al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) {
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "opt-size"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wasm-compact"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) &&
                                    (
                                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) &&
                                        (
                                            (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) &&
                                            (
                                                (xa_list_len(xa_air_fn_rets(fn_)) == 1) &&
                                                (
                                                    (nb >= 2) &&
                                                    (
                                                        (nb <= 24) &&
                                                        (
                                                            (xa_list_len(xa_air_blk_params(blocks[0])) == xa_list_len(xa_air_fn_params(fn_))) &&
                                                            (!(al_truthy(&(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn_))))))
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let ni = if al_truthy(&(ok0)) {
            xa_air_l_inl_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), 0, 0)
        } else {
            -1
        };
        xa_air_l_inl_cands(tail(fns), cnts, if ((ni >= 0) && ((sites == 1) || (ni <= 40))) {
            map_put(acc, nm, cons(fn_, ni))
        } else {
            acc
        })
    }
}

/// Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF.
pub fn xa_air_opt_l_inline_ro_loop_fns(fns: Val) -> Val {
    let cnts = xa_air_opt_ll_cnt_fns(fns, HashMap::new());
    let cands = xa_air_l_inl_cands(fns, cnts, HashMap::new());
    if (cands.len() == 0) {
        fns
    } else {
        xa_air_opt_ll_map_fns(fns, cands, None)
    }
}

/// True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil.
pub fn xa_air_opt_l_fwd_id_names(ps: Val, args: Val, acc: Val) -> Val {
    if (ps.is_none() && args.is_none()) {
        acc
    } else if (ps.is_none() || args.is_none()) {
        None
    } else if (xa_air_v_param_facts(head(ps)).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (xa_air_v_op_arg1(head(args)) == xa_air_v_param_name(head(ps)))) {
        xa_air_opt_l_fwd_id_names(tail(ps), tail(args), cons(xa_air_v_param_name(head(ps)), acc))
    } else {
        None
    }
}

/// Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
/// returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
pub fn xa_air_opt_l_fwd_id_cand(blk: Val) -> Val {
    let bparams = xa_air_blk_params(blk);
    let binsts = xa_air_blk_insts(blk);
    if ((xa_air_blk_id(blk) == 0) || bparams.is_none() || (!(binsts.len() == 0))) {
        None
    } else {
        let term = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if ((!term.is_none()) &&
            xa_air_term_attrs(term).is_none() &&
            al_truthy(&({
                let top = xa_air_term_op(term);
                ((if stringp(top) { top } else { top.to_string() }) == "jump")
            })) &&
            pairp(targs) &&
            tail(targs).is_none() &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "loop-header")))))) {
            let tgt = head(targs);
            if (al_eq(xa_air_v_op_tag(tgt), sym("blk-ref")) &&
                (!(xa_air_v_op_arg1(tgt) == xa_air_blk_name(blk)))) {
                let pns = xa_air_opt_l_fwd_id_names(bparams, xa_air_v_op_arg2(tgt), None);
                if pns.is_none() {
                    None
                } else {
                    cons(cons(sym("fwd-id"), cons(xa_list_len(pns), xa_air_v_op_arg1(tgt))), pns)
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Finds a branch-join shape and its required single-use names before scanning any uses.
pub fn xa_air_opt_l_cbr_candidate(blk: Val) -> Val {
    let bparams = xa_air_blk_params(blk);
    let insts = xa_air_blk_insts(blk);
    if ((xa_air_blk_id(blk) == 0) || (!pairp(bparams)) || pairp(tail(bparams)) || (insts.len() > 2)) {
        None
    } else {
        let bname = xa_air_blk_name(blk);
        let battrs = xa_air_blk_attrs(blk);
        let term = xa_air_blk_term(blk);
        if ((!term.is_none()) &&
            al_truthy(&({
                let top = xa_air_term_op(term);
                ((if stringp(top) { top } else { top.to_string() }) == "br")
            })) &&
            pairp(xa_air_term_args(term)) &&
            pairp(tail(xa_air_term_args(term))) &&
            pairp(tail(tail(xa_air_term_args(term)))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "loop-header")))))) {
            let targs = xa_air_term_args(term);
            let c_op = nth(0, targs);
            let t_ref = nth(1, targs);
            let f_ref = nth(2, targs);
            if (al_eq(xa_air_v_op_tag(c_op), sym("var")) &&
                al_eq(xa_air_v_op_tag(t_ref), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")) &&
                (!(xa_air_v_op_arg1(t_ref) == bname)) &&
                (!(xa_air_v_op_arg1(f_ref) == bname))) {
                let p = xa_air_v_param_name(head(bparams));
                let pty = xa_air_v_param_type(head(bparams)).to_string();
                let cname = xa_air_v_op_arg1(c_op);
                let ni = insts.len();
                if ((ni == 0) && (pty == "b1") && (cname == p)) {
                    cons(vec![sym("b1-direct"), t_ref, f_ref], vec![p])
                } else if ((ni == 2) && (pty == "val")) {
                    let i0 = insts[0];
                    let i1 = insts[1];
                    let d0s = xa_air_inst_dsts(i0);
                    let d1s = xa_air_inst_dsts(i1);
                    if ((xa_air_inst_op(i0).to_string() == "l.val.bits") &&
                        pairp(d0s) &&
                        tail(d0s).is_none() &&
                        (xa_air_v_param_type(head(d0s)).to_string() == "i64") &&
                        (xa_air_inst_args(i0) == vec![vec![sym("var"), p]]) &&
                        pairp(d1s) &&
                        tail(d1s).is_none() &&
                        (xa_air_v_dst_name(head(d1s)) == cname)) {
                        let v1 = xa_air_v_dst_name(head(d0s));
                        let op1 = xa_air_inst_op(i1).to_string();
                        let eq7v = xa_air_opt_match_eq7_var(op1, xa_air_inst_args(i1));
                        if (eq7v == v1) {
                            cons(
                                vec![(if (op1 == "l.eq") { sym("val-is-nil") } else { sym("val-not-nil") }), t_ref, f_ref],
                                vec![p, v1, cname]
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
    }
}

/// Tests only the SSA names whose single-use status matters for a threading candidate.
pub fn xa_air_opt_l_cbr_single_uses_p(names: Val, uses_m: Val) -> Val {
    if names.is_none() {
        true
    } else {
        if (uses_m.get(head(names)) == 1) {
            xa_air_opt_l_cbr_single_uses_p(tail(names), uses_m)
        } else {
            None
        }
    }
}

/// True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector).
// local
fn xa_air_opt_licm_vec_kind_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "kind") &&
        pairp(tail(head(facts))) &&
        (nth(1, head(facts)) == "vec")) {
        true
    } else {
        xa_air_opt_licm_vec_kind_p(tail(facts))
    }
}

/// True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
/// never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
pub fn xa_air_opt_licm_dconst_p(ins: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    let facts = xa_air_inst_facts(ins);
    if pairp(dsts) {
        if (nth(1, head(dsts)) == "val") {
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "h.const") {
                if pairp(args) {
                    if tail(args).is_none() {
                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) {
                            al_or(
                                xa_air_opt_licm_str_kind_p(facts),
                                || al_or(xa_air_opt_licm_vec_kind_p(facts), || xa_air_opt_licm_pvec_kind_p(facts))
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
}

/// True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints.
// local
fn xa_air_opt_licm_lut_str_p(ins: Val) -> Val {
    let sl = xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen");
    ((!sl.is_none()) && (sl >= 128))
}

/// True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget.
pub fn xa_air_opt_licm_want_p(c: Val, skip_p: Val, cx: Val) -> Val {
    if (!c.is_none()) {
        if (!al_truthy(&(skip_p))) {
            al_or(
                if (!al_truthy(&(cx[5]))) {
                    (if (!al_truthy(&(cx[10]))) { xa_air_opt_licm_fconst_p(c) } else { None })
                } else {
                    None
                },
                || if al_truthy(&(xa_air_opt_licm_dconst_p(c))) {
                    if ((!al_truthy(&(cx[5]))) && (!al_truthy(&(cx[10])))) {
                        true
                    } else {
                        xa_air_opt_licm_lut_str_p(c)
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

/// Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound.
pub fn xa_air_opt_licm_small_hot_p(bids: Val, bm: Val, blocks: Val, nb: i64, ni: i64) -> Val {
    xa_air_opt_licm_small_hot_loop(bids, bm, blocks, nb, ni, 0)
}

/// Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64).
// local
fn xa_air_opt_licm_small_hot_loop(bids: Val, bm: Val, blocks: Val, nb: i64, ni: i64, tot: i64) -> Val {
    if ((nb > 64) || (ni > 700) || (tot > 220)) {
        None
    } else if bids.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, head(bids))), "cold"))) {
        xa_air_opt_licm_small_hot_loop(tail(bids), bm, blocks, nb, ni, al_wrap((tot + 1)))
    } else {
        xa_air_opt_licm_small_hot_loop(tail(bids), bm, blocks, al_wrap((nb + 1)), al_wrap((ni + bm.get(head(bids)).len())), al_wrap((tot + 1)))
    }
}

/// Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`.
// local
fn xa_air_opt_licm_alias_insts(insts: Vec<Val>, i: i64, n: i64, hs: Val, amap: Val) -> Val {
    if (i >= n) {
        amap
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ok = if (!(al_truthy(&(xa_air_opt_licm_moved_p(ins, hs))))) {
            if pairp(dsts) {
                if tail(dsts).is_none() {
                    if ((op == "l.val.bits") || (op == "l.fix.word")) {
                        if pairp(args) {
                            (if tail(args).is_none() { xa_air_opt_licm_var_p(head(args)) } else { None })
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
        if (!al_truthy(&(ok))) {
            xa_air_opt_licm_alias_insts(insts, al_wrap((i + 1)), n, hs, amap)
        } else {
            let dn = nth(0, head(dsts));
            let sn = nth(1, head(args));
            xa_air_opt_licm_alias_insts(insts, al_wrap((i + 1)), n, hs, if ((dn == sn) || amap.contains_key(dn)) {
                amap
            } else {
                map_put(amap, dn, vec![sym("var"), sn])
            })
        }
    }
}

/// Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`.
pub fn xa_air_opt_licm_alias_map(bids: Val, bm: Val, blocks: Val, hs: Val, msub: Val) -> Val {
    if bids.is_none() {
        msub
    } else {
        let b = head(bids);
        xa_air_opt_licm_alias_map(tail(bids), bm, blocks, hs, if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))) {
            msub
        } else {
            {
                let iv = bm.get(b);
                xa_air_opt_licm_alias_insts(iv, 0, iv.len(), hs, msub)
            }
        })
    }
}

/// True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`).
// local
fn xa_air_opt_licm_insts_read_p(insts: Vec<Val>, i: i64, n: i64, dn: Val, msub: Val) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_licm_vars_has_p(xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), dn, msub))) {
        true
    } else {
        xa_air_opt_licm_insts_read_p(insts, al_wrap((i + 1)), n, dn, msub)
    }
}

/// True when any name in `vs` resolves through `msub` to `dn`.
// local
fn xa_air_opt_licm_vars_has_p(vs: Val, dn: Val, msub: Val) -> bool {
    if vs.is_none() {
        None
    } else if (xa_air_opt_licm_resolve(head(vs), msub, 0) == dn) {
        true
    } else {
        xa_air_opt_licm_vars_has_p(tail(vs), dn, msub)
    }
}

/// Counts distinct non-cold loop blocks reading `dn` (capped at 3).
// local
fn xa_air_opt_licm_use_blks(dn: Val, bids: Val, bm: Val, blocks: Val, msub: Val, cnt: i64) -> i64 {
    if (bids.is_none() || (cnt >= 3)) {
        cnt
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_opt_licm_use_blks(dn, tail(bids), bm, blocks, msub, cnt)
        } else {
            let iv = bm.get(b);
            let tm = xa_air_blk_term(blk);
            let hit = al_or(
                xa_air_opt_licm_insts_read_p(iv, 0, iv.len(), dn, msub),
                || if (!tm.is_none()) {
                    xa_air_opt_licm_vars_has_p(xa_air_opt_licm_term_vars(xa_air_term_args(tm), None), dn, msub)
                } else {
                    None
                }
            );
            xa_air_opt_licm_use_blks(dn, tail(bids), bm, blocks, msub, (if al_truthy(&(hit)) { al_wrap((cnt + 1)) } else { cnt }))
        }
    }
}

/// Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks.
pub fn xa_air_opt_licm_trim_opt(us: Val, groups: Val, subst: Val, opt: Val, bids: Val, bm: Val, cx: Val) -> Val {
    if (opt.len() == 0) {
        opt
    } else {
        xa_air_opt_licm_trim_opt_loop(us, groups, xa_air_opt_licm_merge_subst(subst, cx[8]), opt, bids, bm, cx[4])
    }
}

/// Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`.
// local
fn xa_air_opt_licm_insts_rcnt(insts: Vec<Val>, i: i64, n: i64, dn: Val, msub: Val, cnt: i64, lim: i64) -> i64 {
    if ((i >= n) || (cnt >= lim)) {
        cnt
    } else {
        xa_air_opt_licm_insts_rcnt(insts, al_wrap((i + 1)), n, dn, msub, xa_air_opt_licm_vars_cnt(xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), dn, msub, cnt, lim), lim)
    }
}

/// Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`.
// local
fn xa_air_opt_licm_vars_cnt(vs: Val, dn: Val, msub: Val, cnt: i64, lim: i64) -> i64 {
    if (vs.is_none() || (cnt >= lim)) {
        cnt
    } else if (xa_air_opt_licm_resolve(head(vs), msub, 0) == dn) {
        xa_air_opt_licm_vars_cnt(tail(vs), dn, msub, al_wrap((cnt + 1)), lim)
    } else {
        xa_air_opt_licm_vars_cnt(tail(vs), dn, msub, cnt, lim)
    }
}

/// Counts total non-cold loop reads of `dn` up to cap `lim`.
// local
fn xa_air_opt_licm_use_cnt(dn: Val, bids: Val, bm: Val, blocks: Val, msub: Val, cnt: i64, lim: i64) -> i64 {
    if (bids.is_none() || (cnt >= lim)) {
        cnt
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_opt_licm_use_cnt(dn, tail(bids), bm, blocks, msub, cnt, lim)
        } else {
            let iv = bm.get(b);
            xa_air_opt_licm_use_cnt(dn, tail(bids), bm, blocks, msub, xa_air_opt_licm_insts_rcnt(iv, 0, iv.len(), dn, msub, cnt, lim), lim)
        }
    }
}

/// Tail-recursive walk backing `xa-air-opt-licm-trim-opt`.
// local
fn xa_air_opt_licm_trim_opt_loop(us: Val, groups: Val, msub: Val, opt: Val, bids: Val, bm: Val, blocks: Val) -> Val {
    if (us.is_none() || (opt.len() == 0)) {
        opt
    } else {
        let ins = head(us);
        let dn = nth(0, head(xa_air_inst_dsts(ins)));
        let in_opt = opt.contains_key(dn);
        let ld_p = if al_truthy(&(in_opt)) {
            al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(ins))), sym("load"))
        } else {
            None
        };
        let lut_p = if al_truthy(&(in_opt)) {
            if (!al_truthy(&(ld_p))) {
                if al_truthy(&(xa_air_opt_licm_dconst_p(ins))) {
                    xa_air_opt_licm_lut_str_p(ins)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let promo = al_or(
            if al_truthy(&(ld_p)) {
                (pairp(groups.get(dn)) || (xa_air_opt_licm_use_blks(dn, bids, bm, blocks, msub, 0) >= 3))
            } else {
                None
            },
            || if al_truthy(&(lut_p)) {
                (xa_air_opt_licm_use_cnt(dn, bids, bm, blocks, msub, 0, 4) >= 4)
            } else {
                None
            }
        );
        xa_air_opt_licm_trim_opt_loop(tail(us), groups, msub, (if al_truthy(&(promo)) { map_del(opt, dn) } else { opt }), bids, bm, blocks)
    }
}

/// True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`.
// local
fn xa_air_opt_l_narrow50_p(xnm: Val, valtbl: Val, blocks: Val, depth: i64) -> bool {
    if (depth >= 3) {
        None
    } else {
        let ent = valtbl.get(xnm);
        let dty = (if (pairp(ent) && (!((nth(1, ent)).is_none()))) { (nth(1, ent)).to_string() } else { "" });
        let dop = (if (pairp(ent) && (!((nth(5, ent)).is_none()))) { (nth(5, ent)).to_string() } else { "" });
        if (!(dty == "i64")) {
            None
        } else if ((dop == "l.sext") || (dop == "l.zext")) {
            let site = xa_air_opt_licm_site(xnm, valtbl, blocks);
            let sargs = if ((!site.is_none()) && (!((nth(1, site)).is_none()))) {
                xa_air_inst_args(nth(1, site))
            } else {
                None
            };
            let src_op = (if (pairp(sargs) && al_eq(xa_air_v_op_tag(head(sargs)), sym("imm-type")) && pairp(tail(sargs))) { nth(1, sargs) } else { (if pairp(sargs) { head(sargs) } else { None }) });
            let sw = (if src_op.is_none() { 0 } else { xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)) });
            ((sw > 0) && (sw <= 32))
        } else if (dop == "l.and") {
            let site = xa_air_opt_licm_site(xnm, valtbl, blocks);
            let sargs = if ((!site.is_none()) && (!((nth(1, site)).is_none()))) {
                xa_air_inst_args(nth(1, site))
            } else {
                None
            };
            (
                pairp(sargs) &&
                (
                    pairp(tail(sargs)) &&
                    (
                        (
                            al_eq(xa_air_v_op_tag(nth(0, sargs)), sym("imm-i")) &&
                            (
                                (xa_air_v_op_arg1(nth(0, sargs)) >= 0) &&
                                (xa_air_v_op_arg1(nth(0, sargs)) <= 1125899906842624)
                            )
                        ) ||
                        (
                            al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i")) &&
                            (
                                (xa_air_v_op_arg1(nth(1, sargs)) >= 0) &&
                                (xa_air_v_op_arg1(nth(1, sargs)) <= 1125899906842624)
                            )
                        )
                    )
                )
            )
        } else if (dop == "l.sar") {
            let site = xa_air_opt_licm_site(xnm, valtbl, blocks);
            let sargs = if ((!site.is_none()) && (!((nth(1, site)).is_none()))) {
                xa_air_inst_args(nth(1, site))
            } else {
                None
            };
            if pairp(sargs) {
                if pairp(tail(sargs)) {
                    al_or(
                        if al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i")) {
                            if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, sargs))))) {
                                ((xa_air_v_op_arg1(nth(1, sargs)) & 63) >= 13)
                            } else {
                                None
                            }
                        } else {
                            None
                        },
                        || if al_eq(xa_air_v_op_tag(nth(0, sargs)), sym("var")) {
                            xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(nth(0, sargs)), valtbl, blocks, al_wrap((depth + 1)))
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
        } else if (dop == "l.shr") {
            let site = xa_air_opt_licm_site(xnm, valtbl, blocks);
            let sargs = if ((!site.is_none()) && (!((nth(1, site)).is_none()))) {
                xa_air_inst_args(nth(1, site))
            } else {
                None
            };
            if pairp(sargs) {
                if pairp(tail(sargs)) {
                    if al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i")) {
                        if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, sargs))))) {
                            ((xa_air_v_op_arg1(nth(1, sargs)) & 63) >= 14)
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

/// Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted).
pub fn xa_air_opt_l_match_sar3_add_ext(a0: Val, def_m: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(a0), sym("var")))) {
        None
    } else {
        let da = def_m.get(xa_air_v_op_arg1(a0));
        if (!(pairp(da) && al_eq(head(da), sym("add-imm")) && al_eq(xa_air_v_op_tag(nth(1, da)), sym("var")))) {
            None
        } else {
            let k8 = nth(2, da);
            let ds = def_m.get(xa_air_v_op_arg1(nth(1, da)));
            if (numberp(k8) &&
                (!f64p(k8)) &&
                (al_mod(k8, 8) == 0) &&
                (k8 >= -1099511627776) &&
                (k8 <= 1099511627775) &&
                pairp(ds) &&
                al_eq(head(ds), sym("shl")) &&
                (nth(2, ds) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var")) &&
                al_truthy(&(xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(nth(1, ds)), valtbl, blocks, 0)))) {
                cons(nth(1, ds), al_div(k8, 8))
            } else {
                None
            }
        }
    }
}

/// True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`).
// local
fn xa_air_opt_sf_op_p(op: Val) -> bool {
    (
        (op == "l.or") ||
        ((op == "l.and") || ((op == "l.xor") || ((op == "l.add") || (op == "l.sub"))))
    )
}

/// Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate).
// local
fn xa_air_opt_sf_has_cand_p(blocks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_sf_has_shl_is(iv, 0, iv.len())
    })) {
        true
    } else {
        xa_air_opt_sf_has_cand_p(blocks, al_wrap((b + 1)), nb)
    }
}

// local
fn xa_air_opt_sf_has_shl_is(insts: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if (xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))) == "l.shl") {
        true
    } else {
        xa_air_opt_sf_has_shl_is(insts, al_wrap((i + 1)), n)
    }
}

/// Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO.
// local
fn xa_air_opt_sf_sar3_uses(rrpo: Val, blocks: Vec<Val>, acc: Val) -> Val {
    if rrpo.is_none() {
        acc
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(rrpo)));
        xa_air_opt_sf_sar3_uses(tail(rrpo), blocks, xa_air_opt_sf_sar3_is(iv, al_wrap((iv.len() - 1)), acc))
    }
}

/// Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block.
// local
fn xa_air_opt_sf_sar3_is(insts: Vec<Val>, i: i64, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let acc1 = (if ((op == "l.sar") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (nth(1, args) == vec![sym("imm-i"), 3])) { {
            let vn = xa_air_v_op_arg1(nth(0, args));
            let c = acc.get(vn);
            map_put(acc, vn, (if numberp(c) { al_wrap((c + 1)) } else { 1 }))
        } } else { (if ((!d0.is_none()) &&
            acc.contains_key(d0) &&
            al_truthy(&(xa_air_opt_sf_op_p(op))) &&
            pairp(args) &&
            pairp(tail(args))) { {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let m1 = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                map_put(acc, xa_air_v_op_arg1(a0), true)
            } else {
                acc
            };
            if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                map_put(m1, xa_air_v_op_arg1(a1), true)
            } else {
                m1
            }
        } } else { acc }) });
        xa_air_opt_sf_sar3_is(insts, al_wrap((i - 1)), acc1)
    }
}

/// Looks up an SSA variable's whole-function use count, returning 0 when absent.
// local
fn xa_air_opt_sf_uses(uses_m: Val, vn: Val) -> i64 {
    let c = uses_m.get(vn);
    if c.is_none() {
        0
    } else {
        c
    }
}

/// Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58).
// local
fn xa_air_opt_sf_track_fit61(d0: Val, op: Val, args: Val, valtbl: Val, fit61_m: Val, fit60_m: Val, lt_m: Val, ge0_m: Val) -> Val {
    let f61 = (if ((op == "l.ctz") || (op == "l.clz") || (op == "l.popcnt")) { map_put(fit61_m, d0, true) } else { (if (op == "l.zext") { {
        let s = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            nth(1, args)
        } else {
            head(args)
        };
        let sty = (if s.is_none() { "" } else { (xa_air_v_op_type(s, valtbl)).to_string() });
        if ((sty == "b1") || (sty == "i8") || (sty == "i16") || (sty == "i32")) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        }
    } } else { (if (op == "l.sext") { {
        let s = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            nth(1, args)
        } else {
            head(args)
        };
        let sty = (if s.is_none() { "" } else { (xa_air_v_op_type(s, valtbl)).to_string() });
        if ((sty == "i8") || (sty == "i16") || (sty == "i32")) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        }
    } } else { (if ((op == "l.sar") && pairp(args) && pairp(tail(args))) { {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if ((al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1)))) &&
                ((xa_air_v_op_arg1(a1) & 63) >= 3)) ||
            al_truthy(&(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)))) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        }
    } } else { (if ((op == "l.shr") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, args))))) &&
        ((xa_air_v_op_arg1(nth(1, args)) & 63) >= 4)) { map_put(fit61_m, d0, true) } else { (if ((op == "l.and") && pairp(args) && pairp(tail(args))) { {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if ((al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                (xa_air_v_op_arg1(a0) >= 0) &&
                (xa_air_v_op_arg1(a0) <= 1152921504606846975)) ||
            (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                (xa_air_v_op_arg1(a1) >= 0) &&
                (xa_air_v_op_arg1(a1) <= 1152921504606846975)) ||
            (al_truthy(&(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))) &&
                al_truthy(&(xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl))))) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        }
    } } else { (if (((op == "l.or") || (op == "l.xor")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(&(xa_air_opt_l_op_fit61_p(nth(0, args), fit61_m, valtbl))) &&
        al_truthy(&(xa_air_opt_l_op_fit61_p(nth(1, args), fit61_m, valtbl)))) { map_put(fit61_m, d0, true) } else { (if (((op == "l.add") || (op == "l.sub")) && pairp(args) && pairp(tail(args))) { {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let sp = (op == "l.sub");
        let v = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { xa_air_v_op_arg1(a0) } else { None });
        let k = if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))))) {
            xa_air_v_op_arg1(a1)
        } else {
            None
        };
        if ((!v.is_none()) &&
            (!k.is_none()) &&
            fit60_m.contains_key(v) &&
            (k >= -1048576) &&
            (k <= 1048576)) {
            map_put(fit61_m, d0, true)
        } else if ((!al_truthy(&(sp))) &&
            (!v.is_none()) &&
            (!k.is_none()) &&
            (k >= 1) &&
            al_truthy(&({
                let lm = lt_m.get(v);
                (numberp(lm) && (k <= lm))
            }))) {
            map_put(fit61_m, d0, true)
        } else if (al_truthy(&(sp)) &&
            (!v.is_none()) &&
            (!k.is_none()) &&
            (k >= 1) &&
            (k <= 64) &&
            ge0_m.contains_key(v)) {
            map_put(fit61_m, d0, true)
        } else {
            fit61_m
        }
    } } else { fit61_m }) }) }) }) }) }) }) });
    let f60 = (if ((op == "l.ctz") ||
        (op == "l.clz") ||
        (op == "l.popcnt") ||
        (op == "l.sext") ||
        (op == "l.zext")) { (if f61.contains_key(d0) { map_put(fit60_m, d0, true) } else { fit60_m }) } else { (if ((op == "l.and") &&
        pairp(args) &&
        pairp(tail(args)) &&
        ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(0, args)) >= 0) &&
                (xa_air_v_op_arg1(nth(0, args)) <= 288230376151711743)) ||
            (al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) >= 0) &&
                (xa_air_v_op_arg1(nth(1, args)) <= 288230376151711743)))) { map_put(fit60_m, d0, true) } else { (if ((op == "l.sar") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, args))))) &&
        ((xa_air_v_op_arg1(nth(1, args)) & 63) >= 6)) { map_put(fit60_m, d0, true) } else { fit60_m }) }) });
    cons(f61, f60)
}

/// True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
/// `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
// local
fn xa_air_opt_sf_imm_pays_p(insts: Vec<Val>, i: i64, n: i64, d0: Val, k: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        if (!(al_truthy(&(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))))) {
            None
        } else if ((op == "l.sar") &&
            (k == 3) &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, args)) == d0) &&
            (nth(1, args) == vec![sym("imm-i"), 3])) {
            true
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            (k == 3) &&
            pairp(args) &&
            pairp(tail(args)) &&
            ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, args)) == d0) &&
                    (nth(1, args) == vec![sym("imm-i"), 0])) ||
                (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, args)) == d0) &&
                    (nth(0, args) == vec![sym("imm-i"), 0])))) {
            true
        } else if ((op == "l.loadx") &&
            ((k == 2) || (k == 3)) &&
            (xa_list_len(args) >= 4) &&
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(2, args)) == d0) &&
            (nth(3, args) == vec![sym("imm-i"), 1])) {
            true
        } else if (al_truthy(&(xa_air_opt_sf_op_p(op))) &&
            attrs.is_none() &&
            pairp(args) &&
            pairp(tail(args)) &&
            ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) && (xa_air_v_op_arg1(nth(0, args)) == d0)) ||
                (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) && (xa_air_v_op_arg1(nth(1, args)) == d0)))) {
            let dsts = xa_air_inst_dsts(ins);
            if (pairp(dsts) && tail(dsts).is_none()) {
                let a0 = nth(0, args);
                let a1 = nth(1, args);
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("var"))) {
                    xa_air_opt_sf_def_shl_k_p(insts, 0, n, xa_air_v_op_arg1((if (xa_air_v_op_arg1(a0) == d0) { a1 } else { a0 })), k)
                } else {
                    xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, xa_air_v_dst_name(head(dsts)), k)
                }
            } else {
                None
            }
        } else {
            xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, k)
        }
    }
}

/// True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
/// (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
// local
fn xa_air_opt_sf_def_shl_k_p(insts: Vec<Val>, i: i64, n: i64, o: Val, k: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == o)) {
            (
                (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.shl") &&
                (pairp(as_) && (pairp(tail(as_)) && (nth(1, as_) == vec![sym("imm-i"), k])))
            )
        } else {
            xa_air_opt_sf_def_shl_k_p(insts, al_wrap((i + 1)), n, o, k)
        }
    }
}

/// Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil.
// local
fn xa_air_opt_sf_match_bit(d0: Val, op: Val, a0: Val, a1: Val, uses_m: Val, shl_m: Val, sar3_m: Val, insts: Val, i: i64, n: i64) -> Val {
    let t0 = xa_air_v_op_tag(a0);
    let t1 = xa_air_v_op_tag(a1);
    let v0 = (if al_eq(t0, sym("var")) { xa_air_v_op_arg1(a0) } else { None });
    let v1 = (if al_eq(t1, sym("var")) { xa_air_v_op_arg1(a1) } else { None });
    let s0 = (if v0.is_none() { None } else { shl_m.get(v0) });
    let s1 = (if v1.is_none() { None } else { shl_m.get(v1) });
    let ud = xa_air_opt_sf_uses(uses_m, d0);
    let sc = sar3_m.get(d0);
    let all_sar3 = ((ud >= 1) && (numberp(sc) && (sc == ud)));
    if ((!s0.is_none()) && (!s1.is_none()) && (tail(s0) == tail(s1))) {
        let u0 = xa_air_opt_sf_uses(uses_m, v0);
        let u1 = xa_air_opt_sf_uses(uses_m, v1);
        if (((u0 <= 1) && (u1 <= 1)) ||
            (((u0 <= 1) || (u1 <= 1)) && (ud <= 1)) ||
            ((tail(s0) == 3) && al_truthy(&(all_sar3)))) {
            vec![sym("bin"), head(s0), head(s1), tail(s0)]
        } else {
            None
        }
    } else if ((!s0.is_none()) &&
        al_eq(t1, sym("imm-i")) &&
        (((tail(s0) == 3) && (al_truthy(&(all_sar3)) || ((ud <= 1) && sar3_m.contains_key(d0)))) ||
            ((ud <= 1) &&
                (xa_air_opt_sf_uses(uses_m, v0) <= 1) &&
                al_truthy(&(xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, tail(s0))))))) {
        let c = xa_air_v_op_arg1(a1);
        let k = tail(s0);
        if (al_truthy(&(xa_air_opt_kb_word_p(c))) && (al_mod(c, xa_air_opt_kb_pow2(k)) == 0)) {
            vec![sym("imm-r"), head(s0), xa_air_dp_sar_exact(c, k), k]
        } else {
            None
        }
    } else if ((!s1.is_none()) &&
        al_eq(t0, sym("imm-i")) &&
        (((tail(s1) == 3) && (al_truthy(&(all_sar3)) || ((ud <= 1) && sar3_m.contains_key(d0)))) ||
            ((ud <= 1) &&
                (xa_air_opt_sf_uses(uses_m, v1) <= 1) &&
                al_truthy(&(xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, tail(s1))))))) {
        let c = xa_air_v_op_arg1(a0);
        let k = tail(s1);
        if (al_truthy(&(xa_air_opt_kb_word_p(c))) && (al_mod(c, xa_air_opt_kb_pow2(k)) == 0)) {
            vec![sym("imm-l"), xa_air_dp_sar_exact(c, k), head(s1), k]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`).
// local
fn xa_air_opt_sf_narrow_ext_p(op: Val, args: Val, valtbl: Val) -> Val {
    let s = (if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) { nth(1, args) } else { (if pairp(args) { head(args) } else { None }) });
    let sty = (if s.is_none() { "" } else { (xa_air_v_op_type(s, valtbl)).to_string() });
    if (op == "l.sext") {
        ((sty == "i8") || ((sty == "i16") || (sty == "i32")))
    } else if (op == "l.zext") {
        ((sty == "b1") || ((sty == "i8") || ((sty == "i16") || (sty == "i32"))))
    } else {
        None
    }
}

/// True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`.
// local
fn xa_air_opt_sf_w60_p(w: Val, blocks: Val, valtbl: Val) -> Val {
    let st = xa_air_opt_licm_site(w, valtbl, blocks);
    let ins = (if pairp(st) { nth(1, st) } else { None });
    let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ((op == "l.and") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let m = xa_air_v_op_arg1(nth(1, as_));
        if al_truthy(&(xa_air_opt_kb_word_p(m))) {
            ((m >= 0) && (m <= 2305843009213693951))
        } else {
            None
        }
    } else if ((op == "l.shl") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        (nth(1, as_) == vec![sym("imm-i"), 3]) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
        let st3 = xa_air_opt_licm_site(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks);
        let i3 = (if pairp(st3) { nth(1, st3) } else { None });
        let op3 = (if i3.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(i3)) });
        let a3 = (if i3.is_none() { None } else { xa_air_inst_args(i3) });
        al_or(
            xa_air_opt_sf_narrow_ext_p(op3, a3, valtbl),
            || if (op3 == "l.ctz") {
                true
            } else {
                if (op3 == "l.clz") {
                    true
                } else {
                    if (op3 == "l.popcnt") {
                        true
                    } else {
                        al_or(
                            if (op3 == "l.and") {
                                if pairp(a3) {
                                    if pairp(tail(a3)) {
                                        if al_eq(xa_air_v_op_tag(nth(1, a3)), sym("imm-i")) {
                                            if al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, a3))))) {
                                                ((xa_air_v_op_arg1(nth(1, a3)) >= 0) && (xa_air_v_op_arg1(nth(1, a3)) <= 288230376151711743))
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
                            },
                            || if (op3 == "l.sar") {
                                if pairp(a3) {
                                    if pairp(tail(a3)) {
                                        if al_eq(xa_air_v_op_tag(nth(1, a3)), sym("imm-i")) {
                                            if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, a3))))) {
                                                ((xa_air_v_op_arg1(nth(1, a3)) & 63) >= 6)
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
                    }
                }
            }
        )
    } else {
        None
    }
}

/// True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges).
// local
fn xa_air_opt_sf_vfix60_p(q: Val, blocks: Val, nb: Val, valtbl: Val, inst_tgts: Val, inc_m: Val) -> Val {
    let rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(q, valtbl));
    if (pairp(rg) && (head(rg) >= -288230376151711744) && (tail(rg) <= 288230376151711743)) {
        true
    } else {
        let st = xa_air_opt_licm_site(q, valtbl, blocks);
        if st.is_none() {
            None
        } else if (!((nth(1, st)).is_none())) {
            let ins = nth(1, st);
            let as_ = xa_air_inst_args(ins);
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") {
                if pairp(as_) {
                    if al_eq(xa_air_v_op_tag(head(as_)), sym("var")) {
                        xa_air_opt_sf_w60_p(xa_air_v_op_arg1(head(as_)), blocks, valtbl)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (nth(0, st) > 0) {
            let blk = al_vec_ref(blocks, nth(0, st));
            let bn = xa_air_blk_name(blk).to_string();
            let bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || inst_tgts.contains_key(bn));
            let pos = (if al_truthy(&(bad)) { -1 } else { xa_air_opt_sf_param_pos(xa_air_blk_params(blk), q, 0) });
            let eds = (if (pos >= 0) { xa_air_sroa_inc_pos(inc_m.get(bn), pos, None) } else { None });
            (if pairp(eds) { xa_air_opt_sf_vfix60_eds_ok(eds, q, blocks, valtbl) } else { None })
        } else {
            None
        }
    }
}

/// Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent.
pub fn xa_air_opt_sf_param_pos(ps: Val, q: Val, j: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == q) {
        j
    } else {
        xa_air_opt_sf_param_pos(tail(ps), q, al_wrap((j + 1)))
    }
}

/// Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound.
// local
fn xa_air_opt_sf_vfix60_eds_ok(eds: Val, q: Val, blocks: Val, valtbl: Val) -> Val {
    if eds.is_none() {
        true
    } else {
        let a = tail(head(eds));
        let av = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        if av.is_none() {
            None
        } else if (av == q) {
            xa_air_opt_sf_vfix60_eds_ok(tail(eds), q, blocks, valtbl)
        } else {
            let rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(av, valtbl));
            let ok = if (pairp(rg) && (head(rg) >= -288230376151711744) && (tail(rg) <= 288230376151711743)) {
                true
            } else {
                {
                    let st = xa_air_opt_licm_site(av, valtbl, blocks);
                    let ins = (if pairp(st) { nth(1, st) } else { None });
                    let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                    if (!ins.is_none()) {
                        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") {
                            if pairp(as_) {
                                if al_eq(xa_air_v_op_tag(head(as_)), sym("var")) {
                                    xa_air_opt_sf_w60_p(xa_air_v_op_arg1(head(as_)), blocks, valtbl)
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
            };
            if al_truthy(&(ok)) {
                xa_air_opt_sf_vfix60_eds_ok(tail(eds), q, blocks, valtbl)
            } else {
                None
            }
        }
    }
}

/// Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
fn xa_air_opt_sf_bp_fit_p(eds: Val, pn: Val, blocks: Vec<Val>, nb: i64, valtbl: Val, inst_tgts: Val, inc_m: Val, mode: i64) -> Val {
    if pairp(eds) {
        xa_air_opt_sf_bp_eds_ok(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
    } else {
        None
    }
}

/// Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
fn xa_air_opt_sf_bp_eds_ok(eds: Val, pn: Val, blocks: Val, nb: i64, valtbl: Val, inst_tgts: Val, inc_m: Val, mode: i64) -> Val {
    if eds.is_none() {
        true
    } else {
        let a = tail(head(eds));
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(a) == pn)) {
            xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
        } else if al_eq(tg, sym("imm-i")) {
            let k = xa_air_v_op_arg1(a);
            if al_truthy(&(xa_air_opt_kb_word_p(k))) {
                if al_truthy(&(if (mode == 0) {
                        ((k >= -1152921504606846976) && (k <= 1152921504606846975))
                    } else {
                        ((k >= -288230376151711744) && (k <= 288230376151711743))
                    })) {
                    xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(tg, sym("var")) {
            let st = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks);
            let ins = (if pairp(st) { nth(1, st) } else { None });
            let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
            let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            let ok = (if ((op == "l.sar") &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
                let k = xa_air_v_op_arg1(nth(1, as_));
                if al_truthy(&(xa_air_l_fixnum_fits(k))) {
                    if (mode == 0) {
                        ((k & 63) >= 3)
                    } else {
                        if ((k & 63) >= 6) {
                            true
                        } else {
                            if ((k & 63) >= 3) {
                                if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                                    {
                                        let wn = xa_air_v_op_arg1(nth(0, as_));
                                        let st2 = xa_air_opt_licm_site(wn, valtbl, blocks);
                                        let i2 = (if pairp(st2) { nth(1, st2) } else { None });
                                        let op2 = (if i2.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(i2)) });
                                        let a2 = (if i2.is_none() { None } else { xa_air_inst_args(i2) });
                                        al_or(
                                            xa_air_opt_sf_w60_p(wn, blocks, valtbl),
                                            || if (op2 == "l.val.bits") {
                                                if pairp(a2) {
                                                    if al_eq(xa_air_v_op_tag(head(a2)), sym("var")) {
                                                        xa_air_opt_sf_vfix60_p(xa_air_v_op_arg1(head(a2)), blocks, nb, valtbl, inst_tgts, inc_m)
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
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }
                    }
                } else {
                    None
                }
            } } else { (if al_truthy(&(xa_air_opt_sf_narrow_ext_p(op, as_, valtbl))) { true } else { (if ((op == "l.and") &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
                let m = xa_air_v_op_arg1(nth(1, as_));
                if al_truthy(&(xa_air_opt_kb_word_p(m))) {
                    ((m >= 0) && (m <= (if (mode == 0) { 1152921504606846975 } else { 288230376151711743 })))
                } else {
                    None
                }
            } } else { None }) }) });
            if al_truthy(&(ok)) {
                xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`.
// local
fn xa_air_opt_sf_seed_bps(bn: Val, bps: Val, j: i64, blocks: Val, nb: Val, valtbl: Val, inst_tgts: Val, inc_m: Val, f61: Val, f60: Val) -> Val {
    if bps.is_none() {
        cons(f61, f60)
    } else {
        let p = head(bps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let eds = (if (pty == "i64") { xa_air_sroa_inc_pos(inc_m.get(bn), j, None) } else { None });
        let ok61 = if (pty == "i64") {
            xa_air_opt_sf_bp_fit_p(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, 0)
        } else {
            None
        };
        let ok60 = if al_truthy(&(ok61)) {
            xa_air_opt_sf_bp_fit_p(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, 1)
        } else {
            None
        };
        xa_air_opt_sf_seed_bps(bn, tail(bps), al_wrap((j + 1)), blocks, nb, valtbl, inst_tgts, inc_m, (if al_truthy(&(ok61)) { map_put(f61, pn, true) } else { f61 }), (if al_truthy(&(ok60)) { map_put(f60, pn, true) } else { f60 }))
    }
}

/// Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps.
// local
fn xa_air_opt_sf_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, uses_m: Val, sar3_m: Val, shl_m: Val, fit61_m: Val, fit60_m: Val, lt_m: Val, ge0_m: Val, cm_m: Val, len_m: Val, ak_m: Val, subst: Val, tid: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            subst,
            tid,
            chg,
            shl_m,
            fit61_m,
            fit60_m,
            lt_m,
            ge0_m,
            cm_m,
            len_m,
            ak_m
        ]
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, subst) });
        let schg = (if al_truthy(&(chg)) { chg } else { (!(al_eq(orig, ins))) });
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let facts = xa_air_inst_facts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_param_type(head(dsts)).to_string() } else { "" });
        let shl0 = shl_m;
        let fp = if (al_truthy(&(one)) && (dty == "i64")) {
            xa_air_opt_sf_track_fit61(d0, op, args, valtbl, fit61_m, fit60_m, lt_m, ge0_m)
        } else {
            cons(fit61_m, fit60_m)
        };
        let fit1 = head(fp);
        let fit01 = tail(fp);
        let len1 = if (al_truthy(&(one)) &&
                (dty == "i64") &&
                (op == "l.load") &&
                al_truthy(&(xa_air_opt_licm_vec_len_args_p(args, valtbl)))) {
            map_put(len_m, d0, true)
        } else {
            len_m
        };
        let ak1 = if (al_truthy(&(one)) &&
                (dty == "i64") &&
                (op == "l.add") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))) &&
                (xa_air_v_op_arg1(nth(1, args)) >= 1) &&
                (xa_air_v_op_arg1(nth(1, args)) <= 64)) {
            map_put(ak_m, d0, cons(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))))
        } else {
            ak_m
        };
        let kacc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(schg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        if (al_truthy(&(one)) &&
            (dty == "i64") &&
            attrs.is_none() &&
            facts.is_none() &&
            (op == "l.shl") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64") &&
            al_truthy(&({
                let k = xa_air_v_op_arg1(nth(1, args));
                (numberp(k) && ((!f64p(k)) && ((k >= 1) && (k <= 62))))
            }))) {
            xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, map_put(shl0, d0, cons(nth(0, args), xa_air_v_op_arg1(nth(1, args)))), fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
        } else if (al_truthy(&(one)) &&
            (dty == "i64") &&
            attrs.is_none() &&
            facts.is_none() &&
            (shl0.len() > 0) &&
            al_truthy(&(xa_air_opt_sf_op_p(op))) &&
            pairp(args) &&
            pairp(tail(args))) {
            let m = xa_air_opt_sf_match_bit(d0, op, nth(0, args), nth(1, args), uses_m, shl0, sar3_m, insts, i, n);
            if m.is_none() {
                xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
            } else {
                let fr = xa_air_opt_fresh_var("_sf_", tid, valtbl);
                let tv = head(fr);
                let mk = head(m);
                let x_op = (if al_eq(mk, sym("imm-l")) { vec![sym("imm-i"), nth(1, m)] } else { nth(1, m) });
                let y_op = (if al_eq(mk, sym("imm-r")) { vec![sym("imm-i"), nth(2, m)] } else { nth(2, m) });
                let k = nth(3, m);
                let fp2 = xa_air_opt_sf_track_fit61(tv, op, vec![x_op, y_op], valtbl, fit1, fit01, lt_m, ge0_m);
                let need_f61 = ((k == 3) && ((op == "l.add") || (op == "l.sub")));
                if (al_truthy(&(need_f61)) && (!head(fp2).contains_key(tv))) {
                    xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
                } else {
                    let src = xa_air_inst_src(ins);
                    let i1 = xa_air_mk_inst(vec![vec![tv, "i64"]], op, vec![x_op, y_op], None, src, None);
                    let i2 = xa_air_mk_inst(dsts, "l.shl", vec![vec![sym("var"), tv], vec![sym("imm-i"), k]], None, src, None);
                    let ak2 = if ((op == "l.add") &&
                            al_eq(xa_air_v_op_tag(x_op), sym("var")) &&
                            al_eq(xa_air_v_op_tag(y_op), sym("imm-i")) &&
                            (xa_air_v_op_arg1(y_op) >= 1) &&
                            (xa_air_v_op_arg1(y_op) <= 64)) {
                        map_put(ak1, tv, cons(xa_air_v_op_arg1(x_op), xa_air_v_op_arg1(y_op)))
                    } else {
                        ak1
                    };
                    let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
                    xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, map_put(shl0, d0, cons(vec![sym("var"), tv], k)), head(fp2), tail(fp2), lt_m, ge0_m, cm_m, len1, ak2, subst, tail(fr), cons(i2, cons(i1, acc0)), true)
                }
            }
        } else if (al_truthy(&(one)) &&
            (dty == "i64") &&
            attrs.is_none() &&
            facts.is_none() &&
            (shl0.len() > 0) &&
            (op == "l.sar") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (nth(1, args) == vec![sym("imm-i"), 3])) {
            let s0 = shl0.get(xa_air_v_op_arg1(nth(0, args)));
            if ((!s0.is_none()) &&
                (tail(s0) == 3) &&
                al_truthy(&(xa_air_opt_l_op_fit61_p(head(s0), fit1, valtbl)))) {
                xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, map_put(subst, d0, head(s0)), tid, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
            }
        } else if (al_truthy(&(one)) &&
            (dty == "b1") &&
            al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) &&
            pairp(args) &&
            pairp(tail(args)) &&
            ((op == "l.eq") ||
                (op == "l.ne") ||
                (op == "l.lt") ||
                (op == "l.le") ||
                (op == "l.gt") ||
                (op == "l.ge") ||
                (op == "l.ult"))) {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let s0 = if ((!(op == "l.ult")) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                shl0.get(xa_air_v_op_arg1(a0))
            } else {
                None
            };
            let s1 = if ((!(op == "l.ult")) && al_eq(xa_air_v_op_tag(a1), sym("var"))) {
                shl0.get(xa_air_v_op_arg1(a1))
            } else {
                None
            };
            let ok0 = if (!s0.is_none()) {
                (if (tail(s0) == 3) { xa_air_opt_l_op_fit61_p(head(s0), fit1, valtbl) } else { None })
            } else {
                None
            };
            let ok1 = if (!s1.is_none()) {
                (if (tail(s1) == 3) { xa_air_opt_l_op_fit61_p(head(s1), fit1, valtbl) } else { None })
            } else {
                None
            };
            let nargs = (if (al_truthy(&(ok0)) && al_truthy(&(ok1))) { vec![head(s0), head(s1)] } else { (if (al_truthy(&(ok0)) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1)))) &&
                (al_mod(xa_air_v_op_arg1(a1), 8) == 0)) { vec![head(s0), vec![sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a1), 3)]] } else { (if (al_truthy(&(ok1)) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0)))) &&
                (al_mod(xa_air_v_op_arg1(a0), 8) == 0)) { vec![vec![sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a0), 3)], head(s1)] } else { None }) }) });
            let cm1 = map_put(cm_m, d0, vec![
                op,
                (if nargs.is_none() { a0 } else { nth(0, nargs) }),
                (if nargs.is_none() { a1 } else { nth(1, nargs) })
            ]);
            if (!nargs.is_none()) {
                let nins = xa_air_mk_inst(dsts, op, nargs, facts, xa_air_inst_src(ins), None);
                xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm1, len1, ak1, subst, tid, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else {
                xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm1, len1, ak1, subst, tid, kacc, schg)
            }
        } else {
            xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
        }
    }
}

/// Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`.
// local
fn xa_air_opt_sf_edge_lt(ci: Val, pol: Val, lt_m: Val, ge0_m: Val, f61: Val, len_m: Val, ak_m: Val) -> Val {
    if (!pairp(ci)) {
        cons(lt_m, ge0_m)
    } else {
        let op0 = nth(0, ci);
        let op = (if al_truthy(&(pol)) { op0 } else { xa_air_opt_l_dp_neg_cmp(op0) });
        let a = nth(1, ci);
        let b = nth(2, ci);
        let av = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        let bv = (if al_eq(xa_air_v_op_tag(b), sym("var")) { xa_air_v_op_arg1(b) } else { None });
        if ((op == "l.lt") &&
            (!av.is_none()) &&
            (!bv.is_none()) &&
            f61.contains_key(av) &&
            f61.contains_key(bv)) {
            let lt1 = (if (lt_m.contains_key(av) && (lt_m.get(av) >= 1)) { lt_m } else { map_put(lt_m, av, 1) });
            let g1 = (if ge0_m.contains_key(av) { map_put(ge0_m, bv, true) } else { ge0_m });
            cons(lt1, g1)
        } else if ((op == "l.gt") &&
            (!av.is_none()) &&
            (!bv.is_none()) &&
            f61.contains_key(av) &&
            f61.contains_key(bv)) {
            let lt1 = (if (lt_m.contains_key(bv) && (lt_m.get(bv) >= 1)) { lt_m } else { map_put(lt_m, bv, 1) });
            let g1 = (if ge0_m.contains_key(bv) { map_put(ge0_m, av, true) } else { ge0_m });
            cons(lt1, g1)
        } else if ((op == "l.ult") && (!av.is_none()) && (!bv.is_none()) && len_m.contains_key(bv)) {
            let lt1 = (if (lt_m.contains_key(av) && (lt_m.get(av) >= 1)) { lt_m } else { map_put(lt_m, av, 1) });
            let g1 = map_put(ge0_m, av, true);
            let ak = ak_m.get(av);
            if (pairp(ak) && f61.contains_key(head(ak))) {
                let mx = al_wrap((tail(ak) + 1));
                cons(
                    if (lt1.contains_key(head(ak)) && (lt1.get(head(ak)) >= mx)) {
                        lt1
                    } else {
                        map_put(lt1, head(ak), mx)
                    },
                    g1
                )
            } else {
                cons(lt1, g1)
            }
        } else {
            cons(lt_m, ge0_m)
        }
    }
}

/// Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions.
// local
fn xa_air_opt_sf_rpo(rpo: Val, blocks: Vec<Val>, blkidx: Val, idom: Val, pred_cnt: Val, valtbl: Val, uses_m: Val, sar3_m: Val, f60_seed: Val, nomv: Val, inst_tgts: Val, inc_m: Val, st_em: Val, edge_m: Val, subst: Val, tid: i64, edits: Val) -> Val {
    if rpo.is_none() {
        vec![edits, subst]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let nb = blocks.len();
        let bn = xa_air_blk_name(blk).to_string();
        let hnd = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || inst_tgts.contains_key(bn));
        let d = (if ((b > 0) && (!al_truthy(&(hnd)))) { idom.get(b) } else { None });
        let inh = (if al_truthy(&(hnd)) { None } else { (if edge_m.contains_key(b) { edge_m.get(b) } else { (if (!d.is_none()) { st_em.get(d) } else { None }) }) });
        let shl_ok = (if al_truthy(&(nomv)) { nomv } else { (pred_cnt.get(b) == 1) });
        let shl0 = (if (al_truthy(&(shl_ok)) && pairp(inh)) { nth(0, inh) } else { HashMap::new() });
        let f61a = (if pairp(inh) { nth(1, inh) } else { f60_seed });
        let f60a = (if pairp(inh) { nth(2, inh) } else { f60_seed });
        let lt0 = (if pairp(inh) { nth(3, inh) } else { HashMap::new() });
        let ge0 = (if pairp(inh) { nth(4, inh) } else { HashMap::new() });
        let len0 = (if pairp(inh) { nth(5, inh) } else { HashMap::new() });
        let ak0 = (if pairp(inh) { nth(6, inh) } else { HashMap::new() });
        let bf = if ((b > 0) && (!al_truthy(&(hnd))) && pairp(xa_air_blk_params(blk))) {
            xa_air_opt_sf_seed_bps(bn, xa_air_blk_params(blk), 0, blocks, nb, valtbl, inst_tgts, inc_m, f61a, f60a)
        } else {
            cons(f61a, f60a)
        };
        let r = xa_air_opt_sf_insts(iv, 0, iv.len(), valtbl, uses_m, sar3_m, shl0, head(bf), tail(bf), lt0, ge0, HashMap::new(), len0, ak0, subst, tid, None, None);
        let nsubst = nth(1, r);
        let tm0 = xa_air_blk_term(blk);
        let ntm = (if (nsubst.len() == 0) { tm0 } else { xa_air_opt_subst_term(tm0, nsubst) });
        let bchg = al_or(nth(3, r), || (!(al_eq(ntm, tm0))));
        let ned = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                ntm,
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        let ex = vec![nth(4, r), nth(5, r), nth(6, r), nth(7, r), nth(8, r), nth(10, r), nth(11, r)];
        let em1 = if ((!ntm.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(ntm)) == "br") &&
                pairp(xa_air_term_args(ntm)) &&
                pairp(tail(xa_air_term_args(ntm))) &&
                pairp(tail(tail(xa_air_term_args(ntm)))) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ntm))), sym("var"))) {
            {
                let tas = xa_air_term_args(ntm);
                let ci = (nth(9, r)).get(xa_air_v_op_arg1(nth(0, tas)));
                let tbn = if al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) {
                    (xa_air_v_op_arg1(nth(1, tas))).to_string()
                } else {
                    None
                };
                let fbn = if al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) {
                    (xa_air_v_op_arg1(nth(2, tas))).to_string()
                } else {
                    None
                };
                let tbi = (if tbn.is_none() { None } else { blkidx.get(tbn) });
                let fbi = (if fbn.is_none() { None } else { blkidx.get(fbn) });
                let pt = xa_air_opt_sf_edge_lt(ci, true, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r));
                let pf = xa_air_opt_sf_edge_lt(ci, None, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r));
                let t_neg_ok = if (!tbi.is_none()) {
                    if (!fbi.is_none()) {
                        if (pred_cnt.get(tbi) == 2) {
                            if (pred_cnt.get(fbi) == 1) {
                                if pairp(ci) {
                                    if (nth(0, ci) == "l.ult") {
                                        if al_eq(xa_air_v_op_tag(nth(1, ci)), sym("var")) {
                                            if al_eq(xa_air_v_op_tag(nth(2, ci)), sym("var")) {
                                                xa_air_ni_neg_step_p(
                                                    al_vec_ref(blocks, fbi),
                                                    xa_air_v_op_arg1(nth(1, ci)),
                                                    xa_air_v_op_arg1(nth(2, ci)),
                                                    tbn,
                                                    valtbl,
                                                    blocks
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
                };
                let e1 = (if ((!tbi.is_none()) && (pred_cnt.get(tbi) == 1)) { map_put(edge_m, tbi, vec![nth(4, r), nth(5, r), nth(6, r), head(pt), tail(pt), nth(10, r), nth(11, r)]) } else { (if al_truthy(&(t_neg_ok)) { map_put(edge_m, tbi, vec![nth(4, r), nth(5, r), nth(6, r), head(pt), nth(8, r), nth(10, r), nth(11, r)]) } else { edge_m }) });
                if ((!fbi.is_none()) && (pred_cnt.get(fbi) == 1)) {
                    map_put(e1, fbi, vec![nth(4, r), nth(5, r), nth(6, r), head(pf), tail(pf), nth(10, r), nth(11, r)])
                } else {
                    e1
                }
            }
        } else {
            edge_m
        };
        xa_air_opt_sf_rpo(tail(rpo), blocks, blkidx, idom, pred_cnt, valtbl, uses_m, sar3_m, f60_seed, nomv, inst_tgts, inc_m, map_put(st_em, b, ex), em1, nsubst, nth(2, r), ned)
    }
}

/// Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params).
pub fn xa_air_opt_l_shl_factor_core_ex(fn_: Val, f60_seed: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((nb == 0) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(al_truthy(&(xa_air_opt_sf_has_cand_p(blocks, 0, nb)))))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let blkidx = xa_air_fn_blkidx(fn_);
        let nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "sv-nomv");
        let pri = if (nb <= 1) {
            vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
        } else {
            xa_air_opt_blks_pri(blocks, blkidx)
        };
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let uses_m = xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new());
        let sar3_m = xa_air_opt_sf_sar3_uses(reverse(rpo), blocks, HashMap::new());
        let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let inc_m = xa_air_sroa_inc_src(blocks, 0, nb, HashMap::new());
        let r = xa_air_opt_sf_rpo(rpo, blocks, blkidx, idom, pred_cnt, valtbl, uses_m, sar3_m, f60_seed, nomv, it, inc_m, HashMap::new(), HashMap::new(), HashMap::new(), 0, HashMap::new());
        let ed = nth(0, r);
        let sub = nth(1, r);
        if (ed.len() == 0) {
            fn_
        } else {
            let b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, ed, None);
            let b1 = (if (sub.len() == 0) { b0 } else { xa_air_opt_apply_subst_blks(b0, 0, nb, sub, None) });
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, b1, blkidx))
        }
    }
}

pub fn xa_air_opt_l_shl_factor_core(fn_: Val) -> Val {
    xa_air_opt_l_shl_factor_core_ex(fn_, HashMap::new())
}

/// Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR).
pub fn xa_air_opt_l_o2_post_pre(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_norm_idx_fn(fn_))))
    }
}

/// Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard.
// local
fn xa_air_opt_sf_loop_cost(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (nb < 3) {
        0
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, HashMap::new());
        let dm = xa_air_cs_loop_depths(map_keys(be_m), be_m, nth(0, pri), HashMap::new());
        xa_air_opt_sf_lcost_blks(rpo, blocks, dm, 0)
    }
}

/// Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard.
// local
fn xa_air_opt_sf_lcost_blks(rpo: Val, blocks: Vec<Val>, dm: Val, acc: i64) -> Val {
    if rpo.is_none() {
        acc
    } else {
        let b = head(rpo);
        let d = {
            let v = dm.get(b);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let blk = al_vec_ref(blocks, b);
        let cold = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
            || xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
        );
        let mul = (if (d <= 0) { 0 } else { (if (d == 1) { 1 } else { (if (d == 2) { 10 } else { 50 }) }) });
        xa_air_opt_sf_lcost_blks(tail(rpo), blocks, dm, if ((mul == 0) || al_truthy(&(cold))) {
            acc
        } else {
            al_wrap((acc + al_wrap((mul * xa_air_opt_sf_lcost_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), 0)))))
        })
    }
}

/// Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2.
// local
fn xa_air_opt_sf_lcost_is(iv: Vec<Val>, i: i64, n: i64, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i)));
        let w = (if ((op == "l.shl") || (op == "l.sar")) { 64 } else { (if ((op == "l.fix.word") || (op == "l.val.bits")) { 1 } else { 2 }) });
        xa_air_opt_sf_lcost_is(iv, al_wrap((i + 1)), n, al_wrap((acc + w)))
    }
}

/// Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking).
// local
fn xa_air_opt_sf_clean(fn_: Val, f60_seed: Val) -> Val {
    let f1 = xa_air_opt_l_shl_factor_core_ex(xa_air_opt_dce_fn(fn_), f60_seed);
    let f2 = xa_air_opt_l_cold_sink_fn(f1);
    if (al_eq(f1, fn_) && al_eq(f2, f1)) {
        f2
    } else {
        xa_air_opt_l_shl_factor_core_ex(f2, f60_seed)
    }
}

/// O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots).
// local
fn xa_air_opt_sf_has_val_slot_p(blocks: Vec<Val>, b: i64, nb: i64, p: i64) -> bool {
    if (b >= nb) {
        None
    } else {
        let ps = xa_air_blk_params(al_vec_ref(blocks, b));
        if ((p < xa_list_len(ps)) && ((xa_air_v_param_type(nth(p, ps))).to_string() == "val")) {
            true
        } else {
            xa_air_opt_sf_has_val_slot_p(blocks, al_wrap((b + 1)), nb, p)
        }
    }
}

/// Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost.
// local
fn xa_air_opt_sf_uiv_greedy(fn_: Val, f60_m: Val, p: i64, np: i64, best_c: i64) -> Val {
    if (p >= np) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        if (!(al_truthy(&(xa_air_opt_sf_has_val_slot_p(blks, 0, blks.len(), p))))) {
            xa_air_opt_sf_uiv_greedy(fn_, f60_m, al_wrap((p + 1)), np, best_c)
        } else {
            let ur = xa_air_opt_uiv2_one_fn_ex(fn_, p, f60_m);
            let fu = head(ur);
            let f60_1 = tail(ur);
            if al_eq(fu, fn_) {
                xa_air_opt_sf_uiv_greedy(fn_, f60_m, al_wrap((p + 1)), np, best_c)
            } else {
                let fc = xa_air_opt_sf_clean(fu, f60_1);
                let nc = xa_air_opt_sf_loop_cost(fc);
                if (nc < best_c) {
                    xa_air_opt_sf_uiv_greedy(fc, f60_1, al_wrap((p + 1)), np, nc)
                } else {
                    xa_air_opt_sf_uiv_greedy(fn_, f60_m, al_wrap((p + 1)), np, best_c)
                }
            }
        }
    }
}

/// `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking.
pub fn xa_air_opt_l_shl_factor_fn(fn0: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn0)))) {
        fn0
    } else {
        let f_base0 = xa_air_opt_l_shl_factor_core(fn0);
        let f_base1 = xa_air_opt_l_cold_sink_fn(f_base0);
        let f_base = if (al_eq(f_base0, fn0) && al_eq(f_base1, f_base0)) {
            f_base1
        } else {
            xa_air_opt_l_shl_factor_core(f_base1)
        };
        let ur = xa_air_opt_uiv2_fn_ex(f_base);
        let fu = head(ur);
        let f60_all = tail(ur);
        if al_eq(fu, f_base) {
            f_base
        } else {
            let c_base = xa_air_opt_sf_loop_cost(f_base);
            let fc = xa_air_opt_sf_clean(fu, f60_all);
            let c_all = xa_air_opt_sf_loop_cost(fc);
            if (c_all < c_base) {
                fc
            } else {
                xa_air_opt_sf_uiv_greedy(f_base, HashMap::new(), 0, 6, c_base)
            }
        }
    }
}

/// Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups).
pub fn xa_air_opt_l_lut_pick_groups(ks: Val, grp: Val, acc: Val, ng: i64, tot: i64) -> Val {
    if (ks.is_none() || (ng >= 4)) {
        if (tot >= 3) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let e = grp.get(head(ks));
        let n = xa_list_len(nth(3, e));
        if (n >= 2) {
            xa_air_opt_l_lut_pick_groups(tail(ks), grp, cons(e, acc), al_wrap((ng + 1)), al_wrap((tot + n)))
        } else {
            xa_air_opt_l_lut_pick_groups(tail(ks), grp, acc, ng, tot)
        }
    }
}

/// Concatenates all bounds-check block IDs from selected LUT groups `gs`.
pub fn xa_air_opt_l_lut_all_bids(gs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        xa_air_opt_l_lut_all_bids(tail(gs), xa_append_fast(nth(3, head(gs)), acc))
    }
}

/// Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`.
pub fn xa_air_opt_l_lut_emit_conds(gs: Val, am: Val, ms: Val, acc_ok: Val, fx: Val) -> Val {
    if gs.is_none() {
        cons(acc_ok, ms)
    } else {
        let g = head(gs);
        let v = nth(0, g);
        let form = nth(1, g);
        let umax = nth(2, g);
        let vop = (if am.contains_key(v) { am.get(v) } else { vec![sym("var"), v] });
        let l0 = xa_air_opt_loop_emit(
            ms,
            "lut_l",
            "i64",
            "l.load",
            vec![
                vec![sym("imm-type"), "i64"],
                vop,
                vec![sym("imm-i"), (if al_eq(form, sym("str6")) { 6 } else { 3 })]
            ],
            fx
        );
        let l1 = if al_eq(form, sym("pvec3s")) {
            xa_air_opt_loop_emit(tail(l0), "lut_s", "i64", "l.shl", vec![head(l0), vec![sym("imm-i"), 3]], fx)
        } else {
            l0
        };
        let ok = xa_air_opt_loop_emit(
            tail(l1),
            "lut_ok",
            "b1",
            "l.ult",
            vec![vec![sym("imm-i"), umax], head(l1)],
            fx
        );
        if acc_ok.is_none() {
            xa_air_opt_l_lut_emit_conds(tail(gs), am, tail(ok), head(ok), fx)
        } else {
            let z0 = xa_air_opt_loop_emit(
                tail(ok),
                "lut_z",
                "i64",
                "l.zext",
                vec![vec![sym("imm-type"), "i64"], acc_ok],
                fx
            );
            let z1 = xa_air_opt_loop_emit(
                tail(z0),
                "lut_z",
                "i64",
                "l.zext",
                vec![vec![sym("imm-type"), "i64"], head(ok)],
                fx
            );
            let ad = xa_air_opt_loop_emit(tail(z1), "lut_a", "i64", "l.and", vec![head(z0), head(z1)], fx);
            let cb = xa_air_opt_loop_emit(tail(ad), "lut_c", "b1", "l.ne", vec![head(ad), vec![sym("imm-i"), 0]], fx);
            xa_air_opt_l_lut_emit_conds(tail(gs), am, tail(cb), head(cb), fx)
        }
    }
}

/// Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged.
pub fn xa_air_opt_gvn_lb1_next(op: Val, attrs: Val, lb1: Val) -> Val {
    if ((lb1.len() == 0) ||
        ((!(op == "h.arena.exit")) && (!(al_truthy(&(xa_air_opt_gvn_barrier_p(op, attrs))))))) {
        lb1
    } else {
        HashMap::new()
    }
}

/// Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback.
pub fn xa_air_opt_gvn_branch_ex(term: Val, av: Val, tests: Val, lb1: Val) -> Val {
    let b0 = xa_air_opt_gvn_branch(term, av, tests);
    if (!b0.is_none()) {
        b0
    } else {
        xa_air_opt_gvn_branch_lb1(term, av, tests, lb1)
    }
}

/// Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`.
pub fn xa_air_opt_gvn_branch_lb1(term: Val, av: Val, tests: Val, lb1: Val) -> Val {
    if ((!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "br") &&
        (lb1.len() > 0) &&
        (av[0].len() > 0)) {
        let args = xa_air_term_args(term);
        let c = head(args);
        let name = (if al_eq(xa_air_v_op_tag(c), sym("var")) { xa_air_v_op_arg1(c) } else { None });
        let key = (if ((!name.is_none()) && lb1.contains_key(name)) { tests.get(name) } else { None });
        let tn = xa_air_v_op_arg1(nth(1, args));
        let fn_ = xa_air_v_op_arg1(nth(2, args));
        if (stringp(key) && (!(tn == fn_)) && pairp(av[0].get(key))) {
            vec![key, tn, fn_]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
/// has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
/// sibling return slot, closure, or data structure observes the box's `eq` identity.
// local
fn xa_air_ipa_chain_uniq_p(op: Val, vt: Val, blocks: Val, inc1: Val, uc: Val, fuel: i64) -> bool {
    if (uc.is_none() || (fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(op);
        let ve = vt.get(nm);
        let dop = (if (pairp(ve) && (!((nth(5, ve)).is_none()))) { (nth(5, ve)).to_string() } else { "" });
        if (!(xa_air_ipa_get_cnt(uc, nm) == 1)) {
            None
        } else if (dop == "param") {
            let blk = al_vec_ref(blocks, nth(3, ve));
            let args = inc1.get(xa_air_blk_name(blk));
            let j = (if args.is_none() { -1 } else { xa_air_opt_sf_param_pos(xa_air_blk_params(blk), nm, 0) });
            if ((j < 0) || (j >= xa_list_len(args))) {
                None
            } else {
                xa_air_ipa_chain_uniq_p(nth(j, args), vt, blocks, inc1, uc, al_wrap((fuel - 1)))
            }
        } else if ((dop == "h.check") || (dop == "h.refine")) {
            let ins = xa_air_ipa_def_inst(nm, vt, blocks);
            let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            let src = (if (dop == "h.check") { nth(1, args) } else { head(args) });
            if src.is_none() {
                None
            } else {
                xa_air_ipa_chain_uniq_p(src, vt, blocks, inc1, uc, al_wrap((fuel - 1)))
            }
        } else if (dop == "call.rt") {
            let ins = xa_air_ipa_def_inst(nm, vt, blocks);
            let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            (!(pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                ((xa_air_v_op_arg1(head(args)).to_string() == "rt_b_f64") ||
                    (xa_air_v_op_arg1(head(args)).to_string() == "rt_b_f64_i64"))))
        } else {
            true
        }
    }
}

/// Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`.
pub fn xa_air_ipa_fresh_cls(op: Val, ctx: Val) -> Val {
    let uc = nth(4, ctx);
    if (uc.is_none() ||
        al_truthy(&(xa_air_ipa_chain_uniq_p(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), uc, 16)))) {
        sym("fresh")
    } else {
        sym("f64")
    }
}

/// True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`.
pub fn xa_air_opt_h_refine_prefix_ok_p(insts: Val, i: Val, n: Val, cval_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        if (!(opstr == "h.refine")) {
            true
        } else {
            let dsts = xa_air_inst_dsts(ins);
            let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
            let args = xa_air_inst_args(ins);
            let cv = if (stringp(d0) && pairp(args)) {
                xa_air_opt_h_resolve_cval(head(args), cval_m)
            } else {
                None
            };
            if (pairp(cv) && al_eq(head(cv), sym("fix")) && xa_air_inst_attrs(ins).is_none()) {
                xa_air_opt_h_refine_prefix_ok_p(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv))
            } else {
                None
            }
        }
    }
}

