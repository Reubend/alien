# [Alien pure view (python) | 170 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head.
def xa_mpat_hn(p):
    if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))):
        return string_downcase(str(head(p)))
    else:
        return ""

# True for a `(record ...)` pattern.
def xa_mpat_rec_p(p):
    return al_equal(xa_mpat_hn(p), "record")

# True for a `(: p T)` type pattern.
def xa_mpat_ty_p(p):
    return al_equal(xa_mpat_hn(p), ":")

# Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
# probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
def xa_mpat_many(e):
    return [sym("__xa_uniq"), None, e, None, [sym("quote"), [sym("__xa_many")]]]

# Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`.
def xa_mpat_mark(e, spec):
    return [sym("__xa_uniq"), None, e, None, [sym("quote"), spec]]

# Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item.
def xa_mpat_rec_items(args, acc):
    if (args is None):
        return cons(reverse(acc), None)
    elif (pairp(args) is None):
        raise RuntimeError("Match error: &open must end a record pattern")
    elif al_truthy(xa_rec_sym_is_p(head(args), "&open")):
        if (tail(args) is None):
            return cons(reverse(acc), True)
        else:
            raise RuntimeError("Match error: &open must end a record pattern")
    else:
        return xa_mpat_rec_items(tail(args), cons(head(args), acc))

# Raises the malformed record field diagnostic for field item `it`.
def xa_mpat_bad_field(it):
    raise RuntimeError(("Match error: malformed record field pattern " + (format_sexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")))

# True for `t` and `nil`, the literal patterns that may never bind.
def xa_mpat_tnil_p(x):
    return (
        True
        if (x is None)
        else (
            True
            if al_eq(x, True)
            else (xa_str_in(string_downcase(str(x)), "t", "nil") if symbolp(x) else None)
        )
    )

# Rejects a pun or a defaulted binder that would bind `t` or `nil`.
def xa_mpat_tnil_err(it, kstr, nm):
    raise RuntimeError(("Match error: record pattern pun " + (format_sexp(it) + (" cannot bind " + (nm + ("; write (" + (kstr + " name)")))))))

# Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`.
def xa_mpat_parse_dflt(it, kstr):
    x = nth(2, it)
    if al_truthy(xa_mpat_tnil_p(x)):
        return xa_mpat_tnil_err(it, kstr, ("nil" if (x is None) else string_downcase(str(x))))
    elif symbolp(x):
        return [kstr, "dflt", x, nth(3, it)]
    else:
        raise RuntimeError(("Match error: record pattern default for " + (kstr + " needs a binder or _ (a refutable pattern cannot follow a default)")))

# Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
# sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
def xa_mpat_parse_field(it):
    if ((pairp(it) is None) or (xa_proper_list_p(it) is None)):
        return xa_mpat_bad_field(it)
    else:
        k = head(it)
        kstr = xa_rec_kw_name(k)
        n = xa_list_len(it)
        if (kstr is None):
            raise RuntimeError(("Match error: record pattern key must be a keyword symbol, got " + format_sexp(k)))
        elif al_equal(n, 1):
            nm = string_downcase(al_sub(kstr, 1, al_len(kstr)))
            if al_truthy(xa_str_in(nm, "t", "nil")):
                return xa_mpat_tnil_err(it, kstr, nm)
            else:
                return [kstr, "req", string_to_symbol(nm), None, True]
        elif (al_equal(n, 2) and (xa_rec_sym_is_p(nth(1, it), ":opt") is None)):
            return [kstr, "req", nth(1, it), None]
        elif (al_equal(n, 3) and al_truthy(xa_rec_sym_is_p(nth(1, it), ":opt"))):
            return [kstr, "opt", nth(2, it), None]
        elif (al_equal(n, 4) and al_truthy(xa_rec_sym_is_p(nth(1, it), ":opt"))):
            return xa_mpat_parse_dflt(it, kstr)
        else:
            return xa_mpat_bad_field(it)

# Parses field items in written order, rejecting a repeated key.
def xa_mpat_parse_fields(items, seen, acc):
    if (items is None):
        return reverse(acc)
    else:
        f = xa_mpat_parse_field(head(items))
        k = head(f)
        if (not (xa_sb_has_p(k, seen) is None)):
            raise RuntimeError(("Match error: duplicate record pattern key " + k))
        else:
            return xa_mpat_parse_fields(tail(items), xa_avl_put(k, True, seen), cons(f, acc))

# Parses a record pattern into `(fields open-p)`; fields keep their written order.
def xa_mpat_parse_rec(p):
    ir = xa_mpat_rec_items(tail(p), None)
    return [xa_mpat_parse_fields(head(ir), None, None), tail(ir)]

# Validates a type pattern `(: p T)` and returns `(p . T)`.
def xa_mpat_parse_ty(p):
    if (al_truthy(xa_proper_list_p(p)) and al_equal(xa_list_len(p), 3)):
        return cons(nth(1, p), nth(2, p))
    else:
        raise RuntimeError(("Match error: type pattern expects (: pattern type), got " + format_sexp(p)))

# Sub-patterns of parsed record fields in written order.
def xa_mpat_field_subs(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xa_mpat_field_subs(tail(fs), cons(nth(2, head(fs)), acc))

# True when a parsed field list holds a defaulted field.
def xa_mpat_has_dflt_p(fs):
    if (fs is None):
        return None
    elif al_equal(nth(1, head(fs)), "dflt"):
        return True
    else:
        return xa_mpat_has_dflt_p(tail(fs))

# Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
# (never its type), every argument of another compound pattern, and none for literals.
def xa_mpat_kids(p):
    hn = xa_mpat_hn(p)
    if (al_equal(hn, "") or al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        return None
    elif al_equal(hn, "record"):
        return xa_mpat_field_subs(head(xa_mpat_parse_rec(p)), None)
    elif al_equal(hn, ":"):
        return [head(xa_mpat_parse_ty(p))]
    elif al_truthy(xa_proper_list_p(tail(p))):
        return tail(p)
    else:
        return None

# Pushes `(kid . flag)` frames so the first kid is processed first.
def xa_mpat_push_kids(rks, flag, rem):
    if (rks is None):
        return rem
    else:
        return xa_mpat_push_kids(tail(rks), flag, cons(cons(head(rks), flag), rem))

# Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
# under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
def xa_mpat_validate_loop(stk, stbl):
    if (stk is None):
        return True
    else:
        p = head(head(stk))
        inor = tail(head(stk))
        rem = tail(stk)
        hn = xa_mpat_hn(p)
        if al_equal(hn, "record"):
            fs = head(xa_mpat_parse_rec(p))
            _vb = xa_mpat_chk_var_binders(fs, stbl)
            if (al_truthy(inor) and al_truthy(xa_mpat_has_dflt_p(fs))):
                raise RuntimeError("Match error: record pattern defaults are not allowed inside an or pattern")
            else:
                return xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_field_subs(fs, None)), inor, rem), stbl)
        elif al_equal(hn, "or"):
            return xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_kids(p)), True, rem), stbl)
        else:
            return xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_kids(p)), inor, rem), stbl)

# Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
# instead of binding the field.
def xa_mpat_chk_var_binders(fs, stbl):
    if (fs is None):
        return True
    elif al_truthy((
        lambda f:
            (
                (
                    symbolp(nth(2, f)) and
                    (
                        al_bool((not (nth(2, f) is None))) and
                        pairp(xa_sb_get_val(("__data_var:" + string_downcase(str(nth(2, f)))), stbl))
                    )
                )
                if al_truthy(al_or(nth(4, f), lambda: al_equal(nth(1, f), "dflt")))
                else None
            )
    )(head(fs))):
        f = head(fs)
        if al_truthy(nth(4, f)):
            raise RuntimeError(("Match error: record pattern pun (" + (head(f) + (") names a variant; write (" + (head(f) + " name)")))))
        else:
            raise RuntimeError(("Match error: record pattern default for " + (head(f) + " needs a binder or _ (a variant is not a binder)")))
    else:
        return xa_mpat_chk_var_binders(tail(fs), stbl)

# Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
# is safe on malformed input.
def xa_mpat_has_loop(stk, want_rec):
    if (stk is None):
        return None
    else:
        p = head(stk)
        rem = tail(stk)
        hn = xa_mpat_hn(p)
        if al_equal(hn, "record"):
            return True
        elif al_equal(hn, ":"):
            if al_truthy(want_rec):
                return xa_mpat_has_loop((cons(nth(1, p), rem) if pairp(tail(p)) else rem), want_rec)
            else:
                return True
        elif (al_equal(hn, "") or al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xa_mpat_has_loop(rem, want_rec)
        elif al_truthy(xa_proper_list_p(tail(p))):
            return xa_mpat_has_loop(xa_rev_prepend(tail(p), rem), want_rec)
        else:
            return xa_mpat_has_loop(rem, want_rec)

# True when a pattern contains a record or type pattern at any depth.
def xa_mpat_rich_p(p):
    return xa_mpat_has_loop([p], None)

# True when a pattern contains a record pattern at any depth.
def xa_mpat_has_rec_p(p):
    return xa_mpat_has_loop([p], True)

# Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
# `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
# and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
def xa_mpat_view_eval(p, mode, kstk):
    hn = xa_mpat_hn(p)
    if (al_equal(hn, "") or
        al_equal(hn, "quote") or
        al_equal(hn, "__xa_vec_lit") or
        (xa_proper_list_p(p) is None)):
        return xa_mpat_view_cont(p, mode, kstk)
    elif (al_equal(mode, "mat") and (al_equal(hn, "record") or al_equal(hn, ":"))):
        return xa_mpat_view_cont([sym("quote"), sym("__xa_rich")], mode, kstk)
    elif al_equal(hn, ":"):
        return xa_mpat_view_eval(head(xa_mpat_parse_ty(p)), mode, kstk)
    elif al_equal(hn, "record"):
        return xa_mpat_view_list(sym("vec"), xa_mpat_field_subs(head(xa_mpat_parse_rec(p)), None), mode, kstk)
    else:
        return xa_mpat_view_list(head(p), tail(p), mode, kstk)

# Starts the rewrite of the items of a compound pattern headed by `hd`.
def xa_mpat_view_list(hd, items, mode, kstk):
    if (items is None):
        return xa_mpat_view_cont([hd], mode, kstk)
    else:
        return xa_mpat_view_eval(head(items), mode, cons([[hd], tail(items)], kstk))

# Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten.
def xa_mpat_view_cont(val, mode, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        ndone = cons(val, nth(0, fr))
        todo = nth(1, fr)
        if pairp(todo):
            return xa_mpat_view_eval(head(todo), mode, cons([ndone, tail(todo)], tail(kstk)))
        else:
            return xa_mpat_view_cont(reverse(ndone), mode, tail(kstk))

# Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view.
def xa_mpat_view_scls(scls, mode, acc):
    if (scls is None):
        return reverse(acc)
    else:
        cl = head(scls)
        return xa_mpat_view_scls(tail(scls), mode, cons(cons(xa_mpat_view_eval(head(cl), mode, None), tail(cl)), acc))

# Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view.
def xa_mpat_binders(p, allow_adt, stbl):
    vw = xa_mpat_view_eval(p, "dup", None)
    return xa_mac_strs_to_syms(
        reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([vw], allow_adt, stbl, None)], None)),
        None
    )

# Rebuilds a record field item around a rewritten sub-pattern `s`.
def xa_mpat_field_item(f, s):
    k = string_to_symbol(head(f))
    mode = nth(1, f)
    if al_equal(mode, "req"):
        return [k, s]
    elif al_equal(mode, "opt"):
        return [k, sym(":opt"), s]
    else:
        return [k, sym(":opt"), s, nth(3, f)]

# Rebuilds record field items from parsed fields and rewritten sub-patterns (same order).
def xa_mpat_field_items(fs, subs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xa_mpat_field_items(tail(fs), tail(subs), cons(xa_mpat_field_item(head(fs), head(subs)), acc))

# Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`.
def xa_mpat_decompose(p):
    hn = xa_mpat_hn(p)
    if al_equal(hn, ":"):
        pt = xa_mpat_parse_ty(p)
        return cons([":", head(p), tail(pt)], [head(pt)])
    elif al_equal(hn, "record"):
        pr = xa_mpat_parse_rec(p)
        return cons(["rec", head(p), head(pr), nth(1, pr)], xa_mpat_field_subs(head(pr), None))
    else:
        return cons(["gen", head(p)], tail(p))

# Inverse of `xa-mpat-decompose` over rewritten kids.
def xa_mpat_recompose(data, kids):
    kind = head(data)
    if al_equal(kind, ":"):
        return [nth(1, data), head(kids), nth(2, data)]
    elif al_equal(kind, "rec"):
        items = xa_mpat_field_items(nth(2, data), kids, None)
        return cons(nth(1, data), (xa_append_fast(items, [sym("&open")]) if al_truthy(nth(3, data)) else items))
    else:
        return cons(nth(1, data), kids)

# Prepends every alternative of one child to one partial reversed kid list.
def xa_mpat_cross_one(part, alts, acc):
    if (alts is None):
        return acc
    else:
        return xa_mpat_cross_one(part, tail(alts), cons(cons(head(alts), part), acc))

# Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128).
def xa_mpat_cross(parts, alts, acc):
    if (xa_list_len(acc) > 128):
        raise RuntimeError("Match error: or-pattern expansion exceeds 128 branches")
    elif (parts is None):
        return reverse(acc)
    else:
        return xa_mpat_cross(tail(parts), alts, xa_mpat_cross_one(head(parts), alts, acc))

# Recomposes every partial kid list into a full pattern.
def xa_mpat_recompose_all(data, parts, acc):
    if (parts is None):
        return reverse(acc)
    else:
        return xa_mpat_recompose_all(data, tail(parts), cons(xa_mpat_recompose(data, reverse(head(parts))), acc))

# Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
# positions (never types, keys or defaults).
def xa_mpat_alts_eval(p, kstk):
    hn = xa_mpat_hn(p)
    if (al_equal(hn, "") or
        al_equal(hn, "quote") or
        al_equal(hn, "__xa_vec_lit") or
        (xa_proper_list_p(p) is None)):
        return xa_mpat_alts_cont([p], kstk)
    elif al_equal(hn, "or"):
        if (tail(p) is None):
            return xa_mpat_alts_cont(None, kstk)
        else:
            return xa_mpat_alts_eval(nth(1, p), cons(["or", None, tail(tail(p))], kstk))
    else:
        dk = xa_mpat_decompose(p)
        if (tail(dk) is None):
            return xa_mpat_alts_cont([p], kstk)
        else:
            return xa_mpat_alts_eval(head(tail(dk)), cons(["cmp", head(dk), [None], tail(tail(dk))], kstk))

# Continuation of `xa-mpat-alts-eval` combining child alternatives.
def xa_mpat_alts_cont(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), "or"):
            acc = xa_append_fast(nth(1, fr), val)
            todo = nth(2, fr)
            if (xa_list_len(acc) > 128):
                raise RuntimeError("Match error: or-pattern expansion exceeds 128 branches")
            elif (todo is None):
                return xa_mpat_alts_cont(acc, rem)
            else:
                return xa_mpat_alts_eval(head(todo), cons(["or", acc, tail(todo)], rem))
        else:
            parts = xa_mpat_cross(nth(2, fr), val, None)
            todo = nth(3, fr)
            if (todo is None):
                return xa_mpat_alts_cont(xa_mpat_recompose_all(nth(1, fr), parts, None), rem)
            else:
                return xa_mpat_alts_eval(head(todo), cons(["cmp", nth(1, fr), parts, tail(todo)], rem))

# Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...).
def xa_mpat_untestable(rt):
    raise RuntimeError(("Match error: type pattern cannot test " + format_sexp(rt)))

# Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`.
def xa_mpat_fix_test(v):
    return [
        sym("and"),
        [sym("__xa_b_numberp"), v],
        [sym("__xa_b_not"), [sym("__xa_b_f64p"), v]],
        [sym("__xa_b_>="), v, -1152921504606846976],
        [sym("__xa_b_<="), v, 1152921504606846975]
    ]

# Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
# strict everywhere: exactly `t` or `nil`.
def xa_mpat_tt_prim(nm, v):
    if al_equal(nm, "any"):
        return True
    elif al_truthy(xa_str_in(nm, "i64", "fixnum")):
        return xa_mpat_fix_test(v)
    elif al_truthy(xa_str_in(nm, "int", "integer")):
        return [sym("and"), [sym("__xa_b_numberp"), v], [sym("__xa_b_not"), [sym("__xa_b_f64p"), v]]]
    elif al_truthy(xa_str_in(nm, "num", "number")):
        return [sym("or"), [sym("__xa_b_numberp"), v], [sym("__xa_b_f64p"), v]]
    elif al_truthy(xa_str_in(nm, "f64", "float")):
        return [sym("__xa_b_f64p"), v]
    elif al_truthy(xa_str_in(nm, "str", "string")):
        return [sym("__xa_b_stringp"), v]
    elif al_truthy(xa_str_in(nm, "sym", "symbol")):
        return [sym("__xa_b_symbolp"), v]
    elif al_truthy(xa_str_in(nm, "bool", "boolean")):
        return [sym("or"), [sym("__xa_b_eq"), v, [sym("quote"), True]], [sym("__xa_b_null"), v]]
    elif al_equal(nm, "nil"):
        return [sym("__xa_b_null"), v]
    elif al_equal(nm, "list"):
        return [sym("or"), [sym("__xa_b_null"), v], [sym("__xa_b_pairp"), v]]
    elif al_equal(nm, "pair"):
        return [sym("__xa_b_pairp"), v]
    elif al_truthy(xa_str_in(nm, "vec", "vector", "tuple")):
        return [sym("__xa_b_vecp"), v]
    elif al_equal(nm, "map"):
        return [sym("__xa_b_mapp"), v]
    elif al_truthy(xa_str_in(nm, "fn", "function")):
        return [sym("__xa_b_functionp"), v]
    elif al_truthy(xa_str_in(
        nm,
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid",
        "future",
        "pvec",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
    )):
        return xa_inline_type_guard_base(v, nm, None)
    else:
        return None

# A list of `n` wildcard patterns.
def xa_mpat_wilds(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_mpat_wilds((n - 1), cons(sym("_"), acc))

# Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`.
def xa_mpat_tt_variants(vmeta, v, stbl, gid, acc):
    if (vmeta is None):
        return cons(xa_mac_mk_or(reverse(acc)), gid)
    else:
        ent = head(vmeta)
        vs = string_to_symbol(head(ent))
        nf = xa_list_len(nth(2, ent))
        tr = xa_mac_pt_eval(
            (vs if al_equal(nf, 0) else cons(vs, xa_mpat_wilds(nf, None))),
            v,
            True,
            None,
            stbl,
            gid
        )
        return xa_mpat_tt_variants(tail(vmeta), v, stbl, tail(tr), cons(head(tr), acc))

# Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
# structs), or nil when `nm` names neither.
def xa_mpat_tt_nominal(nm, v, stbl, gid):
    drec = xa_sb_get_val(("__data_type:" + nm), stbl)
    shit = xa_avl_get(nm, stbl)
    if pairp(drec):
        return xa_mpat_tt_variants(nth(2, drec), v, stbl, gid, None)
    elif ((not (shit is None)) and
        pairp(tail(shit)) and
        symbolp(head(tail(shit))) and
        numberp(tail(tail(shit)))):
        return xa_mac_pt_eval(
            cons(string_to_symbol(nm), xa_mpat_wilds(tail(tail(shit)), None)),
            v,
            None,
            None,
            stbl,
            gid
        )
    else:
        return None

# Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first.
def xa_mpat_tt_name(rt, v, stbl, gid):
    nm = string_downcase(str(rt))
    nom = (
        xa_mpat_tt_nominal(nm, v, stbl, gid)
        if ((xa_builtin_type_name_p(nm) is None) or al_truthy(xa_num_prim_name_p(nm)))
        else None
    )
    if (not (nom is None)):
        return nom
    else:
        pt = xa_mpat_tt_prim(nm, v)
        if (pt is None):
            return xa_mpat_untestable(rt)
        else:
            return cons(pt, gid)

# True for an inline refinement spec `(Base binder pred ...)` over a builtin base.
def xa_mpat_refine_form_p(rt):
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda s:
                                    (
                                        al_or(xa_builtin_type_name_p(s), lambda: xa_num_prim_name_p(s))
                                        if (xa_ref_param_head_p(s) is None)
                                        else None
                                    )
                            )(string_downcase(str(head(rt))))
                            if pairp(nth(2, rt))
                            else None
                        )
                        if (not (nth(1, rt) is None))
                        else None
                    )
                    if symbolp(nth(1, rt))
                    else None
                )
                if symbolp(head(rt))
                else None
            )
            if (xa_list_len(rt) >= 3)
            else None
        )
        if al_truthy(xa_proper_list_p(rt))
        else None
    )

# Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`.
def xa_mpat_tt_rec_start(rt, v, stbl, gid, kstk):
    pr = xa_rec_parse(rt)
    fr = ["rec", v, nth(0, pr), None, None, 0, None, al_bool((not al_truthy(nth(1, pr)))), None]
    return xa_mpat_tt_rec_next(fr, stbl, gid, kstk)

# Emits the probes of the next record field and evaluates its type test, or finishes the record test.
def xa_mpat_tt_rec_next(fr, stbl, gid, kstk):
    v = nth(1, fr)
    fields = nth(2, fr)
    if (fields is None):
        return xa_mpat_tt_cont(xa_mpat_tt_rec_done(fr), stbl, gid, kstk)
    else:
        f = head(fields)
        qk = [sym("quote"), string_to_symbol(head(f))]
        g1 = xa_mac_gensym(gid)
        g2 = xa_mac_gensym(tail(g1))
        r = head(g1)
        h = head(g2)
        bnds = cons(
            [h, [sym("if"), r, True, xa_mpat_many([sym("__xa_b_map-has"), v, qk])]],
            cons([r, xa_mpat_many([sym("__xa_b_map-get"), v, qk])], nth(4, fr))
        )
        nfr = ["rec", v, tail(fields), nth(3, fr), bnds, nth(5, fr), nth(6, fr), nth(7, fr), [r, h, nth(1, f)]]
        return xa_mpat_tt_eval(nth(2, f), r, stbl, tail(g2), cons(nfr, kstk))

# Closes a record test frame into its final expression.
def xa_mpat_tt_rec_done(fr):
    v = nth(1, fr)
    conj = nth(3, fr)
    cnt = xa_mpat_count_expr(nth(5, fr), nth(6, fr))
    conj2 = (
        cons([sym("__xa_b_fx="), xa_mpat_many([sym("__xa_b_map-len"), v]), cnt], conj)
        if al_truthy(nth(7, fr))
        else conj
    )
    body = xa_mac_mk_and(reverse(conj2))
    if ((nth(4, fr) is None) and al_eq(body, True)):
        return [sym("__xa_b_mapp"), v]
    else:
        return [sym("and"), [sym("__xa_b_mapp"), v], [sym("let*"), reverse(nth(4, fr)), body]]

# Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds.
def xa_mpat_count_expr(nreq, hs):
    if (hs is None):
        return nreq
    else:
        return xa_mpat_count_expr([sym("__xa_b_fx+"), nreq, [sym("if"), head(hs), 1, 0]], tail(hs))

# Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
def xa_mpat_tt_eval(rt, v, stbl, gid, kstk):
    if (rt is None):
        return xa_mpat_tt_cont([sym("__xa_b_null"), v], stbl, gid, kstk)
    elif (symbolp(rt) and al_truthy(xa_trdyn_name_p(string_downcase(str(rt))))):
        return xa_trdyn_pat_untestable(string_downcase(str(rt)))
    elif (pairp(rt) and symbolp(head(rt)) and al_truthy(xa_trdyn_name_p(string_downcase(str(head(rt)))))):
        return xa_trdyn_pat_untestable(string_downcase(str(head(rt))))
    elif (not (xa_nt_step_name(rt, stbl) is None)):
        return xa_mpat_tt_cont(xa_nt_rep_test(v, head(xa_nt_rep(xa_nt_step_name(rt, stbl), stbl)), stbl), stbl, gid, kstk)
    elif symbolp(rt):
        r = xa_mpat_tt_name(rt, v, stbl, gid)
        return xa_mpat_tt_cont(head(r), stbl, tail(r), kstk)
    elif (pairp(rt) and symbolp(head(rt)) and (not (head(rt) is None))):
        hs = string_downcase(str(head(rt)))
        if al_equal(hs, "quote"):
            return xa_mpat_tt_cont(xa_sym_guard_ast(v, xa_sym_type_quote_name(rt)), stbl, gid, kstk)
        elif al_equal(hs, "or"):
            if (tail(rt) is None):
                return xa_mpat_tt_cont(None, stbl, gid, kstk)
            else:
                return xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, cons(["or", None, tail(tail(rt)), v], kstk))
        elif al_equal(hs, "?"):
            if pairp(tail(rt)):
                return xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, cons(["opt", v], kstk))
            else:
                return xa_mpat_untestable(rt)
        elif al_truthy(xa_rec_type_p(rt)):
            return xa_mpat_tt_rec_start(rt, v, stbl, gid, kstk)
        elif al_equal(hs, "__xa_refined"):
            return xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, kstk)
        elif (al_equal(hs, "struct") and
            pairp(tail(rt)) and
            symbolp(nth(1, rt)) and
            (tail(tail(rt)) is None)):
            return xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, kstk)
        elif (not (xa_vecn_parse(rt) is None)):
            vk = nth(0, xa_vecn_parse(rt))
            return xa_mpat_tt_cont(([sym("__xa_b_vecp"), v] if al_equal(vk, "vec") else xa_mpat_tt_prim(vk, v)), stbl, gid, kstk)
        elif al_truthy(xa_type_is_unique_p(rt)):
            return xa_mpat_tt_eval(string_to_symbol(xa_type_unique_base(rt)), v, stbl, gid, kstk)
        elif al_truthy(xa_mpat_refine_form_p(rt)):
            return xa_mpat_tt_eval(head(rt), v, stbl, gid, kstk)
        elif al_truthy(xa_str_in(
            hs,
            "vec",
            "vector",
            "list",
            "map",
            "pvec",
            "pair",
            "tuple",
            "pid",
            "future",
            "fn",
            "function"
        )):
            return xa_mpat_tt_cont(xa_mpat_tt_prim(hs, v), stbl, gid, kstk)
        else:
            nom = xa_mpat_tt_nominal(hs, v, stbl, gid)
            if (nom is None):
                return xa_mpat_untestable(rt)
            else:
                return xa_mpat_tt_cont(head(nom), stbl, tail(nom), kstk)
    else:
        return xa_mpat_untestable(rt)

# Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts.
def xa_mpat_tt_cont(val, stbl, gid, kstk):
    if (kstk is None):
        return cons(val, gid)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, "or"):
            done = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mpat_tt_cont(xa_mac_mk_or(reverse(done)), stbl, gid, rem)
            else:
                return xa_mpat_tt_eval(head(todo), nth(3, fr), stbl, gid, cons(["or", done, tail(todo), nth(3, fr)], rem))
        elif al_equal(kind, "opt"):
            return xa_mpat_tt_cont((True if al_eq(val, True) else [sym("or"), [sym("__xa_b_null"), nth(1, fr)], val]), stbl, gid, rem)
        else:
            cur = nth(8, fr)
            h = nth(1, cur)
            req = nth(2, cur)
            conj = (cons((h if al_eq(val, True) else [sym("and"), h, val]), nth(3, fr)) if al_truthy(req) else (nth(3, fr) if al_eq(val, True) else cons([sym("if"), h, val, True], nth(3, fr))))
            nreq = ((nth(5, fr) + 1) if al_truthy(req) else nth(5, fr))
            hs = (nth(6, fr) if al_truthy(req) else cons(h, nth(6, fr)))
            nfr = ["rec", nth(1, fr), nth(2, fr), conj, nth(4, fr), nreq, hs, nth(7, fr), None]
            return xa_mpat_tt_rec_next(nfr, stbl, gid, rem)

# Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
def xa_mpat_type_test(rt, v, stbl, gid):
    return xa_mpat_tt_eval(rt, v, stbl, gid, None)

# True for the wildcard symbol `_`.
def xa_mpat_wild_p(p):
    return (symbolp(p) and (al_bool((not (p is None))) and al_equal(str(p), "_")))

# Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`.
def xa_mpat_fsdx(msdx, kstr, mode, pri, rsum):
    return xa_mpat_mark(None, [sym("__xa_mfld"), msdx, string_to_symbol(kstr), mode, pri, rsum])

# Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
# `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
def xa_mpat_pc_slots(kids, i, v, sdx, rds, sds, stk, steps, gid):
    if (kids is None):
        return [stk, steps, gid]
    else:
        k = head(kids)
        if al_truthy(xa_mpat_wild_p(k)):
            return xa_mpat_pc_slots(tail(kids), (i + 1), v, sdx, tail(rds), tail(sds), stk, steps, gid)
        else:
            gp = xa_mac_gensym(gid)
            tmp = head(gp)
            return xa_mpat_pc_slots(tail(kids), (i + 1), v, sdx, tail(rds), tail(sds), cons([0, k, tmp, head(sds), None], stk), cons([sym("b"), tmp, xa_mpat_many(head(rds))], steps), tail(gp))

# Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`.
def xa_mpat_vref_reads(n, i, v, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_mpat_vref_reads((n - 1), (i + 1), v, cons([sym("__xa_b_vec-ref"), v, i], acc))

# Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field.
def xa_mpat_var_sds(n, i, vs, nsdx, vname, stbl, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_mpat_var_sds((n - 1), (i + 1), vs, nsdx, vname, stbl, cons([sym("let"), [[vs, nsdx]], xa_mac_adt_fld_proj(vs, i, vname, stbl)], acc))

# Reverses kid items so the first kid is processed first.
def xa_mpat_rev_items(stk0, stk):
    if (stk0 is None):
        return stk
    else:
        return xa_mpat_rev_items(tail(stk0), cons(head(stk0), stk))

# Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
# value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
# checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
# newtype over the nominal); a struct's fields then read that narrowed value.
def xa_mpat_pc_nominal(p, v, sdx, apri, rem, steps, gid, ctx):
    stbl = nth(3, ctx)
    hn = xa_mpat_hn(p)
    args = tail(p)
    shit = xa_avl_get(hn, stbl)
    vrec = (xa_sb_get_val(("__data_var:" + hn), stbl) if (shit is None) else None)
    nf = (tail(tail(shit)) if (not (shit is None)) else (xa_list_len(nth(3, vrec)) if pairp(vrec) else -1))
    if ((nf < 0) or (not al_equal(nf, xa_list_len(args)))):
        _e = xa_mac_pt_eval(p, v, True, None, stbl, gid)
        return [rem, steps, gid]
    else:
        hr = xa_mac_pt_eval(cons(head(p), xa_mpat_wilds(nf, None)), v, True, None, stbl, gid)
        steps1 = (steps if al_eq(head(hr), True) else cons([True, head(hr)], steps))
        gp = xa_mac_gensym(tail(hr))
        rds = xa_mpat_vref_reads(nf, 1, v, None)
        sds = (
            xa_mpat_var_sds(nf, 1, head(gp), xa_mpat_mark(sdx, [sym("__xa_mty"), string_to_symbol(nth(0, vrec)), None, sym("variant"), string_to_symbol(hn), apri]), hn, stbl, None)
            if (shit is None)
            else xa_mpat_vref_reads(nf, 1, xa_mpat_mark(sdx, [sym("__xa_mty"), string_to_symbol(hn), None, sym("struct"), string_to_symbol(hn), apri]), None)
        )
        r = xa_mpat_pc_slots(args, 1, v, sdx, rds, sds, None, steps1, tail(gp))
        return [xa_mpat_rev_items(nth(0, r), rem), nth(1, r), nth(2, r)]

# True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`.
def xa_mpat_nom_in_stbl_p(nm, stbl):
    shit = xa_avl_get(nm, stbl)
    return (
        pairp(xa_sb_get_val(("__data_type:" + nm), stbl)) or
        (
            al_bool((not (shit is None))) and
            (pairp(tail(shit)) and (symbolp(head(tail(shit))) and numberp(tail(tail(shit)))))
        )
    )

# Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
# (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
def xa_mpat_rawt_nonnil_loop(stk, stbl, tps):
    if (stk is None):
        return True
    else:
        rt = head(stk)
        rem = tail(stk)
        if (rt is None):
            return None
        elif symbolp(rt):
            nm = string_downcase(str(rt))
            if (((tps is None) or (xa_sb_has_p(nm, tps) is None)) and
                (al_truthy(xa_str_in(
                        nm,
                        "i64",
                        "fixnum",
                        "int",
                        "integer",
                        "num",
                        "number",
                        "f64",
                        "float",
                        "str",
                        "string",
                        "pair",
                        "vec",
                        "vector",
                        "tuple",
                        "pvec",
                        "map",
                        "fn",
                        "function",
                        "slice",
                        "strbuf",
                        "ext-bytes",
                        "mut-bytes",
                        "pid",
                        "future",
                        "i64-vec",
                        "f64-vec",
                        "f32-vec",
                        "i32-vec",
                        "u8-vec"
                    )) or
                    al_truthy(xa_mpat_nom_in_stbl_p(nm, stbl)))):
                return xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            else:
                return None
        elif (pairp(rt) and
            al_truthy(xa_proper_list_p(rt)) and
            symbolp(head(rt)) and
            (not (head(rt) is None))):
            hs = string_downcase(str(head(rt)))
            if ((not (tps is None)) and (not (xa_sb_has_p(hs, tps) is None))):
                return None
            elif al_truthy(xa_rec_type_p(rt)):
                return xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            elif al_equal(hs, "__xa_refined"):
                if pairp(tail(rt)):
                    return xa_mpat_rawt_nonnil_loop(cons(nth(1, rt), rem), stbl, tps)
                else:
                    return None
            elif al_equal(hs, "struct"):
                if (pairp(tail(rt)) and symbolp(nth(1, rt))):
                    return xa_mpat_rawt_nonnil_loop(cons(nth(1, rt), rem), stbl, tps)
                else:
                    return None
            elif al_equal(hs, "or"):
                if pairp(tail(rt)):
                    return xa_mpat_rawt_nonnil_loop(xa_append_fast(tail(rt), rem), stbl, tps)
                else:
                    return None
            elif al_truthy(xa_str_in(
                hs,
                "vec",
                "vector",
                "map",
                "pvec",
                "pair",
                "tuple",
                "pid",
                "future",
                "fn",
                "function",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "!vec",
                "!map",
                "!i64-vec",
                "!f64-vec",
                "!f32-vec",
                "!i32-vec",
                "!u8-vec",
                "&vec",
                "&map",
                "&i64-vec",
                "&f64-vec",
                "&f32-vec",
                "&i32-vec",
                "&u8-vec"
            )):
                return xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            elif al_truthy(xa_mpat_refine_form_p(rt)):
                return xa_mpat_rawt_nonnil_loop(cons(head(rt), rem), stbl, tps)
            elif al_truthy(xa_mpat_nom_in_stbl_p(hs, stbl)):
                return xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            else:
                return None
        else:
            return None

# True when every runtime value passing raw type `rt`'s guard is provably non-`nil`.
def xa_mpat_rawt_nonnil_p(rt, stbl):
    return xa_mpat_rawt_nonnil_loop([rt], stbl, xa_sb_get_val("__fn_tparams", stbl))

# True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
# `map-has` presence test without changing absent vs present-`nil` behavior.
def xa_mpat_rejects_nil_p(p, allow_adt, stbl):
    if (p is None):
        return None
    elif (al_eq(p, True) or stringp(p) or numberp(p) or f64p(p)):
        return True
    elif symbolp(p):
        s = string_downcase(str(p))
        return (
            True
            if al_equal(s, "t")
            else (
                (
                    al_bool((not al_truthy(xa_str_in(s, "nil", "_")))) and
                    pairp(xa_sb_get_val(("__data_var:" + s), stbl))
                )
                if al_truthy(allow_adt)
                else None
            )
        )
    elif pairp(p):
        hn = xa_mpat_hn(p)
        if al_equal(hn, "quote"):
            return (pairp(tail(p)) and al_bool((not (nth(1, p) is None))))
        elif (al_equal(hn, "__xa_vec_lit") or al_truthy(xa_str_in(hn, "cons", "vec", "record"))):
            return True
        elif al_equal(hn, "list"):
            return pairp(tail(p))
        elif al_equal(hn, ":"):
            if (al_truthy(xa_proper_list_p(p)) and al_equal(xa_list_len(p), 3)):
                if al_truthy(xa_mpat_rawt_nonnil_p(nth(2, p), stbl)):
                    return True
                else:
                    return xa_mpat_rejects_nil_p(nth(1, p), allow_adt, stbl)
            else:
                return None
        else:
            return xa_mpat_nom_in_stbl_p(hn, stbl)
    else:
        return None

# Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
# non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
def xa_mpat_srt_fields_loop(items, acc):
    if (items is None):
        return reverse(acc)
    elif (not pairp(items)):
        return None
    elif al_truthy(xa_rec_sym_is_p(head(items), "&open")):
        if ((tail(items) is None) or ((tail(tail(items)) is None) and symbolp(nth(1, items)))):
            return reverse(acc)
        else:
            return None
    else:
        it = head(items)
        if (pairp(it) and al_truthy(xa_proper_list_p(it))):
            kstr = xa_rec_kw_name(head(it))
            n = xa_list_len(it)
            if (kstr is None):
                return None
            elif al_equal(n, 2):
                return xa_mpat_srt_fields_loop(tail(items), cons([kstr, True, nth(1, it)], acc))
            elif (al_equal(n, 3) and al_truthy(xa_rec_sym_is_p(nth(1, it), ":opt"))):
                return xa_mpat_srt_fields_loop(tail(items), cons([kstr, None, nth(2, it)], acc))
            else:
                return None
        else:
            return None

# Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil.
def xa_mpat_srt_rec(srt):
    if (al_truthy(xa_rec_type_p(srt)) and al_truthy(xa_proper_list_p(srt))):
        fs = xa_mpat_srt_fields_loop(tail(srt), None)
        if ((not (fs is None)) or
            (tail(srt) is None) or
            al_truthy(xa_rec_sym_is_p(head(tail(srt)), "&open"))):
            return cons(True, fs)
        else:
            return None
    else:
        return None

# Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
# `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
def xa_mpat_field_hkind(f, closed, top, ctx):
    kstr = head(f)
    mode = nth(1, f)
    rinfo = (nth(4, ctx) if al_truthy(top) else None)
    rf = (xa_rec_field_of(tail(rinfo), kstr) if (pairp(rinfo) and (not (tail(rinfo) is None))) else None)
    fnn = (xa_mpat_rawt_nonnil_p(nth(2, rf), nth(3, ctx)) if (not (rf is None)) else None)
    freq = (nth(1, rf) if al_truthy(fnn) else None)
    if al_equal(mode, "req"):
        if al_truthy(freq):
            return sym("always")
        elif al_truthy(xa_mpat_rejects_nil_p(nth(2, f), nth(2, ctx), nth(3, ctx))):
            return sym("skip")
        elif al_truthy(fnn):
            return sym("rk")
        else:
            return sym("has")
    elif al_equal(mode, "opt"):
        if (not al_truthy(closed)):
            return sym("none")
        elif al_truthy(freq):
            return sym("always")
        elif al_truthy(fnn):
            return sym("rk")
        else:
            return sym("has")
    else:
        if al_truthy(fnn):
            return sym("rk")
        else:
            return sym("has")

# Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order.
def xa_mpat_pc_fields(fs, m, msdx, top, closed, rsum, ctx, items, hks, nreq, gid):
    if (fs is None):
        return [reverse(items), hks, nreq, gid]
    else:
        f = head(fs)
        kstr = head(f)
        mode = nth(1, f)
        fcache = (nth(5, ctx) if al_truthy(top) else None)
        cached = (None if (fcache is None) else xa_sb_get_val(kstr, fcache))
        g1 = (xa_mac_gensym(gid) if (cached is None) else cons(cached, gid))
        rk = head(g1)
        hkd = xa_mpat_field_hkind(f, closed, top, ctx)
        g2 = (xa_mac_gensym(tail(g1)) if al_eq(hkd, sym("has")) else cons(None, tail(g1)))
        h = head(g2)
        defer_p = (al_bool((not al_truthy(closed))) and (al_equal(mode, "dflt") and al_bool((cached is None))))
        hks1 = (
            (cons(h, hks) if al_eq(hkd, sym("has")) else (cons(rk, hks) if al_eq(hkd, sym("rk")) else hks))
            if (al_truthy(closed) and (not al_equal(mode, "req")))
            else hks
        )
        nreq1 = (
            (nreq + 1)
            if (al_equal(mode, "req") or (al_truthy(closed) and al_eq(hkd, sym("always"))))
            else nreq
        )
        return xa_mpat_pc_fields(tail(fs), m, msdx, top, closed, rsum, ctx, cons([1, f, m, msdx, rk, h, top, cached, hkd, defer_p, rsum], items), hks1, nreq1, tail(g2))

# Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
# per-field probe items and the closed count test.
def xa_mpat_pc_record(p, v, sdx, top, rem, steps, gid, ctx):
    pr = xa_mpat_parse_rec(p)
    closed = al_bool((not al_truthy(nth(1, pr))))
    rsum = xa_mpat_summary(p, nth(2, ctx), nth(3, ctx))
    sm = (nth(6, ctx) if al_truthy(top) else None)
    steps1 = (steps if al_eq(sm, True) else (cons([True, sm], steps) if (symbolp(sm) and (not (sm is None))) else cons([True, [sym("__xa_b_mapp"), v]], steps)))
    fr = xa_mpat_pc_fields(nth(0, pr), v, sdx, top, closed, rsum, ctx, None, None, 0, gid)
    tail_2 = (cons([2, v, nth(2, fr), reverse(nth(1, fr))], rem) if al_truthy(closed) else rem)
    return [xa_mpat_rev_items(reverse(nth(0, fr)), tail_2), steps1, nth(3, fr)]

# Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
# defaulted field probes to Phase 2 so failing arms never touch them.
def xa_mpat_pc_field(it, rem, steps, dflts, gid, ctx):
    f = nth(1, it)
    m = nth(2, it)
    msdx = nth(3, it)
    rk = nth(4, it)
    hk = nth(5, it)
    pri = (nth(1, ctx) if al_truthy(nth(6, it)) else None)
    cached = nth(7, it)
    hkd = nth(8, it)
    defer_p = nth(9, it)
    rsum = nth(10, it)
    kstr = head(f)
    mode = nth(1, f)
    qk = [sym("quote"), string_to_symbol(kstr)]
    if al_truthy(defer_p):
        return [
            rem,
            steps,
            cons(
                [
                    nth(2, f),
                    rk,
                    hk,
                    nth(3, f),
                    xa_mpat_fsdx(msdx, kstr, sym("dflt"), pri, rsum),
                    msdx,
                    kstr,
                    pri,
                    m,
                    qk,
                    hkd,
                    rsum
                ],
                dflts
            ),
            gid
        ]
    else:
        s1 = (
            steps
            if (not (cached is None))
            else cons([sym("b"), rk, xa_mpat_many([sym("__xa_b_map-get"), m, qk])], steps)
        )
        s2 = (
            cons([sym("b"), hk, [sym("if"), rk, True, xa_mpat_many([sym("__xa_b_map-has"), m, qk])]], s1)
            if al_eq(hkd, sym("has"))
            else s1
        )
        pres = (hk if al_eq(hkd, sym("has")) else (rk if al_eq(hkd, sym("rk")) else None))
        if al_equal(mode, "req"):
            return [
                cons([0, nth(2, f), rk, xa_mpat_fsdx(msdx, kstr, sym("req"), pri, rsum), None], rem),
                (s2 if (pres is None) else cons([True, pres], s2)),
                dflts,
                gid
            ]
        elif al_equal(mode, "opt"):
            return [
                cons([0, nth(2, f), rk, xa_mpat_fsdx(msdx, kstr, sym("opt"), pri, rsum), None], rem),
                s2,
                dflts,
                gid
            ]
        else:
            return [
                rem,
                s2,
                cons(
                    [
                        nth(2, f),
                        rk,
                        pres,
                        nth(3, f),
                        xa_mpat_fsdx(msdx, kstr, sym("dflt"), pri, rsum),
                        msdx,
                        kstr,
                        pri,
                        None,
                        None,
                        None,
                        rsum
                    ],
                    dflts
                ),
                gid
            ]

# Compiles one pattern item; returns `(stk steps outs gid)`.
def xa_mpat_pc_pat(it, rem, steps, outs, gid, ctx):
    p = nth(1, it)
    v = nth(2, it)
    sdx = nth(3, it)
    top = nth(4, it)
    allow_adt = nth(2, ctx)
    stbl = nth(3, ctx)
    hn = xa_mpat_hn(p)
    if al_truthy(xa_mac_pat_var_sym_p(p, allow_adt, stbl)):
        return [rem, steps, cons([p, v, sdx], outs), gid]
    elif al_truthy(xa_mpat_wild_p(p)):
        return [rem, steps, outs, gid]
    elif (al_equal(hn, "") or al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        tr = xa_mac_pt_eval(p, v, allow_adt, None, stbl, gid)
        return [rem, (steps if al_eq(head(tr), True) else cons([True, head(tr)], steps)), outs, tail(tr)]
    elif al_equal(hn, "list"):
        return [cons([0, xa_mac_desugar_list(tail(p)), v, sdx, top], rem), steps, outs, gid]
    elif al_equal(hn, "cons"):
        if (not al_equal(xa_list_len(tail(p)), 2)):
            raise RuntimeError("match: cons pattern expects 2 args")
        else:
            r = xa_mpat_pc_slots(tail(p), 0, v, sdx, [[sym("__xa_b_car"), v], [sym("__xa_b_cdr"), v]], [[sym("__xa_b_car"), sdx], [sym("__xa_b_cdr"), sdx]], None, cons([True, [sym("__xa_b_pairp"), v]], steps), gid)
            return [xa_mpat_rev_items(nth(0, r), rem), nth(1, r), outs, nth(2, r)]
    elif al_equal(hn, "vec"):
        k = xa_list_len(tail(p))
        tst = [
            sym("and"),
            [sym("__xa_b_vecp"), v],
            [sym("__xa_b_fx="), xa_mpat_many([sym("__xa_b_vec-len"), v]), k]
        ]
        r = xa_mpat_pc_slots(tail(p), 0, v, sdx, xa_mpat_vref_reads(k, 0, v, None), xa_mpat_vref_reads(k, 0, sdx, None), None, cons([True, tst], steps), gid)
        return [xa_mpat_rev_items(nth(0, r), rem), nth(1, r), outs, nth(2, r)]
    elif al_equal(hn, "record"):
        r = xa_mpat_pc_record(p, v, sdx, top, rem, steps, gid, ctx)
        return [nth(0, r), nth(1, r), outs, nth(2, r)]
    elif al_equal(hn, ":"):
        pt = xa_mpat_parse_ty(p)
        pri = (nth(1, ctx) if al_truthy(top) else None)
        tsdx = xa_mpat_mark(sdx, [sym("__xa_mty"), tail(pt), pri])
        tr = xa_mpat_type_test(tail(pt), v, stbl, gid)
        chk = [True, xa_mpat_mark(True, [sym("__xa_mchk"), tsdx])]
        return [
            cons([0, head(pt), v, tsdx, None], rem),
            (cons(chk, steps) if al_eq(head(tr), True) else cons([True, head(tr)], cons(chk, steps))),
            outs,
            tail(tr)
        ]
    elif al_equal(hn, "or"):
        raise RuntimeError("Match error: internal: or pattern reached the probe compiler")
    else:
        r = xa_mpat_pc_nominal(p, v, sdx, (nth(1, ctx) if al_truthy(top) else None), rem, steps, gid, ctx)
        return [nth(0, r), nth(1, r), outs, nth(2, r)]

# Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first).
def xa_mpat_pc_loop(stk, steps, dflts, outs, gid, ctx):
    if (stk is None):
        return [steps, dflts, outs, gid]
    else:
        it = head(stk)
        rem = tail(stk)
        kind = head(it)
        if al_equal(kind, 0):
            r = xa_mpat_pc_pat(it, rem, steps, outs, gid, ctx)
            return xa_mpat_pc_loop(nth(0, r), nth(1, r), dflts, nth(2, r), nth(3, r), ctx)
        elif al_equal(kind, 1):
            r = xa_mpat_pc_field(it, rem, steps, dflts, gid, ctx)
            return xa_mpat_pc_loop(nth(0, r), nth(1, r), nth(2, r), outs, nth(3, r), ctx)
        else:
            tst = [
                sym("__xa_b_fx="),
                xa_mpat_many([sym("__xa_b_map-len"), nth(1, it)]),
                xa_mpat_count_expr(nth(2, it), nth(3, it))
            ]
            return xa_mpat_pc_loop(rem, cons([True, tst], steps), dflts, outs, gid, ctx)

# Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
# `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
def xa_mpat_pc_dflts(ds, binds, outs, gid, stbl):
    if (ds is None):
        return [reverse(binds), outs, gid]
    else:
        d = head(ds)
        x = nth(0, d)
        rk = nth(1, d)
        pres0 = nth(2, d)
        dm = nth(8, d)
        dqk = nth(9, d)
        dhkd = nth(10, d)
        b1 = (binds if (dm is None) else cons([rk, xa_mpat_many([sym("__xa_b_map-get"), dm, dqk])], binds))
        b2 = (
            cons([pres0, [sym("if"), rk, True, xa_mpat_many([sym("__xa_b_map-has"), dm, dqk])]], b1)
            if ((not (dm is None)) and al_eq(dhkd, sym("has")))
            else b1
        )
        ptest = (rk if ((not (dm is None)) and al_eq(dhkd, sym("rk"))) else pres0)
        rw = xa_mac_rw_eval(nth(3, d), None, stbl, gid)
        wrapped = xa_mpat_mark(head(rw), [sym("__xa_mdflt"), nth(5, d), string_to_symbol(nth(6, d)), nth(7, d), nth(11, d)])
        gp = xa_mac_gensym(tail(rw))
        tmp = head(gp)
        return xa_mpat_pc_dflts(tail(ds), cons([tmp, [sym("if"), ptest, rk, wrapped]], b2), (outs if al_truthy(xa_mpat_wild_p(x)) else cons([x, tmp, nth(4, d)], outs)), tail(gp), stbl)

# Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`.
def xa_mpat_probe(pat, g, ctx, gid):
    r = xa_mpat_pc_loop([[0, pat, g, g, True]], None, None, None, gid, ctx)
    d = xa_mpat_pc_dflts(reverse(nth(1, r)), None, nth(2, r), nth(3, r), nth(3, ctx))
    return [nth(0, r), nth(0, d), nth(1, d), nth(2, d)]

# Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
# (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
def xa_mpat_fold(steps, acc, fail):
    if (steps is None):
        return acc
    elif al_eq(head(head(steps)), sym("b")):
        return xa_mpat_fold(tail(steps), [sym("let"), [[nth(1, head(steps)), nth(2, head(steps))]], acc], fail)
    else:
        e = nth(1, head(steps))
        return xa_mpat_fold(tail(steps), (acc if al_eq(e, True) else (e if ((fail is None) and al_eq(acc, True)) else ([sym("and"), e, acc] if (fail is None) else [sym("if"), e, acc, fail]))), fail)

# `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively.
def xa_mpat_out_of(x, outs):
    if (outs is None):
        raise RuntimeError(("Match error: or-pattern alternatives must bind identical variables, missing " + str(x)))
    elif al_equal(string_downcase(str(head(head(outs)))), string_downcase(str(x))):
        return tail(head(outs))
    else:
        return xa_mpat_out_of(x, tail(outs))

# Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`.
def xa_mpat_outs_for(vnames, outs, tmps, sdxs):
    if (vnames is None):
        return cons(reverse(tmps), reverse(sdxs))
    else:
        o = xa_mpat_out_of(head(vnames), outs)
        return xa_mpat_outs_for(tail(vnames), outs, cons(head(o), tmps), cons(nth(1, o), sdxs))

# Success and failure results of an alternative's probe for `nv` binders.
def xa_mpat_succ(nv, tmps):
    if al_equal(nv, 0):
        return True
    elif (nv <= 7):
        return cons(sym("values"), cons([sym("quote"), True], tmps))
    else:
        return cons(sym("__xa_b_vec"), cons([sym("quote"), True], tmps))

# Failure result matching `xa-mpat-succ`.
def xa_mpat_fail(nv):
    if ((nv > 0) and (nv <= 7)):
        return cons(sym("values"), xa_mac_mk_nils((nv + 1), None))
    else:
        return None

# Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order.
def xa_mpat_alt_codes(alts, vnames, nv, ctx, gid, codes, sdxl):
    if (alts is None):
        return [reverse(codes), reverse(sdxl), gid]
    else:
        pr = xa_mpat_probe(head(alts), nth(0, ctx), ctx, gid)
        ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None)
        succ = xa_mpat_succ(nv, head(ts))
        body = (succ if (nth(1, pr) is None) else [sym("let*"), nth(1, pr), succ])
        code = xa_mpat_fold(nth(0, pr), body, xa_mpat_fail(nv))
        return xa_mpat_alt_codes(tail(alts), vnames, nv, ctx, nth(3, pr), cons(code, codes), cons(tail(ts), sdxl))

# Fresh gensyms, `n` of them; returns `(syms . gid)`.
def xa_mpat_gensyms(n, gid, acc):
    if (n <= 0):
        return cons(reverse(acc), gid)
    else:
        gp = xa_mac_gensym(gid)
        return xa_mpat_gensyms((n - 1), tail(gp), cons(head(gp), acc))

# Chains alternative probes (reversed list) so the first that matches supplies the binder values.
def xa_mpat_chain_alts(rcodes, nv, acc, gid):
    if (rcodes is None):
        return cons(acc, gid)
    else:
        c = head(rcodes)
        if al_equal(nv, 0):
            return xa_mpat_chain_alts(tail(rcodes), nv, [sym("if"), c, True, acc], gid)
        elif (nv <= 7):
            gs = xa_mpat_gensyms((nv + 1), gid, None)
            ok = head(head(gs))
            ss = tail(head(gs))
            return xa_mpat_chain_alts(tail(rcodes), nv, [
                sym("mv-let"),
                head(gs),
                c,
                [sym("if"), ok, cons(sym("values"), cons([sym("quote"), True], ss)), acc]
            ], tail(gs))
        else:
            gp = xa_mac_gensym(gid)
            return xa_mpat_chain_alts(tail(rcodes), nv, [sym("let"), [[head(gp), c]], [sym("if"), head(gp), head(gp), acc]], tail(gp))

# The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec.
def xa_mpat_msrc(sdxl, i, acc):
    if (sdxl is None):
        return cons(sym("__xa_msrc"), reverse(acc))
    else:
        d = nth(i, head(sdxl))
        return xa_mpat_msrc(tail(sdxl), i, (acc if al_truthy(xa_mpat_member_equal_p(d, acc)) else cons(d, acc)))

# True when `x` is `equal` to an element of `xs`.
def xa_mpat_member_equal_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_mpat_member_equal_p(x, tail(xs))

# Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker.
def xa_mpat_site_binds(vnames, slots, sdxl, i, acc):
    if (vnames is None):
        return reverse(acc)
    else:
        return xa_mpat_site_binds(tail(vnames), tail(slots), sdxl, (i + 1), cons([head(vnames), xa_mpat_mark(head(slots), xa_mpat_msrc(sdxl, i, None))], acc))

# Slot reads of a packed binder vector `pk` (slot 0 is the success flag).
def xa_mpat_pk_slots(n, pk, i, acc):
    if (i > n):
        return reverse(acc)
    else:
        return xa_mpat_pk_slots(n, pk, (i + 1), cons([sym("__xa_b_vec-ref"), pk, i], acc))

# Symbols occurring in an expression (explicit stack), added to an AVL set.
def xa_mpat_syms_in(stk, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xa_mpat_syms_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xa_mpat_syms_in(tail(stk), xa_avl_put(str(head(stk)), True, acc))
    else:
        return xa_mpat_syms_in(tail(stk), acc)

# Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order.
def xa_mpat_needed_binds(steps, need, acc):
    if (steps is None):
        return acc
    elif (al_eq(head(head(steps)), sym("b")) and al_truthy(xa_sb_has_p(str(nth(1, head(steps))), need))):
        return xa_mpat_needed_binds(tail(steps), xa_mpat_syms_in([nth(2, head(steps))], need), cons([nth(1, head(steps)), nth(2, head(steps))], acc))
    else:
        return xa_mpat_needed_binds(tail(steps), need, acc)

# Wraps `e` in `let*` over `bnds` when there are any.
def xa_mpat_let_star_(bnds, e):
    if (bnds is None):
        return e
    else:
        return [sym("let*"), bnds, e]

# Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
# inside the accepted branch, exactly like an ordinary pattern arm.
def xa_mpat_simple_arm(alt, vnames, hasg, guard, body, next, ctx, gid):
    pr = xa_mpat_probe(alt, nth(0, ctx), ctx, gid)
    ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None)
    tst = xa_mpat_fold(nth(0, pr), True, None)
    need = xa_mpat_syms_in(head(ts), None)
    pb = xa_mpat_needed_binds(nth(0, pr), need, None)
    sb = xa_mpat_site_binds(vnames, head(ts), [tail(ts)], 0, None)
    bnds = xa_append_fast(pb, sb)
    gb = xa_mpat_let_star_(bnds, guard)
    tb = xa_mpat_let_star_(bnds, body)
    return cons(
        (tb if (al_eq(tst, True) and (hasg is None)) else ([sym("if"), gb, tb, next] if al_eq(tst, True) else ([sym("if"), tst, tb, next] if (hasg is None) else [sym("if"), [sym("if"), tst, gb, None], tb, next]))),
        nth(3, pr)
    )

# True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat.
def xa_mpat_trivial_fail_p(e):
    return (al_bool((not pairp(e))) or al_equal(e, [sym("__xa_b_error"), "Match failure"]))

# Number of non-trivial `'t` test steps in `steps`.
def xa_mpat_count_tests(steps, acc):
    if (steps is None):
        return acc
    elif (al_eq(head(head(steps)), True) and (not al_eq(nth(1, head(steps)), True))):
        return xa_mpat_count_tests(tail(steps), (acc + 1))
    else:
        return xa_mpat_count_tests(tail(steps), acc)

# True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat).
def xa_mpat_small_expr_loop(stk, n, lim):
    if (n > lim):
        return None
    elif (stk is None):
        return True
    elif pairp(head(stk)):
        return xa_mpat_small_expr_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1), lim)
    else:
        return xa_mpat_small_expr_loop(tail(stk), (n + 1), lim)

# True when `e` fits within `lim` AST nodes.
def xa_mpat_small_expr_p(e, lim):
    return xa_mpat_small_expr_loop([e], 0, lim)

# Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
# defaults and binder bindings without `mv-let` / `values` scaffolding.
def xa_mpat_direct_rec_arm(alt, vnames, body, next, ctx, gid):
    pr = xa_mpat_probe(alt, nth(0, ctx), ctx, gid)
    ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None)
    if (xa_mpat_count_tests(nth(0, pr), 0) <= 4):
        sb = xa_mpat_site_binds(vnames, head(ts), [tail(ts)], 0, None)
        arm_body = xa_mpat_let_star_(xa_append_fast(nth(1, pr), sb), body)
        return cons(xa_mpat_fold(nth(0, pr), arm_body, next), nth(3, pr))
    else:
        nv = xa_list_len(vnames)
        succ = xa_mpat_succ(nv, head(ts))
        pbody = (succ if (nth(1, pr) is None) else [sym("let*"), nth(1, pr), succ])
        code = xa_mpat_fold(nth(0, pr), pbody, xa_mpat_fail(nv))
        sdxl = [tail(ts)]
        return xa_mpat_mv_wrap(code, sdxl, vnames, nv, None, None, body, next, nth(3, pr))

# Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression.
def xa_mpat_mv_wrap(code, sdxl, vnames, nv, hasg, guard, body, next, gid):
    if al_equal(nv, 0):
        return cons([sym("if"), ([sym("if"), code, guard, None] if al_truthy(hasg) else code), body, next], gid)
    elif (nv <= 7):
        gs = xa_mpat_gensyms((nv + 1), gid, None)
        ok = head(head(gs))
        binds = xa_mpat_site_binds(vnames, tail(head(gs)), sdxl, 0, None)
        return cons(
            [sym("mv-let"), head(gs), code, xa_mac_or_selected_arm(ok, binds, hasg, guard, body, next)],
            tail(gs)
        )
    else:
        gp = xa_mac_gensym(gid)
        pk = head(gp)
        binds = xa_mpat_site_binds(vnames, xa_mpat_pk_slots(nv, pk, 1, None), sdxl, 0, None)
        return cons(
            [sym("let"), [[pk, code]], xa_mac_or_selected_arm(pk, binds, hasg, guard, body, next)],
            tail(gp)
        )

# Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`.
def xa_mpat_rich_arm(pat, hasg, guard, body, next, ctx, gid):
    allow_adt = nth(2, ctx)
    stbl = nth(3, ctx)
    _v = xa_mpat_validate_loop([cons(pat, None)], stbl)
    vnames = xa_mpat_binders(pat, allow_adt, stbl)
    nv = xa_list_len(vnames)
    alts = xa_mpat_alts_eval(pat, None)
    if (alts is None):
        return cons(next, gid)
    elif ((tail(alts) is None) and (xa_mpat_has_rec_p(pat) is None)):
        return xa_mpat_simple_arm(head(alts), vnames, hasg, guard, body, next, ctx, gid)
    elif ((tail(alts) is None) and
        (hasg is None) and
        (nv > 0) and
        al_truthy(xa_mpat_trivial_fail_p(next))):
        return xa_mpat_direct_rec_arm(head(alts), vnames, body, next, ctx, gid)
    else:
        return xa_mpat_mv_arm(alts, vnames, nv, hasg, guard, body, next, ctx, gid)

# Arm with records or several alternatives: one probe expression yields the success flag and binder values
# (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
def xa_mpat_mv_arm(alts, vnames, nv, hasg, guard, body, next, ctx, gid):
    ac = xa_mpat_alt_codes(alts, vnames, nv, ctx, gid, None, None)
    rc = reverse(nth(0, ac))
    ch = xa_mpat_chain_alts(tail(rc), nv, head(rc), nth(2, ac))
    return xa_mpat_mv_wrap(head(ch), nth(1, ac), vnames, nv, hasg, guard, body, next, tail(ch))

# True for an irrefutable sub-pattern: a binder or `_`.
def xa_mpat_irref_p(p, allow_adt, stbl):
    return al_or(xa_mpat_wild_p(p), lambda: xa_mac_pat_var_sym_p(p, allow_adt, stbl))

# True when every pattern of `ps` is irrefutable.
def xa_mpat_all_irref_p(ps, allow_adt, stbl):
    if (ps is None):
        return True
    elif al_truthy(xa_mpat_irref_p(head(ps), allow_adt, stbl)):
        return xa_mpat_all_irref_p(tail(ps), allow_adt, stbl)
    else:
        return None

# Summary of a literal or quoted atom pattern.
def xa_mpat_sum_atom(p):
    if (p is None):
        return ["nil"]
    elif al_eq(p, True):
        return ["t"]
    elif stringp(p):
        return ["lit", "str"]
    elif f64p(p):
        return ["lit", "f64"]
    elif numberp(p):
        return ["lit", ("fix" if al_truthy(xa_fixnum_fits(p)) else "big")]
    elif (symbolp(p) and al_truthy(xa_str_in(string_downcase(str(p)), "nil"))):
        return ["nil"]
    elif (symbolp(p) and al_truthy(xa_str_in(string_downcase(str(p)), "t"))):
        return ["t"]
    elif al_equal(xa_mpat_hn(p), "quote"):
        qv = nth(1, p)
        if (qv is None):
            return ["nil"]
        elif al_eq(qv, True):
            return ["t"]
        elif symbolp(qv):
            return ["sym", str(qv)]
        elif stringp(qv):
            return ["lit", "str"]
        elif f64p(qv):
            return ["lit", "f64"]
        elif numberp(qv):
            return ["lit", ("fix" if al_truthy(xa_fixnum_fits(qv)) else "big")]
        else:
            return ["lit", "other"]
    else:
        return ["lit", "other"]

# Summary of a struct or variant pattern (`args` nil for a nullary variant symbol).
def xa_mpat_sum_nominal(hn, args, allow_adt, stbl):
    shit = xa_avl_get(hn, stbl)
    vrec = xa_sb_get_val(("__data_var:" + hn), stbl)
    if (not (shit is None)):
        return ["struct", hn, xa_mpat_all_irref_p(args, allow_adt, stbl)]
    elif pairp(vrec):
        return ["var", nth(0, vrec), hn, xa_mpat_all_irref_p(args, allow_adt, stbl)]
    else:
        return ["other"]

# Explicit-stack summary builder (records and `or` recurse through frames).
def xa_mpat_sum_eval(p, allow_adt, stbl, kstk):
    hn = xa_mpat_hn(p)
    if al_truthy(xa_mpat_irref_p(p, allow_adt, stbl)):
        return xa_mpat_sum_cont(["w"], allow_adt, stbl, kstk)
    elif (symbolp(p) and
        (not (p is None)) and
        (not al_eq(p, True)) and
        pairp(xa_sb_get_val(("__data_var:" + string_downcase(str(p))), stbl)) and
        (xa_str_in(string_downcase(str(p)), "t", "nil") is None)):
        return xa_mpat_sum_cont(xa_mpat_sum_nominal(string_downcase(str(p)), None, allow_adt, stbl), allow_adt, stbl, kstk)
    elif (al_equal(hn, "") or al_equal(hn, "quote")):
        return xa_mpat_sum_cont(xa_mpat_sum_atom(p), allow_adt, stbl, kstk)
    elif al_equal(hn, "__xa_vec_lit"):
        return xa_mpat_sum_cont(["lit", "vec"], allow_adt, stbl, kstk)
    elif (xa_proper_list_p(p) is None):
        return xa_mpat_sum_cont(["other"], allow_adt, stbl, kstk)
    elif al_equal(hn, "list"):
        return xa_mpat_sum_cont((["nil"] if (tail(p) is None) else ["pair", None]), allow_adt, stbl, kstk)
    elif al_equal(hn, "cons"):
        return xa_mpat_sum_cont(["pair", xa_mpat_all_irref_p(tail(p), allow_adt, stbl)], allow_adt, stbl, kstk)
    elif al_equal(hn, "vec"):
        return xa_mpat_sum_cont(["vec"], allow_adt, stbl, kstk)
    elif al_equal(hn, ":"):
        pt = xa_mpat_parse_ty(p)
        return xa_mpat_sum_cont(["ty", tail(pt), xa_mpat_irref_p(head(pt), allow_adt, stbl)], allow_adt, stbl, kstk)
    elif al_equal(hn, "record"):
        pr = xa_mpat_parse_rec(p)
        if (head(pr) is None):
            return xa_mpat_sum_cont(["rec", al_bool((not al_truthy(nth(1, pr)))), None], allow_adt, stbl, kstk)
        else:
            return xa_mpat_sum_eval(nth(2, head(head(pr))), allow_adt, stbl, cons(["rec", al_bool((not al_truthy(nth(1, pr)))), None, head(pr)], kstk))
    elif al_equal(hn, "or"):
        if (tail(p) is None):
            return xa_mpat_sum_cont(["or", None], allow_adt, stbl, kstk)
        else:
            return xa_mpat_sum_eval(nth(1, p), allow_adt, stbl, cons(["or", None, tail(tail(p))], kstk))
    else:
        return xa_mpat_sum_cont(xa_mpat_sum_nominal(hn, tail(p), allow_adt, stbl), allow_adt, stbl, kstk)

# Continuation of `xa-mpat-sum-eval`.
def xa_mpat_sum_cont(val, allow_adt, stbl, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), "or"):
            done = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mpat_sum_cont(["or", reverse(done)], allow_adt, stbl, rem)
            else:
                return xa_mpat_sum_eval(head(todo), allow_adt, stbl, cons(["or", done, tail(todo)], rem))
        else:
            f = head(nth(3, fr))
            done = cons([head(f), nth(1, f), val], nth(2, fr))
            todo = tail(nth(3, fr))
            if (todo is None):
                return xa_mpat_sum_cont(["rec", nth(1, fr), reverse(done)], allow_adt, stbl, rem)
            else:
                return xa_mpat_sum_eval(nth(2, head(todo)), allow_adt, stbl, cons(["rec", nth(1, fr), done, todo], rem))

# Summary of a top-level arm pattern.
def xa_mpat_summary(p, allow_adt, stbl):
    return xa_mpat_sum_eval(p, allow_adt, stbl, None)

# Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil.
def xa_mpat_sum_data(s):
    return xa_mpat_sum_data_loop([s], None)

# Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type.
def xa_mpat_sum_data_loop(stk, d):
    if (stk is None):
        return d
    elif al_equal(head(head(stk)), "var"):
        if ((d is None) or al_equal(d, nth(1, head(stk)))):
            return xa_mpat_sum_data_loop(tail(stk), nth(1, head(stk)))
        else:
            return None
    elif (al_equal(head(head(stk)), "or") and pairp(nth(1, head(stk)))):
        return xa_mpat_sum_data_loop(xa_append_fast(nth(1, head(stk)), tail(stk)), d)
    else:
        return None

# Distinct data types of top-level variant summaries.
def xa_mpat_sum_datas(sums, acc):
    if (sums is None):
        return reverse(acc)
    else:
        d = xa_mpat_sum_data(head(sums))
        return xa_mpat_sum_datas(tail(sums), (acc if ((d is None) or al_truthy(xa_mpat_member_equal_p(d, acc))) else cons(d, acc)))

# Matrix-view clauses whose top-level summary is a variant arm of data type `d`.
def xa_mpat_data_scls(mscls, sums, d, acc):
    if (mscls is None):
        return reverse(acc)
    else:
        return xa_mpat_data_scls(tail(mscls), tail(sums), d, (cons(head(mscls), acc) if al_equal(xa_mpat_sum_data(head(sums)), d) else acc))

# Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant).
def xa_mpat_missing_vars(vmeta, drec, dscls, stbl, acc):
    if (vmeta is None):
        return reverse(acc)
    else:
        vent = head(vmeta)
        vn = head(vent)
        rows = xa_mac_adt_ung_vrows(dscls, vn, None)
        raw = tail(assoc(vn, nth(5, drec)))
        types = xa_mac_mat_field_domains(nth(3, vent), raw, nth(4, drec), None, None)
        ok = (xa_mac_mat_exhaust_loop([cons(rows, types)], stbl) if (not (rows is None)) else None)
        return xa_mpat_missing_vars(tail(vmeta), drec, dscls, stbl, (acc if al_truthy(ok) else cons(vn, acc)))

# Variant names of a data type record.
def xa_mpat_vnames(vmeta, acc):
    if (vmeta is None):
        return reverse(acc)
    else:
        return xa_mpat_vnames(tail(vmeta), cons(head(head(vmeta)), acc))

# Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`.
def xa_mpat_adt_info(datas, mscls, sums, stbl, acc):
    if (datas is None):
        return reverse(acc)
    else:
        d = head(datas)
        drec = xa_sb_get_val(("__data_type:" + d), stbl)
        vmeta = (nth(2, drec) if pairp(drec) else None)
        dscls = xa_mpat_data_scls(mscls, sums, d, None)
        return xa_mpat_adt_info(tail(datas), mscls, sums, stbl, cons([d, xa_mpat_vnames(vmeta, None), xa_mpat_missing_vars(vmeta, drec, dscls, stbl, None)], acc))

# True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm.
def xa_mpat_syn_p(p):
    return (symbolp(p) and (al_bool((not (p is None))) and al_equal(str(p), "__xa_msyn")))

# Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil.
def xa_mpat_top_data(p, stbl):
    hn = (string_downcase(str(p)) if (symbolp(p) and (not (p is None)) and (not al_eq(p, True))) else ("" if al_truthy(xa_mpat_rec_p(p)) else xa_mpat_hn(p)))
    if al_equal(hn, "or"):
        if pairp(tail(p)):
            return xa_mpat_top_data(nth(1, p), stbl)
        else:
            return None
    elif al_equal(hn, ""):
        return None
    else:
        vrec = xa_sb_get_val(("__data_var:" + hn), stbl)
        if pairp(vrec):
            return nth(0, vrec)
        else:
            return None

# Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern.
def xa_mpat_top_alts(stk, acc, n):
    if ((stk is None) or (n > 4096)):
        return reverse(acc)
    elif (al_equal(xa_mpat_hn(head(stk)), "or") and al_truthy(xa_proper_list_p(tail(head(stk))))):
        return xa_mpat_top_alts(xa_append_fast(tail(head(stk)), tail(stk)), acc, (n + 1))
    else:
        return xa_mpat_top_alts(tail(stk), cons(head(stk), acc), (n + 1))

# Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`.
def xa_mpat_scan_scls(scls, stbl, rich, top, nilp, datas):
    if (scls is None):
        return [rich, top, nilp, datas]
    else:
        p = head(head(scls))
        return xa_mpat_scan_alts(tail(scls), stbl, (rich if al_truthy(rich) else xa_mpat_rich_p(p)), top, nilp, datas, xa_mpat_top_alts([p], None, 0))

# Folds the top-level alternatives of one clause into the scan state, then continues with the next clause.
def xa_mpat_scan_alts(scls, stbl, rich, top, nilp, datas, alts):
    if (alts is None):
        return xa_mpat_scan_scls(scls, stbl, rich, top, nilp, datas)
    else:
        p = head(alts)
        d = xa_mpat_top_data(p, stbl)
        return xa_mpat_scan_alts(scls, stbl, rich, (top if al_truthy(top) else al_or(xa_mpat_rec_p(p), lambda: xa_mpat_ty_p(p))), (
            nilp
            if al_truthy(nilp)
            else (al_bool((p is None)) or (symbolp(p) and al_equal(string_downcase(str(p)), "nil")))
        ), (datas if ((d is None) or al_truthy(xa_mpat_member_equal_p(d, datas))) else cons(d, datas)), tail(alts))

# Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
# data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
def xa_mpat_match_kind(scls, stbl):
    sc = xa_mpat_scan_scls(scls, stbl, None, None, None, None)
    rich = nth(0, sc)
    datas = nth(3, sc)
    if al_truthy(nth(1, sc)):
        return "typed"
    elif (al_truthy(nth(2, sc)) and (not (datas is None))):
        return "typed"
    elif (pairp(datas) and pairp(tail(datas))):
        return "typed"
    elif (al_truthy(rich) and (not (datas is None))):
        return "typed"
    elif al_truthy(rich):
        return "rich"
    else:
        return None

# Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion).
def xa_mpat_desyn_clauses(clauses, acc):
    if (clauses is None):
        return reverse(acc)
    elif ((tail(clauses) is None) and
        pairp(head(clauses)) and
        al_truthy(xa_mpat_syn_p(head(head(clauses))))):
        return reverse(cons(cons(sym("_"), tail(head(clauses))), acc))
    else:
        return xa_mpat_desyn_clauses(tail(clauses), cons(head(clauses), acc))

# Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before.
def xa_mpat_rich_loop(rscls, g, allow_adt, stbl, rinfo, fcache, sm, gid, acc):
    if (rscls is None):
        return cons(acc, gid)
    else:
        scl = head(rscls)
        pat = nth(0, scl)
        body = xa_mac_mk_progn(nth(3, scl))
        mr = (
            xa_mpat_rich_arm(pat, nth(1, scl), nth(2, scl), body, acc, [g, None, allow_adt, stbl, rinfo, fcache, sm], gid)
            if al_truthy(xa_mpat_rich_p(pat))
            else xa_mac_match_clause_one(pat, nth(1, scl), nth(2, scl), body, g, allow_adt, stbl, gid, acc)
        )
        _chk = xa_mac_sbx_chk(head(mr), stbl)
        return xa_mpat_rich_loop(tail(rscls), g, allow_adt, stbl, rinfo, fcache, sm, tail(mr), head(mr))

# Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list).
def xa_mpat_priors(scls, sums, acc, out):
    if (scls is None):
        return reverse(out)
    else:
        return xa_mpat_priors(tail(scls), tail(sums), (acc if al_truthy(nth(1, head(scls))) else cons(head(sums), acc)), cons(acc, out))

# One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
# binder arm binds the residual; record and type arms go through the probe compiler.
def xa_mpat_typed_arm(scl, sum_2, pri, g, allow_adt, stbl, rinfo, fcache, sm, gid, next):
    pat = nth(0, scl)
    hasg = nth(1, scl)
    guard = nth(2, scl)
    body = xa_mac_mk_progn(nth(3, scl))
    d = xa_mpat_sum_data(sum_2)
    if al_truthy(xa_mpat_rich_p(pat)):
        return xa_mpat_rich_arm(pat, hasg, guard, body, next, [g, pri, allow_adt, stbl, rinfo, fcache, sm], gid)
    elif (not (d is None)):
        gp = xa_mac_gensym(gid)
        vn = head(gp)
        mr = xa_mac_match_clause_one(pat, hasg, guard, body, vn, True, stbl, tail(gp), next)
        return cons(
            [
                sym("let"),
                [[vn, xa_mpat_mark(g, [sym("__xa_mty"), string_to_symbol(d), None, sym("variant")])]],
                head(mr)
            ],
            tail(mr)
        )
    elif al_truthy(xa_mac_pat_var_sym_p(pat, allow_adt, stbl)):
        b = [[pat, xa_mpat_mark(g, [sym("__xa_mty"), sym("any"), pri])]]
        return cons(
            (
                [sym("if"), [sym("let"), b, guard], [sym("let"), b, body], next]
                if al_truthy(hasg)
                else [sym("let"), b, body]
            ),
            gid
        )
    else:
        return xa_mac_match_clause_one(pat, hasg, guard, body, g, allow_adt, stbl, gid, next)

# Typed chain over reversed clauses with their summaries and priors (all reversed).
def xa_mpat_typed_loop(rscls, rsums, rpris, g, allow_adt, stbl, rinfo, fcache, sm, gid, acc):
    if (rscls is None):
        return cons(acc, gid)
    else:
        mr = xa_mpat_typed_arm(head(rscls), head(rsums), head(rpris), g, allow_adt, stbl, rinfo, fcache, sm, gid, acc)
        _chk = xa_mac_sbx_chk(head(mr), stbl)
        return xa_mpat_typed_loop(tail(rscls), tail(rsums), tail(rpris), g, allow_adt, stbl, rinfo, fcache, sm, tail(mr), head(mr))

# Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting.
def xa_mpat_count_rec_fields(fs, first_p, fset, cnts, order):
    if (fs is None):
        return [fset, cnts, order]
    else:
        k = head(head(fs))
        prev = xa_sb_get_val(k, cnts)
        nc = (1 if (prev is None) else (prev + 1))
        norder = (cons(k, order) if (prev is None) else order)
        nfset = (xa_avl_put(k, True, fset) if al_truthy(first_p) else fset)
        return xa_mpat_count_rec_fields(tail(fs), first_p, nfset, xa_avl_put(k, nc, cnts), norder)

# Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order).
def xa_mpat_run_key_stats(scls, first_p, fset, cnts, order):
    if (scls is None):
        return [fset, cnts, reverse(order)]
    else:
        fs = head(xa_mpat_parse_rec(nth(0, head(scls))))
        st = xa_mpat_count_rec_fields(fs, first_p, fset, cnts, order)
        return xa_mpat_run_key_stats(tail(scls), None, nth(0, st), nth(1, st), nth(2, st))

# Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms).
def xa_mpat_select_hoist(order, fset, cnts, lim, acc):
    if ((order is None) or (lim <= 0)):
        return reverse(acc)
    else:
        k = head(order)
        c = xa_sb_get_val(k, cnts)
        if ((c >= 2) and (al_truthy(xa_sb_has_p(k, fset)) or (c >= 3))):
            return xa_mpat_select_hoist(tail(order), fset, cnts, (lim - 1), cons(k, acc))
        else:
            return xa_mpat_select_hoist(tail(order), fset, cnts, lim, acc)

# Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order.
def xa_mpat_alloc_fcache(keys, g, mok, gid, fcache, binds):
    if (keys is None):
        return [fcache, reverse(binds), gid]
    else:
        k = head(keys)
        gp = xa_mac_gensym(gid)
        ck = head(gp)
        rd = xa_mpat_many([sym("__xa_b_map-get"), g, [sym("quote"), string_to_symbol(k)]])
        rhs = (rd if (mok is None) else [sym("if"), mok, rd, None])
        return xa_mpat_alloc_fcache(tail(keys), g, mok, tail(gp), xa_avl_put(k, ck, fcache), cons([ck, rhs], binds))

# Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
# top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
def xa_mpat_chunk_arms(scls, sums, pris, r_scls, r_sums, r_pris, acc):
    if (scls is None):
        return xa_mpat_flush_run(r_scls, r_sums, r_pris, acc)
    elif al_truthy(xa_mpat_rec_p(nth(0, head(scls)))):
        return xa_mpat_chunk_arms(tail(scls), (None if (sums is None) else tail(sums)), (None if (pris is None) else tail(pris)), cons(head(scls), r_scls), (None if (sums is None) else cons(head(sums), r_sums)), (None if (pris is None) else cons(head(pris), r_pris)), acc)
    else:
        acc1 = xa_mpat_flush_run(r_scls, r_sums, r_pris, acc)
        return xa_mpat_chunk_arms(tail(scls), (None if (sums is None) else tail(sums)), (None if (pris is None) else tail(pris)), None, None, None, cons(
            [
                sym("one"),
                head(scls),
                (None if (sums is None) else head(sums)),
                (None if (pris is None) else head(pris))
            ],
            acc1
        ))

# Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`).
def xa_mpat_flush_run(r_scls, r_sums, r_pris, acc):
    if (r_scls is None):
        return acc
    elif (tail(r_scls) is None):
        return cons(
            [
                sym("one"),
                head(r_scls),
                (None if (r_sums is None) else head(r_sums)),
                (None if (r_pris is None) else head(r_pris))
            ],
            acc
        )
    else:
        return cons([sym("rec-run"), r_scls, r_sums, r_pris, reverse(r_scls)], acc)

# Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key.
def xa_mpat_compile_rec_run(ch, g, allow_adt, stbl, rinfo, typed_p, gid, acc):
    rscls = nth(1, ch)
    rsums = nth(2, ch)
    rpris = nth(3, ch)
    st = xa_mpat_run_key_stats(nth(4, ch), True, None, None, None)
    hkeys = xa_mpat_select_hoist(nth(2, st), nth(0, st), nth(1, st), 8, None)
    known_rec = al_bool((not (rinfo is None)))
    small_acc = (xa_mpat_small_expr_p(acc, 24) if (not al_truthy(known_rec)) else None)
    mgp = (cons(None, gid) if (al_truthy(known_rec) or al_truthy(small_acc)) else xa_mac_gensym(gid))
    mok = head(mgp)
    fc = xa_mpat_alloc_fcache(hkeys, g, mok, tail(mgp), None, None)
    sm = (True if (mok is None) else mok)
    inner = (
        xa_mpat_typed_loop(rscls, rsums, rpris, g, allow_adt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc)
        if al_truthy(typed_p)
        else xa_mpat_rich_loop(rscls, g, allow_adt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc)
    )
    wrapped = (xa_mpat_let_star_(nth(1, fc), head(inner)) if al_truthy(known_rec) else ([sym("if"), [sym("__xa_b_mapp"), g], xa_mpat_let_star_(nth(1, fc), head(inner)), acc] if al_truthy(small_acc) else [sym("let*"), cons([mok, [sym("__xa_b_mapp"), g]], nth(1, fc)), head(inner)]))
    _chk = xa_mac_sbx_chk(wrapped, stbl)
    return cons(wrapped, tail(inner))

# Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms.
def xa_mpat_compile_chunks(rchunks, g, allow_adt, stbl, rinfo, typed_p, gid, acc):
    if (rchunks is None):
        return cons(acc, gid)
    else:
        ch = head(rchunks)
        sm = (True if (not (rinfo is None)) else None)
        mr = (
            xa_mpat_compile_rec_run(ch, g, allow_adt, stbl, rinfo, typed_p, gid, acc)
            if al_eq(head(ch), sym("rec-run"))
            else (
                lambda r1:
                    (lambda _chk: r1)(xa_mac_sbx_chk(head(r1), stbl))
            )((
                    xa_mpat_typed_arm(nth(1, ch), nth(2, ch), nth(3, ch), g, allow_adt, stbl, rinfo, None, sm, gid, acc)
                    if al_truthy(typed_p)
                    else (
                        lambda scl:
                            (
                                lambda pat:
                                    (
                                        lambda body:
                                            (
                                                xa_mpat_rich_arm(pat, nth(1, scl), nth(2, scl), body, acc, [g, None, allow_adt, stbl, rinfo, None, sm], gid)
                                                if al_truthy(xa_mpat_rich_p(pat))
                                                else xa_mac_match_clause_one(pat, nth(1, scl), nth(2, scl), body, g, allow_adt, stbl, gid, acc)
                                            )
                                    )(xa_mac_mk_progn(nth(3, scl)))
                            )(nth(0, scl))
                    )(nth(1, ch))
                ))
        )
        return xa_mpat_compile_chunks(tail(rchunks), g, allow_adt, stbl, rinfo, typed_p, tail(mr), head(mr))

# Summaries of every clause.
def xa_mpat_summaries(scls, allow_adt, stbl, acc):
    if (scls is None):
        return reverse(acc)
    else:
        return xa_mpat_summaries(tail(scls), allow_adt, stbl, cons(xa_mpat_summary(head(head(scls)), allow_adt, stbl), acc))

# `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker.
def xa_mpat_mexh_arms(scls, sums, synidx, i, acc):
    if (scls is None):
        return reverse(acc)
    else:
        return xa_mpat_mexh_arms(tail(scls), tail(sums), synidx, (i + 1), cons([head(head(scls)), head(sums), nth(1, head(scls)), al_equal(i, synidx)], acc))

# Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`.
def xa_mpat_syn_split(scls):
    n = xa_list_len(scls)
    if ((n > 0) and al_truthy(xa_mpat_syn_p(head(nth((n - 1), scls))))):
        return cons((n - 1), xa_mpat_desyn_clauses(scls, None))
    else:
        return cons(-1, scls)

# Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses.
def xa_mpat_expand_match(scrut, scls0, stbl0, gid0, kind):
    ss = xa_mpat_syn_split(scls0)
    scls = tail(ss)
    _v = xa_mpat_validate_all(scls, stbl0)
    view = xa_mpat_view_scls(scls, "dup", None)
    adt = xa_mac_adt_detect(view, stbl0)
    allow_adt = (True if (not (adt is None)) else xa_mac_has_any_adt_p(view, stbl0))
    _dup = xa_mac_check_clause_dups(view, allow_adt, stbl0)
    gp = xa_mac_gensym(gid0)
    g = head(gp)
    srt = xa_mac_scrut_rawt(scrut, stbl0)
    rinfo = xa_mpat_srt_rec(srt)
    stbl = (stbl0 if (srt is None) else xa_avl_put((" ?mvty:" + str(g)), srt, stbl0))
    if al_equal(kind, "rich"):
        rchunks = xa_mpat_chunk_arms(scls, None, None, None, None, None, None)
        cr = xa_mpat_compile_chunks(rchunks, g, allow_adt, stbl, rinfo, None, tail(gp), None)
        return cons([sym("let"), [[g, scrut]], head(cr)], tail(cr))
    else:
        sums = xa_mpat_summaries(scls, allow_adt, stbl, None)
        pris = xa_mpat_priors(scls, sums, None, None)
        rchunks = xa_mpat_chunk_arms(scls, sums, pris, None, None, None, None)
        cr = xa_mpat_compile_chunks(rchunks, g, allow_adt, stbl, rinfo, True, tail(gp), [sym("__xa_b_error"), "Match failure"])
        mscls = xa_mpat_view_scls(scls, "mat", None)
        info = xa_mpat_adt_info(xa_mpat_sum_datas(sums, None), mscls, sums, stbl, None)
        spec = [sym("__xa_mexh"), g, xa_mpat_mexh_arms(scls, sums, head(ss), 0, None), info]
        return cons([sym("let"), [[g, scrut]], xa_mpat_mark(head(cr), spec)], tail(cr))

# Validates the record and type patterns of every clause.
def xa_mpat_validate_all(scls, stbl):
    if (scls is None):
        return True
    else:
        _v = xa_mpat_validate_loop([cons(head(head(scls)), None)], stbl)
        return xa_mpat_validate_all(tail(scls), stbl)

# True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them).
def xa_mpat_bform_name_p(s):
    return xa_str_in(s, "if-some", "when-some", "if-match", "when-match")

# True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword or empty.
def xa_mpat_var_ok_p(x):
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((al_len(s) > 0)) and
                            (
                                al_bool((not al_equal(al_at(s, 0), 58))) and
                                al_bool((xa_str_in(string_downcase(s), "nil", "t", "_") is None))
                            )
                        )
                )(str(x))
                if (not al_eq(x, True))
                else None
            )
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# True for a binding entry `(x e)` or `((x T) e)`.
def xa_mpat_bnd_ok_p(b):
    return (
        (
            (
                al_or(
                    xa_mpat_var_ok_p(head(b)),
                    lambda: (
                        (
                            (xa_mpat_var_ok_p(head(head(b))) if al_equal(xa_list_len(head(b)), 2) else None)
                            if al_truthy(xa_proper_list_p(head(b)))
                            else None
                        )
                        if pairp(head(b))
                        else None
                    )
                )
                if al_equal(xa_list_len(b), 2)
                else None
            )
            if al_truthy(xa_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )

# True when every entry of a binding list is well formed.
def xa_mpat_bnds_ok_p(bs):
    if (bs is None):
        return True
    elif (pairp(bs) is None):
        return None
    elif al_truthy(xa_mpat_bnd_ok_p(head(bs))):
        return xa_mpat_bnds_ok_p(tail(bs))
    else:
        return None

# Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic.
def xa_mpat_some_bnds(nm, spec):
    if (pairp(spec) and symbolp(head(spec)) and al_truthy(xa_mpat_bnd_ok_p(spec))):
        return [spec]
    elif (pairp(spec) and pairp(head(spec)) and al_truthy(xa_mpat_bnds_ok_p(spec))):
        return spec
    else:
        raise RuntimeError((nm + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))

# Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding.
def xa_mpat_bnd_as(b, e):
    return [head(b), e]

# `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
# marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
def xa_mpat_some_binds(bs, gs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        return xa_mpat_some_binds(tail(bs), tail(gs), cons(xa_mpat_bnd_as(head(bs), xa_mpat_mark(head(gs), [sym("__xa_nn")])), acc))

# The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)).
def xa_mpat_some_chain(bs, gs, done, dgs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        g = head(gs)
        init = (
            nth(1, b)
            if (done is None)
            else [
                sym("if"),
                [sym("__xa_b_null"), head(dgs)],
                None,
                [sym("let*"), xa_mpat_some_binds(reverse(done), reverse(dgs), None), nth(1, b)]
            ]
        )
        return xa_mpat_some_chain(tail(bs), tail(gs), cons(b, done), cons(g, dgs), cons([g, init], acc))

# Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement.
def xa_mpat_if_some(nm, spec, then, else_, gid):
    bs = xa_mpat_some_bnds(nm, spec)
    gsr = xa_mpat_gensyms(xa_list_len(bs), gid, None)
    gs = head(gsr)
    chain = xa_mpat_some_chain(bs, gs, None, None, None)
    last = nth((xa_list_len(gs) - 1), gs)
    return cons(
        [
            sym("let*"),
            chain,
            [
                sym("if"),
                [sym("__xa_b_null"), last],
                else_,
                [sym("let*"), xa_mpat_some_binds(bs, gs, None), then]
            ]
        ],
        tail(gsr)
    )

# Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`.
def xa_mpat_binding_form(hn, args, gid):
    n = xa_chk_plen(args, 0)
    if al_equal(hn, "if-some"):
        if (n < 2):
            raise RuntimeError("if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        elif (n > 3):
            raise RuntimeError("if-some: expected at most 1 else expression")
        else:
            return xa_mpat_if_some("if-some", head(args), nth(1, args), (nth(2, args) if al_equal(n, 3) else None), gid)
    elif al_equal(hn, "when-some"):
        if (n < 2):
            raise RuntimeError("when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        else:
            return xa_mpat_if_some("when-some", head(args), xa_mac_mk_progn(tail(args)), None, gid)
    elif al_equal(hn, "if-match"):
        if ((n < 3) or (n > 4)):
            raise RuntimeError("if-match: expected (if-match pattern expr then [else])")
        else:
            return cons(
                [
                    sym("match"),
                    nth(1, args),
                    [head(args), nth(2, args)],
                    [sym("__xa_msyn"), (nth(3, args) if al_equal(n, 4) else None)]
                ],
                gid
            )
    else:
        if (n < 3):
            raise RuntimeError("when-match: expected (when-match pattern expr body ...)")
        else:
            return cons(
                [
                    sym("match"),
                    nth(1, args),
                    [head(args), xa_mac_mk_progn(tail(tail(args)))],
                    [sym("__xa_msyn"), None]
                ],
                gid
            )

# True when a pattern holds a type or a record pattern (so it may carry slots).
def xa_mpat_pslots_p(p):
    return xa_mpat_rich_p(p)

# Pushes record field items as `(item . "f")` frames, first item on top.
def xa_mpat_push_items(ritems, rem):
    if (ritems is None):
        return rem
    else:
        return xa_mpat_push_items(tail(ritems), cons(cons(head(ritems), "f"), rem))

# Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
# `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
def xa_mpat_pslot_item(it, rem, full):
    if (xa_proper_list_p(it) is None):
        return cons(None, rem)
    elif al_equal(xa_list_len(it), 4):
        return cons(["D", nth(3, it)], (cons(cons(nth(2, it), "p"), rem) if al_truthy(full) else rem))
    elif al_equal(xa_list_len(it), 3):
        return cons(None, cons(cons(nth(2, it), "p"), rem))
    elif al_equal(xa_list_len(it), 2):
        return cons(None, cons(cons(nth(1, it), "p"), rem))
    elif (al_truthy(full) and al_equal(xa_list_len(it), 1) and al_truthy(xa_rec_kw_name(head(it)))):
        return cons(
            ["B", string_to_symbol(al_sub(xa_rec_kw_name(head(it)), 1, al_len(xa_rec_kw_name(head(it)))))],
            rem
        )
    else:
        return cons(None, rem)

# Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
# record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
def xa_mpat_pslots_loop(stk, acc, full):
    if (stk is None):
        return reverse(acc)
    else:
        top = head(stk)
        rem = tail(stk)
        if al_equal(tail(top), "f"):
            r = xa_mpat_pslot_item(head(top), rem, full)
            return xa_mpat_pslots_loop(tail(r), (acc if (head(r) is None) else cons(head(r), acc)), full)
        else:
            p = head(top)
            hn = xa_mpat_hn(p)
            if (al_truthy(full) and (xa_mpat_rich_p(p) is None)):
                return xa_mpat_pslots_loop(rem, cons(["P", p], acc), full)
            elif (al_equal(hn, "") or
                al_equal(hn, "quote") or
                al_equal(hn, "__xa_vec_lit") or
                (xa_proper_list_p(p) is None)):
                return xa_mpat_pslots_loop(rem, acc, full)
            elif al_equal(hn, ":"):
                if al_equal(xa_list_len(p), 3):
                    return xa_mpat_pslots_loop(cons(cons(nth(1, p), "p"), rem), cons(["T", nth(2, p)], acc), full)
                else:
                    return xa_mpat_pslots_loop(rem, acc, full)
            elif al_equal(hn, "record"):
                return xa_mpat_pslots_loop(xa_mpat_push_items(reverse(tail(p)), rem), acc, full)
            else:
                return xa_mpat_pslots_loop(xa_mpat_push_kids(reverse(tail(p)), "p", rem), acc, full)

# Type and default slots of a pattern, pre-order.
def xa_mpat_pslots(p):
    return xa_mpat_pslots_loop([cons(p, "p")], None, None)

# Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order.
def xa_mpat_pslots_full(p):
    return xa_mpat_pslots_loop([cons(p, "p")], None, True)

# Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
# mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
def xa_mpat_pfill_item(it, vals, full):
    if (xa_proper_list_p(it) is None):
        return cons(it, vals)
    elif al_equal(xa_list_len(it), 4):
        if al_truthy(full):
            r = xa_mpat_pfill_eval(nth(2, it), tail(vals), None, full)
            return cons([nth(0, it), nth(1, it), head(r), head(vals)], tail(r))
        else:
            return cons([nth(0, it), nth(1, it), nth(2, it), head(vals)], tail(vals))
    elif al_equal(xa_list_len(it), 3):
        r = xa_mpat_pfill_eval(nth(2, it), vals, None, full)
        return cons([nth(0, it), nth(1, it), head(r)], tail(r))
    elif al_equal(xa_list_len(it), 2):
        r = xa_mpat_pfill_eval(nth(1, it), vals, None, full)
        return cons([nth(0, it), head(r)], tail(r))
    elif (al_truthy(full) and al_equal(xa_list_len(it), 1) and al_truthy(xa_rec_kw_name(head(it)))):
        return cons(it, tail(vals))
    else:
        return cons(it, vals)

# Rebuilds record items in order; returns `(items . vals)`.
def xa_mpat_pfill_items(items, vals, acc, full):
    if (items is None):
        return cons(reverse(acc), vals)
    else:
        r = xa_mpat_pfill_item(head(items), vals, full)
        return xa_mpat_pfill_items(tail(items), tail(r), cons(head(r), acc), full)

# Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`.
def xa_mpat_pfill_eval(p, vals, kstk, full):
    hn = xa_mpat_hn(p)
    if (al_truthy(full) and (xa_mpat_rich_p(p) is None)):
        return xa_mpat_pfill_cont(head(vals), tail(vals), kstk, full)
    elif (al_equal(hn, "") or
        al_equal(hn, "quote") or
        al_equal(hn, "__xa_vec_lit") or
        (xa_proper_list_p(p) is None)):
        return xa_mpat_pfill_cont(p, vals, kstk, full)
    elif al_equal(hn, ":"):
        if al_equal(xa_list_len(p), 3):
            return xa_mpat_pfill_eval(nth(1, p), tail(vals), cons([":", head(p), head(vals)], kstk), full)
        else:
            return xa_mpat_pfill_cont(p, vals, kstk, full)
    elif al_equal(hn, "record"):
        r = xa_mpat_pfill_items(tail(p), vals, None, full)
        return xa_mpat_pfill_cont(cons(head(p), head(r)), tail(r), kstk, full)
    elif (tail(p) is None):
        return xa_mpat_pfill_cont(p, vals, kstk, full)
    else:
        return xa_mpat_pfill_eval(nth(1, p), vals, cons(["l", [head(p)], tail(tail(p))], kstk), full)

# Continuation of `xa-mpat-pfill-eval`.
def xa_mpat_pfill_cont(val, vals, kstk, full):
    if (kstk is None):
        return cons(val, vals)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), ":"):
            return xa_mpat_pfill_cont([nth(1, fr), val, nth(2, fr)], vals, rem, full)
        else:
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if pairp(todo):
                return xa_mpat_pfill_eval(head(todo), vals, cons(["l", ndone, tail(todo)], rem), full)
            else:
                return xa_mpat_pfill_cont(reverse(ndone), vals, rem, full)

# Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`).
def xa_mpat_pfill(p, vals):
    return head(xa_mpat_pfill_eval(p, vals, None, None))

# Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`).
def xa_mpat_pfill_full(p, vals):
    return head(xa_mpat_pfill_eval(p, vals, None, True))

# Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions.
def xa_mpat_dflt_exprs(p):
    if (xa_mpat_pslots_p(p) is None):
        return None
    else:
        return xa_mpat_dflt_exprs_loop(xa_mpat_pslots(p), None)

# Keeps the values of `("D" e)` slots.
def xa_mpat_dflt_exprs_loop(slots, acc):
    if (slots is None):
        return reverse(acc)
    elif al_equal(head(head(slots)), "D"):
        return xa_mpat_dflt_exprs_loop(tail(slots), cons(nth(1, head(slots)), acc))
    else:
        return xa_mpat_dflt_exprs_loop(tail(slots), acc)

# Values of slots, without their tags.
def xa_mpat_slot_vals(slots, acc):
    if (slots is None):
        return reverse(acc)
    else:
        return xa_mpat_slot_vals(tail(slots), cons(nth(1, head(slots)), acc))

# Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
# `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
def xa_mpat_ref_mark_slots(slots, rtab, acc):
    if (slots is None):
        return reverse(acc)
    else:
        s = head(slots)
        v = nth(1, s)
        return xa_mpat_ref_mark_slots(tail(slots), rtab, cons(
            (
                [sym("__xa_refined"), v, format_sexp(v)]
                if (al_equal(head(s), "T") and al_truthy(xa_mpat_names_refined_p([v], rtab)))
                else v
            ),
            acc
        ))

# True when a raw type mentions a refined alias name of `rtab` (outside quotes).
def xa_mpat_names_refined_p(stk, rtab):
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (not (xa_avl_get(string_downcase(str(head(stk))), rtab) is None))):
        return True
    elif (pairp(head(stk)) and al_equal(xa_mpat_hn(head(stk)), "quote")):
        return xa_mpat_names_refined_p(tail(stk), rtab)
    elif pairp(head(stk)):
        return xa_mpat_names_refined_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rtab)
    else:
        return xa_mpat_names_refined_p(tail(stk), rtab)

# Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild).
def xa_mpat_ref_mark_eval(e, rtab, kstk):
    if (pairp(e) is None):
        return xa_mpat_ref_mark_cont(e, rtab, kstk)
    elif al_equal(xa_mpat_hn(e), "quote"):
        return xa_mpat_ref_mark_cont(e, rtab, kstk)
    elif (al_equal(xa_mpat_hn(e), "match") and pairp(tail(e)) and al_truthy(xa_proper_list_p(e))):
        return xa_mpat_ref_mark_eval(cons(sym("__xa_mrm_match"), cons(nth(1, e), xa_mpat_ref_mark_cls(tail(tail(e)), rtab, None))), rtab, kstk)
    elif (al_truthy(xa_str_in(xa_mpat_hn(e), "if-match", "when-match")) and
        pairp(tail(e)) and
        al_truthy(xa_proper_list_p(e))):
        p = nth(1, e)
        return xa_mpat_ref_mark_eval(cons(
            (
                sym("__xa_mrm_if_match")
                if al_equal(xa_mpat_hn(e), "if-match")
                else sym("__xa_mrm_when_match")
            ),
            cons(
                (
                    xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, None))
                    if al_truthy(xa_mpat_pslots_p(p))
                    else p
                ),
                tail(tail(e))
            )
        ), rtab, kstk)
    else:
        return xa_mpat_ref_mark_eval(head(e), rtab, cons([None, tail(e)], kstk))

# Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked.
def xa_mpat_ref_mark_cont(val, rtab, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        ndone = cons(val, nth(0, fr))
        todo = nth(1, fr)
        if pairp(todo):
            return xa_mpat_ref_mark_eval(head(todo), rtab, cons([ndone, tail(todo)], tail(kstk)))
        else:
            r = xa_rev_prepend(ndone, todo)
            return xa_mpat_ref_mark_cont(xa_mpat_ref_unsentinel(r), rtab, tail(kstk))

# Restores the head a marking sentinel stands for.
def xa_mpat_ref_unsentinel(r):
    if al_eq(head(r), sym("__xa_mrm_match")):
        return cons(sym("match"), tail(r))
    elif al_eq(head(r), sym("__xa_mrm_if_match")):
        return cons(sym("if-match"), tail(r))
    elif al_eq(head(r), sym("__xa_mrm_when_match")):
        return cons(sym("when-match"), tail(r))
    else:
        return r

# Marks the patterns of match clauses.
def xa_mpat_ref_mark_cls(cls, rtab, acc):
    if (pairp(cls) is None):
        return xa_rev_prepend(acc, cls)
    elif (pairp(head(cls)) and al_truthy(xa_mpat_pslots_p(head(head(cls))))):
        p = head(head(cls))
        return xa_mpat_ref_mark_cls(tail(cls), rtab, cons(
            cons(xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, None)), tail(head(cls))),
            acc
        ))
    else:
        return xa_mpat_ref_mark_cls(tail(cls), rtab, cons(head(cls), acc))

# Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
# refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
def xa_mpat_ref_mark(forms, rtab):
    if (rtab is None):
        return forms
    else:
        return xa_mpat_ref_mark_eval(forms, xa_mpat_ref_closure(xa_mpat_alias_defs(forms, None, 0), rtab, 0), None)

# `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
# or in a module body.
def xa_mpat_alias_defs(stk, acc, n):
    if ((stk is None) or (n > 1000000)):
        return acc
    else:
        f = head(stk)
        if (pairp(f) and
            al_equal(xa_mpat_hn(f), "type") and
            pairp(tail(f)) and
            pairp(tail(tail(f))) and
            al_truthy((lambda nm: (symbolp(nm) and al_bool((not (nm is None)))))(xa_def_hdr_name(nth(1, f))))):
            return xa_mpat_alias_defs(tail(stk), cons(cons(string_downcase(str(xa_def_hdr_name(nth(1, f)))), nth(2, f)), acc), (n + 1))
        elif (pairp(f) and al_equal(xa_mpat_hn(f), "module") and al_truthy(xa_proper_list_p(f))):
            return xa_mpat_alias_defs(xa_append_fast(tail(f), tail(stk)), acc, (n + 1))
        else:
            return xa_mpat_alias_defs(tail(stk), acc, (n + 1))

# Fixpoint: adds every alias whose target mentions a refined name until nothing changes.
def xa_mpat_ref_closure(defs, rtab, n):
    r = xa_mpat_ref_closure_step(defs, rtab, None)
    if ((tail(r) is None) or (n > 256)):
        return head(r)
    else:
        return xa_mpat_ref_closure(defs, head(r), (n + 1))

# One closure pass; returns `(rtab . changed-p)`.
def xa_mpat_ref_closure_step(defs, rtab, changed):
    if (defs is None):
        return cons(rtab, changed)
    elif ((xa_avl_get(head(head(defs)), rtab) is None) and
        al_truthy(xa_mpat_names_refined_p([tail(head(defs))], rtab))):
        return xa_mpat_ref_closure_step(tail(defs), xa_avl_put(head(head(defs)), True, rtab), True)
    else:
        return xa_mpat_ref_closure_step(tail(defs), rtab, changed)

