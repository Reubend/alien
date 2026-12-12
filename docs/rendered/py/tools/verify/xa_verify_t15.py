# [Alien pure view (python) | 332 fns, 0 structs | 0 effectful]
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
def xan_t15_is(x, name: str) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), name)))

# Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
def xan_t15_kw_p(x) -> bool:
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
def xan_t15_space_sym_p(x) -> bool:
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
def xan_t15_space_err(x):
    return cons(None, ("Type error: type name |" + str(x) + "| is reserved: names may not start with a space"))

# Prefix of every synthesized record struct; user source may never spell it.
def xan_t15_rec_pfx():
    return "__xan_rec_"

# Hex digit of a nibble.
# local
def xan_t15_hexd(v: int) -> str:
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# FNV-1a-32 of a string, over its bytes.
# local
def xan_t15_fnv_loop(s: str, i: int, h: int) -> int:
    if (i >= al_len(s)):
        return h
    else:
        return xan_t15_fnv_loop(s, al_wrap((i + 1)), (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))

# Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
def xan_t15_fnv32_hex(s: str) -> str:
    return xan_t15_hex8(xan_t15_fnv_loop(s, 0, 2166136261), 7, "")

# Format the low 32 bits of `h` as eight hex digits.
# local
def xan_t15_hex8(h: int, i: int, acc: str) -> str:
    if (i < 0):
        return acc
    else:
        return xan_t15_hex8((h >> 4), al_wrap((i - 1)), (xan_t15_hexd((h & 15)) + acc))

# Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
# local
def xan_t15_find_sym(stk, needle: str):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xan_t15_find_sym(tail(stk), needle)
        else:
            return xan_t15_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xan_str_contains_p(string_downcase(str(head(stk))), needle))):
        return head(stk)
    else:
        return xan_t15_find_sym(tail(stk), needle)

# Recognize a `(record ...)` / `(!record ...)` type form.
def xan_t15_rec_form_p(x) -> bool:
    return (
        (
            al_or(xan_t15_is(head(x), "record"), lambda: xan_t15_is(head(x), "!record"))
            if al_truthy(xan_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Most record types one annotation may nest (design 4.1).
# local
def xan_t15_rec_depth_cap():
    return 16

# Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
# `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
# `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
# local
def xan_t15_rctx(ralias, reg, canon, refs, aliases, defs):
    return [ralias, reg, canon, refs, aliases, defs]

# Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
# local
def xan_t15_rinfo(sname, closed, fields):
    return [sname, closed, fields]

# Value-field name of record field `idx`.
# local
def xan_t15_kfield(idx: int) -> str:
    return ("k" + str(idx))

# Presence-flag field name of optional record field `idx`.
# local
def xan_t15_hfield(idx: int) -> str:
    return ("h" + str(idx))

# Accessor or updater symbol of a synthesized record struct.
def xan_t15_rec_op(sname: str, op: str):
    return string_to_symbol((string_downcase(sname) + "-" + op))

# Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
# local
def xan_t15_refine_shape(ty):
    if (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        (xan_proper_list_len(ty) >= 3) and
        symbolp(head(ty)) and
        al_truthy(xan_name_sym_p(head(tail(ty)))) and
        (not al_truthy(xan_t15_kw_p(head(tail(ty))))) and
        pairp(nth(2, ty))):
        return [head(ty), head(tail(ty)), tail(tail(ty))]
    else:
        return None

# Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
# already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
# local
def xan_t15_field_refine(ty, refs, aliases, depth: int):
    if (depth > 32):
        return None
    elif (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in aliases)):
        r = xan_t18_rec_follow_refine(ty, aliases, 0)
        if (r is None):
            return None
        else:
            return xan_t15_refine_merge(r, refs, aliases, depth)
    else:
        r = xan_t15_refine_shape(ty)
        if (r is None):
            return None
        else:
            return xan_t15_refine_merge(r, refs, aliases, depth)

# Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
# local
def xan_t15_refine_merge(r, refs, aliases, depth: int):
    inner = xan_t15_field_refine(head(r), refs, aliases, al_wrap((depth + 1)))
    if (inner is None):
        return r
    else:
        return [
            head(inner),
            head(tail(r)),
            xan_append_fast(xan_t15_subst_sym_list(nth(2, inner), head(tail(inner)), head(tail(r))), nth(2, r))
        ]

# Substitute a symbol by a term in every form of a list (quoted data untouched).
def xan_t15_subst_sym_list(xs, from_, to):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t15_subst_sym(head(xs), from_, to), xan_t15_subst_sym_list(tail(xs), from_, to))

# Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched.
def xan_t15_subst_sym(e, from_, to):
    return xan_t12_subst_pred(e, from_, to)

# True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
# symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
# local
def xan_t15_nested_rec_p(ty, rc, top: bool, depth: int) -> bool:
    if (depth > 64):
        return True
    elif al_truthy(xan_t15_rec_form_p(ty)):
        return al_bool((not al_truthy(top)))
    elif (symbolp(ty) and (not (ty is None))):
        s = string_downcase(str(ty))
        return (
            True
            if ((not al_truthy(top)) and (s in al_at(rc, 0)))
            else (string_eq_at(s, 0, xan_t15_rec_pfx()) if (not al_truthy(top)) else None)
        )
    elif (pairp(ty) and al_eq(head(ty), sym("quote"))):
        return None
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        return xan_t15_nested_rec_list_p(tail(ty), rc, depth)
    else:
        return None

# xan-t15-nested-rec-p over the arguments of a container type.
# local
def xan_t15_nested_rec_list_p(xs, rc, depth: int) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t15_nested_rec_p(head(xs), rc, None, al_wrap((depth + 1)))):
        return True
    else:
        return xan_t15_nested_rec_list_p(tail(xs), rc, depth)

# Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
# are beyond the direct-field boundary of design 4.7 and fail closed.
# local
def xan_t15_nested_t12_p(ty, aliases, top: bool, depth: int) -> bool:
    if (depth > 64):
        return True
    elif (symbolp(ty) and (not (ty is None))):
        return (
            al_bool((not al_truthy(top))) and
            al_bool((not (xan_t18_rec_follow_refine(ty, aliases, 0) is None)))
        )
    elif (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)))):
        return None
    elif al_eq(head(ty), sym("quote")):
        return al_bool((not al_truthy(top)))
    elif ((not al_truthy(top)) and (not (xan_t15_refine_shape(ty) is None))):
        return True
    elif (al_truthy(xan_t15_is(head(ty), "vec")) and
        al_num_eq(xan_proper_list_len(ty), 3) and
        symbolp(nth(2, ty))):
        return True
    elif al_truthy(xan_t15_is(head(ty), "or")):
        return xan_t15_nested_t12_list_p(tail(ty), aliases, top, depth)
    else:
        return xan_t15_nested_t12_list_p(tail(ty), aliases, None, depth)

# xan-t15-nested-t12-p over a list of type arguments.
# local
def xan_t15_nested_t12_list_p(xs, aliases, top: bool, depth: int) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t15_nested_t12_p(head(xs), aliases, top, al_wrap((depth + 1)))):
        return True
    else:
        return xan_t15_nested_t12_list_p(tail(xs), aliases, top, depth)

# Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
# local
def xan_t15_parse_fields(fs, seen: dict[str, bool], acc):
    if (fs is None):
        return cons(True, cons(True, reverse(acc)))
    elif al_truthy(xan_t15_is(head(fs), "&open")):
        if (tail(fs) is None):
            return cons(True, cons(None, reverse(acc)))
        elif (pairp(tail(fs)) and
            (tail(tail(fs)) is None) and
            symbolp(head(tail(fs))) and
            (not al_truthy(xan_t15_kw_p(head(tail(fs)))))):
            return cons(None, ("Unmodelled record operation: row variable " + str(head(tail(fs)))))
        else:
            return cons(None, "Type error: &open must end a record type")
    else:
        f = head(fs)
        if (not (pairp(f) and al_truthy(xan_proper_list_p(f)))):
            return cons(
                None,
                ("Type error: malformed record field " + format_sexp(f) + ", expected (:key T) or (:key :opt T)")
            )
        elif (not al_truthy(xan_t15_kw_p(head(f)))):
            return cons(None, ("Type error: record key must be a keyword symbol, got " + format_sexp(head(f))))
        elif (not ((al_num_eq(xan_proper_list_len(f), 2) and (not al_truthy(xan_t15_kw_p(head(tail(f)))))) or
            (al_num_eq(xan_proper_list_len(f), 3) and
                al_truthy(xan_t15_is(head(tail(f)), ":opt")) and
                (not al_truthy(xan_t15_kw_p(nth(2, f))))))):
            return cons(
                None,
                ("Type error: malformed record field " + format_sexp(f) + ", expected (:key T) or (:key :opt T)")
            )
        elif (string_downcase(str(head(f))) in seen):
            return cons(None, ("Type error: duplicate record key " + string_downcase(str(head(f)))))
        else:
            return xan_t15_parse_fields(tail(fs), map_put(seen, string_downcase(str(head(f))), True), cons(
                [
                    string_downcase(str(head(f))),
                    al_bool(al_num_eq(xan_proper_list_len(f), 2)),
                    (head(tail(f)) if al_num_eq(xan_proper_list_len(f), 2) else nth(2, f))
                ],
                acc
            ))

# Insert one parsed field into a key-sorted list.
# local
def xan_t15_ins_field(f, xs):
    if (xs is None):
        return [f]
    elif al_truthy(xan_t15_str_lt(al_at(f, 0), al_at(head(xs), 0), 0)):
        return cons(f, xs)
    else:
        return cons(head(xs), xan_t15_ins_field(f, tail(xs)))

# Bytewise string order (shorter prefix first), the canonical key order.
def xan_t15_str_lt(a: str, b: str, i: int) -> bool:
    if (i >= al_len(b)):
        return None
    elif (i >= al_len(a)):
        return True
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xan_t15_str_lt(a, b, al_wrap((i + 1)))

# Sort parsed fields by key.
# local
def xan_t15_sort_fields(xs, acc):
    if (xs is None):
        return acc
    else:
        return xan_t15_sort_fields(tail(xs), xan_t15_ins_field(head(xs), acc))

# True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
# local
def xan_t15_nullable_p(ty) -> bool:
    return (
        True
        if (ty is None)
        else al_or(
            xan_t15_is(ty, "any"),
            lambda: al_or(
                xan_t15_is(ty, "nil"),
                lambda: (
                    al_or(
                        xan_t15_is(head(ty), "?"),
                        lambda: (
                            al_bool((not (member(None, tail(ty)) is None)))
                            if al_truthy(xan_t15_is(head(ty), "or"))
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
def xan_t15_canon_rec(r, rc, depth: int):
    if (depth > xan_t15_rec_depth_cap()):
        return [None, "Type error: record type nests deeper than 16 levels", rc]
    else:
        pf = xan_t15_parse_fields(tail(r), {}, None)
        if (head(pf) is None):
            return [None, tail(pf), rc]
        else:
            fr = xan_t15_canon_fields(xan_t15_sort_fields(tail(tail(pf)), None), rc, depth, 0, None)
            if (al_at(fr, 0) is None):
                return fr
            else:
                return xan_t15_register(head(tail(pf)), al_at(fr, 1), al_at(fr, 2))

# True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
def xan_t15_refined_rec_p(ty, rc) -> bool:
    ri = (
        al_map_get_or(al_at(rc, 1), string_downcase(str(ty)), None)
        if (symbolp(ty) and (not (ty is None)))
        else None
    )
    return (xan_t15_refined_fields_p(al_at(ri, 2), rc) if (not (ri is None)) else None)

# True when some field carries refinement predicates or is itself a refined nested record.
# local
def xan_t15_refined_fields_p(fs, rc) -> bool:
    if (fs is None):
        return None
    elif (not (al_at(head(fs), 5) is None)):
        return True
    elif al_truthy(xan_t15_refined_rec_p(al_at(head(fs), 2), rc)):
        return True
    else:
        return xan_t15_refined_fields_p(tail(fs), rc)

# Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
# their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
# local
def xan_t15_canon_fields(fs, rc, depth: int, idx: int, acc):
    if (fs is None):
        return [True, reverse(acc), rc]
    else:
        f = head(fs)
        raw = al_at(f, 2)
        aliases = al_at(rc, 4)
        rr = xan_t15_canon_ftype(raw, rc, depth)
        if (al_at(rr, 0) is None):
            return rr
        elif al_truthy(xan_t15_nested_rec_p(al_at(rr, 1), al_at(rr, 2), True, 0)):
            return [
                None,
                ("Unmodelled record operation: record nested inside a container in field " + al_at(f, 0)),
                rc
            ]
        elif al_truthy(xan_t15_nested_t12_p(raw, aliases, True, 0)):
            return [None, ("Unmodelled record operation: Wave-T12 type nested inside record field " + al_at(f, 0)), rc]
        elif al_truthy(xan_t15_refined_rec_p(al_at(rr, 1), al_at(rr, 2))):
            return [
                None,
                ("Unmodelled record operation: record with refined fields nested in record field " + al_at(f, 0)),
                rc
            ]
        else:
            ref = xan_t15_field_refine(raw, al_at(rc, 3), aliases, 0)
            ty = (al_at(rr, 1) if (ref is None) else head(ref))
            preds = (
                None
                if (ref is None)
                else xan_t15_subst_sym_list(nth(2, ref), head(tail(ref)), sym("__xan_fld"))
            )
            return xan_t15_canon_fields(tail(fs), al_at(rr, 2), depth, al_wrap((idx + 1)), cons([al_at(f, 0), al_at(f, 1), ty, idx, xan_t15_nullable_p(ty), preds], acc))

# Canonicalize one field type: a direct record form or record alias becomes its struct name.
# local
def xan_t15_canon_ftype(raw, rc, depth: int):
    if al_truthy(xan_t15_rec_form_p(raw)):
        return xan_t15_canon_rec(raw, rc, al_wrap((depth + 1)))
    elif (symbolp(raw) and (not (raw is None)) and (string_downcase(str(raw)) in al_at(rc, 0))):
        return [True, string_to_symbol((al_at(rc, 0)).get(string_downcase(str(raw)))), rc]
    elif (pairp(raw) and al_truthy(xan_proper_list_p(raw)) and al_truthy(xan_t15_find_rec_form([raw]))):
        return [None, "Unmodelled record operation: record nested inside a container", rc]
    else:
        return [True, raw, rc]

# True when a record form occurs anywhere inside a type.
# local
def xan_t15_find_rec_form(stk) -> bool:
    if (stk is None):
        return None
    elif al_truthy(xan_t15_rec_form_p(head(stk))):
        return True
    elif pairp(head(stk)):
        return xan_t15_find_rec_form(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    else:
        return xan_t15_find_rec_form(tail(stk))

# Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
# local
def xan_t15_canon_text(closed: bool, fs) -> str:
    return format_sexp(cons(sym("record"), xan_t15_canon_text_fields(fs, (None if al_truthy(closed) else [sym("&open")]))))

# Field part of xan-t15-canon-text.
# local
def xan_t15_canon_text_fields(fs, tail_2):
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
            xan_t15_canon_text_fields(tail(fs), tail_2)
        )

# Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
# local
def xan_t15_register(closed: bool, fs, rc):
    txt = xan_t15_canon_text(closed, fs)
    if (txt in al_at(rc, 2)):
        return [True, (al_at(rc, 2)).get(txt), rc]
    else:
        nm = xan_t15_fresh_name((xan_t15_rec_pfx() + xan_t15_fnv32_hex(txt)), al_at(rc, 1), 1)
        return [
            True,
            nm,
            xan_t15_rctx(al_at(rc, 0), map_put(al_at(rc, 1), nm, xan_t15_rinfo(nm, closed, fs)), map_put(al_at(rc, 2), txt, nm), al_at(rc, 3), al_at(rc, 4), al_at(rc, 5))
        ]

# First free struct name for a hash (the base, then `_2`, `_3`, ...).
# local
def xan_t15_fresh_name(base: str, reg, n: int) -> str:
    nm = (base if al_num_eq(n, 1) else (base + "_" + str(n)))
    if (nm in reg):
        return xan_t15_fresh_name(base, reg, al_wrap((n + 1)))
    else:
        return nm

# Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
# local
def xan_t15_collect_aliases(forms, aliases):
    if (forms is None):
        return aliases
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("type")) and
        al_truthy(xan_proper_list_p(head(forms))) and
        al_num_eq(xan_proper_list_len(head(forms)), 3) and
        symbolp(head(tail(head(forms))))):
        return xan_t15_collect_aliases(tail(forms), map_put(aliases, string_downcase(str(head(tail(head(forms))))), nth(2, head(forms))))
    else:
        return xan_t15_collect_aliases(tail(forms), aliases)

# Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
# local
def xan_t15_reg_aliases(ks, rc):
    if (ks is None):
        return [True, None, rc]
    else:
        r = xan_t15_alias_rec(head(ks), rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_reg_aliases(tail(ks), al_at(r, 2))

# Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
# local
def xan_t15_alias_rec(k: str, rc, depth: int):
    body = (al_at(rc, 4)).get(k)
    if (depth > 32):
        return [True, None, rc]
    elif (k in al_at(rc, 0)):
        return [True, (al_at(rc, 0)).get(k), rc]
    elif al_truthy(xan_t15_rec_form_p(body)):
        r = xan_t15_canon_rec(body, rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            rc2 = al_at(r, 2)
            return [
                True,
                al_at(r, 1),
                xan_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
    elif (symbolp(body) and (not (body is None)) and (string_downcase(str(body)) in al_at(rc, 4))):
        r = xan_t15_alias_rec(string_downcase(str(body)), rc, al_wrap((depth + 1)))
        if ((al_at(r, 0) is None) or (al_at(r, 1) is None)):
            return r
        else:
            rc2 = al_at(r, 2)
            return [
                True,
                al_at(r, 1),
                xan_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
    else:
        return [True, None, rc]

# Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
# local
def xan_t15_generic_rec_alias(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("type")) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        al_truthy(xan_t15_find_rec_form(tail(tail(head(forms)))))):
        return head(head(tail(head(forms))))
    else:
        return xan_t15_generic_rec_alias(tail(forms))

# Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
# `(vec ok form-or-err rc)`.
def xan_t15_rw_types(e, rc):
    if al_truthy(xan_t15_rec_form_p(e)):
        r = xan_t15_canon_rec(e, rc, 0)
        if (al_at(r, 0) is None):
            return r
        else:
            return [True, string_to_symbol(al_at(r, 1)), al_at(r, 2)]
    elif (not pairp(e)):
        return [True, e, rc]
    elif al_eq(head(e), sym("quote")):
        return [True, e, rc]
    else:
        a = xan_t15_rw_types(head(e), rc)
        if (al_at(a, 0) is None):
            return a
        else:
            d = xan_t15_rw_types(tail(e), al_at(a, 2))
            if (al_at(d, 0) is None):
                return d
            else:
                return [True, cons(al_at(a, 1), al_at(d, 1)), al_at(d, 2)]

# Struct declaration of one record shape: a value field per key and a presence flag per optional key.
# local
def xan_t15_struct_decl(ri):
    return cons(
        sym("struct"),
        cons(
            string_to_symbol(al_at(ri, 0)),
            xan_t18_rec_open_struct_fields(ri, xan_t15_struct_fields(al_at(ri, 2), None))
        )
    )

# Field list of xan-t15-struct-decl.
# local
def xan_t15_struct_fields(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        ty = (al_at(f, 2) if (al_truthy(al_at(f, 1)) or al_truthy(al_at(f, 4))) else [sym("?"), al_at(f, 2)])
        a1 = cons([string_to_symbol(xan_t15_kfield(al_at(f, 3))), ty], acc)
        return xan_t15_struct_fields(tail(fs), (
            a1
            if al_truthy(al_at(f, 1))
            else cons([string_to_symbol(xan_t15_hfield(al_at(f, 3))), sym("bool")], a1)
        ))

# Struct declarations of every registered shape, dependencies (nested shapes) first.
# local
def xan_t15_struct_decls(rc):
    return xan_t15_struct_decls_loop(map_keys(al_at(rc, 1)), rc, {}, None)

# Depth-first emission of shapes so a nested shape is declared before its container.
# local
def xan_t15_struct_decls_loop(ks, rc, done, acc):
    if (ks is None):
        return reverse(acc)
    else:
        r = xan_t15_emit_shape(head(ks), rc, done, acc)
        return xan_t15_struct_decls_loop(tail(ks), rc, head(r), tail(r))

# Emit one shape after the shapes its fields name.
# local
def xan_t15_emit_shape(nm: str, rc, done, acc):
    if (nm in done):
        return cons(done, acc)
    else:
        ri = (al_at(rc, 1)).get(nm)
        r = xan_t15_emit_deps(al_at(ri, 2), rc, map_put(done, nm, True), acc)
        return cons(head(r), cons(xan_t15_struct_decl(ri), tail(r)))

# Emit the shapes named by a field list.
# local
def xan_t15_emit_deps(fs, rc, done, acc):
    if (fs is None):
        return cons(done, acc)
    else:
        ty = al_at(head(fs), 2)
        if (symbolp(ty) and (not (ty is None)) and (str(ty) in al_at(rc, 1))):
            r = xan_t15_emit_shape(str(ty), rc, done, acc)
            return xan_t15_emit_deps(tail(fs), rc, head(r), tail(r))
        else:
            return xan_t15_emit_deps(tail(fs), rc, done, acc)

# Struct name a (rewritten) type denotes when it is exactly a record, following record aliases.
def xan_t15_ty_rec(ty, rc):
    if (not (symbolp(ty) and (not (ty is None)))):
        return None
    elif (str(ty) in al_at(rc, 1)):
        return str(ty)
    elif (string_downcase(str(ty)) in al_at(rc, 0)):
        return (al_at(rc, 0)).get(string_downcase(str(ty)))
    else:
        return None

# Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
# not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
# `(param-types ret-type)`.
# local
def xan_t15_wenv(vars, rc, sigs):
    return [vars, rc, sigs]

# Look up a field of a record by key.
# local
def xan_t15_field_of(ri, k: str):
    return xan_t15_field_of_loop(al_at(ri, 2), k)

# Loop of xan-t15-field-of.
# local
def xan_t15_field_of_loop(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return head(fs)
    else:
        return xan_t15_field_of_loop(tail(fs), k)

# Literal record key `(quote :k)`, case-folded, or nil.
# local
def xan_t15_lit_key(k):
    if (pairp(k) and
        al_eq(head(k), sym("quote")) and
        pairp(tail(k)) and
        (tail(tail(k)) is None) and
        al_truthy(xan_t15_kw_p(head(tail(k))))):
        return string_downcase(str(head(tail(k))))
    else:
        return None

# Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`.
# local
def xan_t15_ok(e, k):
    return [True, e, k]

# Failure result of the record walker.
# local
def xan_t15_bad(msg: str):
    return [None, msg, None]

# Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`.
# local
def xan_t15_rw_args(xs, wenv, acc, kacc):
    if (not pairp(xs)):
        return [True, reverse(acc), reverse(kacc)]
    else:
        r = xan_t15_rw_expr(head(xs), wenv, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_rw_args(tail(xs), wenv, cons(al_at(r, 1), acc), cons(al_at(r, 2), kacc))

# True when any kind in a list is a record (a record value escaping into an unmodelled position).
# local
def xan_t15_any_rec_k(ks) -> bool:
    if (ks is None):
        return None
    elif stringp(head(ks)):
        return True
    else:
        return xan_t15_any_rec_k(tail(ks))

# A map literal `(map ':k v ...)` with literal keyword keys.
# local
def xan_t15_map_lit_p(e) -> bool:
    return (
        (
            (xan_t15_lit_pairs_p(tail(e)) if al_eq(head(e), sym("map")) else None)
            if al_truthy(xan_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Even list whose keys are literal keywords.
# local
def xan_t15_lit_pairs_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and pairp(tail(xs)) and (not (xan_t15_lit_key(head(xs)) is None))):
        return xan_t15_lit_pairs_p(tail(tail(xs)))
    else:
        return None

# Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
# struct construction, anything else is rewritten normally.
def xan_t15_rw_expr(e, wenv, want):
    if (stringp(want) and al_truthy(xan_t15_map_lit_p(e))):
        return xan_t15_rw_lit(e, wenv, want)
    elif symbolp(e):
        k = ((al_at(wenv, 0)).get(e) if ((not (e is None)) and (e in al_at(wenv, 0))) else None)
        return xan_t15_ok(e, (k if (stringp(k) or al_eq(k, sym("clo"))) else None))
    elif (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return xan_t15_ok(e, None)
    elif (not symbolp(head(e))):
        r = xan_t15_rw_args(e, wenv, None, None)
        if (al_at(r, 0) is None):
            return r
        elif al_truthy(xan_t15_any_rec_k(al_at(r, 2))):
            return xan_t15_bad("Unmodelled record operation: record value in a dynamic call")
        else:
            return xan_t15_ok(al_at(r, 1), None)
    elif al_eq(head(e), sym("quote")):
        return xan_t15_ok(e, None)
    else:
        return xan_t15_rw_form(e, wenv, want)

# Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else.
# local
def xan_t15_rw_form(e, wenv, want):
    hd = head(e)
    if (hd in al_at(wenv, 0)):
        return xan_t15_rw_generic(e, wenv)
    elif al_truthy(member(hd, [sym("let"), sym("let*"), sym("par-let")])):
        return xan_t15_rw_let(e, wenv, want)
    elif al_truthy(member(hd, [sym("bind"), sym("mv-let"), sym("match"), sym("case")])):
        return xan_t15_rw_scoped(e, wenv, want)
    elif al_eq(hd, sym("lambda")):
        return xan_t15_rw_lambda(e, wenv)
    elif al_truthy(member(hd, [sym("if"), sym("progn"), sym("when"), sym("unless")])):
        return xan_t15_rw_ctl(e, wenv, want)
    elif al_eq(hd, sym("cond")):
        return xan_t15_rw_cond(e, wenv, want)
    elif al_truthy(member(hd, [sym("funcall"), sym("apply")])):
        r = xan_t15_rw_generic(e, wenv)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_ok(al_at(r, 1), sym("clo"))
    elif (al_truthy(xan_t15_rec_op_name_p(hd)) and (not (string_downcase(str(hd)) in al_at(wenv, 2)))):
        return xan_t15_rw_recop(e, wenv)
    elif (string_downcase(str(hd)) in al_at(wenv, 2)):
        return xan_t15_rw_call(e, wenv)
    else:
        return xan_t15_rw_generic(e, wenv)

# Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
def xan_t15_pat_syms(p, acc):
    if (symbolp(p) and (not (p is None)) and (not al_eq(p, True)) and (not al_truthy(xan_t15_kw_p(p)))):
        return cons(p, acc)
    elif (not pairp(p)):
        return acc
    elif al_eq(head(p), sym("quote")):
        return acc
    else:
        return xan_t15_pat_syms(tail(p), xan_t15_pat_syms(head(p), acc))

# Shadow every listed name (bound to a non-record local).
def xan_t15_env_none(syms, env):
    if (syms is None):
        return env
    else:
        return xan_t15_env_none(tail(syms), map_put(env, head(syms), sym("none")))

# `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
# pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
# local
def xan_t15_rw_scoped(e, wenv, want):
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xan_t15_rw_generic(e, wenv)
    elif al_truthy(member(head(e), [sym("bind"), sym("mv-let")])):
        pr = xan_t15_rw_expr(nth(2, e), wenv, None)
        if (al_at(pr, 0) is None):
            return pr
        elif al_truthy(xan_t15_reck_p(al_at(pr, 2))):
            return xan_t15_bad("Unmodelled record operation: record value in a bind producer")
        else:
            w2 = xan_t15_wenv(xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2))
            r = xan_t15_rw_tails(tail(tail(tail(e))), w2, want, None, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_ok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), al_at(r, 2))
    else:
        sr = xan_t15_rw_expr(head(tail(e)), wenv, None)
        if (al_at(sr, 0) is None):
            return sr
        elif (al_eq(head(e), sym("match")) and
            stringp(al_at(sr, 2)) and
            al_truthy(xan_t18a_t15_arms_p(tail(tail(e))))):
            return xan_t18a_t15_match(e, sr, wenv, want)
        elif al_truthy(xan_t15_reck_p(al_at(sr, 2))):
            return xan_t15_bad("Unmodelled record operation: record value as a match or case scrutinee")
        else:
            r = xan_t15_rw_arms(tail(tail(e)), wenv, want, al_eq(head(e), sym("match")), None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_ok(cons(head(e), cons(al_at(sr, 1), al_at(r, 1))), xan_t15_join_kinds(al_at(r, 2)))

# Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail.
# local
def xan_t15_rw_arms(cls, wenv, want, pat: bool, acc, ks):
    if (not pairp(cls)):
        return [True, reverse(acc), ks]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return xan_t15_bad("Unmodelled record operation: malformed match or case clause")
        else:
            w2 = (
                xan_t15_wenv(xan_t15_env_none(xan_t15_pat_syms(head(cl), None), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2))
                if al_truthy(pat)
                else wenv
            )
            br = xan_t15_rw_tails(tail(cl), w2, want, None, None, None)
            if (al_at(br, 0) is None):
                return br
            else:
                return xan_t15_rw_arms(tail(cls), wenv, want, pat, cons(cons(head(cl), al_at(br, 1)), acc), cons(al_at(br, 2), ks))

# Builtins that read or update maps: the record operations of design 4.4.
# local
def xan_t15_rec_op_name_p(hd) -> bool:
    return al_bool((not (member(
        hd,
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
            sym("map-merge"),
            sym("map-keys"),
            sym("map-vals")
        ]
    ) is None)))

# An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed.
# local
def xan_t15_rw_generic(e, wenv):
    r = xan_t15_rw_args(tail(e), wenv, None, None)
    if (al_at(r, 0) is None):
        return r
    elif al_truthy(xan_t15_any_rec_k(al_at(r, 2))):
        return xan_t15_bad(("Unmodelled record operation: record value passed to " + str(head(e))))
    else:
        return xan_t15_ok(cons(head(e), al_at(r, 1)), None)

# `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind.
# local
def xan_t15_rw_ctl(e, wenv, want):
    n = xan_proper_list_len(e)
    if (n < 2):
        return xan_t15_ok(e, None)
    else:
        c = (None if al_eq(head(e), sym("progn")) else xan_t15_rw_expr(head(tail(e)), wenv, None))
        if ((not (c is None)) and (al_at(c, 0) is None)):
            return c
        else:
            head_2 = ([sym("progn")] if al_eq(head(e), sym("progn")) else [head(e), al_at(c, 1)])
            rest = (tail(e) if al_eq(head(e), sym("progn")) else tail(tail(e)))
            r = xan_t15_rw_tails(rest, wenv, want, al_eq(head(e), sym("if")), None, None)
            implicit_nil = al_or(
                member(head(e), [sym("when"), sym("unless")]),
                lambda: (al_eq(head(e), sym("if")) and al_bool(al_num_eq(n, 3)))
            )
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_ok(xan_append_fast(head_2, al_at(r, 1)), (xan_t15_join_kinds([al_at(r, 2), None]) if al_truthy(implicit_nil) else al_at(r, 2)))

# Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
# Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
# local
def xan_t15_rw_tails(xs, wenv, want, all_tails: bool, acc, ks):
    if (not pairp(xs)):
        return [True, reverse(acc), xan_t15_join_kinds(ks)]
    else:
        tail_p = (all_tails if al_truthy(all_tails) else al_bool((tail(xs) is None)))
        r0 = xan_t15_rw_expr(head(xs), wenv, (want if al_truthy(tail_p) else None))
        co = (
            xan_t18_rec_coerce_open(al_at(r0, 1), al_at(r0, 2), want, al_at(wenv, 1))
            if (al_truthy(tail_p) and
                al_truthy(al_at(r0, 0)) and
                stringp(want) and
                stringp(al_at(r0, 2)) and
                (not al_equal(al_at(r0, 2), want)))
            else None
        )
        r = (r0 if (co is None) else co)
        if (al_at(r, 0) is None):
            return r
        elif ((not al_truthy(tail_p)) and stringp(al_at(r, 2))):
            return xan_t15_bad("Unmodelled record operation: discarded record value")
        else:
            return xan_t15_rw_tails(tail(xs), wenv, want, all_tails, cons(al_at(r, 1), acc), (cons(al_at(r, 2), ks) if al_truthy(tail_p) else ks))

# One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled).
# local
def xan_t15_join_kinds(ks):
    if (ks is None):
        return None
    elif (not stringp(head(ks))):
        if al_truthy(xan_t15_any_rec_k(ks)):
            return sym("mixed")
        else:
            return None
    elif (tail(ks) is None):
        return head(ks)
    elif al_equal(head(ks), xan_t15_join_kinds(tail(ks))):
        return head(ks)
    else:
        return sym("mixed")

# `cond` clauses: tests carry no record context, bodies are tails.
# local
def xan_t15_rw_cond(e, wenv, want):
    r = xan_t15_rw_clauses(tail(e), wenv, want, None, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t15_ok(cons(sym("cond"), al_at(r, 1)), xan_t15_join_kinds(al_at(r, 2)))

# Loop of xan-t15-rw-cond.
# local
def xan_t15_rw_clauses(cls, wenv, want, acc, ks):
    if (not pairp(cls)):
        return [True, reverse(acc), ks]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return xan_t15_rw_clauses(tail(cls), wenv, want, cons(cl, acc), ks)
        else:
            tr = (
                xan_t15_ok(head(cl), None)
                if (al_eq(head(cl), True) or al_truthy(xan_t15_is(head(cl), "else")))
                else xan_t15_rw_expr(head(cl), wenv, None)
            )
            if (al_at(tr, 0) is None):
                return tr
            else:
                br = xan_t15_rw_tails(tail(cl), wenv, want, None, None, None)
                if (al_at(br, 0) is None):
                    return br
                else:
                    return xan_t15_rw_clauses(tail(cls), wenv, want, cons(cons(al_at(tr, 1), al_at(br, 1)), acc), cons(al_at(br, 2), ks))

# True for a kind that carries a record (a struct name, or tails disagreeing on one).
# local
def xan_t15_reck_p(k) -> bool:
    return (stringp(k) or al_eq(k, sym("mixed")))

# Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule.
# local
def xan_t15_bind_one(b, wenv, init_r):
    typed = pairp(head(b))
    nm = (head(head(b)) if al_truthy(typed) else head(b))
    want = (xan_t15_ty_rec(head(tail(head(b))), al_at(wenv, 1)) if al_truthy(typed) else None)
    co = (
        xan_t18_rec_coerce_open(al_at(init_r, 1), al_at(init_r, 2), want, al_at(wenv, 1))
        if (stringp(want) and stringp(al_at(init_r, 2)) and (not al_equal(want, al_at(init_r, 2))))
        else None
    )
    ir = (init_r if (co is None) else co)
    k = al_at(ir, 2)
    if (al_at(ir, 0) is None):
        return ir
    elif al_eq(k, sym("mixed")):
        return xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape")
    elif (stringp(want) and (not al_equal(want, k))):
        return xan_t15_bad(("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it" + " through a typed function parameter"))
    elif (al_truthy(typed) and stringp(k) and (not al_equal(want, k))):
        return xan_t15_bad(("Unmodelled record operation: record bound to " + str(nm) + " at another type"))
    else:
        return xan_t15_ok([head(b), al_at(ir, 1)], (k if stringp(k) else (sym("clo") if al_eq(k, sym("clo")) else sym("none"))))

# Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
# initializer sees the outer environment. Returns `(vec ok binds vars)`.
# local
def xan_t15_rw_binds(bs, wenv, seq: bool, vars, acc):
    if (not pairp(bs)):
        return [True, reverse(acc), vars]
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))):
            return xan_t15_rw_binds(tail(bs), wenv, seq, vars, cons(b, acc))
        else:
            ienv = (xan_t15_wenv(vars, al_at(wenv, 1), al_at(wenv, 2)) if al_truthy(seq) else wenv)
            want = (xan_t15_ty_rec(head(tail(head(b))), al_at(wenv, 1)) if pairp(head(b)) else None)
            ir = xan_t15_rw_expr(head(tail(b)), ienv, want)
            if (al_at(ir, 0) is None):
                return ir
            else:
                br = xan_t15_bind_one(b, wenv, ir)
                if (al_at(br, 0) is None):
                    return br
                else:
                    nm = (head(head(b)) if pairp(head(b)) else head(b))
                    return xan_t15_rw_binds(tail(bs), wenv, seq, (map_put(vars, nm, al_at(br, 2)) if symbolp(nm) else vars), cons(al_at(br, 1), acc))

# `let` / `let*`: bind, then rewrite the body with the record expectation on its tail.
# local
def xan_t15_rw_let(e, wenv, want):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t15_rw_generic(e, wenv)
    else:
        br = xan_t15_rw_binds(head(tail(e)), wenv, al_eq(head(e), sym("let*")), al_at(wenv, 0), None)
        if (al_at(br, 0) is None):
            return br
        else:
            r = xan_t15_rw_tails(tail(tail(e)), xan_t15_wenv(al_at(br, 2), al_at(wenv, 1), al_at(wenv, 2)), want, None, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_ok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))

# Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
# parameter shadows outer bindings of its name.
# local
def xan_t15_bind_params(ps, rc, vars):
    if (not pairp(ps)):
        return vars
    elif symbolp(head(ps)):
        return xan_t15_bind_params(tail(ps), rc, (vars if (head(ps) is None) else map_put(vars, head(ps), sym("none"))))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        k = xan_t15_ty_rec(head(tail(head(ps))), rc)
        return xan_t15_bind_params(tail(ps), rc, map_put(vars, head(head(ps)), (k if stringp(k) else sym("none"))))
    else:
        return xan_t15_bind_params(tail(ps), rc, vars)

# `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record.
# local
def xan_t15_rw_lambda(e, wenv):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t15_rw_generic(e, wenv)
    else:
        has_ret = (
            (pairp(tail(tail(tail(e)))) if al_truthy(xan_arrow_sym_p(nth(2, e))) else None)
            if pairp(tail(tail(e)))
            else None
        )
        want = (xan_t15_ty_rec(nth(3, e), al_at(wenv, 1)) if al_truthy(has_ret) else None)
        head_2 = (
            [sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
            if al_truthy(has_ret)
            else [sym("lambda"), head(tail(e))]
        )
        body = (tail(tail(tail(tail(e)))) if al_truthy(has_ret) else tail(tail(e)))
        r = xan_t15_rw_tails(body, xan_t15_wenv(xan_t15_bind_params(head(tail(e)), al_at(wenv, 1), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2)), want, None, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_ok(xan_append_fast(head_2, al_at(r, 1)), None)

# A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
# record never flows into a non-record parameter, and the result carries the declared return's record kind.
# local
def xan_t15_rw_call(e, wenv):
    sig = (al_at(wenv, 2)).get(string_downcase(str(head(e))))
    pts = head(sig)
    if ((not al_num_eq(xan_proper_list_len(pts), xan_proper_list_len(tail(e)))) or
        (not (member(sym("&rest"), pts) is None))):
        return xan_t15_rw_generic(e, wenv)
    else:
        r = xan_t15_rw_call_args(tail(e), pts, wenv, head(e), 1, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_ok(cons(head(e), al_at(r, 1)), xan_t15_ty_rec(head(tail(sig)), al_at(wenv, 1)))

# Loop of xan-t15-rw-call over arguments and parameter types.
# local
def xan_t15_rw_call_args(as_, pts, wenv, f, i: int, acc):
    if (not pairp(as_)):
        return [True, reverse(acc), None]
    else:
        want = xan_t15_ty_rec(head(pts), al_at(wenv, 1))
        r0 = xan_t15_rw_expr(head(as_), wenv, want)
        co = (
            xan_t18_rec_coerce_open(al_at(r0, 1), al_at(r0, 2), want, al_at(wenv, 1))
            if (al_truthy(al_at(r0, 0)) and
                stringp(want) and
                stringp(al_at(r0, 2)) and
                (not al_equal(al_at(r0, 2), want)))
            else None
        )
        r = (r0 if (co is None) else co)
        k = al_at(r, 2)
        if (al_at(r, 0) is None):
            return r
        elif (al_truthy(xan_t15_reck_p(k)) and (not al_equal(k, want))):
            return xan_t15_bad(("Unmodelled record operation: record value passed as argument " + str(i) + " of " + str(f) + (" at another record shape" if stringp(want) else "")))
        elif (stringp(want) and al_eq(k, sym("clo"))):
            return xan_t15_bad(("Unmodelled record operation: record obtained from a closure result (argument " + str(i) + " of " + str(f) + ")"))
        else:
            return xan_t15_rw_call_args(tail(as_), tail(pts), wenv, f, al_wrap((i + 1)), cons(al_at(r, 1), acc))

# Check a literal record construction against its declared shape and build it in source evaluation order.
# local
def xan_t15_rw_lit(e, wenv, want: str):
    ri = (al_at(al_at(wenv, 1), 1)).get(want)
    return xan_t15_lit_loop(tail(e), ri, wenv, 0, None, None, {})

# Bind every literal value to a temporary in source order, then construct the struct from the bound fields.
# local
def xan_t15_lit_loop(xs, ri, wenv, i: int, binds, got, seen: dict[str, bool]):
    if (xs is None):
        return xan_t15_lit_finish(ri, reverse(binds), got)
    else:
        k = xan_t15_lit_key(head(xs))
        f = xan_t15_field_of(ri, k)
        if (k in seen):
            return xan_t15_bad(("Type error: duplicate record key " + k))
        elif ((f is None) and al_truthy(al_at(ri, 1))):
            return xan_t15_bad(("Type error: closed record does not accept key " + k))
        elif (f is None):
            r = xan_t15_rw_expr(head(tail(xs)), wenv, None)
            tmp = string_to_symbol(("__xan_m" + str(i)))
            if (al_at(r, 0) is None):
                return r
            elif al_truthy(xan_t15_reck_p(al_at(r, 2))):
                return xan_t15_bad(("Unmodelled record operation: record value in extra key " + k))
            else:
                return xan_t15_lit_loop(tail(tail(xs)), ri, wenv, al_wrap((i + 1)), cons([tmp, al_at(r, 1)], binds), got, map_put(seen, k, True))
        else:
            want = xan_t15_ty_rec(al_at(f, 2), al_at(wenv, 1))
            r = xan_t15_rw_expr(head(tail(xs)), wenv, want)
            tmp = string_to_symbol(("__xan_m" + str(i)))
            if (al_at(r, 0) is None):
                return r
            elif (al_truthy(xan_t15_reck_p(al_at(r, 2))) and (not al_equal(al_at(r, 2), want))):
                return xan_t15_bad(("Unmodelled record operation: record value in field " + k))
            else:
                return xan_t15_lit_loop(tail(tail(xs)), ri, wenv, al_wrap((i + 1)), cons([tmp, (al_at(r, 1) if al_truthy(al_at(f, 1)) else xan_t15_opt_val(f, al_at(r, 1)))], binds), map_put(({} if (got is None) else got), k, tmp), map_put(seen, k, True))

# Constructor call over the bound temporaries; a missing required key is the design's checked-literal error.
# local
def xan_t15_lit_finish(ri, binds, got):
    args = xan_t15_lit_args(al_at(ri, 2), ({} if (got is None) else got), None)
    if stringp(args):
        return xan_t15_bad(("Type error: record is missing required key " + args))
    else:
        return xan_t15_ok([
            sym("let*"),
            binds,
            cons(
                string_to_symbol(("make-" + string_downcase(al_at(ri, 0)))),
                xan_t18_rec_open_lit_args(ri, args)
            )
        ], al_at(ri, 0))

# Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
# when present or `nil nil` when absent; the first missing required key is returned as a string instead.
# local
def xan_t15_lit_args(fs, got, acc):
    if (fs is None):
        return reverse(acc)
    elif (al_at(head(fs), 0) in got):
        v = got.get(al_at(head(fs), 0))
        return xan_t15_lit_args(tail(fs), got, (cons(v, acc) if al_truthy(al_at(head(fs), 1)) else cons(True, cons(v, acc))))
    elif al_truthy(al_at(head(fs), 1)):
        return al_at(head(fs), 0)
    else:
        return xan_t15_lit_args(tail(fs), got, cons(None, cons(None, acc)))

# Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
# operation (which the kernel does not model, so it still fails closed downstream).
# local
def xan_t15_rw_recop(e, wenv):
    r0 = (xan_t15_rw_expr(head(tail(e)), wenv, None) if pairp(tail(e)) else xan_t15_ok(None, None))
    if (al_at(r0, 0) is None):
        return r0
    elif al_eq(al_at(r0, 2), sym("clo")):
        return xan_t15_bad(("Unmodelled record operation: record obtained from a closure result in " + str(head(e))))
    elif al_eq(al_at(r0, 2), sym("mixed")):
        return xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape")
    elif (not stringp(al_at(r0, 2))):
        return xan_t15_rw_generic(e, wenv)
    else:
        return xan_t15_recop_on(head(e), al_at(r0, 1), (al_at(al_at(wenv, 1), 1)).get(al_at(r0, 2)), tail(tail(e)), wenv)

# Dispatch one record operation by its (case-folded) builtin name.
# local
def xan_t15_recop_on(op, rx, ri, rest, wenv):
    s = string_downcase(str(op))
    if al_truthy(member(op, [sym("map-merge")])):
        return xan_t15_op_merge(rx, ri, rest, wenv)
    elif al_truthy(member(op, [sym("len"), sym("map-len")])):
        return xan_t15_op_len(rx, ri, rest)
    elif al_truthy(member(op, [sym("map-keys"), sym("map-vals")])):
        return xan_t15_bad(("Unmodelled record operation: " + s + " of a record"))
    elif (not (pairp(rest) and (not (xan_t15_lit_key(head(rest)) is None)))):
        return xan_t15_bad(("Unmodelled record operation: dynamic key in " + s))
    else:
        k = xan_t15_lit_key(head(rest))
        f = xan_t15_field_of(ri, k)
        if ((f is None) and
            (not al_truthy(al_at(ri, 1))) and
            (not al_truthy(member(op, [sym("put"), sym("map-put")])))):
            return xan_t15_bad(("Unmodelled record operation: undeclared key " + k + " of an open record in " + s))
        elif al_truthy(member(op, [sym("get"), sym("map-get")])):
            return xan_t15_op_get(rx, ri, f, k, tail(rest))
        elif al_truthy(member(op, [sym("get-or"), sym("map-get-or")])):
            return xan_t15_op_get_or(rx, ri, f, k, tail(rest), wenv)
        elif al_truthy(member(op, [sym("has"), sym("map-has")])):
            return xan_t15_op_has(rx, ri, f, tail(rest))
        elif al_truthy(member(op, [sym("put"), sym("map-put")])):
            return xan_t15_op_put(rx, ri, f, k, tail(rest), wenv)
        else:
            return xan_t15_op_del(rx, ri, f, k, tail(rest))

# The declared keys of a record, for the unknown-key diagnostic.
# local
def xan_t15_keys_text(fs, acc: str) -> str:
    if (fs is None):
        return acc
    else:
        return xan_t15_keys_text(tail(fs), (al_at(head(fs), 0) if al_equal(acc, "") else (acc + ", " + al_at(head(fs), 0))))

# Unknown-key diagnostic of design 4.8.
# local
def xan_t15_no_key(ri, k: str):
    return xan_t15_bad(("Type error: record has no key " + k + " (declared keys: " + xan_t15_keys_text(al_at(ri, 2), "") + ")"))

# Struct name of a canonicalized field type that is itself a record, else nil.
# local
def xan_t15_sname_of(ty):
    if (symbolp(ty) and (not (ty is None)) and al_truthy(string_eq_at(str(ty), 0, xan_t15_rec_pfx()))):
        return str(ty)
    else:
        return None

# Value accessor of a field.
# local
def xan_t15_kacc(ri, f):
    return xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(f, 3)))

# Presence accessor of an optional field.
# local
def xan_t15_hacc(ri, f):
    return xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(f, 3)))

# `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
# record field stays a validated record.
# local
def xan_t15_op_get(rx, ri, f, k: str, more):
    if (not (more is None)):
        return xan_t15_bad("Unmodelled record operation: get with extra arguments")
    elif (f is None):
        return xan_t15_no_key(ri, k)
    else:
        return xan_t15_ok([xan_t15_kacc(ri, f), rx], (xan_t15_sname_of(al_at(f, 2)) if al_truthy(al_at(f, 1)) else None))

# `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result.
# local
def xan_t15_op_get_or(rx, ri, f, k: str, more, wenv):
    if (not (pairp(more) and (tail(more) is None))):
        return xan_t15_bad("Unmodelled record operation: get-or needs exactly one default")
    else:
        dr = xan_t15_rw_expr(head(more), wenv, None)
        if (al_at(dr, 0) is None):
            return dr
        elif al_truthy(xan_t15_reck_p(al_at(dr, 2))):
            return xan_t15_bad("Unmodelled record operation: record value as a get-or default")
        elif (f is None):
            return xan_t15_no_key(ri, k)
        elif al_truthy(al_at(f, 1)):
            return xan_t15_ok([
                sym("let"),
                [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1)]],
                [xan_t15_kacc(ri, f), sym("__xan_r")]
            ], xan_t15_sname_of(al_at(f, 2)))
        elif al_truthy(xan_t15_nonnil_ty_p(al_at(f, 2))):
            return xan_t15_ok([
                sym("let"),
                [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1)]],
                [
                    sym("let"),
                    [[sym("__xan_v"), [xan_t15_kacc(ri, f), sym("__xan_r")]]],
                    [sym("if"), [sym("null"), sym("__xan_v")], sym("__xan_d"), sym("__xan_v")]
                ]
            ], None)
        else:
            return xan_t15_ok([
                sym("let"),
                [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1)]],
                [
                    sym("if"),
                    [xan_t15_hacc(ri, f), sym("__xan_r")],
                    [xan_t15_kacc(ri, f), sym("__xan_r")],
                    sym("__xan_d")
                ]
            ], None)

# Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil).
# local
def xan_t15_nonnil_ty_p(ty) -> bool:
    return (
        symbolp(ty) and
        (
            al_bool((not (ty is None))) and
            al_bool((not (member(
                string_downcase(str(ty)),
                ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
            ) is None)))
        )
    )

# `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
# record is never present.
# local
def xan_t15_op_has(rx, ri, f, more):
    if (not (more is None)):
        return xan_t15_bad("Unmodelled record operation: has with extra arguments")
    elif (f is None):
        return xan_t15_ok([sym("progn"), rx, None], None)
    elif al_truthy(al_at(f, 1)):
        return xan_t15_ok([sym("progn"), rx, True], None)
    else:
        return xan_t15_ok([sym("if"), [xan_t15_hacc(ri, f), rx], True, None], None)

# `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
# check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
# local
def xan_t15_op_put(rx, ri, f, k: str, more, wenv):
    if (not (pairp(more) and (tail(more) is None))):
        return xan_t15_bad("Unmodelled record operation: put needs exactly one value")
    elif (f is None):
        if al_truthy(al_at(ri, 1)):
            return xan_t15_no_key(ri, k)
        else:
            return xan_t15_bad(("Type error: record has no key " + k + " (an open record's row may hold it at another type)"))
    else:
        want = xan_t15_ty_rec(al_at(f, 2), al_at(wenv, 1))
        vr = xan_t15_rw_expr(head(more), wenv, want)
        upd_k = xan_t15_rec_op(al_at(ri, 0), ("with-" + xan_t15_kfield(al_at(f, 3))))
        if (al_at(vr, 0) is None):
            return vr
        elif (al_truthy(xan_t15_reck_p(al_at(vr, 2))) and (not al_equal(al_at(vr, 2), want))):
            return xan_t15_bad(("Type error: record key " + k + " expects " + format_sexp(al_at(f, 2)) + ", got a record"))
        elif (stringp(want) and (not al_equal(al_at(vr, 2), want))):
            return xan_t15_bad(("Unmodelled record operation: unvalidated value stored in record field " + k))
        elif al_truthy(al_at(f, 1)):
            return xan_t15_ok([upd_k, rx, al_at(vr, 1)], al_at(ri, 0))
        else:
            return xan_t15_ok([
                xan_t15_rec_op(al_at(ri, 0), ("with-" + xan_t15_hfield(al_at(f, 3)))),
                [upd_k, rx, xan_t15_opt_val(f, al_at(vr, 1))],
                True
            ], al_at(ri, 0))

# A value stored under a present optional key meets the declared field type itself (the struct slot is widened
# to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
# local
def xan_t15_opt_val(f, v):
    if al_truthy(al_at(f, 4)):
        return v
    else:
        return [sym("let"), [[[sym("__xan_ov"), al_at(f, 2)], v]], sym("__xan_ov")]

# `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent.
# local
def xan_t15_op_del(rx, ri, f, k: str, more):
    if (not (more is None)):
        return xan_t15_bad("Unmodelled record operation: del with extra arguments")
    elif (f is None):
        return xan_t15_bad(("Type error: record has no key " + k + " to delete"))
    elif al_truthy(al_at(f, 1)):
        return xan_t15_bad(("Type error: cannot delete required record key " + k))
    else:
        return xan_t15_ok([
            xan_t15_rec_op(al_at(ri, 0), ("with-" + xan_t15_hfield(al_at(f, 3)))),
            [xan_t15_rec_op(al_at(ri, 0), ("with-" + xan_t15_kfield(al_at(f, 3)))), rx, None],
            None
        ], al_at(ri, 0))

# `(len r)` of a closed record: its required key count plus one per present optional key.
# local
def xan_t15_op_len(rx, ri, rest):
    if (not (rest is None)):
        return xan_t15_bad("Unmodelled record operation: len with extra arguments")
    elif (not al_truthy(al_at(ri, 1))):
        return xan_t15_bad("Unmodelled record operation: len of an open record")
    else:
        return xan_t15_ok([
            sym("let"),
            [[sym("__xan_r"), rx]],
            xan_t15_len_sum(al_at(ri, 2), ri, xan_t15_count_req(al_at(ri, 2), 0))
        ], None)

# Number of required fields.
# local
def xan_t15_count_req(fs, n: int) -> int:
    if (fs is None):
        return n
    elif al_truthy(al_at(head(fs), 1)):
        return xan_t15_count_req(tail(fs), al_wrap((n + 1)))
    else:
        return xan_t15_count_req(tail(fs), n)

# Sum term adding one per present optional field to the required count.
# local
def xan_t15_len_sum(fs, ri, acc):
    if (fs is None):
        return acc
    elif al_truthy(al_at(head(fs), 1)):
        return xan_t15_len_sum(tail(fs), ri, acc)
    else:
        return xan_t15_len_sum(tail(fs), ri, [sym("+"), acc, [sym("if"), [xan_t15_hacc(ri, head(fs)), sym("__xan_r")], 1, 0]])

# `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
# back to the left one (both must have one type), and the result shape must be a declared record shape.
# local
def xan_t15_op_merge(rx, ri, rest, wenv):
    if (not (pairp(rest) and (tail(rest) is None))):
        return xan_t15_bad("Unmodelled record operation: map-merge needs two records")
    else:
        r2 = xan_t15_rw_expr(head(rest), wenv, None)
        if (al_at(r2, 0) is None):
            return r2
        elif (not stringp(al_at(r2, 2))):
            return xan_t15_bad("Unmodelled record operation: map-merge of a record and an unvalidated map")
        else:
            rj = (al_at(al_at(wenv, 1), 1)).get(al_at(r2, 2))
            if (not (al_truthy(al_at(ri, 1)) and al_truthy(al_at(rj, 1)))):
                return xan_t15_bad("Unmodelled record operation: map-merge of an open record")
            else:
                return xan_t15_merge_build(rx, al_at(r2, 1), ri, rj, al_at(wenv, 1))

# Compute the merged shape, look it up among the declared shapes and emit its construction.
# local
def xan_t15_merge_build(ra, rb, ri, rj, rc):
    mf = xan_t15_merge_fields(al_at(ri, 2), al_at(rj, 2), None)
    if stringp(mf):
        return xan_t15_bad(mf)
    else:
        fs = xan_t15_renumber(xan_t15_sort_fields(mf, None), 0, None)
        txt = xan_t15_canon_text(True, fs)
        if (not (txt in al_at(rc, 2))):
            return xan_t15_bad(("Unmodelled record operation: map-merge result shape " + txt + " is not a declared record type"))
        else:
            nm = (al_at(rc, 2)).get(txt)
            return xan_t15_ok([
                sym("let"),
                [[sym("__xan_a"), ra], [sym("__xan_b"), rb]],
                cons(string_to_symbol(("make-" + string_downcase(nm))), xan_t15_merge_args(fs, ri, rj, None))
            ], nm)

# Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string.
# local
def xan_t15_merge_fields(fa, fb, acc):
    if (fa is None):
        return xan_append_fast(reverse(acc), xan_t15_only_fields(fb, None))
    else:
        f = head(fa)
        g = xan_t15_field_of_loop(fb, al_at(f, 0))
        if (g is None):
            return xan_t15_merge_fields(tail(fa), fb, cons(f, acc))
        elif al_truthy(al_at(g, 1)):
            return xan_t15_merge_fields(tail(fa), xan_t15_drop_key(fb, al_at(f, 0)), cons(g, acc))
        elif (not (al_equal(al_at(f, 2), al_at(g, 2)) and al_equal(al_at(f, 5), al_at(g, 5)))):
            return ("Unmodelled record operation: map-merge joins key " + al_at(f, 0) + " at two types")
        else:
            return xan_t15_merge_fields(tail(fa), xan_t15_drop_key(fb, al_at(f, 0)), cons([al_at(f, 0), al_at(f, 1), al_at(f, 2), 0, al_at(f, 4), al_at(f, 5)], acc))

# Copy of a field list.
# local
def xan_t15_only_fields(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xan_t15_only_fields(tail(fs), cons(head(fs), acc))

# A field list without one key.
# local
def xan_t15_drop_key(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return tail(fs)
    else:
        return cons(head(fs), xan_t15_drop_key(tail(fs), k))

# Reassign field indices in key order.
# local
def xan_t15_renumber(fs, i: int, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xan_t15_renumber(tail(fs), al_wrap((i + 1)), cons([al_at(f, 0), al_at(f, 1), al_at(f, 2), i, al_at(f, 4), al_at(f, 5)], acc))

# Constructor arguments of a merge, in the merged struct's field order.
# local
def xan_t15_merge_args(fs, ri, rj, acc):
    if (fs is None):
        return reverse(acc)
    else:
        k = al_at(head(fs), 0)
        fa = xan_t15_field_of(ri, k)
        fb = xan_t15_field_of(rj, k)
        va = (None if (fa is None) else [xan_t15_kacc(ri, fa), sym("__xan_a")])
        vb = (None if (fb is None) else [xan_t15_kacc(rj, fb), sym("__xan_b")])
        ha = (
            al_bool((not (fa is None)))
            if ((fa is None) or al_truthy(al_at(fa, 1)))
            else [xan_t15_hacc(ri, fa), sym("__xan_a")]
        )
        hb = (
            al_bool((not (fb is None)))
            if ((fb is None) or al_truthy(al_at(fb, 1)))
            else [xan_t15_hacc(rj, fb), sym("__xan_b")]
        )
        v = (va if (fb is None) else (vb if (fa is None) else (vb if al_truthy(al_at(fb, 1)) else [sym("if"), hb, vb, va])))
        h = (ha if (fb is None) else (hb if (fa is None) else (True if al_truthy(al_at(fb, 1)) else [sym("if"), [sym("or"), hb, ha], True, None])))
        return xan_t15_merge_args(tail(fs), ri, rj, (cons(v, acc) if al_truthy(al_at(head(fs), 1)) else cons(h, cons(v, acc))))

# Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
# record, its predicates over the field read, guarded by the presence flag for an optional key.
# local
def xan_t15_ref_clauses(head_2, ri, subj, acc):
    return xan_t18_rec_ref_clauses(head_2, ri, subj, acc)

# `requires` clauses for every record parameter with refined fields.
# local
def xan_t15_param_ref_reqs(ps, rc, acc):
    if (not pairp(ps)):
        return acc
    elif (pairp(head(ps)) and
        symbolp(head(head(ps))) and
        pairp(tail(head(ps))) and
        stringp(xan_t15_ty_rec(head(tail(head(ps))), rc))):
        return xan_t15_param_ref_reqs(tail(ps), rc, xan_t15_ref_clauses(sym("requires"), (al_at(rc, 1)).get(xan_t15_ty_rec(head(tail(head(ps))), rc)), head(head(ps)), acc))
    else:
        return xan_t15_param_ref_reqs(tail(ps), rc, acc)

# Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
# local
def xan_t15_split_tail(tail_2):
    has_ret = (
        (pairp(tail(tail_2)) if al_truthy(xan_arrow_sym_p(head(tail_2))) else None)
        if pairp(tail_2)
        else None
    )
    r1 = (tail(tail(tail_2)) if al_truthy(has_ret) else tail_2)
    has_cap = ((pairp(tail(r1)) if al_truthy(xan_cap_form_p(head(r1))) else None) if pairp(r1) else None)
    return cons(
        xan_append_fast(
            ([head(tail_2), head(tail(tail_2))] if al_truthy(has_ret) else None),
            ([head(r1)] if al_truthy(has_cap) else None)
        ),
        (tail(r1) if al_truthy(has_cap) else r1)
    )

# True for a contract clause head.
# local
def xan_t15_contract_p(x) -> bool:
    return (
        pairp(x) and
        al_bool((not (member(head(x), [sym("requires"), sym("ensures"), sym("decreases")]) is None)))
    )

# Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`).
# local
def xan_t15_rw_contracts(xs, wenv, rk, acc):
    if (not (pairp(xs) and al_truthy(xan_t15_contract_p(head(xs))) and pairp(tail(xs)))):
        return [True, reverse(acc), xs]
    else:
        cl = head(xs)
        env2 = (
            xan_t15_wenv(map_put(al_at(wenv, 0), sym("result"), (rk if stringp(rk) else sym("none"))), al_at(wenv, 1), al_at(wenv, 2))
            if al_eq(head(cl), sym("ensures"))
            else wenv
        )
        r = xan_t15_rw_args(tail(cl), env2, None, None)
        if (al_at(r, 0) is None):
            return r
        elif al_truthy(xan_t15_any_rec_k(al_at(r, 2))):
            return xan_t15_bad("Unmodelled record operation: record value as a contract")
        else:
            return xan_t15_rw_contracts(tail(xs), wenv, rk, cons(cons(head(cl), al_at(r, 1)), acc))

# Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
# parameters and of a record return, and keep every record value inside record-typed positions.
def xan_t15_rec_def(f, rc, sigs):
    if (not (al_truthy(xan_proper_list_p(f)) and
        (xan_proper_list_len(f) >= 4) and
        al_truthy(xan_proper_list_p(nth(2, f))))):
        return xan_t15_ok(f, None)
    else:
        ps = nth(2, f)
        sp = xan_t15_split_tail(tail(tail(tail(f))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
            else None
        )
        rk = xan_t15_ty_rec(rt, rc)
        wenv = xan_t15_wenv(xan_t15_bind_params(ps, rc, {}), rc, sigs)
        cr = xan_t15_rw_contracts(tail(sp), wenv, rk, None)
        if (al_at(cr, 0) is None):
            return cr
        else:
            br = xan_t15_rw_tails(al_at(cr, 2), wenv, rk, None, None, None)
            if (al_at(br, 0) is None):
                return br
            elif (al_truthy(xan_t15_reck_p(al_at(br, 2))) and (not al_equal(al_at(br, 2), rk))):
                return xan_t15_bad(("Unmodelled record operation: record value returned by " + format_sexp(head(tail(f)))))
            elif (stringp(rk) and al_eq(al_at(br, 2), sym("clo"))):
                return xan_t15_bad(("Unmodelled record operation: record obtained from a closure result returned by " + format_sexp(head(tail(f)))))
            else:
                extra = xan_t15_param_ref_reqs(ps, rc, (
                    xan_t15_ref_clauses(sym("ensures"), (al_at(rc, 1)).get(rk), sym("result"), None)
                    if stringp(rk)
                    else None
                ))
                return xan_t15_ok(xan_append_fast(
                    [head(f), head(tail(f)), ps],
                    xan_append_fast(
                        head(sp),
                        xan_append_fast(reverse(extra), xan_append_fast(al_at(cr, 1), al_at(br, 1)))
                    )
                ), None)

# Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
# local
def xan_t15_param_ty(p):
    if (pairp(p) and pairp(tail(p))):
        return head(tail(p))
    else:
        return None

# Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
# local
def xan_t15_param_tys(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif al_truthy(xan_t15_is(head(ps), "&rest")):
        return reverse(cons(sym("&rest"), acc))
    else:
        return xan_t15_param_tys(tail(ps), cons(xan_t15_param_ty(head(ps)), acc))

# Signatures of a struct declaration's constructor, accessors and functional updaters.
# local
def xan_t15_struct_sigs(nm, fields, sigs):
    ns = string_downcase(str(nm))
    ftys = xan_t15_field_tys(fields, None)
    return xan_t15_struct_acc_sigs(ns, nm, fields, map_put(sigs, ("make-" + ns), [ftys, nm]))

# Field types of struct field specs.
# local
def xan_t15_field_tys(fs, acc):
    if (not pairp(fs)):
        return reverse(acc)
    elif (pairp(head(fs)) and pairp(tail(head(fs)))):
        return xan_t15_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    else:
        return xan_t15_field_tys(tail(fs), cons(None, acc))

# Accessor and updater signatures of each struct field.
# local
def xan_t15_struct_acc_sigs(ns: str, nm, fields, sigs):
    if (not pairp(fields)):
        return sigs
    elif (pairp(head(fields)) and symbolp(head(head(fields))) and pairp(tail(head(fields)))):
        fnm = string_downcase(str(head(head(fields))))
        fty = head(tail(head(fields)))
        return xan_t15_struct_acc_sigs(ns, nm, tail(fields), map_put(map_put(sigs, (ns + "-" + fnm), [[nm], fty]), (ns + "-with-" + fnm), [[nm, fty], nm]))
    else:
        return xan_t15_struct_acc_sigs(ns, nm, tail(fields), sigs)

# Signatures of every top-level def and struct (records already rewritten to their structs).
# local
def xan_t15_collect_sigs(forms, sigs):
    if (forms is None):
        return sigs
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xan_def_head_p(head(f))) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_proper_list_p(nth(2, f)))):
            hdr = head(tail(f))
            nm = (head(hdr) if pairp(hdr) else hdr)
            sp = xan_t15_split_tail(tail(tail(tail(f))))
            rt = (
                head(tail(head(sp)))
                if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
                else None
            )
            return xan_t15_collect_sigs(tail(forms), (
                map_put(sigs, string_downcase(str(nm)), [xan_t15_param_tys(nth(2, f), None), rt])
                if symbolp(nm)
                else sigs
            ))
        elif (pairp(f) and
            al_truthy(member(head(f), [sym("struct"), sym("defstruct")])) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xan_t15_collect_sigs(tail(forms), xan_t15_struct_sigs(head(tail(f)), tail(tail(f)), sigs))
        else:
            return xan_t15_collect_sigs(tail(forms), sigs)

# Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone.
# local
def xan_t15_rec_members(ms, rc, sigs, acc):
    if (not pairp(ms)):
        return [True, reverse(acc), None]
    else:
        m = head(ms)
        if (pairp(m) and al_truthy(xan_def_head_p(head(m)))):
            r = xan_t15_rec_def(m, rc, sigs)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_rec_members(tail(ms), rc, sigs, cons(al_at(r, 1), acc))
        else:
            return xan_t15_rec_members(tail(ms), rc, sigs, cons(m, acc))

# Rewrite every def of a program, impl members and trait default methods included.
# local
def xan_t15_rec_forms(forms, rc, sigs, acc):
    if (forms is None):
        return [True, reverse(acc), None]
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_def_head_p(head(f)))):
            r = xan_t15_rec_def(f, rc, sigs)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_rec_forms(tail(forms), rc, sigs, cons(al_at(r, 1), acc))
        elif (pairp(f) and al_truthy(member(head(f), [sym("impl"), sym("trait")])) and pairp(tail(f))):
            skip = (
                3
                if (al_eq(head(f), sym("impl")) and
                    pairp(tail(tail(f))) and
                    pairp(nth(2, f)) and
                    (not al_truthy(xan_def_head_p(head(nth(2, f))))) and
                    (not al_truthy(xan_t15_kw_p(head(nth(2, f))))))
                else 2
            )
            r = xan_t15_rec_members(xan_t15_dropn(f, skip), rc, sigs, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_rec_forms(tail(forms), rc, sigs, cons(xan_append_fast(xan_t15_taken(f, skip), al_at(r, 1)), acc))
        else:
            return xan_t15_rec_forms(tail(forms), rc, sigs, cons(f, acc))

# First `n` elements of a list.
def xan_t15_taken(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return None
    else:
        return cons(head(xs), xan_t15_taken(tail(xs), al_wrap((n - 1))))

# The list after its first `n` elements.
def xan_t15_dropn(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return xs
    else:
        return xan_t15_dropn(tail(xs), al_wrap((n - 1)))

# A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7).
# local
def xan_t15_struct_ref_rec(forms, rc):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_truthy(member(head(head(forms)), [sym("struct"), sym("defstruct"), sym("data")]))):
        bad = xan_t15_ref_rec_in(tail(tail(head(forms))), rc)
        if (bad is None):
            return xan_t15_struct_ref_rec(tail(forms), rc)
        else:
            return bad
    else:
        return xan_t15_struct_ref_rec(tail(forms), rc)

# First record struct name with refined fields mentioned in a declaration body.
# local
def xan_t15_ref_rec_in(stk, rc):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xan_t15_ref_rec_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rc)
    elif (stringp(xan_t15_ty_rec(head(stk), rc)) and
        al_truthy(xan_t15_has_preds(al_at((al_at(rc, 1)).get(xan_t15_ty_rec(head(stk), rc)), 2)))):
        return str(head(stk))
    else:
        return xan_t15_ref_rec_in(tail(stk), rc)

# True when a field list carries any refinement predicate.
# local
def xan_t15_has_preds(fs) -> bool:
    if (fs is None):
        return None
    elif (not (al_at(head(fs), 5) is None)):
        return True
    else:
        return xan_t15_has_preds(tail(fs))

# True when a program mentions a record type at all (a record form or a record alias), so other programs take the
# untouched fast path.
# local
def xan_t15_records_present_p(forms) -> bool:
    return xan_t15_find_rec_form(xan_t15_strip_quotes(forms))

# A program with quoted data removed (quoted lists are values, never types).
# local
def xan_t15_strip_quotes(e):
    if (not pairp(e)):
        return e
    elif al_eq(head(e), sym("quote")):
        return None
    else:
        return cons(xan_t15_strip_quotes(head(e)), xan_t15_strip_quotes(tail(e)))

# True when the program defines a function named `record`, whose calls a type rewrite could not tell apart.
# local
def xan_t15_defines_record_p(forms) -> bool:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        al_truthy(xan_t15_is((head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms)))), "record"))):
        return True
    else:
        return xan_t15_defines_record_p(tail(forms))

# Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
# it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
def xan_t15_records(forms):
    if (not al_truthy(xan_t15_records_present_p(forms))):
        return cons(True, forms)
    elif (not (xan_t15_find_sym([forms], "__xan_") is None)):
        return cons(
            None,
            ("Reserved verifier name is not allowed in source: " + str(xan_t15_find_sym([forms], "__xan_")))
        )
    elif al_truthy(xan_t15_defines_record_p(forms)):
        return cons(None, "Unmodelled record operation: a function named record shadows the record type head")
    elif (not (xan_t15_generic_rec_alias(forms) is None)):
        return cons(
            None,
            ("Unmodelled record operation: generic record alias " + str(xan_t15_generic_rec_alias(forms)))
        )
    else:
        aliases = xan_t15_collect_aliases(forms, {})
        ra = xan_t15_reg_aliases(map_keys(aliases), xan_t15_rctx({}, {}, {}, {}, aliases, None))
        if (al_at(ra, 0) is None):
            return cons(None, al_at(ra, 1))
        else:
            tr = xan_t15_rw_types(forms, al_at(ra, 2))
            if (al_at(tr, 0) is None):
                return cons(None, al_at(tr, 1))
            else:
                rc = al_at(tr, 2)
                bad = xan_t15_struct_ref_rec(al_at(tr, 1), rc)
                if (not (bad is None)):
                    return cons(None, ("Unmodelled record operation: refined record fields inside struct field type " + bad))
                else:
                    wr = xan_t15_rec_forms(al_at(tr, 1), rc, xan_t15_collect_sigs(al_at(tr, 1), {}), None)
                    if (al_at(wr, 0) is None):
                        return cons(None, al_at(wr, 1))
                    else:
                        return cons(True, xan_append_fast(xan_t15_struct_decls(rc), al_at(wr, 1)))

# First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
# local
def xan_t15_space_in(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xan_t15_space_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy(xan_t15_space_sym_p(head(stk))):
        return head(stk)
    else:
        return xan_t15_space_in(tail(stk))

# Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
# associated type names included.
# local
def xan_t15_space_decls(forms):
    if (forms is None):
        return None
    elif (not (pairp(head(forms)) and pairp(tail(head(forms))))):
        return xan_t15_space_decls(tail(forms))
    else:
        f = head(forms)
        hit = (xan_t15_space_in([head(tail(f))]) if al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")])) else (xan_t15_space_in([head(tail(f)), xan_t15_assoc_names(tail(tail(f)))]) if al_eq(head(f), sym("trait")) else (xan_t15_space_in([head(tail(f)), (nth(2, f) if pairp(tail(tail(f))) else None)]) if al_eq(head(f), sym("impl")) else ((xan_t15_space_in([tail(head(tail(f)))]) if pairp(head(tail(f))) else None) if al_truthy(xan_def_head_p(head(f))) else None))))
        if (hit is None):
            return xan_t15_space_decls(tail(forms))
        else:
            return hit

# Associated type names declared in a trait body.
# local
def xan_t15_assoc_names(ms):
    if (not pairp(ms)):
        return None
    elif (pairp(head(ms)) and al_truthy(xan_t15_is(head(head(ms)), ":type")) and pairp(tail(head(ms)))):
        return cons(head(tail(head(ms))), xan_t15_assoc_names(tail(ms)))
    else:
        return xan_t15_assoc_names(tail(ms))

# Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
# for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
def xan_t15_rec_impl_err(forms):
    if (not pairp(forms)):
        return None
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("impl")) and pairp(tail(head(forms)))):
        f = head(forms)
        hdr = (nth(2, f) if al_truthy(xan_t15_pimpl_p(f)) else head(tail(f)))
        if (pairp(hdr) and al_truthy(xan_t15_rec_target_p(tail(hdr)))):
            return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
        else:
            return xan_t15_rec_impl_err(tail(forms))
    else:
        return xan_t15_rec_impl_err(tail(forms))

# True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
# local
def xan_t15_rec_target_p(ts) -> bool:
    if (not pairp(ts)):
        return None
    elif al_truthy(xan_t15_rec_form_p(head(ts))):
        return True
    else:
        return xan_t15_rec_target_p(tail(ts))

# Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
# monomorphic defs), then records.
def xan_t15_desugar(forms):
    sp = xan_t15_space_decls(forms)
    rs = xan_t15_find_sym([forms], "__xt15_")
    if (not (sp is None)):
        return xan_t15_space_err(sp)
    elif (not (rs is None)):
        return cons(None, ("Trait error: symbol " + str(rs) + " uses the reserved __xt15_ namespace"))
    elif (not (xan_t15_rec_impl_err(forms) is None)):
        return cons(None, xan_t15_rec_impl_err(forms))
    else:
        return xan_let_ok(tf(xan_t15_traits(forms))(), xan_t15_records(tf))

# Canonical key of a type expression (the reader already case-folds symbols).
# local
def xan_t15_tkey(ty) -> str:
    return format_sexp(ty)

# Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
# `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
# `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
# to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
# `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
# local
def xan_t15_gt(traits, mmap, insts, pimpls, gens, legacy, assocs, sigs):
    return [traits, mmap, insts, pimpls, gens, legacy, assocs, sigs]

# Header type parameters of a trait form, or nil.
# local
def xan_t15_trait_tps(f):
    if (pairp(tail(f)) and pairp(head(tail(f))) and al_truthy(xan_proper_list_p(head(tail(f))))):
        return tail(head(tail(f)))
    else:
        return None

# True when a trait body declares an associated type.
# local
def xan_t15_has_assoc_p(ms) -> bool:
    if (not pairp(ms)):
        return None
    elif (pairp(head(ms)) and al_truthy(xan_t15_is(head(head(ms)), ":type"))):
        return True
    else:
        return xan_t15_has_assoc_p(tail(ms))

# A Wave-T15 trait: two or more parameters, or associated types.
def xan_t15_trait_p(f) -> bool:
    return (
        (
            (
                (
                    True
                    if (xan_proper_list_len(xan_t15_trait_tps(f)) >= 2)
                    else xan_t15_has_assoc_p(tail(tail(f)))
                )
                if al_truthy(xan_proper_list_p(f))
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
def xan_t15_where_hdr_p(hdr) -> bool:
    return (
        (
            al_bool((not (member(sym(":where"), tail(hdr)) is None)))
            if al_truthy(xan_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# Program-level presence test for the trait pass.
# local
def xan_t15_traits_present_p(forms) -> bool:
    if (forms is None):
        return None
    elif al_truthy(xan_t15_trait_p(head(forms))):
        return True
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        al_truthy(xan_t15_where_hdr_p(head(tail(head(forms)))))):
        return True
    else:
        return xan_t15_traits_present_p(tail(forms))

# Shared parameterized-impl rule (design 2.2).
def xan_t15_pimpl_p(f) -> bool:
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
                                                al_bool((not al_truthy(xan_def_head_p(head(y))))) and
                                                al_bool((not al_truthy(xan_t15_kw_p(head(y)))))
                                            )
                                        )
                                    )
                                    if al_truthy(xan_proper_list_p(y))
                                    else None
                                )
                                if pairp(y)
                                else None
                            )
                    )(nth(2, f))
                    if (xan_proper_list_len(f) >= 3)
                    else None
                )
                if al_truthy(xan_proper_list_p(f))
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
def xan_t15_chk_tvars(xs, seen: dict[str, bool], what: str):
    if (xs is None):
        return cons(True, None)
    elif (not (symbolp(head(xs)) and (not (head(xs) is None)))):
        return cons(None, ("Type error: malformed type parameter in " + what))
    elif al_truthy(xan_t15_space_sym_p(head(xs))):
        return xan_t15_space_err(head(xs))
    elif al_truthy(xan_t15_kw_p(head(xs))):
        return cons(None, ("Type error: keyword " + str(head(xs)) + " is not a type parameter"))
    elif (str(head(xs)) in seen):
        return cons(None, ("Trait error: " + what + " declares type parameter " + str(head(xs)) + " twice"))
    else:
        return xan_t15_chk_tvars(tail(xs), map_put(seen, str(head(xs)), True), what)

# True when a symbol occurs in a type outside every projection argument.
# local
def xan_t15_mentions_p(ty, v: str, assocs) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_equal(str(ty), v)
    elif (not pairp(ty)):
        return None
    elif (symbolp(head(ty)) and (str(head(ty)) in assocs)):
        return None
    else:
        return xan_t15_mentions_list_p(tail(ty), v, assocs)

# xan-t15-mentions-p over a list of types.
# local
def xan_t15_mentions_list_p(xs, v: str, assocs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t15_mentions_p(head(xs), v, assocs)):
        return True
    else:
        return xan_t15_mentions_list_p(tail(xs), v, assocs)

# Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
# `#(name params ret tail default)`.
# local
def xan_t15_parse_method(m):
    is_def = xan_def_head_p(head(m))
    nm = (head(tail(m)) if al_truthy(is_def) else head(m))
    ps = (nth(2, m) if al_truthy(is_def) else head(tail(m)))
    rest = (tail(tail(tail(m))) if al_truthy(is_def) else tail(tail(m)))
    rt = (
        head(tail(rest))
        if (pairp(rest) and al_truthy(xan_arrow_sym_p(head(rest))) and pairp(tail(rest)))
        else None
    )
    return [string_downcase(str(nm)), ps, rt, rest, (m if al_truthy(is_def) else None)]

# Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
# supertrait index maps.
# local
def xan_t15_add_trait(f, gt):
    nm = string_downcase(str(head(head(tail(f)))))
    tps = xan_t15_trait_tps(f)
    return xan_let_ok(
        (_n(
            (
                xan_t15_space_err(head(head(tail(f))))
                if al_truthy(xan_t15_space_sym_p(head(head(tail(f)))))
                else cons(True, None)
            )
        ))(
            _p_2(xan_t15_chk_tvars(tps, {}, ("trait " + nm))),
            body(xan_t15_trait_body(tail(tail(f)), {}, None, None, None))
        ),
        (
            lambda assocs, methods, supers:
                xan_let_ok(
                    (_m(xan_t15_chk_methods(methods, tps, assocs, nm)))(
                        _s(xan_t15_chk_supers(supers, tps, nm)),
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
                            )(xan_t15_name_clash(xan_t15_mnames(methods, None), al_at(gt, 1)), xan_t15_name_clash(map_keys(assocs), al_at(gt, 6)))
                        )
                    ),
                    cons(
                        True,
                        xan_t15_gt(map_put(al_at(gt, 0), nm, [nm, xan_t15_strs(tps), assocs, methods, supers]), xan_t15_reg_methods(methods, nm, al_at(gt, 1)), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), xan_t15_reg_assocs(map_keys(assocs), nm, al_at(gt, 6)), al_at(gt, 7))
                    )
                )
        )(al_at(body, 0), al_at(body, 1), al_at(body, 2))
    )

# Names of a symbol list as strings.
# local
def xan_t15_strs(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(str(head(xs)), xan_t15_strs(tail(xs)))

# Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
# local
def xan_t15_trait_body(ms, assocs, methods, supers, err):
    if (not pairp(ms)):
        return cons(True, [assocs, reverse(methods), supers])
    elif al_truthy(xan_t15_is(head(ms), ":super")):
        if (not pairp(tail(ms))):
            return cons(None, "Trait error: :super needs a supertrait")
        else:
            return xan_t15_trait_body(tail(tail(ms)), assocs, methods, xan_t15_super_list(head(tail(ms))), err)
    elif (pairp(head(ms)) and al_truthy(xan_t15_is(head(head(ms)), ":type"))):
        d = head(ms)
        if (not (pairp(tail(d)) and symbolp(head(tail(d))) and (not (head(tail(d)) is None)))):
            return cons(None, "Trait error: malformed associated type")
        elif al_truthy(xan_t15_space_sym_p(head(tail(d)))):
            return xan_t15_space_err(head(tail(d)))
        elif (str(head(tail(d))) in assocs):
            return cons(None, ("Trait error: associated type " + str(head(tail(d))) + " declared twice"))
        else:
            return xan_t15_trait_body(tail(ms), map_put(assocs, str(head(tail(d))), xan_t15_strs(tail(tail(d)))), methods, supers, err)
    elif (pairp(head(ms)) and symbolp(head(head(ms))) and al_truthy(xan_proper_list_p(head(ms)))):
        return xan_t15_trait_body(tail(ms), assocs, cons(xan_t15_parse_method(head(ms)), methods), supers, err)
    else:
        return cons(None, "Trait error: malformed trait entry")

# Normalize a `:super` spec to a list of `(Super tp ...)` forms.
# local
def xan_t15_super_list(sv):
    if (pairp(sv) and pairp(head(sv))):
        return sv
    elif pairp(sv):
        return [sv]
    else:
        return [[sv]]

# Every method mentions every trait parameter outside projections and carries a non-reserved name.
# local
def xan_t15_chk_methods(ms, tps, assocs, tn: str):
    if (ms is None):
        return cons(True, None)
    elif al_truthy(xan_t9c_reserved_name_p(string_to_symbol(al_at(head(ms), 0)))):
        return cons(None, ("Trait error: method name " + al_at(head(ms), 0) + " is reserved"))
    else:
        miss = xan_t15_first_unmentioned(tps, head(ms), assocs)
        if (miss is None):
            return xan_t15_chk_methods(tail(ms), tps, assocs, tn)
        else:
            return cons(
                None,
                ("Trait error: method " + al_at(head(ms), 0) + " of trait " + tn + " does not mention type parameter " + miss)
            )

# First trait parameter a method's signature never mentions.
# local
def xan_t15_first_unmentioned(tps, m, assocs):
    if (tps is None):
        return None
    elif (al_truthy(xan_t15_mentions_list_p(xan_t15_param_tys(al_at(m, 1), None), str(head(tps)), assocs)) or
        al_truthy(xan_t15_mentions_p(al_at(m, 2), str(head(tps)), assocs))):
        return xan_t15_first_unmentioned(tail(tps), m, assocs)
    else:
        return str(head(tps))

# Every supertrait argument is one of the declaring trait's parameters.
# local
def xan_t15_chk_supers(ss, tps, tn: str):
    if (ss is None):
        return cons(True, None)
    elif (not (pairp(head(ss)) and symbolp(head(head(ss))) and al_truthy(xan_t15_all_in(tail(head(ss)), tps)))):
        return cons(None, ("Trait error: malformed supertrait of " + tn))
    else:
        return xan_t15_chk_supers(tail(ss), tps, tn)

# True when every element of `xs` is a member of `ys`.
# local
def xan_t15_all_in(xs, ys) -> bool:
    if (xs is None):
        return True
    elif al_truthy(member(head(xs), ys)):
        return xan_t15_all_in(tail(xs), ys)
    else:
        return None

# Register a trait's method names.
# local
def xan_t15_reg_methods(ms, tn: str, mmap):
    if (ms is None):
        return mmap
    else:
        return xan_t15_reg_methods(tail(ms), tn, map_put(mmap, al_at(head(ms), 0), tn))

# First name already registered by another trait (methods and associated types share one namespace per kind).
# local
def xan_t15_name_clash(names, m: dict[str, str]):
    if (names is None):
        return None
    elif (head(names) in m):
        return head(names)
    else:
        return xan_t15_name_clash(tail(names), m)

# Method names of a method record list.
# local
def xan_t15_mnames(ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xan_t15_mnames(tail(ms), cons(al_at(head(ms), 0), acc))

# Register a trait's associated type names.
# local
def xan_t15_reg_assocs(ks, tn: str, amap):
    if (ks is None):
        return amap
    else:
        return xan_t15_reg_assocs(tail(ks), tn, map_put(amap, head(ks), tn))

# Substitute type variables (a string-keyed map to types) in a type.
def xan_t15_tsubst(ty, bm):
    if (symbolp(ty) and (not (ty is None)) and (str(ty) in bm)):
        return bm.get(str(ty))
    elif (not pairp(ty)):
        return ty
    elif al_eq(head(ty), sym("quote")):
        return ty
    else:
        return cons(xan_t15_tsubst(head(ty), bm), xan_t15_tsubst_list(tail(ty), bm))

# xan-t15-tsubst over a list.
# local
def xan_t15_tsubst_list(xs, bm):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t15_tsubst(head(xs), bm), xan_t15_tsubst_list(tail(xs), bm))

# An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
# local
def xan_t15_wild_p(aty) -> bool:
    return (True if (aty is None) else al_or(xan_t15_is(aty, "any"), lambda: al_eq(aty, 0)))

# Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
# constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
def xan_t15_match(pty, aty, vars, bm, assocs):
    if al_truthy(xan_t15_wild_p(aty)):
        return cons(True, bm)
    elif (symbolp(pty) and (not (pty is None)) and al_truthy(member(str(pty), vars))):
        if (not (str(pty) in bm)):
            return cons(True, map_put(bm, str(pty), aty))
        elif al_equal(xan_t15_tkey(bm.get(str(pty))), xan_t15_tkey(aty)):
            return cons(True, bm)
        else:
            return cons(None, bm)
    elif (pairp(pty) and symbolp(head(pty)) and (str(head(pty)) in assocs)):
        return cons(True, bm)
    elif (symbolp(pty) and (not (pty is None)) and (str(pty) in assocs)):
        return cons(True, bm)
    elif (not pairp(pty)):
        return cons(al_equal(xan_t15_tkey(pty), xan_t15_tkey(aty)), bm)
    elif (symbolp(aty) and al_truthy(xan_t15_is(aty, string_downcase(str(head(pty)))))):
        return cons(True, bm)
    elif (not (pairp(aty) and
        al_truthy(xan_proper_list_p(aty)) and
        al_eq(head(aty), head(pty)) and
        al_num_eq(xan_proper_list_len(aty), xan_proper_list_len(pty)))):
        return cons(None, bm)
    else:
        return xan_t15_match_list(tail(pty), tail(aty), vars, bm, assocs)

# xan-t15-match over two equal-length lists.
# local
def xan_t15_match_list(ps, as_, vars, bm, assocs):
    if (not pairp(ps)):
        return cons(True, bm)
    else:
        r = xan_t15_match(head(ps), head(as_), vars, bm, assocs)
        if (head(r) is None):
            return r
        else:
            return xan_t15_match_list(tail(ps), tail(as_), vars, tail(r), assocs)

# Most normalization steps one top-level form may spend (design 2.6 step 7).
# local
def xan_t15_budget():
    return 4096

# Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
# Unresolvable projections fail closed; the step budget bounds cyclic bindings.
def xan_t15_norm(ty, gt, fuel: int):
    if (fuel <= 0):
        return cons(None, "Type error: trait resolution exceeded its work budget")
    elif (not pairp(ty)):
        return cons(True, ty)
    elif al_eq(head(ty), sym("quote")):
        return cons(True, ty)
    else:
        args = xan_t15_norm_list(tail(ty), gt, al_wrap((fuel - 1)), None)
        if (head(args) is None):
            return args
        elif (symbolp(head(ty)) and (str(head(ty)) in al_at(gt, 6))):
            b = xan_t15_proj_binding(str(head(ty)), tail(args), gt)
            if (head(b) is None):
                return b
            else:
                return xan_t15_norm(tail(b), gt, al_wrap((fuel - 8)))
        else:
            return cons(True, cons(head(ty), tail(args)))

# xan-t15-norm over a list of types.
# local
def xan_t15_norm_list(xs, gt, fuel: int, acc):
    if (not pairp(xs)):
        return cons(True, reverse(acc))
    else:
        r = xan_t15_norm(head(xs), gt, fuel)
        if (head(r) is None):
            return r
        else:
            return xan_t15_norm_list(tail(xs), gt, fuel, cons(tail(r), acc))

# The binding of associated type `a` at a concrete tuple, through the instance table.
# local
def xan_t15_proj_binding(a: str, tuple_2, gt):
    tn = (al_at(gt, 6)).get(a)
    inst = xan_t15_find_inst(tn, tuple_2, gt)
    if (inst is None):
        return cons(None, ("Type error: projection (" + a + " " + xan_t15_tuple_text(tuple_2) + ") has no impl"))
    else:
        return cons(True, al_map_get_or(al_at(inst, 3), a, None))

# Space-separated type keys of a tuple.
# local
def xan_t15_tuple_text(tuple_2) -> str:
    if (tuple_2 is None):
        return ""
    elif (tail(tuple_2) is None):
        return xan_t15_tkey(head(tuple_2))
    else:
        return (xan_t15_tkey(head(tuple_2)) + " " + xan_t15_tuple_text(tail(tuple_2)))

# Instance of trait `tn` at an exact tuple, or nil.
def xan_t15_find_inst(tn: str, tuple_2, gt):
    return xan_t15_find_inst_loop(al_map_get_or(al_at(gt, 2), tn, None), xan_t15_tkey(tuple_2))

# Loop of xan-t15-find-inst.
# local
def xan_t15_find_inst_loop(is_, k: str):
    if (is_ is None):
        return None
    elif al_equal(xan_t15_tkey(al_at(head(is_), 1)), k):
        return head(is_)
    else:
        return xan_t15_find_inst_loop(tail(is_), k)

# Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
# local
def xan_t15_impl_members(ms, defs, binds, tn: str):
    if (not pairp(ms)):
        return cons(True, [defs, binds])
    elif (pairp(head(ms)) and
        al_truthy(xan_def_head_p(head(head(ms)))) and
        pairp(tail(head(ms))) and
        symbolp(head(tail(head(ms))))):
        mn = string_downcase(str(head(tail(head(ms)))))
        if (mn in defs):
            return cons(None, ("Impl error: method " + mn + " defined twice in an impl of " + tn))
        else:
            return xan_t15_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
    elif (pairp(head(ms)) and
        al_truthy(xan_t15_is(head(head(ms)), ":type")) and
        al_num_eq(xan_proper_list_len(head(ms)), 3) and
        symbolp(head(tail(head(ms))))):
        an = str(head(tail(head(ms))))
        if (an in binds):
            return cons(None, ("Impl error: associated type " + an + " bound twice in an impl of " + tn))
        else:
            return xan_t15_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
    else:
        return cons(None, ("Impl error: malformed impl member in an impl of " + tn))

# Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
# local
def xan_t15_chk_impl(tr, defs, binds, what: str):
    missing = xan_t15_missing_method(al_at(tr, 3), defs)
    unknown = xan_t15_unknown_key(map_keys(defs), xan_t15_method_names(al_at(tr, 3), {}))
    unbound = xan_t15_unknown_key(map_keys(al_at(tr, 2)), binds)
    stray = xan_t15_unknown_key(map_keys(binds), al_at(tr, 2))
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
def xan_t15_missing_method(ms, defs):
    if (ms is None):
        return None
    elif ((al_at(head(ms), 0) in defs) or (not (al_at(head(ms), 4) is None))):
        return xan_t15_missing_method(tail(ms), defs)
    else:
        return al_at(head(ms), 0)

# Method names as a set.
# local
def xan_t15_method_names(ms, acc):
    if (ms is None):
        return acc
    else:
        return xan_t15_method_names(tail(ms), map_put(acc, al_at(head(ms), 0), True))

# First key absent from a map.
# local
def xan_t15_unknown_key(ks, m):
    if (ks is None):
        return None
    elif (head(ks) in m):
        return xan_t15_unknown_key(tail(ks), m)
    else:
        return head(ks)

# An impl target: a non-space type name or a symbol-headed type, never a structural record.
# local
def xan_t15_target_bad(ts):
    if (not pairp(ts)):
        return None
    elif al_truthy(xan_t15_space_sym_p(head(ts))):
        return ("Type error: type name |" + str(head(ts)) + "| is reserved: names may not start with a space")
    elif al_truthy(xan_t15_rec_form_p(head(ts))):
        return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
    elif (not ((symbolp(head(ts)) and (not (head(ts) is None)) and (not al_truthy(xan_t15_kw_p(head(ts))))) or
        (pairp(head(ts)) and al_truthy(xan_proper_list_p(head(ts))) and symbolp(head(head(ts)))))):
        return "Impl error: malformed impl target"
    else:
        return xan_t15_target_bad(tail(ts))

# Collect one concrete impl of a Wave-T15 trait as an instance.
# local
def xan_t15_add_cimpl(f, gt):
    tn = string_downcase(str(head(head(tail(f)))))
    tr = (al_at(gt, 0)).get(tn)
    tuple_2 = tail(head(tail(f)))
    if (not al_num_eq(xan_proper_list_len(tuple_2), xan_proper_list_len(al_at(tr, 1)))):
        return cons(
            None,
            ("Type error: trait " + tn + " expects " + str(xan_proper_list_len(al_at(tr, 1))) + " type arguments, got " + str(xan_proper_list_len(tuple_2)))
        )
    elif (not (xan_t15_target_bad(tuple_2) is None)):
        return cons(None, xan_t15_target_bad(tuple_2))
    else:
        return xan_let_ok(
            (mb(xan_t15_impl_members(tail(tail(f)), {}, {}, tn)))(_c(xan_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(tuple_2)))),
            cons(
                True,
                xan_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), tn, xan_append_fast(
                    al_map_get_or(al_at(gt, 2), tn, None),
                    [[tn, tuple_2, al_at(mb, 0), al_at(mb, 1), sym("concrete")]]
                )), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )

# Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
# local
def xan_t15_pdecls(ds, acc):
    if (not pairp(ds)):
        return reverse(acc)
    elif pairp(head(ds)):
        return xan_t15_pdecls(tail(ds), cons(xan_t15_strs(head(ds)), acc))
    else:
        return xan_t15_pdecls(tail(ds), cons([str(head(ds))], acc))

# Every impl variable occurring in a pattern list, in order (so repeats are visible).
# local
def xan_t15_pat_vars(ps, vars, acc):
    if (not pairp(ps)):
        return acc
    elif (symbolp(head(ps)) and (not (head(ps) is None)) and al_truthy(member(str(head(ps)), vars))):
        return xan_t15_pat_vars(tail(ps), vars, cons(str(head(ps)), acc))
    elif pairp(head(ps)):
        return xan_t15_pat_vars(tail(ps), vars, xan_t15_pat_vars(tail(head(ps)), vars, acc))
    else:
        return xan_t15_pat_vars(tail(ps), vars, acc)

# First repeated element of a list.
# local
def xan_t15_first_dup(xs, seen: dict[str, bool]):
    if (xs is None):
        return None
    elif (head(xs) in seen):
        return head(xs)
    else:
        return xan_t15_first_dup(tail(xs), map_put(seen, head(xs), True))

# True when some pattern position is not a bare impl variable.
# local
def xan_t15_anchored_p(ps, vars) -> bool:
    if (not pairp(ps)):
        return None
    elif (symbolp(head(ps)) and al_truthy(member(str(head(ps)), vars))):
        return xan_t15_anchored_p(tail(ps), vars)
    else:
        return True

# Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
# local
def xan_t15_add_pimpl(f, gt):
    head_2 = nth(2, f)
    tn = string_downcase(str(head(head_2)))
    tr = (al_at(gt, 0)).get(tn)
    decls = xan_t15_pdecls(head(tail(f)), None)
    vars = xan_t15_map_car(decls)
    pats = tail(head_2)
    return xan_let_ok(
        (_v(xan_t15_chk_tvars(xan_t15_syms(vars), {}, ("an impl of " + tn))))(mb(xan_t15_impl_members(xan_t15_dropn(f, 3), {}, {}, tn))),
        (cons(
            None,
            ("Type error: trait " + tn + " expects " + str(xan_proper_list_len(al_at(tr, 1))) + " type arguments, got " + str(xan_proper_list_len(pats)))
        ) if (not al_num_eq(xan_proper_list_len(pats), xan_proper_list_len(al_at(tr, 1)))) else (cons(None, xan_t15_target_bad(pats)) if (not (xan_t15_target_bad(pats) is None)) else (cons(
            None,
            ("Impl error: impl variable " + xan_t15_first_dup(xan_t15_pat_vars(pats, vars, None), {}) + " occurs twice in the target of trait " + tn)
        ) if (not (xan_t15_first_dup(xan_t15_pat_vars(pats, vars, None), {}) is None)) else (cons(None, ("Impl error: impl of " + tn + " must anchor at least one position")) if (not al_truthy(xan_t15_anchored_p(pats, vars))) else xan_let_ok(
            (_c(xan_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(pats))))(),
            cons(
                True,
                xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), map_put(al_at(gt, 3), tn, cons([tn, decls, pats, al_at(mb, 0), al_at(mb, 1)], al_map_get_or(al_at(gt, 3), tn, None))), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )))))
    )

# First elements of a list of lists.
# local
def xan_t15_map_car(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(head(head(xs)), xan_t15_map_car(tail(xs)))

# Strings as symbols.
# local
def xan_t15_syms(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(string_to_symbol(head(xs)), xan_t15_syms(tail(xs)))

# Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
# local
def xan_t15_pimpl_try(pi, tuple_2, gt):
    vars = xan_t15_map_car(al_at(pi, 1))
    m = xan_t15_match_list(al_at(pi, 2), tuple_2, vars, {}, {})
    if ((head(m) is None) or
        (not al_truthy(xan_t15_all_bound(vars, tail(m)))) or
        (not al_truthy(xan_t15_bounds_ok(al_at(pi, 1), tail(m), gt)))):
        return None
    else:
        return [
            al_at(pi, 0),
            tuple_2,
            xan_t15_subst_defs(map_keys(al_at(pi, 3)), al_at(pi, 3), tail(m), {}),
            xan_t15_subst_binds(map_keys(al_at(pi, 4)), al_at(pi, 4), tail(m), {}),
            sym("param")
        ]

# True when every variable is bound.
# local
def xan_t15_all_bound(vars, bm) -> bool:
    if (vars is None):
        return True
    elif (head(vars) in bm):
        return xan_t15_all_bound(tail(vars), bm)
    else:
        return None

# Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
# local
def xan_t15_bounds_ok(decls, bm, gt) -> bool:
    if (decls is None):
        return True
    elif al_truthy(xan_t15_has_all(tail(head(decls)), bm.get(head(head(decls))), gt)):
        return xan_t15_bounds_ok(tail(decls), bm, gt)
    else:
        return None

# True when a type implements every listed single-parameter trait.
# local
def xan_t15_has_all(trs, ty, gt) -> bool:
    if (trs is None):
        return True
    elif al_truthy(xan_t15_has_impl1(head(trs), ty, gt)):
        return xan_t15_has_all(tail(trs), ty, gt)
    else:
        return None

# True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
# parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
def xan_t15_has_impl1(tn: str, ty, gt) -> bool:
    return (
        al_bool((not (member(xan_t15_tkey(ty), al_map_get_or(al_at(gt, 5), tn, None)) is None))) or
        al_bool((not (xan_t15_find_inst(tn, [ty], gt) is None)))
    )

# Substitute impl variables in the parameter and return annotations of every member def.
# local
def xan_t15_subst_defs(ks, defs, bm, acc):
    if (ks is None):
        return acc
    else:
        return xan_t15_subst_defs(tail(ks), defs, bm, map_put(acc, head(ks), xan_t15_subst_def(defs.get(head(ks)), bm)))

# Substitute impl variables in the bound types of associated types.
# local
def xan_t15_subst_binds(ks, binds, bm, acc):
    if (ks is None):
        return acc
    else:
        return xan_t15_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xan_t15_tsubst(binds.get(head(ks)), bm)))

# Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
def xan_t15_subst_def(d, bm):
    return xan_t15_map_annots(d, (lambda ty: xan_t15_tsubst(ty, bm)))

# Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
# lambda parameters and returns in the body.
def xan_t15_map_annots(d, fn):
    sp = xan_t15_split_tail(tail(tail(tail(d))))
    return xan_append_fast(
        [head(d), head(tail(d)), xan_t15_ma_params(nth(2, d), fn)],
        xan_append_fast(xan_t15_ma_prefix(head(sp), fn), xan_t15_ma_body_list(tail(sp), fn))
    )

# Map the `-> R` part of a def prefix.
# local
def xan_t15_ma_prefix(pre, fn):
    if (pairp(pre) and al_truthy(xan_arrow_sym_p(head(pre))) and pairp(tail(pre))):
        return cons(head(pre), cons(fn(head(tail(pre))), tail(tail(pre))))
    else:
        return pre

# Map the types of a parameter list.
# local
def xan_t15_ma_params(ps, fn):
    if (not pairp(ps)):
        return ps
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return cons(
            cons(head(head(ps)), cons(fn(head(tail(head(ps)))), tail(tail(head(ps))))),
            xan_t15_ma_params(tail(ps), fn)
        )
    else:
        return cons(head(ps), xan_t15_ma_params(tail(ps), fn))

# Map the annotations of a list of body forms.
# local
def xan_t15_ma_body_list(xs, fn):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t15_ma_body(head(xs), fn), xan_t15_ma_body_list(tail(xs), fn))

# Map the annotations of one body form.
# local
def xan_t15_ma_body(e, fn):
    if (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    elif (al_truthy(member(head(e), [sym("let"), sym("let*")])) and
        pairp(tail(e)) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return cons(head(e), cons(xan_t15_ma_binders(head(tail(e)), fn), xan_t15_ma_body_list(tail(tail(e)), fn)))
    elif (al_eq(head(e), sym("lambda")) and
        pairp(tail(e)) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return cons(
            sym("lambda"),
            cons(
                xan_t15_ma_params(head(tail(e)), fn),
                (
                    cons(nth(2, e), cons(fn(nth(3, e)), xan_t15_ma_body_list(tail(tail(tail(tail(e)))), fn)))
                    if (pairp(tail(tail(e))) and al_truthy(xan_arrow_sym_p(nth(2, e))) and pairp(tail(tail(tail(e)))))
                    else xan_t15_ma_body_list(tail(tail(e)), fn)
                )
            )
        )
    else:
        return cons(head(e), xan_t15_ma_body_list(tail(e), fn))

# Map typed let binders.
# local
def xan_t15_ma_binders(bs, fn):
    if (not pairp(bs)):
        return bs
    elif (pairp(head(bs)) and pairp(head(head(bs))) and pairp(tail(head(head(bs))))):
        return cons(
            cons(
                [head(head(head(bs))), fn(head(tail(head(head(bs)))))],
                xan_t15_ma_body_list(tail(head(bs)), fn)
            ),
            xan_t15_ma_binders(tail(bs), fn)
        )
    else:
        return cons(xan_t15_ma_body_list(head(bs), fn), xan_t15_ma_binders(tail(bs), fn))

# Two impl target positions unify (a bare impl variable unifies with anything).
# local
def xan_t15_unify_pos(p, q, vp, vq) -> bool:
    if (symbolp(p) and (not (p is None)) and al_truthy(member(str(p), vp))):
        return True
    elif (symbolp(q) and (not (q is None)) and al_truthy(member(str(q), vq))):
        return True
    elif (pairp(p) and
        pairp(q) and
        al_eq(head(p), head(q)) and
        al_num_eq(xan_proper_list_len(p), xan_proper_list_len(q))):
        return xan_t15_unify_list(tail(p), tail(q), vp, vq)
    else:
        return al_equal(xan_t15_tkey(p), xan_t15_tkey(q))

# xan-t15-unify-pos over two equal-length position lists.
# local
def xan_t15_unify_list(ps, qs, vp, vq) -> bool:
    if (not pairp(ps)):
        return True
    elif al_truthy(xan_t15_unify_pos(head(ps), head(qs), vp, vq)):
        return xan_t15_unify_list(tail(ps), tail(qs), vp, vq)
    else:
        return None

# Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
# local
def xan_t15_chk_overlap(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        tn = head(tns)
        pats = xan_append_fast(
            xan_t15_inst_pats(al_map_get_or(al_at(gt, 2), tn, None), None),
            xan_t15_pimpl_pats(al_map_get_or(al_at(gt, 3), tn, None), None)
        )
        bad = xan_t15_first_overlap(pats)
        if (bad is None):
            return xan_t15_chk_overlap(tail(tns), gt)
        else:
            return cons(None, ("Impl error: overlapping impls of trait " + tn + " for " + bad))

# Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
# local
def xan_t15_inst_pats(is_, acc):
    if (is_ is None):
        return acc
    elif al_eq(al_at(head(is_), 4), sym("concrete")):
        return xan_t15_inst_pats(tail(is_), cons(cons(al_at(head(is_), 1), None), acc))
    else:
        return xan_t15_inst_pats(tail(is_), acc)

# Parameterized impl targets as `(patterns . vars)`.
# local
def xan_t15_pimpl_pats(ps, acc):
    if (ps is None):
        return acc
    else:
        return xan_t15_pimpl_pats(tail(ps), cons(cons(al_at(head(ps), 2), xan_t15_map_car(al_at(head(ps), 1))), acc))

# First overlapping pair, described as `<t1> and <t2>`.
# local
def xan_t15_first_overlap(pats):
    if (pats is None):
        return None
    else:
        hit = xan_t15_overlap_with(head(pats), tail(pats))
        if (hit is None):
            return xan_t15_first_overlap(tail(pats))
        else:
            return hit

# Overlap of one target with any later one.
# local
def xan_t15_overlap_with(p, qs):
    if (qs is None):
        return None
    elif al_truthy(xan_t15_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs)))):
        return ("(" + xan_t15_tuple_text(head(p)) + ") and (" + xan_t15_tuple_text(head(head(qs))) + ")")
    else:
        return xan_t15_overlap_with(p, tail(qs))

# A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
# local
def xan_t15_modelled_ty_p(ty) -> bool:
    if symbolp(ty):
        return al_bool((not (al_truthy(xan_sym_bang_p(ty)) or al_truthy(xan_t15_is(ty, "fn")))))
    elif (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    elif (al_truthy(xan_t15_is(head(ty), "fn")) or
        al_truthy(xan_sym_bang_p(head(ty))) or
        al_eq(head(ty), sym("quote"))):
        return None
    else:
        return xan_t15_modelled_list_p(tail(ty))

# xan-t15-modelled-ty-p over type arguments.
# local
def xan_t15_modelled_list_p(xs) -> bool:
    if (not pairp(xs)):
        return True
    elif al_truthy(xan_t15_modelled_ty_p(head(xs))):
        return xan_t15_modelled_list_p(tail(xs))
    else:
        return None

# Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
# modelled and meeting their declared bounds).
# local
def xan_t15_chk_insts(is_, gt):
    if (is_ is None):
        return cons(True, None)
    else:
        inst = head(is_)
        tr = (al_at(gt, 0)).get(al_at(inst, 0))
        return xan_let_ok(
            (_s(xan_t15_chk_inst_supers(al_at(tr, 4), tr, inst, gt)))(_b(xan_t15_chk_inst_binds(map_keys(al_at(tr, 2)), tr, inst, gt))),
            xan_t15_chk_insts(tail(is_), gt)
        )

# Supertrait obligations of one instance.
# local
def xan_t15_chk_inst_supers(ss, tr, inst, gt):
    if (ss is None):
        return cons(True, None)
    else:
        sup = string_downcase(str(head(head(ss))))
        bm = xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {})
        tup = xan_t15_tsubst_list(tail(head(ss)), bm)
        ok = (
            al_bool((not (xan_t15_find_inst(sup, tup, gt) is None)))
            if (sup in al_at(gt, 0))
            else (xan_t15_has_impl1(sup, head(tup), gt) if al_num_eq(xan_proper_list_len(tup), 1) else None)
        )
        if al_truthy(ok):
            return xan_t15_chk_inst_supers(tail(ss), tr, inst, gt)
        else:
            return cons(
                None,
                ("Type error: types (" + xan_t15_tuple_text(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0) + " for (" + xan_t15_tuple_text(al_at(inst, 1)) + ")")
            )

# Map from names to values, pairwise.
def xan_t15_zip_map(ks, vs, acc):
    if ((not pairp(ks)) or (not pairp(vs))):
        return acc
    else:
        return xan_t15_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))

# Associated type bindings of one instance.
# local
def xan_t15_chk_inst_binds(as_, tr, inst, gt):
    if (as_ is None):
        return cons(True, None)
    else:
        a = head(as_)
        n = xan_t15_norm(al_map_get_or(al_at(inst, 3), a, None), gt, xan_t15_budget())
        if (head(n) is None):
            return n
        elif (not al_truthy(xan_t15_modelled_ty_p(tail(n)))):
            return cons(
                None,
                ("Unmodelled associated type binding: " + a + " = " + xan_t15_tkey(tail(n)) + " in the impl of " + al_at(tr, 0) + " for (" + xan_t15_tuple_text(al_at(inst, 1)) + ")")
            )
        elif (not al_truthy(xan_t15_has_all((al_at(tr, 2)).get(a), tail(n), gt))):
            return cons(
                None,
                ("Type error: associated type " + a + " = " + xan_t15_tkey(tail(n)) + " does not meet its bounds")
            )
        else:
            return xan_t15_chk_inst_binds(tail(as_), tr, inst, gt)

# Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
# local
def xan_t15_split_where(xs, acc):
    if (not pairp(xs)):
        return cons(reverse(acc), sym("none"))
    elif al_eq(head(xs), sym(":where")):
        return cons(reverse(acc), tail(xs))
    else:
        return xan_t15_split_where(tail(xs), cons(head(xs), acc))

# Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
# local
def xan_t15_pre_vars(ps, vars, cs):
    if (not pairp(ps)):
        return cons(reverse(vars), reverse(cs))
    elif (pairp(head(ps)) and symbolp(head(head(ps)))):
        return xan_t15_pre_vars(tail(ps), cons(str(head(head(ps))), vars), xan_t15_shorthand(tail(head(ps)), head(head(ps)), cs))
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        (not al_truthy(xan_sym_bang_p(head(ps)))) and
        (not numberp(head(ps)))):
        return xan_t15_pre_vars(tail(ps), cons(str(head(ps)), vars), cs)
    else:
        return xan_t15_pre_vars(tail(ps), vars, cs)

# `(a Ord Eq)` means `(Ord a) (Eq a)`.
# local
def xan_t15_shorthand(trs, v, cs):
    if (not pairp(trs)):
        return cs
    else:
        return xan_t15_shorthand(tail(trs), v, cons([head(trs), v], cs))

# True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
# local
def xan_t15_gen_p(hdr, gt) -> bool:
    return (
        (
            (
                lambda sw:
                    (
                        True
                        if (not al_eq(tail(sw), sym("none")))
                        else xan_t15_cs_t15_p(tail(xan_t15_pre_vars(head(sw), None, None)), gt)
                    )
            )(xan_t15_split_where(tail(hdr), None))
            if al_truthy(xan_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# True when some constraint names a Wave-T15 trait.
# local
def xan_t15_cs_t15_p(cs, gt) -> bool:
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        (string_downcase(str(head(head(cs)))) in al_at(gt, 0))):
        return True
    else:
        return xan_t15_cs_t15_p(tail(cs), gt)

# True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
# local
def xan_t15_legacy_only_p(cs, vars, gt) -> bool:
    if (not pairp(cs)):
        return True
    elif (pairp(head(cs)) and
        al_num_eq(xan_proper_list_len(head(cs)), 2) and
        symbolp(head(head(cs))) and
        (not al_eq(head(head(cs)), sym("="))) and
        (not (string_downcase(str(head(head(cs)))) in al_at(gt, 0))) and
        symbolp(head(tail(head(cs)))) and
        al_truthy(member(str(head(tail(head(cs)))), vars))):
        return xan_t15_legacy_only_p(tail(cs), vars, gt)
    else:
        return None

# Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
# local
def xan_t15_to_shorthand(hdr, cs):
    return cons(head(hdr), xan_t15_shorthand_params(head(xan_t15_split_where(tail(hdr), None)), cs))

# Attach every constraint on a variable to its header entry.
# local
def xan_t15_shorthand_params(ps, cs):
    if (not pairp(ps)):
        return None
    else:
        p = head(ps)
        v = (head(p) if pairp(p) else p)
        old = (tail(p) if pairp(p) else None)
        more = xan_t15_traits_on(v, cs)
        return cons(
            (p if ((old is None) and (more is None)) else cons(v, xan_append_fast(old, more))),
            xan_t15_shorthand_params(tail(ps), cs)
        )

# Trait names constraining one variable.
# local
def xan_t15_traits_on(v, cs):
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and al_eq(head(tail(head(cs))), v)):
        return cons(head(head(cs)), xan_t15_traits_on(v, tail(cs)))
    else:
        return xan_t15_traits_on(v, tail(cs))

# Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
# malformed entries are rejected.
# local
def xan_t15_chk_cs(cs, gt, g: str):
    if (cs is None):
        return cons(True, None)
    elif (not (pairp(head(cs)) and al_truthy(xan_proper_list_p(head(cs))) and symbolp(head(head(cs))))):
        return cons(None, ("Type error: malformed constraint in " + g))
    elif al_eq(head(head(cs)), sym("=")):
        if (al_num_eq(xan_proper_list_len(head(cs)), 3) and
            pairp(head(tail(head(cs)))) and
            symbolp(head(head(tail(head(cs))))) and
            (str(head(head(tail(head(cs))))) in al_at(gt, 6))):
            return xan_t15_chk_cs(tail(cs), gt, g)
        else:
            return cons(None, ("Type error: malformed equality constraint in " + g))
    elif (string_downcase(str(head(head(cs)))) in al_at(gt, 0)):
        n = xan_proper_list_len(al_at((al_at(gt, 0)).get(string_downcase(str(head(head(cs))))), 1))
        if al_num_eq(n, xan_proper_list_len(tail(head(cs)))):
            return xan_t15_chk_cs(tail(cs), gt, g)
        else:
            return cons(
                None,
                ("Type error: trait " + string_downcase(str(head(head(cs)))) + " expects " + str(n) + " type arguments, got " + str(xan_proper_list_len(tail(head(cs)))))
            )
    elif al_num_eq(xan_proper_list_len(head(cs)), 2):
        return xan_t15_chk_cs(tail(cs), gt, g)
    else:
        return cons(None, ("Type error: constraint " + format_sexp(head(cs)) + " names no known trait"))

# First header variable that occurs in no parameter type and no return type outside projections (design A10).
# local
def xan_t15_undetermined(vars, ptys, rt, assocs):
    if (vars is None):
        return None
    elif (al_truthy(xan_t15_mentions_list_p(ptys, head(vars), assocs)) or
        al_truthy(xan_t15_mentions_p(rt, head(vars), assocs))):
        return xan_t15_undetermined(tail(vars), ptys, rt, assocs)
    else:
        return head(vars)

# Projections in a list of types: `((assoc . args) ...)`.
# local
def xan_t15_projs(stk, assocs, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xan_t15_projs(tail(stk), assocs, acc)
    elif (symbolp(head(head(stk))) and (str(head(head(stk))) in assocs)):
        return xan_t15_projs(tail(stk), assocs, cons(head(stk), acc))
    else:
        return xan_t15_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc)

# Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
# local
def xan_t15_chk_entail(prs, cs, gt):
    if (prs is None):
        return cons(True, None)
    elif al_truthy(xan_t15_entailed_p((al_at(gt, 6)).get(str(head(head(prs)))), tail(head(prs)), cs)):
        return xan_t15_chk_entail(tail(prs), cs, gt)
    else:
        return cons(
            None,
            ("Type error: projection " + format_sexp(head(prs)) + " requires a (" + (al_at(gt, 6)).get(str(head(head(prs)))) + " " + xan_t15_tuple_text(tail(head(prs))) + ") constraint")
        )

# True when some constraint is exactly `(Trait args...)`.
# local
def xan_t15_entailed_p(tn: str, args, cs) -> bool:
    if (cs is None):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        al_equal(string_downcase(str(head(head(cs)))), tn) and
        al_equal(xan_t15_tkey(tail(head(cs))), xan_t15_tkey(args))):
        return True
    else:
        return xan_t15_entailed_p(tn, args, tail(cs))

# Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
# local
def xan_t15_inst_cap():
    return 64

# Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
# constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
# local
def xan_t15_solve(cs, vars, sols, gt):
    if (sols is None):
        return None
    elif (cs is None):
        return sols
    elif (xan_proper_list_len(sols) > xan_t15_inst_cap()):
        return sols
    else:
        return xan_t15_solve(tail(cs), vars, xan_t15_solve_one(head(cs), vars, sols, gt, None), gt)

# Extend or filter every solution by one constraint.
# local
def xan_t15_solve_one(c, vars, sols, gt, acc):
    if (sols is None):
        return acc
    else:
        return xan_t15_solve_one(c, vars, tail(sols), gt, xan_append_fast(xan_t15_extend(c, vars, head(sols), gt), acc))

# All extensions of one solution by one constraint.
# local
def xan_t15_extend(c, vars, s, gt):
    tn = string_downcase(str(head(c)))
    if al_eq(head(c), sym("=")):
        if al_truthy(xan_t15_eq_holds(head(tail(c)), nth(2, c), s, gt)):
            return [s]
        else:
            return None
    elif (tn in al_at(gt, 0)):
        return xan_t15_ext_insts(tail(c), vars, s, al_map_get_or(al_at(gt, 2), tn, None), None)
    elif (symbolp(head(tail(c))) and (str(head(tail(c))) in s)):
        if al_truthy(xan_t15_has_impl1(tn, s.get(str(head(tail(c)))), gt)):
            return [s]
        else:
            return None
    elif symbolp(head(tail(c))):
        return xan_t15_ext_legacy(str(head(tail(c))), s, al_map_get_or(al_at(gt, 5), tn, None), None)
    else:
        return None

# Extensions of a solution through every instance of a Wave-T15 trait.
# local
def xan_t15_ext_insts(args, vars, s, is_, acc):
    if (is_ is None):
        return acc
    else:
        m = xan_t15_match_list(args, al_at(head(is_), 1), vars, s, {})
        return xan_t15_ext_insts(args, vars, s, tail(is_), (cons(tail(m), acc) if al_truthy(head(m)) else acc))

# Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
# local
def xan_t15_ext_legacy(v: str, s, keys, acc):
    if (keys is None):
        return acc
    elif al_truthy(string_eq_at(head(keys), 0, "ctor:")):
        return xan_t15_ext_legacy(v, s, tail(keys), acc)
    else:
        pr = try_parse_lisp(head(keys))
        return xan_t15_ext_legacy(v, s, tail(keys), (cons(map_put(s, v, al_at(pr, 1)), acc) if al_eq(al_at(pr, 0), sym("ok")) else acc))

# An equality constraint holds under a solution when both sides normalize to one type.
# local
def xan_t15_eq_holds(lhs, rhs, s, gt) -> bool:
    a = xan_t15_norm(xan_t15_tsubst(lhs, s), gt, xan_t15_budget())
    b = xan_t15_norm(xan_t15_tsubst(rhs, s), gt, xan_t15_budget())
    return (
        (al_equal(xan_t15_tkey(tail(a)), xan_t15_tkey(tail(b))) if al_truthy(head(b)) else None)
        if al_truthy(head(a))
        else None
    )

# Variables a constraint list mentions (they must all be bound by every solution).
# local
def xan_t15_cs_vars(cs, vars, acc):
    if (cs is None):
        return acc
    else:
        return xan_t15_cs_vars(tail(cs), vars, xan_t15_vars_in([head(cs)], vars, acc))

# Header variables occurring in a form list.
# local
def xan_t15_vars_in(stk, vars, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xan_t15_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(member(str(head(stk)), vars)) and
        (not al_truthy(member(str(head(stk)), acc)))):
        return xan_t15_vars_in(tail(stk), vars, cons(str(head(stk)), acc))
    else:
        return xan_t15_vars_in(tail(stk), vars, acc)

# Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
# variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
# target must check at least one instance).
# local
def xan_t15_parse_gen(f, gt):
    hdr = head(tail(f))
    g = string_downcase(str(head(hdr)))
    sw = xan_t15_split_where(tail(hdr), None)
    pv = xan_t15_pre_vars(head(sw), None, None)
    vars = head(pv)
    cs = xan_append_fast(tail(pv), (None if al_eq(tail(sw), sym("none")) else tail(sw)))
    sp = xan_t15_split_tail(tail(tail(tail(f))))
    rt = (
        head(tail(head(sp)))
        if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
        else None
    )
    ptys = xan_t15_param_tys(nth(2, f), None)
    return xan_let_ok(
        (_v(xan_t15_chk_tvars(xan_t15_syms(vars), {}, ("generic " + g))))(
            _e(
                (
                    cons(None, "Type error: :where needs at least one constraint")
                    if ((not al_eq(tail(sw), sym("none"))) and (tail(sw) is None))
                    else cons(True, None)
                )
            ),
            _c(xan_t15_chk_cs(cs, gt, g)),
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
                )(xan_t15_undetermined(vars, ptys, rt, al_at(gt, 6)))
            ),
            _n(xan_t15_chk_entail(xan_t15_projs(cons(rt, ptys), al_at(gt, 6), None), cs, gt))
        ),
        (
            lambda cvars:
                (
                    lambda sols:
                        (cons(None, ("Too many monomorphic instances of constrained generic " + g + " (limit 64)")) if (xan_proper_list_len(sols) > xan_t15_inst_cap()) else (cons(
                            None,
                            ("Verification target " + g + " has zero checked instances: no impl satisfies its constraints")
                        ) if (sols is None) else cons(True, [g, vars, cvars, cs, f, sols])))
                )(xan_t15_full_sols(xan_t15_solve(cs, vars, [{}], gt), cvars, None))
        )(xan_t15_cs_vars(cs, vars, None))
    )

# Keep the solutions binding every constrained variable, de-duplicated by their binding key.
# local
def xan_t15_full_sols(sols, cvars, acc):
    if (sols is None):
        return reverse(acc)
    elif (not al_truthy(xan_t15_all_bound(cvars, head(sols)))):
        return xan_t15_full_sols(tail(sols), cvars, acc)
    elif al_truthy(xan_t15_sol_member(xan_t15_sol_key(head(sols), cvars), acc, cvars)):
        return xan_t15_full_sols(tail(sols), cvars, acc)
    else:
        return xan_t15_full_sols(tail(sols), cvars, cons(head(sols), acc))

# Binding key of a solution over the constrained variables.
# local
def xan_t15_sol_key(s, cvars) -> str:
    return xan_t15_tkey(xan_t15_sol_tuple(s, cvars))

# Bound types of the constrained variables, in order.
# local
def xan_t15_sol_tuple(s, cvars):
    if (cvars is None):
        return None
    else:
        return cons(s.get(head(cvars)), xan_t15_sol_tuple(s, tail(cvars)))

# True when a solution with this key is already present.
# local
def xan_t15_sol_member(k: str, sols, cvars) -> bool:
    if (sols is None):
        return None
    elif al_equal(xan_t15_sol_key(head(sols), cvars), k):
        return True
    else:
        return xan_t15_sol_member(k, tail(sols), cvars)

# Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
def xan_t15_impl_name(tn: str, tuple_2, m: str):
    return string_to_symbol(("__xt15_impl_" + xan_t9c_zenc(tn) + "_" + xan_t15_comps(tuple_2) + "_" + xan_t9c_zenc(m)))

# Tuple components joined by `__`.
# local
def xan_t15_comps(tuple_2) -> str:
    if (tail(tuple_2) is None):
        return xan_t9c_zenc(xan_t15_tkey(head(tuple_2)))
    else:
        return (xan_t9c_zenc(xan_t15_tkey(head(tuple_2))) + "__" + xan_t15_comps(tail(tuple_2)))

# Name of a generic's instance at a solution tuple.
def xan_t15_gen_inst_name(g: str, tuple_2):
    return string_to_symbol((g + "__xt15_" + ("unit" if (tuple_2 is None) else xan_t15_comps(tuple_2))))

# Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
# `(trait . tuple)` a parameterized impl may still supply.
# local
def xan_t15_wok(e, ty):
    return [True, e, ty, None]

# Failure result of the trait walker.
# local
def xan_t15_wbad(msg: str, need):
    return [None, msg, None, need]

# Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
# local
def xan_t15_trait_bm(tr, tuple_2):
    return xan_t15_assoc_bm(map_keys(al_at(tr, 2)), tuple_2, xan_t15_zip_map(al_at(tr, 1), tuple_2, {}))

# Add `a -> (a t1 ... tn)` for every associated type name.
# local
def xan_t15_assoc_bm(as_, tuple_2, bm):
    if (as_ is None):
        return bm
    else:
        return xan_t15_assoc_bm(tail(as_), tuple_2, map_put(bm, head(as_), cons(string_to_symbol(head(as_)), tuple_2)))

# Normalized type or nil (resolution failures read as unknown, which only weakens inference).
# local
def xan_t15_norm_or_nil(ty, gt):
    r = xan_t15_norm(ty, gt, xan_t15_budget())
    if al_truthy(head(r)):
        return tail(r)
    else:
        return None

# Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
# expected result type, projection arguments checked last, no unique-impl fallback.
# local
def xan_t15_res_method(tr, mrec, atys, want, gt):
    tps = al_at(tr, 1)
    ptys = xan_t15_param_tys(al_at(mrec, 1), None)
    m1 = xan_t15_match_list(ptys, atys, tps, {}, al_at(gt, 6))
    m2 = (
        xan_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(gt, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (al_at(mrec, 2) is None)))
        else m1
    )
    if (head(m1) is None):
        return xan_t15_wbad(("Type error: arguments of trait method " + al_at(mrec, 0) + " do not match its declared types"), None)
    elif (head(m2) is None):
        return xan_t15_wbad(("Type error: result of trait method " + al_at(mrec, 0) + " does not match the expected type"), None)
    elif (not al_truthy(xan_t15_all_bound(tps, tail(m2)))):
        return xan_t15_wbad(("Type error: cannot determine type parameter " + xan_t15_first_unbound(tps, tail(m2)) + " of trait " + al_at(tr, 0) + " at call to " + al_at(mrec, 0) + "; annotate the expected result type"), None)
    else:
        tuple_2 = xan_t15_sol_tuple(tail(m2), tps)
        inst = xan_t15_find_inst(al_at(tr, 0), tuple_2, gt)
        bm = xan_t15_trait_bm(tr, tuple_2)
        if (inst is None):
            return xan_t15_wbad(("Type error: types (" + xan_t15_tuple_text(tuple_2) + ") do not implement trait " + al_at(tr, 0)), cons(al_at(tr, 0), tuple_2))
        elif (not al_truthy(xan_t15_proj_args_ok(ptys, atys, bm, gt))):
            return xan_t15_wbad(("Type error: an argument of trait method " + al_at(mrec, 0) + " does not match its associated type"), None)
        else:
            return xan_t15_wok(xan_t15_impl_name(al_at(tr, 0), tuple_2, al_at(mrec, 0)), xan_t15_norm_or_nil(xan_t15_tsubst(al_at(mrec, 2), bm), gt))

# First unbound variable.
# local
def xan_t15_first_unbound(vars, bm):
    if (vars is None):
        return "?"
    elif (head(vars) in bm):
        return xan_t15_first_unbound(tail(vars), bm)
    else:
        return head(vars)

# Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
# local
def xan_t15_proj_args_ok(ptys, atys, bm, gt) -> bool:
    if (not pairp(ptys)):
        return True
    elif (al_truthy(xan_t15_wild_p(head(atys))) or
        (xan_t15_projs([head(ptys)], al_at(gt, 6), None) is None) or
        (symbolp(head(ptys)) and (not (str(head(ptys)) in al_at(gt, 6))))):
        return xan_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
    else:
        n = xan_t15_norm_or_nil(xan_t15_tsubst(head(ptys), bm), gt)
        return (
            (
                xan_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
                if al_equal(xan_t15_tkey(n), xan_t15_tkey(head(atys)))
                else None
            )
            if (not (n is None))
            else None
        )

# Resolve a call to a constrained generic to one of its instances.
# local
def xan_t15_res_gen(gr, atys, want, gt):
    f = al_at(gr, 4)
    ptys = xan_t15_param_tys(nth(2, f), None)
    sp = xan_t15_split_tail(tail(tail(tail(f))))
    rt = (
        head(tail(head(sp)))
        if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
        else None
    )
    m1 = xan_t15_match_list(ptys, atys, al_at(gr, 1), {}, al_at(gt, 6))
    m2 = (
        xan_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(gt, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (rt is None)))
        else m1
    )
    if (not (al_truthy(head(m1)) and al_truthy(head(m2)))):
        return xan_t15_wbad(("Type error: arguments of " + al_at(gr, 0) + " do not match its declared types"), None)
    elif (not al_truthy(xan_t15_all_bound(al_at(gr, 2), tail(m2)))):
        return xan_t15_wbad(("Type error: cannot determine type parameter " + xan_t15_first_unbound(al_at(gr, 2), tail(m2)) + " of " + al_at(gr, 0) + " at this call; annotate the expected result type"), None)
    else:
        tuple_2 = xan_t15_sol_tuple(tail(m2), al_at(gr, 2))
        sol = xan_t15_find_sol(al_at(gr, 5), xan_t15_tkey(tuple_2), al_at(gr, 2))
        if (sol is None):
            return xan_t15_wbad(xan_t15_gen_miss(gr, tail(m2), gt), None)
        else:
            return xan_t15_wok(xan_t15_gen_inst_name(al_at(gr, 0), tuple_2), xan_t15_norm_or_nil(xan_t15_tsubst(rt, tail(m2)), gt))

# Solution with a given binding key.
# local
def xan_t15_find_sol(sols, k: str, cvars):
    if (sols is None):
        return None
    elif al_equal(xan_t15_sol_key(head(sols), cvars), k):
        return head(sols)
    else:
        return xan_t15_find_sol(tail(sols), k, cvars)

# Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
# local
def xan_t15_gen_miss(gr, bm, gt) -> str:
    eqc = xan_t15_failing_eq(al_at(gr, 3), bm, gt)
    if (eqc is None):
        return ("Type error: types (" + xan_t15_tuple_text(xan_t15_sol_tuple(bm, al_at(gr, 2))) + ") do not satisfy the constraints of " + al_at(gr, 0))
    else:
        return ("Type error: " + format_sexp(xan_t15_tsubst(head(tail(eqc)), bm)) + " is " + (
            lambda n:
                ("unresolved" if (n is None) else xan_t15_tkey(n))
        )(xan_t15_norm_or_nil(xan_t15_tsubst(head(tail(eqc)), bm), gt)) + ", but " + al_at(gr, 0) + " requires " + xan_t15_tkey(nth(2, eqc)))

# First equality constraint that fails under a binding.
# local
def xan_t15_failing_eq(cs, bm, gt):
    if (cs is None):
        return None
    elif (al_eq(head(head(cs)), sym("=")) and
        (not al_truthy(xan_t15_eq_holds(head(tail(head(cs))), nth(2, head(cs)), bm, gt)))):
        return head(cs)
    else:
        return xan_t15_failing_eq(tail(cs), bm, gt)

# Type of a builtin call from the verifier's own operator tables (nil when unknown).
# local
def xan_t15_builtin_ty(hd, atys):
    s = string_downcase(str(hd))
    if al_truthy(xan_t9c_bool_op_p(s)):
        return sym("bool")
    elif al_truthy(xan_t9c_int_op_p(s)):
        return sym("i64")
    elif al_truthy(xan_t9c_str_op_p(s)):
        return sym("str")
    elif (al_truthy(xan_t9c_ring_op_p(s)) and
        pairp(atys) and
        al_truthy(xan_t15_all_ty(atys, sym("i64")))):
        return sym("i64")
    elif (al_equal(s, "car") and pairp(atys)):
        return xan_t9c_car_ty(head(atys))
    elif (al_equal(s, "cdr") and pairp(atys)):
        return xan_t9c_cdr_ty(head(atys))
    elif (al_equal(s, "cons") and
        al_num_eq(xan_proper_list_len(atys), 2) and
        (not (head(atys) is None)) and
        (not (head(tail(atys)) is None))):
        if (pairp(head(tail(atys))) and
            al_eq(head(head(tail(atys))), sym("list")) and
            al_equal(xan_t15_tkey(head(tail(head(tail(atys))))), xan_t15_tkey(head(atys)))):
            return head(tail(atys))
        else:
            return [sym("pair"), head(atys), head(tail(atys))]
    elif (al_equal(s, "list") and
        pairp(atys) and
        (not (head(atys) is None)) and
        al_truthy(xan_t15_all_ty(atys, head(atys)))):
        return [sym("list"), head(atys)]
    else:
        return None

# True when every type of a list has the key of `ty`.
# local
def xan_t15_all_ty(tys, ty) -> bool:
    if (tys is None):
        return True
    elif ((not (head(tys) is None)) and al_equal(xan_t15_tkey(head(tys)), xan_t15_tkey(ty))):
        return xan_t15_all_ty(tail(tys), ty)
    else:
        return None

# Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
# local
def xan_t15_tw_args(xs, wants, env, gt, acc, tacc):
    if (not pairp(xs)):
        return [True, reverse(acc), reverse(tacc), None]
    else:
        r = xan_t15_tw(head(xs), env, (head(wants) if pairp(wants) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_tw_args(tail(xs), (tail(wants) if pairp(wants) else None), env, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))

# Expected types for a call's arguments: the declared parameter types that mention no type variable.
# local
def xan_t15_closed_wants(ptys, vars, assocs):
    if (not pairp(ptys)):
        return None
    elif ((head(ptys) is None) or
        (not (xan_t15_vars_in([head(ptys)], vars, None) is None)) or
        (not (xan_t15_projs([head(ptys)], assocs, None) is None))):
        return cons(None, xan_t15_closed_wants(tail(ptys), vars, assocs))
    else:
        return cons(head(ptys), xan_t15_closed_wants(tail(ptys), vars, assocs))

# Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
# and the expected type `want`) into its monomorphic instance, threading local types through binders.
def xan_t15_tw(e, env, want, gt):
    if numberp(e):
        return xan_t15_wok(e, (sym("int") if al_truthy(xan_bigint_lit_p(e)) else sym("i64")))
    elif stringp(e):
        return xan_t15_wok(e, sym("str"))
    elif al_eq(e, True):
        return xan_t15_wok(e, sym("bool"))
    elif symbolp(e):
        return xan_t15_wok(e, (
            env.get(e)
            if ((not (e is None)) and (e in env) and (not al_eq(env.get(e), sym("none"))))
            else None
        ))
    elif (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return xan_t15_wok(e, None)
    elif al_eq(head(e), sym("quote")):
        return xan_t15_wok(e, (sym("sym") if (pairp(tail(e)) and symbolp(head(tail(e)))) else None))
    elif (not symbolp(head(e))):
        r = xan_t15_tw_args(e, None, env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok(al_at(r, 1), None)
    elif (head(e) in env):
        return xan_t15_tw_plain(e, env, gt)
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        return xan_t15_tw_let(e, env, want, gt)
    elif al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")])):
        return xan_t15_tw_scoped(e, env, gt)
    elif al_eq(head(e), sym("lambda")):
        return xan_t15_tw_lambda(e, env, gt)
    elif al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")])):
        return xan_t15_tw_ctl(e, env, want, gt)
    elif al_eq(head(e), sym("cond")):
        return xan_t15_tw_cond(e, env, want, gt)
    else:
        return xan_t15_tw_call(e, env, want, gt)

# `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
# binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
# local
def xan_t15_tw_scoped(e, env, gt):
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xan_t15_tw_plain(e, env, gt)
    else:
        bind_p = member(head(e), [sym("bind"), sym("mv-let")])
        pr = xan_t15_tw((nth(2, e) if al_truthy(bind_p) else head(tail(e))), env, None, gt)
        if (al_at(pr, 0) is None):
            return pr
        elif al_truthy(bind_p):
            r = xan_t15_tw_tails(tail(tail(tail(e))), xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), env), None, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
        else:
            r = xan_t15_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)

# Clauses of `match` / `case` for the trait walker.
# local
def xan_t15_tw_arms(cls, env, pat: bool, gt, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return [None, "Trait error: malformed match or case clause"]
        else:
            r = xan_t15_tw_tails(tail(cl), (xan_t15_env_none(xan_t15_pat_syms(head(cl), None), env) if al_truthy(pat) else env), None, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_tw_arms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1)), acc))

# A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
# local
def xan_t15_tw_plain(e, env, gt):
    r = xan_t15_tw_args(tail(e), None, env, gt, None, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t15_wok(cons(head(e), al_at(r, 1)), (None if (head(e) in env) else xan_t15_builtin_ty(head(e), al_at(r, 2))))

# Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
# local
def xan_t15_tw_call(e, env, want, gt):
    h = string_downcase(str(head(e)))
    if (h in al_at(gt, 1)):
        tr = (al_at(gt, 0)).get((al_at(gt, 1)).get(h))
        mrec = xan_t15_find_mrec(al_at(tr, 3), h)
        r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(xan_t15_param_tys(al_at(mrec, 1), None), al_at(tr, 1), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xan_t15_res_method(tr, mrec, al_at(r, 2), want, gt)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xan_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    elif (h in al_at(gt, 4)):
        gr = (al_at(gt, 4)).get(h)
        r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(xan_t15_param_tys(nth(2, al_at(gr, 4)), None), al_at(gr, 1), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xan_t15_res_gen(gr, al_at(r, 2), want, gt)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xan_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    elif (h in al_at(gt, 7)):
        sig = (al_at(gt, 7)).get(h)
        r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(head(tail(sig)), head(sig), al_at(gt, 6)), env, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok(cons(head(e), al_at(r, 1)), (
                nth(2, sig)
                if ((not (nth(2, sig) is None)) and (xan_t15_vars_in([nth(2, sig)], head(sig), None) is None))
                else None
            ))
    else:
        return xan_t15_tw_plain(e, env, gt)

# Method record by name.
# local
def xan_t15_find_mrec(ms, h: str):
    if (ms is None):
        return None
    elif al_equal(al_at(head(ms), 0), h):
        return head(ms)
    else:
        return xan_t15_find_mrec(tail(ms), h)

# let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
# local
def xan_t15_tw_let(e, env, want, gt):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t15_tw_plain(e, env, gt)
    else:
        br = xan_t15_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, None)
        if (al_at(br, 0) is None):
            return br
        else:
            r = xan_t15_tw_tails(tail(tail(e)), al_at(br, 2), want, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))

# Rewrite bindings; returns `(vec ok binds env need)`.
# local
def xan_t15_tw_binds(bs, env, seq: bool, outer, gt, acc):
    if (not pairp(bs)):
        return [True, reverse(acc), env, None]
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))):
            return xan_t15_tw_binds(tail(bs), env, seq, outer, gt, cons(b, acc))
        else:
            typed = pairp(head(b))
            nm = (head(head(b)) if al_truthy(typed) else head(b))
            ty = (head(tail(head(b))) if al_truthy(typed) else None)
            r = xan_t15_tw(head(tail(b)), (env if al_truthy(seq) else outer), ty, gt)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_tw_binds(tail(bs), (
                    map_put(env, nm, (ty if al_truthy(typed) else (sym("none") if (al_at(r, 2) is None) else al_at(r, 2))))
                    if symbolp(nm)
                    else env
                ), seq, outer, gt, cons([head(b), al_at(r, 1)], acc))

# Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
# local
def xan_t15_tw_tails(xs, env, want, gt, acc, ty):
    if (not pairp(xs)):
        return [True, reverse(acc), ty, None]
    else:
        r = xan_t15_tw(head(xs), env, (want if (tail(xs) is None) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_tw_tails(tail(xs), env, want, gt, cons(al_at(r, 1), acc), al_at(r, 2))

# if / progn / when / unless.
# local
def xan_t15_tw_ctl(e, env, want, gt):
    if al_eq(head(e), sym("progn")):
        r = xan_t15_tw_tails(tail(e), env, want, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
    elif (not pairp(tail(e))):
        return xan_t15_wok(e, None)
    else:
        c = xan_t15_tw(head(tail(e)), env, None, gt)
        if (al_at(c, 0) is None):
            return c
        else:
            r = xan_t15_tw_branches(tail(tail(e)), env, want, gt, None, None, al_eq(head(e), sym("if")))
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))

# Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
# local
def xan_t15_tw_branches(xs, env, want, gt, acc, tys, all: bool):
    if (not pairp(xs)):
        return [
            True,
            reverse(acc),
            (head(tys) if (al_truthy(all) and pairp(tys) and al_truthy(xan_t15_all_ty(tys, head(tys)))) else (None if al_truthy(all) else (head(tys) if pairp(tys) else None))),
            None
        ]
    else:
        r = xan_t15_tw(head(xs), env, (want if (al_truthy(all) or (tail(xs) is None)) else None), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_tw_branches(tail(xs), env, want, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)

# cond.
# local
def xan_t15_tw_cond(e, env, want, gt):
    r = xan_t15_tw_cls(tail(e), env, want, gt, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t15_wok(cons(sym("cond"), al_at(r, 1)), None)

# Loop of xan-t15-tw-cond.
# local
def xan_t15_tw_cls(cls, env, want, gt, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return xan_t15_tw_cls(tail(cls), env, want, gt, cons(cl, acc))
        else:
            r = xan_t15_tw_args(cl, cons(None, xan_t15_last_want(tail(cl), want)), env, gt, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t15_tw_cls(tail(cls), env, want, gt, cons(al_at(r, 1), acc))

# Expected types for a clause body: only its last form inherits.
# local
def xan_t15_last_want(xs, want):
    if (not pairp(xs)):
        return None
    elif (tail(xs) is None):
        return [want]
    else:
        return cons(None, xan_t15_last_want(tail(xs), want))

# Bind typed parameters to their types and shadow untyped ones.
# local
def xan_t15_param_env(ps, env):
    if (not pairp(ps)):
        return env
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xan_t15_param_env(tail(ps), map_put(env, head(ps), sym("none")))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        return xan_t15_param_env(tail(ps), map_put(env, head(head(ps)), head(tail(head(ps)))))
    else:
        return xan_t15_param_env(tail(ps), env)

# lambda.
# local
def xan_t15_tw_lambda(e, env, gt):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t15_tw_plain(e, env, gt)
    else:
        has_ret = (
            (pairp(tail(tail(tail(e)))) if al_truthy(xan_arrow_sym_p(nth(2, e))) else None)
            if pairp(tail(tail(e)))
            else None
        )
        head_2 = (
            [sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
            if al_truthy(has_ret)
            else [sym("lambda"), head(tail(e))]
        )
        body = (tail(tail(tail(tail(e)))) if al_truthy(has_ret) else tail(tail(e)))
        r = xan_t15_tw_tails(body, xan_t15_param_env(head(tail(e)), env), (nth(3, e) if al_truthy(has_ret) else None), gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok(xan_append_fast(head_2, al_at(r, 1)), None)

# Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
def xan_t15_tw_def(d, gt):
    if (not (al_truthy(xan_proper_list_p(d)) and
        (xan_proper_list_len(d) >= 4) and
        al_truthy(xan_proper_list_p(nth(2, d))))):
        return xan_t15_wok(d, None)
    else:
        sp = xan_t15_split_tail(tail(tail(tail(d))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
            else None
        )
        env = xan_t15_param_env(nth(2, d), {})
        r = xan_t15_tw_tails(tail(sp), env, rt, gt, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok(xan_append_fast([head(d), head(tail(d)), nth(2, d)], xan_append_fast(head(sp), al_at(r, 1))), None)

# Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
# local
def xan_t15_norm_def(d, gt):
    return xan_t15_map_annots(d, (lambda ty: (
        lambda r:
            (tail(r) if al_truthy(head(r)) else sym("__xan_unresolved"))
    )(xan_t15_norm(ty, gt, xan_t15_budget()))))

# Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
# local
def xan_t15_finish_def(d, gt):
    nd = xan_t15_norm_def(d, gt)
    if (not (xan_t15_find_sym([nd], "__xan_unresolved") is None)):
        return xan_t15_wbad(("Unmodelled associated type binding: unresolved projection in " + format_sexp(head(tail(d)))), None)
    else:
        return xan_t15_tw_def(nd, gt)

# Emit every method of one instance as a monomorphic def.
# local
def xan_t15_emit_inst(inst, gt, acc):
    tr = (al_at(gt, 0)).get(al_at(inst, 0))
    return xan_t15_emit_methods(al_at(tr, 3), tr, inst, gt, acc)

# Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
# local
def xan_t15_emit_methods(ms, tr, inst, gt, acc):
    if (ms is None):
        return [True, acc, None, None]
    else:
        m = head(ms)
        own = al_map_get_or(al_at(inst, 2), al_at(m, 0), None)
        bm = xan_t15_bind_assocs(map_keys(al_at(tr, 2)), inst, (xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {}) if (own is None) else {}))
        d = xan_t15_subst_def((al_at(m, 4) if (own is None) else own), bm)
        r = xan_t15_finish_def(cons(head(d), cons(xan_t15_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_methods(tail(ms), tr, inst, gt, cons(al_at(r, 1), acc))

# Map each bare associated type name to the instance's binding.
# local
def xan_t15_bind_assocs(as_, inst, bm):
    if (as_ is None):
        return bm
    else:
        return xan_t15_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 3), head(as_), None)))

# Emit every instance of one constrained generic.
# local
def xan_t15_emit_gen(gr, sols, gt, acc):
    if (sols is None):
        return [True, acc, None, None]
    else:
        f = al_at(gr, 4)
        tuple_2 = xan_t15_sol_tuple(head(sols), al_at(gr, 2))
        free = xan_t15_free_vars(al_at(gr, 1), al_at(gr, 2))
        nm = xan_t15_gen_inst_name(al_at(gr, 0), tuple_2)
        d = xan_t15_subst_def(f, head(sols))
        r = xan_t15_finish_def(cons(head(d), cons((nm if (free is None) else cons(nm, xan_t15_syms(free))), tail(tail(d)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_gen(gr, tail(sols), gt, cons(al_at(r, 1), acc))

# Header variables no constraint binds (they stay ordinary type parameters of every instance).
# local
def xan_t15_free_vars(vars, cvars):
    if (vars is None):
        return None
    elif al_truthy(member(head(vars), cvars)):
        return xan_t15_free_vars(tail(vars), cvars)
    else:
        return cons(head(vars), xan_t15_free_vars(tail(vars), cvars))

# True for an impl form of a Wave-T15 trait (either shape).
# local
def xan_t15_t15_impl_p(f, gt) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h:
                            (pairp(h) and (symbolp(head(h)) and al_bool((string_downcase(str(head(h))) in al_at(gt, 0)))))
                    )((nth(2, f) if al_truthy(xan_t15_pimpl_p(f)) else head(tail(f))))
                    if (xan_proper_list_len(f) >= 2)
                    else None
                )
                if al_truthy(xan_proper_list_p(f))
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
def xan_t15_emit_form(f, gt):
    if (not pairp(f)):
        return xan_t15_wok([f], None)
    elif al_truthy(xan_t15_trait_p(f)):
        return xan_t15_wok(None, None)
    elif al_truthy(xan_t15_t15_impl_p(f, gt)):
        return xan_t15_wok(None, None)
    elif (al_truthy(xan_def_head_p(head(f))) and
        pairp(tail(f)) and
        pairp(head(tail(f))) and
        (string_downcase(str(head(head(tail(f))))) in al_at(gt, 4))):
        return xan_t15_wok(None, None)
    elif (al_truthy(xan_def_head_p(head(f))) and
        pairp(tail(f)) and
        al_truthy(xan_t15_where_hdr_p(head(tail(f))))):
        sw = xan_t15_split_where(tail(head(tail(f))), None)
        r = xan_t15_tw_def(cons(head(f), cons(xan_t15_to_shorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok([al_at(r, 1)], None)
    elif al_truthy(xan_def_head_p(head(f))):
        r = xan_t15_tw_def(f, gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok([al_at(r, 1)], None)
    elif (al_truthy(member(head(f), [sym("impl"), sym("trait")])) and al_truthy(xan_proper_list_p(f))):
        r = xan_t15_tw_members(tail(f), gt, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_wok([cons(head(f), al_at(r, 1))], None)
    else:
        return xan_t15_wok([f], None)

# Rewrite the defs among legacy impl and trait members.
# local
def xan_t15_tw_members(ms, gt, acc):
    if (not pairp(ms)):
        return [True, reverse(acc), None, None]
    elif (pairp(head(ms)) and al_truthy(xan_def_head_p(head(head(ms))))):
        r = xan_t15_tw_def(head(ms), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_tw_members(tail(ms), gt, cons(al_at(r, 1), acc))
    else:
        return xan_t15_tw_members(tail(ms), gt, cons(head(ms), acc))

# Emit a whole program for one instance universe.
# local
def xan_t15_emit_all(forms, gt, acc):
    if (forms is None):
        return [True, reverse(acc), None, None]
    else:
        r = xan_t15_emit_form(head(forms), gt)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_all(tail(forms), gt, xan_rev_append(al_at(r, 1), acc))

# Emit every Wave-T15 instance method and generic instance.
# local
def xan_t15_emit_generated(gt):
    r = xan_t15_emit_insts_of(map_keys(al_at(gt, 2)), gt, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t15_emit_gens_of(map_keys(al_at(gt, 4)), gt, al_at(r, 1))

# Instances of every trait.
# local
def xan_t15_emit_insts_of(tns, gt, acc):
    if (tns is None):
        return [True, acc, None, None]
    else:
        r = xan_t15_emit_inst_list((al_at(gt, 2)).get(head(tns)), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_insts_of(tail(tns), gt, al_at(r, 1))

# Instances of one trait.
# local
def xan_t15_emit_inst_list(is_, gt, acc):
    if (is_ is None):
        return [True, acc, None, None]
    else:
        r = xan_t15_emit_inst(head(is_), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_inst_list(tail(is_), gt, al_at(r, 1))

# Instances of every generic.
# local
def xan_t15_emit_gens_of(gns, gt, acc):
    if (gns is None):
        return [True, acc, None, None]
    else:
        gr = (al_at(gt, 4)).get(head(gns))
        r = xan_t15_emit_gen(gr, al_at(gr, 5), gt, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t15_emit_gens_of(tail(gns), gt, al_at(r, 1))

# Collect every Wave-T15 trait.
# local
def xan_t15_collect_traits(forms, gt):
    if (forms is None):
        return cons(True, gt)
    elif al_truthy(xan_t15_trait_p(head(forms))):
        return xan_let_ok((g2(xan_t15_add_trait(head(forms), gt)))(), xan_t15_collect_traits(tail(forms), g2))
    else:
        return xan_t15_collect_traits(tail(forms), gt)

# Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
# local
def xan_t15_collect_legacy(forms, gt):
    if (forms is None):
        return gt
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("impl")) and
        al_truthy(xan_proper_list_p(head(forms))) and
        (xan_proper_list_len(head(forms)) >= 2) and
        (not al_truthy(xan_t15_t15_impl_p(head(forms), gt)))):
        f = head(forms)
        pi = xan_t15_pimpl_p(f)
        h = (nth(2, f) if al_truthy(pi) else head(tail(f)))
        if (pairp(h) and symbolp(head(h)) and pairp(tail(h))):
            tn = string_downcase(str(head(h)))
            k = (
                ("ctor:" + string_downcase(str(head(head(tail(h))))))
                if (al_truthy(pi) and pairp(head(tail(h))))
                else xan_t15_tkey(head(tail(h)))
            )
            return xan_t15_collect_legacy(tail(forms), xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), map_put(al_at(gt, 5), tn, cons(k, al_map_get_or(al_at(gt, 5), tn, None))), al_at(gt, 6), al_at(gt, 7)))
        else:
            return xan_t15_collect_legacy(tail(forms), gt)
    else:
        return xan_t15_collect_legacy(tail(forms), gt)

# Collect every impl of a Wave-T15 trait.
# local
def xan_t15_collect_impls(forms, gt):
    if (forms is None):
        return cons(True, gt)
    elif al_truthy(xan_t15_t15_impl_p(head(forms), gt)):
        return xan_let_ok(
            (g2(
                (
                    xan_t15_add_pimpl(head(forms), gt)
                    if al_truthy(xan_t15_pimpl_p(head(forms)))
                    else xan_t15_add_cimpl(head(forms), gt)
                )
            ))(),
            xan_t15_collect_impls(tail(forms), g2)
        )
    else:
        return xan_t15_collect_impls(tail(forms), gt)

# Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
# local
def xan_t15_collect_psigs(forms, gt, sigs):
    if (forms is None):
        return sigs
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        (xan_proper_list_len(head(forms)) >= 4) and
        al_truthy(xan_proper_list_p(nth(2, head(forms)))) and
        (not al_truthy(xan_t15_gen_p(head(tail(head(forms))), gt)))):
        f = head(forms)
        hdr = head(tail(f))
        nm = (head(hdr) if pairp(hdr) else hdr)
        sp = xan_t15_split_tail(tail(tail(tail(f))))
        rt = (
            head(tail(head(sp)))
            if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
            else None
        )
        return xan_t15_collect_psigs(tail(forms), gt, (
            map_put(sigs, string_downcase(str(nm)), [
                (head(xan_t15_pre_vars(tail(hdr), None, None)) if pairp(hdr) else None),
                xan_t15_param_tys(nth(2, f), None),
                rt
            ])
            if symbolp(nm)
            else sigs
        ))
    else:
        return xan_t15_collect_psigs(tail(forms), gt, sigs)

# Parse every Wave-T15 constrained generic (solutions over the current instance universe).
# local
def xan_t15_collect_gens(forms, gt, gens):
    if (forms is None):
        return cons(True, gens)
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        al_truthy(xan_t15_gen_p(head(tail(head(forms))), gt)) and
        al_truthy((
            lambda sw:
                al_bool((not (pairp(tail(sw)) and
                    al_truthy(xan_t15_legacy_only_p(tail(sw), head(xan_t15_pre_vars(head(sw), None, None)), gt)) and
                    al_truthy(xan_t15_legacy_only_p(tail(xan_t15_pre_vars(head(sw), None, None)), head(xan_t15_pre_vars(head(sw), None, None)), gt)) and
                    (xan_t15_projs(tail(head(forms)), al_at(gt, 6), None) is None))))
        )(xan_t15_split_where(tail(head(tail(head(forms)))), None)))):
        return xan_let_ok(
            (gr(xan_t15_parse_gen(head(forms), gt)))(),
            xan_t15_collect_gens(tail(forms), gt, map_put(gens, al_at(gr, 0), gr))
        )
    else:
        return xan_t15_collect_gens(tail(forms), gt, gens)

# Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
# local
def xan_t15_demand(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        symbolp(head(tail(head(forms)))) and
        (xan_proper_list_len(head(forms)) >= 4)):
        d = head(forms)
        sp = xan_t15_split_tail(tail(tail(tail(d))))
        rt = (
            [head(tail(head(sp)))]
            if (pairp(head(sp)) and al_truthy(xan_arrow_sym_p(head(head(sp)))))
            else None
        )
        return xan_t15_demand(tail(forms), xan_t15_subterms(xan_append_fast(
            xan_t15_param_tys(nth(2, d), None),
            xan_append_fast(rt, xan_t15_body_annots(tail(sp), None))
        ), acc))
    else:
        return xan_t15_demand(tail(forms), acc)

# Types annotated on let binders and lambda parameters inside body forms.
# local
def xan_t15_body_annots(stk, acc):
    if (stk is None):
        return acc
    elif (not (pairp(head(stk)) and al_truthy(xan_proper_list_p(head(stk))))):
        return xan_t15_body_annots(tail(stk), acc)
    elif al_eq(head(head(stk)), sym("quote")):
        return xan_t15_body_annots(tail(stk), acc)
    elif (al_truthy(member(head(head(stk)), [sym("let"), sym("let*")])) and pairp(tail(head(stk)))):
        return xan_t15_body_annots(xan_append_fast(tail(tail(head(stk))), tail(stk)), xan_t15_binder_tys(head(tail(head(stk))), acc))
    elif (al_eq(head(head(stk)), sym("lambda")) and pairp(tail(head(stk)))):
        return xan_t15_body_annots(xan_append_fast(tail(tail(head(stk))), tail(stk)), xan_append_fast(xan_t15_param_tys(head(tail(head(stk))), None), acc))
    else:
        return xan_t15_body_annots(xan_append_fast(tail(head(stk)), tail(stk)), acc)

# Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
# local
def xan_t15_binder_tys(bs, acc):
    if (not pairp(bs)):
        return acc
    elif (pairp(head(bs)) and pairp(head(head(bs))) and pairp(tail(head(head(bs))))):
        return xan_t15_binder_tys(tail(bs), cons(head(tail(head(head(bs)))), acc))
    else:
        return xan_t15_binder_tys(tail(bs), acc)

# Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
# local
def xan_t15_subterms(stk, acc):
    if (stk is None):
        return acc
    elif (pairp(head(stk)) and al_truthy(xan_proper_list_p(head(stk))) and symbolp(head(head(stk)))):
        return xan_t15_subterms(xan_append_fast(tail(head(stk)), tail(stk)), xan_t15_add_ty(head(stk), acc))
    elif (symbolp(head(stk)) and (not (head(stk) is None)) and (not al_truthy(xan_t15_kw_p(head(stk))))):
        return xan_t15_subterms(tail(stk), xan_t15_add_ty(head(stk), acc))
    else:
        return xan_t15_subterms(tail(stk), acc)

# Add a type to a key-deduplicated list.
# local
def xan_t15_add_ty(ty, acc):
    if al_truthy(xan_t15_ty_member(xan_t15_tkey(ty), acc)):
        return acc
    else:
        return cons(ty, acc)

# True when a type with this key is present.
# local
def xan_t15_ty_member(k: str, tys) -> bool:
    if (tys is None):
        return None
    elif al_equal(xan_t15_tkey(head(tys)), k):
        return True
    else:
        return xan_t15_ty_member(k, tail(tys))

# Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
# local
def xan_t15_pimpl_cands(pats, vars, dem):
    if (pats is None):
        return [None]
    else:
        rest = xan_t15_pimpl_cands(tail(pats), vars, dem)
        here = xan_t15_pos_cands(head(pats), vars, dem, None)
        return xan_t15_cross(here, rest, None)

# Demanded types matching one pattern position.
# local
def xan_t15_pos_cands(p, vars, dem, acc):
    if (dem is None):
        return acc
    elif al_truthy(head(xan_t15_match(p, head(dem), vars, {}, {}))):
        return xan_t15_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    else:
        return xan_t15_pos_cands(p, vars, tail(dem), acc)

# Cartesian product step, capped.
# local
def xan_t15_cross(xs, rest, acc):
    if ((xs is None) or (xan_proper_list_len(acc) > 256)):
        return acc
    else:
        return xan_t15_cross(tail(xs), rest, xan_append_fast(xan_t15_cons_each(head(xs), rest, None), acc))

# Prefix one element onto each tuple.
# local
def xan_t15_cons_each(x, ts, acc):
    if (ts is None):
        return acc
    else:
        return xan_t15_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))

# Add an instance unless its tuple is already present.
# local
def xan_t15_add_inst(inst, gt):
    if ((inst is None) or (not (xan_t15_find_inst(al_at(inst, 0), al_at(inst, 1), gt) is None))):
        return gt
    else:
        return xan_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), al_at(inst, 0), xan_append_fast(al_map_get_or(al_at(gt, 2), al_at(inst, 0), None), [inst])), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))

# Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
# local
def xan_t15_instantiate(tns, dem, gt):
    if (tns is None):
        return gt
    else:
        return xan_t15_instantiate(tail(tns), dem, xan_t15_inst_pimpls((al_at(gt, 3)).get(head(tns)), dem, gt))

# Loop of xan-t15-instantiate over one trait's parameterized impls.
# local
def xan_t15_inst_pimpls(pis, dem, gt):
    if (pis is None):
        return gt
    else:
        return xan_t15_inst_pimpls(tail(pis), dem, xan_t15_inst_tuples(al_at(head(pis), 0), head(pis), xan_t15_pimpl_cands(al_at(head(pis), 2), xan_t15_map_car(al_at(head(pis), 1)), dem), gt))

# Add the instances of one parameterized impl at candidate tuples.
# local
def xan_t15_inst_tuples(tn: str, pi, tuples, gt):
    if (tuples is None):
        return gt
    else:
        return xan_t15_inst_tuples(tn, pi, tail(tuples), xan_t15_add_inst(xan_t15_pimpl_try(pi, head(tuples), gt), gt))

# A missing instance request served by a parameterized impl, or nil.
# local
def xan_t15_serve_need(need, gt):
    return xan_t15_serve_loop(al_map_get_or(al_at(gt, 3), head(need), None), tail(need), gt)

# Loop of xan-t15-serve-need.
# local
def xan_t15_serve_loop(pis, tuple_2, gt):
    if (pis is None):
        return None
    else:
        i = xan_t15_pimpl_try(head(pis), tuple_2, gt)
        if (i is None):
            return xan_t15_serve_loop(tail(pis), tuple_2, gt)
        else:
            return i

# Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
# local
def xan_t15_chk_pimpl_used(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        bad = xan_t15_unused_pimpl((al_at(gt, 3)).get(head(tns)), al_map_get_or(al_at(gt, 2), head(tns), None))
        if (bad is None):
            return xan_t15_chk_pimpl_used(tail(tns), gt)
        else:
            return cons(
                None,
                ("Verification target impl of " + head(tns) + " for (" + xan_t15_tuple_text(al_at(bad, 2)) + ") has zero checked instances")
            )

# A trait whose default methods no instance ever instantiates is a target with zero checked instances.
# local
def xan_t15_chk_default_used(tns, gt):
    if (tns is None):
        return cons(True, None)
    elif (not (xan_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)) is None)):
        return cons(
            None,
            ("Verification target default method " + xan_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)) + " of trait " + head(tns) + " has zero checked instances (every instance overrides it)")
        )
    else:
        return xan_t15_chk_default_used(tail(tns), gt)

# True when some method carries a default body.
# local
def xan_t15_has_default(ms) -> bool:
    if (ms is None):
        return None
    elif (not (al_at(head(ms), 4) is None)):
        return True
    else:
        return xan_t15_has_default(tail(ms))

# First default method that no instance inherits (each instance overrides it, or there is none), or nil.
# local
def xan_t15_unused_default(ms, is_):
    if (ms is None):
        return None
    elif ((not (al_at(head(ms), 4) is None)) and
        (not al_truthy(xan_t15_inherits_p(al_at(head(ms), 0), is_)))):
        return al_at(head(ms), 0)
    else:
        return xan_t15_unused_default(tail(ms), is_)

# True when some instance does not override method `m`.
# local
def xan_t15_inherits_p(m: str, is_) -> bool:
    if (is_ is None):
        return None
    elif (not (m in al_at(head(is_), 2))):
        return True
    else:
        return xan_t15_inherits_p(m, tail(is_))

# First parameterized impl no instance came from.
# local
def xan_t15_unused_pimpl(pis, is_):
    if (pis is None):
        return None
    elif al_truthy(xan_t15_some_inst_of(head(pis), is_)):
        return xan_t15_unused_pimpl(tail(pis), is_)
    else:
        return head(pis)

# True when some parameterized-impl instance matches this impl's patterns.
# local
def xan_t15_some_inst_of(pi, is_) -> bool:
    if (is_ is None):
        return None
    elif (al_eq(al_at(head(is_), 4), sym("param")) and
        al_truthy(head(xan_t15_match_list(al_at(pi, 2), al_at(head(is_), 1), xan_t15_map_car(al_at(pi, 1)), {}, {})))):
        return True
    else:
        return xan_t15_some_inst_of(pi, tail(is_))

# One emission round over the current universe; a missing instance a parameterized impl can supply triggers
# another round (bounded).
# local
def xan_t15_rounds(forms, gt, n: int):
    return xan_let_ok(
        (_o(xan_t15_chk_overlap(map_keys(al_at(gt, 0)), gt)))(
            _i(xan_t15_chk_all_insts(map_keys(al_at(gt, 2)), gt)),
            gens(xan_t15_collect_gens(forms, gt, {})),
            _a((xat9_audit_t15_gens(forms, gens) if al_num_eq(n, 0) else cons(True, None)))
        ),
        (
            lambda gt2:
                (
                    lambda r:
                        (
                            lambda g:
                                (xan_let_ok(
                                    (_u(xan_t15_chk_pimpl_used(map_keys(al_at(gt, 3)), gt2)))(_d(xan_t15_chk_default_used(map_keys(al_at(gt, 0)), gt2))),
                                    cons(True, xan_append_fast(al_at(r, 1), reverse(al_at(g, 1))))
                                ) if (al_truthy(al_at(r, 0)) and al_truthy(al_at(g, 0))) else (xan_t15_rounds(forms, xan_t15_add_inst(xan_t15_serve_need(al_at(g, 3), gt), gt), al_wrap((n + 1))) if ((not (al_at(g, 3) is None)) and
                                    (n < 8) and
                                    (not (xan_t15_serve_need(al_at(g, 3), gt) is None))) else cons(None, al_at(g, 1))))
                        )((xan_t15_emit_generated(gt2) if al_truthy(al_at(r, 0)) else r))
                )(xan_t15_emit_all(forms, gt2, None))
        )(xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), gens, al_at(gt, 5), al_at(gt, 6), al_at(gt, 7)))
    )

# Per-instance checks over every trait.
# local
def xan_t15_chk_all_insts(tns, gt):
    if (tns is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (_c(xan_t15_chk_insts((al_at(gt, 2)).get(head(tns)), gt)))(),
            xan_t15_chk_all_insts(tail(tns), gt)
        )

# Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
def xan_t15_alias_names(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("type")) and pairp(tail(head(forms)))):
        h = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xan_t15_alias_names(tail(forms), (map_put(acc, string_downcase(str(h)), True) if (symbolp(h) and (not (h is None))) else acc))
    else:
        return xan_t15_alias_names(tail(forms), acc)

# Lowercased names of every declared trait (Wave-T15 and legacy).
def xan_t15_trait_names(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("trait")) and pairp(tail(head(forms)))):
        h = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xan_t15_trait_names(tail(forms), (map_put(acc, string_downcase(str(h)), True) if (symbolp(h) and (not (h is None))) else acc))
    else:
        return xan_t15_trait_names(tail(forms), acc)

# True when a type expression mentions a type alias name.
def xan_t15_mentions_alias_p(ty, aliases) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_bool((string_downcase(str(ty)) in aliases))
    elif pairp(ty):
        return al_or(
            xan_t15_mentions_alias_p(head(ty), aliases),
            lambda: xan_t15_mentions_alias_p(tail(ty), aliases)
        )
    else:
        return None

# Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
# alias could hide an overlap.
def xan_t15_alias_targets(forms, aliases, tnames):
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
        if (pairp(app) and al_truthy(xan_t15_mentions_alias_p(tail(app), aliases))):
            return cons(
                None,
                ("Unmodelled trait: impl target " + format_sexp(app) + " names a type alias; write the aliased type (coherence is checked on spelled types)")
            )
        else:
            return xan_t15_alias_targets(tail(forms), aliases, tnames)
    else:
        return xan_t15_alias_targets(tail(forms), aliases, tnames)

# Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
# constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
def xan_t15_traits(forms):
    if (not al_truthy(xan_t15_traits_present_p(forms))):
        return cons(True, forms)
    else:
        return xan_let_ok(
            (_a(xan_t15_alias_targets(forms, xan_t15_alias_names(forms, {}), xan_t15_trait_names(forms, {}))))(g1(xan_t15_collect_traits(forms, xan_t15_gt({}, {}, {}, {}, {}, {}, {}, {})))),
            (
                lambda g2:
                    xan_let_ok(
                        (g3(xan_t15_collect_impls(forms, g2)))(),
                        (
                            lambda g4:
                                (
                                    lambda g5:
                                        xan_t15_rounds(forms, g5, 0)
                                )(xan_t15_instantiate(map_keys(al_at(g4, 3)), xan_t15_demand(forms, None), g4))
                        )(xan_t15_gt(al_at(g3, 0), al_at(g3, 1), al_at(g3, 2), al_at(g3, 3), al_at(g3, 4), al_at(g3, 5), al_at(g3, 6), xan_t15_collect_psigs(forms, g3, {})))
                    )
            )(xan_t15_collect_legacy(forms, g1))
        )

