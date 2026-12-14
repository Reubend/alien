# [Alien pure view (python) | 228 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `fn` carries the `-O2` `loop-opt` attribute.
def xa_air_ipa_loop_opt_p(fn):
    return xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")

# True when any block of `blocks` from `b` carries a `handler` attribute.
def xa_air_ipa_has_handler_p(blocks, b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return True
    else:
        return xa_air_ipa_has_handler_p(blocks, al_wrap((b + 1)), nb)

# True when `fn` is eligible as an IPA callee within `max-insts` total instructions.
def xa_air_ipa_callee_ok_p(fn, max_insts: int):
    if ((fn is None) or al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))):
        return None
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        return (
            al_bool((nb > 0)) and
            (
                al_bool(al_num_eq(xa_list_len(xa_air_blk_params(blks[0])), xa_list_len(xa_air_fn_params(fn)))) and
                (
                    al_bool((not al_truthy(xa_air_ipa_has_handler_p(blks, 0, nb)))) and
                    al_bool((xa_air_opt_h_inline_count_insts_blks(blks, 0, nb, 0) <= max_insts))
                )
            )
        )

# True when a `call` instruction has no attributes or facts blocking IPA specialization.
def xa_air_ipa_call_ok_p(ins, vt):
    attrs = xa_air_inst_attrs(ins)
    facts = xa_air_inst_facts(ins)
    return (
        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "cap")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "caps")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "unique")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "consuming")))) and
                            al_bool((not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt))))
                        )
                    )
                )
            )
        )
    )

# Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute.
def xa_air_ipa_origin_name(fn):
    a = xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner")
    if (pairp(a) and stringp(tail(a))):
        return tail(a)
    else:
        return xa_air_fn_name(fn)

# Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
# for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
def xa_air_ipa_strip_clone_attrs(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif al_truthy((
        lambda a:
            (
                True
                if al_equal(a, "entry")
                else (
                    True
                    if al_equal(a, "ffi-export")
                    else (
                        True
                        if al_equal(a, "sv-nomv")
                        else (
                            True
                            if al_equal(a, "sv-nomv-a64")
                            else (
                                True
                                if al_equal(a, "raw-mv")
                                else (
                                    True
                                    if al_equal(a, "raw-f64-v2")
                                    else (
                                        True
                                        if al_equal(a, "closed-world")
                                        else al_or(
                                            (
                                                (
                                                    lambda s:
                                                        (
                                                            al_equal(s, "raw-mv") or
                                                            (
                                                                al_equal(s, "raw-f64-v2") or
                                                                (al_equal(s, "closed-world") or (al_equal(s, "sv-nomv") or al_equal(s, "sv-nomv-a64")))
                                                            )
                                                        )
                                                )(symbol_to_string(a))
                                                if symbolp(a)
                                                else None
                                            ),
                                            lambda: (
                                                (
                                                    lambda k:
                                                        (
                                                            al_equal(k, "entry") or
                                                            (
                                                                al_equal(k, "ffi-export") or
                                                                (
                                                                    al_equal(k, "ipa-owner") or
                                                                    (
                                                                        al_equal(k, "sv-nomv") or
                                                                        (
                                                                            al_equal(k, "sv-nomv-a64") or
                                                                            (al_equal(k, "raw-mv") or (al_equal(k, "raw-f64-v2") or al_equal(k, "closed-world")))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                )(str(head(a)))
                                                if pairp(a)
                                                else None
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
    )(head(attrs))):
        return xa_air_ipa_strip_clone_attrs(tail(attrs), acc)
    else:
        return xa_air_ipa_strip_clone_attrs(tail(attrs), cons(head(attrs), acc))

# Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
# flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
# sites keep their `(attr abi ...)` clause.
def xa_air_ipa_twin_attrs(attrs):
    a0 = xa_air_ipa_strip_clone_attrs(attrs, None)
    a1 = (cons("closed-world", a0) if al_truthy(xa_air_v_has_attr_p(attrs, "closed-world")) else a0)
    a2 = (cons("raw-mv", a1) if al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")) else a1)
    if al_truthy(xa_air_v_has_attr_p(attrs, "raw-f64-v2")):
        return cons("raw-f64-v2", a2)
    else:
        return a2

# Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
# strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
def xa_air_ipa_clone_attrs(attrs, caller_attrs, own):
    base = xa_air_ipa_strip_clone_attrs(attrs, None)
    a1 = (base if al_truthy(xa_air_opt_licm_tag_p(base, "loop-opt")) else cons("loop-opt", base))
    a2 = (
        cons("no-loop-vec", a1)
        if (al_truthy(xa_air_opt_licm_tag_p(caller_attrs, "no-loop-vec")) and
            (not al_truthy(xa_air_opt_licm_tag_p(a1, "no-loop-vec"))))
        else a1
    )
    a3 = (
        cons("acr-preempt", a2)
        if (al_truthy(xa_air_opt_licm_tag_p(caller_attrs, "acr-preempt")) and
            (not al_truthy(xa_air_opt_licm_tag_p(a2, "acr-preempt"))))
        else a2
    )
    return cons([sym("ipa-owner"), own], a3)

# Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized).
def xa_air_ipa_drop_bmask(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), "bmask")):
        return xa_air_ipa_drop_bmask(tail(attrs), acc)
    else:
        return xa_air_ipa_drop_bmask(tail(attrs), cons(head(attrs), acc))

# Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`.
def xa_air_ipa_fresh_name(pfx, id: int, fm):
    cand = ("__ipa_" + (pfx + ("_" + str(id))))
    if (cand in fm):
        return xa_air_ipa_fresh_name(pfx, al_wrap((id + 1)), fm)
    else:
        return cons(cand, al_wrap((id + 1)))

# True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`.
def xa_air_ipa_val_caps_ok_p(ops, vt):
    if (ops is None):
        return True
    elif (not al_eq(xa_air_v_op_tag(head(ops)), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(head(ops))
        ty = xa_air_v_op_type(head(ops), vt)
        fs = xa_air_v_val_facts(nm, vt)
        if ((not (ty is None)) and
            al_equal(str(ty), "val") and
            (not al_truthy(xa_air_v_has_fact_p(fs, "unique"))) and
            (not al_truthy(xa_air_v_has_fact_p(fs, "consuming")))):
            return xa_air_ipa_val_caps_ok_p(tail(ops), vt)
        else:
            return None

# True when every operand of `ops` has type `val` in `vt`.
def xa_air_ipa_ops_all_val_p(ops, vt):
    if (ops is None):
        return True
    else:
        ty = xa_air_v_op_type(head(ops), vt)
        if ((not (ty is None)) and al_equal(str(ty), "val")):
            return xa_air_ipa_ops_all_val_p(tail(ops), vt)
        else:
            return None

# True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm).
def xa_air_ipa_ops_ref_p(ops, vset):
    if (ops is None):
        return None
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            if (nth(1, op) in vset):
                return True
            else:
                return xa_air_ipa_ops_ref_p(tail(ops), vset)
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_ipa_ops_ref_p(xa_append_fast(nth(2, op), tail(ops)), vset)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_ipa_ops_ref_p(cons(nth(2, op), tail(ops)), vset)
        else:
            return xa_air_ipa_ops_ref_p(tail(ops), vset)

# True when any operand of `ops` except index `skip` references a variable in `vset`.
def xa_air_ipa_ops_ref_except_p(ops, i: int, skip: int, vset):
    if (ops is None):
        return None
    elif al_num_eq(i, skip):
        return xa_air_ipa_ops_ref_except_p(tail(ops), al_wrap((i + 1)), skip, vset)
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and (xa_air_v_op_arg1(head(ops)) in vset)):
        return True
    else:
        return xa_air_ipa_ops_ref_except_p(tail(ops), al_wrap((i + 1)), skip, vset)

# Builds a list of `n` copies of `v`.
def xa_air_ipa_repeat(n: int, v, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_ipa_repeat(al_wrap((n - 1)), v, cons(v, acc))

# Gets the integer count for `k` in map `m`, defaulting to 0.
def xa_air_ipa_get_cnt(m, k):
    v = m.get(k)
    if (v is None):
        return 0
    else:
        return v

# Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil.
def xa_air_ipa_clo_origin(opnd, caller, fm):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        vt = xa_air_fn_valtbl(caller)
        ve = vt.get(xa_air_v_op_arg1(opnd))
        if ((ve is None) or (not al_equal(nth(5, ve), "h.clo.new"))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), nth(3, ve))), nth(4, ve))
            args = xa_air_inst_args(ins)
            lname = (
                str(xa_air_v_op_arg1(head(args)))
                if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                else None
            )
            lfn = (None if (lname is None) else fm.get(lname))
            caps = (tail(args) if pairp(args) else None)
            nc = xa_list_len(caps)
            if ((lfn is None) or
                (nc > 4) or
                (not al_truthy(xa_air_sroa_lam_ok_p(lfn))) or
                (not al_truthy(xa_air_ipa_val_caps_ok_p(caps, vt)))):
                return None
            else:
                lblks = xa_air_fn_blocks(lfn)
                lnb = al_len(lblks)
                ok = (
                    al_bool(al_num_eq(al_len(xa_air_sroa_self_scan(lblks, 0, lnb, {})), 0))
                    if al_num_eq(nc, 0)
                    else al_bool((not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(lblks, 0, lnb, xa_air_fn_blkidx(lfn)))))
                )
                if al_truthy(ok):
                    return [lname, lfn, caps, nc]
                else:
                    return None

# Records incoming block-reference argument lists for each target block name into `inc`.
def xa_air_ipa_add_inc_ops(ops, inc):
    if (ops is None):
        return inc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            bn = nth(1, op)
            return xa_air_ipa_add_inc_ops(tail(ops), map_put(inc, bn, cons(nth(2, op), inc.get(bn))))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_ipa_add_inc_ops(cons(nth(2, op), tail(ops)), inc)
        else:
            return xa_air_ipa_add_inc_ops(tail(ops), inc)

# Collects all incoming edge argument lists per block name across `blocks`.
def xa_air_ipa_collect_inc(blocks, b: int, nb: int, inc):
    if (b >= nb):
        return inc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_ipa_collect_inc(blocks, al_wrap((b + 1)), nb, (inc if (term is None) else xa_air_ipa_add_inc_ops(xa_air_term_args(term), inc)))

# True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`.
def xa_air_ipa_edges_all_in_p(edges, pos: int, aset):
    if (edges is None):
        return True
    else:
        a = nth(pos, head(edges))
        if ((not (a is None)) and al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in aset)):
            return xa_air_ipa_edges_all_in_p(tail(edges), pos, aset)
        else:
            return None

# Seeds candidate alias set with `root` and every non-entry block parameter of type `val`.
def xa_air_ipa_seed_bp(params, j: int, bname, pinfo, aset):
    if (params is None):
        return cons(pinfo, aset)
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        if al_equal(ty, "val"):
            return xa_air_ipa_seed_bp(tail(params), al_wrap((j + 1)), bname, map_put(pinfo, nm, cons(bname, j)), map_put(aset, nm, True))
        else:
            return xa_air_ipa_seed_bp(tail(params), al_wrap((j + 1)), bname, pinfo, aset)

# Seeds candidate alias block parameters across blocks `1..nb-1`.
def xa_air_ipa_seed_blks(blocks, b: int, nb: int, pinfo, aset):
    if (b >= nb):
        return cons(pinfo, aset)
    else:
        blk = al_vec_ref(blocks, b)
        r = xa_air_ipa_seed_bp(xa_air_blk_params(blk), 0, xa_air_blk_name(blk), pinfo, aset)
        return xa_air_ipa_seed_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))

# Prunes one round of candidate block parameters whose incoming edges are not all in `aset`.
def xa_air_ipa_prune_bp(ks, pinfo, inc, aset, chg):
    if (ks is None):
        return cons(aset, chg)
    else:
        nm = head(ks)
        pj = pinfo.get(nm)
        edges = inc.get(head(pj))
        ok = (xa_air_ipa_edges_all_in_p(edges, tail(pj), aset) if pairp(edges) else None)
        if al_truthy(ok):
            return xa_air_ipa_prune_bp(tail(ks), pinfo, inc, aset, chg)
        else:
            return xa_air_ipa_prune_bp(tail(ks), pinfo, inc, map_del(aset, nm), True)

# Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`.
def xa_air_ipa_alias_gfp(pinfo, inc, aset, fuel: int):
    if (fuel <= 0):
        return aset
    else:
        r = xa_air_ipa_prune_bp(map_keys(pinfo), pinfo, inc, aset, None)
        if al_truthy(tail(r)):
            return xa_air_ipa_alias_gfp(pinfo, inc, head(r), al_wrap((fuel - 1)))
        else:
            return head(r)

# Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it.
def xa_air_ipa_hof_aliases(hof, idx: int):
    blocks = xa_air_fn_blocks(hof)
    nb = al_len(blocks)
    e = blocks[0]
    p = nth(idx, xa_air_blk_params(e))
    if ((p is None) or (not al_equal(str(xa_air_v_param_type(p)), "val"))):
        return None
    else:
        root = xa_air_v_param_name(p)
        inc = xa_air_ipa_collect_inc(blocks, 0, nb, {})
        sd = xa_air_ipa_seed_blks(blocks, 1, nb, {}, map_put({}, root, True))
        aset = xa_air_ipa_alias_gfp(head(sd), inc, tail(sd), al_wrap((al_len(head(sd)) + 2)))
        e_edges = inc.get(xa_air_blk_name(e))
        if ((e_edges is None) or al_truthy(xa_air_ipa_edges_all_in_p(e_edges, idx, aset))):
            return aset
        else:
            return None

# Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape.
def xa_air_ipa_hof_cls_inst(ins, key, hof_name, hof_params, hof_rets, idx: int, larity: int, vt, aset, sites):
    args = xa_air_inst_args(ins)
    if (not al_truthy(xa_air_ipa_ops_ref_p(args, aset))):
        return sites
    else:
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        if (al_equal(op, "call.clo") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in aset) and
            (not al_truthy(xa_air_ipa_ops_ref_p(tail(args), aset))) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), "val") and
            al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins))) and
            al_num_eq(xa_list_len(tail(args)), larity) and
            al_truthy(xa_air_ipa_ops_all_val_p(tail(args), vt))):
            return map_put(sites, key, sym("clo"))
        elif (al_equal(op, "call.rt") and
            pairp(args) and
            pairp(tail(args)) and
            al_equal(xa_air_v_callee_name(args), "rt_b_funcall") and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, args)) in aset) and
            (not al_truthy(xa_air_ipa_ops_ref_p(tail(tail(args)), aset))) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), "val") and
            al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins))) and
            al_num_eq(xa_list_len(tail(tail(args))), larity) and
            al_truthy(xa_air_ipa_ops_all_val_p(tail(tail(args)), vt))):
            return map_put(sites, key, sym("fc"))
        elif (al_equal(op, "call") and
            pairp(args) and
            al_equal(xa_air_v_callee_name(args), hof_name) and
            al_truthy(xa_air_ipa_call_ok_p(ins, vt)) and
            al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), hof_params, vt)) and
            al_truthy(xa_air_opt_h_inline_dsts_match_p(dsts, hof_rets)) and
            al_truthy((
                lambda a:
                    (
                        al_bool((not (a is None))) and
                        (al_eq(xa_air_v_op_tag(a), sym("var")) and al_bool((xa_air_v_op_arg1(a) in aset)))
                    )
            )(nth(idx, tail(args)))) and
            (not al_truthy(xa_air_ipa_ops_ref_except_p(tail(args), 0, idx, aset)))):
            return map_put(sites, key, sym("self"))
        else:
            return None

# Classifies all instructions of block `b` inside `hof`.
def xa_air_ipa_hof_cls_insts(insts, i: int, n: int, b: int, hof_name, hof_params, hof_rets, idx: int, larity: int, vt, aset, sites):
    if (sites is None):
        return None
    elif (i >= n):
        return sites
    else:
        ns = xa_air_ipa_hof_cls_inst(al_vec_ref(insts, i), xa_air_sroa_key(b, i), hof_name, hof_params, hof_rets, idx, larity, vt, aset, sites)
        return xa_air_ipa_hof_cls_insts(insts, al_wrap((i + 1)), n, b, hof_name, hof_params, hof_rets, idx, larity, vt, aset, ns)

# Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`.
def xa_air_ipa_hof_edge_ok_p(bargs, tparams, aset):
    if ((bargs is None) and (tparams is None)):
        return True
    elif ((bargs is None) or (tparams is None)):
        return None
    else:
        a = head(bargs)
        tp = head(tparams)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            (xa_air_v_op_arg1(a) in aset) and
            (not (xa_air_v_param_name(tp) in aset))):
            return None
        else:
            return xa_air_ipa_hof_edge_ok_p(tail(bargs), tail(tparams), aset)

# Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes.
def xa_air_ipa_hof_branch_ok_p(ops, blocks, blkidx, aset):
    if (ops is None):
        return True
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            if (nth(1, op) in aset):
                return None
            else:
                return xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)
        elif al_eq(tag, sym("blk-ref")):
            bi = blkidx.get(nth(1, op))
            if ((bi is None) or
                (not al_truthy(xa_air_ipa_hof_edge_ok_p(nth(2, op), xa_air_blk_params(al_vec_ref(blocks, bi)), aset)))):
                return None
            else:
                return xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_ipa_hof_branch_ok_p(cons(nth(2, op), tail(ops)), blocks, blkidx, aset)
        else:
            return xa_air_ipa_hof_branch_ok_p(tail(ops), blocks, blkidx, aset)

# Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape.
def xa_air_ipa_hof_cls_term(term, b: int, blocks, blkidx, hof_name, hof_params, hof_rets, idx: int, larity: int, vt, aset, tsites):
    if (term is None):
        return tsites
    else:
        args = xa_air_term_args(term)
        if (not al_truthy(xa_air_ipa_ops_ref_p(args, aset))):
            return tsites
        else:
            op = str(xa_air_term_op(term))
            if (al_equal(op, "jump") or al_equal(op, "br") or al_equal(op, "switch")):
                if al_truthy(xa_air_ipa_hof_branch_ok_p(args, blocks, blkidx, aset)):
                    return tsites
                else:
                    return None
            elif (al_equal(op, "tailcall.clo") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in aset) and
                (not al_truthy(xa_air_ipa_ops_ref_p(tail(args), aset))) and
                al_equal(hof_rets, ["val"]) and
                al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term))) and
                al_num_eq(xa_list_len(tail(args)), larity) and
                al_truthy(xa_air_ipa_ops_all_val_p(tail(args), vt))):
                return map_put(tsites, b, sym("tail-clo"))
            elif (al_equal(op, "tailcall") and
                pairp(args) and
                al_equal(xa_air_v_callee_name(args), hof_name) and
                (xa_air_term_attrs(term) is None) and
                al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), hof_params, vt)) and
                al_truthy((
                    lambda a:
                        (
                            al_bool((not (a is None))) and
                            (al_eq(xa_air_v_op_tag(a), sym("var")) and al_bool((xa_air_v_op_arg1(a) in aset)))
                        )
                )(nth(idx, tail(args)))) and
                (not al_truthy(xa_air_ipa_ops_ref_except_p(tail(args), 0, idx, aset)))):
                return map_put(tsites, b, sym("tail-self"))
            else:
                return None

# True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`).
def xa_air_ipa_has_invoke_p(ks, m):
    if (ks is None):
        return None
    elif al_truthy((
        lambda v:
            (al_eq(v, sym("clo")) or (al_eq(v, sym("fc")) or al_eq(v, sym("tail-clo"))))
    )(m.get(head(ks)))):
        return True
    else:
        return xa_air_ipa_has_invoke_p(tail(ks), m)

# Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil.
def xa_air_ipa_hof_scan_blks(blocks, b: int, nb: int, blkidx, hof_name, hof_params, hof_rets, idx: int, larity: int, vt, aset, sites, tsites):
    if (b >= nb):
        if (al_truthy(xa_air_ipa_has_invoke_p(map_keys(sites), sites)) or
            al_truthy(xa_air_ipa_has_invoke_p(map_keys(tsites), tsites))):
            return [aset, sites, tsites]
        else:
            return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        s1 = xa_air_ipa_hof_cls_insts(insts, 0, al_len(insts), b, hof_name, hof_params, hof_rets, idx, larity, vt, aset, sites)
        if (s1 is None):
            return None
        else:
            t1 = xa_air_ipa_hof_cls_term(xa_air_blk_term(blk), b, blocks, blkidx, hof_name, hof_params, hof_rets, idx, larity, vt, aset, tsites)
            if (t1 is None):
                return None
            else:
                return xa_air_ipa_hof_scan_blks(blocks, al_wrap((b + 1)), nb, blkidx, hof_name, hof_params, hof_rets, idx, larity, vt, aset, s1, t1)

# Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`.
def xa_air_ipa_hof_analyze(hof, idx: int, larity: int):
    aset = xa_air_ipa_hof_aliases(hof, idx)
    if (aset is None):
        return None
    else:
        blocks = xa_air_fn_blocks(hof)
        return xa_air_ipa_hof_scan_blks(blocks, 0, al_len(blocks), xa_air_fn_blkidx(hof), xa_air_fn_name(hof), xa_air_fn_params(hof), xa_air_fn_rets(hof), idx, larity, xa_air_fn_valtbl(hof), aset, {}, {})

# Drops parameters whose names belong to `aset` from `params`.
def xa_air_ipa_drop_alias_params(params, aset, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        return xa_air_ipa_drop_alias_params(tail(params), aset, (acc if (xa_air_v_param_name(p) in aset) else cons(p, acc)))

# Drops edge arguments corresponding to target block parameters in `aset`.
def xa_air_ipa_drop_alias_args(bargs, tparams, aset, acc):
    if ((bargs is None) or (tparams is None)):
        return reverse(acc)
    else:
        return xa_air_ipa_drop_alias_args(tail(bargs), tail(tparams), aset, (acc if (xa_air_v_param_name(head(tparams)) in aset) else cons(head(bargs), acc)))

# Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
def xa_air_ipa_hof_rw_blk_ref(op, blocks, blkidx, entry_name, cap_vars, aset):
    bn = nth(1, op)
    bi = blkidx.get(bn)
    tparams = xa_air_blk_params(al_vec_ref(blocks, bi))
    kept = xa_air_ipa_drop_alias_args(nth(2, op), tparams, aset, None)
    nargs = (xa_append_fast(cap_vars, kept) if al_equal(bn, entry_name) else kept)
    return [sym("blk-ref"), bn, nargs]

# Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
def xa_air_ipa_hof_rw_term_ops(ops, blocks, blkidx, entry_name, cap_vars, aset, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons(xa_air_ipa_hof_rw_blk_ref(op, blocks, blkidx, entry_name, cap_vars, aset), acc))
        elif al_eq(tag, sym("sw-arm")):
            tgt = nth(2, op)
            nr = (
                xa_air_ipa_hof_rw_blk_ref(tgt, blocks, blkidx, entry_name, cap_vars, aset)
                if (pairp(tgt) and al_eq(head(tgt), sym("blk-ref")))
                else tgt
            )
            return xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons([sym("sw-arm"), nth(1, op), nr], acc))
        else:
            return xa_air_ipa_hof_rw_term_ops(tail(ops), blocks, blkidx, entry_name, cap_vars, aset, cons(op, acc))

# Rewrites one block's instructions for a specialized HOF clone.
def xa_air_ipa_hof_rw_insts(insts, i: int, n: int, b: int, sites, lam_tgt, new_name, cap_vars, idx: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        s = sites.get(xa_air_sroa_key(b, i))
        args = xa_air_inst_args(ins)
        nins = (xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons([sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(args))),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) if al_eq(s, sym("clo")) else (xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons([sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(tail(args)))),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) if al_eq(s, sym("fc")) else (xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            cons(
                [sym("imm-sym"), new_name],
                xa_append_fast(cap_vars, xa_air_sroa_drop_nth(tail(args), idx, None))
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), None)
        ) if al_eq(s, sym("self")) else ins)))
        return xa_air_ipa_hof_rw_insts(insts, al_wrap((i + 1)), n, b, sites, lam_tgt, new_name, cap_vars, idx, cons(nins, acc))

# Rewrites all blocks of `hof` into its specialized clone body.
def xa_air_ipa_hof_rw_blks(blocks, b: int, nb: int, blkidx, entry_name, pre, cap_vars, idx: int, lam_tgt, new_name, aset, sites, tsites, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ninsts = xa_air_ipa_hof_rw_insts(insts, 0, al_len(insts), b, sites, lam_tgt, new_name, cap_vars, idx, None)
        bparams0 = xa_air_ipa_drop_alias_params(xa_air_blk_params(blk), aset, None)
        nbparams = (xa_append_fast(pre, bparams0) if al_num_eq(b, 0) else bparams0)
        t0 = xa_air_blk_term(blk)
        ts = tsites.get(b)
        nterm = (xa_air_mk_term(
            "tailcall",
            cons([sym("imm-sym"), lam_tgt], xa_append_fast(cap_vars, tail(xa_air_term_args(t0)))),
            xa_air_term_src(t0),
            None
        ) if al_eq(ts, sym("tail-clo")) else (xa_air_mk_term(
            "tailcall",
            cons(
                [sym("imm-sym"), new_name],
                xa_append_fast(cap_vars, xa_air_sroa_drop_nth(tail(xa_air_term_args(t0)), idx, None))
            ),
            xa_air_term_src(t0),
            None
        ) if al_eq(ts, sym("tail-self")) else (t0 if (t0 is None) else xa_air_mk_term(
            xa_air_term_op(t0),
            xa_air_ipa_hof_rw_term_ops(xa_air_term_args(t0), blocks, blkidx, entry_name, cap_vars, aset, None),
            xa_air_term_src(t0),
            xa_air_term_attrs(t0)
        ))))
        return xa_air_ipa_hof_rw_blks(blocks, al_wrap((b + 1)), nb, blkidx, entry_name, pre, cap_vars, idx, lam_tgt, new_name, aset, sites, tsites, cons(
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

# Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params.
def xa_air_ipa_hof_clone(hof, idx: int, new_name, lam_tgt, ncaps: int, an, caller_attrs):
    blocks = xa_air_fn_blocks(hof)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(hof)
    entry_name = xa_air_blk_name(blocks[0])
    pre = xa_air_sroa_cap_params(ncaps, 0, xa_air_sroa_defnames(blocks, 0, nb, {}), {}, None)
    cap_vars = xa_air_sroa_param_vars(pre, None)
    nblks = xa_air_ipa_hof_rw_blks(blocks, 0, nb, blkidx, entry_name, pre, cap_vars, idx, lam_tgt, new_name, nth(0, an), nth(1, an), nth(2, an), None)
    nparams = xa_append_fast(pre, xa_air_sroa_drop_nth(xa_air_fn_params(hof), idx, None))
    nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(hof), caller_attrs, xa_air_ipa_origin_name(hof))
    return xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            new_name,
            nparams,
            xa_air_fn_rets(hof),
            xa_air_fn_effects(hof),
            xa_air_fn_caps(hof),
            nblks,
            {},
            None,
            {},
            nattrs
        ),
        nblks
    )

# Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
# Returns `(idx lam-name lam-fn caps nc an)` or nil.
def xa_air_ipa_pick_hof_arg(cargs, idx: int, caller, hof, fm):
    if (cargs is None):
        return None
    else:
        orig = xa_air_ipa_clo_origin(head(cargs), caller, fm)
        if (orig is None):
            return xa_air_ipa_pick_hof_arg(tail(cargs), al_wrap((idx + 1)), caller, hof, fm)
        else:
            lfn = nth(1, orig)
            hcaps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(hof))
            lcaps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(lfn))
            an = (
                xa_air_ipa_hof_analyze(hof, idx, xa_list_len(xa_air_fn_params(lfn)))
                if al_truthy(xa_air_cap_allowed_p(lcaps, hcaps))
                else None
            )
            if (not (an is None)):
                return [idx, nth(0, orig), lfn, nth(2, orig), nth(3, orig), an]
            else:
                return xa_air_ipa_pick_hof_arg(tail(cargs), al_wrap((idx + 1)), caller, hof, fm)

# Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
# State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
def xa_air_ipa_get_lam_tgt(lname, lfn, nc: int, caller_attrs, st):
    if al_num_eq(nc, 0):
        return cons(lname, st)
    else:
        lcache = nth(1, st)
        lkey = (lname + (":" + str(nc)))
        hit = lcache.get(lkey)
        if (not (hit is None)):
            return cons(hit, st)
        else:
            fr = xa_air_ipa_fresh_name("lam", nth(5, st), nth(0, st))
            enm = head(fr)
            nid = tail(fr)
            ef0 = xa_air_sroa_env_fn(lfn, nc, enm)
            if (ef0 is None):
                return None
            else:
                ef = xa_air_mk_fn(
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
                )
                st2 = [
                    map_put(nth(0, st), enm, ef),
                    map_put(lcache, lkey, enm),
                    nth(2, st),
                    nth(3, st),
                    nth(4, st),
                    nid,
                    cons(ef, nth(6, st))
                ]
                return cons(enm, st2)

# Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
# Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
# integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
def xa_air_ipa_get_hof_spec(hof, idx: int, lname, lfn, nc: int, an, caller_attrs, st):
    hname = xa_air_fn_name(hof)
    hcache = nth(2, st)
    hkey = (str(idx) + (":" + (str(nc) + (":" + (str(al_len(hname)) + (":" + (hname + lname)))))))
    hit = hcache.get(hkey)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        pc = xa_air_ipa_get_cnt(nth(3, st), hname)
        tc = nth(4, st)
        if ((pc >= 4) or (tc >= 24)):
            return None
        else:
            lr = xa_air_ipa_get_lam_tgt(lname, lfn, nc, caller_attrs, st)
            if (lr is None):
                return None
            else:
                ltgt = head(lr)
                st1 = tail(lr)
                fr = xa_air_ipa_fresh_name("hof", nth(5, st1), nth(0, st1))
                snm = head(fr)
                nid = tail(fr)
                sfn = xa_air_ipa_hof_clone(hof, idx, snm, ltgt, nc, an, caller_attrs)
                st2 = [
                    map_put(nth(0, st1), snm, sfn),
                    nth(1, st1),
                    map_put(nth(2, st1), hkey, snm),
                    map_put(nth(3, st1), hname, al_wrap((pc + 1))),
                    al_wrap((tc + 1)),
                    nid,
                    cons(sfn, nth(6, st1))
                ]
                return cons(snm, st2)

# Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`.
def xa_air_ipa_hof_rw_call(ins, caller, caller_caps, st):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    vt = xa_air_fn_valtbl(caller)
    if (not (al_equal(op, "call") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_truthy(xa_air_ipa_call_ok_p(ins, vt)))):
        return [ins, st, None]
    else:
        hname = str(xa_air_v_op_arg1(head(args)))
        hof = (None if al_equal(hname, xa_air_fn_name(caller)) else (nth(0, st)).get(hname))
        if ((hof is None) or
            (not al_truthy(xa_air_ipa_callee_ok_p(hof, 180))) or
            (not al_truthy(xa_air_cap_allowed_p((lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(hof)), caller_caps))) or
            (not al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hof), vt))) or
            (not al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hof))))):
            return [ins, st, None]
        else:
            pick = xa_air_ipa_pick_hof_arg(tail(args), 0, caller, hof, nth(0, st))
            if (pick is None):
                return [ins, st, None]
            else:
                sr = xa_air_ipa_get_hof_spec(hof, nth(0, pick), nth(1, pick), nth(2, pick), nth(4, pick), nth(5, pick), xa_air_fn_attrs(caller), st)
                if (sr is None):
                    return [ins, st, None]
                else:
                    snm = head(sr)
                    nargs = cons(
                        [sym("imm-sym"), snm],
                        xa_append_fast(nth(3, pick), xa_air_sroa_drop_nth(tail(args), nth(0, pick), None))
                    )
                    nins = xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call",
                        nargs,
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), None)
                    )
                    return [nins, tail(sr), True]

# Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`.
def xa_air_ipa_hof_rw_tail(term, caller, caller_caps, st):
    if ((term is None) or
        (not al_equal(str(xa_air_term_op(term)), "tailcall")) or
        (not (xa_air_term_attrs(term) is None))):
        return [term, st, None]
    else:
        args = xa_air_term_args(term)
        vt = xa_air_fn_valtbl(caller)
        if (not (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))):
            return [term, st, None]
        else:
            hname = str(xa_air_v_op_arg1(head(args)))
            hof = (None if al_equal(hname, xa_air_fn_name(caller)) else (nth(0, st)).get(hname))
            if ((hof is None) or
                (not al_truthy(xa_air_ipa_callee_ok_p(hof, 180))) or
                (not al_truthy(xa_air_cap_allowed_p((lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(hof)), caller_caps))) or
                (not al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hof), vt))) or
                (not al_equal(xa_air_fn_rets(hof), xa_air_fn_rets(caller)))):
                return [term, st, None]
            else:
                pick = xa_air_ipa_pick_hof_arg(tail(args), 0, caller, hof, nth(0, st))
                if (pick is None):
                    return [term, st, None]
                else:
                    sr = xa_air_ipa_get_hof_spec(hof, nth(0, pick), nth(1, pick), nth(2, pick), nth(4, pick), nth(5, pick), xa_air_fn_attrs(caller), st)
                    if (sr is None):
                        return [term, st, None]
                    else:
                        snm = head(sr)
                        nargs = cons(
                            [sym("imm-sym"), snm],
                            xa_append_fast(nth(3, pick), xa_air_sroa_drop_nth(tail(args), nth(0, pick), None))
                        )
                        nterm = xa_air_mk_term("tailcall", nargs, xa_air_term_src(term), None)
                        return [nterm, tail(sr), True]

# Rewrites instructions of one caller block for HOF specialization.
def xa_air_ipa_hof_caller_insts(insts, i: int, n: int, caller, caller_caps, st, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), st, chg]
    else:
        r = xa_air_ipa_hof_rw_call(al_vec_ref(insts, i), caller, caller_caps, st)
        return xa_air_ipa_hof_caller_insts(insts, al_wrap((i + 1)), n, caller, caller_caps, nth(1, r), cons(nth(0, r), acc), (chg if al_truthy(chg) else nth(2, r)))

# Rewrites all blocks of `caller` for HOF specialization.
def xa_air_ipa_hof_caller_blks(blocks, b: int, nb: int, caller, caller_caps, st, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), st, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa_hof_caller_insts(insts, 0, al_len(insts), caller, caller_caps, st, None, None)
        tr = xa_air_ipa_hof_rw_tail(xa_air_blk_term(blk), caller, caller_caps, nth(1, ir))
        bchg = al_or(nth(2, ir), lambda: nth(2, tr))
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nth(0, tr),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_ipa_hof_caller_blks(blocks, al_wrap((b + 1)), nb, caller, caller_caps, nth(1, tr), cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Drops unused `h.clo.new` instructions in one block after HOF specialization.
def xa_air_ipa_drop_dead_clo_insts(insts, i: int, n: int, uses, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        dead = (
            al_bool((not (d0 is None))) and
            (al_equal(str(xa_air_inst_op(ins)), "h.clo.new") and al_bool((not (d0 in uses))))
        )
        return xa_air_ipa_drop_dead_clo_insts(insts, al_wrap((i + 1)), n, uses, (acc if al_truthy(dead) else cons(ins, acc)), (chg if al_truthy(chg) else dead))

# Drops unused `h.clo.new` instructions across all blocks of a rewritten caller.
def xa_air_ipa_drop_dead_clo_blks(blocks, b: int, nb: int, uses, acc, chg):
    if (b >= nb):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return blocks
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_ipa_drop_dead_clo_insts(insts, 0, al_len(insts), uses, None, None)
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(tail(r))
            else blk
        )
        return xa_air_ipa_drop_dead_clo_blks(blocks, al_wrap((b + 1)), nb, uses, cons(nblk, acc), (chg if al_truthy(chg) else tail(r)))

# True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`).
def xa_air_ipa_top_init_p(fn):
    nm = xa_air_fn_name(fn)
    n = al_len(nm)
    return (
        True
        if al_equal(nm, "__air_top_init")
        else (string_eq_at(nm, 0, "__air_top_init_") if (n > 15) else None)
    )

# True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
# closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
def xa_air_ipa_blks_clo_new_p(blocks, b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda insts:
            xa_air_ipa_insts_clo_new_p(insts, 0, al_len(insts))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_ipa_blks_clo_new_p(blocks, al_wrap((b + 1)), nb)

# True when an instruction of `insts` from `i` is an `h.clo.new`.
def xa_air_ipa_insts_clo_new_p(insts, i: int, n: int):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "h.clo.new"):
        return True
    else:
        return xa_air_ipa_insts_clo_new_p(insts, al_wrap((i + 1)), n)

# Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`.
def xa_air_ipa_hof_caller(fn, st):
    if ((not al_truthy(xa_air_ipa_loop_opt_p(fn))) or
        al_truthy(xa_air_ipa_top_init_p(fn)) or
        (not al_truthy(xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)))))):
        return cons(fn, st)
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        ccaps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(fn))
        r = xa_air_ipa_hof_caller_blks(blocks, 0, nb, fn, ccaps, st, None, None)
        if (not al_truthy(nth(2, r))):
            return cons(fn, nth(1, r))
        else:
            b1 = nth(0, r)
            uses = xa_air_opt_count_uses_blks(b1, 0, nb, {})
            b2 = xa_air_ipa_drop_dead_clo_blks(b1, 0, nb, uses, None, None)
            return cons(xa_air_opt_rebuild_fn(fn, b2), nth(1, r))

# Iterates Pass A across all module functions, returning `(funcs . final-st)`.
def xa_air_ipa_spec_hof_loop(fs, orig, st, acc, chg):
    if (fs is None):
        if (not al_truthy(chg)):
            return cons(orig, st)
        else:
            return cons(xa_append_fast(reverse(acc), reverse(nth(6, st))), st)
    else:
        fn = head(fs)
        r = xa_air_ipa_hof_caller(fn, st)
        nfn = head(r)
        return xa_air_ipa_spec_hof_loop(tail(fs), orig, tail(r), cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total).
def xa_air_ipa_spec_hof(funcs, data_kinds):
    if ((not al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) or
        (pairp(funcs) and
            (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "opt-size")) or
                al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "wasm-compact"))))):
        return funcs
    else:
        fm = xa_air_sroa_fn_map(funcs, {})
        st = [fm, {}, {}, {}, 0, 0, None]
        p1 = xa_air_ipa_spec_hof_loop(funcs, funcs, st, None, None)
        r1 = head(p1)
        st1 = tail(p1)
        out = (
            funcs
            if al_eq(r1, funcs)
            else (
                lambda fm2:
                    (
                        lambda st2:
                            head(xa_air_ipa_spec_hof_loop(r1, r1, st2, None, None))
                    )([fm2, nth(1, st1), nth(2, st1), nth(3, st1), nth(4, st1), nth(5, st1), None])
            )(xa_air_sroa_fn_map(r1, {}))
        )
        return xa_air_ipa_mark_sv_nomv(out)

# The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
# same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
# `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
# screened again. Returns `cands` itself when no function changed.
def xa_air_opt_h_inline_update_cands(old, new, data_kinds, rets_map, cands):
    if ((old is None) or (new is None)):
        return cands
    elif al_eq(head(old), head(new)):
        return xa_air_opt_h_inline_update_cands(tail(old), tail(new), data_kinds, rets_map, cands)
    else:
        fn = head(new)
        nm = xa_air_fn_name(fn)
        r = xa_air_opt_h_inline_build_cands_loop([fn], data_kinds, rets_map, {})
        nc = (map_put(cands, nm, r.get(nm)) if (nm in r) else (map_del(cands, nm) if (nm in cands) else cands))
        return xa_air_opt_h_inline_update_cands(tail(old), tail(new), data_kinds, rets_map, nc)

# True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
# xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
def xa_air_opt_h_inline_has_site_p(blocks, b: int, nb: int, cand_map, self):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda insts:
            xa_air_opt_h_inline_insts_site_p(insts, 0, al_len(insts), cand_map, self)
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_h_inline_has_site_p(blocks, al_wrap((b + 1)), nb, cand_map, self)

# True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`.
def xa_air_opt_h_inline_insts_site_p(insts, i: int, n: int, cand_map, self):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        cn = (
            xa_air_v_callee_name(xa_air_inst_args(ins))
            if al_equal(str(xa_air_inst_op(ins)), "call")
            else None
        )
        if (stringp(cn) and (cn in cand_map) and (not al_equal(cn, self))):
            return True
        else:
            return xa_air_opt_h_inline_insts_site_p(insts, al_wrap((i + 1)), n, cand_map, self)

# Runtime routines that read only the `f64` payload of their `val` arguments, never their identity.
def xa_air_sroa_bx_rt_p(rtn):
    return (
        al_equal(rtn, "rt_b_f64_add") or
        (
            al_equal(rtn, "rt_b_f64_sub") or
            (
                al_equal(rtn, "rt_b_f64_mul") or
                (
                    al_equal(rtn, "rt_b_f64_div") or
                    (
                        al_equal(rtn, "rt_b_f64_lt") or
                        (
                            al_equal(rtn, "rt_b_f64_gt") or
                            (
                                al_equal(rtn, "rt_b_f64_eq") or
                                (
                                    al_equal(rtn, "rt_b_f64_sqrt") or
                                    (
                                        al_equal(rtn, "rt_b_f64_floor") or
                                        (
                                            al_equal(rtn, "rt_b_f64_ceil") or
                                            (
                                                al_equal(rtn, "rt_b_f64_trunc") or
                                                (
                                                    al_equal(rtn, "rt_b_f64_to_bits") or
                                                    (al_equal(rtn, "rt_b_f64_to_int") or al_equal(rtn, "rt_b_f64_to_str"))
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

# Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
# 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
# offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
def xa_air_sroa_bx_use_class(opstr, args):
    if (al_equal(opstr, "h.f64.unbox") or
        al_equal(opstr, "h.is") or
        al_equal(opstr, "h.null?") or
        al_equal(opstr, "h.add") or
        al_equal(opstr, "h.sub") or
        al_equal(opstr, "h.mul") or
        al_equal(opstr, "h.div") or
        al_equal(opstr, "h.lt") or
        al_equal(opstr, "h.le") or
        al_equal(opstr, "h.gt") or
        al_equal(opstr, "h.ge")):
        return sym("value")
    elif (al_equal(opstr, "call.rt") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_truthy(xa_air_sroa_bx_rt_p(str(xa_air_v_op_arg1(head(args)))))):
        return sym("value")
    elif (al_equal(opstr, "call.rt") and
        al_num_eq(xa_list_len(args), 4) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_truthy(xa_air_opt_fset_rt_p(str(xa_air_v_op_arg1(head(args)))))):
        return sym("lane")
    elif (al_equal(opstr, "h.check") or al_equal(opstr, "h.refine")):
        return sym("alias")
    elif (al_equal(opstr, "l.load") and
        al_num_eq(xa_list_len(args), 3) and
        al_equal(xa_air_sroa_imm_type(nth(0, args)), "f64") and
        al_equal(xa_air_sroa_imm_int(nth(2, args)), 3)):
        return sym("load")
    else:
        return None

# True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
# `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
def xa_air_sroa_bx_def_f64_p(ins, opstr, args, dk):
    return al_or(
        xa_air_opt_h_facts_satisfy_p(xa_air_inst_facts(ins), "f64"),
        lambda: al_or(
            (
                lambda pf:
                    (xa_air_opt_h_fact_satisfy_p(pf, "f64") if (not (pf is None)) else None)
            )(xa_air_opt_h_def_proven_fact(opstr, args)),
            lambda: (
                al_equal(opstr, "h.const") and
                (
                    mapp(dk) and
                    (
                        pairp(args) and
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) and
                            al_equal(dk.get(str(xa_air_v_op_arg1(head(args)))), "f64")
                        )
                    )
                )
            )
        )
    )

# True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
# handler or across an arena exit keep the representation the region lowering expects).
def xa_air_sroa_bx_region_op_p(opstr):
    return (
        al_equal(opstr, "h.catch.enter") or
        (
            al_equal(opstr, "h.catch.exit") or
            (al_equal(opstr, "h.arena.enter") or al_equal(opstr, "h.arena.exit"))
        )
    )

# Adds the parameters whose facts prove `f64` to the set `fs`.
def xa_air_sroa_bx_param_f64s(ps, fs):
    if (ps is None):
        return fs
    elif (pairp(tail(head(ps))) and
        pairp(tail(tail(head(ps)))) and
        al_truthy(xa_air_opt_h_facts_satisfy_p(nth(2, head(ps)), "f64"))):
        return xa_air_sroa_bx_param_f64s(tail(ps), map_put(fs, nth(0, head(ps)), True))
    else:
        return xa_air_sroa_bx_param_f64s(tail(ps), fs)

# Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
# boxed function argument is reloaded) to the raw-available set `ra`.
def xa_air_sroa_bx_param_names(ps, ra):
    if (ps is None):
        return ra
    else:
        return xa_air_sroa_bx_param_names(tail(ps), map_put(ra, nth(0, head(ps)), True))

# True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
# `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
# (the box producers H-to-L may elide).
def xa_air_sroa_bx_raw_def_p(opstr, args, f64_p):
    return (
        True
        if al_equal(opstr, "h.const")
        else (
            True
            if al_equal(opstr, "h.f64.box")
            else (
                (
                    (
                        (
                            (
                                lambda rtn:
                                    al_or(string_eq_at(rtn, 0, "rt_b_f64"), lambda: string_eq_at(rtn, 0, "rt_b_f32_vec"))
                            )(str(xa_air_v_op_arg1(head(args))))
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(opstr, "call.rt")
                    else None
                )
                if al_truthy(f64_p)
                else None
            )
        )
    )

# Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
# sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
# the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
def xa_air_sroa_bx_scan_insts(insts, i, n, dk, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        opstr = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        a0 = (xa_air_sroa_vname(head(args)) if pairp(args) else None)
        a1 = (xa_air_sroa_vname(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
        one = (al_bool((not (a0 is None))) and al_bool((tail(args) is None)))
        rg = al_or(nth(4, st), lambda: xa_air_sroa_bx_region_op_p(opstr))
        f64_p = (xa_air_sroa_bx_def_f64_p(ins, opstr, args, dk) if (not (d0 is None)) else None)
        return xa_air_sroa_bx_scan_insts(insts, al_wrap((i + 1)), n, dk, (
            [nth(0, st), nth(1, st), nth(2, st), nth(3, st), rg, nth(5, st)]
            if (d0 is None)
            else [
                (
                    map_put(nth(0, st), d0, a0)
                    if (al_truthy(one) and al_equal(opstr, "h.f64.box"))
                    else nth(0, st)
                ),
                (
                    map_put(nth(1, st), d0, a0)
                    if (al_truthy(one) and al_equal(opstr, "h.f64.unbox"))
                    else nth(1, st)
                ),
                (map_put(nth(2, st), d0, a0) if (al_equal(opstr, "h.refine") and (not (a0 is None))) else (map_put(nth(2, st), d0, a1) if (al_equal(opstr, "h.check") and (not (a1 is None))) else nth(2, st))),
                (map_put(nth(3, st), d0, True) if al_truthy(f64_p) else nth(3, st)),
                rg,
                (
                    map_put(nth(5, st), d0, True)
                    if al_truthy(xa_air_sroa_bx_raw_def_p(opstr, args, f64_p))
                    else nth(5, st)
                )
            ]
        ))

# Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
# block name to its parameter list.
def xa_air_sroa_bx_scan(blocks, b, nb, dk, st, bps):
    if (b >= nb):
        return [nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), bps, nth(5, st)]
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        st1 = [
            nth(0, st),
            nth(1, st),
            nth(2, st),
            xa_air_sroa_bx_param_f64s(ps, nth(3, st)),
            al_or(nth(4, st), lambda: xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")),
            (nth(5, st) if al_num_eq(b, 0) else xa_air_sroa_bx_param_names(ps, nth(5, st)))
        ]
        return xa_air_sroa_bx_scan(blocks, al_wrap((b + 1)), nb, dk, xa_air_sroa_bx_scan_insts(insts, 0, al_len(insts), dk, st1), map_put(bps, xa_air_blk_name(blk), ps))

# Marks every variable of `ops` (block-reference arguments included) in the set `bad`.
def xa_air_sroa_bx_bad_ops(ops, bad):
    if (ops is None):
        return bad
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            return xa_air_sroa_bx_bad_ops(tail(ops), map_put(bad, nth(1, op), True))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_bx_bad_ops(xa_append_fast(nth(2, op), tail(ops)), bad)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_bx_bad_ops(cons(nth(2, op), tail(ops)), bad)
        else:
            return xa_air_sroa_bx_bad_ops(tail(ops), bad)

# Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does).
def xa_air_sroa_bx_dep(deps, m, n):
    return map_put(deps, m, cons(n, deps.get(m)))

# True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
# parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
def xa_air_sroa_bx_pinned_p(facts):
    return al_or(xa_air_v_has_fact_p(facts, "unique"), lambda: xa_air_v_has_fact_p(facts, "young"))

# Marks the parameters of `ps` with pinned facts in the set `bad`.
def xa_air_sroa_bx_pinned_params(ps, bad):
    if (ps is None):
        return bad
    elif (pairp(tail(head(ps))) and
        pairp(tail(tail(head(ps)))) and
        al_truthy(xa_air_sroa_bx_pinned_p(nth(2, head(ps))))):
        return xa_air_sroa_bx_pinned_params(tail(ps), map_put(bad, nth(0, head(ps)), True))
    else:
        return xa_air_sroa_bx_pinned_params(tail(ps), bad)

# Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
# identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
# results).
def xa_air_sroa_bx_use_insts(insts, i, n, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        opstr = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        cls = xa_air_sroa_bx_use_class(opstr, args)
        d0 = xa_air_sroa_dst1(ins)
        w = (None if (not al_eq(cls, sym("alias"))) else (xa_air_sroa_vname(head(args)) if al_equal(opstr, "h.refine") else xa_air_sroa_vname(nth(1, args))))
        st1 = (st if (al_eq(cls, sym("value")) or al_eq(cls, sym("load"))) else (cons(xa_air_sroa_bx_bad_ops([nth(1, args), nth(2, args)], head(st)), tail(st)) if al_eq(cls, sym("lane")) else (cons(head(st), xa_air_sroa_bx_dep(tail(st), d0, w)) if (al_eq(cls, sym("alias")) and (not (d0 is None)) and (not (w is None))) else cons(xa_air_sroa_bx_bad_ops(args, head(st)), tail(st)))))
        return xa_air_sroa_bx_use_insts(insts, al_wrap((i + 1)), n, (
            cons(map_put(head(st1), d0, True), tail(st1))
            if ((not (d0 is None)) and al_truthy(xa_air_sroa_bx_pinned_p(xa_air_inst_facts(ins))))
            else st1
        ))

# One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
# without a parameter is marked in `bad`.
def xa_air_sroa_bx_use_edge(args, ps, st):
    if (args is None):
        return st
    else:
        an = xa_air_sroa_vname(head(args))
        rest = (tail(ps) if pairp(ps) else None)
        if (an is None):
            return xa_air_sroa_bx_use_edge(tail(args), rest, st)
        elif (not pairp(ps)):
            return xa_air_sroa_bx_use_edge(tail(args), None, cons(map_put(head(st), an, True), tail(st)))
        else:
            return xa_air_sroa_bx_use_edge(tail(args), rest, cons(head(st), xa_air_sroa_bx_dep(tail(st), nth(0, head(ps)), an)))

# Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
# operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
def xa_air_sroa_bx_use_term(ops, bps, st):
    if (ops is None):
        return st
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            return xa_air_sroa_bx_use_term(tail(ops), bps, cons(map_put(head(st), nth(1, op), True), tail(st)))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_bx_use_term(tail(ops), bps, xa_air_sroa_bx_use_edge(nth(2, op), bps.get(nth(1, op)), st))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_bx_use_term(cons(nth(2, op), tail(ops)), bps, st)
        else:
            return xa_air_sroa_bx_use_term(tail(ops), bps, st)

# Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`.
def xa_air_sroa_bx_uses(blocks, b, nb, bps, st):
    if (b >= nb):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        st0 = cons(xa_air_sroa_bx_pinned_params(xa_air_blk_params(blk), head(st)), tail(st))
        st1 = xa_air_sroa_bx_use_insts(insts, 0, al_len(insts), st0)
        term = xa_air_blk_term(blk)
        return xa_air_sroa_bx_uses(blocks, al_wrap((b + 1)), nb, bps, (st1 if (term is None) else xa_air_sroa_bx_use_term(xa_air_term_args(term), bps, st1)))

# Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
# are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
def xa_air_sroa_bx_close(work, ns, bad, deps):
    if pairp(ns):
        if (head(ns) in bad):
            return xa_air_sroa_bx_close(work, tail(ns), bad, deps)
        else:
            return xa_air_sroa_bx_close(cons(head(ns), work), tail(ns), map_put(bad, head(ns), True), deps)
    elif (work is None):
        return bad
    else:
        return xa_air_sroa_bx_close(tail(work), deps.get(head(work)), bad, deps)

# The names among `ks` that `bad` holds (the seeds of the closure).
def xa_air_sroa_bx_seeds(ks, bad, acc):
    if (ks is None):
        return acc
    elif (head(ks) in bad):
        return xa_air_sroa_bx_seeds(tail(ks), bad, cons(head(ks), acc))
    else:
        return xa_air_sroa_bx_seeds(tail(ks), bad, acc)

# Source of `w` through `h.check` / `h.refine` aliases (bounded walk).
def xa_air_sroa_bx_root(w, al, fuel: int):
    s = al.get(w)
    if ((s is None) or (fuel <= 0)):
        return w
    else:
        return xa_air_sroa_bx_root(s, al, al_wrap((fuel - 1)))

# True when `w` (or the source it aliases) is a proven `f64`.
def xa_air_sroa_bx_proven_p(w, ctx):
    return (
        al_bool((not (w is None))) and
        (
            al_bool((w in nth(3, ctx))) or
            al_bool((xa_air_sroa_bx_root(w, nth(2, ctx), 16) in nth(3, ctx)))
        )
    )

# True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload.
def xa_air_sroa_bx_raw_p(w, ctx):
    return (
        al_bool((not (w is None))) and
        al_bool((xa_air_sroa_bx_root(w, nth(2, ctx), 16) in nth(6, ctx)))
    )

# Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
# not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
# instead, or nil when `b` is no box. `hit` says a box was already passed.
def xa_air_sroa_bx_chase(b, ctx, hit, fuel: int):
    x = (nth(0, ctx)).get(xa_air_sroa_bx_root(b, nth(2, ctx), 16))
    if (x is None):
        if al_truthy(hit):
            return cons(sym("op"), b)
        else:
            return None
    elif ((fuel <= 0) or (not (x in nth(1, ctx)))):
        return cons(sym("raw"), x)
    else:
        return xa_air_sroa_bx_chase((nth(1, ctx)).get(x), ctx, True, al_wrap((fuel - 1)))

# Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
# ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
# `(subst . uop)`.
def xa_air_sroa_bx_plan_ub(us, ctx, subst, uop):
    if (us is None):
        return cons(subst, uop)
    else:
        f = xa_air_sroa_bx_chase((nth(1, ctx)).get(head(us)), ctx, None, 16)
        return xa_air_sroa_bx_plan_ub(tail(us), ctx, (
            map_put(subst, head(us), [sym("var"), tail(f)])
            if (pairp(f) and al_eq(head(f), sym("raw")))
            else subst
        ), (
            map_put(uop, head(us), tail(f))
            if (pairp(f) and al_eq(head(f), sym("op")) and al_truthy(xa_air_sroa_bx_raw_p(tail(f), ctx)))
            else uop
        ))

# Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value.
def xa_air_sroa_bx_plan_bx(bs, ctx, bad, subst):
    if (bs is None):
        return subst
    else:
        w = (nth(1, ctx)).get((nth(0, ctx)).get(head(bs)))
        return xa_air_sroa_bx_plan_bx(tail(bs), ctx, bad, (
            map_put(subst, head(bs), [sym("var"), w])
            if ((not (w is None)) and
                (not (head(bs) in bad)) and
                al_truthy(xa_air_sroa_bx_proven_p(w, ctx)) and
                al_truthy(xa_air_sroa_bx_raw_p(w, ctx)))
            else subst
        ))

# Maps every name of `path` to the operand `op` in `out`.
def xa_air_sroa_bx_flat_put(path, op, out):
    if (path is None):
        return out
    else:
        return xa_air_sroa_bx_flat_put(tail(path), op, map_put(out, head(path), op))

# Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
# substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
def xa_air_sroa_bx_flat_one(k, subst, out, path, fuel: int):
    op = subst.get(k)
    nm = xa_air_sroa_vname(op)
    if (k in out):
        return xa_air_sroa_bx_flat_put(path, out.get(k), out)
    elif ((nm is None) or (not (nm in subst)) or (fuel <= 0)):
        return xa_air_sroa_bx_flat_put(cons(k, path), op, out)
    else:
        return xa_air_sroa_bx_flat_one(nm, subst, out, cons(k, path), al_wrap((fuel - 1)))

# `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
# reads one step however long a chain of re-boxes is. Linear in the substituted names.
def xa_air_sroa_bx_flatten(ks, subst, out):
    if (ks is None):
        return out
    else:
        return xa_air_sroa_bx_flatten(tail(ks), subst, xa_air_sroa_bx_flat_one(head(ks), subst, out, None, al_len(subst)))

# Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`.
def xa_air_sroa_bx_loads_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        bn = (
            xa_air_sroa_vname(nth(1, args))
            if al_eq(xa_air_sroa_bx_use_class(str(xa_air_inst_op(ins)), args), sym("load"))
            else None
        )
        return xa_air_sroa_bx_loads_insts(insts, al_wrap((i + 1)), n, (acc if (bn is None) else cons(bn, acc)))

# Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`.
def xa_air_sroa_bx_loads(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_bx_loads(blocks, al_wrap((b + 1)), nb, xa_air_sroa_bx_loads_insts(insts, 0, al_len(insts), acc))

# True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
# matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
def xa_air_sroa_bx_win_ok_p(kf, tf):
    if (kf is None):
        return True
    else:
        ki = xa_air_kind_info(tail(kf))
        if (ki is None):
            return True
        else:
            tg = (None if (tf is None) else tail(tf))
            return (
                (al_bool((not numberp(tg))) or al_bool(al_num_eq(tg, nth(1, ki)))) and
                (
                    al_bool((nth(2, ki) <= 3)) and
                    (al_bool((not (nth(4, ki) is None))) or al_bool((11 <= al_wrap((nth(3, ki) + 8)))))
                )
            )

# Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
# `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
# crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
def xa_air_sroa_bx_walk(cur, vt, blocks, subst, kf, tf, crossed, vis, steps):
    if ((cur is None) or (steps >= 64) or al_truthy(xa_sb_has_p(cur, vis))):
        return [kf, tf, crossed]
    else:
        vf = xa_air_v_val_facts(cur, vt)
        kf1 = (xa_air_v_get_fact(vf, "kind") if (kf is None) else kf)
        tf1 = (xa_air_v_get_fact(vf, "tag") if (tf is None) else tf)
        if ((not (kf1 is None)) and (not (tf1 is None))):
            return [kf1, tf1, crossed]
        else:
            ri = xa_air_v_refine_info(cur, vt, blocks)
            if (ri is None):
                ve = (xa_air_v_val_entry(cur, vt) if (kf1 is None) else None)
                return [
                    (cons(True, "f64") if ((not (ve is None)) and al_equal(str(nth(5, ve)), "h.f64.box")) else kf1),
                    tf1,
                    crossed
                ]
            else:
                rf = tail(ri)
                rfs = (None if (rf is None) else [rf])
                kf2 = (xa_air_v_get_fact(rfs, "kind") if ((kf1 is None) and (not (rfs is None))) else kf1)
                tf2 = (xa_air_v_get_fact(rfs, "tag") if ((tf1 is None) and (not (rfs is None))) else tf1)
                if ((not (kf2 is None)) and (not (tf2 is None))):
                    return [kf2, tf2, crossed]
                else:
                    p = head(ri)
                    hit = (al_bool((not (p is None))) and al_bool((p in subst)))
                    nxt = (xa_air_sroa_vname(subst.get(p)) if al_truthy(hit) else p)
                    cr1 = (cons(p, crossed) if al_truthy(hit) else crossed)
                    return xa_air_sroa_bx_walk(nxt, vt, blocks, subst, kf2, tf2, cr1, xa_sb_put(cur, True, vis), al_wrap((steps + 1)))

# Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
# load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
def xa_air_sroa_bx_check_loads(lds, vt, blocks, subst, subst0, chg):
    if (lds is None):
        return cons(subst0, chg)
    else:
        bn = head(lds)
        hit = al_bool((bn in subst))
        cur = (xa_air_sroa_vname(subst.get(bn)) if al_truthy(hit) else bn)
        cr0 = ([bn] if al_truthy(hit) else None)
        res = xa_air_sroa_bx_walk(cur, vt, blocks, subst, None, None, cr0, {}, 0)
        cr = nth(2, res)
        if (pairp(cr) and (not al_truthy(xa_air_sroa_bx_win_ok_p(nth(0, res), nth(1, res))))):
            return xa_air_sroa_bx_check_loads(tail(lds), vt, blocks, subst, map_del(subst0, head(cr)), True)
        else:
            return xa_air_sroa_bx_check_loads(tail(lds), vt, blocks, subst, subst0, chg)

# Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
# `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
def xa_air_sroa_bx_prune_loop(lds, vt, blocks, subst0):
    subst = xa_air_sroa_bx_flatten(map_keys(subst0), subst0, {})
    chk = xa_air_sroa_bx_check_loads(lds, vt, blocks, subst, subst0, None)
    if al_truthy(tail(chk)):
        return xa_air_sroa_bx_prune_loop(lds, vt, blocks, head(chk))
    else:
        return subst

# Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
# through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
def xa_air_sroa_bx_prune_loads(blocks, nb, vt, subst0):
    if (al_num_eq(al_len(subst0), 0) or (not mapp(vt))):
        return xa_air_sroa_bx_flatten(map_keys(subst0), subst0, {})
    else:
        lds = xa_air_sroa_bx_loads(blocks, 0, nb, None)
        if (lds is None):
            return xa_air_sroa_bx_flatten(map_keys(subst0), subst0, {})
        else:
            return xa_air_sroa_bx_prune_loop(lds, vt, blocks, subst0)

# Remaining use count of `nm` in `cnt` (0 when absent).
def xa_air_sroa_bx_nuse(nm, cnt):
    c = cnt.get(nm)
    if (c is None):
        return 0
    else:
        return c

# Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included).
def xa_air_sroa_bx_count_ops(ops, subst, cnt):
    if (ops is None):
        return cnt
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            nm = xa_air_sroa_vname(xa_air_sroa_resolve(op, subst, 64))
            return xa_air_sroa_bx_count_ops(tail(ops), subst, (cnt if (nm is None) else map_put(cnt, nm, al_wrap((xa_air_sroa_bx_nuse(nm, cnt) + 1)))))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_bx_count_ops(xa_append_fast(nth(2, op), tail(ops)), subst, cnt)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_bx_count_ops(cons(nth(2, op), tail(ops)), subst, cnt)
        else:
            return xa_air_sroa_bx_count_ops(tail(ops), subst, cnt)

# Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
# reads its new operand.
def xa_air_sroa_bx_inst_args(ins, d0, ctx):
    w = (None if (d0 is None) else (nth(5, ctx)).get(d0))
    if (w is None):
        return xa_air_inst_args(ins)
    else:
        return [[sym("var"), w]]

# Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results).
def xa_air_sroa_bx_count_insts(insts, i, n, ctx, subst, dd, cnt):
    if (i >= n):
        return cnt
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        return xa_air_sroa_bx_count_insts(insts, al_wrap((i + 1)), n, ctx, subst, dd, (
            cnt
            if ((not (d0 is None)) and (d0 in dd))
            else xa_air_sroa_bx_count_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), subst, cnt)
        ))

# Use counts after substitution over all blocks, terminators included.
def xa_air_sroa_bx_count(blocks, b, nb, ctx, subst, dd, cnt):
    if (b >= nb):
        return cnt
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        c1 = xa_air_sroa_bx_count_insts(insts, 0, al_len(insts), ctx, subst, dd, cnt)
        term = xa_air_blk_term(blk)
        return xa_air_sroa_bx_count(blocks, al_wrap((b + 1)), nb, ctx, subst, dd, (c1 if (term is None) else xa_air_sroa_bx_count_ops(xa_air_term_args(term), subst, c1)))

# Substituted operand name of a box or unbox `nm` after the rewrite.
def xa_air_sroa_bx_src(nm, ctx, subst):
    s = ((nth(0, ctx)).get(nm) if (nm in nth(0, ctx)) else ((nth(5, ctx)).get(nm) if (nm in nth(5, ctx)) else (nth(1, ctx)).get(nm)))
    if (s is None):
        return None
    else:
        return xa_air_sroa_vname(xa_air_sroa_resolve([sym("var"), s], subst, 64))

# True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted.
def xa_air_sroa_bx_deletable_p(nm, ctx, subst, dd):
    return (
        (
            (
                True
                if (nm in nth(0, ctx))
                else (
                    xa_air_sroa_bx_proven_p(xa_air_sroa_bx_src(nm, ctx, subst), ctx)
                    if (nm in nth(1, ctx))
                    else None
                )
            )
            if (not (nm in dd))
            else None
        )
        if (not (nm is None))
        else None
    )

# The names among `ks` that are deletable and have no uses left in `cnt`.
def xa_air_sroa_bx_dead_seeds(ks, ctx, subst, dd, cnt, acc):
    if (ks is None):
        return acc
    elif (al_num_eq(xa_air_sroa_bx_nuse(head(ks), cnt), 0) and
        al_truthy(xa_air_sroa_bx_deletable_p(head(ks), ctx, subst, dd))):
        return xa_air_sroa_bx_dead_seeds(tail(ks), ctx, subst, dd, cnt, cons(head(ks), acc))
    else:
        return xa_air_sroa_bx_dead_seeds(tail(ks), ctx, subst, dd, cnt, acc)

# Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
# is left deletable and unused. Returns the deleted set.
def xa_air_sroa_bx_dead(work, ctx, subst, dd, cnt):
    if (work is None):
        return dd
    elif (head(work) in dd):
        return xa_air_sroa_bx_dead(tail(work), ctx, subst, dd, cnt)
    else:
        nm = head(work)
        dd1 = map_put(dd, nm, True)
        s = xa_air_sroa_bx_src(nm, ctx, subst)
        c1 = (0 if (s is None) else al_wrap((xa_air_sroa_bx_nuse(s, cnt) - 1)))
        return xa_air_sroa_bx_dead((
            cons(s, tail(work))
            if (al_num_eq(c1, 0) and
                (not (s is None)) and
                al_truthy(xa_air_sroa_bx_deletable_p(s, ctx, subst, dd1)))
            else tail(work)
        ), ctx, subst, dd1, (cnt if (s is None) else map_put(cnt, s, (0 if (c1 < 0) else c1))))

# The deleted set: every substituted name, then the boxes and unboxes left without uses.
def xa_air_sroa_bx_dels(blocks, nb, ctx, subst):
    del0 = xa_air_sroa_bx_flat_put(map_keys(subst), True, {})
    cnt = xa_air_sroa_bx_count(blocks, 0, nb, ctx, subst, del0, {})
    ks = xa_append_fast(map_keys(nth(0, ctx)), map_keys(nth(1, ctx)))
    return xa_air_sroa_bx_dead(xa_air_sroa_bx_dead_seeds(ks, ctx, subst, del0, cnt, None), ctx, subst, del0, cnt)

# Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
# (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
def xa_air_sroa_bx_rw_insts(insts, i, n, ctx, tb, dd, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        re = (al_bool((not (d0 is None))) and al_bool((d0 in nth(5, ctx))))
        return xa_air_sroa_bx_rw_insts(insts, al_wrap((i + 1)), n, ctx, tb, dd, (
            acc
            if ((not (d0 is None)) and (d0 in dd))
            else cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_sroa_subst_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), tb, None),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    (
                        xa_air_opt_attrs_del(xa_air_inst_attrs(ins), "k0")
                        if al_truthy(re)
                        else xa_air_inst_attrs(ins)
                    )
                ),
                acc
            )
        ))

# Rewrites every block under the plan `tb`.
def xa_air_sroa_bx_rw_blocks(blocks, b, nb, ctx, tb, dd, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        nterm = (
            term
            if (term is None)
            else xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_sroa_subst_ops(xa_air_term_args(term), tb, None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        )
        return xa_air_sroa_bx_rw_blocks(blocks, al_wrap((b + 1)), nb, ctx, tb, dd, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sroa_bx_rw_insts(insts, 0, al_len(insts), ctx, tb, dd, None),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
# `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
# proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
# through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
def xa_air_sroa_bx_apply(fn, blocks, nb, sc):
    us = xa_air_sroa_bx_uses(blocks, 0, nb, nth(5, sc), cons({}, {}))
    bad = xa_air_sroa_bx_close(xa_air_sroa_bx_seeds(map_keys(tail(us)), head(us), None), None, head(us), tail(us))
    fs = xa_air_opt_edge_fed_params(blocks, nb, nth(5, sc), nth(3, sc))
    ctx0 = [nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), {}, nth(6, sc)]
    pu = xa_air_sroa_bx_plan_ub(map_keys(nth(1, sc)), ctx0, {}, {})
    ctx = [nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), tail(pu), nth(6, sc)]
    subst0 = xa_air_sroa_bx_plan_bx(map_keys(nth(0, sc)), ctx, bad, head(pu))
    subst = xa_air_sroa_bx_prune_loads(blocks, nb, xa_air_fn_valtbl(fn), subst0)
    dd = xa_air_sroa_bx_dels(blocks, nb, ctx, subst)
    if (al_num_eq(al_len(dd), 0) and al_num_eq(al_len(tail(pu)), 0)):
        return fn
    else:
        return xa_air_opt_rebuild_fn(
            fn,
            xa_air_sroa_bx_rw_blocks(blocks, 0, nb, ctx, [{}, subst, {}, {}, {}, None], dd, None)
        )

# True when an instruction of `insts` from `i` is an `h.f64.box`.
def xa_air_sroa_bx_has_box_insts(insts, i, n):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "h.f64.box"):
        return True
    else:
        return xa_air_sroa_bx_has_box_insts(insts, al_wrap((i + 1)), n)

# True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan).
def xa_air_sroa_bx_has_box_p(blocks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda insts:
            xa_air_sroa_bx_has_box_insts(insts, 0, al_len(insts))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_sroa_bx_has_box_p(blocks, al_wrap((b + 1)), nb)

# Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
# the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
# or nil.
def xa_air_sroa_bx_raw_box_op(insts, i: int, n: int, uses):
    if (al_wrap((i + 2)) >= n):
        return None
    else:
        a = al_vec_ref(insts, i)
        s = al_vec_ref(insts, al_wrap((i + 1)))
        t2 = al_vec_ref(insts, al_wrap((i + 2)))
        aa = xa_air_inst_args(a)
        sa = xa_air_inst_args(s)
        ta = xa_air_inst_args(t2)
        p = xa_air_sroa_dst1(a)
        if ((not (p is None)) and
            al_equal(str(xa_air_inst_op(a)), "l.alloc") and
            al_equal(xa_air_sroa_imm_int(nth(0, aa)), 16) and
            al_equal(xa_air_sroa_imm_int(nth(1, aa)), 4312) and
            al_num_eq(xa_air_ipa_get_cnt(uses, p), 2) and
            al_equal(str(xa_air_inst_op(s)), "l.store") and
            al_num_eq(xa_list_len(sa), 4) and
            al_equal(xa_air_sroa_imm_type(nth(0, sa)), "f64") and
            al_equal(xa_air_sroa_vname(nth(1, sa)), p) and
            al_equal(xa_air_sroa_imm_int(nth(2, sa)), 8) and
            al_equal(str(xa_air_inst_op(t2)), "l.tag") and
            (not (xa_air_sroa_dst1(t2) is None)) and
            al_num_eq(xa_list_len(ta), 2) and
            al_equal(xa_air_sroa_vname(nth(0, ta)), p) and
            al_equal(xa_air_sroa_imm_int(nth(1, ta)), 5)):
            return nth(3, sa)
        else:
            return None

# Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
# `(insts-rev . changed)`.
def xa_air_sroa_bx_canon_insts(insts, i: int, n: int, uses, acc, chg):
    if (i >= n):
        return cons(acc, chg)
    else:
        x = xa_air_sroa_bx_raw_box_op(insts, i, n, uses)
        if (x is None):
            return xa_air_sroa_bx_canon_insts(insts, al_wrap((i + 1)), n, uses, cons(al_vec_ref(insts, i), acc), chg)
        else:
            t2 = al_vec_ref(insts, al_wrap((i + 2)))
            return xa_air_sroa_bx_canon_insts(insts, al_wrap((i + 3)), n, uses, cons(
                xa_air_mk_inst(xa_air_inst_dsts(t2), "h.f64.box", [x], [["kind", "f64"]], xa_air_inst_src(t2), None),
                acc
            ), True)

# Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds.
def xa_air_sroa_bx_canon_blks(blocks, b: int, nb: int, uses, acc, chg):
    if (b >= nb):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_sroa_bx_canon_insts(insts, 0, al_len(insts), uses, None, None)
        return xa_air_sroa_bx_canon_blks(blocks, al_wrap((b + 1)), nb, uses, cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(head(r))),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(tail(r))
                else blk
            ),
            acc
        ), (chg if al_truthy(chg) else tail(r)))

# `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them.
def xa_air_sroa_bx_canon(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    r = xa_air_sroa_bx_canon_blks(blocks, 0, nb, xa_air_opt_count_uses_blks(blocks, 0, nb, {}), None, None)
    if (r is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, r)

# f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
# raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
# arena region or a handler block, or nothing changes.
def xa_air_sroa_bx_fn(fn0, dk):
    fn = xa_air_sroa_bx_canon(fn0)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (not al_truthy(xa_air_sroa_bx_has_box_p(blocks, 0, nb))):
        return fn0
    else:
        sc = xa_air_sroa_bx_scan(blocks, 0, nb, dk, [{}, {}, {}, {}, None, {}], {})
        if (al_num_eq(al_len(nth(0, sc)), 0) or al_truthy(nth(4, sc))):
            return fn0
        else:
            return xa_air_sroa_bx_apply(fn, blocks, nb, sc)

# Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
# function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
def xa_air_ipa_st_src_a():
    lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    nolo = "    (attrs (effects read write alloc move hp trap div))\n"
    return ("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n" + lo + "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n" + "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n" + "    (block bd ()\n      (= (iv val) (l.fix.word i))\n" + "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n" + "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n" + "    (block ex ()\n      (ret a)))\n" + "  (func hof_bad_arity ((f val) (a val)) -> (val)\n" + lo + "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n" + "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n" + "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n" + "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n" + "      (= (y val) (h.fx.add a m))\n      (ret y)))\n" + "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n" + "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n" + "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n" + "    (block entry ((a val))\n      (ret a)))\n" + "  (func call_hof_cap ((n i64) (k val)) -> (val)\n" + lo + "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n" + "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n" + "  (func call_hof_fn ((n i64)) -> (val)\n" + lo + "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" + "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" + "  (func call_hof_noattr ((n i64)) -> (val)\n" + nolo + "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" + "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" + "  (func call_hof_arity ((a val)) -> (val)\n" + lo + "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n" + "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n")

# Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
# returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
def xa_air_ipa_st_src_b():
    lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    nolo = "    (attrs (effects read write alloc move hp trap div))\n"
    return ("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n" + "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n" + "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n" + "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" + "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n" + "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" + "  (func mk_pair_loop ((a val) (b val)) -> (val)\n" + lo + "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n" + "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n" + "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n" + "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n" + lo + "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n" + "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n" + "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n" + "  (func use_pt ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" + "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n" + "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n" + "  (func use_pair ((a val) (b val)) -> (val)\n" + lo + "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n" + "      (= (x val) (h.car r))\n      (ret x)))\n" + "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n" + "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n" + nolo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" + "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n" + "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n" + lo + "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n")

# Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
# mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
# fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
def xa_air_ipa_selftest():
    pr = xa_air_parse_str(("(air-module st_ipa\n" + (xa_air_ipa_st_src_a() + xa_air_ipa_st_src_b())))
    if al_truthy(xa_air_err_p(pr)):
        return [("ipa-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        f1 = xa_air_ipa_spec_hof(xa_air_mod_funcs(m0), {})
        f2 = xa_air_ipa_ret_sroa(f1, {})
        f3 = xa_air_sroa_st_map(f2, None)
        m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f3, xa_air_mod_attrs(m0))
        v0 = xa_air_verify_mod(m0)
        v1 = xa_air_verify_mod(m)
        h1 = xa_air_opt_licm_st_find_fn(m, "__ipa_hof_1")
        l0 = xa_air_opt_licm_st_find_fn(m, "__ipa_lam_0")
        r0 = xa_air_opt_licm_st_find_fn(m, "__ipa_ret_0")
        ma = xa_air_ipa_clone_attrs(["entry"], ["loop-opt", "no-loop-vec", "acr-preempt"], "orig_fn")
        bm = xa_air_ipa_drop_bmask([["bmask", 3], ["pure", True]], None)
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "ipa-fixture-verify"),
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "ipa-out-verify"),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "call_hof_cap", "h.clo.new"), 0)),
                    "ipa-hof-cap-clo-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "call_hof_fn", "h.clo.new"), 0)),
                    "ipa-hof-fn-clo-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "__ipa_hof_1", "call.rt"), 0)),
                    "ipa-hof-spec1-direct"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "__ipa_hof_2", "call.rt"), 0)),
                    "ipa-hof-spec2-direct"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "call_hof_noattr", "h.clo.new"), 1)),
                    "ipa-hof-noattr-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "call_hof_arity", "h.clo.new"), 1)),
                    "ipa-hof-wrong-arity-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_pt", "l.alloc"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "__ipa_ret_0", "l.alloc"), 0))
                    ),
                    "ipa-ret-pt-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_pair", "h.cons"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "__ipa_ret_1", "h.cons"), 0))
                    ),
                    "ipa-ret-pair-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_pt_esc", "l.alloc"), 0)),
                    "ipa-ret-esc-not-rewritten"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "use_pt_noattr"), xa_air_opt_licm_st_find_fn(m0, "use_pt_noattr")),
                    "ipa-ret-noattr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    al_bool((xa_air_opt_licm_st_find_fn(m, "__ipa_ret_2") is None)),
                    "ipa-ret-mixed-not-cloned"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool((not (h1 is None))) and
                        (
                            al_equal(xa_air_v_get_attr(xa_air_fn_attrs(h1), "ipa-owner"), cons(True, "hof_loop")) and
                            (
                                al_bool((not (l0 is None))) and
                                (
                                    al_equal(xa_air_v_get_attr(xa_air_fn_attrs(l0), "ipa-owner"), cons(True, "lam_cap")) and
                                    (
                                        al_bool((not (r0 is None))) and
                                        al_equal(xa_air_v_get_attr(xa_air_fn_attrs(r0), "ipa-owner"), cons(True, "mk_pt_loop"))
                                    )
                                )
                            )
                        )
                    ),
                    "ipa-owner-attrs"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            (
                                (
                                    al_bool((not al_truthy(xa_air_opt_licm_tag_p(ma, "entry")))) and
                                    al_equal(xa_air_v_get_attr(ma, "ipa-owner"), cons(True, "orig_fn"))
                                )
                                if al_truthy(xa_air_opt_licm_tag_p(ma, "acr-preempt"))
                                else None
                            )
                            if al_truthy(xa_air_opt_licm_tag_p(ma, "no-loop-vec"))
                            else None
                        )
                        if al_truthy(xa_air_opt_licm_tag_p(ma, "loop-opt"))
                        else None
                    ),
                    "ipa-clone-mode-attrs"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool((xa_air_v_get_attr(bm, "bmask") is None)) and
                        al_bool((not (xa_air_v_get_attr(bm, "pure") is None)))
                    ),
                    "ipa-drop-bmask"
                )
            ],
            xa_air_ipa_ret_selftest()
        )

# Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
# `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
# skip every other block, so walking only these finds the same first match without per-block name-clash scans.
def xa_air_opt_l_sbpos_split_cands(rpo, blocks, preds, in_m, out_m, blkidx, info, acc):
    if (rpo is None):
        return reverse(acc)
    else:
        b = head(rpo)
        st = in_m.get(b)
        ps = preds.get(b)
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        ok = (
            al_bool((not al_num_eq(b, 0))) and
            (
                al_bool((not (st is None))) and
                (
                    al_bool((not al_truthy(nth(0, st)))) and
                    (
                        al_bool((not al_eq(ps, sym("handler")))) and
                        (
                            pairp(ps) and
                            (
                                pairp(tail(ps)) and
                                (
                                    al_bool((al_len(xa_air_blk_insts(blk)) <= 8)) and
                                    (
                                        al_bool((not (term is None))) and
                                        (
                                            al_equal(str(xa_air_term_op(term)), "br") and
                                            al_bool((not (xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None) is None)))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        return xa_air_opt_l_sbpos_split_cands(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, (cons(b, acc) if al_truthy(ok) else acc))

# Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules).
def xa_air_opt_par_any_loop_opt_p(fns):
    if (fns is None):
        return None
    elif al_truthy(xa_air_ipa_loop_opt_p(head(fns))):
        return True
    else:
        return xa_air_opt_par_any_loop_opt_p(tail(fns))

# Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`.
# local
def xa_air_opt_par_merge_idx2(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(a)) <= head(head(b))):
        return xa_air_opt_par_merge_idx2(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_opt_par_merge_idx2(a, tail(b), cons(head(b), acc))

# Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge.
# local
def xa_air_opt_par_pass_idx(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_air_opt_par_pass_idx(tail(tail(runs)), cons(xa_air_opt_par_merge_idx2(head(runs), head(tail(runs)), None), acc))

# Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k).
def xa_air_opt_par_merge_runs_idx(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_opt_par_merge_runs_idx(xa_air_opt_par_pass_idx(runs, None))

# Split list into singleton runs for bottom-up `idx`-ascending merge sort.
# local
def xa_air_opt_par_singletons(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_opt_par_singletons(tail(xs), cons([head(xs)], acc))

# Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`.
# local
def xa_air_opt_par_isort_asc(xs):
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_air_opt_par_merge_runs_idx(xa_air_opt_par_singletons(xs, None))

# Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge.
# local
def xa_air_opt_par_sort_buckets(buckets, acc):
    if (buckets is None):
        return reverse(acc)
    else:
        return xa_air_opt_par_sort_buckets(tail(buckets), cons(xa_air_opt_par_isort_asc(head(buckets)), acc))

# Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
# with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
def xa_air_opt_par_lpt_buckets(witems, nchunks: int):
    return xa_air_opt_par_sort_buckets(xa_air_lpt_partition(witems, nchunks), None)

# Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`.
# local
def xa_air_opt_par_collect_res(res_vec, i: int, n: int, chg, runs):
    if (i >= n):
        return cons(chg, reverse(runs))
    else:
        r = al_vec_ref(res_vec, i)
        ps = tail(r)
        return xa_air_opt_par_collect_res(res_vec, al_wrap((i + 1)), n, (chg if al_truthy(chg) else head(r)), (runs if (ps is None) else cons(ps, runs)))

# Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`.
def xa_air_opt_par_merge_res(res_vec):
    c = xa_air_opt_par_collect_res(res_vec, 0, al_len(res_vec), None, None)
    return cons(head(c), xa_air_opt_par_merge_runs_idx(tail(c)))

# Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order.
def xa_air_opt_par_strip_idx(pairs, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        return xa_air_opt_par_strip_idx(tail(pairs), cons(tail(head(pairs)), acc))

# Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`.
def xa_air_opt_par_tag_all(fns, idx: int, acc, tw: int):
    if (fns is None):
        return [reverse(acc), idx, tw]
    else:
        fn = head(fns)
        w = xa_air_hfn_weight(fn)
        return xa_air_opt_par_tag_all(tail(fns), al_wrap((idx + 1)), cons(cons(w, cons(idx, fn)), acc), al_wrap((tw + w)))

# Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`.
def xa_air_opt_par_mk_tasks(buckets, sh, acc):
    if (buckets is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_par_mk_tasks(tail(buckets), sh, cons(cons(head(buckets), sh), acc))

# Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs.
# local
def xa_air_opt_par_h_loop(items, dk, literals, acc, chg):
    if (items is None):
        return cons(chg, reverse(acc))
    else:
        it = head(items)
        fn = tail(it)
        nfn = xa_air_opt_h_fn_dk_lit(fn, dk, literals)
        return xa_air_opt_par_h_loop(tail(items), dk, literals, cons(cons(head(it), nfn), acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# `pmap-vec` worker for per-function AIR-H optimization.
def xa_air_opt_par_h_worker(task):
    sh = tail(task)
    return xa_air_opt_par_h_loop(head(task), head(sh), tail(sh), None, None)

# Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`).
def xa_air_opt_par_h_fns_opts(fns, literals, dk, min_n: int, min_w: int):
    if (fns is None):
        return None
    else:
        tg = xa_air_opt_par_tag_all(fns, 0, None, 0)
        n = nth(1, tg)
        tw = nth(2, tg)
        if ((n < min_n) or (tw < min_w)):
            return xa_air_opt_h_fns_loop(fns, literals, dk, None)
        else:
            buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None))
            tasks = xa_air_opt_par_mk_tasks(buckets, cons(dk, literals), None)
            m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_par_h_worker, tasks))
            if al_truthy(head(m)):
                return xa_air_opt_par_strip_idx(tail(m), None)
            else:
                return fns

# Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight).
def xa_air_opt_par_h_fns(fns, literals, dk):
    return xa_air_opt_par_h_fns_opts(fns, literals, dk, 24, 200)

# Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs.
# local
def xa_air_opt_par_l_loop(items, acc, chg):
    if (items is None):
        return cons(chg, reverse(acc))
    else:
        it = head(items)
        fn = tail(it)
        nfn = xa_air_opt_l_fn(fn)
        return xa_air_opt_par_l_loop(tail(items), cons(cons(head(it), nfn), acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload).
def xa_air_opt_par_l_worker(bucket):
    return xa_air_opt_par_l_loop(bucket, None, None)

# Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`).
def xa_air_opt_par_l_fns_opts(fns, min_n: int, min_w: int):
    if (fns is None):
        return None
    else:
        tg = xa_air_opt_par_tag_all(fns, 0, None, 0)
        n = nth(1, tg)
        tw = nth(2, tg)
        if ((n < min_n) or (tw < min_w)):
            return xa_air_opt_l_fns_loop(fns, None)
        else:
            buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None))
            m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_par_l_worker, xa_air_list_to_vec(buckets)))
            if al_truthy(head(m)):
                return xa_air_opt_par_strip_idx(tail(m), None)
            else:
                return fns

# Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight).
def xa_air_opt_par_l_fns(fns):
    return xa_air_opt_par_l_fns_opts(fns, 24, 200)

# Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`).
# local
def xa_air_opt_par_has_tc_site_p(blocks, b: int, nb: int, cand_map, self):
    if (b >= nb):
        return None
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        cn = (
            xa_air_v_callee_name(xa_air_term_args(term))
            if ((not (term is None)) and
                al_truthy((lambda op: (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")))(str(xa_air_term_op(term)))))
            else None
        )
        if (stringp(cn) and (not al_equal(cn, self)) and (cn in cand_map)):
            return True
        else:
            return xa_air_opt_par_has_tc_site_p(blocks, al_wrap((b + 1)), nb, cand_map, self)

# Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses).
# local
def xa_air_opt_par_tcd_fast_loop(fns, orig, cand_map, acc, chg):
    if (fns is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nfn = (
            xa_air_opt_h_tc_devirt_fn(fn, cand_map)
            if al_truthy(xa_air_opt_par_has_tc_site_p(blks, 0, al_len(blks), cand_map, xa_air_fn_name(fn)))
            else fn
        )
        return xa_air_opt_par_tcd_fast_loop(tail(fns), orig, cand_map, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# Fast sparse tailcall-devirt driver preserving list identity when unchanged.
def xa_air_opt_par_tc_devirt_fns(fns, orig, cand_map):
    return xa_air_opt_par_tcd_fast_loop(fns, orig, cand_map, None, None)

# Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site.
# local
def xa_air_opt_par_has_kclo_insts_p(insts, i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        if (al_equal(op, "call.clo") or
            (al_equal(op, "call.rt") and
                al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_b_funcall"))):
            return True
        else:
            return xa_air_opt_par_has_kclo_insts_p(insts, al_wrap((i + 1)), n)

# Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site.
# local
def xa_air_opt_par_has_kclo_blks_p(blocks, b: int, nb: int):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else xa_air_term_op(term))
        if (al_equal(top, "tailcall.clo") or
            ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                al_equal(xa_air_term_attrs(term), [["ret-guard", "any"]])) or
            al_truthy(xa_air_opt_par_has_kclo_insts_p(insts, 0, al_len(insts)))):
            return True
        else:
            return xa_air_opt_par_has_kclo_blks_p(blocks, al_wrap((b + 1)), nb)

# Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site.
# local
def xa_air_opt_par_kclo_fast_loop(funcs, orig, targets, acc, chg):
    if (funcs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(funcs)
        blks = xa_air_fn_blocks(fn)
        nfn = (
            xa_air_opt_h_known_clo_fn(fn, targets)
            if al_truthy(xa_air_opt_par_has_kclo_blks_p(blks, 0, al_len(blks)))
            else fn
        )
        return xa_air_opt_par_kclo_fast_loop(tail(funcs), orig, targets, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# Fast sparse known-closure driver preserving list identity when unchanged.
def xa_air_opt_par_known_clo_fns(funcs, targets):
    return xa_air_opt_par_kclo_fast_loop(funcs, funcs, targets, None, None)

# Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction.
# local
def xa_air_opt_par_any_sroa_clo_p(fns):
    if (fns is None):
        return None
    elif al_truthy((
        lambda fn:
            (
                xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)))
                if al_truthy(xa_air_ipa_loop_opt_p(fn))
                else None
            )
    )(head(fns))):
        return True
    else:
        return xa_air_opt_par_any_sroa_clo_p(tail(fns))

# Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure.
def xa_air_opt_par_sroa_clo_fns(fns, dk):
    if (not al_truthy(xa_air_opt_par_any_sroa_clo_p(fns))):
        return fns
    else:
        return xa_air_sroa_clo_fns_loop(
            fns,
            fns,
            xa_air_sroa_fn_map(fns, {}),
            ({} if (dk is None) else dk),
            None,
            None
        )

# Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes.
def xa_air_opt_par_det_check_str(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return ("ERR:parse:" + str(tail(pr)))
    else:
        hmod = tail(pr)
        mname = xa_air_mod_name(hmod)
        mdata = xa_air_mod_data(hmod)
        mattrs = xa_air_mod_attrs(hmod)
        dk = xa_air_h2l_build_data_kinds(mdata, {})
        kinds = xa_air_opt_h_inline_build_data_kinds(mdata, {})
        lits = kinds.get(sym("literal-vecs"))
        hfns = xa_air_mod_funcs(hmod)
        hs_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_h_fns_loop(hfns, lits, dk, None), mattrs))
        hp = xa_air_opt_par_h_fns_opts(hfns, lits, dk, 2, 1)
        hp_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, hp, mattrs))
        hls_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_hl_fns_opts(hfns, dk, mdata, 999999, 999999), mattrs))
        hlp_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_hl_fns_opts(hfns, dk, mdata, 2, 1), mattrs))
        hlr = xa_air_h2l_mod(xa_air_mk_mod(mname, mdata, hp, mattrs))
        if (not al_equal(hs_s, hp_s)):
            return "ERR:airh-mismatch"
        elif (not al_equal(hls_s, hlp_s)):
            return "ERR:hl-mismatch"
        elif al_truthy(xa_air_err_p(hlr)):
            return ("ERR:h2l:" + str(tail(hlr)))
        else:
            lmod = tail(hlr)
            lfns = xa_air_mod_funcs(lmod)
            ls_s = xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(lmod),
                    xa_air_mod_data(lmod),
                    xa_air_opt_l_fns_loop(lfns, None),
                    xa_air_mod_attrs(lmod)
                )
            )
            lp_s = xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(lmod),
                    xa_air_mod_data(lmod),
                    xa_air_opt_par_l_fns_opts(lfns, 2, 1),
                    xa_air_mod_attrs(lmod)
                )
            )
            if al_equal(ls_s, lp_s):
                return "OK"
            else:
                return "ERR:airl-mismatch"

# Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name.
def xa_air_opt_gvn_ref_root(v, ref_m):
    r = (None if al_num_eq(al_len(ref_m), 0) else ref_m.get(v))
    if (r is None):
        return v
    else:
        return r

# Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands.
# local
def xa_air_opt_gvn_ref_op(a, ref_m):
    if (al_eq(xa_air_v_op_tag(a), sym("var")) and (al_len(ref_m) > 0)):
        r = ref_m.get(xa_air_v_op_arg1(a))
        if (r is None):
            return a
        else:
            return [sym("var"), r]
    else:
        return a

# Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L.
def xa_air_opt_gvn_key_ref(op, args, attrs, hi, valtbl, ref_m):
    if (al_truthy(hi) or al_num_eq(al_len(ref_m), 0)):
        return xa_air_opt_gvn_key(op, args, attrs, hi, valtbl)
    elif (al_equal(op, "l.val.bits") and pairp(args)):
        a0 = head(args)
        na0 = xa_air_opt_gvn_ref_op(head(args), ref_m)
        return xa_air_opt_gvn_key(op, (args if al_eq(na0, a0) else cons(na0, tail(args))), attrs, hi, valtbl)
    elif ((al_equal(op, "l.load") or al_equal(op, "l.load.imm")) and pairp(args) and pairp(tail(args))):
        b0 = head(tail(args))
        nb0 = xa_air_opt_gvn_ref_op(head(tail(args)), ref_m)
        return xa_air_opt_gvn_key(
            op,
            (args if al_eq(nb0, b0) else cons(head(args), cons(nb0, tail(tail(args))))),
            attrs,
            hi,
            valtbl
        )
    else:
        return xa_air_opt_gvn_key(op, args, attrs, hi, valtbl)

# Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`).
def xa_air_opt_gvn_track_vdef(op, args, d0, facts, valtbl, vstate):
    ref_m = nth(0, vstate)
    vb_m = nth(1, vstate)
    vt_m = nth(2, vstate)
    vtst = nth(3, vstate)
    if (al_equal(op, "h.refine") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        ((facts is None) or
            ((not al_truthy(xa_air_opt_tags_has_p(facts, "unique"))) and
                (not al_truthy(xa_air_opt_tags_has_p(facts, "young"))))) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "val"))):
        return [map_put(ref_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(head(args)), ref_m)), vb_m, vt_m, vtst]
    elif (al_equal(op, "l.val.bits") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "val"))):
        return [ref_m, map_put(vb_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(head(args)), ref_m)), vt_m, vtst]
    elif (al_equal(op, "l.and") and pairp(args) and pairp(tail(args)) and (al_len(vb_m) > 0)):
        a = head(args)
        b = head(tail(args))
        ta = xa_air_v_op_tag(a)
        tb = xa_air_v_op_tag(b)
        vn = (xa_air_v_op_arg1(a) if (al_eq(ta, sym("var")) and al_eq(tb, sym("imm-i")) and al_equal(xa_air_v_op_arg1(b), 7)) else (xa_air_v_op_arg1(b) if (al_eq(tb, sym("var")) and al_eq(ta, sym("imm-i")) and al_equal(xa_air_v_op_arg1(a), 7)) else None))
        vr = (None if (vn is None) else vb_m.get(vn))
        if (vr is None):
            return vstate
        else:
            return [ref_m, vb_m, map_put(vt_m, d0, vr), vtst]
    else:
        return vstate

# Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`.
def xa_air_opt_gvn_vpred_info(op, args, attrs, vstate):
    if ((not (attrs is None)) or
        (not (al_equal(op, "l.eq") or al_equal(op, "l.ne"))) or
        (not (pairp(args) and pairp(tail(args))))):
        return None
    else:
        vb_m = nth(1, vstate)
        vt_m = nth(2, vstate)
        a = head(args)
        b = head(tail(args))
        ta = xa_air_v_op_tag(a)
        tb = xa_air_v_op_tag(b)
        vn = (xa_air_v_op_arg1(a) if (al_eq(ta, sym("var")) and al_eq(tb, sym("imm-i"))) else (xa_air_v_op_arg1(b) if (al_eq(tb, sym("var")) and al_eq(ta, sym("imm-i"))) else None))
        kv = (xa_air_v_op_arg1(b) if (al_eq(ta, sym("var")) and al_eq(tb, sym("imm-i"))) else (xa_air_v_op_arg1(a) if (al_eq(tb, sym("var")) and al_eq(ta, sym("imm-i"))) else None))
        eq_p = al_equal(op, "l.eq")
        if ((vn is None) or (not numberp(kv)) or f64p(kv)):
            return None
        else:
            tv = (vt_m.get(vn) if ((al_len(vt_m) > 0) and (kv >= 0) and (kv <= 7)) else None)
            if (not (tv is None)):
                return [sym("vtag"), tv, kv, eq_p]
            elif (al_num_eq(kv, 7) and (al_len(vb_m) > 0)):
                bv = vb_m.get(vn)
                if (bv is None):
                    return None
                else:
                    return [sym("vnil"), bv, eq_p]
            else:
                return None

# Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`.
def xa_air_opt_gvn_vpred_lookup(vinfo, av_m):
    if ((vinfo is None) or al_num_eq(al_len(av_m), 0)):
        return None
    else:
        kind = head(vinfo)
        v = nth(1, vinfo)
        if al_eq(kind, sym("vtag")):
            k = nth(2, vinfo)
            eq_p = nth(3, vinfo)
            tk = av_m.get(("?vtagk:" + v))
            if pairp(tk):
                if al_eq(al_bool(al_num_eq(nth(3, tk), k)), eq_p):
                    return sym("true")
                else:
                    return sym("false")
            else:
                tf = av_m.get(("?vtag:" + str(k) + ":" + v))
                if (pairp(tf) and al_eq(nth(3, tf), sym("false"))):
                    if al_truthy(eq_p):
                        return sym("false")
                    else:
                        return sym("true")
                else:
                    return None
        else:
            eq_p = nth(2, vinfo)
            tn = av_m.get(("?vnil:" + v))
            if pairp(tn):
                if al_eq(al_eq(nth(3, tn), sym("true")), eq_p):
                    return sym("true")
                else:
                    return sym("false")
            else:
                tk = av_m.get(("?vtagk:" + v))
                if (pairp(tk) and (not al_num_eq(nth(3, tk), 7))):
                    if al_truthy(eq_p):
                        return sym("false")
                    else:
                        return sym("true")
                else:
                    return None

# Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge.
def xa_air_opt_gvn_vpred_edge(av, vinfo, edge_true):
    if (vinfo is None):
        return av
    else:
        kind = head(vinfo)
        v = nth(1, vinfo)
        if al_eq(kind, sym("vtag")):
            k = nth(2, vinfo)
            is_k = al_eq(edge_true, nth(3, vinfo))
            if al_truthy(is_k):
                return xa_air_opt_gvn_av_put(av, ("?vtagk:" + v), ["", "b1", None, k])
            else:
                return xa_air_opt_gvn_av_put(av, ("?vtag:" + str(k) + ":" + v), ["", "b1", None, sym("false")])
        else:
            is_nil = al_eq(edge_true, nth(2, vinfo))
            av1 = xa_air_opt_gvn_av_put(
                av,
                ("?vnil:" + v),
                ["", "b1", None, (sym("true") if al_truthy(is_nil) else sym("false"))]
            )
            if al_truthy(is_nil):
                return xa_air_opt_gvn_av_put(av1, ("?vtagk:" + v), ["", "b1", None, 7])
            else:
                return av1

# True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`).
# local
def xa_air_opt_gvn_vpred_key_p(k: str):
    return (
        stringp(k) and
        (
            al_bool((al_len(k) >= 6)) and
            (
                al_bool(al_num_eq(al_at(k, 0), 63)) and
                (
                    al_bool(al_num_eq(al_at(k, 1), 118)) and
                    (
                        (
                            al_bool(al_num_eq(al_at(k, 2), 116)) and
                            (al_bool(al_num_eq(al_at(k, 3), 97)) and al_bool(al_num_eq(al_at(k, 4), 103)))
                        ) or
                        (
                            al_bool(al_num_eq(al_at(k, 2), 110)) and
                            (
                                al_bool(al_num_eq(al_at(k, 3), 105)) and
                                (al_bool(al_num_eq(al_at(k, 4), 108)) and al_bool(al_num_eq(al_at(k, 5), 58)))
                            )
                        )
                    )
                )
            )
        )
    )

# Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges).
# local
def xa_air_opt_gvn_keep_vpreds_loop(ks, m, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_air_opt_gvn_keep_vpreds_loop(tail(ks), m, (xa_air_opt_gvn_av_put(acc, k, m.get(k)) if al_truthy(xa_air_opt_gvn_vpred_key_p(k)) else acc))

# Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped).
def xa_air_opt_gvn_only_vpreds(av):
    m = av[0]
    if al_num_eq(al_len(m), 0):
        return av
    else:
        return xa_air_opt_gvn_keep_vpreds_loop(map_keys(m), m, xa_air_opt_gvn_av_empty())

# True when predecessor exit state `st` represents a dead edge into block `bname`.
def xa_air_opt_gvn_edge_dead_p(st, bname):
    return (
        pairp(st) and
        (
            al_eq(tail(st), sym("dead")) or
            (
                pairp(tail(st)) and
                (al_eq(head(tail(st)), sym("only")) and al_bool((not al_equal(tail(tail(st)), bname))))
            )
        )
    )

# Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`.
def xa_air_opt_gvn_live_preds(preds, exit_m, bname, live, had_dead):
    if (preds is None):
        return cons(live, had_dead)
    else:
        st = exit_m.get(head(preds))
        if (st is None):
            return sym("unknown")
        elif al_truthy(xa_air_opt_gvn_edge_dead_p(st, bname)):
            return xa_air_opt_gvn_live_preds(tail(preds), exit_m, bname, live, True)
        else:
            return xa_air_opt_gvn_live_preds(tail(preds), exit_m, bname, cons(head(preds), live), had_dead)

# Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
# supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
def xa_air_opt_gvn_in_rest(preds, exit_m, bname, av):
    if ((preds is None) or al_num_eq(al_len(av[0]), 0)):
        return av
    else:
        state = exit_m.get(head(preds))
        if (state is None):
            return xa_air_opt_gvn_av_empty()
        else:
            return xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_av_inter(av, xa_air_opt_gvn_in_edge(state, bname)))

# Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
# exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
def xa_air_opt_gvn_preds_ok_p(preds, exit_m) -> bool:
    if (preds is None):
        return True
    else:
        st = exit_m.get(head(preds))
        if ((st is None) or
            (((not pairp(tail(st))) or al_eq(head(tail(st)), sym("only"))) and al_num_eq(head(st)[2], 0))):
            return None
        else:
            return xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m)

# Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block.
# local
def xa_air_opt_gvn_any_dead_p(preds, exit_m, bname) -> bool:
    if (preds is None):
        return None
    else:
        st = exit_m.get(head(preds))
        if ((not (st is None)) and al_truthy(xa_air_opt_gvn_edge_dead_p(st, bname))):
            return True
        else:
            return xa_air_opt_gvn_any_dead_p(tail(preds), exit_m, bname)

# Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead.
def xa_air_opt_gvn_in_multi(preds, exit_m, bname):
    if (not al_truthy(xa_air_opt_gvn_any_dead_p(preds, exit_m, bname))):
        s0 = exit_m.get(head(preds))
        if (s0 is None):
            return xa_air_opt_gvn_av_empty()
        elif (((not pairp(tail(s0))) or al_eq(head(tail(s0)), sym("only"))) and al_num_eq(head(s0)[2], 0)):
            return xa_air_opt_gvn_av_empty()
        elif (not al_truthy(xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m))):
            return xa_air_opt_gvn_av_empty()
        else:
            return xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname))
    else:
        lp = xa_air_opt_gvn_live_preds(preds, exit_m, bname, None, None)
        if al_eq(lp, sym("unknown")):
            return xa_air_opt_gvn_av_empty()
        elif (head(lp) is None):
            return sym("dead")
        else:
            lps = head(lp)
            s0 = exit_m.get(head(lps))
            av0 = (xa_air_opt_gvn_in_edge(s0, bname) if (tail(lps) is None) else (xa_air_opt_gvn_av_empty() if (((not pairp(tail(s0))) or al_eq(head(tail(s0)), sym("only"))) and al_num_eq(head(s0)[2], 0)) else (xa_air_opt_gvn_av_empty() if (not al_truthy(xa_air_opt_gvn_preds_ok_p(tail(lps), exit_m))) else xa_air_opt_gvn_in_rest(tail(lps), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname)))))
            if al_truthy(tail(lp)):
                return xa_air_opt_gvn_only_vpreds(av0)
            else:
                return av0

# True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil).
# local
def xa_air_opt_sr_kind_match_p(facts, want_str):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and al_equal(head(head(facts)), "kind") and pairp(tail(head(facts)))):
        k = nth(1, head(facts))
        if al_truthy((
            al_equal(k, "string")
            if al_truthy(want_str)
            else (
                al_equal(k, "i64-vec") or
                (
                    al_equal(k, "f64-vec") or
                    (
                        al_equal(k, "i32-vec") or
                        (al_equal(k, "f32-vec") or (al_equal(k, "u8-vec") or al_equal(k, "strbuf")))
                    )
                )
            )
        )):
            return True
        else:
            return xa_air_opt_sr_kind_match_p(tail(facts), want_str)
    else:
        return xa_air_opt_sr_kind_match_p(tail(facts), want_str)

# True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61.
def xa_air_opt_l_sr_len_load_fit61_p(args, valtbl):
    return (
        (
            (
                (
                    (
                        lambda off:
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda ve:
                                                    (
                                                        (
                                                            xa_air_opt_sr_kind_match_p(nth(2, ve), al_equal(off, 6))
                                                            if al_truthy(xa_air_v_type_is_p(nth(1, ve), "val"))
                                                            else None
                                                        )
                                                        if (not (ve is None))
                                                        else None
                                                    )
                                            )(xa_air_v_val_entry(xa_air_v_op_arg1(head(tail(args))), valtbl))
                                            if al_truthy(xa_air_v_type_is_p(xa_air_v_op_arg1(head(args)), "i64"))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(head(tail(args))), sym("var"))
                                    else None
                                )
                                if (al_equal(off, 6) or al_equal(off, 3))
                                else None
                            )
                    )(xa_air_v_op_arg1(nth(2, args)))
                    if al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))
                    else None
                )
                if pairp(tail(tail(args)))
                else None
            )
            if pairp(tail(args))
            else None
        )
        if pairp(args)
        else None
    )

# True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs).
def xa_air_opt_l_sr_cmp_attrs_ok_p(attrs):
    if (attrs is None):
        return True
    elif (not pairp(attrs)):
        return None
    elif (pairp(head(attrs)) and
        al_truthy((lambda k: (al_equal(k, "k0") or al_equal(k, "k1")))(str(head(head(attrs)))))):
        return xa_air_opt_l_sr_cmp_attrs_ok_p(tail(attrs))
    else:
        return None

# Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`).
# local
def xa_air_opt_shl3_defs_insts(insts: list[Any], i: int, n: int, shl_m):
    if (i >= n):
        return shl_m
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        return xa_air_opt_shl3_defs_insts(insts, al_wrap((i + 1)), n, (
            (lambda d: map_put(shl_m, d, d))(xa_air_v_dst_name(head(xa_air_inst_dsts(ins))))
            if (pairp(args) and
                pairp(tail(args)) and
                (tail(tail(args)) is None) and
                al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(head(tail(args))), 3) and
                al_truthy((lambda op0: al_equal((op0 if stringp(op0) else str(op0)), "l.shl"))(xa_air_inst_op(ins))) and
                pairp(xa_air_inst_dsts(ins)) and
                (tail(xa_air_inst_dsts(ins)) is None))
            else shl_m
        ))

# Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work).
# local
def xa_air_opt_shl3_defs_blks(blocks: list[Any], b: int, nb: int, shl_m):
    if (b >= nb):
        return shl_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_shl3_defs_blks(blocks, al_wrap((b + 1)), nb, xa_air_opt_shl3_defs_insts(insts, 0, al_len(insts), shl_m))

# Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`).
# local
def xa_air_opt_shl3_fw_insts(insts: list[Any], i: int, n: int, shl_m, fw_m):
    if (i >= n):
        return fw_m
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        return xa_air_opt_shl3_fw_insts(insts, al_wrap((i + 1)), n, shl_m, (
            map_put(fw_m, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), xa_air_v_op_arg1(head(args)))
            if (pairp(args) and
                (tail(args) is None) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in shl_m) and
                al_truthy((lambda op0: al_equal((op0 if stringp(op0) else str(op0)), "l.fix.word"))(xa_air_inst_op(ins))) and
                pairp(xa_air_inst_dsts(ins)) and
                (tail(xa_air_inst_dsts(ins)) is None))
            else fw_m
        ))

# Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars.
# local
def xa_air_opt_shl3_fw_blks(blocks: list[Any], b: int, nb: int, shl_m, fw_m):
    if (b >= nb):
        return fw_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_shl3_fw_blks(blocks, al_wrap((b + 1)), nb, shl_m, xa_air_opt_shl3_fw_insts(insts, 0, al_len(insts), shl_m, fw_m))

# Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`).
# local
def xa_air_opt_shl3_vb_insts(insts: list[Any], i: int, n: int, fw_m, watch_m):
    if (i >= n):
        return watch_m
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        return xa_air_opt_shl3_vb_insts(insts, al_wrap((i + 1)), n, fw_m, (
            map_put(watch_m, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), fw_m.get(xa_air_v_op_arg1(head(args))))
            if (pairp(args) and
                (tail(args) is None) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in fw_m) and
                al_truthy((lambda op0: al_equal((op0 if stringp(op0) else str(op0)), "l.val.bits"))(xa_air_inst_op(ins))) and
                pairp(xa_air_inst_dsts(ins)) and
                (tail(xa_air_inst_dsts(ins)) is None))
            else watch_m
        ))

# Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`.
# local
def xa_air_opt_shl3_vb_blks(blocks: list[Any], b: int, nb: int, fw_m, watch_m):
    if (b >= nb):
        return watch_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_shl3_vb_blks(blocks, al_wrap((b + 1)), nb, fw_m, xa_air_opt_shl3_vb_insts(insts, 0, al_len(insts), fw_m, watch_m))

# Merges `ks` from `src-m` into `dst-m`.
# local
def xa_air_opt_shl3_merge_m(ks, src_m, dst_m):
    if (ks is None):
        return dst_m
    else:
        return xa_air_opt_shl3_merge_m(tail(ks), src_m, map_put(dst_m, head(ks), src_m.get(head(ks))))

# Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`.
# local
def xa_air_opt_shl3_taint_flat(ops, watch_m, bad):
    if (ops is None):
        return bad
    else:
        a = head(ops)
        return xa_air_opt_shl3_taint_flat(tail(ops), watch_m, (
            (
                lambda root:
                    (bad if (root is None) else map_put(bad, root, True))
            )(watch_m.get(xa_air_v_op_arg1(a)))
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else bad
        ))

# Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args).
# local
def xa_air_opt_shl3_taint_ops(ops, watch_m, bad):
    if (ops is None):
        return bad
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        return xa_air_opt_shl3_taint_ops(tail(ops), watch_m, ((
            lambda root:
                (bad if (root is None) else map_put(bad, root, True))
        )(watch_m.get(xa_air_v_op_arg1(a))) if al_eq(tg, sym("var")) else (xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(a), watch_m, bad) if al_eq(tg, sym("blk-ref")) else (xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m, bad) if (al_eq(tg, sym("sw-arm")) and pairp(xa_air_v_op_arg2(a))) else bad))))

# True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`.
# local
def xa_air_opt_shl3_any_watched_flat_p(ops, watch_m):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and (xa_air_v_op_arg1(head(ops)) in watch_m)):
        return True
    else:
        return xa_air_opt_shl3_any_watched_flat_p(tail(ops), watch_m)

# Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`.
# local
def xa_air_opt_shl3_any_watched_p(ops, watch_m):
    if (ops is None):
        return None
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(a) in watch_m)):
            return True
        elif (al_eq(tg, sym("blk-ref")) and
            al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(a), watch_m))):
            return True
        elif (al_eq(tg, sym("sw-arm")) and
            pairp(xa_air_v_op_arg2(a)) and
            al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m))):
            return True
        else:
            return xa_air_opt_shl3_any_watched_p(tail(ops), watch_m)

# Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts).
# local
def xa_air_opt_shl3_bad_insts(insts: list[Any], i: int, n: int, shl_m, watch_m, fw_m, bad):
    if (i >= n):
        return bad
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_opt_shl3_any_watched_p(args, watch_m))):
            return xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
        else:
            op0 = xa_air_inst_op(ins)
            op = (op0 if stringp(op0) else str(op0))
            ds = xa_air_inst_dsts(ins)
            if ((al_equal(op, "l.eq") or
                    al_equal(op, "l.ne") or
                    al_equal(op, "l.lt") or
                    al_equal(op, "l.le") or
                    al_equal(op, "l.gt") or
                    al_equal(op, "l.ge")) and
                al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins)))):
                return xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, (bad if al_num_eq(al_len(fw_m), 0) else xa_air_opt_shl3_taint_flat(args, fw_m, bad)))
            elif (al_equal(op, "l.fix.word") and
                pairp(ds) and
                (tail(ds) is None) and
                pairp(args) and
                (tail(args) is None) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in shl_m)):
                return xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
            elif (al_equal(op, "l.val.bits") and
                pairp(ds) and
                (tail(ds) is None) and
                pairp(args) and
                (tail(args) is None) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in fw_m)):
                return xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, bad)
            else:
                return xa_air_opt_shl3_bad_insts(insts, al_wrap((i + 1)), n, shl_m, watch_m, fw_m, xa_air_opt_shl3_taint_ops(args, watch_m, bad))

# Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use.
# local
def xa_air_opt_shl3_bad_blks(blocks: list[Any], b: int, nb: int, shl_m, watch_m, fw_m, bad):
    if (b >= nb):
        return bad
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        b1 = (bad if (tm is None) else xa_air_opt_shl3_taint_ops(xa_air_term_args(tm), watch_m, bad))
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_shl3_bad_blks(blocks, al_wrap((b + 1)), nb, shl_m, watch_m, fw_m, xa_air_opt_shl3_bad_insts(insts, 0, al_len(insts), shl_m, watch_m, fw_m, b1))

# Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`).
def xa_air_opt_shl3_build_bad(blocks: list[Any]):
    nb = al_len(blocks)
    shl_m = xa_air_opt_shl3_defs_blks(blocks, 0, nb, {})
    if al_num_eq(al_len(shl_m), 0):
        return None
    else:
        fw_m = xa_air_opt_shl3_fw_blks(blocks, 0, nb, shl_m, {})
        w0 = (shl_m if al_num_eq(al_len(fw_m), 0) else xa_air_opt_shl3_merge_m(map_keys(fw_m), fw_m, shl_m))
        watch_m = (w0 if al_num_eq(al_len(fw_m), 0) else xa_air_opt_shl3_vb_blks(blocks, 0, nb, fw_m, w0))
        return cons(True, xa_air_opt_shl3_bad_blks(blocks, 0, nb, shl_m, watch_m, fw_m, {}))

# O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`).
# local
def xa_air_opt_shl3_ok_p(bad, vn):
    return (pairp(bad) and al_bool((not (vn in tail(bad)))))

# Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans).
# local
def xa_air_opt_l_sr_shl3_cand(opnd, def_m, valtbl):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(opnd)
        d = def_m.get(vn)
        if (pairp(d) and
            al_eq(head(d), sym("shl")) and
            al_num_eq(nth(2, d), 3) and
            al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(nth(1, d), valtbl), "i64"))):
            return [vn, nth(1, d)]
        else:
            return None

# Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction.
# local
def xa_air_opt_floor_div8(c):
    q = al_div(c, 8)
    if ((q * 8) > c):
        return (q - 1)
    else:
        return q

# Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved.
# local
def xa_air_opt_l_sr_cmp_shl3_eval(opstr, c0, c1, ca, cb, fit61_m, valtbl, bad):
    s0 = (
        cons(head(tail(c0)), xa_air_opt_l_op_fit61_p(head(tail(c0)), fit61_m, valtbl))
        if ((not (c0 is None)) and al_truthy(xa_air_opt_shl3_ok_p(bad, head(c0))))
        else None
    )
    s1 = (
        cons(head(tail(c1)), xa_air_opt_l_op_fit61_p(head(tail(c1)), fit61_m, valtbl))
        if ((not (c1 is None)) and al_truthy(xa_air_opt_shl3_ok_p(bad, head(c1))))
        else None
    )
    if ((not (s0 is None)) and
        (not (cb is None)) and
        numberp(tail(cb)) and
        (not f64p(tail(cb))) and
        al_truthy(xa_air_opt_kb_word_p(tail(cb)))):
        c = tail(cb)
        if (not al_num_eq((c % 8), 0)):
            q = xa_air_opt_floor_div8(c)
            if al_equal(opstr, "l.eq"):
                return cons(sym("const"), None)
            elif al_equal(opstr, "l.ne"):
                return cons(sym("const"), True)
            elif (not al_truthy(tail(s0))):
                return None
            elif (al_equal(opstr, "l.lt") or al_equal(opstr, "l.le")):
                return [sym("cmp"), "l.le", head(s0), [sym("imm-i"), q]]
            else:
                return [sym("cmp"), "l.gt", head(s0), [sym("imm-i"), q]]
        elif al_truthy(tail(s0)):
            return [sym("cmp"), opstr, head(s0), [sym("imm-i"), al_div(c, 8)]]
        else:
            return None
    elif ((not (s1 is None)) and
        (not (ca is None)) and
        numberp(tail(ca)) and
        (not f64p(tail(ca))) and
        al_truthy(xa_air_opt_kb_word_p(tail(ca)))):
        c = tail(ca)
        if (not al_num_eq((c % 8), 0)):
            q = xa_air_opt_floor_div8(c)
            if al_equal(opstr, "l.eq"):
                return cons(sym("const"), None)
            elif al_equal(opstr, "l.ne"):
                return cons(sym("const"), True)
            elif (not al_truthy(tail(s1))):
                return None
            elif (al_equal(opstr, "l.lt") or al_equal(opstr, "l.le")):
                return [sym("cmp"), "l.lt", [sym("imm-i"), q], head(s1)]
            else:
                return [sym("cmp"), "l.ge", [sym("imm-i"), q], head(s1)]
        elif al_truthy(tail(s1)):
            return [sym("cmp"), opstr, [sym("imm-i"), al_div(c, 8)], head(s1)]
        else:
            return None
    elif ((not (s0 is None)) and al_truthy(tail(s0)) and (not (s1 is None)) and al_truthy(tail(s1))):
        return [sym("cmp"), opstr, head(s0), head(s1)]
    else:
        return None

# Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
# returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
def xa_air_opt_l_sr_cmp_shl3(opstr, a0, a1, ca, cb, attrs, def_m, fit61_m, valtbl, blocks):
    c0 = xa_air_opt_l_sr_shl3_cand(a0, def_m, valtbl)
    c1 = xa_air_opt_l_sr_shl3_cand(a1, def_m, valtbl)
    if (((c0 is None) and (c1 is None)) or
        ((cb is None) and (ca is None) and ((c0 is None) or (c1 is None))) or
        (not al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) or
        (not (al_equal(opstr, "l.eq") or
            al_equal(opstr, "l.ne") or
            al_equal(opstr, "l.lt") or
            al_equal(opstr, "l.le") or
            al_equal(opstr, "l.gt") or
            al_equal(opstr, "l.ge")))):
        return None
    else:
        bad0 = def_m.get("!shl3!")
        bad = (xa_air_opt_shl3_build_bad(blocks) if (bad0 is None) else bad0)
        ndef = (map_put(def_m, "!shl3!", bad) if ((bad0 is None) and (not (bad is None))) else def_m)
        res = (
            None
            if (bad is None)
            else xa_air_opt_l_sr_cmp_shl3_eval(opstr, c0, c1, ca, cb, fit61_m, valtbl, bad)
        )
        if ((res is None) and al_eq(ndef, def_m)):
            return None
        else:
            return cons(ndef, res)

# Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`.
def xa_air_opt_collapse_same_br(term):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br")):
        args = xa_air_term_args(term)
        if (pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args))) and
            al_equal(nth(1, args), nth(2, args))):
            return xa_air_mk_term("jump", [nth(1, args)], xa_air_term_src(term), xa_air_term_attrs(term))
        else:
            return term
    else:
        return term

# True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`.
def xa_air_opt_dp_srng_fit61_p(vn, srng):
    r = srng.get(vn)
    return (
        pairp(r) and
        (
            al_bool((not (head(r) is None))) and
            (
                al_bool((not (tail(r) is None))) and
                (al_bool((head(r) >= -1152921504606846976)) and al_bool((tail(r) <= 1152921504606846975)))
            )
        )
    )

# Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit.
def xa_air_opt_dp_cmp_shl3(op, a0, a1, attrs, ptr_m, blocks):
    if (al_num_eq(al_len(ptr_m), 0) or
        (not al_num_eq(al_len(op), 4)) or
        (not al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) or
        (not (al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge")))):
        return None
    else:
        v0 = (xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("var")) else None)
        v1 = (xa_air_v_op_arg1(a1) if al_eq(xa_air_v_op_tag(a1), sym("var")) else None)
        x0 = (None if (v0 is None) else ptr_m.get(("shl3:" + v0)))
        x1 = (None if (v1 is None) else ptr_m.get(("shl3:" + v1)))
        if ((x0 is None) and (x1 is None)):
            return None
        else:
            bad0 = ptr_m.get("!shl3!")
            bad = (xa_air_opt_shl3_build_bad(blocks) if (bad0 is None) else bad0)
            if ((not (x0 is None)) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy((
                    lambda c:
                        (
                            (
                                (al_bool(al_num_eq((c % 8), 0)) if al_truthy(xa_air_opt_kb_word_p(c)) else None)
                                if (not f64p(c))
                                else None
                            )
                            if numberp(c)
                            else None
                        )
                )(xa_air_v_op_arg1(a1))) and
                al_truthy(xa_air_opt_shl3_ok_p(bad, v0))):
                return [op, [sym("var"), x0], [sym("imm-i"), al_div(xa_air_v_op_arg1(a1), 8)]]
            elif ((not (x1 is None)) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy((
                    lambda c:
                        (
                            (
                                (al_bool(al_num_eq((c % 8), 0)) if al_truthy(xa_air_opt_kb_word_p(c)) else None)
                                if (not f64p(c))
                                else None
                            )
                            if numberp(c)
                            else None
                        )
                )(xa_air_v_op_arg1(a0))) and
                al_truthy(xa_air_opt_shl3_ok_p(bad, v1))):
                return [op, [sym("imm-i"), al_div(xa_air_v_op_arg1(a0), 8)], [sym("var"), x1]]
            elif ((not (x0 is None)) and
                (not (x1 is None)) and
                al_truthy(xa_air_opt_shl3_ok_p(bad, v0)) and
                al_truthy(xa_air_opt_shl3_ok_p(bad, v1))):
                return [op, [sym("var"), x0], [sym("var"), x1]]
            else:
                return None

# Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`.
def xa_air_opt_dp_track_i64(d0, op, args, valtbl, ptr_m, srng):
    if (al_equal(op, "l.load") and
        pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(head(args))), "i64") and
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))):
        v = xa_air_v_op_arg1(head(tail(args)))
        rv = xa_air_opt_dp_ref_get(v, ptr_m)
        off = xa_air_v_op_arg1(nth(2, args))
        if (not al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(v, valtbl), "val"))):
            return None
        elif al_equal(off, -5):
            return cons(map_put(ptr_m, ("hdr:" + d0), rv), srng)
        elif (al_equal(off, 3) and
            (((al_len(ptr_m) > 0) and ((("s104:" + v) in ptr_m) or (("s104:" + rv) in ptr_m))) or
                al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl)))):
            return cons(ptr_m, map_put(srng, d0, cons(0, 1152921504606846975)))
        elif (al_equal(off, 6) and al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl))):
            return cons(ptr_m, map_put(srng, d0, cons(0, 1152921504606846975)))
        else:
            return None
    elif (al_equal(op, "l.and") and (al_len(ptr_m) > 0) and pairp(args) and pairp(tail(args))):
        a = head(args)
        b = head(tail(args))
        ta = xa_air_v_op_tag(a)
        tb = xa_air_v_op_tag(b)
        hn = (xa_air_v_op_arg1(a) if (al_eq(ta, sym("var")) and al_eq(tb, sym("imm-i")) and al_equal(xa_air_v_op_arg1(b), 248)) else (xa_air_v_op_arg1(b) if (al_eq(tb, sym("var")) and al_eq(ta, sym("imm-i")) and al_equal(xa_air_v_op_arg1(a), 248)) else None))
        v = (None if (hn is None) else ptr_m.get(("hdr:" + hn)))
        if (v is None):
            return None
        else:
            return cons(map_put(ptr_m, ("sub:" + d0), v), srng)
    elif (al_equal(op, "l.shl") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(head(tail(args))), 3) and
        al_truthy(xa_air_opt_dp_srng_fit61_p(xa_air_v_op_arg1(head(args)), srng))):
        return cons(map_put(ptr_m, ("shl3:" + d0), xa_air_v_op_arg1(head(args))), srng)
    else:
        return None

# Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag.
def xa_air_opt_dp_sub104_edge(cinfo, ptr_m):
    if (al_num_eq(al_len(ptr_m), 0) or (not pairp(cinfo))):
        return ptr_m
    else:
        a = nth(1, cinfo)
        b = nth(2, cinfo)
        ta = xa_air_v_op_tag(a)
        tb = xa_air_v_op_tag(b)
        sn = (xa_air_v_op_arg1(a) if (al_eq(ta, sym("var")) and
            al_eq(tb, sym("imm-i")) and
            al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(b)))) else (xa_air_v_op_arg1(b) if (al_eq(tb, sym("var")) and
            al_eq(ta, sym("imm-i")) and
            al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(a)))) else None))
        v = (None if (sn is None) else ptr_m.get(("sub:" + sn)))
        if (v is None):
            return ptr_m
        else:
            return map_put(ptr_m, ("s104:" + v), True)

# True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading.
def xa_air_opt_l_can_cascade_p(blks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and
            al_truthy((
                lambda top:
                    (
                        True
                        if (al_num_eq(al_len(xa_air_blk_insts(blk)), 0) and al_equal(top, "jump"))
                        else (
                            (
                                lambda as_:
                                    (
                                        pairp(as_) and
                                        (pairp(tail(as_)) and (pairp(tail(tail(as_))) and al_equal(nth(1, as_), nth(2, as_))))
                                    )
                            )(xa_air_term_args(tm))
                            if al_equal(top, "br")
                            else None
                        )
                    )
            )(str(xa_air_term_op(tm))))):
            return True
        else:
            return xa_air_opt_l_can_cascade_p(blks, al_wrap((b + 1)), nb)

# Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks.
def xa_air_opt_l_post_dce_cascade(blks, blkidx, chg, has_hnd, has_hcase, rem: int):
    if (rem <= 0):
        return [blks, blkidx, chg]
    else:
        tr = xa_air_opt_l_jump_thread_core_opt(blks, has_hcase)
        if (tail(tr) is None):
            return [blks, blkidx, chg]
        else:
            pr = xa_air_opt_prune_unreachable_with_rpo(head(tr), blkidx, None)
            dr = xa_air_opt_dce_after_prune(pr, (has_hnd if al_truthy(has_hnd) else has_hcase))
            return xa_air_opt_l_post_dce_cascade(head(dr), nth(1, pr), True, has_hnd, has_hcase, al_wrap((rem - 1)))

# True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150).
# local
def xa_be_x64_ovf_i32_p(v):
    return (
        numberp(v) and
        (al_bool((not f64p(v))) and (al_bool((v >= -2147483648)) and al_bool((v <= 2147483647))))
    )

# Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`.
# local
def xa_be_x64_ovf_del_overlap(keys, off, m):
    if (keys is None):
        return m
    else:
        k = head(keys)
        d = al_wrap((k - off))
        return xa_be_x64_ovf_del_overlap(tail(keys), off, (map_del(m, k) if ((d > -8) and (d < 8)) else m))

# Collect all local label definitions `(0 lbl)` in `xs` into map `defs`.
# local
def xa_be_x64_ovf_collect_defs(xs, defs):
    if (xs is None):
        return defs
    else:
        ins = head(xs)
        return xa_be_x64_ovf_collect_defs(tail(xs), (map_put(defs, nth(1, ins), True) if al_num_eq(head(ins), 0) else defs))

# True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input.
def xa_be_x64_r11_ext_clobber_p(tgt, defs):
    return (
        stringp(tgt) and
        (
            al_bool((not (tgt in defs))) and
            (
                al_bool((not al_equal(tgt, "rt_tail_guard"))) and
                (
                    al_bool((not al_equal(tgt, "rt_tail_guard_chk"))) and
                    al_bool((string_find(tgt, "_r11", 0) < 0))
                )
            )
        )
    )

# True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read).
# local
def xa_be_x64_r11_dead_at_p(xs, defs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 2) and al_num_eq(nth(1, ins), 11) and (not al_num_eq(nth(2, ins), 11))):
            return True
        elif (al_num_eq(op, 1) and al_num_eq(nth(1, ins), 11) and (not al_num_eq(nth(2, ins), 11))):
            return True
        elif ((al_num_eq(op, 4) or al_num_eq(op, 70)) and al_num_eq(nth(1, ins), 11)):
            return True
        elif al_num_eq(op, 21):
            return True
        elif (al_num_eq(op, 9) or al_num_eq(op, 7)):
            return xa_be_x64_r11_ext_clobber_p(nth(1, ins), defs)
        elif (al_num_eq(op, 150) or
            (al_num_eq(op, 1) and (not al_num_eq(nth(2, ins), 11))) or
            (al_num_eq(op, 2) and (not al_num_eq(nth(1, ins), 11)) and (not al_num_eq(nth(2, ins), 11))) or
            (al_num_eq(op, 4) and (not al_num_eq(nth(1, ins), 11))) or
            (al_num_eq(op, 70) and (not al_num_eq(nth(1, ins), 11))) or
            (al_num_eq(op, 71) and (not al_num_eq(nth(2, ins), 11))) or
            (al_num_eq(op, 3) and (not al_num_eq(nth(1, ins), 11)) and (not al_num_eq(nth(3, ins), 11))) or
            (al_num_eq(op, 137) and (not al_num_eq(nth(1, ins), 11))) or
            (al_num_eq(op, 31) and (not al_num_eq(nth(1, ins), 11))) or
            (al_num_eq(op, 10) and (not al_num_eq(nth(1, ins), 11)))):
            return xa_be_x64_r11_dead_at_p(tail(xs), defs)
        else:
            return None

# Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`.
# local
def xa_be_x64_ovf_take_r11_tcstores(xs, acc):
    if (pairp(xs) and
        al_truthy((
            lambda ins:
                (
                    al_bool(al_num_eq(head(ins), 71)) and
                    (al_bool((nth(1, ins) >= 512)) and al_bool(al_num_eq(nth(2, ins), 11)))
                )
        )(head(xs)))):
        return xa_be_x64_ovf_take_r11_tcstores(tail(xs), cons(nth(1, head(xs)), acc))
    else:
        return cons(acc, xs)

# Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`.
# local
def xa_be_x64_ovf_emit_imm150s(offs, imm, acc):
    if (offs is None):
        return acc
    else:
        return xa_be_x64_ovf_emit_imm150s(tail(offs), imm, cons([150, head(offs), imm], acc))

# Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`.
# local
def xa_be_x64_ovf_slot_safe_p(op, ins):
    u = xa_be_x64_lv_sc_rw_mask(ins, 0)
    if (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)):
        return al_bool((not al_num_eq(nth(1, ins), 5)))
    elif ((u >= 0) and al_num_eq((u & 32), 0)):
        return True
    elif (al_num_eq(op, 75) or
        al_num_eq(op, 82) or
        al_num_eq(op, 83) or
        al_num_eq(op, 85) or
        al_num_eq(op, 86) or
        al_num_eq(op, 87) or
        al_num_eq(op, 88) or
        al_num_eq(op, 89) or
        al_num_eq(op, 90) or
        al_num_eq(op, 91) or
        al_num_eq(op, 94) or
        al_num_eq(op, 99) or
        al_num_eq(op, 100) or
        al_num_eq(op, 101) or
        al_num_eq(op, 102) or
        al_num_eq(op, 116) or
        al_num_eq(op, 117) or
        al_num_eq(op, 118) or
        al_num_eq(op, 119) or
        al_num_eq(op, 152) or
        al_num_eq(op, 168) or
        al_num_eq(op, 179) or
        al_num_eq(op, 180) or
        al_num_eq(op, 181) or
        al_num_eq(op, 184) or
        al_num_eq(op, 185) or
        al_num_eq(op, 186) or
        al_num_eq(op, 191) or
        al_num_eq(op, 192) or
        al_num_eq(op, 193) or
        al_num_eq(op, 194) or
        al_num_eq(op, 195) or
        ((op >= 198) and (op <= 206)) or
        al_num_eq(op, 208) or
        al_num_eq(op, 209) or
        ((op >= 212) and (op <= 226)) or
        al_num_eq(op, 262) or
        al_num_eq(op, 264) or
        al_num_eq(op, 265)):
        return True
    elif (al_num_eq(op, 79) or
        al_num_eq(op, 81) or
        al_num_eq(op, 92) or
        al_num_eq(op, 95) or
        al_num_eq(op, 97) or
        al_num_eq(op, 114)):
        return al_bool((not al_num_eq(nth(2, ins), 5)))
    elif (al_num_eq(op, 57) or
        al_num_eq(op, 58) or
        al_num_eq(op, 63) or
        al_num_eq(op, 64) or
        al_num_eq(op, 65) or
        al_num_eq(op, 66) or
        al_num_eq(op, 67) or
        al_num_eq(op, 80) or
        al_num_eq(op, 84) or
        al_num_eq(op, 93) or
        al_num_eq(op, 137) or
        al_num_eq(op, 138) or
        al_num_eq(op, 183) or
        al_num_eq(op, 207) or
        al_num_eq(op, 238)):
        return al_bool((not al_num_eq(nth(1, ins), 5)))
    else:
        return None

# Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`.
# local
def xa_be_x64_fwd_imm_ovf_loop(xs, safe_slot_min, defs, reg_m, slot_m, acc, chg):
    if (xs is None):
        return cons((reverse(acc) if al_truthy(chg) else None), chg)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 2) and
            al_num_eq(nth(1, ins), 11) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) in slot_m)):
            imm = slot_m.get(nth(3, ins))
            tk = xa_be_x64_ovf_take_r11_tcstores(r1, None)
            offs = head(tk)
            rest = tail(tk)
            if (pairp(offs) and al_truthy(xa_be_x64_r11_dead_at_p(rest, defs))):
                return xa_be_x64_fwd_imm_ovf_loop(rest, safe_slot_min, defs, map_del(reg_m, 11), slot_m, xa_be_x64_ovf_emit_imm150s(reverse(offs), imm, acc), True)
            else:
                return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, map_put(reg_m, 11, imm), slot_m, cons(ins, acc), chg)
        elif (al_num_eq(op, 142) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < 0) and
            (nth(2, ins) >= safe_slot_min)):
            off = nth(2, ins)
            imm = nth(3, ins)
            sm0 = xa_be_x64_ovf_del_overlap(map_keys(slot_m), off, slot_m)
            sm1 = (map_put(sm0, off, imm) if al_truthy(xa_be_x64_ovf_i32_p(imm)) else sm0)
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, cons(ins, acc), chg)
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < 0) and
            (nth(2, ins) >= safe_slot_min)):
            off = nth(2, ins)
            src = nth(3, ins)
            sm0 = xa_be_x64_ovf_del_overlap(map_keys(slot_m), off, slot_m)
            sm1 = (map_put(sm0, off, reg_m.get(src)) if (src in reg_m) else sm0)
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, cons(ins, acc), chg)
        elif (al_num_eq(op, 4) and (not al_num_eq(nth(1, ins), 4)) and (not al_num_eq(nth(1, ins), 5))):
            r = nth(1, ins)
            imm = nth(2, ins)
            rm1 = (map_put(reg_m, r, imm) if al_truthy(xa_be_x64_ovf_i32_p(imm)) else map_del(reg_m, r))
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, rm1, slot_m, cons(ins, acc), chg)
        elif (al_num_eq(op, 163) and
            al_num_eq(nth(1, ins), nth(2, ins)) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5))):
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, map_put(reg_m, nth(1, ins), 0), slot_m, cons(ins, acc), chg)
        elif (al_num_eq(op, 71) or
            al_num_eq(op, 150) or
            ((al_num_eq(op, 3) or al_num_eq(op, 142)) and (not al_num_eq(nth(1, ins), 5)))):
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, slot_m, cons(ins, acc), chg)
        elif al_truthy(xa_be_x64_ovf_slot_safe_p(op, ins)):
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, {}, slot_m, cons(ins, acc), chg)
        else:
            return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, {}, {}, cons(ins, acc), chg)

# Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs.
def xa_be_x64_fwd_imm_ovf_stores(ir, safe_slot_min):
    if ((ir is None) or (safe_slot_min >= 0)):
        return ir
    else:
        defs = xa_be_x64_ovf_collect_defs(ir, {})
        r = xa_be_x64_fwd_imm_ovf_loop(ir, safe_slot_min, defs, {}, {}, None, None)
        if al_truthy(tail(r)):
            return head(r)
        else:
            return ir

# True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`.
# local
def xa_be_x64_tc_ovf_noreturn_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((not al_equal(lbl, "rt_err_i64_msg"))) and
            (
                (al_bool((al_len(lbl) > 7)) and al_equal(al_sub(lbl, 0, 7), "rt_err_")) or
                (
                    al_equal(lbl, "rt_prim_oob") or
                    (
                        al_equal(lbl, "rt_prim_oob_val") or
                        (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_sb_cap_err") or
                                (
                                    al_equal(lbl, "rt_sb_stack_err") or
                                    (
                                        al_equal(lbl, "rt_sandbox_fuel_err") or
                                        (al_equal(lbl, "rt_gc_oom") or (al_equal(lbl, "rt_fatal_str") or al_equal(lbl, "rt_b_error")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
# canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
# local
def xa_be_x64_tc_ovf_bad_rbp_op_p(op, ins):
    u = xa_be_x64_lv_sc_rw_mask(ins, 0)
    return al_bool((not al_truthy((True if (al_equal(ins, [18, 5]) or
        al_equal(ins, [19, 5]) or
        al_equal(ins, [1, 5, 4]) or
        al_equal(ins, [1, 4, 5])) else ((
        al_bool((not al_num_eq(nth(1, ins), 5))) and
        (al_bool((nth(3, ins) < 0)) and al_bool(al_num_eq((nth(3, ins) & 7), 0)))
    ) if (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)) else ((
        al_bool((not al_num_eq(nth(3, ins), 5))) and
        (al_bool((nth(2, ins) < 0)) and al_bool(al_num_eq((nth(2, ins) & 7), 0)))
    ) if (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)) else ((al_bool((nth(2, ins) < 0)) and al_bool(al_num_eq((nth(2, ins) & 7), 0))) if (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5)) else (True if ((u >= 0) and al_num_eq((u & 32), 0)) else (True if (al_num_eq(op, 0) or
        al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9) or
        al_num_eq(op, 20) or
        al_num_eq(op, 21) or
        al_num_eq(op, 51) or
        al_num_eq(op, 52) or
        al_num_eq(op, 54) or
        al_num_eq(op, 55) or
        al_num_eq(op, 68) or
        al_num_eq(op, 75) or
        al_num_eq(op, 82) or
        al_num_eq(op, 83) or
        al_num_eq(op, 85) or
        al_num_eq(op, 86) or
        al_num_eq(op, 87) or
        al_num_eq(op, 88) or
        al_num_eq(op, 89) or
        al_num_eq(op, 90) or
        al_num_eq(op, 91) or
        al_num_eq(op, 94) or
        al_num_eq(op, 99) or
        al_num_eq(op, 100) or
        al_num_eq(op, 101) or
        al_num_eq(op, 102) or
        al_num_eq(op, 116) or
        al_num_eq(op, 117) or
        al_num_eq(op, 118) or
        al_num_eq(op, 119) or
        al_num_eq(op, 152) or
        al_num_eq(op, 168) or
        al_num_eq(op, 179) or
        al_num_eq(op, 180) or
        al_num_eq(op, 181) or
        al_num_eq(op, 184) or
        al_num_eq(op, 185) or
        al_num_eq(op, 186) or
        al_num_eq(op, 191) or
        al_num_eq(op, 192) or
        al_num_eq(op, 193) or
        al_num_eq(op, 194) or
        al_num_eq(op, 195) or
        ((op >= 198) and (op <= 206)) or
        al_num_eq(op, 208) or
        al_num_eq(op, 209) or
        ((op >= 212) and (op <= 226)) or
        al_num_eq(op, 243) or
        al_num_eq(op, 244) or
        al_num_eq(op, 262) or
        al_num_eq(op, 264) or
        al_num_eq(op, 265)) else (al_bool((not al_num_eq(nth(1, ins), 5))) if (al_num_eq(op, 18) or
        al_num_eq(op, 19) or
        al_num_eq(op, 57) or
        al_num_eq(op, 58) or
        al_num_eq(op, 63) or
        al_num_eq(op, 64) or
        al_num_eq(op, 65) or
        al_num_eq(op, 66) or
        al_num_eq(op, 67) or
        al_num_eq(op, 80) or
        al_num_eq(op, 84) or
        al_num_eq(op, 93) or
        al_num_eq(op, 96) or
        al_num_eq(op, 98) or
        al_num_eq(op, 115) or
        al_num_eq(op, 137) or
        al_num_eq(op, 138) or
        al_num_eq(op, 151) or
        al_num_eq(op, 183) or
        al_num_eq(op, 207) or
        al_num_eq(op, 238)) else (al_bool((not al_num_eq(nth(2, ins), 5))) if (al_num_eq(op, 17) or
        al_num_eq(op, 79) or
        al_num_eq(op, 81) or
        al_num_eq(op, 92) or
        al_num_eq(op, 95) or
        al_num_eq(op, 97) or
        al_num_eq(op, 114)) else ((al_bool((not al_num_eq(nth(1, ins), 5))) and al_bool((not al_num_eq(nth(2, ins), 5)))) if (al_num_eq(op, 29) or
        al_num_eq(op, 30) or
        al_num_eq(op, 69) or
        al_num_eq(op, 78) or
        al_num_eq(op, 139) or
        al_num_eq(op, 189)) else None))))))))))))

# Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok).
# local
def xa_be_x64_tc_ovf_cfg_build(xs, cur_lbl, defs, succs_m):
    if (xs is None):
        return succs_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 0):
            nlbl = nth(1, ins)
            sm1 = (succs_m if (cur_lbl is None) else map_put(succs_m, cur_lbl, cons(nlbl, succs_m.get(cur_lbl))))
            return xa_be_x64_tc_ovf_cfg_build(r1, nlbl, defs, sm1)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            sm1 = (
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
                if ((not (cur_lbl is None)) and (tgt in defs))
                else succs_m
            )
            return xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            sm1 = (
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
                if ((not (cur_lbl is None)) and (tgt in defs))
                else succs_m
            )
            return xa_be_x64_tc_ovf_cfg_build(r1, None, defs, sm1)
        elif (al_num_eq(op, 21) or al_num_eq(op, 9)):
            return xa_be_x64_tc_ovf_cfg_build(r1, None, defs, succs_m)
        else:
            return xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m)

# Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles.
# local
def xa_be_x64_tc_ovf_dfs(stk, color, succs_m):
    if (stk is None):
        return cons(True, color)
    else:
        top = head(stk)
        u = head(top)
        rem = tail(top)
        if (rem is None):
            return xa_be_x64_tc_ovf_dfs(tail(stk), map_put(color, u, 2), succs_m)
        else:
            v = head(rem)
            nstk = cons(cons(u, tail(rem)), tail(stk))
            vc = color.get(v)
            if al_equal(vc, 1):
                return cons(None, color)
            elif al_equal(vc, 2):
                return xa_be_x64_tc_ovf_dfs(nstk, color, succs_m)
            else:
                return xa_be_x64_tc_ovf_dfs(cons(cons(v, succs_m.get(v)), nstk), map_put(color, v, 1), succs_m)

# Run three-color cycle detection across all local labels in `ks`.
# local
def xa_be_x64_tc_ovf_acyclic_p(ks, color, succs_m):
    if (ks is None):
        return True
    elif (not (color.get(head(ks)) is None)):
        return xa_be_x64_tc_ovf_acyclic_p(tail(ks), color, succs_m)
    else:
        u = head(ks)
        r = xa_be_x64_tc_ovf_dfs([cons(u, succs_m.get(u))], map_put(color, u, 1), succs_m)
        if (head(r) is None):
            return None
        else:
            return xa_be_x64_tc_ovf_acyclic_p(tail(ks), tail(r), succs_m)

# Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil.
# local
def xa_be_x64_tc_ovf_scan(xs, seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf):
    if (xs is None):
        if al_truthy(has_ovf):
            return [seen_lbls, ref_lbls, wr_cnt, bad_slot]
        else:
            return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 53) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 177) or
            al_num_eq(op, 178)):
            return None
        elif (al_num_eq(op, 9) and (not al_truthy(xa_be_x64_tc_ovf_noreturn_p(nth(1, ins))))):
            return None
        elif ((al_num_eq(op, 71) or al_num_eq(op, 150)) and (nth(1, ins) >= 512)):
            return None
        elif (al_num_eq(op, 70) and al_num_eq(nth(2, ins), 0)):
            return None
        elif al_truthy(xa_be_x64_tc_ovf_bad_rbp_op_p(op, ins)):
            return None
        elif al_num_eq(op, 0):
            return xa_be_x64_tc_ovf_scan(tail(xs), map_put(seen_lbls, nth(1, ins), True), ref_lbls, wr_cnt, bad_slot, has_ovf)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, map_put(ref_lbls, nth(2, ins), True), wr_cnt, bad_slot, has_ovf)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, map_put(ref_lbls, nth(1, ins), True), wr_cnt, bad_slot, has_ovf)
        elif (al_num_eq(op, 70) and (nth(2, ins) >= 512)):
            return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, True)
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
            disp = nth(2, ins)
            if (not al_num_eq((disp & 7), 0)):
                return None
            else:
                prev = wr_cnt.get(disp)
                return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, map_put(wr_cnt, disp, (1 if (prev is None) else al_wrap((prev + 1)))), bad_slot, has_ovf)
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0)):
            if (not al_num_eq((nth(3, ins) & 7), 0)):
                return None
            else:
                return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf)
        elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
            return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, map_put(bad_slot, nth(2, ins), True), has_ovf)
        else:
            return xa_be_x64_tc_ovf_scan(tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf)

# Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`.
# local
def xa_be_x64_tc_ovf_find_slots(xs, ref_lbls, wr_cnt, bad_slot, reg_m, slot_m):
    if (xs is None):
        return slot_m
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 21)):
            return slot_m
        elif (al_num_eq(op, 0) and (nth(1, ins) in ref_lbls)):
            return slot_m
        elif (al_num_eq(op, 70) and (nth(2, ins) >= 512)):
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), nth(2, ins)), slot_m)
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in slot_m)):
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), slot_m.get(nth(3, ins))), slot_m)
        elif al_num_eq(op, 1):
            dst = nth(1, ins)
            src = nth(2, ins)
            rm1 = (map_put(reg_m, dst, reg_m.get(src)) if (src in reg_m) else map_del(reg_m, dst))
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, rm1, slot_m)
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
            disp = nth(2, ins)
            src = nth(3, ins)
            sm1 = (
                map_put(slot_m, disp, reg_m.get(src))
                if ((not (disp in bad_slot)) and al_equal(wr_cnt.get(disp), 1) and (src in reg_m))
                else slot_m
            )
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, sm1)
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 10) or
            al_num_eq(op, 22) or
            al_num_eq(op, 28) or
            al_num_eq(op, 150) or
            al_num_eq(op, 71) or
            al_num_eq(op, 18) or
            al_num_eq(op, 20) or
            al_num_eq(op, 142) or
            al_num_eq(op, 3)):
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, slot_m)
        elif (al_num_eq(op, 2) or
            al_num_eq(op, 4) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 16) or
            al_num_eq(op, 70) or
            ((op >= 23) and (op <= 27)) or
            ((op >= 31) and (op <= 36)) or
            al_num_eq(op, 137) or
            al_num_eq(op, 163)):
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, map_del(reg_m, nth(1, ins)), slot_m)
        else:
            return xa_be_x64_tc_ovf_find_slots(tail(xs), ref_lbls, wr_cnt, bad_slot, {}, slot_m)

# Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`.
# local
def xa_be_x64_tc_ovf_rewrite(xs, slot_m, lbl_m, defs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 70) and
            al_num_eq(nth(1, ins), 11) and
            (nth(2, ins) >= 512) and
            pairp(r1) and
            al_truthy((
                lambda n1:
                    (
                        al_bool(al_num_eq(head(n1), 3)) and
                        (
                            al_bool(al_num_eq(nth(1, n1), 5)) and
                            (al_bool(al_num_eq(nth(3, n1), 11)) and al_bool((nth(2, n1) in slot_m)))
                        )
                    )
            )(head(r1))) and
            (al_truthy(xa_be_x64_r11_dead_at_p(tail(r1), defs)) or
                al_truthy(xa_be_x64_r11_dead_cfg_p(tail(r1), lbl_m, defs)))):
            return xa_be_x64_tc_ovf_rewrite(tail(r1), slot_m, lbl_m, defs, acc)
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) in slot_m)):
            return xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, acc)
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in slot_m)):
            return xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, cons([70, nth(1, ins), slot_m.get(nth(3, ins))], acc))
        else:
            return xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, cons(ins, acc))

# Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70).
def xa_be_x64_tc_ovf_leaf_fwd(ir):
    if (ir is None):
        return ir
    else:
        sc = xa_be_x64_tc_ovf_scan(ir, {}, {}, {}, {}, None)
        if (sc is None):
            return ir
        else:
            defs = nth(0, sc)
            succs_m = xa_be_x64_tc_ovf_cfg_build(ir, None, defs, {})
            if (not al_truthy(xa_be_x64_tc_ovf_acyclic_p(map_keys(defs), {}, succs_m))):
                return ir
            else:
                slot_m = xa_be_x64_tc_ovf_find_slots(ir, nth(1, sc), nth(2, sc), nth(3, sc), {}, {})
                if al_num_eq(al_len(slot_m), 0):
                    return ir
                else:
                    return xa_be_x64_tc_ovf_rewrite(ir, slot_m, xa_be_x64_tc_ovf_lbl_tails(ir), defs, None)

# Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`).
# local
def xa_air_ipa_fix_pidx_map(params, idx: int, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        pf = xa_air_v_param_facts(p)
        return xa_air_ipa_fix_pidx_map(tail(params), al_wrap((idx + 1)), (
            map_put(acc, nm, idx)
            if (al_equal(ty, "val") and (not al_truthy(xa_air_v_has_fact_p(pf, "fix"))))
            else acc
        ))

# Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`.
# local
def xa_air_ipa_fix_scan_entry(insts, i: int, n: int, pidx_m, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        nacc = (
            (
                lambda idx:
                    (acc if (idx is None) else map_put(acc, idx, True))
            )(pidx_m.get(xa_air_v_op_arg1(head(tail(args)))))
            if (al_equal(op, "h.check") and
                pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) and
                al_equal(xa_air_v_op_arg1(head(args)), "fix") and
                al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")))
            else acc
        )
        return xa_air_ipa_fix_scan_entry(insts, al_wrap((i + 1)), n, pidx_m, nacc)

# Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`.
# local
def xa_air_ipa_fix_cands(funcs, acc):
    if (funcs is None):
        return acc
    else:
        fn = head(funcs)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        blkidx = xa_air_fn_blkidx(fn)
        nacc = (
            (
                lambda blk0:
                    (
                        lambda pidx_m:
                            (
                                lambda min_fix:
                                    (
                                        lambda insts:
                                            (
                                                lambda fm:
                                                    (map_put(acc, xa_air_fn_name(fn), cons(fn, fm)) if (al_len(fm) >= min_fix) else acc)
                                            )((
                                                    {}
                                                    if (al_len(pidx_m) < min_fix)
                                                    else xa_air_ipa_fix_scan_entry(insts, 0, al_len(insts), pidx_m, {})
                                                ))
                                    )(xa_air_blk_insts(blk0))
                            )((1 if (al_len(pidx_m) > 6) else 2))
                    )(xa_air_ipa_fix_pidx_map(xa_air_blk_params(blk0), 0, {}))
            )(blks[0])
            if (al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size"))) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact"))) and
                al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1) and
                (nb >= 1) and
                (not (blkidx is None)) and
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) and
                (not al_truthy(xa_air_ipa_has_handler_p(blks, 0, nb))) and
                (not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blks, 0, nb, blkidx))))
            else acc
        )
        return xa_air_ipa_fix_cands(tail(funcs), nacc)

# Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`.
# local
def xa_air_ipa_fix_edges_ok_p(edges, pos: int, blks, vt, inc_m, fuel: int):
    if (edges is None):
        return True
    elif al_truthy((
        lambda args:
            (
                xa_air_ipa_fix_op_p(nth(pos, args), blks, vt, inc_m, fuel)
                if (pos < xa_list_len(args))
                else None
            )
    )(head(edges))):
        return xa_air_ipa_fix_edges_ok_p(tail(edges), pos, blks, vt, inc_m, fuel)
    else:
        return None

# Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent.
# local
def xa_air_ipa_fix_bp_pos(bparams, nm, i: int):
    if (bparams is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(bparams)), nm):
        return i
    else:
        return xa_air_ipa_fix_bp_pos(tail(bparams), nm, al_wrap((i + 1)))

# True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi).
# local
def xa_air_ipa_fix_op_p(opnd, blks, vt, inc_m, fuel: int):
    tag = xa_air_v_op_tag(opnd)
    if al_eq(tag, sym("imm-i")):
        v = xa_air_v_op_arg1(opnd)
        return ((xa_air_l_fixnum_fits(v) if (not f64p(v)) else None) if numberp(v) else None)
    elif al_eq(tag, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        ve = vt.get(vn)
        if (ve is None):
            return None
        elif al_truthy(xa_air_v_has_fact_p(nth(2, ve), "fix")):
            return True
        elif ((nth(3, ve) >= 0) and (nth(4, ve) >= 0)):
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, nth(3, ve))), nth(4, ve))
            op = str(xa_air_inst_op(ins))
            args = xa_air_inst_args(ins)
            return (
                al_equal(xa_air_opt_h_def_proven_fact(op, args), "fix") or
                (
                    al_equal(op, "h.check") and
                    (
                        pairp(args) and
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) and
                            al_equal(xa_air_v_op_arg1(head(args)), "fix")
                        )
                    )
                )
            )
        elif ((fuel > 0) and (nth(3, ve) > 0) and (nth(4, ve) < 0)):
            blk = al_vec_ref(blks, nth(3, ve))
            pos = xa_air_ipa_fix_bp_pos(xa_air_blk_params(blk), vn, 0)
            eds = inc_m.get(xa_air_blk_name(blk))
            return (
                (
                    (
                        xa_air_ipa_fix_edges_ok_p(eds, pos, blks, vt, inc_m, al_wrap((fuel - 1)))
                        if pairp(eds)
                        else None
                    )
                    if (pos >= 0)
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                else None
            )
        else:
            return None
    else:
        return None

# True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`.
def xa_air_ipa_fix_args_ok_p(cargs, idx: int, fix_idx_m, blks, vt, inc_m):
    if (cargs is None):
        return True
    elif ((idx in fix_idx_m) and (not al_truthy(xa_air_ipa_fix_op_p(head(cargs), blks, vt, inc_m, 2)))):
        return None
    else:
        return xa_air_ipa_fix_args_ok_p(tail(cargs), al_wrap((idx + 1)), fix_idx_m, blks, vt, inc_m)

# Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact.
# local
def xa_air_ipa_fix_add_pfacts(params, idx: int, fix_idx_m, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        pf = xa_air_v_param_facts(p)
        np = (
            [nm, ty, cons("fix", pf)]
            if ((idx in fix_idx_m) and (not al_truthy(xa_air_v_has_fact_p(pf, "fix"))))
            else p
        )
        return xa_air_ipa_fix_add_pfacts(tail(params), al_wrap((idx + 1)), fix_idx_m, cons(np, acc))

# Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`).
def xa_air_ipa_fix_fresh_name(base, id: int, fm):
    cand = ((base + "__fx") if al_num_eq(id, 0) else (base + ("__fx_" + str(id))))
    if (cand in fm):
        return xa_air_ipa_fix_fresh_name(base, al_wrap((id + 1)), fm)
    else:
        return cand

# Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters.
def xa_air_ipa_fix_make_clone(fn, fix_idx_m, new_name):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    blk0 = blks[0]
    nparams = xa_air_ipa_fix_add_pfacts(xa_air_blk_params(blk0), 0, fix_idx_m, None)
    nblk0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(blk0),
        nparams,
        xa_air_blk_insts(blk0),
        xa_air_blk_term(blk0),
        xa_air_blk_attrs(blk0)
    )
    nblks = xa_air_opt_h_merge_blks(blks, 0, nb, map_put({}, 0, nblk0), None)
    nattrs = cons(
        [sym("ipa-owner"), xa_air_ipa_origin_name(fn)],
        xa_air_ipa_strip_clone_attrs(xa_air_fn_attrs(fn), None)
    )
    cfn = xa_air_mk_fn(
        new_name,
        nparams,
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nblks,
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        nattrs
    )
    return xa_air_opt_rebuild_fn(cfn, nblks)

# Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module).
# local
def xa_air_ipa_fix_rw_insts(insts, i: int, n: int, caller_nm, blks, vt, inc_m, cands, st, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), st, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (al_equal(op, "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "noinline"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "unique"))))
            else None
        )
        ent = (None if ((cn is None) or al_equal(cn, caller_nm)) else cands.get(cn))
        if ((not (ent is None)) and
            al_num_eq(xa_list_len(tail(args)), xa_list_len(xa_air_fn_params(head(ent)))) and
            al_truthy(xa_air_ipa_fix_args_ok_p(tail(args), 0, tail(ent), blks, vt, inc_m))):
            cl_m = nth(0, st)
            fm = nth(1, st)
            clones = nth(2, st)
            cnt = nth(3, st)
            existing = cl_m.get(cn)
            if (not (existing is None)):
                nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons([sym("imm-sym"), existing], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    attrs
                )
                return xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(nins, acc), True)
            elif (cnt >= 64):
                return xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(ins, acc), chg)
            else:
                new_nm = xa_air_ipa_fix_fresh_name(cn, 0, fm)
                cfn = xa_air_ipa_fix_make_clone(head(ent), tail(ent), new_nm)
                nst = [map_put(cl_m, cn, new_nm), map_put(fm, new_nm, cfn), cons(cfn, clones), al_wrap((cnt + 1))]
                nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons([sym("imm-sym"), new_nm], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    attrs
                )
                return xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, nst, cons(nins, acc), True)
        else:
            return xa_air_ipa_fix_rw_insts(insts, al_wrap((i + 1)), n, caller_nm, blks, vt, inc_m, cands, st, cons(ins, acc), chg)

# Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`.
# local
def xa_air_ipa_fix_rw_blks(blks, b: int, nb: int, caller_nm, vt, inc_m, cands, st, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), st, chg]
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_ipa_fix_rw_insts(insts, 0, al_len(insts), caller_nm, blks, vt, inc_m, cands, st, None, None)
        rt = xa_air_ipa_fix_rw_term(xa_air_blk_term(blk), caller_nm, blks, vt, inc_m, cands, nth(1, r))
        bchg = al_or(nth(2, r), lambda: nth(2, rt))
        nblk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                nth(0, rt),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_ipa_fix_rw_blks(blks, al_wrap((b + 1)), nb, caller_nm, vt, inc_m, cands, nth(1, rt), cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`.
# local
def xa_air_ipa_fix_has_site_p(blks, b: int, nb: int, caller_nm, cands):
    if (b >= nb):
        return None
    elif (al_truthy(xa_air_opt_h_inline_insts_site_p(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), cands, caller_nm)) or
        al_truthy(xa_air_ipa_fix_term_site_p(xa_air_blk_term(al_vec_ref(blks, b)), cands, caller_nm))):
        return True
    else:
        return xa_air_ipa_fix_has_site_p(blks, al_wrap((b + 1)), nb, caller_nm, cands)

# Loop over all module functions rewriting provably-`"fix"` calls to specialized clones.
# local
def xa_air_ipa_fix_fns_loop(fns, cands, st, acc, chg):
    if (fns is None):
        return [reverse(acc), st, chg]
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        nm = xa_air_fn_name(fn)
        if (not al_truthy(xa_air_ipa_fix_has_site_p(blks, 0, nb, nm, cands))):
            return xa_air_ipa_fix_fns_loop(tail(fns), cands, st, cons(fn, acc), chg)
        else:
            inc_m = xa_air_ipa_collect_inc(blks, 0, nb, {})
            r = xa_air_ipa_fix_rw_blks(blks, 0, nb, nm, xa_air_fn_valtbl(fn), inc_m, cands, st, None, None)
            nfn = (xa_air_opt_rebuild_fn(fn, nth(0, r)) if al_truthy(nth(2, r)) else fn)
            return xa_air_ipa_fix_fns_loop(tail(fns), cands, nth(1, r), cons(nfn, acc), (chg if al_truthy(chg) else nth(2, r)))

# Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`.
def xa_air_opt_h_inline_const_args(cargs, vt, acc: int):
    if (cargs is None):
        return acc
    else:
        op = head(cargs)
        tag = xa_air_v_op_tag(op)
        is_c = (True if (al_eq(tag, sym("imm-i")) or al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t"))) else ((
            lambda ve:
                (al_bool((not (ve is None))) and al_equal(nth(5, ve), "h.const"))
        )(vt.get(xa_air_v_op_arg1(op))) if al_eq(tag, sym("var")) else None))
        return xa_air_opt_h_inline_const_args(tail(cargs), vt, (al_wrap((acc + 1)) if al_truthy(is_c) else acc))

# Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
# private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
def xa_air_ipa_spec_fixnum(funcs):
    cands = xa_air_ipa_fix_cands(funcs, {})
    if al_num_eq(al_len(cands), 0):
        return xa_air_ipa_mark_sv_nomv(funcs)
    else:
        fm = xa_air_sroa_fn_map(funcs, {})
        r = xa_air_ipa_fix_fns_loop(funcs, cands, [{}, fm, None, 0], None, None)
        out = (funcs if (not al_truthy(nth(2, r))) else xa_append_fast(nth(0, r), reverse(nth(2, nth(1, r)))))
        return xa_air_ipa_mark_sv_nomv(out)

