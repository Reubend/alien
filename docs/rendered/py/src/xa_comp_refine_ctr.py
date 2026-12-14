# [Alien pure view (python) | 94 fns, 0 structs | 0 effectful]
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

# True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
# compound linear length expression headed by `+`, `-` or `*`.
def xa_ref_len_idx_p(x):
    return (
        True
        if (numberp(x) and (not f64p(x)))
        else (
            True
            if (symbolp(x) and (not (x is None)))
            else (
                (
                    (
                        (xa_str_in(str(head(x)), "+", "-", "*") if (not (head(x) is None)) else None)
                        if symbolp(head(x))
                        else None
                    )
                    if al_truthy(xa_asm_proper_list_p(x))
                    else None
                )
                if pairp(x)
                else None
            )
        )
    )

# Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
# `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
# `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
# other type, including a head the unit declares itself.
def xa_ref_ctr_parts(rawt, tnames):
    if (pairp(rawt) and
        al_truthy(xa_asm_proper_list_p(rawt)) and
        symbolp(head(rawt)) and
        (not (head(rawt) is None))):
        h = xa_ref_low(head(rawt))
        n = xa_list_len(rawt)
        if (not (xa_sb_has_p(h, tnames) is None)):
            return None
        elif (al_equal(n, 2) and al_truthy(xa_str_in(h, "list", "vec", "pvec"))):
            return [h, None, nth(1, rawt)]
        elif (al_equal(n, 2) and al_truthy(xa_str_in(h, "vector", "&vec"))):
            return ["vec", None, nth(1, rawt)]
        elif (al_equal(n, 3) and
            al_truthy(xa_str_in(h, "vec", "vector", "&vec")) and
            al_truthy(xa_ref_len_idx_p(nth(2, rawt)))):
            return ["vec", None, nth(1, rawt)]
        elif (al_equal(n, 3) and al_truthy(xa_str_in(h, "map", "&map"))):
            return ["map", nth(1, rawt), nth(2, rawt)]
        elif (al_equal(n, 2) and al_equal(h, "!vec")):
            return ["uniq", None, nth(1, rawt)]
        elif (al_equal(n, 3) and al_equal(h, "!vec") and al_truthy(xa_ref_len_idx_p(nth(2, rawt)))):
            return ["uniq", None, nth(1, rawt)]
        elif (al_equal(n, 3) and al_equal(h, "!map")):
            return ["uniq", nth(1, rawt), nth(2, rawt)]
        else:
            return None
    else:
        return None

# True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
# not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
def xa_ref_talias_target_p(tgt, tnames):
    return (
        (
            True
            if (not (xa_ref_ctr_parts(tgt, tnames) is None))
            else (
                True
                if (symbolp(tgt) and (not (tgt is None)) and (not al_eq(tgt, True)))
                else (
                    (
                        (xa_rec_sym_is_p(head(tgt), "?") if al_equal(xa_list_len(tgt), 2) else None)
                        if al_truthy(xa_asm_proper_list_p(tgt))
                        else None
                    )
                    if pairp(tgt)
                    else None
                )
            )
        )
        if (xa_bor_type_p(tgt) is None)
        else None
    )

# Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts.
def xa_ref_ctr_alias_entry(f, tnames, acc):
    if (pairp(f) and
        symbolp(head(f)) and
        al_equal(xa_ref_low(head(f)), "type") and
        al_truthy(xa_asm_proper_list_p(f)) and
        al_equal(xa_list_len(f), 3) and
        symbolp(nth(1, f)) and
        (not (nth(1, f) is None)) and
        al_truthy(xa_ref_talias_target_p(nth(2, f), tnames))):
        return xa_avl_put(xa_ref_low(nth(1, f)), nth(2, f), acc)
    else:
        return acc

# Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
# name carries the element refinement of its target.
def xa_ref_collect_ctr_aliases(forms, tnames, acc):
    if (forms is None):
        return acc
    else:
        return xa_ref_collect_ctr_aliases(tail(forms), tnames, xa_ref_ctr_alias_entry(head(forms), tnames, acc))

# True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
# path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
# reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
# `(type P (vec (i64 p (> p 0))))` names no alias.
def xa_ref_ctr_acyclic_p(nm, ctab, ratab, tnames):
    return xa_ref_ctr_acyc_walk([cons(0, string_to_symbol(nm))], ctab, ratab, tnames, None, 0)

# Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
# `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
# `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
# so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
# fails closed instead of dropping the alias's element checks.
def xa_ref_ctr_acyc_walk(stk, ctab, ratab, tnames, st, n):
    if (stk is None):
        return True
    elif (n > 65536):
        raise RuntimeError("Type error: container type alias expansion too large to check for cycles")
    elif al_equal(head(head(stk)), 1):
        return xa_ref_ctr_acyc_walk(tail(stk), ctab, ratab, tnames, xa_avl_put(tail(head(stk)), 2, st), (n + 1))
    else:
        return xa_ref_ctr_acyc_type(head(xa_ref_unwrap_opt(tail(head(stk)), 0)), tail(stk), ctab, ratab, tnames, st, (n + 1))

# One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
# name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
# the types inside it (`xa-ref-type-kids`).
def xa_ref_ctr_acyc_type(u, rem, ctab, ratab, tnames, st, n):
    nm = (xa_ref_low(u) if (symbolp(u) and (not (u is None))) else "")
    tgt = (None if al_equal(nm, "") else (xa_sb_get_val(nm, ctab) if (not (xa_sb_get_val(nm, ctab) is None)) else xa_rec_refine_target(u, ratab)))
    s = (None if (tgt is None) else xa_sb_get_val(nm, st))
    if al_equal(s, 1):
        return None
    elif al_equal(s, 2):
        return xa_ref_ctr_acyc_walk(rem, ctab, ratab, tnames, st, n)
    elif (not (tgt is None)):
        return xa_ref_ctr_acyc_walk(cons(cons(0, tgt), cons(cons(1, nm), rem)), ctab, ratab, tnames, xa_avl_put(nm, 1, st), n)
    else:
        return xa_ref_ctr_acyc_walk(xa_ref_ctr_acyc_push(xa_ref_type_kids(u, tnames), rem), ctab, ratab, tnames, st, n)

# Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item.
def xa_ref_ctr_acyc_push(ts, stk):
    if (ts is None):
        return stk
    else:
        return xa_ref_ctr_acyc_push(tail(ts), cons(cons(0, head(ts)), stk))

# Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
# type-alias expander to reject with its own diagnostic.
def xa_ref_ctr_prune(names, ctab, ratab, tnames, acc):
    if (names is None):
        return acc
    else:
        return xa_ref_ctr_prune(tail(names), ctab, ratab, tnames, (
            xa_avl_put(head(names), xa_sb_get_val(head(names), ctab), acc)
            if al_truthy(xa_ref_ctr_acyclic_p(head(names), ctab, ratab, tnames))
            else acc
        ))

# The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
# field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
# (`xa-ref-ctr-elems`); nil for any other type.
def xa_ref_type_kids(u, tnames):
    if al_truthy(xa_rec_type_p(u)):
        return xa_ref_rec_leaves([u], None)
    else:
        return xa_ref_ctr_elems(u, tnames)

# The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
# and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
def xa_ref_spec_leaves(stk, tnames, acc):
    if (stk is None):
        return acc
    else:
        u = head(xa_ref_unwrap_opt(head(stk), 0))
        ks = xa_ref_type_kids(u, tnames)
        if (ks is None):
            return xa_ref_spec_leaves(tail(stk), tnames, cons(u, acc))
        else:
            return xa_ref_spec_leaves(xa_append_fast(ks, tail(stk)), tnames, acc)

# Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
# and the reserved `__xa_` namespace keeps user code from capturing it.
def xa_ref_el_var():
    return sym("__xa_re")

# `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
# unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
# `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
def xa_ref_el_lam(etype, rtab, tnames, tpset, ctx):
    if (etype is None):
        return None
    else:
        r = xa_ref_type_pred(etype, xa_ref_el_var(), rtab, tnames, tpset, ctx)
        if (r is None):
            return None
        else:
            return [sym("lambda"), [[xa_ref_el_var(), sym("any")]], tail(r)]

# Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
# linear value outside its single owner, so it fails closed rather than dropping the predicate.
def xa_ref_ctr_uniq_chk(lk, lv, ctx):
    if ((lk is None) and (lv is None)):
        return True
    else:
        raise RuntimeError(("Type error: refined element type in a unique container is not supported in " + (ctx + "; use (vec T) / (map K V)")))

# All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
# tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
# key) type is refined.
def xa_ref_ctr_pred(parts, to, rtab, tnames, tpset, ctx):
    kind = nth(0, parts)
    lk = xa_ref_el_lam(nth(1, parts), rtab, tnames, tpset, ctx)
    lv = xa_ref_el_lam(nth(2, parts), rtab, tnames, tpset, ctx)
    if al_equal(kind, "uniq"):
        _u = xa_ref_ctr_uniq_chk(lk, lv, ctx)
        return None
    elif ((lk is None) and (lv is None)):
        return None
    elif al_equal(kind, "list"):
        return [sym("__xa_ref_all_list"), to, lv]
    elif al_equal(kind, "vec"):
        return [sym("__xa_ref_all_vec"), to, lv, 0, [sym("__xa_b_len"), to]]
    elif al_equal(kind, "pvec"):
        return [sym("__xa_ref_all_pvec"), to, lv]
    else:
        return [sym("__xa_ref_all_map"), to, [sym("__xa_b_map-keys"), to], lk, lv]

# `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
# element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
def xa_ref_ctr_type_pred(rawt, to, rtab, tnames, tpset, ctx):
    parts = xa_ref_ctr_parts(rawt, tnames)
    if (parts is None):
        return None
    else:
        p = xa_ref_ctr_pred(parts, to, rtab, tnames, tpset, ctx)
        if (p is None):
            return None
        else:
            return cons(xa_rec_strip_ref(rawt, tnames, tpset), p)

# `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
# `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
# the recursion through `xa-ref-type-pred` is finite.
def xa_ref_ctr_alias_pred(rawt, to, rtab, tnames, tpset, ctx):
    tgt = xa_sb_get_val(xa_ref_low(rawt), xa_sb_get_val(" ?ctralias", rtab))
    if (tgt is None):
        return None
    else:
        r = xa_ref_type_pred(tgt, to, rtab, tnames, tpset, ctx)
        if (r is None):
            return None
        else:
            return cons(rawt, tail(r))

# Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
# bounded by 32 hops; `t0` itself when it is no alias.
def xa_ref_ctab_final(t0, rtab, n):
    t1 = head(xa_ref_unwrap_opt(t0, 0))
    if (symbolp(t1) and (not (t1 is None)) and (n < 32)):
        tgt = xa_sb_get_val(xa_ref_low(t1), xa_sb_get_val(" ?ctralias", rtab))
        if (tgt is None):
            return t1
        else:
            return xa_ref_ctab_final(tgt, rtab, (n + 1))
    else:
        return t1

# Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
# any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
def xa_ref_ctr_strip(rawt, tnames, tpset):
    return cons(head(rawt), xa_ref_ctr_strip_items(tail(rawt), tnames, tpset, None))

# Strips each type argument of a container annotation.
def xa_ref_ctr_strip_items(xs, tnames, tpset, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_ref_ctr_strip_items(tail(xs), tnames, tpset, cons(xa_rec_strip_ref(head(xs), tnames, tpset), acc))

# True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
# record fields), the shallow signal that an inline element refinement may be present.
def xa_ref_ctr_scan_p(typ):
    return xa_ref_ctr_scan_loop([cons(typ, None)], 0)

# Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`.
def xa_ref_ctr_scan_loop(stk, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        x = head(head(stk))
        inel = tail(head(stk))
        rem = tail(stk)
        parts = xa_ref_ctr_parts(x, None)
        if (not (parts is None)):
            return xa_ref_ctr_scan_loop(cons(cons(nth(2, parts), True), cons(cons(nth(1, parts), True), rem)), (n + 1))
        elif ((xa_asm_proper_list_p(x) if pairp(x) else None) is None):
            return xa_ref_ctr_scan_loop(rem, (n + 1))
        elif (al_equal(xa_list_len(x), 2) and al_truthy(xa_rec_sym_is_p(head(x), "?"))):
            return xa_ref_ctr_scan_loop(cons(cons(nth(1, x), inel), rem), (n + 1))
        elif al_truthy(xa_rec_type_p(x)):
            return xa_ref_ctr_scan_loop(xa_ref_ctr_scan_rec(tail(x), rem), (n + 1))
        elif (al_truthy(inel) and al_truthy(xa_ref_spec_maybe_p(x))):
            return True
        else:
            return xa_ref_ctr_scan_loop(rem, (n + 1))

# Pushes the field types of a record's items onto the container scan worklist (not as element positions).
def xa_ref_ctr_scan_rec(items, stk):
    if (pairp(items) is None):
        return stk
    elif (pairp(head(items)) and
        al_truthy(xa_asm_proper_list_p(head(items))) and
        (xa_list_len(head(items)) >= 2)):
        return xa_ref_ctr_scan_rec(tail(items), cons(cons(head(reverse(head(items))), None), stk))
    else:
        return xa_ref_ctr_scan_rec(tail(items), stk)

# Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
# mentions outside quoted data.
def xa_ref_ctr_used(stk, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        x = head(stk)
        if (symbolp(head(x)) and al_truthy(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote"))):
            return xa_ref_ctr_used(tail(stk), acc)
        else:
            return xa_ref_ctr_used(cons(head(x), cons(tail(x), tail(stk))), acc)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xa_ref_prefix_p(str(head(stk)), "__xa_ref_all_"))):
        return xa_ref_ctr_used(tail(stk), xa_avl_put(str(head(stk)), True, acc))
    else:
        return xa_ref_ctr_used(tail(stk), acc)

# Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
# `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
# definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
# checks each key and value test that is present.
def xa_ref_ctr_helper(nm):
    if al_equal(nm, "__xa_ref_all_list"):
        return [
            sym("def-"),
            sym("__xa_ref_all_list"),
            [sym("xs"), sym("f")],
            [
                sym("if"),
                [sym("__xa_b_pairp"), sym("xs")],
                [
                    sym("if"),
                    [sym("__xa_b_funcall"), sym("f"), [sym("__xa_b_car"), sym("xs")]],
                    [sym("__xa_ref_all_list"), [sym("__xa_b_cdr"), sym("xs")], sym("f")],
                    None
                ],
                True
            ]
        ]
    elif al_equal(nm, "__xa_ref_all_vec"):
        return [
            sym("def-"),
            sym("__xa_ref_all_vec"),
            [[sym("v"), string_to_symbol("&vec")], sym("f"), sym("i"), sym("n")],
            [
                sym("if"),
                [sym("__xa_b_fx<"), sym("i"), sym("n")],
                [
                    sym("if"),
                    [sym("__xa_b_funcall"), sym("f"), [sym("__xa_b_at"), sym("v"), sym("i")]],
                    [sym("__xa_ref_all_vec"), sym("v"), sym("f"), [sym("__xa_b_fx+"), sym("i"), 1], sym("n")],
                    None
                ],
                True
            ]
        ]
    elif al_equal(nm, "__xa_ref_all_pvec"):
        return [
            sym("def-"),
            sym("__xa_ref_all_pvec"),
            [sym("v"), sym("f")],
            [sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), 0, [sym("xa-pvec-len"), sym("v")]]
        ]
    elif al_equal(nm, "__xa_ref_all_pvec_l"):
        return [
            sym("def-"),
            sym("__xa_ref_all_pvec_l"),
            [sym("v"), sym("f"), sym("i"), sym("n")],
            [
                sym("if"),
                [sym("__xa_b_fx<"), sym("i"), sym("n")],
                [
                    sym("if"),
                    [sym("__xa_b_funcall"), sym("f"), [sym("xa-pvec-ref"), sym("v"), sym("i")]],
                    [sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), [sym("__xa_b_fx+"), sym("i"), 1], sym("n")],
                    None
                ],
                True
            ]
        ]
    else:
        return [
            sym("def-"),
            sym("__xa_ref_all_map"),
            [[sym("m"), string_to_symbol("&map")], sym("ks"), sym("kf"), sym("vf")],
            [
                sym("if"),
                [sym("__xa_b_pairp"), sym("ks")],
                [
                    sym("if"),
                    [
                        sym("if"),
                        [sym("__xa_b_null"), sym("kf")],
                        True,
                        [sym("__xa_b_funcall"), sym("kf"), [sym("__xa_b_car"), sym("ks")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("if"),
                            [sym("__xa_b_null"), sym("vf")],
                            True,
                            [
                                sym("__xa_b_funcall"),
                                sym("vf"),
                                [sym("__xa_b_map-get"), sym("m"), [sym("__xa_b_car"), sym("ks")]]
                            ]
                        ],
                        [sym("__xa_ref_all_map"), sym("m"), [sym("__xa_b_cdr"), sym("ks")], sym("kf"), sym("vf")],
                        None
                    ],
                    None
                ],
                True
            ]
        ]

# True when the unit already defines `nm` at top level (a second desugaring run over its own output).
def xa_ref_defines_p(forms, nm):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        pairp(tail(head(forms))) and
        symbolp(nth(1, head(forms))) and
        al_equal(str(nth(1, head(forms))), nm)):
        return True
    else:
        return xa_ref_defines_p(tail(forms), nm)

# Appends the generated loop of every container kind the rewritten unit references and does not define yet.
def xa_ref_ctr_add_helpers(forms):
    used = xa_ref_ctr_used(forms, None)
    if (used is None):
        return forms
    else:
        return xa_append_fast(
            forms,
            xa_ref_ctr_helpers_for([
                "__xa_ref_all_list",
                "__xa_ref_all_vec",
                "__xa_ref_all_pvec",
                "__xa_ref_all_pvec_l",
                "__xa_ref_all_map"
            ], used, forms, None)
        )

# Helper definitions for the used, not yet defined loop names of `nms`.
def xa_ref_ctr_helpers_for(nms, used, forms, acc):
    if (nms is None):
        return reverse(acc)
    elif (((not (xa_sb_has_p(head(nms), used) is None)) or
            (al_equal(head(nms), "__xa_ref_all_pvec_l") and
                (not (xa_sb_has_p("__xa_ref_all_pvec", used) is None)))) and
        (xa_ref_defines_p(forms, head(nms)) is None)):
        return xa_ref_ctr_helpers_for(tail(nms), used, forms, cons(xa_ref_ctr_helper(head(nms)), acc))
    else:
        return xa_ref_ctr_helpers_for(tail(nms), used, forms, acc)

# Value variable of a generated write check; reserved, so user code can neither bind nor capture it.
def xa_ref_wr_var():
    return sym("__xa_rv")

# Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
# container-alias chains; nil when the type is no container.
def xa_ref_wr_parts(rawt, rtab, tnames):
    return xa_ref_ctr_parts(xa_ref_ctab_final(rawt, rtab, 0), tnames)

# Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
# `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
def xa_ref_wr_bnd(b, let_p):
    if (symbolp(b) and (not (b is None))):
        return cons(b, None)
    elif (pairp(b) is None):
        return None
    elif (pairp(head(b)) and symbolp(head(head(b))) and pairp(tail(head(b)))):
        return cons(head(head(b)), nth(1, head(b)))
    elif (symbolp(head(b)) and al_truthy(let_p)):
        return cons(head(b), None)
    elif (symbolp(head(b)) and pairp(tail(b))):
        return cons(head(b), nth(1, b))
    elif symbolp(head(b)):
        return cons(head(b), None)
    else:
        return None

# Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
# shadows any outer tracked binder of the same name.
def xa_ref_wr_env_add(env, nb):
    if ((nb is None) or (head(nb) is None)):
        return env
    else:
        return xa_avl_put(xa_ref_low(head(nb)), (" ?sh" if (tail(nb) is None) else tail(nb)), env)

# Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form.
def xa_ref_wr_recv(c):
    if (pairp(c) and
        symbolp(head(c)) and
        al_equal(xa_ref_low(head(c)), "progn") and
        pairp(tail(c)) and
        al_truthy(xa_asm_proper_list_p(c))):
        return xa_ref_wr_recv(head(reverse(c)))
    else:
        return c

# One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
# `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
# write check; every other entry goes through `xa-ref-wr-bnd`.
def xa_ref_wr_let_bnd(b, oenv):
    init = (
        xa_ref_wr_recv(nth(1, b))
        if (pairp(b) and symbolp(head(b)) and pairp(tail(b)) and (tail(tail(b)) is None))
        else None
    )
    ty = (xa_sb_get_val(xa_ref_low(init), oenv) if (symbolp(init) and (not (init is None))) else None)
    if ((ty is None) or al_equal(ty, " ?sh")):
        return xa_ref_wr_bnd(b, True)
    else:
        return cons(head(b), ty)

# Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`.
def xa_ref_wr_env_lets(env, bs, oenv):
    if (pairp(bs) is None):
        return env
    else:
        return xa_ref_wr_env_lets(xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(head(bs), oenv)), tail(bs), oenv)

# Extends the scope with every entry of a binding or parameter list.
def xa_ref_wr_env_adds(env, bs, let_p):
    if (pairp(bs) is None):
        return env
    else:
        return xa_ref_wr_env_adds(xa_ref_wr_env_add(env, xa_ref_wr_bnd(head(bs), let_p)), tail(bs), let_p)

# Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
# handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
def xa_ref_wr_env_shadow(stk, env):
    if (stk is None):
        return env
    elif pairp(head(stk)):
        p = head(stk)
        hn = (xa_ref_low(head(p)) if symbolp(head(p)) else "")
        if al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit")):
            return xa_ref_wr_env_shadow(tail(stk), env)
        elif al_equal(hn, "record"):
            return xa_ref_wr_env_shadow(xa_ref_fv_push_rec_items(tail(p), tail(stk)), env)
        elif (al_equal(hn, ":") and al_truthy(xa_asm_proper_list_p(p)) and al_equal(xa_list_len(p), 3)):
            return xa_ref_wr_env_shadow(cons(nth(1, p), tail(stk)), env)
        else:
            return xa_ref_wr_env_shadow(cons(head(p), cons(tail(p), tail(stk))), env)
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xa_ref_wr_env_shadow(tail(stk), xa_avl_put(xa_ref_low(head(stk)), " ?sh", env))
    else:
        return xa_ref_wr_env_shadow(tail(stk), env)

# Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim).
def xa_ref_wr_items(xs, env, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), xs)])
    else:
        return xa_ref_wr_items(tail(xs), env, cons([sym("e"), head(xs), env], acc))

# Plan items of a parallel `let` binding list: each initializer under the outer scope.
def xa_ref_wr_let_items(bs, env, acc):
    if (bs is None):
        return reverse(acc)
    elif (pairp(bs) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), bs)])
    elif (pairp(head(bs)) and
        al_truthy(xa_asm_proper_list_p(head(bs))) and
        al_equal(xa_list_len(head(bs)), 2)):
        return xa_ref_wr_let_items(tail(bs), env, cons([sym("s"), [cons(sym("r"), head(head(bs))), [sym("e"), nth(1, head(bs)), env]]], acc))
    else:
        return xa_ref_wr_let_items(tail(bs), env, cons(cons(sym("r"), head(bs)), acc))

# Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
# returns `(items . body-env)`.
def xa_ref_wr_letstar_items(bs, env, acc):
    if (bs is None):
        return cons(reverse(acc), env)
    elif (pairp(bs) is None):
        return cons(xa_rev_prepend(acc, [cons(sym("tail"), bs)]), env)
    elif (pairp(head(bs)) and
        al_truthy(xa_asm_proper_list_p(head(bs))) and
        al_equal(xa_list_len(head(bs)), 2)):
        return xa_ref_wr_letstar_items(tail(bs), xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(head(bs), env)), cons([sym("s"), [cons(sym("r"), head(head(bs))), [sym("e"), nth(1, head(bs)), env]]], acc))
    else:
        return xa_ref_wr_letstar_items(tail(bs), xa_ref_wr_env_add(env, xa_ref_wr_bnd(head(bs), True)), cons(cons(sym("r"), head(bs)), acc))

# Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
# expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
def xa_ref_wr_clause_items(cls, env, pat_p, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), cls)])
    elif (pairp(head(cls)) and al_truthy(xa_asm_proper_list_p(head(cls)))):
        cenv = (xa_ref_wr_env_shadow([head(head(cls))], env) if al_truthy(pat_p) else env)
        hitem = ([sym("p"), head(head(cls)), env] if al_truthy(pat_p) else cons(sym("r"), head(head(cls))))
        return xa_ref_wr_clause_items(tail(cls), env, pat_p, cons([sym("s"), cons(hitem, xa_ref_wr_items(tail(head(cls)), cenv, None))], acc))
    else:
        return xa_ref_wr_clause_items(tail(cls), env, pat_p, cons(cons(sym("r"), head(cls)), acc))

# Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
# clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
def xa_ref_wr_cond_items(cls, env, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), cls)])
    elif pairp(head(cls)):
        return xa_ref_wr_cond_items(tail(cls), env, cons([sym("s"), xa_ref_wr_items(head(cls), env, None)], acc))
    else:
        return xa_ref_wr_cond_items(tail(cls), env, cons(cons(sym("r"), head(cls)), acc))

# Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
# parameters' scope (a typed refined-container parameter is tracked).
def xa_ref_wr_lam_items(x, env):
    benv = xa_ref_wr_env_adds(env, nth(1, x), None)
    rest = tail(tail(x))
    arrow = (
        pairp(rest) and
        (symbolp(head(rest)) and (al_equal(xa_ref_low(head(rest)), "->") and pairp(tail(rest))))
    )
    return cons(
        cons(sym("r"), head(x)),
        cons(
            cons(sym("r"), nth(1, x)),
            (
                cons(
                    cons(sym("r"), head(rest)),
                    cons(cons(sym("r"), nth(1, rest)), xa_ref_wr_items(tail(tail(rest)), benv, None))
                )
                if al_truthy(arrow)
                else xa_ref_wr_items(rest, benv, None)
            )
        )
    )

# Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk.
def xa_ref_wr_plan_bind(x, hs, env):
    if al_equal(hs, "lambda"):
        return xa_ref_wr_lam_items(x, env)
    elif al_truthy(xa_str_in(hs, "let", "par-let")):
        return cons(
            cons(sym("r"), head(x)),
            cons(
                [sym("s"), xa_ref_wr_let_items(nth(1, x), env, None)],
                xa_ref_wr_items(tail(tail(x)), xa_ref_wr_env_lets(env, nth(1, x), env), None)
            )
        )
    elif al_equal(hs, "let*"):
        r = xa_ref_wr_letstar_items(nth(1, x), env, None)
        return cons(
            cons(sym("r"), head(x)),
            cons([sym("s"), head(r)], xa_ref_wr_items(tail(tail(x)), tail(r), None))
        )
    else:
        return cons(
            cons(sym("r"), head(x)),
            cons(
                cons(sym("r"), nth(1, x)),
                cons(
                    [sym("e"), nth(2, x), env],
                    xa_ref_wr_items(tail(tail(tail(x))), xa_ref_wr_env_adds(env, nth(1, x), None), None)
                )
            )
        )

# Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
# then-branch while keeping the else-branch under the outer scope `env`.
def xa_ref_wr_plan_some(x, hs, env):
    bs0 = nth(1, x)
    rest = tail(tail(x))
    is_if = al_equal(hs, "if-some")
    then_es = (([head(rest)] if pairp(rest) else None) if al_truthy(is_if) else rest)
    else_es = (tail(rest) if (al_truthy(is_if) and pairp(rest)) else None)
    if (pairp(bs0) and
        symbolp(head(bs0)) and
        al_truthy(xa_asm_proper_list_p(bs0)) and
        al_equal(xa_list_len(bs0), 2)):
        benv = xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(bs0, env))
        return cons(
            cons(sym("r"), head(x)),
            cons(
                [sym("s"), [cons(sym("r"), head(bs0)), [sym("e"), nth(1, bs0), env]]],
                xa_append_fast(xa_ref_wr_items(then_es, benv, None), xa_ref_wr_items(else_es, env, None))
            )
        )
    elif pairp(bs0):
        r = xa_ref_wr_letstar_items(bs0, env, None)
        return cons(
            cons(sym("r"), head(x)),
            cons(
                [sym("s"), head(r)],
                xa_append_fast(xa_ref_wr_items(then_es, tail(r), None), xa_ref_wr_items(else_es, env, None))
            )
        )
    else:
        return xa_ref_wr_items(x, env, None)

# Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
# under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
def xa_ref_wr_plan_ifm(x, hs, env):
    pat = nth(1, x)
    scrut = nth(2, x)
    rest = tail(tail(tail(x)))
    is_if = al_equal(hs, "if-match")
    penv = xa_ref_wr_env_shadow([pat], env)
    then_es = (([head(rest)] if pairp(rest) else None) if al_truthy(is_if) else rest)
    else_es = (tail(rest) if (al_truthy(is_if) and pairp(rest)) else None)
    return cons(
        cons(sym("r"), head(x)),
        cons(
            [sym("p"), pat, env],
            cons(
                [sym("e"), scrut, env],
                xa_append_fast(xa_ref_wr_items(then_es, penv, None), xa_ref_wr_items(else_es, env, None))
            )
        )
    )

# Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
# walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
def xa_ref_wr_plan(x, env):
    hs = (xa_ref_low(head(x)) if symbolp(head(x)) else "")
    if (xa_asm_proper_list_p(x) is None):
        return xa_ref_wr_items(x, env, None)
    elif al_truthy(xa_str_in(hs, "quote", "quasiquote")):
        return None
    elif (al_truthy(xa_str_in(hs, "let", "let*", "par-let", "lambda")) and
        pairp(tail(x)) and
        pairp(tail(tail(x)))):
        return xa_ref_wr_plan_bind(x, hs, env)
    elif (al_truthy(xa_str_in(hs, "bind", "mv-let")) and (xa_list_len(x) >= 3)):
        return xa_ref_wr_plan_bind(x, hs, env)
    elif (al_truthy(xa_str_in(hs, "if-some", "when-some")) and (xa_list_len(x) >= 3)):
        return xa_ref_wr_plan_some(x, hs, env)
    elif (al_truthy(xa_str_in(hs, "if-match", "when-match")) and (xa_list_len(x) >= 4)):
        return xa_ref_wr_plan_ifm(x, hs, env)
    elif (al_truthy(xa_str_in(hs, "match", "case")) and pairp(tail(x))):
        return cons(
            cons(sym("r"), head(x)),
            cons(
                [sym("e"), nth(1, x), env],
                xa_ref_wr_clause_items(tail(tail(x)), env, al_equal(hs, "match"), None)
            )
        )
    elif al_equal(hs, "recv-match"):
        return cons(cons(sym("r"), head(x)), xa_ref_wr_clause_items(tail(x), env, True, None))
    elif al_equal(hs, "cond"):
        return cons(cons(sym("r"), head(x)), xa_ref_wr_cond_items(tail(x), env, None))
    elif (al_truthy(xa_str_in(hs, "for", "dolist", "dotimes", "do")) and pairp(tail(x))):
        benv = xa_ref_wr_env_shadow([nth(1, x)], env)
        return cons(
            cons(sym("r"), head(x)),
            cons(cons(sym("r"), nth(1, x)), xa_ref_wr_items(tail(tail(x)), benv, None))
        )
    else:
        return xa_ref_wr_items(x, env, None)

# Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
# active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
def xa_ref_wr_wrap(expr, etype, cx, hs, nm):
    p = (
        None
        if (etype is None)
        else xa_ref_type_pred(etype, xa_ref_wr_var(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx))
    )
    if (p is None):
        return expr
    else:
        return [
            sym("__xa_contract_check"),
            expr,
            xa_ref_wr_var(),
            tail(p),
            ("Contract violation: " + (hs + (" element written into " + (str(nm) + " failed refinement check"))))
        ]

# Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
# `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
# `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
# key and element are checked; every other node is returned unchanged.
def xa_ref_wr_fix(node, env, cx):
    hs = (xa_ref_low(head(node)) if (pairp(node) and symbolp(head(node))) else "")
    if (al_equal(hs, "funcall") and
        pairp(tail(node)) and
        symbolp(nth(1, node)) and
        (not (nth(1, node) is None)) and
        (xa_sb_get_val("funcall", env) is None)):
        return cons(head(node), xa_ref_wr_fix_direct(tail(node), env, cx))
    else:
        return xa_ref_wr_fix_direct(node, env, cx)

# Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil.
def xa_ref_wr_recv_parts(c, hs, env, cx):
    rc = xa_ref_wr_recv(c)
    ty = (
        xa_sb_get_val(xa_ref_low(rc), env)
        if (symbolp(rc) and (not (rc is None)) and (xa_sb_get_val(hs, env) is None))
        else None
    )
    if ((ty is None) or al_equal(ty, " ?sh")):
        return None
    else:
        return cons(rc, xa_ref_wr_parts(ty, nth(0, cx), nth(1, cx)))

# Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
# refined binder of matching container kind `want` (`"vec"` or `"map"`).
def xa_ref_wr_merge_fix(node, hs, want, env, cx):
    a = nth(1, node)
    b = nth(2, node)
    pa = xa_ref_wr_recv_parts(a, hs, env, cx)
    pb = xa_ref_wr_recv_parts(b, hs, env, cx)
    a_ok = (
        al_bool((not (pa is None))) and
        (al_bool((not (tail(pa) is None))) and al_equal(nth(0, tail(pa)), want))
    )
    b_ok = (
        al_bool((not (pb is None))) and
        (al_bool((not (tail(pb) is None))) and al_equal(nth(0, tail(pb)), want))
    )
    if (al_truthy(a_ok) and al_truthy(b_ok)):
        return [
            head(node),
            xa_ref_wr_wrap_all(a, tail(pb), cx, hs, head(pb)),
            xa_ref_wr_wrap_all(b, tail(pa), cx, hs, head(pa))
        ]
    elif al_truthy(a_ok):
        return [head(node), a, xa_ref_wr_wrap_all(b, tail(pa), cx, hs, head(pa))]
    elif al_truthy(b_ok):
        return [head(node), xa_ref_wr_wrap_all(a, tail(pb), cx, hs, head(pb)), b]
    else:
        return node

# `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
# container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
# see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
def xa_ref_wr_fix_direct(node, env, cx):
    hs = (xa_ref_low(head(node)) if (pairp(node) and symbolp(head(node))) else "")
    n = (
        xa_list_len(node)
        if al_truthy(xa_str_in(
            hs,
            "vec-set",
            "vec-push",
            "vec-append",
            "put",
            "map-put",
            "pvec-set",
            "pvec-push",
            "map-merge"
        ))
        else 0
    )
    if (al_equal(n, 3) and al_equal(hs, "vec-append")):
        return xa_ref_wr_merge_fix(node, hs, "vec", env, cx)
    elif (al_equal(n, 3) and al_equal(hs, "map-merge")):
        return xa_ref_wr_merge_fix(node, hs, "map", env, cx)
    elif (n <= 2):
        return node
    else:
        c = nth(1, node)
        rp = xa_ref_wr_recv_parts(c, hs, env, cx)
        rc = (None if (rp is None) else head(rp))
        parts = (None if (rp is None) else tail(rp))
        kind = ("" if (parts is None) else nth(0, parts))
        if (al_equal(n, 4) and al_equal(kind, "vec") and al_truthy(xa_str_in(hs, "vec-set", "put"))):
            return [head(node), c, nth(2, node), xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)]
        elif (al_equal(n, 3) and al_equal(kind, "vec") and al_equal(hs, "vec-push")):
            return [head(node), c, xa_ref_wr_wrap(nth(2, node), nth(2, parts), cx, hs, rc)]
        elif (al_equal(n, 4) and al_equal(kind, "map") and al_truthy(xa_str_in(hs, "put", "map-put"))):
            return [
                head(node),
                c,
                xa_ref_wr_wrap(nth(2, node), nth(1, parts), cx, hs, rc),
                xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)
            ]
        elif (al_equal(n, 4) and al_equal(kind, "pvec") and al_equal(hs, "pvec-set")):
            return [head(node), c, nth(2, node), xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)]
        elif (al_equal(n, 3) and al_equal(kind, "pvec") and al_equal(hs, "pvec-push")):
            return [head(node), c, xa_ref_wr_wrap(nth(2, node), nth(2, parts), cx, hs, rc)]
        else:
            return node

# Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate.
def xa_ref_wr_wrap_all(expr, parts, cx, hs, nm):
    p = xa_ref_ctr_pred(parts, xa_ref_wr_var(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx))
    if (p is None):
        return expr
    else:
        return [
            sym("__xa_contract_check"),
            expr,
            xa_ref_wr_var(),
            p,
            ("Contract violation: " + (hs + (" entries merged into " + (str(nm) + " failed refinement check"))))
        ]

# Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
# node frame `(n items acc env tail)` holding its rebuild plan.
def xa_ref_wr_eval(x, env, cx, kstk):
    if (pairp(x) is None):
        return xa_ref_wr_cont(x, cx, kstk)
    elif (symbolp(head(x)) and al_truthy(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote"))):
        return xa_ref_wr_cont(x, cx, kstk)
    else:
        return xa_ref_wr_step(cx, cons([sym("n"), xa_ref_wr_plan(x, env), None, env, None], kstk))

# Plan items walking sub-patterns of a compound pattern for nested record default expressions.
def xa_ref_wr_pat_items(xs, env, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), xs)])
    else:
        return xa_ref_wr_pat_items(tail(xs), env, cons([sym("p"), head(xs), env], acc))

# Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
# nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
def xa_ref_wr_pat_rec_items(its, env, acc):
    if (its is None):
        return reverse(acc)
    elif (pairp(its) is None):
        return xa_rev_prepend(acc, [cons(sym("tail"), its)])
    elif ((pairp(head(its)) is None) or (xa_asm_proper_list_p(head(its)) is None)):
        return xa_ref_wr_pat_rec_items(tail(its), env, cons(cons(sym("r"), head(its)), acc))
    else:
        it = head(its)
        n = xa_list_len(it)
        item = ([
            sym("s"),
            [
                cons(sym("r"), nth(0, it)),
                cons(sym("r"), nth(1, it)),
                cons(sym("r"), nth(2, it)),
                [sym("e"), nth(3, it), env]
            ]
        ] if al_equal(n, 4) else ([sym("s"), [cons(sym("r"), nth(0, it)), cons(sym("r"), nth(1, it)), [sym("p"), nth(2, it), env]]] if al_equal(n, 3) else ([sym("s"), [cons(sym("r"), nth(0, it)), [sym("p"), nth(1, it), env]]] if al_equal(n, 2) else cons(sym("r"), it))))
        return xa_ref_wr_pat_rec_items(tail(its), env, cons(item, acc))

# Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots.
def xa_ref_wr_pat(p, env, cx, kstk):
    if ((pairp(p) is None) or (xa_mpat_pslots_p(p) is None)):
        return xa_ref_wr_cont(p, cx, kstk)
    else:
        hn = xa_mpat_hn(p)
        if al_equal(hn, "record"):
            return xa_ref_wr_step(cx, cons(
                [
                    sym("s"),
                    cons(cons(sym("r"), head(p)), xa_ref_wr_pat_rec_items(tail(p), env, None)),
                    None,
                    None,
                    None
                ],
                kstk
            ))
        elif (al_equal(hn, ":") and al_truthy(xa_asm_proper_list_p(p)) and al_equal(xa_list_len(p), 3)):
            return xa_ref_wr_step(cx, cons(
                [
                    sym("s"),
                    [cons(sym("r"), head(p)), [sym("p"), nth(1, p), env], cons(sym("r"), nth(2, p))],
                    None,
                    None,
                    None
                ],
                kstk
            ))
        else:
            return xa_ref_wr_step(cx, cons(
                [sym("s"), cons(cons(sym("r"), head(p)), xa_ref_wr_pat_items(tail(p), env, None)), None, None, None],
                kstk
            ))

# Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
# `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
def xa_ref_wr_step(cx, kstk):
    fr = head(kstk)
    items = nth(1, fr)
    acc = nth(2, fr)
    rem = tail(kstk)
    if (items is None):
        v = xa_rev_prepend(acc, nth(4, fr))
        return xa_ref_wr_cont((xa_ref_wr_fix(v, nth(3, fr), cx) if al_eq(head(fr), sym("n")) else v), cx, rem)
    else:
        it = head(items)
        nfr = [head(fr), tail(items), acc, nth(3, fr), nth(4, fr)]
        if al_eq(head(it), sym("r")):
            return xa_ref_wr_step(cx, cons([head(fr), tail(items), cons(tail(it), acc), nth(3, fr), nth(4, fr)], rem))
        elif al_eq(head(it), sym("tail")):
            return xa_ref_wr_step(cx, cons([head(fr), tail(items), acc, nth(3, fr), tail(it)], rem))
        elif al_eq(head(it), sym("s")):
            return xa_ref_wr_step(cx, cons([sym("s"), nth(1, it), None, None, None], cons(nfr, rem)))
        elif al_eq(head(it), sym("p")):
            return xa_ref_wr_pat(nth(1, it), nth(2, it), cx, cons(nfr, rem))
        else:
            return xa_ref_wr_eval(nth(1, it), nth(2, it), cx, cons(nfr, rem))

# Hands a finished value to the frame below it (or returns it when the stack is empty).
def xa_ref_wr_cont(v, cx, kstk):
    if (kstk is None):
        return v
    else:
        fr = head(kstk)
        return xa_ref_wr_step(cx, cons([head(fr), nth(1, fr), cons(v, nth(2, fr)), nth(3, fr), nth(4, fr)], tail(kstk)))

# True when a definition's parameters declare a container type, the cheap gate for the write-check walk.
def xa_ref_wr_any_ctr_p(ps, rtab, tnames):
    if (pairp(ps) is None):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        (not (xa_ref_wr_parts(nth(1, head(ps)), rtab, tnames) is None))):
        return True
    else:
        return xa_ref_wr_any_ctr_p(tail(ps), rtab, tnames)

# True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
# `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
def xa_ref_wr_binders_p(stk, n):
    if ((stk is None) or (n > 200000)):
        return al_bool((n > 200000))
    elif pairp(head(stk)):
        x = head(stk)
        if (symbolp(head(x)) and al_truthy(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote"))):
            return xa_ref_wr_binders_p(tail(stk), (n + 1))
        elif (symbolp(head(x)) and
            al_truthy(xa_str_in(
                xa_ref_low(head(x)),
                "lambda",
                "let",
                "let*",
                "par-let",
                "bind",
                "mv-let",
                "if-some",
                "when-some"
            ))):
            return True
        else:
            return xa_ref_wr_binders_p(cons(head(x), cons(tail(x), tail(stk))), (n + 1))
    else:
        return xa_ref_wr_binders_p(tail(stk), (n + 1))

# Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`.
def xa_ref_wr_body(body, ps, rtab, tnames, tpset, ctx):
    if ((xa_ref_wr_any_ctr_p(ps, rtab, tnames) is None) and (xa_ref_wr_binders_p([body], 0) is None)):
        return body
    else:
        return xa_ref_wr_eval(body, xa_ref_wr_env_adds(None, ps, None), [rtab, tnames, tpset, ctx], None)

# Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop.
def xa_ref_mark_lim():
    return 4096

# True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget.
def xa_ref_mark_clean_p(stk, n):
    if (stk is None):
        return True
    elif (n > xa_ref_mark_lim()):
        return None
    elif pairp(head(stk)):
        return xa_ref_mark_clean_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xa_ref_prefix_p(xa_ref_low(head(stk)), "__xa_"))):
        return None
    else:
        return xa_ref_mark_clean_p(tail(stk), (n + 1))

# Fails closed on a malformed refinement mark of foreign alias `nm`.
def xa_ref_mark_err(nm):
    raise RuntimeError(("Type error: malformed refinement predicate in __xa_type_meta record for " + nm))

# Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
# is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
def xa_ref_chk_level(lv, nm):
    if ((
        (
            (
                (xa_ref_preds_shape_p(tail(lv)) if al_truthy(xa_ref_binder_sym_p(head(lv))) else None)
                if (xa_list_len(lv) >= 2)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(lv))
            else None
        )
        if pairp(lv)
        else None
    ) is None):
        return xa_ref_mark_err(nm)
    else:
        _fv = xa_ref_fv_chk_preds(tail(lv), head(lv), ("type " + nm), None)
        _fe = xa_fe_scan_forms_opts(tail(lv), None)
        return True

# Validates every chain level of a `(refine lv ...)` mark.
def xa_ref_chk_levels(lvs, nm):
    if (lvs is None):
        return True
    elif (pairp(lvs) is None):
        return xa_ref_mark_err(nm)
    else:
        _l = xa_ref_chk_level(head(lvs), nm)
        return xa_ref_chk_levels(tail(lvs), nm)

# Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
# levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
def xa_ref_chk_mark(nm, mark):
    if ((
        (
            (xa_ref_mark_clean_p([mark], 0) if pairp(tail(mark)) else None)
            if al_truthy(xa_asm_proper_list_p(mark))
            else None
        )
        if pairp(mark)
        else None
    ) is None):
        return xa_ref_mark_err(nm)
    elif (symbolp(head(mark)) and al_equal(xa_ref_low(head(mark)), "refine")):
        _c = xa_ref_chk_levels(tail(mark), nm)
        return mark
    elif (symbolp(head(mark)) and
        al_equal(xa_ref_low(head(mark)), "ctr") and
        (tail(tail(mark)) is None) and
        al_truthy(xa_ref_mark_top_type_p(nth(1, mark)))):
        _t = xa_ref_chk_type_mark([nth(1, mark)], nm, 0)
        return mark
    else:
        return xa_ref_mark_err(nm)

# True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form.
def xa_ref_mark_top_type_p(x):
    uw = xa_ref_unwrap_opt(x, 0)
    t0 = head(uw)
    return (
        al_or(
            xa_rec_type_p(t0),
            lambda: (
                (
                    al_bool((tail(uw) > 0)) and
                    (symbolp(t0) and (al_bool((not (t0 is None))) and al_bool((not al_eq(t0, True)))))
                ) or
                (
                    al_bool((not (xa_ref_ctr_parts(t0, None) is None))) and
                    al_bool((not al_equal(head(xa_ref_ctr_parts(t0, None)), "uniq")))
                )
            )
        )
        if (xa_bor_type_p(t0) is None)
        else None
    )

# Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
# record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
def xa_ref_chk_type_mark(stk, nm, n):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if (n > xa_ref_mark_lim()):
            return xa_ref_mark_err(nm)
        elif al_truthy(xa_bor_type_p(x)):
            return xa_ref_mark_err(nm)
        elif (symbolp(x) or al_truthy(xa_ref_len_idx_p(x))):
            return xa_ref_chk_type_mark(rem, nm, (n + 1))
        elif ((xa_asm_proper_list_p(x) if pairp(x) else None) is None):
            return xa_ref_mark_err(nm)
        elif (not (xa_ref_ctr_parts(x, None) is None)):
            if al_equal(head(xa_ref_ctr_parts(x, None)), "uniq"):
                return xa_ref_mark_err(nm)
            else:
                return xa_ref_chk_type_mark(xa_append_fast(tail(x), rem), nm, (n + 1))
        elif (al_equal(xa_list_len(x), 2) and al_truthy(xa_rec_sym_is_p(head(x), "?"))):
            return xa_ref_chk_type_mark(cons(nth(1, x), rem), nm, (n + 1))
        elif al_truthy(xa_rec_type_p(x)):
            return xa_ref_chk_type_mark(xa_rec_ref_scan_items(tail(x), rem), nm, (n + 1))
        elif al_equal(xa_ref_spec_kind(x, None, None), 2):
            _l = xa_ref_chk_level(cons(nth(1, x), tail(tail(x))), nm)
            return xa_ref_chk_type_mark(cons(head(x), rem), nm, (n + 1))
        else:
            return xa_ref_mark_err(nm)

# Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
# validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
def xa_ref_mark_shape_p(mark):
    return (
        (
            (
                (xa_str_in(xa_ref_low(head(mark)), "refine", "ctr") if pairp(tail(mark)) else None)
                if symbolp(head(mark))
                else None
            )
            if al_truthy(xa_asm_proper_list_p(mark))
            else None
        )
        if pairp(mark)
        else None
    )

# Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
# `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
# validated `(ctr T)` mark maps the alias to its raw container target.
def xa_ref_foreign_raw(ifm, at, ct):
    if (pairp(ifm) is None):
        return cons(at, ct)
    else:
        m = head(ifm)
        if (pairp(m) and
            symbolp(head(m)) and
            al_equal(xa_ref_low(head(m)), "__xa_type_meta") and
            al_truthy(xa_asm_proper_list_p(m)) and
            (xa_list_len(m) >= 5) and
            stringp(nth(1, m))):
            nm = string_downcase(nth(1, m))
            mark = (xa_ref_chk_mark(nm, nth(5, m)) if (al_equal(xa_list_len(m), 6) and pairp(nth(5, m))) else None)
            refp = (al_bool((not (mark is None))) and al_equal(xa_ref_low(head(mark)), "refine"))
            at1 = xa_avl_put(nm, cons((tail(mark) if al_truthy(refp) else None), nth(4, m)), at)
            ctgt = (None if al_truthy(refp) else (nth(1, mark) if (not (mark is None)) else xa_ref_plain_ctr_target(nth(4, m))))
            return xa_ref_foreign_raw(tail(ifm), at1, (ct if (ctgt is None) else xa_avl_put(nm, ctgt, ct)))
        else:
            return xa_ref_foreign_raw(tail(ifm), at, ct)

# Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
# nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
# refined element alias was known keeps that name, so the importer still resolves it); else nil.
def xa_ref_plain_ctr_target(tgt):
    if (symbolp(tgt) and (not (tgt is None)) and (not al_eq(tgt, True))):
        return tgt
    elif ((xa_ref_mark_top_type_p(tgt) is None) or
        al_truthy(xa_ref_ctr_scan_p(tgt)) or
        al_truthy(xa_rec_ref_scan_p(tgt))):
        return None
    elif (xa_ref_mark_clean_p([tgt], 0) is None):
        return None
    else:
        return tgt

# Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
# its target names, followed through plain and refined foreign aliases alike (an interface written before its
# siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
def xa_ref_foreign_resolve(nm, at, seen, acc):
    e = xa_sb_get_val(nm, at)
    if ((e is None) or (not (xa_sb_has_p(nm, seen) is None))):
        return acc
    else:
        acc1 = xa_append_fast(head(e), acc)
        tg = tail(e)
        if (symbolp(tg) and (not (tg is None))):
            return xa_ref_foreign_resolve(xa_ref_low(tg), at, xa_avl_put(nm, True, seen), acc1)
        else:
            return acc1

# Resolved foreign levels table over every name of the raw alias table, keeping the refined ones.
def xa_ref_foreign_levels(names, at, acc):
    if (names is None):
        return acc
    else:
        lvs = xa_ref_foreign_resolve(head(names), at, None, None)
        return xa_ref_foreign_levels(tail(names), at, (acc if (lvs is None) else xa_avl_put(head(names), lvs, acc)))

# Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
# validating every serialized mark; nil tables when no sibling publishes a refinement.
def xa_ref_foreign_tabs(ifm, lt, ct):
    raw = xa_ref_foreign_raw(ifm, None, ct)
    at = head(raw)
    return cons(
        (lt if (at is None) else xa_ref_foreign_levels(xa_avl_keys_stk([at], None), at, lt)),
        tail(raw)
    )

# Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
# compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
def xa_ref_foreign_tnames(ifm, acc):
    if (pairp(ifm) is None):
        return acc
    else:
        m = head(ifm)
        hd = (
            xa_ref_low(head(m))
            if (pairp(m) and symbolp(head(m)) and pairp(tail(m)) and stringp(nth(1, m)))
            else ""
        )
        ar = (xa_nth_safe(2, m) if al_truthy(xa_str_in(hd, "__xa_type_meta", "__xa_newtype_meta")) else ((nth(4, m) if numberp(xa_nth_safe(4, m)) else 0) if al_truthy(xa_str_in(hd, "__xa_struct_meta", "__xa_data_meta")) else None))
        return xa_ref_foreign_tnames(tail(ifm), (xa_avl_put(string_downcase(nth(1, m)), ar, acc) if numberp(ar) else acc))

# Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself.
def xa_ref_add_foreign(names, lt, rtab):
    if (names is None):
        return rtab
    else:
        return xa_ref_add_foreign(tail(names), lt, (
            xa_avl_put(head(names), xa_sb_get_val(head(names), lt), rtab)
            if (xa_sb_has_p(head(names), rtab) is None)
            else rtab
        ))

# Foreign container-alias table entries (every non-record target of the foreign table `ct`).
def xa_ref_foreign_ctr_aliases(ct, tnames):
    return xa_ref_foreign_split(xa_avl_keys_stk([ct], None), ct, None, tnames, None)

# Record alias table seeded with the record-form targets of the foreign table `ct`.
def xa_ref_foreign_rec_aliases(ct, ratab):
    return xa_ref_foreign_split(xa_avl_keys_stk([ct], None), ct, True, None, ratab)

# Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
# otherwise, keeping an entry the unit already declares.
def xa_ref_foreign_split(names, ct, rec_p, tnames, acc):
    if (names is None):
        return acc
    else:
        tg = xa_sb_get_val(head(names), ct)
        isrec = xa_rec_type_p(tg)
        take = (
            (
                isrec
                if al_truthy(rec_p)
                else (xa_ref_talias_target_p(tg, tnames) if (isrec is None) else None)
            )
            if (xa_sb_has_p(head(names), acc) is None)
            else None
        )
        return xa_ref_foreign_split(tail(names), ct, rec_p, tnames, (xa_avl_put(head(names), tg, acc) if al_truthy(take) else acc))

# Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
# alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
# `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
# The alias audits run first: a refined alias's predicate may name no refined, record or container alias
# (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
# such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
# reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
# alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
# the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
# field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
# every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
# synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
# (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
# publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
def xa_ref_build_tabs(forms, ft, ftn):
    tnames = xa_ref_collect_vars(forms, xa_ref_collect_tnames(forms, ftn))
    col = xa_ref_collect_refs(forms, tnames, None, None, None)
    lt = head(ft)
    tab = (nth(0, col) if (lt is None) else xa_avl_put(" ?foreign", lt, nth(0, col)))
    rtab00 = xa_ref_resolve_all(nth(2, col), tab, nth(1, col), None)
    rtab0 = (rtab00 if (lt is None) else xa_ref_add_foreign(xa_avl_keys_stk([lt], None), lt, rtab00))
    ratab = xa_ref_foreign_rec_aliases(tail(ft), xa_rec_collect_aliases(forms, None))
    ctab0 = xa_ref_collect_ctr_aliases(forms, tnames, xa_ref_foreign_ctr_aliases(tail(ft), tnames))
    cks = xa_avl_keys_stk([ctab0], None)
    ctab = (None if (ctab0 is None) else xa_ref_ctr_prune(cks, ctab0, ratab, tnames, None))
    rset = xa_ref_rec_alias_set(forms, xa_avl_keys_stk([ratab], None))
    _self = xa_ref_chk_no_self(
        nth(2, col),
        rtab0,
        xa_str_list_to_avl(cks, xa_str_list_to_avl(xa_avl_keys_stk([rset], None), rtab0))
    )
    _rself = xa_ref_chk_rec_self(forms, xa_ref_ctr_rec_set(cks, ctab0, rset, ratab, tnames), tnames)
    _cself = xa_ref_chk_ctr_self(forms, ctab0, xa_str_list_to_avl(cks, rset), tnames)
    rtab1 = xa_ref_lower_lams(xa_append_fast(nth(2, col), xa_avl_keys_stk([lt], None)), rtab0, tnames, rtab0)
    ctabl = (
        None
        if (ctab is None)
        else xa_ref_lower_ctab(xa_avl_keys_stk([ctab], None), ctab, rtab1, tnames, None)
    )
    rtab2 = (rtab1 if (ratab is None) else xa_avl_put(" ?recalias", ratab, rtab1))
    rtab = (rtab2 if (ctab is None) else xa_avl_put(" ?ctralias", ctab, rtab2))
    raw2 = (rtab0 if (ratab is None) else xa_avl_put(" ?recalias", ratab, rtab0))
    raw = (raw2 if (ctab is None) else xa_avl_put(" ?ctralias", ctab, raw2))
    tnr0 = (tnames if (ratab is None) else xa_avl_put(" ?recalias", ratab, tnames))
    tnr = (tnr0 if (ctab is None) else xa_avl_put(" ?ctralias", ctab, tnr0))
    _rcyc = xa_ref_chk_rec_cycles(forms, ratab, ctab0, tnames)
    _tfv = xa_ref_fv_chk_type_forms(forms, tnames)
    _dec = xa_ref_chk_rec_decls(forms, rtab, tnames)
    _exp = xa_ref_chk_exported(forms, nth(2, col), rtab, tnames)
    rtabc = (rtab1 if (ctabl is None) else xa_avl_put(" ?ctralias", ctabl, rtab1))
    rtabl0 = (rtab if (ctabl is None) else xa_avl_put(" ?ctralias", ctabl, rtab))
    rtabl = (
        rtabl0
        if (ratab is None)
        else xa_avl_put(
            " ?recalias",
            xa_ref_lower_ratab(xa_avl_keys_stk([ratab], None), ratab, rtabc, tnames, None),
            rtabl0
        )
    )
    return [rtab, tnames, rtabl, tnr, raw]

# The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
# lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
# `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
# lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
def xa_ref_lower_ctab(ks, ctab, rtab1, tnames, acc):
    if (ks is None):
        return acc
    else:
        return xa_ref_lower_ctab(tail(ks), ctab, rtab1, tnames, xa_avl_put(head(ks), xa_ref_lower_rec(xa_sb_get_val(head(ks), ctab), rtab1, tnames, None), acc))

# `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
# (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
# (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
def xa_ref_ctr_rec_set(ks, ctab, rset, ratab, tnames):
    if (ks is None):
        return rset
    elif al_truthy(xa_ref_ctr_reaches_p([xa_sb_get_val(head(ks), ctab)], ctab, ratab, tnames, None, 0)):
        return xa_ref_ctr_rec_set(tail(ks), ctab, xa_avl_put(head(ks), True, rset), ratab, tnames)
    else:
        return xa_ref_ctr_rec_set(tail(ks), ctab, rset, ratab, tnames)

# True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
# directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
# each alias followed once (at most 4096 steps).
def xa_ref_ctr_reaches_p(stk, ctab, ratab, tnames, seen, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        u = head(xa_ref_unwrap_opt(head(stk), 0))
        nm = (xa_ref_low(u) if (symbolp(u) and (not (u is None))) else "")
        ct = (
            None
            if (al_equal(nm, "") or (not (xa_sb_has_p(nm, seen) is None)))
            else xa_sb_get_val(nm, ctab)
        )
        if ((xa_rec_type_p(u) is None) and (not (xa_rec_refine_target(u, ratab) is None))):
            return True
        elif (not (ct is None)):
            return xa_ref_ctr_reaches_p(cons(ct, tail(stk)), ctab, ratab, tnames, xa_avl_put(nm, True, seen), (n + 1))
        else:
            return xa_ref_ctr_reaches_p(xa_append_fast(xa_ref_type_kids(u, tnames), tail(stk)), ctab, ratab, tnames, seen, (n + 1))

# Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
# container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
# (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
# p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
def xa_ref_chk_ctr_self(forms, ctab, ban, tn):
    if ((forms is None) or (ctab is None)):
        return True
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(xa_ref_low2(head(head(forms))), "type") and
        al_truthy(xa_asm_proper_list_p(head(forms))) and
        al_equal(xa_list_len(head(forms)), 3) and
        symbolp(nth(1, head(forms))) and
        pairp(nth(2, head(forms))) and
        (not (xa_sb_has_p(xa_ref_low2(nth(1, head(forms))), ctab) is None))):
        hit = xa_ref_rec_self_hit(xa_ref_spec_leaves([nth(2, head(forms))], tn, None), ban, tn, None)
        if (hit is None):
            return xa_ref_chk_ctr_self(tail(forms), ctab, ban, tn)
        else:
            raise RuntimeError(("Type error: refinement predicate of " + (xa_ref_low(nth(1, head(forms))) + (" may not name the refined type alias " + hit))))
    else:
        return xa_ref_chk_ctr_self(tail(forms), ctab, ban, tn)

# Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
# (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
# name only its own binder and functions, exactly like a top-level refined alias.
def xa_ref_fv_chk_type_forms(forms, tnames):
    if (forms is None):
        return True
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(xa_ref_low(head(head(forms))), "type") and
        al_truthy(xa_asm_proper_list_p(head(forms))) and
        al_equal(xa_list_len(head(forms)), 3) and
        pairp(nth(2, head(forms))) and
        (not al_equal(xa_ref_spec_kind(nth(2, head(forms)), tnames, None), 2))):
        _c = xa_ref_fv_chk_type([nth(2, head(forms))], tnames, ("type " + str(nth(1, head(forms)))), 0)
        return xa_ref_fv_chk_type_forms(tail(forms), tnames)
    else:
        return xa_ref_fv_chk_type_forms(tail(forms), tnames)

# Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget.
def xa_ref_fv_chk_type(stk, tnames, ctx, n):
    if ((stk is None) or (n > 4096)):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if ((xa_asm_proper_list_p(x) if pairp(x) else None) is None):
            return xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))
        elif (not (xa_ref_ctr_parts(x, tnames) is None)):
            return xa_ref_fv_chk_type(xa_append_fast(tail(x), rem), tnames, ctx, (n + 1))
        elif (al_equal(xa_list_len(x), 2) and al_truthy(xa_rec_sym_is_p(head(x), "?"))):
            return xa_ref_fv_chk_type(cons(nth(1, x), rem), tnames, ctx, (n + 1))
        elif al_truthy(xa_rec_type_p(x)):
            return xa_ref_fv_chk_type(xa_rec_ref_scan_items(tail(x), rem), tnames, ctx, (n + 1))
        elif al_equal(xa_ref_spec_kind(x, tnames, None), 2):
            _f = xa_ref_fv_chk_preds(tail(tail(x)), nth(1, x), ctx, tnames)
            return xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))
        else:
            return xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))

# Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
# (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
# a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
def xa_ref_own_mark(nm, rtab, tnames):
    lvs = xa_sb_get_val(nm, rtab)
    ctgt = xa_sb_get_val(nm, xa_sb_get_val(" ?ctralias", rtab))
    cfin = (None if (ctgt is None) else xa_ref_ctr_final_form(ctgt, rtab))
    rtgt = xa_rec_refine_target(string_to_symbol(nm), xa_sb_get_val(" ?recalias", rtab))
    if (not (lvs is None)):
        return cons(sym("refine"), lvs)
    elif ((not (cfin is None)) and
        (not al_equal(head(xa_ref_ctr_parts(head(xa_ref_unwrap_opt(cfin, 0)), tnames)), "uniq")) and
        (not (xa_ref_type_pred(cfin, sym("__xa_re"), rtab, tnames, None, ("type " + nm)) is None))):
        return [sym("ctr"), cfin]
    elif ((not (rtgt is None)) and
        (not (xa_rec_refine_pred(
            rtgt,
            sym("__xa_re"),
            rtab,
            tnames,
            None,
            ("type " + nm),
            xa_sb_get_val(" ?recalias", rtab)
        ) is None))):
        return [sym("ctr"), rtgt]
    else:
        return None

# Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
# form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
def xa_ref_ctr_final_form(tgt, rtab):
    fin = xa_ref_ctab_final(tgt, rtab, 0)
    opt = xa_ref_ctab_opt_p(tgt, rtab, 0)
    if (al_truthy(opt) and symbolp(fin) and (not (fin is None))):
        return [sym("?"), fin]
    elif (xa_ref_ctr_parts(fin, None) is None):
        return None
    elif al_truthy(opt):
        return [sym("?"), fin]
    else:
        return fin

# True when some link of a container-alias chain from `t0` is a nullable `(? ...)`.
def xa_ref_ctab_opt_p(t0, rtab, n):
    if (n > 32):
        return None
    elif (tail(xa_ref_unwrap_opt(t0, 0)) > 0):
        return True
    elif (symbolp(t0) and (not (t0 is None))):
        tgt = xa_sb_get_val(xa_ref_low(t0), xa_sb_get_val(" ?ctralias", rtab))
        if (tgt is None):
            return None
        else:
            return xa_ref_ctab_opt_p(tgt, rtab, (n + 1))
    else:
        return None

# Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
# desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
def xa_ref_export_marks(forms0, ifm):
    ft = xa_ref_foreign_tabs(ifm, None, None)
    if ((head(ft) is None) and
        (tail(ft) is None) and
        (xa_ref_needs_top_p(forms0) is None) and
        (xa_ref_collect_ctr_aliases(forms0, None, None) is None)):
        return None
    else:
        bt = xa_ref_build_tabs(forms0, ft, xa_ref_foreign_tnames(ifm, None))
        return xa_ref_export_loop(forms0, nth(4, bt), nth(1, bt), None)

# Worker of `xa-ref-export-marks`.
def xa_ref_export_loop(forms, rtab, tnames, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(xa_ref_low(head(f)), "type") and
            al_truthy(xa_asm_proper_list_p(f)) and
            al_equal(xa_list_len(f), 3)):
            nm = string_downcase(nth(0, xa_parse_type_hdr(nth(1, f), "Type error")))
            mk = xa_ref_own_mark(nm, rtab, tnames)
            return xa_ref_export_loop(tail(forms), rtab, tnames, (acc if (mk is None) else xa_avl_put(nm, mk, acc)))
        else:
            return xa_ref_export_loop(tail(forms), rtab, tnames, acc)

