# [Alien pure view (python) | 309 fns, 0 structs | 0 effectful]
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

# Case-folded name test, the reader's symbol identity.
# local
def xal_t15_is(x, name: str) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), name)))

# Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
def xal_t15_kw_p(x) -> bool:
    return (
        (
            (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 58))))(str(x))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
def xal_t15_space_sym_p(x) -> bool:
    return (
        (
            (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 32))))(str(x))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# The reserved-name diagnostic of design 4.3.
# local
def xal_t15_space_err(x):
    return cons(None, ("Type error: type name |" + str(x) + "| is reserved: names may not start with a space"))

# Prefix of every synthesized record struct; user source may never spell it.
def xal_t15_rec_pfx():
    return "__xal_rec_"

# Hex digit of a nibble.
# local
def xal_t15_hexd(v: int) -> str:
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# FNV-1a-32 of a string, over its bytes.
# local
def xal_t15_fnv_loop(s: str, i: int, h: int) -> int:
    if (i >= al_len(s)):
        return h
    else:
        return xal_t15_fnv_loop(s, al_wrap((i + 1)), (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))

# Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
def xal_t15_fnv32_hex(s: str) -> str:
    return xal_t15_hex8(xal_t15_fnv_loop(s, 0, 2166136261), 7, "")

# Format the low 32 bits of `h` as eight hex digits.
# local
def xal_t15_hex8(h: int, i: int, acc: str) -> str:
    if (i < 0):
        return acc
    else:
        return xal_t15_hex8((h >> 4), al_wrap((i - 1)), (xal_t15_hexd((h & 15)) + acc))

# Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
# local
def xal_t15_find_sym(stk, needle: str):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xal_t15_find_sym(tail(stk), needle)
        else:
            return xal_t15_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xal_str_contains_p(string_downcase(str(head(stk))), needle))):
        return head(stk)
    else:
        return xal_t15_find_sym(tail(stk), needle)

# Recognize a `(record ...)` / `(!record ...)` type form.
def xal_t15_rec_form_p(x) -> bool:
    return (
        (
            al_or(xal_t15_is(head(x), "record"), lambda: xal_t15_is(head(x), "!record"))
            if al_truthy(xal_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Most record types one annotation may nest (design 4.1).
# local
def xal_t15_rec_depth_cap():
    return 16

# Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
# `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
# `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
# local
def xal_t15_rctx(ralias, reg, canon, refs, aliases, defs):
    return [ralias, reg, canon, refs, aliases, defs]

# Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
# local
def xal_t15_rinfo(sname, closed, fields):
    return [sname, closed, fields]

# Value-field name of record field `idx`.
# local
def xal_t15_kfield(idx: int) -> str:
    return ("k" + str(idx))

# Presence-flag field name of optional record field `idx`.
# local
def xal_t15_hfield(idx: int) -> str:
    return ("h" + str(idx))

# Accessor or updater symbol of a synthesized record struct.
def xal_t15_rec_op(sname: str, op: str):
    return string_to_symbol((string_downcase(sname) + "-" + op))

# Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
# local
def xal_t15_refine_shape(ty):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        (xal_proper_list_len(ty) >= 3) and
        symbolp(head(ty)) and
        al_truthy(xal_t15c_name_sym_p(head(tail(ty)))) and
        (not al_truthy(xal_t15_kw_p(head(tail(ty))))) and
        pairp(nth(2, ty))):
        return [head(ty), head(tail(ty)), tail(tail(ty))]
    else:
        return None

# Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
# already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
# local
def xal_t15_field_refine(ty, refs, aliases, depth: int):
    if (depth > 32):
        return None
    elif (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in aliases)):
        r = xal_t15_refine_shape(aliases.get(string_downcase(str(ty))))
        if (r is None):
            return None
        else:
            return xal_t15_refine_merge(r, refs, aliases, depth)
    else:
        r = xal_t15_refine_shape(ty)
        if (r is None):
            return None
        else:
            return xal_t15_refine_merge(r, refs, aliases, depth)

# Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
# local
def xal_t15_refine_merge(r, refs, aliases, depth: int):
    inner = xal_t15_field_refine(head(r), refs, aliases, al_wrap((depth + 1)))
    if (inner is None):
        return r
    else:
        return [
            head(inner),
            head(tail(r)),
            xal_append_fast(xal_t15_subst_sym_list(nth(2, inner), head(tail(inner)), head(tail(r))), nth(2, r))
        ]

# Substitute a symbol by a term in every form of a list (quoted data untouched).
def xal_t15_subst_sym_list(xs, from_, to):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xal_t15_subst_sym(head(xs), from_, to), xal_t15_subst_sym_list(tail(xs), from_, to))

# Substitute a symbol by a term in one form (quoted data untouched).
def xal_t15_subst_sym(e, from_, to):
    if (symbolp(e) and al_eq(e, from_)):
        return to
    elif (not pairp(e)):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    else:
        return cons(xal_t15_subst_sym(head(e), from_, to), xal_t15_subst_sym_list(tail(e), from_, to))

# True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
# symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
# local
def xal_t15_nested_rec_p(ty, rc, top: bool, depth: int) -> bool:
    if (depth > 64):
        return True
    elif al_truthy(xal_t15_rec_form_p(ty)):
        return al_bool((not al_truthy(top)))
    elif (symbolp(ty) and (not (ty is None))):
        s = string_downcase(str(ty))
        return (
            True
            if ((not al_truthy(top)) and (s in al_at(rc, 0)))
            else (string_eq_at(s, 0, xal_t15_rec_pfx()) if (not al_truthy(top)) else None)
        )
    elif (pairp(ty) and al_eq(head(ty), sym("quote"))):
        return None
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty))):
        return xal_t15_nested_rec_list_p(tail(ty), rc, depth)
    else:
        return None

# xal-t15-nested-rec-p over the arguments of a container type.
# local
def xal_t15_nested_rec_list_p(xs, rc, depth: int) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t15_nested_rec_p(head(xs), rc, None, al_wrap((depth + 1)))):
        return True
    else:
        return xal_t15_nested_rec_list_p(tail(xs), rc, depth)

# Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
# are beyond the direct-field boundary of design 4.7 and fail closed.
# local
def xal_t15_nested_t12_p(ty, aliases, top: bool, depth: int) -> bool:
    if (depth > 64):
        return True
    elif (symbolp(ty) and (not (ty is None))):
        return (
            al_bool((not al_truthy(top))) and
            (
                al_bool((string_downcase(str(ty)) in aliases)) and
                al_bool((not (xal_t15_refine_shape(aliases.get(string_downcase(str(ty)))) is None)))
            )
        )
    elif (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)))):
        return None
    elif al_eq(head(ty), sym("quote")):
        return al_bool((not al_truthy(top)))
    elif ((not al_truthy(top)) and (not (xal_t15_refine_shape(ty) is None))):
        return True
    elif (al_truthy(xal_t15_is(head(ty), "vec")) and
        al_num_eq(xal_proper_list_len(ty), 3) and
        symbolp(nth(2, ty))):
        return True
    elif al_truthy(xal_t15_is(head(ty), "or")):
        return xal_t15_nested_t12_list_p(tail(ty), aliases, top, depth)
    else:
        return xal_t15_nested_t12_list_p(tail(ty), aliases, None, depth)

# xal-t15-nested-t12-p over a list of type arguments.
# local
def xal_t15_nested_t12_list_p(xs, aliases, top: bool, depth: int) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t15_nested_t12_p(head(xs), aliases, top, al_wrap((depth + 1)))):
        return True
    else:
        return xal_t15_nested_t12_list_p(tail(xs), aliases, top, depth)

# Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
# local
def xal_t15_parse_fields(fs, seen: dict[str, bool], acc):
    if (fs is None):
        return cons(True, cons(True, reverse(acc)))
    elif al_truthy(xal_t15_is(head(fs), "&open")):
        if (tail(fs) is None):
            return cons(True, cons(None, reverse(acc)))
        elif (pairp(tail(fs)) and
            (tail(tail(fs)) is None) and
            symbolp(head(tail(fs))) and
            (not al_truthy(xal_t15_kw_p(head(tail(fs)))))):
            return cons(None, ("Unmodelled record operation: row variable " + str(head(tail(fs)))))
        else:
            return cons(None, "Type error: &open must end a record type")
    else:
        f = head(fs)
        if (not (pairp(f) and al_truthy(xal_proper_list_p(f)))):
            return cons(
                None,
                ("Type error: malformed record field " + format_sexp(f) + ", expected (:key T) or (:key :opt T)")
            )
        elif (not al_truthy(xal_t15_kw_p(head(f)))):
            return cons(None, ("Type error: record key must be a keyword symbol, got " + format_sexp(head(f))))
        elif (not ((al_num_eq(xal_proper_list_len(f), 2) and (not al_truthy(xal_t15_kw_p(head(tail(f)))))) or
            (al_num_eq(xal_proper_list_len(f), 3) and
                al_truthy(xal_t15_is(head(tail(f)), ":opt")) and
                (not al_truthy(xal_t15_kw_p(nth(2, f))))))):
            return cons(
                None,
                ("Type error: malformed record field " + format_sexp(f) + ", expected (:key T) or (:key :opt T)")
            )
        elif (string_downcase(str(head(f))) in seen):
            return cons(None, ("Type error: duplicate record key " + string_downcase(str(head(f)))))
        else:
            return xal_t15_parse_fields(tail(fs), map_put(seen, string_downcase(str(head(f))), True), cons(
                [
                    string_downcase(str(head(f))),
                    al_bool(al_num_eq(xal_proper_list_len(f), 2)),
                    (head(tail(f)) if al_num_eq(xal_proper_list_len(f), 2) else nth(2, f))
                ],
                acc
            ))

# Insert one parsed field into a key-sorted list.
# local
def xal_t15_ins_field(f, xs):
    if (xs is None):
        return [f]
    elif al_truthy(xal_t15_str_lt(al_at(f, 0), al_at(head(xs), 0), 0)):
        return cons(f, xs)
    else:
        return cons(head(xs), xal_t15_ins_field(f, tail(xs)))

# Bytewise string order (shorter prefix first), the canonical key order.
def xal_t15_str_lt(a: str, b: str, i: int) -> bool:
    if (i >= al_len(b)):
        return None
    elif (i >= al_len(a)):
        return True
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xal_t15_str_lt(a, b, al_wrap((i + 1)))

# Sort parsed fields by key.
# local
def xal_t15_sort_fields(xs, acc):
    if (xs is None):
        return acc
    else:
        return xal_t15_sort_fields(tail(xs), xal_t15_ins_field(head(xs), acc))

# True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
# local
def xal_t15_nullable_p(ty) -> bool:
    return (
        True
        if (ty is None)
        else al_or(
            xal_t15_is(ty, "any"),
            lambda: al_or(
                xal_t15_is(ty, "nil"),
                lambda: (
                    al_or(
                        xal_t15_is(head(ty), "?"),
                        lambda: (
                            al_bool((not (member(None, tail(ty)) is None)))
                            if al_truthy(xal_t15_is(head(ty), "or"))
                            else None
                        )
                    )
                    if pairp(ty)
                    else None
                )
            )
        )
    )

# Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
# `(vec ok sname-or-error rc)`.
def xal_t15_canon_rec(r, rc, depth: int):
    if (depth > xal_t15_rec_depth_cap()):
        return [None, "Type error: record type nests deeper than 16 levels", rc]
    else:
        pf = xal_t15_parse_fields(tail(r), {}, None)
        if (head(pf) is None):
            return [None, tail(pf), rc]
        else:
            fr = xal_t15_canon_fields(xal_t15_sort_fields(tail(tail(pf)), None), rc, depth, 0, None)
            if (al_at(fr, 0) is None):
                return fr
            else:
                return xal_t15_register(head(tail(pf)), al_at(fr, 1), al_at(fr, 2))

# True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
def xal_t15_refined_rec_p(ty, rc) -> bool:
    ri = (
        al_map_get_or(al_at(rc, 1), string_downcase(str(ty)), None)
        if (symbolp(ty) and (not (ty is None)))
        else None
    )
    return (xal_t15_refined_fields_p(al_at(ri, 2), rc) if (not (ri is None)) else None)

# True when some field carries refinement predicates or is itself a refined nested record.
# local
def xal_t15_refined_fields_p(fs, rc) -> bool:
    if (fs is None):
        return None
    elif (not (al_at(head(fs), 5) is None)):
        return True
    elif al_truthy(xal_t15_refined_rec_p(al_at(head(fs), 2), rc)):
        return True
    else:
        return xal_t15_refined_fields_p(tail(fs), rc)

# Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
# their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
# local
def xal_t15_canon_fields(fs, rc, depth: int, idx: int, acc):
    if (fs is None):
        return [True, reverse(acc), rc]
    else:
        f = head(fs)
        raw = al_at(f, 2)
        aliases = al_at(rc, 4)
        rr = xal_t15_canon_ftype(raw, rc, depth)
        if (al_at(rr, 0) is None):
            return rr
        elif al_truthy(xal_t15_nested_rec_p(al_at(rr, 1), al_at(rr, 2), True, 0)):
            return [
                None,
                ("Unmodelled record operation: record nested inside a container in field " + al_at(f, 0)),
                rc
            ]
        elif al_truthy(xal_t15_nested_t12_p(raw, aliases, True, 0)):
            return [None, ("Unmodelled record operation: Wave-T12 type nested inside record field " + al_at(f, 0)), rc]
        elif al_truthy(xal_t15_refined_rec_p(al_at(rr, 1), al_at(rr, 2))):
            return [
                None,
                ("Unmodelled record operation: record with refined fields nested in record field " + al_at(f, 0)),
                rc
            ]
        else:
            ref = xal_t15_field_refine(raw, al_at(rc, 3), aliases, 0)
            ty = (al_at(rr, 1) if (ref is None) else head(ref))
            preds = (
                None
                if (ref is None)
                else xal_t15_subst_sym_list(nth(2, ref), head(tail(ref)), sym("__xal_fld"))
            )
            return xal_t15_canon_fields(tail(fs), al_at(rr, 2), depth, al_wrap((idx + 1)), cons([al_at(f, 0), al_at(f, 1), ty, idx, xal_t15_nullable_p(ty), preds], acc))

# Canonicalize one field type: a direct record form or record alias becomes its struct name.
# local
def xal_t15_canon_ftype(raw, rc, depth: int):
    if al_truthy(xal_t15_rec_form_p(raw)):
        return xal_t15_canon_rec(raw, rc, al_wrap((depth + 1)))
    elif (symbolp(raw) and (not (raw is None)) and (string_downcase(str(raw)) in al_at(rc, 0))):
        return [True, string_to_symbol((al_at(rc, 0)).get(string_downcase(str(raw)))), rc]
    elif (pairp(raw) and al_truthy(xal_proper_list_p(raw)) and al_truthy(xal_t15_find_rec_form([raw]))):
        return [None, "Unmodelled record operation: record nested inside a container", rc]
    else:
        return [True, raw, rc]

# True when a record form occurs anywhere inside a type.
# local
def xal_t15_find_rec_form(stk) -> bool:
    if (stk is None):
        return None
    elif al_truthy(xal_t15_rec_form_p(head(stk))):
        return True
    elif pairp(head(stk)):
        return xal_t15_find_rec_form(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    else:
        return xal_t15_find_rec_form(tail(stk))

# Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
# local
def xal_t15_canon_text(closed: bool, fs) -> str:
    return format_sexp(cons(sym("record"), xal_t15_canon_text_fields(fs, (None if al_truthy(closed) else [sym("&open")]))))

# Field part of xal-t15-canon-text.
# local
def xal_t15_canon_text_fields(fs, tail_2):
    if (fs is None):
        return tail_2
    else:
        f = head(fs)
        return cons(
            [
                string_to_symbol(al_at(f, 0)),
                (sym(":req") if al_truthy(al_at(f, 1)) else sym(":opt")),
                al_at(f, 2),
                al_at(f, 5)
            ],
            xal_t15_canon_text_fields(tail(fs), tail_2)
        )

# Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
# local
def xal_t15_register(closed: bool, fs, rc):
    txt = xal_t15_canon_text(closed, fs)
    if (txt in al_at(rc, 2)):
        return [True, (al_at(rc, 2)).get(txt), rc]
    else:
        nm = xal_t15_fresh_name((xal_t15_rec_pfx() + xal_t15_fnv32_hex(txt)), al_at(rc, 1), 1)
        return [
            True,
            nm,
            xal_t15_rctx(al_at(rc, 0), map_put(al_at(rc, 1), nm, xal_t15_rinfo(nm, closed, fs)), map_put(al_at(rc, 2), txt, nm), al_at(rc, 3), al_at(rc, 4), al_at(rc, 5))
        ]

# First free struct name for a hash (the base, then `_2`, `_3`, ...).
# local
def xal_t15_fresh_name(base: str, reg, n: int) -> str:
    nm = (base if al_num_eq(n, 1) else (base + "_" + str(n)))
    if (nm in reg):
        return xal_t15_fresh_name(base, reg, al_wrap((n + 1)))
    else:
        return nm

# Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
# local
def xal_t15_collect_aliases(forms, aliases):
    if (forms is None):
        return aliases
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("type")) and
        al_truthy(xal_proper_list_p(head(forms))) and
        al_num_eq(xal_proper_list_len(head(forms)), 3) and
        symbolp(head(tail(head(forms))))):
        return xal_t15_collect_aliases(tail(forms), map_put(aliases, string_downcase(str(head(tail(head(forms))))), nth(2, head(forms))))
    else:
        return xal_t15_collect_aliases(tail(forms), aliases)

# Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
# local
def xal_t15_reg_aliases(ks, rc):
    if (ks is None):
        return [True, None, rc]
    else:
        r = xal_t15_alias_rec(head(ks), rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_reg_aliases(tail(ks), al_at(r, 2))

# Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
# local
def xal_t15_alias_rec(k: str, rc, depth: int):
    body = (al_at(rc, 4)).get(k)
    if (depth > 32):
        return [True, None, rc]
    elif (k in al_at(rc, 0)):
        return [True, (al_at(rc, 0)).get(k), rc]
    elif al_truthy(xal_t15_rec_form_p(body)):
        r = xal_t15_canon_rec(body, rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            rc2 = al_at(r, 2)
            return [
                True,
                al_at(r, 1),
                xal_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
    elif (symbolp(body) and (not (body is None)) and (string_downcase(str(body)) in al_at(rc, 4))):
        r = xal_t15_alias_rec(string_downcase(str(body)), rc, al_wrap((depth + 1)))
        if ((al_at(r, 0) is None) or (al_at(r, 1) is None)):
            return r
        else:
            rc2 = al_at(r, 2)
            return [
                True,
                al_at(r, 1),
                xal_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
    else:
        return [True, None, rc]

# Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
# local
def xal_t15_generic_rec_alias(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("type")) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        al_truthy(xal_t15_find_rec_form(tail(tail(head(forms)))))):
        return head(head(tail(head(forms))))
    else:
        return xal_t15_generic_rec_alias(tail(forms))

# Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
# `(vec ok form-or-err rc)`.
def xal_t15_rw_types(e, rc):
    if al_truthy(xal_t15_rec_form_p(e)):
        r = xal_t15_canon_rec(e, rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            return [True, string_to_symbol(al_at(r, 1)), al_at(r, 2)]
    elif (not pairp(e)):
        return [True, e, rc]
    elif al_eq(head(e), sym("quote")):
        return [True, e, rc]
    else:
        a = xal_t15_rw_types(head(e), rc)
        if (al_at(a, 0) is None):
            return a
        else:
            d = xal_t15_rw_types(tail(e), al_at(a, 2))
            if (al_at(d, 0) is None):
                return d
            else:
                return [True, cons(al_at(a, 1), al_at(d, 1)), al_at(d, 2)]

# Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
def xal_t15_pat_syms(p, acc):
    if (symbolp(p) and (not (p is None)) and (not al_eq(p, True)) and (not al_truthy(xal_t15_kw_p(p)))):
        return cons(p, acc)
    elif (not pairp(p)):
        return acc
    elif al_eq(head(p), sym("quote")):
        return acc
    else:
        return xal_t15_pat_syms(tail(p), xal_t15_pat_syms(head(p), acc))

# Shadow every listed name (bound to a non-record local).
def xal_t15_env_none(syms, env):
    if (syms is None):
        return env
    else:
        return xal_t15_env_none(tail(syms), map_put(env, head(syms), sym("none")))

# Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
# local
def xal_t15_split_tail(tail_2):
    has_ret = (
        (pairp(tail(tail_2)) if al_truthy(xal_arrow_sym_p(head(tail_2))) else None)
        if pairp(tail_2)
        else None
    )
    r1 = (tail(tail(tail_2)) if al_truthy(has_ret) else tail_2)
    has_cap = ((pairp(tail(r1)) if al_truthy(xal_t15c_cap_form_p(head(r1))) else None) if pairp(r1) else None)
    return cons(
        xal_append_fast(
            ([head(tail_2), head(tail(tail_2))] if al_truthy(has_ret) else None),
            ([head(r1)] if al_truthy(has_cap) else None)
        ),
        (tail(r1) if al_truthy(has_cap) else r1)
    )

# Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
# local
def xal_t15_param_ty(p):
    if (pairp(p) and pairp(tail(p))):
        return head(tail(p))
    else:
        return None

# Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
# local
def xal_t15_param_tys(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif al_truthy(xal_t15_is(head(ps), "&rest")):
        return reverse(cons(sym("&rest"), acc))
    else:
        return xal_t15_param_tys(tail(ps), cons(xal_t15_param_ty(head(ps)), acc))

# The list after its first `n` elements.
def xal_t15_dropn(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return xs
    else:
        return xal_t15_dropn(tail(xs), al_wrap((n - 1)))

# First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
# local
def xal_t15_space_in(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xal_t15_space_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy(xal_t15_space_sym_p(head(stk))):
        return head(stk)
    else:
        return xal_t15_space_in(tail(stk))

# Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
# associated type names included.
# local
def xal_t15_space_decls(forms):
    if (forms is None):
        return None
    elif (not (pairp(head(forms)) and pairp(tail(head(forms))))):
        return xal_t15_space_decls(tail(forms))
    else:
        f = head(forms)
        hit = (xal_t15_space_in([head(tail(f))]) if al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")])) else (xal_t15_space_in([head(tail(f)), xal_t15_assoc_names(tail(tail(f)))]) if al_eq(head(f), sym("trait")) else (xal_t15_space_in([head(tail(f)), (nth(2, f) if pairp(tail(tail(f))) else None)]) if al_eq(head(f), sym("impl")) else ((xal_t15_space_in([tail(head(tail(f)))]) if pairp(head(tail(f))) else None) if al_truthy(xal_t15c_def_head_p(head(f))) else None))))
        if (hit is None):
            return xal_t15_space_decls(tail(forms))
        else:
            return hit

# Associated type names declared in a trait body.
# local
def xal_t15_assoc_names(ms):
    if (not pairp(ms)):
        return None
    elif (pairp(head(ms)) and al_truthy(xal_t15_is(head(head(ms)), ":type")) and pairp(tail(head(ms)))):
        return cons(head(tail(head(ms))), xal_t15_assoc_names(tail(ms)))
    else:
        return xal_t15_assoc_names(tail(ms))

# Canonical key of a type expression (the reader already case-folds symbols).
# local
def xal_t15_tkey(ty) -> str:
    return format_sexp(ty)

# Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
# `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
# `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
# to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
# `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
# local
def xal_t15_gt(traits, mmap, insts, pimpls, gens, legacy, assocs, sigs):
    return [traits, mmap, insts, pimpls, gens, legacy, assocs, sigs]

# Header type parameters of a trait form, or nil.
# local
def xal_t15_trait_tps(f):
    if (pairp(tail(f)) and pairp(head(tail(f))) and al_truthy(xal_proper_list_p(head(tail(f))))):
        return tail(head(tail(f)))
    else:
        return None

# True when a trait body declares an associated type.
# local
def xal_t15_has_assoc_p(ms) -> bool:
    if (not pairp(ms)):
        return None
    elif (pairp(head(ms)) and al_truthy(xal_t15_is(head(head(ms)), ":type"))):
        return True
    else:
        return xal_t15_has_assoc_p(tail(ms))

# A Wave-T15 trait: two or more parameters, or associated types.
def xal_t15_trait_p(f) -> bool:
    return (
        (
            (
                (
                    True
                    if (xal_proper_list_len(xal_t15_trait_tps(f)) >= 2)
                    else xal_t15_has_assoc_p(tail(tail(f)))
                )
                if al_truthy(xal_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("trait"))
            else None
        )
        if pairp(f)
        else None
    )

# A generic header with a `:where` tail.
# local
def xal_t15_where_hdr_p(hdr) -> bool:
    return (
        (
            al_bool((not (member(sym(":where"), tail(hdr)) is None)))
            if al_truthy(xal_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# Program-level presence test for the trait pass.
# local
def xal_t15_traits_present_p(forms) -> bool:
    if (forms is None):
        return None
    elif al_truthy(xal_t15_trait_p(head(forms))):
        return True
    elif (pairp(head(forms)) and
        al_truthy(xal_t15c_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        al_truthy(xal_t15_where_hdr_p(head(tail(head(forms)))))):
        return True
    else:
        return xal_t15_traits_present_p(tail(forms))

# Shared parameterized-impl rule (design 2.2).
def xal_t15_pimpl_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        lambda y:
                            (
                                (
                                    (
                                        symbolp(head(y)) and
                                        (
                                            al_bool((not (head(y) is None))) and
                                            (
                                                al_bool((not al_truthy(xal_t15c_def_head_p(head(y))))) and
                                                al_bool((not al_truthy(xal_t15_kw_p(head(y)))))
                                            )
                                        )
                                    )
                                    if al_truthy(xal_proper_list_p(y))
                                    else None
                                )
                                if pairp(y)
                                else None
                            )
                    )(nth(2, f))
                    if (xal_proper_list_len(f) >= 3)
                    else None
                )
                if al_truthy(xal_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# Validate a distinct, non-keyword, non-space type-variable list.
# local
def xal_t15_chk_tvars(xs, seen: dict[str, bool], what: str):
    if (xs is None):
        return cons(True, None)
    elif (not (symbolp(head(xs)) and (not (head(xs) is None)))):
        return cons(None, ("Type error: malformed type parameter in " + what))
    elif al_truthy(xal_t15_space_sym_p(head(xs))):
        return xal_t15_space_err(head(xs))
    elif al_truthy(xal_t15_kw_p(head(xs))):
        return cons(None, ("Type error: keyword " + str(head(xs)) + " is not a type parameter"))
    elif (str(head(xs)) in seen):
        return cons(None, ("Trait error: " + what + " declares type parameter " + str(head(xs)) + " twice"))
    else:
        return xal_t15_chk_tvars(tail(xs), map_put(seen, str(head(xs)), True), what)

# True when a symbol occurs in a type outside every projection argument.
# local
def xal_t15_mentions_p(ty, v: str, assocs) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_equal(str(ty), v)
    elif (not pairp(ty)):
        return None
    elif (symbolp(head(ty)) and (str(head(ty)) in assocs)):
        return None
    else:
        return xal_t15_mentions_list_p(tail(ty), v, assocs)

# xal-t15-mentions-p over a list of types.
# local
def xal_t15_mentions_list_p(xs, v: str, assocs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t15_mentions_p(head(xs), v, assocs)):
        return True
    else:
        return xal_t15_mentions_list_p(tail(xs), v, assocs)

# Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
# `#(name params ret tail default)`.
# local
def xal_t15_parse_method(m):
    is_def = xal_t15c_def_head_p(head(m))
    nm = (head(tail(m)) if al_truthy(is_def) else head(m))
    ps = (nth(2, m) if al_truthy(is_def) else head(tail(m)))
    rest = (tail(tail(tail(m))) if al_truthy(is_def) else tail(tail(m)))
    rt = (
        head(tail(rest))
        if (pairp(rest) and al_truthy(xal_arrow_sym_p(head(rest))) and pairp(tail(rest)))
        else None
    )
    return [string_downcase(str(nm)), ps, rt, rest, (m if al_truthy(is_def) else None)]

# Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
# supertrait index maps.
# local
def xal_t15_add_trait(f, gt):
    nm = string_downcase(str(head(head(tail(f)))))
    tps = xal_t15_trait_tps(f)
    return xal_let_ok(
        (_n(
            (
                xal_t15_space_err(head(head(tail(f))))
                if al_truthy(xal_t15_space_sym_p(head(head(tail(f)))))
                else cons(True, None)
            )
        ))(
            _p(xal_t15_chk_tvars(tps, {}, ("trait " + nm))),
            body(xal_t15_trait_body(tail(tail(f)), {}, None, None, None))
        ),
        (
            lambda assocs, methods, supers:
                xal_let_ok(
                    (_m(xal_t15_chk_methods(methods, tps, assocs, nm)))(
                        _s(xal_t15_chk_supers(supers, tps, nm)),
                        _c(
                            (
                                lambda mc, ac:
                                    (cons(
                                        None,
                                        ("Trait error: method " + mc + " is declared by traits " + (al_at(gt, 1)).get(mc) + " and " + nm)
                                    ) if (not (mc is None)) else (cons(
                                        None,
                                        ("Trait error: associated type " + ac + " is declared by traits " + (al_at(gt, 6)).get(ac) + " and " + nm)
                                    ) if (not (ac is None)) else (cons(None, ("Trait error: duplicate trait " + nm)) if (nm in al_at(gt, 0)) else cons(True, None))))
                            )(xal_t15_name_clash(xal_t15_mnames(methods, None), al_at(gt, 1)), xal_t15_name_clash(map_keys(assocs), al_at(gt, 6)))
                        )
                    ),
                    cons(
                        True,
                        xal_t15_gt(map_put(al_at(gt, 0), nm, [nm, xal_t15_strs(tps), assocs, methods, supers]), xal_t15_reg_methods(methods, nm, al_at(gt, 1)), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), xal_t15_reg_assocs(map_keys(assocs), nm, al_at(gt, 6)), al_at(gt, 7))
                    )
                )
        )(al_at(body, 0), al_at(body, 1), al_at(body, 2))
    )

# Names of a symbol list as strings.
# local
def xal_t15_strs(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(str(head(xs)), xal_t15_strs(tail(xs)))

# Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
# local
def xal_t15_trait_body(ms, assocs, methods, supers, err):
    if (not pairp(ms)):
        return cons(True, [assocs, reverse(methods), supers])
    elif al_truthy(xal_t15_is(head(ms), ":super")):
        if (not pairp(tail(ms))):
            return cons(None, "Trait error: :super needs a supertrait")
        else:
            return xal_t15_trait_body(tail(tail(ms)), assocs, methods, xal_t15_super_list(head(tail(ms))), err)
    elif (pairp(head(ms)) and al_truthy(xal_t15_is(head(head(ms)), ":type"))):
        d = head(ms)
        if (not (pairp(tail(d)) and symbolp(head(tail(d))) and (not (head(tail(d)) is None)))):
            return cons(None, "Trait error: malformed associated type")
        elif al_truthy(xal_t15_space_sym_p(head(tail(d)))):
            return xal_t15_space_err(head(tail(d)))
        elif (str(head(tail(d))) in assocs):
            return cons(None, ("Trait error: associated type " + str(head(tail(d))) + " declared twice"))
        else:
            return xal_t15_trait_body(tail(ms), map_put(assocs, str(head(tail(d))), xal_t15_strs(tail(tail(d)))), methods, supers, err)
    elif (pairp(head(ms)) and symbolp(head(head(ms))) and al_truthy(xal_proper_list_p(head(ms)))):
        return xal_t15_trait_body(tail(ms), assocs, cons(xal_t15_parse_method(head(ms)), methods), supers, err)
    else:
        return cons(None, "Trait error: malformed trait entry")

# Normalize a `:super` spec to a list of `(Super tp ...)` forms.
# local
def xal_t15_super_list(sv):
    if (pairp(sv) and pairp(head(sv))):
        return sv
    elif pairp(sv):
        return [sv]
    else:
        return [[sv]]

# Every method mentions every trait parameter outside projections and carries a non-reserved name.
# local
def xal_t15_chk_methods(ms, tps, assocs, tn: str):
    if (ms is None):
        return cons(True, None)
    elif al_truthy(xal_t15c_reserved_p(string_to_symbol(al_at(head(ms), 0)))):
        return cons(None, ("Trait error: method name " + al_at(head(ms), 0) + " is reserved"))
    else:
        miss = xal_t15_first_unmentioned(tps, head(ms), assocs)
        if (miss is None):
            return xal_t15_chk_methods(tail(ms), tps, assocs, tn)
        else:
            return cons(
                None,
                ("Trait error: method " + al_at(head(ms), 0) + " of trait " + tn + " does not mention type parameter " + miss)
            )

# First trait parameter a method's signature never mentions.
# local
def xal_t15_first_unmentioned(tps, m, assocs):
    if (tps is None):
        return None
    elif (al_truthy(xal_t15_mentions_list_p(xal_t15_param_tys(al_at(m, 1), None), str(head(tps)), assocs)) or
        al_truthy(xal_t15_mentions_p(al_at(m, 2), str(head(tps)), assocs))):
        return xal_t15_first_unmentioned(tail(tps), m, assocs)
    else:
        return str(head(tps))

# Every supertrait argument is one of the declaring trait's parameters.
# local
def xal_t15_chk_supers(ss, tps, tn: str):
    if (ss is None):
        return cons(True, None)
    elif (not (pairp(head(ss)) and symbolp(head(head(ss))) and al_truthy(xal_t15_all_in(tail(head(ss)), tps)))):
        return cons(None, ("Trait error: malformed supertrait of " + tn))
    else:
        return xal_t15_chk_supers(tail(ss), tps, tn)

# True when every element of `xs` is a member of `ys`.
# local
def xal_t15_all_in(xs, ys) -> bool:
    if (xs is None):
        return True
    elif al_truthy(member(head(xs), ys)):
        return xal_t15_all_in(tail(xs), ys)
    else:
        return None

# Register a trait's method names.
# local
def xal_t15_reg_methods(ms, tn: str, mmap):
    if (ms is None):
        return mmap
    else:
        return xal_t15_reg_methods(tail(ms), tn, map_put(mmap, al_at(head(ms), 0), tn))

# First name already registered by another trait (methods and associated types share one namespace per kind).
# local
def xal_t15_name_clash(names, m: dict[str, str]):
    if (names is None):
        return None
    elif (head(names) in m):
        return head(names)
    else:
        return xal_t15_name_clash(tail(names), m)

# Method names of a method record list.
# local
def xal_t15_mnames(ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xal_t15_mnames(tail(ms), cons(al_at(head(ms), 0), acc))

# Register a trait's associated type names.
# local
def xal_t15_reg_assocs(ks, tn: str, amap):
    if (ks is None):
        return amap
    else:
        return xal_t15_reg_assocs(tail(ks), tn, map_put(amap, head(ks), tn))

# Substitute type variables (a string-keyed map to types) in a type.
def xal_t15_tsubst(ty, bm):
    if (symbolp(ty) and (not (ty is None)) and (str(ty) in bm)):
        return bm.get(str(ty))
    elif (not pairp(ty)):
        return ty
    elif al_eq(head(ty), sym("quote")):
        return ty
    else:
        return cons(xal_t15_tsubst(head(ty), bm), xal_t15_tsubst_list(tail(ty), bm))

# xal-t15-tsubst over a list.
# local
def xal_t15_tsubst_list(xs, bm):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xal_t15_tsubst(head(xs), bm), xal_t15_tsubst_list(tail(xs), bm))

# An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
# local
def xal_t15_wild_p(aty) -> bool:
    return (True if (aty is None) else al_or(xal_t15_is(aty, "any"), lambda: al_eq(aty, 0)))

# Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
# constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
def xal_t15_match(pty, aty, vars, bm, assocs):
    if al_truthy(xal_t15_wild_p(aty)):
        return cons(True, bm)
    elif (symbolp(pty) and (not (pty is None)) and al_truthy(member(str(pty), vars))):
        if (not (str(pty) in bm)):
            return cons(True, map_put(bm, str(pty), aty))
        elif al_equal(xal_t15_tkey(bm.get(str(pty))), xal_t15_tkey(aty)):
            return cons(True, bm)
        else:
            return cons(None, bm)
    elif (pairp(pty) and symbolp(head(pty)) and (str(head(pty)) in assocs)):
        return cons(True, bm)
    elif (symbolp(pty) and (not (pty is None)) and (str(pty) in assocs)):
        return cons(True, bm)
    elif (not pairp(pty)):
        return cons(al_equal(xal_t15_tkey(pty), xal_t15_tkey(aty)), bm)
    elif (symbolp(aty) and al_truthy(xal_t15_is(aty, string_downcase(str(head(pty)))))):
        return cons(True, bm)
    elif (not (pairp(aty) and
        al_truthy(xal_proper_list_p(aty)) and
        al_eq(head(aty), head(pty)) and
        al_num_eq(xal_proper_list_len(aty), xal_proper_list_len(pty)))):
        return cons(None, bm)
    else:
        return xal_t15_match_list(tail(pty), tail(aty), vars, bm, assocs)

# xal-t15-match over two equal-length lists.
# local
def xal_t15_match_list(ps, as_, vars, bm, assocs):
    if (not pairp(ps)):
        return cons(True, bm)
    else:
        r = xal_t15_match(head(ps), head(as_), vars, bm, assocs)
        if (head(r) is None):
            return r
        else:
            return xal_t15_match_list(tail(ps), tail(as_), vars, tail(r), assocs)

# Most normalization steps one top-level form may spend (design 2.6 step 7).
# local
def xal_t15_budget():
    return 4096

# Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
# Unresolvable projections fail closed; the step budget bounds cyclic bindings.
def xal_t15_norm(ty, gt, fuel: int):
    if (fuel <= 0):
        return cons(None, "Type error: trait resolution exceeded its work budget")
    elif (not pairp(ty)):
        return cons(True, ty)
    elif al_eq(head(ty), sym("quote")):
        return cons(True, ty)
    else:
        args = xal_t15_norm_list(tail(ty), gt, al_wrap((fuel - 1)), None)
        if (head(args) is None):
            return args
        elif (symbolp(head(ty)) and (str(head(ty)) in al_at(gt, 6))):
            b = xal_t15_proj_binding(str(head(ty)), tail(args), gt)
            if (head(b) is None):
                return b
            else:
                return xal_t15_norm(tail(b), gt, al_wrap((fuel - 8)))
        else:
            return cons(True, cons(head(ty), tail(args)))

# xal-t15-norm over a list of types.
# local
def xal_t15_norm_list(xs, gt, fuel: int, acc):
    if (not pairp(xs)):
        return cons(True, reverse(acc))
    else:
        r = xal_t15_norm(head(xs), gt, fuel)
        if (head(r) is None):
            return r
        else:
            return xal_t15_norm_list(tail(xs), gt, fuel, cons(tail(r), acc))

# The binding of associated type `a` at a concrete tuple, through the instance table.
# local
def xal_t15_proj_binding(a: str, tuple_2, gt):
    tn = (al_at(gt, 6)).get(a)
    inst = xal_t15_find_inst(tn, tuple_2, gt)
    if (inst is None):
        return cons(None, ("Type error: projection (" + a + " " + xal_t15_tuple_text(tuple_2) + ") has no impl"))
    else:
        return cons(True, al_map_get_or(al_at(inst, 3), a, None))

# Space-separated type keys of a tuple.
# local
def xal_t15_tuple_text(tuple_2) -> str:
    if (tuple_2 is None):
        return ""
    elif (tail(tuple_2) is None):
        return xal_t15_tkey(head(tuple_2))
    else:
        return (xal_t15_tkey(head(tuple_2)) + " " + xal_t15_tuple_text(tail(tuple_2)))

# Instance of trait `tn` at an exact tuple, or nil.
def xal_t15_find_inst(tn: str, tuple_2, gt):
    return xal_t15_find_inst_loop(al_map_get_or(al_at(gt, 2), tn, None), xal_t15_tkey(tuple_2))

# Loop of xal-t15-find-inst.
# local
def xal_t15_find_inst_loop(is_, k: str):
    if (is_ is None):
        return None
    elif al_equal(xal_t15_tkey(al_at(head(is_), 1)), k):
        return head(is_)
    else:
        return xal_t15_find_inst_loop(tail(is_), k)

# Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
# local
def xal_t15_impl_members(ms, defs, binds, tn: str):
    if (not pairp(ms)):
        return cons(True, [defs, binds])
    elif (pairp(head(ms)) and
        al_truthy(xal_t15c_def_head_p(head(head(ms)))) and
        pairp(tail(head(ms))) and
        symbolp(head(tail(head(ms))))):
        mn = string_downcase(str(head(tail(head(ms)))))
        if (mn in defs):
            return cons(None, ("Impl error: method " + mn + " defined twice in an impl of " + tn))
        else:
            return xal_t15_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
    elif (pairp(head(ms)) and
        al_truthy(xal_t15_is(head(head(ms)), ":type")) and
        al_num_eq(xal_proper_list_len(head(ms)), 3) and
        symbolp(head(tail(head(ms))))):
        an = str(head(tail(head(ms))))
        if (an in binds):
            return cons(None, ("Impl error: associated type " + an + " bound twice in an impl of " + tn))
        else:
            return xal_t15_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
    else:
        return cons(None, ("Impl error: malformed impl member in an impl of " + tn))

# Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
# local
def xal_t15_chk_impl(tr, defs, binds, what: str):
    missing = xal_t15_missing_method(al_at(tr, 3), defs)
    unknown = xal_t15_unknown_key(map_keys(defs), xal_t15_method_names(al_at(tr, 3), {}))
    unbound = xal_t15_unknown_key(map_keys(al_at(tr, 2)), binds)
    stray = xal_t15_unknown_key(map_keys(binds), al_at(tr, 2))
    if (not (missing is None)):
        return cons(
            None,
            ("Impl error: impl of trait " + al_at(tr, 0) + " for " + what + " does not define method " + missing)
        )
    elif (not (unknown is None)):
        return cons(None, ("Impl error: " + unknown + " is not a method of trait " + al_at(tr, 0)))
    elif (not (unbound is None)):
        return cons(
            None,
            ("Impl error: impl of trait " + al_at(tr, 0) + " for " + what + " does not bind associated type " + unbound)
        )
    elif (not (stray is None)):
        return cons(None, ("Impl error: " + stray + " is not an associated type of trait " + al_at(tr, 0)))
    else:
        return cons(True, None)

# First method with neither an impl definition nor a default.
# local
def xal_t15_missing_method(ms, defs):
    if (ms is None):
        return None
    elif ((al_at(head(ms), 0) in defs) or (not (al_at(head(ms), 4) is None))):
        return xal_t15_missing_method(tail(ms), defs)
    else:
        return al_at(head(ms), 0)

# Method names as a set.
# local
def xal_t15_method_names(ms, acc):
    if (ms is None):
        return acc
    else:
        return xal_t15_method_names(tail(ms), map_put(acc, al_at(head(ms), 0), True))

# First key absent from a map.
# local
def xal_t15_unknown_key(ks, m):
    if (ks is None):
        return None
    elif (head(ks) in m):
        return xal_t15_unknown_key(tail(ks), m)
    else:
        return head(ks)

# An impl target: a non-space type name or a symbol-headed type, never a structural record.
# local
def xal_t15_target_bad(ts):
    if (not pairp(ts)):
        return None
    elif al_truthy(xal_t15_space_sym_p(head(ts))):
        return ("Type error: type name |" + str(head(ts)) + "| is reserved: names may not start with a space")
    elif al_truthy(xal_t15_rec_form_p(head(ts))):
        return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
    elif (not ((symbolp(head(ts)) and (not (head(ts) is None)) and (not al_truthy(xal_t15_kw_p(head(ts))))) or
        (pairp(head(ts)) and al_truthy(xal_proper_list_p(head(ts))) and symbolp(head(head(ts)))))):
        return "Impl error: malformed impl target"
    else:
        return xal_t15_target_bad(tail(ts))

# Collect one concrete impl of a Wave-T15 trait as an instance.
# local
def xal_t15_add_cimpl(f, gt):
    tn = string_downcase(str(head(head(tail(f)))))
    tr = (al_at(gt, 0)).get(tn)
    tuple_2 = tail(head(tail(f)))
    if (not al_num_eq(xal_proper_list_len(tuple_2), xal_proper_list_len(al_at(tr, 1)))):
        return cons(
            None,
            ("Type error: trait " + tn + " expects " + str(xal_proper_list_len(al_at(tr, 1))) + " type arguments, got " + str(xal_proper_list_len(tuple_2)))
        )
    elif (not (xal_t15_target_bad(tuple_2) is None)):
        return cons(None, xal_t15_target_bad(tuple_2))
    else:
        return xal_let_ok(
            (mb(xal_t15_impl_members(tail(tail(f)), {}, {}, tn)))(_c(xal_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xal_t15_tuple_text(tuple_2)))),
            cons(
                True,
                xal_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), tn, xal_append_fast(
                    al_map_get_or(al_at(gt, 2), tn, None),
                    [[tn, tuple_2, al_at(mb, 0), al_at(mb, 1), sym("concrete")]]
                )), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )

# Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
# local
def xal_t15_pdecls(ds, acc):
    if (not pairp(ds)):
        return reverse(acc)
    elif pairp(head(ds)):
        return xal_t15_pdecls(tail(ds), cons(xal_t15_strs(head(ds)), acc))
    else:
        return xal_t15_pdecls(tail(ds), cons([str(head(ds))], acc))

# Every impl variable occurring in a pattern list, in order (so repeats are visible).
# local
def xal_t15_pat_vars(ps, vars, acc):
    if (not pairp(ps)):
        return acc
    elif (symbolp(head(ps)) and (not (head(ps) is None)) and al_truthy(member(str(head(ps)), vars))):
        return xal_t15_pat_vars(tail(ps), vars, cons(str(head(ps)), acc))
    elif pairp(head(ps)):
        return xal_t15_pat_vars(tail(ps), vars, xal_t15_pat_vars(tail(head(ps)), vars, acc))
    else:
        return xal_t15_pat_vars(tail(ps), vars, acc)

# First repeated element of a list.
# local
def xal_t15_first_dup(xs, seen: dict[str, bool]):
    if (xs is None):
        return None
    elif (head(xs) in seen):
        return head(xs)
    else:
        return xal_t15_first_dup(tail(xs), map_put(seen, head(xs), True))

# True when some pattern position is not a bare impl variable.
# local
def xal_t15_anchored_p(ps, vars) -> bool:
    if (not pairp(ps)):
        return None
    elif (symbolp(head(ps)) and al_truthy(member(str(head(ps)), vars))):
        return xal_t15_anchored_p(tail(ps), vars)
    else:
        return True

# Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
# local
def xal_t15_add_pimpl(f, gt):
    head_2 = nth(2, f)
    tn = string_downcase(str(head(head_2)))
    tr = (al_at(gt, 0)).get(tn)
    decls = xal_t15_pdecls(head(tail(f)), None)
    vars = xal_t15_map_car(decls)
    pats = tail(head_2)
    return xal_let_ok(
        (_v(xal_t15_chk_tvars(xal_t15_syms(vars), {}, ("an impl of " + tn))))(mb(xal_t15_impl_members(xal_t15_dropn(f, 3), {}, {}, tn))),
        (cons(
            None,
            ("Type error: trait " + tn + " expects " + str(xal_proper_list_len(al_at(tr, 1))) + " type arguments, got " + str(xal_proper_list_len(pats)))
        ) if (not al_num_eq(xal_proper_list_len(pats), xal_proper_list_len(al_at(tr, 1)))) else (cons(None, xal_t15_target_bad(pats)) if (not (xal_t15_target_bad(pats) is None)) else (cons(
            None,
            ("Impl error: impl variable " + xal_t15_first_dup(xal_t15_pat_vars(pats, vars, None), {}) + " occurs twice in the target of trait " + tn)
        ) if (not (xal_t15_first_dup(xal_t15_pat_vars(pats, vars, None), {}) is None)) else (cons(None, ("Impl error: impl of " + tn + " must anchor at least one position")) if (not al_truthy(xal_t15_anchored_p(pats, vars))) else xal_let_ok(
            (_c(xal_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xal_t15_tuple_text(pats))))(),
            cons(
                True,
                xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), map_put(al_at(gt, 3), tn, cons([tn, decls, pats, al_at(mb, 0), al_at(mb, 1)], al_map_get_or(al_at(gt, 3), tn, None))), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )))))
    )

# First elements of a list of lists.
# local
def xal_t15_map_car(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(head(head(xs)), xal_t15_map_car(tail(xs)))

# Strings as symbols.
# local
def xal_t15_syms(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(string_to_symbol(head(xs)), xal_t15_syms(tail(xs)))

# Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
# local
def xal_t15_pimpl_try(pi, tuple_2, gt):
    vars = xal_t15_map_car(al_at(pi, 1))
    m = xal_t15_match_list(al_at(pi, 2), tuple_2, vars, {}, {})
    if ((head(m) is None) or
        (not al_truthy(xal_t15_all_bound(vars, tail(m)))) or
        (not al_truthy(xal_t15_bounds_ok(al_at(pi, 1), tail(m), gt)))):
        return None
    else:
        return [
            al_at(pi, 0),
            tuple_2,
            xal_t15_subst_defs(map_keys(al_at(pi, 3)), al_at(pi, 3), tail(m), {}),
            xal_t15_subst_binds(map_keys(al_at(pi, 4)), al_at(pi, 4), tail(m), {}),
            sym("param")
        ]

# True when every variable is bound.
# local
def xal_t15_all_bound(vars, bm) -> bool:
    if (vars is None):
        return True
    elif (head(vars) in bm):
        return xal_t15_all_bound(tail(vars), bm)
    else:
        return None

# Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
# local
def xal_t15_bounds_ok(decls, bm, gt) -> bool:
    if (decls is None):
        return True
    elif al_truthy(xal_t15_has_all(tail(head(decls)), bm.get(head(head(decls))), gt)):
        return xal_t15_bounds_ok(tail(decls), bm, gt)
    else:
        return None

# True when a type implements every listed single-parameter trait.
# local
def xal_t15_has_all(trs, ty, gt) -> bool:
    if (trs is None):
        return True
    elif al_truthy(xal_t15_has_impl1(head(trs), ty, gt)):
        return xal_t15_has_all(tail(trs), ty, gt)
    else:
        return None

# True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
# parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
def xal_t15_has_impl1(tn: str, ty, gt) -> bool:
    return (
        al_bool((not (member(xal_t15_tkey(ty), al_map_get_or(al_at(gt, 5), tn, None)) is None))) or
        al_bool((not (xal_t15_find_inst(tn, [ty], gt) is None)))
    )

# Substitute impl variables in the parameter and return annotations of every member def.
# local
def xal_t15_subst_defs(ks, defs, bm, acc):
    if (ks is None):
        return acc
    else:
        return xal_t15_subst_defs(tail(ks), defs, bm, map_put(acc, head(ks), xal_t15_subst_def(defs.get(head(ks)), bm)))

# Substitute impl variables in the bound types of associated types.
# local
def xal_t15_subst_binds(ks, binds, bm, acc):
    if (ks is None):
        return acc
    else:
        return xal_t15_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xal_t15_tsubst(binds.get(head(ks)), bm)))

# Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
def xal_t15_subst_def(d, bm):
    return xal_t15_map_annots(d, (lambda ty: xal_t15_tsubst(ty, bm)))

# Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
# lambda parameters and returns in the body.
def xal_t15_map_annots(d, fn):
    sp = xal_t15_split_tail(tail(tail(tail(d))))
    return xal_append_fast(
        [head(d), head(tail(d)), xal_t15_ma_params(nth(2, d), fn)],
        xal_append_fast(xal_t15_ma_prefix(head(sp), fn), xal_t15_ma_body_list(tail(sp), fn))
    )

# Map the `-> R` part of a def prefix.
# local
def xal_t15_ma_prefix(pre, fn):
    if (pairp(pre) and al_truthy(xal_arrow_sym_p(head(pre))) and pairp(tail(pre))):
        return cons(head(pre), cons(fn(head(tail(pre))), tail(tail(pre))))
    else:
        return pre

# Map the types of a parameter list.
# local
def xal_t15_ma_params(ps, fn):
    if (not pairp(ps)):
        return ps
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return cons(
            cons(head(head(ps)), cons(fn(head(tail(head(ps)))), tail(tail(head(ps))))),
            xal_t15_ma_params(tail(ps), fn)
        )
    else:
        return cons(head(ps), xal_t15_ma_params(tail(ps), fn))

# Map the annotations of a list of body forms.
# local
def xal_t15_ma_body_list(xs, fn):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xal_t15_ma_body(head(xs), fn), xal_t15_ma_body_list(tail(xs), fn))

# Map the annotations of one body form.
# local
def xal_t15_ma_body(e, fn):
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    elif (al_truthy(member(head(e), [sym("let"), sym("let*")])) and
        pairp(tail(e)) and
        al_truthy(xal_proper_list_p(head(tail(e))))):
        return cons(head(e), cons(xal_t15_ma_binders(head(tail(e)), fn), xal_t15_ma_body_list(tail(tail(e)), fn)))
    elif (al_eq(head(e), sym("lambda")) and
        pairp(tail(e)) and
        al_truthy(xal_proper_list_p(head(tail(e))))):
        return cons(
            sym("lambda"),
            cons(
                xal_t15_ma_params(head(tail(e)), fn),
                (
                    cons(nth(2, e), cons(fn(nth(3, e)), xal_t15_ma_body_list(tail(tail(tail(tail(e)))), fn)))
                    if (pairp(tail(tail(e))) and al_truthy(xal_arrow_sym_p(nth(2, e))) and pairp(tail(tail(tail(e)))))
                    else xal_t15_ma_body_list(tail(tail(e)), fn)
                )
            )
        )
    else:
        return cons(head(e), xal_t15_ma_body_list(tail(e), fn))

# Map typed let binders.
# local
def xal_t15_ma_binders(bs, fn):
    if (not pairp(bs)):
        return bs
    elif (pairp(head(bs)) and pairp(head(head(bs))) and pairp(tail(head(head(bs))))):
        return cons(
            cons(
                [head(head(head(bs))), fn(head(tail(head(head(bs)))))],
                xal_t15_ma_body_list(tail(head(bs)), fn)
            ),
            xal_t15_ma_binders(tail(bs), fn)
        )
    else:
        return cons(xal_t15_ma_body_list(head(bs), fn), xal_t15_ma_binders(tail(bs), fn))

# Two impl target positions unify (a bare impl variable unifies with anything).
# local
def xal_t15_unify_pos(p, q, vp, vq) -> bool:
    if (symbolp(p) and (not (p is None)) and al_truthy(member(str(p), vp))):
        return True
    elif (symbolp(q) and (not (q is None)) and al_truthy(member(str(q), vq))):
        return True
    elif (pairp(p) and
        pairp(q) and
        al_eq(head(p), head(q)) and
        al_num_eq(xal_proper_list_len(p), xal_proper_list_len(q))):
        return xal_t15_unify_list(tail(p), tail(q), vp, vq)
    else:
        return al_equal(xal_t15_tkey(p), xal_t15_tkey(q))

# xal-t15-unify-pos over two equal-length position lists.
# local
def xal_t15_unify_list(ps, qs, vp, vq) -> bool:
    if (not pairp(ps)):
        return True
    elif al_truthy(xal_t15_unify_pos(head(ps), head(qs), vp, vq)):
        return xal_t15_unify_list(tail(ps), tail(qs), vp, vq)
    else:
        return None

# Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
# local
def xal_t15_chk_overlap(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        tn = head(tns)
        pats = xal_append_fast(
            xal_t15_inst_pats(al_map_get_or(al_at(gt, 2), tn, None), None),
            xal_t15_pimpl_pats(al_map_get_or(al_at(gt, 3), tn, None), None)
        )
        bad = xal_t15_first_overlap(pats)
        if (bad is None):
            return xal_t15_chk_overlap(tail(tns), gt)
        else:
            return cons(None, ("Impl error: overlapping impls of trait " + tn + " for " + bad))

# Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
# local
def xal_t15_inst_pats(is_, acc):
    if (is_ is None):
        return acc
    elif al_eq(al_at(head(is_), 4), sym("concrete")):
        return xal_t15_inst_pats(tail(is_), cons(cons(al_at(head(is_), 1), None), acc))
    else:
        return xal_t15_inst_pats(tail(is_), acc)

# Parameterized impl targets as `(patterns . vars)`.
# local
def xal_t15_pimpl_pats(ps, acc):
    if (ps is None):
        return acc
    else:
        return xal_t15_pimpl_pats(tail(ps), cons(cons(al_at(head(ps), 2), xal_t15_map_car(al_at(head(ps), 1))), acc))

# First overlapping pair, described as `<t1> and <t2>`.
# local
def xal_t15_first_overlap(pats):
    if (pats is None):
        return None
    else:
        hit = xal_t15_overlap_with(head(pats), tail(pats))
        if (hit is None):
            return xal_t15_first_overlap(tail(pats))
        else:
            return hit

# Overlap of one target with any later one.
# local
def xal_t15_overlap_with(p, qs):
    if (qs is None):
        return None
    elif al_truthy(xal_t15_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs)))):
        return ("(" + xal_t15_tuple_text(head(p)) + ") and (" + xal_t15_tuple_text(head(head(qs))) + ")")
    else:
        return xal_t15_overlap_with(p, tail(qs))

# A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
# local
def xal_t15_modelled_ty_p(ty) -> bool:
    if symbolp(ty):
        return al_bool((not (al_truthy(xal_sym_bang_p(ty)) or al_truthy(xal_t15_is(ty, "fn")))))
    elif (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    elif (al_truthy(xal_t15_is(head(ty), "fn")) or
        al_truthy(xal_sym_bang_p(head(ty))) or
        al_eq(head(ty), sym("quote"))):
        return None
    else:
        return xal_t15_modelled_list_p(tail(ty))

# xal-t15-modelled-ty-p over type arguments.
# local
def xal_t15_modelled_list_p(xs) -> bool:
    if (not pairp(xs)):
        return True
    elif al_truthy(xal_t15_modelled_ty_p(head(xs))):
        return xal_t15_modelled_list_p(tail(xs))
    else:
        return None

# Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
# modelled and meeting their declared bounds).
# local
def xal_t15_chk_insts(is_, gt):
    if (is_ is None):
        return cons(True, None)
    else:
        inst = head(is_)
        tr = (al_at(gt, 0)).get(al_at(inst, 0))
        return xal_let_ok(
            (_s(xal_t15_chk_inst_supers(al_at(tr, 4), tr, inst, gt)))(_b(xal_t15_chk_inst_binds(map_keys(al_at(tr, 2)), tr, inst, gt))),
            xal_t15_chk_insts(tail(is_), gt)
        )

# Supertrait obligations of one instance.
# local
def xal_t15_chk_inst_supers(ss, tr, inst, gt):
    if (ss is None):
        return cons(True, None)
    else:
        sup = string_downcase(str(head(head(ss))))
        bm = xal_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {})
        tup = xal_t15_tsubst_list(tail(head(ss)), bm)
        ok = (
            al_bool((not (xal_t15_find_inst(sup, tup, gt) is None)))
            if (sup in al_at(gt, 0))
            else (xal_t15_has_impl1(sup, head(tup), gt) if al_num_eq(xal_proper_list_len(tup), 1) else None)
        )
        if al_truthy(ok):
            return xal_t15_chk_inst_supers(tail(ss), tr, inst, gt)
        else:
            return cons(
                None,
                ("Type error: types (" + xal_t15_tuple_text(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0) + " for (" + xal_t15_tuple_text(al_at(inst, 1)) + ")")
            )

# Map from names to values, pairwise.
def xal_t15_zip_map(ks, vs, acc):
    if ((not pairp(ks)) or (not pairp(vs))):
        return acc
    else:
        return xal_t15_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))

# Associated type bindings of one instance.
# local
def xal_t15_chk_inst_binds(as_, tr, inst, gt):
    if (as_ is None):
        return cons(True, None)
    else:
        a = head(as_)
        n = xal_t15_norm(al_map_get_or(al_at(inst, 3), a, None), gt, xal_t15_budget())
        if (head(n) is None):
            return n
        elif (not al_truthy(xal_t15_modelled_ty_p(tail(n)))):
            return cons(
                None,
                ("Unmodelled associated type binding: " + a + " = " + xal_t15_tkey(tail(n)) + " in the impl of " + al_at(tr, 0) + " for (" + xal_t15_tuple_text(al_at(inst, 1)) + ")")
            )
        elif (not al_truthy(xal_t15_has_all((al_at(tr, 2)).get(a), tail(n), gt))):
            return cons(
                None,
                ("Type error: associated type " + a + " = " + xal_t15_tkey(tail(n)) + " does not meet its bounds")
            )
        else:
            return xal_t15_chk_inst_binds(tail(as_), tr, inst, gt)

# Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
# local
def xal_t15_split_where(xs, acc):
    if (not pairp(xs)):
        return cons(reverse(acc), sym("none"))
    elif al_eq(head(xs), sym(":where")):
        return cons(reverse(acc), tail(xs))
    else:
        return xal_t15_split_where(tail(xs), cons(head(xs), acc))

# Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
# local
def xal_t15_pre_vars(ps, vars, cs):
    if (not pairp(ps)):
        return cons(reverse(vars), reverse(cs))
    elif (pairp(head(ps)) and symbolp(head(head(ps)))):
        return xal_t15_pre_vars(tail(ps), cons(str(head(head(ps))), vars), xal_t15_shorthand(tail(head(ps)), head(head(ps)), cs))
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        (not al_truthy(xal_sym_bang_p(head(ps)))) and
        (not numberp(head(ps)))):
        return xal_t15_pre_vars(tail(ps), cons(str(head(ps)), vars), cs)
    else:
        return xal_t15_pre_vars(tail(ps), vars, cs)

# `(a Ord Eq)` means `(Ord a) (Eq a)`.
# local
def xal_t15_shorthand(trs, v, cs):
    if (not pairp(trs)):
        return cs
    else:
        return xal_t15_shorthand(tail(trs), v, cons([head(trs), v], cs))

# True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
# local
def xal_t15_gen_p(hdr, gt) -> bool:
    return (
        (
            (
                lambda sw:
                    (
                        True
                        if (not al_eq(tail(sw), sym("none")))
                        else xal_t15_cs_t15_p(tail(xal_t15_pre_vars(head(sw), None, None)), gt)
                    )
            )(xal_t15_split_where(tail(hdr), None))
            if al_truthy(xal_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# True when some constraint names a Wave-T15 trait.
# local
def xal_t15_cs_t15_p(cs, gt) -> bool:
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        (string_downcase(str(head(head(cs)))) in al_at(gt, 0))):
        return True
    else:
        return xal_t15_cs_t15_p(tail(cs), gt)

# True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
# local
def xal_t15_legacy_only_p(cs, vars, gt) -> bool:
    if (not pairp(cs)):
        return True
    elif (pairp(head(cs)) and
        al_num_eq(xal_proper_list_len(head(cs)), 2) and
        symbolp(head(head(cs))) and
        (not al_eq(head(head(cs)), sym("="))) and
        (not (string_downcase(str(head(head(cs)))) in al_at(gt, 0))) and
        symbolp(head(tail(head(cs)))) and
        al_truthy(member(str(head(tail(head(cs)))), vars))):
        return xal_t15_legacy_only_p(tail(cs), vars, gt)
    else:
        return None

# Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
# local
def xal_t15_to_shorthand(hdr, cs):
    return cons(head(hdr), xal_t15_shorthand_params(head(xal_t15_split_where(tail(hdr), None)), cs))

# Attach every constraint on a variable to its header entry.
# local
def xal_t15_shorthand_params(ps, cs):
    if (not pairp(ps)):
        return None
    else:
        p = head(ps)
        v = (head(p) if pairp(p) else p)
        old = (tail(p) if pairp(p) else None)
        more = xal_t15_traits_on(v, cs)
        return cons(
            (p if ((old is None) and (more is None)) else cons(v, xal_append_fast(old, more))),
            xal_t15_shorthand_params(tail(ps), cs)
        )

# Trait names constraining one variable.
# local
def xal_t15_traits_on(v, cs):
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and al_eq(head(tail(head(cs))), v)):
        return cons(head(head(cs)), xal_t15_traits_on(v, tail(cs)))
    else:
        return xal_t15_traits_on(v, tail(cs))

# Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
# malformed entries are rejected.
# local
def xal_t15_chk_cs(cs, gt, g: str):
    if (cs is None):
        return cons(True, None)
    elif (not (pairp(head(cs)) and al_truthy(xal_proper_list_p(head(cs))) and symbolp(head(head(cs))))):
        return cons(None, ("Type error: malformed constraint in " + g))
    elif al_eq(head(head(cs)), sym("=")):
        if (al_num_eq(xal_proper_list_len(head(cs)), 3) and
            pairp(head(tail(head(cs)))) and
            symbolp(head(head(tail(head(cs))))) and
            (str(head(head(tail(head(cs))))) in al_at(gt, 6))):
            return xal_t15_chk_cs(tail(cs), gt, g)
        else:
            return cons(None, ("Type error: malformed equality constraint in " + g))
    elif (string_downcase(str(head(head(cs)))) in al_at(gt, 0)):
        n = xal_proper_list_len(al_at((al_at(gt, 0)).get(string_downcase(str(head(head(cs))))), 1))
        if al_num_eq(n, xal_proper_list_len(tail(head(cs)))):
            return xal_t15_chk_cs(tail(cs), gt, g)
        else:
            return cons(
                None,
                ("Type error: trait " + string_downcase(str(head(head(cs)))) + " expects " + str(n) + " type arguments, got " + str(xal_proper_list_len(tail(head(cs)))))
            )
    elif al_num_eq(xal_proper_list_len(head(cs)), 2):
        return xal_t15_chk_cs(tail(cs), gt, g)
    else:
        return cons(None, ("Type error: constraint " + format_sexp(head(cs)) + " names no known trait"))

# First header variable that occurs in no parameter type and no return type outside projections (design A10).
# local
def xal_t15_undetermined(vars, ptys, rt, assocs):
    if (vars is None):
        return None
    elif (al_truthy(xal_t15_mentions_list_p(ptys, head(vars), assocs)) or
        al_truthy(xal_t15_mentions_p(rt, head(vars), assocs))):
        return xal_t15_undetermined(tail(vars), ptys, rt, assocs)
    else:
        return head(vars)

# Projections in a list of types: `((assoc . args) ...)`.
# local
def xal_t15_projs(stk, assocs, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xal_t15_projs(tail(stk), assocs, acc)
    elif (symbolp(head(head(stk))) and (str(head(head(stk))) in assocs)):
        return xal_t15_projs(tail(stk), assocs, cons(head(stk), acc))
    else:
        return xal_t15_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc)

# Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
# local
def xal_t15_chk_entail(prs, cs, gt):
    if (prs is None):
        return cons(True, None)
    elif al_truthy(xal_t15_entailed_p((al_at(gt, 6)).get(str(head(head(prs)))), tail(head(prs)), cs)):
        return xal_t15_chk_entail(tail(prs), cs, gt)
    else:
        return cons(
            None,
            ("Type error: projection " + format_sexp(head(prs)) + " requires a (" + (al_at(gt, 6)).get(str(head(head(prs)))) + " " + xal_t15_tuple_text(tail(head(prs))) + ") constraint")
        )

# True when some constraint is exactly `(Trait args...)`.
# local
def xal_t15_entailed_p(tn: str, args, cs) -> bool:
    if (cs is None):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        al_equal(string_downcase(str(head(head(cs)))), tn) and
        al_equal(xal_t15_tkey(tail(head(cs))), xal_t15_tkey(args))):
        return True
    else:
        return xal_t15_entailed_p(tn, args, tail(cs))

# Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
# local
def xal_t15_inst_cap():
    return 64

# Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
# constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
# local
def xal_t15_solve(cs, vars, sols, gt):
    if (sols is None):
        return None
    elif (cs is None):
        return sols
    elif (xal_proper_list_len(sols) > xal_t15_inst_cap()):
        return sols
    else:
        return xal_t15_solve(tail(cs), vars, xal_t15_solve_one(head(cs), vars, sols, gt, None), gt)

# Extend or filter every solution by one constraint.
# local
def xal_t15_solve_one(c, vars, sols, gt, acc):
    if (sols is None):
        return acc
    else:
        return xal_t15_solve_one(c, vars, tail(sols), gt, xal_append_fast(xal_t15_extend(c, vars, head(sols), gt), acc))

# All extensions of one solution by one constraint.
# local
def xal_t15_extend(c, vars, s, gt):
    tn = string_downcase(str(head(c)))
    if al_eq(head(c), sym("=")):
        if al_truthy(xal_t15_eq_holds(head(tail(c)), nth(2, c), s, gt)):
            return [s]
        else:
            return None
    elif (tn in al_at(gt, 0)):
        return xal_t15_ext_insts(tail(c), vars, s, al_map_get_or(al_at(gt, 2), tn, None), None)
    elif (symbolp(head(tail(c))) and (str(head(tail(c))) in s)):
        if al_truthy(xal_t15_has_impl1(tn, s.get(str(head(tail(c)))), gt)):
            return [s]
        else:
            return None
    elif symbolp(head(tail(c))):
        return xal_t15_ext_legacy(str(head(tail(c))), s, al_map_get_or(al_at(gt, 5), tn, None), None)
    else:
        return None

# Extensions of a solution through every instance of a Wave-T15 trait.
# local
def xal_t15_ext_insts(args, vars, s, is_, acc):
    if (is_ is None):
        return acc
    else:
        m = xal_t15_match_list(args, al_at(head(is_), 1), vars, s, {})
        return xal_t15_ext_insts(args, vars, s, tail(is_), (cons(tail(m), acc) if al_truthy(head(m)) else acc))

# Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
# local
def xal_t15_ext_legacy(v: str, s, keys, acc):
    if (keys is None):
        return acc
    elif al_truthy(string_eq_at(head(keys), 0, "ctor:")):
        return xal_t15_ext_legacy(v, s, tail(keys), acc)
    else:
        pr = try_parse_lisp(head(keys))
        return xal_t15_ext_legacy(v, s, tail(keys), (cons(map_put(s, v, al_at(pr, 1)), acc) if al_eq(al_at(pr, 0), sym("ok")) else acc))

# An equality constraint holds under a solution when both sides normalize to one type.
# local
def xal_t15_eq_holds(lhs, rhs, s, gt) -> bool:
    a = xal_t15_norm(xal_t15_tsubst(lhs, s), gt, xal_t15_budget())
    b = xal_t15_norm(xal_t15_tsubst(rhs, s), gt, xal_t15_budget())
    return (
        (al_equal(xal_t15_tkey(tail(a)), xal_t15_tkey(tail(b))) if al_truthy(head(b)) else None)
        if al_truthy(head(a))
        else None
    )

# Variables a constraint list mentions (they must all be bound by every solution).
# local
def xal_t15_cs_vars(cs, vars, acc):
    if (cs is None):
        return acc
    else:
        return xal_t15_cs_vars(tail(cs), vars, xal_t15_vars_in([head(cs)], vars, acc))

# Header variables occurring in a form list.
# local
def xal_t15_vars_in(stk, vars, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xal_t15_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(member(str(head(stk)), vars)) and
        (not al_truthy(member(str(head(stk)), acc)))):
        return xal_t15_vars_in(tail(stk), vars, cons(str(head(stk)), acc))
    else:
        return xal_t15_vars_in(tail(stk), vars, acc)

# Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
# variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
# target must check at least one instance).
# local
def xal_t15_parse_gen(f, gt):
    hdr = head(tail(f))
    g = string_downcase(str(head(hdr)))
    sw = xal_t15_split_where(tail(hdr), None)
    pv = xal_t15_pre_vars(head(sw), None, None)
    vars = head(pv)
    cs = xal_append_fast(tail(pv), (None if al_eq(tail(sw), sym("none")) else tail(sw)))
    sp = xal_t15_split_tail(tail(tail(tail(f))))
    rt = (
        head(tail(head(sp)))
        if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
        else None
    )
    ptys = xal_t15_param_tys(nth(2, f), None)
    return xal_let_ok(
        (_v(xal_t15_chk_tvars(xal_t15_syms(vars), {}, ("generic " + g))))(
            _e(
                (
                    cons(None, "Type error: :where needs at least one constraint")
                    if ((not al_eq(tail(sw), sym("none"))) and (tail(sw) is None))
                    else cons(True, None)
                )
            ),
            _c(xal_t15_chk_cs(cs, gt, g)),
            _d(
                (
                    lambda u:
                        (
                            cons(True, None)
                            if (u is None)
                            else cons(
                                None,
                                ("Type error: type parameter " + u + " of " + g + " is not determined by its parameters or result" + " (it appears only in :where or inside projections)")
                            )
                        )
                )(xal_t15_undetermined(vars, ptys, rt, al_at(gt, 6)))
            ),
            _n(xal_t15_chk_entail(xal_t15_projs(cons(rt, ptys), al_at(gt, 6), None), cs, gt))
        ),
        (
            lambda cvars:
                (
                    lambda sols:
                        (cons(None, ("Too many monomorphic instances of constrained generic " + g + " (limit 64)")) if (xal_proper_list_len(sols) > xal_t15_inst_cap()) else (cons(
                            None,
                            ("Verification target " + g + " has zero checked instances: no impl satisfies its constraints")
                        ) if (sols is None) else cons(True, [g, vars, cvars, cs, f, sols])))
                )(xal_t15_full_sols(xal_t15_solve(cs, vars, [{}], gt), cvars, None))
        )(xal_t15_cs_vars(cs, vars, None))
    )

# Keep the solutions binding every constrained variable, de-duplicated by their binding key.
# local
def xal_t15_full_sols(sols, cvars, acc):
    if (sols is None):
        return reverse(acc)
    elif (not al_truthy(xal_t15_all_bound(cvars, head(sols)))):
        return xal_t15_full_sols(tail(sols), cvars, acc)
    elif al_truthy(xal_t15_sol_member(xal_t15_sol_key(head(sols), cvars), acc, cvars)):
        return xal_t15_full_sols(tail(sols), cvars, acc)
    else:
        return xal_t15_full_sols(tail(sols), cvars, cons(head(sols), acc))

# Binding key of a solution over the constrained variables.
# local
def xal_t15_sol_key(s, cvars) -> str:
    return xal_t15_tkey(xal_t15_sol_tuple(s, cvars))

# Bound types of the constrained variables, in order.
# local
def xal_t15_sol_tuple(s, cvars):
    if (cvars is None):
        return None
    else:
        return cons(s.get(head(cvars)), xal_t15_sol_tuple(s, tail(cvars)))

# True when a solution with this key is already present.
# local
def xal_t15_sol_member(k: str, sols, cvars) -> bool:
    if (sols is None):
        return None
    elif al_equal(xal_t15_sol_key(head(sols), cvars), k):
        return True
    else:
        return xal_t15_sol_member(k, tail(sols), cvars)

# Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
def xal_t15_impl_name(tn: str, tuple_2, m: str):
    return string_to_symbol(("__xt15_impl_" + xal_t15c_zenc(tn) + "_" + xal_t15_comps(tuple_2) + "_" + xal_t15c_zenc(m)))

# Tuple components joined by `__`.
# local
def xal_t15_comps(tuple_2) -> str:
    if (tail(tuple_2) is None):
        return xal_t15c_zenc(xal_t15_tkey(head(tuple_2)))
    else:
        return (xal_t15c_zenc(xal_t15_tkey(head(tuple_2))) + "__" + xal_t15_comps(tail(tuple_2)))

# Name of a generic's instance at a solution tuple.
def xal_t15_gen_inst_name(g: str, tuple_2):
    return string_to_symbol((g + "__xt15_" + ("unit" if (tuple_2 is None) else xal_t15_comps(tuple_2))))

# Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
# `(trait . tuple)` a parameterized impl may still supply.
# local
def xal_t15_wok(e, ty):
    return [True, e, ty, None]

# Failure result of the trait walker.
# local
def xal_t15_wbad(msg: str, need):
    return [None, msg, None, need]

# Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
# local
def xal_t15_trait_bm(tr, tuple_2):
    return xal_t15_assoc_bm(map_keys(al_at(tr, 2)), tuple_2, xal_t15_zip_map(al_at(tr, 1), tuple_2, {}))

# Add `a -> (a t1 ... tn)` for every associated type name.
# local
def xal_t15_assoc_bm(as_, tuple_2, bm):
    if (as_ is None):
        return bm
    else:
        return xal_t15_assoc_bm(tail(as_), tuple_2, map_put(bm, head(as_), cons(string_to_symbol(head(as_)), tuple_2)))

# Normalized type or nil (resolution failures read as unknown, which only weakens inference).
# local
def xal_t15_norm_or_nil(ty, gt):
    r = xal_t15_norm(ty, gt, xal_t15_budget())
    if al_truthy(head(r)):
        return tail(r)
    else:
        return None

# Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
# expected result type, projection arguments checked last, no unique-impl fallback.
# local
def xal_t15_res_method(tr, mrec, atys, want, gt):
    tps = al_at(tr, 1)
    ptys = xal_t15_param_tys(al_at(mrec, 1), None)
    m1 = xal_t15_match_list(ptys, atys, tps, {}, al_at(gt, 6))
    m2 = (
        xal_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(gt, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (al_at(mrec, 2) is None)))
        else m1
    )
    if (head(m1) is None):
        return xal_t15_wbad(("Type error: arguments of trait method " + al_at(mrec, 0) + " do not match its declared types"), None)
    elif (head(m2) is None):
        return xal_t15_wbad(("Type error: result of trait method " + al_at(mrec, 0) + " does not match the expected type"), None)
    elif (not al_truthy(xal_t15_all_bound(tps, tail(m2)))):
        return xal_t15_wbad(("Type error: cannot determine type parameter " + xal_t15_first_unbound(tps, tail(m2)) + " of trait " + al_at(tr, 0) + " at call to " + al_at(mrec, 0) + "; annotate the expected result type"), None)
    else:
        tuple_2 = xal_t15_sol_tuple(tail(m2), tps)
        inst = xal_t15_find_inst(al_at(tr, 0), tuple_2, gt)
        bm = xal_t15_trait_bm(tr, tuple_2)
        if (inst is None):
            return xal_t15_wbad(("Type error: types (" + xal_t15_tuple_text(tuple_2) + ") do not implement trait " + al_at(tr, 0)), cons(al_at(tr, 0), tuple_2))
        elif (not al_truthy(xal_t15_proj_args_ok(ptys, atys, bm, gt))):
            return xal_t15_wbad(("Type error: an argument of trait method " + al_at(mrec, 0) + " does not match its associated type"), None)
        else:
            return xal_t15_wok(xal_t15_impl_name(al_at(tr, 0), tuple_2, al_at(mrec, 0)), xal_t15_norm_or_nil(xal_t15_tsubst(al_at(mrec, 2), bm), gt))

# First unbound variable.
# local
def xal_t15_first_unbound(vars, bm):
    if (vars is None):
        return "?"
    elif (head(vars) in bm):
        return xal_t15_first_unbound(tail(vars), bm)
    else:
        return head(vars)

# Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
# local
def xal_t15_proj_args_ok(ptys, atys, bm, gt) -> bool:
    if (not pairp(ptys)):
        return True
    elif (al_truthy(xal_t15_wild_p(head(atys))) or
        (xal_t15_projs([head(ptys)], al_at(gt, 6), None) is None) or
        (symbolp(head(ptys)) and (not (str(head(ptys)) in al_at(gt, 6))))):
        return xal_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
    else:
        n = xal_t15_norm_or_nil(xal_t15_tsubst(head(ptys), bm), gt)
        return (
            (
                xal_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
                if al_equal(xal_t15_tkey(n), xal_t15_tkey(head(atys)))
                else None
            )
            if (not (n is None))
            else None
        )

# Resolve a call to a constrained generic to one of its instances.
# local
def xal_t15_res_gen(gr, atys, want, gt):
    f = al_at(gr, 4)
    ptys = xal_t15_param_tys(nth(2, f), None)
    sp = xal_t15_split_tail(tail(tail(tail(f))))
    rt = (
        head(tail(head(sp)))
        if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
        else None
    )
    m1 = xal_t15_match_list(ptys, atys, al_at(gr, 1), {}, al_at(gt, 6))
    m2 = (
        xal_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(gt, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (rt is None)))
        else m1
    )
    if (not (al_truthy(head(m1)) and al_truthy(head(m2)))):
        return xal_t15_wbad(("Type error: arguments of " + al_at(gr, 0) + " do not match its declared types"), None)
    elif (not al_truthy(xal_t15_all_bound(al_at(gr, 2), tail(m2)))):
        return xal_t15_wbad(("Type error: cannot determine type parameter " + xal_t15_first_unbound(al_at(gr, 2), tail(m2)) + " of " + al_at(gr, 0) + " at this call; annotate the expected result type"), None)
    else:
        tuple_2 = xal_t15_sol_tuple(tail(m2), al_at(gr, 2))
        sol = xal_t15_find_sol(al_at(gr, 5), xal_t15_tkey(tuple_2), al_at(gr, 2))
        if (sol is None):
            return xal_t15_wbad(xal_t15_gen_miss(gr, tail(m2), gt), None)
        else:
            return xal_t15_wok(xal_t15_gen_inst_name(al_at(gr, 0), tuple_2), xal_t15_norm_or_nil(xal_t15_tsubst(rt, tail(m2)), gt))

# Solution with a given binding key.
# local
def xal_t15_find_sol(sols, k: str, cvars):
    if (sols is None):
        return None
    elif al_equal(xal_t15_sol_key(head(sols), cvars), k):
        return head(sols)
    else:
        return xal_t15_find_sol(tail(sols), k, cvars)

# Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
# local
def xal_t15_gen_miss(gr, bm, gt) -> str:
    eqc = xal_t15_failing_eq(al_at(gr, 3), bm, gt)
    if (eqc is None):
        return ("Type error: types (" + xal_t15_tuple_text(xal_t15_sol_tuple(bm, al_at(gr, 2))) + ") do not satisfy the constraints of " + al_at(gr, 0))
    else:
        return ("Type error: " + format_sexp(xal_t15_tsubst(head(tail(eqc)), bm)) + " is " + (
            lambda n:
                ("unresolved" if (n is None) else xal_t15_tkey(n))
        )(xal_t15_norm_or_nil(xal_t15_tsubst(head(tail(eqc)), bm), gt)) + ", but " + al_at(gr, 0) + " requires " + xal_t15_tkey(nth(2, eqc)))

# First equality constraint that fails under a binding.
# local
def xal_t15_failing_eq(cs, bm, gt):
    if (cs is None):
        return None
    elif (al_eq(head(head(cs)), sym("=")) and
        (not al_truthy(xal_t15_eq_holds(head(tail(head(cs))), nth(2, head(cs)), bm, gt)))):
        return head(cs)
    else:
        return xal_t15_failing_eq(tail(cs), bm, gt)

# Type of a builtin call from the verifier's own operator tables (nil when unknown).
# local
def xal_t15_builtin_ty(hd, atys):
    s = string_downcase(str(hd))
    if al_truthy(xal_t15c_bool_op_p(s)):
        return sym("bool")
    elif al_truthy(xal_t15c_int_op_p(s)):
        return sym("i64")
    elif al_truthy(xal_t15c_str_op_p(s)):
        return sym("str")
    elif (al_truthy(xal_t15c_ring_op_p(s)) and
        pairp(atys) and
        al_truthy(xal_t15_all_ty(atys, sym("i64")))):
        return sym("i64")
    elif (al_equal(s, "car") and pairp(atys)):
        return xal_t15c_car_ty(head(atys))
    elif (al_equal(s, "cdr") and pairp(atys)):
        return xal_t15c_cdr_ty(head(atys))
    elif (al_equal(s, "cons") and
        al_num_eq(xal_proper_list_len(atys), 2) and
        (not (head(atys) is None)) and
        (not (head(tail(atys)) is None))):
        if (pairp(head(tail(atys))) and
            al_eq(head(head(tail(atys))), sym("list")) and
            al_equal(xal_t15_tkey(head(tail(head(tail(atys))))), xal_t15_tkey(head(atys)))):
            return head(tail(atys))
        else:
            return [sym("pair"), head(atys), head(tail(atys))]
    elif (al_equal(s, "list") and
        pairp(atys) and
        (not (head(atys) is None)) and
        al_truthy(xal_t15_all_ty(atys, head(atys)))):
        return [sym("list"), head(atys)]
    else:
        return None

# True when every type of a list has the key of `ty`.
# local
def xal_t15_all_ty(tys, ty) -> bool:
    if (tys is None):
        return True
    elif ((not (head(tys) is None)) and al_equal(xal_t15_tkey(head(tys)), xal_t15_tkey(ty))):
        return xal_t15_all_ty(tail(tys), ty)
    else:
        return None

# Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
# local
def xal_t15_tw_args(xs, wants, env, gt, acc, tacc):
    if (not pairp(xs)):
        return [True, reverse(acc), reverse(tacc), None]
    else:
        r = xal_t15_tw(head(xs), env, (head(wants) if pairp(wants) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_tw_args(tail(xs), (tail(wants) if pairp(wants) else None), env, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))

# Expected types for a call's arguments: the declared parameter types that mention no type variable.
# local
def xal_t15_closed_wants(ptys, vars, assocs):
    if (not pairp(ptys)):
        return None
    elif ((head(ptys) is None) or
        (not (xal_t15_vars_in([head(ptys)], vars, None) is None)) or
        (not (xal_t15_projs([head(ptys)], assocs, None) is None))):
        return cons(None, xal_t15_closed_wants(tail(ptys), vars, assocs))
    else:
        return cons(head(ptys), xal_t15_closed_wants(tail(ptys), vars, assocs))

# Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
# and the expected type `want`) into its monomorphic instance, threading local types through binders.
def xal_t15_tw(e, env, want, gt):
    if numberp(e):
        return xal_t15_wok(e, (sym("int") if al_truthy(xal_t15c_bigint_p(e)) else sym("i64")))
    elif stringp(e):
        return xal_t15_wok(e, sym("str"))
    elif al_eq(e, True):
        return xal_t15_wok(e, sym("bool"))
    elif symbolp(e):
        return xal_t15_wok(e, (
            env.get(e)
            if ((not (e is None)) and (e in env) and (not al_eq(env.get(e), sym("none"))))
            else None
        ))
    elif (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return xal_t15_wok(e, None)
    elif al_eq(head(e), sym("quote")):
        return xal_t15_wok(e, (sym("sym") if (pairp(tail(e)) and symbolp(head(tail(e)))) else None))
    elif (not symbolp(head(e))):
        r = xal_t15_tw_args(e, None, env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok(al_at(r, 1), None)
    elif (head(e) in env):
        return xal_t15_tw_plain(e, env, gt)
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        return xal_t15_tw_let(e, env, want, gt)
    elif al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")])):
        return xal_t15_tw_scoped(e, env, gt)
    elif al_eq(head(e), sym("lambda")):
        return xal_t15_tw_lambda(e, env, gt)
    elif al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")])):
        return xal_t15_tw_ctl(e, env, want, gt)
    elif al_eq(head(e), sym("cond")):
        return xal_t15_tw_cond(e, env, want, gt)
    else:
        return xal_t15_tw_call(e, env, want, gt)

# `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
# binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
# local
def xal_t15_tw_scoped(e, env, gt):
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xal_t15_tw_plain(e, env, gt)
    else:
        bind_p = member(head(e), [sym("bind"), sym("mv-let")])
        pr = xal_t15_tw((nth(2, e) if al_truthy(bind_p) else head(tail(e))), env, None, gt)
        if (al_at(pr, 0) is None):
            return pr
        elif al_truthy(bind_p):
            r = xal_t15_tw_tails(tail(tail(tail(e))), xal_t15_env_none(xal_t15_pat_syms(head(tail(e)), None), env), None, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
        else:
            r = xal_t15_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)

# Clauses of `match` / `case` for the trait walker.
# local
def xal_t15_tw_arms(cls, env, pat: bool, gt, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return [None, "Trait error: malformed match or case clause"]
        else:
            r = xal_t15_tw_tails(tail(cl), (xal_t15_env_none(xal_t15_pat_syms(head(cl), None), env) if al_truthy(pat) else env), None, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_tw_arms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1)), acc))

# A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
# local
def xal_t15_tw_plain(e, env, gt):
    r = xal_t15_tw_args(tail(e), None, env, gt, None, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xal_t15_wok(cons(head(e), al_at(r, 1)), (None if (head(e) in env) else xal_t15_builtin_ty(head(e), al_at(r, 2))))

# Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
# local
def xal_t15_tw_call(e, env, want, gt):
    h = string_downcase(str(head(e)))
    if (h in al_at(gt, 1)):
        tr = (al_at(gt, 0)).get((al_at(gt, 1)).get(h))
        mrec = xal_t15_find_mrec(al_at(tr, 3), h)
        r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(xal_t15_param_tys(al_at(mrec, 1), None), al_at(tr, 1), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xal_t15_res_method(tr, mrec, al_at(r, 2), want, gt)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xal_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    elif (h in al_at(gt, 4)):
        gr = (al_at(gt, 4)).get(h)
        r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(xal_t15_param_tys(nth(2, al_at(gr, 4)), None), al_at(gr, 1), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xal_t15_res_gen(gr, al_at(r, 2), want, gt)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xal_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    elif (h in al_at(gt, 7)):
        sig = (al_at(gt, 7)).get(h)
        r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(head(tail(sig)), head(sig), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok(cons(head(e), al_at(r, 1)), (
                nth(2, sig)
                if ((not (nth(2, sig) is None)) and (xal_t15_vars_in([nth(2, sig)], head(sig), None) is None))
                else None
            ))
    else:
        return xal_t15_tw_plain(e, env, gt)

# Method record by name.
# local
def xal_t15_find_mrec(ms, h: str):
    if (ms is None):
        return None
    elif al_equal(al_at(head(ms), 0), h):
        return head(ms)
    else:
        return xal_t15_find_mrec(tail(ms), h)

# let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
# local
def xal_t15_tw_let(e, env, want, gt):
    if (not (pairp(tail(e)) and al_truthy(xal_proper_list_p(head(tail(e)))))):
        return xal_t15_tw_plain(e, env, gt)
    else:
        br = xal_t15_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, None)
        if (al_at(br, 0) is None):
            return br
        else:
            r = xal_t15_tw_tails(tail(tail(e)), al_at(br, 2), want, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))

# Rewrite bindings; returns `(vec ok binds env need)`.
# local
def xal_t15_tw_binds(bs, env, seq: bool, outer, gt, acc):
    if (not pairp(bs)):
        return [True, reverse(acc), env, None]
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))):
            return xal_t15_tw_binds(tail(bs), env, seq, outer, gt, cons(b, acc))
        else:
            typed = pairp(head(b))
            nm = (head(head(b)) if al_truthy(typed) else head(b))
            ty = (head(tail(head(b))) if al_truthy(typed) else None)
            r = xal_t15_tw(head(tail(b)), (env if al_truthy(seq) else outer), ty, gt)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_tw_binds(tail(bs), (
                    map_put(env, nm, (ty if al_truthy(typed) else (sym("none") if (al_at(r, 2) is None) else al_at(r, 2))))
                    if symbolp(nm)
                    else env
                ), seq, outer, gt, cons([head(b), al_at(r, 1)], acc))

# Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
# local
def xal_t15_tw_tails(xs, env, want, gt, acc, ty):
    if (not pairp(xs)):
        return [True, reverse(acc), ty, None]
    else:
        r = xal_t15_tw(head(xs), env, (want if (tail(xs) is None) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_tw_tails(tail(xs), env, want, gt, cons(al_at(r, 1), acc), al_at(r, 2))

# if / progn / when / unless.
# local
def xal_t15_tw_ctl(e, env, want, gt):
    if al_eq(head(e), sym("progn")):
        r = xal_t15_tw_tails(tail(e), env, want, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
    elif (not pairp(tail(e))):
        return xal_t15_wok(e, None)
    else:
        c = xal_t15_tw(head(tail(e)), env, None, gt)
        if (al_at(c, 0) is None):
            return c
        else:
            r = xal_t15_tw_branches(tail(tail(e)), env, want, gt, None, None, al_eq(head(e), sym("if")))
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))

# Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
# local
def xal_t15_tw_branches(xs, env, want, gt, acc, tys, all: bool):
    if (not pairp(xs)):
        return [
            True,
            reverse(acc),
            (head(tys) if (al_truthy(all) and pairp(tys) and al_truthy(xal_t15_all_ty(tys, head(tys)))) else (None if al_truthy(all) else (head(tys) if pairp(tys) else None))),
            None
        ]
    else:
        r = xal_t15_tw(head(xs), env, (want if (al_truthy(all) or (tail(xs) is None)) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_tw_branches(tail(xs), env, want, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)

# cond.
# local
def xal_t15_tw_cond(e, env, want, gt):
    r = xal_t15_tw_cls(tail(e), env, want, gt, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xal_t15_wok(cons(sym("cond"), al_at(r, 1)), None)

# Loop of xal-t15-tw-cond.
# local
def xal_t15_tw_cls(cls, env, want, gt, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_t15_tw_cls(tail(cls), env, want, gt, cons(cl, acc))
        else:
            r = xal_t15_tw_args(cl, cons(None, xal_t15_last_want(tail(cl), want)), env, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xal_t15_tw_cls(tail(cls), env, want, gt, cons(al_at(r, 1), acc))

# Expected types for a clause body: only its last form inherits.
# local
def xal_t15_last_want(xs, want):
    if (not pairp(xs)):
        return None
    elif (tail(xs) is None):
        return [want]
    else:
        return cons(None, xal_t15_last_want(tail(xs), want))

# Bind typed parameters to their types and shadow untyped ones.
# local
def xal_t15_param_env(ps, env):
    if (not pairp(ps)):
        return env
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xal_t15_param_env(tail(ps), map_put(env, head(ps), sym("none")))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        return xal_t15_param_env(tail(ps), map_put(env, head(head(ps)), head(tail(head(ps)))))
    else:
        return xal_t15_param_env(tail(ps), env)

# lambda.
# local
def xal_t15_tw_lambda(e, env, gt):
    if (not (pairp(tail(e)) and al_truthy(xal_proper_list_p(head(tail(e)))))):
        return xal_t15_tw_plain(e, env, gt)
    else:
        has_ret = (
            (pairp(tail(tail(tail(e)))) if al_truthy(xal_arrow_sym_p(nth(2, e))) else None)
            if pairp(tail(tail(e)))
            else None
        )
        head_2 = (
            [sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
            if al_truthy(has_ret)
            else [sym("lambda"), head(tail(e))]
        )
        body = (tail(tail(tail(tail(e)))) if al_truthy(has_ret) else tail(tail(e)))
        r = xal_t15_tw_tails(body, xal_t15_param_env(head(tail(e)), env), (nth(3, e) if al_truthy(has_ret) else None), gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok(xal_append_fast(head_2, al_at(r, 1)), None)

# Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
def xal_t15_tw_def(d, gt):
    if (not (al_truthy(xal_proper_list_p(d)) and
        (xal_proper_list_len(d) >= 4) and
        al_truthy(xal_proper_list_p(nth(2, d))))):
        return xal_t15_wok(d, None)
    else:
        sp = xal_t15_split_tail(tail(tail(tail(d))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
            else None
        )
        env = xal_t15_param_env(nth(2, d), {})
        r = xal_t15_tw_tails(tail(sp), env, rt, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok(xal_append_fast([head(d), head(tail(d)), nth(2, d)], xal_append_fast(head(sp), al_at(r, 1))), None)

# Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
# local
def xal_t15_norm_def(d, gt):
    return xal_t15_map_annots(d, (lambda ty: (
        lambda r:
            (tail(r) if al_truthy(head(r)) else sym("__xal_unresolved"))
    )(xal_t15_norm(ty, gt, xal_t15_budget()))))

# Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
# local
def xal_t15_finish_def(d, gt):
    nd = xal_t15_norm_def(d, gt)
    if (not (xal_t15_find_sym([nd], "__xal_unresolved") is None)):
        return xal_t15_wbad(("Unmodelled associated type binding: unresolved projection in " + format_sexp(head(tail(d)))), None)
    else:
        return xal_t15_tw_def(nd, gt)

# Emit every method of one instance as a monomorphic def.
# local
def xal_t15_emit_inst(inst, gt, acc):
    tr = (al_at(gt, 0)).get(al_at(inst, 0))
    return xal_t15_emit_methods(al_at(tr, 3), tr, inst, gt, acc)

# Loop of xal-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
# local
def xal_t15_emit_methods(ms, tr, inst, gt, acc):
    if (ms is None):
        return [True, acc, None, None]
    else:
        m = head(ms)
        own = al_map_get_or(al_at(inst, 2), al_at(m, 0), None)
        bm = xal_t15_bind_assocs(map_keys(al_at(tr, 2)), inst, (xal_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {}) if (own is None) else {}))
        d = xal_t15_subst_def((al_at(m, 4) if (own is None) else own), bm)
        r = xal_t15_finish_def(cons(head(d), cons(xal_t15_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_methods(tail(ms), tr, inst, gt, cons(al_at(r, 1), acc))

# Map each bare associated type name to the instance's binding.
# local
def xal_t15_bind_assocs(as_, inst, bm):
    if (as_ is None):
        return bm
    else:
        return xal_t15_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 3), head(as_), None)))

# Emit every instance of one constrained generic.
# local
def xal_t15_emit_gen(gr, sols, gt, acc):
    if (sols is None):
        return [True, acc, None, None]
    else:
        f = al_at(gr, 4)
        tuple_2 = xal_t15_sol_tuple(head(sols), al_at(gr, 2))
        free = xal_t15_free_vars(al_at(gr, 1), al_at(gr, 2))
        nm = xal_t15_gen_inst_name(al_at(gr, 0), tuple_2)
        d = xal_t15_subst_def(f, head(sols))
        r = xal_t15_finish_def(cons(head(d), cons((nm if (free is None) else cons(nm, xal_t15_syms(free))), tail(tail(d)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_gen(gr, tail(sols), gt, cons(al_at(r, 1), acc))

# Header variables no constraint binds (they stay ordinary type parameters of every instance).
# local
def xal_t15_free_vars(vars, cvars):
    if (vars is None):
        return None
    elif al_truthy(member(head(vars), cvars)):
        return xal_t15_free_vars(tail(vars), cvars)
    else:
        return cons(head(vars), xal_t15_free_vars(tail(vars), cvars))

# True for an impl form of a Wave-T15 trait (either shape).
# local
def xal_t15_t15_impl_p(f, gt) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h:
                            (pairp(h) and (symbolp(head(h)) and al_bool((string_downcase(str(head(h))) in al_at(gt, 0)))))
                    )((nth(2, f) if al_truthy(xal_t15_pimpl_p(f)) else head(tail(f))))
                    if (xal_proper_list_len(f) >= 2)
                    else None
                )
                if al_truthy(xal_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
# legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
# local
def xal_t15_emit_form(f, gt):
    if (not pairp(f)):
        return xal_t15_wok([f], None)
    elif al_truthy(xal_t15_trait_p(f)):
        return xal_t15_wok(None, None)
    elif al_truthy(xal_t15_t15_impl_p(f, gt)):
        return xal_t15_wok(None, None)
    elif (al_truthy(xal_t15c_def_head_p(head(f))) and
        pairp(tail(f)) and
        pairp(head(tail(f))) and
        (string_downcase(str(head(head(tail(f))))) in al_at(gt, 4))):
        return xal_t15_wok(None, None)
    elif (al_truthy(xal_t15c_def_head_p(head(f))) and
        pairp(tail(f)) and
        al_truthy(xal_t15_where_hdr_p(head(tail(f))))):
        sw = xal_t15_split_where(tail(head(tail(f))), None)
        r = xal_t15_tw_def(cons(head(f), cons(xal_t15_to_shorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok([al_at(r, 1)], None)
    elif al_truthy(xal_t15c_def_head_p(head(f))):
        r = xal_t15_tw_def(f, gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok([al_at(r, 1)], None)
    elif (al_truthy(member(head(f), [sym("impl"), sym("trait")])) and al_truthy(xal_proper_list_p(f))):
        r = xal_t15_tw_members(tail(f), gt, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_wok([cons(head(f), al_at(r, 1))], None)
    else:
        return xal_t15_wok([f], None)

# Rewrite the defs among legacy impl and trait members.
# local
def xal_t15_tw_members(ms, gt, acc):
    if (not pairp(ms)):
        return [True, reverse(acc), None, None]
    elif (pairp(head(ms)) and al_truthy(xal_t15c_def_head_p(head(head(ms))))):
        r = xal_t15_tw_def(head(ms), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_tw_members(tail(ms), gt, cons(al_at(r, 1), acc))
    else:
        return xal_t15_tw_members(tail(ms), gt, cons(head(ms), acc))

# Emit a whole program for one instance universe.
# local
def xal_t15_emit_all(forms, gt, acc):
    if (forms is None):
        return [True, reverse(acc), None, None]
    else:
        r = xal_t15_emit_form(head(forms), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_all(tail(forms), gt, xal_rev_append(al_at(r, 1), acc))

# Emit every Wave-T15 instance method and generic instance.
# local
def xal_t15_emit_generated(gt):
    r = xal_t15_emit_insts_of(map_keys(al_at(gt, 2)), gt, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xal_t15_emit_gens_of(map_keys(al_at(gt, 4)), gt, al_at(r, 1))

# Instances of every trait.
# local
def xal_t15_emit_insts_of(tns, gt, acc):
    if (tns is None):
        return [True, acc, None, None]
    else:
        r = xal_t15_emit_inst_list((al_at(gt, 2)).get(head(tns)), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_insts_of(tail(tns), gt, al_at(r, 1))

# Instances of one trait.
# local
def xal_t15_emit_inst_list(is_, gt, acc):
    if (is_ is None):
        return [True, acc, None, None]
    else:
        r = xal_t15_emit_inst(head(is_), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_inst_list(tail(is_), gt, al_at(r, 1))

# Instances of every generic.
# local
def xal_t15_emit_gens_of(gns, gt, acc):
    if (gns is None):
        return [True, acc, None, None]
    else:
        gr = (al_at(gt, 4)).get(head(gns))
        r = xal_t15_emit_gen(gr, al_at(gr, 5), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t15_emit_gens_of(tail(gns), gt, al_at(r, 1))

# Collect every Wave-T15 trait.
# local
def xal_t15_collect_traits(forms, gt):
    if (forms is None):
        return cons(True, gt)
    elif al_truthy(xal_t15_trait_p(head(forms))):
        return xal_let_ok((g2(xal_t15_add_trait(head(forms), gt)))(), xal_t15_collect_traits(tail(forms), g2))
    else:
        return xal_t15_collect_traits(tail(forms), gt)

# Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
# local
def xal_t15_collect_legacy(forms, gt):
    if (forms is None):
        return gt
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("impl")) and
        al_truthy(xal_proper_list_p(head(forms))) and
        (xal_proper_list_len(head(forms)) >= 2) and
        (not al_truthy(xal_t15_t15_impl_p(head(forms), gt)))):
        f = head(forms)
        pi = xal_t15_pimpl_p(f)
        h = (nth(2, f) if al_truthy(pi) else head(tail(f)))
        if (pairp(h) and symbolp(head(h)) and pairp(tail(h))):
            tn = string_downcase(str(head(h)))
            k = (
                ("ctor:" + string_downcase(str(head(head(tail(h))))))
                if (al_truthy(pi) and pairp(head(tail(h))))
                else xal_t15_tkey(head(tail(h)))
            )
            return xal_t15_collect_legacy(tail(forms), xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), map_put(al_at(gt, 5), tn, cons(k, al_map_get_or(al_at(gt, 5), tn, None))), al_at(gt, 6), al_at(gt, 7)))
        else:
            return xal_t15_collect_legacy(tail(forms), gt)
    else:
        return xal_t15_collect_legacy(tail(forms), gt)

# Collect every impl of a Wave-T15 trait.
# local
def xal_t15_collect_impls(forms, gt):
    if (forms is None):
        return cons(True, gt)
    elif al_truthy(xal_t15_t15_impl_p(head(forms), gt)):
        return xal_let_ok(
            (g2(
                (
                    xal_t15_add_pimpl(head(forms), gt)
                    if al_truthy(xal_t15_pimpl_p(head(forms)))
                    else xal_t15_add_cimpl(head(forms), gt)
                )
            ))(),
            xal_t15_collect_impls(tail(forms), g2)
        )
    else:
        return xal_t15_collect_impls(tail(forms), gt)

# Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
# local
def xal_t15_collect_psigs(forms, gt, sigs):
    if (forms is None):
        return sigs
    elif (pairp(head(forms)) and
        al_truthy(xal_t15c_def_head_p(head(head(forms)))) and
        (xal_proper_list_len(head(forms)) >= 4) and
        al_truthy(xal_proper_list_p(nth(2, head(forms)))) and
        (not al_truthy(xal_t15_gen_p(head(tail(head(forms))), gt)))):
        f = head(forms)
        hdr = head(tail(f))
        nm = (head(hdr) if pairp(hdr) else hdr)
        sp = xal_t15_split_tail(tail(tail(tail(f))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
            else None
        )
        return xal_t15_collect_psigs(tail(forms), gt, (
            map_put(sigs, string_downcase(str(nm)), [
                (head(xal_t15_pre_vars(tail(hdr), None, None)) if pairp(hdr) else None),
                xal_t15_param_tys(nth(2, f), None),
                rt
            ])
            if symbolp(nm)
            else sigs
        ))
    else:
        return xal_t15_collect_psigs(tail(forms), gt, sigs)

# Parse every Wave-T15 constrained generic (solutions over the current instance universe).
# local
def xal_t15_collect_gens(forms, gt, gens):
    if (forms is None):
        return cons(True, gens)
    elif (pairp(head(forms)) and
        al_truthy(xal_t15c_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        al_truthy(xal_t15_gen_p(head(tail(head(forms))), gt)) and
        al_truthy((
            lambda sw:
                al_bool((not (pairp(tail(sw)) and
                    al_truthy(xal_t15_legacy_only_p(tail(sw), head(xal_t15_pre_vars(head(sw), None, None)), gt)) and
                    al_truthy(xal_t15_legacy_only_p(tail(xal_t15_pre_vars(head(sw), None, None)), head(xal_t15_pre_vars(head(sw), None, None)), gt)) and
                    (xal_t15_projs(tail(head(forms)), al_at(gt, 6), None) is None))))
        )(xal_t15_split_where(tail(head(tail(head(forms)))), None)))):
        return xal_let_ok(
            (gr(xal_t15_parse_gen(head(forms), gt)))(),
            xal_t15_collect_gens(tail(forms), gt, map_put(gens, al_at(gr, 0), gr))
        )
    else:
        return xal_t15_collect_gens(tail(forms), gt, gens)

# Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
# local
def xal_t15_demand(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and
        al_truthy(xal_t15c_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        symbolp(head(tail(head(forms)))) and
        (xal_proper_list_len(head(forms)) >= 4)):
        d = head(forms)
        sp = xal_t15_split_tail(tail(tail(tail(d))))
        rt = (
            [head(tail(head(sp)))]
            if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
            else None
        )
        return xal_t15_demand(tail(forms), xal_t15_subterms(xal_append_fast(
            xal_t15_param_tys(nth(2, d), None),
            xal_append_fast(rt, xal_t15_body_annots(tail(sp), None))
        ), acc))
    else:
        return xal_t15_demand(tail(forms), acc)

# Types annotated on let binders and lambda parameters inside body forms.
# local
def xal_t15_body_annots(stk, acc):
    if (stk is None):
        return acc
    elif (not (pairp(head(stk)) and al_truthy(xal_proper_list_p(head(stk))))):
        return xal_t15_body_annots(tail(stk), acc)
    elif al_eq(head(head(stk)), sym("quote")):
        return xal_t15_body_annots(tail(stk), acc)
    elif (al_truthy(member(head(head(stk)), [sym("let"), sym("let*")])) and pairp(tail(head(stk)))):
        return xal_t15_body_annots(xal_append_fast(tail(tail(head(stk))), tail(stk)), xal_t15_binder_tys(head(tail(head(stk))), acc))
    elif (al_eq(head(head(stk)), sym("lambda")) and pairp(tail(head(stk)))):
        return xal_t15_body_annots(xal_append_fast(tail(tail(head(stk))), tail(stk)), xal_append_fast(xal_t15_param_tys(head(tail(head(stk))), None), acc))
    else:
        return xal_t15_body_annots(xal_append_fast(tail(head(stk)), tail(stk)), acc)

# Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
# local
def xal_t15_binder_tys(bs, acc):
    if (not pairp(bs)):
        return acc
    elif (pairp(head(bs)) and pairp(head(head(bs))) and pairp(tail(head(head(bs))))):
        return xal_t15_binder_tys(tail(bs), cons(head(tail(head(head(bs)))), acc))
    else:
        return xal_t15_binder_tys(tail(bs), acc)

# Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
# local
def xal_t15_subterms(stk, acc):
    if (stk is None):
        return acc
    elif (pairp(head(stk)) and al_truthy(xal_proper_list_p(head(stk))) and symbolp(head(head(stk)))):
        return xal_t15_subterms(xal_append_fast(tail(head(stk)), tail(stk)), xal_t15_add_ty(head(stk), acc))
    elif (symbolp(head(stk)) and (not (head(stk) is None)) and (not al_truthy(xal_t15_kw_p(head(stk))))):
        return xal_t15_subterms(tail(stk), xal_t15_add_ty(head(stk), acc))
    else:
        return xal_t15_subterms(tail(stk), acc)

# Add a type to a key-deduplicated list.
# local
def xal_t15_add_ty(ty, acc):
    if al_truthy(xal_t15_ty_member(xal_t15_tkey(ty), acc)):
        return acc
    else:
        return cons(ty, acc)

# True when a type with this key is present.
# local
def xal_t15_ty_member(k: str, tys) -> bool:
    if (tys is None):
        return None
    elif al_equal(xal_t15_tkey(head(tys)), k):
        return True
    else:
        return xal_t15_ty_member(k, tail(tys))

# Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
# local
def xal_t15_pimpl_cands(pats, vars, dem):
    if (pats is None):
        return [None]
    else:
        rest = xal_t15_pimpl_cands(tail(pats), vars, dem)
        here = xal_t15_pos_cands(head(pats), vars, dem, None)
        return xal_t15_cross(here, rest, None)

# Demanded types matching one pattern position.
# local
def xal_t15_pos_cands(p, vars, dem, acc):
    if (dem is None):
        return acc
    elif al_truthy(head(xal_t15_match(p, head(dem), vars, {}, {}))):
        return xal_t15_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    else:
        return xal_t15_pos_cands(p, vars, tail(dem), acc)

# Cartesian product step, capped.
# local
def xal_t15_cross(xs, rest, acc):
    if ((xs is None) or (xal_proper_list_len(acc) > 256)):
        return acc
    else:
        return xal_t15_cross(tail(xs), rest, xal_append_fast(xal_t15_cons_each(head(xs), rest, None), acc))

# Prefix one element onto each tuple.
# local
def xal_t15_cons_each(x, ts, acc):
    if (ts is None):
        return acc
    else:
        return xal_t15_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))

# Add an instance unless its tuple is already present.
# local
def xal_t15_add_inst(inst, gt):
    if ((inst is None) or (not (xal_t15_find_inst(al_at(inst, 0), al_at(inst, 1), gt) is None))):
        return gt
    else:
        return xal_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), al_at(inst, 0), xal_append_fast(al_map_get_or(al_at(gt, 2), al_at(inst, 0), None), [inst])), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))

# Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
# local
def xal_t15_instantiate(tns, dem, gt):
    if (tns is None):
        return gt
    else:
        return xal_t15_instantiate(tail(tns), dem, xal_t15_inst_pimpls((al_at(gt, 3)).get(head(tns)), dem, gt))

# Loop of xal-t15-instantiate over one trait's parameterized impls.
# local
def xal_t15_inst_pimpls(pis, dem, gt):
    if (pis is None):
        return gt
    else:
        return xal_t15_inst_pimpls(tail(pis), dem, xal_t15_inst_tuples(al_at(head(pis), 0), head(pis), xal_t15_pimpl_cands(al_at(head(pis), 2), xal_t15_map_car(al_at(head(pis), 1)), dem), gt))

# Add the instances of one parameterized impl at candidate tuples.
# local
def xal_t15_inst_tuples(tn: str, pi, tuples, gt):
    if (tuples is None):
        return gt
    else:
        return xal_t15_inst_tuples(tn, pi, tail(tuples), xal_t15_add_inst(xal_t15_pimpl_try(pi, head(tuples), gt), gt))

# A missing instance request served by a parameterized impl, or nil.
# local
def xal_t15_serve_need(need, gt):
    return xal_t15_serve_loop(al_map_get_or(al_at(gt, 3), head(need), None), tail(need), gt)

# Loop of xal-t15-serve-need.
# local
def xal_t15_serve_loop(pis, tuple_2, gt):
    if (pis is None):
        return None
    else:
        i = xal_t15_pimpl_try(head(pis), tuple_2, gt)
        if (i is None):
            return xal_t15_serve_loop(tail(pis), tuple_2, gt)
        else:
            return i

# Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
# local
def xal_t15_chk_pimpl_used(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        bad = xal_t15_unused_pimpl((al_at(gt, 3)).get(head(tns)), al_map_get_or(al_at(gt, 2), head(tns), None))
        if (bad is None):
            return xal_t15_chk_pimpl_used(tail(tns), gt)
        else:
            return cons(
                None,
                ("Verification target impl of " + head(tns) + " for (" + xal_t15_tuple_text(al_at(bad, 2)) + ") has zero checked instances")
            )

# A trait whose default methods no instance ever instantiates is a target with zero checked instances.
# local
def xal_t15_chk_default_used(tns, gt):
    if (tns is None):
        return cons(True, None)
    elif (not (xal_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)) is None)):
        return cons(
            None,
            ("Verification target default method " + xal_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)) + " of trait " + head(tns) + " has zero checked instances (every instance overrides it)")
        )
    else:
        return xal_t15_chk_default_used(tail(tns), gt)

# True when some method carries a default body.
# local
def xal_t15_has_default(ms) -> bool:
    if (ms is None):
        return None
    elif (not (al_at(head(ms), 4) is None)):
        return True
    else:
        return xal_t15_has_default(tail(ms))

# First default method that no instance inherits (each instance overrides it, or there is none), or nil.
# local
def xal_t15_unused_default(ms, is_):
    if (ms is None):
        return None
    elif ((not (al_at(head(ms), 4) is None)) and
        (not al_truthy(xal_t15_inherits_p(al_at(head(ms), 0), is_)))):
        return al_at(head(ms), 0)
    else:
        return xal_t15_unused_default(tail(ms), is_)

# True when some instance does not override method `m`.
# local
def xal_t15_inherits_p(m: str, is_) -> bool:
    if (is_ is None):
        return None
    elif (not (m in al_at(head(is_), 2))):
        return True
    else:
        return xal_t15_inherits_p(m, tail(is_))

# First parameterized impl no instance came from.
# local
def xal_t15_unused_pimpl(pis, is_):
    if (pis is None):
        return None
    elif al_truthy(xal_t15_some_inst_of(head(pis), is_)):
        return xal_t15_unused_pimpl(tail(pis), is_)
    else:
        return head(pis)

# True when some parameterized-impl instance matches this impl's patterns.
# local
def xal_t15_some_inst_of(pi, is_) -> bool:
    if (is_ is None):
        return None
    elif (al_eq(al_at(head(is_), 4), sym("param")) and
        al_truthy(head(xal_t15_match_list(al_at(pi, 2), al_at(head(is_), 1), xal_t15_map_car(al_at(pi, 1)), {}, {})))):
        return True
    else:
        return xal_t15_some_inst_of(pi, tail(is_))

# One emission round over the current universe; a missing instance a parameterized impl can supply triggers
# another round (bounded).
# local
def xal_t15_rounds(forms, gt, n: int):
    return xal_let_ok(
        (_o(xal_t15_chk_overlap(map_keys(al_at(gt, 0)), gt)))(
            _i(xal_t15_chk_all_insts(map_keys(al_at(gt, 2)), gt)),
            gens(xal_t15_collect_gens(forms, gt, {})),
            _a((xat9_audit_t15_gens(forms, gens) if al_num_eq(n, 0) else cons(True, None)))
        ),
        (
            lambda gt2:
                (
                    lambda r:
                        (
                            lambda g:
                                (xal_let_ok(
                                    (_u(xal_t15_chk_pimpl_used(map_keys(al_at(gt, 3)), gt2)))(_d(xal_t15_chk_default_used(map_keys(al_at(gt, 0)), gt2))),
                                    cons(True, xal_append_fast(al_at(r, 1), reverse(al_at(g, 1))))
                                ) if (al_truthy(al_at(r, 0)) and al_truthy(al_at(g, 0))) else (xal_t15_rounds(forms, xal_t15_add_inst(xal_t15_serve_need(al_at(g, 3), gt), gt), al_wrap((n + 1))) if ((not (al_at(g, 3) is None)) and
                                    (n < 8) and
                                    (not (xal_t15_serve_need(al_at(g, 3), gt) is None))) else cons(None, al_at(g, 1))))
                        )((xal_t15_emit_generated(gt2) if al_truthy(al_at(r, 0)) else r))
                )(xal_t15_emit_all(forms, gt2, None))
        )(xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), gens, al_at(gt, 5), al_at(gt, 6), al_at(gt, 7)))
    )

# Per-instance checks over every trait.
# local
def xal_t15_chk_all_insts(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        return xal_let_ok(
            (_c(xal_t15_chk_insts((al_at(gt, 2)).get(head(tns)), gt)))(),
            xal_t15_chk_all_insts(tail(tns), gt)
        )

# Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
def xal_t15_alias_names(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("type")) and pairp(tail(head(forms)))):
        h = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xal_t15_alias_names(tail(forms), (map_put(acc, string_downcase(str(h)), True) if (symbolp(h) and (not (h is None))) else acc))
    else:
        return xal_t15_alias_names(tail(forms), acc)

# Lowercased names of every declared trait (Wave-T15 and legacy).
def xal_t15_trait_names(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("trait")) and pairp(tail(head(forms)))):
        h = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xal_t15_trait_names(tail(forms), (map_put(acc, string_downcase(str(h)), True) if (symbolp(h) and (not (h is None))) else acc))
    else:
        return xal_t15_trait_names(tail(forms), acc)

# True when a type expression mentions a type alias name.
def xal_t15_mentions_alias_p(ty, aliases) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_bool((string_downcase(str(ty)) in aliases))
    elif pairp(ty):
        return al_or(
            xal_t15_mentions_alias_p(head(ty), aliases),
            lambda: xal_t15_mentions_alias_p(tail(ty), aliases)
        )
    else:
        return None

# Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
# alias could hide an overlap.
def xal_t15_alias_targets(forms, aliases, tnames):
    if (forms is None):
        return cons(True, None)
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("impl")) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms))))):
        f = head(forms)
        concrete = (
            symbolp(head(head(tail(f)))) and
            al_bool((string_downcase(str(head(head(tail(f))))) in tnames))
        )
        app = (head(tail(f)) if al_truthy(concrete) else (nth(2, f) if pairp(tail(tail(f))) else None))
        if (pairp(app) and al_truthy(xal_t15_mentions_alias_p(tail(app), aliases))):
            return cons(
                None,
                ("Unmodelled trait: impl target " + format_sexp(app) + " names a type alias; write the aliased type (coherence is checked on spelled types)")
            )
        else:
            return xal_t15_alias_targets(tail(forms), aliases, tnames)
    else:
        return xal_t15_alias_targets(tail(forms), aliases, tnames)

# Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
# constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
def xal_t15_traits(forms):
    if (not al_truthy(xal_t15_traits_present_p(forms))):
        return cons(True, forms)
    else:
        return xal_let_ok(
            (_a(xal_t15_alias_targets(forms, xal_t15_alias_names(forms, {}), xal_t15_trait_names(forms, {}))))(g1(xal_t15_collect_traits(forms, xal_t15_gt({}, {}, {}, {}, {}, {}, {}, {})))),
            (
                lambda g2:
                    xal_let_ok(
                        (g3(xal_t15_collect_impls(forms, g2)))(),
                        (
                            lambda g4:
                                (
                                    lambda g5:
                                        xal_t15_rounds(forms, g5, 0)
                                )(xal_t15_instantiate(map_keys(al_at(g4, 3)), xal_t15_demand(forms, None), g4))
                        )(xal_t15_gt(al_at(g3, 0), al_at(g3, 1), al_at(g3, 2), al_at(g3, 3), al_at(g3, 4), al_at(g3, 5), al_at(g3, 6), xal_t15_collect_psigs(forms, g3, {})))
                    )
            )(xal_t15_collect_legacy(forms, g1))
        )

# True for a generated record shape type name: `__xal_rec_` followed only by lowercase hex digits and `_`, so the
# Lean predicate name spliced from it can never carry other Lean text.
def xal_t15_rec_sym_ok_p(s: str) -> bool:
    return (
        (xal_t15_hexish_p(s, 10) if al_truthy(string_eq_at(s, 0, "__xal_rec_")) else None)
        if (al_len(s) > 10)
        else None
    )

# Loop of xal-t15-rec-sym-ok-p over the suffix bytes.
# local
def xal_t15_hexish_p(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    elif al_truthy((
        lambda c:
            (
                (al_bool((c >= 48)) and al_bool((c <= 57))) or
                ((al_bool((c >= 97)) and al_bool((c <= 102))) or al_bool(al_num_eq(c, 95)))
            )
    )(al_at(s, i))):
        return xal_t15_hexish_p(s, al_wrap((i + 1)))
    else:
        return None

# Definition heads.
def xal_t15c_def_head_p(hd) -> bool:
    return (
        al_eq(hd, sym("def")) or
        (al_eq(hd, sym("defun")) or (al_eq(hd, sym("def-")) or al_eq(hd, sym("defun-local"))))
    )

# A name symbol (non-nil, non-t).
# local
def xal_t15c_name_sym_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# A capability annotation in a def header (`!cap` or `(!cap ...)`).
# local
def xal_t15c_cap_form_p(c0) -> bool:
    return al_or(xal_sym_bang_p(c0), lambda: (xal_sym_bang_p(head(c0)) if pairp(c0) else None))

# An integer literal outside the signed 64-bit range (an exact BigInt).
# local
def xal_t15c_bigint_p(v) -> bool:
    return (
        numberp(v) and
        (al_bool((v > 9223372036854775807)) or al_bool((v < (0 - 9223372036854775808))))
    )

# Hex digit of a nibble.
# local
def xal_t15c_hex(v):
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# Z-encode a lowercased name component exactly as the compiler's `xa-tr-zenc` (injective, never contains `_`).
def xal_t15c_zenc(s):
    return xal_t15c_zenc_loop(s, 0, al_len(s), 0, None)

# Loop of xal-t15c-zenc using O(N) chunk accumulation and `bytes-concat`.
# local
def xal_t15c_zenc_loop(s, i, n, seg, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse((cons(al_sub(s, seg, n), acc) if (seg < n) else acc)))
    else:
        c = al_at(s, i)
        if ((not al_num_eq(c, 122)) and (((c >= 97) and (c <= 122)) or ((c >= 48) and (c <= 57)))):
            return xal_t15c_zenc_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            acc1 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            esc = ("zz" if al_num_eq(c, 122) else ("z" + xal_t15c_hex((c >> 4)) + xal_t15c_hex((c & 15))))
            return xal_t15c_zenc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))

# Head name of a type application, or "".
# local
def xal_t15c_ty_head(ty):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        return string_downcase(str(head(ty)))
    else:
        return ""

# Element type `car` reads from a list, pvec or pair type.
# local
def xal_t15c_car_ty(ty):
    h = xal_t15c_ty_head(ty)
    n = xal_proper_list_len(ty)
    if (al_num_eq(n, 2) and (al_equal(h, "list") or al_equal(h, "pvec"))):
        return nth(1, ty)
    elif (al_num_eq(n, 3) and al_equal(h, "pair")):
        return nth(1, ty)
    else:
        return None

# Type `cdr` returns from a list or pair type.
# local
def xal_t15c_cdr_ty(ty):
    h = xal_t15c_ty_head(ty)
    n = xal_proper_list_len(ty)
    if (al_num_eq(n, 2) and al_equal(h, "list")):
        return ty
    elif (al_num_eq(n, 3) and al_equal(h, "pair")):
        return nth(2, ty)
    else:
        return None

# Builtins whose result is a boolean.
# local
def xal_t15c_bool_op_p(s) -> bool:
    return al_bool((not (member(
        s,
        ["not", "null", "=", "<", ">", "<=", ">=", "fx=", "fx<", "fx>", "fx<=", "fx>=", "equal", "eq"]
    ) is None)))

# Total builtins whose result is an exact integer.
# local
def xal_t15c_int_op_p(s) -> bool:
    return al_bool((not (member(
        s,
        [
            "fx+",
            "fx-",
            "fx*",
            "fxand",
            "fxor",
            "fxxor",
            "fxshl",
            "fxshr",
            "len",
            "string-length",
            "char-code"
        ]
    ) is None)))

# Builtins whose result is a string.
# local
def xal_t15c_str_op_p(s) -> bool:
    return al_bool((not (member(s, ["cat", "str", "string-append"]) is None)))

# Ring operators (integer-typed only when every operand is).
# local
def xal_t15c_ring_op_p(s) -> bool:
    return al_bool((not (member(s, ["+", "-", "*"]) is None)))

# A trait method name may never take a builtin, special form or reserved-prefix name.
# local
def xal_t15c_reserved_p(nm) -> bool:
    return al_or(
        xal_pure_builtin_p(nm),
        lambda: al_or(
            xal_pure_special_p(nm),
            lambda: al_or(
                string_eq_at(string_downcase(str(nm)), 0, "__"),
                lambda: al_bool((not (member(string_downcase(str(nm)), ["type", "trait", "impl", "result", "t", "nil", "_", "record"]) is None)))
            )
        )
    )

# Literal record key `(quote :k)`, case-folded, or nil.
# local
def xal_t15_lit_key(k):
    if (pairp(k) and
        al_eq(head(k), sym("quote")) and
        pairp(tail(k)) and
        (tail(tail(k)) is None) and
        al_truthy(xal_t15_kw_p(head(tail(k))))):
        return string_downcase(str(head(tail(k))))
    else:
        return None

# Lean guard predicate (an `AVal -> Bool` expression) of a canonicalized field type, or nil when the field type
# has no runtime guard; `'bad` for a field type the record model does not cover (fail closed).
def xal_t15_field_guard(ty):
    s = (string_downcase(str(ty)) if symbolp(ty) else "")
    if (ty is None):
        return None
    elif (symbolp(ty) and al_truthy(string_eq_at(s, 0, xal_t15_rec_pfx()))):
        return ("aIsRec_" + al_sub(s, al_len(xal_t15_rec_pfx()), al_len(s)))
    elif al_truthy(member(s, ["bool", "boolean", "any", "val"])):
        return None
    elif al_truthy(member(s, ["i64", "fixnum"])):
        return "aIn61"
    elif al_truthy(member(s, ["int", "integer"])):
        return "aIsInt"
    elif al_truthy(member(s, ["num", "number"])):
        return "aIsNum"
    elif al_truthy(member(s, ["str", "string"])):
        return "aIsStr"
    elif al_truthy(member(s, ["sym", "symbol"])):
        return "aIsSym"
    elif al_equal(s, "map"):
        return "aIsMap"
    elif al_equal(s, "list"):
        return "aIsList"
    elif al_equal(s, "pair"):
        return "aIsPair"
    elif al_truthy(member(s, ["vec", "vector"])):
        return "aIsVec"
    elif (pairp(ty) and al_truthy(xal_t15_is(head(ty), "?")) and pairp(tail(ty))):
        g = xal_t15_field_guard(head(tail(ty)))
        if al_eq(g, sym("bad")):
            return sym("bad")
        elif (g is None):
            return None
        else:
            return ("(aIsOpt " + g + ")")
    elif (pairp(ty) and al_truthy(xal_t15_is(head(ty), "list"))):
        return "aIsList"
    elif (pairp(ty) and al_truthy(xal_t15_is(head(ty), "map"))):
        return "aIsMap"
    elif (pairp(ty) and al_truthy(xal_t15_is(head(ty), "pair"))):
        return "aIsPair"
    elif (pairp(ty) and al_truthy(xal_t15_is(head(ty), "vec"))):
        return "aIsVec"
    else:
        return sym("bad")

# Lean text of one key literal.
# local
def xal_t15_lean_key(k: str) -> str:
    return ("(AVal.sym \"" + k + "\")")

# Conjuncts of a record predicate: presence and field guard per required key, guarded field per optional key.
# local
def xal_t15_rec_conjs(fs, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    else:
        f = head(fs)
        k = xal_t15_lean_key(al_at(f, 0))
        g = xal_t15_field_guard(al_at(f, 2))
        read = ("(aMapGet v " + k + ")")
        if al_eq(g, sym("bad")):
            return cons(
                None,
                ("Unmodelled record operation: field " + al_at(f, 0) + " of type " + format_sexp(al_at(f, 2)))
            )
        elif al_truthy(al_at(f, 1)):
            return xal_t15_rec_conjs(tail(fs), cons((("aMapHasB v " + k) if (g is None) else ("aMapHasB v " + k + " && " + g + " " + read)), acc))
        else:
            return xal_t15_rec_conjs(tail(fs), (acc if (g is None) else cons(("(!aMapHasB v " + k + " || " + g + " " + read + ")"), acc)))

# Exactness conjunct of a closed record: the entry count equals the required count plus the present optional keys.
# local
def xal_t15_rec_len(fs, nreq: int, opts: str) -> str:
    if (fs is None):
        return ("decide (aMapLenN v = " + str(nreq) + opts + ")")
    elif al_truthy(al_at(head(fs), 1)):
        return xal_t15_rec_len(tail(fs), al_wrap((nreq + 1)), opts)
    else:
        return xal_t15_rec_len(tail(fs), nreq, (opts + " + (if aMapHasB v " + xal_t15_lean_key(al_at(head(fs), 0)) + " then 1 else 0)"))

# Lean definition of one record shape's predicate (design 6.1): map, no duplicate keys, the key conjuncts, and for
# a closed record the exact entry count.
def xal_t15_rec_pred_def(ri):
    cj = xal_t15_rec_conjs(al_at(ri, 2), None)
    if (head(cj) is None):
        return cj
    else:
        return cons(
            True,
            ("@[simp] def aIsRec_" + al_sub((al_at(ri, 0)), al_len(xal_t15_rec_pfx()), al_len(al_at(ri, 0))) + " (v : AVal) : Bool :=\n  " + xal_join(
                xal_append_fast(
                    ["aIsMap v", "aMapNoDup v"],
                    xal_append_fast(
                        tail(cj),
                        ([xal_t15_rec_len(al_at(ri, 2), 0, "")] if al_truthy(al_at(ri, 1)) else None)
                    )
                ),
                " && "
            ) + "\n")
        )

# Lean Bool of one refinement predicate over the field read `rd`: comparisons of the binder with integer
# literals combined by and/or/not; anything else is `'bad` (fail closed).
def xal_t15_ref_lean(p, rd: str):
    if (pairp(p) and al_truthy(member(head(p), [sym("and"), sym("or")])) and pairp(tail(p))):
        return xal_t15_ref_lean_join(tail(p), rd, (" && " if al_eq(head(p), sym("and")) else " || "), None)
    elif (pairp(p) and al_eq(head(p), sym("not")) and pairp(tail(p)) and (tail(tail(p)) is None)):
        r = xal_t15_ref_lean(head(tail(p)), rd)
        if al_eq(r, sym("bad")):
            return sym("bad")
        else:
            return ("(!" + r + ")")
    elif (pairp(p) and
        al_truthy(member(head(p), [sym("<"), sym("<="), sym(">"), sym(">="), sym("=")])) and
        al_num_eq(xal_proper_list_len(p), 3) and
        al_eq(head(tail(p)), sym("__xal_fld")) and
        numberp(nth(2, p)) and
        (not f64p(nth(2, p)))):
        return ("(match " + rd + " with | AVal.int x => decide (x " + ("=" if al_eq(head(p), sym("=")) else str(head(p))) + " " + str(nth(2, p)) + ") | _ => false)")
    else:
        return sym("bad")

# Join translated predicates with a Lean connective.
# local
def xal_t15_ref_lean_join(ps, rd: str, op: str, acc):
    if (ps is None):
        return ("(" + xal_join(reverse(acc), op) + ")")
    else:
        r = xal_t15_ref_lean(head(ps), rd)
        if al_eq(r, sym("bad")):
            return sym("bad")
        else:
            return xal_t15_ref_lean_join(tail(ps), rd, op, cons(r, acc))

# Refinement conjuncts of a shape's fields (optional keys guarded by presence), or a diagnostic string list head.
# local
def xal_t15_ref_conjs(fs, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    else:
        f = head(fs)
        k = xal_t15_lean_key(al_at(f, 0))
        preds = al_at(f, 5)
        rd = ("(aMapGet v " + k + ")")
        r = (None if (preds is None) else xal_t18_rec_field_ref_lean(al_at(f, 2), preds, rd))
        if al_eq(r, sym("bad")):
            return cons(
                None,
                ("Unmodelled record operation: refinement of record field " + al_at(f, 0) + " is outside the modelled subset")
            )
        elif (r is None):
            return xal_t15_ref_conjs(tail(fs), acc)
        elif al_truthy(al_at(f, 1)):
            return xal_t15_ref_conjs(tail(fs), cons(r, acc))
        else:
            return xal_t15_ref_conjs(tail(fs), cons(("(!aMapHasB v " + k + " || " + r + ")"), acc))

# Translate every predicate of one field.
# local
def xal_t15_ref_list(ps, rd: str, acc):
    if (ps is None):
        return reverse(acc)
    else:
        r = xal_t15_ref_lean(head(ps), rd)
        if al_eq(r, sym("bad")):
            return sym("bad")
        else:
            return xal_t15_ref_list(tail(ps), rd, cons(r, acc))

# Refinement predicate of a shape with refined fields: the shape predicate plus its field refinements (the design
# 4.7 binder contract as a Lean Bool, for proofs about record values; never used as a runtime guard). Nil text
# when no field is refined.
def xal_t15_rec_ref_def(ri):
    rc = xal_t15_ref_conjs(al_at(ri, 2), None)
    h = al_sub((al_at(ri, 0)), al_len(xal_t15_rec_pfx()), al_len(al_at(ri, 0)))
    if (head(rc) is None):
        return rc
    elif (tail(rc) is None):
        return cons(True, "")
    else:
        return cons(
            True,
            ("@[simp] def aIsRecRef_" + h + " (v : AVal) : Bool :=\n  aIsRec_" + h + " v && " + xal_join(tail(rc), " && ") + "\n")
        )

# Predicates of every registered shape, nested shapes first.
# local
def xal_t15_rec_preds(rc):
    return xal_t15_rec_preds_loop(map_keys(al_at(rc, 1)), rc, {}, "")

# Depth-first emission of shape predicates.
# local
def xal_t15_rec_preds_loop(ks, rc, done, acc: str):
    if (ks is None):
        return cons(True, acc)
    else:
        r = xal_t15_rec_pred_one(head(ks), rc, done, acc)
        if (head(r) is None):
            return r
        else:
            return xal_t15_rec_preds_loop(tail(ks), rc, head(tail(r)), tail(tail(r)))

# Emit one shape's predicate after the shapes its fields name; returns `(cons ok (cons done text))`.
# local
def xal_t15_rec_pred_one(nm: str, rc, done, acc: str):
    if (nm in done):
        return cons(True, cons(done, acc))
    else:
        ri = (al_at(rc, 1)).get(nm)
        dr = xal_t15_rec_pred_deps(al_at(ri, 2), rc, map_put(done, nm, True), acc)
        if (head(dr) is None):
            return dr
        else:
            pd = xal_t15_rec_pred_def(ri)
            rd = xal_t15_rec_ref_def(ri)
            if (head(pd) is None):
                return pd
            elif (head(rd) is None):
                return rd
            else:
                return cons(True, cons(head(tail(dr)), (tail(tail(dr)) + tail(pd) + tail(rd))))

# Emit the shapes a field list names.
# local
def xal_t15_rec_pred_deps(fs, rc, done, acc: str):
    if (fs is None):
        return cons(True, cons(done, acc))
    else:
        ty = al_at(head(fs), 2)
        if (symbolp(ty) and (not (ty is None)) and (str(ty) in al_at(rc, 1))):
            r = xal_t15_rec_pred_one(str(ty), rc, done, acc)
            if (head(r) is None):
                return r
            else:
                return xal_t15_rec_pred_deps(tail(fs), rc, head(tail(r)), tail(tail(r)))
        else:
            return xal_t15_rec_pred_deps(tail(fs), rc, done, acc)

# Shape name a (rewritten) type denotes when it is exactly a record, following record aliases.
def xal_t15_ty_rec(ty, rc):
    if (not (symbolp(ty) and (not (ty is None)))):
        return None
    elif (string_downcase(str(ty)) in al_at(rc, 1)):
        return string_downcase(str(ty))
    elif (string_downcase(str(ty)) in al_at(rc, 0)):
        return (al_at(rc, 0)).get(string_downcase(str(ty)))
    else:
        return None

# Field record of a shape by key.
# local
def xal_t15_lfield(ri, k: str):
    return xal_t15_lfield_loop(al_at(ri, 2), k)

# Loop of xal-t15-lfield.
# local
def xal_t15_lfield_loop(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return head(fs)
    else:
        return xal_t15_lfield_loop(tail(fs), k)

# Collect declared record field key names for O(N) comma joining.
# local
def xal_t15_lkeys_list(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xal_t15_lkeys_list(tail(fs), cons(al_at(head(fs), 0), acc))

# Declared keys, comma separated.
# local
def xal_t15_lkeys(fs, acc: str) -> str:
    joined = string_join(xal_t15_lkeys_list(fs, None), ", ")
    if al_equal(acc, ""):
        return joined
    elif al_equal(joined, ""):
        return acc
    else:
        return (acc + ", " + joined)

# Check one record operation on a record-typed variable; nil when it is modelled, else the diagnostic.
# local
def xal_t15_lchk_op(op, ri, rest):
    s = string_downcase(str(op))
    if al_truthy(member(s, ["map-keys", "map-vals"])):
        return ("Unmodelled record operation: " + s + " of a record")
    elif al_truthy(member(s, ["len", "map-len"])):
        if al_truthy(al_at(ri, 1)):
            return None
        else:
            return "Unmodelled record operation: len of an open record"
    elif al_truthy(member(s, ["map-merge"])):
        return None
    elif (not (pairp(rest) and (not (xal_t15_lit_key(head(rest)) is None)))):
        return ("Unmodelled record operation: dynamic key in " + s)
    else:
        k = xal_t15_lit_key(head(rest))
        f = xal_t15_lfield(ri, k)
        if ((f is None) and al_truthy(member(s, ["put", "map-put"]))):
            return ("Type error: record has no key " + k + " (declared keys: " + xal_t15_lkeys(al_at(ri, 2), "") + ")")
        elif ((f is None) and (not al_truthy(al_at(ri, 1)))):
            return ("Unmodelled record operation: undeclared key " + k + " of an open record in " + s)
        elif ((f is None) and al_truthy(member(s, ["get", "map-get", "get-or", "map-get-or"]))):
            return ("Type error: record has no key " + k + " (declared keys: " + xal_t15_lkeys(al_at(ri, 2), "") + ")")
        elif ((not (f is None)) and al_truthy(al_at(f, 1)) and al_truthy(member(s, ["del", "map-del"]))):
            return ("Type error: cannot delete required record key " + k)
        else:
            return None

# Check a map literal against a record shape (design 4.3 checked literals).
# local
def xal_t15_lchk_lit(xs, ri, seen: dict[str, bool]):
    if (xs is None):
        return xal_t15_lchk_missing(al_at(ri, 2), seen)
    elif (not (pairp(xs) and pairp(tail(xs)) and (not (xal_t15_lit_key(head(xs)) is None)))):
        return "Unmodelled record operation: record literal with a dynamic key"
    else:
        k = xal_t15_lit_key(head(xs))
        if (k in seen):
            return ("Type error: duplicate record key " + k)
        elif ((xal_t15_lfield(ri, k) is None) and al_truthy(al_at(ri, 1))):
            return ("Type error: closed record does not accept key " + k)
        else:
            return xal_t15_lchk_lit(tail(tail(xs)), ri, map_put(seen, k, True))

# First required key a literal omits, as a diagnostic.
# local
def xal_t15_lchk_missing(fs, seen):
    if (fs is None):
        return None
    elif (al_truthy(al_at(head(fs), 1)) and (not (al_at(head(fs), 0) in seen))):
        return ("Type error: record is missing required key " + al_at(head(fs), 0))
    else:
        return xal_t15_lchk_missing(tail(fs), seen)

# A value bound or returned at record type `nm`: a map literal is checked; a closure result or an untyped value
# at a typed binder is the unguarded cast of design 4.3.
# local
def xal_t15_lchk_into(e, nm: str, vars, rc, binder: bool):
    if (pairp(e) and al_eq(head(e), sym("map"))):
        return xal_t15_lchk_lit(tail(e), (al_at(rc, 1)).get(nm), {})
    elif (pairp(e) and al_truthy(member(head(e), [sym("funcall"), sym("apply")]))):
        return "Unmodelled record operation: record obtained from a closure result"
    elif (al_truthy(binder) and (not al_equal(xal_t15_lkind(e, vars, rc), nm))):
        return "Type error: cannot cast an untyped value into (record ...) at a let binder; pass it through a typed function parameter"
    else:
        return None

# Record shape an expression statically has, or nil: a record-typed variable, `put` / `del` of a record (the shape
# is kept), a call to a def with a declared record return, or an `if` whose branches agree.
def xal_t15_lkind(e, vars, rc):
    if (symbolp(e) and (not (e is None))):
        k = al_map_get_or(vars, e, None)
        if stringp(k):
            return k
        else:
            return None
    elif (not (pairp(e) and al_truthy(xal_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))):
        return None
    elif (head(e) in vars):
        return None
    elif (al_truthy(member(head(e), [sym("put"), sym("map-put"), sym("del"), sym("map-del")])) and
        pairp(tail(e))):
        return xal_t15_lkind(head(tail(e)), vars, rc)
    elif (string_downcase(str(head(e))) in al_map_get_or(vars, " sigs", {})):
        return (vars.get(" sigs")).get(string_downcase(str(head(e))))
    elif (al_eq(head(e), sym("if")) and al_num_eq(xal_proper_list_len(e), 4)):
        a = xal_t15_lkind(nth(2, e), vars, rc)
        if (stringp(a) and al_equal(a, xal_t15_lkind(nth(3, e), vars, rc))):
            return a
        else:
            return None
    else:
        return None

# Walk an expression checking every operation on a record-typed value and every typed record binder.
def xal_t15_lchk(e, vars, rc):
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return None
    elif al_eq(head(e), sym("quote")):
        return None
    elif (al_truthy(member(head(e), [sym("let"), sym("let*")])) and
        pairp(tail(e)) and
        al_truthy(xal_proper_list_p(head(tail(e))))):
        return xal_t15_lchk_let(head(tail(e)), tail(tail(e)), vars, vars, rc, al_eq(head(e), sym("let*")))
    elif (al_eq(head(e), sym("lambda")) and
        pairp(tail(e)) and
        al_truthy(xal_proper_list_p(head(tail(e))))):
        return xal_t15_lchk_list(tail(tail(e)), xal_t15_lbind_params(head(tail(e)), rc, vars), rc)
    elif (symbolp(head(e)) and
        (not (head(e) in vars)) and
        pairp(tail(e)) and
        stringp(xal_t15_lkind(head(tail(e)), vars, rc)) and
        al_truthy(member(
            head(e),
            [
                sym("get"),
                sym("map-get"),
                sym("get-or"),
                sym("map-get-or"),
                sym("has"),
                sym("map-has"),
                sym("put"),
                sym("map-put"),
                sym("del"),
                sym("map-del"),
                sym("len"),
                sym("map-len"),
                sym("map-keys"),
                sym("map-vals"),
                sym("map-merge")
            ]
        ))):
        bad = xal_t15_lchk_op(head(e), (al_at(rc, 1)).get(xal_t15_lkind(head(tail(e)), vars, rc)), tail(tail(e)))
        if (bad is None):
            return xal_t15_lchk_list(tail(e), vars, rc)
        else:
            return bad
    else:
        return xal_t15_lchk_list(e, vars, rc)

# xal-t15-lchk over a list of forms.
# local
def xal_t15_lchk_list(xs, vars, rc):
    if (not pairp(xs)):
        return None
    else:
        r = xal_t15_lchk(head(xs), vars, rc)
        if (r is None):
            return xal_t15_lchk_list(tail(xs), vars, rc)
        else:
            return r

# let / let*: typed record binders are checked at their initializers, then the body under the new bindings.
# local
def xal_t15_lchk_let(bs, body, vars, outer, rc, seq: bool):
    if (not pairp(bs)):
        return xal_t15_lchk_list(body, vars, rc)
    else:
        b = head(bs)
        ok_shape = (pairp(b) and pairp(tail(b)))
        nm = (head(head(b)) if (al_truthy(ok_shape) and pairp(head(b))) else (head(b) if al_truthy(ok_shape) else None))
        want = (
            xal_t15_ty_rec(head(tail(head(b))), rc)
            if (al_truthy(ok_shape) and pairp(head(b)) and pairp(tail(head(b))))
            else None
        )
        ienv = (vars if al_truthy(seq) else outer)
        r1 = (xal_t15_lchk(head(tail(b)), ienv, rc) if al_truthy(ok_shape) else None)
        r2 = (
            xal_t15_lchk_into(head(tail(b)), want, ienv, rc, True)
            if ((r1 is None) and stringp(want))
            else None
        )
        if (not (r1 is None)):
            return r1
        elif (not (r2 is None)):
            return r2
        else:
            return xal_t15_lchk_let(tail(bs), body, (map_put(vars, nm, (want if stringp(want) else sym("none"))) if symbolp(nm) else vars), outer, rc, seq)

# Bind a parameter list: record-typed parameters carry their shape (validated at the boundary).
# local
def xal_t15_lbind_params(ps, rc, vars):
    if (not pairp(ps)):
        return vars
    elif symbolp(head(ps)):
        return xal_t15_lbind_params(tail(ps), rc, (vars if (head(ps) is None) else map_put(vars, head(ps), sym("none"))))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        k = xal_t15_ty_rec(head(tail(head(ps))), rc)
        return xal_t15_lbind_params(tail(ps), rc, map_put(vars, head(head(ps)), (k if stringp(k) else sym("none"))))
    else:
        return xal_t15_lbind_params(tail(ps), rc, vars)

# True when a def's header prefix carries no non-pure capability annotation.
# local
def xal_t15_lrec_pure_p(pre) -> bool:
    rest = (
        tail(tail(pre))
        if (pairp(pre) and al_truthy(xal_arrow_sym_p(head(pre))) and pairp(tail(pre)))
        else pre
    )
    if (rest is None):
        return True
    else:
        cv = xal_parse_fn_cap_spec(head(rest))
        return (al_bool((not (cv is None))) and al_eq(al_at(cv, 0), sym("pure")))

# Builds implicit `(requires (__xal_t18_rec 'sname p))` clauses for refined-field record parameters.
# local
def xal_t15_ref_rec_reqs(ps, rc, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        sn = xal_t15_ty_rec(head(tail(head(ps))), rc)
        if (stringp(sn) and al_truthy(xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(sn), 2), rc))):
            return xal_t15_ref_rec_reqs(tail(ps), rc, cons(
                [sym("requires"), [sym("__xal_t18_rec"), [sym("quote"), string_to_symbol(sn)], head(head(ps))]],
                acc
            ))
        else:
            return xal_t15_ref_rec_reqs(tail(ps), rc, acc)
    else:
        return xal_t15_ref_rec_reqs(tail(ps), rc, acc)

# True when a refined-field record shape appears anywhere inside `ty`.
# local
def xal_t15_contains_ref_rec_p(ty, rc) -> bool:
    if symbolp(ty):
        sn = xal_t15_ty_rec(ty, rc)
        return (xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(sn), 2), rc) if stringp(sn) else None)
    elif pairp(ty):
        return al_or(
            xal_t15_contains_ref_rec_p(head(ty), rc),
            lambda: xal_t15_contains_ref_rec_p(tail(ty), rc)
        )
    else:
        return None

# Returns an error if a refined-field record appears nested inside a compound param or return type.
# local
def xal_t15_nested_ref_rec_err(ps, rt, rc):
    if (pairp(rt) and al_truthy(xal_t15_contains_ref_rec_p(rt, rc))):
        return ("Unmodelled record operation: refined record nested inside compound type " + format_sexp(rt))
    elif (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        pairp(head(tail(head(ps)))) and
        al_truthy(xal_t15_contains_ref_rec_p(head(tail(head(ps))), rc))):
        return ("Unmodelled record operation: refined record nested inside compound type " + format_sexp(head(tail(head(ps)))))
    else:
        return xal_t15_nested_ref_rec_err(tail(ps), None, rc)

# Check one def's record operations and attach refined-record boundary contracts for Wave-T18D.
# local
def xal_t15_lrec_def(f, rc, sigs):
    if (not (al_truthy(xal_proper_list_p(f)) and
        (xal_proper_list_len(f) >= 4) and
        al_truthy(xal_proper_list_p(nth(2, f))))):
        return cons(True, f)
    else:
        ps = nth(2, f)
        sp = xal_t15_split_tail(tail(tail(tail(f))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
            else None
        )
        rk = xal_t15_ty_rec(rt, rc)
        nerr = xal_t15_nested_ref_rec_err(ps, rt, rc)
        vars = xal_t15_lbind_params(ps, rc, map_put({}, " sigs", sigs))
        bad = (xal_t15_lchk_list(tail(sp), vars, rc) if (nerr is None) else nerr)
        tail_2 = xal_t15_last_form(tail(sp))
        bad2 = (xal_t15_lchk_into(tail_2, rk, vars, rc, None) if ((bad is None) and stringp(rk)) else bad)
        if (not (bad2 is None)):
            return cons(None, bad2)
        else:
            reqs = (xal_t15_ref_rec_reqs(ps, rc, None) if al_truthy(xal_t15_lrec_pure_p(head(sp))) else None)
            ens = (
                [[sym("ensures"), [sym("__xal_t18_rec"), [sym("quote"), string_to_symbol(rk)], sym("result")]]]
                if (stringp(rk) and al_truthy(xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(rk), 2), rc)))
                else None
            )
            cforms = xal_append_fast(reqs, ens)
            if (cforms is None):
                return cons(True, f)
            else:
                return cons(
                    True,
                    xal_append_fast(
                        [head(f), head(tail(f)), ps],
                        xal_append_fast(head(sp), xal_append_fast(cforms, tail(sp)))
                    )
                )

# Record return shapes of every def (impl and trait members included), by lowercased name.
# local
def xal_t15_lsigs(forms, rc, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xal_t15_lsigs(tail(forms), rc, (xal_t15_lsig_one(f, rc, acc) if (pairp(f) and al_truthy(xal_t15c_def_head_p(head(f)))) else (xal_t15_lsigs(tail(f), rc, acc) if (pairp(f) and
            al_truthy(member(head(f), [sym("impl"), sym("trait")])) and
            al_truthy(xal_proper_list_p(f))) else acc)))

# Record one def's return shape.
# local
def xal_t15_lsig_one(f, rc, acc):
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 4))):
        return acc
    else:
        sp = xal_t15_split_tail(tail(tail(tail(f))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xal_arrow_sym_p(head(head(sp)))))
            else None
        )
        rk = xal_t15_ty_rec(rt, rc)
        nm = (head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))
        if (stringp(rk) and symbolp(nm) and (not (nm is None))):
            return map_put(acc, string_downcase(str(nm)), rk)
        else:
            return acc

# Last form of a list.
# local
def xal_t15_last_form(xs):
    if (not pairp(xs)):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xal_t15_last_form(tail(xs))

# Check and annotate every def, impl member and trait default method.
# local
def xal_t15_lrec_forms(forms, rc, sigs, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xal_t15c_def_head_p(head(f)))):
            return xal_let_ok(
                (nf(xal_t15_lrec_def(f, rc, sigs)))(),
                xal_t15_lrec_forms(tail(forms), rc, sigs, cons(nf, acc))
            )
        elif (pairp(f) and
            al_truthy(member(head(f), [sym("impl"), sym("trait")])) and
            al_truthy(xal_proper_list_p(f))):
            return xal_let_ok(
                (ms(xal_t15_lrec_members(tail(f), rc, sigs, None)))(),
                xal_t15_lrec_forms(tail(forms), rc, sigs, cons(cons(head(f), ms), acc))
            )
        elif (pairp(f) and
            al_truthy(member(head(f), [sym("struct"), sym("data"), sym("defstruct")])) and
            al_truthy(xal_proper_list_p(f)) and
            al_truthy(xal_t15_contains_ref_rec_p(tail(tail(f)), rc))):
            return cons(None, ("Unmodelled record operation: refined record inside " + str(head(f)) + " declaration"))
        else:
            return xal_t15_lrec_forms(tail(forms), rc, sigs, cons(f, acc))

# Defs among impl or trait members.
# local
def xal_t15_lrec_members(ms, rc, sigs, acc):
    if (not pairp(ms)):
        return cons(True, reverse(acc))
    elif (pairp(head(ms)) and al_truthy(xal_t15c_def_head_p(head(head(ms))))):
        return xal_let_ok(
            (nf(xal_t15_lrec_def(head(ms), rc, sigs)))(),
            xal_t15_lrec_members(tail(ms), rc, sigs, cons(nf, acc))
        )
    else:
        return xal_t15_lrec_members(tail(ms), rc, sigs, cons(head(ms), acc))

# Program-level presence test (quoted data excluded).
# local
def xal_t15_lrec_present_p(forms) -> bool:
    return xal_t15_find_rec_form(xal_t15_lstrip(forms))

# A program with quoted data removed.
# local
def xal_t15_lstrip(e):
    if (not pairp(e)):
        return e
    elif al_eq(head(e), sym("quote")):
        return None
    else:
        return cons(xal_t15_lstrip(head(e)), xal_t15_lstrip(tail(e)))

# True when the program defines a function named `record`.
# local
def xal_t15_ldefines_record_p(forms) -> bool:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_truthy(xal_t15c_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        al_truthy(xal_t15_is((head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms)))), "record"))):
        return True
    else:
        return xal_t15_ldefines_record_p(tail(forms))

# Wave-T15 record pass for alien-lean: canonical shapes, `__xal_rec_<h>` boundary types guarded by the emitted
# `aIsRec_<h>` predicates, checked record operations and refinement contracts. Returns `(cons t (vec forms
# lean-text rec-reg))`.
def xal_t15_records(forms):
    if (not al_truthy(xal_t15_lrec_present_p(forms))):
        return cons(True, [forms, "", {}])
    elif al_truthy(xal_t15_ldefines_record_p(forms)):
        return cons(None, "Unmodelled record operation: a function named record shadows the record type head")
    elif (not (xal_t15_find_sym([forms], "__xal_rec_") is None)):
        return cons(
            None,
            ("Reserved extractor name is not allowed in source: " + str(xal_t15_find_sym([forms], "__xal_rec_")))
        )
    elif (not (xal_t15_generic_rec_alias(forms) is None)):
        return cons(
            None,
            ("Unmodelled record operation: generic record alias " + str(xal_t15_generic_rec_alias(forms)))
        )
    else:
        aliases = xal_t15_collect_aliases(forms, {})
        ra = xal_t15_reg_aliases(map_keys(aliases), xal_t15_rctx({}, {}, {}, {}, aliases, None))
        if (al_at(ra, 0) is None):
            return cons(None, al_at(ra, 1))
        else:
            tr = xal_t15_rw_types(forms, al_at(ra, 2))
            if (al_at(tr, 0) is None):
                return cons(None, al_at(tr, 1))
            else:
                return xal_let_ok(
                    (nf(xal_t15_lrec_forms(al_at(tr, 1), al_at(tr, 2), xal_t15_lsigs(al_at(tr, 1), al_at(tr, 2), {}), None)))(txt(xal_t15_rec_preds(al_at(tr, 2)))),
                    cons(True, [nf, txt, al_at(al_at(tr, 2), 1)])
                )

# Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
# for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
def xal_t15_rec_impl_err(forms):
    if (not pairp(forms)):
        return None
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("impl")) and pairp(tail(head(forms)))):
        f = head(forms)
        hdr = (nth(2, f) if al_truthy(xal_t15_pimpl_p(f)) else head(tail(f)))
        if (pairp(hdr) and al_truthy(xal_t15_rec_target_p(tail(hdr)))):
            return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
        else:
            return xal_t15_rec_impl_err(tail(forms))
    else:
        return xal_t15_rec_impl_err(tail(forms))

# True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
# local
def xal_t15_rec_target_p(ts) -> bool:
    if (not pairp(ts)):
        return None
    elif al_truthy(xal_t15_rec_form_p(head(ts))):
        return True
    else:
        return xal_t15_rec_target_p(tail(ts))

# Wave-T15 desugar for alien-lean, run before the Wave-T9C pass: reserved-name checks, traits, then records.
# Returns `(cons t (cons forms record-predicate-lean-text))`.
def xal_t15_desugar(forms):
    sp = xal_t15_space_decls(forms)
    rs = xal_t15_find_sym([forms], "__xt15_")
    rr = xal_t15_find_sym([forms], "__xal_rec")
    if (not (sp is None)):
        return xal_t15_space_err(sp)
    elif (not (rs is None)):
        return cons(None, ("Trait error: symbol " + str(rs) + " uses the reserved __xt15_ namespace"))
    elif (not (rr is None)):
        return cons(None, ("Reserved extractor name is not allowed in source: " + str(rr)))
    elif (not (xal_t15_rec_impl_err(forms) is None)):
        return cons(None, xal_t15_rec_impl_err(forms))
    else:
        return xal_let_ok(tf(xal_t15_traits(forms))(), xal_t15_records(tf))

