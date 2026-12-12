# [Alien pure view (python) | 89 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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

# Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
# for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
def xa_vlu_subst_work(slot, subst):
    return xa_vlu_subst_work_n(slot, subst, 16)

# Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely.
def xa_vlu_subst_work_n(slot, subst, depth):
    if ((slot is None) or (depth <= 0)):
        return None
    elif al_truthy(xa_vecn_int_lit_p(slot)):
        if al_truthy(xa_vlin_in_bound_p(slot, 1073741824)):
            return [slot, None]
        else:
            return None
    elif al_truthy(xa_vecn_len_rigid_p(slot)):
        return [0, [cons(slot, 1)]]
    elif al_truthy(xa_vecn_len_var_p(slot)):
        d = xa_gtyp_deref(slot, subst)
        if (d is None):
            return None
        elif al_truthy(xa_vecn_len_var_p(d)):
            return [0, [cons(d, 1)]]
        else:
            return xa_vlu_subst_work_n(d, subst, (depth - 1))
    elif al_truthy(xa_vlin_p(slot)):
        c0 = nth(1, slot)
        if al_truthy(xa_vlin_in_bound_p(c0, 1073741824)):
            return xa_vlu_subst_terms(nth(2, slot), subst, (depth - 1), [c0, None])
        else:
            return None
    else:
        return None

# Accumulates substituted linear terms into a work form using intermediate work arithmetic.
def xa_vlu_subst_terms(ts, subst, depth, acc):
    if (acc is None):
        return None
    elif (ts is None):
        return acc
    else:
        it = head(ts)
        vw = xa_vlu_subst_work_n(head(it), subst, depth)
        sw = xa_vlin_work_scale(vw, tail(it))
        return xa_vlu_subst_terms(tail(ts), subst, depth, xa_vlin_work_add(acc, sw))

# Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
# and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
def xa_vlu_deref_len(l, subst):
    if al_truthy(xa_vecn_int_lit_p(l)):
        return l
    elif al_truthy(xa_vecn_len_rigid_p(l)):
        return l
    elif al_truthy(xa_vecn_len_var_p(l)):
        d = xa_gtyp_deref(l, subst)
        if (d is None):
            return None
        elif al_truthy(xa_vlin_p(d)):
            return xa_vlin_work_slot(xa_vlu_subst_work(d, subst))
        else:
            return d
    elif al_truthy(xa_vlin_p(l)):
        return xa_vlin_work_slot(xa_vlu_subst_work(l, subst))
    else:
        return l

# Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`.
def xa_vlu_fresh_len(l, tmap, uvmap, gid):
    return xa_vlu_fresh_terms(nth(2, l), tmap, uvmap, gid, [nth(1, l), None])

# Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form.
def xa_vlu_fresh_terms(ts, tmap, uvmap, gid, wacc):
    if (wacc is None):
        return [None, uvmap, gid]
    elif (ts is None):
        return [xa_vlin_work_slot(wacc), uvmap, gid]
    else:
        it = head(ts)
        fr = xa_vecn_fresh_len(head(it), tmap, uvmap, gid)
        fw = xa_vlin_parts(nth(0, fr))
        sw = xa_vlin_work_scale(fw, tail(it))
        return xa_vlu_fresh_terms(tail(ts), tmap, nth(1, fr), nth(2, fr), xa_vlin_work_add(wacc, sw))

# Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot.
def xa_vlu_inst_poly_len(l, min_gid, uvmap, gid):
    if (al_truthy(xa_vecn_len_var_p(l)) and (nth(1, l) >= min_gid)):
        uk = str(nth(1, l))
        uh = xa_avl_get(uk, uvmap)
        if (not (uh is None)):
            return [tail(uh), uvmap, gid]
        else:
            nv = ["uv", gid]
            return [nv, xa_avl_put(uk, nv, uvmap), (gid + 1)]
    elif al_truthy(xa_vlin_p(l)):
        return xa_vlu_inst_poly_terms(nth(2, l), min_gid, uvmap, gid, [nth(1, l), None])
    else:
        return [l, uvmap, gid]

# Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms.
def xa_vlu_inst_poly_terms(ts, min_gid, uvmap, gid, wacc):
    if (wacc is None):
        return [None, uvmap, gid]
    elif (ts is None):
        return [xa_vlin_work_slot(wacc), uvmap, gid]
    else:
        it = head(ts)
        ir = xa_vlu_inst_poly_len(head(it), min_gid, uvmap, gid)
        sw = xa_vlin_work_scale(xa_vlin_parts(nth(0, ir)), tail(it))
        return xa_vlu_inst_poly_terms(tail(ts), min_gid, nth(1, ir), nth(2, ir), xa_vlin_work_add(wacc, sw))

# Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`.
def xa_vlu_len_has_uv_ge_p(l, min_gid, subst):
    d = xa_vlu_deref_len(l, subst)
    if al_truthy(xa_vecn_len_var_p(d)):
        return al_bool((nth(1, d) >= min_gid))
    elif al_truthy(xa_vlin_p(d)):
        return xa_vlu_terms_uv_ge_p(nth(2, d), min_gid)
    else:
        return None

# Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms.
def xa_vlu_terms_uv_ge_p(ts, min_gid):
    if (ts is None):
        return None
    elif (al_truthy(xa_vecn_len_var_p(head(head(ts)))) and (nth(1, head(head(ts))) >= min_gid)):
        return True
    else:
        return xa_vlu_terms_uv_ge_p(tail(ts), min_gid)

# Tests whether a length slot mentions any flexible variable whose id string is in `uvset`.
def xa_vlu_len_has_uv_in_p(l, uvset):
    if (uvset is None):
        return None
    elif al_truthy(xa_vecn_len_var_p(l)):
        return al_bool((not (xa_sb_has_p(str(nth(1, l)), uvset) is None)))
    elif al_truthy(xa_vlin_p(l)):
        return xa_vlu_terms_uv_in_p(nth(2, l), uvset)
    else:
        return None

# Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms.
def xa_vlu_terms_uv_in_p(ts, uvset):
    if (ts is None):
        return None
    elif (al_truthy(xa_vecn_len_var_p(head(head(ts)))) and
        (not (xa_sb_has_p(str(nth(1, head(head(ts)))), uvset) is None))):
        return True
    else:
        return xa_vlu_terms_uv_in_p(tail(ts), uvset)

# Pushes every variable term of a `"lin"` alist onto an explicit traversal stack.
def xa_vlu_push_vars(ts, rem):
    if (ts is None):
        return rem
    else:
        return xa_vlu_push_vars(tail(ts), cons(head(head(ts)), rem))

# Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling.
def xa_vlu_tmap_names(tmap, acc):
    if (tmap is None):
        return acc
    else:
        return xa_vlu_tmap_names_loop(map_keys(tmap), tmap, acc)

# Worker of `xa-vlu-tmap-names` iterating over `tmap` keys.
def xa_vlu_tmap_names_loop(ks, tmap, acc):
    if (ks is None):
        return acc
    else:
        nm = head(ks)
        v = tmap.get(nm)
        return xa_vlu_tmap_names_loop(tail(ks), tmap, (
            xa_avl_put(xa_gtyp_uv_key(nth(1, v)), xa_gtyp_lr_plain(nm), acc)
            if al_truthy(xa_vecn_len_var_p(v))
            else acc
        ))

# Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty.
def xa_vlu_note_tmap_names(tmap, subst):
    if (tmap is None):
        return subst
    else:
        nm = xa_vlu_tmap_names(tmap, (None if (subst is None) else subst.get(" ?vlnames")))
        if (nm is None):
            return subst
        else:
            return xa_avl_put(" ?vlnames", nm, subst)

# Looks up the diagnostic display name of a flexible variable, falling back to `"_"`.
def xa_vlu_uv_disp_name(u, names):
    hit = (None if (names is None) else xa_avl_get(xa_gtyp_uv_key(nth(1, u)), names))
    if (not (hit is None)):
        return tail(hit)
    else:
        return "_"

# Replaces flexible variables inside a `"lin"` term list with their display strings for printing.
def xa_vlu_map_disp_terms(ts, names, acc):
    if (ts is None):
        return reverse(acc)
    else:
        it = head(ts)
        v = head(it)
        nv = (xa_vlu_uv_disp_name(v, names) if al_truthy(xa_vecn_len_var_p(v)) else (nth(1, v) if al_truthy(xa_vecn_len_rigid_p(v)) else v))
        return xa_vlu_map_disp_terms(tail(ts), names, cons(cons(nv, tail(it)), acc))

# Formats a canonical length slot for user diagnostics, preserving signed ints and named variables.
def xa_vlu_fmt_slot(slot, names):
    if (slot is None):
        return "_"
    elif al_truthy(xa_vecn_int_lit_p(slot)):
        return str(slot)
    elif al_truthy(xa_vecn_len_rigid_p(slot)):
        return nth(1, slot)
    elif al_truthy(xa_vecn_len_var_p(slot)):
        return xa_vlu_uv_disp_name(slot, names)
    elif al_truthy(xa_vlin_p(slot)):
        mapped = xa_vlu_map_disp_terms(nth(2, slot), names, None)
        return xa_vlin_fmt_user(["lin", nth(1, slot), mapped])
    else:
        return str(slot)

# Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
# to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
def xa_vlu_fmt_len(l, subst):
    return xa_vlu_fmt_slot(xa_vlu_deref_len(l, subst), None)

# Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack).
def xa_vlu_type_has_vn_p(tp, subst):
    return xa_vlu_has_vn_loop([tp], subst, 0)

# Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors.
def xa_vlu_has_vn_loop(stk, subst, n):
    if ((stk is None) or (n > 256)):
        return None
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        n1 = (n + 1)
        if (not pairp(t0)):
            return xa_vlu_has_vn_loop(rem, subst, n1)
        elif al_equal(head(t0), "vn"):
            return True
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            return xa_vlu_has_vn_loop(xa_rev_prepend(nth(2, t0), rem), subst, n1)
        elif al_equal(head(t0), "fn"):
            return xa_vlu_has_vn_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, n1)
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_vlu_has_vn_loop(xa_rev_prepend(nth(1, t0), rem), subst, n1)
        elif al_equal(head(t0), "?"):
            return xa_vlu_has_vn_loop(cons(nth(1, t0), rem), subst, n1)
        elif al_equal(head(t0), "u"):
            return xa_vlu_has_vn_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, n1)
        else:
            return xa_vlu_has_vn_loop(rem, subst, n1)

# Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
# so an expected return type at the caller can never bind or invent a callee length variable.
def xa_vlu_widen_call_ret(r0, terms):
    if (not pairp(r0)):
        return r0
    else:
        uvset = xa_gtyp_collect_uvs_loop(terms, None)
        if (uvset is None):
            return r0
        else:
            return xa_vlu_widen_vn_eval(r0, uvset, None)

# Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`.
def xa_vlu_widen_vn_eval(t0, uvset, kstk):
    if (not pairp(t0)):
        return xa_vlu_widen_vn_cont(t0, uvset, kstk)
    elif al_equal(head(t0), "vn"):
        len0 = (None if al_truthy(xa_vlu_len_has_uv_in_p(nth(3, t0), uvset)) else nth(3, t0))
        return xa_vlu_widen_vn_eval(nth(2, t0), uvset, cons([10, nth(1, t0), len0, xa_nth_safe(4, t0)], kstk))
    elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
        as_ = nth(2, t0)
        if (as_ is None):
            return xa_vlu_widen_vn_cont(t0, uvset, kstk)
        else:
            return xa_vlu_widen_vn_eval(head(as_), uvset, cons([0, head(t0), nth(1, t0), None, tail(as_)], kstk))
    elif al_equal(head(t0), "fn"):
        ps = nth(1, t0)
        rt = nth(2, t0)
        ef = xa_gtyp_fn_eff(t0)
        if (ps is None):
            return xa_vlu_widen_vn_eval(rt, uvset, cons([2, None, ef], kstk))
        else:
            return xa_vlu_widen_vn_eval(head(ps), uvset, cons([1, None, tail(ps), rt, ef], kstk))
    elif al_equal(head(t0), "values"):
        ts = nth(1, t0)
        if (ts is None):
            return xa_vlu_widen_vn_cont(t0, uvset, kstk)
        else:
            return xa_vlu_widen_vn_eval(head(ts), uvset, cons([5, None, tail(ts), xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "?"):
        return xa_vlu_widen_vn_eval(nth(1, t0), uvset, cons([6], kstk))
    elif al_truthy(xa_gtyp_or_p(t0)):
        ms = nth(1, t0)
        return xa_vlu_widen_vn_eval(head(ms), uvset, cons([9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "u"):
        return xa_vlu_widen_vn_eval(nth(1, t0), uvset, cons([3, nth(2, t0)], kstk))
    else:
        return xa_vlu_widen_vn_cont(t0, uvset, kstk)

# Continuation dispatcher for `xa-vlu-widen-vn-eval`.
def xa_vlu_widen_vn_cont(val, uvset, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            rest = nth(4, fr)
            if (rest is None):
                return xa_vlu_widen_vn_cont([nth(1, fr), nth(2, fr), reverse(ndone)], uvset, rem)
            else:
                return xa_vlu_widen_vn_eval(head(rest), uvset, cons([0, nth(1, fr), nth(2, fr), ndone, tail(rest)], rem))
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            if (rest is None):
                return xa_vlu_widen_vn_eval(nth(3, fr), uvset, cons([2, reverse(ndone), nth(4, fr)], rem))
            else:
                return xa_vlu_widen_vn_eval(head(rest), uvset, cons([1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
        elif al_equal(kind, 2):
            return xa_vlu_widen_vn_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), uvset, rem)
        elif al_equal(kind, 3):
            return xa_vlu_widen_vn_eval(nth(1, fr), uvset, cons([4, val], rem))
        elif al_equal(kind, 4):
            return xa_vlu_widen_vn_cont(["u", nth(1, fr), val], uvset, rem)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            expl = nth(3, fr)
            if (rest is None):
                return xa_vlu_widen_vn_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), uvset, rem)
            else:
                return xa_vlu_widen_vn_eval(head(rest), uvset, cons([5, ndone, tail(rest), expl], rem))
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            inf = nth(3, fr)
            if (rest is None):
                return xa_vlu_widen_vn_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), uvset, rem)
            else:
                return xa_vlu_widen_vn_eval(head(rest), uvset, cons([9, ndone, tail(rest), inf], rem))
        elif al_equal(kind, 10):
            return xa_vlu_widen_vn_cont((
                (["g", "vec", [val]] if al_equal(nth(1, fr), "vec") else nth(1, fr))
                if (nth(2, fr) is None)
                else xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            ), uvset, rem)
        else:
            return xa_vlu_widen_vn_cont(xa_gtyp_mk_opt(val), uvset, rem)

# Returns the list of non-negativity length facts established by the enclosing function's entry guards.
def xa_vlu_facts(subst):
    if (subst is None):
        return None
    else:
        return subst.get(" ?vlfacts")

# Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic.
def xa_vlu_add_fact(l, acc):
    if (al_truthy(xa_vlin_p(l)) and (xa_vlin_nonneg_syn_p(l) is None)):
        return cons(l, acc)
    else:
        return acc

# Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types.
def xa_vlu_param_facts(pts, acc):
    if (pts is None):
        return acc
    else:
        p = head(pts)
        return xa_vlu_param_facts(tail(pts), (xa_vlu_add_fact(nth(3, p), acc) if al_truthy(xa_gtyp_vn_p(p)) else acc))

# Collects guaranteed non-negativity facts from a function's return type (guarded at entry).
def xa_vlu_ret_facts(ret, acc):
    if al_truthy(xa_gtyp_vn_p(ret)):
        return xa_vlu_add_fact(nth(3, ret), acc)
    elif (pairp(ret) and al_equal(head(ret), "?")):
        return xa_vlu_ret_facts(nth(1, ret), acc)
    elif al_truthy(xa_gtyp_or_p(ret)):
        return xa_vlu_ret_or_facts(nth(1, ret), acc)
    else:
        return acc

# Collects guaranteed non-negativity facts from every `"vn"` member of a union return type.
def xa_vlu_ret_or_facts(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_vlu_ret_or_facts(tail(ms), xa_vlu_ret_facts(head(ms), acc))

# Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`.
def xa_vlu_with_facts(dyn, ptypes, ret):
    fs = xa_vlu_ret_facts(ret, xa_vlu_param_facts(ptypes, None))
    if (fs is None):
        return dyn
    else:
        return cons(xa_avl_put(" ?vlfacts", fs, head(dyn)), tail(dyn))

# Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration.
def xa_vlu_tx_open(dyn):
    s0 = head(dyn)
    outer = (None if (s0 is None) else s0.get(" ?vltx"))
    return cons(xa_avl_put(" ?vltx", [None, None, outer, None], s0), tail(dyn))

# Restores the outer transaction slot after a transaction finishes or rolls back.
def xa_vlu_tx_restore(subst, outer):
    return xa_avl_put(" ?vltx", outer, subst)

# Records one length equation `(actual expected)` into the active transaction in `subst`.
def xa_vlu_tx_add(l1, l2, subst):
    tx = subst.get(" ?vltx")
    return xa_avl_put(" ?vltx", [cons([l1, l2], nth(0, tx)), nth(1, tx), nth(2, tx), nth(3, tx)], subst)

# Marks every flexible variable inside length slot `l` as absorbed by a gradual argument.
def xa_vlu_tx_absorb_len(l, abs_2):
    if al_truthy(xa_vecn_len_var_p(l)):
        return xa_avl_put(xa_gtyp_uv_key(nth(1, l)), True, abs_2)
    elif al_truthy(xa_vlin_p(l)):
        return xa_vlu_tx_absorb_terms(nth(2, l), abs_2)
    else:
        return abs_2

# Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms.
def xa_vlu_tx_absorb_terms(ts, abs_2):
    if (ts is None):
        return abs_2
    else:
        return xa_vlu_tx_absorb_terms(tail(ts), xa_vlu_tx_absorb_len(head(head(ts)), abs_2))

# Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active.
def xa_vlu_tx_absorb_slot(l, subst):
    tx = (None if (subst is None) else subst.get(" ?vltx"))
    if (tx is None):
        return subst
    else:
        abs1 = xa_vlu_tx_absorb_len(xa_vlu_deref_len(l, subst), nth(1, tx))
        return xa_avl_put(" ?vltx", [nth(0, tx), abs1, nth(2, tx), nth(3, tx)], subst)

# Marks every flexible length variable in `tk` as absorbed when a length transaction is active.
def xa_vlu_tx_absorb_type(tk, subst):
    tx = (None if (subst is None) else subst.get(" ?vltx"))
    if (tx is None):
        return subst
    else:
        abs1 = xa_vlu_tx_absorb_loop([tk], subst, nth(1, tx), 0)
        return xa_avl_put(" ?vltx", [nth(0, tx), abs1, nth(2, tx), nth(3, tx)], subst)

# Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type.
def xa_vlu_tx_absorb_loop(stk, subst, abs_2, n):
    if ((stk is None) or (n > 256)):
        return abs_2
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        n1 = (n + 1)
        if (not pairp(t0)):
            return xa_vlu_tx_absorb_loop(rem, subst, abs_2, n1)
        elif al_equal(head(t0), "vn"):
            return xa_vlu_tx_absorb_loop(cons(nth(2, t0), rem), subst, xa_vlu_tx_absorb_len(xa_vlu_deref_len(nth(3, t0), subst), abs_2), n1)
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            return xa_vlu_tx_absorb_loop(xa_rev_prepend(nth(2, t0), rem), subst, abs_2, n1)
        elif al_equal(head(t0), "fn"):
            return xa_vlu_tx_absorb_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, abs_2, n1)
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_vlu_tx_absorb_loop(xa_rev_prepend(nth(1, t0), rem), subst, abs_2, n1)
        elif al_equal(head(t0), "?"):
            return xa_vlu_tx_absorb_loop(cons(nth(1, t0), rem), subst, abs_2, n1)
        elif al_equal(head(t0), "u"):
            return xa_vlu_tx_absorb_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, abs_2, n1)
        else:
            return xa_vlu_tx_absorb_loop(rem, subst, abs_2, n1)

# Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`.
def xa_vlu_div_exact(x, d):
    if al_equal(x, 0):
        return 0
    elif (x > 0):
        q = al_div(x, d)
        if al_equal((q * d), x):
            return q
        else:
            return None
    else:
        ax = (0 - x)
        q = al_div(ax, d)
        if al_equal((q * d), ax):
            return (0 - q)
        else:
            return None

# Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`.
def xa_vlu_div_terms(ts, d, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        it = head(ts)
        q = xa_vlu_div_exact(tail(it), d)
        if (q is None):
            return None
        else:
            return xa_vlu_div_terms(tail(ts), d, cons(cons(head(it), q), acc))

# Partitions work-form terms into `(flex-terms . rigid-terms)`.
def xa_vlu_split_flex(ts, flex, rest):
    if (ts is None):
        return cons(reverse(flex), reverse(rest))
    else:
        it = head(ts)
        if al_truthy(xa_vecn_len_var_p(head(it))):
            return xa_vlu_split_flex(tail(ts), cons(it, flex), rest)
        else:
            return xa_vlu_split_flex(tail(ts), flex, cons(it, rest))

# Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
# exact divisibility, canonical bounds, and non-negativity under `facts`.
def xa_vlu_solve_one_var(c0, u, a, rest, facts):
    d = (a if (a > 0) else (0 - a))
    rhs = xa_vlin_work_scale([c0, rest], (-1 if (a > 0) else 1))
    qc = (None if (rhs is None) else xa_vlu_div_exact(head(rhs), d))
    qt = (None if (qc is None) else xa_vlu_div_terms(nth(1, rhs), d, None))
    if (rhs is None):
        return [sym("budget")]
    elif ((qc is None) or (qt is None)):
        return [sym("mismatch")]
    else:
        sol = xa_vlin_work_slot([qc, tail(qt)])
        if (sol is None):
            return [sym("budget")]
        elif al_truthy(xa_vlin_nonneg_p(sol, facts)):
            return [sym("bind"), u, sol]
        else:
            return [sym("neg"), sol, u]

# Runs one elimination pass over pending equations, binding every 1-variable equation found.
def xa_vlu_solve_pass(eqs, subst, facts, rem, prog):
    if (eqs is None):
        return [sym("pass"), subst, reverse(rem), prog]
    else:
        eq0 = head(eqs)
        l1 = nth(0, eq0)
        l2 = nth(1, eq0)
        w1 = xa_vlu_subst_work(l1, subst)
        w2 = xa_vlu_subst_work(l2, subst)
        diff = (
            xa_vlin_work_add(w1, xa_vlin_work_scale(w2, -1))
            if (al_truthy(w1) and al_truthy(w2))
            else None
        )
        if (diff is None):
            return [sym("budget"), l1, l2]
        else:
            sp = xa_vlu_split_flex(nth(1, diff), None, None)
            fl = head(sp)
            rg = tail(sp)
            c0 = head(diff)
            if (fl is None):
                if (al_equal(c0, 0) and (rg is None)):
                    return xa_vlu_solve_pass(tail(eqs), subst, facts, rem, prog)
                else:
                    s1 = xa_vlin_work_slot(w1)
                    s2 = xa_vlin_work_slot(w2)
                    return [sym("mismatch"), (l1 if (s1 is None) else s1), (l2 if (s2 is None) else s2)]
            elif (tail(fl) is None):
                u = head(head(fl))
                a = tail(head(fl))
                sr = xa_vlu_solve_one_var(c0, u, a, rg, facts)
                tag = head(sr)
                if al_eq(tag, sym("bind")):
                    return xa_vlu_solve_pass(tail(eqs), xa_vecn_bind_len(nth(1, sr), nth(2, sr), subst), facts, rem, True)
                elif al_eq(tag, sym("neg")):
                    return [sym("neg"), nth(1, sr), nth(2, sr)]
                else:
                    s1 = xa_vlin_work_slot(w1)
                    s2 = xa_vlin_work_slot(w2)
                    return [tag, (l1 if (s1 is None) else s1), (l2 if (s2 is None) else s2)]
            else:
                return xa_vlu_solve_pass(tail(eqs), subst, facts, cons(eq0, rem), prog)

# Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple.
def xa_vlu_solve_fix(eqs, subst, facts):
    pr = xa_vlu_solve_pass(eqs, subst, facts, None, None)
    if (not al_eq(head(pr), sym("pass"))):
        return pr
    else:
        s1 = nth(1, pr)
        rem = nth(2, pr)
        prog = nth(3, pr)
        if ((rem is None) or (prog is None)):
            return [sym("ok"), s1, rem]
        else:
            return xa_vlu_solve_fix(rem, s1, facts)

# Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`.
def xa_vlu_any_absorbed_p(fl, absorbed):
    if ((fl is None) or (absorbed is None)):
        return None
    elif (not (xa_sb_has_p(xa_gtyp_uv_key(nth(1, head(head(fl)))), absorbed) is None)):
        return True
    else:
        return xa_vlu_any_absorbed_p(tail(fl), absorbed)

# Checks remaining equations after fixed point: absorbs equations touching gradual arguments
# and reports C4 for underdetermined equations among fully indexed arguments.
def xa_vlu_chk_rem(rem, subst, absorbed):
    if (rem is None):
        return [sym("ok")]
    else:
        eq0 = head(rem)
        l1 = nth(0, eq0)
        l2 = nth(1, eq0)
        w1 = xa_vlu_subst_work(l1, subst)
        w2 = xa_vlu_subst_work(l2, subst)
        diff = (
            xa_vlin_work_add(w1, xa_vlin_work_scale(w2, -1))
            if (al_truthy(w1) and al_truthy(w2))
            else None
        )
        if (diff is None):
            return [sym("budget"), l1, l2]
        else:
            fl = head(xa_vlu_split_flex(nth(1, diff), None, None))
            if al_truthy(xa_vlu_any_absorbed_p(fl, absorbed)):
                return xa_vlu_chk_rem(tail(rem), subst, absorbed)
            else:
                return [sym("underdet"), xa_vlin_work_slot(w1), xa_vlin_work_slot(w2), head(nth(0, fl)), head(nth(1, fl))]

# Tests whether any union member in `ms` contains a length-indexed `"vn"` vector.
def xa_vlu_or_has_vn_p(ms, subst):
    if (ms is None):
        return None
    elif al_truthy(xa_vlu_type_has_vn_p(head(ms), subst)):
        return True
    else:
        return xa_vlu_or_has_vn_p(tail(ms), subst)

# Merges all keys from absorbed-UV map `src` into `dst`.
def xa_vlu_abs_merge(src, dst):
    if (src is None):
        return dst
    elif (dst is None):
        return src
    else:
        return xa_vlu_abs_merge_ks(map_keys(src), dst)

# Worker of `xa-vlu-abs-merge`.
def xa_vlu_abs_merge_ks(ks, dst):
    if (ks is None):
        return dst
    else:
        return xa_vlu_abs_merge_ks(tail(ks), xa_avl_put(head(ks), True, dst))

# Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`.
def xa_vlu_strip_branches(bs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        return xa_vlu_strip_branches(tail(bs), cons([nth(0, b), nth(1, b), nth(2, b), nth(4, b), nth(5, b)], acc))

# Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
# keeping only branches that unify and stay locally feasible against `outer-eqs`.
def xa_vlu_or_some_probe(t1, ms, subst, outer_eqs, n, acc):
    if (ms is None):
        return reverse(acc)
    else:
        _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()))
        m = head(ms)
        sprobe = xa_avl_put(" ?vlrec", True, xa_avl_put(" ?vltx", [None, None, None, None], subst))
        r = xa_gtyp_unify_loop_n([cons(t1, m)], sprobe, n)
        if (head(r) is None):
            return xa_vlu_or_some_probe(t1, tail(ms), subst, outer_eqs, (n + 1), acc)
        else:
            bs = tail(r)
            btx = bs.get(" ?vltx")
            beqs = reverse(nth(0, btx))
            check_eqs = xa_append_fast(outer_eqs, beqs)
            sbase = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(subst, None))
            ok = (
                al_bool((check_eqs is None)) or
                al_eq(head(xa_vlu_solve_fix(check_eqs, sbase, xa_vlu_facts(sbase))), sym("ok"))
            )
            return xa_vlu_or_some_probe(t1, tail(ms), subst, outer_eqs, (n + 1), (cons([beqs, nth(1, btx), nth(3, btx), bs, t1, m], acc) if al_truthy(ok) else acc))

# Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
# union members, commits unique surviving members inline, and defers 2+ feasible members as
# a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
def xa_vlu_or_some(t1, ms, subst, n):
    tx = subst.get(" ?vltx")
    outer_eqs = reverse(nth(0, tx))
    prev_rec = subst.get(" ?vlrec")
    bs = xa_vlu_or_some_probe(t1, ms, subst, outer_eqs, n, None)
    if (bs is None):
        return cons(None, subst)
    elif (tail(bs) is None):
        b = head(bs)
        s1 = xa_avl_put(" ?vlrec", prev_rec, nth(3, b))
        neqs = xa_rev_prepend(nth(0, b), nth(0, tx))
        nabs = xa_vlu_abs_merge(nth(1, b), nth(1, tx))
        ndisjs = xa_append_fast(nth(2, b), nth(3, tx))
        return cons(True, xa_avl_put(" ?vltx", [neqs, nabs, nth(2, tx), ndisjs], s1))
    else:
        d = xa_vlu_strip_branches(bs, None)
        return cons(True, xa_avl_put(" ?vltx", [nth(0, tx), nth(1, tx), nth(2, tx), cons(d, nth(3, tx))], subst))

# Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`.
def xa_vlu_filter_branches(bs, subst, rem, facts, acc, last_err):
    if (bs is None):
        return cons(reverse(acc), last_err)
    else:
        b = head(bs)
        res = xa_vlu_solve_fix(xa_append_fast(rem, nth(0, b)), subst, facts)
        if al_eq(head(res), sym("ok")):
            return xa_vlu_filter_branches(tail(bs), subst, rem, facts, cons(b, acc), last_err)
        else:
            return xa_vlu_filter_branches(tail(bs), subst, rem, facts, acc, res)

# Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
# immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
def xa_vlu_pick_disj(disjs, subst, rem, facts, before, best_c, best_bs, best_others, last_err):
    if (disjs is None):
        return [best_bs, best_others, last_err]
    else:
        d = head(disjs)
        fr = xa_vlu_filter_branches(d, subst, rem, facts, None, last_err)
        fbs = head(fr)
        err1 = tail(fr)
        cnt = xa_list_len(fbs)
        others = xa_append_fast(reverse(before), tail(disjs))
        if al_equal(cnt, 0):
            return [None, others, err1]
        elif ((best_c < 0) or (cnt < best_c)):
            if al_equal(cnt, 1):
                return [fbs, others, err1]
            else:
                return xa_vlu_pick_disj(tail(disjs), subst, rem, facts, cons(d, before), cnt, fbs, others, err1)
        else:
            return xa_vlu_pick_disj(tail(disjs), subst, rem, facts, cons(d, before), best_c, best_bs, best_others, err1)

# Pushes candidate search states for each feasible branch onto `work` in source order.
def xa_vlu_push_branch_states(rbs, subst, rem, abs_2, others, replays, work):
    if (rbs is None):
        return work
    else:
        b = head(rbs)
        st = [
            subst,
            xa_append_fast(rem, nth(0, b)),
            xa_vlu_abs_merge(nth(1, b), abs_2),
            xa_append_fast(nth(2, b), others),
            cons(cons(nth(3, b), nth(4, b)), replays)
        ]
        return xa_vlu_push_branch_states(tail(rbs), subst, rem, abs_2, others, replays, cons(st, work))

# Replays value-type unification pairs for every chosen union branch after lengths commit.
def xa_vlu_replay_pairs(replays, subst):
    if (replays is None):
        return cons(True, subst)
    else:
        pr = head(replays)
        s0 = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(subst, None))
        r = xa_gtyp_unify_loop_n([pr], s0, 0)
        if al_truthy(head(r)):
            return xa_vlu_replay_pairs(tail(replays), tail(r))
        else:
            return cons(None, [sym("replay"), head(pr), tail(pr)])

# Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
# length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
def xa_vlu_search_disjs(work, budget, last_err):
    if (work is None):
        return cons(None, ([sym("mismatch"), None, None] if (last_err is None) else last_err))
    elif (budget <= 0):
        return cons(None, [sym("budget"), None, None])
    else:
        st = head(work)
        rest_work = tail(work)
        subst = nth(0, st)
        eqs = nth(1, st)
        abs_2 = nth(2, st)
        disjs = nth(3, st)
        replays = nth(4, st)
        facts = xa_vlu_facts(subst)
        res = ([sym("ok"), subst, None] if (eqs is None) else xa_vlu_solve_fix(eqs, subst, facts))
        if (not al_eq(head(res), sym("ok"))):
            return xa_vlu_search_disjs(rest_work, (budget - 1), res)
        else:
            s1 = nth(1, res)
            rem = nth(2, res)
            if (disjs is None):
                cr = xa_vlu_chk_rem(rem, s1, abs_2)
                if (not al_eq(head(cr), sym("ok"))):
                    return xa_vlu_search_disjs(rest_work, (budget - 1), cr)
                else:
                    rr = xa_vlu_replay_pairs(reverse(replays), s1)
                    if al_truthy(head(rr)):
                        return rr
                    else:
                        return xa_vlu_search_disjs(rest_work, (budget - 1), tail(rr))
            else:
                pk = xa_vlu_pick_disj(disjs, s1, rem, facts, None, -1, None, None, last_err)
                if (nth(0, pk) is None):
                    return xa_vlu_search_disjs(rest_work, (budget - 1), nth(2, pk))
                else:
                    return xa_vlu_search_disjs(xa_vlu_push_branch_states(reverse(nth(0, pk)), s1, rem, abs_2, nth(1, pk), replays, rest_work), (budget - 1), nth(2, pk))

# Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`.
def xa_vlu_tx_commit(dyn):
    s0 = head(dyn)
    tx = (None if (s0 is None) else s0.get(" ?vltx"))
    if (tx is None):
        return cons(True, dyn)
    else:
        eqs = nth(0, tx)
        abs_2 = nth(1, tx)
        outer = nth(2, tx)
        disjs = nth(3, tx)
        if ((eqs is None) and (disjs is None)):
            return cons(True, cons(xa_vlu_tx_restore(s0, outer), tail(dyn)))
        elif (disjs is None):
            s1 = xa_vlu_tx_restore(s0, outer)
            res = xa_vlu_solve_fix(reverse(eqs), s1, xa_vlu_facts(s1))
            if (not al_eq(head(res), sym("ok"))):
                return cons(None, res)
            else:
                cr = xa_vlu_chk_rem(nth(2, res), nth(1, res), abs_2)
                if al_eq(head(cr), sym("ok")):
                    return cons(True, cons(nth(1, res), tail(dyn)))
                else:
                    return cons(None, cr)
        else:
            s1 = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(s0, None))
            sr = xa_vlu_search_disjs([[s1, reverse(eqs), abs_2, reverse(disjs), None]], 256, None)
            if al_truthy(head(sr)):
                return cons(True, cons(xa_vlu_tx_restore(tail(sr), outer), tail(dyn)))
            else:
                return cons(None, tail(sr))

# Feasibility check for a single union alternative trial: rejects provably inconsistent,
# non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
def xa_vlu_tx_trial_ok_p(subst):
    tx = (None if (subst is None) else subst.get(" ?vltx"))
    if ((tx is None) or (nth(0, tx) is None)):
        return True
    else:
        s1 = xa_vlu_tx_restore(subst, None)
        res = xa_vlu_solve_fix(reverse(nth(0, tx)), s1, xa_vlu_facts(s1))
        return al_eq(head(res), sym("ok"))

# Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction.
def xa_vlu_tx_raise(err, subst):
    tag = head(err)
    names = (None if (subst is None) else subst.get(" ?vlnames"))
    if al_eq(tag, sym("underdet")):
        a1 = nth(1, err)
        a2 = nth(2, err)
        s1 = xa_vlu_fmt_slot((a2 if al_truthy(xa_vlin_p(a2)) else a1), names)
        s2 = xa_vlu_fmt_slot((a1 if al_truthy(xa_vlin_p(a2)) else a2), names)
        u1 = xa_vlu_uv_disp_name(nth(3, err), names)
        u2 = xa_vlu_uv_disp_name(nth(4, err), names)
        raise RuntimeError(("Type error: underdetermined length: cannot solve " + (s1 + (" = " + (s2 + (" for both " + (u1 + (" and " + (u2 + "; give one argument a known length")))))))))
    elif al_eq(tag, sym("neg")):
        raise RuntimeError(("Type error: length " + (xa_vlu_fmt_slot(nth(1, err), names) + (" inferred for " + (xa_vlu_uv_disp_name(nth(2, err), names) + " may be negative")))))
    elif al_eq(tag, sym("budget")):
        raise RuntimeError(("Type error: length " + (xa_vlu_fmt_slot((nth(2, err) if al_truthy(xa_vlin_p(nth(2, err))) else nth(1, err)), names) + " exceeds the length budget")))
    elif al_eq(tag, sym("replay")):
        raise RuntimeError(("Type error: argument expected " + (xa_gtyp_fmt_eval(nth(2, err), subst, None) + (", got " + xa_gtyp_fmt_eval(nth(1, err), subst, None)))))
    else:
        raise RuntimeError(("Type error: length mismatch: " + (xa_vlu_fmt_slot(nth(2, err), names) + (" vs " + xa_vlu_fmt_slot(nth(1, err), names)))))

# Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic.
def xa_vlu_tx_commit_or_raise(dyn):
    r = xa_vlu_tx_commit(dyn)
    if al_truthy(head(r)):
        return tail(r)
    else:
        return xa_vlu_tx_raise(tail(r), head(dyn))

# Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics.
def xa_vlu_chk_arg_pairs_tmap(hn, args, exps, tmap, state, dyn):
    if (tmap is None):
        return xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn)
    else:
        s0 = head(dyn)
        prev = (None if (s0 is None) else s0.get(" ?vlnames"))
        dyn1 = cons(xa_vlu_note_tmap_names(tmap, s0), tail(dyn))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn1)
        return cons(xa_avl_put(" ?vlnames", prev, head(dyn2)), tail(dyn2))

# Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
# so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
def xa_vlu_apply_unk_tail(ps, npre, subst, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_vlu_apply_unk_tail(tail(ps), (npre - 1), subst, cons(
            (
                None
                if ((npre <= 0) and
                    al_truthy(xa_vlu_type_has_vn_p(p, subst)) and
                    (xa_gtyp_eff_cast_bad_p(p, subst) is None))
                else p
            ),
            acc
        ))

# Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
# when possible and widens unresolved lengths when the spread tail is unknown.
def xa_vlu_apply_vn(hn, ft0, args_orig, arg_vals, env, state, dyn):
    rem_orig = (tail(args_orig) if pairp(args_orig) else None)
    ap = xa_gtyp_apply_args(ft0, tail(arg_vals), rem_orig, env, state, dyn)
    if al_truthy(nth(3, ap)):
        return xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
    else:
        dyn1 = xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, nth(2, ap))
        npre = ((xa_list_len(tail(arg_vals)) - 1) if pairp(tail(arg_vals)) else 0)
        av = xa_vlu_apply_unk_tail(nth(0, ap), npre, head(dyn1), None)
        r = xa_gtyp_call_fn_type(hn, ft0, av, nth(1, ap), env, state, dyn1)
        return cons(xa_vlu_widen_call_ret(head(r), [ft0]), tail(r))

# Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
# or by an imported function signature).
def xa_vlu_unshadowed_bi_p(raw_hn, env, state):
    return al_or(
        xa_bi_alias_p(raw_hn),
        lambda: (
            al_bool((xa_avl_get(raw_hn, head(env)) is None)) and
            (
                al_bool((xa_sb_has_p(raw_hn, state[1]) is None)) and
                (
                    al_bool((xa_gtyp_raw_signature(raw_hn, state) is None)) and
                    al_bool((xa_sb_has_p(raw_hn, state[2]) is None))
                )
            )
        )
    )

# Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`).
def xa_vlu_len_bi_kind(bn):
    if al_equal(bn, "len"):
        return sym("any")
    elif al_equal(bn, "vec-len"):
        return "vec"
    elif al_equal(bn, "f64-vec-len"):
        return "f64-vec"
    elif al_equal(bn, "i64-vec-len"):
        return "i64-vec"
    elif al_equal(bn, "f32-vec-len"):
        return "f32-vec"
    elif al_equal(bn, "i32-vec-len"):
        return "i32-vec"
    elif al_equal(bn, "u8-vec-len"):
        return "u8-vec"
    else:
        return None

# Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family.
def xa_vlu_var_vec_len(vsym, lk, env, subst):
    if ((symbolp(vsym) is None) or (vsym is None)):
        return None
    else:
        bh = xa_avl_get(str(vsym), head(env))
        if (bh is None):
            return None
        else:
            tv = xa_gtyp_deref(tail(bh), subst)
            if (al_truthy(xa_gtyp_vn_p(tv)) and (al_eq(lk, sym("any")) or al_equal(lk, nth(1, tv)))):
                return xa_vlu_subst_work(nth(3, tv), subst)
            elif (pairp(tv) and
                al_equal(head(tv), "g") and
                al_equal(nth(1, tv), "vec") and
                (al_eq(lk, sym("any")) or al_equal(lk, "vec")) and
                (not (xa_gtyp_vec_lit_len(tv) is None))):
                return [xa_gtyp_vec_lit_len(tv), None]
            elif (pairp(tv) and
                al_equal(head(tv), "g") and
                al_equal(nth(1, tv), "tuple") and
                (al_eq(lk, sym("any")) or al_equal(lk, "vec"))):
                return [xa_list_len(nth(2, tv)), None]
            else:
                return None

# Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable.
def xa_vlu_len_expr(expr, env, state, subst):
    return xa_vlin_work_slot(xa_vlu_le_eval(expr, env, state, subst, 1, 0, None))

# Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32).
def xa_vlu_le_eval(expr, env, state, subst, depth, nodes, kstk):
    if ((depth > 8) or (nodes >= 32)):
        return None
    else:
        n1 = (nodes + 1)
        if al_truthy(xa_vecn_int_lit_p(expr)):
            if al_truthy(xa_vlin_in_bound_p(expr, 1048576)):
                return xa_vlu_le_cont([expr, None], env, state, subst, depth, n1, kstk)
            else:
                return None
        elif (symbolp(expr) and (not (expr is None))):
            nm = str(expr)
            mset = state[4]
            lh = (None if al_truthy(xa_sb_has_p(nm, mset)) else xa_avl_get((" ?le:" + nm), tail(env)))
            if ((not (lh is None)) and (not (tail(lh) is None))):
                return xa_vlu_le_cont(xa_vlu_subst_work(tail(lh), subst), env, state, subst, depth, n1, kstk)
            else:
                return None
        elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xa_proper_list_p(expr))):
            raw_hn = string_downcase(str(head(expr)))
            args = tail(expr)
            argc = xa_list_len(args)
            if (xa_vlu_unshadowed_bi_p(raw_hn, env, state) is None):
                return None
            else:
                bn = xa_bi_name(raw_hn)
                lk = (xa_vlu_len_bi_kind(bn) if al_equal(argc, 1) else None)
                if (not (lk is None)):
                    w = xa_vlu_var_vec_len(head(args), lk, env, subst)
                    if (w is None):
                        return None
                    else:
                        return xa_vlu_le_cont(w, env, state, subst, depth, n1, kstk)
                elif (al_equal(bn, "+") and (argc >= 2) and (argc <= 8)):
                    return xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons([sym("add"), [0, None], tail(args), depth], kstk))
                elif (al_equal(bn, "-") and al_equal(argc, 2)):
                    return xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons([sym("sub1"), nth(1, args), depth], kstk))
                elif (al_equal(bn, "*") and al_equal(argc, 2)):
                    if (al_truthy(xa_vecn_int_lit_p(head(args))) and (head(args) >= 0) and (head(args) <= 1048576)):
                        return xa_vlu_le_eval(nth(1, args), env, state, subst, (depth + 1), n1, cons([sym("mul"), head(args), depth], kstk))
                    elif (al_truthy(xa_vecn_int_lit_p(nth(1, args))) and
                        (nth(1, args) >= 0) and
                        (nth(1, args) <= 1048576)):
                        return xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons([sym("mul"), nth(1, args), depth], kstk))
                    else:
                        return None
                else:
                    return None
        else:
            return None

# Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms.
def xa_vlu_le_cont(w, env, state, subst, depth, nodes, kstk):
    if (w is None):
        return None
    elif (kstk is None):
        return w
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_eq(kind, sym("add")):
            acc1 = xa_vlin_work_add(nth(1, fr), w)
            todo = nth(2, fr)
            if (acc1 is None):
                return None
            elif (todo is None):
                return xa_vlu_le_cont(acc1, env, state, subst, nth(3, fr), nodes, rem)
            else:
                return xa_vlu_le_eval(head(todo), env, state, subst, (nth(3, fr) + 1), nodes, cons([sym("add"), acc1, tail(todo), nth(3, fr)], rem))
        elif al_eq(kind, sym("sub1")):
            return xa_vlu_le_eval(nth(1, fr), env, state, subst, (nth(2, fr) + 1), nodes, cons([sym("sub2"), w, nth(2, fr)], rem))
        elif al_eq(kind, sym("sub2")):
            return xa_vlu_le_cont(xa_vlin_work_add(nth(1, fr), xa_vlin_work_scale(w, -1)), env, state, subst, nth(2, fr), nodes, rem)
        else:
            return xa_vlu_le_cont(xa_vlin_work_scale(w, nth(1, fr)), env, state, subst, nth(2, fr), nodes, rem)

# Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`.
def xa_vlu_env_bind_len(vn, rhs, evalenv, mset, state, subst, env):
    if (not (xa_sb_has_p(vn, mset) is None)):
        return env
    else:
        l = xa_vlu_len_expr(rhs, evalenv, state, subst)
        if (l is None):
            return env
        else:
            return cons(head(env), map_put(tail(env), (" ?le:" + vn), l))

# Recognizes the six Wave-T21 length-aware vector builtins at their exact arities.
def xa_vlu_bi_p(hn, argc):
    if (al_equal(argc, 2) and
        al_truthy(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))):
        return True
    elif (al_equal(argc, 3) and al_equal(hn, "vec-sub")):
        return True
    elif (al_equal(argc, 1) and al_equal(hn, "vec-tail")):
        return True
    else:
        return None

# Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`.
def xa_vlu_or_vec_info(ms, subst, fam, elem):
    if (ms is None):
        if (fam is None):
            return sym("bad")
        else:
            return [fam, elem, None, None]
    else:
        mi = xa_vlu_vec_info(xa_gtyp_deref(head(ms), subst), subst)
        if (not pairp(mi)):
            return sym("bad")
        elif (fam is None):
            return xa_vlu_or_vec_info(tail(ms), subst, nth(0, mi), nth(1, mi))
        elif (not al_equal(fam, nth(0, mi))):
            return sym("bad")
        else:
            e1 = (elem if al_equal(elem, nth(1, mi)) else (xa_gtyp_mk_or(xa_gtyp_resolve_list([elem, nth(1, mi)], subst, None)) if ((not (elem is None)) and
                (not (nth(1, mi) is None)) and
                (al_truthy(xa_gtyp_subst_strict_p(subst)) or
                    al_truthy(xa_gtyp_any_typed_pid_p([elem, nth(1, mi)], subst)) or
                    al_truthy(xa_gtyp_type_has_eff_p([elem, nth(1, mi)])) or
                    al_truthy(xa_gtyp_any_neg_p([elem, nth(1, mi)], subst)))) else None))
            return xa_vlu_or_vec_info(tail(ms), subst, fam, e1)

# Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
# `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
def xa_vlu_vec_info(t0, subst):
    if (t0 is None):
        return sym("unk")
    elif al_equal(t0, "__err__"):
        return sym("err")
    elif (pairp(t0) and al_equal(head(t0), "uv")):
        return sym("unk")
    elif al_truthy(xa_gtyp_vn_p(t0)):
        vl = xa_vlu_deref_len(nth(3, t0), subst)
        return [
            nth(1, t0),
            nth(2, t0),
            vl,
            (al_equal(nth(1, t0), "vec") and (al_bool((nth(2, t0) is None)) and al_equal(vl, 0)))
        ]
    elif al_equal(t0, "vec"):
        return ["vec", None, None, None]
    elif al_truthy(xa_vecn_packed_kind_p(t0)):
        return [t0, xa_vecn_packed_elem(t0), None, None]
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(nth(1, t0), "vec") and
        al_equal(xa_list_len(nth(2, t0)), 1)):
        ll = xa_gtyp_vec_lit_len(t0)
        return ["vec", head(nth(2, t0)), ll, al_eq(xa_nth_safe(3, t0), sym("empty"))]
    elif (pairp(t0) and al_equal(head(t0), "h") and al_equal(nth(1, t0), "vec")):
        ls = xa_nth_safe(2, t0)
        return [
            "vec",
            (xa_vlu_tuple_elem(ls, subst) if pairp(ls) else None),
            (xa_list_len(ls) if pairp(ls) else None),
            None
        ]
    elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")):
        es = nth(2, t0)
        return ["vec", xa_vlu_tuple_elem(es, subst), xa_list_len(es), al_bool((es is None))]
    elif (pairp(t0) and al_equal(head(t0), "tp") and al_equal(xa_gtyp_tp_ref_kind(t0), "vec")):
        return ["vec", None, None, None]
    elif al_truthy(xa_gtyp_or_p(t0)):
        return xa_vlu_or_vec_info(nth(1, t0), subst, None, None)
    else:
        return sym("bad")

# Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
# under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
def xa_vlu_tuple_elem(es, subst):
    if (es is None):
        return None
    else:
        same = xa_vlu_tuple_elem_loop(tail(es), xa_gtyp_deref(head(es), subst), subst)
        if (not (same is None)):
            return same
        elif (al_truthy(xa_gtyp_subst_strict_p(subst)) or
            al_truthy(xa_gtyp_any_typed_pid_p(es, subst)) or
            al_truthy(xa_gtyp_type_has_eff_p(es)) or
            al_truthy(xa_gtyp_any_neg_p(es, subst))):
            return xa_gtyp_mk_or(xa_gtyp_resolve_list(es, subst, None))
        else:
            return None

# Worker of `xa-vlu-tuple-elem`.
def xa_vlu_tuple_elem_loop(es, e0, subst):
    if (es is None):
        return e0
    elif al_equal(xa_gtyp_deref(head(es), subst), e0):
        return xa_vlu_tuple_elem_loop(tail(es), e0, subst)
    else:
        return None

# Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed.
def xa_vlu_mk_vec_res(fam, elem, len_2, facts):
    if ((not (len_2 is None)) and al_truthy(xa_vlin_nonneg_p(len_2, facts))):
        return xa_gtyp_mk_vn_k(fam, elem, len_2, sym("inf"))
    elif (not al_equal(fam, "vec")):
        return fam
    elif (elem is None):
        return "vec"
    else:
        return ["g", "vec", [elem]]

# Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`.
def xa_vlu_elem_unify_nom(e1, e2, empty1, empty2, state, dyn):
    d1 = xa_gtyp_deref(e1, head(dyn))
    d2 = xa_gtyp_deref(e2, head(dyn))
    if (al_truthy(empty1) and (d1 is None)):
        return cons(d2, dyn)
    elif (al_truthy(empty2) and (d2 is None)):
        return cons(d1, dyn)
    elif ((d1 is None) and (d2 is None)):
        return cons(None, dyn)
    elif (d1 is None):
        if al_truthy(xa_gtyp_eff_claim_neg_p(d2, head(dyn))):
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-append cannot erase effect obligation")))
        else:
            return cons(None, dyn)
    elif (d2 is None):
        if al_truthy(xa_gtyp_eff_claim_neg_p(d1, head(dyn))):
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-append cannot erase effect obligation")))
        else:
            return cons(None, dyn)
    else:
        u1 = xa_gtyp_unify_one(d1, d2, dyn)
        if (head(u1) is None):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-append element type mismatch: " + (xa_gtyp_fmt_eval(d1, head(dyn), None) + (" vs " + xa_gtyp_fmt_eval(d2, head(dyn), None)))))))
        else:
            dyn1 = tail(u1)
            u2 = xa_gtyp_unify_one(d2, d1, dyn1)
            if (al_truthy(head(u2)) and al_truthy(xa_gtyp_inv_eq_loop([cons(d1, d2)], head(tail(u2))))):
                dyn2 = tail(u2)
                return cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(d1, d2, head(dyn2)), head(dyn2), None), dyn2)
            else:
                raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-append element type mismatch: " + (xa_gtyp_fmt_eval(d1, head(dyn), None) + (" vs " + xa_gtyp_fmt_eval(d2, head(dyn), None)))))))

# Types `(vec-append a b)` across all six vector families with nominal invariant element unification.
def xa_vlu_eval_append(arg_vals, state, dyn):
    subst = head(dyn)
    d1 = xa_gtyp_deref(nth(0, arg_vals), subst)
    d2 = xa_gtyp_deref(nth(1, arg_vals), subst)
    i1 = xa_vlu_vec_info(d1, subst)
    i2 = xa_vlu_vec_info(d2, subst)
    if al_eq(i1, sym("bad")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-append expected vector, got " + xa_gtyp_fmt_eval(d1, subst, None)))))
    elif al_eq(i2, sym("bad")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-append expected vector, got " + xa_gtyp_fmt_eval(d2, subst, None)))))
    elif ((not pairp(i1)) and (not pairp(i2))):
        return cons(("__err__" if (al_eq(i1, sym("err")) or al_eq(i2, sym("err"))) else None), dyn)
    elif (not pairp(i1)):
        f2 = nth(0, i2)
        if (al_equal(f2, "vec") and al_truthy(xa_gtyp_eff_claim_neg_p(nth(1, i2), subst))):
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-append cannot erase effect obligation")))
        else:
            return cons(("vec" if al_equal(f2, "vec") else f2), dyn)
    elif (not pairp(i2)):
        f1 = nth(0, i1)
        if (al_equal(f1, "vec") and al_truthy(xa_gtyp_eff_claim_neg_p(nth(1, i1), subst))):
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-append cannot erase effect obligation")))
        else:
            return cons(("vec" if al_equal(f1, "vec") else f1), dyn)
    elif (not al_equal(nth(0, i1), nth(0, i2))):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-append expected " + (nth(0, i1) + (", got " + xa_gtyp_fmt_eval(d2, subst, None)))))))
    else:
        fam = nth(0, i1)
        er = (
            xa_vlu_elem_unify_nom(nth(1, i1), nth(1, i2), nth(3, i1), nth(3, i2), state, dyn)
            if al_equal(fam, "vec")
            else cons(nth(1, i1), dyn)
        )
        dyn1 = tail(er)
        l1 = nth(2, i1)
        l2 = nth(2, i2)
        lsum = (xa_vlin_add(l1, l2) if ((not (l1 is None)) and (not (l2 is None))) else None)
        return cons(xa_vlu_mk_vec_res(fam, head(er), lsum, xa_vlu_facts(head(dyn1))), dyn1)

# Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed.
def xa_vlu_eval_push(args_orig, arg_vals, state, dyn):
    subst = head(dyn)
    d0 = xa_gtyp_deref(nth(0, arg_vals), subst)
    tx = nth(1, arg_vals)
    info = xa_vlu_vec_info(d0, subst)
    if al_eq(info, sym("bad")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-push expected vector, got " + xa_gtyp_fmt_eval(d0, subst, None)))))
    elif (not pairp(info)):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        return cons(("__err__" if al_eq(info, sym("err")) else None), dyn)
    else:
        fam = nth(0, info)
        elem = nth(1, info)
        len0 = nth(2, info)
        empty0 = nth(3, info)
        _sl = xa_gtyp_chk_strict_lam_args(
            args_orig,
            ([None, elem] if (al_equal(fam, "vec") and (not (elem is None))) else None),
            state,
            dyn
        )
        er = xa_vlu_push_chk_elem(fam, elem, empty0, tx, state, dyn)
        dyn1 = tail(er)
        l1 = (None if (len0 is None) else xa_vlin_add(len0, 1))
        return cons(xa_vlu_mk_vec_res(fam, head(er), l1, xa_vlu_facts(head(dyn1))), dyn1)

# Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`.
def xa_vlu_push_chk_elem(fam, elem, empty0, tx, state, dyn):
    dt = xa_gtyp_deref(tx, head(dyn))
    if (al_equal(fam, "f64-vec") or al_equal(fam, "f32-vec")):
        ur = xa_gtyp_compat_one(tx, "num", dyn)
        if al_truthy(head(ur)):
            return cons("f64", tail(ur))
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-push expected num, got " + xa_gtyp_fmt_eval(tx, head(dyn), None)))))
    elif (not al_equal(fam, "vec")):
        ur = xa_gtyp_compat_one(tx, "i64", dyn)
        if al_truthy(head(ur)):
            return cons("i64", tail(ur))
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-push expected i64, got " + xa_gtyp_fmt_eval(tx, head(dyn), None)))))
    elif (al_truthy(empty0) and (xa_gtyp_deref(elem, head(dyn)) is None)):
        return cons((None if al_equal(dt, "__err__") else dt), dyn)
    elif (xa_gtyp_deref(elem, head(dyn)) is None):
        if al_truthy(xa_gtyp_eff_claim_neg_p(tx, head(dyn))):
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-push cannot erase effect obligation")))
        else:
            return cons(None, dyn)
    else:
        exp = xa_gtyp_bot_exp(tx, elem, head(dyn))
        ur = xa_gtyp_compat_one(tx, exp, dyn)
        if al_truthy(head(ur)):
            dyn1 = tail(ur)
            return cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(tx, elem, head(dyn1)), head(dyn1), None), dyn1)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-push expected " + (xa_gtyp_fmt_eval(elem, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(tx, head(dyn), None)))))))

# Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`.
def xa_vlu_chk_idx_arg(hn, ta, state, dyn):
    ur = xa_gtyp_compat_one(ta, "i64", dyn)
    if al_truthy(head(ur)):
        return tail(ur)
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected i64, got " + xa_gtyp_fmt_eval(ta, head(dyn), None)))))))

# Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
# when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
def xa_vlu_eval_slice(hn, argc, args_orig, arg_vals, env, state, dyn):
    subst = head(dyn)
    d0 = xa_gtyp_deref(nth(0, arg_vals), subst)
    info = xa_vlu_vec_info(d0, subst)
    if al_eq(info, sym("bad")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected vector, got " + xa_gtyp_fmt_eval(d0, subst, None)))))))
    else:
        dyn1 = (xa_vlu_chk_idx_arg(hn, nth(2, arg_vals), state, xa_vlu_chk_idx_arg(hn, nth(1, arg_vals), state, dyn)) if al_equal(hn, "vec-sub") else (xa_vlu_chk_idx_arg(hn, nth(1, arg_vals), state, dyn) if (al_equal(hn, "vec-take") or al_equal(hn, "vec-drop")) else dyn))
        if (not pairp(info)):
            return cons(("__err__" if al_eq(info, sym("err")) else None), dyn1)
        else:
            fam = nth(0, info)
            elem = nth(1, info)
            vlen = nth(2, info)
            s1 = head(dyn1)
            facts = xa_vlu_facts(s1)
            lo = (xa_vlu_len_expr(nth(1, args_orig), env, state, s1) if al_equal(hn, "vec-sub") else (0 if al_equal(hn, "vec-take") else (xa_vlu_len_expr(nth(1, args_orig), env, state, s1) if al_equal(hn, "vec-drop") else 1)))
            hi = (xa_vlu_len_expr(nth(2, args_orig), env, state, s1) if al_equal(hn, "vec-sub") else (xa_vlu_len_expr(nth(1, args_orig), env, state, s1) if al_equal(hn, "vec-take") else vlen))
            dres = (
                xa_vlin_sub(hi, lo)
                if ((not (vlen is None)) and (not (lo is None)) and (not (hi is None)))
                else None
            )
            dtop = (None if (dres is None) else xa_vlin_sub(vlen, hi))
            ok = (
                (
                    (
                        (xa_vlin_nonneg_p(dtop, facts) if al_truthy(xa_vlin_nonneg_p(dres, facts)) else None)
                        if al_truthy(xa_vlin_nonneg_p(lo, facts))
                        else None
                    )
                    if (not (dtop is None))
                    else None
                )
                if (not (dres is None))
                else None
            )
            return cons(xa_vlu_mk_vec_res(fam, elem, (dres if al_truthy(ok) else None), facts), dyn1)

# Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
# operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
# negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
# `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
# bare `vec`.
def xa_vlu_eval_bi(hn, argc, args_orig, arg_vals, env, state, dyn):
    tps = xa_vlu_tp_operands(hn, argc, arg_vals, head(dyn))
    _ng = xa_vlu_tp_neg_chk(hn, tps, state, dyn)
    res = (xa_vlu_eval_append(arg_vals, state, dyn) if (al_equal(hn, "vec-append") and al_equal(argc, 2)) else (xa_vlu_eval_push(args_orig, arg_vals, state, dyn) if (al_equal(hn, "vec-push") and al_equal(argc, 2)) else xa_vlu_eval_slice(hn, argc, args_orig, arg_vals, env, state, dyn)))
    if (pairp(tps) and al_truthy(state[10]) and (not al_equal(head(res), "__err__"))):
        return cons(xa_gtyp_tp_derived(head(tps), "#vx", "vec"), tail(res))
    else:
        return res

# The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
# vector of `vec-append`.
def xa_vlu_tp_operands(hn, argc, arg_vals, subst):
    d0 = xa_gtyp_deref(nth(0, arg_vals), subst)
    d1 = (
        xa_gtyp_deref(nth(1, arg_vals), subst)
        if (al_equal(hn, "vec-append") and al_equal(argc, 2))
        else None
    )
    r1 = ([d1] if al_truthy(xa_gtyp_vec_tp_p(d1)) else None)
    if al_truthy(xa_gtyp_vec_tp_p(d0)):
        return cons(d0, r1)
    else:
        return r1

# Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
# effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
def xa_vlu_tp_neg_chk(hn, tps, state, dyn):
    if (tps is None):
        return True
    else:
        _r = xa_gtyp_vecref_neg_chk(hn, head(tps), None, state, cons(None, dyn))
        return xa_vlu_tp_neg_chk(hn, tail(tps), state, dyn)

# Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`.
def xa_vlu_mono_vec_kind(t0):
    if (al_equal(t0, 0) or al_equal(t0, "__err__")):
        return sym("unk")
    elif al_truthy(xa_typ_is_vecn_p(t0)):
        return xa_typ_vecn_kind(t0)
    elif al_truthy(xa_typ_is_tup_p(t0)):
        return "vec"
    elif (stringp(t0) and (al_equal(t0, "vec") or al_truthy(xa_vecn_packed_kind_p(t0)))):
        return t0
    elif al_truthy(xa_typ_is_opt_p(t0)):
        return xa_vlu_mono_vec_kind(xa_typ_opt_inner(t0))
    elif (pairp(t0) and al_eq(head(t0), sym("opt"))):
        return sym("unk")
    elif al_truthy(xa_norm_or_desc_p(t0)):
        return sym("unk")
    else:
        return sym("bad")

# Validates arguments of the six vector builtins in the default mono checker.
def xa_vlu_mono_chk_bi(hn, argc, args, env, state):
    t0 = xa_typ_infer_val(nth(0, args), env, state)
    k0 = xa_vlu_mono_vec_kind(t0)
    if al_eq(k0, sym("bad")):
        raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected vector, got " + xa_typ_name(t0)))))))
    elif (al_equal(hn, "vec-append") and al_equal(argc, 2)):
        t1 = xa_typ_infer_val(nth(1, args), env, state)
        k1 = xa_vlu_mono_vec_kind(t1)
        if al_eq(k1, sym("bad")):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-append expected vector, got " + xa_typ_name(t1)))))
        elif (stringp(k0) and stringp(k1) and (not al_equal(k0, k1))):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-append expected " + (k0 + (", got " + xa_typ_name(t1)))))))
        else:
            return True
    elif (al_equal(hn, "vec-push") and al_equal(argc, 2)):
        t1 = xa_typ_infer_val(nth(1, args), env, state)
        if (stringp(k0) and
            (al_equal(k0, "f64-vec") or al_equal(k0, "f32-vec")) and
            (not al_truthy(xa_typ_compat_p(t1, "num")))):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-push expected num, got " + xa_typ_name(t1)))))
        elif (stringp(k0) and
            (not al_equal(k0, "vec")) and
            (not (al_equal(k0, "f64-vec") or al_equal(k0, "f32-vec"))) and
            (not al_truthy(xa_typ_compat_p(t1, 1)))):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-push expected i64, got " + xa_typ_name(t1)))))
        else:
            return True
    elif (al_equal(hn, "vec-sub") and al_equal(argc, 3)):
        t1 = xa_typ_infer_val(nth(1, args), env, state)
        t2 = xa_typ_infer_val(nth(2, args), env, state)
        if (not al_truthy(xa_typ_compat_p(t1, 1))):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-sub expected i64, got " + xa_typ_name(t1)))))
        elif (not al_truthy(xa_typ_compat_p(t2, 1))):
            raise RuntimeError(("Type error in " + (head(state) + (": argument to vec-sub expected i64, got " + xa_typ_name(t2)))))
        else:
            return True
    elif ((al_equal(hn, "vec-take") or al_equal(hn, "vec-drop")) and al_equal(argc, 2)):
        t1 = xa_typ_infer_val(nth(1, args), env, state)
        if al_truthy(xa_typ_compat_p(t1, 1)):
            return True
        else:
            raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected i64, got " + xa_typ_name(t1)))))))
    else:
        return True

