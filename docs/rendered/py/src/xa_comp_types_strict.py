# [Alien pure view (python) | 126 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
# `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
# heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
def xa_gtyp_absorb_opaque_deep(t2, dyn):
    return xa_gtyp_absorb_opaque_loop([t2], head(dyn), tail(dyn), 0)

# Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
def xa_gtyp_absorb_opaque_loop(stk, subst, gid, n):
    if (stk is None):
        return cons(subst, gid)
    else:
        _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()))
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (pairp(t0) is None):
            return xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + 1))
        elif al_equal(head(t0), "uv"):
            return xa_gtyp_absorb_opaque_loop(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t0)), ["tp", cons(None, ("#ap:" + str(gid)))], subst), (gid + 1), (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_absorb_opaque_loop(xa_rev_prepend(nth(2, t0), (xa_rev_prepend(lits, rem) if pairp(lits) else rem)), subst, gid, (n + 1))
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_absorb_opaque_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, gid, (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_absorb_opaque_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst, gid, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_absorb_opaque_loop(xa_rev_prepend(nth(1, t0), rem), subst, gid, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_absorb_opaque_loop(cons(nth(1, t0), rem), subst, gid, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_absorb_opaque_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, gid, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_absorb_opaque_loop(cons(nth(2, t0), rem), subst, gid, (n + 1))
        else:
            return xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + 1))

# Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
# rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
def xa_gtyp_tp_fmt_name(nm):
    if stringp(nm):
        return nm
    elif pairp(nm):
        return ("<" + (((head(nm) + tail(nm)) if stringp(head(nm)) else tail(nm)) + ">"))
    else:
        return "?"

# Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
# so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
def xa_gtyp_tp_root_name(nm):
    if pairp(nm):
        if stringp(head(nm)):
            return head(nm)
        else:
            return ""
    elif stringp(nm):
        return nm
    else:
        return ""

# True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`.
def xa_gtyp_nom_pid_p(t0, subst):
    tbl = (None if (subst is None) else subst.get(" ?pidnoms"))
    return (
        (
            lambda nm:
                (al_bool((not (nm is None))) and al_bool((not (tbl.get(nm) is None))))
        )(xa_gtyp_claim_nom_name(t0))
        if (not (tbl is None))
        else None
    )

# `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty.
def xa_gtyp_with_pid_noms(keys, st0):
    tbl = xa_gtyp_pid_noms(keys, st0)
    if (tbl is None):
        return st0
    else:
        return map_put(st0, " ?pidnoms", tbl)

# Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`.
def xa_gtyp_pid_noms(keys, st0):
    decls = xa_gtyp_claim_decls(keys, st0, None)
    if (decls is None):
        return None
    else:
        return xa_gtyp_pid_fix(decls, None)

# Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
def xa_gtyp_pid_fix(decls, tbl):
    r = xa_gtyp_pid_pass(decls, tbl, None, None)
    if al_truthy(nth(0, r)):
        return xa_gtyp_pid_fix(nth(2, r), nth(1, r))
    else:
        return tbl

# One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`.
def xa_gtyp_pid_pass(decls, tbl, moved, pend):
    if (decls is None):
        return [moved, tbl, pend]
    else:
        d = head(decls)
        s0 = xa_avl_put(" ?pidnoms", tbl, None)
        if al_truthy(xa_gtyp_any_typed_pid_p(tail(d), s0)):
            return xa_gtyp_pid_pass(tail(decls), xa_avl_put(head(d), True, tbl), True, pend)
        else:
            return xa_gtyp_pid_pass(tail(decls), tbl, moved, cons(d, pend))

# True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type.
def xa_gtyp_nom_fn_p(t0, subst):
    tbl = (None if (subst is None) else subst.get(" ?fnnoms"))
    return (
        (
            lambda nm:
                (al_bool((not (nm is None))) and al_bool((not (tbl.get(nm) is None))))
        )(xa_gtyp_claim_nom_name(t0))
        if (not (tbl is None))
        else None
    )

# `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty.
def xa_gtyp_with_fn_noms(keys, st0):
    tbl = xa_gtyp_fn_noms(keys, st0)
    if (tbl is None):
        return st0
    else:
        return map_put(st0, " ?fnnoms", tbl)

# Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type.
def xa_gtyp_fn_noms(keys, st0):
    decls = xa_gtyp_claim_decls(keys, st0, None)
    if (decls is None):
        return None
    else:
        return xa_gtyp_fn_fix(decls, None)

# Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
def xa_gtyp_fn_fix(decls, tbl):
    r = xa_gtyp_fn_pass(decls, tbl, None, None)
    if al_truthy(nth(0, r)):
        return xa_gtyp_fn_fix(nth(2, r), nth(1, r))
    else:
        return tbl

# One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`.
def xa_gtyp_fn_pass(decls, tbl, moved, pend):
    if (decls is None):
        return [moved, tbl, pend]
    else:
        d = head(decls)
        s0 = xa_avl_put(" ?fnnoms", tbl, None)
        if al_truthy(xa_gtyp_any_fn_p(tail(d), s0)):
            return xa_gtyp_fn_pass(tail(decls), xa_avl_put(head(d), True, tbl), True, pend)
        else:
            return xa_gtyp_fn_pass(tail(decls), tbl, moved, cons(d, pend))

# True when any type term in `ts` contains a function type (directly or inside a nominal's fields).
def xa_gtyp_any_fn_p(ts, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_type_has_fn_p(head(ts), subst)):
        return True
    else:
        return xa_gtyp_any_fn_p(tail(ts), subst)

# Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one.
def xa_gtyp_type_has_fn_loop(stk, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (d is None):
            return xa_gtyp_type_has_fn_loop(rem, subst)
        elif stringp(d):
            if al_truthy(xa_gtyp_nom_fn_p(d, subst)):
                return True
            else:
                return xa_gtyp_type_has_fn_loop(rem, subst)
        elif (not pairp(d)):
            return xa_gtyp_type_has_fn_loop(rem, subst)
        elif al_equal(head(d), "fn"):
            return True
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            if al_truthy(xa_gtyp_nom_fn_p(d, subst)):
                return True
            else:
                s1 = xa_rev_prepend(nth(2, d), rem)
                lits = xa_nth_safe(3, d)
                s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
                return xa_gtyp_type_has_fn_loop(s2, subst)
        elif al_equal(head(d), "h"):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_type_has_fn_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst)
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_type_has_fn_loop(cons(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_type_has_fn_loop(xa_rev_prepend(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_vn_p(d)):
            return xa_gtyp_type_has_fn_loop(cons(nth(2, d), rem), subst)
        elif (al_equal(head(d), "u") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_fn_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_type_has_fn_loop(xa_rev_prepend(nth(1, d), rem), subst)
        else:
            return xa_gtyp_type_has_fn_loop(rem, subst)

# True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields.
def xa_gtyp_type_has_fn_p(t0, subst):
    d = xa_gtyp_deref(t0, subst)
    if (d is None):
        return None
    elif stringp(d):
        return xa_gtyp_nom_fn_p(d, subst)
    elif (not pairp(d)):
        return None
    else:
        return xa_gtyp_type_has_fn_loop([d], subst)

# True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype.
def xa_gtyp_nom_nt_p(t0, st0):
    tbl = (None if (st0 is None) else xa_sb_get_val(" ?ntnoms", st0))
    return (
        (
            lambda nm:
                (al_bool((not (nm is None))) and al_bool((not (tbl.get(nm) is None))))
        )(xa_gtyp_claim_nom_name(t0))
        if (not (tbl is None))
        else None
    )

# `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty.
def xa_gtyp_with_nt_noms(keys, st0):
    if (xa_nte_needed_p(st0) is None):
        return st0
    else:
        tbl = xa_gtyp_nt_noms(keys, st0)
        if (tbl is None):
            return st0
        else:
            return map_put(st0, " ?ntnoms", tbl)

# Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype.
def xa_gtyp_nt_noms(keys, st0):
    decls = xa_gtyp_claim_decls(keys, st0, None)
    if (decls is None):
        return None
    else:
        return xa_gtyp_nt_fix(decls, None, st0)

# Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
def xa_gtyp_nt_fix(decls, tbl, st0):
    r = xa_gtyp_nt_pass(decls, tbl, st0, None, None)
    if al_truthy(nth(0, r)):
        return xa_gtyp_nt_fix(nth(2, r), nth(1, r), st0)
    else:
        return tbl

# One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`.
def xa_gtyp_nt_pass(decls, tbl, st0, moved, pend):
    if (decls is None):
        return [moved, tbl, pend]
    else:
        d = head(decls)
        st1 = (st0 if (tbl is None) else map_put(st0, " ?ntnoms", tbl))
        if al_truthy(xa_gtyp_any_nt_p(tail(d), st1)):
            return xa_gtyp_nt_pass(tail(decls), xa_avl_put(head(d), True, tbl), st0, True, pend)
        else:
            return xa_gtyp_nt_pass(tail(decls), tbl, st0, moved, cons(d, pend))

# True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields).
def xa_gtyp_any_nt_p(ts, st0):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_type_has_nt_p(head(ts), st0, None)):
        return True
    else:
        return xa_gtyp_any_nt_p(tail(ts), st0)

# Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
# generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
def xa_gtyp_type_has_nt_loop(stk, st0, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (d is None):
            return xa_gtyp_type_has_nt_loop(rem, st0, subst)
        elif stringp(d):
            if (al_truthy(xa_nt_code_p(d)) or al_truthy(xa_gtyp_nom_nt_p(d, st0))):
                return True
            else:
                return xa_gtyp_type_has_nt_loop(rem, st0, subst)
        elif (not pairp(d)):
            return xa_gtyp_type_has_nt_loop(rem, st0, subst)
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            if ((stringp(nth(1, d)) and (not (xa_nt_rep(nth(1, d), st0) is None))) or
                al_truthy(xa_gtyp_nom_nt_p(d, st0))):
                return True
            else:
                s1 = xa_rev_prepend(nth(2, d), rem)
                lits = xa_nth_safe(3, d)
                s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
                return xa_gtyp_type_has_nt_loop(s2, st0, subst)
        elif al_equal(head(d), "h"):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_type_has_nt_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), st0, subst)
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_type_has_nt_loop(cons(nth(1, d), rem), st0, subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_type_has_nt_loop(xa_rev_prepend(nth(1, d), rem), st0, subst)
        elif al_truthy(xa_gtyp_vn_p(d)):
            return xa_gtyp_type_has_nt_loop(cons(nth(2, d), rem), st0, subst)
        elif (al_equal(head(d), "u") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_nt_loop(cons(nth(1, d), cons(nth(2, d), rem)), st0, subst)
        elif (al_equal(head(d), "fn") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_nt_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), st0, subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_type_has_nt_loop(xa_rev_prepend(nth(1, d), rem), st0, subst)
        else:
            return xa_gtyp_type_has_nt_loop(rem, st0, subst)

# True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
# declared fields; O(1) nil when the module declares no newtypes).
def xa_gtyp_type_has_nt_p(t0, st0, subst):
    if (xa_nte_needed_p(st0) is None):
        return None
    else:
        d = xa_gtyp_deref(t0, subst)
        if (d is None):
            return None
        elif stringp(d):
            return al_or(xa_nt_code_p(d), lambda: xa_gtyp_nom_nt_p(d, st0))
        elif (not pairp(d)):
            return None
        else:
            return xa_gtyp_type_has_nt_loop([d], st0, subst)

# True when any type term in `ts` contains a nominal newtype under substitution `subst`.
def xa_gtyp_any_nt_subst_p(ts, st0, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_type_has_nt_p(head(ts), st0, subst)):
        return True
    else:
        return xa_gtyp_any_nt_subst_p(tail(ts), st0, subst)

# True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
# closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
def xa_gtyp_strict_nt_split_p(d1, d2, subst):
    return (
        (
            lambda st0:
                (
                    al_or(xa_gtyp_type_has_nt_p(d1, st0, subst), lambda: xa_gtyp_type_has_nt_p(d2, st0, subst))
                    if (not (st0 is None))
                    else None
                )
        )(xa_sb_get_val(" ?st0", subst))
        if al_truthy(xa_gtyp_subst_strict_p(subst))
        else None
    )

# True under `--strict-types` when any slot type in `ts` carries a nominal newtype.
def xa_gtyp_strict_any_nt_p(ts, subst):
    return (
        (
            lambda st0:
                (xa_gtyp_any_nt_subst_p(ts, st0, subst) if (not (st0 is None)) else None)
        )(xa_sb_get_val(" ?st0", subst))
        if al_truthy(xa_gtyp_subst_strict_p(subst))
        else None
    )

# True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
# container/control-flow lookups must preserve instead of erasing to gradual `any`.
def xa_gtyp_strict_keep_val_p(r, subst):
    return (
        al_or(
            xa_gtyp_type_has_typed_pid_p(r, subst),
            lambda: al_or(xa_gtyp_strict_any_nt_p([r], subst), lambda: xa_gtyp_type_has_fn_p(r, subst))
        )
        if al_truthy(xa_gtyp_subst_strict_p(subst))
        else None
    )

# True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type.
def xa_gtyp_strict_any_keep_p(ts, subst):
    return (
        al_or(
            xa_gtyp_any_typed_pid_p(ts, subst),
            lambda: al_or(xa_gtyp_strict_any_nt_p(ts, subst), lambda: xa_gtyp_any_fn_p(ts, subst))
        )
        if al_truthy(xa_gtyp_subst_strict_p(subst))
        else None
    )

# Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair.
def xa_gtyp_pair_list_kvs(xs, subst, ks, vs):
    if (xs is None):
        return cons(reverse(ks), reverse(vs))
    else:
        d = xa_gtyp_deref(head(xs), subst)
        if (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "pair") and
            al_equal(xa_list_len(nth(2, d)), 2)):
            return xa_gtyp_pair_list_kvs(tail(xs), subst, cons(nth(0, nth(2, d)), ks), cons(nth(1, nth(2, d)), vs))
        else:
            return None

# Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
# the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
def xa_gtyp_map_from_pairs_hlist(lits, state, dyn):
    kvs = xa_gtyp_pair_list_kvs(lits, head(dyn), None, None)
    if (kvs is None):
        return None
    else:
        kr = xa_gtyp_close_or_join(head(kvs), state, dyn)
        vr = xa_gtyp_close_or_join(tail(kvs), state, tail(kr))
        return cons(["g", "map", [head(kr), head(vr)]], tail(vr))

# Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`.
def xa_gtyp_join_strs_strict(d1, d2, subst):
    jr = xa_gtyp_join_strs(d1, d2)
    if ((jr is None) and al_truthy(xa_gtyp_strict_nt_split_p(d1, d2, subst))):
        return xa_gtyp_mk_or_in([d1, d2], subst)
    else:
        return xa_gtyp_join_keep_neg(jr, d1, d2, subst)

# Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`.
def xa_gtyp_tp_ref_kind(tp):
    if (pairp(tp) and al_equal(head(tp), "tp") and stringp(xa_nth_safe(2, tp))):
        return nth(2, tp)
    else:
        return None

# Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
# string) from rigid parameter `tp` and suffix `sfx`.
def xa_gtyp_tp_derive_id(tp, sfx):
    nm = nth(1, tp)
    if pairp(nm):
        return cons(head(nm), (tail(nm) + sfx))
    else:
        return cons(nm, sfx)

# Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
# keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
def xa_gtyp_tp_elem(tp, sfx):
    return ["tp", xa_gtyp_tp_derive_id(tp, sfx)]

# Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`).
def xa_gtyp_tp_derived(tp, sfx, rk):
    return ["tp", xa_gtyp_tp_derive_id(tp, sfx), rk]

# True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
# carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
def xa_gtyp_tp_scalar_ref_p(rk):
    return (
        al_or(
            xa_str_in(
                rk,
                "nil",
                "i64",
                "int",
                "num",
                "f64",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ),
            lambda: xa_typ_is_struct_p(rk)
        )
        if stringp(rk)
        else None
    )

# True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
# whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
def xa_gtyp_tp_poly_ref_p(rk):
    return (xa_str_in(rk, "pair", "vec", "map", "pvec", "future", "fn") if stringp(rk) else None)

# True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
# parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
def xa_gtyp_tp_closed_join_p(d):
    return (
        (
            al_or(xa_gtyp_tp_poly_ref_p(xa_gtyp_tp_ref_kind(d)), lambda: pairp(nth(1, d)))
            if al_equal(head(d), "tp")
            else None
        )
        if pairp(d)
        else None
    )

# Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
# `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
# absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
def xa_gtyp_tp_poly_view(tp, dk0, strict_p):
    rk = xa_gtyp_tp_ref_kind(tp)
    if al_equal(rk, "pair"):
        if (pairp(dk0) and al_equal(head(dk0), "g") and al_equal(nth(1, dk0), "pair")):
            return [
                "g",
                "pair",
                (
                    [xa_gtyp_tp_elem(tp, "#0"), xa_gtyp_tp_elem(tp, "#1")]
                    if al_truthy(strict_p)
                    else [None, None]
                )
            ]
        else:
            return ["g", "list", [(xa_gtyp_tp_elem(tp, "#e") if al_truthy(strict_p) else None)]]
    elif al_equal(rk, "vec"):
        return ["g", "vec", [(xa_gtyp_tp_elem(tp, "#e") if al_truthy(strict_p) else None)]]
    elif al_equal(rk, "map"):
        return [
            "g",
            "map",
            (
                [xa_gtyp_tp_elem(tp, "#k"), xa_gtyp_tp_elem(tp, "#v")]
                if al_truthy(strict_p)
                else [None, None]
            )
        ]
    elif al_equal(rk, "pvec"):
        return ["g", "pvec", [(xa_gtyp_tp_elem(tp, "#e") if al_truthy(strict_p) else None)]]
    elif al_equal(rk, "future"):
        return ["g", "future", [(xa_gtyp_tp_elem(tp, "#v") if al_truthy(strict_p) else None)]]
    else:
        return None

# Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
# joins effects, and continues on returns.
def xa_gtyp_join_fn(d1, d2, subst, kstk, dyn, n1, strict_p):
    p1 = nth(1, d1)
    p2 = nth(1, d2)
    if (not al_equal(xa_list_len(p1), xa_list_len(p2))):
        raise RuntimeError(("Strict type error: branches join function types " + (xa_gtyp_fmt_eval(d1, subst, None) + (" and " + (xa_gtyp_fmt_eval(d2, subst, None) + " with different arities")))))
    else:
        je = xa_gtyp_join_eff(xa_gtyp_fn_eff(d1), xa_gtyp_fn_eff(d2))
        mp = xa_gtyp_meet_param_list(p1, p2, dyn, None)
        if (not (mp is None)):
            return xa_gtyp_join_eval(nth(2, d1), nth(2, d2), cons([2, head(mp), je], kstk), tail(mp), n1, strict_p)
        elif al_truthy(xa_gtyp_subst_strict_p(subst)):
            raise RuntimeError(("Strict type error: branches join function types " + (xa_gtyp_fmt_eval(d1, subst, None) + (" and " + (xa_gtyp_fmt_eval(d2, subst, None) + " whose parameter types admit no common argument")))))
        else:
            return xa_gtyp_join_cont(xa_gtyp_join_keep_neg("fn", d1, d2, subst), kstk, dyn, n1, strict_p)

# Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
# function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
# soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
def xa_gtyp_struct_tp_safe_loop(stk, st0, subst, seen, n):
    if (stk is None):
        return True
    elif (n > xa_gtyp_size_lim()):
        return None
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if ((t0 is None) or al_equal(t0, "__err__") or al_equal(t0, "__het__")):
            return None
        elif stringp(t0):
            if al_truthy(xa_str_in(
                t0,
                "i64",
                "int",
                "num",
                "f64",
                "bool",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "nil",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            )):
                return xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + 1))
            elif al_truthy(xa_typ_is_struct_p(t0)):
                nm = al_sub(t0, 7, al_len(t0))
                if al_truthy(xa_sb_has_p(nm, seen)):
                    return xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + 1))
                elif al_truthy(xa_gtyp_nom_claim_p(t0, subst)):
                    return None
                else:
                    tm = (None if (st0 is None) else xa_sb_get_val((" ?typmeta:" + nm), st0))
                    if ((tm is None) or (nth(0, tm) > 0)):
                        return None
                    else:
                        raws = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(nth(3, tm)) else nth(2, tm))
                        fts = xa_gtyp_raw_list(raws, None, st0, None)
                        return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(fts, rem), st0, subst, xa_sb_put(nm, True, seen), (n + 1))
            else:
                return None
        elif (not pairp(t0)):
            return None
        elif al_equal(head(t0), "?"):
            return xa_gtyp_struct_tp_safe_loop(cons(nth(1, t0), rem), st0, subst, seen, (n + 1))
        elif al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(nth(1, t0), rem), st0, subst, seen, (n + 1))
        elif al_truthy(xa_gtyp_vn_p(t0)):
            return xa_gtyp_struct_tp_safe_loop(cons(nth(2, t0), rem), st0, subst, seen, (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            nm = nth(1, t0)
            as_ = nth(2, t0)
            if al_truthy(xa_str_in(nm, "pid", "future")):
                return None
            elif al_truthy(xa_str_in(nm, "list", "vec", "pvec", "map", "pair", "tuple")):
                return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as_, rem), st0, subst, seen, (n + 1))
            elif al_truthy(xa_gtyp_nom_claim_p(t0, subst)):
                return None
            elif al_truthy(xa_sb_has_p(nm, seen)):
                return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as_, rem), st0, subst, seen, (n + 1))
            else:
                tm = (None if (st0 is None) else xa_sb_get_val((" ?typmeta:" + nm), st0))
                if ((tm is None) or
                    al_truthy(xa_gtyp_tparams_has_eff_p(nth(1, tm))) or
                    (xa_list_len(as_) < nth(0, tm))):
                    return None
                else:
                    tmap = xa_ta_bind_submap(nth(1, tm), as_, None)
                    raws = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(nth(3, tm)) else nth(2, tm))
                    fts = xa_gtyp_raw_list(raws, tmap, st0, None)
                    return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(fts, xa_rev_prepend(as_, rem)), st0, subst, xa_sb_put(nm, True, seen), (n + 1))
        else:
            return None

# Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
# `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
# futures, `any`, or bare containers anywhere in its transitive layout.
def xa_gtyp_struct_tp_narrow_ok_p(base, st0, subst):
    return xa_gtyp_struct_tp_safe_loop([("struct:" + base)], st0, subst, None, 0)

# Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
# returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
# (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
def xa_gtyp_tp_pred_kind(bn):
    if (al_equal(bn, "vecp") or al_equal(bn, "__xa_plain_vec_p")):
        return "vec"
    elif al_equal(bn, "pairp"):
        return "pair"
    elif al_equal(bn, "stringp"):
        return "str"
    elif al_equal(bn, "fixnump"):
        return "i64"
    elif al_equal(bn, "integerp"):
        return "int"
    elif al_equal(bn, "numberp"):
        return "int"
    elif al_equal(bn, "f64p"):
        return "f64"
    elif al_equal(bn, "symbolp"):
        return "sym"
    elif al_equal(bn, "slicep"):
        return "slice"
    elif al_equal(bn, "strbufp"):
        return "strbuf"
    elif al_equal(bn, "ext-bytes-p"):
        return "ext-bytes"
    elif al_equal(bn, "mut-bytes-p"):
        return "mut-bytes"
    elif al_equal(bn, "i64-vecp"):
        return "i64-vec"
    elif al_equal(bn, "f64-vecp"):
        return "f64-vec"
    elif al_equal(bn, "f32-vecp"):
        return "f32-vec"
    elif al_equal(bn, "i32-vecp"):
        return "i32-vec"
    elif al_equal(bn, "u8-vecp"):
        return "u8-vec"
    elif al_equal(bn, "pvecp"):
        return "pvec"
    elif al_equal(bn, "mapp"):
        return "map"
    elif al_equal(bn, "functionp"):
        return "fn"
    elif al_equal(bn, "futurep"):
        return "future"
    else:
        return None

# `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
# variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
# `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
# carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
# containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
# wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
# protocols meeting through `(self)` are rejected as they are in any other argument order.
def xa_gtyp_strict_pid_fix(hn, args, exps, state, dyn):
    if (al_truthy(state[10]) and al_truthy(xa_gtyp_any_typed_pid_p(args, head(dyn)))):
        rb = xa_gtyp_strict_pid_rebind_loop(reverse(xa_gtyp_push_pairs(args, exps, None)), dyn, 0, None)
        if (head(rb) is None):
            return dyn
        else:
            dyn1 = tail(rb)
            dyn1r = cons(xa_avl_put(" ?spid_rechk", True, head(dyn1)), tail(dyn1))
            r = xa_gtyp_arg_pairs_fit(args, exps, dyn1r, 0)
            if (head(r) < 0):
                return cons(xa_avl_put(" ?spid_rechk", None, head(tail(r))), tail(tail(r)))
            else:
                return xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn1r)
    else:
        return dyn

# True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`).
def xa_gtyp_any_typed_pid_p(ts, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_type_has_typed_pid_p(head(ts), subst)):
        return True
    else:
        return xa_gtyp_any_typed_pid_p(tail(ts), subst)

# Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
# none), or nil when `tp` is not a variable.
def xa_gtyp_deref_last_uv(tp, subst):
    if (pairp(tp) and al_equal(head(tp), "uv")):
        val = subst.get(xa_gtyp_uv_key(nth(1, tp)))
        if (pairp(val) and al_equal(head(val), "uv")):
            return xa_gtyp_deref_last_uv(val, subst)
        else:
            return tp
    else:
        return None

# Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`.
def xa_gtyp_push_or_compat_loop(da, ks, dyn, stk):
    if (ks is None):
        return stk
    else:
        k = head(ks)
        if al_truthy(head(xa_gtyp_compat_one(da, k, dyn))):
            return xa_gtyp_push_or_compat_loop(da, tail(ks), dyn, cons(cons(da, k), stk))
        else:
            return xa_gtyp_push_or_compat_loop(da, tail(ks), dyn, stk)

# Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`.
def xa_gtyp_push_or_pairs_loop(ds, ks, dyn, stk):
    if (ds is None):
        return stk
    else:
        d = head(ds)
        if al_truthy(xa_gtyp_type_has_typed_pid_p(d, head(dyn))):
            return xa_gtyp_push_or_pairs_loop(tail(ds), ks, dyn, xa_gtyp_push_or_compat_loop(d, ks, dyn, stk))
        else:
            return xa_gtyp_push_or_pairs_loop(tail(ds), ks, dyn, stk)

# Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
# `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
# variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
# `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
def xa_gtyp_strict_pid_rebind_loop(stk, dyn, n, chg):
    if ((stk is None) or (n > xa_gtyp_size_lim())):
        return cons(chg, dyn)
    else:
        pr = head(stk)
        rem = tail(stk)
        subst = head(dyn)
        ta = head(pr)
        tk = tail(pr)
        da = xa_gtyp_deref(ta, subst)
        if ((ta is None) or (tk is None) or (da is None)):
            return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)
        elif (pairp(tk) and al_equal(head(tk), "uv")):
            lv = xa_gtyp_deref_last_uv(tk, subst)
            b = xa_gtyp_deref(tk, subst)
            if ((b is None) or al_truthy(xa_gtyp_open_uv_p(b))):
                return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)
            elif (al_truthy(xa_gtyp_type_has_bare_pid_p(b, subst)) and
                al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst))):
                mr = xa_gtyp_strict_pid_merge2(da, b, b, dyn, True)
                if ((not (head(mr) is None)) and al_truthy(xa_gtyp_type_has_typed_pid_p(head(mr), head(tail(mr))))):
                    return xa_gtyp_strict_pid_rebind_loop(rem, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, lv)), head(mr), head(tail(mr))), tail(tail(mr))), (n + 1), True)
                else:
                    return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)
            else:
                return xa_gtyp_strict_pid_rebind_loop(cons(cons(da, b), rem), dyn, (n + 1), chg)
        elif (not pairp(tk)):
            return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)
        elif al_equal(head(tk), "?"):
            return xa_gtyp_strict_pid_rebind_loop(cons(cons((nth(1, da) if (pairp(da) and al_equal(head(da), "?")) else da), nth(1, tk)), rem), dyn, (n + 1), chg)
        elif al_truthy(xa_gtyp_or_p(tk)):
            nstk = (
                xa_gtyp_push_or_pairs_loop(nth(1, da), nth(1, tk), dyn, rem)
                if al_truthy(xa_gtyp_or_p(da))
                else xa_gtyp_push_or_compat_loop(da, nth(1, tk), dyn, rem)
            )
            return xa_gtyp_strict_pid_rebind_loop(nstk, dyn, (n + 1), chg)
        elif (not pairp(da)):
            return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)
        elif al_truthy(xa_gtyp_or_p(da)):
            return xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(1, da), tk, rem), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "fn") and
            al_equal(head(da), "fn") and
            al_equal(xa_list_len(nth(1, tk)), xa_list_len(nth(1, da)))):
            return xa_gtyp_strict_pid_rebind_loop(cons(cons(nth(2, da), nth(2, tk)), xa_gtyp_push_pairs(nth(1, da), nth(1, tk), rem)), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "values") and
            al_equal(head(da), "values") and
            al_equal(xa_list_len(nth(1, tk)), xa_list_len(nth(1, da)))):
            return xa_gtyp_strict_pid_rebind_loop(xa_gtyp_push_pairs(nth(1, da), nth(1, tk), rem), dyn, (n + 1), chg)
        elif ((al_equal(head(tk), "g") or al_equal(head(tk), "m")) and
            (al_equal(head(da), "g") or al_equal(head(da), "m")) and
            al_equal(nth(1, tk), nth(1, da)) and
            al_equal(xa_list_len(nth(2, tk)), xa_list_len(nth(2, da)))):
            return xa_gtyp_strict_pid_rebind_loop(xa_gtyp_push_pairs(nth(2, da), nth(2, tk), rem), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "g") and
            al_equal(nth(1, tk), "tuple") and
            al_equal(head(da), "h") and
            al_equal(nth(1, da), "vec")):
            lits = xa_nth_safe(2, da)
            es = nth(2, tk)
            return xa_gtyp_strict_pid_rebind_loop((
                xa_gtyp_push_pairs(lits, es, rem)
                if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es)))
                else rem
            ), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "g") and
            al_equal(nth(1, tk), "tuple") and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "vec")):
            lits = xa_nth_safe(3, da)
            es = nth(2, tk)
            return xa_gtyp_strict_pid_rebind_loop((xa_gtyp_push_pairs(lits, es, rem) if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))) else (xa_trdyn_push_ms(head(nth(2, da)), es, rem) if pairp(nth(2, da)) else rem)), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "g") and
            al_equal(nth(1, tk), "vec") and
            al_equal(xa_list_len(nth(2, tk)), 1) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "tuple")):
            return xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, tk)), rem), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "g") and
            (al_equal(nth(1, tk), "vec") or al_equal(nth(1, tk), "list")) and
            al_equal(xa_list_len(nth(2, tk)), 1) and
            al_equal(head(da), "h") and
            al_equal(nth(1, da), nth(1, tk)) and
            pairp(xa_nth_safe(2, da))):
            return xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, tk)), rem), dyn, (n + 1), chg)
        elif (al_equal(head(tk), "g") and
            al_equal(nth(1, tk), "list") and
            al_equal(xa_list_len(nth(2, tk)), 1) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "pair") and
            al_equal(xa_list_len(nth(2, da)), 2)):
            return xa_gtyp_strict_pid_rebind_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, tk))), cons(cons(nth(1, nth(2, da)), tk), rem)), dyn, (n + 1), chg)
        else:
            return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + 1), chg)

# True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
# member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
def xa_gtyp_strict_pid_or_erased_p(da, ks, dyn, any_hit):
    if (ks is None):
        return any_hit
    else:
        k = head(ks)
        if al_truthy(head(xa_gtyp_compat_one(da, k, dyn))):
            if al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([cons(da, k)], dyn, 0)):
                return xa_gtyp_strict_pid_or_erased_p(da, tail(ks), dyn, True)
            else:
                return None
        else:
            return xa_gtyp_strict_pid_or_erased_p(da, tail(ks), dyn, any_hit)

# Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
# `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
# closures instantiated on `(self)` as well as higher-order contravariant erasure).
def xa_gtyp_strict_pid_bare_erasure_loop(stk, dyn, n):
    if ((stk is None) or (n > xa_gtyp_size_lim())):
        return None
    else:
        pr = head(stk)
        rem = tail(stk)
        subst = head(dyn)
        da = xa_gtyp_deref(head(pr), subst)
        dk = xa_gtyp_deref(tail(pr), subst)
        if ((da is None) or (dk is None)):
            return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + 1))
        elif (al_equal(dk, "pid") and al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst))):
            return True
        elif (pairp(dk) and al_equal(head(dk), "?")):
            return xa_gtyp_strict_pid_bare_erasure_loop(cons(cons((nth(1, da) if (pairp(da) and al_equal(head(da), "?")) else da), nth(1, dk)), rem), dyn, (n + 1))
        elif (pairp(da) and al_equal(head(da), "?")):
            return xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(1, da), dk), rem), dyn, (n + 1))
        elif al_truthy(xa_gtyp_or_p(da)):
            return xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(1, da), dk, rem), dyn, (n + 1))
        elif al_truthy(xa_gtyp_or_p(dk)):
            if (al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst)) and
                al_truthy(xa_gtyp_strict_pid_or_erased_p(da, nth(1, dk), dyn, None))):
                return True
            else:
                return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + 1))
        elif ((not pairp(da)) or (not pairp(dk))):
            return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + 1))
        elif (al_equal(head(da), "fn") and
            al_equal(head(dk), "fn") and
            al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, dk)))):
            return xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(2, da), nth(2, dk)), xa_gtyp_push_pairs(nth(1, dk), nth(1, da), rem)), dyn, (n + 1))
        elif (al_equal(head(da), "values") and
            al_equal(head(dk), "values") and
            al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, dk)))):
            return xa_gtyp_strict_pid_bare_erasure_loop(xa_gtyp_push_pairs(nth(1, da), nth(1, dk), rem), dyn, (n + 1))
        elif ((al_equal(head(da), "g") or al_equal(head(da), "m")) and
            (al_equal(head(dk), "g") or al_equal(head(dk), "m")) and
            al_equal(nth(1, da), nth(1, dk)) and
            al_equal(xa_list_len(nth(2, da)), xa_list_len(nth(2, dk)))):
            return xa_gtyp_strict_pid_bare_erasure_loop(xa_gtyp_push_pairs(nth(2, da), nth(2, dk), rem), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            al_equal(nth(1, dk), "tuple") and
            al_equal(head(da), "h") and
            al_equal(nth(1, da), "vec")):
            lits = xa_nth_safe(2, da)
            es = nth(2, dk)
            return xa_gtyp_strict_pid_bare_erasure_loop((
                xa_gtyp_push_pairs(lits, es, rem)
                if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es)))
                else rem
            ), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            al_equal(nth(1, dk), "tuple") and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "vec")):
            lits = xa_nth_safe(3, da)
            es = nth(2, dk)
            return xa_gtyp_strict_pid_bare_erasure_loop((xa_gtyp_push_pairs(lits, es, rem) if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))) else (xa_trdyn_push_ms(head(nth(2, da)), es, rem) if pairp(nth(2, da)) else rem)), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            al_equal(nth(1, dk), "vec") and
            al_equal(xa_list_len(nth(2, dk)), 1) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "tuple")):
            return xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, dk)), rem), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            (al_equal(nth(1, dk), "vec") or al_equal(nth(1, dk), "list")) and
            al_equal(xa_list_len(nth(2, dk)), 1) and
            al_equal(head(da), "h") and
            al_equal(nth(1, da), nth(1, dk)) and
            pairp(xa_nth_safe(2, da))):
            return xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, dk)), rem), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            al_equal(nth(1, dk), "list") and
            al_equal(xa_list_len(nth(2, dk)), 1) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "pair") and
            al_equal(xa_list_len(nth(2, da)), 2)):
            return xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, dk))), cons(cons(nth(1, nth(2, da)), dk), rem)), dyn, (n + 1))
        elif (al_equal(head(dk), "g") and
            al_equal(nth(1, dk), "pair") and
            al_equal(xa_list_len(nth(2, dk)), 2) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "list") and
            al_equal(xa_list_len(nth(2, da)), 1)):
            return xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, dk))), cons(cons(da, nth(1, nth(2, dk))), rem)), dyn, (n + 1))
        else:
            return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + 1))

# Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
# function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
# is expected).
def xa_gtyp_strict_pid_chk_erasure(hn, args, exps, state, dyn):
    if ((state[10] is None) or (args is None) or (exps is None)):
        return True
    else:
        ta = head(args)
        tk = head(exps)
        if ((not (ta is None)) and
            (not (tk is None)) and
            al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([cons(ta, tk)], dyn, 0))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected " + (xa_gtyp_fmt_eval(tk, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(ta, head(dyn), None)))))))))
        else:
            return xa_gtyp_strict_pid_chk_erasure(hn, tail(args), tail(exps), state, dyn)

# Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
# `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
# function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
def xa_gtyp_has_inv_container_loop(stk, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (not pairp(d)):
            return xa_gtyp_has_inv_container_loop(rem, subst)
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            if (stringp(nth(1, d)) and
                al_truthy(xa_gtyp_has_noncov_pos_p(nth(1, d), xa_gtyp_inv_mode(nth(1, d)), 0, xa_list_len(nth(2, d)), subst))):
                return True
            else:
                return xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(2, d), rem), subst)
        elif al_equal(head(d), "fn"):
            return True
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_has_inv_container_loop(cons(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(1, d), rem), subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(1, d), rem), subst)
        else:
            return xa_gtyp_has_inv_container_loop(rem, subst)

# Tests whether expected type `tk` contains an invariant/contravariant container or function parameter.
def xa_gtyp_has_inv_container_p(tk, subst):
    return xa_gtyp_has_inv_container_loop([tk], subst)

# Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
# precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
def xa_gtyp_partition_inv_args(args, exps, subst, inv_a, inv_e, rest_a, rest_e):
    if ((args is None) or (exps is None)):
        return cons(
            xa_rev_prepend(inv_a, xa_append_fast(reverse(rest_a), args)),
            xa_rev_prepend(inv_e, xa_append_fast(reverse(rest_e), exps))
        )
    elif al_truthy(xa_gtyp_has_inv_container_p(head(exps), subst)):
        return xa_gtyp_partition_inv_args(tail(args), tail(exps), subst, cons(head(args), inv_a), cons(head(exps), inv_e), rest_a, rest_e)
    else:
        return xa_gtyp_partition_inv_args(tail(args), tail(exps), subst, inv_a, inv_e, cons(head(args), rest_a), cons(head(exps), rest_e))

# Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
# or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
# literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
def xa_gtyp_type_has_typed_pid_loop(stk, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (d is None):
            return xa_gtyp_type_has_typed_pid_loop(rem, subst)
        elif stringp(d):
            if al_truthy(xa_gtyp_nom_pid_p(d, subst)):
                return True
            else:
                return xa_gtyp_type_has_typed_pid_loop(rem, subst)
        elif (not pairp(d)):
            return xa_gtyp_type_has_typed_pid_loop(rem, subst)
        elif (al_equal(head(d), "g") and al_equal(nth(1, d), "pid")):
            return True
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            if al_truthy(xa_gtyp_nom_pid_p(d, subst)):
                return True
            else:
                s1 = xa_rev_prepend(nth(2, d), rem)
                lits = xa_nth_safe(3, d)
                s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
                return xa_gtyp_type_has_typed_pid_loop(s2, subst)
        elif al_equal(head(d), "h"):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_type_has_typed_pid_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst)
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_type_has_typed_pid_loop(cons(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_vn_p(d)):
            return xa_gtyp_type_has_typed_pid_loop(cons(nth(2, d), rem), subst)
        elif (al_equal(head(d), "u") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_typed_pid_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        elif (al_equal(head(d), "fn") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_typed_pid_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        else:
            return xa_gtyp_type_has_typed_pid_loop(rem, subst)

# Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
# `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
def xa_gtyp_type_has_bare_pid_loop(stk, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if al_equal(d, "pid"):
            return True
        elif (not pairp(d)):
            return xa_gtyp_type_has_bare_pid_loop(rem, subst)
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            s1 = xa_rev_prepend(nth(2, d), rem)
            lits = xa_nth_safe(3, d)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_type_has_bare_pid_loop(s2, subst)
        elif al_equal(head(d), "h"):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_type_has_bare_pid_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst)
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_type_has_bare_pid_loop(cons(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_vn_p(d)):
            return xa_gtyp_type_has_bare_pid_loop(cons(nth(2, d), rem), subst)
        elif (al_equal(head(d), "u") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_bare_pid_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        elif (al_equal(head(d), "fn") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_bare_pid_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        else:
            return xa_gtyp_type_has_bare_pid_loop(rem, subst)

# True iff type term `t0` contains the bare untyped `pid` anywhere inside it.
def xa_gtyp_type_has_bare_pid_p(t0, subst):
    return xa_gtyp_type_has_bare_pid_loop([t0], subst)

# Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields.
def xa_gtyp_type_has_typed_pid_p(t0, subst):
    d = xa_gtyp_deref(t0, subst)
    if (d is None):
        return None
    elif stringp(d):
        return xa_gtyp_nom_pid_p(d, subst)
    elif (not pairp(d)):
        return None
    else:
        return xa_gtyp_type_has_typed_pid_loop([d], subst)

# Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`.
def xa_gtyp_type_has_tp_loop(stk, subst):
    if (stk is None):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (not pairp(d)):
            return xa_gtyp_type_has_tp_loop(rem, subst)
        elif al_equal(head(d), "tp"):
            return True
        elif (al_equal(head(d), "g") or al_equal(head(d), "m")):
            s1 = xa_rev_prepend(nth(2, d), rem)
            lits = xa_nth_safe(3, d)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_type_has_tp_loop(s2, subst)
        elif al_equal(head(d), "h"):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_type_has_tp_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst)
        elif (al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_type_has_tp_loop(cons(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_type_has_tp_loop(xa_rev_prepend(nth(1, d), rem), subst)
        elif al_truthy(xa_gtyp_vn_p(d)):
            return xa_gtyp_type_has_tp_loop(cons(nth(2, d), rem), subst)
        elif (al_equal(head(d), "u") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_tp_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        elif (al_equal(head(d), "fn") and pairp(tail(tail(d)))):
            return xa_gtyp_type_has_tp_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        elif (al_equal(head(d), "values") and pairp(tail(d))):
            return xa_gtyp_type_has_tp_loop(xa_rev_prepend(nth(1, d), rem), subst)
        else:
            return xa_gtyp_type_has_tp_loop(rem, subst)

# True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it.
def xa_gtyp_type_has_tp_p(t0, subst):
    d = xa_gtyp_deref(t0, subst)
    if (not pairp(d)):
        return None
    else:
        return xa_gtyp_type_has_tp_loop([d], subst)

# Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
# nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
# `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
# a typed pid.
def xa_gtyp_strict_pid_merge2(d1, d2, fb, dyn, strict_p):
    fb1 = (xa_gtyp_bot_keep(d1, fb, head(dyn)) if al_equal(fb, d2) else (xa_gtyp_bot_keep(d2, fb, head(dyn)) if al_equal(fb, d1) else xa_gtyp_bot_keep(d1, xa_gtyp_bot_keep(d2, fb, head(dyn)), head(dyn))))
    if (al_truthy(strict_p) and
        (al_truthy(xa_gtyp_type_has_typed_pid_p(d1, head(dyn))) or
            al_truthy(xa_gtyp_type_has_typed_pid_p(d2, head(dyn))))):
        jr = xa_gtyp_join_eval(d1, d2, None, dyn, 0, True)
        if (head(jr) is None):
            return cons(fb1, dyn)
        else:
            return cons(xa_gtyp_resolve_eval(head(jr), head(tail(jr)), None), tail(jr))
    else:
        return cons(fb1, dyn)

# Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`.
def xa_gtyp_bare_pid_p(d):
    return (
        al_equal(d, "pid") or
        (pairp(d) and (al_equal(head(d), "?") and (pairp(tail(d)) and al_equal(nth(1, d), "pid"))))
    )

# True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
# order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
def xa_gtyp_pid_gradual_pair_p(d1, d2):
    return al_or(
        (xa_gtyp_typed_pids_p(d2) if al_truthy(xa_gtyp_bare_pid_p(d1)) else None),
        lambda: (xa_gtyp_typed_pids_p(d1) if al_truthy(xa_gtyp_bare_pid_p(d2)) else None)
    )

# `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
# so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
def xa_gtyp_pid_strict_join(d1, d2):
    d1_typed = xa_gtyp_typed_pids_p(d1)
    typed = (d1 if al_truthy(d1_typed) else d2)
    bare = (d2 if al_truthy(d1_typed) else d1)
    if pairp(bare):
        return xa_gtyp_mk_opt_k(typed, True)
    else:
        return typed

# Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
# variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
def xa_gtyp_eval_vecref_slot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn):
    dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
    vhit = (xa_avl_get(str(arg0), tail(env)) if (symbolp(arg0) and (not (tail(env) is None))) else None)
    if ((not (vhit is None)) and (idx <= xa_list_len(tail(vhit)))):
        return cons(nth((idx - 1), tail(vhit)), dyn1)
    elif (pairp(t0) and al_equal(head(t0), "g")):
        tm = xa_sb_get_val((" ?typmeta:" + nth(1, t0)), st0)
        if (tm is None):
            return cons(None, dyn1)
        elif (nth(3, tm) is None):
            rawfields = nth(2, tm)
            if (idx <= xa_list_len(rawfields)):
                tmap = xa_ta_bind_submap(nth(1, tm), nth(2, t0), None)
                return cons(xa_gtyp_raw_eval(nth((idx - 1), rawfields), tmap, st0, None), dyn1)
            else:
                return cons(("__unk__" if al_truthy(state[10]) else None), dyn1)
        else:
            tmap = xa_ta_bind_submap(nth(1, tm), nth(2, t0), None)
            return xa_gtyp_adt_const_slot(nth(2, tm), idx, tmap, st0, state, dyn1)
    elif (stringp(t0) and al_truthy(xa_typ_is_struct_p(t0))):
        tm = xa_sb_get_val((" ?typmeta:" + al_sub(t0, 7, al_len(t0))), st0)
        if ((not (tm is None)) and (nth(3, tm) is None) and (idx <= xa_list_len(nth(2, tm)))):
            return cons(xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), xa_gtyp_tm_own_tmap(tm), st0, None), dyn1)
        elif ((not (tm is None)) and al_truthy(nth(3, tm))):
            return xa_gtyp_adt_const_slot(nth(2, tm), idx, xa_gtyp_tm_own_tmap(tm), st0, state, dyn1)
        elif ((not (tm is None)) and al_truthy(state[10])):
            return cons("__unk__", dyn1)
        else:
            return xa_gtyp_nom_at_type(t0, idx, tm, st0, dyn1)
    elif al_truthy(xa_gtyp_or_p(t0)):
        return xa_gtyp_eval_vecref_or(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
    else:
        return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))

# Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
# parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
def xa_gtyp_append_join_strict(xs, acc, dyn):
    if (xs is None):
        return cons(acc, dyn)
    else:
        jr = xa_gtyp_join2_strict(acc, head(xs), dyn, True)
        if (head(jr) is None):
            return cons(None, tail(jr))
        else:
            return xa_gtyp_append_join_strict(tail(xs), head(jr), tail(jr))

# Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
# `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
# returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
# type under `--strict-types`, else `nil`.
def xa_gtyp_append_strict_elems(xs, subst, acc, has_strict):
    if (xs is None):
        if al_truthy(has_strict):
            return cons(reverse(acc), True)
        else:
            return None
    else:
        d = xa_gtyp_deref(head(xs), subst)
        if (al_equal(d, "nil") or al_equal(d, "__err__") or al_equal(xa_gtyp_tp_ref_kind(d), "nil")):
            return xa_gtyp_append_strict_elems(tail(xs), subst, acc, has_strict)
        elif al_equal(xa_gtyp_tp_ref_kind(d), "pair"):
            return xa_gtyp_append_strict_elems(tail(xs), subst, cons(xa_gtyp_tp_elem(d, "#e"), acc), True)
        elif (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "list") and
            al_equal(xa_list_len(nth(2, d)), 1)):
            el = head(nth(2, d))
            return xa_gtyp_append_strict_elems(tail(xs), subst, cons(el, acc), (
                has_strict
                if al_truthy(has_strict)
                else al_or(xa_gtyp_strict_keep_val_p(el, subst), lambda: xa_gtyp_type_has_tp_p(el, subst))
            ))
        elif (pairp(d) and
            al_equal(head(d), "h") and
            al_equal(nth(1, d), "list") and
            pairp(xa_nth_safe(2, d))):
            lits = xa_nth_safe(2, d)
            return xa_gtyp_append_strict_elems(tail(xs), subst, xa_rev_prepend(lits, acc), (
                has_strict
                if al_truthy(has_strict)
                else al_or(xa_gtyp_strict_any_keep_p(lits, subst), lambda: xa_gtyp_any_tp_p(lits, subst))
            ))
        elif (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "pair") and
            al_equal(xa_list_len(nth(2, d)), 2)):
            sp = xa_gtyp_pair_spine(d, subst, None)
            es = head(sp)
            tl = tail(sp)
            all = (es if al_equal(tl, "nil") else (cons(head(nth(2, tl)), es) if (pairp(tl) and
                al_equal(head(tl), "g") and
                al_equal(nth(1, tl), "list") and
                al_equal(xa_list_len(nth(2, tl)), 1)) else (xa_append_fast(xa_nth_safe(2, tl), es) if (pairp(tl) and
                al_equal(head(tl), "h") and
                al_equal(nth(1, tl), "list") and
                pairp(xa_nth_safe(2, tl))) else (cons(xa_gtyp_tp_elem(tl, "#e"), es) if al_equal(xa_gtyp_tp_ref_kind(tl), "pair") else None))))
            if (all is None):
                return None
            else:
                return xa_gtyp_append_strict_elems(tail(xs), subst, xa_rev_prepend(all, acc), (
                    has_strict
                    if al_truthy(has_strict)
                    else al_or(xa_gtyp_strict_any_keep_p(all, subst), lambda: xa_gtyp_any_tp_p(all, subst))
                ))
        else:
            return None

# Repeats `x` `n` times into a list tail-recursively.
def xa_gtyp_repeat_val(n, x, acc):
    if (n <= 0):
        return acc
    else:
        return xa_gtyp_repeat_val((n - 1), x, cons(x, acc))

# Drops the first `n` elements of `xs` tail-recursively.
def xa_gtyp_drop_n(n, xs):
    if ((n <= 0) or (xs is None)):
        return xs
    else:
        return xa_gtyp_drop_n((n - 1), tail(xs))

# Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`.
def xa_gtyp_eval_exprs(xs, env, state, dyn, acc):
    if (xs is None):
        return cons(reverse(acc), dyn)
    else:
        er = xa_gtyp_eval(head(xs), env, None, state, dyn)
        return xa_gtyp_eval_exprs(tail(xs), env, state, tail(er), cons(head(er), acc))

# Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
# returning `nil` when the tail structure does not match `rem-n`.
def xa_gtyp_apply_peel_pairs(t0, rem_n, subst, acc):
    d = xa_gtyp_deref(t0, subst)
    if (al_equal(rem_n, 0) and al_equal(d, "nil")):
        return reverse(acc)
    elif ((rem_n > 0) and
        pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "pair") and
        al_equal(xa_list_len(nth(2, d)), 2)):
        return xa_gtyp_apply_peel_pairs(nth(1, nth(2, d)), (rem_n - 1), subst, cons(nth(0, nth(2, d)), acc))
    elif (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "list") and
        al_equal(xa_list_len(nth(2, d)), 1)):
        return xa_append_fast(reverse(acc), xa_gtyp_repeat_val(rem_n, head(nth(2, d)), None))
    else:
        return None

# Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
# lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
# local
def xa_gtyp_apply_spread_loop(stk, state, dyn, acc, n):
    if (stk is None):
        if (acc is None):
            return cons(None, dyn)
        else:
            return xa_gtyp_close_or_join(reverse(acc), state, dyn)
    elif (n <= 0):
        return cons(None, dyn)
    else:
        d = xa_gtyp_deref(head(stk), head(dyn))
        rem = tail(stk)
        if al_equal(d, "nil"):
            return xa_gtyp_apply_spread_loop(rem, state, dyn, acc, (n - 1))
        elif (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "list") and
            al_equal(xa_list_len(nth(2, d)), 1)):
            return xa_gtyp_apply_spread_loop(rem, state, dyn, cons(head(nth(2, d)), acc), (n - 1))
        elif (pairp(d) and al_equal(head(d), "h") and al_equal(nth(1, d), "list")):
            r = xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn)
            if (head(r) is None):
                return cons(None, tail(r))
            else:
                return xa_gtyp_apply_spread_loop(rem, state, tail(r), cons(head(r), acc), (n - 1))
        elif (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "pair") and
            al_equal(xa_list_len(nth(2, d)), 2)):
            es = xa_gtyp_pair_elems(d, state, head(dyn))
            if (pairp(es) is None):
                return cons(None, dyn)
            else:
                return xa_gtyp_apply_spread_loop(rem, state, dyn, xa_rev_prepend(es, acc), (n - 1))
        elif (pairp(d) and al_equal(head(d), "?") and pairp(tail(d))):
            return xa_gtyp_apply_spread_loop(cons(nth(1, d), rem), state, dyn, acc, (n - 1))
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_apply_spread_loop(xa_rev_prepend(nth(1, d), rem), state, dyn, acc, (n - 1))
        else:
            return cons(None, dyn)

# Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`.
# local
def xa_gtyp_apply_bad_arity(want, rem_vals, rem_orig, env, state, dyn):
    if (rem_vals is None):
        return None
    else:
        sv = xa_air_rt_s_split_last(rem_vals, None)
        pvals = head(sv)
        lval = tail(sv)
        so = (xa_air_rt_s_split_last(rem_orig, None) if pairp(rem_orig) else cons(None, None))
        porig = head(so)
        lorig = tail(so)
        npre = xa_list_len(pvals)
        dlval = xa_gtyp_deref(lval, head(dyn))
        if (npre > want):
            return [pvals, porig, dyn]
        elif ((lorig is None) or
            al_equal(dlval, "nil") or
            (pairp(lorig) and
                al_equal(head(lorig), sym("quote")) and
                pairp(tail(lorig)) and
                (nth(1, lorig) is None))):
            if al_equal(npre, want):
                return None
            else:
                return [pvals, porig, dyn]
        elif (pairp(lorig) and
            symbolp(head(lorig)) and
            al_equal(xa_bi_name(str(head(lorig))), "list") and
            al_truthy(xa_gtyp_builtin_head_p(str(head(lorig)), env, state))):
            telems = tail(lorig)
            if al_equal((npre + xa_list_len(telems)), want):
                return None
            else:
                er = xa_gtyp_eval_exprs(telems, env, state, dyn, None)
                return [xa_append_fast(pvals, head(er)), xa_append_fast(porig, telems), tail(er)]
        elif (pairp(dlval) and
            al_equal(head(dlval), "g") and
            al_equal(nth(1, dlval), "pair") and
            al_equal(xa_list_len(nth(2, dlval)), 2)):
            spn = xa_gtyp_pair_spine(dlval, head(dyn), None)
            if (al_equal(tail(spn), "nil") and (not al_equal((npre + xa_list_len(head(spn))), want))):
                return [xa_append_fast(pvals, head(spn)), None, dyn]
            else:
                return None
        else:
            return None

# 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers).
def xa_gtyp_apply_args(ft, rem_vals, rem_orig, env, state, dyn):
    return xa_gtyp_apply_args_opt(ft, rem_vals, rem_orig, env, state, dyn, None)

# Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
# `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
# `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
# `xa-gtyp-chk-apply-claims` still binds open vars.
def xa_gtyp_apply_args_opt(ft, rem_vals, rem_orig, env, state, dyn, spread_p):
    fps = nth(1, ft)
    if (rem_vals is None):
        return [fps, None, dyn, None]
    else:
        want = xa_list_len(fps)
        sp = state[10]
        sv = xa_air_rt_s_split_last(rem_vals, None)
        pvals = head(sv)
        lval = tail(sv)
        so = (xa_air_rt_s_split_last(rem_orig, None) if pairp(rem_orig) else cons(None, None))
        porig = head(so)
        lorig = tail(so)
        npre = xa_list_len(pvals)
        dlval = xa_gtyp_deref(lval, head(dyn))
        if ((lorig is None) or
            (al_truthy(sp) and al_truthy(spread_p) and al_equal(dlval, "nil")) or
            (pairp(lorig) and
                al_equal(head(lorig), sym("quote")) and
                pairp(tail(lorig)) and
                (nth(1, lorig) is None))):
            if (al_truthy(sp) or al_equal(npre, want)):
                return [pvals, porig, dyn, True]
            else:
                return [fps, None, dyn, None]
        elif (pairp(lorig) and
            symbolp(head(lorig)) and
            al_equal(xa_bi_name(str(head(lorig))), "list") and
            al_truthy(xa_gtyp_builtin_head_p(str(head(lorig)), env, state))):
            telems = tail(lorig)
            nt = xa_list_len(telems)
            if (al_truthy(sp) or al_equal((npre + nt), want)):
                er = xa_gtyp_eval_exprs(telems, env, state, dyn, None)
                return [xa_append_fast(pvals, head(er)), xa_append_fast(porig, telems), tail(er), True]
            else:
                return [fps, None, dyn, None]
        elif (pairp(dlval) and
            al_equal(head(dlval), "g") and
            al_equal(nth(1, dlval), "list") and
            al_equal(xa_list_len(nth(2, dlval)), 1) and
            (npre <= want)):
            return [
                xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(nth(2, dlval)), None)),
                None,
                dyn,
                True
            ]
        elif (pairp(dlval) and
            al_equal(head(dlval), "g") and
            al_equal(nth(1, dlval), "pair") and
            al_equal(xa_list_len(nth(2, dlval)), 2) and
            (npre <= want)):
            peeled = xa_gtyp_apply_peel_pairs(dlval, (want - npre), head(dyn), None)
            if (not (peeled is None)):
                return [xa_append_fast(pvals, peeled), None, dyn, True]
            elif (al_truthy(sp) and al_truthy(spread_p)):
                spn = xa_gtyp_pair_spine(dlval, head(dyn), None)
                if al_equal(tail(spn), "nil"):
                    return [xa_append_fast(pvals, head(spn)), None, dyn, True]
                else:
                    sr = xa_gtyp_apply_spread_loop([dlval], state, dyn, None, 64)
                    if (not (head(sr) is None)):
                        return [xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(sr), None)), None, tail(sr), True]
                    elif (npre > 0):
                        return [xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, tail(sr), None]
                    else:
                        return [fps, None, tail(sr), None]
            elif ((npre > 0) and (npre <= want)):
                return [xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, dyn, None]
            else:
                return [fps, None, dyn, None]
        elif (al_truthy(sp) and
            al_truthy(spread_p) and
            (npre <= want) and
            ((pairp(dlval) and al_equal(head(dlval), "h") and al_equal(nth(1, dlval), "list")) or
                al_truthy(xa_gtyp_or_p(dlval)) or
                (pairp(dlval) and al_equal(head(dlval), "?") and pairp(tail(dlval))))):
            sr = xa_gtyp_apply_spread_loop([dlval], state, dyn, None, 64)
            if (not (head(sr) is None)):
                return [xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(sr), None)), None, tail(sr), True]
            elif (npre > 0):
                return [xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, tail(sr), None]
            else:
                return [fps, None, tail(sr), None]
        elif ((npre > 0) and (npre <= want)):
            return [xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, dyn, None]
        elif (al_truthy(sp) and (npre > want)):
            return [pvals, porig, dyn, True]
        else:
            return [fps, None, dyn, None]

# True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
# `(list)`, or a `null`-refined type parameter).
def xa_gtyp_apply_known_empty_p(rem_vals, rem_orig, env, state, subst):
    if (pairp(rem_vals) and (tail(rem_vals) is None)):
        d = xa_gtyp_deref(head(rem_vals), subst)
        lo = (head(rem_orig) if pairp(rem_orig) else None)
        return (
            True
            if al_equal(d, "nil")
            else (
                True
                if al_equal(xa_gtyp_tp_ref_kind(d), "nil")
                else (
                    (
                        True
                        if (lo is None)
                        else (
                            True
                            if (pairp(lo) and al_equal(head(lo), sym("quote")) and pairp(tail(lo)) and (nth(1, lo) is None))
                            else (
                                (
                                    (
                                        (
                                            al_bool((tail(lo) is None))
                                            if al_truthy(xa_gtyp_builtin_head_p(str(head(lo)), env, state))
                                            else None
                                        )
                                        if al_equal(xa_bi_name(str(head(lo))), "list")
                                        else None
                                    )
                                    if symbolp(head(lo))
                                    else None
                                )
                                if pairp(lo)
                                else None
                            )
                        )
                    )
                    if pairp(rem_orig)
                    else None
                )
            )
        )
    else:
        return None

# True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`.
def xa_gtyp_proper_list_tail_all_p(ms, subst, strict_p, n):
    if (ms is None):
        return True
    elif al_truthy(xa_gtyp_proper_list_tail_ok_p(head(ms), subst, strict_p, n)):
        return xa_gtyp_proper_list_tail_all_p(tail(ms), subst, strict_p, n)
    else:
        return None

# True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
# proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
def xa_gtyp_proper_list_tail_ok_p(t0, subst, strict_p, n):
    if (n <= 0):
        return True
    else:
        d = xa_gtyp_deref(t0, subst)
        if ((d is None) or
            al_equal(d, "__err__") or
            al_equal(d, "list") or
            al_equal(d, "nil") or
            al_equal(d, "pair")):
            return True
        elif (pairp(d) is None):
            return None
        elif al_equal(head(d), "uv"):
            return True
        elif (al_equal(head(d), "h") and al_equal(nth(1, d), "list")):
            return True
        elif ((al_equal(head(d), "g") or al_equal(head(d), "m")) and al_equal(nth(1, d), "list")):
            return True
        elif (al_equal(head(d), "g") and al_equal(nth(1, d), "pair") and al_equal(xa_list_len(nth(2, d)), 2)):
            return xa_gtyp_proper_list_tail_ok_p(nth(1, nth(2, d)), subst, strict_p, (n - 1))
        elif al_equal(head(d), "?"):
            return xa_gtyp_proper_list_tail_ok_p(nth(1, d), subst, strict_p, (n - 1))
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtyp_proper_list_tail_all_p(nth(1, d), subst, strict_p, (n - 1))
        elif al_equal(head(d), "tp"):
            rk = xa_gtyp_tp_ref_kind(d)
            if al_truthy(strict_p):
                return (al_equal(rk, "nil") or (al_equal(rk, "list") or al_equal(rk, "pair")))
            else:
                return (
                    al_bool((rk is None)) or
                    (al_equal(rk, "nil") or (al_equal(rk, "list") or al_equal(rk, "pair")))
                )
        else:
            return None

# Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
# runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
def xa_gtyp_chk_apply_tail(hn, rem_vals, state, subst):
    if ((rem_vals is None) or (state[10] is None)):
        return True
    else:
        dlval = xa_gtyp_deref(tail(xa_air_rt_s_split_last(rem_vals, None)), subst)
        if al_truthy(xa_gtyp_proper_list_tail_ok_p(dlval, subst, True, 64)):
            return True
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": " + (hn + (" spread argument must be a typed list under --strict-types, got " + xa_gtyp_fmt_eval(dlval, subst, None)))))))

# Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
# rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
def xa_gtyp_chk_xatry_thunk(ft, state, subst):
    d = xa_gtyp_deref(ft, subst)
    if ((d is None) or al_equal(d, "fn") or al_equal(d, "__err__")):
        return True
    elif (pairp(d) and al_equal(head(d), "uv")):
        return True
    elif (pairp(d) and al_equal(head(d), "tp") and al_equal(xa_gtyp_tp_ref_kind(d), "fn")):
        return True
    elif (pairp(d) and al_equal(head(d), "fn")):
        if pairp(nth(1, d)):
            raise RuntimeError(("Type error in " + (state[0] + (": xa-try expects a 0-argument thunk, got " + (str(xa_list_len(nth(1, d))) + "-arg function")))))
        else:
            return True
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": xa-try expects a 0-argument thunk, got " + xa_gtyp_fmt_eval(d, subst, None)))))

# Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
# as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
def xa_gtyp_chk_append_args(xs, state, subst):
    if ((xs is None) or (state[10] is None)):
        return True
    else:
        d = xa_gtyp_deref(head(xs), subst)
        if al_truthy(xa_gtyp_proper_list_tail_ok_p(d, subst, True, 64)):
            return xa_gtyp_chk_append_args(tail(xs), state, subst)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to append expected list, got " + xa_gtyp_fmt_eval(d, subst, None)))))

# True when any dereferenced type in `ts` is gradual `any` (`nil`).
def xa_gtyp_any_nil_p(ts, subst):
    if (ts is None):
        return None
    elif (xa_gtyp_deref(head(ts), subst) is None):
        return True
    else:
        return xa_gtyp_any_nil_p(tail(ts), subst)

# Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
# lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
# generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
def xa_gtyp_apply_strict_pos(hn, ft0, rem_vals, rem_orig, env, state, dyn):
    ap = xa_gtyp_apply_args_opt(ft0, rem_vals, rem_orig, env, state, dyn, True)
    if al_truthy(nth(3, ap)):
        if (al_truthy(xa_gtyp_has_uv_ge_p(nth(1, ft0), 0, head(dyn))) and
            al_truthy(xa_gtyp_any_nil_p(nth(0, ap), head(nth(2, ap))))):
            dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, nth(2, ap))
            return xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
        else:
            r0 = xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
            dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, tail(r0))
            return cons(head(r0), dyn1)
    else:
        dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, nth(2, ap))
        return xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)

# Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
# `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
# obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
# `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
# `--strict-types`, and checks claims/effects.
def xa_gtyp_eval_apply_like(hn, args_orig, arg_vals, env, state, dyn):
    ft0 = xa_gtyp_deref(head(arg_vals), head(dyn))
    if (pairp(ft0) and al_equal(head(ft0), "tp")):
        if al_equal(xa_gtyp_tp_ref_kind(ft0), "fn"):
            if (al_truthy(state[10]) and
                (not al_truthy(xa_gtyp_apply_known_empty_p(tail(arg_vals), (tail(args_orig) if pairp(args_orig) else None), env, state, head(dyn))))):
                raise RuntimeError(("Type error in " + (state[0] + (": cannot " + (hn + (" functionp-refined type parameter of type " + (xa_gtyp_fmt_eval(ft0, head(dyn), None) + " with arguments under --strict-types")))))))
            else:
                _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn))
                _ng = xa_gtyp_tp_fn_neg_chk(hn, ft0, state, head(dyn))
                _sl0 = (xa_gtyp_chk_strict_lam_args([head(args_orig)], None, state, dyn) if pairp(args_orig) else True)
                return cons(
                    ("pid" if al_equal(hn, "spawn") else (xa_gtyp_tp_elem(ft0, "#r") if al_truthy(state[10]) else None)),
                    dyn
                )
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected function, got " + xa_gtyp_fmt_eval(ft0, head(dyn), None)))))))
    elif (al_truthy(state[10]) and
        ((ft0 is None) or al_equal(ft0, "fn")) and
        al_truthy(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(dyn)))):
        raise RuntimeError(("Type error in " + (state[0] + (": cannot " + (hn + " untyped callable to typed (pid ...) argument under --strict-types")))))
    elif (pairp(ft0) and al_equal(head(ft0), "fn")):
        _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn))
        sp = state[10]
        strict_pid_args = (xa_gtyp_any_typed_pid_p(tail(arg_vals), head(dyn)) if al_truthy(sp) else None)
        strict_pid = (
            strict_pid_args
            if al_truthy(strict_pid_args)
            else al_or(
                (xa_gtyp_any_typed_pid_p(nth(1, ft0), head(dyn)) if al_truthy(sp) else None),
                lambda: (xa_gtyp_type_has_tp_p(["values", nth(1, ft0)], head(dyn)) if al_truthy(sp) else None)
            )
        )
        has_vn = xa_vlu_type_has_vn_p(ft0, head(dyn))
        is_rest = (
            pairp(args_orig) and
            (
                symbolp(head(args_orig)) and
                (
                    al_bool((not (head(args_orig) is None))) and
                    al_bool((not (xa_sb_get((" ?rest:" + str(head(args_orig))), state[3]) is None)))
                )
            )
        )
        strict_pos = (
            (
                al_bool((has_vn is None)) and
                (
                    al_bool((is_rest is None)) and
                    al_bool((not (al_truthy(xa_gtyp_has_uv_ge_p(nth(1, ft0), 0, head(dyn))) and
                        al_truthy(xa_gtyp_any_tp_p(tail(arg_vals), head(dyn))))))
                )
            )
            if al_truthy(sp)
            else None
        )
        _pe = (
            raise_err(("Type error in " + (state[0] + (": argument to " + (hn + (" cannot pass typed (pid ...) to bare pid function " + xa_gtyp_fmt_eval(ft0, head(dyn), None)))))))
            if (al_truthy(strict_pid_args) and
                al_truthy(xa_gtyp_type_has_bare_pid_p(["values", nth(1, ft0)], head(dyn))))
            else True
        )
        _sl0 = (xa_gtyp_chk_strict_lam_args([head(args_orig)], None, state, dyn) if pairp(args_orig) else True)
        rem_orig = (tail(args_orig) if pairp(args_orig) else None)
        r = ((
            lambda ap:
                (
                    (
                        lambda r0:
                            (
                                lambda dyn1:
                                    cons(head(r0), dyn1)
                            )(xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, tail(r0)))
                    )(xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap)))
                    if al_truthy(nth(3, ap))
                    else (
                        lambda tl:
                            (
                                lambda _rt:
                                    (
                                        lambda dyn1:
                                            xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
                                    )(xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, nth(2, ap)))
                            )((
                                    raise_err(("Type error in " + (state[0] + (": " + (hn + (" spread argument must be a typed list under --strict-types, got " + xa_gtyp_fmt_eval(tl, head(dyn), None)))))))
                                    if (al_truthy(sp) and pairp(tl) and al_equal(head(tl), "tp"))
                                    else True
                                ))
                    )(xa_gtyp_deref(tail(xa_air_rt_s_split_last(tail(arg_vals), None)), head(dyn)))
                )
        )(xa_gtyp_apply_args(ft0, tail(arg_vals), rem_orig, env, state, dyn)) if al_truthy(strict_pid) else (xa_vlu_apply_vn(hn, ft0, args_orig, arg_vals, env, state, dyn) if al_truthy(has_vn) else (xa_gtyp_apply_strict_pos(hn, ft0, tail(arg_vals), rem_orig, env, state, dyn) if al_truthy(strict_pos) else (
            lambda bad:
                (
                    xa_gtyp_call_fn_type(hn, ft0, nth(0, bad), nth(1, bad), env, state, nth(2, bad))
                    if (not (bad is None))
                    else (
                        lambda dyn1:
                            xa_gtyp_call_fn_type(hn, ft0, nth(1, ft0), None, env, state, dyn1)
                    )(xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, dyn))
                )
        )((
                xa_gtyp_apply_bad_arity(xa_list_len(nth(1, ft0)), tail(arg_vals), rem_orig, env, state, dyn)
                if (al_truthy(sp) and (has_vn is None) and (is_rest is None))
                else None
            )))))
        if al_equal(hn, "spawn"):
            return cons("pid", tail(r))
        else:
            return r
    elif ((ft0 is None) or
        al_equal(ft0, "fn") or
        al_equal(ft0, "__err__") or
        (pairp(ft0) and al_equal(head(ft0), "uv"))):
        _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn))
        return None
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected function, got " + xa_gtyp_fmt_eval(ft0, head(dyn), None)))))))

# Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
# (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
# unification.
def xa_gtyp_strict_fold_acc_join(tinit, tret, dyn, strict_p):
    if al_equal(tinit, "__err__"):
        return cons(tret, dyn)
    elif al_equal(tret, "__err__"):
        return cons(tinit, dyn)
    elif ((tinit is None) or al_truthy(xa_gtyp_ea_p(tinit)) or al_truthy(xa_gtyp_ja_p(tinit))):
        return cons(xa_gtyp_fold_unk_join(tinit, tret, head(dyn)), dyn)
    elif ((tret is None) or al_truthy(xa_gtyp_ea_p(tret)) or al_truthy(xa_gtyp_ja_p(tret))):
        return cons(xa_gtyp_fold_unk_join(tret, tinit, head(dyn)), dyn)
    elif al_truthy(xa_gtyp_ja_wash_p(tinit, tret, head(dyn))):
        return xa_gtyp_join2_strict(tinit, tret, dyn, strict_p)
    elif (al_truthy(strict_p) and al_truthy(xa_gtyp_pid_gradual_pair_p(tinit, tret))):
        return cons(xa_gtyp_pid_strict_join(tinit, tret), dyn)
    else:
        ur = xa_gtyp_unify_one(tinit, tret, dyn)
        if al_truthy(head(ur)):
            dyn5 = tail(ur)
            return xa_gtyp_strict_pid_merge2(tinit, tret, xa_gtyp_bot_keep(tinit, tret, head(dyn5)), dyn5, strict_p)
        else:
            ur2 = xa_gtyp_unify_one(tret, tinit, dyn)
            if al_truthy(head(ur2)):
                dyn5 = tail(ur2)
                return xa_gtyp_strict_pid_merge2(tret, tinit, xa_gtyp_bot_keep(tret, tinit, head(dyn5)), dyn5, strict_p)
            else:
                return cons(["u", tinit, tret], dyn)

# Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
# returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
# non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
# effects, negative obligations, or typed pids).
def xa_gtyp_rec_val_type(tm, dyn, strict_p):
    fv = xa_gtrec_flat(tm, head(dyn))
    fs = xa_gtrec_f_fields(fv)
    if al_truthy(xa_gtrec_f_open(fv)):
        return cons(sym("open"), dyn)
    else:
        ftys = xa_gtrec_field_types(fs, None)
        if (ftys is None):
            return cons(sym("empty"), dyn)
        else:
            jr = xa_gtyp_join_list(ftys, dyn, strict_p)
            jv = head(jr)
            dyn1 = tail(jr)
            sub = head(dyn1)
            if ((jv is None) or al_equal(jv, "__het__") or al_truthy(xa_gtyp_ja_p(jv))):
                if (al_truthy(strict_p) or
                    al_truthy(xa_gtyp_type_has_eff_p(ftys)) or
                    al_truthy(xa_gtyp_any_neg_p(ftys, sub)) or
                    al_truthy(xa_gtyp_any_typed_pid_p(ftys, sub))):
                    return cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, sub, None)), dyn1)
                else:
                    return cons(sym("het"), dyn1)
            else:
                return cons(jv, dyn1)

# Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
# when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
# only in plain gradual mode.
def xa_gtyp_merge_slot_closed(a, b, dyn, strict_p):
    jr = xa_gtyp_join2_strict(a, b, dyn, True)
    jv = head(jr)
    dyn1 = tail(jr)
    sub = head(dyn1)
    if (not ((jv is None) or al_equal(jv, "__het__") or al_truthy(xa_gtyp_ja_p(jv)))):
        return cons(jv, dyn1)
    else:
        pair_ls = [a, b]
        if (al_truthy(strict_p) or
            al_truthy(xa_gtyp_type_has_eff_p(pair_ls)) or
            al_truthy(xa_gtyp_any_neg_p(pair_ls, sub)) or
            al_truthy(xa_gtyp_any_typed_pid_p(pair_ls, sub))):
            return cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(pair_ls, sub, None)), dyn1)
        else:
            return cons(sym("wide"), dyn1)

# Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
# `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
def xa_gtyp_rec_merge_map(rec_t, map_t, dyn, strict_p):
    rr = xa_gtyp_rec_val_type(rec_t, dyn, strict_p)
    if al_eq(head(rr), sym("empty")):
        return cons(map_t, tail(rr))
    elif (al_eq(head(rr), sym("open")) or al_eq(head(rr), sym("het"))):
        return None
    else:
        rv = head(rr)
        dyn1 = tail(rr)
        mk = nth(0, nth(2, map_t))
        mv = nth(1, nth(2, map_t))
        rk = xa_gtyp_merge_slot_closed("sym", mk, dyn1, strict_p)
        if al_eq(head(rk), sym("wide")):
            return None
        else:
            rv2 = xa_gtyp_merge_slot_closed(rv, mv, tail(rk), strict_p)
            if al_eq(head(rv2), sym("wide")):
                return None
            else:
                return cons(["g", "map", [head(rk), head(rv2)]], tail(rv2))

# Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
# `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
# `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
# while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
def xa_gtyp_vecset_tuple_dyn(t0, ts, tval, state, dyn1):
    strict_p = state[10]
    all = cons(tval, ts)
    sub = head(dyn1)
    must_close = (
        strict_p
        if al_truthy(strict_p)
        else al_or(
            xa_gtyp_any_typed_pid_p(all, sub),
            lambda: (xa_gtyp_type_has_eff_p(all) if (not al_truthy(xa_gtyp_any_neg_p(all, sub))) else None)
        )
    )
    if (not al_truthy(must_close)):
        return cons(xa_gtyp_vecset_widen(t0, tval, ["g", "vec", [None]], sub), dyn1)
    else:
        jr = xa_gtyp_join_list(all, dyn1, strict_p)
        jt = head(jr)
        dyn2 = tail(jr)
        el = (
            xa_gtyp_mk_or(xa_gtyp_resolve_list(all, head(dyn2), None))
            if ((jt is None) or al_equal(jt, "__het__") or al_truthy(xa_gtyp_ja_p(jt)))
            else jt
        )
        return cons(["g", "vec", [el]], dyn2)

# Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
# for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
# obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
def xa_gtyp_vecref_het_dyn(lits, state, dyn1):
    sub = head(dyn1)
    if (not pairp(lits)):
        return cons(None, dyn1)
    elif ((al_truthy(state[10]) and
            (xa_gtyp_any_tp_p(lits, sub) is None) and
            (xa_gtyp_any_nil_p(lits, sub) is None)) or
        al_truthy(xa_gtyp_any_typed_pid_p(lits, sub)) or
        al_truthy(xa_gtyp_strict_any_nt_p(lits, sub)) or
        ((not al_truthy(xa_gtyp_any_neg_p(lits, sub))) and al_truthy(xa_gtyp_type_has_eff_p(lits)))):
        jr = xa_gtyp_join_list(lits, dyn1, state[10])
        jt = head(jr)
        dyn2 = tail(jr)
        el = (
            xa_gtyp_mk_or(xa_gtyp_resolve_list(lits, head(dyn2), None))
            if ((jt is None) or al_equal(jt, "__het__") or al_truthy(xa_gtyp_ja_p(jt)))
            else jt
        )
        return cons(el, dyn2)
    else:
        return cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(lits, sub, None)), dyn1)

# Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
# type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
# effects without negative obligations, or typed pids) closes to the union of the header and all field types.
def xa_gtyp_vecref_nom_dyn(hn, t0, idx, state, dyn1):
    st0 = state[3]
    nm = (al_sub(t0, 7, al_len(t0)) if (stringp(t0) and al_truthy(xa_typ_is_struct_p(t0))) else (nth(1, t0) if (pairp(t0) and
        al_equal(head(t0), "g") and
        (not al_truthy(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))) and
        (xa_gtrec_name_p(nth(1, t0)) is None)) else None))
    tm = (None if (nm is None) else xa_sb_get_val((" ?typmeta:" + nm), st0))
    if (tm is None):
        return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))
    else:
        hdr_ty = ("i64" if al_truthy(nth(3, tm)) else "sym")
        if (numberp(idx) and (not f64p(idx)) and al_equal(idx, 0)):
            return cons(hdr_ty, dyn1)
        else:
            tmap = (xa_ta_bind_submap(nth(1, tm), nth(2, t0), None) if pairp(t0) else xa_gtyp_tm_own_tmap(tm))
            rawts = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(nth(3, tm)) else nth(2, tm))
            ftys = xa_gtyp_raw_list(rawts, tmap, st0, None)
            all = cons(hdr_ty, ftys)
            sub = head(dyn1)
            if (al_truthy(state[10]) or
                al_truthy(xa_gtyp_any_typed_pid_p(all, sub)) or
                ((not al_truthy(xa_gtyp_any_neg_p(all, sub))) and al_truthy(xa_gtyp_type_has_eff_p(all)))):
                return cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(all, sub, None)), dyn1)
            else:
                return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))

# True when any type term in `ts` contains a rigid type parameter `("tp" ...)`.
def xa_gtyp_any_tp_p(ts, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_type_has_tp_p(head(ts), subst)):
        return True
    else:
        return xa_gtyp_any_tp_p(tail(ts), subst)

# True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`).
def xa_gtyp_nom_struct_or_adt_p(t0):
    return al_or(
        (xa_typ_is_struct_p(t0) if stringp(t0) else None),
        lambda: (
            pairp(t0) and
            (
                al_equal(head(t0), "g") and
                (
                    al_bool((not al_truthy(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")))) and
                    al_bool((xa_gtrec_name_p(nth(1, t0)) is None))
                )
            )
        )
    )

# Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
# typed-pid/effect slots decay to `any`.
def xa_gtyp_close_or_join(ts, state, dyn):
    jr = xa_gtyp_join_list(ts, dyn, state[10])
    jt = head(jr)
    dyn2 = tail(jr)
    el = (
        xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, head(dyn2), None))
        if ((jt is None) or al_equal(jt, "__het__") or al_truthy(xa_gtyp_ja_p(jt)))
        else jt
    )
    return cons(el, dyn2)

# Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
# holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
def xa_gtyp_adt_const_slot(vars, idx, tmap, st0, state, dyn1):
    nt = xa_gtyp_adt_held_slots(vars, idx, tmap, st0, None)
    if (nt is None):
        return cons(("__unk__" if al_truthy(state[10]) else None), dyn1)
    elif (al_truthy(state[10]) or
        al_truthy(xa_gtyp_type_has_eff_p(nt)) or
        al_truthy(xa_gtyp_any_typed_pid_p(nt, head(dyn1))) or
        al_truthy(xa_gtyp_any_neg_p(nt, head(dyn1)))):
        return cons((head(nt) if (tail(nt) is None) else xa_gtyp_mk_or(nt)), dyn1)
    else:
        return cons(xa_gtyp_adt_slot_type(vars, idx, tmap, st0), dyn1)

# Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
# any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
def xa_gtyp_hlist_elem(lits, state, dyn):
    sub = head(dyn)
    if (pairp(lits) and
        (al_truthy(state[10]) or
            al_truthy(xa_gtyp_any_typed_pid_p(lits, sub)) or
            ((not al_truthy(xa_gtyp_any_neg_p(lits, sub))) and al_truthy(xa_gtyp_type_has_eff_p(lits))))):
        return xa_gtyp_close_or_join(lits, state, dyn)
    else:
        return cons(None, dyn)

# Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`.
def xa_gtyp_pair_spine(t0, subst, acc):
    d = xa_gtyp_deref(t0, subst)
    if (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "pair") and
        al_equal(xa_list_len(nth(2, d)), 2)):
        return xa_gtyp_pair_spine(nth(1, nth(2, d)), subst, cons(nth(0, nth(2, d)), acc))
    else:
        return cons(reverse(acc), d)

# Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`.
def xa_gtyp_pair_nth_step(cur, idx, state, dyn):
    d = xa_gtyp_deref(cur, head(dyn))
    if al_equal(d, "nil"):
        return cons("nil", dyn)
    elif (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "pair") and
        al_equal(xa_list_len(nth(2, d)), 2)):
        if al_num_eq(idx, 0):
            return cons(xa_gtyp_resolve_eval(nth(0, nth(2, d)), head(dyn), None), dyn)
        else:
            return xa_gtyp_pair_nth_step(nth(1, nth(2, d)), (idx - 1), state, dyn)
    elif (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "list") and
        al_equal(xa_list_len(nth(2, d)), 1)):
        return cons(xa_gtyp_resolve_eval(head(nth(2, d)), head(dyn), None), dyn)
    elif (pairp(d) and al_equal(head(d), "h") and al_equal(nth(1, d), "list")):
        return xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn)
    elif al_equal(xa_gtyp_tp_ref_kind(d), "pair"):
        return cons((xa_gtyp_tp_elem(d, "#e") if al_truthy(state[10]) else None), dyn)
    else:
        return cons(None, dyn)

# Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown).
def xa_gtyp_pair_elems(t0, state, subst):
    sp = xa_gtyp_pair_spine(t0, subst, None)
    es = head(sp)
    tl = tail(sp)
    if al_equal(tl, "nil"):
        return es
    elif (pairp(tl) and
        al_equal(head(tl), "g") and
        al_equal(nth(1, tl), "list") and
        al_equal(xa_list_len(nth(2, tl)), 1)):
        return xa_append_fast(es, [head(nth(2, tl))])
    elif (pairp(tl) and
        al_equal(head(tl), "h") and
        al_equal(nth(1, tl), "list") and
        pairp(xa_nth_safe(2, tl))):
        return xa_append_fast(es, xa_nth_safe(2, tl))
    elif al_equal(xa_gtyp_tp_ref_kind(tl), "pair"):
        if al_truthy(state[10]):
            return xa_append_fast(es, [xa_gtyp_tp_elem(tl, "#e")])
        else:
            return None
    else:
        return None

# Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
# dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
def xa_gtyp_pair_nth(idx, t0, state, dyn):
    if (numberp(idx) and (not f64p(idx)) and (idx >= 0)):
        return xa_gtyp_pair_nth_step(t0, idx, state, dyn)
    else:
        all = xa_gtyp_pair_elems(t0, state, head(dyn))
        if (pairp(all) and
            (al_truthy(state[10]) or
                al_truthy(xa_gtyp_any_typed_pid_p(all, head(dyn))) or
                ((not al_truthy(xa_gtyp_any_neg_p(all, head(dyn)))) and al_truthy(xa_gtyp_type_has_eff_p(all))))):
            return xa_gtyp_close_or_join(all, state, dyn)
        else:
            return cons(None, dyn)

# Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
# proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
def xa_gtyp_reverse_pair(t0, state, dyn):
    sub = head(dyn)
    sp = xa_gtyp_pair_spine(t0, sub, None)
    es = head(sp)
    tl = tail(sp)
    if (al_equal(tl, "nil") and pairp(es) and (tail(es) is None)):
        return cons(t0, dyn)
    else:
        all = xa_gtyp_pair_elems(t0, state, sub)
        if (all is None):
            return cons(None, dyn)
        else:
            jr = xa_gtyp_join_list(all, dyn, state[10])
            jt = head(jr)
            dyn1 = tail(jr)
            if al_equal(jt, "__het__"):
                if (al_truthy(state[10]) or
                    al_truthy(xa_gtyp_any_typed_pid_p(all, head(dyn1))) or
                    ((not al_truthy(xa_gtyp_any_neg_p(all, head(dyn1)))) and al_truthy(xa_gtyp_type_has_eff_p(all)))):
                    return cons(["g", "list", [xa_gtyp_mk_or(xa_gtyp_resolve_list(all, head(dyn1), None))]], dyn1)
                else:
                    return cons(xa_gtyp_mk_het_list(all, head(dyn1)), dyn1)
            elif (jt is None):
                return cons("list", dyn1)
            else:
                return cons(["g", "list", [jt]], dyn1)

# Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`.
def xa_gtyp_seq_list_elem(t1, state, dyn):
    uw = xa_gtyp_unwrap_opt_loop(t1, head(dyn), None)
    d = head(uw)
    if (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "list") and
        al_equal(xa_list_len(nth(2, d)), 1)):
        return cons(xa_gtyp_resolve_eval(head(nth(2, d)), head(dyn), None), dyn)
    elif (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "pair") and
        al_equal(xa_list_len(nth(2, d)), 2)):
        all = xa_gtyp_pair_elems(d, state, head(dyn))
        if pairp(all):
            return xa_gtyp_close_or_join(all, state, dyn)
        else:
            return cons(None, dyn)
    elif (pairp(d) and al_equal(head(d), "h") and al_equal(nth(1, d), "list")):
        return xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn)
    else:
        return cons(None, dyn)

# Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
# `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
# rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
def xa_gtyp_eval_assoc_member(hn, t1, state, dyn):
    if al_equal(t1, "nil"):
        return cons("nil", dyn)
    elif (pairp(t1) and al_equal(head(t1), "tp")):
        if al_equal(xa_gtyp_tp_ref_kind(t1), "nil"):
            return cons("nil", dyn)
        elif al_equal(hn, "assoc"):
            return xa_gtyp_vecref_neg_chk(
                hn,
                t1,
                None,
                state,
                cons((xa_gtyp_mk_opt(xa_gtyp_tp_elem(t1, "#0")) if al_truthy(state[10]) else None), dyn)
            )
        else:
            return xa_gtyp_vecref_neg_chk(
                hn,
                t1,
                None,
                state,
                cons((xa_gtyp_mk_opt(xa_gtyp_tp_derived(t1, "#m", "pair")) if al_truthy(state[10]) else None), dyn)
            )
    else:
        er = xa_gtyp_seq_list_elem(t1, state, dyn)
        el = head(er)
        dyn1 = tail(er)
        sub = head(dyn1)
        if (el is None):
            return None
        elif al_equal(hn, "assoc"):
            if (al_truthy(state[10]) or al_truthy(xa_gtyp_type_has_typed_pid_p(el, sub))):
                return cons(xa_gtyp_mk_opt(el), dyn1)
            else:
                return None
        elif (al_truthy(xa_gtyp_type_has_typed_pid_p(el, sub)) or
            al_truthy(xa_gtyp_strict_keep_val_p(el, sub)) or
            (al_truthy(state[10]) and al_truthy(xa_gtyp_type_has_tp_p(el, sub)))):
            return cons(["g", "list", [el]], dyn1)
        else:
            return None

# Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
# `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
def xa_gtyp_tuple_getor_dyn(hn, t0, ts, tdef, state, dyn1):
    all = cons(tdef, ts)
    sub = head(dyn1)
    if (al_truthy(state[10]) or
        al_truthy(xa_gtyp_any_typed_pid_p(all, sub)) or
        ((not al_truthy(xa_gtyp_any_neg_p(all, sub))) and al_truthy(xa_gtyp_type_has_eff_p(all)))):
        return xa_gtyp_close_or_join(all, state, dyn1)
    else:
        _k = xa_gtyp_neg_kept_chk(hn, [t0, tdef], None, state, sub)
        return cons(None, dyn1)

# Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
# disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
# (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
# `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
def xa_gtyp_xatry_ret(ft, state, subst):
    d = xa_gtyp_deref(ft, subst)
    if (al_truthy(state[10]) and pairp(d) and al_equal(head(d), "fn")):
        r = xa_gtyp_deref(nth(2, d), subst)
        if (r is None):
            return "vec"
        elif al_equal(r, "__err__"):
            return ["g", "tuple", ["sym:err", "str"]]
        else:
            rr = xa_gtyp_resolve_eval(nth(2, d), subst, None)
            return xa_gtyp_mk_or([["g", "tuple", ["sym:ok", rr]], ["g", "tuple", ["sym:err", "str"]]])
    else:
        return "vec"

# Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
# `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
def xa_gtyp_cont_at_12(val, fr, rem, state, dyn):
    dyn1 = xa_gtyp_chk_any_args(fr[3], [val], state, dyn)
    rt = (xa_gtyp_xatry_ret(val, state, head(dyn1)) if al_equal(fr[3], "xa-try") else fr[1])
    return xa_gtyp_cont(rt, fr[2], rem, state, dyn1)

# Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`.
def xa_gtyp_hlist_car_res(base, optp, state, dyn):
    r = xa_gtyp_hlist_elem(xa_nth_safe(2, base), state, dyn)
    return cons((None if (head(r) is None) else xa_gtyp_opt_res(head(r), optp, head(tail(r)))), tail(r))

# True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
# (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
def xa_gtyp_hlist_cdr_keep_p(base, state, subst):
    return (
        (
            (
                (al_bool((xa_gtyp_eff_claim_neg_p(base, subst) is None)) if al_truthy(state[10]) else None)
                if al_equal(nth(1, base), "list")
                else None
            )
            if al_equal(head(base), "h")
            else None
        )
        if pairp(base)
        else None
    )

# Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
# protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
# widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
def xa_gtrec_common_type_close(fields, subst):
    ct = xa_gtrec_common_type_loop(tail(fields), subst, xa_gtyp_resolve_eval(nth(2, head(fields)), subst, None))
    if (not (ct is None)):
        return ct
    else:
        ftys = xa_gtrec_field_types(fields, None)
        if (al_truthy(xa_gtyp_any_typed_pid_p(ftys, subst)) or
            al_truthy(xa_gtyp_strict_any_keep_p(ftys, subst))):
            return xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, subst, None))
        else:
            return None

# Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`.
def xa_gtrec_common_type_loop(fields, subst, acc):
    if (fields is None):
        return acc
    elif al_equal(xa_gtyp_resolve_eval(nth(2, head(fields)), subst, None), acc):
        return xa_gtrec_common_type_loop(tail(fields), subst, acc)
    else:
        return None

# Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
# for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
def xa_gtyp_vecset_het_arm(hn, t0, t1, tval, state, dyn):
    dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1], ["i64"], state, dyn)
    lits = (xa_nth_safe(2, t0) if (pairp(t0) and al_equal(head(t0), "h")) else None)
    sub = head(dyn2)
    if (pairp(lits) and
        (al_truthy(state[10]) or al_truthy(xa_gtyp_any_typed_pid_p(cons(tval, lits), sub)))):
        return xa_gtyp_vecset_tuple_dyn(t0, lits, tval, state, dyn2)
    else:
        return cons(xa_gtyp_vecset_widen(t0, tval, "vec", sub), dyn2)

# Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type.
def xa_gtyp_eval_vecref_or(hn, ms, t0, idx, args_orig, arg_vals, env, state, dyn):
    _nc = xa_gtyp_vecref_neg_chk(hn, t0, idx, state, cons(None, dyn))
    return xa_gtyp_eval_vecref_or_loop(hn, ms, args_orig, arg_vals, env, state, dyn, None)

# Worker of `xa-gtyp-eval-vecref-or`.
def xa_gtyp_eval_vecref_or_loop(hn, ms, args_orig, arg_vals, env, state, dyn, acc):
    if (ms is None):
        return xa_mty_join_all(reverse(acc), None, dyn)
    else:
        r = xa_gtyp_eval_vecref(hn, args_orig, cons(head(ms), tail(arg_vals)), env, state, dyn)
        return xa_gtyp_eval_vecref_or_loop(hn, tail(ms), args_orig, arg_vals, env, state, tail(r), cons(head(r), acc))

# Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results.
def xa_gtyp_eval_vecset_or(hn, ms, args_orig, arg_vals, state, dyn):
    return xa_gtyp_eval_vecset_or_loop(hn, ms, args_orig, arg_vals, state, dyn, None)

# Worker of `xa-gtyp-eval-vecset-or`.
def xa_gtyp_eval_vecset_or_loop(hn, ms, args_orig, arg_vals, state, dyn, acc):
    if (ms is None):
        return xa_mty_join_all(reverse(acc), None, dyn)
    else:
        r = xa_gtyp_eval_vecset(hn, args_orig, cons(head(ms), tail(arg_vals)), state, dyn)
        return xa_gtyp_eval_vecset_or_loop(hn, tail(ms), args_orig, arg_vals, state, tail(r), cons(head(r), acc))

# Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join.
def xa_gtyp_eval_vecref_tuple(hn, idx, ts, arg_vals, state, dyn):
    dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
    n = xa_list_len(ts)
    if (numberp(idx) and (not f64p(idx))):
        ridx = ((n + idx) if (idx < 0) else idx)
        if ((ridx < 0) or (ridx >= n)):
            raise RuntimeError(("Type error in " + (state[0] + (": tuple index " + (str(idx) + (" out of bounds for " + (str(n) + "-tuple")))))))
        else:
            return cons(xa_gtyp_resolve_eval(nth(ridx, ts), head(dyn1), None), dyn1)
    else:
        jr = xa_gtyp_join_list(ts, dyn1, state[10])
        if (al_equal(head(jr), "__het__") and
            (al_truthy(state[10]) or
                al_truthy(xa_gtyp_type_has_eff_p(ts)) or
                al_truthy(xa_gtyp_any_neg_p(ts, head(tail(jr)))) or
                al_truthy(xa_gtyp_any_typed_pid_p(ts, head(tail(jr)))))):
            return cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, head(tail(jr)), None)), tail(jr))
        else:
            return cons(
                (
                    xa_gtyp_mk_ja(xa_gtyp_resolve_list(ts, head(tail(jr)), None))
                    if al_equal(head(jr), "__het__")
                    else head(jr)
                ),
                tail(jr)
            )

# Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update.
def xa_gtyp_eval_vecset_tuple(hn, t0, idx, t1, tval, state, dyn):
    dyn1 = xa_gtyp_chk_arg_pairs(hn, [t1], ["i64"], state, dyn)
    ts = nth(2, t0)
    n = xa_list_len(ts)
    if (numberp(idx) and (not f64p(idx))):
        ridx = ((n + idx) if (idx < 0) else idx)
        if ((ridx < 0) or (ridx >= n)):
            raise RuntimeError(("Type error in " + (state[0] + (": tuple index " + (str(idx) + (" out of bounds for " + (str(n) + "-tuple")))))))
        else:
            dyn2 = xa_gtyp_chk_arg_pairs(hn, [tval], [xa_gtyp_bot_exp(tval, nth(ridx, ts), head(dyn1))], state, dyn1)
            return cons(
                xa_gtyp_resolve_eval(
                    ["g", "tuple", xa_gtyp_bot_keep_slots(ts, tval, ridx, 0, head(dyn2), None)],
                    head(dyn2),
                    None
                ),
                dyn2
            )
    else:
        fr = xa_gtyp_fits_all_slots(ts, tval, dyn1)
        if al_truthy(head(fr)):
            return cons(
                xa_gtyp_resolve_eval(
                    ["g", "tuple", xa_gtyp_bot_keep_slots(ts, tval, None, 0, head(tail(fr)), None)],
                    head(tail(fr)),
                    None
                ),
                tail(fr)
            )
        else:
            return xa_gtyp_vecset_tuple_dyn(t0, ts, tval, state, dyn1)

# Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil.
def xa_gtyp_quoted_struct_tag(q):
    if (pairp(q) and
        al_equal(head(q), sym("quote")) and
        pairp(tail(q)) and
        (tail(tail(q)) is None) and
        symbolp(nth(1, q))):
        qs = string_downcase(str(nth(1, q)))
        if ((al_len(qs) >= 10) and al_equal(al_sub(qs, 0, 9), "__struct_")):
            return al_sub(qs, 9, al_len(qs))
        else:
            return None
    else:
        return None

# Extracts the lowercase symbol name from `(quote <sym>)`, or nil.
def xa_gtyp_quoted_sym_tag(q):
    if (pairp(q) and
        al_equal(head(q), sym("quote")) and
        pairp(tail(q)) and
        (tail(tail(q)) is None) and
        symbolp(nth(1, q)) and
        (not (nth(1, q) is None))):
        return string_downcase(str(nth(1, q)))
    else:
        return None

# Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil.
def xa_gtyp_slot0_var(e, env, state):
    if (pairp(e) and
        symbolp(head(e)) and
        al_truthy((
            lambda bn:
                (
                    xa_gtyp_unshadowed_bi_p(str(head(e)), env, state)
                    if (al_equal(bn, "vec-ref") or al_equal(bn, "at"))
                    else None
                )
        )(xa_bi_name(str(head(e))))) and
        al_equal(xa_list_len(tail(e)), 2) and
        symbolp(nth(1, e)) and
        (not (nth(1, e) is None)) and
        al_equal(nth(2, e), 0)):
        return cons(str(nth(1, e)), al_equal(xa_bi_name(str(head(e))), "vec-ref"))
    else:
        return None

# True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`.
def xa_gtyp_tuple_tag_may_p(m, tag, subst):
    d = xa_gtyp_deref(m, subst)
    if (pairp(d) and al_equal(head(d), "g") and al_equal(nth(1, d), "tuple") and pairp(nth(2, d))):
        s0 = xa_gtyp_deref(head(nth(2, d)), subst)
        if al_truthy(xa_sym_lit_p(s0)):
            return al_equal(xa_sym_lit_name(s0), tag)
        else:
            return True
    else:
        return True

# Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`.
def xa_gtyp_narrow_tuple_tag_ms(ms, tag, subst, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtyp_narrow_tuple_tag_ms(tail(ms), tag, subst, (cons(head(ms), acc) if al_truthy(xa_gtyp_tuple_tag_may_p(head(ms), tag, subst)) else acc))

# Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
# or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
# indexes lists and pairs that can carry a struct tag symbol at index 0.
def xa_gtyp_narrow_struct_tag_env(c, mset, env, state, dyn):
    if (pairp(c) and
        symbolp(head(c)) and
        al_equal(xa_list_len(tail(c)), 2) and
        al_truthy((
            lambda rhn:
                (xa_gtyp_unshadowed_bi_p(rhn, env, state) if al_equal(xa_bi_name(rhn), "eq") else None)
        )(str(head(c))))):
        a = nth(1, c)
        b = nth(2, c)
        va = xa_gtyp_slot0_var(a, env, state)
        vb = (xa_gtyp_slot0_var(b, env, state) if (va is None) else None)
        vpr = (va if (not (va is None)) else vb)
        vn = (head(vpr) if pairp(vpr) else None)
        is_vr = (tail(vpr) if pairp(vpr) else None)
        qexpr = (b if (not (va is None)) else a)
        stag = (xa_gtyp_quoted_struct_tag(qexpr) if ((not (vn is None)) and al_truthy(is_vr)) else None)
        qsym = (None if ((vn is None) or (not (stag is None))) else xa_gtyp_quoted_sym_tag(qexpr))
        if ((vn is None) or ((stag is None) and (qsym is None)) or al_truthy(xa_sb_has_p(vn, mset))):
            return env
        else:
            hit = xa_avl_get(vn, head(env))
            if (hit is None):
                return env
            else:
                cur = xa_gtyp_deref_raw(tail(hit), head(dyn))
                if (xa_gtyp_or_p(cur) is None):
                    return env
                elif (not (stag is None)):
                    sres = xa_gtyp_narrow_struct_type(stag, cur, True, True, True, head(dyn), state[3])
                    if (sres is None):
                        return env
                    else:
                        return xa_gtyp_env_put(vn, tail(sres), env)
                else:
                    ms = nth(1, cur)
                    kept = xa_gtyp_narrow_tuple_tag_ms(ms, qsym, head(dyn), None)
                    if (pairp(kept) and (xa_list_len(kept) < xa_list_len(ms))):
                        return xa_gtyp_env_put(vn, (head(kept) if (tail(kept) is None) else xa_gtyp_mk_or(kept)), env)
                    else:
                        return env
    else:
        return env

