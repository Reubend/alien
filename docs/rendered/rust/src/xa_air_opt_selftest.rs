// [Alien pure view (rust) | 129 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Self-test helper looking up an optimized function record by name in an AIR module.
pub fn xa_air_opt_st_find_fn(mod_: Val, fname: Val) -> Val {
    xa_air_opt_st_find_fn_loop(xa_air_mod_funcs(mod_), fname)
}

/// Tail-recursive function-list search backing xa-air-opt-st-find-fn.
pub fn xa_air_opt_st_find_fn_loop(fns: Val, fname: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)) == fname) {
        head(fns)
    } else {
        xa_air_opt_st_find_fn_loop(tail(fns), fname)
    }
}

/// Self-test helper counting instructions with a given opcode within a single block.
pub fn xa_air_opt_st_count_op_insts(insts: Val, i: Val, n: Val, opname: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ok = ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == opname);
        xa_air_opt_st_count_op_insts(insts, al_wrap((i + 1)), n, opname, (if al_truthy(&(ok)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Self-test helper counting total occurrences of an opcode across an AIR function.
pub fn xa_air_opt_st_count_op(fn_: Val, opname: Val) -> Val {
    xa_air_opt_st_count_op_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), opname, 0)
}

/// Self-test helper: true when an instruction is a direct `call`/`call.u` to a specific symbolic callee.
pub fn xa_air_opt_st_is_callee_ins_p(ins: Val, callee: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    (
        ((op == "call") || (op == "call.u")) &&
        (
            pairp(args) &&
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (xa_air_v_op_arg1(head(args)).to_string() == callee)
            )
        )
    )
}

/// Self-test helper: true when a terminator is a `tailcall`/`tailcall.u` to a specific symbolic callee.
pub fn xa_air_opt_st_is_callee_term_p(term: Val, callee: Val) -> Val {
    if term.is_none() {
        None
    } else {
        let op = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        (
            ((op == "tailcall") || (op == "tailcall.u")) &&
            (
                pairp(targs) &&
                (
                    al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(targs)).to_string() == callee)
                )
            )
        )
    }
}

/// Self-test helper counting `(call|tailcall ... (sym <callee>) ...)` sites across one function.
pub fn xa_air_opt_st_count_callee_insts(insts: Val, i: Val, n: Val, callee: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_st_count_callee_insts(insts, al_wrap((i + 1)), n, callee, if al_truthy(&(xa_air_opt_st_is_callee_ins_p(al_vec_ref(insts, i), callee))) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Tail-recursive block loop backing xa-air-opt-st-count-callee.
pub fn xa_air_opt_st_count_callee_blks(blocks: Val, b: Val, nb: Val, callee: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let ic = xa_air_opt_st_count_callee_insts(insts, 0, insts.len(), callee, acc);
        let tc = if al_truthy(&(xa_air_opt_st_is_callee_term_p(term, callee))) {
            al_wrap((ic + 1))
        } else {
            ic
        };
        xa_air_opt_st_count_callee_blks(blocks, al_wrap((b + 1)), nb, callee, tc)
    }
}

/// Self-test helper counting `(call (sym <callee>) ...)` or tail `(tailcall (sym <callee>) ...)` sites across one function.
pub fn xa_air_opt_st_count_callee(fn_: Val, callee: Val) -> Val {
    xa_air_opt_st_count_callee_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), callee, 0)
}

/// Tail-recursive block loop backing xa-air-opt-st-count-op.
pub fn xa_air_opt_st_count_op_blks(blocks: Val, b: Val, nb: Val, opname: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_st_count_op_blks(blocks, al_wrap((b + 1)), nb, opname, xa_air_opt_st_count_op_insts(insts, 0, insts.len(), opname, acc))
    }
}

/// Self-test helper returning the first instruction matching an opcode name in a block.
pub fn xa_air_opt_st_find_inst_op_loop(insts: Val, i: Val, n: Val, opname: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        if (xa_air_inst_op(ins).to_string() == opname) {
            ins
        } else {
            xa_air_opt_st_find_inst_op_loop(insts, al_wrap((i + 1)), n, opname)
        }
    }
}

/// Self-test helper returning the first instruction matching an opcode across a function.
pub fn xa_air_opt_st_find_inst(fn_: Val, opname: Val) -> Val {
    xa_air_opt_st_find_inst_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), opname)
}

/// Tail-recursive block loop backing xa-air-opt-st-find-inst.
pub fn xa_air_opt_st_find_inst_blks(blocks: Val, b: Val, nb: Val, opname: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_opt_st_find_inst_op_loop(insts, 0, insts.len(), opname);
        if (!r.is_none()) {
            r
        } else {
            xa_air_opt_st_find_inst_blks(blocks, al_wrap((b + 1)), nb, opname)
        }
    }
}

/// Self-test helper counting instructions in a block matching an opcode and (key . val) attribute.
pub fn xa_air_opt_st_count_attr_insts(insts: Val, i: Val, n: Val, opname: Val, key: Val, val: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let ah = xa_air_v_get_attr(xa_air_inst_attrs(ins), key);
        let ok = ((xa_air_inst_op(ins).to_string() == opname) && ((!ah.is_none()) && (tail(ah) == val)));
        xa_air_opt_st_count_attr_insts(insts, al_wrap((i + 1)), n, opname, key, val, (if al_truthy(&(ok)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Self-test helper counting instructions in a function matching an opcode and attribute value (e.g., tag0, alloc-batch-*).
pub fn xa_air_opt_st_count_attr(fn_: Val, opname: Val, key: Val, val: Val) -> Val {
    xa_air_opt_st_count_attr_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), opname, key, val, 0)
}

/// Tail-recursive block loop backing xa-air-opt-st-count-attr.
pub fn xa_air_opt_st_count_attr_blks(blocks: Val, b: Val, nb: Val, opname: Val, key: Val, val: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_st_count_attr_blks(blocks, al_wrap((b + 1)), nb, opname, key, val, xa_air_opt_st_count_attr_insts(insts, 0, insts.len(), opname, key, val, acc))
    }
}

/// Self-test predicate checking whether a function contains an (h.const (i val)) matching a target integer.
pub fn xa_air_opt_st_has_const_i_p(fn_: Val, val: Val) -> Val {
    xa_air_opt_st_has_const_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), val)
}

/// Tail-recursive block loop backing xa-air-opt-st-has-const-i-p.
pub fn xa_air_opt_st_has_const_blks(blocks: Val, b: Val, nb: Val, val: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_st_has_const_insts(insts, 0, insts.len(), val))) {
            true
        } else {
            xa_air_opt_st_has_const_blks(blocks, al_wrap((b + 1)), nb, val)
        }
    }
}

/// Tail-recursive instruction scan checking for (h.const (i val)) inside a single block.
pub fn xa_air_opt_st_has_const_insts(insts: Val, i: Val, n: Val, val: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        if ((xa_air_inst_op(ins).to_string() == "h.const") &&
            pairp(xa_air_inst_args(ins)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")) &&
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) == val)) {
            true
        } else {
            xa_air_opt_st_has_const_insts(insts, al_wrap((i + 1)), n, val)
        }
    }
}

/// Self-test predicate verifying that every h.eq instruction in a block folded to (h.eq nil nil).
pub fn xa_air_opt_st_all_heq_true_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        if (xa_air_inst_op(ins).to_string() == "h.eq") {
            if (xa_air_inst_args(ins) == vec![vec![sym("imm-nil")], vec![sym("imm-nil")]]) {
                xa_air_opt_st_all_heq_true_p(insts, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else {
            xa_air_opt_st_all_heq_true_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Self-test helper returning the target block name of a named block's `jump` terminator, or nil.
pub fn xa_air_opt_st_jump_target(fn_: Val, bname: Val) -> Val {
    let b = xa_air_fn_blkidx(fn_).get(bname);
    if b.is_none() {
        None
    } else {
        let term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn_), b));
        if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "jump") &&
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(term))), sym("blk-ref"))) {
            xa_air_v_op_arg1(head(xa_air_term_args(term)))
        } else {
            None
        }
    }
}

/// Checks that a threaded false edge reaches its final target after the second AIR-H pass prunes the empty intermediary.
// local
fn xa_air_opt_st_false_edge_bypassed_p(fn_: Val, from: Val, bypassed: Val, target: Val) -> Val {
    if fn_.is_none() {
        None
    } else {
        let idx = xa_air_fn_blkidx(fn_);
        let b = idx.get(from);
        if (!b.is_none()) {
            if (!idx.contains_key(bypassed)) {
                {
                    let term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn_), b));
                    if (xa_air_term_op(term) == "br") {
                        {
                            let edge = nth(2, xa_air_term_args(term));
                            (al_eq(xa_air_v_op_tag(edge), sym("blk-ref")) && (xa_air_v_op_arg1(edge) == target))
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

/// Self-test: tagged constants beyond +-2^57 only prove tag 0, raw words beyond the fixnum range give nothing, and
/// tag extraction and masking stay BigInt-safe.
pub fn xa_air_opt_st_jt_bigint_p() -> Val {
    (
        (xa_air_opt_jt_imm_info(vec![sym("imm-i"), 144115188075855872], None) == cons(true, 0)) &&
        (
            (xa_air_opt_jt_imm_info(vec![sym("imm-i"), -144115188075855872], None) == cons(sym("b"), -1152921504606846976)) &&
            (
                (xa_air_opt_jt_imm_info(vec![sym("imm-i"), 1152921504606846976], true)).is_none() &&
                (
                    (xa_air_opt_jt_low3(-9223372036854775807) == 1) &&
                    (
                        (xa_air_opt_jt_and_info(cons(sym("b"), 9223372036854775807), cons(sym("b"), 7)) == cons(sym("b"), 7)) &&
                        (xa_air_opt_jt_and_info(cons(sym("b"), 9223372036854775807), cons(sym("b"), 12))).is_none()
                    )
                )
            )
        )
    )
}

/// Self-test: `l.fix.word` clears the low three bits of an exact word and proves tag 0 otherwise.
pub fn xa_air_opt_st_jt_fix_word_p() -> Val {
    let cst = cons(HashMap::new(), HashMap::new());
    (
        (xa_air_opt_jt_eval_op("l.fix.word", vec![vec![sym("imm-i"), 7]], None, cst, "val", None) == cons(sym("b"), 0)) &&
        (
            (xa_air_opt_jt_eval_op("l.fix.word", vec![vec![sym("imm-i"), 13]], None, cst, "val", None) == cons(sym("b"), 8)) &&
            (xa_air_opt_jt_eval_op(
                "l.fix.word",
                vec![vec![sym("var"), "w"]],
                vec![cons("w", cons(true, 5))],
                cst,
                "val",
                "i64"
            ) == cons(true, 0))
        )
    )
}

/// Self-test: raw arithmetic and ordered comparisons fold only at i64, never at a narrower wrapping width.
pub fn xa_air_opt_st_jt_narrow_p() -> Val {
    let cst = cons(HashMap::new(), HashMap::new());
    let big = vec![vec![sym("imm-i"), 2147483647], vec![sym("imm-i"), 1]];
    let cmp = vec![vec![sym("imm-i"), 2147483648], vec![sym("imm-i"), 0]];
    (
        (xa_air_opt_jt_eval_op("l.add", big, None, cst, "i32", "i32")).is_none() &&
        (
            (xa_air_opt_jt_eval_op("l.add", big, None, cst, "i64", "i64") == cons(sym("b"), 2147483648)) &&
            (
                (xa_air_opt_jt_eval_op("l.lt", cmp, None, cst, "b1", "i32")).is_none() &&
                (
                    (xa_air_opt_jt_eval_op("l.lt", cmp, None, cst, "b1", "i64") == cons(sym("b"), 0)) &&
                    (xa_air_opt_jt_eval_op("l.eq", cmp, None, cst, "b1", "i8")).is_none()
                )
            )
        )
    )
}

/// Builds the test-chain blocks of the wide-join self-test: block t<i> compares x with i and on a match jumps to the
/// join with y, else falls through to t<i+1>; the last block passes nil, the only edge the join's null test decides.
pub fn xa_air_opt_st_wide_blks(i: i64, n: i64, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        let si = i.to_string();
        let line = if (i == n) {
            concat("    (block t", si, " ()\n      (= (nv val) (h.const nil))\n      (jump (j nv)))\n")
        } else {
            concat("    (block t", si, " ()\n      (= (k", si, " val) (h.const (i ", si, ")))\n      (= (c", si, " b1) (h.eq x k", si, "))\n      (br c", si, " (j y) t", (al_wrap((i + 1))).to_string(), "))\n")
        };
        xa_air_opt_st_wide_blks(al_wrap((i + 1)), n, concat(acc, line))
    }
}

/// Self-test helper running the jump-threading dominance check for bypassing join `bn` toward `sn` (other successor
/// `on`, names used in block `un`) over a parsed function's own CFG; returns (ok . fuel-left).
pub fn xa_air_opt_st_jt_dom(fn_: Val, bn: Val, on: Val, sn: Val, un: Val, fuel: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, None);
    let pm = xa_air_opt_gvn_preds_opt(head(rr), blocks, blkidx, HashMap::new(), true);
    let idom = xa_air_opt_jt_idom(head(rr), pm, tail(rr), HashMap::new(), 6);
    cons(
        if (!idom.is_none()) {
            xa_air_opt_jt_dom_ok_p(
                blkidx.get(bn),
                blkidx.get(on),
                blkidx.get(sn),
                vec![blkidx.get(un)],
                cons(idom, pm)
            )
        } else {
            None
        },
        fuel
    )
}

/// Self-test: a join fed by a 600-deep test chain threads its decided nil edge (the unused entry test only makes the
/// function big enough for GVN), and the dominance check behind that bypass walks only the other successor's own region
/// (no fuel spent) instead of the whole dominator chain.
pub fn xa_air_opt_st_jt_wide_join_p() -> Val {
    let n = 600;
    let src = concat("(air-module jt_wide\n  (func w ((x val) (y val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((x val) (y val))\n      (= (q b1) (h.is (kind fix) x))\n      (jump t0))\n", xa_air_opt_st_wide_blks(0, n, ""), "    (block j ((v val))\n      (= (z b1) (h.null? v))\n      (br z none some))\n", "    (block none ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block some () (ret v))))\n");
    let pr = xa_air_parse_str(src);
    let fn0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { xa_air_opt_st_find_fn(tail(pr), "w") });
    let dr = (if fn0.is_none() { None } else { xa_air_opt_st_jt_dom(fn0, "j", "some", "none", "some", 100) });
    let or1 = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_h_mod(tail(pr)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(or1))) { None } else { xa_air_opt_st_find_fn(tail(or1), "w") });
    if pairp(dr) {
        if al_eq(head(dr), true) {
            if (tail(dr) == 100) {
                xa_air_opt_st_false_edge_bypassed_p(fn_, concat("t", (al_wrap((n - 1))).to_string()), concat("t", n.to_string()), "none")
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

/// Self-test: a decided edge is not threaded past a join whose parameter is used where the other successor's path
/// merges with the taken one, and a use behind a diamond inside the other successor's region still threads.
pub fn xa_air_opt_st_jt_merge_use_p() -> Val {
    let src = concat("(air-module jt_merge\n", "  (func m ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty () (= (e0 val) (h.const (i 1))) (jump (tail e0)))\n", "    (block full () (= (e1 val) (h.const (i 2))) (jump (tail e1)))\n", "    (block tail ((k val)) (ret v)))\n", "  (func d ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block full ()\n      (= (c1 b1) (h.is (kind fix) y))\n      (br c1 fa fb))\n", "    (block fa () (= (a0 val) (h.const (i 1))) (jump (fj a0)))\n", "    (block fb () (= (b0 val) (h.const (i 2))) (jump (fj b0)))\n", "    (block fj ((k val)) (ret v))))\n");
    let pr = xa_air_parse_str(src);
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { xa_air_opt_st_find_fn(tail(pr), "m") });
    let d0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { xa_air_opt_st_find_fn(tail(pr), "d") });
    let mr = if m0.is_none() {
        None
    } else {
        xa_air_opt_st_jt_dom(m0, "join", "full", "empty", "tail", 100)
    };
    let dr = (if d0.is_none() { None } else { xa_air_opt_st_jt_dom(d0, "join", "full", "empty", "fj", 100) });
    let or1 = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_h_mod(tail(pr)) });
    let vr = (if al_truthy(&(xa_air_err_p(or1))) { vec![None, None] } else { xa_air_verify_mod(tail(or1)) });
    let m1 = (if al_truthy(&(xa_air_err_p(or1))) { None } else { xa_air_opt_st_find_fn(tail(or1), "m") });
    let d1 = (if al_truthy(&(xa_air_err_p(or1))) { None } else { xa_air_opt_st_find_fn(tail(or1), "d") });
    if pairp(mr) {
        if head(mr).is_none() {
            if pairp(dr) {
                if al_eq(head(dr), true) {
                    if (!head(vr).is_none()) {
                        if (!m1.is_none()) {
                            if (!d1.is_none()) {
                                if (xa_air_opt_st_jump_target(m1, "notp") == "join") {
                                    xa_air_opt_st_false_edge_bypassed_p(d1, "entry", "notp", "empty")
                                } else {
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

/// Self-test: after jump threading leaves a join with one predecessor, the second fact round folds the type tests on
/// its parameter, so AIR-L carries no header load on the now statically known pair for the verifier to reject.
pub fn xa_air_opt_st_refold_e2e_p() -> Val {
    let h0 = xa_air_lower_str(
        "opt_refold",
        concat("(def rf (x) (let ((v (if x nil (cons x x)))) (if (null v) 0 (list (i64-vecp v) (mapp v) (pairp v)))))", " (rf 1)")
    );
    let h1 = (if al_truthy(&(xa_air_err_p(h0))) { h0 } else { xa_air_opt_h_mod(tail(h0)) });
    let hv = (if al_truthy(&(xa_air_err_p(h1))) { vec![None, None] } else { xa_air_verify_mod(tail(h1)) });
    let l0 = (if al_truthy(&(xa_air_err_p(h1))) { h1 } else { xa_air_h2l_mod(tail(h1)) });
    let l1 = (if al_truthy(&(xa_air_err_p(l0))) { l0 } else { xa_air_opt_l_mod(tail(l0)) });
    let lv = (if al_truthy(&(xa_air_err_p(l1))) { vec![None, None] } else { xa_air_verify_mod(tail(l1)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(h1))) { None } else { xa_air_opt_st_find_fn(tail(h1), "rf") });
    (
        (!head(hv).is_none()) &&
        ((!head(lv).is_none()) && ((!fn_.is_none()) && (xa_air_opt_st_count_op(fn_, "h.is") == 0)))
    )
}

/// Self-test helper: lowers `src` to AIR-H, optimizes it, and reports whether AIR-H and the optimized AIR-L both
/// verify and function `fname` keeps no h.is type test.
pub fn xa_air_opt_st_src_folds_p(mod_name: Val, src: Val, fname: Val) -> Val {
    let h0 = xa_air_lower_str(mod_name, src);
    let h1 = (if al_truthy(&(xa_air_err_p(h0))) { h0 } else { xa_air_opt_h_mod(tail(h0)) });
    let hv = (if al_truthy(&(xa_air_err_p(h1))) { vec![None, None] } else { xa_air_verify_mod(tail(h1)) });
    let l0 = (if al_truthy(&(xa_air_err_p(h1))) { h1 } else { xa_air_h2l_mod(tail(h1)) });
    let l1 = (if al_truthy(&(xa_air_err_p(l0))) { l0 } else { xa_air_opt_l_mod(tail(l0)) });
    let lv = (if al_truthy(&(xa_air_err_p(l1))) { vec![None, None] } else { xa_air_verify_mod(tail(l1)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(h1))) { None } else { xa_air_opt_st_find_fn(tail(h1), fname) });
    (
        (!head(hv).is_none()) &&
        ((!head(lv).is_none()) && ((!fn_.is_none()) && (xa_air_opt_st_count_op(fn_, "h.is") == 0)))
    )
}

/// Builds stages `i`..`n` of a refold cascade: stage i joins y with (cons v<i-1> z) on (i64-vecp v<i-1>), so its join
/// keeps a single live predecessor only once the previous stage's test folds.
pub fn xa_air_opt_st_cascade_lets(i: i64, n: i64, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        let pv = concat("v", (al_wrap((i - 1))).to_string());
        xa_air_opt_st_cascade_lets(al_wrap((i + 1)), n, concat(acc, " (let ((v", i.to_string(), " (if (i64-vecp ", pv, ") y (cons ", pv, " z))))"))
    }
}

/// Appends `k` copies of `s` to `acc` (the closing parentheses of a generated cascade).
pub fn xa_air_opt_st_repeat_str(s: Val, k: i64, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_air_opt_st_repeat_str(s, al_wrap((k - 1)), concat(acc, s))
    }
}

/// Source of an `n`-stage refold cascade function `casc` (threading the nil edge of v0 starts it).
pub fn xa_air_opt_st_cascade_src(n: i64) -> Val {
    let vn = concat("v", n.to_string());
    concat("(def casc (x y z) (let ((v0 (if x nil (cons x x)))) (if (null v0) 0", xa_air_opt_st_cascade_lets(1, n, ""), " (if (i64-vecp ", vn, ") 1 (if (pairp ", vn, ") (car ", vn, ") 3))", xa_air_opt_st_repeat_str(")", n, ""), "))) (casc nil 1 2)")
}

/// Self-test (rev-2 R21 HIGH-1): joins left with one predecessor in a cascade (the second only once the first one's
/// type test folds and its dead arm goes) fold every type test, for the two-stage reproducer and a 24-stage chain, so
/// AIR-L verifies instead of rejecting a header load on a statically known pair.
pub fn xa_air_opt_st_refold_cascade_p() -> Val {
    if al_truthy(&(xa_air_opt_st_src_folds_p("opt_refold2", concat("(def worker (x y z) (let ((v1 (if x nil (cons x x)))) (if (null v1) 0", " (let ((v2 (if (i64-vecp v1) y (cons v1 z)))) (if (i64-vecp v2) 1 (if (pairp v2) (car v2) 3))))))", " (worker nil 1 2)"), "worker"))) {
        xa_air_opt_st_src_folds_p("opt_refold24", xa_air_opt_st_cascade_src(24), "casc")
    } else {
        None
    }
}

/// Self-test: one fact pass folds a type test that only a dead edge kept open. Entry's test on the pair `p` folds
/// false, so join `j` takes `v` only from `b` and folds its own test in the same pass, the two-block dead arm `a`/`a2`
/// included; `j`'s check on `z` is elided to `z` itself, not to b's check result (which does not dominate `j` while
/// `a2` still enters it), so the pass output verifies. In `g` the first test stays open and nothing folds.
pub fn xa_air_opt_st_facts_dead_edge_p() -> Val {
    let src = concat("(air-module dedge\n", "  (func f ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (p val) (h.cons x y))\n", "      (= (c1 b1) (h.is (kind i64-vec) p))\n", "      (br c1 a b))\n", "    (block a () (jump a2))\n", "    (block a2 () (jump (j y)))\n", "    (block b ()\n", "      (= (k val) (h.check (kind pair) z))\n", "      (= (q val) (h.cons p k))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (k2 val) (h.check (kind pair) z))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret k2))\n", "    (block f2 () (ret v)))\n", "  (func g ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (c1 b1) (h.is (kind i64-vec) x))\n", "      (br c1 a b))\n", "    (block a () (jump (j y)))\n", "    (block b ()\n", "      (= (q val) (h.cons x z))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n");
    let pr = xa_air_parse_str(src);
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let f0 = (if m0.is_none() { None } else { xa_air_opt_st_find_fn(m0, "f") });
    let g0 = (if m0.is_none() { None } else { xa_air_opt_st_find_fn(m0, "g") });
    let f1 = (if f0.is_none() { None } else { xa_air_opt_h_facts(f0) });
    let g1 = (if g0.is_none() { None } else { xa_air_opt_h_facts(g0) });
    let vr = if (f1.is_none() || g1.is_none()) {
        vec![None, None]
    } else {
        xa_air_verify_mod(xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), vec![f1, g1], xa_air_mod_attrs(m0)))
    };
    (
        (!head(vr).is_none()) &&
        (
            (xa_air_opt_st_count_op(f1, "h.is") == 0) &&
            ((xa_air_opt_st_count_op(f1, "h.check") == 1) && (xa_air_opt_st_count_op(g1, "h.is") == 2))
        )
    )
}

/// Self-test: refold repeats its round while one folds a branch. The entry branch on `(h.eq k1 k2)` of two distinct
/// constants is left to cfold (the fact pass only folds `cp`), and only the round after that fold sees join `j` with
/// one predecessor and folds its test on the pair `p`; a single round left that h.is for the AIR-L verifier.
pub fn xa_air_opt_st_refold_repeat_p() -> Val {
    let src = concat("(air-module rrep\n", "  (func g ((x val) (y val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons x y))\n", "      (= (cp b1) (h.is (kind pair) p))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c b1) (h.eq k1 k2))\n", "      (br c a b))\n", "    (block a () (jump (j y)))\n", "    (block b () (jump (j p)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n");
    let pr = xa_air_parse_str(src);
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let f0 = (if m0.is_none() { None } else { xa_air_opt_st_find_fn(m0, "g") });
    let rf = if f0.is_none() {
        None
    } else {
        xa_air_opt_h_refold(xa_air_fn_blocks(f0), xa_air_fn_blkidx(f0))
    };
    let f1 = (if pairp(rf) { xa_air_opt_rebuild_fn(f0, head(rf)) } else { None });
    let vr = if f1.is_none() {
        vec![None, None]
    } else {
        xa_air_verify_mod(xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), vec![f1], xa_air_mod_attrs(m0)))
    };
    (
        pairp(rf) &&
        (
            al_eq(tail(rf), true) &&
            (
                (!head(vr).is_none()) &&
                ((xa_air_opt_st_count_op(f1, "h.is") == 0) && xa_air_fn_blkidx(f1).get("a").is_none())
            )
        )
    )
}

/// Self-test (rev-2 R21 CRIT-1): a decided edge is not threaded past a join whose other successor is the entry block,
/// here the target of a self-TCO jump from the join. The call enters it with no CFG edge, so it dominates the taken
/// successor and every use, and threading `notp` to `s` would leave u's use of `v` undominated.
pub fn xa_air_opt_st_jt_entry_other_p() -> Val {
    let src = concat("(air-module ce1\n", "  (func bad_entry ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap div))\n", "    (block entry ((x val) (y val)) (= (c0 b1) (h.is (kind pair) x)) (br c0 isp notp))\n", "    (block isp () (= (hd val) (h.car x)) (jump (join hd)))\n", "    (block notp () (= (nv val) (h.const nil)) (jump (join nv)))\n", "    (block join ((v val)) (= (k val) (h.car v)) (= (z b1) (h.null? v)) (br z s (entry v y)))\n", "    (block s () (= (t0 val) (h.const (i 1))) (jump u))\n", "    (block u () (ret k))))\n");
    let pr = xa_air_parse_str(src);
    let v0 = (if al_truthy(&(xa_air_err_p(pr))) { vec![None, None] } else { xa_air_verify_mod(tail(pr)) });
    let f0 = if al_truthy(&(xa_air_err_p(pr))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(pr), "bad_entry")
    };
    let dr = (if f0.is_none() { None } else { xa_air_opt_st_jt_dom(f0, "join", "entry", "s", "u", 100) });
    let or1 = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_h_mod(tail(pr)) });
    let v1 = (if al_truthy(&(xa_air_err_p(or1))) { vec![None, None] } else { xa_air_verify_mod(tail(or1)) });
    let f1 = if al_truthy(&(xa_air_err_p(or1))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(or1), "bad_entry")
    };
    (
        (!head(v0).is_none()) &&
        (
            pairp(dr) &&
            (
                head(dr).is_none() &&
                (
                    (!head(v1).is_none()) &&
                    ((!f1.is_none()) && (xa_air_opt_st_jump_target(f1, "notp") == "join"))
                )
            )
        )
    )
}

/// Converts a self-test boolean assertion into nil on pass or the check's name string on failure.
pub fn xa_air_opt_st_check(ok: Val, name: Val) -> Val {
    if al_truthy(&(ok)) {
        None
    } else {
        name
    }
}

/// Builds the body of an n-block trivial parameter chain to verify path-compressed subst resolution > 64 hops.
pub fn xa_air_opt_st_chain_blks(i: Val, n: Val, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        let si = i.to_string();
        let sn = (al_wrap((i + 1))).to_string();
        let line = if (i == n) {
            concat("    (block b", si, " ((p", si, " i64)) (ret p", si, ")))\n")
        } else {
            concat("    (block b", si, " ((p", si, " i64)) (jump (b", sn, " p", si, ")))\n")
        };
        xa_air_opt_st_chain_blks(al_wrap((i + 1)), n, concat(acc, line))
    }
}

/// Verifies that a 68-block trivial block-param chain collapses to 1 block and passes AIR verification.
pub fn xa_air_opt_st_long_chain_p() -> Val {
    let src = concat("(air-module chain68\n  (func f ((x i64)) -> (i64)\n", "    (block entry ((x i64)) (jump (b1 x)))\n", xa_air_opt_st_chain_blks(1, 68, ""), ")\n");
    let pr = xa_air_parse_str(src);
    let or1 = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_l_mod(tail(pr)) });
    let vr = (if al_truthy(&(xa_air_err_p(or1))) { vec![None, None] } else { xa_air_verify_mod(tail(or1)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(or1))) { None } else { xa_air_opt_st_find_fn(tail(or1), "f") });
    ((!head(vr).is_none()) && ((!fn_.is_none()) && (xa_air_fn_blocks(fn_).len() == 1)))
}

/// Exercises M4b static closure dispatch, scalar tail truncation, and dynamic-call fallbacks.
pub fn xa_air_opt_st_call_specialization_p() -> Val {
    let r = xa_air_lower_str(
        "call-test",
        concat("(def s (x) (+ 1 (funcall (lambda (a) (fx+ a 2)) x)))\n", "(def tt (x) -> any (let ((f (lambda (a) (fx+ a 2)))) (funcall f x)))\n", "(def gg (x) -> i64 (funcall (lambda (a) (fx+ a 2)) x))\n", "(def cap (x) (funcall (lambda (a) (fx+ a x)) 1))\n", "(def bad (x) (funcall (lambda (a) (fx+ a 2)) x x))\n", "(def mv (x) (bind (a b c) (funcall (lambda (a) (values a 2)) x) (list a b c)))\n", "(def keep (x) (let ((f (lambda (a) (fx+ a 2)))) (list (funcall f x) f)))\n")
    );
    let fs = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_mod_funcs(tail(r)) });
    let f1 = xa_air_opt_h_known_clo_local(fs);
    let m = xa_air_mk_mod("call-test", None, f1, None);
    let s = xa_air_opt_st_find_fn(m, "s");
    let tt = xa_air_opt_st_find_fn(m, "tt");
    let gg = xa_air_opt_st_find_fn(m, "gg");
    let cap = xa_air_opt_st_find_fn(m, "cap");
    let bad = xa_air_opt_st_find_fn(m, "bad");
    let mv = xa_air_opt_st_find_fn(m, "mv");
    let keep = xa_air_opt_st_find_fn(m, "keep");
    if al_truthy(&(s)) {
        if al_truthy(&(tt)) {
            if al_truthy(&(gg)) {
                if al_truthy(&(cap)) {
                    if al_truthy(&(bad)) {
                        if al_truthy(&(mv)) {
                            if al_truthy(&(keep)) {
                                (
                                    (xa_air_opt_st_count_op(s, "call") == 1) &&
                                    (
                                        (xa_air_opt_st_count_op(s, "h.clo.new") == 0) &&
                                        (
                                            (xa_air_term_op(xa_air_blk_term(xa_air_fn_blocks(tt)[0])) == "tailcall") &&
                                            (
                                                xa_air_term_attrs(xa_air_blk_term(xa_air_fn_blocks(tt)[0])).is_none() &&
                                                (
                                                    (xa_air_term_attrs(xa_air_blk_term(xa_air_fn_blocks(gg)[0])) == vec![vec!["ret-guard", "fix"]]) &&
                                                    (
                                                        (xa_air_opt_st_count_op(cap, "h.clo.new") == 1) &&
                                                        (
                                                            (xa_air_opt_st_count_op(bad, "h.clo.new") == 1) &&
                                                            (
                                                                (xa_air_opt_st_count_op(mv, "h.clo.new") == 1) &&
                                                                (xa_air_opt_st_count_op(keep, "h.clo.new") == 1)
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
                    }
                } else {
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

/// Checks that DCE preserves untouched vectors and copies a retained suffix in order after a deletion.
pub fn xa_air_opt_st_dce_vector_p() -> Val {
    let keep1 = xa_air_mk_inst(
        vec![vec!["v1", "i64"]],
        "l.add",
        vec![vec![sym("imm-i"), 1], vec![sym("imm-i"), 2]],
        None,
        None,
        None
    );
    let dead = xa_air_mk_inst(
        vec![vec!["v2", "i64"]],
        "l.add",
        vec![vec![sym("imm-i"), 3], vec![sym("imm-i"), 4]],
        None,
        None,
        None
    );
    let keep2 = xa_air_mk_inst(
        vec![vec!["v3", "i64"]],
        "l.add",
        vec![vec![sym("imm-i"), 5], vec![sym("imm-i"), 6]],
        None,
        None,
        None
    );
    let keep3 = xa_air_mk_inst(
        vec![vec!["v4", "i64"]],
        "l.add",
        vec![vec![sym("imm-i"), 7], vec![sym("imm-i"), 8]],
        None,
        None,
        None
    );
    let insts = vec![keep1, dead, keep2, keep3];
    let uses = HashMap::from([("v1", 1), ("v3", 1), ("v4", 1)]);
    let filtered = xa_air_opt_dce_filter_rev(insts, 3, uses, None, None);
    let kept = xa_air_opt_dce_filter_rev(insts, 3, map_put(uses, "v2", 1), None, None);
    (
        (head(filtered) == vec![keep1, keep2, keep3]) &&
        (al_eq(head(kept), insts) && (nth(2, kept)).is_none())
    )
}

/// Check every current shortcut member against the authoritative effects/flags, not the optimized path itself.
pub fn xa_air_opt_st_shortcuts_p(ops: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let op = head(ops);
        let info = xa_air_op_info(op);
        let pure = xa_air_opt_dce_pure_fast_p(op);
        if (!info.is_none()) {
            if al_truthy(&(xa_air_opt_gvn_nonbarrier_fast_p(op))) {
                if (!(al_truthy(&(xa_air_opt_gvn_barrier_p(op, vec![sym("test-metadata")]))))) {
                    if ((!al_truthy(&(pure))) ||
                            ((nth(4, info) == 0) && (nth(5, info) == 0) && (!al_truthy(&(xa_air_opt_protected_op_p(op)))))) {
                        xa_air_opt_st_shortcuts_p(tail(ops))
                    } else {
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

/// Ensure shortcut opcodes keep their metadata contracts, including purity for the DCE subset.
pub fn xa_air_opt_st_op_shortcuts_p() -> Val {
    xa_air_opt_st_shortcuts_p(vec![
        "h.const",
        "h.car",
        "h.cdr",
        "h.eq",
        "h.fx.add",
        "h.fx.sub",
        "h.fx.mul",
        "h.fx.and",
        "h.fx.or",
        "h.fx.xor",
        "h.fx.shl",
        "h.fx.shr",
        "h.fx.eq",
        "h.fx.lt",
        "h.fx.gt",
        "h.fx.le",
        "h.fx.ge",
        "h.is",
        "h.null?",
        "h.refine",
        "h.str.len",
        "h.str.byte",
        "h.vec.len",
        "h.vec.ref",
        "l.add",
        "l.and",
        "l.add.ovf",
        "l.eq",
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
        "l.fcmp",
        "l.gt",
        "l.ge",
        "l.load",
        "l.loadx",
        "l.load.imm",
        "l.lt",
        "l.le",
        "l.mul",
        "l.mul.ovf",
        "l.ne",
        "l.neg",
        "l.not",
        "l.or",
        "l.sub",
        "l.sub.ovf",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.select",
        "l.sext",
        "l.tag",
        "l.tc.load",
        "l.ult",
        "l.ule",
        "l.ugt",
        "l.uge",
        "l.val.bits",
        "l.xor",
        "l.zext"
    ])
}

/// Exercise GVN's own branch fold, not the later jump threader, on both edges and at their merge.
pub fn xa_air_opt_st_gvn_precomputed_complement_p() -> Val {
    let lt = "h.fxcmp.lt:vi:x:0";
    let ge = "h.fxcmp.ge:vi:x:0";
    let av = xa_air_opt_pmap_add(
        xa_air_opt_pmap_add(xa_air_opt_pmap_empty(), lt, vec!["lt", "b1", None]),
        ge,
        vec!["ge", "b1", None]
    );
    let state = cons(av, vec![lt, "taken", "untaken"]);
    let tests = HashMap::from([("lt", lt), ("ge", ge)]);
    let term = xa_air_mk_term(
        "br",
        vec![
            vec![sym("var"), "ge"],
            vec![sym("blk-ref"), "yes", vec![vec![sym("var"), "x"]]],
            vec![sym("blk-ref"), "no", vec![vec![sym("var"), "y"]]]
        ],
        None,
        None
    );
    let yes = xa_air_opt_gvn_in_edge(state, "untaken");
    let no = xa_air_opt_gvn_in_edge(state, "taken");
    let jyes = xa_air_opt_gvn_term(term, yes, tests);
    let jno = xa_air_opt_gvn_term(term, no, tests);
    (
        (xa_air_term_op(jyes) == "jump") &&
        (
            (xa_air_term_args(jyes) == vec![vec![sym("blk-ref"), "yes", vec![vec![sym("var"), "x"]]]]) &&
            (
                (xa_air_term_op(jno) == "jump") &&
                (
                    (xa_air_term_args(jno) == vec![vec![sym("blk-ref"), "no", vec![vec![sym("var"), "y"]]]]) &&
                    al_eq(term, xa_air_opt_gvn_term(term, xa_air_opt_pmap_inter(yes, no), tests))
                )
            )
        )
    )
}

/// Verify that two successive fusions keep all three joins' edge values in SSA order.
pub fn xa_air_opt_st_fd_chain_p() -> Val {
    let src = concat("(air-module fd_chain\n", "  (func f ((test b1) (x i64) (y i64)) -> (i64)\n", "    (block entry ((test b1) (x i64) (y i64)) (br test h1 c1))\n", "    (block h1 () (jump j1 x))\n", "    (block c1 () (jump j1 y))\n", "    (block j1 ((a i64)) (br test h2 c2))\n", "    (block h2 () (= (xh i64) (l.add a x)) (jump j2 xh))\n", "    (block c2 () (= (yc i64) (l.sub a x)) (jump j2 yc))\n", "    (block j2 ((b i64)) (br test h3 c3))\n", "    (block h3 () (= (rh i64) (l.add a b)) (jump j3 rh))\n", "    (block c3 () (= (rc i64) (l.sub a b)) (jump j3 rc))\n", "    (block j3 ((r i64)) (= (s i64) (l.add a b)) (= (v i64) (l.add s r)) (ret v))))");
    let pr = xa_air_parse_str(src);
    let m = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let fn_ = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "f") });
    if al_truthy(&(fn_)) {
        if al_truthy(&(head(xa_air_verify_mod(m)))) {
            {
                let idx = xa_air_fn_blkidx(fn_);
                let fd = xa_air_opt_l_fuse_diamonds_core(xa_air_fn_blocks(fn_), idx, None, None);
                let p = xa_air_opt_prune_unreachable_core(head(fd), idx);
                let f = xa_air_opt_rebuild_fn(fn_, nth(0, p));
                let j = xa_air_fn_blkidx(f).get("j3");
                if al_truthy(&(tail(fd))) {
                    if (xa_air_fn_blocks(f).len() == 4) {
                        if (!j.is_none()) {
                            if (xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(f), j)) == vec![vec!["a", "i64", None], vec!["b", "i64", None], vec!["r", "i64", None]]) {
                                head(xa_air_verify_mod(xa_air_mk_mod("fd_chain", None, vec![f], None)))
                            } else {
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
}

/// Supply AIR-H cases for propagation, branch-local refinements, and join threading.
// local
fn xa_air_opt_st_h_flow_src() -> Val {
    concat("  (func h_facts ((a val) (b val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((a val) (b val))\n", "      (= (s val) (h.fx.add a b))\n", "      (= (s2 val) (h.check (kind fix) s))\n", "      (= (c0 b1) (h.is (kind fix) s2))\n", "      (br c0 ok dead))\n", "    (block ok ()\n", "      (= (p val) (h.cons s2 b))\n", "      (= (p2 val) (h.check (kind pair) p))\n", "      (= (np b1) (h.null? p2))\n", "      (br np dead ok2))\n", "    (block ok2 ()\n", "      (= (v val) (h.vec.new s2 b))\n", "      (= (v2 val) (h.check (kind vec) v))\n", "      (ret v2))\n", "    (block dead ()\n", "      (= (z val) (h.const (i 99)))\n", "      (ret z)))\n", "  (func h_refine_no_hoist ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 then_b else_b))\n", "    (block then_b ()\n", "      (= (xr val) (h.refine x (fact (kind pair))))\n", "      (= (xc val) (h.check (kind pair) xr))\n", "      (ret xc))\n", "    (block else_b ()\n", "      (= (xe val) (h.check (kind pair) x))\n", "      (ret xe)))\n", "  (func h_caret_names ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (^r b1) (h.null? x))\n", "      (= (r val) (h.cdr x))\n", "      (br ^r none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some () (ret r)))\n", "  (func h_jt_join ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n", "      (= (hd val) (h.car x))\n", "      (jump (join hd)))\n", "    (block notp ()\n", "      (= (nv val) (h.const nil))\n", "      (jump (join nv)))\n", "    (block join ((v val))\n", "      (= (z b1) (h.null? v))\n", "      (br z empty full))\n", "    (block empty ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block full () (ret v)))\n", "  (func h_jt_loop ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (z val) (h.const (i 0)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (empty val) (h.const nil))\n", "      (= (start b1) (h.eq z z))\n", "      (= (gate b1) (h.null? x))\n", "      (br gate skip (head start empty z)))\n", "    (block skip () (ret z))\n", "    (block head ((prev b1) (v val) (n val))\n", "      (= (next b1) (h.null? v))\n", "      (br prev body (done n)))\n", "    (block body ()\n", "      (= (m val) (h.add n one))\n", "      (jump (head next z m)))\n", "    (block done ((total val)) (ret total)))\n", "  (func h_cc_chain ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (r val) (h.cdr x))\n", "      (= (z b1) (h.null? r))\n", "      (br z none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some ()\n", "      (= (a val) (h.car x))\n", "      (ret a)))\n")
}

/// Supply AIR-H cases for value numbering, constant folding, and catch isolation.
// local
fn xa_air_opt_st_h_fold_src() -> Val {
    concat("  (func h_eq_facts ((x val) (y val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons y y))\n", "      (= (e b1) (h.eq x p))\n", "      (br e same diff))\n", "    (block same ()\n", "      (= (a val) (h.car x))\n", "      (ret a))\n", "    (block diff () (ret y)))\n", "  (func h_gvn_diamond ((x val) (f b1)) -> (val val)\n", "    (block entry ((x val) (f b1))\n", "      (= (a val) (h.car x))\n", "      (br f yes no))\n", "    (block yes () (jump join))\n", "    (block no () (jump join))\n", "    (block join ()\n", "      (= (b val) (h.car x))\n", "      (ret a b)))\n", "  (func h_gvn_false ((x val)) -> (b1)\n", "    (block entry ((x val))\n", "      (= (a b1) (h.is (kind pair) x))\n", "      (br a yes no))\n", "    (block yes () (ret a))\n", "    (block no ()\n", "      (= (b b1) (h.is (kind pair) x))\n", "      (ret b)))\n", "  (func h_cfold_wrap ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (hi val) (h.const (i 1152921504606846975)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (w val) (h.fx.add hi one))\n", "      (= (big val) (h.add hi one))\n", "      (= (c0 b1) (h.fx.lt w one))\n", "      (br c0 yes_b no_b))\n", "    (block yes_b ()\n", "      (= (s val) (h.fx.add w big))\n", "      (ret s))\n", "    (block no_b ()\n", "      (ret big)))\n", "  (func h_catch_keep () -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ()\n", "      (h.catch.enter (blk hnd))\n", "      (= (c b1) (h.eq nil nil))\n", "      (br c ok dead))\n", "    (block ok ()\n", "      (h.catch.exit)\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block dead ()\n", "      (h.catch.exit)\n", "      (= (d val) (h.const (i 8)))\n", "      (ret d))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (ret hv)))\n", "  (func catch_leak ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((x val))\n", "      (h.catch.enter (blk hnd))\n", "      (= (r val) (call may_throw))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (h.catch.exit)\n", "      (ret xf))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (= (x2 val) (h.check (kind fix) x))\n", "      (ret x2)))\n", "  (func vec_subkind ((s val)) -> (b1)\n", "    (attrs (effects trap))\n", "    (block entry ((s val))\n", "      (= (v val) (h.check (kind vec) s))\n", "      (= (is_rf b1) (h.is (kind raw-f64-struct) v))\n", "      (ret is_rf)))\n", "  (func h_eq_t_sym () -> (b1 b1)\n", "    (block entry ()\n", "      (= (ct val) (h.const t))\n", "      (= (cst val) (h.const (sym t)))\n", "      (= (e1 b1) (h.eq ct cst))\n", "      (= (cfoo_u val) (h.const (sym FOO)))\n", "      (= (cfoo_l val) (h.const (sym foo)))\n", "      (= (e2 b1) (h.eq cfoo_u cfoo_l))\n", "      (ret e1 e2)))\n")
}

/// Supply AIR-H caller and callee cases for inlining and runtime return facts.
// local
fn xa_air_opt_st_h_inline_src() -> Val {
    concat("  (func h_inl_leaf ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (c1 val) (h.const (i 1)))\n", "      (= (r val) (h.fx.add x c1))\n", "      (ret r)))\n", "  (func h_inl_ret_nil ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (ret nil)))\n", "  (func h_inl_noinline ((x val)) -> (val)\n", "    (attrs noinline)\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_cap_io ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_2blk ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y)))\n", "  (func h_inl_diamond ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (= (c b1) (h.null? x))\n", "      (br c tb fb))\n", "    (block tb ()\n", "      (= (t0 val) (h.const (i 10)))\n", "      (jump (join t0)))\n", "    (block fb ()\n", "      (= (f0 val) (h.const (i 20)))\n", "      (jump (join f0)))\n", "    (block join ((res val))\n", "      (ret res)))\n", "  (func h_inl_loop ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (hdr x)))\n", "    (block hdr ((v val))\n", "      (= (c b1) (h.null? v))\n", "      (br c done hdr_loop))\n", "    (block hdr_loop ()\n", "      (jump (hdr v)))\n", "    (block done ()\n", "      (ret x)))\n", "  (func h_inl_mv ((x val)) -> (val val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y x)))\n", "  (func h_inl_caller ((a val) (b val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (r1 val) (call (sym h_inl_leaf) a))\n", "      (= (r2 val) (call (sym h_inl_ret_nil) nil))\n", "      (= (r3 val) (call (sym h_inl_noinline) r1))\n", "      (= (r4 val) (call (sym h_inl_2blk) r2))\n", "      (= (r5 val) (call (sym h_inl_diamond) r4))\n", "      (= (r6 val) (h.cons r3 r5))\n", "      (ret r6 r1)))\n", "  (func h_inl_rej_multi ((x val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (a val) (call (sym h_inl_loop) x))\n", "      (= ((b val) (c val)) (call (sym h_inl_mv) a))\n", "      (ret b c)))\n", "  (func h_fxshr_add_fix ((x val)) -> (val val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (sh val) (h.fx.shr xf k1))\n", "      (= (c1 val) (h.const (i 10)))\n", "      (= (c5 val) (h.const (i 5)))\n", "      (= (s1 val) (h.add sh c1))\n", "      (= (s2 val) (h.sub c5 sh))\n", "      (= (c2 val) (h.check (kind fix) s1))\n", "      (= (c3 val) (h.check (kind fix) s2))\n", "      (ret c2 c3)))\n", "  (func h_inl_self ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_inl_self) n))\n", "      (ret r)))\n", "  (func h_inl_cap_ok ((a val)) -> (val)\n", "    (attrs (effects trap) (caps io))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym h_inl_cap_io) a))\n", "      (ret r)))\n", "  (func h_rt_facts ((a val) (b val)) -> (val val val val val)\n", "    (attrs (effects read write alloc move hp trap div sync))\n", "    (block entry ((a val) (b val))\n", "      (= (f val) (call.rt (sym rt_b_f64_add) a b))\n", "      (= (fc val) (h.check (kind f64) f))\n", "      (= (s val) (call.rt (sym rt_b_f64_to_str) fc))\n", "      (= (sc val) (h.check (kind string) s))\n", "      (= (n val) (call.rt (sym rt_b_string_length) sc))\n", "      (= (nc val) (h.check (kind fix) n))\n", "      (= (m val) (call.rt (sym rt_b_make_map)))\n", "      (= (mc val) (h.check (kind map) m))\n", "      (= (y val) (call.rt (sym rt_b_sym) sc))\n", "      (= (yc val) (h.check (kind symbol) y))\n", "      (ret fc sc nc mc yc)))\n", "  (func h_tc_cold ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c val) (h.const (i 9)))\n", "      (ret c)))\n", "  (func h_tc_fast ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c cold fast))\n", "    (block fast ()\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block cold ()\n", "      (tailcall (sym h_tc_cold) n)))\n", "  (func h_tc_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_fast) n))\n", "      (ret r)))\n", "  (func h_tc_self ((n val)) -> (val)\n", "    (attrs (effects div trap))\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c done rec))\n", "    (block rec ()\n", "      (tailcall (sym h_tc_self) n))\n", "    (block done ()\n", "      (ret n)))\n", "  (func h_tc_self_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_self) n))\n", "      (ret r)))")
}

/// Assemble the shared AIR-H fixture as one module for optimization and verification.
// local
fn xa_air_opt_st_h_src() -> Val {
    concat("(air-module opt_h_test\n", xa_air_opt_st_h_flow_src(), xa_air_opt_st_h_fold_src(), xa_air_opt_st_h_inline_src(), ")\n")
}

/// Supply AIR-L cases for allocation coalescing and integer strength reduction.
// local
fn xa_air_opt_st_l_strength_src() -> Val {
    concat("  (func l_sr_tag0 ((x i64) (fv val fix)) -> (val val i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (w0 i64) (l.val.bits fv))\n", "      (= (w1 i64) (l.mul x (i 8)))\n", "      (= (w2 i64) (l.add w0 w1))\n", "      (= (w3 i64) (l.add w2 (i 0)))\n", "      (= (fx0 val) (l.fix.word w3))\n", "      (= (rt1 i64) (l.val.bits fx0))\n", "      (= (rt2 val) (l.fix.word w0))\n", "      (= (dead i64) (l.add (i 10) (i 20)))\n", "      (= (cmp b1) (l.lt (i 3) (i 5)))\n", "      (br cmp pt deadb))\n", "    (block pt ()\n", "      (jump (done fx0 rt2 rt1)))\n", "    (block deadb ()\n", "      (= (z i64) (l.sdiv x (i 0)))\n", "      (ret fv fv x))\n", "    (block done ((r0 val) (r1 val) (r2 i64))\n", "      (ret r0 r1 r2)))\n", "  (func l_coalesce_ok ((a val) (b val) (c val)) -> (val)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ((a val) (b val) (c val))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) c)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_coalesce_barrier ((a val) (b val) (d i64) (d2 i64)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((a val) (b val) (d i64) (d2 i64))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (q i64) (l.sdiv d d2))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) b)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_valbits_const ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (c8 val) (h.const (i 8)))\n", "      (= (w8 i64) (l.val.bits c8))\n", "      (= (m i64) (l.mul x w8))\n", "      (= (c0 val) (h.const (i 0)))\n", "      (= (w0 i64) (l.val.bits c0))\n", "      (= (r i64) (l.add m w0))\n", "      (= (cn val) (h.const nil))\n", "      (= (wn i64) (l.val.bits cn))\n", "      (= (rn b1) (l.eq wn (i 7)))\n", "      (br rn then_b else_b))\n", "    (block then_b ()\n", "      (ret r))\n", "    (block else_b ()\n", "      (ret x)))\n", "  (func l_udivrem_sr ((x i64) (y i32)) -> (i64 i64 i64 i64 i64 i32)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (y i32))\n", "      (= (q8 i64) (l.udiv x (i 8)))\n", "      (= (r8 i64) (l.urem x (i 8)))\n", "      (= (q3 i64) (l.udiv x (i 3)))\n", "      (= (r7 i64) (l.urem x (i 7)))\n", "      (= (q0 i64) (l.udiv x (i 0)))\n", "      (= (q32 i32) (l.udiv y (i 3)))\n", "      (ret q8 r8 q3 r7 q0 q32)))\n")
}

/// Supply AIR-L cases for select/branch folding, tag extraction, and f64 forwarding.
// local
fn xa_air_opt_st_l_select_box_src() -> Val {
    concat("  (func l_cbr_select ((a f64) (b f64) (flag b1)) -> (i64)\n", "    (block entry ((a f64) (b f64) (flag b1))\n", "      (br flag fast slow))\n", "    (block fast ()\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block slow ()\n", "      (= (k b1) (l.fcmp (sym olt) a b))\n", "      (= (vt2 val) (h.const t))\n", "      (= (vn2 val) (h.const nil))\n", "      (= (sv val) (l.select k vt2 vn2))\n", "      (jump (join sv)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret (i 1)))\n", "    (block f_blk ()\n", "      (ret (i 0))))\n", "  (func l_cbr_keep_multi ((a f64) (b f64)) -> (val)\n", "    (block entry ((a f64) (b f64))\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret r0))\n", "    (block f_blk ()\n", "      (ret r0)))\n", "  (func l_tag_valbits_and7 () -> (i64)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ()\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (b i64) (l.val.bits v))\n", "      (= (tg i64) (l.and b (i 7)))\n", "      (= (c b1) (l.eq tg (i 5)))\n", "      (br c ok bad))\n", "    (block ok ()\n", "      (ret tg))\n", "    (block bad ()\n", "      (ret (i 0))))\n", "  (func l_f64_box_fwd ((x f64)) -> (f64)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (= (z f64) (l.fadd y x))\n", "      (ret z)))\n", "  (func l_f64_box_barrier ((x f64) (k i64)) -> (f64 val)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64) (k i64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (p2 ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type i64) p2 (i 8) k)\n", "      (= (v2 val) (l.tag p2 (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (ret y v2)))\n")
}

/// Supply AIR-L cases for arithmetic rewrites, guarded reuse, and load barriers.
// local
fn xa_air_opt_st_l_arith_gvn_src() -> Val {
    concat("  (func l_sar_shl_61 ((b8 i8) (u i64)) -> (i64 i64)\n", "    (block entry ((b8 i8) (u i64))\n", "      (= (z i64) (l.zext (type i64) b8))\n", "      (= (s1 i64) (l.shl z (i 3)))\n", "      (= (r1 i64) (l.sar s1 (i 3)))\n", "      (= (s2 i64) (l.shl u (i 3)))\n", "      (= (r2 i64) (l.sar s2 (i 3)))\n", "      (ret r1 r2)))\n", "  (func l_masked_shifts ((x i64) (n i64) (w i32)) -> (i64 i32 i64)\n", "    (block entry ((x i64) (n i64) (w i32))\n", "      (= (m i64) (l.and (i 63) n))\n", "      (jump (shift)))\n", "    (block shift ()\n", "      (= (a i64) (l.shr x m))\n", "      (= (b i32) (l.sar w m))\n", "      (ret a b m)))\n", "  (func l_sdivrem_sr ((x i64) (fv val fix)) -> (i64 i64 i64 i64 i64 i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (q2 i64) (l.sdiv x (i 2)))\n", "      (= (r4 i64) (l.srem x (i 4)))\n", "      (= (q3 i64) (l.sdiv x (i 3)))\n", "      (= (r7 i64) (l.srem x (i 7)))\n", "      (= (q1b i64) (l.sdiv x (i 1000000007)))\n", "      (= (wb i64) (l.val.bits fv))\n", "      (= (tg0 i64) (l.and wb (i 7)))\n", "      (ret q2 r4 q3 r7 q1b tg0)))\n", "  (func l_add_sub_reassoc ((x i64)) -> (i64 i64 i64 i64)\n", "    (block entry ((x i64))\n", "      (= (a1 i64) (l.add x (i 8)))\n", "      (= (a2 i64) (l.add a1 (i 16)))\n", "      (= (b1 i64) (l.add x (i 10)))\n", "      (= (b2 i64) (l.sub b1 (i 10)))\n", "      (= (c1 i64) (l.add x (i 5)))\n", "      (= (c2 i64) (l.sub c1 (i 12)))\n", "      (= (d1 i64) (l.add x (i 2000000000)))\n", "      (= (d2 i64) (l.add d1 (i 2000000000)))\n", "      (ret a2 b2 c2 d2)))\n", "  (func l_gvn_guard ((x i64) (n i64)) -> (i64)\n", "    (block entry ((x i64) (n i64))\n", "      (= (a b1) (l.ult x n))\n", "      (br a yes no))\n", "    (block yes ()\n", "      (= (yt b1) (l.ult x n))\n", "      (br yt (out (i 1)) wrong))\n", "    (block no ()\n", "      (= (nt b1) (l.ult x n))\n", "      (br nt wrong (out (i 2))))\n", "    (block wrong () (ret (i 3)))\n", "    (block out ((v i64)) (ret v)))\n", "  (func l_gvn_valload ((v val)) -> (i64 i64)\n", "    (block entry ((v val))\n", "      (= (a i64) (l.load (type i64) v (i -5)))\n", "      (= (b i64) (l.load (type i64) v (i -5)))\n", "      (ret a b)))\n", "  (func l_jt_noparam ((x i64) (z i64)) -> (i64)\n", "    (block entry ((x i64) (z i64))\n", "      (= (c b1) (l.eq x (i 7)))\n", "      (br c pa j))\n", "    (block pa ()\n", "      (= (y i64) (l.add x (i 1)))\n", "      (= (e b1) (l.eq z (i 9)))\n", "      (br e out j))\n", "    (block out () (ret y))\n", "    (block j ()\n", "      (= (d b1) (l.eq x (i 7)))\n", "      (br d yes no))\n", "    (block yes () (ret (i 1)))\n", "    (block no () (ret (i 2))))\n", "  (func l_gvn_store ((p ptr)) -> (i64 i64)\n", "    (block entry ((p ptr))\n", "      (= (a i64) (l.load (type i64) p (i 0)))\n", "      (l.store (type i64) p (i 0) (i 42))\n", "      (= (b i64) (l.load (type i64) p (i 0)))\n", "      (ret a b)))\n", "  (func l_gvn_safepoint ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (a i64) (l.val.bits v))\n", "      (br flag call_arm join))\n", "    (block call_arm ()\n", "      (= (w val) (call.rt (sym rt_b_cons) v v))\n", "      (jump join))\n", "    (block join ()\n", "      (= (b i64) (l.val.bits v))\n", "      (ret a b)))\n", "  (func l_gvn_immutable ((v val (immutable))) -> (i64 i64)\n", "    (block entry ((v val (immutable)))\n", "      (= (a i64) (l.load.imm (type i64) v (i 0)))\n", "      (= (b i64) (l.load.imm (type i64) v (i 0)))\n", "      (ret a b)))\n")
}

/// Supply AIR-L cases for CFG cleanup and metadata preservation across block rewrites.
// local
fn xa_air_opt_st_l_cfg_src() -> Val {
    concat("  (func l_zext_cmp ((f b1)) -> (b1)\n", "    (block entry ((f b1))\n", "      (= (w i64) (l.zext (type i64) f))\n", "      (= (p b1) (l.eq (i 1) w))\n", "      (ret p)))\n", "  (func l_tag_cse_spred ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (b0 i64) (l.val.bits v))\n", "      (= (t0 i64) (l.and b0 (i 7)))\n", "      (br flag single_p other_p))\n", "    (block single_p ()\n", "      (= (b1 i64) (l.val.bits v))\n", "      (= (t1 i64) (l.and b1 (i 7)))\n", "      (jump (join t1)))\n", "    (block other_p ()\n", "      (jump (join t0)))\n", "    (block join ((jv i64))\n", "      (= (b2 i64) (l.val.bits v))\n", "      (ret jv b2)))\n", "  (func l_inv_bparam ((x val) (n i64)) -> (val i64)\n", "    (block entry ((x val) (n i64))\n", "      (jump (hdr x n)))\n", "    (block hdr ((px val) (pn i64)) (attrs loop-header)\n", "      (= (c b1) (l.gt pn (i 0)))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (n1 i64) (l.sub pn (i 1)))\n", "      (jump (hdr px n1)))\n", "    (block done ()\n", "      (ret px pn)))\n", "  (func l_merge_chain ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a i64) (l.add x (i 1)))\n", "      (jump (b1 a)))\n", "    (block b1 ((p1 i64))\n", "      (= (b i64) (l.add p1 (i 2)))\n", "      (jump (b2 b)))\n", "    (block b2 ((p2 i64))\n", "      (ret p2)))\n", "  (func l_merge_cold_split ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (br f hot_b cold_pre))\n", "    (block hot_b ()\n", "      (jump cold_dst))\n", "    (block cold_pre ()\n", "      (ret x))\n", "    (block cold_dst () (attrs cold)\n", "      (ret (i 0))))\n", "  (func l_sc_imm_keep ((x val (immutable)) (v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((x val (immutable)) (v val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_const_keep ((v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((v val))\n", "      (= (c val) (h.const (i 0)))\n", "      (jump (b1 c)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_hrefine_keep ((x val)) -> (val i64)\n", "    (attrs (effects) (caps))\n", "    (block entry ((x val))\n", "      (= (k i64) (l.val.bits x))\n", "      (jump b1))\n", "    (block b1 ()\n", "      (= (rx val) (h.refine x (fact fix)))\n", "      (ret rx k)))\n", "  (func l_sc_hcase_keep ((x val) (a i64) (b i64)) -> (i64)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((x val) (a i64) (b i64))\n", "      (h.case x (((i 1) (t1 b))) (default (t1 b)))\n", "      (jump (t1 a)))\n", "    (block t1 ((p i64))\n", "      (ret p)))\n", "  (func l_sc_lenof_rename ((x val) (base ptr)) -> (i64)\n", "    (attrs (effects read) (caps))\n", "    (block entry ((x val) (base ptr))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (= (n i64) (l.load (type i64) base (i 0)) (facts (len-of p)))\n", "      (ret n)))\n", "  (func l_sc_atomic_tag ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (tag 1)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))\n", "  (func l_sc_atomic_kind ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (kind pair)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))")
}

/// Assemble the shared AIR-L fixture as one module for optimization and verification.
// local
fn xa_air_opt_st_l_src() -> Val {
    concat("(air-module opt_l_test\n", xa_air_opt_st_l_strength_src(), xa_air_opt_st_l_select_box_src(), xa_air_opt_st_l_arith_gvn_src(), xa_air_opt_st_l_cfg_src(), ")\n")
}

/// Optimize the capability-rejected caller for the inlining check, or return nil on error.
// local
fn xa_air_opt_st_cap_rej_fn() -> Val {
    let cap_src = concat("(air-module cap_rej_test\n", "  (func cap_callee ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func cap_caller ((a val)) -> (val)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym cap_callee) a))\n", "      (ret r))))\n");
    let cap_p = xa_air_parse_str(cap_src);
    let cap_o = (if al_truthy(&(xa_air_err_p(cap_p))) { cap_p } else { xa_air_opt_h_mod(tail(cap_p)) });
    let fn_cap_rej = if al_truthy(&(xa_air_err_p(cap_o))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(cap_o), "cap_caller")
    };
    fn_cap_rej
}

/// Capture the verifier result and optimized caller for the unprivileged effect check.
// local
fn xa_air_opt_st_unpriv_eff_results() -> Val {
    let eff_src = concat("(air-module unpriv_eff_test\n", "  (func f ((a val) (b val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (p val) (call.rt (sym rt_b_cons) a b) (eff read))\n", "      (ret p))))\n");
    let eff_p = xa_air_parse_str(eff_src);
    let eff_o = (if al_truthy(&(xa_air_err_p(eff_p))) { eff_p } else { xa_air_opt_l_mod(tail(eff_p)) });
    let eff_v = if al_truthy(&(xa_air_err_p(eff_o))) {
        vec![None, None]
    } else {
        xa_air_verify_mod(tail(eff_o))
    };
    let fn_eff_unpriv = (if al_truthy(&(xa_air_err_p(eff_o))) { None } else { xa_air_opt_st_find_fn(tail(eff_o), "f") });
    cons(eff_v, fn_eff_unpriv)
}

/// Check optimizer primitives and AIR-H facts, folding, and catch isolation in suite order.
// local
fn xa_air_opt_st_h_checks(hver: Val, fn_hf: Val, fx_inst: Val, cons_inst: Val, vec_inst: Val, fn_hn: Val, fn_hc: Val, fn_hk: Val, fn_cl: Val, cl_hnd_chk_kept: Val, fn_vs: Val, refined_flist: Val, fn_eq: Val, eq_insts: Val) -> Val {
    vec![
        xa_air_opt_st_check(xa_air_opt_st_dce_vector_p(), "dce-vector-reuse"),
        xa_air_opt_st_check(xa_air_opt_st_op_shortcuts_p(), "op-shortcuts-match-metadata"),
        xa_air_opt_st_check(xa_air_opt_st_gvn_precomputed_complement_p(), "h-gvn-precomputed-complement"),
        xa_air_opt_st_check(xa_air_opt_st_fd_chain_p(), "l-fuse-diamond-chain"),
        xa_air_opt_st_check((!head(hver).is_none()), "h-verify"),
        xa_air_opt_st_check(((!fn_hf.is_none()) && (xa_air_opt_st_count_op(fn_hf, "h.check") == 0)), "h-check-elided"),
        xa_air_opt_st_check(((!fn_hf.is_none()) && (xa_air_fn_blocks(fn_hf).len() == 3)), "h-dead-blk-pruned"),
        xa_air_opt_st_check(if (!fx_inst.is_none()) {
            xa_air_v_has_fact_p(xa_air_inst_facts(fx_inst), "fix")
        } else {
            None
        }, "h-fact-fix"),
        xa_air_opt_st_check(if (!cons_inst.is_none()) {
            xa_air_opt_list_has_eq_p(xa_air_inst_facts(cons_inst), vec!["kind", "pair"])
        } else {
            None
        }, "h-fact-pair"),
        xa_air_opt_st_check(if (!vec_inst.is_none()) {
            xa_air_opt_list_has_eq_p(xa_air_inst_facts(vec_inst), vec!["kind", "vec"])
        } else {
            None
        }, "h-fact-vec"),
        xa_air_opt_st_check(((!fn_hn.is_none()) && (xa_air_opt_st_count_op(fn_hn, "h.check") == 1)), "h-no-hoist-refine"),
        xa_air_opt_st_check(if (!fn_hc.is_none()) {
            xa_air_opt_st_has_const_i_p(fn_hc, -1152921504606846976)
        } else {
            None
        }, "h-fx-wrap-fold"),
        xa_air_opt_st_check(((!fn_hc.is_none()) && (xa_air_opt_st_count_op(fn_hc, "h.add") == 1)), "h-bigint-kept"),
        xa_air_opt_st_check(((!fn_hc.is_none()) && (xa_air_fn_blocks(fn_hc).len() == 2)), "h-br-folded"),
        xa_air_opt_st_check(((!fn_hk.is_none()) && (xa_air_fn_blocks(fn_hk).len() == 3)), "h-catch-kept"),
        xa_air_opt_st_check(if (!fn_cl.is_none()) {
            if al_truthy(&(cl_hnd_chk_kept)) {
                (xa_air_opt_st_count_op(fn_cl, "h.check") == 2)
            } else {
                None
            }
        } else {
            None
        }, "h-catch-no-leak"),
        xa_air_opt_st_check(if (!fn_vs.is_none()) {
            if (xa_air_opt_st_count_op(fn_vs, "h.is") == 1) {
                if (xa_air_opt_h_facts_disjoint_p(vec![vec!["kind", "vec"]], "raw-f64-struct")).is_none() {
                    if al_truthy(&(xa_air_opt_h_facts_satisfy_p(vec![vec!["kind", "raw-f64-struct"]], "vec"))) {
                        if al_truthy(&(xa_air_opt_h_facts_satisfy_p(refined_flist, "raw-f64-struct"))) {
                            xa_air_opt_h_facts_disjoint_p(refined_flist, "raw-i64-struct")
                        } else {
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
        }, "h-vec-subkind-sym"),
        xa_air_opt_st_check(if (!fn_eq.is_none()) {
            if (!eq_insts.is_none()) {
                if (xa_air_opt_st_count_op(fn_eq, "h.eq") == 2) {
                    xa_air_opt_st_all_heq_true_p(eq_insts, 0, eq_insts.len())
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }, "h-eq-t-sym-fold")
    ]
}

/// Check AIR-L strength reduction, allocation batching, and select rewrites in suite order.
// local
fn xa_air_opt_st_l_strength_checks(lver: Val, fn_ls: Val, fn_lc: Val, fn_lb: Val, fn_lvc: Val, shl_lvc: Val, fn_lms: Val, fn_sum2: Val, fn_lud: Val, fn_cbr: Val, fn_cbk: Val) -> Val {
    vec![
        xa_air_opt_st_check((!head(lver).is_none()), "l-verify"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_opt_st_count_op(fn_ls, "l.mul") == 0)), "l-sr-mul-to-shl"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_opt_st_count_op(fn_ls, "l.shl") == 1)), "l-sr-shl-emitted"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_opt_st_count_attr(fn_ls, "l.fix.word", "tag0", true) == 1)), "l-tag0-fixword"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_opt_st_count_op(fn_ls, "l.val.bits") == 1)), "l-roundtrip-valbits"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_opt_st_count_op(fn_ls, "l.fix.word") == 1)), "l-roundtrip-fixword"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && (xa_air_fn_blocks(fn_ls).len() == 1)), "l-jump-thread-prune"),
        xa_air_opt_st_check(((!fn_ls.is_none()) && ((xa_air_fn_effects(fn_ls) & 32) == 0)), "l-fix-effects"),
        xa_air_opt_st_check((
            (!fn_lc.is_none()) &&
            (xa_air_opt_st_count_attr(fn_lc, "l.alloc", "alloc-batch-total", 48) == 1)
        ), "l-coalesce-leader"),
        xa_air_opt_st_check((
            (!fn_lc.is_none()) &&
            (xa_air_opt_st_count_attr(fn_lc, "l.alloc", "alloc-batch-member", true) == 1)
        ), "l-coalesce-member"),
        xa_air_opt_st_check((
            (!fn_lb.is_none()) &&
            (xa_air_opt_st_count_attr(fn_lb, "l.alloc", "alloc-batch-member", true) == 0)
        ), "l-coalesce-barrier"),
        xa_air_opt_st_check((
            (!fn_lvc.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_lvc, "l.val.bits") == 0) &&
                (
                    (xa_air_opt_st_count_op(fn_lvc, "l.mul") == 0) &&
                    (xa_air_opt_st_count_op(fn_lvc, "l.add") == 0)
                )
            )
        ), "l-valbits-const-fold"),
        xa_air_opt_st_check(((!shl_lvc.is_none()) && (nth(1, xa_air_inst_args(shl_lvc)) == vec![sym("imm-i"), 6])), "l-valbits-const-shl6"),
        xa_air_opt_st_check((
            (!fn_lms.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_lms, "l.and") == 1) &&
                (
                    (nth(1, xa_air_inst_args(xa_air_opt_st_find_inst(fn_lms, "l.shr"))) == vec![sym("var"), "n"]) &&
                    (nth(1, xa_air_inst_args(xa_air_opt_st_find_inst(fn_lms, "l.sar"))) == vec![sym("var"), "n"])
                )
            )
        ), "l-bypass-mod64-shift-count-only"),
        xa_air_opt_st_check(((!fn_lvc.is_none()) && (xa_air_fn_blocks(fn_lvc).len() == 1)), "l-valbits-nil-prune"),
        xa_air_opt_st_check((
            (!fn_sum2.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_sum2, "l.val.bits") == 1) &&
                (xa_air_opt_st_count_op(fn_sum2, "l.add.ovf") == 0)
            )
        ), "e2e-sum2-const-valbits"),
        xa_air_opt_st_check((
            (!fn_lud.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_lud, "l.udiv") == 2) &&
                (
                    (xa_air_opt_st_count_op(fn_lud, "l.urem") == 0) &&
                    (
                        (xa_air_opt_st_count_op(fn_lud, "l.umulh") == 2) &&
                        (xa_air_opt_st_count_op(fn_lud, "l.and") == 1)
                    )
                )
            )
        ), "l-udivrem-sr"),
        xa_air_opt_st_check((
            (!fn_cbr.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_cbr, "l.select") == 0) &&
                (xa_air_opt_st_count_op(fn_cbr, "l.val.bits") == 0)
            )
        ), "l-cbr-select-elim"),
        xa_air_opt_st_check(((!fn_cbk.is_none()) && (xa_air_opt_st_count_op(fn_cbk, "l.select") == 1)), "l-cbr-keep-multi-use")
    ]
}

/// Check which AIR-H calls inline and which checks survive propagation in suite order.
// local
fn xa_air_opt_st_h_inline_checks(fn_inlc: Val, fn_inlrj: Val, fn_fxshr: Val, fn_inls: Val, fn_inlio: Val, fn_cap_rej: Val, fn_rtf: Val, fn_tcc: Val, fn_tcs: Val) -> Val {
    vec![
        xa_air_opt_st_check(xa_air_opt_st_call_specialization_p(), "h-known-call-specialization"),
        xa_air_opt_st_check(((!fn_tcc.is_none()) && (xa_air_opt_st_count_callee(fn_tcc, "h_tc_fast") == 0)), "h-inline-cold-tailcall-helper"),
        xa_air_opt_st_check(((!fn_tcs.is_none()) && (xa_air_opt_st_count_callee(fn_tcs, "h_tc_self") >= 1)), "h-inline-no-self-tailcall"),
        xa_air_opt_st_check((
            (!fn_inlc.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_inlc, "call") == 1) &&
                ((xa_air_fn_blocks(fn_inlc).len() >= 5) && (xa_air_opt_st_count_op(fn_inlc, "h.fx.add") == 1))
            )
        ), "h-inline-leaf-multiblk"),
        xa_air_opt_st_check(if al_truthy(&(fn_inlrj)) {
            (
                (xa_air_opt_st_count_op(fn_inlrj, "call") == 1) &&
                (xa_air_v_op_arg1(head(xa_air_inst_args(xa_air_opt_st_find_inst(fn_inlrj, "call")))) == "h_inl_loop")
            )
        } else {
            None
        }, "h-inline-reject-loop-accept-mv"),
        xa_air_opt_st_check(((!fn_fxshr.is_none()) && (xa_air_opt_st_count_op(fn_fxshr, "h.check") == 1)), "h-fxshr-add-fix"),
        xa_air_opt_st_check(((!fn_inls.is_none()) && (xa_air_opt_st_count_op(fn_inls, "call") == 1)), "h-inline-no-self"),
        xa_air_opt_st_check(((!fn_inlio.is_none()) && (xa_air_opt_st_count_op(fn_inlio, "call") == 0)), "h-inline-caps-ok"),
        xa_air_opt_st_check(((!fn_cap_rej.is_none()) && (xa_air_opt_st_count_op(fn_cap_rej, "call") == 1)), "h-inline-caps-reject"),
        xa_air_opt_st_check(((!fn_rtf.is_none()) && (xa_air_opt_st_count_op(fn_rtf, "h.check") == 0)), "h-rt-proven-facts")
    ]
}

/// Check AIR-L numeric and tagged-value rewrites in suite order.
// local
fn xa_air_opt_st_l_numeric_checks(fn_ltg: Val, fn_lff: Val, fn_lfb: Val, fn_lss: Val, fn_lsd: Val, fn_las: Val, fn_ltc: Val) -> Val {
    vec![
        xa_air_opt_st_check((
            (!fn_ltg.is_none()) &&
            ((xa_air_opt_st_count_op(fn_ltg, "l.and") == 0) && (xa_air_fn_blocks(fn_ltg).len() == 1))
        ), "l-tag-valbits-and7"),
        xa_air_opt_st_check(((!fn_lff.is_none()) && (xa_air_opt_st_count_op(fn_lff, "l.load") == 0)), "l-f64-box-fwd"),
        xa_air_opt_st_check(((!fn_lfb.is_none()) && (xa_air_opt_st_count_op(fn_lfb, "l.load") == 1)), "l-f64-box-barrier"),
        xa_air_opt_st_check((
            (!fn_lss.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_lss, "l.sar") == 1) &&
                (xa_air_opt_st_count_op(fn_lss, "l.shl") == 1)
            )
        ), "l-sar-shl-61"),
        xa_air_opt_st_check((
            (!fn_lsd.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_lsd, "l.sdiv") == 0) &&
                (
                    (xa_air_opt_st_count_op(fn_lsd, "l.srem") == 0) &&
                    (
                        (xa_air_opt_st_count_op(fn_lsd, "l.mulh") == 3) &&
                        (xa_air_opt_st_count_op(fn_lsd, "l.and") == 0)
                    )
                )
            )
        ), "l-sdivrem-sr-tag0"),
        xa_air_opt_st_check((
            (!fn_las.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_las, "l.add") == 3) &&
                (xa_air_opt_st_count_op(fn_las, "l.sub") == 1)
            )
        ), "l-add-sub-reassoc"),
        xa_air_opt_st_check((
            (!fn_ltc.is_none()) &&
            (
                (xa_air_opt_st_count_op(fn_ltc, "l.val.bits") == 1) &&
                (xa_air_opt_st_count_op(fn_ltc, "l.and") == 1)
            )
        ), "l-tag-cse-at-join")
    ]
}

/// Check value numbering, edge facts, and jump threading across both IR levels in suite order.
// local
fn xa_air_opt_st_edge_checks(fn_gvh: Val, fn_gvf: Val, fn_gvg: Val, fn_gvs: Val, fn_gva: Val, fn_gvi: Val, fn_jtj: Val, fn_jtloop: Val, fn_ccc: Val, fn_eqf: Val, fn_gvv: Val, fn_jtl: Val, fn_crt: Val) -> Val {
    vec![
        xa_air_opt_st_check((if al_truthy(&(fn_gvh)) { (xa_air_opt_st_count_op(fn_gvh, "h.car") == 1) } else { None }), "h-gvn-diamond"),
        xa_air_opt_st_check(if al_truthy(&(fn_gvf)) {
            ((xa_air_opt_st_count_op(fn_gvf, "h.is") == 1) && (xa_air_opt_st_count_op(fn_gvf, "h.eq") == 1))
        } else {
            None
        }, "h-gvn-false-edge"),
        xa_air_opt_st_check(if al_truthy(&(fn_gvg)) {
            (
                (xa_air_opt_st_count_op(fn_gvg, "l.ult") == 1) &&
                xa_air_fn_blkidx(fn_gvg).get("wrong").is_none()
            )
        } else {
            None
        }, "l-gvn-both-bounds-edges"),
        xa_air_opt_st_check((if al_truthy(&(fn_gvs)) { (xa_air_opt_st_count_op(fn_gvs, "l.load") == 2) } else { None }), "l-gvn-mutable-load"),
        xa_air_opt_st_check((if al_truthy(&(fn_gva)) { (xa_air_opt_st_count_op(fn_gva, "l.val.bits") == 2) } else { None }), "l-gvn-safepoint-arm"),
        xa_air_opt_st_check((if al_truthy(&(fn_gvi)) { (xa_air_opt_st_count_op(fn_gvi, "l.load.imm") == 1) } else { None }), "l-gvn-immutable-load"),
        xa_air_opt_st_check(if al_truthy(&(xa_air_opt_st_false_edge_bypassed_p(fn_jtj, "entry", "notp", "empty"))) {
            (xa_air_opt_st_count_op(fn_jtj, "h.null?") == 1)
        } else {
            None
        }, "h-jt-decided-nil-edge"),
        xa_air_opt_st_check(if al_truthy(&(fn_jtloop)) {
            (xa_air_opt_st_jump_target(fn_jtloop, "body") == "head")
        } else {
            None
        }, "h-jt-unannotated-loop"),
        xa_air_opt_st_check(if al_truthy(&(fn_ccc)) {
            (xa_air_opt_st_count_attr(fn_ccc, "h.car", "k0", "pair") == 1)
        } else {
            None
        }, "h-cdr-non-nil-pair-src"),
        xa_air_opt_st_check(if al_truthy(&(fn_eqf)) {
            (xa_air_opt_st_count_attr(fn_eqf, "h.car", "k0", "pair") == 1)
        } else {
            None
        }, "h-eq-edge-shares-facts"),
        xa_air_opt_st_check((if al_truthy(&(fn_gvv)) { (xa_air_opt_st_count_op(fn_gvv, "l.load") == 1) } else { None }), "l-gvn-val-base-load"),
        xa_air_opt_st_check(if al_truthy(&(fn_jtl)) {
            (xa_air_fn_blkidx(fn_jtl).get("j").is_none() && (xa_air_opt_st_count_op(fn_jtl, "l.eq") == 2))
        } else {
            None
        }, "l-jt-paramless-join"),
        xa_air_opt_st_check((if al_truthy(&(fn_crt)) { (xa_air_opt_st_count_op(fn_crt, "h.cdr") == 1) } else { None }), "h-caret-ssa-names"),
        xa_air_opt_st_check(xa_air_opt_st_jt_bigint_p(), "jt-bigint-words"),
        xa_air_opt_st_check(xa_air_opt_st_jt_fix_word_p(), "jt-fix-word-masks"),
        xa_air_opt_st_check(xa_air_opt_st_jt_narrow_p(), "jt-narrow-int-no-fold"),
        xa_air_opt_st_check(xa_air_opt_st_jt_wide_join_p(), "jt-wide-join-region-walk"),
        xa_air_opt_st_check(xa_air_opt_st_jt_merge_use_p(), "jt-merge-use-not-threaded"),
        xa_air_opt_st_check(xa_air_opt_st_refold_e2e_p(), "h-refold-single-pred-kind"),
        xa_air_opt_st_check(xa_air_opt_st_jt_entry_other_p(), "jt-entry-other-not-threaded"),
        xa_air_opt_st_check(xa_air_opt_st_refold_cascade_p(), "h-refold-cascade-fixpoint"),
        xa_air_opt_st_check(xa_air_opt_st_refold_repeat_p(), "h-refold-repeat-after-cfold"),
        xa_air_opt_st_check(xa_air_opt_st_facts_dead_edge_p(), "h-facts-dead-edge-joins")
    ]
}

/// Check AIR-L block simplification and the diamond fusion safety gates in suite order.
// local
fn xa_air_opt_st_cfg_checks(fn_zb: Val, fn_invp: Val, fn_mch: Val, fn_mcs: Val, lenof_ld: Val) -> Val {
    vec![
        xa_air_opt_st_check(if al_truthy(&(fn_zb)) {
            ((xa_air_opt_st_count_op(fn_zb, "l.zext") == 0) && (xa_air_opt_st_count_op(fn_zb, "l.eq") == 0))
        } else {
            None
        }, "l-zext-b1-cmp"),
        xa_air_opt_st_check(if al_truthy(&(fn_invp)) {
            (xa_list_len(xa_air_blk_params(xa_air_fn_blocks(fn_invp)[1])) == 1)
        } else {
            None
        }, "l-inv-bparam-elim"),
        xa_air_opt_st_check((if al_truthy(&(fn_mch)) { (xa_air_fn_blocks(fn_mch).len() == 1) } else { None }), "l-merge-chain-1blk"),
        xa_air_opt_st_check(if al_truthy(&(fn_mcs)) {
            (!xa_air_fn_blkidx(fn_mcs).get("cold_dst").is_none())
        } else {
            None
        }, "l-merge-cold-kept"),
        xa_air_opt_st_check(if al_truthy(&(lenof_ld)) {
            xa_air_opt_list_has_eq_p(xa_air_inst_facts(lenof_ld), vec!["len-of", "x"])
        } else {
            None
        }, "l-sc-lenof-renamed"),
        xa_air_opt_st_check(xa_air_opt_st_long_chain_p(), "l-sc-chain68"),
        xa_air_opt_st_check(xa_air_opt_st_w8_opt_p(), "w8-h-jt-pre-nan-l-fuse-dia"),
        xa_air_opt_st_check(xa_air_opt_st_w8_fd_gates_p(), "w8-l-fuse-dia-safety-gates")
    ]
}

/// Check end-to-end verification and optimizer boundary cases in suite order.
// local
fn xa_air_opt_st_e2e_checks(e2e_hv: Val, e2e_lv: Val, eff_results: Val) -> Val {
    let eff_v = head(eff_results);
    let fn_eff_unpriv = tail(eff_results);
    vec![
        xa_air_opt_st_check((!head(e2e_hv).is_none()), "e2e-h-verify"),
        xa_air_opt_st_check((!head(e2e_lv).is_none()), "e2e-l-verify"),
        xa_air_opt_st_check((
            (!head(eff_v).is_none()) &&
            ((!fn_eff_unpriv.is_none()) && (xa_air_fn_effects(fn_eff_unpriv) == 127))
        ), "l-unpriv-callrt-no-eff-forge"),
        xa_air_opt_st_check({
            let er = xa_air_opt_blks_rpo_opt(vec![], None, None);
            (head(er).is_none() && (xa_air_opt_rn_count(tail(er)) == 0))
        }, "rpo-empty-blocks"),
        xa_air_opt_st_check(xa_air_opt_st_hcase_kept_p(), "h-l-hcase-targets-kept")
    ]
}

/// Check that known runtime returns lose their guards without misclassifying byte strings or wide integers.
// local
fn xa_air_opt_st_ffi_facts_p() -> Val {
    let p = xa_air_parse_str(concat("(air-module ffi_facts (func f ((p val) (q val) (n val)) -> (val val val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((p val) (q val) (n val)) ", "(= (a val) (call.rt (sym rt_b_bytes_find_json_special) p q n)) (= (aa val) (h.check (kind fix) a)) ", "(= (b val) (call.rt (sym rt_ffi_read_u8) p q)) (= (bb val) (h.check (kind fix) b)) ", "(= (c val) (call.rt (sym rt_ffi_memcpy) p q n)) (= (cc val) (h.check (kind fix) c)) ", "(= (d val) (call.rt (sym rt_b_bytes_byte) n)) (= (dd val) (h.check (kind string) d)) ", "(ret aa bb cc dd))))"));
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_h_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        (
            (xa_air_opt_st_count_op(fn_, "h.check") == 0) &&
            (
                (xa_air_opt_h_rt_proven_fact("rt_b_bytes_byte") == vec!["kind", "string"]) &&
                (
                    xa_air_opt_h_rt_proven_fact("rt_ffi_read_i64").is_none() &&
                    (
                        xa_air_opt_h_rt_proven_fact("rt_ffi_ptr_add").is_none() &&
                        (
                            xa_air_opt_h_rt_proven_fact("rt_ffi_read_cstr").is_none() &&
                            (
                                xa_air_opt_h_rt_proven_fact("rt_b_bytes_i64_at").is_none() &&
                                xa_air_opt_h_rt_proven_fact("rt_b_bytes_u64_at").is_none()
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Test tag-mask and comparison elimination through bitwise operations and dynamic left shifts.
// local
fn xa_air_opt_st_ffi_tag0_p() -> Val {
    let p = xa_air_parse_str(concat("(air-module tag0_bits (func f ((x i64) (y i64)) -> (i64) (block entry ((x i64) (y i64)) ", "(= (a i64) (l.shl x (i 3))) (= (b i64) (l.shl y (i 4))) ", "(= (c i64) (l.or a b)) (= (d i64) (l.xor c b)) ", "(= (e i64) (l.and d y)) (= (f0 i64) (l.mul e x)) (= (g i64) (l.shl f0 y)) ", "(= (mask i64) (l.and g (i 7))) (= (ok b1) (l.eq mask (i 0))) ", "(br ok good bad)) (block good () (ret g)) (block bad () (ret y))))"));
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        ((xa_air_opt_st_count_op(fn_, "l.and") == 1) && (xa_air_opt_st_count_op(fn_, "l.eq") == 0))
    } else {
        None
    }
}

/// Run the same guard diamond with or without an intervening effect on one arm.
// local
fn xa_air_opt_st_ffi_sandbox_p(cmp: Val, arm: Val, loads: Val) -> Val {
    let p = xa_air_parse_str(concat("(air-module sb_guard ", (if al_truthy(&(string_eq_at(arm, 0, "(l.tc.store"))) { "(attrs privileged) " } else { "" }), "(func f ((x i64) (flag b1) (ptr0 ptr)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((x i64) (flag b1) (ptr0 ptr)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) (= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (p b1) (", cmp, " x (i 0))) (br p split cold)) ", "(block split () (br flag dirty clean)) (block dirty () ", arm, " (jump join)) ", "(block clean () (jump join)) (block join () ", "(= (p2 b1) (", cmp, " x (i 0))) (br p2 check cold)) ", "(block check () (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s2 b1) (l.eq sb2 (i 2))) (br s2 cold done)) ", "(block cold () (ret (i 0))) (block done () (ret (i 1)))))"));
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.tc.load") == loads) {
            if (xa_air_opt_st_count_op(fn_, "l.eq") == loads) {
                if ((loads == 2) || (xa_air_opt_st_count_op(fn_, cmp) == 1)) {
                    head(xa_air_verify_mod_opts(tail(r), true))
                } else {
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

/// A catch handler and a loop header reached after a call both need a fresh sandbox read.
// local
fn xa_air_opt_st_ffi_sandbox_abnormal_p() -> Val {
    let p = xa_air_parse_str(concat("(air-module sb_paths ", "(func catches () -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry () (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(h.catch.enter (blk handler0)) (call.rt (sym rt_sandbox_tick)) (h.catch.exit) (ret s)) ", "(block handler0 ((err val)) (attrs handler) ", "(= (s2 i64) (l.tc.load (type i64) (sym sandbox))) (ret s2))) ", "(func loops ((again b1)) -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry ((again b1)) (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (c b1) (l.eq s (i 2))) (br c cold loop)) ", "(block loop () (= (s2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (d b1) (l.eq s2 (i 2))) (br d cold go)) ", "(block go () (br again back done)) (block back () (call.rt (sym rt_sandbox_tick)) (jump loop)) ", "(block cold () (ret (i 2))) (block done () (ret (i 0)))))"));
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let h = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "catches") });
    let l = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "loops") });
    if al_truthy(&(h)) {
        if al_truthy(&(l)) {
            ((xa_air_opt_st_count_op(h, "l.tc.load") == 2) && (xa_air_opt_st_count_op(l, "l.tc.load") == 2))
        } else {
            None
        }
    } else {
        None
    }
}

/// Only the canonical one-slot access can share the sandbox key, never an explicit base or another slot/type.
// local
fn xa_air_opt_st_ffi_sandbox_key_p() -> Val {
    if al_truthy(&(xa_air_opt_gvn_sandbox_key(
            vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
            None
        ))) {
        (
            (xa_air_opt_gvn_sandbox_key(
                vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"], vec![sym("var"), "p"]],
                None
            )).is_none() &&
            (
                (xa_air_opt_gvn_sandbox_key(
                    vec![vec![sym("imm-type"), "i32"], vec![sym("imm-sym"), "sandbox"]],
                    None
                )).is_none() &&
                (xa_air_opt_gvn_sandbox_key(vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "fuel"]], None)).is_none()
            )
        )
    } else {
        None
    }
}

/// Check full result binding for valid calls and defensive rejection of malformed guard/arity shapes.
// local
fn xa_air_opt_st_mv_inline_p(rets: Val, dests: Val, guard: Val, calls: Val) -> Val {
    let p = xa_air_parse_str(concat("(air-module mv_inline (func callee ((c b1) (a val) (b val) (v val)) -> (", rets, ") ", "(block entry ((c b1) (a val) (b val) (v val)) (br c lhs rhs)) ", "(block lhs () (ret a b", (if (rets == "val val") { "" } else { " v" }), ")) ", "(block rhs () (ret b a", (if (rets == "val val") { "" } else { " a" }), "))) ", "(func caller ((c b1) (a val) (b val) (v val)) -> (val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((c b1) (a val) (b val) (v val)) ", "(= (", dests, ") (call (sym callee) c a b v) ", guard, ") (ret r s))))"));
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_h_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "caller") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "call") == calls) {
            (if (calls == 1) { true } else { head(xa_air_verify_mod(tail(r))) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify AIR-H inliner refuses to inline an `!ffi` callee into a pure (`caps == 0`) caller, while inlining it
/// into an `!ffi` caller (cap-subset soundness + real `(cap ffi)` call.rt acceptance).
// local
fn xa_air_opt_st_ffi_cap_isolated_p() -> Val {
    let src = concat("(air-module t (attrs)\n", "  (func f_leaf ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call.rt (sym rt_ffi_find_json_special) p lo hi) (cap ffi))\n", "      (ret r)))\n", "  (func pure_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r)))\n", "  (func ffi_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r))))\n");
    let p = xa_air_parse_str(src);
    let m = (if al_truthy(&(xa_air_err_p(p))) { None } else { xa_air_opt_h_inline_mod(tail(p)) });
    let fp = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "pure_caller") });
    let ff = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "ffi_caller") });
    if al_truthy(&(fp)) {
        if al_truthy(&(ff)) {
            (
                (xa_air_opt_st_count_op(fp, "call") == 1) &&
                ((xa_air_opt_st_count_op(ff, "call") == 0) && (xa_air_opt_st_count_op(ff, "call.rt") == 1))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Backtrace-frame regression: `xa-air-opt-h-inline-mod` (the default, JIT, AArch64 and ACR pipelines) keeps a callee
/// whose non-tail direct call keeps its frame live (`kf_wrap` stays called, so `kf_wrap` shows in backtraces raised
/// under `kf_slow`), still splices a tailcall-only fast path (`kf_tc`), while the x86-64 `-O2` M4b path inlines both.
// local
fn xa_air_opt_st_keep_frames_p() -> Val {
    let src = concat("(air-module kf ", "(func kf_slow ((x val)) -> (val) (attrs noinline) (block entry ((x val)) (ret x))) ", "(func kf_wrap ((x val)) -> (val) (block entry ((x val)) ", "(= (r val) (call (sym kf_slow) x)) (= (c val) (h.cons x r)) (ret c))) ", "(func kf_tc ((x val)) -> (val) (block entry ((x val)) (= (n b1) (h.null? x)) (br n fast cold)) ", "(block fast () (ret x)) (block cold () (tailcall (sym kf_slow) x))) ", "(func kf_caller ((x val)) -> (val val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val)) (= (a val) (call (sym kf_wrap) x)) (= (b val) (call (sym kf_tc) x)) (ret a b))))");
    let p = xa_air_parse_str(src);
    let m1 = (if al_truthy(&(xa_air_err_p(p))) { None } else { xa_air_opt_h_inline_mod(tail(p)) });
    let f1 = (if m1.is_none() { None } else { xa_air_opt_st_find_fn(m1, "kf_caller") });
    let fs2 = if al_truthy(&(xa_air_err_p(p))) {
        None
    } else {
        xa_air_opt_h_inline_m4b_fns(
            xa_air_mod_funcs(tail(p)),
            xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(tail(p)), HashMap::new())
        )
    };
    let f2 = xa_air_opt_st_find_fn_loop(fs2, "kf_caller");
    if al_truthy(&(f1)) {
        if al_truthy(&(f2)) {
            (
                (xa_air_opt_st_count_callee(f1, "kf_wrap") == 1) &&
                (
                    (xa_air_opt_st_count_callee(f1, "kf_tc") == 0) &&
                    (
                        (xa_air_opt_st_count_callee(f2, "kf_wrap") == 0) &&
                        (xa_air_opt_st_count_callee(f2, "kf_tc") == 0)
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// W8A regression: `xa-air-opt-h-fn-slot-fix-build` proves every slot fix for a mv helper whose only `ret`
/// returns fixnum-fitting `imm-i` operands (soundness positive); a mixed-ret helper where one slot returns
/// `nil` leaves that slot unproven (soundness negative).
// local
fn xa_air_opt_st_w8a_fn_fix_map_p() -> Val {
    let src = concat("(air-module w8a_fix ", "(func mv_fix ((x i64)) -> (val val) ", "(block entry ((x i64)) (ret (i 1) (i 2)))) ", "(func mv_mix ((x i64)) -> (val val) ", "(block entry ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0)) ", "(block t0 () (ret (i 3) (i 4))) ", "(block f0 () (ret (i 5) nil))))");
    let p = xa_air_parse_str(src);
    let mod_ = (if al_truthy(&(xa_air_err_p(p))) { None } else { tail(p) });
    let funcs = (if mod_.is_none() { None } else { xa_air_mod_funcs(mod_) });
    let fm = (if funcs.is_none() { HashMap::new() } else { xa_air_opt_h_fn_slot_fix_build(funcs) });
    let fix_bs = fm.get("mv_fix");
    let mix_bs = fm.get("mv_mix");
    let csrc = concat("(air-module w8a_chain ", "(func f0 ((x i64)) -> (val val) (block e ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0b)) (block t0 () (ret (i 1) (i 2))) (block f0b () (tailcall (sym f1) x))) ", "(func f1 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f2) x))) ", "(func f2 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f3) x))) ", "(func f3 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f4) x))) ", "(func f4 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f5) x))) ", "(func f5 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f6) x))) ", "(func f6 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f7) x))) ", "(func f7 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f8) x))) ", "(func f8 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f9) x))) ", "(func f9 ((x i64)) -> (val val) (block e ((x i64)) (ret (i 1) nil))))");
    let cp = xa_air_parse_str(csrc);
    let cfm = if al_truthy(&(xa_air_err_p(cp))) {
        None
    } else {
        xa_air_opt_h_fn_slot_fix_build(xa_air_mod_funcs(tail(cp)))
    };
    let f0_bs = (if cfm.is_none() { vec![true, true] } else { cfm.get("f0") });
    (
        (!fix_bs.is_none()) &&
        (
            (!mix_bs.is_none()) &&
            (
                (fix_bs == vec![true, true]) &&
                ((mix_bs == vec![true, None]) && (f0_bs.is_none() || (!(al_truthy(&(nth(1, f0_bs)))))))
            )
        )
    )
}

/// W8A regression: `xa-air-opt-l-sbpos-init-fix-v-params` seeds entry fix-v from (facts fix) params.
// local
fn xa_air_opt_st_w8a_init_fix_v_p() -> Val {
    let m = xa_air_opt_l_sbpos_init_fix_v_params(
        vec![
            vec!["p", sym("i64"), vec!["fix"]],
            vec!["q", sym("i64")],
            vec!["r", sym("val"), vec!["kind", "vec"]]
        ],
        HashMap::new()
    );
    ((m.len() == 1) && m.contains_key("p"))
}

/// W8A regression: new FFI builtins (`rt_ffi_scan_copy_json_str`, `rt_ffi_parse_i64_to`,
/// `rt_ffi_parse_f64_to`) propagate nz facts on their pointer slots (slots 0 and 3).
// local
fn xa_air_opt_st_w8a_rt_nz_args_p() -> Val {
    let args = vec![
        vec![sym("imm-sym"), "rt_ffi_scan_copy_json_str"],
        vec![sym("var"), "p"],
        vec![sym("var"), "i"],
        vec![sym("var"), "n"],
        vec![sym("var"), "dst"],
        vec![sym("var"), "cap"],
        vec![sym("var"), "pos"]
    ];
    let m = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_scan_copy_json_str", args, HashMap::new(), HashMap::new());
    let args2 = vec![
        vec![sym("imm-sym"), "rt_ffi_parse_i64_to"],
        vec![sym("var"), "src"],
        vec![sym("var"), "i"],
        vec![sym("var"), "n"],
        vec![sym("var"), "out"],
        vec![sym("var"), "neg"]
    ];
    let m2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_i64_to", args2, HashMap::new(), HashMap::new());
    let args3 = vec![
        vec![sym("imm-sym"), "rt_ffi_parse_f64_to"],
        vec![sym("var"), "src"],
        vec![sym("var"), "i"],
        vec![sym("var"), "n"],
        vec![sym("var"), "out"],
        vec![sym("var"), "neg"]
    ];
    let m3 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_f64_to", args3, HashMap::new(), HashMap::new());
    (
        m.contains_key("p") &&
        (
            m.contains_key("dst") &&
            (
                (m.len() == 2) &&
                (
                    m2.contains_key("src") &&
                    (
                        m2.contains_key("out") &&
                        ((m2.len() == 2) && (m3.contains_key("src") && (m3.contains_key("out") && (m3.len() == 2))))
                    )
                )
            )
        )
    )
}

/// W8A regression: the `l.gt > 0` guard on a `(p i64)` param with `(facts fix)` folds to a b1 constant after
/// a gated FFI runtime call, because init-fix-v is now seeded from parameter facts.
// local
fn xa_air_opt_st_w8a_sbpos_param_fold_p() -> Val {
    let src = concat("(air-module w8a_fold ", "(func f ((p i64 fix) (lo i64) (hi i64)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync) (caps ffi)) ", "(block entry ((p i64 fix) (lo i64) (hi i64)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (r0 val) (call.rt (sym rt_ffi_skip_json_ws) p lo hi) (cap ffi)) ", "(= (pb i64) (l.val.bits p)) (= (gt b1) (l.gt pb (i 0))) (br gt use cold)) ", "(block use () (ret (i 1))) (block cold () (ret (i 0)))))");
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.gt") == 0) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// W9A: `l.store` + gated `call.rt` preserves both `sb-not2` and `nz`, folding second guards.
// local
fn xa_air_opt_st_w9a_store_preserves_sb_p() -> Val {
    xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.store (type i64) ptr0 (i 0) x) (= (q val) (call.rt (sym rt_ffi_write_i64) x x x))", 1)
}

/// W9A negative: `l.tc.store` STILL kills `sb-not2` (delegates to existing ffi-guard-tc-store-diamond).
// local
fn xa_air_opt_st_w9a_tc_store_kills_sb_p() -> Val {
    xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2)
}

/// W9A: `rt_ffi_write_i64` with non-zero offset unconditionally marks `p1` as `nz`.
// local
fn xa_air_opt_st_w9a_nz_unconditional_p() -> Val {
    let args = vec![
        vec![sym("imm-sym"), "rt_ffi_write_i64"],
        vec![sym("var"), "p"],
        vec![sym("var"), "off"],
        vec![sym("var"), "v"]
    ];
    let m = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_write_i64", args, HashMap::new(), HashMap::new());
    let args2 = vec![vec![sym("imm-sym"), "rt_ffi_ptr_add"], vec![sym("var"), "q"], vec![sym("var"), "d"]];
    let m2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_ptr_add", args2, HashMap::new(), HashMap::new());
    (m.contains_key("p") && ((m.len() == 1) && (m2.contains_key("q") && (m2.len() == 1))))
}

/// W9A positive: `(facts fix)` param and `rt_ffi_scan_copy_json_str` return fold `(l.eq (l.and (l.val.bits v) 7) 0)` to true.
// local
fn xa_air_opt_st_w9a_fix_tag_fold_p() -> Val {
    let src = "(air-module w9a_fixtag (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (vb i64) (l.val.bits p)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))) (func g ((a val) (b val) (c val) (d val) (e val) (h val)) -> (i64) (attrs (effects read write trap)) (block entry ((a val) (b val) (c val) (d val) (e val) (h val)) (= (rv val) (call.rt (sym rt_ffi_scan_copy_json_str) a b c d e h)) (jump (join rv))) (block join ((jv val fix)) (= (rb i64) (l.val.bits jv)) (= (a7 i64) (l.and rb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))))";
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    let gn = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "g") });
    if al_truthy(&(fn_)) {
        if al_truthy(&(gn)) {
            if (xa_air_opt_st_count_op(fn_, "l.and") == 0) {
                if (xa_air_opt_st_count_op(gn, "l.and") == 0) {
                    head(xa_air_verify_mod_opts(tail(r), true))
                } else {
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

/// W9A: `(l.ne (l.and (l.val.bits v) 7) 0)` folds to false when v is known fix.
// local
fn xa_air_opt_st_w9a_nfix_tag_fold_p() -> Val {
    let src = "(air-module w9a_nfix (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (pb i64) (l.val.bits p)) (= (a7 i64) (l.and pb (i 7))) (= (tg b1) (l.ne a7 (i 0))) (br tg cold done)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.ne") == 0) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// W9A negative: an unknown `val` param does NOT fold fixnum tag checks.
// local
fn xa_air_opt_st_w9a_unknown_no_fold_p() -> Val {
    let src = "(air-module w9a_unk (func f ((v val)) -> (i64) (attrs (effects read trap)) (block entry ((v val)) (= (vb i64) (l.val.bits v)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg done cold)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.eq") == 1) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// W10B positive: diamond join where one arm refines an unknown `val` via a fixnum branch guard and the other
/// passes a fixnum constant folds the join param's redundant fixnum tag check to true and collapses to 1 block (0 l.eq).
// local
fn xa_air_opt_st_w10b_join_diamond_p() -> Val {
    let src = concat("(air-module w10b_dia (func f ((x val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((x val)) (= (xb i64) (l.val.bits x)) (= (xa i64) (l.and xb (i 7))) ", "(= (isx b1) (l.eq xa (i 0))) (br isx (join x) armf)) ", "(block armf () (= (c0 val) (h.const (i 42))) (jump (join c0))) ", "(block join ((p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg ok cold)) ", "(block ok () (ret (i 1))) (block cold () (ret (i 0)))))");
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.eq") == 0) {
            if (xa_air_fn_blocks(fn_).len() == 1) {
                head(xa_air_verify_mod_opts(tail(r), true))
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

/// W10B positive: loop header whose preheader passes a fixnum and whose backedges pass self-param or l.fix.word
/// folds the loop param's fixnum tag test to true.
// local
fn xa_air_opt_st_w10b_join_loop_p() -> Val {
    let src = concat("(air-module w10b_lp (func f ((n i64)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (= (e b1) (l.eq k1 (i 1))) ", "(= (p1 val) (l.fix.word (i 8))) (br e (hdr k1 p) (hdr k1 p1))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.and") == 0) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// W10B negative: a loop header with a fixnum preheader but an unproven backedge MUST keep its fixnum tag check
/// (verifying stale loop-header facts from sweep 1 are cleared on non-fix backedges).
// local
fn xa_air_opt_st_w10b_bad_backedge_p() -> Val {
    let src = concat("(air-module w10b_neg1 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 u))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.eq") == 1) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// W10B negative: a loop header with swapped params (p1, p0) from (fix, unknown) MUST keep its fixnum tag check.
// local
fn xa_air_opt_st_w10b_swap_params_p() -> Val {
    let src = concat("(air-module w10b_neg2 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z u))) ", "(block hdr ((k i64) (p0 val) (p1 val)) (= (pb i64) (l.val.bits p0)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 p1 p0))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
    let p = xa_air_parse_str(src);
    let r = (if al_truthy(&(xa_air_err_p(p))) { p } else { xa_air_opt_l_mod(tail(p)) });
    let fn_ = (if al_truthy(&(xa_air_err_p(r))) { None } else { xa_air_opt_st_find_fn(tail(r), "f") });
    if al_truthy(&(fn_)) {
        if (xa_air_opt_st_count_op(fn_, "l.eq") == 1) {
            head(xa_air_verify_mod_opts(tail(r), true))
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect optimizer regressions for correctly classified runtime returns, FFI guards, and multi-value calls.
// local
fn xa_air_opt_st_ffi_mv_checks() -> Val {
    vec![
        xa_air_opt_st_check(xa_air_opt_st_ffi_facts_p(), "ffi-rt-facts"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_tag0_p(), "ffi-bitwise-tag0"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "", 1), "ffi-guards-clean-diamond"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.ge", "", 1), "ffi-guards-nonnegative"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "(call.rt (sym rt_sandbox_tick))", 2), "ffi-guard-call-diamond"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "(call.rt (sym rt_ffi_find_json_special) x x x)", 2), "ffi-guard-leaf-rt-call-diamond"),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.load:var:0:i64:p"), "gvn-mem-l-load"),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.loadx:var:0:i64:p"), "gvn-mem-l-loadx"),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.tc.load:sandbox"), "gvn-mem-tc-load"),
        xa_air_opt_st_check((!al_truthy(&(xa_air_opt_gvn_key_mem_p("l.gt:i0:wp")))), "gvn-pure-l-gt"),
        xa_air_opt_st_check((!al_truthy(&(xa_air_opt_gvn_key_mem_p("l.and:7:wp")))), "gvn-pure-l-and"),
        xa_air_opt_st_check((!al_truthy(&(xa_air_opt_gvn_key_mem_p("l.load.imm:data:0:val:cst")))), "gvn-pure-l-load-imm"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_cap_isolated_p(), "ffi-inline-cap-isolated"),
        xa_air_opt_st_check(xa_air_opt_st_keep_frames_p(), "h-inline-keep-frames"),
        xa_air_opt_st_check(xa_air_opt_h_inline_leaf_rt_p("rt_ffi_find_json_special"), "h-inline-leaf-rt-ffi"),
        xa_air_opt_st_check((!al_truthy(&(xa_air_opt_h_inline_leaf_rt_p("rt_sandbox_tick")))), "h-inline-leaf-rt-not-tick"),
        xa_air_opt_st_check((!al_truthy(&(xa_air_opt_h_inline_leaf_rt_p("rt_b_char_code_at")))), "h-inline-leaf-rt-not-non-ffi"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.store (type i64) ptr0 (i 0) x)", 1), "ffi-guard-store-diamond"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2), "ffi-guard-tc-store-diamond"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_abnormal_p(), "ffi-guard-handler-loop"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_key_p(), "ffi-guard-canonical-key"),
        xa_air_opt_st_check(xa_air_opt_st_mv_inline_p("val val", "(r val) (s val)", "", 0), "inline-two-results"),
        xa_air_opt_st_check(xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val) (t0 val)", "", 0), "inline-three-results"),
        xa_air_opt_st_check(xa_air_opt_st_mv_inline_p("val val", "(r val) (s val)", "(attr ret-guard fix)", 1), "inline-ret-guard-kept"),
        xa_air_opt_st_check(xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val)", "", 1), "inline-arity-mismatch"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_fn_fix_map_p(), "w8a-fn-slot-fix-map"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_init_fix_v_p(), "w8a-init-fix-v-params"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_rt_nz_args_p(), "w8a-rt-nz-args-new-ffi"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_sbpos_param_fold_p(), "w8a-sbpos-param-fix-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_store_preserves_sb_p(), "w9a-store-preserves-sb"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_tc_store_kills_sb_p(), "w9a-tc-store-kills-sb"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_nz_unconditional_p(), "w9a-nz-unconditional"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_fix_tag_fold_p(), "w9a-fix-tag-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_nfix_tag_fold_p(), "w9a-nfix-tag-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_unknown_no_fold_p(), "w9a-unknown-no-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_join_diamond_p(), "w10b-join-diamond-fix"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_join_loop_p(), "w10b-join-loop-fix"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_bad_backedge_p(), "w10b-bad-backedge-kept"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_swap_params_p(), "w10b-swap-params-kept"),
        xa_air_opt_st_check(xa_air_wproof_selftest().is_none(), "w13c-wproof"),
        xa_air_opt_st_check(xa_word_loop_post_selftest(), "word-loop-post-sound")
    ]
}

/// Run the AIR-H, AIR-L, and H-to-L optimizer regressions and report the count or failed labels.
pub fn xa_air_opt_selftest() -> Val {
    let h_src = xa_air_opt_st_h_src();
    let hp = xa_air_parse_str(h_src);
    let hr = (if al_truthy(&(xa_air_err_p(hp))) { hp } else { xa_air_opt_h_mod(tail(hp)) });
    let hmod = (if al_truthy(&(xa_air_err_p(hr))) { None } else { tail(hr) });
    let hver = (if hmod.is_none() { vec![None, vec!["parse/opt error"]] } else { xa_air_verify_mod(hmod) });
    let fn_hf = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_facts") });
    let fn_hn = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_refine_no_hoist") });
    let fn_hc = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_cfold_wrap") });
    let fn_hk = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_catch_keep") });
    let fn_cl = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "catch_leak") });
    let fn_vs = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "vec_subkind") });
    let fn_eq = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_eq_t_sym") });
    let fn_inlc = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_inl_caller") });
    let fn_inls = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_inl_self") });
    let fn_inlio = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_inl_cap_ok") });
    let fn_inlrj = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_inl_rej_multi") });
    let fn_tc_caller = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_tc_caller") });
    let fn_tc_selfc = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_tc_self_caller") });
    let fn_fxshr = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_fxshr_add_fix") });
    let fn_rtf = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_rt_facts") });
    let cl_hnd_insts = if ((!fn_cl.is_none()) && (xa_air_fn_blocks(fn_cl).len() >= 2)) {
        xa_air_blk_insts(xa_air_fn_blocks(fn_cl)[1])
    } else {
        None
    };
    let cl_hnd_chk_kept = (
        (!cl_hnd_insts.is_none()) &&
        (xa_air_opt_st_count_op_insts(cl_hnd_insts, 0, cl_hnd_insts.len(), "h.check", 0) == 1)
    );
    let eq_insts = if ((!fn_eq.is_none()) && (xa_air_fn_blocks(fn_eq).len() >= 1)) {
        xa_air_blk_insts(xa_air_fn_blocks(fn_eq)[0])
    } else {
        None
    };
    let refined_flist = vec![vec!["kind", "vec"], vec!["kind", "raw-f64-struct"]];
    let fx_inst = (if fn_hf.is_none() { None } else { xa_air_opt_st_find_inst(fn_hf, "h.fx.add") });
    let cons_inst = (if fn_hf.is_none() { None } else { xa_air_opt_st_find_inst(fn_hf, "h.cons") });
    let vec_inst = (if fn_hf.is_none() { None } else { xa_air_opt_st_find_inst(fn_hf, "h.vec.new") });
    let l_src = xa_air_opt_st_l_src();
    let lp = xa_air_parse_str(l_src);
    let lr = (if al_truthy(&(xa_air_err_p(lp))) { lp } else { xa_air_opt_l_mod(tail(lp)) });
    let lmod = (if al_truthy(&(xa_air_err_p(lr))) { None } else { tail(lr) });
    let lver = (if lmod.is_none() { vec![None, vec!["parse/opt error"]] } else { xa_air_verify_mod(lmod) });
    let fn_ls = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_sr_tag0") });
    let fn_lc = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_coalesce_ok") });
    let fn_lb = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_coalesce_barrier") });
    let fn_lvc = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_valbits_const") });
    let fn_lud = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_udivrem_sr") });
    let fn_cbr = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_cbr_select") });
    let fn_cbk = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_cbr_keep_multi") });
    let fn_ltg = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_tag_valbits_and7") });
    let fn_lff = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_f64_box_fwd") });
    let fn_lfb = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_f64_box_barrier") });
    let fn_lss = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_sar_shl_61") });
    let fn_lsd = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_sdivrem_sr") });
    let fn_lms = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_masked_shifts") });
    let fn_las = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_add_sub_reassoc") });
    let fn_ltc = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_tag_cse_spred") });
    let fn_gvh = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_gvn_diamond") });
    let fn_gvf = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_gvn_false") });
    let fn_gvg = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_gvn_guard") });
    let fn_gvs = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_gvn_store") });
    let fn_gva = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_gvn_safepoint") });
    let fn_gvi = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_gvn_immutable") });
    let fn_jtj = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_jt_join") });
    let fn_jtloop = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_jt_loop") });
    let fn_crt = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_caret_names") });
    let fn_ccc = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_cc_chain") });
    let fn_eqf = (if hmod.is_none() { None } else { xa_air_opt_st_find_fn(hmod, "h_eq_facts") });
    let fn_gvv = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_gvn_valload") });
    let fn_jtl = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_jt_noparam") });
    let fn_zb = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_zext_cmp") });
    let fn_invp = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_inv_bparam") });
    let fn_mch = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_merge_chain") });
    let fn_mcs = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_merge_cold_split") });
    let fn_lenof = (if lmod.is_none() { None } else { xa_air_opt_st_find_fn(lmod, "l_sc_lenof_rename") });
    let lenof_ld = (if fn_lenof.is_none() { None } else { xa_air_opt_st_find_inst(fn_lenof, "l.load") });
    let shl_lvc = (if fn_lvc.is_none() { None } else { xa_air_opt_st_find_inst(fn_lvc, "l.shl") });
    let e2e_src = "(def sum2 ((x fixnum)) (+ (fx+ x 10) 0)) (sum2 32)";
    let e2e_h0 = xa_air_lower_str("opt_e2e", e2e_src);
    let e2e_h1 = (if al_truthy(&(xa_air_err_p(e2e_h0))) { e2e_h0 } else { xa_air_opt_h_mod(tail(e2e_h0)) });
    let e2e_hv = if al_truthy(&(xa_air_err_p(e2e_h1))) {
        vec![None, None]
    } else {
        xa_air_verify_mod(tail(e2e_h1))
    };
    let e2e_l0 = (if al_truthy(&(xa_air_err_p(e2e_h1))) { e2e_h1 } else { xa_air_h2l_mod(tail(e2e_h1)) });
    let e2e_l1 = (if al_truthy(&(xa_air_err_p(e2e_l0))) { e2e_l0 } else { xa_air_opt_l_mod(tail(e2e_l0)) });
    let e2e_lv = if al_truthy(&(xa_air_err_p(e2e_l1))) {
        vec![None, None]
    } else {
        xa_air_verify_mod(tail(e2e_l1))
    };
    let fn_sum2 = if al_truthy(&(xa_air_err_p(e2e_l1))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(e2e_l1), "sum2")
    };
    let fn_cap_rej = xa_air_opt_st_cap_rej_fn();
    let eff_results = xa_air_opt_st_unpriv_eff_results();
    let h_checks = xa_air_opt_st_h_checks(hver, fn_hf, fx_inst, cons_inst, vec_inst, fn_hn, fn_hc, fn_hk, fn_cl, cl_hnd_chk_kept, fn_vs, refined_flist, fn_eq, eq_insts);
    let l_checks = xa_air_opt_st_l_strength_checks(lver, fn_ls, fn_lc, fn_lb, fn_lvc, shl_lvc, fn_lms, fn_sum2, fn_lud, fn_cbr, fn_cbk);
    let inline_checks = xa_air_opt_st_h_inline_checks(fn_inlc, fn_inlrj, fn_fxshr, fn_inls, fn_inlio, fn_cap_rej, fn_rtf, fn_tc_caller, fn_tc_selfc);
    let numeric_checks = xa_air_opt_st_l_numeric_checks(fn_ltg, fn_lff, fn_lfb, fn_lss, fn_lsd, fn_las, fn_ltc);
    let edge_checks = xa_air_opt_st_edge_checks(fn_gvh, fn_gvf, fn_gvg, fn_gvs, fn_gva, fn_gvi, fn_jtj, fn_jtloop, fn_ccc, fn_eqf, fn_gvv, fn_jtl, fn_crt);
    let cfg_checks = xa_air_opt_st_cfg_checks(fn_zb, fn_invp, fn_mch, fn_mcs, lenof_ld);
    let e2e_checks = xa_air_opt_st_e2e_checks(e2e_hv, e2e_lv, eff_results);
    let checks = append(
        h_checks,
        append(
            l_checks,
            append(
                inline_checks,
                append(
                    numeric_checks,
                    append(edge_checks, append(cfg_checks, append(e2e_checks, xa_air_opt_st_ffi_mv_checks())))
                )
            )
        )
    );
    let fails = append(
        xa_air_opt_st_collect_fails(append(checks, append(xa_air_opt_st_loop_rp8c3_checks(), xa_air_opt_st_w6c_checks())), None),
        append(
            xa_air_opt_licm_selftest(),
            append(
                xa_air_opt_kb_selftest(),
                append(
                    xa_air_opt_loop_selftest(),
                    append(
                        xa_air_opt_lv_selftest(),
                        append(xa_air_sroa_selftest(), append(xa_air_ipa_selftest(), xa_air_opt_st_scan_iv_selftest()))
                    )
                )
            )
        )
    );
    if fails.is_none() {
        vec![true, "xa-air-opt-selftest", al_wrap((xa_list_len(checks) + 2))]
    } else {
        vec![None, "xa-air-opt-selftest", fails]
    }
}

/// Self-test: both AIR-H and AIR-L optimizers preserve h.case arm target blocks and stay verifier-clean.
// local
fn xa_air_opt_st_hcase_kept_p() -> Val {
    let src = "(air-module st_hcase (func f ((x val)) -> (val) (attrs (effects trap) (caps)) (block entry ((x val)) (= (r val) (h.case x (foo (b1)) (default (b2)))) (ret r)) (block b1 () (ret x)) (block b2 () (ret x))))";
    let pr = xa_air_parse_str(src);
    let ho = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_h_mod(tail(pr)) });
    let hv = (if al_truthy(&(xa_air_err_p(ho))) { vec![None, None] } else { xa_air_verify_mod(tail(ho)) });
    let hfn = (if al_truthy(&(xa_air_err_p(ho))) { None } else { xa_air_opt_st_find_fn(tail(ho), "f") });
    let lo = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_l_mod(tail(pr)) });
    let lv = (if al_truthy(&(xa_air_err_p(lo))) { vec![None, None] } else { xa_air_verify_mod(tail(lo)) });
    let lfn = (if al_truthy(&(xa_air_err_p(lo))) { None } else { xa_air_opt_st_find_fn(tail(lo), "f") });
    if (!head(hv).is_none()) {
        if (!hfn.is_none()) {
            if (xa_air_fn_blocks(hfn).len() == 3) {
                if (!head(lv).is_none()) {
                    if (!lfn.is_none()) {
                        (if (xa_air_fn_blocks(lfn).len() == 3) { xa_air_ipa2_soundness_st_p() } else { None })
                    } else {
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

/// Tests AIR-H fixnum-cmp complement + passthrough threading + first-inst read-only PRE, NaN safety for non-fixnum
/// comparisons, and AIR-L consecutive same-condition diamond fusion (all verified by xa-air-verify-mod).
pub fn xa_air_opt_st_w8_opt_p() -> Val {
    let hsrc = concat("(air-module w8_h\n", "  (func jt_pre ((s val ((kind string))) (i0 val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((s val ((kind string))) (i0 val (fix)) (n val (fix)))\n", "      (= (c1 b1) (h.lt i0 n))\n", "      (br c1 and_2 els_1))\n", "    (block and_2 ()\n", "      (= (v2 val) (h.str.byte s i0))\n", "      (= (v3 val) (h.const (i 59)))\n", "      (= (c4 b1) (h.num.eq v2 v3))\n", "      (br c4 thn_0 els_1))\n", "    (block thn_0 ()\n", "      (= (v5 val) (h.const (i 1)))\n", "      (= (r5 val) (h.fx.add i0 v5))\n", "      (jump ifj_3 r5))\n", "    (block els_1 ()\n", "      (jump ifj_3 i0))\n", "    (block ifj_3 ((mr val))\n", "      (= (c7 b1) (h.ge mr n))\n", "      (br c7 thn_4 els_5))\n", "    (block thn_4 ()\n", "      (= (z val) (h.const (i 0)))\n", "      (ret z))\n", "    (block els_5 ()\n", "      (= (v9 val) (h.str.byte s mr))\n", "      (ret v9)))\n", "  (func lift_chain ((flag b1) (x val (fix)) (y val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((flag b1) (x val (fix)) (y val (fix)) (n val (fix)))\n", "      (br flag e1 p3))\n", "    (block p3 () (jump b2 y))\n", "    (block e1 ()\n", "      (= (c0 b1) (h.lt x n))\n", "      (br c0 p1 p2))\n", "    (block p1 () (jump b x))\n", "    (block p2 () (jump b y))\n", "    (block b ((mr val))\n", "      (= (cb b1) (h.ge mr n))\n", "      (br cb (b2 mr) s))\n", "    (block s () (ret mr))\n", "    (block b2 ((k val))\n", "      (= (c2 b1) (h.lt k n))\n", "      (br c2 t2 (o2 k)))\n", "    (block t2 () (ret x))\n", "    (block o2 ((r val)) (ret r)))\n", "  (func nan_safe ((a val) (b val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((a val) (b val))\n", "      (= (c1 b1) (h.lt a b))\n", "      (br c1 t1 f1))\n", "    (block t1 ()\n", "      (= (r1 val) (h.const (i 1)))\n", "      (ret r1))\n", "    (block f1 ()\n", "      (= (c2 b1) (h.ge a b))\n", "      (br c2 t2 f2))\n", "    (block t2 ()\n", "      (= (r2 val) (h.const (i 2)))\n", "      (ret r2))\n", "    (block f2 ()\n", "      (= (r3 val) (h.const (i 3)))\n", "      (ret r3))))");
    let hp = xa_air_parse_str(hsrc);
    let ho = (if al_truthy(&(xa_air_err_p(hp))) { hp } else { xa_air_opt_h_mod_opts(tail(hp), true) });
    let hv = (if al_truthy(&(xa_air_err_p(ho))) { vec![None, None] } else { xa_air_verify_mod(tail(ho)) });
    let f_pre = (if al_truthy(&(xa_air_err_p(ho))) { None } else { xa_air_opt_st_find_fn(tail(ho), "jt_pre") });
    let f_nan = if al_truthy(&(xa_air_err_p(ho))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(ho), "nan_safe")
    };
    let lsrc = concat("(air-module w8_l\n", "  (func fuse_dia ((x val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b () (attrs cold)\n", "      (= (b1 val) (l.load (type val) x (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (a2 val) (l.load (type val) x (i 27)))\n", "      (jump j2 a2))\n", "    (block c2b () (attrs cold)\n", "      (= (b2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 b2))\n", "    (block j2 ((p2 val))\n", "      (ret p1))))");
    let lp = xa_air_parse_str(lsrc);
    let lo = (if al_truthy(&(xa_air_err_p(lp))) { lp } else { xa_air_opt_l_mod(tail(lp)) });
    let lv = (if al_truthy(&(xa_air_err_p(lo))) { vec![None, None] } else { xa_air_verify_mod(tail(lo)) });
    let f_fd = if al_truthy(&(xa_air_err_p(lo))) {
        None
    } else {
        xa_air_opt_st_find_fn(tail(lo), "fuse_dia")
    };
    (
        (!hv.is_none()) &&
        (
            (!head(hv).is_none()) &&
            (
                (!f_pre.is_none()) &&
                (
                    xa_air_fn_blkidx(f_pre).get("els_1").is_none() &&
                    (
                        (xa_list_len(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(f_pre), xa_air_fn_blkidx(f_pre).get("els_5")))) == 2) &&
                        (
                            (!f_nan.is_none()) &&
                            (
                                (xa_air_opt_st_count_op(f_nan, "h.lt") == 1) &&
                                (
                                    (xa_air_opt_st_count_op(f_nan, "h.ge") == 1) &&
                                    (
                                        (!lv.is_none()) &&
                                        (
                                            (!head(lv).is_none()) &&
                                            (
                                                (!f_fd.is_none()) &&
                                                (xa_air_fn_blkidx(f_fd).get("j1").is_none() && (xa_air_opt_st_count_op(f_fd, "l.eq") == 1))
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

/// Regression gate for AIR-L diamond fusion safety: every join parameter that is `ptr`-typed or carries a
/// non-droppable fact (`unique`, `young`), every arm that kills carried values (`h.arena.exit`, consuming
/// reuse), and every arm whose leading instruction is pinned (`h.refine`) must block fusion, keeping `j1`
/// alive and `xa-air-verify-mod` clean after `xa-air-opt-l-mod`.
pub fn xa_air_opt_st_w8_fd_gates_p() -> Val {
    let src = concat("(air-module w8_fd_gates\n", "  (func fd_arena ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (h.arena.enter)\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (call.rt (sym rt_b_cons) x y))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (call.rt (sym rt_b_cons) y x))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 7)))\n", "      (= (r1 val) (h.arena.exit v1))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 15)))\n", "      (= (r2 val) (h.arena.exit k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_ptr ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 ptr) (l.addr x))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 ptr) (l.addr y))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 ptr))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 8)))\n", "      (= (r1 val) (call.rt (sym rt_b_cons) v1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 8)))\n", "      (= (r2 val) (call.rt (sym rt_b_cons) v2 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_unique ((x val) (idx val (fix)) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (idx val (fix)) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0 (i 8) (i 2))\n", "      (l.store (type val) p0 (i 16) x)\n", "      (l.store (type val) p0 (i 24) x)\n", "      (= (a1 val) (l.tag p0 (i 5)) (facts unique))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0b (i 8) (i 2))\n", "      (l.store (type val) p0b (i 16) x)\n", "      (l.store (type val) p0b (i 24) idx)\n", "      (= (b1 val) (l.tag p0b (i 5)) (facts unique))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (unique)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_fbip_vec_set) p1 idx x) (reuse t))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_young ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0 (i 8) x)\n", "      (l.store (type val) p0 (i 16) y)\n", "      (= (a1 val) (l.tag p0 (i 1)) (facts young))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0b (i 8) y)\n", "      (l.store (type val) p0b (i 16) x)\n", "      (= (b1 val) (l.tag p0b (i 1)) (facts young))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (young)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_b_cons) p1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (call.rt (sym rt_b_cons) p1 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p1)))\n", "  (func fd_refine ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (l.load (type val) y (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (h.refine p1 (tag 0)))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2))))");
    let pr = xa_air_parse_str(src);
    let pv = (if al_truthy(&(xa_air_err_p(pr))) { vec![None, None] } else { xa_air_verify_mod(tail(pr)) });
    let lo = (if al_truthy(&(xa_air_err_p(pr))) { pr } else { xa_air_opt_l_mod(tail(pr)) });
    let lv = (if al_truthy(&(xa_air_err_p(lo))) { vec![None, None] } else { xa_air_verify_mod(tail(lo)) });
    let names = vec!["fd_arena", "fd_ptr", "fd_unique", "fd_young", "fd_refine"];
    if (!head(pv).is_none()) {
        if (!al_truthy(&(xa_air_err_p(lo)))) {
            (if (!head(lv).is_none()) { xa_air_opt_st_w8_fd_joins_kept_p(tail(lo), names) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Confirms each named function still owns its unfused `j1` join block after the AIR-L pipeline ran.
pub fn xa_air_opt_st_w8_fd_joins_kept_p(m: Val, names: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = xa_air_opt_st_find_fn(m, head(names));
        if (fn_.is_none() || xa_air_fn_blkidx(fn_).get("j1").is_none()) {
            None
        } else {
            xa_air_opt_st_w8_fd_joins_kept_p(m, tail(names))
        }
    }
}

/// Filters a list of self-test check outcomes to collect only non-nil failure names.
pub fn xa_air_opt_st_collect_fails(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_st_collect_fails(tail(xs), (if head(xs).is_none() { acc } else { cons(head(xs), acc) }))
    }
}

/// rp8c3 loop-pass fixture: a tagged-IV vector loop with a safepoint (`rt_b_cons`) whose limit `n` is `(fix)` when
/// `nfix` holds and an unproven `val` (possibly a heap pointer) otherwise.
pub fn xa_air_opt_st_lp_gcb_src(fname: Val, nfix: Val) -> Val {
    concat("  (func ", fname, " ((v val ((kind i64-vec))) (i val (fix)) (n val", (if al_truthy(&(nfix)) { " (fix)" } else { "" }), ") (acc val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val", (if al_truthy(&(nfix)) { " (fix)" } else { "" }), ") (acc val (fix)))\n", "      (jump (hdr i acc)))\n", "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) v (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11)))\n", "      (= (cc val) (call.rt (sym rt_b_cons) ba ba))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n")
}

/// rp8c3 loop-pass fixture: the header carries the vector `hv` and its length `hl` with a `(len-of hv)` fact, both
/// loop invariant, so the versioning dispatch block copies a `len-of` parameter fact.
pub fn xa_air_opt_st_lp_lenof_src() -> Val {
    concat("  (func lp_lenof ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix)))\n", "      (= (l0 i64) (l.load (type i64) v (i 3)) (facts (len-of v)))\n", "      (jump (hdr i acc v l0)))\n", "    (block hdr ((bi val (fix)) (ba val (fix)) (hv val ((kind i64-vec))) (hl i64 ((len-of hv))))\n", "      (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) hv (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) hv ix (i 8) (i 11)))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na hv hl)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n")
}

/// First block of `fn` whose name contains `part`, or nil.
pub fn xa_air_opt_st_blk_named_like(fn_: Val, part: Val) -> Val {
    xa_air_opt_st_blk_like_loop(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), part)
}

/// Tail-recursive block loop backing xa-air-opt-st-blk-named-like.
pub fn xa_air_opt_st_blk_like_loop(blocks: Val, i: Val, n: Val, part: Val) -> Val {
    if (i >= n) {
        None
    } else if (string_find((xa_air_blk_name(al_vec_ref(blocks, i))).to_string(), part, 0) >= 0) {
        al_vec_ref(blocks, i)
    } else {
        xa_air_opt_st_blk_like_loop(blocks, al_wrap((i + 1)), n, part)
    }
}

/// True when the BCE phase versions `lp_lenof` (before any cleanup) with a dispatch block whose length parameter's
/// `len-of` fact names the dispatch block's own vector parameter, not the header's `hv`.
pub fn xa_air_opt_st_lp_lenof_disp_p(fn0: Val) -> Val {
    let f1 = if fn0.is_none() {
        None
    } else {
        nth(0, xa_air_opt_loop_phase(sym("bce"), fn0, HashMap::new(), 0, 6))
    };
    let d = (if f1.is_none() { None } else { xa_air_opt_st_blk_named_like(f1, "_lvd") });
    let ps = (if d.is_none() { None } else { xa_air_blk_params(d) });
    (
        (xa_list_len(ps) == 4) &&
        (
            (!(nth(0, nth(2, ps)) == "hv")) &&
            (nth(2, nth(3, ps)) == vec![vec!["len-of", nth(0, nth(2, ps))]])
        )
    )
}

/// True when every block-parameter `len-of` fact of `fn` names a value of its value table (no dangling referent).
pub fn xa_air_opt_st_param_lenof_ok_p(fn_: Val) -> Val {
    xa_air_opt_st_param_lenof_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), xa_air_fn_valtbl(fn_))
}

/// Tail-recursive block loop backing xa-air-opt-st-param-lenof-ok-p.
pub fn xa_air_opt_st_param_lenof_blks(blocks: Val, i: Val, n: Val, vt: Val) -> Val {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(xa_air_opt_st_param_lenof_ps(xa_air_blk_params(al_vec_ref(blocks, i)), vt))))) {
        None
    } else {
        xa_air_opt_st_param_lenof_blks(blocks, al_wrap((i + 1)), n, vt)
    }
}

/// True when no parameter of the list has a `len-of` fact naming a value missing from `vt`.
pub fn xa_air_opt_st_param_lenof_ps(ps: Val, vt: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_st_dangling_lenof_p(nth(2, head(ps)), vt))) {
        None
    } else {
        xa_air_opt_st_param_lenof_ps(tail(ps), vt)
    }
}

/// True when a fact list holds a `len-of` fact naming a value missing from `vt`.
pub fn xa_air_opt_st_dangling_lenof_p(facts: Val, vt: Val) -> Val {
    if (!pairp(facts)) {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "len-of") &&
        (!(pairp(vt.get(nth(1, head(facts))))))) {
        true
    } else {
        xa_air_opt_st_dangling_lenof_p(tail(facts), vt)
    }
}

/// rp8c3 regressions for the loop pass: no stale pre-GC pointer bits materialized at the loop entry across a loop
/// safepoint (with a `(fix)` positive control), and dispatch parameter `len-of` facts renamed to dispatch names and
/// never left dangling after the cleanup, with the transformed module verifier clean.
pub fn xa_air_opt_st_loop_rp8c3_checks() -> Val {
    let src = concat("(air-module loop_rp8c3 (attrs privileged)\n", xa_air_opt_st_lp_gcb_src("lp_gcb_ptr", None), xa_air_opt_st_lp_gcb_src("lp_gcb_fix", true), xa_air_opt_st_lp_lenof_src(), ")\n");
    let pr = xa_air_parse_str(src);
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let m = (if m0.is_none() { None } else { xa_air_opt_loop_mod(m0) });
    let fp = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "lp_gcb_ptr") });
    let ff = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "lp_gcb_fix") });
    let fl = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "lp_lenof") });
    vec![
        xa_air_opt_st_check((if al_truthy(&(m0)) { head(xa_air_verify_mod_opts(m0, true)) } else { None }), "loop-rp8c3-fixture-verify"),
        xa_air_opt_st_check((if al_truthy(&(m)) { head(xa_air_verify_mod_opts(m, true)) } else { None }), "loop-rp8c3-out-verify"),
        xa_air_opt_st_check((if al_truthy(&(fp)) { al_eq(fp, xa_air_opt_st_find_fn(m0, "lp_gcb_ptr")) } else { None }), "loop-valbits-ptr-not-materialized"),
        xa_air_opt_st_check((if al_truthy(&(ff)) { (!((xa_air_opt_st_blk_named_like(ff, "_lf")).is_none())) } else { None }), "loop-valbits-fix-versioned"),
        xa_air_opt_st_check(if al_truthy(&(m0)) {
            xa_air_opt_st_lp_lenof_disp_p(xa_air_opt_st_find_fn(m0, "lp_lenof"))
        } else {
            None
        }, "loop-disp-lenof-renamed"),
        xa_air_opt_st_check(if al_truthy(&(fl)) {
            if (!((xa_air_opt_st_blk_named_like(fl, "_lf")).is_none())) {
                xa_air_opt_st_param_lenof_ok_p(fl)
            } else {
                None
            }
        } else {
            None
        }, "loop-lenof-versioned-no-dangling")
    ]
}

/// Returns the target block name of arm `arm-i` (1=true, 2=false) of a `br` terminator in `bname`, or nil.
// local
fn xa_air_opt_st_br_arm_target(fn_: Val, bname: Val, arm_i: i64) -> Val {
    let b = xa_air_fn_blkidx(fn_).get(bname);
    if b.is_none() {
        None
    } else {
        let term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn_), b));
        if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            al_eq(xa_air_v_op_tag(nth(arm_i, xa_air_term_args(term))), sym("blk-ref"))) {
            xa_air_v_op_arg1(nth(arm_i, xa_air_term_args(term)))
        } else {
            None
        }
    }
}

/// Regression tests for W6-C soundness fixes: signed-negative unsigned-cmp edge bounds and AIR-L jump-threading
/// purity (`l.load.vol`, `l.store`, `l.sdiv`) and join-parameter dominance checks.
// local
fn xa_air_opt_st_w6c_checks() -> Val {
    let src = concat("(air-module w6c_sound (attrs privileged)\n", "  (func l_dp_ult_neg_no ((a i64) (b i64)) -> (i64)\n", "    (block entry ((a i64) (b i64))\n", "      (= (c1 b1) (l.ge b (i -5)))\n", "      (br c1 chk_hi bad))\n", "    (block chk_hi () (= (c2 b1) (l.le b (i 10))) (br c2 chk_u bad))\n", "    (block chk_u () (= (cu b1) (l.ult a b)) (br cu inner bad))\n", "    (block inner () (= (ca b1) (l.lt a (i 10))) (br ca ok bad))\n", "    (block ok () (ret (i 1))) (block bad () (ret (i 0))))\n", "  (func l_jt_vol_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects read sync))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (v i64) (l.load.vol (type i64) p (i 0))) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_store_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (l.store (type i64) p (i 0) (i 9)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_trap_no ((x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (q i64) (l.sdiv x r)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_param_use_no ((x i64) (f2 b1)) -> (i64)\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret r)))\n", "  (func l_jt_param_ok ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (l.store (type i64) p (i 0) (i 7)) (ret (i 7)))))\n");
    let pr = xa_air_parse_str(src);
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let r = (if m0.is_none() { None } else { xa_air_opt_l_mod(m0) });
    let m = (if (r.is_none() || al_truthy(&(xa_air_err_p(r)))) { None } else { tail(r) });
    let fn_ult = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_dp_ult_neg_no") });
    let fn_vol = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_jt_vol_no") });
    let fn_st = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_jt_store_no") });
    let fn_tr = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_jt_trap_no") });
    let fn_pu = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_jt_param_use_no") });
    let fn_ok = (if m.is_none() { None } else { xa_air_opt_st_find_fn(m, "l_jt_param_ok") });
    vec![
        xa_air_opt_st_check((if al_truthy(&(m)) { head(xa_air_verify_mod_opts(m, true)) } else { None }), "w6c-sound-verify"),
        xa_air_opt_st_check((if al_truthy(&(fn_ult)) { (xa_air_opt_st_count_op(fn_ult, "l.lt") == 1) } else { None }), "w6c-dp-ult-neg-no-fold"),
        xa_air_opt_st_check(if al_truthy(&(fn_vol)) {
            (
                (xa_air_opt_st_count_op(fn_vol, "l.load.vol") == 1) &&
                (xa_air_opt_st_br_arm_target(fn_vol, "pa", 2) == "j")
            )
        } else {
            None
        }, "w6c-jt-vol-no-bypass"),
        xa_air_opt_st_check(if al_truthy(&(fn_st)) {
            (
                (xa_air_opt_st_count_op(fn_st, "l.store") == 1) &&
                (xa_air_opt_st_br_arm_target(fn_st, "pa", 2) == "j")
            )
        } else {
            None
        }, "w6c-jt-store-no-bypass"),
        xa_air_opt_st_check(if al_truthy(&(fn_tr)) {
            (
                (xa_air_opt_st_count_op(fn_tr, "l.sdiv") == 1) &&
                (xa_air_opt_st_br_arm_target(fn_tr, "pa", 2) == "j")
            )
        } else {
            None
        }, "w6c-jt-trap-no-bypass"),
        xa_air_opt_st_check((if al_truthy(&(fn_pu)) { (xa_air_opt_st_br_arm_target(fn_pu, "pa", 2) == "j") } else { None }), "w6c-jt-param-use-no-bypass"),
        xa_air_opt_st_check(if al_truthy(&(fn_ok)) {
            (xa_air_opt_st_br_arm_target(fn_ok, "pa", 2) == "pos")
        } else {
            None
        }, "w6c-jt-param-ok-threaded"),
        xa_air_opt_st_r1_brs_check()
    ]
}

/// True when `v` has a `(kind strbuf)` fact in `valtbl`.
// local
fn xa_air_sbb_strbuf_p(v: Val, valtbl: Val) -> Val {
    xa_air_sbb_has_kind_p(xa_air_v_val_facts(v, valtbl), "strbuf")
}

// local
fn xa_air_sbb_has_kind_p(fs: Val, k: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        ((nth(1, head(fs))).to_string() == k)) {
        true
    } else {
        xa_air_sbb_has_kind_p(tail(fs), k)
    }
}

/// Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
/// Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
// local
fn xa_air_sbb_match_cap(cblk: Val, blkidx: Val, valtbl: Val, need_sb_p: Val) -> Val {
    let insts = xa_air_blk_insts(cblk);
    let tm = xa_air_blk_term(cblk);
    if ((!(insts.len() == 4)) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let i2 = insts[2];
        let i3 = insts[3];
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        let d0 = xa_air_inst_dsts(i0);
        let d1 = xa_air_inst_dsts(i1);
        let d2 = xa_air_inst_dsts(i2);
        let d3 = xa_air_inst_dsts(i3);
        let tas = xa_air_term_args(tm);
        if (!((xa_air_inst_op(i0).to_string() == "l.load") &&
            (xa_air_inst_op(i1).to_string() == "l.load") &&
            (xa_air_inst_op(i2).to_string() == "l.add") &&
            (xa_air_inst_op(i3).to_string() == "l.ule") &&
            pairp(d0) &&
            pairp(d1) &&
            pairp(d2) &&
            pairp(d3) &&
            (xa_list_len(a0) == 3) &&
            (xa_list_len(a1) == 3) &&
            (xa_list_len(a2) == 2) &&
            (xa_list_len(a3) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, a0))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, a1))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a0)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a1)) == 11) &&
            (xa_air_v_op_arg1(nth(1, a0)) == xa_air_v_op_arg1(nth(1, a1))) &&
            ((!al_truthy(&(need_sb_p))) ||
                al_truthy(&(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(nth(1, a0)), valtbl)))) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == xa_air_v_dst_name(head(d0))) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(nth(1, a2))) &&
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a3)) == xa_air_v_dst_name(head(d2))) &&
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a3)) == xa_air_v_dst_name(head(d1))) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(d3))) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none())) {
            None
        } else {
            let fid = blkidx.get(xa_air_v_op_arg1(nth(1, tas)));
            let a = xa_air_v_op_arg1(nth(1, a2));
            if ((!fid.is_none()) && (a >= 1) && (a <= 8)) {
                vec![
                    xa_air_blk_id(cblk),
                    xa_air_v_op_arg1(nth(1, a0)),
                    xa_air_v_dst_name(head(d0)),
                    xa_air_v_dst_name(head(d1)),
                    a,
                    fid,
                    xa_air_v_op_arg1(nth(2, tas)),
                    xa_air_v_dst_name(head(d2)),
                    xa_air_v_dst_name(head(d3))
                ]
            } else {
                None
            }
        }
    }
}

/// True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
// local
fn xa_air_sbb_imm_str_p(v: Val, valtbl: Val) -> Val {
    xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(v, valtbl))
}

/// True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
// local
fn xa_air_sbb_uses_none_p(as_: Val, forbid: Val) -> Val {
    if as_.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        forbid.contains_key(xa_air_v_op_arg1(head(as_)))) {
        None
    } else {
        xa_air_sbb_uses_none_p(tail(as_), forbid)
    }
}

/// Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
/// or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
// local
fn xa_air_sbb_match_fast(fblk: Val, cap: Val, blkidx: Val, valtbl: Val, extra_forb: Val) -> Val {
    let sb = cap[1];
    let ln = cap[2];
    let f0 = (if extra_forb.is_none() { HashMap::new() } else { extra_forb });
    let forb = map_put(map_put(map_put(map_put(map_put(f0, sb, true), ln, true), cap[3], true), cap[7], true), cap[8], true);
    let insts = xa_air_blk_insts(fblk);
    let n = insts.len();
    let tm = xa_air_blk_term(fblk);
    if ((n < 3) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "jump"))) {
        None
    } else {
        let sx = al_vec_ref(insts, al_wrap((n - 3)));
        let ad = al_vec_ref(insts, al_wrap((n - 2)));
        let st = al_vec_ref(insts, al_wrap((n - 1)));
        let sxa = xa_air_inst_args(sx);
        let ada = xa_air_inst_args(ad);
        let sta = xa_air_inst_args(st);
        let add = xa_air_inst_dsts(ad);
        let tas = xa_air_term_args(tm);
        let jref = if (pairp(tas) && tail(tas).is_none() && al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))) {
            head(tas)
        } else {
            None
        };
        let jargs = (if jref.is_none() { None } else { xa_air_v_op_arg2(jref) });
        let jn = xa_list_len(jargs);
        if (!((xa_air_inst_op(sx).to_string() == "l.storex") &&
            (xa_list_len(sxa) == 6) &&
            al_eq(xa_air_v_op_tag(nth(1, sxa)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, sxa)) == sb) &&
            al_eq(xa_air_v_op_tag(nth(2, sxa)), sym("var")) &&
            (xa_air_v_op_arg1(nth(2, sxa)) == ln) &&
            al_eq(xa_air_v_op_tag(nth(3, sxa)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, sxa)) == 1) &&
            al_eq(xa_air_v_op_tag(nth(4, sxa)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(4, sxa)) == 19) &&
            al_truthy(&(xa_air_sbb_uses_none_p(vec![nth(5, sxa)], forb))) &&
            (xa_air_inst_op(ad).to_string() == "l.add") &&
            pairp(add) &&
            (xa_list_len(ada) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, ada)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ada)) == ln) &&
            al_eq(xa_air_v_op_tag(nth(1, ada)), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(nth(1, ada))) &&
            (xa_air_inst_op(st).to_string() == "l.store") &&
            (xa_list_len(sta) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, sta)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, sta))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, sta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, sta)) == sb) &&
            al_eq(xa_air_v_op_tag(nth(2, sta)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, sta)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(3, sta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(3, sta)) == xa_air_v_dst_name(head(add))) &&
            (!jref.is_none()) &&
            ((jn == 1) || (jn == 2)) &&
            al_eq(xa_air_v_op_tag(nth(0, jargs)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, jargs)) == sb) &&
            ((jn == 1) ||
                (al_eq(xa_air_v_op_tag(nth(1, jargs)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, jargs)) == 1))) &&
            al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 3)), forb, valtbl))))) {
            None
        } else {
            let jid = blkidx.get(xa_air_v_op_arg1(jref));
            let w = xa_air_v_op_arg1(nth(1, ada));
            if ((!jid.is_none()) && (w >= 1) && (w <= 8)) {
                vec![
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 3)), None)),
                    sx,
                    w,
                    jid,
                    (jn == 2),
                    tm,
                    xa_air_v_dst_name(head(add))
                ]
            } else {
                None
            }
        }
    }
}

/// True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
/// that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
// local
fn xa_air_sbb_pure_slice_p(insts: Vec<Val>, i: i64, n: i64, forbid: Val, valtbl: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ok_op = (if ((op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.mul") ||
            (op == "l.and") ||
            (op == "l.or") ||
            (op == "l.xor") ||
            (op == "l.shl") ||
            (op == "l.shr") ||
            (op == "l.sar") ||
            (op == "l.zext") ||
            (op == "l.sext") ||
            (op == "l.trunc") ||
            (op == "l.bswap") ||
            (op == "l.val.bits") ||
            (op == "l.fix.word") ||
            (op == "h.const")) { true } else { (if ((op == "l.loadx") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile"))))) &&
            al_truthy(&(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(nth(1, as_)), valtbl)))) { true } else { None }) });
        if (al_truthy(&(ok_op)) && al_truthy(&(xa_air_sbb_uses_none_p(as_, forbid)))) {
            xa_air_sbb_pure_slice_p(insts, al_wrap((i + 1)), n, forbid, valtbl)
        } else {
            None
        }
    }
}

/// Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
/// to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
// local
fn xa_air_sbb_match_join(jblk: Val, pwf_p: Val, blkidx: Val, valtbl: Val, extra_forb: Val) -> Val {
    let ps = xa_air_blk_params(jblk);
    let insts = xa_air_blk_insts(jblk);
    let n = insts.len();
    let tm = xa_air_blk_term(jblk);
    if (tm.is_none() || (!(xa_list_len(ps) == (if al_truthy(&(pwf_p)) { 2 } else { 1 })))) {
        None
    } else {
        let sb_p = xa_air_v_dst_name(nth(0, ps));
        let pwf_nm = (if al_truthy(&(pwf_p)) { xa_air_v_dst_name(nth(1, ps)) } else { None });
        let f0 = (if extra_forb.is_none() { HashMap::new() } else { extra_forb });
        let forb = if pwf_nm.is_none() {
            map_put(f0, sb_p, true)
        } else {
            map_put(map_put(f0, sb_p, true), pwf_nm, true)
        };
        let top = xa_air_term_op(tm).to_string();
        let tas = xa_air_term_args(tm);
        if (al_truthy(&(pwf_p)) &&
            (top == "br") &&
            (n >= 1) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none()) {
            let last = al_vec_ref(insts, al_wrap((n - 1)));
            let la = xa_air_inst_args(last);
            let ld = xa_air_inst_dsts(last);
            let c2id = blkidx.get(xa_air_v_op_arg1(nth(2, tas)));
            if ((!c2id.is_none()) &&
                (xa_air_inst_op(last).to_string() == "l.eq") &&
                pairp(ld) &&
                (xa_air_v_dst_name(head(ld)) == xa_air_v_op_arg1(nth(0, tas))) &&
                (xa_list_len(la) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, la)) == pwf_nm) &&
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, la)) == 0) &&
                al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 1)), forb, valtbl)))) {
                vec![
                    xa_air_blk_id(jblk),
                    sb_p,
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None)),
                    c2id,
                    xa_air_v_dst_name(head(ld)),
                    pwf_nm
                ]
            } else {
                None
            }
        } else if ((top == "jump") &&
            (xa_list_len(tas) == 1) &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) &&
            xa_air_v_op_arg2(head(tas)).is_none() &&
            al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, n, forb, valtbl)))) {
            let c2id = blkidx.get(xa_air_v_op_arg1(head(tas)));
            if c2id.is_none() {
                None
            } else {
                vec![
                    xa_air_blk_id(jblk),
                    sb_p,
                    reverse(xa_air_opt_gvn_prefix(insts, 0, n, None)),
                    c2id,
                    None,
                    pwf_nm
                ]
            }
        } else {
            None
        }
    }
}

/// Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
// local
fn xa_air_sbb_chain(cid: Val, exp_sb: Val, blocks: Val, blkidx: Val, pred_cnt: Val, valtbl: Val, cforb: Val, seen: Val, rem: i64, acc: Val) -> Val {
    if ((rem <= 0) || seen.contains_key(cid)) {
        reverse(acc)
    } else {
        let cap = xa_air_sbb_match_cap(al_vec_ref(blocks, cid), blkidx, valtbl, exp_sb.is_none());
        if (cap.is_none() || ((!exp_sb.is_none()) && (!(cap[1] == exp_sb)))) {
            reverse(acc)
        } else {
            let fid = cap[5];
            let cf1 = map_put(map_put((if cforb.is_none() { HashMap::new() } else { cforb }), cap[7], true), cap[8], true);
            let cf2 = (if exp_sb.is_none() { cf1 } else { map_put(map_put(cf1, cap[2], true), cap[3], true) });
            let fst = if (pred_cnt.get(fid) == 1) {
                xa_air_sbb_match_fast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2)
            } else {
                None
            };
            if fst.is_none() {
                reverse(acc)
            } else {
                let jid = fst[3];
                let cf3 = map_put(cf2, fst[6], true);
                let jn = if (rem > 1) {
                    xa_air_sbb_match_join(al_vec_ref(blocks, jid), fst[4], blkidx, valtbl, cf3)
                } else {
                    None
                };
                if jn.is_none() {
                    reverse(cons(vec![cap, fst, None], acc))
                } else {
                    let c2 = nth(3, jn);
                    if (xa_air_sbb_match_cap(al_vec_ref(blocks, c2), blkidx, valtbl, None)).is_none() {
                        reverse(cons(vec![cap, fst, None], acc))
                    } else {
                        xa_air_sbb_chain(c2, nth(1, jn), blocks, blkidx, pred_cnt, valtbl, cf3, map_put(seen, cid, true), al_wrap((rem - 1)), cons(vec![cap, fst, jn], acc))
                    }
                }
            }
        }
    }
}

/// Add all defs from instruction list `is` into set `m`.
// local
fn xa_air_sbb_add_defs(is: Val, m: Val) -> Val {
    if is.is_none() {
        m
    } else {
        let ds = xa_air_inst_dsts(head(is));
        xa_air_sbb_add_defs(tail(is), (if pairp(ds) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

/// Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
/// before `J_k`) and internal defined SSA vars of chain `ch`.
// local
fn xa_air_sbb_add_cold(blk: Val, blkidx: Val, bset: Val, depth: i64) -> Val {
    if ((depth <= 0) || blk.is_none()) {
        bset
    } else {
        let id = xa_air_blk_id(blk);
        if bset.contains_key(id) {
            bset
        } else {
            let b1 = map_put(bset, id, true);
            let tm = xa_air_blk_term(blk);
            let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if (((op == "jump") || (op == "br")) && pairp(tas)) {
                xa_air_sbb_add_cold_refs(tas, blkidx, b1, al_wrap((depth - 1)))
            } else {
                b1
            }
        }
    }
}

// local
fn xa_air_sbb_add_cold_refs(tas: Val, blkidx: Val, bset: Val, depth: i64) -> Val {
    if tas.is_none() {
        bset
    } else {
        let a = head(tas);
        let tid = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { blkidx.get(xa_air_v_op_arg1(a)) } else { None });
        xa_air_sbb_add_cold_refs(tail(tas), blkidx, (if (tid.is_none() || bset.contains_key(tid)) { bset } else { map_put(bset, tid, true) }), depth)
    }
}

// local
fn xa_air_sbb_chain_sets(ch: Val, blocks: Val, blkidx: Val, bset: Val, dset: Val, first_p: Val) -> Val {
    if ch.is_none() {
        cons(bset, dset)
    } else {
        let e = head(ch);
        let cap = nth(0, e);
        let fst = nth(1, e);
        let jn = nth(2, e);
        let b1 = map_put(bset, cap[5], true);
        let d0 = map_put(map_put(map_put(dset, fst[6], true), cap[7], true), cap[8], true);
        let d0b = (if al_truthy(&(first_p)) { d0 } else { map_put(map_put(d0, cap[2], true), cap[3], true) });
        let d1 = xa_air_sbb_add_defs(fst[0], d0b);
        if (jn.is_none() || tail(ch).is_none()) {
            xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b1, d1, None)
        } else {
            let jid = nth(0, jn);
            let jblk = al_vec_ref(blocks, jid);
            let jtm = xa_air_blk_term(jblk);
            let jtas = (if jtm.is_none() { None } else { xa_air_term_args(jtm) });
            let pwf_id = if ((xa_air_term_op(jtm).to_string() == "br") &&
                    (xa_list_len(jtas) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, jtas)), sym("blk-ref"))) {
                blkidx.get(xa_air_v_op_arg1(nth(1, jtas)))
            } else {
                None
            };
            let c2 = nth(0, head(tail(ch)));
            let c2id = c2[0];
            let g2id = blkidx.get(c2[6]);
            let b2 = map_put(map_put(b1, jid, true), c2id, true);
            let b3 = (if g2id.is_none() { b2 } else { map_put(b2, g2id, true) });
            let b4 = if pwf_id.is_none() {
                b3
            } else {
                xa_air_sbb_add_cold(al_vec_ref(blocks, pwf_id), blkidx, b3, 2)
            };
            let peq = nth(4, jn);
            let pnm = nth(5, jn);
            let d1b = map_put(d1, nth(1, jn), true);
            let d1c = (if pnm.is_none() { d1b } else { map_put(d1b, pnm, true) });
            let d2 = xa_air_sbb_add_defs(nth(2, jn), (if peq.is_none() { d1c } else { map_put(d1c, peq, true) }));
            xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b4, d2, None)
        }
    }
}

/// Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
// local
fn xa_air_sbb_clone_insts(is: Val, pfx: Val, vm: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if is.is_none() {
        vec![acc, vm, taken]
    } else {
        let ins = head(is);
        let ds = xa_air_inst_dsts(ins);
        let nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vm, None);
        let has_d = (pairp(ds) && tail(ds).is_none());
        let onm = (if al_truthy(&(has_d)) { xa_air_v_dst_name(head(ds)) } else { None });
        let nnm = if al_truthy(&(has_d)) {
            xa_air_opt_loop_fresh_blk(concat(pfx, onm), "_", 0, valtbl, taken)
        } else {
            None
        };
        let tk1 = (if al_truthy(&(has_d)) { map_put(taken, nnm, true) } else { taken });
        let nds = (if al_truthy(&(has_d)) { vec![vec![nnm, xa_air_v_dst_type(head(ds))]] } else { ds });
        let nins = xa_air_mk_inst(
            nds,
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_sbb_clone_insts(tail(is), pfx, (if al_truthy(&(has_d)) { map_put(vm, onm, vec![sym("var"), nnm]) } else { vm }), valtbl, tk1, cons(nins, acc))
    }
}

/// Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
// local
fn xa_air_sbb_build_body(ch: Val, sb: Val, ln: Val, off: i64, need: i64, pfx: Val, vm: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    let e = head(ch);
    let cap = nth(0, e);
    let fst = nth(1, e);
    let jn = nth(2, e);
    let cl1 = xa_air_sbb_clone_insts(fst[0], pfx, vm, valtbl, taken, acc);
    let vm1 = nth(1, cl1);
    let tk1 = nth(2, cl1);
    let sx = fst[1];
    let sxa = xa_air_inst_args(sx);
    let vop = head(xa_air_opt_subst_ops(vec![nth(5, sxa)], vm1, None));
    let nsx = xa_air_mk_inst(
        None,
        "l.storex",
        vec![
            nth(0, sxa),
            vec![sym("var"), sb],
            vec![sym("var"), ln],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), al_wrap((19 + off))],
            vop
        ],
        xa_air_inst_facts(sx),
        xa_air_inst_src(sx),
        xa_air_inst_attrs(sx)
    );
    let a = cap[4];
    let w = fst[2];
    let need1 = {
        let c = al_wrap((off + a));
        if (c > need) {
            c
        } else {
            need
        }
    };
    let off1 = al_wrap((off + w));
    let acc1 = cons(nsx, nth(0, cl1));
    if tail(ch).is_none() {
        let ln_end = xa_air_opt_loop_fresh_blk(concat(pfx, "ln_end"), "_", 0, valtbl, tk1);
        let tk2 = map_put(tk1, ln_end, true);
        let iad = xa_air_mk_inst(
            vec![vec![ln_end, "i64"]],
            "l.add",
            vec![vec![sym("var"), ln], vec![sym("imm-i"), off1]],
            None,
            None,
            None
        );
        let ist = xa_air_mk_inst(
            None,
            "l.store",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), sb],
                vec![sym("imm-i"), 3],
                vec![sym("var"), ln_end]
            ],
            None,
            None,
            None
        );
        let ltm = fst[5];
        let jref = head(xa_air_term_args(ltm));
        let njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(jref), vm1, None);
        let ntm = xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), xa_air_v_op_arg1(jref), njargs]],
            xa_air_term_src(ltm),
            xa_air_term_attrs(ltm)
        );
        vec![cons(ist, cons(iad, acc1)), off1, need1, ntm, tk2]
    } else {
        let vm2 = map_put(vm1, nth(1, jn), vec![sym("var"), sb]);
        let cl2 = xa_air_sbb_clone_insts(nth(2, jn), pfx, vm2, valtbl, tk1, acc1);
        xa_air_sbb_build_body(tail(ch), sb, ln, off1, need1, pfx, nth(1, cl2), valtbl, nth(2, cl2), nth(0, cl2))
    }
}

/// Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
// local
fn xa_air_sbb_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, valtbl: Val, taken: Val, skip_m: Val, edits: Val, extra: Val, seq: i64) -> Val {
    if (b >= nb) {
        vec![edits, reverse(extra)]
    } else if skip_m.contains_key(b) {
        xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
    } else {
        let ch = xa_air_sbb_chain(b, None, blocks, blkidx, pred_cnt, valtbl, None, HashMap::new(), 16, None);
        if (xa_list_len(ch) < 2) {
            xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
        } else {
            let last_jid = (nth(1, head(reverse(ch))))[3];
            let sets = xa_air_sbb_chain_sets(ch, blocks, blkidx, map_put(HashMap::new(), b, true), HashMap::new(), true);
            let bset = map_del(head(sets), last_jid);
            if (!(al_truthy(&(xa_air_sbb_no_escape_p(blocks, 0, nb, bset, tail(sets)))))) {
                xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
            } else {
                let c0 = nth(0, head(ch));
                let sb = c0[1];
                let ln = c0[2];
                let cp = c0[3];
                let cblk = al_vec_ref(blocks, b);
                let cinsts = xa_air_blk_insts(cblk);
                let pfx = concat(xa_air_opt_loop_fresh_blk("sbb", "_", seq, valtbl, taken), "_");
                let bf_nm = xa_air_opt_loop_fresh_blk("sbb_f", "", seq, blkidx, taken);
                let bs_nm = xa_air_opt_loop_fresh_blk("sbb_s", "", seq, blkidx, map_put(taken, bf_nm, true));
                let tk2 = map_put(map_put(taken, bf_nm, true), bs_nm, true);
                let bd = xa_air_sbb_build_body(ch, sb, ln, 0, 0, pfx, HashMap::new(), valtbl, tk2, None);
                let need = bd[2];
                let tk3 = bd[4];
                let le_nm = xa_air_opt_loop_fresh_blk(concat(pfx, "le"), "_", 0, valtbl, tk3);
                let rm_nm = xa_air_opt_loop_fresh_blk(concat(pfx, "rm"), "_", 0, valtbl, map_put(tk3, le_nm, true));
                let ok_nm = xa_air_opt_loop_fresh_blk(
                    concat(pfx, "ok"),
                    "_",
                    0,
                    valtbl,
                    map_put(map_put(tk3, le_nm, true), rm_nm, true)
                );
                let c1_nm = xa_air_opt_loop_fresh_blk(
                    "sbb_c",
                    "",
                    seq,
                    blkidx,
                    map_put(map_put(map_put(tk3, le_nm, true), rm_nm, true), ok_nm, true)
                );
                let tk4 = map_put(map_put(map_put(map_put(tk3, le_nm, true), rm_nm, true), ok_nm, true), c1_nm, true);
                let nc_insts = xa_air_list_to_vec(
                    vec![
                        cinsts[0],
                        cinsts[1],
                        xa_air_mk_inst(
                            vec![vec![le_nm, "b1"]],
                            "l.ule",
                            vec![vec![sym("var"), ln], vec![sym("var"), cp]],
                            None,
                            None,
                            None
                        )
                    ]
                );
                let nc_blk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(cblk),
                    xa_air_blk_params(cblk),
                    nc_insts,
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), le_nm], vec![sym("blk-ref"), c1_nm, None], vec![sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(cblk)
                );
                let c1_blk = xa_air_mk_blk(
                    -1,
                    c1_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![rm_nm, "i64"]],
                                "l.sub",
                                vec![vec![sym("var"), cp], vec![sym("var"), ln]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![ok_nm, "b1"]],
                                "l.ule",
                                vec![vec![sym("imm-i"), need], vec![sym("var"), rm_nm]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), ok_nm], vec![sym("blk-ref"), bf_nm, None], vec![sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bf_blk = xa_air_mk_blk(-1, bf_nm, None, xa_air_list_to_vec(reverse(bd[0])), bd[3], None);
                let bs_blk = xa_air_mk_blk(
                    -1,
                    bs_nm,
                    None,
                    xa_air_list_to_vec(vec![cinsts[2], cinsts[3]]),
                    xa_air_blk_term(cblk),
                    vec!["cold"]
                );
                let skip1 = xa_air_sbb_mark_chain(ch, skip_m);
                xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, tk4, skip1, map_put(edits, b, nc_blk), cons(bs_blk, cons(bf_blk, cons(c1_blk, extra))), al_wrap((seq + 1)))
            }
        }
    }
}

// local
fn xa_air_sbb_mark_chain(ch: Val, m: Val) -> Val {
    if ch.is_none() {
        m
    } else {
        xa_air_sbb_mark_chain(tail(ch), map_put(m, (nth(0, head(ch)))[0], true))
    }
}

/// Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
pub fn xa_air_opt_sb_batch_fn(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 6) ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "opt-size"))) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_))))) {
        xa_air_opt_sar3_cancel_fn(fn_)
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let res = xa_air_sbb_scan(blocks, 0, nb, blkidx, pred_cnt, valtbl, HashMap::new(), HashMap::new(), HashMap::new(), None, 0);
        let edits = nth(0, res);
        let extra = nth(1, res);
        if extra.is_none() {
            xa_air_opt_sar3_cancel_fn(fn_)
        } else {
            let merged = xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None);
            xa_air_opt_sar3_cancel_fn(xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(merged, 0, nb, extra, None))))
        }
    }
}

/// Build a 3-site PWF chain AIR-L fixture whose intermediate join `j1` loads `(len-of vj1)` so chain fusion clones it.
// local
fn xa_air_opt_r496_pwf_src() -> Val {
    concat("(air-module r496_pwf (func f ((v0 val ((kind u8-vec))) (x val (fix))) -> (val) (attrs (effects read write alloc move hp trap div) loop-opt)\n", "  (block h1 ((v0 val ((kind u8-vec))) (x val (fix)))\n", "    (= (sb1 i64) (l.tc.load (type i64) (sym sandbox))) (= (c1 b1) (l.ne sb1 (i 2))) (br c1 w1 f1))\n", "  (block w1 () (= (b1 i64) (l.val.bits v0)) (= (o1 i64) (l.sub b1 (i 5)))\n", "    (= (ow1 i64) (call.rt (sym rt_w1d_vec_writable) o1)) (= (wc1 b1) (l.ne ow1 (i 0))) (br wc1 p1 f1))\n", "  (block p1 () (= (z1 i8) (l.trunc (type i8) (i 1))) (l.store (type i8) v0 (i 11) z1) (jump j1 v0))\n", "  (block f1 () (attrs cold) (= (r1 val) (call.rt (sym rt_fbip_u8_vec_set) v0 (i 0) x)) (jump j1 r1))\n", "  (block j1 ((vj1 val)) (= (ln1 i64) (l.load (type i64) vj1 (i 3)) (facts (len-of vj1)))\n", "    (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) (= (c2 b1) (l.ne sb2 (i 2))) (br c2 w2 f2))\n", "  (block w2 () (= (b2 i64) (l.val.bits vj1)) (= (o2 i64) (l.sub b2 (i 5)))\n", "    (= (ow2 i64) (call.rt (sym rt_w1d_vec_writable) o2)) (= (wc2 b1) (l.ne ow2 (i 0))) (br wc2 p2 f2))\n", "  (block p2 () (= (t2 i8) (l.trunc (type i8) ln1)) (l.store (type i8) vj1 (i 12) t2) (jump j2 vj1))\n", "  (block f2 () (attrs cold) (= (r2 val) (call.rt (sym rt_fbip_u8_vec_set) vj1 (i 8) x)) (jump j2 r2))\n", "  (block j2 ((vj2 val)) (= (sb3 i64) (l.tc.load (type i64) (sym sandbox))) (= (c3 b1) (l.ne sb3 (i 2))) (br c3 w3 f3))\n", "  (block w3 () (= (b3 i64) (l.val.bits vj2)) (= (o3 i64) (l.sub b3 (i 5)))\n", "    (= (ow3 i64) (call.rt (sym rt_w1d_vec_writable) o3)) (= (wc3 b1) (l.ne ow3 (i 0))) (br wc3 p3 f3))\n", "  (block p3 () (= (z3 i8) (l.trunc (type i8) (i 3))) (l.store (type i8) vj2 (i 13) z3) (jump j3 vj2))\n", "  (block f3 () (attrs cold) (= (r3 val) (call.rt (sym rt_fbip_u8_vec_set) vj2 (i 16) x)) (jump j3 r3))\n", "  (block j3 ((vj3 val)) (ret vj3))))\n")
}

/// True when every instruction `len-of` fact in `blocks[b..nb)` references a value present in `vt` and none names `bad`.
// local
fn xa_air_opt_r496_inst_lenof_ok_p(blocks: Val, b: Val, nb: Val, vt: Val, bad: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let ok = xa_air_opt_r496_insts_lenof_ok_p(insts, 0, insts.len(), vt, bad);
        if al_truthy(&(ok)) {
            xa_air_opt_r496_inst_lenof_ok_p(blocks, al_wrap((b + 1)), nb, vt, bad)
        } else {
            None
        }
    }
}

/// Inner loop for `xa-air-opt-r496-inst-lenof-ok-p`.
// local
fn xa_air_opt_r496_insts_lenof_ok_p(insts: Val, i: Val, n: Val, vt: Val, bad: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let fs = xa_air_inst_facts(al_vec_ref(insts, i));
        if al_truthy(&(xa_air_opt_r496_facts_ok_p(fs, vt, bad))) {
            xa_air_opt_r496_insts_lenof_ok_p(insts, al_wrap((i + 1)), n, vt, bad)
        } else {
            None
        }
    }
}

/// True when no `("len-of" v)` in `fs` is absent from `vt` or equals `bad`.
// local
fn xa_air_opt_r496_facts_ok_p(fs: Val, vt: Val, bad: Val) -> Val {
    if fs.is_none() {
        true
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "len-of") && pairp(tail(head(fs)))) {
        let vn = (nth(1, head(fs))).to_string();
        if ((vn == bad) || vt.get(vn).is_none()) {
            None
        } else {
            xa_air_opt_r496_facts_ok_p(tail(fs), vt, bad)
        }
    } else {
        xa_air_opt_r496_facts_ok_p(tail(fs), vt, bad)
    }
}

/// Regressions for 05712de25 AIR passes: (1) dom-prop must not alias raw-struct `vec` across `rt_b_vec_set` into `s104:`/`vl:`,
/// and (2) PWF straight-line store-chain fusion must rewrite `(len-of vj1)` facts on cloned instructions to `v0`.
pub fn xa_air_opt_r496_selftest() -> Val {
    let s_dp = concat("(air-module r496_dp (func f ((v val ((kind vec))) (k val (fix)) (x val)) -> (i64)\n", "  (attrs (effects write alloc trap) loop-opt)\n", "  (block e ((v val ((kind vec))) (k val (fix)) (x val))\n", "    (= (v2 val) (call.rt (sym rt_b_vec_set) v k x))\n", "    (= (h2 i64) (l.load (type i64) v2 (i -5))) (= (sub2 i64) (l.and h2 (i 248)))\n", "    (= (c b1) (l.eq sub2 (i 104))) (br c ok bad))\n", "  (block ok () (= (l2 i64) (l.load (type i64) v2 (i 3))) (= (l1 i64) (l.load (type i64) v (i 3)))\n", "    (= (sum i64) (l.add l2 l1)) (ret sum))\n", "  (block bad () (attrs cold) (ret (i 0)))))\n");
    let p_dp = xa_air_parse_str(s_dp);
    let f_dp = if al_truthy(&(xa_air_err_p(p_dp))) {
        None
    } else {
        xa_air_opt_l_dom_prop_fn(head(xa_air_mod_funcs(tail(p_dp))))
    };
    let dp_ok = ((!f_dp.is_none()) && (xa_air_opt_st_count_op(f_dp, "l.load") == 3));
    let p_pw = xa_air_parse_str(xa_air_opt_r496_pwf_src());
    let m_pw = (if al_truthy(&(xa_air_err_p(p_pw))) { None } else { tail(p_pw) });
    let f_pw0 = (if m_pw.is_none() { None } else { head(xa_air_mod_funcs(m_pw)) });
    let f_pw = if f_pw0.is_none() {
        None
    } else {
        xa_air_pwf_run(f_pw0, xa_air_fn_blocks(f_pw0), xa_air_fn_blocks(f_pw0).len(), HashMap::new())
    };
    let p1_blk = (if f_pw.is_none() { None } else { xa_air_opt_st_blk_named_like(f_pw, "p1") });
    let vr_pw = if f_pw.is_none() {
        None
    } else {
        xa_air_verify_mod_opts(xa_air_mk_mod("r496_pwf", None, vec![f_pw], None), true)
    };
    let pw_ok = if (!f_pw.is_none()) {
        if (!p1_blk.is_none()) {
            if (xa_air_blk_insts(p1_blk).len() >= 4) {
                if al_truthy(&(xa_air_opt_r496_inst_lenof_ok_p(vec![p1_blk], 0, 1, xa_air_fn_valtbl(f_pw), "vj1"))) {
                    ((!vr_pw.is_none()) && (!head(vr_pw).is_none()))
                } else {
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
    let pst = map_put(map_put(map_put(map_put(HashMap::new(), "v0", cons(sym("f64"), "p0")), "v1", cons(sym("f64"), "p1")), "v2", cons(sym("f64"), "p0")), "v3", cons(sym("f64"), None));
    let pl2 = vec![cons(0, "a"), cons(1, "b")];
    let pl1 = vec![cons(0, "a")];
    let ptw_prov_ok = if al_truthy(&(xa_air_ptw_call_args_ok_p(
            pl2,
            vec![vec![sym("var"), "v0"], vec![sym("var"), "v1"]],
            pst,
            sym("f64")
        ))) {
        if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                pl2,
                vec![vec![sym("var"), "v0"], vec![sym("var"), "v2"]],
                pst,
                sym("f64")
            ))))) {
            if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                    pl2,
                    vec![vec![sym("var"), "v0"], vec![sym("var"), "v3"]],
                    pst,
                    sym("f64")
                ))))) {
                if al_truthy(&(xa_air_ptw_call_args_ok_p(pl1, vec![vec![sym("var"), "v3"]], pst, sym("f64")))) {
                    (
                        (xa_air_ptw_meet_val(cons(sym("f64"), "p0"), cons(sym("f64"), "p1")) == cons(sym("f64"), None)) &&
                        (xa_air_ptw_meet_val(cons(sym("f64"), "p0"), cons(sym("f64"), "p0")) == cons(sym("f64"), "p0"))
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
    };
    let s_rg = concat("(air-module c3_sl_retguard\n", "  (func lp_any ((x val) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val) (n i64)) (jump (h x n)))\n", "    (block h ((px val) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (n i64)) (tailcall (sym lp_any) v n (attr ret-guard \"fix\")))))\n");
    let p_rg = xa_air_parse_str(s_rg);
    let fns_rg = if al_truthy(&(xa_air_err_p(p_rg))) {
        None
    } else {
        xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(tail(p_rg)))
    };
    let fc_rg = (if fns_rg.is_none() { None } else { xa_air_opt_st_find_fn_loop(fns_rg, "caller") });
    let vr_rg = if fns_rg.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("c3_sl_retguard", None, fns_rg, None))
    };
    let rg_ok = (
        (!fc_rg.is_none()) &&
        (
            (!vr_rg.is_none()) &&
            ((!head(vr_rg).is_none()) && (xa_air_opt_st_count_callee(fc_rg, "lp_any") == 1))
        )
    );
    append(
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check(dp_ok, "r496-dp-raw-vec-set-no-vl-cse"),
                xa_air_opt_licm_st_check(pw_ok, "r496-pwf-chain-lenof-fact-subst"),
                xa_air_opt_licm_st_check(ptw_prov_ok, "ptw-provenance-alias-guard"),
                xa_air_opt_licm_st_check(rg_ok, "c3-sl-loop-retguard-fix-kept"),
                xa_air_opt_licm_st_check(xa_air_opt_r2_st_guards_p(), "r2-trm-width-and-r3-sink-refine")
            ],
            None
        ),
        xa_air_opt_l_c3_selftest()
    )
}

