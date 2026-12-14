# [Alien pure view (python) | 70 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`).
def xa_be_leaf_idx_fn_map(idx):
    if (idx is None):
        return {}
    else:
        return xa_be_leaf_idx_fn_map_ks(idx, map_keys(idx), {})

def xa_be_leaf_idx_fn_map_ks(idx, ks, acc):
    if (ks is None):
        return acc
    else:
        hit = idx.get(head(ks))
        return xa_be_leaf_idx_fn_map_ks(idx, tail(ks), (
            map_put(acc, str(xa_air_fn_name(head(hit))), head(hit))
            if (pairp(hit) and (not (head(hit) is None)))
            else acc
        ))

# True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`).
def xa_be_leaf_sp_call_op_p(op):
    return (al_equal(op, "call") or al_equal(op, "call.u"))

def xa_be_leaf_sp_tcall_op_p(op):
    return (al_equal(op, "tailcall") or al_equal(op, "tailcall.u"))

# Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil.
def xa_be_leaf_sp_callee_name(args):
    if (pairp(args) and pairp(head(args)) and al_eq(head(head(args)), sym("imm-sym"))):
        return str(nth(1, head(args)))
    else:
        return None

# Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`.
def xa_be_leaf_fn_has_calls_p(fn):
    blks = xa_air_fn_blocks(fn)
    return xa_be_leaf_sp_has_calls_blks(blks, 0, xa_air_v_nblks(blks))

def xa_be_leaf_sp_has_calls_blks(blks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda blk:
            (
                lambda tm:
                    al_or(
                        xa_be_leaf_sp_tcall_op_p(str(xa_air_term_op(tm))),
                        lambda: xa_be_leaf_sp_has_calls_is(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)))
                    )
            )(xa_air_blk_term(blk))
    )(xa_air_v_blk_at(blks, b))):
        return True
    else:
        return xa_be_leaf_sp_has_calls_blks(blks, al_wrap((b + 1)), nb)

def xa_be_leaf_sp_has_calls_is(is_, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_be_leaf_sp_call_op_p(str(xa_air_inst_op(xa_air_v_inst_at(is_, i))))):
        return True
    else:
        return xa_be_leaf_sp_has_calls_is(is_, al_wrap((i + 1)), n)

# True when AIR function fn contains at least one `ret` terminator.
def xa_be_leaf_sp_has_ret_p(fn):
    blks = xa_air_fn_blocks(fn)
    return xa_be_leaf_sp_has_ret_blks(blks, 0, xa_air_v_nblks(blks))

def xa_be_leaf_sp_has_ret_blks(blks, b, nb):
    if (b >= nb):
        return None
    elif al_equal(str(xa_air_term_op(xa_air_blk_term(xa_air_v_blk_at(blks, b)))), "ret"):
        return True
    else:
        return xa_be_leaf_sp_has_ret_blks(blks, al_wrap((b + 1)), nb)

# Normalized numeric bitmask (0 when nil).
def xa_be_leaf_sp_mask(x):
    if numberp(x):
        return x
    else:
        return 0

# Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts).
def xa_be_leaf_sp_val_tys(fn):
    m0 = xa_be_leaf_sp_param_tys(xa_air_fn_params(fn), {})
    blks = xa_air_fn_blocks(fn)
    return xa_be_leaf_sp_blk_tys(blks, 0, xa_air_v_nblks(blks), m0)

def xa_be_leaf_sp_param_tys(ps, m):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_sp_param_tys(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), str(xa_air_v_param_type(head(ps)))))

def xa_be_leaf_sp_blk_tys(blks, b, nb, m):
    if (b >= nb):
        return m
    else:
        blk = xa_air_v_blk_at(blks, b)
        m1 = xa_be_leaf_sp_param_tys(xa_air_blk_params(blk), m)
        is_ = xa_air_blk_insts(blk)
        return xa_be_leaf_sp_blk_tys(blks, al_wrap((b + 1)), nb, xa_be_leaf_sp_inst_tys(is_, 0, xa_air_v_ninsts(is_), m1))

def xa_be_leaf_sp_inst_tys(is_, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_leaf_sp_inst_tys(is_, al_wrap((i + 1)), n, xa_be_leaf_sp_dst_tys(xa_air_inst_dsts(xa_air_v_inst_at(is_, i)), m))

def xa_be_leaf_sp_dst_tys(ds, m):
    if (ds is None):
        return m
    else:
        return xa_be_leaf_sp_dst_tys(tail(ds), map_put(m, xa_air_v_dst_name(head(ds)), str(xa_air_v_dst_type(head(ds)))))

# AIR type string of operand o under val-type map vt, or "" when untyped/unsupported.
def xa_be_leaf_sp_op_ty(o, vt):
    if (not pairp(o)):
        return ""
    elif al_eq(head(o), sym("var")):
        if (nth(1, o) in vt):
            return vt.get(nth(1, o))
        else:
            return ""
    elif al_eq(head(o), sym("imm-i")):
        return "i64"
    elif al_eq(head(o), sym("imm-f")):
        return "f64"
    elif (al_eq(head(o), sym("imm-nil")) or al_eq(head(o), sym("imm-t"))):
        return "val"
    else:
        return ""

# True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type.
def xa_be_leaf_sp_args_match_p(aops, cparams, vt):
    if ((aops is None) and (cparams is None)):
        return True
    elif ((aops is None) or (cparams is None)):
        return None
    elif al_equal(xa_be_leaf_sp_op_ty(head(aops), vt), str(xa_air_v_param_type(head(cparams)))):
        return xa_be_leaf_sp_args_match_p(tail(aops), tail(cparams), vt)
    else:
        return None

# True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
# single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
def xa_be_leaf_sp_ty_list(rs, acc):
    if (rs is None):
        return reverse(acc)
    else:
        return xa_be_leaf_sp_ty_list(tail(rs), cons(str(head(rs)), acc))

def xa_be_leaf_sp_dsts_match_rets_p(ds, rs):
    if ((ds is None) and (rs is None)):
        return True
    elif ((ds is None) or (rs is None)):
        return None
    elif al_equal(str(xa_air_v_dst_type(head(ds))), str(head(rs))):
        return xa_be_leaf_sp_dsts_match_rets_p(tail(ds), tail(rs))
    else:
        return None

def xa_be_leaf_sp_dsts_params(ds, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xa_be_leaf_sp_dsts_params(tail(ds), cons([xa_air_v_dst_name(head(ds)), xa_air_v_dst_type(head(ds)), None], acc))

def xa_be_leaf_sp_callee_ok_p(callee, root_caps, root_eff):
    at = xa_air_fn_attrs(callee)
    cc = xa_be_leaf_sp_mask(xa_air_fn_caps(callee))
    ce = xa_be_leaf_sp_mask(xa_air_fn_effects(callee))
    rs = xa_air_fn_rets(callee)
    blks = xa_air_fn_blocks(callee)
    return (
        pairp(rs) and
        (
            al_bool((xa_air_v_nblks(blks) > 0)) and
            (
                al_equal(xa_be_x64_leaf_names(xa_air_fn_params(callee), None), xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, 0)), None)) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "privileged")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "noguard")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "var-results")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "entry")))) and
                                    (al_bool(al_num_eq((cc & root_caps), cc)) and al_bool(al_num_eq((ce & root_eff), ce)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil.
def xa_be_leaf_sp_call_callee(ins, fm, vt, rc, re):
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    cn = xa_be_leaf_sp_callee_name(as_)
    cfn = (fm.get(cn) if (al_truthy(cn) and (cn in fm)) else None)
    if (al_truthy(cfn) and
        pairp(ds) and
        al_truthy(xa_be_leaf_sp_callee_ok_p(cfn, rc, re)) and
        al_truthy(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(cfn))) and
        al_truthy(xa_be_leaf_sp_args_match_p(tail(as_), xa_air_fn_params(cfn), vt))):
        return cn
    else:
        return None

# Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil.
def xa_be_leaf_sp_tcall_callee(tm, fm, vt, rtys, rc, re):
    as_ = xa_air_term_args(tm)
    cn = xa_be_leaf_sp_callee_name(as_)
    cfn = (fm.get(cn) if (al_truthy(cn) and (cn in fm)) else None)
    if (al_truthy(cfn) and
        (xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard") is None) and
        al_truthy(xa_be_leaf_sp_callee_ok_p(cfn, rc, re)) and
        al_equal(xa_be_leaf_sp_ty_list(xa_air_fn_rets(cfn), None), rtys) and
        al_truthy(xa_be_leaf_sp_args_match_p(tail(as_), xa_air_fn_params(cfn), vt))):
        return cn
    else:
        return None

# Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
# for function nm, or 'fail when its signature or block table is malformed.
def xa_be_leaf_sp_mk_frame(nm, fn):
    frets = xa_air_fn_rets(fn)
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    bidx = (xa_be_leaf_iv_cfg_names(blks, 0, nb, {}) if (pairp(frets) and (nb > 0)) else sym("fail"))
    if al_eq(bidx, sym("fail")):
        return sym("fail")
    else:
        return [
            nm,
            fn,
            blks,
            bidx,
            xa_be_leaf_sp_val_tys(fn),
            xa_be_leaf_sp_ty_list(frets, None),
            [0],
            map_put({}, 0, True),
            {},
            None,
            None,
            None,
            0
        ]

# Clone frame fr with updated mutable scan fields.
def xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, ci):
    return [fr[0], fr[1], fr[2], fr[3], fr[4], fr[5], work, seen, rblks, sites, mr, cb, ci]

# Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target.
def xa_be_leaf_sp_enq_refs(rs, bidx, work, seen):
    if (rs is None):
        return cons(work, seen)
    elif (not (nth(1, head(rs)) in bidx)):
        return sym("fail")
    else:
        idx = bidx.get(nth(1, head(rs)))
        if (idx in seen):
            return xa_be_leaf_sp_enq_refs(tail(rs), bidx, work, seen)
        else:
            return xa_be_leaf_sp_enq_refs(tail(rs), bidx, cons(idx, work), map_put(seen, idx, True))

# Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
# returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
# `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
# off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
def xa_be_leaf_sp_dag(root_fn, fn_map):
    rnm = str(xa_air_fn_name(root_fn))
    rrets = xa_air_fn_rets(root_fn)
    rc = xa_be_leaf_sp_mask(xa_air_fn_caps(root_fn))
    re = xa_be_leaf_sp_mask(xa_air_fn_effects(root_fn))
    fm1 = map_put(fn_map, rnm, root_fn)
    fr0 = (
        xa_be_leaf_sp_mk_frame(rnm, root_fn)
        if (pairp(rrets) and (tail(rrets) is None))
        else sym("fail")
    )
    if al_eq(fr0, sym("fail")):
        return sym("fail")
    else:
        return xa_be_leaf_sp_dfs([fr0], fm1, rc, re, map_put({}, rnm, True), {}, {}, {}, {}, None)

def xa_be_leaf_sp_dfs(stk, fm, rc, re, grey, black, sm, rm, bm_r, topo):
    if (stk is None):
        return [reverse(topo), sm, rm, bm_r]
    else:
        fr = head(stk)
        rest = tail(stk)
        nm = fr[0]
        blks = fr[2]
        work = fr[6]
        seen = fr[7]
        rblks = fr[8]
        sites = fr[9]
        mr = fr[10]
        cb = fr[11]
        ci = fr[12]
        if (cb is None):
            if (work is None):
                return xa_be_leaf_sp_dfs(rest, fm, rc, re, map_del(grey, nm), map_put(black, nm, True), map_put(sm, nm, reverse(sites)), map_put(rm, nm, mr), map_put(bm_r, nm, rblks), cons(nm, topo))
            else:
                return xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, tail(work), seen, rblks, sites, mr, head(work), 0), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
        elif (ci >= 0):
            return xa_be_leaf_sp_dfs_inst(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, ci, fm, rc, re, grey, black, sm, rm, bm_r, topo)
        else:
            return xa_be_leaf_sp_dfs_term(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, fm, rc, re, grey, black, sm, rm, bm_r, topo)

def xa_be_leaf_sp_dfs_inst(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, ci, fm, rc, re, grey, black, sm, rm, bm_r, topo):
    is_ = xa_air_blk_insts(xa_air_v_blk_at(blks, cb))
    n = xa_air_v_ninsts(is_)
    if (ci >= n):
        return xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, -1), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
    else:
        ins = xa_air_v_inst_at(is_, ci)
        op = str(xa_air_inst_op(ins))
        if (not al_truthy(xa_be_leaf_sp_call_op_p(op))):
            return xa_be_leaf_sp_dfs(cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, al_wrap((ci + 1))), rest), fm, rc, re, grey, black, sm, rm, bm_r, topo)
        else:
            cn = xa_be_leaf_sp_call_callee(ins, fm, fr[4], rc, re)
            if ((cn is None) or (cn in grey)):
                return sym("fail")
            elif (not (cn in black)):
                nfr = xa_be_leaf_sp_mk_frame(cn, fm.get(cn))
                if al_eq(nfr, sym("fail")):
                    return sym("fail")
                else:
                    return xa_be_leaf_sp_dfs(cons(nfr, stk), fm, rc, re, map_put(grey, cn, True), black, sm, rm, bm_r, topo)
            elif al_truthy(rm.get(cn)):
                return xa_be_leaf_sp_dfs(cons(
                    xa_be_leaf_sp_fr_set(fr, work, seen, rblks, cons(cons(sym("call"), cn), sites), mr, cb, al_wrap((ci + 1))),
                    rest
                ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
            else:
                return xa_be_leaf_sp_dfs(cons(
                    xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, cons(sym("cut"), ci)), cons(cons(sym("call"), cn), sites), mr, None, 0),
                    rest
                ), fm, rc, re, grey, black, sm, rm, bm_r, topo)

def xa_be_leaf_sp_dfs_term(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, fm, rc, re, grey, black, sm, rm, bm_r, topo):
    tm = xa_air_blk_term(xa_air_v_blk_at(blks, cb))
    op = str(xa_air_term_op(tm))
    if al_truthy(xa_be_leaf_sp_tcall_op_p(op)):
        cn = xa_be_leaf_sp_tcall_callee(tm, fm, fr[4], fr[5], rc, re)
        if ((cn is None) or (cn in grey)):
            return sym("fail")
        elif (not (cn in black)):
            nfr = xa_be_leaf_sp_mk_frame(cn, fm.get(cn))
            if al_eq(nfr, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_sp_dfs(cons(nfr, stk), fm, rc, re, map_put(grey, cn, True), black, sm, rm, bm_r, topo)
        else:
            return xa_be_leaf_sp_dfs(cons(
                xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, sym("full")), cons(cons(sym("tail"), cn), sites), (mr if al_truthy(mr) else rm.get(cn)), None, 0),
                rest
            ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
    elif al_truthy(xa_be_x64_leaf_in_p(op, ["tailcall.clo", "tailcall.rt", "h.catch-ret"])):
        return sym("fail")
    elif al_equal(op, "ret"):
        return xa_be_leaf_sp_dfs(cons(
            xa_be_leaf_sp_fr_set(fr, work, seen, map_put(rblks, cb, sym("full")), sites, True, None, 0),
            rest
        ), fm, rc, re, grey, black, sm, rm, bm_r, topo)
    else:
        enq = xa_be_leaf_sp_enq_refs(xa_be_leaf_iv_term_refs(tm), fr[3], work, seen)
        if al_eq(enq, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_sp_dfs(cons(
                xa_be_leaf_sp_fr_set(fr, head(enq), tail(enq), map_put(rblks, cb, sym("full")), sites, mr, None, 0),
                rest
            ), fm, rc, re, grey, black, sm, rm, bm_r, topo)

# Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`).
def xa_be_leaf_sp_reach_counts(blks, b, nb, rblks, nb0, ni0):
    if (b >= nb):
        return cons(nb0, ni0)
    elif (not (b in rblks)):
        return xa_be_leaf_sp_reach_counts(blks, al_wrap((b + 1)), nb, rblks, nb0, ni0)
    else:
        st = rblks.get(b)
        cnt = (
            xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, b)))
            if al_eq(st, sym("full"))
            else al_wrap((tail(st) + 1))
        )
        return xa_be_leaf_sp_reach_counts(blks, al_wrap((b + 1)), nb, rblks, al_wrap((nb0 + 1)), al_wrap((ni0 + cnt)))

# Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
# exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
# stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
# (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
def xa_be_leaf_sp_size_ok_p(topo, sm, rm, bm_r, fm):
    return xa_be_leaf_sp_size_dp(topo, sm, rm, bm_r, fm, {}, {})

def xa_be_leaf_sp_size_dp(topo, sm, rm, bm_r, fm, bm, im):
    if (topo is None):
        return True
    else:
        nm = head(topo)
        fn = fm.get(nm)
        blks = xa_air_fn_blocks(fn)
        rc = xa_be_leaf_sp_reach_counts(blks, 0, xa_air_v_nblks(blks), bm_r.get(nm), 0, 0)
        tot = xa_be_leaf_sp_sum_sites(sm.get(nm), bm, im, rm, head(rc), tail(rc))
        if ((head(tot) > xa_be_leaf_ub_pre_max_blks()) or (tail(tot) > xa_be_leaf_ub_pre_max_insts())):
            return None
        else:
            return xa_be_leaf_sp_size_dp(tail(topo), sm, rm, bm_r, fm, map_put(bm, nm, head(tot)), map_put(im, nm, tail(tot)))

def xa_be_leaf_sp_sum_sites(ss, bm, im, rm, nb, ni):
    if (ss is None):
        return cons(nb, ni)
    else:
        k = head(head(ss))
        cn = tail(head(ss))
        cb = bm.get(cn)
        ci = im.get(cn)
        chr = rm.get(cn)
        if al_eq(k, sym("call")):
            return xa_be_leaf_sp_sum_sites(tail(ss), bm, im, rm, al_wrap((nb + al_wrap((cb + (1 if al_truthy(chr) else 0))))), al_wrap((al_wrap((ni - 1)) + ci)))
        else:
            return xa_be_leaf_sp_sum_sites(tail(ss), bm, im, rm, al_wrap((nb + cb)), al_wrap((ni + ci)))

# Collect all existing block names and SSA names across every function in topo.
def xa_be_leaf_sp_all_names(topo, fm, acc):
    if (topo is None):
        return acc
    else:
        return xa_be_leaf_sp_all_names(tail(topo), fm, xa_be_leaf_sp_fn_names(fm.get(head(topo)), acc))

def xa_be_leaf_sp_fn_names(fn, acc):
    a1 = xa_rev_prepend(xa_be_x64_leaf_names(xa_air_fn_params(fn), None), acc)
    blks = xa_air_fn_blocks(fn)
    return xa_be_leaf_sp_blk_names(blks, 0, xa_air_v_nblks(blks), a1)

def xa_be_leaf_sp_blk_names(blks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        blk = xa_air_v_blk_at(blks, b)
        a1 = cons(xa_air_blk_name(blk), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_blk_params(blk), None), acc))
        is_ = xa_air_blk_insts(blk)
        return xa_be_leaf_sp_blk_names(blks, al_wrap((b + 1)), nb, xa_be_leaf_sp_inst_names(is_, 0, xa_air_v_ninsts(is_), a1))

def xa_be_leaf_sp_inst_names(is_, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_leaf_sp_inst_names(is_, al_wrap((i + 1)), n, xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(xa_air_v_inst_at(is_, i)), None), acc))

# True when no name of names starts with prefix pfx.
def xa_be_leaf_sp_pfx_free_p(pfx, names):
    if (names is None):
        return True
    elif (stringp(head(names)) and
        (al_len(head(names)) >= al_len(pfx)) and
        al_truthy(string_eq_at(head(names), 0, pfx))):
        return None
    else:
        return xa_be_leaf_sp_pfx_free_p(pfx, tail(names))

# Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
# counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
def xa_be_leaf_sp_next_pfx(k, used):
    pfx = ("_li" + str(k) + "_")
    jpfx = ("_lj" + str(k) + "_")
    if (al_truthy(xa_be_leaf_sp_pfx_free_p(pfx, used)) and
        al_truthy(xa_be_leaf_sp_pfx_free_p(jpfx, used))):
        return [pfx, (jpfx + "join"), al_wrap((k + 1))]
    else:
        return xa_be_leaf_sp_next_pfx(al_wrap((k + 1)), used)

# Rename a `blk-ref` operand with prefix pfx.
def xa_be_leaf_sp_ren_bref(o, pfx):
    if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
        return [sym("blk-ref"), (pfx + nth(1, o)), xa_be_leaf_sp_ren_ops(nth(2, o), pfx, None)]
    else:
        return o

# Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
# immediates, symbols, types, facts, and data labels verbatim).
def xa_be_leaf_sp_ren_op(o, pfx):
    if (not pairp(o)):
        return o
    elif al_eq(head(o), sym("var")):
        return [sym("var"), (pfx + nth(1, o))]
    elif al_eq(head(o), sym("blk-ref")):
        return xa_be_leaf_sp_ren_bref(o, pfx)
    elif al_eq(head(o), sym("sw-arm")):
        return [sym("sw-arm"), nth(1, o), xa_be_leaf_sp_ren_bref(nth(2, o), pfx)]
    else:
        return o

def xa_be_leaf_sp_ren_ops(os, pfx, acc):
    if (os is None):
        return reverse(acc)
    else:
        return xa_be_leaf_sp_ren_ops(tail(os), pfx, cons(xa_be_leaf_sp_ren_op(head(os), pfx), acc))

# Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts).
def xa_be_leaf_sp_ren_params(ps, pfx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_leaf_sp_ren_params(tail(ps), pfx, cons([(pfx + xa_air_v_param_name(head(ps))), xa_air_v_param_type(head(ps)), None], acc))

# Rename instruction destinations with prefix pfx.
def xa_be_leaf_sp_ren_dsts(ds, pfx, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xa_be_leaf_sp_ren_dsts(tail(ds), pfx, cons([(pfx + xa_air_v_dst_name(head(ds))), xa_air_v_dst_type(head(ds))], acc))

# Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs).
def xa_be_leaf_sp_ren_insts(is_, i, n, pfx, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(is_, i)
        return xa_be_leaf_sp_ren_insts(is_, al_wrap((i + 1)), n, pfx, cons(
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

# Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
# `(jump join-blk (rename v))`.
def xa_be_leaf_sp_ren_term(tm, pfx, join_blk):
    op = str(xa_air_term_op(tm))
    ta = xa_air_term_args(tm)
    if (stringp(join_blk) and al_equal(op, "ret")):
        return xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), join_blk, xa_be_leaf_sp_ren_ops(ta, pfx, None)]],
            xa_air_term_src(tm),
            None
        )
    else:
        return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_sp_ren_ops(ta, pfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )

# Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
# tail splice, string for non-tail splice).
def xa_be_leaf_sp_clone_callee(callee, pfx, join_blk):
    blks = xa_air_fn_blocks(callee)
    return xa_be_leaf_sp_clone_blks(blks, 0, xa_air_v_nblks(blks), pfx, join_blk, None)

def xa_be_leaf_sp_clone_blks(blks, b, nb, pfx, join_blk, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = xa_air_v_blk_at(blks, b)
        is_ = xa_air_blk_insts(blk)
        return xa_be_leaf_sp_clone_blks(blks, al_wrap((b + 1)), nb, pfx, join_blk, cons(
            xa_be_leaf_rb_mk(
                (pfx + xa_air_blk_name(blk)),
                xa_be_leaf_sp_ren_params(xa_air_blk_params(blk), pfx, None),
                xa_be_leaf_sp_ren_insts(is_, 0, xa_air_v_ninsts(is_), pfx, None),
                xa_be_leaf_sp_ren_term(xa_air_blk_term(blk), pfx, join_blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil.
def xa_be_leaf_sp_split_call(is_, pre):
    if (is_ is None):
        return None
    elif al_truthy(xa_be_leaf_sp_call_op_p(str(xa_air_inst_op(head(is_))))):
        return [reverse(pre), head(is_), tail(is_)]
    else:
        return xa_be_leaf_sp_split_call(tail(is_), cons(head(is_), pre))

# Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
# truncating any block cut by a non-returning call right after that call instruction.
def xa_be_leaf_sp_reach_rbs_of(fn, rblks):
    blks = xa_air_fn_blocks(fn)
    return xa_be_leaf_sp_reach_rbs_loop(blks, 0, xa_air_v_nblks(blks), rblks, None)

def xa_be_leaf_sp_reach_rbs_loop(blks, b, nb, rblks, acc):
    if (b >= nb):
        return reverse(acc)
    elif (not (b in rblks)):
        return xa_be_leaf_sp_reach_rbs_loop(blks, al_wrap((b + 1)), nb, rblks, acc)
    else:
        blk = xa_air_v_blk_at(blks, b)
        is_ = xa_air_blk_insts(blk)
        st = rblks.get(b)
        lim = (xa_air_v_ninsts(is_) if al_eq(st, sym("full")) else al_wrap((tail(st) + 1)))
        return xa_be_leaf_sp_reach_rbs_loop(blks, al_wrap((b + 1)), nb, rblks, cons(
            xa_be_leaf_rb_mk(
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_be_leaf_rw_insts_list(is_, 0, lim, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
# `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
def xa_be_leaf_sp_inline_fn(caller, rblks, smap, used, k):
    res = xa_be_leaf_sp_scan_blks(xa_be_leaf_sp_reach_rbs_of(caller, rblks), smap, used, k, None, None)
    f1 = xa_be_leaf_sp_build_fn(caller, nth(0, res))
    if al_truthy(xa_be_leaf_sp_verify(caller, f1, nth(2, res))):
        return [f1, nth(1, res), nth(2, res)]
    else:
        return sym("fail")

# Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
# one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
def xa_be_leaf_sp_scan_blks(wl, smap, used, k, out, recs):
    if (wl is None):
        return [reverse(out), k, reverse(recs)]
    else:
        b = head(wl)
        rest = tail(wl)
        sp = xa_be_leaf_sp_split_call(xa_be_leaf_rb_insts(b), None)
        if (not (sp is None)):
            ci = nth(1, sp)
            as_ = xa_air_inst_args(ci)
            ds = xa_air_inst_dsts(ci)
            cn = xa_be_leaf_sp_callee_name(as_)
            cfn = smap.get(cn)
            e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), 0))
            pk = xa_be_leaf_sp_next_pfx(k, used)
            pfx = nth(0, pk)
            k1 = nth(2, pk)
            hr = xa_be_leaf_sp_has_ret_p(cfn)
            jn = (nth(1, pk) if al_truthy(hr) else None)
            top = xa_be_leaf_rb_mk(
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                nth(0, sp),
                xa_air_mk_term("jump", [[sym("blk-ref"), (pfx + e0), tail(as_)]], xa_air_inst_src(ci), None),
                xa_be_leaf_rb_attrs(b)
            )
            cln = xa_be_leaf_sp_clone_callee(cfn, pfx, jn)
            jb = (
                xa_be_leaf_rb_mk(
                    jn,
                    xa_be_leaf_sp_dsts_params(ds, None),
                    nth(2, sp),
                    xa_be_leaf_rb_term(b),
                    (["cold"] if al_truthy(xa_be_leaf_rw_cold_p(b)) else None)
                )
                if al_truthy(hr)
                else None
            )
            rec = [pfx, cfn, xa_be_leaf_rb_name(b), tail(as_), (jn if al_truthy(hr) else sym("no-ret"))]
            return xa_be_leaf_sp_scan_blks((cons(jb, rest) if al_truthy(hr) else rest), smap, used, k1, xa_rev_prepend(cln, cons(top, out)), cons(rec, recs))
        elif al_truthy(xa_be_leaf_sp_tcall_op_p(xa_be_leaf_rw_top(b))):
            tm = xa_be_leaf_rb_term(b)
            as_ = xa_air_term_args(tm)
            cn = xa_be_leaf_sp_callee_name(as_)
            cfn = smap.get(cn)
            e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), 0))
            pk = xa_be_leaf_sp_next_pfx(k, used)
            pfx = nth(0, pk)
            k1 = nth(2, pk)
            top = xa_be_leaf_rb_mk(
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                xa_be_leaf_rb_insts(b),
                xa_air_mk_term("jump", [[sym("blk-ref"), (pfx + e0), tail(as_)]], xa_air_term_src(tm), None),
                xa_be_leaf_rb_attrs(b)
            )
            cln = xa_be_leaf_sp_clone_callee(cfn, pfx, None)
            rec = [pfx, cfn, xa_be_leaf_rb_name(b), tail(as_), None]
            return xa_be_leaf_sp_scan_blks(rest, smap, used, k1, xa_rev_prepend(cln, cons(top, out)), cons(rec, recs))
        else:
            return xa_be_leaf_sp_scan_blks(rest, smap, used, k, cons(b, out), recs)

# Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim).
def xa_be_leaf_sp_build_fn(caller, rbs):
    bv = xa_air_list_to_vec(xa_be_leaf_sp_mk_blks(rbs, 0, None))
    f0 = xa_air_mk_fn(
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
    )
    return xa_air_opt_rebuild_fn(f0, bv)

def xa_be_leaf_sp_mk_blks(rbs, i, acc):
    if (rbs is None):
        return reverse(acc)
    else:
        b = head(rbs)
        return xa_be_leaf_sp_mk_blks(tail(rbs), al_wrap((i + 1)), cons(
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

# Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs).
def xa_be_leaf_sp_insts_eq_p(iv, es):
    return xa_be_leaf_sp_insts_eq_loop(iv, 0, xa_air_v_ninsts(iv), es)

def xa_be_leaf_sp_insts_eq_loop(iv, i, n, es):
    if (i >= n):
        return al_bool((es is None))
    elif (es is None):
        return None
    elif al_equal(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(iv, i)), xa_be_leaf_ub_inst_key(head(es))):
        return xa_be_leaf_sp_insts_eq_loop(iv, al_wrap((i + 1)), n, tail(es))
    else:
        return None

# Exact equality of two raw AIR terminators (op, args, attrs).
def xa_be_leaf_sp_raw_term_eq_p(a, b):
    return (
        al_equal(str(xa_air_term_op(a)), str(xa_air_term_op(b))) and
        (
            al_equal(xa_air_term_args(a), xa_air_term_args(b)) and
            al_equal(xa_air_term_attrs(a), xa_air_term_attrs(b))
        )
    )

# Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
# zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
# correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
# independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
# blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
def xa_be_leaf_sp_verify(caller, f, recs):
    hdr_ok = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_be_leaf_fn_has_calls_p(f))))
                                if al_truthy(xa_be_leaf_ub_pre_size_ok_p(f))
                                else None
                            )
                            if al_equal(xa_air_fn_attrs(f), xa_air_fn_attrs(caller))
                            else None
                        )
                        if al_equal(xa_air_fn_caps(f), xa_air_fn_caps(caller))
                        else None
                    )
                    if al_equal(xa_air_fn_effects(f), xa_air_fn_effects(caller))
                    else None
                )
                if al_equal(xa_air_fn_rets(f), xa_air_fn_rets(caller))
                else None
            )
            if al_equal(xa_air_fn_params(f), xa_air_fn_params(caller))
            else None
        )
        if al_equal(str(xa_air_fn_name(f)), str(xa_air_fn_name(caller)))
        else None
    )
    cfg = (xa_be_leaf_iv_cfg(f) if al_truthy(hdr_ok) else sym("fail"))
    if al_eq(cfg, sym("fail")):
        return None
    else:
        fblks = xa_air_fn_blocks(f)
        nf = xa_air_v_nblks(fblks)
        cblks = xa_air_fn_blocks(caller)
        rpo = xa_be_leaf_iv_rpo(cfg)
        pos = xa_be_leaf_iv_rpo_pos(rpo, 0, {})
        idom = xa_be_leaf_iv_idom(cfg, rpo, pos)
        bm = xa_be_leaf_ub_blk_index(fblks, 0, {})
        rv = (
            xa_be_leaf_sp_verify_recs(recs, bm, {}, {}, {})
            if ((nf > 0) and
                (xa_air_v_nblks(cblks) > 0) and
                al_num_eq(xa_list_len(rpo), nf) and
                al_equal(xa_air_blk_name(xa_air_v_blk_at(fblks, 0)), xa_air_blk_name(xa_air_v_blk_at(cblks, 0))) and
                al_truthy(xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom)))
            else sym("fail")
        )
        if al_eq(rv, sym("fail")):
            return None
        else:
            return xa_be_leaf_sp_verify_caller(caller, f, bm, nth(0, rv), nth(1, rv), nf)

# Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
# call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
# MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
def xa_be_leaf_sp_verify_recs(recs, bm, rmap, pfxs, cseen):
    if (recs is None):
        return [rmap, cseen]
    else:
        rec = head(recs)
        pfx = nth(0, rec)
        callee = nth(1, rec)
        cblk = nth(2, rec)
        cargs = nth(3, rec)
        cont = nth(4, rec)
        if ((not stringp(pfx)) or
            (not stringp(cblk)) or
            (pfx in pfxs) or
            (cblk in rmap) or
            (not (cblk in bm)) or
            al_truthy(xa_be_leaf_fn_has_calls_p(callee))):
            return sym("fail")
        else:
            ccfg = xa_be_leaf_iv_cfg(callee)
            cblks = xa_air_fn_blocks(callee)
            nc = xa_air_v_nblks(cblks)
            hr = (None if al_eq(ccfg, sym("fail")) else xa_be_leaf_sp_has_ret_p(callee))
            cont_ok = (True if (cont is None) else (al_bool((not al_truthy(hr))) if al_eq(cont, sym("no-ret")) else ((al_bool((cont in bm)) if al_truthy(hr) else None) if stringp(cont) else None)))
            e0 = (xa_air_blk_name(xa_air_v_blk_at(cblks, 0)) if (nc > 0) else None)
            ctm = xa_air_blk_term(bm.get(cblk))
            entry_ok = (
                (
                    (
                        (
                            (
                                al_equal(str(xa_air_term_op(ctm)), "jump") and
                                (
                                    al_equal(xa_air_term_args(ctm), [[sym("blk-ref"), (pfx + e0), cargs]]) and
                                    al_bool((xa_air_term_attrs(ctm) is None))
                                )
                            )
                            if al_truthy(cont_ok)
                            else None
                        )
                        if al_num_eq(xa_list_len(xa_be_leaf_iv_rpo(ccfg)), nc)
                        else None
                    )
                    if (nc > 0)
                    else None
                )
                if (not al_eq(ccfg, sym("fail")))
                else None
            )
            cseen1 = (
                xa_be_leaf_sp_verify_cblks(cblks, 0, nc, pfx, cont, bm, cseen)
                if al_truthy(entry_ok)
                else sym("fail")
            )
            if al_eq(cseen1, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_sp_verify_recs(tail(recs), bm, map_put(rmap, cblk, rec), map_put(pfxs, pfx, True), cseen1)

def xa_be_leaf_sp_verify_cblks(cblks, b, nb, pfx, cont, bm, cseen):
    if (b >= nb):
        return cseen
    else:
        ob = xa_air_v_blk_at(cblks, b)
        sn = (pfx + xa_air_blk_name(ob))
        ois = xa_air_blk_insts(ob)
        sb = (bm.get(sn) if ((sn in bm) and (not (sn in cseen))) else None)
        if (al_truthy(sb) and
            al_equal(xa_air_blk_params(sb), xa_be_leaf_sp_ren_params(xa_air_blk_params(ob), pfx, None)) and
            al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(sb), xa_be_leaf_sp_ren_insts(ois, 0, xa_air_v_ninsts(ois), pfx, None))) and
            al_truthy(xa_be_leaf_sp_term_eq_p(xa_air_blk_term(ob), xa_air_blk_term(sb), pfx, cont))):
            return xa_be_leaf_sp_verify_cblks(cblks, al_wrap((b + 1)), nb, pfx, cont, bm, map_put(cseen, sn, True))
        else:
            return sym("fail")

def xa_be_leaf_sp_term_eq_p(ot, st, pfx, cont):
    oop = str(xa_air_term_op(ot))
    sop = str(xa_air_term_op(st))
    if al_equal(oop, "ret"):
        if (cont is None):
            return (
                al_equal(sop, "ret") and
                (
                    al_equal(xa_air_term_args(st), xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None)) and
                    al_equal(xa_air_term_attrs(st), xa_air_term_attrs(ot))
                )
            )
        elif stringp(cont):
            return (
                al_equal(sop, "jump") and
                (
                    al_equal(xa_air_term_args(st), [[sym("blk-ref"), cont, xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None)]]) and
                    al_bool((xa_air_term_attrs(st) is None))
                )
            )
        else:
            return None
    else:
        return (
            al_equal(oop, sop) and
            (
                al_equal(xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, None), xa_air_term_args(st)) and
                al_equal(xa_air_term_attrs(ot), xa_air_term_attrs(st))
            )
        )

# Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
# block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
# must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
def xa_be_leaf_sp_verify_caller(caller, f, bm, rmap, cseen, nf):
    cblks = xa_air_fn_blocks(caller)
    obm = xa_be_leaf_ub_blk_index(cblks, 0, {})
    e0 = xa_air_blk_name(xa_air_v_blk_at(cblks, 0))
    return xa_be_leaf_sp_verify_cwalk([e0], map_put({}, e0, True), obm, bm, rmap, cseen, cseen, {}, nf)

def xa_be_leaf_sp_verify_cwalk(wl, vis, obm, bm, rmap, cseen, exp, urecs, nf):
    if (wl is None):
        return (al_bool(al_num_eq(al_len(urecs), al_len(rmap))) and al_bool(al_num_eq(al_len(exp), nf)))
    else:
        bn = head(wl)
        rest = tail(wl)
        if ((not (bn in obm)) or (not (bn in bm)) or (bn in cseen) or (bn in exp)):
            return None
        else:
            ob = obm.get(bn)
            sb = bm.get(bn)
            ois = xa_air_blk_insts(ob)
            if (not al_equal(xa_air_blk_params(sb), xa_air_blk_params(ob))):
                return None
            else:
                r = xa_be_leaf_sp_verify_blk_chain(bn, sb, xa_be_leaf_rw_insts_list(ois, 0, xa_air_v_ninsts(ois), None), xa_air_blk_term(ob), bm, rmap, map_put(exp, bn, True), urecs)
                if al_eq(r, sym("fail")):
                    return None
                else:
                    enq = xa_be_leaf_sp_enq_names(nth(2, r), rest, vis)
                    return xa_be_leaf_sp_verify_cwalk(head(enq), tail(enq), obm, bm, rmap, cseen, nth(0, r), nth(1, r), nf)

def xa_be_leaf_sp_verify_blk_chain(cn, cb, ois, otm, bm, rmap, exp, urecs):
    sp = xa_be_leaf_sp_split_call(ois, None)
    if (not (sp is None)):
        pre = nth(0, sp)
        ci = nth(1, sp)
        post = nth(2, sp)
        as_ = xa_air_inst_args(ci)
        ds = xa_air_inst_dsts(ci)
        rec = (rmap.get(cn) if ((cn in rmap) and (not (cn in urecs))) else None)
        if ((rec is None) or
            (not al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), pre))) or
            (not pairp(ds)) or
            (not al_truthy(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(nth(1, rec))))) or
            (not al_equal(xa_be_leaf_sp_callee_name(as_), str(xa_air_fn_name(nth(1, rec))))) or
            (not al_equal(tail(as_), nth(3, rec))) or
            (nth(4, rec) is None)):
            return sym("fail")
        else:
            cont = nth(4, rec)
            urecs1 = map_put(urecs, cn, True)
            if al_eq(cont, sym("no-ret")):
                return [exp, urecs1, None]
            elif ((not stringp(cont)) or (not (cont in bm)) or (cont in exp)):
                return sym("fail")
            else:
                jb = bm.get(cont)
                if (not al_equal(xa_air_blk_params(jb), xa_be_leaf_sp_dsts_params(ds, None))):
                    return sym("fail")
                else:
                    return xa_be_leaf_sp_verify_blk_chain(cont, jb, post, otm, bm, rmap, map_put(exp, cont, True), urecs1)
    else:
        oop = str(xa_air_term_op(otm))
        if (not al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), ois))):
            return sym("fail")
        elif al_truthy(xa_be_leaf_sp_tcall_op_p(oop)):
            rec = (rmap.get(cn) if ((cn in rmap) and (not (cn in urecs))) else None)
            as_ = xa_air_term_args(otm)
            if (al_truthy(rec) and
                (nth(4, rec) is None) and
                al_equal(xa_be_leaf_sp_callee_name(as_), str(xa_air_fn_name(nth(1, rec)))) and
                al_equal(tail(as_), nth(3, rec))):
                return [exp, map_put(urecs, cn, True), None]
            else:
                return sym("fail")
        elif ((cn in rmap) or (not al_truthy(xa_be_leaf_sp_raw_term_eq_p(otm, xa_air_blk_term(cb))))):
            return sym("fail")
        else:
            return [exp, urecs, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(otm), None)]

def xa_be_leaf_sp_enq_names(ns, wl, vis):
    if (ns is None):
        return cons(wl, vis)
    elif (head(ns) in vis):
        return xa_be_leaf_sp_enq_names(tail(ns), wl, vis)
    else:
        return xa_be_leaf_sp_enq_names(tail(ns), cons(head(ns), wl), map_put(vis, head(ns), True))

# Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
# 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
# decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
def xa_be_leaf_splice_helpers(fn, fn_map):
    if (not al_truthy(xa_be_leaf_fn_has_calls_p(fn))):
        return fn
    elif (fn_map is None):
        return None
    else:
        dag = xa_be_leaf_sp_dag(fn, fn_map)
        if al_eq(dag, sym("fail")):
            return None
        else:
            topo = nth(0, dag)
            sm = nth(1, dag)
            rm = nth(2, dag)
            bm_r = nth(3, dag)
            fm = map_put(fn_map, str(xa_air_fn_name(fn)), fn)
            if (not al_truthy(xa_be_leaf_sp_size_ok_p(topo, sm, rm, bm_r, fm))):
                return None
            else:
                smap = xa_be_leaf_sp_topo_loop(topo, sm, bm_r, fm, xa_be_leaf_sp_all_names(topo, fm, None), 0, {})
                if al_eq(smap, sym("fail")):
                    return None
                else:
                    return smap.get(str(xa_air_fn_name(fn)))

# Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
# (already call-free and reachable-pruned in `smap`), and verifying every step.
def xa_be_leaf_sp_topo_loop(topo, sm, bm_r, fm, used, k, smap):
    if (topo is None):
        return smap
    else:
        nm = head(topo)
        f = fm.get(nm)
        ss = sm.get(nm)
        rblks = bm_r.get(nm)
        if (ss is None):
            if (al_len(rblks) < xa_air_v_nblks(xa_air_fn_blocks(f))):
                f1 = xa_be_leaf_sp_build_fn(f, xa_be_leaf_sp_reach_rbs_of(f, rblks))
                if al_truthy(xa_be_leaf_sp_verify(f, f1, None)):
                    return xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, k, map_put(smap, nm, f1))
                else:
                    return sym("fail")
            else:
                return xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, k, map_put(smap, nm, f))
        else:
            r = xa_be_leaf_sp_inline_fn(f, rblks, smap, used, k)
            if al_eq(r, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_sp_topo_loop(tail(topo), sm, bm_r, fm, used, nth(1, r), map_put(smap, nm, nth(0, r)))

