// [Alien pure view (rust) | 70 fns, 0 structs | 0 effectful]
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

/// Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`).
pub fn xa_be_leaf_idx_fn_map(idx: Val) -> Val {
    if idx.is_none() {
        HashMap::new()
    } else {
        xa_be_leaf_idx_fn_map_ks(idx, map_keys(idx), HashMap::new())
    }
}

pub fn xa_be_leaf_idx_fn_map_ks(idx: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let hit = idx.get(head(ks));
        xa_be_leaf_idx_fn_map_ks(idx, tail(ks), if (pairp(hit) && (!head(hit).is_none())) {
            map_put(acc, xa_air_fn_name(head(hit)).to_string(), head(hit))
        } else {
            acc
        })
    }
}

/// True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`).
pub fn xa_be_leaf_sp_call_op_p(op: Val) -> Val {
    ((op == "call") || (op == "call.u"))
}

pub fn xa_be_leaf_sp_tcall_op_p(op: Val) -> Val {
    ((op == "tailcall") || (op == "tailcall.u"))
}

/// Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil.
pub fn xa_be_leaf_sp_callee_name(args: Val) -> Val {
    if (pairp(args) && pairp(head(args)) && al_eq(head(head(args)), sym("imm-sym"))) {
        (nth(1, head(args))).to_string()
    } else {
        None
    }
}

/// Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`.
pub fn xa_be_leaf_fn_has_calls_p(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    xa_be_leaf_sp_has_calls_blks(blks, 0, xa_air_v_nblks(blks))
}

pub fn xa_be_leaf_sp_has_calls_blks(blks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let blk = xa_air_v_blk_at(blks, b);
        let tm = xa_air_blk_term(blk);
        al_or(
            xa_be_leaf_sp_tcall_op_p(xa_air_term_op(tm).to_string()),
            || xa_be_leaf_sp_has_calls_is(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)))
        )
    })) {
        true
    } else {
        xa_be_leaf_sp_has_calls_blks(blks, al_wrap((b + 1)), nb)
    }
}

pub fn xa_be_leaf_sp_has_calls_is(is: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_be_leaf_sp_call_op_p((xa_air_inst_op(xa_air_v_inst_at(is, i))).to_string()))) {
        true
    } else {
        xa_be_leaf_sp_has_calls_is(is, al_wrap((i + 1)), n)
    }
}

/// True when AIR function fn contains at least one `ret` terminator.
pub fn xa_be_leaf_sp_has_ret_p(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    xa_be_leaf_sp_has_ret_blks(blks, 0, xa_air_v_nblks(blks))
}

pub fn xa_be_leaf_sp_has_ret_blks(blks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if ((xa_air_term_op(xa_air_blk_term(xa_air_v_blk_at(blks, b)))).to_string() == "ret") {
        true
    } else {
        xa_be_leaf_sp_has_ret_blks(blks, al_wrap((b + 1)), nb)
    }
}

/// Normalized numeric bitmask (0 when nil).
pub fn xa_be_leaf_sp_mask(x: Val) -> Val {
    if numberp(x) {
        x
    } else {
        0
    }
}

/// Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts).
pub fn xa_be_leaf_sp_val_tys(fn_: Val) -> Val {
    let m0 = xa_be_leaf_sp_param_tys(xa_air_fn_params(fn_), HashMap::new());
    let blks = xa_air_fn_blocks(fn_);
    xa_be_leaf_sp_blk_tys(blks, 0, xa_air_v_nblks(blks), m0)
}

pub fn xa_be_leaf_sp_param_tys(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_be_leaf_sp_param_tys(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), xa_air_v_param_type(head(ps)).to_string()))
    }
}

pub fn xa_be_leaf_sp_blk_tys(blks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let m1 = xa_be_leaf_sp_param_tys(xa_air_blk_params(blk), m);
        let is = xa_air_blk_insts(blk);
        xa_be_leaf_sp_blk_tys(blks, al_wrap((b + 1)), nb, xa_be_leaf_sp_inst_tys(is, 0, xa_air_v_ninsts(is), m1))
    }
}

pub fn xa_be_leaf_sp_inst_tys(is: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_leaf_sp_inst_tys(is, al_wrap((i + 1)), n, xa_be_leaf_sp_dst_tys(xa_air_inst_dsts(xa_air_v_inst_at(is, i)), m))
    }
}

pub fn xa_be_leaf_sp_dst_tys(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_be_leaf_sp_dst_tys(tail(ds), map_put(m, xa_air_v_dst_name(head(ds)), xa_air_v_dst_type(head(ds)).to_string()))
    }
}

/// AIR type string of operand o under val-type map vt, or "" when untyped/unsupported.
pub fn xa_be_leaf_sp_op_ty(o: Val, vt: Val) -> Val {
    if (!pairp(o)) {
        ""
    } else if al_eq(head(o), sym("var")) {
        if vt.contains_key(nth(1, o)) {
            vt.get(nth(1, o))
        } else {
            ""
        }
    } else if al_eq(head(o), sym("imm-i")) {
        "i64"
    } else if al_eq(head(o), sym("imm-f")) {
        "f64"
    } else if (al_eq(head(o), sym("imm-nil")) || al_eq(head(o), sym("imm-t"))) {
        "val"
    } else {
        ""
    }
}

/// True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type.
pub fn xa_be_leaf_sp_args_match_p(aops: Val, cparams: Val, vt: Val) -> Val {
    if (aops.is_none() && cparams.is_none()) {
        true
    } else if (aops.is_none() || cparams.is_none()) {
        None
    } else if (xa_be_leaf_sp_op_ty(head(aops), vt) == xa_air_v_param_type(head(cparams)).to_string()) {
        xa_be_leaf_sp_args_match_p(tail(aops), tail(cparams), vt)
    } else {
        None
    }
}

/// True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
/// single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
pub fn xa_be_leaf_sp_ty_list(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_sp_ty_list(tail(rs), cons(head(rs).to_string(), acc))
    }
}

pub fn xa_be_leaf_sp_dsts_match_rets_p(ds: Val, rs: Val) -> Val {
    if (ds.is_none() && rs.is_none()) {
        true
    } else if (ds.is_none() || rs.is_none()) {
        None
    } else if (xa_air_v_dst_type(head(ds)).to_string() == head(rs).to_string()) {
        xa_be_leaf_sp_dsts_match_rets_p(tail(ds), tail(rs))
    } else {
        None
    }
}

pub fn xa_be_leaf_sp_dsts_params(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_sp_dsts_params(tail(ds), cons(vec![xa_air_v_dst_name(head(ds)), xa_air_v_dst_type(head(ds)), None], acc))
    }
}

pub fn xa_be_leaf_sp_callee_ok_p(callee: Val, root_caps: Val, root_eff: Val) -> Val {
    let at = xa_air_fn_attrs(callee);
    let cc = xa_be_leaf_sp_mask(xa_air_fn_caps(callee));
    let ce = xa_be_leaf_sp_mask(xa_air_fn_effects(callee));
    let rs = xa_air_fn_rets(callee);
    let blks = xa_air_fn_blocks(callee);
    (
        pairp(rs) &&
        (
            (xa_air_v_nblks(blks) > 0) &&
            (
                (xa_be_x64_leaf_names(xa_air_fn_params(callee), None) == xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, 0)), None)) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "privileged"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "noguard"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "var-results"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
                                    (((cc & root_caps) == cc) && ((ce & root_eff) == ce))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil.
pub fn xa_be_leaf_sp_call_callee(ins: Val, fm: Val, vt: Val, rc: Val, re: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let cn = xa_be_leaf_sp_callee_name(as_);
    let cfn = (if (al_truthy(&(cn)) && fm.contains_key(cn)) { fm.get(cn) } else { None });
    if (al_truthy(&(cfn)) &&
        pairp(ds) &&
        al_truthy(&(xa_be_leaf_sp_callee_ok_p(cfn, rc, re))) &&
        al_truthy(&(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(cfn)))) &&
        al_truthy(&(xa_be_leaf_sp_args_match_p(tail(as_), xa_air_fn_params(cfn), vt)))) {
        cn
    } else {
        None
    }
}

/// Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil.
pub fn xa_be_leaf_sp_tcall_callee(tm: Val, fm: Val, vt: Val, rtys: Val, rc: Val, re: Val) -> Val {
    let as_ = xa_air_term_args(tm);
    let cn = xa_be_leaf_sp_callee_name(as_);
    let cfn = (if (al_truthy(&(cn)) && fm.contains_key(cn)) { fm.get(cn) } else { None });
    if (al_truthy(&(cfn)) &&
        (xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard")).is_none() &&
        al_truthy(&(xa_be_leaf_sp_callee_ok_p(cfn, rc, re))) &&
        (xa_be_leaf_sp_ty_list(xa_air_fn_rets(cfn), None) == rtys) &&
        al_truthy(&(xa_be_leaf_sp_args_match_p(tail(as_), xa_air_fn_params(cfn), vt)))) {
        cn
    } else {
        None
    }
}

/// Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
/// for function nm, or 'fail when its signature or block table is malformed.
pub fn xa_be_leaf_sp_mk_frame(nm: Val, fn_: Val) -> Val {
    let frets = xa_air_fn_rets(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blks);
    let bidx = if (pairp(frets) && (nb > 0)) {
        xa_be_leaf_iv_cfg_names(blks, 0, nb, HashMap::new())
    } else {
        sym("fail")
    };
    if al_eq(bidx, sym("fail")) {
        sym("fail")
    } else {
        vec![
            nm,
            fn_,
            blks,
            bidx,
            xa_be_leaf_sp_val_tys(fn_),
            xa_be_leaf_sp_ty_list(frets, None),
            vec![0],
            map_put(HashMap::new(), 0, true),
            HashMap::new(),
            None,
            None,
            None,
            0
        ]
    }
}

/// Clone frame fr with updated mutable scan fields.
pub fn xa_be_leaf_sp_fr_set(fr: Val, work: Val, seen: Val, rblks: Val, sites: Val, mr: Val, cb: Val, ci: Val) -> Val {
    vec![fr[0], fr[1], fr[2], fr[3], fr[4], fr[5], work, seen, rblks, sites, mr, cb, ci]
}

/// Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target.
pub fn xa_be_leaf_sp_enq_refs(rs: Val, bidx: Val, work: Val, seen: Val) -> Val {
    if rs.is_none() {
        cons(work, seen)
    } else if (!(bidx.contains_key(nth(1, head(rs))))) {
        sym("fail")
    } else {
        let idx = bidx.get(nth(1, head(rs)));
        if seen.contains_key(idx) {
            xa_be_leaf_sp_enq_refs(tail(rs), bidx, work, seen)
        } else {
            xa_be_leaf_sp_enq_refs(tail(rs), bidx, cons(idx, work), map_put(seen, idx, true))
        }
    }
}

/// Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
/// returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
/// `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
/// off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
pub fn xa_be_leaf_sp_dag(root_fn: Val, fn_map: Val) -> Val {
    let rnm = xa_air_fn_name(root_fn).to_string();
    let rrets = xa_air_fn_rets(root_fn);
    let rc = xa_be_leaf_sp_mask(xa_air_fn_caps(root_fn));
    let re = xa_be_leaf_sp_mask(xa_air_fn_effects(root_fn));
    let fm1 = map_put(fn_map, rnm, root_fn);
    let fr0 = if (pairp(rrets) && tail(rrets).is_none()) {
        xa_be_leaf_sp_mk_frame(rnm, root_fn)
    } else {
        sym("fail")
    };
    if al_eq(fr0, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_sp_dfs(vec![fr0], fm1, rc, re, map_put(HashMap::new(), rnm, true), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None)
    }
}

pub fn xa_be_leaf_sp_dfs(stk: Val, fm: Val, rc: Val, re: Val, grey: Val, black: Val, sm: Val, rm: Val, bm_r: Val, topo: Val) -> Val {
    if stk.is_none() {
        vec![reverse(topo), sm, rm, bm_r]
    } else {
        let fr = head(stk);
        let rest = tail(stk);
        let nm = fr[0];
        let blks = fr[2];
        let work = fr[6];
        let seen = fr[7];
        let rblks = fr[8];
        let sites = fr[9];
        let mr = fr[10];
        let cb = fr[11];
        let ci = fr[12];
        if cb.is_none() {
            if work.is_none() {
                xa_be_leaf_sp_dfs(rest, fm, rc, re, map_del(grey, nm), map_put(black, nm, true), map_put(sm, nm, reverse(sites)), map_put(rm, nm, mr), map_put(bm_r, nm, rblks), cons(nm, topo))
            } else {
                xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, tail(work), seen, rblks, sites, mr, head(work), 0), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
            }
        } else if (ci >= 0) {
            xa_be_leaf_sp_dfs_inst(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, ci, fm, rc, re, grey, black, sm, rm, bm_r, topo)
        } else {
            xa_be_leaf_sp_dfs_term(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, fm, rc, re, grey, black, sm, rm, bm_r, topo)
        }
    }
}

pub fn xa_be_leaf_sp_dfs_inst(stk: Val, fr: Val, rest: Val, blks: Val, work: Val, seen: Val, rblks: Val, sites: Val, mr: Val, cb: Val, ci: Val, fm: Val, rc: Val, re: Val, grey: Val, black: Val, sm: Val, rm: Val, bm_r: Val, topo: Val) -> Val {
    let is = xa_air_blk_insts(xa_air_v_blk_at(blks, cb));
    let n = xa_air_v_ninsts(is);
    if (ci >= n) {
        xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, -1), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
    } else {
        let ins = xa_air_v_inst_at(is, ci);
        let op = xa_air_inst_op(ins).to_string();
        if (!al_truthy(&(xa_be_leaf_sp_call_op_p(op)))) {
            xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, al_wrap((ci + 1))), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
        } else {
            let cn = xa_be_leaf_sp_call_callee(ins, fm, fr[4], rc, re);
            if (cn.is_none() || grey.contains_key(cn)) {
                sym("fail")
            } else if (!black.contains_key(cn)) {
                let nfr = xa_be_leaf_sp_mk_frame(cn, fm.get(cn));
                if al_eq(nfr, sym("fail")) {
                    sym("fail")
                } else {
                    xa_be_leaf_sp_dfs(cons(nfr, stk), fm, rc, re, map_put(grey, cn, true), black, sm, rm, bm_r, topo)
                }
            } else if al_truthy(&(rm.get(cn))) {
                xa_be_leaf_sp_dfs(cons(
                    xa_be_leaf_sp_fr_set(fr, work, seen, rblks, cons(cons(sym("call"), cn), sites), mr, cb, al_wrap((ci + 1))),
                    rest
                ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
            } else {
                xa_be_leaf_sp_dfs(cons(
                    xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, cons(sym("cut"), ci)), cons(cons(sym("call"), cn), sites), mr, None, 0),
                    rest
                ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
            }
        }
    }
}

pub fn xa_be_leaf_sp_dfs_term(stk: Val, fr: Val, rest: Val, blks: Val, work: Val, seen: Val, rblks: Val, sites: Val, mr: Val, cb: Val, fm: Val, rc: Val, re: Val, grey: Val, black: Val, sm: Val, rm: Val, bm_r: Val, topo: Val) -> Val {
    let tm = xa_air_blk_term(xa_air_v_blk_at(blks, cb));
    let op = xa_air_term_op(tm).to_string();
    if al_truthy(&(xa_be_leaf_sp_tcall_op_p(op))) {
        let cn = xa_be_leaf_sp_tcall_callee(tm, fm, fr[4], fr[5], rc, re);
        if (cn.is_none() || grey.contains_key(cn)) {
            sym("fail")
        } else if (!black.contains_key(cn)) {
            let nfr = xa_be_leaf_sp_mk_frame(cn, fm.get(cn));
            if al_eq(nfr, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_sp_dfs(cons(nfr, stk), fm, rc, re, map_put(grey, cn, true), black, sm, rm, bm_r, topo)
            }
        } else {
            xa_be_leaf_sp_dfs(cons(
                xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, sym("full")), cons(cons(sym("tail"), cn), sites), (if al_truthy(&(mr)) { mr } else { rm.get(cn) }), None, 0),
                rest
            ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["tailcall.clo", "tailcall.rt", "h.catch-ret"]))) {
        sym("fail")
    } else if (op == "ret") {
        xa_be_leaf_sp_dfs(cons(
            xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, sym("full")), sites, true, None, 0),
            rest
        ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
    } else {
        let enq = xa_be_leaf_sp_enq_refs(xa_be_leaf_iv_term_refs(tm), fr[3], work, seen);
        if al_eq(enq, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_sp_dfs(cons(
                xa_be_leaf_sp_fr_set(fr, head(enq), tail(enq), map_put(rblks, cb, sym("full")), sites, mr, None, 0),
                rest
            ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
        }
    }
}

/// Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`).
pub fn xa_be_leaf_sp_reach_counts(blks: Val, b: Val, nb: Val, rblks: Val, nb0: Val, ni0: Val) -> Val {
    if (b >= nb) {
        cons(nb0, ni0)
    } else if (!rblks.contains_key(b)) {
        xa_be_leaf_sp_reach_counts(blks, al_wrap((b + 1)), nb, rblks, nb0, ni0)
    } else {
        let st = rblks.get(b);
        let cnt = if al_eq(st, sym("full")) {
            xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, b)))
        } else {
            al_wrap((tail(st) + 1))
        };
        xa_be_leaf_sp_reach_counts(blks, al_wrap((b + 1)), nb, rblks, al_wrap((nb0 + 1)), al_wrap((ni0 + cnt)))
    }
}

/// Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
/// exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
/// stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
/// (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
pub fn xa_be_leaf_sp_size_ok_p(topo: Val, sm: Val, rm: Val, bm_r: Val, fm: Val) -> Val {
    xa_be_leaf_sp_size_dp(topo, sm, rm, bm_r, fm, HashMap::new(), HashMap::new())
}

pub fn xa_be_leaf_sp_size_dp(topo: Val, sm: Val, rm: Val, bm_r: Val, fm: Val, bm: Val, im: Val) -> Val {
    if topo.is_none() {
        true
    } else {
        let nm = head(topo);
        let fn_ = fm.get(nm);
        let blks = xa_air_fn_blocks(fn_);
        let rc = xa_be_leaf_sp_reach_counts(blks, 0, xa_air_v_nblks(blks), bm_r.get(nm), 0, 0);
        let tot = xa_be_leaf_sp_sum_sites(sm.get(nm), bm, im, rm, head(rc), tail(rc));
        if ((head(tot) > xa_be_leaf_ub_pre_max_blks()) || (tail(tot) > xa_be_leaf_ub_pre_max_insts())) {
            None
        } else {
            xa_be_leaf_sp_size_dp(tail(topo), sm, rm, bm_r, fm, map_put(bm, nm, head(tot)), map_put(im, nm, tail(tot)))
        }
    }
}

pub fn xa_be_leaf_sp_sum_sites(ss: Val, bm: Val, im: Val, rm: Val, nb: Val, ni: Val) -> Val {
    if ss.is_none() {
        cons(nb, ni)
    } else {
        let k = head(head(ss));
        let cn = tail(head(ss));
        let cb = bm.get(cn);
        let ci = im.get(cn);
        let chr = rm.get(cn);
        if al_eq(k, sym("call")) {
            xa_be_leaf_sp_sum_sites(tail(ss), bm, im, rm, al_wrap((nb + al_wrap((cb + (if al_truthy(&(chr)) { 1 } else { 0 }))))), al_wrap((al_wrap((ni - 1)) + ci)))
        } else {
            xa_be_leaf_sp_sum_sites(tail(ss), bm, im, rm, al_wrap((nb + cb)), al_wrap((ni + ci)))
        }
    }
}

/// Collect all existing block names and SSA names across every function in topo.
pub fn xa_be_leaf_sp_all_names(topo: Val, fm: Val, acc: Val) -> Val {
    if topo.is_none() {
        acc
    } else {
        xa_be_leaf_sp_all_names(tail(topo), fm, xa_be_leaf_sp_fn_names(fm.get(head(topo)), acc))
    }
}

pub fn xa_be_leaf_sp_fn_names(fn_: Val, acc: Val) -> Val {
    let a1 = xa_rev_prepend(xa_be_x64_leaf_names(xa_air_fn_params(fn_), None), acc);
    let blks = xa_air_fn_blocks(fn_);
    xa_be_leaf_sp_blk_names(blks, 0, xa_air_v_nblks(blks), a1)
}

pub fn xa_be_leaf_sp_blk_names(blks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let a1 = cons(xa_air_blk_name(blk), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_blk_params(blk), None), acc));
        let is = xa_air_blk_insts(blk);
        xa_be_leaf_sp_blk_names(blks, al_wrap((b + 1)), nb, xa_be_leaf_sp_inst_names(is, 0, xa_air_v_ninsts(is), a1))
    }
}

pub fn xa_be_leaf_sp_inst_names(is: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_leaf_sp_inst_names(is, al_wrap((i + 1)), n, xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(xa_air_v_inst_at(is, i)), None), acc))
    }
}

/// True when no name of names starts with prefix pfx.
pub fn xa_be_leaf_sp_pfx_free_p(pfx: Val, names: Val) -> Val {
    if names.is_none() {
        true
    } else if (stringp(head(names)) &&
        (head(names).len() >= pfx.len()) &&
        al_truthy(&(string_eq_at(head(names), 0, pfx)))) {
        None
    } else {
        xa_be_leaf_sp_pfx_free_p(pfx, tail(names))
    }
}

/// Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
/// counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
pub fn xa_be_leaf_sp_next_pfx(k: Val, used: Val) -> Val {
    let pfx = concat("_li", k.to_string(), "_");
    let jpfx = concat("_lj", k.to_string(), "_");
    if (al_truthy(&(xa_be_leaf_sp_pfx_free_p(pfx, used))) &&
        al_truthy(&(xa_be_leaf_sp_pfx_free_p(jpfx, used)))) {
        vec![pfx, concat(jpfx, "join"), al_wrap((k + 1))]
    } else {
        xa_be_leaf_sp_next_pfx(al_wrap((k + 1)), used)
    }
}

/// Rename a `blk-ref` operand with prefix pfx.
pub fn xa_be_leaf_sp_ren_bref(o: Val, pfx: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
        vec![sym("blk-ref"), concat(pfx, nth(1, o)), xa_be_leaf_sp_ren_ops(nth(2, o), pfx, None)]
    } else {
        o
    }
}

/// Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
/// immediates, symbols, types, facts, and data labels verbatim).
pub fn xa_be_leaf_sp_ren_op(o: Val, pfx: Val) -> Val {
    if (!pairp(o)) {
        o
    } else if al_eq(head(o), sym("var")) {
        vec![sym("var"), concat(pfx, nth(1, o))]
    } else if al_eq(head(o), sym("blk-ref")) {
        xa_be_leaf_sp_ren_bref(o, pfx)
    } else if al_eq(head(o), sym("sw-arm")) {
        vec![sym("sw-arm"), nth(1, o), xa_be_leaf_sp_ren_bref(nth(2, o), pfx)]
    } else {
        o
    }
}

pub fn xa_be_leaf_sp_ren_ops(os: Val, pfx: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_sp_ren_ops(tail(os), pfx, cons(xa_be_leaf_sp_ren_op(head(os), pfx), acc))
    }
}

/// Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts).
pub fn xa_be_leaf_sp_ren_params(ps: Val, pfx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_sp_ren_params(tail(ps), pfx, cons(vec![concat(pfx, xa_air_v_param_name(head(ps))), xa_air_v_param_type(head(ps)), None], acc))
    }
}

/// Rename instruction destinations with prefix pfx.
pub fn xa_be_leaf_sp_ren_dsts(ds: Val, pfx: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_sp_ren_dsts(tail(ds), pfx, cons(vec![concat(pfx, xa_air_v_dst_name(head(ds))), xa_air_v_dst_type(head(ds))], acc))
    }
}

/// Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs).
pub fn xa_be_leaf_sp_ren_insts(is: Val, i: Val, n: Val, pfx: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(is, i);
        xa_be_leaf_sp_ren_insts(is, al_wrap((i + 1)), n, pfx, cons(
            xa_air_mk_inst(
                xa_be_leaf_sp_ren_dsts(xa_air_inst_dsts(ins), pfx, None),
                xa_air_inst_op(ins),
                xa_be_leaf_sp_ren_ops(xa_air_inst_args(ins), pfx, None),
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
/// `(jump join-blk (rename v))`.
pub fn xa_be_leaf_sp_ren_term(tm: Val, pfx: Val, join_blk: Val) -> Val {
    let op = xa_air_term_op(tm).to_string();
    let ta = xa_air_term_args(tm);
    if (stringp(join_blk) && (op == "ret")) {
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), join_blk, xa_be_leaf_sp_ren_ops(ta, pfx, None)]],
            xa_air_term_src(tm),
            None
        )
    } else {
        xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_sp_ren_ops(ta, pfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    }
}

/// Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
/// tail splice, string for non-tail splice).
pub fn xa_be_leaf_sp_clone_callee(callee: Val, pfx: Val, join_blk: Val) -> Val {
    let blks = xa_air_fn_blocks(callee);
    xa_be_leaf_sp_clone_blks(blks, 0, xa_air_v_nblks(blks), pfx, join_blk, None)
}

pub fn xa_be_leaf_sp_clone_blks(blks: Val, b: Val, nb: Val, pfx: Val, join_blk: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let is = xa_air_blk_insts(blk);
        xa_be_leaf_sp_clone_blks(blks, al_wrap((b + 1)), nb, pfx, join_blk, cons(
            xa_be_leaf_rb_mk(
                concat(pfx, xa_air_blk_name(blk)),
                xa_be_leaf_sp_ren_params(xa_air_blk_params(blk), pfx, None),
                xa_be_leaf_sp_ren_insts(is, 0, xa_air_v_ninsts(is), pfx, None),
                xa_be_leaf_sp_ren_term(xa_air_blk_term(blk), pfx, join_blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil.
pub fn xa_be_leaf_sp_split_call(is: Val, pre: Val) -> Val {
    if is.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_sp_call_op_p(xa_air_inst_op(head(is)).to_string()))) {
        vec![reverse(pre), head(is), tail(is)]
    } else {
        xa_be_leaf_sp_split_call(tail(is), cons(head(is), pre))
    }
}

/// Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
/// truncating any block cut by a non-returning call right after that call instruction.
pub fn xa_be_leaf_sp_reach_rbs_of(fn_: Val, rblks: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    xa_be_leaf_sp_reach_rbs_loop(blks, 0, xa_air_v_nblks(blks), rblks, None)
}

pub fn xa_be_leaf_sp_reach_rbs_loop(blks: Val, b: Val, nb: Val, rblks: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else if (!rblks.contains_key(b)) {
        xa_be_leaf_sp_reach_rbs_loop(blks, al_wrap((b + 1)), nb, rblks, acc)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let is = xa_air_blk_insts(blk);
        let st = rblks.get(b);
        let lim = (if al_eq(st, sym("full")) { xa_air_v_ninsts(is) } else { al_wrap((tail(st) + 1)) });
        xa_be_leaf_sp_reach_rbs_loop(blks, al_wrap((b + 1)), nb, rblks, cons(
            xa_be_leaf_rb_mk(
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_be_leaf_rw_insts_list(is, 0, lim, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
/// `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
pub fn xa_be_leaf_sp_inline_fn(caller: Val, rblks: Val, smap: Val, used: Val, k: Val) -> Val {
    let res = xa_be_leaf_sp_scan_blks(xa_be_leaf_sp_reach_rbs_of(caller, rblks), smap, used, k, None, None);
    let f1 = xa_be_leaf_sp_build_fn(caller, nth(0, res));
    if al_truthy(&(xa_be_leaf_sp_verify(caller, f1, nth(2, res)))) {
        vec![f1, nth(1, res), nth(2, res)]
    } else {
        sym("fail")
    }
}

/// Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
/// one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
pub fn xa_be_leaf_sp_scan_blks(wl: Val, smap: Val, used: Val, k: Val, out: Val, recs: Val) -> Val {
    if wl.is_none() {
        vec![reverse(out), k, reverse(recs)]
    } else {
        let b = head(wl);
        let rest = tail(wl);
        let sp = xa_be_leaf_sp_split_call(xa_be_leaf_rb_insts(b), None);
        if (!sp.is_none()) {
            let ci = nth(1, sp);
            let as_ = xa_air_inst_args(ci);
            let ds = xa_air_inst_dsts(ci);
            let cn = xa_be_leaf_sp_callee_name(as_);
            let cfn = smap.get(cn);
            let e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), 0));
            let pk = xa_be_leaf_sp_next_pfx(k, used);
            let pfx = nth(0, pk);
            let k1 = nth(2, pk);
            let hr = xa_be_leaf_sp_has_ret_p(cfn);
            let jn = (if al_truthy(&(hr)) { nth(1, pk) } else { None });
            let top = xa_be_leaf_rb_mk(
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                nth(0, sp),
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), concat(pfx, e0), tail(as_)]],
                    xa_air_inst_src(ci),
                    None
                ),
                xa_be_leaf_rb_attrs(b)
            );
            let cln = xa_be_leaf_sp_clone_callee(cfn, pfx, jn);
            let jb = if al_truthy(&(hr)) {
                xa_be_leaf_rb_mk(
                    jn,
                    xa_be_leaf_sp_dsts_params(ds, None),
                    nth(2, sp),
                    xa_be_leaf_rb_term(b),
                    (if al_truthy(&(xa_be_leaf_rw_cold_p(b))) { vec!["cold"] } else { None })
                )
            } else {
                None
            };
            let rec = vec![
                pfx,
                cfn,
                xa_be_leaf_rb_name(b),
                tail(as_),
                (if al_truthy(&(hr)) { jn } else { sym("no-ret") })
            ];
            xa_be_leaf_sp_scan_blks((if al_truthy(&(hr)) { cons(jb, rest) } else { rest }), smap, used, k1, xa_rev_prepend(cln, cons(top, out)), cons(rec, recs))
        } else if al_truthy(&(xa_be_leaf_sp_tcall_op_p(xa_be_leaf_rw_top(b)))) {
            let tm = xa_be_leaf_rb_term(b);
            let as_ = xa_air_term_args(tm);
            let cn = xa_be_leaf_sp_callee_name(as_);
            let cfn = smap.get(cn);
            let e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), 0));
            let pk = xa_be_leaf_sp_next_pfx(k, used);
            let pfx = nth(0, pk);
            let k1 = nth(2, pk);
            let top = xa_be_leaf_rb_mk(
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                xa_be_leaf_rb_insts(b),
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), concat(pfx, e0), tail(as_)]],
                    xa_air_term_src(tm),
                    None
                ),
                xa_be_leaf_rb_attrs(b)
            );
            let cln = xa_be_leaf_sp_clone_callee(cfn, pfx, None);
            let rec = vec![pfx, cfn, xa_be_leaf_rb_name(b), tail(as_), None];
            xa_be_leaf_sp_scan_blks(rest, smap, used, k1, xa_rev_prepend(cln, cons(top, out)), cons(rec, recs))
        } else {
            xa_be_leaf_sp_scan_blks(rest, smap, used, k, cons(b, out), recs)
        }
    }
}

/// Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim).
pub fn xa_be_leaf_sp_build_fn(caller: Val, rbs: Val) -> Val {
    let bv = xa_air_list_to_vec(xa_be_leaf_sp_mk_blks(rbs, 0, None));
    let f0 = xa_air_mk_fn(
        xa_air_fn_name(caller),
        xa_air_fn_params(caller),
        xa_air_fn_rets(caller),
        xa_air_fn_effects(caller),
        xa_air_fn_caps(caller),
        bv,
        None,
        None,
        None,
        xa_air_fn_attrs(caller)
    );
    xa_air_opt_rebuild_fn(f0, bv)
}

pub fn xa_be_leaf_sp_mk_blks(rbs: Val, i: Val, acc: Val) -> Val {
    if rbs.is_none() {
        reverse(acc)
    } else {
        let b = head(rbs);
        xa_be_leaf_sp_mk_blks(tail(rbs), al_wrap((i + 1)), cons(
            xa_air_mk_blk(
                i,
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                xa_air_list_to_vec(xa_be_leaf_rb_insts(b)),
                xa_be_leaf_rb_term(b),
                xa_be_leaf_rb_attrs(b)
            ),
            acc
        ))
    }
}

/// Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs).
pub fn xa_be_leaf_sp_insts_eq_p(iv: Val, es: Val) -> Val {
    xa_be_leaf_sp_insts_eq_loop(iv, 0, xa_air_v_ninsts(iv), es)
}

pub fn xa_be_leaf_sp_insts_eq_loop(iv: Val, i: Val, n: Val, es: Val) -> Val {
    if (i >= n) {
        es.is_none()
    } else if es.is_none() {
        None
    } else if (xa_be_leaf_ub_inst_key(xa_air_v_inst_at(iv, i)) == xa_be_leaf_ub_inst_key(head(es))) {
        xa_be_leaf_sp_insts_eq_loop(iv, al_wrap((i + 1)), n, tail(es))
    } else {
        None
    }
}

/// Exact equality of two raw AIR terminators (op, args, attrs).
pub fn xa_be_leaf_sp_raw_term_eq_p(a: Val, b: Val) -> Val {
    (
        (xa_air_term_op(a).to_string() == xa_air_term_op(b).to_string()) &&
        ((xa_air_term_args(a) == xa_air_term_args(b)) && (xa_air_term_attrs(a) == xa_air_term_attrs(b)))
    )
}

/// Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
/// zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
/// correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
/// independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
/// blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
pub fn xa_be_leaf_sp_verify(caller: Val, f: Val, recs: Val) -> Val {
    let hdr_ok = if (xa_air_fn_name(f).to_string() == xa_air_fn_name(caller).to_string()) {
        if (xa_air_fn_params(f) == xa_air_fn_params(caller)) {
            if (xa_air_fn_rets(f) == xa_air_fn_rets(caller)) {
                if (xa_air_fn_effects(f) == xa_air_fn_effects(caller)) {
                    if (xa_air_fn_caps(f) == xa_air_fn_caps(caller)) {
                        if (xa_air_fn_attrs(f) == xa_air_fn_attrs(caller)) {
                            if al_truthy(&(xa_be_leaf_ub_pre_size_ok_p(f))) {
                                (!al_truthy(&(xa_be_leaf_fn_has_calls_p(f))))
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
    let cfg = (if al_truthy(&(hdr_ok)) { xa_be_leaf_iv_cfg(f) } else { sym("fail") });
    if al_eq(cfg, sym("fail")) {
        None
    } else {
        let fblks = xa_air_fn_blocks(f);
        let nf = xa_air_v_nblks(fblks);
        let cblks = xa_air_fn_blocks(caller);
        let rpo = xa_be_leaf_iv_rpo(cfg);
        let pos = xa_be_leaf_iv_rpo_pos(rpo, 0, HashMap::new());
        let idom = xa_be_leaf_iv_idom(cfg, rpo, pos);
        let bm = xa_be_leaf_ub_blk_index(fblks, 0, HashMap::new());
        let rv = if ((nf > 0) &&
                (xa_air_v_nblks(cblks) > 0) &&
                (xa_list_len(rpo) == nf) &&
                (xa_air_blk_name(xa_air_v_blk_at(fblks, 0)) == xa_air_blk_name(xa_air_v_blk_at(cblks, 0))) &&
                al_truthy(&(xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom)))) {
            xa_be_leaf_sp_verify_recs(recs, bm, HashMap::new(), HashMap::new(), HashMap::new())
        } else {
            sym("fail")
        };
        if al_eq(rv, sym("fail")) {
            None
        } else {
            xa_be_leaf_sp_verify_caller(caller, f, bm, nth(0, rv), nth(1, rv), nf)
        }
    }
}

/// Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
/// call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
/// MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
pub fn xa_be_leaf_sp_verify_recs(recs: Val, bm: Val, rmap: Val, pfxs: Val, cseen: Val) -> Val {
    if recs.is_none() {
        vec![rmap, cseen]
    } else {
        let rec = head(recs);
        let pfx = nth(0, rec);
        let callee = nth(1, rec);
        let cblk = nth(2, rec);
        let cargs = nth(3, rec);
        let cont = nth(4, rec);
        if ((!stringp(pfx)) ||
            (!stringp(cblk)) ||
            pfxs.contains_key(pfx) ||
            rmap.contains_key(cblk) ||
            (!bm.contains_key(cblk)) ||
            al_truthy(&(xa_be_leaf_fn_has_calls_p(callee)))) {
            sym("fail")
        } else {
            let ccfg = xa_be_leaf_iv_cfg(callee);
            let cblks = xa_air_fn_blocks(callee);
            let nc = xa_air_v_nblks(cblks);
            let hr = (if al_eq(ccfg, sym("fail")) { None } else { xa_be_leaf_sp_has_ret_p(callee) });
            let cont_ok = (if cont.is_none() { true } else { (if al_eq(cont, sym("no-ret")) { (!al_truthy(&(hr))) } else { (if stringp(cont) { (if al_truthy(&(hr)) { bm.contains_key(cont) } else { None }) } else { None }) }) });
            let e0 = (if (nc > 0) { xa_air_blk_name(xa_air_v_blk_at(cblks, 0)) } else { None });
            let ctm = xa_air_blk_term(bm.get(cblk));
            let entry_ok = if (!(al_eq(ccfg, sym("fail")))) {
                if (nc > 0) {
                    if (xa_list_len(xa_be_leaf_iv_rpo(ccfg)) == nc) {
                        if al_truthy(&(cont_ok)) {
                            (
                                (xa_air_term_op(ctm).to_string() == "jump") &&
                                (
                                    (xa_air_term_args(ctm) == vec![vec![sym("blk-ref"), concat(pfx, e0), cargs]]) &&
                                    xa_air_term_attrs(ctm).is_none()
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
            let cseen1 = if al_truthy(&(entry_ok)) {
                xa_be_leaf_sp_verify_cblks(cblks, 0, nc, pfx, cont, bm, cseen)
            } else {
                sym("fail")
            };
            if al_eq(cseen1, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_sp_verify_recs(tail(recs), bm, map_put(rmap, cblk, rec), map_put(pfxs, pfx, true), cseen1)
            }
        }
    }
}

pub fn xa_be_leaf_sp_verify_cblks(cblks: Val, b: Val, nb: Val, pfx: Val, cont: Val, bm: Val, cseen: Val) -> Val {
    if (b >= nb) {
        cseen
    } else {
        let ob = xa_air_v_blk_at(cblks, b);
        let sn = concat(pfx, xa_air_blk_name(ob));
        let ois = xa_air_blk_insts(ob);
        let sb = (if (bm.contains_key(sn) && (!cseen.contains_key(sn))) { bm.get(sn) } else { None });
        if (al_truthy(&(sb)) &&
            (xa_air_blk_params(sb) == xa_be_leaf_sp_ren_params(xa_air_blk_params(ob), pfx, None)) &&
            al_truthy(&(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(sb), xa_be_leaf_sp_ren_insts(ois, 0, xa_air_v_ninsts(ois), pfx, None)))) &&
            al_truthy(&(xa_be_leaf_sp_term_eq_p(xa_air_blk_term(ob), xa_air_blk_term(sb), pfx, cont)))) {
            xa_be_leaf_sp_verify_cblks(cblks, al_wrap((b + 1)), nb, pfx, cont, bm, map_put(cseen, sn, true))
        } else {
            sym("fail")
        }
    }
}

pub fn xa_be_leaf_sp_term_eq_p(ot: Val, st: Val, pfx: Val, cont: Val) -> Val {
    let oop = xa_air_term_op(ot).to_string();
    let sop = xa_air_term_op(st).to_string();
    if (oop == "ret") {
        if cont.is_none() {
            (
                (sop == "ret") &&
                (
                    (xa_air_term_args(st) == xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None)) &&
                    (xa_air_term_attrs(st) == xa_air_term_attrs(ot))
                )
            )
        } else if stringp(cont) {
            (
                (sop == "jump") &&
                (
                    (xa_air_term_args(st) == vec![vec![sym("blk-ref"), cont, xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None)]]) &&
                    xa_air_term_attrs(st).is_none()
                )
            )
        } else {
            None
        }
    } else {
        (
            (oop == sop) &&
            (
                (xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None) == xa_air_term_args(st)) &&
                (xa_air_term_attrs(ot) == xa_air_term_attrs(st))
            )
        )
    }
}

/// Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
/// block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
/// must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
pub fn xa_be_leaf_sp_verify_caller(caller: Val, f: Val, bm: Val, rmap: Val, cseen: Val, nf: Val) -> Val {
    let cblks = xa_air_fn_blocks(caller);
    let obm = xa_be_leaf_ub_blk_index(cblks, 0, HashMap::new());
    let e0 = xa_air_blk_name(xa_air_v_blk_at(cblks, 0));
    xa_be_leaf_sp_verify_cwalk(vec![e0], map_put(HashMap::new(), e0, true), obm, bm, rmap, cseen, cseen, HashMap::new(), nf)
}

pub fn xa_be_leaf_sp_verify_cwalk(wl: Val, vis: Val, obm: Val, bm: Val, rmap: Val, cseen: Val, exp: Val, urecs: Val, nf: Val) -> Val {
    if wl.is_none() {
        ((urecs.len() == rmap.len()) && (exp.len() == nf))
    } else {
        let bn = head(wl);
        let rest = tail(wl);
        if ((!obm.contains_key(bn)) ||
            (!bm.contains_key(bn)) ||
            cseen.contains_key(bn) ||
            exp.contains_key(bn)) {
            None
        } else {
            let ob = obm.get(bn);
            let sb = bm.get(bn);
            let ois = xa_air_blk_insts(ob);
            if (!(xa_air_blk_params(sb) == xa_air_blk_params(ob))) {
                None
            } else {
                let r = xa_be_leaf_sp_verify_blk_chain(bn, sb, xa_be_leaf_rw_insts_list(ois, 0, xa_air_v_ninsts(ois), None), xa_air_blk_term(ob), bm, rmap, map_put(exp, bn, true), urecs);
                if al_eq(r, sym("fail")) {
                    None
                } else {
                    let enq = xa_be_leaf_sp_enq_names(nth(2, r), rest, vis);
                    xa_be_leaf_sp_verify_cwalk(head(enq), tail(enq), obm, bm, rmap, cseen, nth(0, r), nth(1, r), nf)
                }
            }
        }
    }
}

pub fn xa_be_leaf_sp_verify_blk_chain(cn: Val, cb: Val, ois: Val, otm: Val, bm: Val, rmap: Val, exp: Val, urecs: Val) -> Val {
    let sp = xa_be_leaf_sp_split_call(ois, None);
    if (!sp.is_none()) {
        let pre = nth(0, sp);
        let ci = nth(1, sp);
        let post = nth(2, sp);
        let as_ = xa_air_inst_args(ci);
        let ds = xa_air_inst_dsts(ci);
        let rec = (if (rmap.contains_key(cn) && (!urecs.contains_key(cn))) { rmap.get(cn) } else { None });
        if (rec.is_none() ||
            (!(al_truthy(&(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), pre))))) ||
            (!pairp(ds)) ||
            (!(al_truthy(&(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(nth(1, rec))))))) ||
            (!(xa_be_leaf_sp_callee_name(as_) == (xa_air_fn_name(nth(1, rec))).to_string())) ||
            (!(tail(as_) == nth(3, rec))) ||
            (nth(4, rec)).is_none()) {
            sym("fail")
        } else {
            let cont = nth(4, rec);
            let urecs1 = map_put(urecs, cn, true);
            if al_eq(cont, sym("no-ret")) {
                vec![exp, urecs1, None]
            } else if ((!stringp(cont)) || (!bm.contains_key(cont)) || exp.contains_key(cont)) {
                sym("fail")
            } else {
                let jb = bm.get(cont);
                if (!(xa_air_blk_params(jb) == xa_be_leaf_sp_dsts_params(ds, None))) {
                    sym("fail")
                } else {
                    xa_be_leaf_sp_verify_blk_chain(cont, jb, post, otm, bm, rmap, map_put(exp, cont, true), urecs1)
                }
            }
        }
    } else {
        let oop = xa_air_term_op(otm).to_string();
        if (!(al_truthy(&(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), ois))))) {
            sym("fail")
        } else if al_truthy(&(xa_be_leaf_sp_tcall_op_p(oop))) {
            let rec = (if (rmap.contains_key(cn) && (!urecs.contains_key(cn))) { rmap.get(cn) } else { None });
            let as_ = xa_air_term_args(otm);
            if (al_truthy(&(rec)) &&
                (nth(4, rec)).is_none() &&
                (xa_be_leaf_sp_callee_name(as_) == (xa_air_fn_name(nth(1, rec))).to_string()) &&
                (tail(as_) == nth(3, rec))) {
                vec![exp, map_put(urecs, cn, true), None]
            } else {
                sym("fail")
            }
        } else if (rmap.contains_key(cn) ||
            (!(al_truthy(&(xa_be_leaf_sp_raw_term_eq_p(otm, xa_air_blk_term(cb))))))) {
            sym("fail")
        } else {
            vec![exp, urecs, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(otm), None)]
        }
    }
}

pub fn xa_be_leaf_sp_enq_names(ns: Val, wl: Val, vis: Val) -> Val {
    if ns.is_none() {
        cons(wl, vis)
    } else if vis.contains_key(head(ns)) {
        xa_be_leaf_sp_enq_names(tail(ns), wl, vis)
    } else {
        xa_be_leaf_sp_enq_names(tail(ns), cons(head(ns), wl), map_put(vis, head(ns), true))
    }
}

/// Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
/// 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
/// decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
pub fn xa_be_leaf_splice_helpers(fn_: Val, fn_map: Val) -> Val {
    if (!al_truthy(&(xa_be_leaf_fn_has_calls_p(fn_)))) {
        fn_
    } else if fn_map.is_none() {
        None
    } else {
        let dag = xa_be_leaf_sp_dag(fn_, fn_map);
        if al_eq(dag, sym("fail")) {
            None
        } else {
            let topo = nth(0, dag);
            let sm = nth(1, dag);
            let rm = nth(2, dag);
            let bm_r = nth(3, dag);
            let fm = map_put(fn_map, xa_air_fn_name(fn_).to_string(), fn_);
            if (!(al_truthy(&(xa_be_leaf_sp_size_ok_p(topo, sm, rm, bm_r, fm))))) {
                None
            } else {
                let smap = xa_be_leaf_sp_topo_loop(topo, sm, bm_r, fm, xa_be_leaf_sp_all_names(topo, fm, None), 0, HashMap::new());
                if al_eq(smap, sym("fail")) {
                    None
                } else {
                    smap.get(xa_air_fn_name(fn_).to_string())
                }
            }
        }
    }
}

/// Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
/// (already call-free and reachable-pruned in `smap`), and verifying every step.
pub fn xa_be_leaf_sp_topo_loop(topo: Val, sm: Val, bm_r: Val, fm: Val, used: Val, k: Val, smap: Val) -> Val {
    if topo.is_none() {
        smap
    } else {
        let nm = head(topo);
        let f = fm.get(nm);
        let ss = sm.get(nm);
        let rblks = bm_r.get(nm);
        if ss.is_none() {
            if (rblks.len() < xa_air_v_nblks(xa_air_fn_blocks(f))) {
                let f1 = xa_be_leaf_sp_build_fn(f, xa_be_leaf_sp_reach_rbs_of(f, rblks));
                if al_truthy(&(xa_be_leaf_sp_verify(f, f1, None))) {
                    xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, k, map_put(smap, nm, f1))
                } else {
                    sym("fail")
                }
            } else {
                xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, k, map_put(smap, nm, f))
            }
        } else {
            let r = xa_be_leaf_sp_inline_fn(f, rblks, smap, used, k);
            if al_eq(r, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, nth(1, r), map_put(smap, nm, nth(0, r)))
            }
        }
    }
}

