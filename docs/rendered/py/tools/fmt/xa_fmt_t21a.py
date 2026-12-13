# [Alien pure view (python) | 6 fns, 0 structs | 1 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Construct a rebuilt newtype CST list node tagged `'t21a-newtype` for custom layout emission.
# local
def xaf_t21a_mk_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("t21a-newtype")]

# Register a newtype's type name and generated helper names (`make-<n>`, `<n>-p`, `<n>-<field>`, `<n>-with-<field>`) in topdefs.
def xaf_t21a_add_newtype_defs(sn: str, r2, topdefs: XafStrset) -> XafStrset:
    f_str = (
        (lambda fn: ("val" if (fn is None) else fn))(xaf_sym_low(xaf_item_node(head(tail(r2)))))
        if (pairp(r2) and pairp(tail(r2)))
        else "val"
    )
    t1 = map_put(map_put(map_put(topdefs, sn, True), ("make-" + sn), True), (sn + "-p"), True)
    return map_put(map_put(t1, (sn + "-" + f_str), True), (sn + "-with-" + f_str), True)

# Render a comment-free item inline at `col` within bounded single-line budget, or nil when multiline or over budget.
# local
def xaf_t21a_inline_item(src: str, it: list[Any], col: int):
    if ((not (xaf_item_triv(it) is None)) or (al_len(xaf_item_eol(it)) > 0)):
        return None
    else:
        return xaf_try_emit_single(src, xaf_item_node(it), col, -1)

# Emit a `(newtype Hdr Base [field])` node: one line when it fits (<= 88 cols), else header + base then field.
def xaf_t21a_emit_newtype(src: str, nd: list[Any], hd_s: str, args: list[list[Any]], trail, col: int) -> str:
    n = xaf_list_len(args)
    if ((n < 2) or (n > 3)):
        return xaf_emit_close(
            ("(" + hd_s + ("" if (args is None) else ("\n" + xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)))),
            trail,
            al_wrap((col + 2))
        )
    else:
        hdr_it = head(args)
        base_it = head(tail(args))
        has_f = al_bool(al_num_eq(n, 3))
        f_it = (nth(2, args) if al_truthy(has_f) else None)
        hcol = al_wrap((col + al_wrap((al_len(hd_s) + 2))))
        hdr_inl = xaf_t21a_inline_item(src, hdr_it, hcol)
        bcol = (al_wrap((col + 2)) if (hdr_inl is None) else al_wrap((hcol + al_wrap((al_len(hdr_inl) + 1)))))
        base_inl = (None if (hdr_inl is None) else xaf_t21a_inline_item(src, base_it, bcol))
        fcol = (
            al_wrap((col + 2))
            if (base_inl is None)
            else al_wrap((bcol + al_wrap((al_len(base_inl) + 1))))
        )
        f_inl = (
            xaf_t21a_inline_item(src, f_it, fcol)
            if (al_truthy(has_f) and (not (base_inl is None)))
            else None
        )
        one_line = (None if (not (trail is None)) else (None if ((hdr_inl is None) or (base_inl is None)) else (None if (al_truthy(has_f) and (f_inl is None)) else (
            lambda s:
                (s if (al_wrap((col + al_len(s))) <= 88) else None)
        )((
                ("(" + hd_s + " " + hdr_inl + " " + base_inl + " " + f_inl + ")")
                if al_truthy(has_f)
                else ("(" + hd_s + " " + hdr_inl + " " + base_inl + ")")
            )))))
        if (not (one_line is None)):
            return one_line
        elif (al_truthy(has_f) and
            (not (hdr_inl is None)) and
            (not (base_inl is None)) and
            (al_wrap((col + al_wrap((al_len(hd_s) + al_wrap((al_len(hdr_inl) + al_wrap((al_len(base_inl) + 4)))))))) <= 88)):
            return xaf_emit_close(
                ("(" + hd_s + " " + hdr_inl + " " + base_inl + "\n" + xaf_emit_lines_loop(src, [f_it], al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        elif (not (hdr_inl is None)):
            return xaf_emit_close(
                ("(" + hd_s + " " + hdr_inl + "\n" + xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        else:
            return xaf_emit_close(
                ("(" + hd_s + "\n" + xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )

# Transform a `(newtype Hdr Base [field])` declaration: transform its base type and canonicalize layout when needed.
def xaf_t21a_xform_newtype(nd: list[Any], items: list[list[Any]], bound: dict[Any, Any], flags: list[Any]):
    n = xaf_list_len(items)
    if ((n < 3) or (n > 4)):
        return (None, nd)
    else:
        hd_it = head(items)
        hdr_it = head(tail(items))
        base_it = nth(2, items)
        hdr_nd = xaf_item_node(hdr_it)
        b1 = (
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {})))
            if (al_eq(al_at(hdr_nd, 0), sym("list")) and
                pairp(al_at(hdr_nd, 1)) and
                pairp(tail(al_at(hdr_nd, 1))))
            else bound
        )
        bchg, bnd2 = xaf_xform_type_node(xaf_item_node(base_it), b1, flags)
        base_it2 = (xaf_item_with_node(base_it, bnd2) if al_truthy(bchg) else base_it)
        items2 = ([hd_it, hdr_it, base_it2, nth(3, items)] if al_num_eq(n, 4) else [hd_it, hdr_it, base_it2])
        cand = xaf_t21a_mk_node(items2, al_at(nd, 2))
        src = al_map_get_or(bound, "__xaf_src__", "")
        st = xaf_node_start(nd)
        en = xaf_node_end(nd)
        if (al_truthy(bchg) or (st < 0) or al_num_eq(al_len(src), 0)):
            return (True, cand)
        else:
            col = xaf_node_col(nd)
            hd_s = xaf_emit_node(src, xaf_item_node(hd_it), al_wrap((col + 1)))
            emitted = xaf_t21a_emit_newtype(src, cand, hd_s, tail(items2), al_at(nd, 2), col)
            if al_equal(emitted, al_sub(src, st, en)):
                return (None, nd)
            else:
                return (True, cand)

# Exercise one-line fitting, header+base then field wrapping, module nesting, `->>` guard, and idempotence for newtype.
# !caps: (!io !fs !exec)
def xaf_run_wave_t21a_self_tests():
    flags = [True, True, True, True, None, None]
    return xaf_all_pass(
        xaf_st_case(
            "t21a-newtype-collapse-short",
            ("(newtype UserId\n" + "  i64)\n" + "(newtype Price\n" + "  f64\n" + "  amount)\n"),
            ("(newtype UserId i64)\n" + "(newtype Price f64 amount)\n"),
            flags
        ),
        xaf_st_unchanged(
            "t21a-newtype-one-line-and-module",
            ("(newtype UserId i64)\n" + "(newtype (Id a) i64)\n" + "(newtype (Cb !e) (fn (i64) i64 !e))\n" + "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(newtype Buf (!vec i64))\n" + "(module acct\n" + "  (export UserId make-userid userid-val)\n" + "  (newtype UserId i64))\n"),
            flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-field-over-88",
            "(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999))) transaction-id)\n",
            ("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" + "  transaction-id)\n"),
            flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-base-and-field-over-88",
            "(newtype VeryLongAccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999999))) transaction-id)\n",
            ("(newtype VeryLongAccountTransactionIdentifier\n" + "  (i64 p (and (>= p 1) (<= p 999999999999)))\n" + "  transaction-id)\n"),
            flags
        ),
        (
            lambda s1:
                (
                    lambda ok_idem:
                        (
                            lambda ok_bad:
                                (print((("  [PASS] " if al_truthy(ok_bad) else "[FAIL] ") + "t21a-newtype-thread-bad-head")), (ok_bad if al_truthy(ok_idem) else None))[-1]
                        )(xaf_thread_bad_head_p("newtype"))
                )(xaf_st_unchanged("t21a-newtype-wrap-idempotent", s1, flags))
        )(("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" + "  transaction-id)\n"))
    )

