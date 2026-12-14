// [Alien pure view (rust) | 228 fns, 0 structs | 0 effectful]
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

/// True when `fn` carries the `-O2` `loop-opt` attribute.
pub fn xa_air_ipa_loop_opt_p(fn_: Val) -> Val {
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt")
}

/// True when any block of `blocks` from `b` carries a `handler` attribute.
pub fn xa_air_ipa_has_handler_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        true
    } else {
        xa_air_ipa_has_handler_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when `fn` is eligible as an IPA callee within `max-insts` total instructions.
pub fn xa_air_ipa_callee_ok_p(fn_: Val, max_insts: i64) -> Val {
    if (fn_.is_none() || al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) {
        None
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        (
            (nb > 0) &&
            (
                (xa_list_len(xa_air_blk_params(blks[0])) == xa_list_len(xa_air_fn_params(fn_))) &&
                (
                    (!(al_truthy(&(xa_air_ipa_has_handler_p(blks, 0, nb))))) &&
                    (xa_air_opt_h_inline_count_insts_blks(blks, 0, nb, 0) <= max_insts)
                )
            )
        )
    }
}

/// True when a `call` instruction has no attributes or facts blocking IPA specialization.
pub fn xa_air_ipa_call_ok_p(ins: Val, vt: Val) -> Val {
    let attrs = xa_air_inst_attrs(ins);
    let facts = xa_air_inst_facts(ins);
    (
        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard"))))) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "cap"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "caps"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_fact_p(facts, "consuming"))))) &&
                            (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))))
                        )
                    )
                )
            )
        )
    )
}

/// Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute.
pub fn xa_air_ipa_origin_name(fn_: Val) -> Val {
    let a = xa_air_v_get_attr(xa_air_fn_attrs(fn_), "ipa-owner");
    if (pairp(a) && stringp(tail(a))) {
        tail(a)
    } else {
        xa_air_fn_name(fn_)
    }
}

/// Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
/// for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
pub fn xa_air_ipa_strip_clone_attrs(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if al_truthy(&({
        let a = head(attrs);
        if (a == "entry") {
            true
        } else {
            if (a == "ffi-export") {
                true
            } else {
                if (a == "sv-nomv") {
                    true
                } else {
                    if (a == "sv-nomv-a64") {
                        true
                    } else {
                        if (a == "raw-mv") {
                            true
                        } else {
                            if (a == "raw-f64-v2") {
                                true
                            } else {
                                if (a == "closed-world") {
                                    true
                                } else {
                                    al_or(
                                        if symbolp(a) {
                                            {
                                                let s = symbol_to_string(a);
                                                (
                                                    (s == "raw-mv") ||
                                                    ((s == "raw-f64-v2") || ((s == "closed-world") || ((s == "sv-nomv") || (s == "sv-nomv-a64"))))
                                                )
                                            }
                                        } else {
                                            None
                                        },
                                        || if pairp(a) {
                                            {
                                                let k = head(a).to_string();
                                                (
                                                    (k == "entry") ||
                                                    (
                                                        (k == "ffi-export") ||
                                                        (
                                                            (k == "ipa-owner") ||
                                                            (
                                                                (k == "sv-nomv") ||
                                                                ((k == "sv-nomv-a64") || ((k == "raw-mv") || ((k == "raw-f64-v2") || (k == "closed-world"))))
                                                            )
                                                        )
                                                    )
                                                )
                                            }
                                        } else {
                                            None
                                        }
                                    )
                                }
                            }
                        }
                    }
                }
            }
        }
    })) {
        xa_air_ipa_strip_clone_attrs(tail(attrs), acc)
    } else {
        xa_air_ipa_strip_clone_attrs(tail(attrs), cons(head(attrs), acc))
    }
}

/// Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
/// flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
/// sites keep their `(attr abi ...)` clause.
pub fn xa_air_ipa_twin_attrs(attrs: Val) -> Val {
    let a0 = xa_air_ipa_strip_clone_attrs(attrs, None);
    let a1 = if al_truthy(&(xa_air_v_has_attr_p(attrs, "closed-world"))) {
        cons("closed-world", a0)
    } else {
        a0
    };
    let a2 = (if al_truthy(&(xa_air_v_has_attr_p(attrs, "raw-mv"))) { cons("raw-mv", a1) } else { a1 });
    if al_truthy(&(xa_air_v_has_attr_p(attrs, "raw-f64-v2"))) {
        cons("raw-f64-v2", a2)
    } else {
        a2
    }
}

/// Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
/// strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
pub fn xa_air_ipa_clone_attrs(attrs: Val, caller_attrs: Val, own: Val) -> Val {
    let base = xa_air_ipa_strip_clone_attrs(attrs, None);
    let a1 = if al_truthy(&(xa_air_opt_licm_tag_p(base, "loop-opt"))) {
        base
    } else {
        cons("loop-opt", base)
    };
    let a2 = if (al_truthy(&(xa_air_opt_licm_tag_p(caller_attrs, "no-loop-vec"))) &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(a1, "no-loop-vec")))))) {
        cons("no-loop-vec", a1)
    } else {
        a1
    };
    let a3 = if (al_truthy(&(xa_air_opt_licm_tag_p(caller_attrs, "acr-preempt"))) &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(a2, "acr-preempt")))))) {
        cons("acr-preempt", a2)
    } else {
        a2
    };
    cons(vec![sym("ipa-owner"), own], a3)
}

/// Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized).
pub fn xa_air_ipa_drop_bmask(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == "bmask")) {
        xa_air_ipa_drop_bmask(tail(attrs), acc)
    } else {
        xa_air_ipa_drop_bmask(tail(attrs), cons(head(attrs), acc))
    }
}

/// Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`.
pub fn xa_air_ipa_fresh_name(pfx: Val, id: i64, fm: Val) -> Val {
    let cand = concat("__ipa_", concat(pfx, concat("_", id.to_string())));
    if fm.contains_key(cand) {
        xa_air_ipa_fresh_name(pfx, al_wrap((id + 1)), fm)
    } else {
        cons(cand, al_wrap((id + 1)))
    }
}

/// True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`.
pub fn xa_air_ipa_val_caps_ok_p(ops: Val, vt: Val) -> Val {
    if ops.is_none() {
        true
    } else if (!(al_eq(xa_air_v_op_tag(head(ops)), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(head(ops));
        let ty = xa_air_v_op_type(head(ops), vt);
        let fs = xa_air_v_val_facts(nm, vt);
        if ((!ty.is_none()) &&
            (ty.to_string() == "val") &&
            (!(al_truthy(&(xa_air_v_has_fact_p(fs, "unique"))))) &&
            (!(al_truthy(&(xa_air_v_has_fact_p(fs, "consuming")))))) {
            xa_air_ipa_val_caps_ok_p(tail(ops), vt)
        } else {
            None
        }
    }
}

/// True when every operand of `ops` has type `val` in `vt`.
pub fn xa_air_ipa_ops_all_val_p(ops: Val, vt: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let ty = xa_air_v_op_type(head(ops), vt);
        if ((!ty.is_none()) && (ty.to_string() == "val")) {
            xa_air_ipa_ops_all_val_p(tail(ops), vt)
        } else {
            None
        }
    }
}

/// True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm).
pub fn xa_air_ipa_ops_ref_p(ops: Val, vset: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            if vset.contains_key(nth(1, op)) {
                true
            } else {
                xa_air_ipa_ops_ref_p(tail(ops), vset)
            }
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_ipa_ops_ref_p(xa_append_fast(nth(2, op), tail(ops)), vset)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_ipa_ops_ref_p(cons(nth(2, op), tail(ops)), vset)
        } else {
            xa_air_ipa_ops_ref_p(tail(ops), vset)
        }
    }
}

/// True when any operand of `ops` except index `skip` references a variable in `vset`.
pub fn xa_air_ipa_ops_ref_except_p(ops: Val, i: i64, skip: i64, vset: Val) -> Val {
    if ops.is_none() {
        None
    } else if (i == skip) {
        xa_air_ipa_ops_ref_except_p(tail(ops), al_wrap((i + 1)), skip, vset)
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        vset.contains_key(xa_air_v_op_arg1(head(ops)))) {
        true
    } else {
        xa_air_ipa_ops_ref_except_p(tail(ops), al_wrap((i + 1)), skip, vset)
    }
}

/// Builds a list of `n` copies of `v`.
pub fn xa_air_ipa_repeat(n: i64, v: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_air_ipa_repeat(al_wrap((n - 1)), v, cons(v, acc))
    }
}

/// Gets the integer count for `k` in map `m`, defaulting to 0.
pub fn xa_air_ipa_get_cnt(m: Val, k: Val) -> Val {
    let v = m.get(k);
    if v.is_none() {
        0
    } else {
        v
    }
}

/// Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil.
pub fn xa_air_ipa_clo_origin(opnd: Val, caller: Val, fm: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let vt = xa_air_fn_valtbl(caller);
        let ve = vt.get(xa_air_v_op_arg1(opnd));
        if (ve.is_none() || (!(nth(5, ve) == "h.clo.new"))) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), nth(3, ve))), nth(4, ve));
            let args = xa_air_inst_args(ins);
            let lname = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args)).to_string()
            } else {
                None
            };
            let lfn = (if lname.is_none() { None } else { fm.get(lname) });
            let caps = (if pairp(args) { tail(args) } else { None });
            let nc = xa_list_len(caps);
            if (lfn.is_none() ||
                (nc > 4) ||
                (!al_truthy(&(xa_air_sroa_lam_ok_p(lfn)))) ||
                (!(al_truthy(&(xa_air_ipa_val_caps_ok_p(caps, vt)))))) {
                None
            } else {
                let lblks = xa_air_fn_blocks(lfn);
                let lnb = lblks.len();
                let ok = if (nc == 0) {
                    ((xa_air_sroa_self_scan(lblks, 0, lnb, HashMap::new())).len() == 0)
                } else {
                    (!(al_truthy(&(xa_air_opt_h_inline_entry_has_pred_p(lblks, 0, lnb, xa_air_fn_blkidx(lfn))))))
                };
                if al_truthy(&(ok)) {
                    vec![lname, lfn, caps, nc]
                } else {
                    None
                }
            }
        }
    }
}

/// Records incoming block-reference argument lists for each target block name into `inc`.
pub fn xa_air_ipa_add_inc_ops(ops: Val, inc: Val) -> Val {
    if ops.is_none() {
        inc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            let bn = nth(1, op);
            xa_air_ipa_add_inc_ops(tail(ops), map_put(inc, bn, cons(nth(2, op), inc.get(bn))))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_ipa_add_inc_ops(cons(nth(2, op), tail(ops)), inc)
        } else {
            xa_air_ipa_add_inc_ops(tail(ops), inc)
        }
    }
}

/// Collects all incoming edge argument lists per block name across `blocks`.
pub fn xa_air_ipa_collect_inc(blocks: Val, b: i64, nb: i64, inc: Val) -> Val {
    if (b >= nb) {
        inc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_ipa_collect_inc(blocks, al_wrap((b + 1)), nb, (if term.is_none() { inc } else { xa_air_ipa_add_inc_ops(xa_air_term_args(term), inc) }))
    }
}

/// True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`.
pub fn xa_air_ipa_edges_all_in_p(edges: Val, pos: i64, aset: Val) -> Val {
    if edges.is_none() {
        true
    } else {
        let a = nth(pos, head(edges));
        if ((!a.is_none()) &&
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            aset.contains_key(xa_air_v_op_arg1(a))) {
            xa_air_ipa_edges_all_in_p(tail(edges), pos, aset)
        } else {
            None
        }
    }
}

/// Seeds candidate alias set with `root` and every non-entry block parameter of type `val`.
pub fn xa_air_ipa_seed_bp(params: Val, j: i64, bname: Val, pinfo: Val, aset: Val) -> Val {
    if params.is_none() {
        cons(pinfo, aset)
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        if (ty == "val") {
            xa_air_ipa_seed_bp(tail(params), al_wrap((j + 1)), bname, map_put(pinfo, nm, cons(bname, j)), map_put(aset, nm, true))
        } else {
            xa_air_ipa_seed_bp(tail(params), al_wrap((j + 1)), bname, pinfo, aset)
        }
    }
}

/// Seeds candidate alias block parameters across blocks `1..nb-1`.
pub fn xa_air_ipa_seed_blks(blocks: Val, b: i64, nb: i64, pinfo: Val, aset: Val) -> Val {
    if (b >= nb) {
        cons(pinfo, aset)
    } else {
        let blk = al_vec_ref(blocks, b);
        let r = xa_air_ipa_seed_bp(xa_air_blk_params(blk), 0, xa_air_blk_name(blk), pinfo, aset);
        xa_air_ipa_seed_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))
    }
}

/// Prunes one round of candidate block parameters whose incoming edges are not all in `aset`.
pub fn xa_air_ipa_prune_bp(ks: Val, pinfo: Val, inc: Val, aset: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(aset, chg)
    } else {
        let nm = head(ks);
        let pj = pinfo.get(nm);
        let edges = inc.get(head(pj));
        let ok = (if pairp(edges) { xa_air_ipa_edges_all_in_p(edges, tail(pj), aset) } else { None });
        if al_truthy(&(ok)) {
            xa_air_ipa_prune_bp(tail(ks), pinfo, inc, aset, chg)
        } else {
            xa_air_ipa_prune_bp(tail(ks), pinfo, inc, map_del(aset, nm), true)
        }
    }
}

/// Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`.
pub fn xa_air_ipa_alias_gfp(pinfo: Val, inc: Val, aset: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        aset
    } else {
        let r = xa_air_ipa_prune_bp(map_keys(pinfo), pinfo, inc, aset, None);
        if al_truthy(&(tail(r))) {
            xa_air_ipa_alias_gfp(pinfo, inc, head(r), al_wrap((fuel - 1)))
        } else {
            head(r)
        }
    }
}

/// Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it.
pub fn xa_air_ipa_hof_aliases(hof: Val, idx: i64) -> Val {
    let blocks = xa_air_fn_blocks(hof);
    let nb = blocks.len();
    let e = blocks[0];
    let p = nth(idx, xa_air_blk_params(e));
    if (p.is_none() || (!(xa_air_v_param_type(p).to_string() == "val"))) {
        None
    } else {
        let root = xa_air_v_param_name(p);
        let inc = xa_air_ipa_collect_inc(blocks, 0, nb, HashMap::new());
        let sd = xa_air_ipa_seed_blks(blocks, 1, nb, HashMap::new(), map_put(HashMap::new(), root, true));
        let aset = xa_air_ipa_alias_gfp(head(sd), inc, tail(sd), al_wrap((head(sd).len() + 2)));
        let e_edges = inc.get(xa_air_blk_name(e));
        if (e_edges.is_none() || al_truthy(&(xa_air_ipa_edges_all_in_p(e_edges, idx, aset)))) {
            aset
        } else {
            None
        }
    }
}

/// Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape.
pub fn xa_air_ipa_hof_cls_inst(ins: Val, key: Val, hof_name: Val, hof_params: Val, hof_rets: Val, idx: i64, larity: i64, vt: Val, aset: Val, sites: Val) -> Val {
    let args = xa_air_inst_args(ins);
    if (!(al_truthy(&(xa_air_ipa_ops_ref_p(args, aset))))) {
        sites
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        if ((op == "call.clo") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            aset.contains_key(xa_air_v_op_arg1(head(args))) &&
            (!(al_truthy(&(xa_air_ipa_ops_ref_p(tail(args), aset))))) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)).to_string() == "val") &&
            al_truthy(&(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins)))) &&
            (xa_list_len(tail(args)) == larity) &&
            al_truthy(&(xa_air_ipa_ops_all_val_p(tail(args), vt)))) {
            map_put(sites, key, sym("clo"))
        } else if ((op == "call.rt") &&
            pairp(args) &&
            pairp(tail(args)) &&
            (xa_air_v_callee_name(args) == "rt_b_funcall") &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            aset.contains_key(xa_air_v_op_arg1(nth(1, args))) &&
            (!(al_truthy(&(xa_air_ipa_ops_ref_p(tail(tail(args)), aset))))) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)).to_string() == "val") &&
            al_truthy(&(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins)))) &&
            (xa_list_len(tail(tail(args))) == larity) &&
            al_truthy(&(xa_air_ipa_ops_all_val_p(tail(tail(args)), vt)))) {
            map_put(sites, key, sym("fc"))
        } else if ((op == "call") &&
            pairp(args) &&
            (xa_air_v_callee_name(args) == hof_name) &&
            al_truthy(&(xa_air_ipa_call_ok_p(ins, vt))) &&
            al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), hof_params, vt))) &&
            al_truthy(&(xa_air_opt_h_inline_dsts_match_p(dsts, hof_rets))) &&
            al_truthy(&({
                let a = nth(idx, tail(args));
                (
                    (!a.is_none()) &&
                    (al_eq(xa_air_v_op_tag(a), sym("var")) && aset.contains_key(xa_air_v_op_arg1(a)))
                )
            })) &&
            (!(al_truthy(&(xa_air_ipa_ops_ref_except_p(tail(args), 0, idx, aset)))))) {
            map_put(sites, key, sym("self"))
        } else {
            None
        }
    }
}

/// Classifies all instructions of block `b` inside `hof`.
pub fn xa_air_ipa_hof_cls_insts(insts: Val, i: i64, n: i64, b: i64, hof_name: Val, hof_params: Val, hof_rets: Val, idx: i64, larity: i64, vt: Val, aset: Val, sites: Val) -> Val {
    if sites.is_none() {
        None
    } else if (i >= n) {
        sites
    } else {
        let ns = xa_air_ipa_hof_cls_inst(al_vec_ref(insts, i), xa_air_sroa_key(b, i), hof_name, hof_params, hof_rets, idx, larity, vt, aset, sites);
        xa_air_ipa_hof_cls_insts(insts, al_wrap((i + 1)), n, b, hof_name, hof_params, hof_rets, idx, larity, vt, aset, ns)
    }
}

/// Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`.
pub fn xa_air_ipa_hof_edge_ok_p(bargs: Val, tparams: Val, aset: Val) -> Val {
    if (bargs.is_none() && tparams.is_none()) {
        true
    } else if (bargs.is_none() || tparams.is_none()) {
        None
    } else {
        let a = head(bargs);
        let tp = head(tparams);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            aset.contains_key(xa_air_v_op_arg1(a)) &&
            (!aset.contains_key(xa_air_v_param_name(tp)))) {
            None
        } else {
            xa_air_ipa_hof_edge_ok_p(tail(bargs), tail(tparams), aset)
        }
    }
}

/// Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes.
pub fn xa_air_ipa_hof_branch_ok_p(ops: Val, blocks: Val, blkidx: Val, aset: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            if aset.contains_key(nth(1, op)) {
                None
            } else {
                xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)
            }
        } else if al_eq(tag, sym("blk-ref")) {
            let bi = blkidx.get(nth(1, op));
            if (bi.is_none() ||
                (!(al_truthy(&(xa_air_ipa_hof_edge_ok_p(nth(2, op), xa_air_blk_params(al_vec_ref(blocks, bi)), aset)))))) {
                None
            } else {
                xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)
            }
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_ipa_hof_branch_ok_p(cons(nth(2, op), tail(ops)), blocks, blkidx, aset)
        } else {
            xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)
        }
    }
}

/// Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape.
pub fn xa_air_ipa_hof_cls_term(term: Val, b: i64, blocks: Val, blkidx: Val, hof_name: Val, hof_params: Val, hof_rets: Val, idx: i64, larity: i64, vt: Val, aset: Val, tsites: Val) -> Val {
    if term.is_none() {
        tsites
    } else {
        let args = xa_air_term_args(term);
        if (!(al_truthy(&(xa_air_ipa_ops_ref_p(args, aset))))) {
            tsites
        } else {
            let op = xa_air_term_op(term).to_string();
            if ((op == "jump") || (op == "br") || (op == "switch")) {
                if al_truthy(&(xa_air_ipa_hof_branch_ok_p(args, blocks, blkidx, aset))) {
                    tsites
                } else {
                    None
                }
            } else if ((op == "tailcall.clo") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                aset.contains_key(xa_air_v_op_arg1(head(args))) &&
                (!(al_truthy(&(xa_air_ipa_ops_ref_p(tail(args), aset))))) &&
                (hof_rets == vec!["val"]) &&
                al_truthy(&(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term)))) &&
                (xa_list_len(tail(args)) == larity) &&
                al_truthy(&(xa_air_ipa_ops_all_val_p(tail(args), vt)))) {
                map_put(tsites, b, sym("tail-clo"))
            } else if ((op == "tailcall") &&
                pairp(args) &&
                (xa_air_v_callee_name(args) == hof_name) &&
                xa_air_term_attrs(term).is_none() &&
                al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), hof_params, vt))) &&
                al_truthy(&({
                    let a = nth(idx, tail(args));
                    (
                        (!a.is_none()) &&
                        (al_eq(xa_air_v_op_tag(a), sym("var")) && aset.contains_key(xa_air_v_op_arg1(a)))
                    )
                })) &&
                (!(al_truthy(&(xa_air_ipa_ops_ref_except_p(tail(args), 0, idx, aset)))))) {
                map_put(tsites, b, sym("tail-self"))
            } else {
                None
            }
        }
    }
}

/// True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`).
pub fn xa_air_ipa_has_invoke_p(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&({
        let v = m.get(head(ks));
        (al_eq(v, sym("clo")) || (al_eq(v, sym("fc")) || al_eq(v, sym("tail-clo"))))
    })) {
        true
    } else {
        xa_air_ipa_has_invoke_p(tail(ks), m)
    }
}

/// Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil.
pub fn xa_air_ipa_hof_scan_blks(blocks: Val, b: i64, nb: i64, blkidx: Val, hof_name: Val, hof_params: Val, hof_rets: Val, idx: i64, larity: i64, vt: Val, aset: Val, sites: Val, tsites: Val) -> Val {
    if (b >= nb) {
        if (al_truthy(&(xa_air_ipa_has_invoke_p(map_keys(sites), sites))) ||
            al_truthy(&(xa_air_ipa_has_invoke_p(map_keys(tsites), tsites)))) {
            vec![aset, sites, tsites]
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let s1 = xa_air_ipa_hof_cls_insts(insts, 0, insts.len(), b, hof_name, hof_params, hof_rets, idx, larity, vt, aset, sites);
        if s1.is_none() {
            None
        } else {
            let t1 = xa_air_ipa_hof_cls_term(xa_air_blk_term(blk), b, blocks, blkidx, hof_name, hof_params, hof_rets, idx, larity, vt, aset, tsites);
            if t1.is_none() {
                None
            } else {
                xa_air_ipa_hof_scan_blks(blocks, al_wrap((b + 1)), nb, blkidx, hof_name, hof_params, hof_rets, idx, larity, vt, aset, s1, t1)
            }
        }
    }
}

/// Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`.
pub fn xa_air_ipa_hof_analyze(hof: Val, idx: i64, larity: i64) -> Val {
    let aset = xa_air_ipa_hof_aliases(hof, idx);
    if aset.is_none() {
        None
    } else {
        let blocks = xa_air_fn_blocks(hof);
        xa_air_ipa_hof_scan_blks(blocks, 0, blocks.len(), xa_air_fn_blkidx(hof), xa_air_fn_name(hof), xa_air_fn_params(hof), xa_air_fn_rets(hof), idx, larity, xa_air_fn_valtbl(hof), aset, HashMap::new(), HashMap::new())
    }
}

/// Drops parameters whose names belong to `aset` from `params`.
pub fn xa_air_ipa_drop_alias_params(params: Val, aset: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        xa_air_ipa_drop_alias_params(tail(params), aset, (if aset.contains_key(xa_air_v_param_name(p)) { acc } else { cons(p, acc) }))
    }
}

/// Drops edge arguments corresponding to target block parameters in `aset`.
pub fn xa_air_ipa_drop_alias_args(bargs: Val, tparams: Val, aset: Val, acc: Val) -> Val {
    if (bargs.is_none() || tparams.is_none()) {
        reverse(acc)
    } else {
        xa_air_ipa_drop_alias_args(tail(bargs), tail(tparams), aset, if aset.contains_key(xa_air_v_param_name(head(tparams))) {
            acc
        } else {
            cons(head(bargs), acc)
        })
    }
}

/// Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
pub fn xa_air_ipa_hof_rw_blk_ref(op: Val, blocks: Val, blkidx: Val, entry_name: Val, cap_vars: Val, aset: Val) -> Val {
    let bn = nth(1, op);
    let bi = blkidx.get(bn);
    let tparams = xa_air_blk_params(al_vec_ref(blocks, bi));
    let kept = xa_air_ipa_drop_alias_args(nth(2, op), tparams, aset, None);
    let nargs = (if (bn == entry_name) { xa_append_fast(cap_vars, kept) } else { kept });
    vec![sym("blk-ref"), bn, nargs]
}

/// Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
pub fn xa_air_ipa_hof_rw_term_ops(ops: Val, blocks: Val, blkidx: Val, entry_name: Val, cap_vars: Val, aset: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons(xa_air_ipa_hof_rw_blk_ref(op, blocks, blkidx, entry_name, cap_vars, aset), acc))
        } else if al_eq(tag, sym("sw-arm")) {
            let tgt = nth(2, op);
            let nr = if (pairp(tgt) && al_eq(head(tgt), sym("blk-ref"))) {
                xa_air_ipa_hof_rw_blk_ref(tgt, blocks, blkidx, entry_name, cap_vars, aset)
            } else {
                tgt
            };
            xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons(vec![sym("sw-arm"), nth(1, op), nr], acc))
        } else {
            xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons(op, acc))
        }
    }
}

/// Rewrites one block's instructions for a specialized HOF clone.
pub fn xa_air_ipa_hof_rw_insts(insts: Val, i: i64, n: i64, b: i64, sites: Val, lam_tgt: Val, new_name: Val, cap_vars: Val, idx: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let s = sites.get(xa_air_sroa_key(b, i));
        let args = xa_air_inst_args(ins);
        let nins = (if al_eq(s, sym("clo")) { xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons(vec![sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(args))),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) } else { (if al_eq(s, sym("fc")) { xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons(vec![sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(tail(args)))),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) } else { (if al_eq(s, sym("self")) { xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons(
                vec![sym("imm-sym"), new_name],
                xa_append_fast(cap_vars, xa_air_sroa_drop_nth(tail(args), idx, None))
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), None)
        ) } else { ins }) }) });
        xa_air_ipa_hof_rw_insts(insts, al_wrap((i + 1)), n, b, sites, lam_tgt, new_name, cap_vars, idx, cons(nins, acc))
    }
}

/// Rewrites all blocks of `hof` into its specialized clone body.
pub fn xa_air_ipa_hof_rw_blks(blocks: Val, b: i64, nb: i64, blkidx: Val, entry_name: Val, pre: Val, cap_vars: Val, idx: i64, lam_tgt: Val, new_name: Val, aset: Val, sites: Val, tsites: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ninsts = xa_air_ipa_hof_rw_insts(insts, 0, insts.len(), b, sites, lam_tgt, new_name, cap_vars, idx, None);
        let bparams0 = xa_air_ipa_drop_alias_params(xa_air_blk_params(blk), aset, None);
        let nbparams = (if (b == 0) { xa_append_fast(pre, bparams0) } else { bparams0 });
        let t0 = xa_air_blk_term(blk);
        let ts = tsites.get(b);
        let nterm = (if al_eq(ts, sym("tail-clo")) { xa_air_mk_term(
            "tailcall",
            cons(vec![sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(xa_air_term_args(t0)))),
            xa_air_term_src(t0),
            None
        ) } else { (if al_eq(ts, sym("tail-self")) { xa_air_mk_term(
            "tailcall",
            cons(
                vec![sym("imm-sym"), new_name],
                xa_append_fast(cap_vars, xa_air_sroa_drop_nth(tail(xa_air_term_args(t0)), idx, None))
            ),
            xa_air_term_src(t0),
            None
        ) } else { (if t0.is_none() { t0 } else { xa_air_mk_term(
            xa_air_term_op(t0),
            xa_air_ipa_hof_rw_term_ops(xa_air_term_args(t0), blocks, blkidx, entry_name, cap_vars, aset, None),
            xa_air_term_src(t0),
            xa_air_term_attrs(t0)
        ) }) }) });
        xa_air_ipa_hof_rw_blks(blocks, al_wrap((b + 1)), nb, blkidx, entry_name, pre, cap_vars, idx, lam_tgt, new_name, aset, sites, tsites, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                nbparams,
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params.
pub fn xa_air_ipa_hof_clone(hof: Val, idx: i64, new_name: Val, lam_tgt: Val, ncaps: i64, an: Val, caller_attrs: Val) -> Val {
    let blocks = xa_air_fn_blocks(hof);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(hof);
    let entry_name = xa_air_blk_name(blocks[0]);
    let pre = xa_air_sroa_cap_params(
        ncaps,
        0,
        xa_air_sroa_defnames(blocks, 0, nb, HashMap::new()),
        HashMap::new(),
        None
    );
    let cap_vars = xa_air_sroa_param_vars(pre, None);
    let nblks = xa_air_ipa_hof_rw_blks(blocks, 0, nb, blkidx, entry_name, pre, cap_vars, idx, lam_tgt, new_name, nth(0, an), nth(1, an), nth(2, an), None);
    let nparams = xa_append_fast(pre, xa_air_sroa_drop_nth(xa_air_fn_params(hof), idx, None));
    let nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(hof), caller_attrs, xa_air_ipa_origin_name(hof));
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            new_name,
            nparams,
            xa_air_fn_rets(hof),
            xa_air_fn_effects(hof),
            xa_air_fn_caps(hof),
            nblks,
            HashMap::new(),
            None,
            HashMap::new(),
            nattrs
        ),
        nblks
    )
}

/// Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
/// Returns `(idx lam-name lam-fn caps nc an)` or nil.
pub fn xa_air_ipa_pick_hof_arg(cargs: Val, idx: i64, caller: Val, hof: Val, fm: Val) -> Val {
    if cargs.is_none() {
        None
    } else {
        let orig = xa_air_ipa_clo_origin(head(cargs), caller, fm);
        if orig.is_none() {
            xa_air_ipa_pick_hof_arg(tail(cargs), al_wrap((idx + 1)), caller, hof, fm)
        } else {
            let lfn = nth(1, orig);
            let hcaps = {
                let c = xa_air_fn_caps(hof);
                if numberp(c) {
                    c
                } else {
                    0
                }
            };
            let lcaps = {
                let c = xa_air_fn_caps(lfn);
                if numberp(c) {
                    c
                } else {
                    0
                }
            };
            let an = if al_truthy(&(xa_air_cap_allowed_p(lcaps, hcaps))) {
                xa_air_ipa_hof_analyze(hof, idx, xa_list_len(xa_air_fn_params(lfn)))
            } else {
                None
            };
            if (!an.is_none()) {
                vec![idx, nth(0, orig), lfn, nth(2, orig), nth(3, orig), an]
            } else {
                xa_air_ipa_pick_hof_arg(tail(cargs), al_wrap((idx + 1)), caller, hof, fm)
            }
        }
    }
}

/// Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
/// State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
pub fn xa_air_ipa_get_lam_tgt(lname: Val, lfn: Val, nc: i64, caller_attrs: Val, st: Val) -> Val {
    if (nc == 0) {
        cons(lname, st)
    } else {
        let lcache = nth(1, st);
        let lkey = concat(lname, concat(":", nc.to_string()));
        let hit = lcache.get(lkey);
        if (!hit.is_none()) {
            cons(hit, st)
        } else {
            let fr = xa_air_ipa_fresh_name("lam", nth(5, st), nth(0, st));
            let enm = head(fr);
            let nid = tail(fr);
            let ef0 = xa_air_sroa_env_fn(lfn, nc, enm);
            if ef0.is_none() {
                None
            } else {
                let ef = xa_air_mk_fn(
                    xa_air_fn_name(ef0),
                    xa_air_fn_params(ef0),
                    xa_air_fn_rets(ef0),
                    xa_air_fn_effects(ef0),
                    xa_air_fn_caps(ef0),
                    xa_air_fn_blocks(ef0),
                    xa_air_fn_valtbl(ef0),
                    xa_air_fn_valord(ef0),
                    xa_air_fn_blkidx(ef0),
                    xa_air_ipa_clone_attrs(xa_air_fn_attrs(ef0), caller_attrs, xa_air_ipa_origin_name(lfn))
                );
                let st2 = vec![
                    map_put(nth(0, st), enm, ef),
                    map_put(lcache, lkey, enm),
                    nth(2, st),
                    nth(3, st),
                    nth(4, st),
                    nid,
                    cons(ef, nth(6, st))
                ];
                cons(enm, st2)
            }
        }
    }
}

/// Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
/// Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
/// integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
pub fn xa_air_ipa_get_hof_spec(hof: Val, idx: i64, lname: Val, lfn: Val, nc: i64, an: Val, caller_attrs: Val, st: Val) -> Val {
    let hname = xa_air_fn_name(hof);
    let hcache = nth(2, st);
    let hkey = concat(idx.to_string(), concat(":", concat(nc.to_string(), concat(":", concat(hname.len().to_string(), concat(":", concat(hname, lname)))))));
    let hit = hcache.get(hkey);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let pc = xa_air_ipa_get_cnt(nth(3, st), hname);
        let tc = nth(4, st);
        if ((pc >= 4) || (tc >= 24)) {
            None
        } else {
            let lr = xa_air_ipa_get_lam_tgt(lname, lfn, nc, caller_attrs, st);
            if lr.is_none() {
                None
            } else {
                let ltgt = head(lr);
                let st1 = tail(lr);
                let fr = xa_air_ipa_fresh_name("hof", nth(5, st1), nth(0, st1));
                let snm = head(fr);
                let nid = tail(fr);
                let sfn = xa_air_ipa_hof_clone(hof, idx, snm, ltgt, nc, an, caller_attrs);
                let st2 = vec![
                    map_put(nth(0, st1), snm, sfn),
                    nth(1, st1),
                    map_put(nth(2, st1), hkey, snm),
                    map_put(nth(3, st1), hname, al_wrap((pc + 1))),
                    al_wrap((tc + 1)),
                    nid,
                    cons(sfn, nth(6, st1))
                ];
                cons(snm, st2)
            }
        }
    }
}

/// Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`.
pub fn xa_air_ipa_hof_rw_call(ins: Val, caller: Val, caller_caps: Val, st: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let vt = xa_air_fn_valtbl(caller);
    if (!((op == "call") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_truthy(&(xa_air_ipa_call_ok_p(ins, vt))))) {
        vec![ins, st, None]
    } else {
        let hname = xa_air_v_op_arg1(head(args)).to_string();
        let hof = (if (hname == xa_air_fn_name(caller)) { None } else { (nth(0, st)).get(hname) });
        if (hof.is_none() ||
            (!(al_truthy(&(xa_air_ipa_callee_ok_p(hof, 180))))) ||
            (!(al_truthy(&(xa_air_cap_allowed_p(
                {
                    let c = xa_air_fn_caps(hof);
                    if numberp(c) {
                        c
                    } else {
                        0
                    }
                },
                caller_caps
            ))))) ||
            (!(al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hof), vt))))) ||
            (!(al_truthy(&(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hof))))))) {
            vec![ins, st, None]
        } else {
            let pick = xa_air_ipa_pick_hof_arg(tail(args), 0, caller, hof, nth(0, st));
            if pick.is_none() {
                vec![ins, st, None]
            } else {
                let sr = xa_air_ipa_get_hof_spec(hof, nth(0, pick), nth(1, pick), nth(2, pick), nth(4, pick), nth(5, pick), xa_air_fn_attrs(caller), st);
                if sr.is_none() {
                    vec![ins, st, None]
                } else {
                    let snm = head(sr);
                    let nargs = cons(
                        vec![sym("imm-sym"), snm],
                        xa_append_fast(nth(3, pick), xa_air_sroa_drop_nth(tail(args), nth(0, pick), None))
                    );
                    let nins = xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call",
                        nargs,
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), None)
                    );
                    vec![nins, tail(sr), true]
                }
            }
        }
    }
}

/// Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`.
pub fn xa_air_ipa_hof_rw_tail(term: Val, caller: Val, caller_caps: Val, st: Val) -> Val {
    if (term.is_none() ||
        (!(xa_air_term_op(term).to_string() == "tailcall")) ||
        (!xa_air_term_attrs(term).is_none())) {
        vec![term, st, None]
    } else {
        let args = xa_air_term_args(term);
        let vt = xa_air_fn_valtbl(caller);
        if (!(pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))) {
            vec![term, st, None]
        } else {
            let hname = xa_air_v_op_arg1(head(args)).to_string();
            let hof = (if (hname == xa_air_fn_name(caller)) { None } else { (nth(0, st)).get(hname) });
            if (hof.is_none() ||
                (!(al_truthy(&(xa_air_ipa_callee_ok_p(hof, 180))))) ||
                (!(al_truthy(&(xa_air_cap_allowed_p(
                    {
                        let c = xa_air_fn_caps(hof);
                        if numberp(c) {
                            c
                        } else {
                            0
                        }
                    },
                    caller_caps
                ))))) ||
                (!(al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hof), vt))))) ||
                (!(xa_air_fn_rets(hof) == xa_air_fn_rets(caller)))) {
                vec![term, st, None]
            } else {
                let pick = xa_air_ipa_pick_hof_arg(tail(args), 0, caller, hof, nth(0, st));
                if pick.is_none() {
                    vec![term, st, None]
                } else {
                    let sr = xa_air_ipa_get_hof_spec(hof, nth(0, pick), nth(1, pick), nth(2, pick), nth(4, pick), nth(5, pick), xa_air_fn_attrs(caller), st);
                    if sr.is_none() {
                        vec![term, st, None]
                    } else {
                        let snm = head(sr);
                        let nargs = cons(
                            vec![sym("imm-sym"), snm],
                            xa_append_fast(nth(3, pick), xa_air_sroa_drop_nth(tail(args), nth(0, pick), None))
                        );
                        let nterm = xa_air_mk_term("tailcall", nargs, xa_air_term_src(term), None);
                        vec![nterm, tail(sr), true]
                    }
                }
            }
        }
    }
}

/// Rewrites instructions of one caller block for HOF specialization.
pub fn xa_air_ipa_hof_caller_insts(insts: Val, i: i64, n: i64, caller: Val, caller_caps: Val, st: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), st, chg]
    } else {
        let r = xa_air_ipa_hof_rw_call(al_vec_ref(insts, i), caller, caller_caps, st);
        xa_air_ipa_hof_caller_insts(insts, al_wrap((i + 1)), n, caller, caller_caps, nth(1, r), cons(nth(0, r), acc), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

/// Rewrites all blocks of `caller` for HOF specialization.
pub fn xa_air_ipa_hof_caller_blks(blocks: Val, b: i64, nb: i64, caller: Val, caller_caps: Val, st: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), st, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa_hof_caller_insts(insts, 0, insts.len(), caller, caller_caps, st, None, None);
        let tr = xa_air_ipa_hof_rw_tail(xa_air_blk_term(blk), caller, caller_caps, nth(1, ir));
        let bchg = al_or(nth(2, ir), || nth(2, tr));
        let nblk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nth(0, tr),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_ipa_hof_caller_blks(blocks, al_wrap((b + 1)), nb, caller, caller_caps, nth(1, tr), cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Drops unused `h.clo.new` instructions in one block after HOF specialization.
pub fn xa_air_ipa_drop_dead_clo_insts(insts: Val, i: i64, n: i64, uses: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        let dead = (
            (!d0.is_none()) &&
            ((xa_air_inst_op(ins).to_string() == "h.clo.new") && (!uses.contains_key(d0)))
        );
        xa_air_ipa_drop_dead_clo_insts(insts, al_wrap((i + 1)), n, uses, (if al_truthy(&(dead)) { acc } else { cons(ins, acc) }), (if al_truthy(&(chg)) { chg } else { dead }))
    }
}

/// Drops unused `h.clo.new` instructions across all blocks of a rewritten caller.
pub fn xa_air_ipa_drop_dead_clo_blks(blocks: Val, b: i64, nb: i64, uses: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            blocks
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_ipa_drop_dead_clo_insts(insts, 0, insts.len(), uses, None, None);
        let nblk = if al_truthy(&(tail(r))) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_ipa_drop_dead_clo_blks(blocks, al_wrap((b + 1)), nb, uses, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`).
pub fn xa_air_ipa_top_init_p(fn_: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let n = nm.len();
    if (nm == "__air_top_init") {
        true
    } else {
        (if (n > 15) { string_eq_at(nm, 0, "__air_top_init_") } else { None })
    }
}

/// True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
/// closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
pub fn xa_air_ipa_blks_clo_new_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_ipa_insts_clo_new_p(insts, 0, insts.len())
    })) {
        true
    } else {
        xa_air_ipa_blks_clo_new_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when an instruction of `insts` from `i` is an `h.clo.new`.
pub fn xa_air_ipa_insts_clo_new_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "h.clo.new") {
        true
    } else {
        xa_air_ipa_insts_clo_new_p(insts, al_wrap((i + 1)), n)
    }
}

/// Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`.
pub fn xa_air_ipa_hof_caller(fn_: Val, st: Val) -> Val {
    if ((!al_truthy(&(xa_air_ipa_loop_opt_p(fn_)))) ||
        al_truthy(&(xa_air_ipa_top_init_p(fn_))) ||
        (!(al_truthy(&(xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len())))))) {
        cons(fn_, st)
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let ccaps = {
            let c = xa_air_fn_caps(fn_);
            if numberp(c) {
                c
            } else {
                0
            }
        };
        let r = xa_air_ipa_hof_caller_blks(blocks, 0, nb, fn_, ccaps, st, None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            cons(fn_, nth(1, r))
        } else {
            let b1 = nth(0, r);
            let uses = xa_air_opt_count_uses_blks(b1, 0, nb, HashMap::new());
            let b2 = xa_air_ipa_drop_dead_clo_blks(b1, 0, nb, uses, None, None);
            cons(xa_air_opt_rebuild_fn(fn_, b2), nth(1, r))
        }
    }
}

/// Iterates Pass A across all module functions, returning `(funcs . final-st)`.
pub fn xa_air_ipa_spec_hof_loop(fs: Val, orig: Val, st: Val, acc: Val, chg: Val) -> Val {
    if fs.is_none() {
        if (!al_truthy(&(chg))) {
            cons(orig, st)
        } else {
            cons(xa_append_fast(reverse(acc), reverse(nth(6, st))), st)
        }
    } else {
        let fn_ = head(fs);
        let r = xa_air_ipa_hof_caller(fn_, st);
        let nfn = head(r);
        xa_air_ipa_spec_hof_loop(tail(fs), orig, tail(r), cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total).
pub fn xa_air_ipa_spec_hof(funcs: Val, data_kinds: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs)))) ||
        (pairp(funcs) &&
            (al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "opt-size"))) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "wasm-compact")))))) {
        funcs
    } else {
        let fm = xa_air_sroa_fn_map(funcs, HashMap::new());
        let st = vec![fm, HashMap::new(), HashMap::new(), HashMap::new(), 0, 0, None];
        let p1 = xa_air_ipa_spec_hof_loop(funcs, funcs, st, None, None);
        let r1 = head(p1);
        let st1 = tail(p1);
        let out = if al_eq(r1, funcs) {
            funcs
        } else {
            {
                let fm2 = xa_air_sroa_fn_map(r1, HashMap::new());
                let st2 = vec![fm2, nth(1, st1), nth(2, st1), nth(3, st1), nth(4, st1), nth(5, st1), None];
                head(xa_air_ipa_spec_hof_loop(r1, r1, st2, None, None))
            }
        };
        xa_air_ipa_mark_sv_nomv(out)
    }
}

/// The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
/// same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
/// `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
/// screened again. Returns `cands` itself when no function changed.
pub fn xa_air_opt_h_inline_update_cands(old: Val, new: Val, data_kinds: Val, rets_map: Val, cands: Val) -> Val {
    if (old.is_none() || new.is_none()) {
        cands
    } else if al_eq(head(old), head(new)) {
        xa_air_opt_h_inline_update_cands(tail(old), tail(new), data_kinds, rets_map, cands)
    } else {
        let fn_ = head(new);
        let nm = xa_air_fn_name(fn_);
        let r = xa_air_opt_h_inline_build_cands_loop(vec![fn_], data_kinds, rets_map, HashMap::new());
        let nc = (if r.contains_key(nm) { map_put(cands, nm, r.get(nm)) } else { (if cands.contains_key(nm) { map_del(cands, nm) } else { cands }) });
        xa_air_opt_h_inline_update_cands(tail(old), tail(new), data_kinds, rets_map, nc)
    }
}

/// True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
/// xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
pub fn xa_air_opt_h_inline_has_site_p(blocks: Val, b: i64, nb: i64, cand_map: Val, self_: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_h_inline_insts_site_p(insts, 0, insts.len(), cand_map, self_)
    })) {
        true
    } else {
        xa_air_opt_h_inline_has_site_p(blocks, al_wrap((b + 1)), nb, cand_map, self_)
    }
}

/// True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`.
pub fn xa_air_opt_h_inline_insts_site_p(insts: Val, i: i64, n: i64, cand_map: Val, self_: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let cn = if (xa_air_inst_op(ins).to_string() == "call") {
            xa_air_v_callee_name(xa_air_inst_args(ins))
        } else {
            None
        };
        if (stringp(cn) && cand_map.contains_key(cn) && (!(cn == self_))) {
            true
        } else {
            xa_air_opt_h_inline_insts_site_p(insts, al_wrap((i + 1)), n, cand_map, self_)
        }
    }
}

/// Runtime routines that read only the `f64` payload of their `val` arguments, never their identity.
pub fn xa_air_sroa_bx_rt_p(rtn: Val) -> Val {
    (
        (rtn == "rt_b_f64_add") ||
        (
            (rtn == "rt_b_f64_sub") ||
            (
                (rtn == "rt_b_f64_mul") ||
                (
                    (rtn == "rt_b_f64_div") ||
                    (
                        (rtn == "rt_b_f64_lt") ||
                        (
                            (rtn == "rt_b_f64_gt") ||
                            (
                                (rtn == "rt_b_f64_eq") ||
                                (
                                    (rtn == "rt_b_f64_sqrt") ||
                                    (
                                        (rtn == "rt_b_f64_floor") ||
                                        (
                                            (rtn == "rt_b_f64_ceil") ||
                                            (
                                                (rtn == "rt_b_f64_trunc") ||
                                                ((rtn == "rt_b_f64_to_bits") || ((rtn == "rt_b_f64_to_int") || (rtn == "rt_b_f64_to_str")))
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

/// Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
/// 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
/// offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
pub fn xa_air_sroa_bx_use_class(opstr: Val, args: Val) -> Val {
    if ((opstr == "h.f64.unbox") ||
        (opstr == "h.is") ||
        (opstr == "h.null?") ||
        (opstr == "h.add") ||
        (opstr == "h.sub") ||
        (opstr == "h.mul") ||
        (opstr == "h.div") ||
        (opstr == "h.lt") ||
        (opstr == "h.le") ||
        (opstr == "h.gt") ||
        (opstr == "h.ge")) {
        sym("value")
    } else if ((opstr == "call.rt") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_truthy(&(xa_air_sroa_bx_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
        sym("value")
    } else if ((opstr == "call.rt") &&
        (xa_list_len(args) == 4) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_truthy(&(xa_air_opt_fset_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
        sym("lane")
    } else if ((opstr == "h.check") || (opstr == "h.refine")) {
        sym("alias")
    } else if ((opstr == "l.load") &&
        (xa_list_len(args) == 3) &&
        (xa_air_sroa_imm_type(nth(0, args)) == "f64") &&
        (xa_air_sroa_imm_int(nth(2, args)) == 3)) {
        sym("load")
    } else {
        None
    }
}

/// True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
/// `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
pub fn xa_air_sroa_bx_def_f64_p(ins: Val, opstr: Val, args: Val, dk: Val) -> Val {
    al_or(
        xa_air_opt_h_facts_satisfy_p(xa_air_inst_facts(ins), "f64"),
        || al_or(
            {
                let pf = xa_air_opt_h_def_proven_fact(opstr, args);
                (if (!pf.is_none()) { xa_air_opt_h_fact_satisfy_p(pf, "f64") } else { None })
            },
            || (
                (opstr == "h.const") &&
                (
                    mapp(dk) &&
                    (
                        pairp(args) &&
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) &&
                            (dk.get(xa_air_v_op_arg1(head(args)).to_string()) == "f64")
                        )
                    )
                )
            )
        )
    )
}

/// True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
/// handler or across an arena exit keep the representation the region lowering expects).
pub fn xa_air_sroa_bx_region_op_p(opstr: Val) -> Val {
    (
        (opstr == "h.catch.enter") ||
        ((opstr == "h.catch.exit") || ((opstr == "h.arena.enter") || (opstr == "h.arena.exit")))
    )
}

/// Adds the parameters whose facts prove `f64` to the set `fs`.
pub fn xa_air_sroa_bx_param_f64s(ps: Val, fs: Val) -> Val {
    if ps.is_none() {
        fs
    } else if (pairp(tail(head(ps))) &&
        pairp(tail(tail(head(ps)))) &&
        al_truthy(&(xa_air_opt_h_facts_satisfy_p(nth(2, head(ps)), "f64")))) {
        xa_air_sroa_bx_param_f64s(tail(ps), map_put(fs, nth(0, head(ps)), true))
    } else {
        xa_air_sroa_bx_param_f64s(tail(ps), fs)
    }
}

/// Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
/// boxed function argument is reloaded) to the raw-available set `ra`.
pub fn xa_air_sroa_bx_param_names(ps: Val, ra: Val) -> Val {
    if ps.is_none() {
        ra
    } else {
        xa_air_sroa_bx_param_names(tail(ps), map_put(ra, nth(0, head(ps)), true))
    }
}

/// True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
/// `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
/// (the box producers H-to-L may elide).
pub fn xa_air_sroa_bx_raw_def_p(opstr: Val, args: Val, f64_p: Val) -> Val {
    if (opstr == "h.const") {
        true
    } else {
        if (opstr == "h.f64.box") {
            true
        } else {
            if al_truthy(&(f64_p)) {
                if (opstr == "call.rt") {
                    if pairp(args) {
                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                            {
                                let rtn = xa_air_v_op_arg1(head(args)).to_string();
                                al_or(string_eq_at(rtn, 0, "rt_b_f64"), || string_eq_at(rtn, 0, "rt_b_f32_vec"))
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

/// Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
/// sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
/// the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
pub fn xa_air_sroa_bx_scan_insts(insts: Val, i: Val, n: Val, dk: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        let opstr = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let a0 = (if pairp(args) { xa_air_sroa_vname(head(args)) } else { None });
        let a1 = (if (pairp(args) && pairp(tail(args))) { xa_air_sroa_vname(nth(1, args)) } else { None });
        let one = ((!a0.is_none()) && tail(args).is_none());
        let rg = al_or(nth(4, st), || xa_air_sroa_bx_region_op_p(opstr));
        let f64_p = (if (!d0.is_none()) { xa_air_sroa_bx_def_f64_p(ins, opstr, args, dk) } else { None });
        xa_air_sroa_bx_scan_insts(insts, al_wrap((i + 1)), n, dk, if d0.is_none() {
            vec![nth(0, st), nth(1, st), nth(2, st), nth(3, st), rg, nth(5, st)]
        } else {
            vec![
                if (al_truthy(&(one)) && (opstr == "h.f64.box")) {
                    map_put(nth(0, st), d0, a0)
                } else {
                    nth(0, st)
                },
                if (al_truthy(&(one)) && (opstr == "h.f64.unbox")) {
                    map_put(nth(1, st), d0, a0)
                } else {
                    nth(1, st)
                },
                (if ((opstr == "h.refine") && (!a0.is_none())) { map_put(nth(2, st), d0, a0) } else { (if ((opstr == "h.check") && (!a1.is_none())) { map_put(nth(2, st), d0, a1) } else { nth(2, st) }) }),
                (if al_truthy(&(f64_p)) { map_put(nth(3, st), d0, true) } else { nth(3, st) }),
                rg,
                if al_truthy(&(xa_air_sroa_bx_raw_def_p(opstr, args, f64_p))) {
                    map_put(nth(5, st), d0, true)
                } else {
                    nth(5, st)
                }
            ]
        })
    }
}

/// Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
/// block name to its parameter list.
pub fn xa_air_sroa_bx_scan(blocks: Val, b: Val, nb: Val, dk: Val, st: Val, bps: Val) -> Val {
    if (b >= nb) {
        vec![nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), bps, nth(5, st)]
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let st1 = vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            xa_air_sroa_bx_param_f64s(ps, nth(3, st)),
            al_or(nth(4, st), || xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")),
            (if (b == 0) { nth(5, st) } else { xa_air_sroa_bx_param_names(ps, nth(5, st)) })
        ];
        xa_air_sroa_bx_scan(blocks, al_wrap((b + 1)), nb, dk, xa_air_sroa_bx_scan_insts(insts, 0, insts.len(), dk, st1), map_put(bps, xa_air_blk_name(blk), ps))
    }
}

/// Marks every variable of `ops` (block-reference arguments included) in the set `bad`.
pub fn xa_air_sroa_bx_bad_ops(ops: Val, bad: Val) -> Val {
    if ops.is_none() {
        bad
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            xa_air_sroa_bx_bad_ops(tail(ops), map_put(bad, nth(1, op), true))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_bx_bad_ops(xa_append_fast(nth(2, op), tail(ops)), bad)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_bx_bad_ops(cons(nth(2, op), tail(ops)), bad)
        } else {
            xa_air_sroa_bx_bad_ops(tail(ops), bad)
        }
    }
}

/// Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does).
pub fn xa_air_sroa_bx_dep(deps: Val, m: Val, n: Val) -> Val {
    map_put(deps, m, cons(n, deps.get(m)))
}

/// True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
/// parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
pub fn xa_air_sroa_bx_pinned_p(facts: Val) -> Val {
    al_or(xa_air_v_has_fact_p(facts, "unique"), || xa_air_v_has_fact_p(facts, "young"))
}

/// Marks the parameters of `ps` with pinned facts in the set `bad`.
pub fn xa_air_sroa_bx_pinned_params(ps: Val, bad: Val) -> Val {
    if ps.is_none() {
        bad
    } else if (pairp(tail(head(ps))) &&
        pairp(tail(tail(head(ps)))) &&
        al_truthy(&(xa_air_sroa_bx_pinned_p(nth(2, head(ps)))))) {
        xa_air_sroa_bx_pinned_params(tail(ps), map_put(bad, nth(0, head(ps)), true))
    } else {
        xa_air_sroa_bx_pinned_params(tail(ps), bad)
    }
}

/// Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
/// identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
/// results).
pub fn xa_air_sroa_bx_use_insts(insts: Val, i: Val, n: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let cls = xa_air_sroa_bx_use_class(opstr, args);
        let d0 = xa_air_sroa_dst1(ins);
        let w = (if (!(al_eq(cls, sym("alias")))) { None } else { (if (opstr == "h.refine") { xa_air_sroa_vname(head(args)) } else { xa_air_sroa_vname(nth(1, args)) }) });
        let st1 = (if (al_eq(cls, sym("value")) || al_eq(cls, sym("load"))) { st } else { (if al_eq(cls, sym("lane")) { cons(xa_air_sroa_bx_bad_ops(vec![nth(1, args), nth(2, args)], head(st)), tail(st)) } else { (if (al_eq(cls, sym("alias")) && (!d0.is_none()) && (!w.is_none())) { cons(head(st), xa_air_sroa_bx_dep(tail(st), d0, w)) } else { cons(xa_air_sroa_bx_bad_ops(args, head(st)), tail(st)) }) }) });
        xa_air_sroa_bx_use_insts(insts, al_wrap((i + 1)), n, if ((!d0.is_none()) && al_truthy(&(xa_air_sroa_bx_pinned_p(xa_air_inst_facts(ins))))) {
            cons(map_put(head(st1), d0, true), tail(st1))
        } else {
            st1
        })
    }
}

/// One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
/// without a parameter is marked in `bad`.
pub fn xa_air_sroa_bx_use_edge(args: Val, ps: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else {
        let an = xa_air_sroa_vname(head(args));
        let rest = (if pairp(ps) { tail(ps) } else { None });
        if an.is_none() {
            xa_air_sroa_bx_use_edge(tail(args), rest, st)
        } else if (!pairp(ps)) {
            xa_air_sroa_bx_use_edge(tail(args), None, cons(map_put(head(st), an, true), tail(st)))
        } else {
            xa_air_sroa_bx_use_edge(tail(args), rest, cons(head(st), xa_air_sroa_bx_dep(tail(st), nth(0, head(ps)), an)))
        }
    }
}

/// Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
/// operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
pub fn xa_air_sroa_bx_use_term(ops: Val, bps: Val, st: Val) -> Val {
    if ops.is_none() {
        st
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            xa_air_sroa_bx_use_term(tail(ops), bps, cons(map_put(head(st), nth(1, op), true), tail(st)))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_bx_use_term(tail(ops), bps, xa_air_sroa_bx_use_edge(nth(2, op), bps.get(nth(1, op)), st))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_bx_use_term(cons(nth(2, op), tail(ops)), bps, st)
        } else {
            xa_air_sroa_bx_use_term(tail(ops), bps, st)
        }
    }
}

/// Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`.
pub fn xa_air_sroa_bx_uses(blocks: Val, b: Val, nb: Val, bps: Val, st: Val) -> Val {
    if (b >= nb) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let st0 = cons(xa_air_sroa_bx_pinned_params(xa_air_blk_params(blk), head(st)), tail(st));
        let st1 = xa_air_sroa_bx_use_insts(insts, 0, insts.len(), st0);
        let term = xa_air_blk_term(blk);
        xa_air_sroa_bx_uses(blocks, al_wrap((b + 1)), nb, bps, (if term.is_none() { st1 } else { xa_air_sroa_bx_use_term(xa_air_term_args(term), bps, st1) }))
    }
}

/// Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
/// are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
pub fn xa_air_sroa_bx_close(work: Val, ns: Val, bad: Val, deps: Val) -> Val {
    if pairp(ns) {
        if bad.contains_key(head(ns)) {
            xa_air_sroa_bx_close(work, tail(ns), bad, deps)
        } else {
            xa_air_sroa_bx_close(cons(head(ns), work), tail(ns), map_put(bad, head(ns), true), deps)
        }
    } else if work.is_none() {
        bad
    } else {
        xa_air_sroa_bx_close(tail(work), deps.get(head(work)), bad, deps)
    }
}

/// The names among `ks` that `bad` holds (the seeds of the closure).
pub fn xa_air_sroa_bx_seeds(ks: Val, bad: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if bad.contains_key(head(ks)) {
        xa_air_sroa_bx_seeds(tail(ks), bad, cons(head(ks), acc))
    } else {
        xa_air_sroa_bx_seeds(tail(ks), bad, acc)
    }
}

/// Source of `w` through `h.check` / `h.refine` aliases (bounded walk).
pub fn xa_air_sroa_bx_root(w: Val, al: Val, fuel: i64) -> Val {
    let s = al.get(w);
    if (s.is_none() || (fuel <= 0)) {
        w
    } else {
        xa_air_sroa_bx_root(s, al, al_wrap((fuel - 1)))
    }
}

/// True when `w` (or the source it aliases) is a proven `f64`.
pub fn xa_air_sroa_bx_proven_p(w: Val, ctx: Val) -> Val {
    (
        (!w.is_none()) &&
        (
            (nth(3, ctx)).contains_key(w) ||
            (nth(3, ctx)).contains_key(xa_air_sroa_bx_root(w, nth(2, ctx), 16))
        )
    )
}

/// True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload.
pub fn xa_air_sroa_bx_raw_p(w: Val, ctx: Val) -> Val {
    ((!w.is_none()) && (nth(6, ctx)).contains_key(xa_air_sroa_bx_root(w, nth(2, ctx), 16)))
}

/// Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
/// not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
/// instead, or nil when `b` is no box. `hit` says a box was already passed.
pub fn xa_air_sroa_bx_chase(b: Val, ctx: Val, hit: Val, fuel: i64) -> Val {
    let x = (nth(0, ctx)).get(xa_air_sroa_bx_root(b, nth(2, ctx), 16));
    if x.is_none() {
        if al_truthy(&(hit)) {
            cons(sym("op"), b)
        } else {
            None
        }
    } else if ((fuel <= 0) || (!((nth(1, ctx)).contains_key(x)))) {
        cons(sym("raw"), x)
    } else {
        xa_air_sroa_bx_chase((nth(1, ctx)).get(x), ctx, true, al_wrap((fuel - 1)))
    }
}

/// Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
/// ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
/// `(subst . uop)`.
pub fn xa_air_sroa_bx_plan_ub(us: Val, ctx: Val, subst: Val, uop: Val) -> Val {
    if us.is_none() {
        cons(subst, uop)
    } else {
        let f = xa_air_sroa_bx_chase((nth(1, ctx)).get(head(us)), ctx, None, 16);
        xa_air_sroa_bx_plan_ub(tail(us), ctx, if (pairp(f) && al_eq(head(f), sym("raw"))) {
            map_put(subst, head(us), vec![sym("var"), tail(f)])
        } else {
            subst
        }, if (pairp(f) && al_eq(head(f), sym("op")) && al_truthy(&(xa_air_sroa_bx_raw_p(tail(f), ctx)))) {
            map_put(uop, head(us), tail(f))
        } else {
            uop
        })
    }
}

/// Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value.
pub fn xa_air_sroa_bx_plan_bx(bs: Val, ctx: Val, bad: Val, subst: Val) -> Val {
    if bs.is_none() {
        subst
    } else {
        let w = (nth(1, ctx)).get((nth(0, ctx)).get(head(bs)));
        xa_air_sroa_bx_plan_bx(tail(bs), ctx, bad, if ((!w.is_none()) &&
                (!bad.contains_key(head(bs))) &&
                al_truthy(&(xa_air_sroa_bx_proven_p(w, ctx))) &&
                al_truthy(&(xa_air_sroa_bx_raw_p(w, ctx)))) {
            map_put(subst, head(bs), vec![sym("var"), w])
        } else {
            subst
        })
    }
}

/// Maps every name of `path` to the operand `op` in `out`.
pub fn xa_air_sroa_bx_flat_put(path: Val, op: Val, out: Val) -> Val {
    if path.is_none() {
        out
    } else {
        xa_air_sroa_bx_flat_put(tail(path), op, map_put(out, head(path), op))
    }
}

/// Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
/// substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
pub fn xa_air_sroa_bx_flat_one(k: Val, subst: Val, out: Val, path: Val, fuel: i64) -> Val {
    let op = subst.get(k);
    let nm = xa_air_sroa_vname(op);
    if out.contains_key(k) {
        xa_air_sroa_bx_flat_put(path, out.get(k), out)
    } else if (nm.is_none() || (!subst.contains_key(nm)) || (fuel <= 0)) {
        xa_air_sroa_bx_flat_put(cons(k, path), op, out)
    } else {
        xa_air_sroa_bx_flat_one(nm, subst, out, cons(k, path), al_wrap((fuel - 1)))
    }
}

/// `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
/// reads one step however long a chain of re-boxes is. Linear in the substituted names.
pub fn xa_air_sroa_bx_flatten(ks: Val, subst: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        xa_air_sroa_bx_flatten(tail(ks), subst, xa_air_sroa_bx_flat_one(head(ks), subst, out, None, subst.len()))
    }
}

/// Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`.
pub fn xa_air_sroa_bx_loads_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let bn = if al_eq(xa_air_sroa_bx_use_class(xa_air_inst_op(ins).to_string(), args), sym("load")) {
            xa_air_sroa_vname(nth(1, args))
        } else {
            None
        };
        xa_air_sroa_bx_loads_insts(insts, al_wrap((i + 1)), n, (if bn.is_none() { acc } else { cons(bn, acc) }))
    }
}

/// Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`.
pub fn xa_air_sroa_bx_loads(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_bx_loads(blocks, al_wrap((b + 1)), nb, xa_air_sroa_bx_loads_insts(insts, 0, insts.len(), acc))
    }
}

/// True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
/// matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
pub fn xa_air_sroa_bx_win_ok_p(kf: Val, tf: Val) -> Val {
    if kf.is_none() {
        true
    } else {
        let ki = xa_air_kind_info(tail(kf));
        if ki.is_none() {
            true
        } else {
            let tg = (if tf.is_none() { None } else { tail(tf) });
            (
                ((!numberp(tg)) || (tg == nth(1, ki))) &&
                ((nth(2, ki) <= 3) && ((!((nth(4, ki)).is_none())) || (11 <= al_wrap((nth(3, ki) + 8)))))
            )
        }
    }
}

/// Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
/// `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
/// crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
pub fn xa_air_sroa_bx_walk(cur: Val, vt: Val, blocks: Val, subst: Val, kf: Val, tf: Val, crossed: Val, vis: Val, steps: Val) -> Val {
    if (cur.is_none() || (steps >= 64) || al_truthy(&(xa_sb_has_p(cur, vis)))) {
        vec![kf, tf, crossed]
    } else {
        let vf = xa_air_v_val_facts(cur, vt);
        let kf1 = (if kf.is_none() { xa_air_v_get_fact(vf, "kind") } else { kf });
        let tf1 = (if tf.is_none() { xa_air_v_get_fact(vf, "tag") } else { tf });
        if ((!kf1.is_none()) && (!tf1.is_none())) {
            vec![kf1, tf1, crossed]
        } else {
            let ri = xa_air_v_refine_info(cur, vt, blocks);
            if ri.is_none() {
                let ve = (if kf1.is_none() { xa_air_v_val_entry(cur, vt) } else { None });
                vec![
                    if ((!ve.is_none()) && ((nth(5, ve)).to_string() == "h.f64.box")) {
                        cons(true, "f64")
                    } else {
                        kf1
                    },
                    tf1,
                    crossed
                ]
            } else {
                let rf = tail(ri);
                let rfs = (if rf.is_none() { None } else { vec![rf] });
                let kf2 = (if (kf1.is_none() && (!rfs.is_none())) { xa_air_v_get_fact(rfs, "kind") } else { kf1 });
                let tf2 = (if (tf1.is_none() && (!rfs.is_none())) { xa_air_v_get_fact(rfs, "tag") } else { tf1 });
                if ((!kf2.is_none()) && (!tf2.is_none())) {
                    vec![kf2, tf2, crossed]
                } else {
                    let p = head(ri);
                    let hit = ((!p.is_none()) && subst.contains_key(p));
                    let nxt = (if al_truthy(&(hit)) { xa_air_sroa_vname(subst.get(p)) } else { p });
                    let cr1 = (if al_truthy(&(hit)) { cons(p, crossed) } else { crossed });
                    xa_air_sroa_bx_walk(nxt, vt, blocks, subst, kf2, tf2, cr1, xa_sb_put(cur, true, vis), al_wrap((steps + 1)))
                }
            }
        }
    }
}

/// Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
/// load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
pub fn xa_air_sroa_bx_check_loads(lds: Val, vt: Val, blocks: Val, subst: Val, subst0: Val, chg: Val) -> Val {
    if lds.is_none() {
        cons(subst0, chg)
    } else {
        let bn = head(lds);
        let hit = subst.contains_key(bn);
        let cur = (if al_truthy(&(hit)) { xa_air_sroa_vname(subst.get(bn)) } else { bn });
        let cr0 = (if al_truthy(&(hit)) { vec![bn] } else { None });
        let res = xa_air_sroa_bx_walk(cur, vt, blocks, subst, None, None, cr0, HashMap::new(), 0);
        let cr = nth(2, res);
        if (pairp(cr) && (!(al_truthy(&(xa_air_sroa_bx_win_ok_p(nth(0, res), nth(1, res))))))) {
            xa_air_sroa_bx_check_loads(tail(lds), vt, blocks, subst, map_del(subst0, head(cr)), true)
        } else {
            xa_air_sroa_bx_check_loads(tail(lds), vt, blocks, subst, subst0, chg)
        }
    }
}

/// Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
/// `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
pub fn xa_air_sroa_bx_prune_loop(lds: Val, vt: Val, blocks: Val, subst0: Val) -> Val {
    let subst = xa_air_sroa_bx_flatten(map_keys(subst0), subst0, HashMap::new());
    let chk = xa_air_sroa_bx_check_loads(lds, vt, blocks, subst, subst0, None);
    if al_truthy(&(tail(chk))) {
        xa_air_sroa_bx_prune_loop(lds, vt, blocks, head(chk))
    } else {
        subst
    }
}

/// Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
/// through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
pub fn xa_air_sroa_bx_prune_loads(blocks: Val, nb: Val, vt: Val, subst0: Val) -> Val {
    if ((subst0.len() == 0) || (!mapp(vt))) {
        xa_air_sroa_bx_flatten(map_keys(subst0), subst0, HashMap::new())
    } else {
        let lds = xa_air_sroa_bx_loads(blocks, 0, nb, None);
        if lds.is_none() {
            xa_air_sroa_bx_flatten(map_keys(subst0), subst0, HashMap::new())
        } else {
            xa_air_sroa_bx_prune_loop(lds, vt, blocks, subst0)
        }
    }
}

/// Remaining use count of `nm` in `cnt` (0 when absent).
pub fn xa_air_sroa_bx_nuse(nm: Val, cnt: Val) -> Val {
    let c = cnt.get(nm);
    if c.is_none() {
        0
    } else {
        c
    }
}

/// Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included).
pub fn xa_air_sroa_bx_count_ops(ops: Val, subst: Val, cnt: Val) -> Val {
    if ops.is_none() {
        cnt
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            let nm = xa_air_sroa_vname(xa_air_sroa_resolve(op, subst, 64));
            xa_air_sroa_bx_count_ops(tail(ops), subst, (if nm.is_none() { cnt } else { map_put(cnt, nm, al_wrap((xa_air_sroa_bx_nuse(nm, cnt) + 1))) }))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_bx_count_ops(xa_append_fast(nth(2, op), tail(ops)), subst, cnt)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_bx_count_ops(cons(nth(2, op), tail(ops)), subst, cnt)
        } else {
            xa_air_sroa_bx_count_ops(tail(ops), subst, cnt)
        }
    }
}

/// Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
/// reads its new operand.
pub fn xa_air_sroa_bx_inst_args(ins: Val, d0: Val, ctx: Val) -> Val {
    let w = (if d0.is_none() { None } else { (nth(5, ctx)).get(d0) });
    if w.is_none() {
        xa_air_inst_args(ins)
    } else {
        vec![vec![sym("var"), w]]
    }
}

/// Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results).
pub fn xa_air_sroa_bx_count_insts(insts: Val, i: Val, n: Val, ctx: Val, subst: Val, dd: Val, cnt: Val) -> Val {
    if (i >= n) {
        cnt
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        xa_air_sroa_bx_count_insts(insts, al_wrap((i + 1)), n, ctx, subst, dd, if ((!d0.is_none()) && dd.contains_key(d0)) {
            cnt
        } else {
            xa_air_sroa_bx_count_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), subst, cnt)
        })
    }
}

/// Use counts after substitution over all blocks, terminators included.
pub fn xa_air_sroa_bx_count(blocks: Val, b: Val, nb: Val, ctx: Val, subst: Val, dd: Val, cnt: Val) -> Val {
    if (b >= nb) {
        cnt
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let c1 = xa_air_sroa_bx_count_insts(insts, 0, insts.len(), ctx, subst, dd, cnt);
        let term = xa_air_blk_term(blk);
        xa_air_sroa_bx_count(blocks, al_wrap((b + 1)), nb, ctx, subst, dd, (if term.is_none() { c1 } else { xa_air_sroa_bx_count_ops(xa_air_term_args(term), subst, c1) }))
    }
}

/// Substituted operand name of a box or unbox `nm` after the rewrite.
pub fn xa_air_sroa_bx_src(nm: Val, ctx: Val, subst: Val) -> Val {
    let s = (if (nth(0, ctx)).contains_key(nm) { (nth(0, ctx)).get(nm) } else { (if (nth(5, ctx)).contains_key(nm) { (nth(5, ctx)).get(nm) } else { (nth(1, ctx)).get(nm) }) });
    if s.is_none() {
        None
    } else {
        xa_air_sroa_vname(xa_air_sroa_resolve(vec![sym("var"), s], subst, 64))
    }
}

/// True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted.
pub fn xa_air_sroa_bx_deletable_p(nm: Val, ctx: Val, subst: Val, dd: Val) -> Val {
    if (!nm.is_none()) {
        if (!dd.contains_key(nm)) {
            if (nth(0, ctx)).contains_key(nm) {
                true
            } else {
                if (nth(1, ctx)).contains_key(nm) {
                    xa_air_sroa_bx_proven_p(xa_air_sroa_bx_src(nm, ctx, subst), ctx)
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

/// The names among `ks` that are deletable and have no uses left in `cnt`.
pub fn xa_air_sroa_bx_dead_seeds(ks: Val, ctx: Val, subst: Val, dd: Val, cnt: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((xa_air_sroa_bx_nuse(head(ks), cnt) == 0) &&
        al_truthy(&(xa_air_sroa_bx_deletable_p(head(ks), ctx, subst, dd)))) {
        xa_air_sroa_bx_dead_seeds(tail(ks), ctx, subst, dd, cnt, cons(head(ks), acc))
    } else {
        xa_air_sroa_bx_dead_seeds(tail(ks), ctx, subst, dd, cnt, acc)
    }
}

/// Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
/// is left deletable and unused. Returns the deleted set.
pub fn xa_air_sroa_bx_dead(work: Val, ctx: Val, subst: Val, dd: Val, cnt: Val) -> Val {
    if work.is_none() {
        dd
    } else if dd.contains_key(head(work)) {
        xa_air_sroa_bx_dead(tail(work), ctx, subst, dd, cnt)
    } else {
        let nm = head(work);
        let dd1 = map_put(dd, nm, true);
        let s = xa_air_sroa_bx_src(nm, ctx, subst);
        let c1 = (if s.is_none() { 0 } else { al_wrap((xa_air_sroa_bx_nuse(s, cnt) - 1)) });
        xa_air_sroa_bx_dead(if ((c1 == 0) && (!s.is_none()) && al_truthy(&(xa_air_sroa_bx_deletable_p(s, ctx, subst, dd1)))) {
            cons(s, tail(work))
        } else {
            tail(work)
        }, ctx, subst, dd1, (if s.is_none() { cnt } else { map_put(cnt, s, (if (c1 < 0) { 0 } else { c1 })) }))
    }
}

/// The deleted set: every substituted name, then the boxes and unboxes left without uses.
pub fn xa_air_sroa_bx_dels(blocks: Val, nb: Val, ctx: Val, subst: Val) -> Val {
    let del0 = xa_air_sroa_bx_flat_put(map_keys(subst), true, HashMap::new());
    let cnt = xa_air_sroa_bx_count(blocks, 0, nb, ctx, subst, del0, HashMap::new());
    let ks = xa_append_fast(map_keys(nth(0, ctx)), map_keys(nth(1, ctx)));
    xa_air_sroa_bx_dead(xa_air_sroa_bx_dead_seeds(ks, ctx, subst, del0, cnt, None), ctx, subst, del0, cnt)
}

/// Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
/// (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
pub fn xa_air_sroa_bx_rw_insts(insts: Val, i: Val, n: Val, ctx: Val, tb: Val, dd: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        let re = ((!d0.is_none()) && (nth(5, ctx)).contains_key(d0));
        xa_air_sroa_bx_rw_insts(insts, al_wrap((i + 1)), n, ctx, tb, dd, if ((!d0.is_none()) && dd.contains_key(d0)) {
            acc
        } else {
            cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_sroa_subst_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), tb, None),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    if al_truthy(&(re)) {
                        xa_air_opt_attrs_del(xa_air_inst_attrs(ins), "k0")
                    } else {
                        xa_air_inst_attrs(ins)
                    }
                ),
                acc
            )
        })
    }
}

/// Rewrites every block under the plan `tb`.
pub fn xa_air_sroa_bx_rw_blocks(blocks: Val, b: Val, nb: Val, ctx: Val, tb: Val, dd: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let nterm = if term.is_none() {
            term
        } else {
            xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_sroa_subst_ops(xa_air_term_args(term), tb, None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        };
        xa_air_sroa_bx_rw_blocks(blocks, al_wrap((b + 1)), nb, ctx, tb, dd, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sroa_bx_rw_insts(insts, 0, insts.len(), ctx, tb, dd, None),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
/// `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
/// proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
/// through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
pub fn xa_air_sroa_bx_apply(fn_: Val, blocks: Val, nb: Val, sc: Val) -> Val {
    let us = xa_air_sroa_bx_uses(blocks, 0, nb, nth(5, sc), cons(HashMap::new(), HashMap::new()));
    let bad = xa_air_sroa_bx_close(xa_air_sroa_bx_seeds(map_keys(tail(us)), head(us), None), None, head(us), tail(us));
    let fs = xa_air_opt_edge_fed_params(blocks, nb, nth(5, sc), nth(3, sc));
    let ctx0 = vec![nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), HashMap::new(), nth(6, sc)];
    let pu = xa_air_sroa_bx_plan_ub(map_keys(nth(1, sc)), ctx0, HashMap::new(), HashMap::new());
    let ctx = vec![nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), tail(pu), nth(6, sc)];
    let subst0 = xa_air_sroa_bx_plan_bx(map_keys(nth(0, sc)), ctx, bad, head(pu));
    let subst = xa_air_sroa_bx_prune_loads(blocks, nb, xa_air_fn_valtbl(fn_), subst0);
    let dd = xa_air_sroa_bx_dels(blocks, nb, ctx, subst);
    if ((dd.len() == 0) && (tail(pu).len() == 0)) {
        fn_
    } else {
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_sroa_bx_rw_blocks(blocks, 0, nb, ctx, vec![HashMap::new(), subst, HashMap::new(), HashMap::new(), HashMap::new(), None], dd, None)
        )
    }
}

/// True when an instruction of `insts` from `i` is an `h.f64.box`.
pub fn xa_air_sroa_bx_has_box_insts(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "h.f64.box") {
        true
    } else {
        xa_air_sroa_bx_has_box_insts(insts, al_wrap((i + 1)), n)
    }
}

/// True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan).
pub fn xa_air_sroa_bx_has_box_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_bx_has_box_insts(insts, 0, insts.len())
    })) {
        true
    } else {
        xa_air_sroa_bx_has_box_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
/// the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
/// or nil.
pub fn xa_air_sroa_bx_raw_box_op(insts: Val, i: i64, n: i64, uses: Val) -> Val {
    if (al_wrap((i + 2)) >= n) {
        None
    } else {
        let a = al_vec_ref(insts, i);
        let s = al_vec_ref(insts, al_wrap((i + 1)));
        let t2 = al_vec_ref(insts, al_wrap((i + 2)));
        let aa = xa_air_inst_args(a);
        let sa = xa_air_inst_args(s);
        let ta = xa_air_inst_args(t2);
        let p = xa_air_sroa_dst1(a);
        if ((!p.is_none()) &&
            (xa_air_inst_op(a).to_string() == "l.alloc") &&
            (xa_air_sroa_imm_int(nth(0, aa)) == 16) &&
            (xa_air_sroa_imm_int(nth(1, aa)) == 4312) &&
            (xa_air_ipa_get_cnt(uses, p) == 2) &&
            (xa_air_inst_op(s).to_string() == "l.store") &&
            (xa_list_len(sa) == 4) &&
            (xa_air_sroa_imm_type(nth(0, sa)) == "f64") &&
            (xa_air_sroa_vname(nth(1, sa)) == p) &&
            (xa_air_sroa_imm_int(nth(2, sa)) == 8) &&
            (xa_air_inst_op(t2).to_string() == "l.tag") &&
            (!xa_air_sroa_dst1(t2).is_none()) &&
            (xa_list_len(ta) == 2) &&
            (xa_air_sroa_vname(nth(0, ta)) == p) &&
            (xa_air_sroa_imm_int(nth(1, ta)) == 5)) {
            nth(3, sa)
        } else {
            None
        }
    }
}

/// Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
/// `(insts-rev . changed)`.
pub fn xa_air_sroa_bx_canon_insts(insts: Val, i: i64, n: i64, uses: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(acc, chg)
    } else {
        let x = xa_air_sroa_bx_raw_box_op(insts, i, n, uses);
        if x.is_none() {
            xa_air_sroa_bx_canon_insts(insts, al_wrap((i + 1)), n, uses, cons(al_vec_ref(insts, i), acc), chg)
        } else {
            let t2 = al_vec_ref(insts, al_wrap((i + 2)));
            xa_air_sroa_bx_canon_insts(insts, al_wrap((i + 3)), n, uses, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(t2),
                    "h.f64.box",
                    vec![x],
                    vec![vec!["kind", "f64"]],
                    xa_air_inst_src(t2),
                    None
                ),
                acc
            ), true)
        }
    }
}

/// Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds.
pub fn xa_air_sroa_bx_canon_blks(blocks: Val, b: i64, nb: i64, uses: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_sroa_bx_canon_insts(insts, 0, insts.len(), uses, None, None);
        xa_air_sroa_bx_canon_blks(blocks, al_wrap((b + 1)), nb, uses, cons(
            if al_truthy(&(tail(r))) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(head(r))),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them.
pub fn xa_air_sroa_bx_canon(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let r = xa_air_sroa_bx_canon_blks(blocks, 0, nb, xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new()), None, None);
    if r.is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, r)
    }
}

/// f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
/// raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
/// arena region or a handler block, or nothing changes.
pub fn xa_air_sroa_bx_fn(fn0: Val, dk: Val) -> Val {
    let fn_ = xa_air_sroa_bx_canon(fn0);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (!(al_truthy(&(xa_air_sroa_bx_has_box_p(blocks, 0, nb))))) {
        fn0
    } else {
        let sc = xa_air_sroa_bx_scan(blocks, 0, nb, dk, vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, HashMap::new()], HashMap::new());
        if (((nth(0, sc)).len() == 0) || al_truthy(&(nth(4, sc)))) {
            fn0
        } else {
            xa_air_sroa_bx_apply(fn_, blocks, nb, sc)
        }
    }
}

/// Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
/// function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
pub fn xa_air_ipa_st_src_a() -> Val {
    let lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let nolo = "    (attrs (effects read write alloc move hp trap div))\n";
    concat("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n", lo, "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n", "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n", "    (block bd ()\n      (= (iv val) (l.fix.word i))\n", "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n", "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n", "    (block ex ()\n      (ret a)))\n", "  (func hof_bad_arity ((f val) (a val)) -> (val)\n", lo, "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n", "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n", "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n", "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n", "      (= (y val) (h.fx.add a m))\n      (ret y)))\n", "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n", "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val))\n      (ret a)))\n", "  (func call_hof_cap ((n i64) (k val)) -> (val)\n", lo, "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n", "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n", "  (func call_hof_fn ((n i64)) -> (val)\n", lo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_noattr ((n i64)) -> (val)\n", nolo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_arity ((a val)) -> (val)\n", lo, "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n", "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n")
}

/// Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
/// returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
pub fn xa_air_ipa_st_src_b() -> Val {
    let lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let nolo = "    (attrs (effects read write alloc move hp trap div))\n";
    concat("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n", "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n", "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n", "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func mk_pair_loop ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n", "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n", "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n", "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n", "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n", "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n", "  (func use_pt ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n", "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n", "  (func use_pair ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n", "      (= (x val) (h.car r))\n      (ret x)))\n", "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n", "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n", nolo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n", "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n")
}

/// Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
/// mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
/// fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
pub fn xa_air_ipa_selftest() -> Val {
    let pr = xa_air_parse_str(concat("(air-module st_ipa\n", concat(xa_air_ipa_st_src_a(), xa_air_ipa_st_src_b())));
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("ipa-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let f1 = xa_air_ipa_spec_hof(xa_air_mod_funcs(m0), HashMap::new());
        let f2 = xa_air_ipa_ret_sroa(f1, HashMap::new());
        let f3 = xa_air_sroa_st_map(f2, None);
        let m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f3, xa_air_mod_attrs(m0));
        let v0 = xa_air_verify_mod(m0);
        let v1 = xa_air_verify_mod(m);
        let h1 = xa_air_opt_licm_st_find_fn(m, "__ipa_hof_1");
        let l0 = xa_air_opt_licm_st_find_fn(m, "__ipa_lam_0");
        let r0 = xa_air_opt_licm_st_find_fn(m, "__ipa_ret_0");
        let ma = xa_air_ipa_clone_attrs(vec!["entry"], vec!["loop-opt", "no-loop-vec", "acr-preempt"], "orig_fn");
        let bm = xa_air_ipa_drop_bmask(vec![vec!["bmask", 3], vec!["pure", true]], None);
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v0).is_none()), "ipa-fixture-verify"),
                xa_air_opt_licm_st_check((!head(v1).is_none()), "ipa-out-verify"),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "call_hof_cap", "h.clo.new") == 0),
                    "ipa-hof-cap-clo-gone"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "call_hof_fn", "h.clo.new") == 0),
                    "ipa-hof-fn-clo-gone"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "__ipa_hof_1", "call.rt") == 0),
                    "ipa-hof-spec1-direct"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "__ipa_hof_2", "call.rt") == 0),
                    "ipa-hof-spec2-direct"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "call_hof_noattr", "h.clo.new") == 1),
                    "ipa-hof-noattr-kept"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "call_hof_arity", "h.clo.new") == 1),
                    "ipa-hof-wrong-arity-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "use_pt", "l.alloc") == 0) &&
                        (xa_air_sroa_st_n(m, "__ipa_ret_0", "l.alloc") == 0)
                    ),
                    "ipa-ret-pt-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "use_pair", "h.cons") == 0) &&
                        (xa_air_sroa_st_n(m, "__ipa_ret_1", "h.cons") == 0)
                    ),
                    "ipa-ret-pair-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "use_pt_esc", "l.alloc") == 0),
                    "ipa-ret-esc-not-rewritten"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "use_pt_noattr"), xa_air_opt_licm_st_find_fn(m0, "use_pt_noattr")),
                    "ipa-ret-noattr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_licm_st_find_fn(m, "__ipa_ret_2")).is_none(),
                    "ipa-ret-mixed-not-cloned"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (!h1.is_none()) &&
                        (
                            (xa_air_v_get_attr(xa_air_fn_attrs(h1), "ipa-owner") == cons(true, "hof_loop")) &&
                            (
                                (!l0.is_none()) &&
                                (
                                    (xa_air_v_get_attr(xa_air_fn_attrs(l0), "ipa-owner") == cons(true, "lam_cap")) &&
                                    (
                                        (!r0.is_none()) &&
                                        (xa_air_v_get_attr(xa_air_fn_attrs(r0), "ipa-owner") == cons(true, "mk_pt_loop"))
                                    )
                                )
                            )
                        )
                    ),
                    "ipa-owner-attrs"
                ),
                xa_air_opt_licm_st_check(
                    if al_truthy(&(xa_air_opt_licm_tag_p(ma, "loop-opt"))) {
                        if al_truthy(&(xa_air_opt_licm_tag_p(ma, "no-loop-vec"))) {
                            if al_truthy(&(xa_air_opt_licm_tag_p(ma, "acr-preempt"))) {
                                (
                                    (!(al_truthy(&(xa_air_opt_licm_tag_p(ma, "entry"))))) &&
                                    (xa_air_v_get_attr(ma, "ipa-owner") == cons(true, "orig_fn"))
                                )
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    "ipa-clone-mode-attrs"
                ),
                xa_air_opt_licm_st_check(
                    ((xa_air_v_get_attr(bm, "bmask")).is_none() && (!((xa_air_v_get_attr(bm, "pure")).is_none()))),
                    "ipa-drop-bmask"
                )
            ],
            xa_air_ipa_ret_selftest()
        )
    }
}

/// Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
/// `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
/// skip every other block, so walking only these finds the same first match without per-block name-clash scans.
pub fn xa_air_opt_l_sbpos_split_cands(rpo: Val, blocks: Val, preds: Val, in_m: Val, out_m: Val, blkidx: Val, info: Val, acc: Val) -> Val {
    if rpo.is_none() {
        reverse(acc)
    } else {
        let b = head(rpo);
        let st = in_m.get(b);
        let ps = preds.get(b);
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let ok = (
            (!(b == 0)) &&
            (
                (!st.is_none()) &&
                (
                    (!(al_truthy(&(nth(0, st))))) &&
                    (
                        (!(al_eq(ps, sym("handler")))) &&
                        (
                            pairp(ps) &&
                            (
                                pairp(tail(ps)) &&
                                (
                                    (xa_air_blk_insts(blk).len() <= 8) &&
                                    (
                                        (!term.is_none()) &&
                                        (
                                            (xa_air_term_op(term).to_string() == "br") &&
                                            (!((xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None)).is_none()))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        xa_air_opt_l_sbpos_split_cands(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, (if al_truthy(&(ok)) { cons(b, acc) } else { acc }))
    }
}

/// Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules).
pub fn xa_air_opt_par_any_loop_opt_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&(xa_air_ipa_loop_opt_p(head(fns)))) {
        true
    } else {
        xa_air_opt_par_any_loop_opt_p(tail(fns))
    }
}

/// Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`.
// local
fn xa_air_opt_par_merge_idx2(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(a)) <= head(head(b))) {
        xa_air_opt_par_merge_idx2(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_opt_par_merge_idx2(a, tail(b), cons(head(b), acc))
    }
}

/// Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge.
// local
fn xa_air_opt_par_pass_idx(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_air_opt_par_pass_idx(tail(tail(runs)), cons(xa_air_opt_par_merge_idx2(head(runs), head(tail(runs)), None), acc))
    }
}

/// Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k).
pub fn xa_air_opt_par_merge_runs_idx(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_opt_par_merge_runs_idx(xa_air_opt_par_pass_idx(runs, None))
    }
}

/// Split list into singleton runs for bottom-up `idx`-ascending merge sort.
// local
fn xa_air_opt_par_singletons(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_par_singletons(tail(xs), cons(vec![head(xs)], acc))
    }
}

/// Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`.
// local
fn xa_air_opt_par_isort_asc(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_air_opt_par_merge_runs_idx(xa_air_opt_par_singletons(xs, None))
    }
}

/// Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge.
// local
fn xa_air_opt_par_sort_buckets(buckets: Val, acc: Val) -> Val {
    if buckets.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_par_sort_buckets(tail(buckets), cons(xa_air_opt_par_isort_asc(head(buckets)), acc))
    }
}

/// Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
/// with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
pub fn xa_air_opt_par_lpt_buckets(witems: Val, nchunks: i64) -> Val {
    xa_air_opt_par_sort_buckets(xa_air_lpt_partition(witems, nchunks), None)
}

/// Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`.
// local
fn xa_air_opt_par_collect_res(res_vec: Val, i: i64, n: i64, chg: Val, runs: Val) -> Val {
    if (i >= n) {
        cons(chg, reverse(runs))
    } else {
        let r = al_vec_ref(res_vec, i);
        let ps = tail(r);
        xa_air_opt_par_collect_res(res_vec, al_wrap((i + 1)), n, (if al_truthy(&(chg)) { chg } else { head(r) }), (if ps.is_none() { runs } else { cons(ps, runs) }))
    }
}

/// Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`.
pub fn xa_air_opt_par_merge_res(res_vec: Val) -> Val {
    let c = xa_air_opt_par_collect_res(res_vec, 0, res_vec.len(), None, None);
    cons(head(c), xa_air_opt_par_merge_runs_idx(tail(c)))
}

/// Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order.
pub fn xa_air_opt_par_strip_idx(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_par_strip_idx(tail(pairs), cons(tail(head(pairs)), acc))
    }
}

/// Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`.
pub fn xa_air_opt_par_tag_all(fns: Val, idx: i64, acc: Val, tw: i64) -> Val {
    if fns.is_none() {
        vec![reverse(acc), idx, tw]
    } else {
        let fn_ = head(fns);
        let w = xa_air_hfn_weight(fn_);
        xa_air_opt_par_tag_all(tail(fns), al_wrap((idx + 1)), cons(cons(w, cons(idx, fn_)), acc), al_wrap((tw + w)))
    }
}

/// Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`.
pub fn xa_air_opt_par_mk_tasks(buckets: Val, sh: Val, acc: Val) -> Val {
    if buckets.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_par_mk_tasks(tail(buckets), sh, cons(cons(head(buckets), sh), acc))
    }
}

/// Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs.
// local
fn xa_air_opt_par_h_loop(items: Val, dk: Val, literals: Val, acc: Val, chg: Val) -> Val {
    if items.is_none() {
        cons(chg, reverse(acc))
    } else {
        let it = head(items);
        let fn_ = tail(it);
        let nfn = xa_air_opt_h_fn_dk_lit(fn_, dk, literals);
        xa_air_opt_par_h_loop(tail(items), dk, literals, cons(cons(head(it), nfn), acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// `pmap-vec` worker for per-function AIR-H optimization.
pub fn xa_air_opt_par_h_worker(task: Val) -> Val {
    let sh = tail(task);
    xa_air_opt_par_h_loop(head(task), head(sh), tail(sh), None, None)
}

/// Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`).
pub fn xa_air_opt_par_h_fns_opts(fns: Val, literals: Val, dk: Val, min_n: i64, min_w: i64) -> Val {
    if fns.is_none() {
        None
    } else {
        let tg = xa_air_opt_par_tag_all(fns, 0, None, 0);
        let n = nth(1, tg);
        let tw = nth(2, tg);
        if ((n < min_n) || (tw < min_w)) {
            xa_air_opt_h_fns_loop(fns, literals, dk, None)
        } else {
            let buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None));
            let tasks = xa_air_opt_par_mk_tasks(buckets, cons(dk, literals), None);
            let m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_par_h_worker, tasks));
            if al_truthy(&(head(m))) {
                xa_air_opt_par_strip_idx(tail(m), None)
            } else {
                fns
            }
        }
    }
}

/// Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight).
pub fn xa_air_opt_par_h_fns(fns: Val, literals: Val, dk: Val) -> Val {
    xa_air_opt_par_h_fns_opts(fns, literals, dk, 24, 200)
}

/// Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs.
// local
fn xa_air_opt_par_l_loop(items: Val, acc: Val, chg: Val) -> Val {
    if items.is_none() {
        cons(chg, reverse(acc))
    } else {
        let it = head(items);
        let fn_ = tail(it);
        let nfn = xa_air_opt_l_fn(fn_);
        xa_air_opt_par_l_loop(tail(items), cons(cons(head(it), nfn), acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload).
pub fn xa_air_opt_par_l_worker(bucket: Val) -> Val {
    xa_air_opt_par_l_loop(bucket, None, None)
}

/// Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`).
pub fn xa_air_opt_par_l_fns_opts(fns: Val, min_n: i64, min_w: i64) -> Val {
    if fns.is_none() {
        None
    } else {
        let tg = xa_air_opt_par_tag_all(fns, 0, None, 0);
        let n = nth(1, tg);
        let tw = nth(2, tg);
        if ((n < min_n) || (tw < min_w)) {
            xa_air_opt_l_fns_loop(fns, None)
        } else {
            let buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None));
            let m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_par_l_worker, xa_air_list_to_vec(buckets)));
            if al_truthy(&(head(m))) {
                xa_air_opt_par_strip_idx(tail(m), None)
            } else {
                fns
            }
        }
    }
}

/// Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight).
pub fn xa_air_opt_par_l_fns(fns: Val) -> Val {
    xa_air_opt_par_l_fns_opts(fns, 24, 200)
}

/// Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`).
// local
fn xa_air_opt_par_has_tc_site_p(blocks: Val, b: i64, nb: i64, cand_map: Val, self_: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        let cn = if ((!term.is_none()) &&
                al_truthy(&({
                    let op = xa_air_term_op(term).to_string();
                    ((op == "tailcall") || (op == "tailcall.u"))
                }))) {
            xa_air_v_callee_name(xa_air_term_args(term))
        } else {
            None
        };
        if (stringp(cn) && (!(cn == self_)) && cand_map.contains_key(cn)) {
            true
        } else {
            xa_air_opt_par_has_tc_site_p(blocks, al_wrap((b + 1)), nb, cand_map, self_)
        }
    }
}

/// Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses).
// local
fn xa_air_opt_par_tcd_fast_loop(fns: Val, orig: Val, cand_map: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nfn = if al_truthy(&(xa_air_opt_par_has_tc_site_p(blks, 0, blks.len(), cand_map, xa_air_fn_name(fn_)))) {
            xa_air_opt_h_tc_devirt_fn(fn_, cand_map)
        } else {
            fn_
        };
        xa_air_opt_par_tcd_fast_loop(tail(fns), orig, cand_map, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// Fast sparse tailcall-devirt driver preserving list identity when unchanged.
pub fn xa_air_opt_par_tc_devirt_fns(fns: Val, orig: Val, cand_map: Val) -> Val {
    xa_air_opt_par_tcd_fast_loop(fns, orig, cand_map, None, None)
}

/// Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site.
// local
fn xa_air_opt_par_has_kclo_insts_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "call.clo") ||
            ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_b_funcall"))) {
            true
        } else {
            xa_air_opt_par_has_kclo_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site.
// local
fn xa_air_opt_par_has_kclo_blks_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term) });
        if ((top == "tailcall.clo") ||
            (((top == "tailcall") || (top == "tailcall.u")) &&
                (xa_air_term_attrs(term) == vec![vec!["ret-guard", "any"]])) ||
            al_truthy(&(xa_air_opt_par_has_kclo_insts_p(insts, 0, insts.len())))) {
            true
        } else {
            xa_air_opt_par_has_kclo_blks_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site.
// local
fn xa_air_opt_par_kclo_fast_loop(funcs: Val, orig: Val, targets: Val, acc: Val, chg: Val) -> Val {
    if funcs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(funcs);
        let blks = xa_air_fn_blocks(fn_);
        let nfn = if al_truthy(&(xa_air_opt_par_has_kclo_blks_p(blks, 0, blks.len()))) {
            xa_air_opt_h_known_clo_fn(fn_, targets)
        } else {
            fn_
        };
        xa_air_opt_par_kclo_fast_loop(tail(funcs), orig, targets, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// Fast sparse known-closure driver preserving list identity when unchanged.
pub fn xa_air_opt_par_known_clo_fns(funcs: Val, targets: Val) -> Val {
    xa_air_opt_par_kclo_fast_loop(funcs, funcs, targets, None, None)
}

/// Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction.
// local
fn xa_air_opt_par_any_sroa_clo_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&({
        let fn_ = head(fns);
        if al_truthy(&(xa_air_ipa_loop_opt_p(fn_))) {
            xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len())
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_opt_par_any_sroa_clo_p(tail(fns))
    }
}

/// Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure.
pub fn xa_air_opt_par_sroa_clo_fns(fns: Val, dk: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_par_any_sroa_clo_p(fns)))) {
        fns
    } else {
        xa_air_sroa_clo_fns_loop(
            fns,
            fns,
            xa_air_sroa_fn_map(fns, HashMap::new()),
            (if dk.is_none() { HashMap::new() } else { dk }),
            None,
            None
        )
    }
}

/// Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes.
pub fn xa_air_opt_par_det_check_str(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        concat("ERR:parse:", tail(pr).to_string())
    } else {
        let hmod = tail(pr);
        let mname = xa_air_mod_name(hmod);
        let mdata = xa_air_mod_data(hmod);
        let mattrs = xa_air_mod_attrs(hmod);
        let dk = xa_air_h2l_build_data_kinds(mdata, HashMap::new());
        let kinds = xa_air_opt_h_inline_build_data_kinds(mdata, HashMap::new());
        let lits = kinds.get(sym("literal-vecs"));
        let hfns = xa_air_mod_funcs(hmod);
        let hs_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_h_fns_loop(hfns, lits, dk, None), mattrs));
        let hp = xa_air_opt_par_h_fns_opts(hfns, lits, dk, 2, 1);
        let hp_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, hp, mattrs));
        let hls_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_hl_fns_opts(hfns, dk, mdata, 999999, 999999), mattrs));
        let hlp_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_hl_fns_opts(hfns, dk, mdata, 2, 1), mattrs));
        let hlr = xa_air_h2l_mod(xa_air_mk_mod(mname, mdata, hp, mattrs));
        if (!(hs_s == hp_s)) {
            "ERR:airh-mismatch"
        } else if (!(hls_s == hlp_s)) {
            "ERR:hl-mismatch"
        } else if al_truthy(&(xa_air_err_p(hlr))) {
            concat("ERR:h2l:", tail(hlr).to_string())
        } else {
            let lmod = tail(hlr);
            let lfns = xa_air_mod_funcs(lmod);
            let ls_s = xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(lmod),
                    xa_air_mod_data(lmod),
                    xa_air_opt_l_fns_loop(lfns, None),
                    xa_air_mod_attrs(lmod)
                )
            );
            let lp_s = xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(lmod),
                    xa_air_mod_data(lmod),
                    xa_air_opt_par_l_fns_opts(lfns, 2, 1),
                    xa_air_mod_attrs(lmod)
                )
            );
            if (ls_s == lp_s) {
                "OK"
            } else {
                "ERR:airl-mismatch"
            }
        }
    }
}

/// Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name.
pub fn xa_air_opt_gvn_ref_root(v: Val, ref_m: Val) -> Val {
    let r = (if (ref_m.len() == 0) { None } else { ref_m.get(v) });
    if r.is_none() {
        v
    } else {
        r
    }
}

/// Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands.
// local
fn xa_air_opt_gvn_ref_op(a: Val, ref_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a), sym("var")) && (ref_m.len() > 0)) {
        let r = ref_m.get(xa_air_v_op_arg1(a));
        if r.is_none() {
            a
        } else {
            vec![sym("var"), r]
        }
    } else {
        a
    }
}

/// Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L.
pub fn xa_air_opt_gvn_key_ref(op: Val, args: Val, attrs: Val, hi: Val, valtbl: Val, ref_m: Val) -> Val {
    if (al_truthy(&(hi)) || (ref_m.len() == 0)) {
        xa_air_opt_gvn_key(op, args, attrs, hi, valtbl)
    } else if ((op == "l.val.bits") && pairp(args)) {
        let a0 = head(args);
        let na0 = xa_air_opt_gvn_ref_op(head(args), ref_m);
        xa_air_opt_gvn_key(
            op,
            (if al_eq(na0, a0) { args } else { cons(na0, tail(args)) }),
            attrs,
            hi,
            valtbl
        )
    } else if (((op == "l.load") || (op == "l.load.imm")) && pairp(args) && pairp(tail(args))) {
        let b0 = head(tail(args));
        let nb0 = xa_air_opt_gvn_ref_op(head(tail(args)), ref_m);
        xa_air_opt_gvn_key(
            op,
            (if al_eq(nb0, b0) { args } else { cons(head(args), cons(nb0, tail(tail(args)))) }),
            attrs,
            hi,
            valtbl
        )
    } else {
        xa_air_opt_gvn_key(op, args, attrs, hi, valtbl)
    }
}

/// Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`).
pub fn xa_air_opt_gvn_track_vdef(op: Val, args: Val, d0: Val, facts: Val, valtbl: Val, vstate: Val) -> Val {
    let ref_m = nth(0, vstate);
    let vb_m = nth(1, vstate);
    let vt_m = nth(2, vstate);
    let vtst = nth(3, vstate);
    if ((op == "h.refine") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (facts.is_none() ||
            ((!(al_truthy(&(xa_air_opt_tags_has_p(facts, "unique"))))) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(facts, "young"))))))) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "val")))) {
        vec![
            map_put(ref_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(head(args)), ref_m)),
            vb_m,
            vt_m,
            vtst
        ]
    } else if ((op == "l.val.bits") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "val")))) {
        vec![
            ref_m,
            map_put(vb_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(head(args)), ref_m)),
            vt_m,
            vtst
        ]
    } else if ((op == "l.and") && pairp(args) && pairp(tail(args)) && (vb_m.len() > 0)) {
        let a = head(args);
        let b = head(tail(args));
        let ta = xa_air_v_op_tag(a);
        let tb = xa_air_v_op_tag(b);
        let vn = (if (al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i")) && (xa_air_v_op_arg1(b) == 7)) { xa_air_v_op_arg1(a) } else { (if (al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i")) && (xa_air_v_op_arg1(a) == 7)) { xa_air_v_op_arg1(b) } else { None }) });
        let vr = (if vn.is_none() { None } else { vb_m.get(vn) });
        if vr.is_none() {
            vstate
        } else {
            vec![ref_m, vb_m, map_put(vt_m, d0, vr), vtst]
        }
    } else {
        vstate
    }
}

/// Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`.
pub fn xa_air_opt_gvn_vpred_info(op: Val, args: Val, attrs: Val, vstate: Val) -> Val {
    if ((!attrs.is_none()) ||
        (!((op == "l.eq") || (op == "l.ne"))) ||
        (!(pairp(args) && pairp(tail(args))))) {
        None
    } else {
        let vb_m = nth(1, vstate);
        let vt_m = nth(2, vstate);
        let a = head(args);
        let b = head(tail(args));
        let ta = xa_air_v_op_tag(a);
        let tb = xa_air_v_op_tag(b);
        let vn = (if (al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i"))) { xa_air_v_op_arg1(a) } else { (if (al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i"))) { xa_air_v_op_arg1(b) } else { None }) });
        let kv = (if (al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i"))) { xa_air_v_op_arg1(b) } else { (if (al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i"))) { xa_air_v_op_arg1(a) } else { None }) });
        let eq_p = (op == "l.eq");
        if (vn.is_none() || (!numberp(kv)) || f64p(kv)) {
            None
        } else {
            let tv = (if ((vt_m.len() > 0) && (kv >= 0) && (kv <= 7)) { vt_m.get(vn) } else { None });
            if (!tv.is_none()) {
                vec![sym("vtag"), tv, kv, eq_p]
            } else if ((kv == 7) && (vb_m.len() > 0)) {
                let bv = vb_m.get(vn);
                if bv.is_none() {
                    None
                } else {
                    vec![sym("vnil"), bv, eq_p]
                }
            } else {
                None
            }
        }
    }
}

/// Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`.
pub fn xa_air_opt_gvn_vpred_lookup(vinfo: Val, av_m: Val) -> Val {
    if (vinfo.is_none() || (av_m.len() == 0)) {
        None
    } else {
        let kind = head(vinfo);
        let v = nth(1, vinfo);
        if al_eq(kind, sym("vtag")) {
            let k = nth(2, vinfo);
            let eq_p = nth(3, vinfo);
            let tk = av_m.get(concat("?vtagk:", v));
            if pairp(tk) {
                if al_eq((nth(3, tk) == k), eq_p) {
                    sym("true")
                } else {
                    sym("false")
                }
            } else {
                let tf = av_m.get(concat("?vtag:", k.to_string(), ":", v));
                if (pairp(tf) && al_eq(nth(3, tf), sym("false"))) {
                    if al_truthy(&(eq_p)) {
                        sym("false")
                    } else {
                        sym("true")
                    }
                } else {
                    None
                }
            }
        } else {
            let eq_p = nth(2, vinfo);
            let tn = av_m.get(concat("?vnil:", v));
            if pairp(tn) {
                if al_eq(al_eq(nth(3, tn), sym("true")), eq_p) {
                    sym("true")
                } else {
                    sym("false")
                }
            } else {
                let tk = av_m.get(concat("?vtagk:", v));
                if (pairp(tk) && (!(nth(3, tk) == 7))) {
                    if al_truthy(&(eq_p)) {
                        sym("false")
                    } else {
                        sym("true")
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge.
pub fn xa_air_opt_gvn_vpred_edge(av: Val, vinfo: Val, edge_true: Val) -> Val {
    if vinfo.is_none() {
        av
    } else {
        let kind = head(vinfo);
        let v = nth(1, vinfo);
        if al_eq(kind, sym("vtag")) {
            let k = nth(2, vinfo);
            let is_k = al_eq(edge_true, nth(3, vinfo));
            if al_truthy(&(is_k)) {
                xa_air_opt_gvn_av_put(av, concat("?vtagk:", v), vec!["", "b1", None, k])
            } else {
                xa_air_opt_gvn_av_put(
                    av,
                    concat("?vtag:", k.to_string(), ":", v),
                    vec!["", "b1", None, sym("false")]
                )
            }
        } else {
            let is_nil = al_eq(edge_true, nth(2, vinfo));
            let av1 = xa_air_opt_gvn_av_put(
                av,
                concat("?vnil:", v),
                vec!["", "b1", None, (if al_truthy(&(is_nil)) { sym("true") } else { sym("false") })]
            );
            if al_truthy(&(is_nil)) {
                xa_air_opt_gvn_av_put(av1, concat("?vtagk:", v), vec!["", "b1", None, 7])
            } else {
                av1
            }
        }
    }
}

/// True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`).
// local
fn xa_air_opt_gvn_vpred_key_p(k: String) -> Val {
    (
        stringp(k) &&
        (
            (k.len() >= 6) &&
            (
                (al_at(k, 0) == 63) &&
                (
                    (al_at(k, 1) == 118) &&
                    (
                        ((al_at(k, 2) == 116) && ((al_at(k, 3) == 97) && (al_at(k, 4) == 103))) ||
                        (
                            (al_at(k, 2) == 110) &&
                            ((al_at(k, 3) == 105) && ((al_at(k, 4) == 108) && (al_at(k, 5) == 58)))
                        )
                    )
                )
            )
        )
    )
}

/// Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges).
// local
fn xa_air_opt_gvn_keep_vpreds_loop(ks: Val, m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_air_opt_gvn_keep_vpreds_loop(tail(ks), m, if al_truthy(&(xa_air_opt_gvn_vpred_key_p(k))) {
            xa_air_opt_gvn_av_put(acc, k, m.get(k))
        } else {
            acc
        })
    }
}

/// Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped).
pub fn xa_air_opt_gvn_only_vpreds(av: Val) -> Val {
    let m = av[0];
    if (m.len() == 0) {
        av
    } else {
        xa_air_opt_gvn_keep_vpreds_loop(map_keys(m), m, xa_air_opt_gvn_av_empty())
    }
}

/// True when predecessor exit state `st` represents a dead edge into block `bname`.
pub fn xa_air_opt_gvn_edge_dead_p(st: Val, bname: Val) -> Val {
    (
        pairp(st) &&
        (
            al_eq(tail(st), sym("dead")) ||
            (pairp(tail(st)) && (al_eq(head(tail(st)), sym("only")) && (!(tail(tail(st)) == bname))))
        )
    )
}

/// Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`.
pub fn xa_air_opt_gvn_live_preds(preds: Val, exit_m: Val, bname: Val, live: Val, had_dead: Val) -> Val {
    if preds.is_none() {
        cons(live, had_dead)
    } else {
        let st = exit_m.get(head(preds));
        if st.is_none() {
            sym("unknown")
        } else if al_truthy(&(xa_air_opt_gvn_edge_dead_p(st, bname))) {
            xa_air_opt_gvn_live_preds(tail(preds), exit_m, bname, live, true)
        } else {
            xa_air_opt_gvn_live_preds(tail(preds), exit_m, bname, cons(head(preds), live), had_dead)
        }
    }
}

/// Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
/// supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
pub fn xa_air_opt_gvn_in_rest(preds: Val, exit_m: Val, bname: Val, av: Val) -> Val {
    if (preds.is_none() || (av[0].len() == 0)) {
        av
    } else {
        let state = exit_m.get(head(preds));
        if state.is_none() {
            xa_air_opt_gvn_av_empty()
        } else {
            xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_av_inter(av, xa_air_opt_gvn_in_edge(state, bname)))
        }
    }
}

/// Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
/// exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
pub fn xa_air_opt_gvn_preds_ok_p(preds: Val, exit_m: Val) -> bool {
    if preds.is_none() {
        true
    } else {
        let st = exit_m.get(head(preds));
        if (st.is_none() ||
            (((!pairp(tail(st))) || al_eq(head(tail(st)), sym("only"))) && (head(st)[2] == 0))) {
            None
        } else {
            xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m)
        }
    }
}

/// Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block.
// local
fn xa_air_opt_gvn_any_dead_p(preds: Val, exit_m: Val, bname: Val) -> bool {
    if preds.is_none() {
        None
    } else {
        let st = exit_m.get(head(preds));
        if ((!st.is_none()) && al_truthy(&(xa_air_opt_gvn_edge_dead_p(st, bname)))) {
            true
        } else {
            xa_air_opt_gvn_any_dead_p(tail(preds), exit_m, bname)
        }
    }
}

/// Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead.
pub fn xa_air_opt_gvn_in_multi(preds: Val, exit_m: Val, bname: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_gvn_any_dead_p(preds, exit_m, bname))))) {
        let s0 = exit_m.get(head(preds));
        if s0.is_none() {
            xa_air_opt_gvn_av_empty()
        } else if (((!pairp(tail(s0))) || al_eq(head(tail(s0)), sym("only"))) && (head(s0)[2] == 0)) {
            xa_air_opt_gvn_av_empty()
        } else if (!(al_truthy(&(xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m))))) {
            xa_air_opt_gvn_av_empty()
        } else {
            xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname))
        }
    } else {
        let lp = xa_air_opt_gvn_live_preds(preds, exit_m, bname, None, None);
        if al_eq(lp, sym("unknown")) {
            xa_air_opt_gvn_av_empty()
        } else if head(lp).is_none() {
            sym("dead")
        } else {
            let lps = head(lp);
            let s0 = exit_m.get(head(lps));
            let av0 = (if tail(lps).is_none() { xa_air_opt_gvn_in_edge(s0, bname) } else { (if (((!pairp(tail(s0))) || al_eq(head(tail(s0)), sym("only"))) && (head(s0)[2] == 0)) { xa_air_opt_gvn_av_empty() } else { (if (!(al_truthy(&(xa_air_opt_gvn_preds_ok_p(tail(lps), exit_m))))) { xa_air_opt_gvn_av_empty() } else { xa_air_opt_gvn_in_rest(tail(lps), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname)) }) }) });
            if al_truthy(&(tail(lp))) {
                xa_air_opt_gvn_only_vpreds(av0)
            } else {
                av0
            }
        }
    }
}

/// True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil).
// local
fn xa_air_opt_sr_kind_match_p(facts: Val, want_str: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) && (head(head(facts)) == "kind") && pairp(tail(head(facts)))) {
        let k = nth(1, head(facts));
        if al_truthy(&(if al_truthy(&(want_str)) {
            (k == "string")
        } else {
            (
                (k == "i64-vec") ||
                (
                    (k == "f64-vec") ||
                    ((k == "i32-vec") || ((k == "f32-vec") || ((k == "u8-vec") || (k == "strbuf"))))
                )
            )
        })) {
            true
        } else {
            xa_air_opt_sr_kind_match_p(tail(facts), want_str)
        }
    } else {
        xa_air_opt_sr_kind_match_p(tail(facts), want_str)
    }
}

/// True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61.
pub fn xa_air_opt_l_sr_len_load_fit61_p(args: Val, valtbl: Val) -> Val {
    if pairp(args) {
        if pairp(tail(args)) {
            if pairp(tail(tail(args))) {
                if al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) {
                    {
                        let off = xa_air_v_op_arg1(nth(2, args));
                        if ((off == 6) || (off == 3)) {
                            if al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")) {
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) {
                                    if al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_arg1(head(args)), "i64"))) {
                                        {
                                            let ve = xa_air_v_val_entry(xa_air_v_op_arg1(head(tail(args))), valtbl);
                                            if (!ve.is_none()) {
                                                if al_truthy(&(xa_air_v_type_is_p(nth(1, ve), "val"))) {
                                                    xa_air_opt_sr_kind_match_p(nth(2, ve), (off == 6))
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

/// True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs).
pub fn xa_air_opt_l_sr_cmp_attrs_ok_p(attrs: Val) -> Val {
    if attrs.is_none() {
        true
    } else if (!pairp(attrs)) {
        None
    } else if (pairp(head(attrs)) &&
        al_truthy(&({
            let k = head(head(attrs)).to_string();
            ((k == "k0") || (k == "k1"))
        }))) {
        xa_air_opt_l_sr_cmp_attrs_ok_p(tail(attrs))
    } else {
        None
    }
}

/// Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`).
// local
fn xa_air_opt_shl3_defs_insts(insts: Vec<Val>, i: i64, n: i64, shl_m: Val) -> Val {
    if (i >= n) {
        shl_m
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        xa_air_opt_shl3_defs_insts(insts, al_wrap((i + 1)), n, if (pairp(args) &&
                pairp(tail(args)) &&
                tail(tail(args)).is_none() &&
                al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-i")) &&
                (xa_air_v_op_arg1(head(tail(args))) == 3) &&
                al_truthy(&({
                    let op0 = xa_air_inst_op(ins);
                    ((if stringp(op0) { op0 } else { op0.to_string() }) == "l.shl")
                })) &&
                pairp(xa_air_inst_dsts(ins)) &&
                tail(xa_air_inst_dsts(ins)).is_none()) {
            {
                let d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
                map_put(shl_m, d, d)
            }
        } else {
            shl_m
        })
    }
}

/// Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work).
// local
fn xa_air_opt_shl3_defs_blks(blocks: Vec<Val>, b: i64, nb: i64, shl_m: Val) -> Val {
    if (b >= nb) {
        shl_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_shl3_defs_blks(blocks, al_wrap((b + 1)), nb, xa_air_opt_shl3_defs_insts(insts, 0, insts.len(), shl_m))
    }
}

/// Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`).
// local
fn xa_air_opt_shl3_fw_insts(insts: Vec<Val>, i: i64, n: i64, shl_m: Val, fw_m: Val) -> Val {
    if (i >= n) {
        fw_m
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        xa_air_opt_shl3_fw_insts(insts, al_wrap((i + 1)), n, shl_m, if (pairp(args) &&
                tail(args).is_none() &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                shl_m.contains_key(xa_air_v_op_arg1(head(args))) &&
                al_truthy(&({
                    let op0 = xa_air_inst_op(ins);
                    ((if stringp(op0) { op0 } else { op0.to_string() }) == "l.fix.word")
                })) &&
                pairp(xa_air_inst_dsts(ins)) &&
                tail(xa_air_inst_dsts(ins)).is_none()) {
            map_put(fw_m, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), xa_air_v_op_arg1(head(args)))
        } else {
            fw_m
        })
    }
}

/// Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars.
// local
fn xa_air_opt_shl3_fw_blks(blocks: Vec<Val>, b: i64, nb: i64, shl_m: Val, fw_m: Val) -> Val {
    if (b >= nb) {
        fw_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_shl3_fw_blks(blocks, al_wrap((b + 1)), nb, shl_m, xa_air_opt_shl3_fw_insts(insts, 0, insts.len(), shl_m, fw_m))
    }
}

/// Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`).
// local
fn xa_air_opt_shl3_vb_insts(insts: Vec<Val>, i: i64, n: i64, fw_m: Val, watch_m: Val) -> Val {
    if (i >= n) {
        watch_m
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        xa_air_opt_shl3_vb_insts(insts, al_wrap((i + 1)), n, fw_m, if (pairp(args) &&
                tail(args).is_none() &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                fw_m.contains_key(xa_air_v_op_arg1(head(args))) &&
                al_truthy(&({
                    let op0 = xa_air_inst_op(ins);
                    ((if stringp(op0) { op0 } else { op0.to_string() }) == "l.val.bits")
                })) &&
                pairp(xa_air_inst_dsts(ins)) &&
                tail(xa_air_inst_dsts(ins)).is_none()) {
            map_put(watch_m, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), fw_m.get(xa_air_v_op_arg1(head(args))))
        } else {
            watch_m
        })
    }
}

/// Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`.
// local
fn xa_air_opt_shl3_vb_blks(blocks: Vec<Val>, b: i64, nb: i64, fw_m: Val, watch_m: Val) -> Val {
    if (b >= nb) {
        watch_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_shl3_vb_blks(blocks, al_wrap((b + 1)), nb, fw_m, xa_air_opt_shl3_vb_insts(insts, 0, insts.len(), fw_m, watch_m))
    }
}

/// Merges `ks` from `src-m` into `dst-m`.
// local
fn xa_air_opt_shl3_merge_m(ks: Val, src_m: Val, dst_m: Val) -> Val {
    if ks.is_none() {
        dst_m
    } else {
        xa_air_opt_shl3_merge_m(tail(ks), src_m, map_put(dst_m, head(ks), src_m.get(head(ks))))
    }
}

/// Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`.
// local
fn xa_air_opt_shl3_taint_flat(ops: Val, watch_m: Val, bad: Val) -> Val {
    if ops.is_none() {
        bad
    } else {
        let a = head(ops);
        xa_air_opt_shl3_taint_flat(tail(ops), watch_m, if al_eq(xa_air_v_op_tag(a), sym("var")) {
            {
                let root = watch_m.get(xa_air_v_op_arg1(a));
                if root.is_none() {
                    bad
                } else {
                    map_put(bad, root, true)
                }
            }
        } else {
            bad
        })
    }
}

/// Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args).
// local
fn xa_air_opt_shl3_taint_ops(ops: Val, watch_m: Val, bad: Val) -> Val {
    if ops.is_none() {
        bad
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        xa_air_opt_shl3_taint_ops(tail(ops), watch_m, (if al_eq(tg, sym("var")) { {
            let root = watch_m.get(xa_air_v_op_arg1(a));
            if root.is_none() {
                bad
            } else {
                map_put(bad, root, true)
            }
        } } else { (if al_eq(tg, sym("blk-ref")) { xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(a), watch_m, bad) } else { (if (al_eq(tg, sym("sw-arm")) && pairp(xa_air_v_op_arg2(a))) { xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m, bad) } else { bad }) }) }))
    }
}

/// True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`.
// local
fn xa_air_opt_shl3_any_watched_flat_p(ops: Val, watch_m: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        watch_m.contains_key(xa_air_v_op_arg1(head(ops)))) {
        true
    } else {
        xa_air_opt_shl3_any_watched_flat_p(tail(ops), watch_m)
    }
}

/// Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`.
// local
fn xa_air_opt_shl3_any_watched_p(ops: Val, watch_m: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && watch_m.contains_key(xa_air_v_op_arg1(a))) {
            true
        } else if (al_eq(tg, sym("blk-ref")) &&
            al_truthy(&(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(a), watch_m)))) {
            true
        } else if (al_eq(tg, sym("sw-arm")) &&
            pairp(xa_air_v_op_arg2(a)) &&
            al_truthy(&(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m)))) {
            true
        } else {
            xa_air_opt_shl3_any_watched_p(tail(ops), watch_m)
        }
    }
}

/// Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts).
// local
fn xa_air_opt_shl3_bad_insts(insts: Vec<Val>, i: i64, n: i64, shl_m: Val, watch_m: Val, fw_m: Val, bad: Val) -> Val {
    if (i >= n) {
        bad
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_opt_shl3_any_watched_p(args, watch_m))))) {
            xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
        } else {
            let op0 = xa_air_inst_op(ins);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            let ds = xa_air_inst_dsts(ins);
            if (((op == "l.eq") ||
                    (op == "l.ne") ||
                    (op == "l.lt") ||
                    (op == "l.le") ||
                    (op == "l.gt") ||
                    (op == "l.ge")) &&
                al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins))))) {
                xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, (if (fw_m.len() == 0) { bad } else { xa_air_opt_shl3_taint_flat(args, fw_m, bad) }))
            } else if ((op == "l.fix.word") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                pairp(args) &&
                tail(args).is_none() &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                shl_m.contains_key(xa_air_v_op_arg1(head(args)))) {
                xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
            } else if ((op == "l.val.bits") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                pairp(args) &&
                tail(args).is_none() &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                fw_m.contains_key(xa_air_v_op_arg1(head(args)))) {
                xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
            } else {
                xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, xa_air_opt_shl3_taint_ops(args, watch_m, bad))
            }
        }
    }
}

/// Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use.
// local
fn xa_air_opt_shl3_bad_blks(blocks: Vec<Val>, b: i64, nb: i64, shl_m: Val, watch_m: Val, fw_m: Val, bad: Val) -> Val {
    if (b >= nb) {
        bad
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let b1 = (if tm.is_none() { bad } else { xa_air_opt_shl3_taint_ops(xa_air_term_args(tm), watch_m, bad) });
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_shl3_bad_blks(blocks, al_wrap((b + 1)), nb, shl_m, watch_m, fw_m, xa_air_opt_shl3_bad_insts(insts, 0, insts.len(), shl_m, watch_m, fw_m, b1))
    }
}

/// Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`).
pub fn xa_air_opt_shl3_build_bad(blocks: Vec<Val>) -> Val {
    let nb = blocks.len();
    let shl_m = xa_air_opt_shl3_defs_blks(blocks, 0, nb, HashMap::new());
    if (shl_m.len() == 0) {
        None
    } else {
        let fw_m = xa_air_opt_shl3_fw_blks(blocks, 0, nb, shl_m, HashMap::new());
        let w0 = (if (fw_m.len() == 0) { shl_m } else { xa_air_opt_shl3_merge_m(map_keys(fw_m), fw_m, shl_m) });
        let watch_m = (if (fw_m.len() == 0) { w0 } else { xa_air_opt_shl3_vb_blks(blocks, 0, nb, fw_m, w0) });
        cons(true, xa_air_opt_shl3_bad_blks(blocks, 0, nb, shl_m, watch_m, fw_m, HashMap::new()))
    }
}

/// O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`).
// local
fn xa_air_opt_shl3_ok_p(bad: Val, vn: Val) -> Val {
    (pairp(bad) && (!tail(bad).contains_key(vn)))
}

/// Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans).
// local
fn xa_air_opt_l_sr_shl3_cand(opnd: Val, def_m: Val, valtbl: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let d = def_m.get(vn);
        if (pairp(d) &&
            al_eq(head(d), sym("shl")) &&
            (nth(2, d) == 3) &&
            al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(nth(1, d), valtbl), "i64")))) {
            vec![vn, nth(1, d)]
        } else {
            None
        }
    }
}

/// Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction.
// local
fn xa_air_opt_floor_div8(c: Val) -> Val {
    let q = al_div(c, 8);
    if ((q * 8) > c) {
        (q - 1)
    } else {
        q
    }
}

/// Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved.
// local
fn xa_air_opt_l_sr_cmp_shl3_eval(opstr: Val, c0: Val, c1: Val, ca: Val, cb: Val, fit61_m: Val, valtbl: Val, bad: Val) -> Val {
    let s0 = if ((!c0.is_none()) && al_truthy(&(xa_air_opt_shl3_ok_p(bad, head(c0))))) {
        cons(head(tail(c0)), xa_air_opt_l_op_fit61_p(head(tail(c0)), fit61_m, valtbl))
    } else {
        None
    };
    let s1 = if ((!c1.is_none()) && al_truthy(&(xa_air_opt_shl3_ok_p(bad, head(c1))))) {
        cons(head(tail(c1)), xa_air_opt_l_op_fit61_p(head(tail(c1)), fit61_m, valtbl))
    } else {
        None
    };
    if ((!s0.is_none()) &&
        (!cb.is_none()) &&
        numberp(tail(cb)) &&
        (!f64p(tail(cb))) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(cb))))) {
        let c = tail(cb);
        if (!(al_mod(c, 8) == 0)) {
            let q = xa_air_opt_floor_div8(c);
            if (opstr == "l.eq") {
                cons(sym("const"), None)
            } else if (opstr == "l.ne") {
                cons(sym("const"), true)
            } else if (!al_truthy(&(tail(s0)))) {
                None
            } else if ((opstr == "l.lt") || (opstr == "l.le")) {
                vec![sym("cmp"), "l.le", head(s0), vec![sym("imm-i"), q]]
            } else {
                vec![sym("cmp"), "l.gt", head(s0), vec![sym("imm-i"), q]]
            }
        } else if al_truthy(&(tail(s0))) {
            vec![sym("cmp"), opstr, head(s0), vec![sym("imm-i"), al_div(c, 8)]]
        } else {
            None
        }
    } else if ((!s1.is_none()) &&
        (!ca.is_none()) &&
        numberp(tail(ca)) &&
        (!f64p(tail(ca))) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(ca))))) {
        let c = tail(ca);
        if (!(al_mod(c, 8) == 0)) {
            let q = xa_air_opt_floor_div8(c);
            if (opstr == "l.eq") {
                cons(sym("const"), None)
            } else if (opstr == "l.ne") {
                cons(sym("const"), true)
            } else if (!al_truthy(&(tail(s1)))) {
                None
            } else if ((opstr == "l.lt") || (opstr == "l.le")) {
                vec![sym("cmp"), "l.lt", vec![sym("imm-i"), q], head(s1)]
            } else {
                vec![sym("cmp"), "l.ge", vec![sym("imm-i"), q], head(s1)]
            }
        } else if al_truthy(&(tail(s1))) {
            vec![sym("cmp"), opstr, vec![sym("imm-i"), al_div(c, 8)], head(s1)]
        } else {
            None
        }
    } else if ((!s0.is_none()) && al_truthy(&(tail(s0))) && (!s1.is_none()) && al_truthy(&(tail(s1)))) {
        vec![sym("cmp"), opstr, head(s0), head(s1)]
    } else {
        None
    }
}

/// Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
/// returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
pub fn xa_air_opt_l_sr_cmp_shl3(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, attrs: Val, def_m: Val, fit61_m: Val, valtbl: Val, blocks: Val) -> Val {
    let c0 = xa_air_opt_l_sr_shl3_cand(a0, def_m, valtbl);
    let c1 = xa_air_opt_l_sr_shl3_cand(a1, def_m, valtbl);
    if ((c0.is_none() && c1.is_none()) ||
        (cb.is_none() && ca.is_none() && (c0.is_none() || c1.is_none())) ||
        (!al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs)))) ||
        (!((opstr == "l.eq") ||
            (opstr == "l.ne") ||
            (opstr == "l.lt") ||
            (opstr == "l.le") ||
            (opstr == "l.gt") ||
            (opstr == "l.ge")))) {
        None
    } else {
        let bad0 = def_m.get("!shl3!");
        let bad = (if bad0.is_none() { xa_air_opt_shl3_build_bad(blocks) } else { bad0 });
        let ndef = (if (bad0.is_none() && (!bad.is_none())) { map_put(def_m, "!shl3!", bad) } else { def_m });
        let res = if bad.is_none() {
            None
        } else {
            xa_air_opt_l_sr_cmp_shl3_eval(opstr, c0, c1, ca, cb, fit61_m, valtbl, bad)
        };
        if (res.is_none() && al_eq(ndef, def_m)) {
            None
        } else {
            cons(ndef, res)
        }
    }
}

/// Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`.
pub fn xa_air_opt_collapse_same_br(term: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        let args = xa_air_term_args(term);
        if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))) && (nth(1, args) == nth(2, args))) {
            xa_air_mk_term("jump", vec![nth(1, args)], xa_air_term_src(term), xa_air_term_attrs(term))
        } else {
            term
        }
    } else {
        term
    }
}

/// True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`.
pub fn xa_air_opt_dp_srng_fit61_p(vn: Val, srng: Val) -> Val {
    let r = srng.get(vn);
    (
        pairp(r) &&
        (
            (!head(r).is_none()) &&
            (
                (!tail(r).is_none()) &&
                ((head(r) >= -1152921504606846976) && (tail(r) <= 1152921504606846975))
            )
        )
    )
}

/// Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit.
pub fn xa_air_opt_dp_cmp_shl3(op: Val, a0: Val, a1: Val, attrs: Val, ptr_m: Val, blocks: Val) -> Val {
    if ((ptr_m.len() == 0) ||
        (!(op.len() == 4)) ||
        (!al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs)))) ||
        (!((op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge")))) {
        None
    } else {
        let v0 = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { xa_air_v_op_arg1(a0) } else { None });
        let v1 = (if al_eq(xa_air_v_op_tag(a1), sym("var")) { xa_air_v_op_arg1(a1) } else { None });
        let x0 = (if v0.is_none() { None } else { ptr_m.get(concat("shl3:", v0)) });
        let x1 = (if v1.is_none() { None } else { ptr_m.get(concat("shl3:", v1)) });
        if (x0.is_none() && x1.is_none()) {
            None
        } else {
            let bad0 = ptr_m.get("!shl3!");
            let bad = (if bad0.is_none() { xa_air_opt_shl3_build_bad(blocks) } else { bad0 });
            if ((!x0.is_none()) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&({
                    let c = xa_air_v_op_arg1(a1);
                    if numberp(c) {
                        if (!f64p(c)) {
                            (if al_truthy(&(xa_air_opt_kb_word_p(c))) { (al_mod(c, 8) == 0) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                })) &&
                al_truthy(&(xa_air_opt_shl3_ok_p(bad, v0)))) {
                vec![op, vec![sym("var"), x0], vec![sym("imm-i"), al_div(xa_air_v_op_arg1(a1), 8)]]
            } else if ((!x1.is_none()) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&({
                    let c = xa_air_v_op_arg1(a0);
                    if numberp(c) {
                        if (!f64p(c)) {
                            (if al_truthy(&(xa_air_opt_kb_word_p(c))) { (al_mod(c, 8) == 0) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                })) &&
                al_truthy(&(xa_air_opt_shl3_ok_p(bad, v1)))) {
                vec![op, vec![sym("imm-i"), al_div(xa_air_v_op_arg1(a0), 8)], vec![sym("var"), x1]]
            } else if ((!x0.is_none()) &&
                (!x1.is_none()) &&
                al_truthy(&(xa_air_opt_shl3_ok_p(bad, v0))) &&
                al_truthy(&(xa_air_opt_shl3_ok_p(bad, v1)))) {
                vec![op, vec![sym("var"), x0], vec![sym("var"), x1]]
            } else {
                None
            }
        }
    }
}

/// Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`.
pub fn xa_air_opt_dp_track_i64(d0: Val, op: Val, args: Val, valtbl: Val, ptr_m: Val, srng: Val) -> Val {
    if ((op == "l.load") &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
        (xa_air_v_op_arg1(head(args)).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))) {
        let v = xa_air_v_op_arg1(head(tail(args)));
        let rv = xa_air_opt_dp_ref_get(v, ptr_m);
        let off = xa_air_v_op_arg1(nth(2, args));
        if (!(al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(v, valtbl), "val"))))) {
            None
        } else if (off == -5) {
            cons(map_put(ptr_m, concat("hdr:", d0), rv), srng)
        } else if ((off == 3) &&
            (((ptr_m.len() > 0) &&
                    (ptr_m.contains_key(concat("s104:", v)) || ptr_m.contains_key(concat("s104:", rv)))) ||
                al_truthy(&(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl))))) {
            cons(ptr_m, map_put(srng, d0, cons(0, 1152921504606846975)))
        } else if ((off == 6) && al_truthy(&(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl)))) {
            cons(ptr_m, map_put(srng, d0, cons(0, 1152921504606846975)))
        } else {
            None
        }
    } else if ((op == "l.and") && (ptr_m.len() > 0) && pairp(args) && pairp(tail(args))) {
        let a = head(args);
        let b = head(tail(args));
        let ta = xa_air_v_op_tag(a);
        let tb = xa_air_v_op_tag(b);
        let hn = (if (al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i")) && (xa_air_v_op_arg1(b) == 248)) { xa_air_v_op_arg1(a) } else { (if (al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i")) && (xa_air_v_op_arg1(a) == 248)) { xa_air_v_op_arg1(b) } else { None }) });
        let v = (if hn.is_none() { None } else { ptr_m.get(concat("hdr:", hn)) });
        if v.is_none() {
            None
        } else {
            cons(map_put(ptr_m, concat("sub:", d0), v), srng)
        }
    } else if ((op == "l.shl") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-i")) &&
        (xa_air_v_op_arg1(head(tail(args))) == 3) &&
        al_truthy(&(xa_air_opt_dp_srng_fit61_p(xa_air_v_op_arg1(head(args)), srng)))) {
        cons(map_put(ptr_m, concat("shl3:", d0), xa_air_v_op_arg1(head(args))), srng)
    } else {
        None
    }
}

/// Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag.
pub fn xa_air_opt_dp_sub104_edge(cinfo: Val, ptr_m: Val) -> Val {
    if ((ptr_m.len() == 0) || (!pairp(cinfo))) {
        ptr_m
    } else {
        let a = nth(1, cinfo);
        let b = nth(2, cinfo);
        let ta = xa_air_v_op_tag(a);
        let tb = xa_air_v_op_tag(b);
        let sn = (if (al_eq(ta, sym("var")) &&
            al_eq(tb, sym("imm-i")) &&
            al_truthy(&(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(b))))) { xa_air_v_op_arg1(a) } else { (if (al_eq(tb, sym("var")) &&
            al_eq(ta, sym("imm-i")) &&
            al_truthy(&(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(a))))) { xa_air_v_op_arg1(b) } else { None }) });
        let v = (if sn.is_none() { None } else { ptr_m.get(concat("sub:", sn)) });
        if v.is_none() {
            ptr_m
        } else {
            map_put(ptr_m, concat("s104:", v), true)
        }
    }
}

/// True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading.
pub fn xa_air_opt_l_can_cascade_p(blks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            al_truthy(&({
                let top = xa_air_term_op(tm).to_string();
                if ((xa_air_blk_insts(blk).len() == 0) && (top == "jump")) {
                    true
                } else {
                    if (top == "br") {
                        {
                            let as_ = xa_air_term_args(tm);
                            (pairp(as_) && (pairp(tail(as_)) && (pairp(tail(tail(as_))) && (nth(1, as_) == nth(2, as_)))))
                        }
                    } else {
                        None
                    }
                }
            }))) {
            true
        } else {
            xa_air_opt_l_can_cascade_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks.
pub fn xa_air_opt_l_post_dce_cascade(blks: Val, blkidx: Val, chg: Val, has_hnd: Val, has_hcase: Val, rem: i64) -> Val {
    if (rem <= 0) {
        vec![blks, blkidx, chg]
    } else {
        let tr = xa_air_opt_l_jump_thread_core_opt(blks, has_hcase);
        if tail(tr).is_none() {
            vec![blks, blkidx, chg]
        } else {
            let pr = xa_air_opt_prune_unreachable_with_rpo(head(tr), blkidx, None);
            let dr = xa_air_opt_dce_after_prune(pr, (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }));
            xa_air_opt_l_post_dce_cascade(head(dr), nth(1, pr), true, has_hnd, has_hcase, al_wrap((rem - 1)))
        }
    }
}

/// True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150).
// local
fn xa_be_x64_ovf_i32_p(v: Val) -> Val {
    (numberp(v) && ((!f64p(v)) && ((v >= -2147483648) && (v <= 2147483647))))
}

/// Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`.
// local
fn xa_be_x64_ovf_del_overlap(keys: Val, off: Val, m: Val) -> Val {
    if keys.is_none() {
        m
    } else {
        let k = head(keys);
        let d = al_wrap((k - off));
        xa_be_x64_ovf_del_overlap(tail(keys), off, (if ((d > -8) && (d < 8)) { map_del(m, k) } else { m }))
    }
}

/// Collect all local label definitions `(0 lbl)` in `xs` into map `defs`.
// local
fn xa_be_x64_ovf_collect_defs(xs: Val, defs: Val) -> Val {
    if xs.is_none() {
        defs
    } else {
        let ins = head(xs);
        xa_be_x64_ovf_collect_defs(tail(xs), (if (head(ins) == 0) { map_put(defs, nth(1, ins), true) } else { defs }))
    }
}

/// True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input.
pub fn xa_be_x64_r11_ext_clobber_p(tgt: Val, defs: Val) -> Val {
    (
        stringp(tgt) &&
        (
            (!defs.contains_key(tgt)) &&
            (
                (!(tgt == "rt_tail_guard")) &&
                ((!(tgt == "rt_tail_guard_chk")) && (string_find(tgt, "_r11", 0) < 0))
            )
        )
    )
}

/// True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read).
// local
fn xa_be_x64_r11_dead_at_p(xs: Val, defs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 2) && (nth(1, ins) == 11) && (!(nth(2, ins) == 11))) {
            true
        } else if ((op == 1) && (nth(1, ins) == 11) && (!(nth(2, ins) == 11))) {
            true
        } else if (((op == 4) || (op == 70)) && (nth(1, ins) == 11)) {
            true
        } else if (op == 21) {
            true
        } else if ((op == 9) || (op == 7)) {
            xa_be_x64_r11_ext_clobber_p(nth(1, ins), defs)
        } else if ((op == 150) ||
            ((op == 1) && (!(nth(2, ins) == 11))) ||
            ((op == 2) && (!(nth(1, ins) == 11)) && (!(nth(2, ins) == 11))) ||
            ((op == 4) && (!(nth(1, ins) == 11))) ||
            ((op == 70) && (!(nth(1, ins) == 11))) ||
            ((op == 71) && (!(nth(2, ins) == 11))) ||
            ((op == 3) && (!(nth(1, ins) == 11)) && (!(nth(3, ins) == 11))) ||
            ((op == 137) && (!(nth(1, ins) == 11))) ||
            ((op == 31) && (!(nth(1, ins) == 11))) ||
            ((op == 10) && (!(nth(1, ins) == 11)))) {
            xa_be_x64_r11_dead_at_p(tail(xs), defs)
        } else {
            None
        }
    }
}

/// Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`.
// local
fn xa_be_x64_ovf_take_r11_tcstores(xs: Val, acc: Val) -> Val {
    if (pairp(xs) &&
        al_truthy(&({
            let ins = head(xs);
            ((head(ins) == 71) && ((nth(1, ins) >= 512) && (nth(2, ins) == 11)))
        }))) {
        xa_be_x64_ovf_take_r11_tcstores(tail(xs), cons(nth(1, head(xs)), acc))
    } else {
        cons(acc, xs)
    }
}

/// Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`.
// local
fn xa_be_x64_ovf_emit_imm150s(offs: Val, imm: Val, acc: Val) -> Val {
    if offs.is_none() {
        acc
    } else {
        xa_be_x64_ovf_emit_imm150s(tail(offs), imm, cons(vec![150, head(offs), imm], acc))
    }
}

/// Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`.
// local
fn xa_be_x64_ovf_slot_safe_p(op: Val, ins: Val) -> Val {
    let u = xa_be_x64_lv_sc_rw_mask(ins, 0);
    if ((op == 2) && (nth(2, ins) == 5)) {
        (!(nth(1, ins) == 5))
    } else if ((u >= 0) && ((u & 32) == 0)) {
        true
    } else if ((op == 75) ||
        (op == 82) ||
        (op == 83) ||
        (op == 85) ||
        (op == 86) ||
        (op == 87) ||
        (op == 88) ||
        (op == 89) ||
        (op == 90) ||
        (op == 91) ||
        (op == 94) ||
        (op == 99) ||
        (op == 100) ||
        (op == 101) ||
        (op == 102) ||
        (op == 116) ||
        (op == 117) ||
        (op == 118) ||
        (op == 119) ||
        (op == 152) ||
        (op == 168) ||
        (op == 179) ||
        (op == 180) ||
        (op == 181) ||
        (op == 184) ||
        (op == 185) ||
        (op == 186) ||
        (op == 191) ||
        (op == 192) ||
        (op == 193) ||
        (op == 194) ||
        (op == 195) ||
        ((op >= 198) && (op <= 206)) ||
        (op == 208) ||
        (op == 209) ||
        ((op >= 212) && (op <= 226)) ||
        (op == 262) ||
        (op == 264) ||
        (op == 265)) {
        true
    } else if ((op == 79) || (op == 81) || (op == 92) || (op == 95) || (op == 97) || (op == 114)) {
        (!(nth(2, ins) == 5))
    } else if ((op == 57) ||
        (op == 58) ||
        (op == 63) ||
        (op == 64) ||
        (op == 65) ||
        (op == 66) ||
        (op == 67) ||
        (op == 80) ||
        (op == 84) ||
        (op == 93) ||
        (op == 137) ||
        (op == 138) ||
        (op == 183) ||
        (op == 207) ||
        (op == 238)) {
        (!(nth(1, ins) == 5))
    } else {
        None
    }
}

/// Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`.
// local
fn xa_be_x64_fwd_imm_ovf_loop(xs: Val, safe_slot_min: Val, defs: Val, reg_m: Val, slot_m: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { None }), chg)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 2) && (nth(1, ins) == 11) && (nth(2, ins) == 5) && slot_m.contains_key(nth(3, ins))) {
            let imm = slot_m.get(nth(3, ins));
            let tk = xa_be_x64_ovf_take_r11_tcstores(r1, None);
            let offs = head(tk);
            let rest = tail(tk);
            if (pairp(offs) && al_truthy(&(xa_be_x64_r11_dead_at_p(rest, defs)))) {
                xa_be_x64_fwd_imm_ovf_loop(rest, safe_slot_min, defs, map_del(reg_m, 11), slot_m, xa_be_x64_ovf_emit_imm150s(reverse(offs), imm, acc), true)
            } else {
                xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, map_put(reg_m, 11, imm), slot_m, cons(ins, acc), chg)
            }
        } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < 0) && (nth(2, ins) >= safe_slot_min)) {
            let off = nth(2, ins);
            let imm = nth(3, ins);
            let sm0 = xa_be_x64_ovf_del_overlap(map_keys(slot_m), off, slot_m);
            let sm1 = (if al_truthy(&(xa_be_x64_ovf_i32_p(imm))) { map_put(sm0, off, imm) } else { sm0 });
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, cons(ins, acc), chg)
        } else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0) && (nth(2, ins) >= safe_slot_min)) {
            let off = nth(2, ins);
            let src = nth(3, ins);
            let sm0 = xa_be_x64_ovf_del_overlap(map_keys(slot_m), off, slot_m);
            let sm1 = (if reg_m.contains_key(src) { map_put(sm0, off, reg_m.get(src)) } else { sm0 });
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, cons(ins, acc), chg)
        } else if ((op == 4) && (!(nth(1, ins) == 4)) && (!(nth(1, ins) == 5))) {
            let r = nth(1, ins);
            let imm = nth(2, ins);
            let rm1 = if al_truthy(&(xa_be_x64_ovf_i32_p(imm))) {
                map_put(reg_m, r, imm)
            } else {
                map_del(reg_m, r)
            };
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, rm1, slot_m, cons(ins, acc), chg)
        } else if ((op == 163) && (nth(1, ins) == nth(2, ins)) && (!(nth(1, ins) == 4)) && (!(nth(1, ins) == 5))) {
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, map_put(reg_m, nth(1, ins), 0), slot_m, cons(ins, acc), chg)
        } else if ((op == 71) || (op == 150) || (((op == 3) || (op == 142)) && (!(nth(1, ins) == 5)))) {
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, slot_m, cons(ins, acc), chg)
        } else if al_truthy(&(xa_be_x64_ovf_slot_safe_p(op, ins))) {
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, HashMap::new(), slot_m, cons(ins, acc), chg)
        } else {
            xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, HashMap::new(), HashMap::new(), cons(ins, acc), chg)
        }
    }
}

/// Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs.
pub fn xa_be_x64_fwd_imm_ovf_stores(ir: Val, safe_slot_min: Val) -> Val {
    if (ir.is_none() || (safe_slot_min >= 0)) {
        ir
    } else {
        let defs = xa_be_x64_ovf_collect_defs(ir, HashMap::new());
        let r = xa_be_x64_fwd_imm_ovf_loop(ir, safe_slot_min, defs, HashMap::new(), HashMap::new(), None, None);
        if al_truthy(&(tail(r))) {
            head(r)
        } else {
            ir
        }
    }
}

/// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`.
// local
fn xa_be_x64_tc_ovf_noreturn_p(lbl: Val) -> Val {
    (
        stringp(lbl) &&
        (
            (!(lbl == "rt_err_i64_msg")) &&
            (
                (
                    (lbl.len() > 7) &&
                    ((&lbl[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_err_")
                ) ||
                (
                    (lbl == "rt_prim_oob") ||
                    (
                        (lbl == "rt_prim_oob_val") ||
                        (
                            (lbl == "rt_div_zero") ||
                            (
                                (lbl == "rt_sb_cap_err") ||
                                (
                                    (lbl == "rt_sb_stack_err") ||
                                    (
                                        (lbl == "rt_sandbox_fuel_err") ||
                                        ((lbl == "rt_gc_oom") || ((lbl == "rt_fatal_str") || (lbl == "rt_b_error")))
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

/// Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
/// canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
// local
fn xa_be_x64_tc_ovf_bad_rbp_op_p(op: Val, ins: Val) -> Val {
    let u = xa_be_x64_lv_sc_rw_mask(ins, 0);
    (!(al_truthy(&((if ((ins == vec![18, 5]) ||
        (ins == vec![19, 5]) ||
        (ins == vec![1, 5, 4]) ||
        (ins == vec![1, 4, 5])) { true } else { (if ((op == 2) && (nth(2, ins) == 5)) { ((!(nth(1, ins) == 5)) && ((nth(3, ins) < 0) && ((nth(3, ins) & 7) == 0))) } else { (if ((op == 3) && (nth(1, ins) == 5)) { ((!(nth(3, ins) == 5)) && ((nth(2, ins) < 0) && ((nth(2, ins) & 7) == 0))) } else { (if ((op == 142) && (nth(1, ins) == 5)) { ((nth(2, ins) < 0) && ((nth(2, ins) & 7) == 0)) } else { (if ((u >= 0) && ((u & 32) == 0)) { true } else { (if ((op == 0) ||
        (op == 5) ||
        (op == 6) ||
        (op == 7) ||
        (op == 8) ||
        (op == 9) ||
        (op == 20) ||
        (op == 21) ||
        (op == 51) ||
        (op == 52) ||
        (op == 54) ||
        (op == 55) ||
        (op == 68) ||
        (op == 75) ||
        (op == 82) ||
        (op == 83) ||
        (op == 85) ||
        (op == 86) ||
        (op == 87) ||
        (op == 88) ||
        (op == 89) ||
        (op == 90) ||
        (op == 91) ||
        (op == 94) ||
        (op == 99) ||
        (op == 100) ||
        (op == 101) ||
        (op == 102) ||
        (op == 116) ||
        (op == 117) ||
        (op == 118) ||
        (op == 119) ||
        (op == 152) ||
        (op == 168) ||
        (op == 179) ||
        (op == 180) ||
        (op == 181) ||
        (op == 184) ||
        (op == 185) ||
        (op == 186) ||
        (op == 191) ||
        (op == 192) ||
        (op == 193) ||
        (op == 194) ||
        (op == 195) ||
        ((op >= 198) && (op <= 206)) ||
        (op == 208) ||
        (op == 209) ||
        ((op >= 212) && (op <= 226)) ||
        (op == 243) ||
        (op == 244) ||
        (op == 262) ||
        (op == 264) ||
        (op == 265)) { true } else { (if ((op == 18) ||
        (op == 19) ||
        (op == 57) ||
        (op == 58) ||
        (op == 63) ||
        (op == 64) ||
        (op == 65) ||
        (op == 66) ||
        (op == 67) ||
        (op == 80) ||
        (op == 84) ||
        (op == 93) ||
        (op == 96) ||
        (op == 98) ||
        (op == 115) ||
        (op == 137) ||
        (op == 138) ||
        (op == 151) ||
        (op == 183) ||
        (op == 207) ||
        (op == 238)) { (!(nth(1, ins) == 5)) } else { (if ((op == 17) ||
        (op == 79) ||
        (op == 81) ||
        (op == 92) ||
        (op == 95) ||
        (op == 97) ||
        (op == 114)) { (!(nth(2, ins) == 5)) } else { (if ((op == 29) || (op == 30) || (op == 69) || (op == 78) || (op == 139) || (op == 189)) { ((!(nth(1, ins) == 5)) && (!(nth(2, ins) == 5))) } else { None }) }) }) }) }) }) }) }) })))))
}

/// Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok).
// local
fn xa_be_x64_tc_ovf_cfg_build(xs: Val, cur_lbl: Val, defs: Val, succs_m: Val) -> Val {
    if xs.is_none() {
        succs_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 0) {
            let nlbl = nth(1, ins);
            let sm1 = if cur_lbl.is_none() {
                succs_m
            } else {
                map_put(succs_m, cur_lbl, cons(nlbl, succs_m.get(cur_lbl)))
            };
            xa_be_x64_tc_ovf_cfg_build(r1, nlbl, defs, sm1)
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            let sm1 = if ((!cur_lbl.is_none()) && defs.contains_key(tgt)) {
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
            } else {
                succs_m
            };
            xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1)
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            let sm1 = if ((!cur_lbl.is_none()) && defs.contains_key(tgt)) {
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
            } else {
                succs_m
            };
            xa_be_x64_tc_ovf_cfg_build(r1, None, defs, sm1)
        } else if ((op == 21) || (op == 9)) {
            xa_be_x64_tc_ovf_cfg_build(r1, None, defs, succs_m)
        } else {
            xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m)
        }
    }
}

/// Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles.
// local
fn xa_be_x64_tc_ovf_dfs(stk: Val, color: Val, succs_m: Val) -> Val {
    if stk.is_none() {
        cons(true, color)
    } else {
        let top = head(stk);
        let u = head(top);
        let rem = tail(top);
        if rem.is_none() {
            xa_be_x64_tc_ovf_dfs(tail(stk), map_put(color, u, 2), succs_m)
        } else {
            let v = head(rem);
            let nstk = cons(cons(u, tail(rem)), tail(stk));
            let vc = color.get(v);
            if (vc == 1) {
                cons(None, color)
            } else if (vc == 2) {
                xa_be_x64_tc_ovf_dfs(nstk, color, succs_m)
            } else {
                xa_be_x64_tc_ovf_dfs(cons(cons(v, succs_m.get(v)), nstk), map_put(color, v, 1), succs_m)
            }
        }
    }
}

/// Run three-color cycle detection across all local labels in `ks`.
// local
fn xa_be_x64_tc_ovf_acyclic_p(ks: Val, color: Val, succs_m: Val) -> Val {
    if ks.is_none() {
        true
    } else if (!color.get(head(ks)).is_none()) {
        xa_be_x64_tc_ovf_acyclic_p(tail(ks), color, succs_m)
    } else {
        let u = head(ks);
        let r = xa_be_x64_tc_ovf_dfs(vec![cons(u, succs_m.get(u))], map_put(color, u, 1), succs_m);
        if head(r).is_none() {
            None
        } else {
            xa_be_x64_tc_ovf_acyclic_p(tail(ks), tail(r), succs_m)
        }
    }
}

/// Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil.
// local
fn xa_be_x64_tc_ovf_scan(xs: Val, seen_lbls: Val, ref_lbls: Val, wr_cnt: Val, bad_slot: Val, has_ovf: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(has_ovf)) {
            vec![seen_lbls, ref_lbls, wr_cnt, bad_slot]
        } else {
            None
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 53) || (op == 59) || (op == 60) || (op == 177) || (op == 178)) {
            None
        } else if ((op == 9) && (!(al_truthy(&(xa_be_x64_tc_ovf_noreturn_p(nth(1, ins))))))) {
            None
        } else if (((op == 71) || (op == 150)) && (nth(1, ins) >= 512)) {
            None
        } else if ((op == 70) && (nth(2, ins) == 0)) {
            None
        } else if al_truthy(&(xa_be_x64_tc_ovf_bad_rbp_op_p(op, ins))) {
            None
        } else if (op == 0) {
            xa_be_x64_tc_ovf_scan(tail(xs), map_put(seen_lbls, nth(1, ins), true), ref_lbls, wr_cnt, bad_slot, has_ovf)
        } else if ((op == 5) || (op == 6)) {
            xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, map_put(ref_lbls, nth(2, ins), true), wr_cnt, bad_slot, has_ovf)
        } else if ((op == 7) || (op == 8)) {
            xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, map_put(ref_lbls, nth(1, ins), true), wr_cnt, bad_slot, has_ovf)
        } else if ((op == 70) && (nth(2, ins) >= 512)) {
            xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, true)
        } else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
            let disp = nth(2, ins);
            if (!((disp & 7) == 0)) {
                None
            } else {
                let prev = wr_cnt.get(disp);
                xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, map_put(wr_cnt, disp, (if prev.is_none() { 1 } else { al_wrap((prev + 1)) })), bad_slot, has_ovf)
            }
        } else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) < 0)) {
            if (!((nth(3, ins) & 7) == 0)) {
                None
            } else {
                xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf)
            }
        } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
            xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, map_put(bad_slot, nth(2, ins), true), has_ovf)
        } else {
            xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf)
        }
    }
}

/// Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`.
// local
fn xa_be_x64_tc_ovf_find_slots(xs: Val, ref_lbls: Val, wr_cnt: Val, bad_slot: Val, reg_m: Val, slot_m: Val) -> Val {
    if xs.is_none() {
        slot_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 7) || (op == 8) || (op == 9) || (op == 21)) {
            slot_m
        } else if ((op == 0) && ref_lbls.contains_key(nth(1, ins))) {
            slot_m
        } else if ((op == 70) && (nth(2, ins) >= 512)) {
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), nth(2, ins)), slot_m)
        } else if ((op == 2) && (nth(2, ins) == 5) && slot_m.contains_key(nth(3, ins))) {
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), slot_m.get(nth(3, ins))), slot_m)
        } else if (op == 1) {
            let dst = nth(1, ins);
            let src = nth(2, ins);
            let rm1 = if reg_m.contains_key(src) {
                map_put(reg_m, dst, reg_m.get(src))
            } else {
                map_del(reg_m, dst)
            };
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, rm1, slot_m)
        } else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
            let disp = nth(2, ins);
            let src = nth(3, ins);
            let sm1 = if ((!bad_slot.contains_key(disp)) && (wr_cnt.get(disp) == 1) && reg_m.contains_key(src)) {
                map_put(slot_m, disp, reg_m.get(src))
            } else {
                slot_m
            };
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, sm1)
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 10) ||
            (op == 22) ||
            (op == 28) ||
            (op == 150) ||
            (op == 71) ||
            (op == 18) ||
            (op == 20) ||
            (op == 142) ||
            (op == 3)) {
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, slot_m)
        } else if ((op == 2) ||
            (op == 4) ||
            (op == 11) ||
            (op == 12) ||
            (op == 16) ||
            (op == 70) ||
            ((op >= 23) && (op <= 27)) ||
            ((op >= 31) && (op <= 36)) ||
            (op == 137) ||
            (op == 163)) {
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_del(reg_m, nth(1, ins)), slot_m)
        } else {
            xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, HashMap::new(), slot_m)
        }
    }
}

/// Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`.
// local
fn xa_be_x64_tc_ovf_rewrite(xs: Val, slot_m: Val, lbl_m: Val, defs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 70) &&
            (nth(1, ins) == 11) &&
            (nth(2, ins) >= 512) &&
            pairp(r1) &&
            al_truthy(&({
                let n1 = head(r1);
                (
                    (head(n1) == 3) &&
                    ((nth(1, n1) == 5) && ((nth(3, n1) == 11) && slot_m.contains_key(nth(2, n1))))
                )
            })) &&
            (al_truthy(&(xa_be_x64_r11_dead_at_p(tail(r1), defs))) ||
                al_truthy(&(xa_be_x64_r11_dead_cfg_p(tail(r1), lbl_m, defs))))) {
            xa_be_x64_tc_ovf_rewrite(tail(r1), slot_m, lbl_m, defs, acc)
        } else if ((op == 3) && (nth(1, ins) == 5) && slot_m.contains_key(nth(2, ins))) {
            xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, acc)
        } else if ((op == 2) && (nth(2, ins) == 5) && slot_m.contains_key(nth(3, ins))) {
            xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, cons(vec![70, nth(1, ins), slot_m.get(nth(3, ins))], acc))
        } else {
            xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, cons(ins, acc))
        }
    }
}

/// Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70).
pub fn xa_be_x64_tc_ovf_leaf_fwd(ir: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let sc = xa_be_x64_tc_ovf_scan(ir, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None);
        if sc.is_none() {
            ir
        } else {
            let defs = nth(0, sc);
            let succs_m = xa_be_x64_tc_ovf_cfg_build(ir, None, defs, HashMap::new());
            if (!(al_truthy(&(xa_be_x64_tc_ovf_acyclic_p(map_keys(defs), HashMap::new(), succs_m))))) {
                ir
            } else {
                let slot_m = xa_be_x64_tc_ovf_find_slots(ir, nth(1, sc), nth(2, sc), nth(3, sc), HashMap::new(), HashMap::new());
                if (slot_m.len() == 0) {
                    ir
                } else {
                    xa_be_x64_tc_ovf_rewrite(ir, slot_m, xa_be_x64_tc_ovf_lbl_tails(ir), defs, None)
                }
            }
        }
    }
}

/// Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`).
// local
fn xa_air_ipa_fix_pidx_map(params: Val, idx: i64, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let pf = xa_air_v_param_facts(p);
        xa_air_ipa_fix_pidx_map(tail(params), al_wrap((idx + 1)), if ((ty == "val") && (!(al_truthy(&(xa_air_v_has_fact_p(pf, "fix")))))) {
            map_put(acc, nm, idx)
        } else {
            acc
        })
    }
}

/// Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`.
// local
fn xa_air_ipa_fix_scan_entry(insts: Val, i: i64, n: i64, pidx_m: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let nacc = if ((op == "h.check") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) &&
                (xa_air_v_op_arg1(head(args)) == "fix") &&
                al_eq(xa_air_v_op_tag(head(tail(args))), sym("var"))) {
            {
                let idx = pidx_m.get(xa_air_v_op_arg1(head(tail(args))));
                if idx.is_none() {
                    acc
                } else {
                    map_put(acc, idx, true)
                }
            }
        } else {
            acc
        };
        xa_air_ipa_fix_scan_entry(insts, al_wrap((i + 1)), n, pidx_m, nacc)
    }
}

/// Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`.
// local
fn xa_air_ipa_fix_cands(funcs: Val, acc: Val) -> Val {
    if funcs.is_none() {
        acc
    } else {
        let fn_ = head(funcs);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let nacc = if (al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wasm-compact"))))) &&
                (xa_list_len(xa_air_fn_rets(fn_)) == 1) &&
                (nb >= 1) &&
                (!blkidx.is_none()) &&
                (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) &&
                (!(al_truthy(&(xa_air_ipa_has_handler_p(blks, 0, nb))))) &&
                (!(al_truthy(&(xa_air_opt_h_inline_entry_has_pred_p(blks, 0, nb, blkidx)))))) {
            {
                let blk0 = blks[0];
                let pidx_m = xa_air_ipa_fix_pidx_map(xa_air_blk_params(blk0), 0, HashMap::new());
                let min_fix = (if (pidx_m.len() > 6) { 1 } else { 2 });
                let insts = xa_air_blk_insts(blk0);
                let fm = if (pidx_m.len() < min_fix) {
                    HashMap::new()
                } else {
                    xa_air_ipa_fix_scan_entry(insts, 0, insts.len(), pidx_m, HashMap::new())
                };
                if (fm.len() >= min_fix) {
                    map_put(acc, xa_air_fn_name(fn_), cons(fn_, fm))
                } else {
                    acc
                }
            }
        } else {
            acc
        };
        xa_air_ipa_fix_cands(tail(funcs), nacc)
    }
}

/// Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`.
// local
fn xa_air_ipa_fix_edges_ok_p(edges: Val, pos: i64, blks: Val, vt: Val, inc_m: Val, fuel: i64) -> Val {
    if edges.is_none() {
        true
    } else if al_truthy(&({
        let args = head(edges);
        if (pos < xa_list_len(args)) {
            xa_air_ipa_fix_op_p(nth(pos, args), blks, vt, inc_m, fuel)
        } else {
            None
        }
    })) {
        xa_air_ipa_fix_edges_ok_p(tail(edges), pos, blks, vt, inc_m, fuel)
    } else {
        None
    }
}

/// Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent.
// local
fn xa_air_ipa_fix_bp_pos(bparams: Val, nm: Val, i: i64) -> Val {
    if bparams.is_none() {
        -1
    } else if (xa_air_v_param_name(head(bparams)) == nm) {
        i
    } else {
        xa_air_ipa_fix_bp_pos(tail(bparams), nm, al_wrap((i + 1)))
    }
}

/// True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi).
// local
fn xa_air_ipa_fix_op_p(opnd: Val, blks: Val, vt: Val, inc_m: Val, fuel: i64) -> Val {
    let tag = xa_air_v_op_tag(opnd);
    if al_eq(tag, sym("imm-i")) {
        let v = xa_air_v_op_arg1(opnd);
        (if numberp(v) { (if (!f64p(v)) { xa_air_l_fixnum_fits(v) } else { None }) } else { None })
    } else if al_eq(tag, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        let ve = vt.get(vn);
        if ve.is_none() {
            None
        } else if al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "fix"))) {
            true
        } else if ((nth(3, ve) >= 0) && (nth(4, ve) >= 0)) {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, nth(3, ve))), nth(4, ve));
            let op = xa_air_inst_op(ins).to_string();
            let args = xa_air_inst_args(ins);
            (
                (xa_air_opt_h_def_proven_fact(op, args) == "fix") ||
                (
                    (op == "h.check") &&
                    (
                        pairp(args) &&
                        (al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) && (xa_air_v_op_arg1(head(args)) == "fix"))
                    )
                )
            )
        } else if ((fuel > 0) && (nth(3, ve) > 0) && (nth(4, ve) < 0)) {
            let blk = al_vec_ref(blks, nth(3, ve));
            let pos = xa_air_ipa_fix_bp_pos(xa_air_blk_params(blk), vn, 0);
            let eds = inc_m.get(xa_air_blk_name(blk));
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                if (pos >= 0) {
                    if pairp(eds) {
                        xa_air_ipa_fix_edges_ok_p(eds, pos, blks, vt, inc_m, al_wrap((fuel - 1)))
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

/// True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`.
pub fn xa_air_ipa_fix_args_ok_p(cargs: Val, idx: i64, fix_idx_m: Val, blks: Val, vt: Val, inc_m: Val) -> Val {
    if cargs.is_none() {
        true
    } else if (fix_idx_m.contains_key(idx) &&
        (!(al_truthy(&(xa_air_ipa_fix_op_p(head(cargs), blks, vt, inc_m, 2)))))) {
        None
    } else {
        xa_air_ipa_fix_args_ok_p(tail(cargs), al_wrap((idx + 1)), fix_idx_m, blks, vt, inc_m)
    }
}

/// Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact.
// local
fn xa_air_ipa_fix_add_pfacts(params: Val, idx: i64, fix_idx_m: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let pf = xa_air_v_param_facts(p);
        let np = if (fix_idx_m.contains_key(idx) && (!(al_truthy(&(xa_air_v_has_fact_p(pf, "fix")))))) {
            vec![nm, ty, cons("fix", pf)]
        } else {
            p
        };
        xa_air_ipa_fix_add_pfacts(tail(params), al_wrap((idx + 1)), fix_idx_m, cons(np, acc))
    }
}

/// Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`).
pub fn xa_air_ipa_fix_fresh_name(base: Val, id: i64, fm: Val) -> Val {
    let cand = (if (id == 0) { concat(base, "__fx") } else { concat(base, concat("__fx_", id.to_string())) });
    if fm.contains_key(cand) {
        xa_air_ipa_fix_fresh_name(base, al_wrap((id + 1)), fm)
    } else {
        cand
    }
}

/// Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters.
pub fn xa_air_ipa_fix_make_clone(fn_: Val, fix_idx_m: Val, new_name: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let blk0 = blks[0];
    let nparams = xa_air_ipa_fix_add_pfacts(xa_air_blk_params(blk0), 0, fix_idx_m, None);
    let nblk0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(blk0),
        nparams,
        xa_air_blk_insts(blk0),
        xa_air_blk_term(blk0),
        xa_air_blk_attrs(blk0)
    );
    let nblks = xa_air_opt_h_merge_blks(blks, 0, nb, map_put(HashMap::new(), 0, nblk0), None);
    let nattrs = cons(
        vec![sym("ipa-owner"), xa_air_ipa_origin_name(fn_)],
        xa_air_ipa_strip_clone_attrs(xa_air_fn_attrs(fn_), None)
    );
    let cfn = xa_air_mk_fn(
        new_name,
        nparams,
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        nblks,
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        nattrs
    );
    xa_air_opt_rebuild_fn(cfn, nblks)
}

/// Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module).
// local
fn xa_air_ipa_fix_rw_insts(insts: Val, i: i64, n: i64, caller_nm: Val, blks: Val, vt: Val, inc_m: Val, cands: Val, st: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), st, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let cn = if ((op == "call") &&
                pairp(args) &&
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
                let nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons(vec![sym("imm-sym"), existing], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    attrs
                );
                xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(nins, acc), true)
            } else if (cnt >= 64) {
                xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(ins, acc), chg)
            } else {
                let new_nm = xa_air_ipa_fix_fresh_name(cn, 0, fm);
                let cfn = xa_air_ipa_fix_make_clone(head(ent), tail(ent), new_nm);
                let nst = vec![map_put(cl_m, cn, new_nm), map_put(fm, new_nm, cfn), cons(cfn, clones), al_wrap((cnt + 1))];
                let nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons(vec![sym("imm-sym"), new_nm], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    attrs
                );
                xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, nst, cons(nins, acc), true)
            }
        } else {
            xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(ins, acc), chg)
        }
    }
}

/// Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`.
// local
fn xa_air_ipa_fix_rw_blks(blks: Val, b: i64, nb: i64, caller_nm: Val, vt: Val, inc_m: Val, cands: Val, st: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), st, chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_ipa_fix_rw_insts(insts, 0, insts.len(), caller_nm, blks, vt, inc_m, cands, st, None, None);
        let rt = xa_air_ipa_fix_rw_term(xa_air_blk_term(blk), caller_nm, blks, vt, inc_m, cands, nth(1, r));
        let bchg = al_or(nth(2, r), || nth(2, rt));
        let nblk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                nth(0, rt),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_ipa_fix_rw_blks(blks, al_wrap((b + 1)), nb, caller_nm, vt, inc_m, cands, nth(1, rt), cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`.
// local
fn xa_air_ipa_fix_has_site_p(blks: Val, b: i64, nb: i64, caller_nm: Val, cands: Val) -> Val {
    if (b >= nb) {
        None
    } else if (al_truthy(&(xa_air_opt_h_inline_insts_site_p(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), cands, caller_nm))) ||
        al_truthy(&(xa_air_ipa_fix_term_site_p(xa_air_blk_term(al_vec_ref(blks, b)), cands, caller_nm)))) {
        true
    } else {
        xa_air_ipa_fix_has_site_p(blks, al_wrap((b + 1)), nb, caller_nm, cands)
    }
}

/// Loop over all module functions rewriting provably-`"fix"` calls to specialized clones.
// local
fn xa_air_ipa_fix_fns_loop(fns: Val, cands: Val, st: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        vec![reverse(acc), st, chg]
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let nm = xa_air_fn_name(fn_);
        if (!(al_truthy(&(xa_air_ipa_fix_has_site_p(blks, 0, nb, nm, cands))))) {
            xa_air_ipa_fix_fns_loop(tail(fns), cands, st, cons(fn_, acc), chg)
        } else {
            let inc_m = xa_air_ipa_collect_inc(blks, 0, nb, HashMap::new());
            let r = xa_air_ipa_fix_rw_blks(blks, 0, nb, nm, xa_air_fn_valtbl(fn_), inc_m, cands, st, None, None);
            let nfn = (if al_truthy(&(nth(2, r))) { xa_air_opt_rebuild_fn(fn_, nth(0, r)) } else { fn_ });
            xa_air_ipa_fix_fns_loop(tail(fns), cands, nth(1, r), cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
        }
    }
}

/// Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`.
pub fn xa_air_opt_h_inline_const_args(cargs: Val, vt: Val, acc: i64) -> Val {
    if cargs.is_none() {
        acc
    } else {
        let op = head(cargs);
        let tag = xa_air_v_op_tag(op);
        let is_c = (if (al_eq(tag, sym("imm-i")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))) { true } else { (if al_eq(tag, sym("var")) { {
            let ve = vt.get(xa_air_v_op_arg1(op));
            ((!ve.is_none()) && (nth(5, ve) == "h.const"))
        } } else { None }) });
        xa_air_opt_h_inline_const_args(tail(cargs), vt, (if al_truthy(&(is_c)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
/// private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
pub fn xa_air_ipa_spec_fixnum(funcs: Val) -> Val {
    let cands = xa_air_ipa_fix_cands(funcs, HashMap::new());
    if (cands.len() == 0) {
        xa_air_ipa_mark_sv_nomv(funcs)
    } else {
        let fm = xa_air_sroa_fn_map(funcs, HashMap::new());
        let r = xa_air_ipa_fix_fns_loop(funcs, cands, vec![HashMap::new(), fm, None, 0], None, None);
        let out = if (!(al_truthy(&(nth(2, r))))) {
            funcs
        } else {
            xa_append_fast(nth(0, r), reverse(nth(2, nth(1, r))))
        };
        xa_air_ipa_mark_sv_nomv(out)
    }
}

