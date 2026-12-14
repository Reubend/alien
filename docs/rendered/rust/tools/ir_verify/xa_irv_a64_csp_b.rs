// [Alien pure view (rust) | 150 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Leader flags of v[i, n): index 0, every label and every instruction after a branch, return or trap.
// local
fn xav_a64_csp_leaders(v: Vec<Val>, i: i64, n: i64, prev_br: bool, acc: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        reverse(acc)
    } else {
        let ld = if (i == 0) {
            true
        } else {
            (if al_truthy(&(prev_br)) { prev_br } else { al_eq(head(al_at(v, i)), sym("lbl")) })
        };
        xav_a64_csp_leaders(v, al_wrap((i + 1)), n, xav_a64_csp_br_p(al_at(v, i)), (if al_truthy(&(ld)) { cons(i, acc) } else { acc }))
    }
}

/// Machine CFG of `v`: `(vec starts ends block-of-index succs preds refs)` over the basic blocks starting at the leaders
/// (successors: fallthrough, local branch targets, and for `br` the arm labels of its jump table among the entry's
/// manifests `jl`, xav-a64-csp-br-table); `refs` is the set of every atom an instruction operand or a jump table names
/// (the labels a block without predecessors may still be entered through).
// local
fn xav_a64_csp_cfg(v: Vec<Val>, jl: Val) -> Vec<Val> {
    let n = v.len();
    let sv = apply(vec, xav_a64_csp_leaders(v, 0, n, None, None));
    let nb = sv.len();
    let ev = apply(vec, xav_a64_csp_ends(sv, 1, nb, n, None));
    let bo = xav_a64_csp_range_vec(xav_a64_csp_blk_ranges(sv, ev, al_wrap((nb - 1)), None), n);
    let lm = xav_a64_csp_lbl_map(v, 0, n, HashMap::new());
    let su = apply(vec, xav_a64_csp_succ_list(v, sv, ev, bo, lm, jl, 0, nb, None));
    vec![
        sv,
        ev,
        bo,
        su,
        apply(vec, xav_a64_csp_map_list(xav_a64_csp_preds(su, 0, nb, HashMap::new()), al_wrap((nb - 1)), None, None)),
        xav_a64_csp_atoms(jl, xav_a64_csp_op_atoms(v, 0, n, HashMap::new()))
    ]
}

/// `m` with every atom of the operands of the non-label instructions of v[i, n).
// local
fn xav_a64_csp_op_atoms(v: Vec<Val>, i: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else if al_eq(head(al_at(v, i)), sym("lbl")) {
        xav_a64_csp_op_atoms(v, al_wrap((i + 1)), n, m)
    } else {
        xav_a64_csp_op_atoms(v, al_wrap((i + 1)), n, xav_a64_csp_atoms(tail(al_at(v, i)), m))
    }
}

/// `m` with every string and fixnum atom of the tree `x`.
// local
fn xav_a64_csp_atoms(x: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (stringp(x) || al_truthy(&(fixnump(x)))) {
        map_put(m, x, true)
    } else if pairp(x) {
        xav_a64_csp_atoms(tail(x), xav_a64_csp_atoms(head(x), m))
    } else {
        m
    }
}

/// Block end indices (exclusive): the next leader, `n` for the last block.
// local
fn xav_a64_csp_ends(sv: Vec<Val>, i: i64, nb: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i > nb) {
        reverse(acc)
    } else {
        xav_a64_csp_ends(sv, al_wrap((i + 1)), nb, n, cons((if (i < nb) { al_at(sv, i) } else { n }), acc))
    }
}

/// Ascending `(start end bid)` ranges of the blocks 0 .. `b`, onto `acc` (for the block-of-index vector).
// local
fn xav_a64_csp_blk_ranges(sv: Vec<Val>, ev: Vec<Val>, b: i64, acc: Vec<Val>) -> Vec<Val> {
    if (b < 0) {
        acc
    } else {
        xav_a64_csp_blk_ranges(sv, ev, al_wrap((b - 1)), cons(vec![al_at(sv, b), al_at(ev, b), b], acc))
    }
}

/// Successor lists of blocks [b, nb).
// local
fn xav_a64_csp_succ_list(v: Vec<Val>, sv: Vec<Val>, ev: Vec<Val>, bo: Vec<Val>, lm: HashMap<Val, Val>, jl: Val, b: i64, nb: i64, acc: Vec<Val>) -> Vec<Val> {
    if (b >= nb) {
        reverse(acc)
    } else {
        let li = al_at(v, al_wrap((al_at(ev, b) - 1)));
        let tgt = xav_a64_csp_br_tgt(li);
        let ti = (if tgt.is_none() { -1 } else { al_map_get_or(lm, tgt, -1) });
        let s1 = if (al_truthy(&(xav_a64_csp_uncond_p(li))) || (al_wrap((b + 1)) >= nb)) {
            None
        } else {
            vec![al_wrap((b + 1))]
        };
        let s2 = (if (ti >= 0) { cons(al_at(bo, ti), s1) } else { s1 });
        let s3 = if al_eq(head(li), sym("br")) {
            xav_list_fold(
                (|a: Vec<Val>, l| -> Vec<Val> {
                    if lm.contains_key(l) {
                        cons(al_at(bo, lm.get(l)), a)
                    } else {
                        a
                    }
                }),
                s2,
                xav_a64_csp_br_table(v, al_wrap((al_at(ev, b) - 2)), al_at(sv, b), jl)
            )
        } else {
            s2
        };
        xav_a64_csp_succ_list(v, sv, ev, bo, lm, jl, al_wrap((b + 1)), nb, cons(s3, acc))
    }
}

/// Arm labels of the jump table a `br` dispatches through: the table named by the nearest `adr-lbl` of a jump-table
/// label in its block (v[j] back to the block start `s`), every label of every table `jl` when none is found.
// local
fn xav_a64_csp_br_table(v: Vec<Val>, j: i64, s: i64, jl: Val) -> Vec<Val> {
    if (j < s) {
        xav_a64_csp_jt_lbls(jl, None)
    } else if (al_truthy(&(member(head(al_at(v, j)), vec![sym("adr-lbl"), sym("adr-lbl-add")]))) &&
        stringp(xav_i2(al_at(v, j)))) {
        let t1 = xav_list_fold(
            (|acc, tb| -> Val {
                if (acc.is_none() && pairp(tb) && (head(tb) == xav_i2(al_at(v, j)))) {
                    tb
                } else {
                    acc
                }
            }),
            None,
            (if pairp(jl) { jl } else { None })
        );
        if pairp(t1) {
            xav_a64_csp_jt_lbls(tail(t1), None)
        } else {
            xav_a64_csp_jt_lbls(jl, None)
        }
    } else {
        xav_a64_csp_br_table(v, al_wrap((j - 1)), s, jl)
    }
}

/// Predecessor lists (a `bid -> list` map) from the successor lists.
// local
fn xav_a64_csp_preds(su: Vec<Val>, b: i64, nb: i64, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        pm
    } else {
        xav_a64_csp_preds(su, al_wrap((b + 1)), nb, xav_list_fold(
            (|p: HashMap<Val, Val>, s| -> HashMap<Val, Val> {
                map_put(p, s, cons(b, al_map_get_or(p, s, None)))
            }),
            pm,
            al_at(su, b)
        ))
    }
}

/// Local labels named by the entry's jump-table manifests (any string inside them).
// local
fn xav_a64_csp_jt_lbls(x: Val, acc: Vec<Val>) -> Vec<Val> {
    if stringp(x) {
        cons(x, acc)
    } else if pairp(x) {
        xav_a64_csp_jt_lbls(tail(x), xav_a64_csp_jt_lbls(head(x), acc))
    } else {
        acc
    }
}

/// Rename alists, in application order, for the CFG edge ending at index `j - 1` (owner `o`) into the start of AIR block
/// `bid` (`ax` = `(vec af fparams-layout owners aliases hot-map machine-vector param-registers tc-params gc-names consts)`): the edge
/// arguments of the owner block's edge to `bid`
/// become the block's parameters when the owner is its terminator or the last of its instructions with code, through a
/// chain of codeless blocks when the owner block reaches `bid` only through them (their code fused away, so the machine
/// edge skips them). When the owner block reaches `bid` by no such path but has a single successor and the edge leaves the
/// owner's range (target owner `tw`), the edge goes to that successor (a pass may own its entry label by another block,
/// such as a shrink-wrapped loop header). From the prologue into the entry block the function parameters' entry
/// registers become the parameters.
// local
fn xav_a64_csp_edge_ren(ax: Vec<Val>, o: Val, bid: i64, tw: Val) -> Vec<Val> {
    let af = al_at(ax, 0);
    if (o.is_none() && (bid == 0)) {
        vec![al_at(ax, 1)]
    } else if o.is_none() {
        let ch = xav_a64_csp_edge_path(ax, 0, bid, 4);
        if al_eq(ch, sym("none")) {
            None
        } else {
            ch
        }
    } else if (!(vecp(o) &&
        (!(al_truthy(&(al_at(o, 3))))) &&
        al_truthy(&({
            let ni = (al_at(al_at(al_at(af, 10), al_at(o, 0)), 6)).len();
            if (!(al_at(o, 0) == bid)) {
                true
            } else {
                if (al_at(o, 1) == ni) {
                    true
                } else {
                    xav_a64_csp_empty_between_p(al_at(ax, 4), al_at(o, 0), al_wrap((al_at(o, 1) + 1)), al_wrap((ni + 1)))
                }
            }
        })))) {
        None
    } else {
        let ch = xav_a64_csp_edge_path(ax, al_at(o, 0), bid, 4);
        let es = al_at(al_at(af, 7), al_at(o, 0));
        let one = (al_eq(ch, sym("none")) && (pairp(es) && (tail(es).is_none() && (!(tw == o)))));
        if (!(al_eq(ch, sym("none")))) {
            ch
        } else if al_truthy(&(one)) {
            let c2 = xav_a64_csp_edge_path(ax, al_at(o, 0), head(head(es)), 4);
            if al_eq(c2, sym("none")) {
                None
            } else {
                c2
            }
        } else {
            xav_a64_csp_pred_edge_ren(ax, al_at(o, 0), bid)
        }
    }
}

/// Rename alists of the AIR path from block `x` to block `bid`: the direct edge, else the shortest path through codeless
/// blocks (breadth first, each block once), or `none`.
// local
fn xav_a64_csp_edge_path(ax: Vec<Val>, x: i64, bid: i64, fuel: i64) -> Val {
    xav_a64_csp_edge_paths(ax, x, bid)
}

/// True when the hot ranges of block `bid` from position `i` through its terminator hold labels and unconditional
/// branches only (`ax` slot 5: the machine vector): a block whose code a pass threaded or fused away, or whose only code
/// is the jump a threaded branch skips (no data effect lies on the skipped path).
// local
fn xav_a64_csp_codeless_p(ax: Vec<Val>, bid: i64, i: i64) -> bool {
    let ni = (al_at(al_at(al_at(al_at(ax, 0), 10), bid), 6)).len();
    let h = al_map_get_or(al_at(ax, 4), xav_a64_csp_pk(bid, i), None);
    if (i > ni) {
        true
    } else if (pairp(h) && (!(al_truthy(&(xav_a64_csp_lbls_only_p(al_at(ax, 5), nth(0, h), nth(1, h))))))) {
        None
    } else {
        xav_a64_csp_codeless_p(ax, bid, al_wrap((i + 1)))
    }
}

/// True when v[s, e) holds labels and unconditional `b` branches only.
// local
fn xav_a64_csp_lbls_only_p(v: Vec<Val>, s: i64, e: i64) -> bool {
    if (s >= e) {
        true
    } else if (!(al_truthy(&(member(head(al_at(v, s)), vec![sym("lbl"), sym("b")]))))) {
        None
    } else {
        xav_a64_csp_lbls_only_p(v, al_wrap((s + 1)), e)
    }
}

/// Rename alist of the edges `es` into block `bid`: the first edge's, plus the register-specific pairs of every further
/// edge to `bid` (a two-way branch into one block with different arguments: the register holding an argument decides, or
/// a fresh word there, the branchless select of the two, `(sel . 0)`).
// local
fn xav_a64_csp_edges_ren(ax: Vec<Val>, es: Vec<Val>, bid: i64) -> Vec<Val> {
    let ps = al_at(al_at(al_at(al_at(ax, 0), 10), bid), 2);
    let n = xav_a64_csp_edges_to(es, bid, 0);
    let al = head(xav_list_fold(
        (|acc, e| -> Val {
            if (!(head(e) == bid)) {
                acc
            } else if (!al_truthy(&(tail(acc)))) {
                cons(xav_a64_csp_arg_ren(tail(e), ps, head(acc), ax, (n == 1)), true)
            } else {
                cons(xav_a64_csp_arg_ren(tail(e), ps, head(acc), ax, None), true)
            }
        }),
        cons(None, None),
        es
    ));
    if (n > 1) {
        xav_a64_csp_add_sel_pairs(al)
    } else {
        al
    }
}

/// Number of the edges of `es` into block `bid`, plus `k`.
// local
fn xav_a64_csp_edges_to(es: Vec<Val>, bid: i64, k: i64) -> i64 {
    if es.is_none() {
        k
    } else if (head(head(es)) == bid) {
        xav_a64_csp_edges_to(tail(es), bid, al_wrap((k + 1)))
    } else {
        xav_a64_csp_edges_to(tail(es), bid, k)
    }
}

/// Rename chain from the search root to block `u` (parents `par`), followed by the alists `tail`.
// local
fn xav_a64_csp_edge_chain(ax: Vec<Val>, par: HashMap<Val, Val>, u: i64, tail_2: Vec<Val>) -> Vec<Val> {
    let p = al_map_get_or(par, u, cons(-1, None));
    if (head(p) < 0) {
        tail_2
    } else {
        xav_a64_csp_edge_chain(ax, par, head(p), cons(xav_a64_csp_edges_ren(ax, al_at(al_at(al_at(ax, 0), 7), head(p)), u), tail_2))
    }
}

/// `st` renamed by each alist of `chain` in turn (xav-a64-csp-rename).
// local
fn xav_a64_csp_rename_chain(st: Vec<Val>, chain: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    xav_list_fold(
        (|s1: Vec<Val>, pairs| -> Vec<Val> {
            xav_a64_csp_rename(s1, pairs, gcs)
        }),
        st,
        chain
    )
}

/// `((v . arg) . (v . param))` pairs of edge arguments `as` and block parameters `ps` (variable arguments only, each
/// argument through the alias map, `ax` slot 3), as `(slot . pair)` for a parameter whose entry register the binding
/// records (`ax` slot 6, xav-a64-csp-param-locs): that register takes the parameter's name, and every other copy of the
/// argument too when the edge is the only one from its block into the target (`uniq`; of a two-way branch into one
/// block with different arguments only the register can tell which edge ran); a constant argument (`ax` slot 9) of a
/// GC-safe parameter (slot 8) also matches a register holding any GC-safe word.
// local
fn xav_a64_csp_arg_ren(as_: Val, ps: Vec<Val>, acc: Vec<Val>, ax: Vec<Val>, uniq: bool) -> Vec<Val> {
    if ((!pairp(as_)) || ps.is_none()) {
        acc
    } else {
        xav_a64_csp_arg_ren(tail(as_), tail(ps), (if symbolp(head(as_)) { {
            let al = al_at(ax, 3);
            let fa = xav_a64_csp_root(al, head(as_).to_string(), 16);
            let tp = xav_a64_csp_root(al, head(head(ps)), 16);
            let sl = al_map_get_or(al_at(ax, 6), head(head(ps)), -1);
            let kw = al_map_get_or(al_at(ax, 9), fa, None);
            let acc0 = if al_truthy(&(fixnump(kw))) {
                cons(
                    if (!(sl == -1)) {
                        cons(sl, cons(cons(sym("k"), kw), cons(sym("w"), tp)))
                    } else {
                        cons(cons(sym("k"), kw), cons(sym("w"), tp))
                    },
                    acc
                )
            } else {
                acc
            };
            if ((!(sl == -1)) && (al_at(ax, 8)).contains_key(tp)) {
                let gt = (al_at(ax, 8)).get(tp);
                let ck = (if al_eq(gt, sym("tag0")) { sym("c0") } else { (if al_eq(gt, sym("b1")) { sym("cf") } else { sym("c") }) });
                let a1 = cons(
                    cons(sl, cons(cons(ck, al_at(ax, 8)), cons(sym("w"), tp))),
                    cons(
                        cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
                        cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
                    )
                );
                if al_truthy(&(uniq)) {
                    cons(
                        cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                        cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
                    )
                } else {
                    a1
                }
            } else if (!(sl == -1)) {
                let a1 = cons(
                    cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
                    cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
                );
                if al_truthy(&(uniq)) {
                    cons(
                        cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                        cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
                    )
                } else {
                    a1
                }
            } else {
                cons(
                    cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                    cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), acc0)
                )
            }
        } } else { (if (pairp(head(as_)) &&
            al_eq(head(head(as_)), sym("i")) &&
            pairp(tail(head(as_))) &&
            al_truthy(&(fixnump(head(tail(head(as_))))))) { {
            let al = al_at(ax, 3);
            let pty = tail(head(ps));
            let n = head(tail(head(as_)));
            let kw = (if (pty == "val") { {
                let s = al_wrap((n << 3));
                if ((s >> 3) == n) {
                    s
                } else {
                    None
                }
            } } else { (if al_truthy(&(member(pty, vec!["i64", "i32", "i16", "i8", "b1"]))) { n } else { None }) });
            let tp = xav_a64_csp_root(al, head(head(ps)), 16);
            let sl = al_map_get_or(al_at(ax, 6), head(head(ps)), -1);
            let a0 = if (al_truthy(&(uniq)) && al_truthy(&(fixnump(kw)))) {
                cons(cons(cons(sym("k"), kw), cons(sym("w"), tp)), acc)
            } else {
                acc
            };
            if ((!(sl == -1)) && al_truthy(&(fixnump(kw)))) {
                cons(cons(sl, cons(cons(sym("k"), kw), cons(sym("v"), tp))), a0)
            } else {
                a0
            }
        } } else { acc }) }), ax, uniq)
    }
}

/// Entry rename of the function parameters `fparams`: GPR-class parameters arrive in `x0..x7`, `f64`/`f32` ones in
/// `d0..d7` (0..7) and `d16..d23` (8..15, raw-f64-v2 ABI), in order (others stay unbound or on the caller stack).
// local
fn xav_a64_csp_param_ren(ps: Vec<Val>, g: i64, f: i64, acc: Vec<Val>, eqv: HashMap<Val, Val>) -> Vec<Val> {
    if ps.is_none() {
        acc
    } else {
        let ty = tail(head(ps));
        let fp_p = member(ty, vec!["f64", "f32"]);
        let vec_p = (ty == "vec");
        let slot = (if al_truthy(&(vec_p)) { -1 } else { (if al_truthy(&(fp_p)) { (if (f < 8) { al_wrap((32 + f)) } else { (if (f < 16) { al_wrap((40 + f)) } else { -1 }) }) } else { (if (g < 8) { g } else { -1 }) }) });
        xav_a64_csp_param_ren(tail(ps), (if (al_truthy(&(fp_p)) || al_truthy(&(vec_p))) { g } else { al_wrap((g + 1)) }), (if (al_truthy(&(fp_p)) || al_truthy(&(vec_p))) { al_wrap((f + 1)) } else { f }), if (slot >= 0) {
            cons(cons(cons(sym("e"), slot), cons(sym("v"), xav_a64_csp_root(eqv, head(head(ps)), 16))), acc)
        } else {
            acc
        }, eqv)
    }
}

/// Thread-context and Tier-2 stack words `(key . token)` of the overflow parameters `ps`: GPR parameters past the eighth
/// travel in `[x28 + 512 + 8 eidx]` (xav-a64-csp-tc-key); `f64`/`f32` parameters past the sixteenth travel on the caller
/// stack at `[x29 + 16 + 8*(f - 16)]`.
// local
fn xav_a64_csp_param_tc(ps: Vec<Val>, g: i64, f: i64, e: i64, acc: Vec<Val>, eqv: HashMap<Val, Val>) -> Vec<Val> {
    if ps.is_none() {
        acc
    } else {
        let ty = tail(head(ps));
        let fp_p = member(ty, vec!["f64", "f32"]);
        let vec_p = (ty == "vec");
        let fpv = (if al_truthy(&(fp_p)) { fp_p } else { vec_p });
        let over_tc = (if al_truthy(&(fp_p)) { None } else { (if al_truthy(&(vec_p)) { (f >= 8) } else { (g >= 8) }) });
        let tk = cons(sym("v"), xav_a64_csp_root(eqv, head(head(ps)), 16));
        let acc1 = (if (al_truthy(&(fp_p)) && (f >= 16)) { cons(cons(al_wrap((16 + al_wrap((8 * al_wrap((f - 16)))))), tk), acc) } else { (if (al_truthy(&(over_tc)) && (!al_truthy(&(vec_p)))) { cons(cons(xav_a64_csp_tc_key(al_wrap((512 + al_wrap((8 * e))))), tk), acc) } else { acc }) });
        xav_a64_csp_param_tc(tail(ps), (if al_truthy(&(fpv)) { g } else { al_wrap((g + 1)) }), (if al_truthy(&(fpv)) { al_wrap((f + 1)) } else { f }), if al_truthy(&(over_tc)) {
            al_wrap((e + (if al_truthy(&(vec_p)) { 2 } else { 1 })))
        } else {
            e
        }, acc1, eqv)
    }
}

/// The thread-context and caller incoming stack-argument words of frame map `fm` (a frame push or pop starts a new frame,
/// while the thread context and caller Tier-2 stack-argument window `[x29 + 16 ..)` stay).
// local
fn xav_a64_csp_tc_words(fm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    al_map_fold((|m: HashMap<Val, Val>, k: i64, t1| -> HashMap<Val, Val> {
        if ((k >= 1000000) || (k >= 16)) {
            map_put(m, k, t1)
        } else {
            m
        }
    }), HashMap::new(), fm)
}

/// Frame-map key of the thread-context word `[x28 + off]` of the extra-argument area (offsets 512 up to 8704; a call
/// clobbers them), or -1.
// local
fn xav_a64_csp_tc_key(off: i64) -> i64 {
    if ((off >= 512) && (off < 8704) && ((off & 7) == 0)) {
        al_wrap((1000000 + off))
    } else {
        -1
    }
}

/// In-state of machine block `b`: the join of its predecessors' out-states (each renamed on an edge into the AIR block
/// that `b` starts or lies in, xav-a64-csp-edge-ren: a pass may place a block's entry label, such as a shrink-wrapped
/// loop header, inside its range), the entry state for block 0 (its parameter registers already holding the parameters' tokens,
/// so a prologue spill of a parameter stores its token), nil while no predecessor has a state.
// local
fn xav_a64_csp_in_state(b: i64, cfg: Vec<Val>, outs: HashMap<Val, Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, v: Vec<Val>) -> Val {
    let s = al_at(al_at(cfg, 0), b);
    let e = al_at(al_at(cfg, 1), b);
    let ov = al_at(ax, 2);
    let tw = al_at(ov, s);
    let bid = (if bstart.contains_key(s) { bstart.get(s) } else { (if ((e == al_wrap((s + 1))) && al_eq(head(al_at(v, s)), sym("lbl")) && bstart.contains_key(e)) { bstart.get(e) } else { (if vecp(tw) { al_at(tw, 0) } else { -1 }) }) });
    xav_list_fold(
        (|acc, p| -> Val {
            let o = al_map_get_or(outs, p, None);
            if o.is_none() {
                acc
            } else {
                let o1 = xav_a64_csp_edge_refine(o, v, cfg, p, b, ax, bid);
                let ps = al_at(al_at(cfg, 0), p);
                let pe = al_at(al_at(cfg, 1), p);
                let dup_lbl = (
                    bstart.contains_key(s) &&
                    (
                        (!bstart.contains_key(ps)) &&
                        ((pe == s) && ((pe == al_wrap((ps + 1))) && al_eq(head(al_at(v, ps)), sym("lbl"))))
                    )
                );
                let ch = if ((bid >= 0) && (!al_truthy(&(dup_lbl)))) {
                    xav_a64_csp_edge_ren(ax, xav_a64_csp_edge_owner(cfg, ov, p, 4), bid, tw)
                } else {
                    None
                };
                let r0 = if pairp(ch) {
                    xav_a64_csp_bad_sel_clob(
                        o1,
                        xav_a64_csp_rename_chain(o1, ch, al_at(ax, 8)),
                        v,
                        cfg,
                        p,
                        ch,
                        al_at(ax, 8)
                    )
                } else {
                    o1
                };
                let r = (if (bid >= 0) { xav_a64_csp_edge_mov_sync(r0, v, cfg, p) } else { r0 });
                if acc.is_none() {
                    r
                } else {
                    xav_a64_csp_st_join(acc, r, al_at(ax, 8))
                }
            }
        }),
        if (b == 0) {
            {
                let s0 = xav_a64_csp_rename(xav_a64_csp_st_entry(), al_at(ax, 1), al_at(ax, 8));
                map_put(s0, 64, xav_list_fold(
                    (|m: HashMap<Val, Val>, kt| -> HashMap<Val, Val> {
                        map_put(m, head(kt), tail(kt))
                    }),
                    al_at(s0, 64),
                    al_at(ax, 7)
                ))
            }
        } else {
            None
        },
        al_at(al_at(cfg, 4), b)
    )
}

/// AIR owner of the edge leaving machine block `p`: the owner of its last instruction with one, else (a block of prologue
/// code only, such as a shrink-wrap bridge pushing the frame) the edge owner of its single predecessor (`k` such steps at
/// most), else nil (the prologue).
// local
fn xav_a64_csp_edge_owner(cfg: Vec<Val>, ov: Vec<Val>, p: i64, k: i64) -> Val {
    let o = xav_a64_csp_last_owner(ov, al_wrap((al_at(al_at(cfg, 1), p) - 1)), al_at(al_at(cfg, 0), p));
    let ps = al_at(al_at(cfg, 4), p);
    if vecp(o) {
        o
    } else if ((k > 0) && pairp(ps) && tail(ps).is_none()) {
        xav_a64_csp_edge_owner(cfg, ov, head(ps), al_wrap((k - 1)))
    } else {
        None
    }
}

/// The owner of the last instruction of ov[s, j] with an AIR owner, or nil.
// local
fn xav_a64_csp_last_owner(ov: Vec<Val>, j: i64, s: i64) -> Val {
    if (j < s) {
        None
    } else if vecp(al_at(ov, j)) {
        al_at(ov, j)
    } else {
        xav_a64_csp_last_owner(ov, al_wrap((j - 1)), s)
    }
}

/// Apply a mid-block AIR edge rename from `j - 1` into AIR block `bid` at `j`, clobbering any wrong-operand `csel`.
// local
fn xav_a64_csp_mid_ren(st: Vec<Val>, v: Vec<Val>, j: i64, bid: i64, ax: Vec<Val>) -> Vec<Val> {
    let ch = xav_a64_csp_edge_ren(ax, al_at(al_at(ax, 2), al_wrap((j - 1))), bid, al_at(al_at(ax, 2), j));
    if pairp(ch) {
        xav_a64_csp_bad_sel_clob_ins(
            st,
            xav_a64_csp_rename_chain(st, ch, al_at(ax, 8)),
            al_at(v, al_wrap((j - 1))),
            ch,
            al_at(ax, 8)
        )
    } else {
        st
    }
}

/// Out-state of block `b` from in-state `st` (mid-block AIR block starts renamed from the previous owner, a wrong-operand
/// `csel` before the start clobbered on both arms, including the `csneg` arm that renames after its step).
// local
fn xav_a64_csp_run_blk(v: Vec<Val>, j: i64, e: i64, st: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, s: i64) -> Vec<Val> {
    if (j >= e) {
        st
    } else {
        let bid = (if (j > s) { al_map_get_or(bstart, j, -1) } else { -1 });
        let ins = al_at(v, j);
        if ((bid >= 0) && al_eq(head(ins), sym("csneg"))) {
            let st1 = xav_a64_csp_step(st, ins, j, cx);
            let ch = xav_a64_csp_edge_ren(ax, al_at(al_at(ax, 2), al_wrap((j - 1))), bid, al_at(al_at(ax, 2), j));
            let st2 = xav_a64_csp_rename_chain(st1, ch, al_at(ax, 8));
            let st3 = if pairp(ch) {
                xav_a64_csp_bad_sel_clob_ins(st1, st2, al_at(v, al_wrap((j - 1))), ch, al_at(ax, 8))
            } else {
                st2
            };
            xav_a64_csp_run_blk(v, al_wrap((j + 1)), e, st3, cx, ax, bstart, s)
        } else {
            let st1 = (if (bid >= 0) { xav_a64_csp_mid_ren(st, v, j, bid, ax) } else { st });
            xav_a64_csp_run_blk(v, al_wrap((j + 1)), e, xav_a64_csp_step(st1, ins, j, cx), cx, ax, bstart, s)
        }
    }
}

/// Sweep budget of the token fixpoint: far above the loop nesting depth plus the lattice height that bound the sweeps
/// of a monotone run.
// local
fn xav_a64_csp_fix_sweeps() -> i64 {
    4096
}

/// Worklist fixpoint of block in/out states: `(vec ins outs)` (vectors over the blocks), nil when it needs more than
/// `fuel` sweeps; blocks without a reaching predecessor get the unknown state (handler and address-taken entries) once
/// the worklist drains. The states live in `bid -> state` maps and the pending blocks in a set swept in block order
/// (the emission order, close to a reverse postorder), so each step costs no copy of the block table.
// local
fn xav_a64_csp_fix(v: Vec<Val>, cfg: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, wl: Vec<Val>, ins: HashMap<Val, Val>, outs: HashMap<Val, Val>, fuel: i64) -> Val {
    let nb = (al_at(cfg, 0)).len();
    xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, xav_a64_csp_set_of(wl), 0, ins, outs, fuel, nb, 0)
}

/// Set of the elements of `xs`.
// local
fn xav_a64_csp_set_of(xs: Vec<Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, x| -> HashMap<Val, Val> {
            map_put(m, x, true)
        }),
        HashMap::new(),
        xs
    )
}

/// First pending block of `pend` in [b, nb), or -1.
// local
fn xav_a64_csp_next_pend(pend: HashMap<Val, Val>, b: i64, nb: i64) -> i64 {
    if (b >= nb) {
        -1
    } else if pend.contains_key(b) {
        b
    } else {
        xav_a64_csp_next_pend(pend, al_wrap((b + 1)), nb)
    }
}

/// Sweep loop of xav-a64-csp-fix from block `c` over the pending set `pend`; `u0` is the first block that may still
/// lack an in-state, `fuel` the sweeps left.
// local
fn xav_a64_csp_fix_run(v: Vec<Val>, cfg: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, pend: HashMap<Val, Val>, c: i64, ins: HashMap<Val, Val>, outs: HashMap<Val, Val>, fuel: i64, nb: i64, u0: i64) -> Val {
    let b = (if (pend.len() == 0) { -1 } else { xav_a64_csp_next_pend(pend, c, nb) });
    if (fuel <= 0) {
        None
    } else if ((b < 0) && (pend.len() > 0)) {
        xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, pend, 0, ins, outs, al_wrap((fuel - 1)), nb, u0)
    } else if (b < 0) {
        let u = xav_a64_csp_first_null(ins, u0, nb, v, cfg);
        if (u < 0) {
            vec![
                apply(vec, xav_a64_csp_map_list(ins, al_wrap((nb - 1)), None, None)),
                apply(vec, xav_a64_csp_map_list(outs, al_wrap((nb - 1)), None, None))
            ]
        } else {
            xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, map_put(HashMap::new(), u, true), u, map_put(ins, u, xav_a64_csp_st_unknown()), outs, fuel, nb, al_wrap((u + 1)))
        }
    } else {
        let rest = map_del(pend, b);
        let in0 = if ((b > 0) && (al_at(al_at(cfg, 4), b)).is_none()) {
            al_map_get_or(ins, b, None)
        } else {
            xav_a64_csp_in_state(b, cfg, outs, ax, bstart, v)
        };
        if in0.is_none() {
            xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, rest, b, ins, outs, fuel, nb, u0)
        } else {
            let o1 = xav_a64_csp_run_blk(v, al_at(al_at(cfg, 0), b), al_at(al_at(cfg, 1), b), in0, cx, ax, bstart, al_at(al_at(cfg, 0), b));
            let o0 = al_map_get_or(outs, b, None);
            let o = (if o0.is_none() { o1 } else { xav_a64_csp_st_join(o0, o1, al_at(ax, 8)) });
            if ((!o0.is_none()) && al_truthy(&(xav_a64_csp_st_eq_p(o, o0)))) {
                xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, rest, b, map_put(ins, b, in0), outs, fuel, nb, u0)
            } else {
                xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, xav_list_fold(
                    (|m: HashMap<Val, Val>, s| -> HashMap<Val, Val> {
                        map_put(m, s, true)
                    }),
                    rest,
                    al_at(al_at(cfg, 3), b)
                ), b, map_put(ins, b, in0), map_put(outs, b, o), fuel, nb, u0)
            }
        }
    }
}

/// First block in [i, nb) of `ins` without an in-state that may still be entered (it begins with a label some operand or
/// jump table names), or -1: a block nothing reaches (code a pass left behind an unconditional branch) gets no state
/// and is never checked, since it never runs.
// local
fn xav_a64_csp_first_null(ins: HashMap<Val, Val>, i: i64, nb: i64, v: Vec<Val>, cfg: Vec<Val>) -> i64 {
    if (i >= nb) {
        -1
    } else if ((!ins.contains_key(i)) &&
        (al_at(al_at(cfg, 4), i)).is_none() &&
        al_truthy(&({
            let l0 = al_at(v, al_at(al_at(cfg, 0), i));
            (
                al_eq(head(l0), sym("lbl")) &&
                (stringp(xav_i1(l0)) && (al_at(cfg, 5)).contains_key(xav_i1(l0)))
            )
        }))) {
        i
    } else {
        xav_a64_csp_first_null(ins, al_wrap((i + 1)), nb, v, cfg)
    }
}

/// Slot of a register location name ("x3" -> 3, "d5" -> 37), or -1.
// local
fn xav_a64_csp_loc_slot(s: String) -> i64 {
    let rg = xav_a64_csp_reg(s);
    if rg.is_none() {
        -1
    } else if (head(rg) == "x") {
        if (tail(rg) < 31) {
            tail(rg)
        } else {
            -1
        }
    } else {
        al_wrap((32 + tail(rg)))
    }
}

/// `(kind . num)` of a register name ("x3" -> (x . 3), "d16" -> (d . 16)), or nil.
// local
fn xav_a64_csp_reg(s: String) -> Val {
    if (s.len() < 2) {
        None
    } else {
        let k = (&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ds = (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (((k == "x") || (k == "d")) && (ds.len() <= 2) && al_truthy(&(xav_a64_csp_digits_p(ds, 0)))) {
            cons(k, (ds as i64))
        } else {
            None
        }
    }
}

/// True when `s` from `i` holds only decimal digits.
// local
fn xav_a64_csp_digits_p(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        true
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xav_a64_csp_digits_p(s, al_wrap((i + 1)))
    } else {
        None
    }
}

/// Diagnostic for a store outside every prologue region at `i` (frame span `fs`, count `nn`) whose bytes touch the count
/// header or the GC footprint, or nil: no store writes the header; a footprint store is an aligned 8-byte X store whose
/// every footprint word receives nil, a `val` token or a value of unknown provenance, never a raw AIR value, a frame
/// address or a clobbered register.
// local
fn xav_a64_csp_body_store_err(st: Vec<Val>, ins: Vec<Val>, i: i64, nn: i64, fs: Val, vt: Val, vr: HashMap<Val, Val>) -> Option<String> {
    let op = head(ins);
    if ((head(fs) < 0) && (tail(fs) > -8)) {
        concat("@", i.to_string(), ": store to the count header [x29 - 8] outside the prologue")
    } else if (!((nn > 0) && (head(fs) < -8) && (tail(fs) > al_wrap((-8 * al_wrap((nn + 1))))))) {
        None
    } else if (!(al_truthy(&(xav_a64_csp_xstore_p(op))) && ((al_wrap((0 - head(fs))) & 7) == 0))) {
        concat("@", i.to_string(), ": ", op.to_string(), " writes a raw, partial or misaligned word into the GC slot footprint")
    } else {
        let bad = xav_list_fold(
            (|acc: Val, w| -> Val {
                if ((!acc.is_none()) || (!(al_truthy(&(xav_a64_csp_in_fp_p(head(w), nn)))))) {
                    acc
                } else {
                    xav_a64_csp_gc_word_bad(tail(w), vt, vr)
                }
            }),
            None,
            xav_a64_csp_xstore_words(st, ins, head(fs))
        );
        if bad.is_none() {
            None
        } else {
            concat("@", i.to_string(), ": ", op.to_string(), " stores ", bad, " into a GC slot")
        }
    }
}

/// `(off . token)` words an aligned X store `ins` of span start `lo` writes.
// local
fn xav_a64_csp_xstore_words(st: Vec<Val>, ins: Vec<Val>, lo: i64) -> Vec<Val> {
    if al_eq(head(ins), sym("stp-off")) {
        vec![
            cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None)),
            cons(al_wrap((lo + 8)), xav_a64_csp_gtok(st, xav_i2(ins), None))
        ]
    } else {
        vec![cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None))]
    }
}

/// Description of a token no GC slot may hold, or nil. A GC slot word is nil or a fixnum constant (low 3 bits clear),
/// the token of a `val` value (strong or weak, by its identity class, xav-a64-csp-val-roots), or a `b1` value (0, or 1,
/// whose tag-1 word points into page 0, outside every heap, so the collector skips it); any other token (a raw `i64`,
/// `ptr`, `f64` or vector value, a frame address, a fresh or unknown word, an entry or clobbered register, a raw
/// constant) is rejected. An AIR-free dump (`vt` nil) has no value tokens: only constants, frame addresses and
/// clobbered registers are judged.
// local
fn xav_a64_csp_gc_word_bad(x: Val, vt: Val, vr: HashMap<Val, Val>) -> Option<String> {
    let ty = if (pairp(xav_a64_csp_tnames(x)) && mapp(vt)) {
        al_map_get_or(vt, head(xav_a64_csp_tnames(x)), "?")
    } else {
        ""
    };
    if al_truthy(&(xav_a64_csp_frame_tok_p(x))) {
        "a frame address"
    } else if al_eq(x, sym("clob")) {
        "a clobbered register"
    } else if (al_eq(x, sym("gcok")) ||
        al_eq(x, sym("fxk")) ||
        al_eq(x, sym("tag0")) ||
        al_eq(x, sym("eroot"))) {
        None
    } else if (pairp(x) && al_eq(head(x), sym("f0"))) {
        None
    } else if (pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19) && (tail(x) <= 22)) {
        None
    } else if (pairp(x) && al_eq(head(x), sym("csel"))) {
        al_or(xav_a64_csp_gc_word_bad(nth(1, x), vt, vr), || xav_a64_csp_gc_word_bad(nth(2, x), vt, vr))
    } else if (pairp(x) && al_eq(head(x), sym("k"))) {
        if ((tail(x) == 7) || (tail(x) == 15) || ((tail(x) & 7) == 0)) {
            None
        } else {
            concat("the raw constant ", tail(x).to_string())
        }
    } else if (!mapp(vt)) {
        None
    } else if pairp(xav_a64_csp_tnames(x)) {
        if al_truthy(&(xav_list_fold(
            (|acc: bool, nm| -> bool {
                if al_truthy(&(acc)) {
                    acc
                } else {
                    al_or(member(al_map_get_or(vt, nm, "?"), vec!["val", "b1"]), || vr.contains_key(nm))
                }
            }),
            None,
            xav_a64_csp_tnames(x)
        ))) {
            None
        } else {
            concat("the raw ", ty, " value ", head(xav_a64_csp_tnames(x)))
        }
    } else {
        concat("a word of unproven type ", x.to_string())
    }
}

/// True when a register of `regs` or a frame word of `st` admitted by `ok-w` holds a token naming `name`.
// local
fn xav_a64_csp_held_p(st: Vec<Val>, name: String, regs: Vec<Val>, ok_w: impl Fn(i64) -> bool) -> bool {
    al_or(
        xav_list_fold(
            (|acc: bool, r| -> bool {
                (if al_truthy(&(acc)) { acc } else { xav_a64_csp_tok_has_p(al_at(st, r), name) })
            }),
            None,
            regs
        ),
        || al_map_fold((|acc: bool, k: i64, t1| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                (if al_truthy(&(xav_a64_csp_tok_has_p(t1, name))) { ok_w(k) } else { None })
            }
        }), None, al_at(st, 64))
    )
}

/// Register slot lists of xav-a64-csp-held-p: every slot, the root registers, the raw callee-saved ones.
// local
fn xav_a64_csp_all_slots(r: i64, acc: Vec<Val>) -> Vec<Val> {
    if (r < 0) {
        acc
    } else {
        xav_a64_csp_all_slots(al_wrap((r - 1)), (if (r == 31) { acc } else { cons(r, acc) }))
    }
}

/// A-CSP-2/3: diagnostic for the values `L(c)` (`(name . type)`) at a safepoint call `j` (pre-state `st`), or nil: no
/// `ptr` or vector is live across it (P1); every `val` of `L(c)` that some location holds by name is held in a root
/// register `x19..x22` or a counted GC slot (never only in a raw callee-saved register, a raw slot or a caller-saved
/// register). The call's token semantics then make every other copy, and every GC-relevant word of unknown name outside
/// the roots (`gcok`), stale, so no later instruction may read them (xav-a64-csp-stale).
// local
fn xav_a64_csp_r1_err(st: Vec<Val>, j: i64, lc: Vec<Val>, nn: i64, pl: HashMap<Val, Val>, gcs: HashMap<Val, Val>, fp: HashMap<Val, Val>) -> Option<String> {
    al_or(
        xav_list_fold(
            (|acc: Val, nt| -> Val {
                let sl = al_map_get_or(pl, head(nt), -1);
                if (!acc.is_none()) {
                    acc
                } else if al_truthy(&(member(tail(nt), vec!["ptr", "vec"]))) {
                    concat("@", j.to_string(), ": ", tail(nt), " value ", head(nt), " is live across a cold safepoint")
                } else if ((tail(nt) == "val") &&
                    (al_truthy(&(xav_a64_csp_held_p(st, head(nt), xav_a64_csp_all_slots(63, None), (|k: i64| -> bool {
                            true
                        })))) ||
                        (fp.contains_key(head(nt)) &&
                            (sl >= 19) &&
                            (sl <= 22) &&
                            (!(al_truthy(&(xav_a64_csp_gc_safe_p(al_at(st, sl), gcs))))))) &&
                    (!(al_truthy(&(xav_a64_csp_held_p(st, head(nt), vec![19, 20, 21, 22], (|k: i64| -> bool {
                        xav_a64_csp_in_fp_p(k, nn)
                    }))))))) {
                    concat("@", j.to_string(), ": val ", head(nt), " live across a cold safepoint is in no root register or GC slot")
                } else {
                    None
                }
            }),
            None,
            lc
        ),
        || None
    )
}

/// A-CSP-5: diagnostic for a value of `names` whose token no register or frame word holds at `j`, or nil.
// local
fn xav_a64_csp_avail_err(st: Vec<Val>, j: i64, names: Vec<Val>) -> Option<String> {
    xav_list_fold(
        (|acc: Val, nm| -> Val {
            if (!acc.is_none()) {
                acc
            } else if al_truthy(&(xav_a64_csp_held_p(st, nm, xav_a64_csp_all_slots(63, None), (|k: i64| -> bool {
                true
            })))) {
                None
            } else {
                concat("@", j.to_string(), ": AIR value ", nm, " used after a cold safepoint is no longer held anywhere (missing or wrong", " reload)")
            }
        }),
        None,
        names
    )
}

/// Address-index mask of a frame store `ins` (the stored registers themselves may hold anything: a store of a clobbered
/// register into the frame is caught where its word is used, the GC footprint rejecting it outright).
// local
fn xav_a64_csp_store_src_mask(ins: Vec<Val>) -> i64 {
    let d = xav_a64_dyn_index(ins);
    if (al_truthy(&(fixnump(d))) && (d >= 0) && (d < 31)) {
        xav_bit(d)
    } else {
        0
    }
}

/// Diagnostic for a read of a clobbered or stale register by `ins` at `j` (pre-state `st`), or nil: a value source of a
/// computation, compare, branch or call, an address base, or the stored register of any store outside the x29 frame
/// (only a frame store's token travels into a word the checks follow). A push through `sp` of a clobbered scratch
/// register (the Typed Alien-S `l.cas` lowering) is exempt only in an AIR-free dump (`air-p` nil).
// local
fn xav_a64_csp_clob_read_err(st: Vec<Val>, ins: Vec<Val>, j: i64, air_p: bool, v: Vec<Val>) -> Option<String> {
    let ss = xav_a64_csp_store_span(ins);
    let frame_p = (
        pairp(ss) &&
        (
            pairp(xav_a64_csp_gtok(st, head(ss), true)) &&
            al_eq(head(xav_a64_csp_gtok(st, head(ss), true)), sym("f"))
        )
    );
    let gm0 = (xav_a64_csp_gpr_reads(ins) | (if al_eq(head(ins), sym("ret")) { (xav_bit(30) | al_wrap((127 << 19))) } else { 0 }));
    let gm = (if al_truthy(&(frame_p)) { (xav_a64_csp_store_src_mask(ins) | (if (head(ss) < 31) { xav_bit(head(ss)) } else { 0 })) } else { (if ((!al_truthy(&(air_p))) && al_truthy(&(xav_a64_csp_sp_push_p(ins)))) { 0 } else { (if al_truthy(&(xav_a64_csp_far_x16_save_p(v, j))) { 0 } else { (if al_truthy(&(xav_a64_csp_arena_uw_push_p(v, j))) { 0 } else { gm0 }) }) }) });
    let fm = (if al_truthy(&(frame_p)) { 0 } else { xav_a64_csp_fp_reads(ins) });
    let g = xav_a64_csp_first_clob(st, gm, 0, 31, 0);
    let f = xav_a64_csp_first_clob(st, fm, 0, 32, 32);
    if (g >= 0) {
        concat("@", j.to_string(), ": x", g.to_string(), " read after a call clobbered it (live across the call or a label)")
    } else if (f >= 0) {
        concat("@", j.to_string(), ": d", f.to_string(), " read after a call clobbered it")
    } else if (xav_a64_csp_first_stale(st, gm, 0, 31, 0) >= 0) {
        concat("@", j.to_string(), ": x", (xav_a64_csp_first_stale(st, gm, 0, 31, 0)).to_string(), " read after a safepoint left it stale (a GC word outside the roots)")
    } else if (xav_a64_csp_first_stale(st, fm, 0, 32, 32) >= 0) {
        concat("@", j.to_string(), ": d", (xav_a64_csp_first_stale(st, fm, 0, 32, 32)).to_string(), " read after a safepoint left it stale (a GC word outside the roots)")
    } else {
        None
    }
}

/// True when `v[j]` is one of the 5 `stp-pre` saves of the exact 13-instruction `h.catch-ret` `rt_arena_unwind_to`
/// save/restore bracket (xav-a64-arena-uw-bracket-p): `stp-pre`/`ldp-post` preserves any clobbered tokens verbatim.
// local
fn xav_a64_csp_arena_uw_push_p(v: Vec<Val>, j: i64) -> bool {
    let n = v.len();
    if (j >= 0) {
        if (j < n) {
            if al_eq(head(al_at(v, j)), sym("stp-pre")) {
                al_or(
                    xav_a64_arena_uw_bracket_p(v, j, n),
                    || al_or(
                        (if (j >= 1) { xav_a64_arena_uw_bracket_p(v, al_wrap((j - 1)), n) } else { None }),
                        || al_or(
                            (if (j >= 2) { xav_a64_arena_uw_bracket_p(v, al_wrap((j - 2)), n) } else { None }),
                            || al_or(
                                (if (j >= 3) { xav_a64_arena_uw_bracket_p(v, al_wrap((j - 3)), n) } else { None }),
                                || (if (j >= 4) { xav_a64_arena_uw_bracket_p(v, al_wrap((j - 4)), n) } else { None })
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
}

/// True for an X store or pair store through `sp` (a register push below the frame, as the Typed Alien-S `l.cas`
/// lowering saves its scratch registers): the pushed registers' values travel into the stack, not into a computation.
// local
fn xav_a64_csp_sp_push_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") {
        (xav_i3(ins) == 31)
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-pre") {
        (xav_i2(ins) == 31)
    } else {
        None
    }
}

/// First register `r < lim` of mask `m` whose slot `base + r` is stale (a GC word a safepoint left outside the roots),
/// or -1.
// local
fn xav_a64_csp_first_stale(st: Vec<Val>, m: i64, r: i64, lim: i64, base: i64) -> i64 {
    if ((r >= lim) || (m == 0)) {
        -1
    } else if ((!((m & xav_bit(r)) == 0)) && al_eq(al_at(st, al_wrap((base + r))), sym("stale"))) {
        r
    } else {
        xav_a64_csp_first_stale(st, m, al_wrap((r + 1)), lim, base)
    }
}

/// First register `r < lim` of mask `m` whose slot `base + r` is clobbered, or -1.
// local
fn xav_a64_csp_first_clob(st: Vec<Val>, m: i64, r: i64, lim: i64, base: i64) -> i64 {
    if ((r >= lim) || (m == 0)) {
        -1
    } else if ((!((m & xav_bit(r)) == 0)) && al_eq(al_at(st, al_wrap((base + r))), sym("clob"))) {
        r
    } else {
        xav_a64_csp_first_clob(st, m, al_wrap((r + 1)), lim, base)
    }
}

/// Diagnostic for instruction `ins` at `j` in pre-state `st`, or nil (`k` = `(vec nn pro-map v vt watch gc-names)`, `vt`
/// nil for an AIR-free dump): clobbered reads, stores through an unknown x29-derived address, prologue and body
/// footprint stores, loads of a frame word below x29 that no path to the load wrote (GC or raw slot), and the root and
/// availability watches of the safepoint calls.
// local
fn xav_a64_csp_ins_err(st: Vec<Val>, ins: Vec<Val>, j: i64, k: Vec<Val>) -> Option<String> {
    let nn = al_at(k, 0);
    let ss = xav_a64_csp_store_span(ins);
    let bt = (if pairp(ss) { xav_a64_csp_gtok(st, head(ss), true) } else { None });
    let fs = if (pairp(bt) && al_eq(head(bt), sym("f"))) {
        cons(al_wrap((tail(bt) + head(tail(ss)))), al_wrap((tail(bt) + tail(tail(ss)))))
    } else {
        None
    };
    let ls = (if pairp(ss) { None } else { xav_a64_csp_load_span(ins) });
    let lt = (if pairp(ls) { xav_a64_csp_gtok(st, head(ls), true) } else { None });
    let lw = if (pairp(lt) && al_eq(head(lt), sym("f"))) {
        al_wrap((tail(lt) + head(tail(ls))))
    } else {
        None
    };
    let pro = al_at(al_at(k, 1), j);
    al_or(
        xav_a64_csp_clob_read_err(st, ins, j, (!((al_at(k, 3)).is_none())), al_at(k, 2)),
        || al_or(
            xav_a64_csp_dyn_addr_err(st, ins, j),
            || al_or(
                xav_a64_csp_pp_err(st, ins, j, nn),
                || al_or(
                    (if (al_eq(bt, sym("fpu")) && (!(al_truthy(&(xav_a64_csp_far_x16_save_p(al_at(k, 2), j)))))) { concat("@", j.to_string(), ": store through an x29-derived register of unknown offset") } else { (if (al_eq(lt, sym("fpu")) && (!(al_truthy(&(xav_a64_csp_far_x16_reload_p(al_at(k, 2), j)))))) { concat("@", j.to_string(), ": load through an x29-derived register of unknown offset") } else { (if al_eq(lt, sym("tcu")) { concat("@", j.to_string(), ": load through a thread-context register of unknown offset") } else { (if (pairp(fs) && (pro >= 0)) { xav_a64_csp_pro_store_err(al_at(k, 2), pro, j, nn, fs) } else { (if pairp(fs) { xav_a64_csp_body_store_err(st, ins, j, nn, fs, al_at(k, 3), al_at(k, 5)) } else { (if (al_truthy(&(fixnump(lw))) &&
                        (lw < 0) &&
                        al_eq(al_map_get_or(al_at(st, 64), lw, al_at(st, 65)), sym("undef"))) { concat("@", j.to_string(), ": load of ", (if al_truthy(&(xav_a64_csp_in_fp_p(lw, nn))) { "a GC" } else { "a raw" }), " frame slot [x29 - ", (al_wrap((0 - lw))).to_string(), "] that no store on some path to it writes") } else { None }) }) }) }) }) }),
                    || xav_list_fold(
                        (|acc: Val, w| -> Val {
                            if (!acc.is_none()) {
                                acc
                            } else if al_eq(head(w), sym("r1")) {
                                xav_a64_csp_r1_err(st, j, tail(w), nn, al_at(k, 6), al_at(k, 5), al_at(k, 7))
                            } else {
                                xav_a64_csp_avail_err(st, j, tail(w))
                            }
                        }),
                        None,
                        al_map_get_or(al_at(k, 4), j, None)
                    )
                )
            )
        )
    )
}

/// Check pass over blocks [b, nb) from their fixpoint in-states: the first diagnostic, or nil; records the x29 frame
/// span of every store and load on `spans` (`j -> (lo . hi)` / `j -> (lo . w)`).
// local
fn xav_a64_csp_check_blks(v: Vec<Val>, cfg: Vec<Val>, ins_v: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, k: Vec<Val>, b: i64, nb: i64) -> Option<String> {
    if (b >= nb) {
        None
    } else {
        let st = al_at(ins_v, b);
        if st.is_none() {
            xav_a64_csp_check_blks(v, cfg, ins_v, cx, ax, bstart, k, al_wrap((b + 1)), nb)
        } else {
            let e = xav_a64_csp_check_run(v, al_at(al_at(cfg, 0), b), al_at(al_at(cfg, 1), b), st, cx, ax, bstart, k, al_at(al_at(cfg, 0), b));
            if (!e.is_none()) {
                e
            } else {
                xav_a64_csp_check_blks(v, cfg, ins_v, cx, ax, bstart, k, al_wrap((b + 1)), nb)
            }
        }
    }
}

/// xav-a64-csp-check-blks over one block's instructions v[j, e) (block start `s`): each instruction's pre-state checks,
/// then the post-instruction availability watches of xav-a64-csp-watches on its post-state.
// local
fn xav_a64_csp_check_run(v: Vec<Val>, j: i64, e: i64, st: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, k: Vec<Val>, s: i64) -> Option<String> {
    if (j >= e) {
        None
    } else {
        let bid = (if (j > s) { al_map_get_or(bstart, j, -1) } else { -1 });
        let st1 = (if (bid >= 0) { xav_a64_csp_mid_ren(st, v, j, bid, ax) } else { st });
        let err = xav_a64_csp_ins_err(st1, al_at(v, j), j, k);
        let st2 = (if err.is_none() { xav_a64_csp_step(st1, al_at(v, j), j, cx) } else { st1 });
        let pw = (if err.is_none() { al_map_get_or(al_at(k, 4), al_wrap((-2 - j)), None) } else { None });
        let err2 = if pw.is_none() {
            None
        } else {
            xav_list_fold(
                (|acc: Val, w| -> Val {
                    if acc.is_none() {
                        xav_a64_csp_avail_err(st2, j, tail(w))
                    } else {
                        acc
                    }
                }),
                None,
                pw
            )
        };
        if (!err.is_none()) {
            err
        } else if (!err2.is_none()) {
            err2
        } else {
            xav_a64_csp_check_run(v, al_wrap((j + 1)), e, st2, cx, ax, bstart, k, s)
        }
    }
}

/// Straight-line x29 span vectors of `v`: `(vec stores loads)` with `stores[j] = (lo . hi)` and `loads[j] = (lo . w)`
/// for frame accesses through x29 or an adjacent x29-derived address register (xav-a64-csp-xb-step, reset at labels).
// local
fn xav_a64_csp_spans(v: Vec<Val>, j: i64, n: i64, xb: Val, kb: Val, sa: Vec<Val>, la: Vec<Val>) -> Vec<Val> {
    if (j >= n) {
        vec![apply(vec, reverse(sa)), apply(vec, reverse(la))]
    } else {
        let ins = al_at(v, j);
        let fs = xav_a64_csp_fspan(ins, xb);
        let ls = xav_a64_csp_load_span(ins);
        let lb = (if pairp(ls) { xav_a64_csp_fb(head(ls), xb) } else { None });
        let lsp = if al_truthy(&(fixnump(lb))) {
            cons(al_wrap((lb + head(tail(ls)))), tail(tail(ls)))
        } else {
            None
        };
        let lbl_p = al_eq(head(ins), sym("lbl"));
        xav_a64_csp_spans(v, al_wrap((j + 1)), n, (if al_truthy(&(lbl_p)) { None } else { xav_a64_csp_xb_step(ins, xb, kb) }), (if al_truthy(&(lbl_p)) { None } else { xav_a64_csp_kb_step(ins, kb) }), cons((if pairp(fs) { fs } else { None }), sa), cons(lsp, la))
    }
}

/// True for a multi-value receiver label or branch (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks across.
// local
fn xav_a64_csp_mv_cut_p(ins: Vec<Val>) -> bool {
    let l = (if al_eq(head(ins), sym("lbl")) { xav_i1(ins) } else { xav_a64_csp_br_tgt(ins) });
    if stringp(l) {
        al_or(
            xav_str_starts_with_p(l, ".Lmvsng_"),
            || al_or(xav_str_starts_with_p(l, ".Lmvdon_"), || xav_str_starts_with_p(l, ".Lmv8n_"))
        )
    } else {
        None
    }
}

/// True for an instruction that ends a site scan: a cut other than a multi-value receiver label or branch, or an
/// epilogue callee-saved restore `(ldp-off 20 19 29 -3)`.
// local
fn xav_a64_csp_site_cut_p(ins: Vec<Val>) -> bool {
    al_or(
        if al_truthy(&(xav_a64_csp_cut_p(ins))) {
            (!al_truthy(&(xav_a64_csp_mv_cut_p(ins))))
        } else {
            None
        },
        || (ins == vec![sym("ldp-off"), 20, 19, 29, -3])
    )
}

/// True for a caller-saved register a cold-safepoint plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
// local
fn xav_a64_csp_cs_reg_p(rg: Val) -> bool {
    if pairp(rg) {
        if al_truthy(&(fixnump(tail(rg)))) {
            if (tail(rg) >= 0) {
                if (head(rg) == "x") {
                    (tail(rg) <= 15)
                } else {
                    ((tail(rg) <= 31) && ((tail(rg) <= 7) || (tail(rg) >= 16)))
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

/// `(rg off)` entries of the 8-byte caller-saved register frame access at `j` (`ld-p`: loads, else stores), from the
/// span vectors `sp`.
// local
fn xav_a64_csp_acc_ents(v: Vec<Val>, sp: Vec<Val>, j: i64, ld_p: bool) -> Vec<Val> {
    let ins = al_at(v, j);
    let op = head(ins);
    let s = (if al_truthy(&(ld_p)) { al_at(al_at(sp, 1), j) } else { al_at(al_at(sp, 0), j) });
    let lo = (if pairp(s) { head(s) } else { 0 });
    let raw = (if (!pairp(s)) { None } else { (if al_truthy(&(member(
        op,
        if al_truthy(&(ld_p)) {
            vec![sym("ldur-x"), sym("ldr-x")]
        } else {
            vec![sym("stur-x"), sym("str-x")]
        }
    ))) { vec![vec![cons("x", xav_i1(ins)), lo]] } else { (if al_truthy(&(member(
        op,
        if al_truthy(&(ld_p)) {
            vec![sym("ldur-d"), sym("ldr-d")]
        } else {
            vec![sym("stur-d"), sym("str-d")]
        }
    ))) { vec![vec![cons("d", xav_i1(ins)), lo]] } else { (if al_eq(op, (if al_truthy(&(ld_p)) { sym("ldp-off") } else { sym("stp-off") })) { vec![vec![cons("x", xav_i1(ins)), lo], vec![cons("x", xav_i2(ins)), al_wrap((lo + 8))]] } else { (if al_eq(op, (if al_truthy(&(ld_p)) { sym("ldp-d-off") } else { sym("stp-d-off") })) { vec![vec![cons("d", xav_i1(ins)), lo], vec![cons("d", xav_i2(ins)), al_wrap((lo + 8))]] } else { None }) }) }) }) });
    xav_list_fold(
        (|acc: Vec<Val>, e| -> Vec<Val> {
            if al_truthy(&(xav_a64_csp_cs_reg_p(nth(0, e)))) {
                cons(e, acc)
            } else {
                acc
            }
        }),
        None,
        raw
    )
}

/// First index of the run containing `k` (just after the previous site cut).
// local
fn xav_a64_csp_run_start(v: Vec<Val>, k: i64) -> i64 {
    if ((k < 0) || al_truthy(&(xav_a64_csp_site_cut_p(al_at(v, k))))) {
        al_wrap((k + 1))
    } else {
        xav_a64_csp_run_start(v, al_wrap((k - 1)))
    }
}

/// True when the span `s` (`(lo . hi)` or `(lo . w)` when `w-p`) overlaps the word `[off, off + 8)`.
// local
fn xav_a64_csp_span_hits_p(s: Val, off: i64, w_p: bool) -> bool {
    (
        pairp(s) &&
        (
            (head(s) < al_wrap((off + 8))) &&
            ((if al_truthy(&(w_p)) { al_wrap((head(s) + tail(s))) } else { tail(s) }) > off)
        )
    )
}

/// Index of the last store to the word `off` in v[s, j], or -1 (scanning back from `j`).
// local
fn xav_a64_csp_last_store(sp: Vec<Val>, j: i64, s: i64, off: i64) -> i64 {
    if (j < s) {
        -1
    } else if al_truthy(&(xav_a64_csp_span_hits_p(al_at(al_at(sp, 0), j), off, None))) {
        j
    } else {
        xav_a64_csp_last_store(sp, al_wrap((j - 1)), s, off)
    }
}

/// True when no load in v(i, k) reads the word `off`.
// local
fn xav_a64_csp_no_load_p(sp: Vec<Val>, i: i64, k: i64, off: i64) -> bool {
    if (i >= k) {
        true
    } else if al_truthy(&(xav_a64_csp_span_hits_p(al_at(al_at(sp, 1), i), off, true))) {
        None
    } else {
        xav_a64_csp_no_load_p(sp, al_wrap((i + 1)), k, off)
    }
}

/// Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
// local
fn xav_a64_csp_first_touch(v: Vec<Val>, sp: Vec<Val>, j: i64, n: i64, off: i64, any_p: bool) -> i64 {
    if ((j >= n) || al_truthy(&(xav_a64_csp_site_cut_p(al_at(v, j))))) {
        -1
    } else if ((al_truthy(&(any_p)) &&
            al_truthy(&(xav_a64_csp_span_hits_p(al_at(al_at(sp, 1), j), off, true)))) ||
        al_truthy(&(xav_a64_csp_span_hits_p(al_at(al_at(sp, 0), j), off, None)))) {
        j
    } else {
        xav_a64_csp_first_touch(v, sp, al_wrap((j + 1)), n, off, any_p)
    }
}

/// Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
// local
fn xav_a64_csp_word_src(v: Vec<Val>, sp: Vec<Val>, j: i64, off: i64) -> i64 {
    let ins = al_at(v, j);
    let s = al_at(al_at(sp, 0), j);
    if (!pairp(s)) {
        -1
    } else if (al_truthy(&(member(head(ins), vec![sym("stur-x"), sym("str-x")]))) && (head(s) == off)) {
        xav_i1(ins)
    } else if (al_eq(head(ins), sym("stp-off")) && (head(s) == off)) {
        xav_i1(ins)
    } else if (al_eq(head(ins), sym("stp-off")) && (al_wrap((head(s) + 8)) == off)) {
        xav_i2(ins)
    } else {
        -1
    }
}

/// True when GPR `r` holds nil at the scrub store after `lo`: scanning back from `j`, a `(movz r 7 0)` comes before any
/// instruction other than a store or a frame address computation that names `r`.
// local
fn xav_a64_csp_nil_src_p(v: Vec<Val>, j: i64, lo: i64, r: i64) -> bool {
    if (j <= lo) {
        None
    } else if (al_at(v, j) == vec![sym("movz"), r, 7, 0]) {
        true
    } else if pairp(xav_a64_csp_store_span(al_at(v, j))) {
        xav_a64_csp_nil_src_p(v, al_wrap((j - 1)), lo, r)
    } else if (!((xav_a64_gpr_write_mask(al_at(v, j)) & xav_bit(r)) == 0)) {
        None
    } else {
        xav_a64_csp_nil_src_p(v, al_wrap((j - 1)), lo, r)
    }
}

/// Reload index of save entry `e` = `(rg off)` of the `bl` at `k` (run start `s`), or -1 when it is no save/reload pair:
/// the word's last store before the call is the save of `rg` and no load reads it before the call, and the first access
/// after the call is the reload of `rg`.
// local
fn xav_a64_csp_save_reload(v: Vec<Val>, sp: Vec<Val>, k: i64, s: i64, e: Vec<Val>) -> i64 {
    let off = nth(1, e);
    let si = xav_a64_csp_last_store(sp, al_wrap((k - 1)), s, off);
    let ri = if ((si >= 0) &&
            (!((member(e, xav_a64_csp_acc_ents(v, sp, si, None))).is_none())) &&
            al_truthy(&(xav_a64_csp_no_load_p(sp, al_wrap((si + 1)), k, off)))) {
        xav_a64_csp_first_touch(v, sp, al_wrap((k + 1)), v.len(), off, true)
    } else {
        -1
    };
    if ((ri >= 0) && (!((member(e, xav_a64_csp_acc_ents(v, sp, ri, true))).is_none()))) {
        ri
    } else {
        -1
    }
}

/// True when the GC slot `off` reloaded at `ri` is next stored with the nil scrub from `x16` / `x17` (set to nil after the
/// call at `k`).
// local
fn xav_a64_csp_scrubbed_p(v: Vec<Val>, sp: Vec<Val>, ri: i64, off: i64, k: i64) -> bool {
    let sc = xav_a64_csp_first_touch(v, sp, al_wrap((ri + 1)), v.len(), off, None);
    if (sc >= 0) {
        {
            let r = xav_a64_csp_word_src(v, sp, sc, off);
            if ((r == 16) || (r == 17)) {
                xav_a64_csp_nil_src_p(v, al_wrap((sc - 1)), k, r)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Class of a plan entry: `fp` for a D register, `val` for a GC slot, `raw` otherwise.
// local
fn xav_a64_csp_class(rg: Val, off: i64, nn: i64) -> String {
    if (head(rg) == "d") {
        "fp"
    } else if al_truthy(&(xav_a64_csp_in_fp_p(off, nn))) {
        "val"
    } else {
        "raw"
    }
}

/// `(plan . unscrubbed)` of the `bl` at `k`: the save/reload pairs of caller-saved registers in its run (GC slots
/// only when scrubbed with nil after the reload) as `(rg class off)`, and the GC slot pairs left unscrubbed.
pub fn xav_a64_csp_recognize(v: Vec<Val>, sp: Vec<Val>, k: i64, nn: i64) -> Val {
    let s = xav_a64_csp_run_start(v, al_wrap((k - 1)));
    let ss = xav_list_fold(
        (|acc: Vec<Val>, j| -> Vec<Val> {
            append(xav_a64_csp_acc_ents(v, sp, j, None), acc)
        }),
        None,
        xav_a64_csp_range(s, k, None)
    );
    xav_list_fold(
        (|acc: Val, e| -> Val {
            let cls = xav_a64_csp_class(nth(0, e), nth(1, e), nn);
            let ent = vec![nth(0, e), cls, nth(1, e)];
            let ri = if al_truthy(&(member(ent, head(acc)))) {
                -1
            } else {
                xav_a64_csp_save_reload(v, sp, k, s, e)
            };
            if (ri < 0) {
                acc
            } else if ((!(cls == "val")) || al_truthy(&(xav_a64_csp_scrubbed_p(v, sp, ri, nth(1, e), k)))) {
                cons(cons(ent, head(acc)), tail(acc))
            } else {
                cons(head(acc), cons(ent, tail(acc)))
            }
        }),
        cons(None, None),
        ss
    )
}

/// Indices [s, e) as a list.
// local
fn xav_a64_csp_range(s: i64, e: i64, acc: Vec<Val>) -> Vec<Val> {
    if (s >= e) {
        reverse(acc)
    } else {
        xav_a64_csp_range(al_wrap((s + 1)), e, cons(s, acc))
    }
}

/// True when the entry lists `a` and `b` hold the same members.
// local
fn xav_a64_csp_set_eq_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if (xav_list_len(a) == xav_list_len(b)) {
        xav_list_fold(
            (|ok: bool, x| -> bool {
                (if al_truthy(&(ok)) { (!((member(x, b)).is_none())) } else { None })
            }),
            true,
            a
        )
    } else {
        None
    }
}

/// True when `ins` writes plan register `rg`.
// local
fn xav_a64_csp_writes_p(ins: Vec<Val>, rg: Val) -> bool {
    if (head(rg) == "x") {
        (!((xav_a64_gpr_write_mask(ins) & xav_bit(tail(rg))) == 0))
    } else {
        al_or(
            member(head(ins), vec![sym("bl"), sym("blr")]),
            || (!((xav_a64_fp_dest_mask(ins) & xav_bit(tail(rg))) == 0))
        )
    }
}

/// A-CSP-5: between the call at `k` and the reload at `ri`, a saved register (an ABI result register `x0..x7` / `d0..d7`
/// included: a result is captured by reading it, never by writing the saved register) is never written, except by the
/// far-offset address `sub Xr, x29, #k` of its own `ldr Xr, [Xr]` reload.
// local
fn xav_a64_csp_reload_err(v: Vec<Val>, j: i64, ri: i64, rg: Val) -> Option<String> {
    if (j >= ri) {
        None
    } else if ((head(rg) == "x") &&
        (xav_i2(al_at(v, ri)) == tail(rg)) &&
        al_truthy(&(xav_a64_csp_addr_chain_p(v, j, ri, tail(rg))))) {
        None
    } else if ((head(rg) == "x") &&
        (tail(rg) >= 1) &&
        (tail(rg) <= 7) &&
        (al_at(v, j) == vec![sym("csel"), tail(rg), tail(rg), 16, "gt"]) &&
        (j > 0) &&
        al_eq(head(al_at(v, al_wrap((j - 1)))), sym("ccmp-i"))) {
        xav_a64_csp_reload_err(v, al_wrap((j + 1)), ri, rg)
    } else if al_truthy(&(xav_a64_csp_writes_p(al_at(v, j), rg))) {
        concat("@", j.to_string(), ": saved ", head(rg), tail(rg).to_string(), " written between the call and its reload")
    } else {
        xav_a64_csp_reload_err(v, al_wrap((j + 1)), ri, rg)
    }
}

/// True when v[j, ri) is the far-offset address chain of register `r` for its reload at `ri`: immediate adds and
/// subtracts into `r`, the first from x29, the others from `r`.
// local
fn xav_a64_csp_addr_chain_p(v: Vec<Val>, j: i64, ri: i64, r: i64) -> bool {
    if (j >= ri) {
        true
    } else if al_truthy(&({
        let ins = al_at(v, j);
        if al_truthy(&(member(head(ins), vec![sym("sub-i"), sym("sub-i12"), sym("add-i"), sym("add-i12")]))) {
            ((xav_i1(ins) == r) && ((xav_i2(ins) == 29) || (xav_i2(ins) == r)))
        } else {
            None
        }
    })) {
        xav_a64_csp_addr_chain_p(v, al_wrap((j + 1)), ri, r)
    } else {
        None
    }
}

/// All per-entry site rules for the plan `ents` of the `bl` at `k` (`nn` the counted slot count): the save area matches
/// the class and no saved register is overwritten before its reload.
// local
fn xav_a64_csp_site_ents_err(v: Vec<Val>, sp: Vec<Val>, k: i64, ents: Vec<Val>, nn: i64) -> Option<String> {
    if ents.is_none() {
        None
    } else {
        let e = head(ents);
        let off = nth(2, e);
        let val_p = (nth(1, e) == "val");
        let s = xav_a64_csp_run_start(v, al_wrap((k - 1)));
        let ri = xav_a64_csp_save_reload(v, sp, k, s, vec![nth(0, e), off]);
        let area_ok = if al_truthy(&(val_p)) {
            xav_a64_csp_in_fp_p(off, nn)
        } else {
            (al_wrap((off + 8)) <= al_wrap((-8 * al_wrap((nn + 1)))))
        };
        let re = if (al_truthy(&(area_ok)) && (ri >= 0)) {
            xav_a64_csp_reload_err(v, al_wrap((k + 1)), ri, nth(0, e))
        } else {
            None
        };
        if (!al_truthy(&(area_ok))) {
            concat("plan entry ", e.to_string(), " save slot does not match its class")
        } else if (ri < 0) {
            concat("plan entry ", e.to_string(), " is not saved and reloaded around its call")
        } else if (!re.is_none()) {
            re
        } else {
            xav_a64_csp_site_ents_err(v, sp, k, tail(ents), nn)
        }
    }
}

/// Normalized `(rg class off)` of a parsed plan entry, or nil when its register name is invalid.
// local
fn xav_a64_csp_norm_ent(e: Vec<Val>) -> Val {
    let rg = xav_a64_csp_reg(nth(0, e));
    if rg.is_none() {
        None
    } else {
        vec![rg, xav_a64_csp_atom(nth(1, e)), nth(2, e)]
    }
}

/// Map `idx -> normalized plan` of the claimed sites, or a diagnostic (duplicate index, bad register name).
// local
fn xav_a64_csp_sites_map(sites: Val, m: HashMap<Val, Val>) -> Val {
    if sites.is_none() {
        m
    } else {
        let s = head(sites);
        let pl = xav_list_fold(
            (|acc: Val, e| -> Val {
                if (stringp(acc) || xav_a64_csp_norm_ent(e).is_none()) {
                    "bad"
                } else {
                    cons(xav_a64_csp_norm_ent(e), acc)
                }
            }),
            None,
            tail(nth(2, s))
        );
        if m.contains_key(nth(1, s)) {
            concat("duplicate site record at ", (nth(1, s)).to_string())
        } else if stringp(pl) {
            concat("site ", (nth(1, s)).to_string(), " names an invalid plan register")
        } else {
            xav_a64_csp_sites_map(tail(sites), map_put(m, nth(1, s), (if pl.is_none() { sym("empty") } else { pl })))
        }
    }
}

/// True for a call origin whose cold path may carry a cold-safepoint save plan: an allocation slow path `(rt alloc)` or
/// an unbound origin (a hot backend call such as a write-barrier `rt_rem_slot` keeps its spilled values in GC slots,
/// which are roots, and needs no scrub).
// local
fn xav_a64_csp_cold_capable_p(o: Val) -> bool {
    let h = xav_a64_csp_head(o);
    ((h == "none") || ((h == "rt") && (pairp(tail(o)) && (xav_a64_csp_atom(nth(1, o)) == "alloc"))))
}

// local
fn xav_a64_csp_sites_loop(v: Vec<Val>, sp: Vec<Val>, i: i64, n: i64, nn: i64, sm: HashMap<Val, Val>, k: i64, cm: HashMap<Val, Val>, skip: HashMap<Val, Val>) -> Option<String> {
    if (i >= n) {
        if (k == sm.len()) {
            None
        } else {
            "site record names an instruction that is no bl"
        }
    } else if ((!(al_eq(head(al_at(v, i)), sym("bl")))) || (skip.contains_key(i) && (!sm.contains_key(i)))) {
        xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, k, cm, skip)
    } else {
        let rr = xav_a64_csp_recognize(v, sp, i, nn);
        let rec = head(rr);
        let cl0 = al_map_get_or(sm, i, None);
        let cl = (if al_eq(cl0, sym("empty")) { None } else { cl0 });
        if (pairp(tail(rr)) &&
            (nth(2, al_map_get_or(cm, i, vec![i, vec![sym("none")], 1])) == 1) &&
            ((!cl0.is_none()) ||
                al_truthy(&(xav_a64_csp_cold_capable_p(nth(1, al_map_get_or(cm, i, vec![i, vec![sym("none")], 1]))))))) {
            concat("@", i.to_string(), ": GC slot saved and reloaded around the call without a nil scrub: ", tail(rr).to_string())
        } else if (rec.is_none() && cl0.is_none()) {
            xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, k, cm, skip)
        } else if cl0.is_none() {
            concat("@", i.to_string(), ": bl saves and reloads caller-saved registers but has no site record")
        } else if (tail(xav_a64_csp_origin(v, i, n)) == 0) {
            concat("@", i.to_string(), ": site record on a noreturn trap call")
        } else if (!(al_truthy(&(xav_a64_csp_set_eq_p(cl, rec))))) {
            concat("@", i.to_string(), ": site plan ", cl.to_string(), " differs from the machine saves and reloads ", rec.to_string())
        } else {
            let ee = xav_a64_csp_site_ents_err(v, sp, i, cl, nn);
            if stringp(ee) {
                concat("@", i.to_string(), ": ", ee)
            } else {
                xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, al_wrap((k + 1)), cm, skip)
            }
        }
    }
}

/// Set of the call indices whose record is an `(air ...)` origin of an AIR call that is no eligible cold safepoint: an
/// ordinary call, whose frame stores and loads around it are spills, not a save plan.
// local
fn xav_a64_csp_ordinary(prep: Vec<Val>, af: Val, cm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!vecp(af)) {
        HashMap::new()
    } else {
        al_map_fold((|m: HashMap<Val, Val>, j: i64, r| -> HashMap<Val, Val> {
            let o = nth(1, r);
            if ((xav_a64_csp_head(o) == "air") &&
                (xav_list_len(o) == 4) &&
                al_truthy(&(fixnump(nth(1, o)))) &&
                al_truthy(&(fixnump(nth(2, o)))) &&
                (!(al_truthy(&(xav_a64_csp_eligible_p(prep, af, nth(1, o), nth(2, o))))))) {
                map_put(m, j, true)
            } else {
                m
            }
        }), HashMap::new(), cm)
    }
}

/// A-CSP-1 eligibility in both directions: a site record on an AIR call is on the main-path call of an eligible one (a
/// backend call of an AIR instruction's lowering, such as an `(rt alloc)` slow path, keeps its machine-checked save
/// plan), and every eligible AIR call's machine call has a site record.
// local
fn xav_a64_csp_elig_err(prep: Vec<Val>, af: Vec<Val>, cm: HashMap<Val, Val>, sm: HashMap<Val, Val>, bound: HashMap<Val, Val>, ov: Vec<Val>) -> Option<String> {
    al_or(
        al_map_fold((|acc: Val, j: i64, pl| -> Val {
            if (!acc.is_none()) {
                acc
            } else {
                let rec = al_map_get_or(cm, j, None);
                let o = (if pairp(rec) { nth(1, rec) } else { None });
                let ow = (if (j < ov.len()) { al_at(ov, j) } else { None });
                if ((xav_a64_csp_head(o) == "air") &&
                    (xav_a64_csp_path(nth(3, o)) == "main") &&
                    al_truthy(&(xav_a64_csp_eligible_p(prep, af, nth(1, o), nth(2, o))))) {
                    None
                } else if (xav_a64_csp_head(o) == "air") {
                    concat("@", j.to_string(), ": site record on a call that is no eligible cold safepoint")
                } else if (vecp(ow) || al_eq(ow, sym("any"))) {
                    None
                } else {
                    concat("@", j.to_string(), ": site record on a call outside every AIR instruction")
                }
            }
        }), None, sm),
        || al_map_fold((|acc: Val, key: i64, cs| -> Val {
            if (!acc.is_none()) {
                acc
            } else {
                let bid = al_wrap(((key >> 16) - 1));
                let idx = al_wrap(((key & 65535) - 1));
                let m = xav_a64_csp_alist_v("main", cs);
                if (pairp(m) &&
                    al_truthy(&(xav_a64_csp_eligible_p(prep, af, bid, idx))) &&
                    (!sm.contains_key(head(m)))) {
                    concat("@", head(m).to_string(), ": eligible cold safepoint call (", bid.to_string(), " ", idx.to_string(), ") has no site record")
                } else {
                    None
                }
            }
        }), None, bound)
    )
}

/// Map `value name -> (bid idx pos)` of every instruction destination of `af`.
// local
fn xav_a64_csp_def_sites(af: Vec<Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            head(xav_list_fold(
                (|acc: Val, pi| -> Val {
                    cons(
                        head(xav_list_fold(
                            (|a: Val, d| -> Val {
                                cons(map_put(head(a), head(d), vec![al_at(b, 0), tail(acc), tail(a)]), al_wrap((tail(a) + 1)))
                            }),
                            cons(head(acc), 0),
                            nth(0, pi)
                        )),
                        al_wrap((tail(acc) + 1))
                    )
                }),
                cons(m, 0),
                al_at(b, 3)
            ))
        }),
        HashMap::new(),
        al_at(af, 1)
    )
}

/// Diagnostic for one def anchor `(path j res)` of value `nm` at `(bid idx pos)` with location `loc`, or nil: the
/// anchor lies in the instruction's range for its path, carries the value's result position, and writes the location
/// in a role of the op: an AIR call's result is written by its bound machine call (`x0`, `d0` for an `f64` / `f32`),
/// any other result by an instruction writing the register (a backend runtime call of the op's lowering: its `x0`),
/// never by the machine call of another AIR call.
// local
fn xav_a64_csp_anchor_err(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, bound: HashMap<Val, Val>, sp: Vec<Val>, nm: String, ds: Vec<Val>, a: Vec<Val>, loc: String, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>) -> Option<String> {
    if al_truthy(&(xav_a64_csp_dup_anchor_p(a))) {
        xav_a64_csp_dup_anchor_err(af, v, ov, nm, ds, a)
    } else {
        xav_a64_csp_main_anchor_err(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm)
    }
}

/// Diagnostic for a duplicate-range anchor `(dup J POS LOC)` of value `nm` at `(bid idx pos)`, or nil: index J lies in
/// a duplicate range of the value's AIR instruction, which is no call or identity copy, result position 0, and writes
/// register LOC.
// local
fn xav_a64_csp_dup_anchor_err(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, nm: String, ds: Vec<Val>, a: Vec<Val>) -> Option<String> {
    let j = nth(1, a);
    let ow = (if ((j >= 0) && (j < v.len())) { al_at(ov, j) } else { None });
    let pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds));
    let slot = xav_a64_csp_loc_slot(nth(3, a));
    if (!(vecp(ow) &&
        (al_at(ow, 2) == "dup") &&
        (al_at(ow, 0) == nth(0, ds)) &&
        (al_at(ow, 1) == nth(1, ds)))) {
        concat("duplicate def anchor of ", nm, " lies outside the duplicates of its AIR instruction")
    } else if (pi.is_none() ||
        al_truthy(&(xav_a64_csp_call_op_p(nth(1, pi)))) ||
        al_truthy(&(xav_a64_csp_copy_op_p(nth(1, pi)))) ||
        (!(nth(2, a) == 0)) ||
        (!(nth(2, ds) == 0))) {
        concat("duplicate def anchor of ", nm, " on no computed result")
    } else if (slot < 0) {
        concat("def location ", nth(3, a), " of ", nm, " is no register")
    } else if al_truthy(&(if (slot < 32) {
        ((xav_a64_gpr_write_mask(al_at(v, j)) & xav_bit(slot)) == 0)
    } else {
        ((xav_a64_fp_dest_mask(al_at(v, j)) & xav_bit(al_wrap((slot - 32)))) == 0)
    })) {
        concat("duplicate def anchor of ", nm, " does not write ", nth(3, a))
    } else {
        None
    }
}

/// xav-a64-csp-anchor-err of a main, fast, slow or cold path anchor.
// local
fn xav_a64_csp_main_anchor_err(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, bound: HashMap<Val, Val>, sp: Vec<Val>, nm: String, ds: Vec<Val>, a: Vec<Val>, loc: String, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>) -> Option<String> {
    let path = xav_a64_csp_path(nth(0, a));
    let j = nth(1, a);
    let pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds));
    let op = nth(1, pi);
    let slot = xav_a64_csp_loc_slot(loc);
    let ow = (if ((j >= 0) && (j < v.len())) { al_at(ov, j) } else { None });
    let ins = (if vecp(ow) { al_at(v, j) } else { None });
    let fp_p = member(al_map_get_or(al_at(af, 3), nm, "val"), vec!["f64", "f32"]);
    if al_truthy(&(xav_str_starts_with_p(loc, "="))) {
        xav_a64_csp_alias_err(af, v, hm, nm, ds, a, (&loc[1..loc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (!(vecp(ow) &&
        (al_at(ow, 0) == nth(0, ds)) &&
        (al_at(ow, 2) == path) &&
        ((al_at(ow, 1) == nth(1, ds)) ||
            al_truthy(&(xav_a64_csp_fused_into_p(hm, v, nth(0, ds), nth(1, ds), al_at(ow, 1))))))) {
        concat("def anchor of ", nm, " lies outside the ", path, " range of its AIR instruction")
    } else if (!(nth(2, a) == nth(2, ds))) {
        concat("def anchor of ", nm, " names result position ", (nth(2, a)).to_string())
    } else if (slot < 0) {
        concat("def location ", loc, " of ", nm, " is no register")
    } else if (al_truthy(&(xav_a64_csp_call_op_p(op))) && (nth(2, ds) == 0)) {
        if ((xav_a64_csp_alist_v(path, al_map_get_or(bound, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)) == cons(j, path)) &&
            (loc == (if al_truthy(&(fp_p)) { "d0" } else { "x0" }))) {
            None
        } else {
            concat("def of call result ", nm, " is not its machine call writing ", (if al_truthy(&(fp_p)) { "d0" } else { "x0" }))
        }
    } else if (al_truthy(&(xav_a64_csp_call_op_p(op))) &&
        (xav_a64_csp_alist_v(path, al_map_get_or(bound, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)) == cons(j, path))) {
        if (loc == xav_a64_csp_abi_res(nth(0, pi), nth(2, ds), 0, 0, 0)) {
            None
        } else {
            concat("def of call result ", nm, " at its call is not its ABI result register")
        }
    } else if (al_truthy(&(member(head(ins), vec![sym("bl"), sym("blr")]))) &&
        (xav_a64_csp_head(nth(1, al_map_get_or(cm, j, vec![j, vec![sym("air")], 0]))) == "air")) {
        concat("def of ", nm, " is bound to the call of another AIR instruction")
    } else if (al_truthy(&(member(head(ins), vec![sym("bl"), sym("blr")]))) && (!(loc == "x0"))) {
        concat("def of ", nm, " at a backend call is not its result x0")
    } else if al_truthy(&(if (slot < 32) {
        ((xav_a64_gpr_write_mask(ins) & xav_bit(slot)) == 0)
    } else {
        ((xav_a64_fp_dest_mask(ins) & xav_bit(al_wrap((slot - 32)))) == 0)
    })) {
        concat("def anchor of ", nm, " does not write ", loc)
    } else {
        None
    }
}

/// ABI register of result `pos` of the destinations `ds` (`(name . type)`) of a multi-result call: `x<g>` / `d<f>` with
/// `g` / `f` the GPR and FP results before it (from position `i`), "" past the eighth of its class.
// local
fn xav_a64_csp_abi_res(ds: Vec<Val>, pos: i64, i: i64, g: i64, f: i64) -> String {
    let fp_p = (if pairp(ds) { member(tail(head(ds)), vec!["f64", "f32"]) } else { None });
    if ds.is_none() {
        ""
    } else if (i == pos) {
        if ((if al_truthy(&(fp_p)) { f } else { g }) >= 8) {
            ""
        } else if al_truthy(&(fp_p)) {
            concat("d", f.to_string())
        } else {
            concat("x", g.to_string())
        }
    } else {
        xav_a64_csp_abi_res(tail(ds), pos, al_wrap((i + 1)), (if al_truthy(&(fp_p)) { g } else { al_wrap((g + 1)) }), (if al_truthy(&(fp_p)) { al_wrap((f + 1)) } else { f }))
    }
}

/// True for the one-operand AIR-L identity ops (same-width bit reinterpretations, moves and refinements), whose result
/// holds its operand's bits (a load is no identity: it reads memory at its operand).
// local
fn xav_a64_csp_copy_op_p(op: String) -> bool {
    member(
        op,
        vec!["l.val.bits", "l.bits.val", "l.bitcast", "l.mov", "h.refine", "l.ptr.val", "l.val.ptr"]
    )
}

/// True when no instruction of v[s, e) writes a register other than the scratch `x16` / `x17` (stores and compares
/// only: RA glue of a copy).
// local
fn xav_a64_csp_no_reg_write_p(v: Vec<Val>, s: i64, e: i64) -> bool {
    if (s >= e) {
        true
    } else if (al_at(v, s) == vec![sym("mov-rr"), 29, 31]) {
        xav_a64_csp_no_reg_write_p(v, al_wrap((s + 1)), e)
    } else if (!((xav_a64_gpr_write_mask(al_at(v, s)) & al_wrap((al_wrap((2147483647 - 65536)) - 131072))) == 0)) {
        None
    } else if (!(xav_a64_fp_dest_mask(al_at(v, s)) == 0)) {
        None
    } else {
        xav_a64_csp_no_reg_write_p(v, al_wrap((s + 1)), e)
    }
}

/// Diagnostic for a copy binding `(main -1 0)` / `=SRC` of value `nm` at `(bid idx pos)`, or nil: an identity AIR
/// instruction (xav-a64-csp-copy-op-p, or `l.fix.word` of a tag-0 word) whose range writes no register and whose only
/// operand is `src` (the result shares its operand's token).
// local
fn xav_a64_csp_alias_err(af: Vec<Val>, v: Vec<Val>, hm: HashMap<Val, Val>, nm: String, ds: Vec<Val>, a: Vec<Val>, src: String) -> Option<String> {
    let pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds));
    let h = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None);
    let op = nth(1, pi);
    if ((nth(1, a) == -1) &&
        (nth(2, a) == 0) &&
        pairp(h) &&
        al_truthy(&(xav_a64_csp_no_reg_write_p(v, nth(0, h), nth(1, h)))) &&
        (xav_a64_csp_uses(pi, None) == vec![src]) &&
        (al_truthy(&(xav_a64_csp_copy_op_p(op))) ||
            ((op == "l.fix.word") && al_truthy(&(xav_air_clauses_has_attr_p(nth(3, pi), "tag0")))))) {
        None
    } else {
        concat("copy binding of ", nm, " to ", src, " is no codeless identity instruction")
    }
}

/// True when AIR instruction `(bid, idx)` has a hot range of no code (empty, or its block's label only) and `i2` is the
/// nearest instruction of its block with code after it or before it (the neighbour its lowering was merged into).
// local
fn xav_a64_csp_fused_into_p(hm: HashMap<Val, Val>, v: Vec<Val>, bid: i64, idx: i64, i2: i64) -> bool {
    let h = al_map_get_or(hm, xav_a64_csp_pk(bid, idx), None);
    if pairp(h) {
        if al_truthy(&(xav_a64_csp_nocode_p(v, nth(0, h), nth(1, h)))) {
            al_or(
                if (i2 > idx) {
                    xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((idx + 1)), i2)
                } else {
                    None
                },
                || if (i2 < idx) {
                    xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((i2 + 1)), idx)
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

/// True when v[s, e) holds no instruction but labels.
// local
fn xav_a64_csp_nocode_p(v: Vec<Val>, s: i64, e: i64) -> bool {
    if (s >= e) {
        true
    } else if (!(al_eq(head(al_at(v, s)), sym("lbl")))) {
        None
    } else {
        xav_a64_csp_nocode_p(v, al_wrap((s + 1)), e)
    }
}

/// True when the hot ranges of instructions [i, k) of block `bid` hold no code (xav-a64-csp-nocode-p).
// local
fn xav_a64_csp_nocode_between_p(hm: HashMap<Val, Val>, v: Vec<Val>, bid: i64, i: i64, k: i64) -> bool {
    if (i >= k) {
        true
    } else if al_truthy(&({
        let h = al_map_get_or(hm, xav_a64_csp_pk(bid, i), None);
        (pairp(h) && (!(al_truthy(&(xav_a64_csp_nocode_p(v, nth(0, h), nth(1, h)))))))
    })) {
        None
    } else {
        xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((i + 1)), k)
    }
}

/// True when the hot ranges of instructions [i, k) of block `bid` are all empty.
// local
fn xav_a64_csp_empty_between_p(hm: HashMap<Val, Val>, bid: i64, i: i64, k: i64) -> bool {
    if (i >= k) {
        true
    } else if al_truthy(&({
        let h = al_map_get_or(hm, xav_a64_csp_pk(bid, i), None);
        (pairp(h) && (nth(0, h) < nth(1, h)))
    })) {
        None
    } else {
        xav_a64_csp_empty_between_p(hm, bid, al_wrap((i + 1)), k)
    }
}

/// A-CSP-0 def check: `(values err defmap aliases)` with `defmap` mapping each anchor index to its `(name . slot)` writes
/// (and -2 to the parameter register map of xav-a64-csp-param-locs); every record names an AIR value once, every anchor
/// checks (xav-a64-csp-anchor-err) and no two values share an anchor.
// local
fn xav_a64_csp_defs_check(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, bound: HashMap<Val, Val>, sp: Vec<Val>, ds0: Vec<Val>, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>) -> (Option<String>, HashMap<Val, Val>, HashMap<Val, Val>) {
    let dsites = xav_a64_csp_def_sites(af);
    let prm_p = (|d| -> bool {
        (nth(1, d) == vec![vec![sym("main"), -2, 0]])
    });
    let ds = xav_list_fold(
        (|a: Vec<Val>, d| -> Vec<Val> {
            if al_truthy(&(prm_p(d))) {
                a
            } else {
                append(a, vec![d])
            }
        }),
        None,
        ds0
    );
    let pl = xav_a64_csp_param_locs(af, xav_list_fold(
        (|a: Vec<Val>, d| -> Vec<Val> {
            if al_truthy(&(prm_p(d))) {
                cons(d, a)
            } else {
                a
            }
        }),
        None,
        ds0
    ));
    let r = if stringp(pl) {
        vec![pl, HashMap::new()]
    } else {
        xav_a64_csp_defs_fold(af, v, ov, bound, sp, ds, dsites, hm, cm)
    };
    (nth(0, r), (if stringp(pl) { nth(1, r) } else { map_put(nth(1, r), -2, pl) }), xav_list_fold(
        (|m: HashMap<Val, Val>, d| -> HashMap<Val, Val> {
            if al_truthy(&(xav_str_starts_with_p(nth(2, d), "="))) {
                map_put(m, nth(0, d), (&(nth(2, d))[1..(nth(2, d)).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                m
            }
        }),
        HashMap::new(),
        ds
    ))
}

/// Map `parameter -> register slot` of the block-parameter records `ps` (`(NAME ((main -2 0)) LOC)`: the register a block
/// parameter takes at its block's entry), or a diagnostic (no block parameter of `af`, a duplicate, no register).
// local
fn xav_a64_csp_param_locs(af: Vec<Val>, ps: Vec<Val>) -> Val {
    let all = xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, p| -> HashMap<Val, Val> {
                    map_put(m2, head(p), true)
                }),
                m,
                al_at(b, 2)
            )
        }),
        HashMap::new(),
        al_at(af, 1)
    );
    xav_list_fold(
        (|acc, d| -> Val {
            if stringp(acc) {
                acc
            } else if (!(all.contains_key(nth(0, d)))) {
                concat("parameter record names no block parameter: ", nth(0, d))
            } else if acc.contains_key(nth(0, d)) {
                concat("duplicate parameter record of ", nth(0, d))
            } else if (xav_a64_csp_param_loc_slot(nth(2, d)) == -1) {
                concat("parameter location ", nth(2, d), " of ", nth(0, d), " is no register")
            } else {
                map_put(acc, nth(0, d), xav_a64_csp_param_loc_slot(nth(2, d)))
            }
        }),
        HashMap::new(),
        ps
    )
}

/// Fold of xav-a64-csp-defs-check over the def records `ds`: `(err defmap seen)`.
// local
fn xav_a64_csp_defs_fold(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, bound: HashMap<Val, Val>, sp: Vec<Val>, ds: Vec<Val>, dsites: HashMap<Val, Val>, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>) -> Vec<Val> {
    xav_list_fold(
        (|acc: Val, d: Val| -> Val {
            let err = nth(0, acc);
            let dm = nth(1, acc);
            let seen = nth(2, acc);
            if (!err.is_none()) {
                acc
            } else if seen.contains_key(nth(0, d)) {
                vec![concat("duplicate def record of ", nth(0, d)), dm, seen]
            } else if (!(dsites.contains_key(nth(0, d)))) {
                vec![concat("def record names no AIR-L value: ", nth(0, d)), dm, seen]
            } else {
                let ae = xav_list_fold(
                    (|e: Val, a| -> Val {
                        if e.is_none() {
                            xav_a64_csp_anchor_err(af, v, ov, bound, sp, nth(0, d), dsites.get(nth(0, d)), a, nth(2, d), hm, cm)
                        } else {
                            e
                        }
                    }),
                    None,
                    nth(1, d)
                );
                if (!ae.is_none()) {
                    vec![ae, dm, seen]
                } else if ((!(al_truthy(&(xav_str_starts_with_p(nth(2, d), "="))))) &&
                    al_truthy(&(xav_list_fold(
                        (|acc2: bool, a| -> bool {
                            if al_truthy(&(acc2)) {
                                acc2
                            } else {
                                xav_list_fold(
                                    (|x: bool, w| -> bool {
                                        if al_truthy(&(x)) {
                                            x
                                        } else {
                                            (nth(1, w) == xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(a, nth(2, d))))
                                        }
                                    }),
                                    None,
                                    al_map_get_or(dm, nth(1, a), None)
                                )
                            }
                        }),
                        None,
                        nth(1, d)
                    )))) {
                    vec![concat("two values share the def anchor of ", nth(0, d)), dm, seen]
                } else {
                    vec![
                        None,
                        if al_truthy(&(xav_str_starts_with_p(nth(2, d), "="))) {
                            dm
                        } else {
                            xav_list_fold(
                                (|m: HashMap<Val, Val>, a| -> HashMap<Val, Val> {
                                    map_put(m, nth(1, a), cons(
                                        vec![
                                            nth(0, d),
                                            xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(a, nth(2, d))),
                                            al_or(
                                                xav_a64_csp_dup_anchor_p(a),
                                                || xav_a64_csp_in_own_p(hm, dsites.get(nth(0, d)), nth(1, a))
                                            )
                                        ],
                                        al_map_get_or(m, nth(1, a), None)
                                    ))
                                }),
                                dm,
                                nth(1, d)
                            )
                        },
                        map_put(seen, nth(0, d), true)
                    ]
                }
            }
        }),
        vec![None, HashMap::new(), HashMap::new()],
        ds
    )
}

/// Watch map `j -> ((r1 . names) | (avail . names) ...)` of the site calls `sites` (`(j bid idx held)`, `held` the names
/// some register or frame word holds just before the call): no `ptr` or vector live across the call and every `val` of
/// `L(c)` rooted (xav-a64-csp-r1-err), and every value of `L(c)` held before the call and every result of the call still
/// available after the call, at every later instruction of the call's block that reads it and,
/// when it is live out, where the call's straight-line run ends or at the block's terminator, or after the block's last
/// instruction when the terminator has no code of its own (key `-2 - j`, checked once instruction `j` ran) (A-CSP-5: a
/// missing or wrong reload, or a reload overwriting a result before its capture, loses a token).
// local
fn xav_a64_csp_watches(af: Vec<Val>, li: Vec<Val>, hm: HashMap<Val, Val>, cm_cold: HashMap<Val, Val>, sites: Vec<Val>, w: HashMap<Val, Val>, al: HashMap<Val, Val>, v: Vec<Val>, cs: HashMap<Val, Val>, gcs: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if sites.is_none() {
        w
    } else {
        let s = head(sites);
        let j = nth(0, s);
        let bid = nth(1, s);
        let idx = nth(2, s);
        let la = xav_a64_csp_live_across(af, li, bid, idx);
        let lc0 = xav_list_fold(
            (|a: Vec<Val>, nm| -> Vec<Val> {
                if cs.contains_key(nm) {
                    a
                } else {
                    cons(xav_a64_csp_root(al, nm, 16), a)
                }
            }),
            None,
            la
        );
        let lty = xav_list_fold(
            (|m: HashMap<Val, Val>, nm| -> HashMap<Val, Val> {
                if cs.contains_key(nm) {
                    m
                } else {
                    let r = xav_a64_csp_root(al, nm, 16);
                    let ty = if al_truthy(&(member(al_map_get_or(gcs, r, None), vec![sym("b1"), sym("tag0")]))) {
                        "i64"
                    } else {
                        al_map_get_or(al_at(af, 3), nm, "val")
                    };
                    if (al_map_get_or(m, r, "") == "val") {
                        m
                    } else {
                        map_put(m, r, ty)
                    }
                }
            }),
            HashMap::new(),
            la
        );
        let lc = xav_list_fold(
            (|a: Vec<Val>, nm| -> Vec<Val> {
                if (nth(3, s)).contains_key(nm) {
                    cons(nm, a)
                } else {
                    a
                }
            }),
            None,
            lc0
        );
        let pi = xav_a64_csp_air_ins(af, bid, idx);
        let res = if al_truthy(&(xav_a64_csp_call_op_p(nth(1, pi)))) {
            xav_list_fold(
                (|a: Vec<Val>, d| -> Vec<Val> {
                    cons(xav_a64_csp_root(al, head(d), 16), a)
                }),
                None,
                nth(0, pi)
            )
        } else {
            None
        };
        let ni = (al_at(al_at(al_at(af, 10), bid), 6)).len();
        let w1 = map_put(w, j, cons(
            cons(
                sym("r1"),
                al_map_fold((|a: Vec<Val>, nm, ty| -> Vec<Val> {
                    cons(cons(nm, ty), a)
                }), None, lty)
            ),
            al_map_get_or(w, j, None)
        ));
        let tr = al_map_get_or(hm, xav_a64_csp_pk(bid, ni), None);
        let lt = xav_a64_csp_live_before(af, li, bid, al_wrap((ni - 1)));
        let lco = xav_list_fold(
            (|a: Vec<Val>, nm| -> Vec<Val> {
                if al_truthy(&(xav_a64_csp_live_root_p(lt, al, nm))) {
                    cons(nm, a)
                } else {
                    a
                }
            }),
            None,
            append(res, lc)
        );
        let tj0 = (if (!pairp(tr)) { -1 } else { (if (nth(0, tr) < nth(1, tr)) { nth(0, tr) } else { al_wrap((xav_a64_csp_blk_last_end(hm, bid, ni, -1) - 1)) }) });
        let cut = xav_a64_csp_first_cut(v, al_wrap((j + 1)), tj0);
        let lbl_cut_p = (
            ((cut >= 0) && al_eq(head(al_at(v, cut)), sym("lbl"))) ||
            ((cut < 0) && ((tj0 > j) && al_eq(head(al_at(v, tj0)), sym("lbl"))))
        );
        let tj = (if ((cut >= 0) && al_eq(head(al_at(v, cut)), sym("lbl"))) { al_wrap((cut - 1)) } else { (if (cut >= 0) { cut } else { (if al_truthy(&(lbl_cut_p)) { al_wrap((tj0 - 1)) } else { tj0 }) }) });
        let post_p = if al_truthy(&(lbl_cut_p)) {
            lbl_cut_p
        } else {
            ((cut < 0) && (pairp(tr) && (nth(0, tr) >= nth(1, tr))))
        };
        let wk = (if al_truthy(&(post_p)) { al_wrap((-2 - tj)) } else { tj });
        let w2 = if ((tj > j) || (al_truthy(&(post_p)) && (tj == j))) {
            map_put(w1, wk, cons(cons(sym("avail"), lco), al_map_get_or(w1, wk, None)))
        } else {
            w1
        };
        let iv = al_at(al_at(al_at(af, 10), bid), 6);
        let w3 = xav_a64_csp_cold_watch(v, cm_cold, bid, idx, j, lc, res, lco, iv, ni, al, w2);
        xav_a64_csp_watches(af, li, hm, cm_cold, tail(sites), xav_a64_csp_blk_watches(
            iv,
            al_wrap((idx + 1)),
            ni,
            hm,
            bid,
            idx,
            j,
            tj,
            al,
            xav_a64_csp_set_of(append(res, lc)),
            w3
        ), al, v, cs, gcs)
    }
}

/// Watch point of a use at position `u` of block `bid` (hot range start `s0`) after the call at `j` (position `idx`):
/// `s0` when the use's range has code, else the start of the nearest earlier position's non-empty range after `j` (its
/// lowering merged into that code, which may read the value first), else `s0`.
// local
fn xav_a64_csp_use_point(hm: HashMap<Val, Val>, bid: i64, u: i64, idx: i64, j: i64, s0: i64) -> i64 {
    let h = al_map_get_or(hm, xav_a64_csp_pk(bid, u), None);
    if (pairp(h) && (nth(0, h) < nth(1, h))) {
        if (nth(0, h) > j) {
            nth(0, h)
        } else {
            s0
        }
    } else if (u <= al_wrap((idx + 1))) {
        s0
    } else {
        let p = xav_a64_csp_use_point(hm, bid, al_wrap((u - 1)), idx, j, s0);
        if (p > j) {
            p
        } else {
            s0
        }
    }
}

/// Set of the constant values of `af`: `h.const` results and the one-operand identities of no variable (a constant `f64`
/// bit pattern), whose words the collector never moves, so they need no root and the register allocator rebuilds them at
/// their uses.
// local
fn xav_a64_csp_consts(af: Vec<Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, pi: Vec<Val>| -> HashMap<Val, Val> {
                    let ds = nth(0, pi);
                    if (pairp(ds) &&
                        tail(ds).is_none() &&
                        pairp(head(ds)) &&
                        (xav_a64_csp_uses(pi, None)).is_none() &&
                        ((nth(1, pi) == "h.const") || al_truthy(&(xav_a64_csp_copy_op_p(nth(1, pi)))))) {
                        map_put(m2, head(head(ds)), xav_a64_csp_const_word(pi))
                    } else {
                        m2
                    }
                }),
                m,
                al_at(b, 3)
            )
        }),
        HashMap::new(),
        al_at(af, 1)
    )
}

/// Set of the value names state `st` holds (a register or frame word with its strong or weak token), nil: none.
// local
fn xav_a64_csp_held_names(st: Val) -> HashMap<Val, Val> {
    if (!vecp(st)) {
        HashMap::new()
    } else {
        let add = (|m: HashMap<Val, Val>, x| -> HashMap<Val, Val> {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, nm| -> HashMap<Val, Val> {
                    map_put(m2, nm, true)
                }),
                m,
                xav_a64_csp_tnames(x)
            )
        });
        al_map_fold((|m: HashMap<Val, Val>, k: i64, x| -> HashMap<Val, Val> {
            add(m, x)
        }), xav_list_fold(
            (|m: HashMap<Val, Val>, r| -> HashMap<Val, Val> {
                add(m, al_at(st, r))
            }),
            HashMap::new(),
            xav_a64_csp_all_slots(63, None)
        ), al_at(st, 64))
    }
}

/// Index of the first instruction of v[i, e) that ends a site scan (xav-a64-csp-site-cut-p), or -1: where the straight
/// line after a site call leaves it (code a pass duplicated after the call stays inside its owner's range).
// local
fn xav_a64_csp_first_cut(v: Vec<Val>, i: i64, e: i64) -> i64 {
    if (i >= e) {
        -1
    } else if al_truthy(&(xav_a64_csp_site_cut_p(al_at(v, i)))) {
        i
    } else {
        xav_a64_csp_first_cut(v, al_wrap((i + 1)), e)
    }
}

/// End of the last non-empty hot range of block `bid` among its positions [0, i] (`best`: the largest so far), or -1.
// local
fn xav_a64_csp_blk_last_end(hm: HashMap<Val, Val>, bid: i64, i: i64, best: i64) -> i64 {
    if (i < 0) {
        best
    } else {
        let h = al_map_get_or(hm, xav_a64_csp_pk(bid, i), None);
        xav_a64_csp_blk_last_end(hm, bid, al_wrap((i - 1)), (if (pairp(h) && (nth(0, h) < nth(1, h)) && (nth(1, h) > best)) { nth(1, h) } else { best }))
    }
}

/// `(vec af ranges)` of the imap section `im` under prepared module `prep`: the bound AIR function (nil for an AIR-free
/// dump or an `a64-aead-hw` leaf) and the range entries, or a diagnostic string.
// local
fn xav_a64_csp_bind_fn(prep: Vec<Val>, im: Val, ds: Val) -> Val {
    let fnf = (if pairp(tail(im)) { nth(1, im) } else { None });
    let named = (pairp(fnf) && ((xav_a64_csp_head(fnf) == "fn") && (xav_list_len(fnf) == 2)));
    let nm = (if al_truthy(&(named)) { xav_a64_csp_atom(nth(1, fnf)) } else { "" });
    let af = (if al_truthy(&(named)) { al_map_get_or(al_at(prep, 2), nm, None) } else { None });
    if (al_at(prep, 1)).is_none() {
        if (tail(im).is_none() && ds.is_none()) {
            vec![None, None]
        } else {
            "imap/def bindings in a dump without AIR-L"
        }
    } else if (!al_truthy(&(named))) {
        "csp-v1 imap does not name its AIR-L function"
    } else if af.is_none() {
        concat("csp-v1 imap names no AIR-L function of the dump: ", nm)
    } else if al_truthy(&(xav_air_list_has_id_p(al_at(af, 5), "a64-aead-hw"))) {
        if (tail(tail(im)).is_none() && ds.is_none()) {
            vec![None, None]
        } else {
            "an a64-aead-hw leaf carries no AIR binding"
        }
    } else {
        vec![af, tail(tail(im))]
    }
}

/// Diagnostic for the `(ev 1 ...)` element `ev` of entry `fent` over machine vector `v` (prepared module `prep`), or nil
/// when every csp-v1 record checks.
pub fn xav_a64_csp_check_ev(prep: Vec<Val>, fent: Vec<Val>, ev: Val, v: Vec<Val>) -> Option<String> {
    let sec = if (pairp(ev) && (xav_list_len(ev) >= 3)) {
        xav_a64_csp_find_sec(tail(tail(ev)), None)
    } else {
        "malformed evidence"
    };
    let ok_shape = if pairp(sec) {
        if (xav_list_len(sec) >= 7) {
            if al_truthy(&(fixnump(nth(1, sec)))) {
                if al_truthy(&(fixnump(nth(2, sec)))) {
                    (
                        (nth(1, sec) >= 0) &&
                        (
                            (nth(2, sec) >= -1) &&
                            (
                                (xav_a64_csp_head(nth(3, sec)) == "imap") &&
                                (
                                    (xav_a64_csp_head(nth(4, sec)) == "def") &&
                                    ((nth(5, sec) == vec![sym("use")]) && (xav_a64_csp_head(nth(6, sec)) == "calls"))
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
    };
    if stringp(sec) {
        sec
    } else if (!al_truthy(&(ok_shape))) {
        "malformed (csp-v1 N PEND (imap ...) (def ...) (use) (calls ...) site ...) section"
    } else if (!((xav_a64_csp_calls_shape_err(tail(nth(6, sec)))).is_none())) {
        xav_a64_csp_calls_shape_err(tail(nth(6, sec)))
    } else if (!((xav_a64_csp_sites_shape_err(xav_a64_csp_drop(sec, 7))).is_none())) {
        xav_a64_csp_sites_shape_err(xav_a64_csp_drop(sec, 7))
    } else if (!((xav_a64_csp_def_shape_err(tail(nth(4, sec)))).is_none())) {
        xav_a64_csp_def_shape_err(tail(nth(4, sec)))
    } else {
        let bf = xav_a64_csp_bind_fn(prep, nth(3, sec), tail(nth(4, sec)));
        if stringp(bf) {
            bf
        } else if (!((xav_a64_csp_imap_shape_err(al_at(bf, 1))).is_none())) {
            xav_a64_csp_imap_shape_err(al_at(bf, 1))
        } else {
            xav_a64_csp_check_body(prep, fent, sec, al_at(bf, 0), al_at(bf, 1), v)
        }
    }
}

/// Frame, binding and call checks of a well-formed csp-v1 section `sec` bound to `af` (nil: AIR-free).
// local
fn xav_a64_csp_check_body(prep: Vec<Val>, fent: Vec<Val>, sec: Vec<Val>, af: Val, es: Vec<Val>, v: Vec<Val>) -> Option<String> {
    let n = v.len();
    let nn = nth(1, sec);
    let fr = xav_a64_csp_frame(v);
    let cm = xav_a64_csp_calls_map(tail(nth(6, sec)), HashMap::new());
    let sm = xav_a64_csp_sites_map(xav_a64_csp_drop(sec, 7), HashMap::new());
    if (!((head(fr) == nn) && (tail(fr) == nth(2, sec)))) {
        concat("csp-v1 frame (N ", nn.to_string(), ", PEND ", (nth(2, sec)).to_string(), ") differs from the prologue (N ", head(fr).to_string(), ", PEND ", tail(fr).to_string(), ")")
    } else if ((nn > 0) && (!(nth(1, fent) == nn))) {
        concat("csp-v1 N ", nn.to_string(), " differs from the entry's counted slots ", (nth(1, fent)).to_string())
    } else if stringp(cm) {
        cm
    } else if stringp(sm) {
        sm
    } else if af.is_none() {
        xav_a64_csp_check_full(prep, None, v, cm, sm, None, tail(nth(4, sec)), nn, fent)
    } else {
        let (e1, b) = xav_a64_csp_imap_check(es, af, v);
        if (!e1.is_none()) {
            e1
        } else {
            xav_a64_csp_check_full(prep, af, v, cm, sm, b, tail(nth(4, sec)), nn, fent)
        }
    }
}

/// Call inventory, eligibility, def anchors and the site and token checks of an entry (`af` nil: AIR-free). Every
/// AIR-bearing function takes the full binding (no binding-free fallback): an imap, call or def record the machine code
/// does not match is a rejection.
// local
fn xav_a64_csp_check_full(prep: Vec<Val>, af: Val, v: Vec<Val>, cm: HashMap<Val, Val>, sm: HashMap<Val, Val>, b: Val, ds: Vec<Val>, nn: i64, fent: Vec<Val>) -> Option<String> {
    let n = v.len();
    let ov = (if vecp(b) { al_at(b, 0) } else { apply(vec, xav_a64_csp_nils(n, None)) });
    let (e2, bound) = xav_a64_csp_calls_loop(prep, af, v, 0, n, cm, ov, 0, HashMap::new());
    let sp = xav_a64_csp_spans(v, 0, n, None, None, None, None);
    let e2m = if (e2.is_none() && vecp(af)) {
        xav_a64_csp_missing_calls(prep, af, v, al_at(b, 1), al_at(b, 2), bound, 0)
    } else {
        None
    };
    if (!e2.is_none()) {
        e2
    } else if (!e2m.is_none()) {
        e2m
    } else if (vecp(af) && al_truthy(&(xav_a64_csp_elig_err(prep, af, cm, sm, bound, ov)))) {
        xav_a64_csp_elig_err(prep, af, cm, sm, bound, ov)
    } else if al_truthy(&(xav_a64_csp_sites_loop(v, sp, 0, n, nn, sm, 0, cm, xav_a64_csp_ordinary(prep, af, cm)))) {
        xav_a64_csp_sites_loop(v, sp, 0, n, nn, sm, 0, cm, xav_a64_csp_ordinary(prep, af, cm))
    } else if af.is_none() {
        xav_a64_csp_tokens(prep, None, v, cm, sm, None, HashMap::new(), HashMap::new(), nn, fent, sp, HashMap::new())
    } else {
        let (e3, dm, al) = xav_a64_csp_defs_check(af, v, ov, bound, sp, ds, al_at(b, 1), cm);
        if (!e3.is_none()) {
            e3
        } else {
            xav_a64_csp_tokens(prep, af, v, cm, sm, b, bound, dm, nn, fent, sp, al)
        }
    }
}

/// Map `j -> raw roots` over the safepoint calls of `cm` with an AIR owner in `ov`: the identity-class roots (`eqv`)
/// whose members live across the owner's instruction are all raw (an `l.val.bits` copy of a `val`, no `val` member) or
/// whose class is pointer-free anywhere (a `b1` or a fixnum, mapped to `b1` in the GC names `gcs`): the call leaves
/// their words alone (xav-a64-csp-stale).
// local
fn xav_a64_csp_raw_roots(af: Vec<Val>, cm: HashMap<Val, Val>, ov: Vec<Val>, eqv: HashMap<Val, Val>, gcs: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let li = xav_a64_csp_live_in(af);
    let pf = al_map_fold((|a: HashMap<Val, Val>, nm, ty| -> HashMap<Val, Val> {
        if al_truthy(&(member(al_map_get_or(gcs, xav_a64_csp_root(eqv, nm, 16), None), vec![sym("b1"), sym("tag0")]))) {
            map_put(a, nm, true)
        } else {
            a
        }
    }), HashMap::new(), al_at(af, 3));
    al_map_fold((|m: HashMap<Val, Val>, j: i64, r| -> HashMap<Val, Val> {
        let ow = (if ((j >= 0) && (j < ov.len())) { al_at(ov, j) } else { None });
        if (vecp(ow) && (nth(2, r) == 1)) {
            let ty = xav_list_fold(
                (|t1: HashMap<Val, Val>, nm| -> HashMap<Val, Val> {
                    let rt = xav_a64_csp_root(eqv, nm, 16);
                    if (al_map_get_or(t1, rt, "") == "val") {
                        t1
                    } else {
                        map_put(t1, rt, al_map_get_or(al_at(af, 3), nm, "val"))
                    }
                }),
                HashMap::new(),
                xav_a64_csp_live_across(af, li, al_at(ow, 0), al_at(ow, 1))
            );
            map_put(m, j, al_map_fold((|a: HashMap<Val, Val>, rt, t2| -> HashMap<Val, Val> {
                if ((t2 == "val") &&
                    (!(al_truthy(&(member(al_map_get_or(gcs, rt, None), vec![sym("b1"), sym("tag0")])))))) {
                    a
                } else {
                    map_put(a, rt, true)
                }
            }), pf, ty))
        } else {
            m
        }
    }), HashMap::new(), cm)
}

/// Spec list `((v . root) ...)` / `((k . word) ...)` for one `l.select` arm `arg`, or `'skip` for non-scalar constants.
// local
fn xav_a64_csp_lsel_arm_specs(arg: Val, eqv: HashMap<Val, Val>, consts: HashMap<Val, Val>) -> Val {
    if arg.is_none() {
        vec![cons(sym("k"), 7)]
    } else if al_eq(arg, true) {
        vec![cons(sym("k"), 15)]
    } else if symbolp(arg) {
        let v = xav_a64_csp_atom(arg);
        let r = xav_a64_csp_root(eqv, v, 16);
        if consts.contains_key(v) {
            let cw = consts.get(v);
            if al_truthy(&(fixnump(cw))) {
                vec![cons(sym("v"), r), cons(sym("k"), cw)]
            } else {
                sym("skip")
            }
        } else {
            vec![cons(sym("v"), r)]
        }
    } else if (pairp(arg) && (xav_a64_csp_head(arg) == "i") && al_truthy(&(fixnump(nth(1, arg))))) {
        vec![cons(sym("k"), al_wrap((nth(1, arg) << 3)))]
    } else {
        sym("skip")
    }
}

/// Map `root -> arm-specs` for heap-pointer `val`-typed `l.select` instructions in `af` with trackable arm operands.
// local
fn xav_a64_csp_lsel_map(af: Vec<Val>, eqv: HashMap<Val, Val>, gcs: HashMap<Val, Val>, consts: HashMap<Val, Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, pi: Vec<Val>| -> HashMap<Val, Val> {
                    let ds = nth(0, pi);
                    let args = nth(2, pi);
                    if ((nth(1, pi) == "l.select") && pairp(ds) && tail(ds).is_none() && (xav_list_len(args) == 3)) {
                        let rt = xav_a64_csp_root(eqv, head(head(ds)), 16);
                        if (!(al_truthy(&(member(al_map_get_or(gcs, rt, None), vec![true, sym("tag0")]))))) {
                            m2
                        } else {
                            let s1 = xav_a64_csp_lsel_arm_specs(nth(1, args), eqv, consts);
                            let s2 = xav_a64_csp_lsel_arm_specs(nth(2, args), eqv, consts);
                            if (al_eq(s1, sym("skip")) || al_eq(s2, sym("skip"))) {
                                m2
                            } else {
                                map_put(m2, rt, append(s1, s2))
                            }
                        }
                    } else {
                        m2
                    }
                }),
                m,
                al_at(b, 3)
            )
        }),
        HashMap::new(),
        al_at(af, 1)
    )
}

/// Refine `r` (and unmodified inputs of a preceding `orr-r`, skipping pure stores) to tag0, honoring GPR write mask `wr`.
// local
fn xav_a64_csp_refine_tag0_pair_wr(st: Vec<Val>, v: Vec<Val>, ps: i64, idx: i64, r: i64, wr: i64, gcs: HashMap<Val, Val>) -> Vec<Val> {
    let s1 = xav_a64_csp_refine_tag0(st, r, gcs);
    let j0 = if ((idx > al_wrap((ps + 1))) &&
            al_truthy(&(member(head(al_at(v, al_wrap((idx - 1)))), vec![sym("stur-x"), sym("str-x"), sym("stp-off")])))) {
        al_wrap((idx - 2))
    } else {
        al_wrap((idx - 1))
    };
    if (j0 >= ps) {
        let p2 = al_at(v, j0);
        if (al_eq(head(p2), sym("orr-r")) &&
            (xav_i1(p2) == r) &&
            al_truthy(&(fixnump(xav_i2(p2)))) &&
            al_truthy(&(fixnump(xav_i3(p2))))) {
            let a = xav_i2(p2);
            let b = xav_i3(p2);
            let s2 = if ((a >= 0) && (a < 31) && ((wr & xav_bit(a)) == 0)) {
                xav_a64_csp_refine_tag0(s1, a, gcs)
            } else {
                s1
            };
            if ((b >= 0) && (b < 31) && ((wr & xav_bit(b)) == 0)) {
                xav_a64_csp_refine_tag0(s2, b, gcs)
            } else {
                s2
            }
        } else {
            s1
        }
    } else {
        s1
    }
}

/// Scan backward in basic block `v[ps, idx]` for `(and-bm r src 0 2)` defining `r` before a zero-branch on `r`,
/// tracking GPRs written after the candidate in `wr` (stopping on calls or any other write to `r`); if found and
/// `src` was not overwritten in `(idx, branch)`, refine `src` (and unmodified `orr-r` inputs) to `tag0`.
// local
fn xav_a64_csp_refine_and_bm_zero(st: Vec<Val>, v: Vec<Val>, ps: i64, idx: i64, r: i64, wr: i64, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if ((idx < ps) || (r < 0) || (r >= 31)) {
        st
    } else {
        let ins = al_at(v, idx);
        let op = head(ins);
        if al_truthy(&(member(op, vec![sym("bl"), sym("blr"), sym("hvc"), sym("smc"), sym("svc")]))) {
            st
        } else if (al_eq(op, sym("and-bm")) &&
            (xav_i1(ins) == r) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i3(ins) == 0) &&
            (xav_i4(ins) == 2)) {
            let src = xav_i2(ins);
            if ((src >= 0) && (src < 31) && ((wr & xav_bit(src)) == 0)) {
                xav_a64_csp_refine_tag0_pair_wr(st, v, ps, idx, src, wr, gcs)
            } else {
                st
            }
        } else {
            let wm = xav_a64_gpr_write_mask(ins);
            if (!((wm & xav_bit(r)) == 0)) {
                st
            } else {
                xav_a64_csp_refine_and_bm_zero(st, v, ps, al_wrap((idx - 1)), r, (wr | wm), gcs)
            }
        }
    }
}

/// Token abstract interpretation entry point (A-CSP-2..6) for one entry.
// local
fn xav_a64_csp_tokens(prep: Vec<Val>, af: Val, v: Vec<Val>, cm: HashMap<Val, Val>, sm: HashMap<Val, Val>, b: Val, bound: HashMap<Val, Val>, dm: HashMap<Val, Val>, nn: i64, fent: Vec<Val>, sp: Vec<Val>, al: HashMap<Val, Val>) -> Option<String> {
    let n = v.len();
    let ov = (if vecp(b) { al_at(b, 0) } else { apply(vec, xav_a64_csp_nils(n, None)) });
    let cfg = xav_a64_csp_cfg(v, (if (xav_list_len(fent) >= 6) { nth(5, fent) } else { None }));
    let nb = (al_at(cfg, 0)).len();
    let facts = al_map_fold((|m: HashMap<Val, Val>, j: i64, r| -> HashMap<Val, Val> {
        map_put(m, j, xav_a64_csp_call_fact(af, r))
    }), HashMap::new(), cm);
    let eqv = xav_a64_csp_eqv(af, al);
    let gcs = xav_a64_csp_gc_names(eqv, af, al_at(prep, 7));
    let consts = (if vecp(af) { xav_a64_csp_consts(af) } else { HashMap::new() });
    let cdm0 = xav_a64_csp_canon_defs((if dm.contains_key(-2) { map_del(dm, -2) } else { dm }), eqv);
    let cdm = (if vecp(af) { xav_a64_csp_dup_val_defs(af, v, ov, eqv, cdm0, 0, n) } else { cdm0 });
    let smap = (if vecp(af) { xav_a64_csp_lsel_map(af, eqv, gcs, consts) } else { HashMap::new() });
    let cx0 = vec![
        cdm,
        facts,
        (if vecp(af) { al_at(af, 3) } else { None }),
        nn,
        HashMap::new(),
        (if vecp(af) { xav_a64_csp_raw_roots(af, cm, ov, eqv, gcs) } else { HashMap::new() }),
        gcs,
        smap
    ];
    let li = (if vecp(af) { xav_a64_csp_live_in(af) } else { None });
    let ax = vec![
        af,
        (if vecp(af) { xav_a64_csp_param_ren(al_at(af, 4), 0, 0, None, eqv) } else { None }),
        ov,
        eqv,
        (if vecp(b) { al_at(b, 1) } else { HashMap::new() }),
        v,
        al_map_get_or(dm, -2, HashMap::new()),
        (if vecp(af) { xav_a64_csp_param_tc(al_at(af, 4), 0, 0, 0, None, eqv) } else { None }),
        gcs,
        consts,
        li
    ];
    let bstart = if vecp(b) {
        xav_a64_csp_dup_starts(ov, 1, n, xav_a64_csp_bstarts(af, al_at(b, 1)))
    } else {
        HashMap::new()
    };
    let fx0 = xav_a64_csp_fix(v, cfg, cx0, ax, bstart, vec![0], HashMap::new(), HashMap::new(), xav_a64_csp_fix_sweeps());
    let sg = if vecp(fx0) {
        xav_a64_csp_move_names(v, cfg, al_at(fx0, 0), cx0, ax, bstart)
    } else {
        HashMap::new()
    };
    let cx = (if (sg.len() == 0) { cx0 } else { map_put(cx0, 4, sg) });
    let fx = if (sg.len() == 0) {
        fx0
    } else {
        xav_a64_csp_fix(v, cfg, cx, ax, bstart, vec![0], HashMap::new(), HashMap::new(), xav_a64_csp_fix_sweeps())
    };
    let sites = if vecp(fx) {
        al_map_fold((|acc: Vec<Val>, j: i64, r| -> Vec<Val> {
            let ow = al_at(ov, j);
            if (vecp(ow) && (nth(2, r) == 1)) {
                cons(
                    vec![
                        j,
                        al_at(ow, 0),
                        al_at(ow, 1),
                        xav_a64_csp_held_names(xav_a64_csp_state_at(v, cfg, al_at(fx, 0), cx, ax, bstart, j))
                    ],
                    acc
                )
            } else {
                acc
            }
        }), None, cm)
    } else {
        None
    };
    let watch = if vecp(af) {
        xav_a64_csp_watches(af, li, al_at(b, 1), al_at(b, 2), sites, HashMap::new(), eqv, v, al_at(ax, 9), gcs)
    } else {
        HashMap::new()
    };
    let k = vec![nn, xav_a64_csp_pro_map(v, 0, n, None, -1, -1), v, cx, watch];
    if (!vecp(fx)) {
        "the token fixpoint does not converge"
    } else {
        xav_a64_csp_check_blks(v, cfg, al_at(fx, 0), cx, ax, bstart, vec![
            nn,
            al_at(k, 1),
            v,
            al_at(cx, 2),
            watch,
            (if vecp(af) { al_at(ax, 8) } else { HashMap::new() }),
            al_at(ax, 6),
            if vecp(af) {
                xav_list_fold(
                    (|m: HashMap<Val, Val>, p| -> HashMap<Val, Val> {
                        map_put(m, xav_a64_csp_root(eqv, head(p), 16), true)
                    }),
                    HashMap::new(),
                    al_at(af, 4)
                )
            } else {
                HashMap::new()
            }
        ], 0, nb)
    }
}

/// Fresh-word names `J -> ((fresh . token) ...)` from the def anchors on register moves and frame reloads (first
/// fixpoint `ins`): the fresh word `(i . n)` an anchored copy copies is the anchored value's word wherever it flows (its instruction `J = n / 64`
/// computes it), so the second fixpoint names it where `J` writes it (xav-a64-csp-step).
// local
fn xav_a64_csp_move_names(v: Vec<Val>, cfg: Vec<Val>, ins: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>) -> HashMap<Val, Val> {
    al_map_fold((|m: HashMap<Val, Val>, j: i64, ws| -> HashMap<Val, Val> {
        let op = head(al_at(v, j));
        let st = if al_truthy(&(member(
                op,
                vec![
                    sym("mov-rr"),
                    sym("fmov-dd"),
                    sym("v-mov"),
                    sym("fmov-xd"),
                    sym("fmov-dx"),
                    sym("ldur-x"),
                    sym("ldr-x"),
                    sym("ldur-d"),
                    sym("ldr-d")
                ]
            ))) {
            xav_a64_csp_state_at(v, cfg, ins, cx, ax, bstart, j)
        } else {
            None
        };
        let t0 = if st.is_none() {
            None
        } else {
            xav_a64_csp_copy_src(st, al_at(v, j), (if pairp(ws) { head(tail(head(ws))) } else { -1 }))
        };
        if (pairp(t0) && al_eq(head(t0), sym("i")) && pairp(ws)) {
            let jj = (tail(t0) >> 6);
            map_put(m, jj, cons(cons(t0, head(head(ws))), al_map_get_or(m, jj, None)))
        } else {
            m
        }
    }), HashMap::new(), al_at(cx, 0))
}

/// The state just before instruction `j` (its block's fixpoint in-state run up to `j`), or nil when unreached.
// local
fn xav_a64_csp_state_at(v: Vec<Val>, cfg: Vec<Val>, ins: Vec<Val>, cx: Vec<Val>, ax: Vec<Val>, bstart: HashMap<Val, Val>, j: i64) -> Val {
    let b = al_at(al_at(cfg, 2), j);
    let s0 = (if b.is_none() { None } else { al_at(ins, b) });
    if s0.is_none() {
        None
    } else {
        xav_a64_csp_run_blk(v, al_at(al_at(cfg, 0), b), j, s0, cx, ax, bstart, al_at(al_at(cfg, 0), b))
    }
}

/// Mark `call`/`call.u`/`call.rt` destination lanes `dsts[i]` whose lane `i < 8` is proven fixnum in `air-fix` / `rt-fix` as `tag0`.
// local
fn xav_a64_csp_call_tag0(eqv: HashMap<Val, Val>, dsts: Vec<Val>, i: i64, cm: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ((!pairp(dsts)) || (i >= 8) || (cm == 0)) {
        m
    } else {
        let d = head(dsts);
        let hit = (pairp(d) && (stringp(head(d)) && ((tail(d) == "val") && (!((cm & xav_bit(i)) == 0)))));
        xav_a64_csp_call_tag0(eqv, tail(dsts), al_wrap((i + 1)), cm, if al_truthy(&(hit)) {
            map_put(m, xav_a64_csp_root(eqv, head(d), 16), sym("tag0"))
        } else {
            m
        })
    }
}

/// GC-safe value names of xav-a64-csp-gc-safe-p: the `val` identity-class roots (xav-a64-csp-val-roots), every `b1`
/// value (0, or 1: a tag-1 word into page 0, outside every heap; mapped to `b1`) and the root of every class holding an
/// `l.fix.word` of a tag-0 word, a verified-GFP fixnum call result (`air-fix`), or a declared fixnum (xav-a64-csp-fix-names).
// local
fn xav_a64_csp_gc_names(eqv: HashMap<Val, Val>, af: Val, air_fix: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if vecp(af) {
        xav_a64_csp_tag0_prop(
            af,
            eqv,
            xav_a64_csp_entry_fix_names(
                af,
                eqv,
                0,
                16,
                xav_list_fold(
                    (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
                        xav_list_fold(
                            (|m2: HashMap<Val, Val>, pi: Vec<Val>| -> HashMap<Val, Val> {
                                let op = nth(1, pi);
                                let dsts = nth(0, pi);
                                if (pairp(dsts) &&
                                    pairp(head(dsts)) &&
                                    (((op == "l.fix.word") && al_truthy(&(xav_air_clauses_has_attr_p(nth(3, pi), "tag0")))) ||
                                        al_truthy(&(xav_a64_csp_air_tag0_p(pi))))) {
                                    map_put(m2, xav_a64_csp_root(eqv, head(head(dsts)), 16), sym("tag0"))
                                } else if (pairp(dsts) && al_truthy(&(member(op, vec!["call", "call.u"])))) {
                                    let cm = al_map_get_or(air_fix, xav_a64_csp_callee(nth(2, pi)), 0);
                                    if (cm > 0) {
                                        xav_a64_csp_call_tag0(eqv, dsts, 0, cm, m2)
                                    } else {
                                        m2
                                    }
                                } else if (pairp(dsts) &&
                                    (op == "call.rt") &&
                                    al_truthy(&(xav_a64_gc_rt_fix_ret_p(xav_a64_csp_callee(nth(2, pi)))))) {
                                    xav_a64_csp_call_tag0(eqv, dsts, 0, 1, m2)
                                } else {
                                    m2
                                }
                            }),
                            m,
                            al_at(b, 3)
                        )
                    }),
                    al_map_fold((|m: HashMap<Val, Val>, nm: String, x| -> HashMap<Val, Val> {
                        map_put(m, xav_a64_csp_root(eqv, nm, 16), sym("tag0"))
                    }), al_map_fold((|m: HashMap<Val, Val>, nm: String, ty| -> HashMap<Val, Val> {
                        if (ty == "b1") {
                            map_put(m, nm, sym("b1"))
                        } else {
                            m
                        }
                    }), xav_a64_csp_val_roots(eqv, al_at(af, 3)), al_at(af, 3)), al_at(af, 11)),
                    al_at(af, 1)
                )
            ),
            3
        )
    } else {
        HashMap::new()
    }
}

/// Token names a GC slot may hold: the identity-class root (xav-a64-csp-eqv) of every `val`-typed value (an
/// `l.fix.word` of a tag-0 word or a re-typing copy reuses its operand's bits).
// local
fn xav_a64_csp_val_roots(eqv: HashMap<Val, Val>, vt: Val) -> HashMap<Val, Val> {
    if mapp(vt) {
        al_map_fold((|m: HashMap<Val, Val>, nm: String, ty| -> HashMap<Val, Val> {
            if (ty == "val") {
                map_put(m, xav_a64_csp_root(eqv, nm, 16), true)
            } else {
                m
            }
        }), HashMap::new(), vt)
    } else {
        HashMap::new()
    }
}

/// Identity classes of `af`: every destination of a one-operand identity instruction (xav-a64-csp-copy-op-p, or
/// `l.fix.word` of a tag-0 word) maps to its operand, extended with the producer's copy bindings `al`; a value's
/// class root (xav-a64-csp-root) names its token.
// local
fn xav_a64_csp_eqv(af: Val, al: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!vecp(af)) {
        al
    } else {
        xav_list_fold(
            (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
                xav_list_fold(
                    (|m2: HashMap<Val, Val>, pi| -> HashMap<Val, Val> {
                        let vs = xav_a64_csp_uses(pi, None);
                        if (pairp(nth(0, pi)) &&
                            (tail(nth(0, pi))).is_none() &&
                            (xav_list_len(vs) == 1) &&
                            (al_truthy(&(xav_a64_csp_copy_op_p(nth(1, pi)))) ||
                                ((nth(1, pi) == "l.fix.word") && al_truthy(&(xav_air_clauses_has_attr_p(nth(3, pi), "tag0")))))) {
                            map_put(m2, head(head(nth(0, pi))), head(vs))
                        } else {
                            m2
                        }
                    }),
                    m,
                    al_at(b, 3)
                )
            }),
            al,
            al_at(af, 1)
        )
    }
}

/// Def map `dm` (`j -> ((name slot strong-p) ...)`) as the token writes `j -> ((token slot . root-p) ...)`: `(v . ROOT)` for an
/// anchor inside its instruction's own range, the weak `(w . ROOT)` for one in a neighbour its lowering merged into (a
/// weak token proves availability but carries no type), ROOT the name's identity-class root.
// local
fn xav_a64_csp_canon_defs(dm: HashMap<Val, Val>, eqv: HashMap<Val, Val>) -> HashMap<Val, Val> {
    al_map_fold((|m: HashMap<Val, Val>, j: i64, ws| -> HashMap<Val, Val> {
        map_put(m, j, xav_list_fold(
            (|a: Vec<Val>, w| -> Vec<Val> {
                cons(
                    cons(
                        cons(
                            (if al_truthy(&(nth(2, w))) { sym("v") } else { sym("w") }),
                            xav_a64_csp_root(eqv, nth(0, w), 16)
                        ),
                        cons(nth(1, w), (xav_a64_csp_root(eqv, nth(0, w), 16) == nth(0, w)))
                    ),
                    a
                )
            }),
            None,
            ws
        ))
    }), HashMap::new(), dm)
}

/// True when anchor index `j` lies inside the own hot range of the AIR position `ds` = `(bid idx pos)` and the next
/// position of the block has code of its own (an empty next range means a two-instruction fusion whose code, owned by
/// this position, computes the next instruction's result: the binding is then weak).
// local
fn xav_a64_csp_in_own_p(hm: HashMap<Val, Val>, ds: Vec<Val>, j: i64) -> bool {
    let h = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None);
    let h2 = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), al_wrap((nth(1, ds) + 1))), None);
    (
        pairp(h) &&
        ((j >= nth(0, h)) && ((j < nth(1, h)) && (!(pairp(h2) && (nth(0, h2) == nth(1, h2))))))
    )
}

/// True when some value of the live set `live` has `nm` as its alias root.
// local
fn xav_a64_csp_live_root_p(live: HashMap<Val, Val>, al: HashMap<Val, Val>, nm: String) -> bool {
    al_map_fold((|acc: bool, k: String, x| -> bool {
        (if al_truthy(&(acc)) { acc } else { (xav_a64_csp_root(al, k, 16) == nm) })
    }), None, live)
}

/// `(g f sp-p)` call fact of call record `r`: result registers kept fresh (one GPR and one FP result for a single-result
/// AIR call, all eight of each otherwise) and whether the call is a safepoint.
// local
fn xav_a64_csp_call_fact(af: Val, r: Vec<Val>) -> Vec<Val> {
    let o = nth(1, r);
    if (vecp(af) && (xav_a64_csp_head(o) == "air")) {
        let pi = xav_a64_csp_air_ins(af, nth(1, o), nth(2, o));
        if (pairp(pi) && (xav_list_len(nth(0, pi)) <= 1)) {
            vec![1, 1, (nth(2, r) == 1)]
        } else {
            vec![8, 8, (nth(2, r) == 1)]
        }
    } else {
        vec![8, 8, (nth(2, r) == 1)]
    }
}

/// Root of value name `nm` through the alias map `al` (at most 16 steps).
// local
fn xav_a64_csp_root(al: HashMap<Val, Val>, nm: String, k: i64) -> String {
    if ((k <= 0) || (!al.contains_key(nm))) {
        nm
    } else {
        xav_a64_csp_root(al, al.get(nm), al_wrap((k - 1)))
    }
}

/// `m` with the start of every duplicate run of the owners ov[j, n) (an instruction owned by a `dup` range whose
/// predecessor is no duplicate of the same block) mapped to its block: control entering the copy enters that block (its
/// edge renames apply there, a pass placed the copy after other code without a label).
// local
fn xav_a64_csp_dup_starts(ov: Vec<Val>, j: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (j >= n) {
        m
    } else {
        let o = al_at(ov, j);
        let p = al_at(ov, al_wrap((j - 1)));
        xav_a64_csp_dup_starts(ov, al_wrap((j + 1)), n, if (vecp(o) &&
                (al_at(o, 2) == "dup") &&
                (!(vecp(p) && (al_at(p, 2) == "dup") && (al_at(p, 0) == al_at(o, 0)))) &&
                (!m.contains_key(j))) {
            map_put(m, j, al_at(o, 0))
        } else {
            m
        })
    }
}

/// Map `index -> bid` of the start of every AIR block whose hot ranges hold code (the rename points of the token pass).
// local
fn xav_a64_csp_bstarts(af: Vec<Val>, hm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    xav_list_fold(
        (|m: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
            let bid = al_at(b, 0);
            let h0 = al_map_get_or(hm, xav_a64_csp_pk(bid, 0), None);
            let ht = al_map_get_or(hm, xav_a64_csp_pk(bid, (al_at(b, 6)).len()), None);
            if (pairp(h0) && pairp(ht) && (nth(0, h0) < nth(1, ht)) && (!(m.contains_key(nth(0, h0))))) {
                map_put(m, nth(0, h0), bid)
            } else {
                m
            }
        }),
        HashMap::new(),
        al_at(af, 1)
    )
}

/// Check one verified AArch64 MIR entry `fent` (instruction vector `imap`, liveness CFG `cfg` or nil) against the cold
/// safepoint rules under the prepared dump module `lmod` (xav-a64-csp-prep): (values ok msg). A `-v2` dump rejects an
/// entry without its 7th evidence element before this shard runs, and a `-v1` dump reaches it only with `--legacy-dump`.
pub fn xav_a64_csp_check(fent: Vec<Val>, imap: Val, cfg: Val, lmod: Val) -> (bool, String) {
    if (!(xav_list_len(fent) == 7)) {
        (true, "OK")
    } else {
        let prep = if (vecp(lmod) && (lmod.len() > 1) && al_eq(al_at(lmod, 0), sym("csp-prep"))) {
            lmod
        } else {
            xav_a64_csp_prep(lmod, None, None)
        };
        let ev = nth(6, fent);
        if (al_truthy(&(al_at(prep, 4))) &&
            pairp(ev) &&
            (xav_list_len(ev) >= 3) &&
            (xav_a64_csp_find_sec(tail(tail(ev)), None) == "evidence lacks its (csp-v1 ...) section")) {
            (true, "OK")
        } else {
            let err = xav_a64_csp_check_ev(prep, fent, ev, (if vecp(imap) { imap } else { apply(vec, nth(4, fent)) }));
            if err.is_none() {
                (true, "OK")
            } else {
                (None, concat((nth(0, fent)).to_string(), ": [A-CSP] ", err))
            }
        }
    }
}

/// Lexicographical `<` on two strings for canonical 2-way Tier-2 phi tokens.
// local
fn xav_t2_phi_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        (na < nb)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            true
        } else if (ca > cb) {
            None
        } else {
            xav_t2_phi_lt_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// True when `tok` is a non-nested Tier-2 base token (`param:*` or `call:*`) eligible for 2-way loop-phi joining.
pub fn xav_t2_phi_base_p(tok: Val) -> bool {
    if stringp(tok) {
        al_or(xav_str_starts_with_p(tok, "param:"), || xav_str_starts_with_p(tok, "call:"))
    } else {
        None
    }
}

/// True when canonical 2-way `"(phi A B)"` token `phi` contains exact constituent `base`.
pub fn xav_t2_phi_has_p(phi: String, base: String) -> bool {
    let pre = concat("(phi ", base, " ");
    let suf = concat(" ", base, ")");
    al_or(
        xav_str_starts_with_p(phi, pre),
        || if (phi.len() >= suf.len()) {
            string_eq_at(phi, al_wrap((phi.len() - suf.len())), suf)
        } else {
            None
        }
    )
}

/// True when `ld1` is `"(load (phi ...) OFF)"` and `ld2` is `"(load BASE OFF)"` with the same `OFF` and `BASE` in `phi`.
// local
fn xav_t2_load_phi_sub_p(ld1: String, ld2: String) -> bool {
    if (al_truthy(&(xav_str_starts_with_p(ld1, "(load (phi "))) &&
        al_truthy(&(xav_str_starts_with_p(ld2, "(load ")))) {
        let p1 = string_find(ld1, ") ", 11);
        let p2 = string_find(ld2, " ", 6);
        if (p1 > 11) {
            if (p2 > 6) {
                if ((&ld1[al_wrap((p1 + 2))..ld1.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&ld2[al_wrap((p2 + 1))..ld2.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) {
                    {
                        let phi = (&ld1[6..al_wrap((p1 + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                        let base = (&ld2[6..p2] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                        (if al_truthy(&(xav_t2_phi_base_p(base))) { xav_t2_phi_has_p(phi, base) } else { None })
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

/// Finite-height (height 3) semilattice meet of two Tier-2 tokens: equal, 2-way `"(phi A B)"` of base tokens,
/// monotone `(load BASE OFF) <= (load (phi A B) OFF)` subsumption, or nil.
pub fn xav_t2_phi_meet(va: Val, vb: Val) -> Val {
    if ((!stringp(va)) || (!stringp(vb))) {
        None
    } else if (va == vb) {
        va
    } else if (al_truthy(&(xav_t2_phi_base_p(va))) && al_truthy(&(xav_t2_phi_base_p(vb)))) {
        if al_truthy(&(xav_t2_phi_lt_loop(vb, va, 0, vb.len(), va.len()))) {
            concat("(phi ", vb, " ", va, ")")
        } else {
            concat("(phi ", va, " ", vb, ")")
        }
    } else if (al_truthy(&(xav_str_starts_with_p(va, "(phi "))) &&
        al_truthy(&(xav_t2_phi_base_p(vb))) &&
        al_truthy(&(xav_t2_phi_has_p(va, vb)))) {
        va
    } else if (al_truthy(&(xav_str_starts_with_p(vb, "(phi "))) &&
        al_truthy(&(xav_t2_phi_base_p(va))) &&
        al_truthy(&(xav_t2_phi_has_p(vb, va)))) {
        vb
    } else if al_truthy(&(xav_t2_load_phi_sub_p(va, vb))) {
        va
    } else if al_truthy(&(xav_t2_load_phi_sub_p(vb, va))) {
        vb
    } else {
        None
    }
}

/// True when `k` is a Tier-2 register/spill value key (`g:*`, `f:*`, `m:*`, or `tc:*`).
pub fn xav_t2_val_key_p(k: Val) -> bool {
    if stringp(k) {
        al_or(
            xav_str_starts_with_p(k, "g:"),
            || al_or(
                xav_str_starts_with_p(k, "f:"),
                || al_or(xav_str_starts_with_p(k, "m:"), || xav_str_starts_with_p(k, "tc:"))
            )
        )
    } else {
        None
    }
}

/// True when any value slot in `m` holds token `tok`.
// local
fn xav_t2_tmap_has_tok_p(ks: Val, m: Val, tok: String) -> bool {
    if (!pairp(ks)) {
        None
    } else if (al_truthy(&(xav_t2_val_key_p(head(ks)))) && (m.get(head(ks)) == tok)) {
        true
    } else {
        xav_t2_tmap_has_tok_p(tail(ks), m, tok)
    }
}

/// True when neither `m1` nor `m2` already carries `phi` in a heap-dirty state (without `"pc:<phi>"`).
pub fn xav_t2_phi_can_mint_p(m1: Val, m2: Val, phi: String) -> bool {
    let pk = concat("pc:", phi);
    (
        (!((!m1.contains_key(pk)) && al_truthy(&(xav_t2_tmap_has_tok_p(map_keys(m1), m1, phi))))) &&
        (!((!m2.contains_key(pk)) && al_truthy(&(xav_t2_tmap_has_tok_p(map_keys(m2), m2, phi)))))
    )
}

/// Drop any value slot in `tmap` whose token contains `sub` (invalidating prior-iteration copies of a loop call result).
pub fn xav_t2_drop_tok_sub(ks: Val, sub: String, tmap: Val) -> Val {
    if (!pairp(ks)) {
        tmap
    } else {
        let k = head(ks);
        if (al_truthy(&(xav_t2_val_key_p(k))) &&
            stringp(tmap.get(k)) &&
            (string_find(tmap.get(k), sub, 0) >= 0)) {
            xav_t2_drop_tok_sub(tail(ks), sub, map_del(tmap, k))
        } else {
            xav_t2_drop_tok_sub(tail(ks), sub, tmap)
        }
    }
}

/// Remove `"hclean"` and all `"pc:*"` per-phi heap-clean epoch markers from `tmap` on any heap write.
pub fn xav_t2_drop_hclean(tmap: Val) -> Val {
    xav_t2_drop_pc_loop(map_keys(tmap), map_del(tmap, "hclean"))
}

/// Tail loop dropping every `"pc:*"` key from `tmap`.
// local
fn xav_t2_drop_pc_loop(ks: Val, tmap: Val) -> Val {
    if (!pairp(ks)) {
        tmap
    } else {
        let k = head(ks);
        xav_t2_drop_pc_loop(tail(ks), if (stringp(k) && al_truthy(&(xav_str_starts_with_p(k, "pc:")))) {
            map_del(tmap, k)
        } else {
            tmap
        })
    }
}

/// Meet two per-callee single-site sets (`nil < site-id < "!"`), returning updated map `acc`.
pub fn xav_t2_us_meet(m1: Val, m2: Val) -> Val {
    let s1 = al_map_fold((|acc, k, v1| {
        if m2.contains_key(k) {
            let v2 = m2.get(k);
            map_put(acc, k, (if ((v1 == v2) && (!(v1 == "!"))) { v1 } else { "!" }))
        } else {
            map_put(acc, k, v1)
        }
    }), HashMap::new(), m1);
    al_map_fold((|acc, k, v2| {
        if s1.contains_key(k) {
            acc
        } else {
            map_put(acc, k, v2)
        }
    }), s1, m2)
}

/// True when two `us` maps have identical keys and equal values.
// local
fn xav_t2_us_eq_p(ks: Val, m1: Val, m2: Val) -> bool {
    if (!pairp(ks)) {
        true
    } else if (m2.contains_key(head(ks)) && (m1.get(head(ks)) == m2.get(head(ks)))) {
        xav_t2_us_eq_p(tail(ks), m1, m2)
    } else {
        None
    }
}

/// Step single-site call map `us` across one AIR-L block body `forms` in block `bnm` from statement index `i`.
// local
fn xav_t2_air_us_body(forms: Val, bnm: String, i: i64, us: Val) -> Val {
    if (!pairp(forms)) {
        us
    } else {
        let f = head(forms);
        let is_eq = (pairp(f) && ((xav_air_id(head(f)) == "=") && (xav_list_len(f) >= 3)));
        let rhs = (if al_truthy(&(is_eq)) { nth(2, f) } else { f });
        let op = (if pairp(rhs) { xav_air_id(head(rhs)) } else { "" });
        if (((op == "call") || (op == "call.dir") || (op == "l.call.dir")) && (xav_list_len(rhs) >= 2)) {
            let c0 = nth(1, rhs);
            let cn = (if (pairp(c0) && (xav_list_len(c0) >= 2) && (xav_air_id(head(c0)) == "sym")) { xav_air_id(nth(1, c0)) } else { (if (!pairp(c0)) { xav_air_id(c0) } else { None }) });
            let sid = concat(bnm, ":", i.to_string());
            let us1 = if (stringp(cn) && (cn.len() > 0)) {
                {
                    let pv = al_map_get_or(us, cn, None);
                    map_put(us, cn, (if pv.is_none() { sid } else { (if (pv == sid) { sid } else { "!" }) }))
                }
            } else {
                us
            };
            xav_t2_air_us_body(tail(forms), bnm, al_wrap((i + 1)), us1)
        } else {
            xav_t2_air_us_body(tail(forms), bnm, al_wrap((i + 1)), us)
        }
    }
}

/// Compute per-AIR-block entry single-site call map (`bnm -> (map cname -> site-id | "!")`) via CFG fixpoint.
pub fn xav_t2_air_us_fix(entry: Val, bmap: Val, succs_fn: Val) -> Val {
    if entry.is_none() {
        HashMap::new()
    } else {
        xav_t2_air_us_wl(bmap, map_put(HashMap::new(), entry, HashMap::new()), vec![entry], succs_fn, al_wrap((32 * al_wrap((2 + bmap.len())))))
    }
}

/// Worklist loop for `xav-t2-air-us-fix`.
// local
fn xav_t2_air_us_wl(bmap: Val, in_m: Val, wl: Val, succs_fn: Val, steps: i64) -> Val {
    if ((!pairp(wl)) || (steps <= 0)) {
        in_m
    } else {
        let b = head(wl);
        let body = al_map_get_or(bmap, b, None);
        if (!pairp(body)) {
            xav_t2_air_us_wl(bmap, in_m, tail(wl), succs_fn, al_wrap((steps - 1)))
        } else {
            let out_us = xav_t2_air_us_body(body, b, 0, al_map_get_or(in_m, b, HashMap::new()));
            let succs = succs_fn(head(reverse(body)));
            let (in1, wl1) = xav_t2_air_us_succs(succs, out_us, in_m, tail(wl));
            xav_t2_air_us_wl(bmap, in1, wl1, succs_fn, al_wrap((steps - 1)))
        }
    }
}

/// Propagate `out-us` into CFG successors `succs`, returning `(values in-m wl)`.
// local
fn xav_t2_air_us_succs(succs: Val, out_us: Val, in_m: Val, wl: Val) -> Val {
    if (!pairp(succs)) {
        (in_m, wl)
    } else {
        let s = head(succs);
        if (!in_m.contains_key(s)) {
            xav_t2_air_us_succs(tail(succs), out_us, map_put(in_m, s, out_us), cons(s, wl))
        } else {
            let old = in_m.get(s);
            let nv = xav_t2_us_meet(old, out_us);
            if (!((nv.len() == old.len()) && al_truthy(&(xav_t2_us_eq_p(map_keys(nv), nv, old))))) {
                xav_t2_air_us_succs(tail(succs), out_us, map_put(in_m, s, nv), cons(s, wl))
            } else {
                xav_t2_air_us_succs(tail(succs), out_us, in_m, wl)
            }
        }
    }
}

/// True when `k` is a per-callee single-site tracker key `"us:<cname>"`.
pub fn xav_t2_us_key_p(k: Val) -> bool {
    (if stringp(k) { xav_str_starts_with_p(k, "us:") } else { None })
}

/// Copy one-sided `"us:*"` keys from `m2` into `acc` during `xav-t2-tmap-meet`.
pub fn xav_t2_tmap_meet_us2(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_tmap_meet_us2(tail(ks), m1, m2, if (al_truthy(&(xav_t2_us_key_p(k))) && (!m1.contains_key(k))) {
            map_put(acc, k, m2.get(k))
        } else {
            acc
        })
    }
}

/// Build per-block seed map (`bnm -> (map phi-tok -> t)`) for blocks defining `(phi ...)` block parameters.
// local
fn xav_t2_air_pc_seeds(bks: Val, bparams: Val, air_toks: Val, acc: Val) -> Val {
    if (!pairp(bks)) {
        acc
    } else {
        let b = head(bks);
        let s = xav_list_fold(
            (|m, pn| {
                let tk = al_map_get_or(air_toks, pn, None);
                if (stringp(tk) && al_truthy(&(xav_str_starts_with_p(tk, "(phi ")))) {
                    map_put(m, tk, true)
                } else {
                    m
                }
            }),
            HashMap::new(),
            bparams.get(b)
        );
        xav_t2_air_pc_seeds(tail(bks), bparams, air_toks, (if (s.len() > 0) { map_put(acc, b, s) } else { acc }))
    }
}

/// Intersect two `phi-tok -> t` sets and union with block seed `sd`.
// local
fn xav_t2_pc_meet_seed(m1: Val, m2: Val, sd: Val) -> Val {
    let inter = al_map_fold((|acc, k, _v| {
        if m2.contains_key(k) {
            map_put(acc, k, true)
        } else {
            acc
        }
    }), HashMap::new(), m1);
    al_map_fold((|acc, k, _v| {
        map_put(acc, k, true)
    }), inter, sd)
}

/// Compute per-AIR-block entry clean phi-token set `bnm -> (map phi-tok -> t)` via fixed-point intersection.
pub fn xav_t2_air_pc_fix(entry: Val, bmap: Val, bparams: Val, air_toks: Val, writes_fn: Val, succs_fn: Val) -> Val {
    let seeds = xav_t2_air_pc_seeds(map_keys(bparams), bparams, air_toks, HashMap::new());
    if (entry.is_none() || (seeds.len() == 0)) {
        HashMap::new()
    } else {
        xav_t2_air_pc_wl(bmap, seeds, map_put(HashMap::new(), entry, al_map_get_or(seeds, entry, HashMap::new())), vec![entry], writes_fn, succs_fn, al_wrap((32 * al_wrap((2 + bmap.len())))))
    }
}

/// Worklist loop for `xav-t2-air-pc-fix`.
// local
fn xav_t2_air_pc_wl(bmap: Val, seeds: Val, in_m: Val, wl: Val, writes_fn: Val, succs_fn: Val, steps: i64) -> Val {
    if ((!pairp(wl)) || (steps <= 0)) {
        in_m
    } else {
        let b = head(wl);
        let body = al_map_get_or(bmap, b, None);
        if (!pairp(body)) {
            xav_t2_air_pc_wl(bmap, seeds, in_m, tail(wl), writes_fn, succs_fn, al_wrap((steps - 1)))
        } else {
            let out_pc = if al_truthy(&(writes_fn(body))) {
                HashMap::new()
            } else {
                al_map_get_or(in_m, b, HashMap::new())
            };
            let succs = succs_fn(head(reverse(body)));
            let (in1, wl1) = xav_t2_air_pc_succs(succs, out_pc, seeds, in_m, tail(wl));
            xav_t2_air_pc_wl(bmap, seeds, in1, wl1, writes_fn, succs_fn, al_wrap((steps - 1)))
        }
    }
}

/// Propagate `out-pc` into CFG successors `succs`, returning `(values in-m wl)`.
// local
fn xav_t2_air_pc_succs(succs: Val, out_pc: Val, seeds: Val, in_m: Val, wl: Val) -> Val {
    if (!pairp(succs)) {
        (in_m, wl)
    } else {
        let s = head(succs);
        let sd = al_map_get_or(seeds, s, HashMap::new());
        if (!in_m.contains_key(s)) {
            let nv = al_map_fold((|acc, k, _v| {
                map_put(acc, k, true)
            }), out_pc, sd);
            xav_t2_air_pc_succs(tail(succs), out_pc, seeds, map_put(in_m, s, nv), cons(s, wl))
        } else {
            let old = in_m.get(s);
            let nv = xav_t2_pc_meet_seed(old, out_pc, sd);
            if (nv.len() < old.len()) {
                xav_t2_air_pc_succs(tail(succs), out_pc, seeds, map_put(in_m, s, nv), cons(s, wl))
            } else {
                xav_t2_air_pc_succs(tail(succs), out_pc, seeds, in_m, wl)
            }
        }
    }
}

