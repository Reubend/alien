# [Alien pure view (python) | 231 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Test whether a string appears in a list of strings (used for reserved-name and capability-list checks).
def xa_air_l_cmod_in_str_list_p(s: str, xs: XaAirLStrList) -> bool:
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_air_l_cmod_in_str_list_p(s, tail(xs))

# Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`.
def xa_air_l_cmod_tag_sym_name(pt: str) -> str:
    low = string_downcase(pt)
    if ((al_len(low) >= 7) and al_equal(al_sub(low, 0, 7), "struct:")):
        return ("__struct_" + al_sub(low, 7, al_len(low)))
    else:
        return ("__struct_" + low)

# Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`).
def xa_air_l_cmod_body_expr(body: list[Any]):
    if (body is None):
        return None
    elif (tail(body) is None):
        return head(body)
    else:
        return cons(sym("progn"), body)

# Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters.
def xa_air_l_parse_uint_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_air_l_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        else:
            return None

# Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal.
def xa_air_l_parse_uint(s):
    if (stringp(s) and (al_len(s) > 0)):
        return xa_air_l_parse_uint_loop(s, 0, al_len(s), 0)
    else:
        return None

# Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string.
def xa_air_l_strip_opt_pfx(s):
    if (stringp(s) and (al_len(s) >= 5) and al_equal(al_sub(s, 0, 4), "opt:")):
        return xa_air_l_strip_opt_pfx(al_sub(s, 4, al_len(s)))
    else:
        return s

# True when string `s` starts with prefix `p` and carries at least one byte after it.
def xa_air_l_vn_pfx_p(s, p):
    return (al_bool((al_len(s) > al_len(p))) and al_equal(al_sub(s, 0, al_len(p)), p))

# Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
# when the suffix is not a decimal count.
def xa_air_l_vn_mk(kind, ns):
    if al_truthy(xa_vecn_sym_suffix_p(ns)):
        return cons(kind, None)
    else:
        n = xa_air_l_parse_uint(ns)
        if (n is None):
            return None
        else:
            return cons(kind, n)

# Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
# `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
# plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
def xa_air_l_vn_spec(pt):
    if (not stringp(pt)):
        return None
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "vecn:")):
        return xa_air_l_vn_mk("vec", al_sub(pt, 5, al_len(pt)))
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "f64vn:")):
        return xa_air_l_vn_mk("f64-vec", al_sub(pt, 6, al_len(pt)))
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "i64vn:")):
        return xa_air_l_vn_mk("i64-vec", al_sub(pt, 6, al_len(pt)))
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "f32vn:")):
        return xa_air_l_vn_mk("f32-vec", al_sub(pt, 6, al_len(pt)))
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "i32vn:")):
        return xa_air_l_vn_mk("i32-vec", al_sub(pt, 6, al_len(pt)))
    elif al_truthy(xa_air_l_vn_pfx_p(pt, "u8vn:")):
        return xa_air_l_vn_mk("u8-vec", al_sub(pt, 5, al_len(pt)))
    else:
        return None

# True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`.
def xa_air_l_gk_tvec_p(gk):
    return (pairp(gk) and al_eq(head(gk), sym("tvec")))

# Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard.
def xa_air_l_cmod_prim_guard_expr(var_sym, pt):
    if al_equal(pt, "i64"):
        return [sym("__xa_fixp"), var_sym]
    elif (al_equal(pt, "int") or al_equal(pt, "integer")):
        return [sym("and"), [sym("__xa_b_numberp"), var_sym], [sym("__xa_b_not"), [sym("__xa_b_f64p"), var_sym]]]
    elif (al_equal(pt, "num") or al_equal(pt, "number")):
        return [sym("or"), [sym("__xa_b_numberp"), var_sym], [sym("__xa_b_f64p"), var_sym]]
    elif al_equal(pt, "f64"):
        return [sym("__xa_b_f64p"), var_sym]
    elif al_equal(pt, "str"):
        return [sym("__xa_b_stringp"), var_sym]
    elif al_equal(pt, "sym"):
        return [sym("__xa_b_symbolp"), var_sym]
    elif al_truthy(xa_sym_lit_p(pt)):
        return xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt))
    elif al_equal(pt, "pair"):
        return [sym("__xa_b_pairp"), var_sym]
    elif al_equal(pt, "list"):
        return [sym("or"), [sym("__xa_b_null"), var_sym], [sym("__xa_b_pairp"), var_sym]]
    elif al_equal(pt, "fn"):
        return [sym("__xa_b_functionp"), var_sym]
    elif al_equal(pt, "vec"):
        return [sym("__xa_b_vecp"), var_sym]
    elif al_equal(pt, "map"):
        return [sym("__xa_b_mapp"), var_sym]
    elif al_equal(pt, "slice"):
        return [sym("__xa_b_slicep"), var_sym]
    elif al_equal(pt, "strbuf"):
        return [sym("__xa_b_strbufp"), var_sym]
    elif al_equal(pt, "ext-bytes"):
        return [sym("__xa_b_ext-bytes-p"), var_sym]
    elif al_equal(pt, "mut-bytes"):
        return [sym("__xa_b_mut-bytes-p"), var_sym]
    elif al_equal(pt, "pid"):
        return [sym("__xa_b_pidp"), var_sym]
    elif al_equal(pt, "future"):
        return [sym("__xa_b_futurep"), var_sym]
    elif al_equal(pt, "i64-vec"):
        return [sym("__xa_b_i64-vecp"), var_sym]
    elif al_equal(pt, "f64-vec"):
        return [sym("__xa_b_f64-vecp"), var_sym]
    elif al_equal(pt, "f32-vec"):
        return [sym("__xa_b_f32-vecp"), var_sym]
    elif al_equal(pt, "i32-vec"):
        return [sym("__xa_b_i32-vecp"), var_sym]
    elif al_equal(pt, "u8-vec"):
        return [sym("__xa_b_u8-vecp"), var_sym]
    else:
        return None

# Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
# the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
# scalar `h.check`, preserving the entry binding's ownership facts.
def xa_air_l_cmod_struct_guard_nonopt(var_sym, pt, cmod):
    if (not stringp(pt)):
        return None
    elif al_truthy(xa_typ_rec_code_p(pt)):
        return xa_rec_pred_call(var_sym, pt, cmod)
    elif al_truthy(xa_sym_lit_p(pt)):
        return xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt))
    elif (not (xa_air_l_vn_spec(pt) is None)):
        sp = xa_air_l_vn_spec(pt)
        if al_equal(head(sp), "vec"):
            return xa_vecn_guard_and_len(
                [sym("__xa_plain_vec_p"), var_sym],
                [sym("__xa_b_vec-len"), var_sym],
                tail(sp)
            )
        else:
            return xa_vecn_guard_and_len(
                xa_air_l_cmod_prim_guard_expr(var_sym, head(sp)),
                [sym("__xa_b_len"), var_sym],
                tail(sp)
            )
    elif ((al_len(pt) >= 5) and al_equal(al_sub(pt, 0, 4), "tup:")):
        n = xa_air_l_parse_uint(al_sub(pt, 4, al_len(pt)))
        if (n is None):
            return None
        else:
            return [
                sym("and"),
                [sym("__xa_plain_vec_p"), var_sym],
                [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), var_sym], n]
            ]
    elif al_equal(pt, "pvec"):
        return [
            sym("and"),
            [sym("__xa_plain_vec_p"), var_sym],
            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), var_sym], 5],
            [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), var_sym, 0], [sym("quote"), sym("__pvec")]],
            [
                sym("let"),
                [
                    [sym("__air_pcnt"), [sym("__xa_b_vec-ref"), var_sym, 1]],
                    [sym("__air_pshf"), [sym("__xa_b_vec-ref"), var_sym, 2]],
                    [sym("__air_proot"), [sym("__xa_b_vec-ref"), var_sym, 3]],
                    [sym("__air_ptail"), [sym("__xa_b_vec-ref"), var_sym, 4]]
                ],
                [
                    sym("and"),
                    [sym("__xa_fixp"), sym("__air_pcnt")],
                    [sym("__xa_b_fx>="), sym("__air_pcnt"), 0],
                    [sym("__xa_b_fx<="), sym("__air_pcnt"), 1152921504606846975],
                    [sym("__xa_fixp"), sym("__air_pshf")],
                    [sym("__xa_b_fx>="), sym("__air_pshf"), 5],
                    [sym("__xa_b_fx<="), sym("__air_pshf"), 60],
                    [
                        sym("if"),
                        [sym("__xa_b_fx="), sym("__air_pshf"), 60],
                        True,
                        [
                            sym("__xa_b_fx="),
                            [sym("__xa_b_fxand"), [sym("__xa_b_fxshr"), 37191016277640224, sym("__air_pshf")], 1],
                            1
                        ]
                    ],
                    [sym("__xa_b_vecp"), sym("__air_ptail")],
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__air_ptail")], 32],
                    [
                        sym("or"),
                        [sym("__xa_b_null"), sym("__air_proot")],
                        [
                            sym("and"),
                            [sym("__xa_b_vecp"), sym("__air_proot")],
                            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__air_proot")], 32]
                        ]
                    ]
                ]
            ]
        ]
    else:
        nf = xa_typ_struct_nf(pt, cmod)
        if numberp(nf):
            tsym = string_to_symbol(xa_air_l_cmod_tag_sym_name(pt))
            if (al_truthy(xa_typ_struct_all_f64_p(pt, cmod)) and (nf >= 1)):
                return [sym("__xa_raw_f64_struct_p"), var_sym, nf, [sym("quote"), tsym]]
            elif (al_truthy(xa_typ_struct_all_i64_p(pt, cmod)) and (nf >= 1)):
                return [sym("__xa_raw_i64_struct_p"), var_sym, nf, [sym("quote"), tsym]]
            else:
                return [
                    sym("and"),
                    [sym("__xa_plain_vec_p"), var_sym],
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), var_sym], (nf + 1)],
                    [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), var_sym, 0], [sym("quote"), tsym]]
                ]
        elif ((not (xa_typ_data_rec(pt, cmod) is None)) or
            ((al_len(pt) >= 4) and al_equal(al_sub(pt, 0, 4), "adt:"))):
            dpt = (
                ("data:" + al_sub(pt, 4, al_len(pt)))
                if ((al_len(pt) >= 4) and al_equal(al_sub(pt, 0, 4), "adt:"))
                else pt
            )
            drec = xa_typ_data_rec(dpt, cmod)
            if (drec is None):
                return None
            else:
                base = head(drec)
                nvars = xa_list_len(nth(1, drec))
                return [
                    sym("and"),
                    [sym("__xa_plain_vec_p"), var_sym],
                    [sym("__xa_b_fx>="), [sym("__xa_b_vec-len"), var_sym], 1],
                    [
                        sym("let"),
                        [[sym("__air_tag"), [sym("__xa_b_vec-ref"), var_sym, 0]]],
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("__xa_fixp"), sym("__air_tag")],
                                [sym("__xa_b_fx>="), sym("__air_tag"), base],
                                [sym("__xa_b_fx<"), sym("__air_tag"), (base + nvars)]
                            ],
                            [
                                sym("and"),
                                [sym("__xa_b_numberp"), sym("__air_tag")],
                                [sym("__xa_b_>="), sym("__air_tag"), base],
                                [sym("__xa_b_<"), sym("__air_tag"), (base + nvars)]
                            ]
                        ]
                    ]
                ]
        else:
            return None

# True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union.
def xa_air_l_ty_or_p(pt):
    return (pairp(pt) and al_eq(head(pt), sym("or")))

# True for a normalized nullable type `(cons 'opt inner)`.
def xa_air_l_ty_opt_p(pt):
    return (pairp(pt) and al_eq(head(pt), sym("opt")))

# Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
# `(list 'opt inner)` one.
def xa_air_l_ty_opt_inner(pt):
    d = tail(pt)
    if (not pairp(d)):
        return d
    elif (al_eq(head(d), sym("or")) or al_eq(head(d), sym("opt"))):
        return d
    elif (tail(d) is None):
        return head(d)
    else:
        return d

# Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
# `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
# single `nil` short-circuit, so one guard chain covers the whole type.
def xa_air_l_ty_flatten_loop(stk, nullable, acc):
    if (stk is None):
        return cons(nullable, reverse(acc))
    elif al_truthy(xa_air_l_ty_or_p(head(stk))):
        ms = tail(head(stk))
        if al_truthy(xa_air_proper_list_p(ms)):
            return xa_air_l_ty_flatten_loop(xa_append_fast(ms, tail(stk)), nullable, acc)
        else:
            return xa_air_l_ty_flatten_loop(tail(stk), nullable, cons(0, acc))
    elif al_truthy(xa_air_l_ty_opt_p(head(stk))):
        return xa_air_l_ty_flatten_loop(cons(xa_air_l_ty_opt_inner(head(stk)), tail(stk)), True, acc)
    elif (stringp(head(stk)) and (al_len(head(stk)) >= 5) and al_equal(al_sub(head(stk), 0, 4), "opt:")):
        return xa_air_l_ty_flatten_loop(cons(xa_air_l_strip_opt_pfx(head(stk)), tail(stk)), True, acc)
    else:
        return xa_air_l_ty_flatten_loop(tail(stk), nullable, cons(head(stk), acc))

# Flatten a normalized union or nullable type into `(nullable . member-types)`.
def xa_air_l_ty_flatten(pt):
    return xa_air_l_ty_flatten_loop([pt], None, None)

# Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
# predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
# tuple shape check (nil when it has no guard).
def xa_air_l_cmod_member_guard_expr(var_sym, m, cmod):
    if al_equal(m, 1):
        return [sym("__xa_fixp"), var_sym]
    elif (not stringp(m)):
        return None
    else:
        b = (al_sub(m, 1, al_len(m)) if ((al_len(m) > 1) and al_num_eq(al_at(m, 0), 33)) else m)
        return al_or(
            xa_air_l_cmod_prim_guard_expr(var_sym, b),
            lambda: xa_air_l_cmod_struct_guard_nonopt(var_sym, b, cmod)
        )

# Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
# an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
def xa_air_l_cmod_or_guard_loop(var_sym, ms, cmod, acc):
    if (ms is None):
        return reverse(acc)
    else:
        g = xa_air_l_cmod_member_guard_expr(var_sym, head(ms), cmod)
        if (g is None):
            return None
        else:
            return xa_air_l_cmod_or_guard_loop(var_sym, tail(ms), cmod, cons(g, acc))

# Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
# `tup:<N>`, `pvec`, struct or ADT).
def xa_air_l_cmod_str_guard_expr(var_sym, pt, cmod):
    if ((al_len(pt) >= 5) and al_equal(al_sub(pt, 0, 4), "opt:")):
        inner = xa_air_l_strip_opt_pfx(pt)
        ig = al_or(
            xa_air_l_cmod_prim_guard_expr(var_sym, inner),
            lambda: xa_air_l_cmod_struct_guard_nonopt(var_sym, inner, cmod)
        )
        if (ig is None):
            return None
        else:
            return [sym("or"), [sym("__xa_b_null"), var_sym], ig]
    else:
        return xa_air_l_cmod_struct_guard_nonopt(var_sym, pt, cmod)

# Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
# `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
def xa_air_l_cmod_struct_guard_expr(var_sym, pt, cmod):
    if stringp(pt):
        return xa_air_l_cmod_str_guard_expr(var_sym, pt, cmod)
    elif (al_truthy(xa_air_l_ty_or_p(pt)) or al_truthy(xa_air_l_ty_opt_p(pt))):
        fl = xa_air_l_ty_flatten(pt)
        gs = xa_air_l_cmod_or_guard_loop(var_sym, tail(fl), cmod, None)
        if (gs is None):
            return None
        elif (head(fl) is None):
            if (tail(gs) is None):
                return head(gs)
            else:
                return cons(sym("or"), gs)
        else:
            return cons(sym("or"), cons([sym("__xa_b_null"), var_sym], gs))
    else:
        return None

# Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning.
def xa_air_l_cmod_wrap_ret_guard(body, rtype, cmod):
    g = xa_air_l_cmod_struct_guard_expr(sym("__air_ret"), rtype, cmod)
    if (g is None):
        return body
    else:
        return [
            [
                sym("let"),
                [[sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]

# Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
# runtime guard.
def xa_air_l_cmod_has_struct_param_p(ptypes, cmod):
    if (ptypes is None):
        return None
    else:
        pt = head(ptypes)
        if (not (xa_air_l_cmod_struct_guard_expr(sym("p"), pt, cmod) is None)):
            return True
        else:
            return xa_air_l_cmod_has_struct_param_p(tail(ptypes), cmod)

# Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping.
def xa_air_l_cmod_rev_param_types(params: list[Any], ptypes: list[Any], pacc: list[Any], tacc: list[Any]) -> tuple[list[Any], list[Any]]:
    if (params is None):
        return cons(pacc, tacc)
    else:
        pt = (head(ptypes) if pairp(ptypes) else 0)
        npt = (tail(ptypes) if pairp(ptypes) else None)
        return xa_air_l_cmod_rev_param_types(tail(params), npt, cons(head(params), pacc), cons(pt, tacc))

# Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order.
def xa_air_l_cmod_wrap_param_guards_rev(rparams: list[Any], rptypes: list[Any], body: list[Any], cmod) -> list[Any]:
    if ((rparams is None) or (rptypes is None)):
        return body
    else:
        p = head(rparams)
        pt = head(rptypes)
        g0 = xa_rec_param_guard_refine(p, pt, xa_air_l_cmod_struct_guard_expr(p, pt, cmod))
        g = xa_vecn_join_guard(g0, xa_vecn_param_len_guard(p, pt, tail(rparams), tail(rptypes)))
        nbody = (
            body
            if (g is None)
            else [[sym("if"), g, xa_air_l_cmod_body_expr(body), [sym("__xa_b_error"), "Runtime type error\n"]]]
        )
        return xa_air_l_cmod_wrap_param_guards_rev(tail(rparams), tail(rptypes), nbody, cmod)

# The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
# (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
# are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
def xa_air_l_cmod_guard_reserved_names() -> XaAirLStrList:
    return [
        "__xa_b_vecp",
        "__xa_b_vec-len",
        "__xa_b_vec-ref",
        "__xa_b_eq",
        "__xa_b_fx=",
        "__xa_b_fx>=",
        "__xa_b_fx<=",
        "__xa_b_fx<",
        "__xa_fixp",
        "__xa_b_numberp",
        "__xa_b_>=",
        "__xa_b_<",
        "__xa_b_<=",
        "__xa_b_fxand",
        "__xa_b_fxshr",
        "__xa_b_null",
        "__xa_b_f64p",
        "__xa_b_stringp",
        "__xa_b_symbolp",
        "__xa_b_pairp",
        "__xa_b_not",
        "__xa_b_=",
        "__xa_b_+",
        "__xa_b_*",
        "__xa_b_fx-",
        "__xa_b_fxmod",
        "__xa_b_fx/",
        "__xa_b_functionp",
        "__xa_b_mapp",
        "__xa_b_slicep",
        "__xa_b_strbufp",
        "__xa_b_ext-bytes-p",
        "__xa_b_mut-bytes-p",
        "__xa_b_pidp",
        "__xa_b_futurep",
        "__xa_b_i64-vecp",
        "__xa_b_f64-vecp",
        "__xa_b_f32-vecp",
        "__xa_b_i32-vecp",
        "__xa_b_u8-vecp",
        "__xa_b_len",
        "__xa_b_map-has",
        "__xa_b_map-get",
        "__xa_b_map-len",
        "__xa_b_fx+",
        "__xa_b_error",
        "and",
        "or",
        "if",
        "let",
        "quote",
        "__air_ret",
        "__air_tag",
        "__air_rv",
        "__air_pcnt",
        "__air_pshf",
        "__air_proot",
        "__air_ptail",
        "__xa_plain_vec_p",
        "__xa_raw_f64_struct_p",
        "__xa_raw_i64_struct_p"
    ]

# Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
# struct/ADT guards.
def xa_air_l_cmod_any_reserved_param_p(params: list[Any]) -> bool:
    if (params is None):
        return None
    elif (symbolp(head(params)) and
        al_truthy(xa_air_l_cmod_in_str_list_p(str(head(params)), xa_air_l_cmod_guard_reserved_names()))):
        return True
    else:
        return xa_air_l_cmod_any_reserved_param_p(tail(params))

# Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
# by user parameters.
def xa_air_l_cmod_guard_fresh_params(params: list[Any], idx: int, acc: XaAirLSymList) -> XaAirLSymList:
    if (params is None):
        return reverse(acc)
    else:
        return xa_air_l_cmod_guard_fresh_params(tail(params), (idx + 1), cons(string_to_symbol(("__xa_gp" + str(idx))), acc))

# Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
# skipping a fixnum-only return guard).
def xa_air_l_cmod_raw_i64_ref_p(fname: str, body: list[Any], cmod) -> bool:
    tt = xa_cmod_typtbl(cmod)
    st = (None if (tt is None) else head(tail(tt)))
    return xa_typ_stypes_has_ri64_ref_p(fname, body, st)

# Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
# parameters accept bignums within 64-bit range.
def xa_air_l_cmod_raw_i64_ctor_p(fname: str, rtype, body, cmod):
    if (xa_typ_struct_all_i64_p(rtype, cmod) is None):
        return None
    else:
        tt = xa_cmod_typtbl(cmod)
        st = (None if (tt is None) else head(tail(tt)))
        return xa_typ_stypes_has_ri64_ctor_p(fname, body, st)

# Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
# excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
def xa_air_l_cmod_type_sym_name(tc, allowbig):
    if (al_truthy(allowbig) and al_equal(tc, 1)):
        return None
    elif ((tc is None) or al_equal(tc, 0) or al_equal(tc, "bool") or al_equal(tc, "pvec")):
        return None
    elif al_equal(tc, 1):
        return "i64"
    elif (not (xa_air_l_vn_spec(tc) is None)):
        return None
    elif al_truthy(xa_sym_lit_p(tc)):
        return None
    elif stringp(tc):
        if (((al_len(tc) >= 7) and al_equal(al_sub(tc, 0, 7), "struct:")) or
            al_truthy(xa_typ_rec_code_p(tc)) or
            ((al_len(tc) >= 4) and al_equal(al_sub(tc, 0, 4), "adt:")) or
            ((al_len(tc) >= 5) and al_equal(al_sub(tc, 0, 4), "tup:")) or
            ((al_len(tc) >= 5) and al_equal(al_sub(tc, 0, 4), "opt:"))):
            return None
        else:
            return tc
    else:
        return None

# Map a type string (stripping any leading `!`) to its canonical AIR guard kind.
def xa_air_l_cmod_guard_kind_str(s):
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        return xa_air_l_guard_kind_sym(al_sub(s, 1, al_len(s)))
    else:
        return xa_air_l_guard_kind_sym(s)

# Validate compiler-module function parameters and pair each name with its scalar AIR guard kind.
def xa_air_l_cmod_collect_params(ps, ptypes, allowbig, seen, raws_rev):
    if (ps is None):
        return xa_air_ok(cons(reverse(raws_rev), seen))
    else:
        p = head(ps)
        if (not symbolp(p)):
            return xa_air_err("air-lower: malformed parameter")
        else:
            nm = xa_air_l_var_sym_str(p)
            if (nm is None):
                return xa_air_err("air-lower: invalid parameter name")
            elif al_truthy(xa_sb_has_p(nm, seen)):
                return xa_air_err(("air-lower: duplicate parameter " + nm))
            else:
                pt = (head(ptypes) if pairp(ptypes) else 0)
                npt = (tail(ptypes) if pairp(ptypes) else None)
                ts = xa_air_l_cmod_type_sym_name(pt, allowbig)
                gk = (None if (ts is None) else xa_air_l_cmod_guard_kind_str(ts))
                return xa_air_l_cmod_collect_params(tail(ps), npt, allowbig, xa_sb_put(nm, True, seen), cons(cons(nm, gk), raws_rev))

# Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask.
def xa_air_l_cmod_caps_mask(dcaps, mask):
    if (dcaps is None):
        return xa_air_ok(mask)
    else:
        raw = head(dcaps)
        low = string_downcase(raw)
        bit = xa_air_cap_bit(low)
        if al_equal(low, "pure"):
            return xa_air_err("air-lower: !pure is removed; functions are pure by default")
        elif al_num_eq(bit, 0):
            return xa_air_err(("air-lower: unknown capability !" + raw))
        else:
            return xa_air_l_cmod_caps_mask(tail(dcaps), (mask | bit))

# Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
# Wave-T9B length-indexed vector descriptors, or ADTs.
def xa_air_l_cmod_struct_ret_guard_nonopt(pt, cmod):
    if (not stringp(pt)):
        return None
    elif al_truthy(xa_sym_lit_p(pt)):
        return [sym("symlit"), xa_sym_lit_name(pt)]
    elif al_truthy(xa_typ_rec_code_p(pt)):
        return [sym("rec"), xa_rec_code_canon(pt), xa_rec_pred_name(pt, cmod)]
    elif al_equal(pt, "pvec"):
        return [sym("pvec")]
    elif al_equal(pt, "future"):
        return "future"
    elif (not (xa_air_l_vn_spec(pt) is None)):
        sp = xa_air_l_vn_spec(pt)
        if al_equal(head(sp), "vec"):
            return [sym("tup"), tail(sp)]
        elif (tail(sp) is None):
            return xa_air_l_cmod_guard_kind_str(head(sp))
        else:
            return [sym("tvec"), head(sp), tail(sp)]
    elif ((al_len(pt) >= 5) and al_equal(al_sub(pt, 0, 4), "tup:")):
        n = xa_air_l_parse_uint(al_sub(pt, 4, al_len(pt)))
        if (n is None):
            return None
        else:
            return [sym("tup"), n]
    else:
        nf = xa_typ_struct_nf(pt, cmod)
        if numberp(nf):
            tsym = xa_air_l_cmod_tag_sym_name(pt)
            if (al_truthy(xa_typ_struct_all_f64_p(pt, cmod)) and (nf >= 1)):
                return [sym("raw-f64-struct"), nf, tsym]
            elif (al_truthy(xa_typ_struct_all_i64_p(pt, cmod)) and (nf >= 1)):
                return [sym("raw-i64-struct"), nf, tsym]
            else:
                return [sym("struct"), nf, tsym]
        elif ((not (xa_typ_data_rec(pt, cmod) is None)) or
            ((al_len(pt) >= 4) and al_equal(al_sub(pt, 0, 4), "adt:"))):
            dpt = (
                ("data:" + al_sub(pt, 4, al_len(pt)))
                if ((al_len(pt) >= 4) and al_equal(al_sub(pt, 0, 4), "adt:"))
                else pt
            )
            drec = xa_typ_data_rec(dpt, cmod)
            if (drec is None):
                return None
            else:
                return [sym("adt"), head(drec), xa_list_len(nth(1, drec))]
        else:
            return None

# Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
# descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
def xa_air_l_cmod_member_ret_guard(m, cmod):
    if al_equal(m, 1):
        return "fix"
    elif (not stringp(m)):
        return None
    else:
        return al_or(xa_air_l_cmod_struct_ret_guard_nonopt(m, cmod), lambda: xa_air_l_cmod_guard_kind_str(m))

# Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
# unconstrained, so no guard may be emitted for it).
def xa_air_l_cmod_or_ret_guard_loop(ms, cmod, acc):
    if (ms is None):
        return reverse(acc)
    else:
        d = xa_air_l_cmod_member_ret_guard(head(ms), cmod)
        if (d is None):
            return None
        else:
            return xa_air_l_cmod_or_ret_guard_loop(tail(ms), cmod, cons(d, acc))

# Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
# `(or ...)` union, or `(opt ...)` nullable return type.
def xa_air_l_cmod_struct_ret_guard(pt, cmod):
    if (al_truthy(xa_air_l_ty_or_p(pt)) or al_truthy(xa_air_l_ty_opt_p(pt))):
        fl = xa_air_l_ty_flatten(pt)
        ds = xa_air_l_cmod_or_ret_guard_loop(tail(fl), cmod, None)
        if (ds is None):
            return None
        elif (head(fl) is None):
            if (tail(ds) is None):
                return head(ds)
            else:
                return cons(sym("or"), ds)
        else:
            return [sym("opt"), (head(ds) if (tail(ds) is None) else cons(sym("or"), ds))]
    elif (not stringp(pt)):
        return None
    elif ((al_len(pt) >= 5) and al_equal(al_sub(pt, 0, 4), "opt:")):
        inner = xa_air_l_strip_opt_pfx(pt)
        ig = al_or(
            xa_air_l_cmod_struct_ret_guard_nonopt(inner, cmod),
            lambda: xa_air_l_guard_kind_sym(inner)
        )
        if (ig is None):
            return None
        else:
            return [sym("opt"), ig]
    else:
        return xa_air_l_cmod_struct_ret_guard_nonopt(pt, cmod)

# Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
# the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
# guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
# to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
def xa_air_l_cmod_guard_ret_type(fname, rtype, cmod):
    if (not (xa_cmod_declared_retcnt(fname, cmod) is None)):
        return rtype
    elif al_truthy(xa_sym_lit_p(rtype)):
        return "sym"
    elif al_truthy(xa_typ_rec_code_p(rtype)):
        return "map"
    elif (stringp(rtype) and (al_len(rtype) >= 8) and al_equal(al_sub(rtype, 0, 8), "opt:rec:")):
        return "opt:map"
    elif (al_truthy(xa_air_l_ty_or_p(rtype)) or
        al_truthy(xa_air_l_ty_opt_p(rtype)) or
        (stringp(rtype) and (al_len(rtype) >= 5) and al_equal(al_sub(rtype, 0, 4), "opt:"))):
        fl = xa_air_l_ty_flatten(rtype)
        if (not al_truthy(xa_sym_all_lit_p(tail(fl)))):
            return rtype
        elif al_truthy(head(fl)):
            return "opt:sym"
        else:
            return "sym"
    else:
        return rtype

# Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
# guards, tracing, and caps.
def xa_air_l_cmod_build_def(fname, frec, cmod, ftypes, fncaps, tfn):
    if al_equal(fname, "xa-std-lparen"):
        return xa_air_ok(["xa-std-lparen", None, 1, 0, [xa_std_lparen()], None, None, None, None, None])
    elif al_equal(fname, "xa-std-rparen"):
        return xa_air_ok(["xa-std-rparen", None, 1, 0, [xa_std_rparen()], None, None, None, None, None])
    else:
        oparams0 = nth(2, frec)
        body0 = nth(3, frec)
        obody1 = ([None] if (body0 is None) else body0)
        fthit = (None if (ftypes is None) else xa_sb_get(fname, ftypes))
        ptypes = (None if (fthit is None) else head(tail(fthit)))
        rtype = (0 if (fthit is None) else xa_air_l_cmod_guard_ret_type(fname, tail(tail(fthit)), cmod))
        sguard = xa_air_l_cmod_struct_ret_guard(rtype, cmod)
        symret = (xa_air_l_cmod_struct_guard_expr(sym("__air_ret"), rtype, cmod) if (sguard is None) else None)
        guard_p = (True if (not (symret is None)) else xa_air_l_cmod_has_struct_param_p(ptypes, cmod))
        rename_p = (xa_air_l_cmod_any_reserved_param_p(oparams0) if al_truthy(guard_p) else None)
        params0 = (xa_air_l_cmod_guard_fresh_params(oparams0, 0, None) if al_truthy(rename_p) else oparams0)
        body1 = (
            [cons(sym("let"), cons(xa_trace_param_bnds(oparams0, params0, None), obody1))]
            if al_truthy(rename_p)
            else obody1
        )
        traced_p = (xa_trace_matches_p(tfn, fname) if (not (tfn is None)) else None)
        tr = (
            xa_maybe_trace_fn(fname, params0, body1, cmod)
            if al_truthy(traced_p)
            else cons(params0, body1)
        )
        use_params = head(tr)
        body3 = tail(tr)
        body3r = xa_vecn_wrap_ret_guards(body3, rtype, symret, use_params, ptypes, cmod)
        body4 = (
            body3r
            if (not al_truthy(guard_p))
            else (
                lambda rp:
                    xa_vlin_wrap_param_guards(head(rp), tail(rp), body3r, cmod, rtype)
            )(xa_air_l_cmod_rev_param_types(use_params, ptypes, None, None))
        )
        body = xa_air_l_strip_contracts(body4)
        allowbig = xa_air_l_cmod_raw_i64_ctor_p(fname, rtype, obody1, cmod)
        pr = xa_air_l_cmod_collect_params(use_params, ptypes, allowbig, {}, None)
        if al_truthy(xa_air_err_p(pr)):
            return pr
        elif (xa_list_len(use_params) > 1030):
            return xa_air_err(("air-lower: Too many function parameters (max 1030) in " + fname))
        elif (body is None):
            return xa_air_err(("air-lower: empty body in " + fname))
        else:
            chit = (None if (fncaps is None) else xa_sb_get(fname, fncaps))
            cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
            dcaps0 = (None if (cspec is None) else head(cspec))
            need_io = (
                (traced_p if al_truthy(traced_p) else al_bool((not al_truthy(xa_trace_std_helper_p(fname)))))
                if (not (tfn is None))
                else None
            )
            dcaps = (
                cons("io", dcaps0)
                if (al_truthy(need_io) and (xa_air_l_cmod_in_str_list_p("io", dcaps0) is None))
                else dcaps0
            )
            cr = (xa_air_ok(0) if (dcaps is None) else xa_air_l_cmod_caps_mask(dcaps, 0))
            if al_truthy(xa_air_err_p(cr)):
                return cr
            else:
                pinfo = xa_air_l_finalize_params_loop(head(tail(pr)), tail(tail(pr)), 0, None, None, None)
                rsym_str = (None if (not (sguard is None)) else (None if (al_equal(rtype, 1) and al_truthy(xa_air_l_cmod_raw_i64_ref_p(fname, obody1, cmod))) else ("any" if ((al_equal(rtype, 0) or
                        al_equal(rtype, "bool") or
                        al_truthy(xa_air_l_ty_or_p(rtype)) or
                        al_truthy(xa_air_l_ty_opt_p(rtype))) and
                    al_equal(xa_cmod_declared_retcnt(fname, cmod), 1)) else xa_air_l_cmod_type_sym_name(rtype, None))))
                has_ret = (al_bool((not (sguard is None))) or al_bool((not (rsym_str is None))))
                rgk = (sguard if (not (sguard is None)) else (xa_air_l_cmod_guard_kind_str(rsym_str) if al_truthy(has_ret) else None))
                rguards = (None if (rgk is None) else [rgk])
                fbip_pn = xa_air_l_cmod_fbip_slot(fname, nth(2, pinfo), cmod)
                kst = xa_append_fast(
                    (
                        xa_air_l_cmod_raw_struct_params(use_params, ptypes, cmod, None)
                        if al_truthy(guard_p)
                        else None
                    ),
                    xa_air_l_cmod_uniq_params(fname, use_params, cmod)
                )
                sgi = (
                    [body3r, use_params, ptypes, xa_air_l_cmod_param_descs(use_params, ptypes, cmod, None), rtype]
                    if (al_truthy(guard_p) and (not al_truthy(traced_p)))
                    else None
                )
                return xa_air_ok(
                    xa_dws_def_with_info(
                        [
                            fname,
                            nth(0, pinfo),
                            1,
                            tail(cr),
                            body,
                            None,
                            nth(1, pinfo),
                            rguards,
                            has_ret,
                            nth(2, pinfo),
                            fbip_pn,
                            kst,
                            sgi
                        ],
                        fname,
                        cmod
                    )
                )

# FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
# uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
def xa_air_l_cmod_fbip_slot(fname, pnames, cmod):
    pn = (
        xa_air_l_cmod_fbip_pnames_loop(fname, pnames, cmod, None, None)
        if al_truthy(xa_cmod_o2_p(cmod))
        else None
    )
    ut = xa_cmod_utbl(cmod)
    uret = (ut if ((not (ut is None)) and al_truthy(xa_sb_has_p(" ?has_uniq", ut))) else None)
    if (uret is None):
        return pn
    elif (pn is None):
        return [None, None, uret]
    else:
        return [nth(0, pn), nth(1, pn), uret]

# Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
# affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
def xa_air_l_cmod_uniq_params(fname, params, cmod):
    uhit = xa_uq_utbl_get(fname, xa_cmod_utbl(cmod))
    if ((uhit is None) or (not pairp(tail(uhit)))):
        return None
    else:
        return xa_air_l_cmod_uniq_params_loop(params, head(tail(uhit)), None)

# Zip parameter names with their unique container kinds.
def xa_air_l_cmod_uniq_params_loop(params, puniqs, acc):
    if ((params is None) or (not pairp(puniqs))):
        return reverse(acc)
    else:
        pn = (symbol_to_string(head(params)) if symbolp(head(params)) else head(params))
        return xa_air_l_cmod_uniq_params_loop(tail(params), tail(puniqs), (cons([pn, sym("uniq"), head(puniqs)], acc) if (stringp(pn) and stringp(head(puniqs))) else acc))

# Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones.
def xa_air_l_cmod_param_descs(params, ptypes, cmod, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_air_l_cmod_param_descs(tail(params), (tail(ptypes) if pairp(ptypes) else None), cmod, cons((xa_air_l_cmod_struct_ret_guard(head(ptypes), cmod) if pairp(ptypes) else None), acc))

# Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
# fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
# whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
def xa_air_l_cmod_raw_struct_params(params, ptypes, cmod, acc):
    if ((params is None) or (not pairp(ptypes))):
        return reverse(acc)
    else:
        d = xa_air_l_cmod_struct_ret_guard(head(ptypes), cmod)
        pn = (symbol_to_string(head(params)) if symbolp(head(params)) else head(params))
        return xa_air_l_cmod_raw_struct_params(tail(params), tail(ptypes), cmod, (acc if (not (pairp(d) and stringp(pn))) else (cons([pn, 120, nth(1, d)], acc) if al_eq(head(d), sym("raw-f64-struct")) else (cons([pn, 152, nth(1, d)], acc) if al_eq(head(d), sym("raw-i64-struct")) else (cons([pn, sym("st"), cons(nth(1, d), nth(2, d))], acc) if al_eq(head(d), sym("struct")) else acc)))))

# Iterate over a compiler module's ordered function names to build normalized AIR def records and
# signature entries.
def xa_air_l_cmod_scan_defs_loop(names, funs, cmod, ftypes, fncaps, tfn, fn_sigs, defs_rev):
    if (names is None):
        return xa_air_ok(cons(fn_sigs, defs_rev))
    else:
        fname = head(names)
        fhit = xa_sb_get(fname, funs)
        if (fhit is None):
            return xa_air_l_cmod_scan_defs_loop(tail(names), funs, cmod, ftypes, fncaps, tfn, fn_sigs, defs_rev)
        elif al_truthy(xa_sb_has_p(fname, fn_sigs)):
            return xa_air_err(("air-lower: duplicate function " + fname))
        else:
            dr = xa_air_l_cmod_build_def(fname, tail(fhit), cmod, ftypes, fncaps, tfn)
            if al_truthy(xa_air_err_p(dr)):
                return dr
            else:
                d = tail(dr)
                nsigs = xa_sb_put(fname, [xa_list_len(nth(1, d)), nth(2, d), nth(3, d), nth(7, d), None], fn_sigs)
                return xa_air_l_cmod_scan_defs_loop(tail(names), funs, cmod, ftypes, fncaps, tfn, nsigs, cons(d, defs_rev))

# Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list.
def xa_air_l_cmod_parse_plist(xs, mn, pc, es):
    if ((xs is None) or (tail(xs) is None)):
        return [mn, pc, es]
    else:
        k = string_downcase(str(head(xs)))
        v = head(tail(xs))
        if (al_equal(k, "mod-name") or al_equal(k, ":mod-name")):
            return xa_air_l_cmod_parse_plist(tail(tail(xs)), (v if stringp(v) else mn), pc, es)
        elif (al_equal(k, "pure-clo") or
            al_equal(k, ":pure-clo") or
            al_equal(k, "pure-clo-verified") or
            al_equal(k, ":pure-clo-verified")):
            return xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, v, es)
        elif (al_equal(k, "ext-sigs") or al_equal(k, ":ext-sigs")):
            return xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, pc, v)
        else:
            return xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, pc, es)

# Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
# pure-clo ext-sigs)`.
def xa_air_l_cmod_parse_opts(opts):
    if (opts is None):
        return ["module", None, None]
    elif al_eq(opts, True):
        return ["module", True, None]
    elif mapp(opts):
        mn = opts.get("mod-name")
        return [(mn if stringp(mn) else "module"), opts.get("pure-clo"), opts.get("ext-sigs")]
    elif pairp(opts):
        if symbolp(head(opts)):
            return xa_air_l_cmod_parse_plist(opts, "module", None, None)
        else:
            mn = nth(0, opts)
            return [
                (mn if stringp(mn) else "module"),
                (nth(1, opts) if pairp(tail(opts)) else None),
                (nth(2, opts) if (pairp(tail(opts)) and pairp(tail(tail(opts)))) else None)
            ]
    else:
        return ["module", al_bool((not (opts is None))), None]

# True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself).
def xa_air_l_cw_list_k_p(k):
    return (
        al_equal(k, "pair") or
        (al_equal(k, "nil") or (al_equal(k, "list") or (al_equal(k, "plist") or al_equal(k, "ppair"))))
    )

def xa_air_l_cw_plist_k_p(k):
    return (al_equal(k, "nil") or (al_equal(k, "plist") or al_equal(k, "ppair")))

# True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself).
def xa_air_l_cw_num_k_p(k):
    return (
        al_equal(k, "fix") or
        (al_equal(k, "bigint") or (al_equal(k, "int") or (al_equal(k, "f64") or al_equal(k, "number"))))
    )

# True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
# `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
# for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
def xa_air_l_cw_st_p(k):
    return (pairp(k) and (al_eq(head(k), sym("s")) or al_eq(head(k), sym("r"))))

# True for an optional nullable kind `(O . inner)`.
def xa_air_l_cw_opt_p(k):
    return (pairp(k) and al_eq(head(k), sym("o")))

# Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct.
def xa_air_l_cw_st_plain_len(k):
    if (not al_truthy(xa_air_l_cw_st_p(k))):
        return None
    elif al_eq(head(k), sym("s")):
        t1 = nth(1, k)
        if al_eq(t1, sym("tup")):
            return nth(2, k)
        elif al_eq(t1, sym("struct")):
            return al_wrap((nth(2, k) + 1))
        elif al_eq(t1, sym("pvec")):
            return 5
        else:
            return None
    elif (xa_list_len(k) > 3):
        return nth(3, k)
    else:
        return None

# AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
# own subtag kind, the others are plain vectors.
def xa_air_l_cw_st_base(k):
    if (al_eq(head(k), sym("m")) or al_eq(head(k), sym("l"))):
        return "map"
    elif (al_eq(head(k), sym("s")) and al_eq(nth(1, k), sym("raw-f64-struct"))):
        return "raw-f64-struct"
    elif (al_eq(head(k), sym("s")) and al_eq(nth(1, k), sym("raw-i64-struct"))):
        return "raw-i64-struct"
    elif (al_eq(head(k), sym("s")) and al_eq(nth(1, k), sym("tvec"))):
        return nth(2, k)
    else:
        return "vec"

# Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
# `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
# unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
def xa_air_l_cw_desc_kind_nonopt(d):
    if stringp(d):
        return d
    elif al_truthy(xa_air_l_gk_or_p(d)):
        return sym("none")
    elif al_truthy(xa_air_l_gk_rec_p(d)):
        return [sym("m"), nth(1, d)]
    elif (pairp(d) and
        (al_eq(head(d), sym("raw-f64-struct")) or
            al_eq(head(d), sym("raw-i64-struct")) or
            al_eq(head(d), sym("struct")) or
            al_eq(head(d), sym("adt")) or
            al_eq(head(d), sym("pvec")) or
            al_eq(head(d), sym("tup")) or
            al_eq(head(d), sym("tvec")))):
        return cons(sym("s"), d)
    else:
        return sym("none")

# Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
# else `'none`.
def xa_air_l_cw_desc_kind(d):
    if (pairp(d) and al_eq(head(d), sym("opt"))):
        ik = xa_air_l_cw_desc_kind_nonopt(xa_air_l_gk_opt_inner(d))
        if (al_eq(ik, sym("none")) or al_equal(ik, "nil")):
            return sym("none")
        else:
            return cons(sym("o"), ik)
    else:
        return xa_air_l_cw_desc_kind_nonopt(d)

# True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
# range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
def xa_air_l_cw_st_sat_p(k, g):
    if al_equal(k, g):
        return True
    elif (pairp(k) and
        al_eq(head(k), sym("r")) and
        al_eq(head(g), sym("s")) and
        al_eq(nth(1, g), sym("adt"))):
        return (al_bool((nth(1, k) >= nth(2, g))) and al_bool((nth(2, k) < (nth(2, g) + nth(3, g)))))
    elif (al_eq(head(g), sym("s")) and al_eq(nth(1, g), sym("tup"))):
        kl = xa_air_l_cw_st_plain_len(k)
        return (numberp(kl) and al_equal(kl, nth(2, g)))
    else:
        return None

# Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
# a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
def xa_air_l_cw_st_join(a, b):
    if al_equal(a, b):
        return a
    elif (al_eq(head(a), sym("r")) and al_eq(head(b), sym("r"))):
        la = xa_air_l_cw_st_plain_len(a)
        lb = xa_air_l_cw_st_plain_len(b)
        lo = (nth(1, a) if (nth(1, a) < nth(1, b)) else nth(1, b))
        hi = (nth(2, a) if (nth(2, a) > nth(2, b)) else nth(2, b))
        if (numberp(la) and al_equal(la, lb)):
            return [sym("r"), lo, hi, la]
        else:
            return [sym("r"), lo, hi]
    elif (al_eq(head(a), sym("r")) and
        al_eq(head(b), sym("s")) and
        al_truthy(xa_air_l_cw_st_sat_p(a, b))):
        return b
    elif (al_eq(head(b), sym("r")) and
        al_eq(head(a), sym("s")) and
        al_truthy(xa_air_l_cw_st_sat_p(b, a))):
        return a
    else:
        la = xa_air_l_cw_st_plain_len(a)
        lb = xa_air_l_cw_st_plain_len(b)
        if (numberp(la) and al_equal(la, lb)):
            return [sym("s"), sym("tup"), la]
        else:
            return xa_air_l_cw_join(xa_air_l_cw_st_base(a), xa_air_l_cw_st_base(b))

# True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
# struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
# their own header subtags and fail a plain `vec` check.
def xa_air_l_cw_vec_k_p(k):
    return (
        True
        if al_equal(k, "vec")
        else (
            True
            if al_equal(k, "raw-f64-struct")
            else (
                True
                if al_equal(k, "raw-i64-struct")
                else (
                    al_bool((not (al_eq(head(k), sym("s")) and al_eq(nth(1, k), sym("tvec")))))
                    if al_truthy(xa_air_l_cw_st_p(k))
                    else None
                )
            )
        )
    )

# True for a multiple-value kind `(mv k0 k1 ...)`.
def xa_air_l_cw_mv_p(k):
    return (pairp(k) and al_eq(head(k), sym("mv")))

# Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself.
def xa_air_l_cw_k1(k):
    if (not al_truthy(xa_air_l_cw_mv_p(k))):
        return k
    elif pairp(tail(k)):
        return nth(1, k)
    else:
        return "nil"

# Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands).
def xa_air_l_cw_nonnil(k):
    k1 = xa_air_l_cw_k1(k)
    if al_equal(k1, "nil"):
        return sym("bot")
    elif al_truthy(xa_air_l_cw_opt_p(k1)):
        return tail(k1)
    elif al_equal(k1, "list"):
        return "pair"
    elif al_equal(k1, "plist"):
        return "ppair"
    else:
        return k1

# Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded).
def xa_air_l_cw_join_slots(as_, bs, acc):
    if ((as_ is None) and (bs is None)):
        return cons(sym("mv"), reverse(acc))
    elif ((as_ is None) or (bs is None)):
        return xa_air_l_cw_join_slots((tail(as_) if pairp(as_) else None), (tail(bs) if pairp(bs) else None), cons(sym("none"), acc))
    else:
        return xa_air_l_cw_join_slots(tail(as_), tail(bs), cons(xa_air_l_cw_join(head(as_), head(bs)), acc))

# Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`.
def xa_air_l_cw_wrap_opt(j):
    if (al_eq(j, sym("none")) or al_truthy(xa_air_l_cw_mv_p(j))):
        return sym("none")
    elif al_eq(j, sym("bot")):
        return "nil"
    elif (al_equal(j, "nil") or
        al_equal(j, "list") or
        al_equal(j, "plist") or
        al_truthy(xa_air_l_cw_opt_p(j))):
        return j
    elif al_equal(j, "ppair"):
        return "plist"
    elif al_equal(j, "pair"):
        return "list"
    else:
        return cons(sym("o"), j)

# Least upper bound of two non-optional, non-nil, single-value closed-world kinds.
def xa_air_l_cw_join_nonopt(a, b):
    if al_eq(a, sym("bot")):
        return b
    elif al_eq(b, sym("bot")):
        return a
    elif (al_eq(a, sym("none")) or al_eq(b, sym("none"))):
        return sym("none")
    elif al_equal(a, b):
        return a
    elif (al_truthy(xa_rec_cw_k_p(a)) or al_truthy(xa_rec_cw_k_p(b))):
        return xa_rec_cw_join_any(a, b)
    elif (al_truthy(xa_air_l_cw_st_p(a)) and al_truthy(xa_air_l_cw_st_p(b))):
        return xa_air_l_cw_st_join(a, b)
    elif al_truthy(xa_air_l_cw_st_p(a)):
        if stringp(b):
            return xa_air_l_cw_join_nonopt(xa_air_l_cw_st_base(a), b)
        else:
            return sym("none")
    elif al_truthy(xa_air_l_cw_st_p(b)):
        if stringp(a):
            return xa_air_l_cw_join_nonopt(a, xa_air_l_cw_st_base(b))
        else:
            return sym("none")
    elif ((not stringp(a)) or (not stringp(b))):
        return sym("none")
    elif (al_truthy(xa_air_l_cw_plist_k_p(a)) and al_truthy(xa_air_l_cw_plist_k_p(b))):
        return "plist"
    elif (al_truthy(xa_air_l_cw_list_k_p(a)) and al_truthy(xa_air_l_cw_list_k_p(b))):
        return "list"
    elif (al_truthy(xa_air_l_int_kind_p(a)) and al_truthy(xa_air_l_int_kind_p(b))):
        return "int"
    elif (al_truthy(xa_air_l_cw_num_k_p(a)) and al_truthy(xa_air_l_cw_num_k_p(b))):
        return "number"
    elif (al_truthy(xa_air_l_cw_vec_k_p(a)) and al_truthy(xa_air_l_cw_vec_k_p(b))):
        return "vec"
    else:
        return sym("none")

# Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
# slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
# and mixed list, number or vec family kinds widen to their AIR union.
def xa_air_l_cw_join(a, b):
    if al_eq(a, sym("bot")):
        return b
    elif al_eq(b, sym("bot")):
        return a
    elif (al_eq(a, sym("none")) or al_eq(b, sym("none"))):
        return sym("none")
    elif (al_truthy(xa_air_l_cw_mv_p(a)) or al_truthy(xa_air_l_cw_mv_p(b))):
        return xa_air_l_cw_join_slots((tail(a) if al_truthy(xa_air_l_cw_mv_p(a)) else [a]), (tail(b) if al_truthy(xa_air_l_cw_mv_p(b)) else [b]), None)
    elif al_equal(a, b):
        return a
    elif al_equal(a, "nil"):
        return xa_air_l_cw_wrap_opt(b)
    elif al_equal(b, "nil"):
        return xa_air_l_cw_wrap_opt(a)
    elif (al_truthy(xa_air_l_cw_opt_p(a)) and al_truthy(xa_air_l_cw_opt_p(b))):
        return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(tail(a), tail(b)))
    elif al_truthy(xa_air_l_cw_opt_p(a)):
        return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(tail(a), b))
    elif al_truthy(xa_air_l_cw_opt_p(b)):
        return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(a, tail(b)))
    else:
        return xa_air_l_cw_join_nonopt(a, b)

# True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
# guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
def xa_air_l_cw_sat_p(k, g):
    if al_eq(k, sym("bot")):
        return True
    elif al_truthy(xa_air_l_cw_opt_p(g)):
        if al_equal(k, "nil"):
            return True
        elif al_truthy(xa_air_l_cw_opt_p(k)):
            return xa_air_l_cw_sat_p(tail(k), tail(g))
        else:
            return xa_air_l_cw_sat_p(k, tail(g))
    elif al_truthy(xa_air_l_cw_opt_p(k)):
        return (xa_air_l_cw_sat_p(tail(k), "list") if al_equal(g, "list") else None)
    elif al_truthy(xa_rec_cw_k_p(g)):
        return xa_rec_cw_sat_p(k, g)
    elif al_truthy(xa_rec_cw_k_p(k)):
        return xa_air_l_cw_sat_p("map", g)
    elif al_truthy(xa_air_l_cw_st_p(g)):
        return xa_air_l_cw_st_sat_p(k, g)
    elif (al_truthy(xa_air_l_cw_st_p(k)) and stringp(g)):
        return xa_air_l_cw_sat_p(xa_air_l_cw_st_base(k), g)
    elif ((not stringp(k)) or (not stringp(g))):
        return None
    elif al_equal(k, g):
        return True
    elif al_equal(g, "plist"):
        return xa_air_l_cw_plist_k_p(k)
    elif al_equal(g, "pair"):
        return (al_equal(k, "pair") or al_equal(k, "ppair"))
    elif al_equal(g, "list"):
        return xa_air_l_cw_list_k_p(k)
    elif al_equal(g, "int"):
        return xa_air_l_int_kind_p(k)
    elif al_equal(g, "number"):
        return xa_air_l_cw_num_k_p(k)
    elif al_equal(g, "vec"):
        return xa_air_l_cw_vec_k_p(k)
    else:
        return None

# Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
# A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
# so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
# `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
def xa_air_l_cw_datum_kind(d):
    if (d is None):
        return "nil"
    elif f64p(d):
        return "f64"
    elif numberp(d):
        if al_truthy(xa_air_l_fixnum_fits(d)):
            return "fix"
        else:
            return "bigint"
    elif stringp(d):
        return "string"
    elif symbolp(d):
        return "symbol"
    elif (al_truthy(xa_air_l_vec_lit_head_p(d)) and al_truthy(xa_air_proper_list_p(d))):
        return [sym("s"), sym("tup"), xa_list_len(tail(d))]
    elif pairp(d):
        return "pair"
    elif vecp(d):
        return [sym("s"), sym("tup"), al_len(d)]
    else:
        return sym("none")

# Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`.
def xa_air_l_cw_fact_kind(f):
    if al_equal(f, "fix"):
        return "fix"
    elif (pairp(f) and al_equal(head(f), "kind") and pairp(tail(f)) and stringp(nth(1, f))):
        return nth(1, f)
    elif (pairp(f) and al_equal(head(f), "tag") and pairp(tail(f)) and al_equal(nth(1, f), 7)):
        return "nil"
    else:
        return sym("none")

# Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
# op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
# (`'bot` for `error`, `'none` when unknown).
def xa_air_l_cw_bi_kind(bn, argc, kinds):
    hop = (xa_air_l_unary_h_op(bn) if (not (xa_air_l_unary_h_op(bn) is None)) else (xa_air_l_binary_h_op(bn) if (not (xa_air_l_binary_h_op(bn) is None)) else (xa_air_l_ternary_h_op(bn) if (not (xa_air_l_ternary_h_op(bn) is None)) else None)))
    if (al_equal(bn, "error") or al_equal(bn, "__xa_contract_fail")):
        return sym("bot")
    elif (al_equal(bn, "not") or
        al_equal(bn, "null") or
        (not (xa_air_l_pred_kind(bn) is None)) or
        (not (xa_air_l_cmp_op(bn) is None))):
        return sym("none")
    elif al_equal(bn, "fx-"):
        return "fix"
    elif al_equal(bn, "__xa_future"):
        return "future"
    elif al_equal(bn, "vec-set"):
        k0 = (head(kinds) if pairp(kinds) else sym("none"))
        pl = xa_air_l_cw_st_plain_len(k0)
        if al_eq(k0, sym("bot")):
            return sym("bot")
        elif numberp(pl):
            return [sym("s"), sym("tup"), pl]
        else:
            return "vec"
    elif al_equal(bn, "cons"):
        k1 = (nth(1, kinds) if (pairp(kinds) and pairp(tail(kinds))) else sym("none"))
        if al_eq(k1, sym("bot")):
            return sym("bot")
        elif al_truthy(xa_air_l_cw_plist_k_p(k1)):
            return "ppair"
        else:
            return "pair"
    elif al_equal(bn, "cdr"):
        k0 = (head(kinds) if pairp(kinds) else sym("none"))
        if al_eq(k0, sym("bot")):
            return sym("bot")
        elif al_truthy(xa_air_l_cw_plist_k_p(k0)):
            return "plist"
        else:
            return sym("none")
    elif (not (hop is None)):
        return xa_air_l_cw_fact_kind(xa_air_opt_h_def_proven_fact(hop, None))
    elif al_equal(bn, "list"):
        if al_num_eq(argc, 0):
            return "nil"
        else:
            return "ppair"
    elif al_equal(bn, "vec"):
        return [sym("s"), sym("tup"), argc]
    elif (al_equal(bn, "cat") or al_equal(bn, "string-append")):
        return "string"
    elif al_equal(bn, "map"):
        return "map"
    elif al_equal(bn, "put"):
        k0 = (head(kinds) if pairp(kinds) else sym("none"))
        if al_eq(k0, sym("bot")):
            return sym("bot")
        elif al_truthy(xa_rec_cw_k_p(k0)):
            return "map"
        elif numberp(xa_air_l_cw_st_plain_len(k0)):
            return [sym("s"), sym("tup"), xa_air_l_cw_st_plain_len(k0)]
        elif (al_truthy(xa_air_l_cw_st_p(k0)) and
            al_eq(head(k0), sym("s")) and
            al_eq(nth(1, k0), sym("tvec"))):
            return k0
        elif al_truthy(xa_air_l_cw_vec_k_p(k0)):
            return "vec"
        elif (al_equal(k0, "map") or
            al_equal(k0, "i64-vec") or
            al_equal(k0, "f64-vec") or
            al_equal(k0, "f32-vec") or
            al_equal(k0, "i32-vec") or
            al_equal(k0, "u8-vec")):
            return k0
        else:
            return sym("none")
    elif al_equal(bn, "at"):
        if (not pairp(kinds)):
            return sym("none")
        elif al_eq(head(kinds), sym("bot")):
            return sym("bot")
        elif al_equal(head(kinds), "string"):
            return "fix"
        else:
            return sym("none")
    else:
        bi = xa_air_l_rt_builtin(bn)
        if (bi is None):
            return sym("none")
        else:
            return xa_word_u64_cw_rt_kind(nth(2, bi))

# Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
# every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
def xa_air_l_cw_ret_kind(nm, ctx):
    return xa_air_l_cw_ret_kind_rk(xa_sb_get_val(nm, ctx[1]), xa_sb_get_val(nm, ctx[4]))

# Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
# of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
# from a plain `symbol` body kind.
def xa_air_l_cw_ret_desc_kind(d):
    if al_truthy(xa_air_l_gk_symlit_p(d)):
        return "symbol"
    elif (al_truthy(xa_air_l_gk_or_p(d)) and al_truthy(xa_air_l_cw_all_symlit_p(tail(d)))):
        return "symbol"
    else:
        return xa_air_l_cw_desc_kind(d)

# True when every member of a non-empty union guard member list is a singleton symbol descriptor.
def xa_air_l_cw_all_symlit_p(ms):
    if (not pairp(ms)):
        return None
    elif (not al_truthy(xa_air_l_gk_symlit_p(head(ms)))):
        return None
    elif (tail(ms) is None):
        return True
    else:
        return xa_air_l_cw_all_symlit_p(tail(ms))

# xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
# already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
def xa_air_l_cw_ret_kind_rk(sig, rk):
    rg = (
        head(tail(tail(tail(sig))))
        if (pairp(sig) and pairp(tail(sig)) and pairp(tail(tail(sig))) and pairp(tail(tail(tail(sig)))))
        else None
    )
    if pairp(rg):
        if (not ((tail(rg) is None) and al_equal(nth(1, sig), 1))):
            return sym("none")
        elif stringp(head(rg)):
            if (al_equal(head(rg), "list") and (al_eq(rk, sym("bot")) or al_truthy(xa_air_l_cw_plist_k_p(rk)))):
                return rk
            else:
                return head(rg)
        else:
            return xa_air_l_cw_ret_desc_kind(head(rg))
    elif (rk is None):
        return sym("none")
    else:
        return rk

# Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
# rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
# `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
# call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
# and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
def xa_air_l_cw_ctx_set(ctx, i, v):
    return [
        (v if al_num_eq(i, 0) else ctx[0]),
        (v if al_num_eq(i, 1) else ctx[1]),
        (v if al_num_eq(i, 2) else ctx[2]),
        (v if al_num_eq(i, 3) else ctx[3]),
        (v if al_num_eq(i, 4) else ctx[4]),
        (v if al_num_eq(i, 5) else ctx[5]),
        (v if al_num_eq(i, 6) else ctx[6]),
        (v if al_num_eq(i, 7) else ctx[7]),
        (v if al_num_eq(i, 8) else ctx[8]),
        (v if al_num_eq(i, 9) else ctx[9]),
        (v if al_num_eq(i, 10) else ctx[10]),
        (v if al_num_eq(i, 11) else ctx[11]),
        (v if al_num_eq(i, 12) else ctx[12])
    ]

# Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
# mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
def xa_air_l_cw_escape(nm, ctx):
    if (al_truthy(xa_sb_has_p(nm, ctx[0])) or al_truthy(xa_cwh_elig_p(nm, ctx))):
        lg = ctx[7]
        if (not (lg is None)):
            return xa_air_l_cw_ctx_set(ctx, 7, cons(sym("log"), cons(cons(sym("esc"), nm), tail(lg))))
        elif al_truthy(xa_sb_has_p(nm, ctx[3])):
            return ctx
        else:
            return xa_air_l_cw_ctx_set(ctx, 3, xa_sb_put(nm, True, ctx[3]))
    else:
        return ctx

# While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
# inferred kind re-queues it.
def xa_air_l_cw_note_call(nm, ctx):
    return xa_air_l_cw_note_call_rk(nm, xa_sb_has_p(nm, ctx[4]), ctx)

# xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`).
def xa_air_l_cw_note_call_rk(nm, in_rk, ctx):
    cur = ctx[6]
    if ((not stringp(cur)) or (not al_truthy(in_rk))):
        return ctx
    else:
        cs = xa_sb_get_val(nm, ctx[5])
        if ((not (cs is None)) and al_truthy(xa_sb_has_p(cur, cs))):
            return ctx
        else:
            return xa_air_l_cw_ctx_set(ctx, 5, xa_sb_put(nm, xa_sb_put(cur, True, ({} if (cs is None) else cs)), ctx[5]))

# Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
# binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
def xa_air_l_cw_bind(nm, k, env, ctx):
    sq = tail(env)
    vm = head(env)
    return cons(
        cons(
            (
                vm
                if al_truthy(xa_bi_alias_p(nm))
                else map_put(vm, string_to_symbol(nm), (sym("none") if ((not (sq is None)) and al_truthy(xa_sb_has_p(nm, sq))) else xa_air_l_cw_k1(k)))
            ),
            sq
        ),
        xa_air_l_cw_escape(nm, ctx)
    )

# Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`.
def xa_air_l_cw_bind_all(names, kinds, env, ctx):
    if (names is None):
        return cons(env, ctx)
    else:
        br = xa_air_l_cw_bind(head(names), (head(kinds) if pairp(kinds) else sym("none")), env, ctx)
        return xa_air_l_cw_bind_all(tail(names), (tail(kinds) if pairp(kinds) else None), head(br), tail(br))

# Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`.
def xa_air_l_cw_bind_unknown(ps, env, ctx):
    if (not pairp(ps)):
        return cons(env, ctx)
    else:
        p = head(ps)
        nm = (symbol_to_string(p) if symbolp(p) else (symbol_to_string(head(p)) if (pairp(p) and symbolp(head(p))) else None))
        if (nm is None):
            return xa_air_l_cw_bind_unknown(tail(ps), env, ctx)
        else:
            br = xa_air_l_cw_bind(nm, sym("none"), env, ctx)
            return xa_air_l_cw_bind_unknown(tail(ps), head(br), tail(br))

# Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
# value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
def xa_air_l_cw_bind_mv(vars, p, env, ctx):
    if (not pairp(vars)):
        return cons(env, ctx)
    else:
        v = head(vars)
        nm = (symbol_to_string(v) if symbolp(v) else None)
        k = (sym("bot") if al_eq(p, sym("bot")) else ((nth(1, p) if pairp(tail(p)) else sym("none")) if al_truthy(xa_air_l_cw_mv_p(p)) else p))
        np = (sym("bot") if al_eq(p, sym("bot")) else ((cons(sym("mv"), tail(tail(p))) if pairp(tail(p)) else sym("none")) if al_truthy(xa_air_l_cw_mv_p(p)) else sym("none")))
        br = (cons(env, ctx) if (nm is None) else xa_air_l_cw_bind(nm, k, env, ctx))
        return xa_air_l_cw_bind_mv(tail(vars), np, head(br), tail(br))

# Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
# other captured variable keeps its kind).
def xa_air_l_cw_forget(names, vm):
    if (names is None):
        return vm
    else:
        sy = string_to_symbol(head(names))
        return xa_air_l_cw_forget(tail(names), (map_put(vm, sy, sym("none")) if (sy in vm) else vm))

# Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
# Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
def xa_air_l_cw_sym_kind(e, env, ctx):
    vk = head(env).get(e)
    if (not (vk is None)):
        return cons(vk, ctx)
    else:
        nm = symbol_to_string(e)
        alias = xa_bi_alias_p(nm)
        if al_truthy(alias):
            return cons("closure", ctx)
        elif al_eq(e, True):
            return cons("symbol", ctx)
        elif (al_truthy(xa_sb_has_p(nm, ctx[0])) or al_truthy(xa_cwh_elig_p(nm, ctx))):
            return cons("closure", xa_air_l_cw_escape(nm, ctx))
        elif al_truthy(xa_sb_has_p(nm, ctx[1])):
            return cons("closure", ctx)
        elif al_equal(nm, "nil"):
            return cons("nil", ctx)
        elif al_equal(nm, "t"):
            return cons("symbol", ctx)
        else:
            return cons(sym("none"), ctx)

# Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
# re-queues the rest), leaving one kind per expression on the kind stack.
def xa_air_l_cw_push_args(exprs, env, ks):
    if pairp(exprs):
        return cons(cons(sym("evs"), cons(exprs, env)), ks)
    else:
        return ks

# Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
# body yields `nil`.
def xa_air_l_cw_push_seq(body, env, ks):
    if (body is None):
        return cons([sym("push"), "nil"], ks)
    else:
        return xa_air_l_cw_push_seq_rev(reverse(body), env, ks, True)

# Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept.
def xa_air_l_cw_push_seq_rev(rbody, env, ks, last_p):
    if (rbody is None):
        return ks
    else:
        return xa_air_l_cw_push_seq_rev(tail(rbody), env, (
            cons([sym("ev"), head(rbody), env], ks)
            if al_truthy(last_p)
            else cons([sym("ev"), head(rbody), env], cons([sym("pop")], ks))
        ), None)

# Pop `n` kinds, returning `(kinds-in-push-order . rest)`.
def xa_air_l_cw_take(vs, n, acc):
    if ((n <= 0) or (vs is None)):
        return cons(acc, vs)
    else:
        return xa_air_l_cw_take(tail(vs), al_wrap((n - 1)), cons(head(vs), acc))

# Drop `n` kinds from the kind stack.
def xa_air_l_cw_drop(vs, n):
    if ((n <= 0) or (vs is None)):
        return vs
    else:
        return xa_air_l_cw_drop(tail(vs), al_wrap((n - 1)))

# Pop `n` kinds and push their join.
def xa_air_l_cw_pop_join(vs, n, acc):
    if ((n <= 0) or (vs is None)):
        return cons(acc, vs)
    else:
        return xa_air_l_cw_pop_join(tail(vs), al_wrap((n - 1)), xa_air_l_cw_join(acc, head(vs)))

# Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil.
def xa_air_l_cw_bi_head(hd, env, ctx):
    if ((hd is None) or (not symbolp(hd))):
        return None
    elif (hd in head(env)):
        return None
    else:
        hn = symbol_to_string(hd)
        if al_truthy(xa_bi_alias_p(hn)):
            return xa_bi_name(hn)
        elif al_truthy(xa_sb_has_p(hn, ctx[1])):
            return None
        else:
            return hn

# Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
# reassigned (`__xa_setq`) or unbound names alone.
def xa_air_l_cw_narrow(x, k, env):
    vm = head(env)
    cur = vm.get(x)
    sq = tail(env)
    if ((cur is None) or
        ((not (sq is None)) and al_truthy(xa_sb_has_p(symbol_to_string(x), sq))) or
        al_truthy(xa_air_l_cw_sat_p(cur, k))):
        return env
    else:
        return cons(map_put(vm, x, k), sq)

# Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
# `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
def xa_air_l_cw_refine_atom(tst, env, ctx):
    if (pairp(tst) and
        (al_eq(head(tst), sym("__xa_raw_f64_struct_p")) or
            al_eq(head(tst), sym("__xa_raw_i64_struct_p"))) and
        al_truthy(xa_air_proper_list_p(tst)) and
        al_num_eq(xa_list_len(tst), 4) and
        symbolp(nth(1, tst)) and
        (not (nth(1, tst) is None)) and
        (not al_eq(nth(1, tst), True)) and
        numberp(nth(2, tst)) and
        (not f64p(nth(2, tst))) and
        al_truthy(xa_air_l_fixnum_fits(nth(2, tst))) and
        (nth(2, tst) >= 1) and
        symbolp(xa_air_l_unwrap_tag_sym(nth(3, tst))) and
        (not (xa_air_l_unwrap_tag_sym(nth(3, tst)) is None))):
        return cons(
            xa_air_l_cw_narrow(nth(1, tst), [
                sym("s"),
                (
                    sym("raw-f64-struct")
                    if al_eq(head(tst), sym("__xa_raw_f64_struct_p"))
                    else sym("raw-i64-struct")
                ),
                nth(2, tst),
                symbol_to_string(xa_air_l_unwrap_tag_sym(nth(3, tst)))
            ], env),
            env
        )
    elif (pairp(tst) and
        al_eq(head(tst), sym("__xa_plain_vec_p")) and
        al_truthy(xa_air_proper_list_p(tst)) and
        al_num_eq(xa_list_len(tst), 2) and
        symbolp(nth(1, tst)) and
        (not (nth(1, tst) is None)) and
        (not al_eq(nth(1, tst), True))):
        return cons(xa_air_l_cw_narrow(nth(1, tst), "vec", env), env)
    elif (symbolp(tst) and (not (tst is None)) and (not al_eq(tst, True))):
        vk = head(env).get(tst)
        if al_equal(vk, "plist"):
            return cons(xa_air_l_cw_narrow(tst, "ppair", env), xa_air_l_cw_narrow(tst, "nil", env))
        elif al_equal(vk, "list"):
            return cons(xa_air_l_cw_narrow(tst, "pair", env), xa_air_l_cw_narrow(tst, "nil", env))
        elif al_truthy(xa_air_l_cw_opt_p(vk)):
            return cons(xa_air_l_cw_narrow(tst, tail(vk), env), xa_air_l_cw_narrow(tst, "nil", env))
        else:
            return cons(env, env)
    elif (pairp(tst) and
        pairp(tail(tst)) and
        (tail(tail(tst)) is None) and
        symbolp(nth(1, tst)) and
        (not (nth(1, tst) is None)) and
        (not al_eq(nth(1, tst), True))):
        bn = xa_air_l_cw_bi_head(head(tst), env, ctx)
        k = (None if (bn is None) else xa_air_l_pred_kind(bn))
        if (k is None):
            return cons(env, env)
        else:
            return cons(xa_air_l_cw_narrow(nth(1, tst), k, env), env)
    else:
        return cons(env, env)

# Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest.
def xa_air_l_cw_refine_and(conj, env, ctx):
    if (not pairp(conj)):
        return env
    else:
        return xa_air_l_cw_refine_and(tail(conj), head(xa_air_l_cw_refine_atom(head(conj), env, ctx)), ctx)

# Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form.
def xa_air_l_cw_refine(tst, env, ctx):
    bn = (
        xa_air_l_cw_bi_head(head(tst), env, ctx)
        if (pairp(tst) and al_truthy(xa_air_proper_list_p(tst)))
        else None
    )
    if ((al_equal(bn, "null") or al_equal(bn, "not")) and
        pairp(tail(tst)) and
        (tail(tail(tst)) is None)):
        r = xa_air_l_cw_refine_atom(nth(1, tst), env, ctx)
        return cons(tail(r), head(r))
    elif al_equal(bn, "and"):
        return cons(xa_air_l_cw_refine_and(tail(tst), env, ctx), env)
    else:
        return xa_air_l_cw_refine_atom(tst, env, ctx)

# Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order.
def xa_air_l_cw_and_scopes(args, env, ctx, acc):
    if (not pairp(args)):
        return acc
    else:
        return xa_air_l_cw_and_scopes(tail(args), head(xa_air_l_cw_refine_atom(head(args), env, ctx)), ctx, cons(cons(head(args), env), acc))

# Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last.
def xa_air_l_cw_push_scoped_rev(rpairs, ks, last_p):
    if (rpairs is None):
        return ks
    else:
        return xa_air_l_cw_push_scoped_rev(tail(rpairs), (
            cons([sym("ev"), head(head(rpairs)), tail(head(rpairs))], ks)
            if al_truthy(last_p)
            else cons([sym("ev"), head(head(rpairs)), tail(head(rpairs))], cons([sym("pop")], ks))
        ), None)

# Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind.
def xa_air_l_cw_push_or_rev(rargs, env, ks, last_p):
    if (rargs is None):
        return ks
    else:
        return xa_air_l_cw_push_or_rev(tail(rargs), env, cons([sym("ev"), head(rargs), env], (ks if al_truthy(last_p) else cons([sym("one-nonnil")], ks))), None)

# True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body).
def xa_air_l_cw_cond_has_def(cls, env, fn_sigs):
    if (cls is None):
        return None
    elif (pairp(head(cls)) and
        al_truthy((
            lambda tst:
                al_or(
                    xa_air_l_cw_cond_default_p(tst, head(env), fn_sigs),
                    lambda: (pairp(tail(head(cls))) and (numberp(tst) or stringp(tst)))
                )
        )(head(head(cls))))):
        return True
    else:
        return xa_air_l_cw_cond_has_def(tail(cls), env, fn_sigs)

# Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
# any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
def xa_air_l_cw_push_cond_rev(rcls, env, ctx, ks):
    if (rcls is None):
        return ks
    else:
        cl = head(rcls)
        fn_sigs = ctx[1]
        return xa_air_l_cw_push_cond_rev(tail(rcls), env, ctx, (
            cons([sym("push"), sym("none")], ks)
            if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl))))
            else (
                lambda tst:
                    (
                        lambda body:
                            (
                                lambda dflt:
                                    (cons([sym("push"), "symbol"], ks) if (al_truthy(dflt) and (body is None)) else (xa_air_l_cw_push_seq(body, env, ks) if al_truthy(dflt) else (cons([sym("ev"), tst, env], cons([sym("one")], ks)) if (body is None) else cons(
                                        [sym("ev"), tst, env],
                                        cons([sym("pop")], xa_air_l_cw_push_seq(body, head(xa_air_l_cw_refine(tst, env, ctx)), ks))
                                    ))))
                            )(al_or(
                                    xa_air_l_cw_cond_default_p(tst, head(env), fn_sigs),
                                    lambda: (al_bool((not (body is None))) and (numberp(tst) or stringp(tst)))
                                ))
                    )(tail(cl))
            )(head(cl))
        ))

# Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`).
def xa_air_l_cw_push_case_rev(rcls, env, ks):
    if (rcls is None):
        return ks
    else:
        cl = head(rcls)
        return xa_air_l_cw_push_case_rev(tail(rcls), env, (
            cons([sym("push"), sym("none")], ks)
            if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl))))
            else xa_air_l_cw_push_seq(tail(cl), env, ks)
        ))

# True when some `case` clause is a `t`/`else` default.
def xa_air_l_cw_case_has_def(cls):
    if (cls is None):
        return None
    elif (pairp(head(cls)) and al_truthy(xa_air_l_is_case_default_p(head(head(cls))))):
        return True
    else:
        return xa_air_l_cw_case_has_def(tail(cls))

# Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound.
def xa_air_l_cw_lets_step(bs, body, env, ks, vs, ctx):
    if (bs is None):
        return xa_air_l_cw_run(xa_air_l_cw_push_seq(body, env, ks), vs, ctx)
    else:
        b0 = (xa_air_l_let_bind_name(head(bs)) if pairp(bs) else None)
        if (b0 is None):
            return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        else:
            return xa_air_l_cw_ev(nth(1, b0), env, cons([sym("lets"), head(b0), tail(bs), body, env], ks), vs, ctx)

# Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
# the step head like `xa-air-l-eval-thread-step`.
def xa_air_l_cw_thread(steps, env, ks, vs, ctx):
    if (steps is None):
        return xa_air_l_cw_run(ks, vs, ctx)
    else:
        step = head(steps)
        if (pairp(step) and (not al_truthy(xa_air_proper_list_p(step)))):
            return xa_air_l_cw_run(ks, cons(sym("none"), xa_air_l_cw_drop(vs, 1)), ctx)
        else:
            hd = (head(step) if pairp(step) else step)
            eargs = (tail(step) if pairp(step) else None)
            argc = al_wrap((xa_list_len(eargs) + 1))
            k1 = cons([sym("thread"), tail(steps), env], ks)
            if ((hd is None) or (not symbolp(hd))):
                return xa_air_l_cw_run(xa_air_l_cw_push_args(cons(hd, eargs), env, cons([sym("popn"), al_wrap((argc + 1)), sym("none")], k1)), vs, ctx)
            else:
                hn = symbol_to_string(hd)
                if (hd in head(env)):
                    return xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons([sym("popn"), argc, sym("none")], k1)), vs, ctx)
                elif al_truthy(xa_bi_alias_p(hn)):
                    return xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons([sym("bit"), xa_bi_name(hn), argc], k1)), vs, ctx)
                elif al_truthy(xa_sb_has_p(hn, ctx[1])):
                    if al_num_eq(argc, nth(0, xa_sb_get_val(hn, ctx[1]))):
                        return xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons([sym("callt"), hn, argc], k1)), vs, ctx)
                    else:
                        return xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons([sym("popn"), argc, sym("none")], k1)), vs, xa_air_l_cw_escape(hn, ctx))
                else:
                    return xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons([sym("bit"), hn, argc], k1)), vs, ctx)

# Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
# function (a direct call site, or an escape on an arity mismatch), then builtin.
def xa_air_l_cw_ev_call(hd, args, argc, env, ks, vs, ctx):
    if (hd in head(env)):
        return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, ctx)
    else:
        hn = symbol_to_string(hd)
        c0 = (al_at(hn, 0) if (al_len(hn) > 0) else 0)
        is_al = (xa_bi_alias_p(hn) if al_num_eq(c0, 95) else None)
        if ((al_eq(hd, sym("vec")) or (al_truthy(is_al) and al_eq(hd, sym("__xa_b_vec")))) and
            (al_truthy(is_al) or (not al_truthy(xa_sb_has_p(hn, ctx[1])))) and
            (not (xa_air_l_cw_vec_lit_kind(args, argc) is None))):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("popn"), argc, xa_air_l_cw_vec_lit_kind(args, argc)], ks)), vs, ctx)
        elif al_truthy(is_al):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(xa_rec_cw_bi_frame(xa_bi_name(hn), args, argc), ks)), vs, ctx)
        else:
            sig = xa_sb_get_val(hn, ctx[1])
            if (sig is None):
                return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(xa_rec_cw_bi_frame(hn, args, argc), ks)), vs, ctx)
            elif al_num_eq(argc, nth(0, sig)):
                return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("call"), hn, argc, sig], ks)), vs, ctx)
            else:
                return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, xa_air_l_cw_escape(hn, ctx))

# Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass).
def xa_air_l_cw_plen(xs, n: int) -> int:
    if (xs is None):
        return n
    elif pairp(xs):
        return xa_air_l_cw_plen(tail(xs), al_wrap((n + 1)))
    else:
        return -1

# Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
# lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
def xa_air_l_cw_ev_list(e, env, ks, vs, ctx):
    return xa_air_l_cw_ev_form(e, xa_air_l_cw_plen(tail(e), 0), env, ks, vs, ctx)

# xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list).
def xa_air_l_cw_ev_form(e, argc, env, ks, vs, ctx):
    if (argc < 0):
        return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
    else:
        hd = head(e)
        args = tail(e)
        if (not symbolp(hd)):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(e, env, cons([sym("popn"), al_wrap((argc + 1)), sym("none")], ks)), vs, ctx)
        elif al_eq(hd, sym("if")):
            if ((argc < 2) or (argc > 3)):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                rf = xa_air_l_cw_refine(nth(0, args), env, ctx)
                return xa_air_l_cw_ev(nth(0, args), env, cons(
                    [sym("pop")],
                    cons(
                        [sym("ev"), nth(1, args), head(rf)],
                        cons(
                            ([sym("ev"), nth(2, args), tail(rf)] if al_num_eq(argc, 3) else [sym("push"), "nil"]),
                            cons([sym("join"), 2], ks)
                        )
                    )
                ), vs, ctx)
        elif al_eq(hd, sym("let")):
            sp = (xa_air_l_cw_let_split(head(args), None, None) if pairp(args) else sym("bad"))
            if al_eq(sp, sym("bad")):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                return xa_air_l_cw_run(xa_air_l_cw_push_args(tail(sp), env, cons([sym("letb"), head(sp), tail(args), env], ks)), vs, ctx)
        elif al_eq(hd, sym("let*")):
            if (pairp(args) and al_truthy(xa_air_proper_list_p(head(args)))):
                return xa_air_l_cw_lets_step(head(args), tail(args), env, ks, vs, ctx)
            else:
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        elif al_eq(hd, sym("cond")):
            hasdef = xa_air_l_cw_cond_has_def(args, env, ctx[1])
            tail_2 = (
                cons([sym("join"), argc], ks)
                if al_truthy(hasdef)
                else cons([sym("push"), "nil"], cons([sym("join"), al_wrap((argc + 1))], ks))
            )
            return xa_air_l_cw_run(xa_air_l_cw_push_cond_rev(reverse(args), env, ctx, tail_2), vs, ctx)
        elif al_eq(hd, sym("quote")):
            return xa_air_l_cw_run(ks, cons((xa_air_l_cw_datum_kind(head(args)) if al_num_eq(argc, 1) else sym("none")), vs), ctx)
        elif al_eq(hd, sym("and")):
            if (args is None):
                return xa_air_l_cw_run(ks, cons("symbol", vs), ctx)
            elif (tail(args) is None):
                return xa_air_l_cw_ev(head(args), env, ks, vs, ctx)
            else:
                return xa_air_l_cw_run(xa_air_l_cw_push_scoped_rev(xa_air_l_cw_and_scopes(args, env, ctx, None), cons([sym("push"), "nil"], cons([sym("join"), 2], ks)), True), vs, ctx)
        elif al_eq(hd, sym("or")):
            if (args is None):
                return xa_air_l_cw_run(ks, cons("nil", vs), ctx)
            else:
                return xa_air_l_cw_run(xa_air_l_cw_push_or_rev(reverse(args), env, cons([sym("join"), argc], ks), True), vs, ctx)
        elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
            return xa_air_l_cw_run(xa_air_l_cw_push_seq(args, env, ks), vs, ctx)
        elif al_eq(hd, sym("case")):
            if (argc < 1):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                cls = tail(args)
                ncl = xa_list_len(cls)
                tail_2 = (
                    cons([sym("join"), ncl], ks)
                    if al_truthy(xa_air_l_cw_case_has_def(cls))
                    else cons([sym("push"), "nil"], cons([sym("join"), al_wrap((ncl + 1))], ks))
                )
                return xa_air_l_cw_ev(head(args), env, cons([sym("pop")], xa_air_l_cw_push_case_rev(reverse(cls), env, tail_2)), vs, ctx)
        elif al_eq(hd, sym("__xa_vec_lit")):
            k = (
                [sym("r"), head(args), head(args), argc]
                if ((argc >= 1) and
                    numberp(head(args)) and
                    (not f64p(head(args))) and
                    al_truthy(xa_air_l_fixnum_fits(head(args))))
                else [sym("s"), sym("tup"), argc]
            )
            return xa_air_l_cw_run(ks, cons(k, vs), ctx)
        elif al_eq(hd, sym("__xa_uniq")):
            if (argc >= 2):
                return xa_air_l_cw_ev(nth(1, args), env, ks, vs, ctx)
            else:
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        elif al_eq(hd, sym("lambda")):
            if ((argc < 2) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                lsq = xa_air_l_scan_setq_names(tail(args))
                lvm = (head(env) if (lsq is None) else xa_air_l_cw_forget(map_keys(lsq), head(env)))
                br = xa_air_l_cw_bind_unknown(head(args), cons(lvm, lsq), ctx)
                return xa_air_l_cw_run(xa_air_l_cw_push_seq(tail(args), head(br), cons([sym("popn"), 1, "closure"], ks)), vs, tail(br))
        elif al_eq(hd, sym("values")):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("values"), argc], ks)), vs, ctx)
        elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
            if ((argc < 2) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                return xa_air_l_cw_ev(nth(1, args), env, cons([sym("mvbind"), head(args), tail(tail(args)), env], ks), vs, ctx)
        elif al_eq(hd, sym("->>")):
            if (argc < 1):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                return xa_air_l_cw_ev(head(args), env, cons([sym("thread"), tail(args), env], ks), vs, ctx)
        elif al_eq(hd, sym("__xa_setq")):
            if al_num_eq(argc, 2):
                return xa_air_l_cw_ev(nth(1, args), env, cons([sym("popn"), 1, sym("none")], ks), vs, ctx)
            else:
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        elif (al_eq(hd, sym("__xa_raw_f64_struct")) or al_eq(hd, sym("__xa_raw_i64_struct"))):
            if (argc < 1):
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            else:
                return xa_air_l_cw_run(xa_air_l_cw_push_args(tail(args), env, cons(
                    [
                        sym("popn"),
                        al_wrap((argc - 1)),
                        xa_air_l_cw_raw_ctor_kind(al_eq(hd, sym("__xa_raw_f64_struct")), args, argc)
                    ],
                    ks
                )), vs, ctx)
        elif al_eq(hd, sym("__xa_raw_f64_ref")):
            if al_num_eq(argc, 2):
                return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("rawref"), nth(1, args)], ks)), vs, ctx)
            else:
                return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        elif (al_eq(hd, sym("__xa_while")) or
            al_eq(hd, sym("__xa_raw_i64_ref")) or
            al_eq(hd, sym("__xa_plain_vec_p")) or
            al_eq(hd, sym("__xa_raw_f64_struct_p")) or
            al_eq(hd, sym("__xa_raw_i64_struct_p")) or
            al_eq(hd, sym("__xa_lam_ret"))):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, ctx)
        elif al_eq(hd, sym("catch-return")):
            return xa_air_l_cw_run(xa_air_l_cw_push_seq(args, env, cons([sym("popn"), 1, sym("none")], ks)), vs, ctx)
        elif al_eq(hd, sym("return-val")):
            return xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons([sym("popn"), argc, sym("bot")], ks)), vs, ctx)
        elif (al_eq(hd, sym("def")) or
            al_eq(hd, sym("def-")) or
            al_eq(hd, sym("defun")) or
            al_eq(hd, sym("defun-local")) or
            al_eq(hd, sym("export"))):
            return xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        else:
            return xa_air_l_cw_ev_call(hd, args, argc, env, ks, vs, ctx)

# Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume.
def xa_air_l_cw_ev(e, env, ks, vs, ctx):
    if (e is None):
        return xa_air_l_cw_run(ks, cons("nil", vs), ctx)
    elif symbolp(e):
        vk = head(env).get(e)
        if (not (vk is None)):
            return xa_air_l_cw_run(ks, cons(vk, vs), ctx)
        else:
            r = xa_air_l_cw_sym_kind(e, env, ctx)
            return xa_air_l_cw_run(ks, cons(head(r), vs), tail(r))
    elif pairp(e):
        return xa_air_l_cw_ev_list(e, env, ks, vs, ctx)
    else:
        return xa_air_l_cw_run(ks, cons(xa_air_l_cw_datum_kind(e), vs), ctx)

# Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard.
def xa_air_l_cw_and_proofs(pg, kinds, old, acc):
    if (pg is None):
        return reverse(acc)
    else:
        ok = (
            (
                (
                    True
                    if (head(pg) is None)
                    else xa_air_l_cw_sat_p((xa_air_l_cw_k1(head(kinds)) if pairp(kinds) else sym("none")), head(pg))
                )
                if al_truthy(head(old))
                else None
            )
            if pairp(old)
            else None
        )
        return xa_air_l_cw_and_proofs(tail(pg), (tail(kinds) if pairp(kinds) else None), (tail(old) if pairp(old) else None), cons((True if al_truthy(ok) else None), acc))

# Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
# guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
def xa_air_l_cw_record(nm, kinds, ctx0):
    lg = ctx0[7]
    if (not (lg is None)):
        if (al_truthy(xa_sb_has_p(nm, ctx0[0])) or al_truthy(xa_cwh_elig_p(nm, ctx0))):
            return xa_air_l_cw_ctx_set(ctx0, 7, cons(sym("log"), cons(cons(sym("rec"), cons(nm, kinds)), tail(lg))))
        else:
            return ctx0
    else:
        ctx1 = xa_cwh_note(nm, kinds, ctx0)
        cs = ctx1[12]
        cand_p = xa_sb_has_p(nm, ctx1[0])
        ctx = (
            ctx1
            if ((not al_truthy(cand_p)) or al_truthy(xa_sb_has_p(nm, cs)))
            else xa_air_l_cw_ctx_set(ctx1, 12, xa_sb_put(nm, True, cs))
        )
        pg = xa_sb_get_val(nm, ctx[0])
        if (not (pg is None)):
            old = xa_sb_get_val(nm, ctx[2])
            np = xa_air_l_cw_and_proofs(pg, kinds, old, None)
            if al_equal(np, old):
                return ctx
            else:
                return xa_air_l_cw_ctx_set(ctx, 2, xa_sb_put(nm, np, ctx[2]))
        else:
            return ctx

# Single-value views of a kind list (builtin arguments).
def xa_air_l_cw_k1_all(ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_air_l_cw_k1_all(tail(ks), cons(xa_air_l_cw_k1(head(ks)), acc))

# True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
# (`list`, `vec`); every other builtin's result kind depends on its name alone.
def xa_air_l_cw_bi_dep_p(bn):
    return (
        al_equal(bn, "put") or
        (
            al_equal(bn, "at") or
            (
                al_equal(bn, "list") or
                (
                    al_equal(bn, "vec") or
                    (al_equal(bn, "vec-set") or (al_equal(bn, "cons") or al_equal(bn, "cdr")))
                )
            )
        )
    )

# Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
# nil, so a nil read is a miss). Returns `(kind . ctx)`.
def xa_air_l_cw_bi_memo(bn, ctx):
    hit = xa_sb_get_val(bn, ctx[8])
    if (not (hit is None)):
        return cons(hit, ctx)
    else:
        k = xa_air_l_cw_bi_kind(bn, 0, None)
        return cons(k, xa_air_l_cw_ctx_set(ctx, 8, xa_sb_put(bn, k, ctx[8])))

# Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
# `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
def xa_air_l_cw_run(ks, vs, ctx):
    if (ks is None):
        return cons(vs, ctx)
    else:
        fr = head(ks)
        rem = tail(ks)
        tag = head(fr)
        if al_eq(tag, sym("ev")):
            d = tail(fr)
            return xa_air_l_cw_ev(head(d), head(tail(d)), rem, vs, ctx)
        elif al_eq(tag, sym("evs")):
            d = tail(fr)
            xs = head(d)
            env = tail(d)
            return xa_air_l_cw_ev(head(xs), env, (cons(cons(sym("evs"), cons(tail(xs), env)), rem) if pairp(tail(xs)) else rem), vs, ctx)
        elif al_eq(tag, sym("pop")):
            return xa_air_l_cw_run(rem, tail(vs), ctx)
        elif al_eq(tag, sym("push")):
            return xa_air_l_cw_run(rem, cons(head(tail(fr)), vs), ctx)
        elif al_eq(tag, sym("one")):
            return xa_air_l_cw_run(rem, cons(xa_air_l_cw_k1(head(vs)), tail(vs)), ctx)
        elif al_eq(tag, sym("one-nonnil")):
            return xa_air_l_cw_run(rem, cons(xa_air_l_cw_nonnil(head(vs)), tail(vs)), ctx)
        elif al_eq(tag, sym("popn")):
            d = tail(fr)
            return xa_air_l_cw_run(rem, cons(head(tail(d)), xa_air_l_cw_drop(vs, head(d))), ctx)
        elif al_eq(tag, sym("join")):
            pr = xa_air_l_cw_pop_join(vs, head(tail(fr)), sym("bot"))
            return xa_air_l_cw_run(rem, cons(head(pr), tail(pr)), ctx)
        elif al_eq(tag, sym("bi")):
            d = tail(fr)
            bn = head(d)
            n = head(tail(d))
            if al_truthy(xa_air_l_cw_bi_dep_p(bn)):
                pr = xa_air_l_cw_take(vs, n, None)
                return xa_air_l_cw_run(rem, cons(xa_air_l_cw_bi_kind(bn, n, xa_air_l_cw_k1_all(head(pr), None)), tail(pr)), ctx)
            else:
                mk = xa_air_l_cw_bi_memo(bn, ctx)
                return xa_air_l_cw_run(rem, cons(head(mk), xa_air_l_cw_drop(vs, n)), tail(mk))
        elif al_eq(tag, sym("bit")):
            if al_truthy(xa_air_l_cw_bi_dep_p(nth(1, fr))):
                pr = xa_air_l_cw_take(vs, al_wrap((nth(2, fr) - 1)), None)
                prev = (head(tail(pr)) if pairp(tail(pr)) else sym("none"))
                return xa_air_l_cw_run(rem, cons(
                    xa_air_l_cw_bi_kind(nth(1, fr), nth(2, fr), xa_air_l_cw_k1_all(xa_append_fast(head(pr), [prev]), None)),
                    xa_air_l_cw_drop(tail(pr), 1)
                ), ctx)
            else:
                mk = xa_air_l_cw_bi_memo(nth(1, fr), ctx)
                return xa_air_l_cw_run(rem, cons(head(mk), xa_air_l_cw_drop(vs, nth(2, fr))), tail(mk))
        elif al_eq(tag, sym("call")):
            d = tail(fr)
            nm = head(d)
            pr = xa_air_l_cw_take(vs, head(tail(d)), None)
            rk = xa_sb_get_val(nm, ctx[4])
            return xa_air_l_cw_run(rem, cons(xa_air_l_cw_ret_kind_rk(head(tail(tail(d))), rk), tail(pr)), xa_air_l_cw_note_call_rk(nm, al_bool((not (rk is None))), xa_air_l_cw_record(nm, head(pr), ctx)))
        elif al_eq(tag, sym("callt")):
            pr = xa_air_l_cw_take(vs, al_wrap((nth(2, fr) - 1)), None)
            prev = (head(tail(pr)) if pairp(tail(pr)) else sym("none"))
            return xa_air_l_cw_run(rem, cons(xa_air_l_cw_ret_kind(nth(1, fr), ctx), xa_air_l_cw_drop(tail(pr), 1)), xa_air_l_cw_note_call(nth(1, fr), xa_air_l_cw_record(nth(1, fr), xa_append_fast(head(pr), [prev]), ctx)))
        elif al_eq(tag, sym("values")):
            pr = xa_air_l_cw_take(vs, nth(1, fr), None)
            return xa_air_l_cw_run(rem, cons(cons(sym("mv"), xa_air_l_cw_k1_all(head(pr), None)), tail(pr)), ctx)
        elif al_eq(tag, sym("rawref")):
            obj = xa_air_l_cw_k1(nth(1, vs))
            idx = nth(1, fr)
            return xa_air_l_cw_run(rem, cons(
                (sym("bot") if al_eq(obj, sym("bot")) else (sym("none") if (not (numberp(idx) and (not f64p(idx)) and al_truthy(xa_air_l_fixnum_fits(idx)) and (idx >= 1))) else ("f64" if (al_equal(obj, "raw-f64-struct") or
                    (al_truthy(xa_air_l_cw_st_p(obj)) and al_equal(xa_air_l_cw_st_base(obj), "raw-f64-struct"))) else sym("none")))),
                xa_air_l_cw_drop(vs, 2)
            ), ctx)
        elif al_eq(tag, sym("letb")):
            names = nth(1, fr)
            pr = xa_air_l_cw_take(vs, xa_list_len(names), None)
            br = xa_air_l_cw_bind_all(names, head(pr), nth(3, fr), ctx)
            return xa_air_l_cw_run(xa_air_l_cw_push_seq(nth(2, fr), head(br), rem), tail(pr), tail(br))
        elif al_eq(tag, sym("lets")):
            br = xa_air_l_cw_bind(nth(1, fr), head(vs), nth(4, fr), ctx)
            return xa_air_l_cw_lets_step(nth(2, fr), nth(3, fr), head(br), rem, tail(vs), tail(br))
        elif al_eq(tag, sym("mvbind")):
            br = xa_air_l_cw_bind_mv(nth(1, fr), head(vs), nth(3, fr), ctx)
            return xa_air_l_cw_run(xa_air_l_cw_push_seq(nth(2, fr), head(br), rem), tail(vs), tail(br))
        elif al_eq(tag, sym("thread")):
            return xa_air_l_cw_thread(nth(1, fr), nth(2, fr), rem, vs, ctx)
        elif (al_eq(tag, sym("rput")) or
            al_eq(tag, sym("rget")) or
            al_eq(tag, sym("rlit")) or
            al_eq(tag, sym("vop"))):
            r = xa_rec_cw_step(fr, vs, ctx)
            return xa_air_l_cw_run(rem, head(r), tail(r))
        else:
            return xa_air_l_cw_run(rem, vs, ctx)

# Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`).
# !unique: vm: !map, -> !map
def xa_air_l_cw_param_env(rnames, pguards, sq, vm: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(rnames)):
        return vm
    else:
        nm = head(rnames)
        g = (head(pguards) if pairp(pguards) else None)
        k = (sym("none") if ((g is None) or ((not (sq is None)) and al_truthy(xa_sb_has_p(nm, sq)))) else g)
        return xa_air_l_cw_param_env(tail(rnames), (tail(pguards) if pairp(pguards) else None), sq, (vm if al_truthy(xa_bi_alias_p(nm)) else map_put(vm, string_to_symbol(nm), k)))

# Mark candidates shadowed by a definition's parameter names as escaped.
def xa_air_l_cw_mark_names(rnames, ctx):
    if (not pairp(rnames)):
        return ctx
    else:
        return xa_air_l_cw_mark_names(tail(rnames), (xa_air_l_cw_escape(head(rnames), ctx) if stringp(head(rnames)) else ctx))

# Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
# body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
def xa_air_l_cw_walk_def_sq(d, sq, ctx):
    body = nth(4, d)
    rnames = nth(9, d)
    env = cons(
        xa_air_l_cw_param_env(rnames, xa_cwh_guards(nth(0, d), xa_air_l_cw_guards(d), ctx), sq, {}),
        sq
    )
    r = xa_air_l_cw_run(xa_air_l_cw_push_seq(body, env, None), None, xa_air_l_cw_mark_names(rnames, ctx))
    return cons((head(head(r)) if pairp(head(r)) else sym("none")), tail(r))

# Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
# `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
def xa_air_l_cw_scan_defs(defs, sqs, ctx, bks):
    if (defs is None):
        return cons(ctx, bks)
    else:
        r = xa_air_l_cw_walk_def_sq(head(defs), head(sqs), ctx)
        nm = nth(0, head(defs))
        return xa_air_l_cw_scan_defs(tail(defs), tail(sqs), tail(r), (bks if (not stringp(nm)) else (xa_sb_put(nm, sym("none"), bks) if al_truthy(xa_sb_has_p(nm, bks)) else xa_sb_put(nm, head(r), bks))))

# The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order.
def xa_air_l_cw_setq_sets(defs, acc):
    if (defs is None):
        return reverse(acc)
    else:
        return xa_air_l_cw_setq_sets(tail(defs), cons(xa_air_l_scan_setq_names(nth(4, head(defs))), acc))

# Def records with optional field 12 (struct guard info, used only by this analysis) dropped.
def xa_air_l_cw_strip_defs(defs, acc):
    if (defs is None):
        return reverse(acc)
    else:
        return xa_air_l_cw_strip_defs(tail(defs), cons(xa_dws_def_keep(head(defs), xa_air_l_cw_first_n(head(defs), 12, None)), acc))

# Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
# Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
# Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
def xa_air_l_cw_infer_defs(defs, sqs, dm, acc):
    if (defs is None):
        return cons(dm, reverse(acc))
    else:
        d = head(defs)
        rg = nth(7, d)
        list_rg = (pairp(rg) and (al_bool((tail(rg) is None)) and al_equal(head(rg), "list")))
        if ((not (nth(5, d) is None)) or
            (pairp(rg) and (not al_truthy(list_rg))) or
            (not stringp(nth(0, d))) or
            al_truthy(xa_sb_has_p(nth(0, d), dm))):
            return xa_air_l_cw_infer_defs(tail(defs), tail(sqs), dm, acc)
        else:
            return xa_air_l_cw_infer_defs(tail(defs), tail(sqs), xa_sb_put(nth(0, d), cons(d, head(sqs)), dm), cons(nth(0, d), acc))

# Seed every inferred definition's return kind to `'bot` (least fixpoint start).
def xa_air_l_cw_bot_kinds(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_l_cw_bot_kinds(tail(names), xa_sb_put(head(names), sym("bot"), acc))

# Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
# with flag `tl`, every other element (an improper tail atom included) non-tail.
def xa_air_l_cw_tself_seq(forms, tl, stk):
    if (forms is None):
        return stk
    elif (not pairp(forms)):
        return cons(cons(forms, None), stk)
    elif (tail(forms) is None):
        return cons(cons(head(forms), tl), stk)
    else:
        return xa_air_l_cw_tself_seq(tail(forms), tl, cons(cons(head(forms), None), stk))

# Push every element of a (possibly improper) list onto the tail-self worklist as non-tail.
def xa_air_l_cw_tself_all(xs, stk):
    if (xs is None):
        return stk
    elif (not pairp(xs)):
        return cons(cons(xs, None), stk)
    else:
        return xa_air_l_cw_tself_all(tail(xs), cons(cons(head(xs), None), stk))

# Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail).
def xa_air_l_cw_tself_cond(cls, tl, stk):
    if (not pairp(cls)):
        return xa_air_l_cw_tself_all(cls, stk)
    else:
        cl = head(cls)
        return xa_air_l_cw_tself_cond(tail(cls), tl, (
            cons(cons(head(cl), None), xa_air_l_cw_tself_seq(tail(cl), tl, stk))
            if (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)) and pairp(tail(cl)))
            else cons(cons(cl, None), stk)
        ))

# Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail).
def xa_air_l_cw_tself_case(cls, tl, stk):
    if (not pairp(cls)):
        return xa_air_l_cw_tself_all(cls, stk)
    else:
        cl = head(cls)
        return xa_air_l_cw_tself_case(tail(cls), tl, (
            xa_air_l_cw_tself_seq(tail(cl), tl, stk)
            if (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))
            else cons(cons(cl, None), stk)
        ))

# Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
# of a tail-position call.
def xa_air_l_cw_tself_loop(stk, self):
    if (stk is None):
        return True
    else:
        it = head(stk)
        e = head(it)
        tl = tail(it)
        rem = tail(stk)
        if al_eq(e, self):
            return None
        elif (not pairp(e)):
            return xa_air_l_cw_tself_loop(rem, self)
        else:
            hd = head(e)
            args = tail(e)
            argc = xa_air_l_cw_plen(args, 0)
            if (argc < 0):
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self)
            elif al_eq(hd, self):
                if al_truthy(tl):
                    return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(args, rem), self)
                else:
                    return None
            elif al_eq(hd, sym("quote")):
                return xa_air_l_cw_tself_loop(rem, self)
            elif (al_eq(hd, sym("if")) and (al_num_eq(argc, 2) or al_num_eq(argc, 3))):
                return xa_air_l_cw_tself_loop(cons(cons(head(args), None), xa_air_l_cw_tself_seq_all(tail(args), tl, rem)), self)
            elif al_eq(hd, sym("cond")):
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_cond(args, tl, rem), self)
            elif (al_eq(hd, sym("case")) and (argc >= 1)):
                return xa_air_l_cw_tself_loop(cons(cons(head(args), None), xa_air_l_cw_tself_case(tail(args), tl, rem)), self)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))) and (argc >= 1)):
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_binds(head(args), xa_air_l_cw_tself_seq(tail(args), tl, rem)), self)
            elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and (argc >= 2)):
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(head(args), cons(cons(nth(1, args), None), xa_air_l_cw_tself_seq(tail(tail(args)), tl, rem))), self)
            elif (al_eq(hd, sym("progn")) or
                al_eq(hd, sym("with-arena")) or
                al_eq(hd, sym("and")) or
                al_eq(hd, sym("or"))):
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(args, tl, rem), self)
            else:
                return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self)

# Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
# non-tail, so a binding is never mistaken for a form headed by its name.
def xa_air_l_cw_tself_binds(bs, stk):
    if (not pairp(bs)):
        if (bs is None):
            return stk
        else:
            return cons(cons(bs, None), stk)
    elif pairp(head(bs)):
        return xa_air_l_cw_tself_binds(tail(bs), xa_air_l_cw_tself_all(head(bs), stk))
    else:
        return xa_air_l_cw_tself_binds(tail(bs), cons(cons(head(bs), None), stk))

# Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches).
def xa_air_l_cw_tself_seq_all(xs, tl, stk):
    if pairp(xs):
        return xa_air_l_cw_tself_seq_all(tail(xs), tl, cons(cons(head(xs), tl), stk))
    else:
        return stk

# True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
# the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
# new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
# it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
# and events and changes nothing, so xa-air-l-cw-fix skips it.
def xa_air_l_cw_tail_self_p(nm, body):
    return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(body, True, None), string_to_symbol(nm))

# Copy of a name list without `nm`.
def xa_air_l_cw_drop_name(names, nm, acc):
    if (names is None):
        return reverse(acc)
    elif al_equal(head(names), nm):
        return xa_air_l_cw_drop_name(tail(names), nm, acc)
    else:
        return xa_air_l_cw_drop_name(tail(names), nm, cons(head(names), acc))

# Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`.
def xa_air_l_cw_enqueue(names, q, qs):
    if (names is None):
        return cons(q, qs)
    elif al_truthy(xa_sb_has_p(head(names), qs)):
        return xa_air_l_cw_enqueue(tail(names), q, qs)
    else:
        return xa_air_l_cw_enqueue(tail(names), cons(head(names), q), xa_sb_put(head(names), True, qs))

# Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
# seeded callees converge before their callers, preserving the unique monotone least fixpoint.
def xa_air_l_cw_fix(q, qs, dm, ctx, fuel, logs):
    return xa_air_l_cw_fix_loop((reverse(q) if (al_len(logs) > 0) else q), qs, dm, ctx, fuel, logs)

# Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`.
def xa_air_l_cw_replay(evs, ctx):
    if (evs is None):
        return ctx
    elif al_eq(head(head(evs)), sym("esc")):
        return xa_air_l_cw_replay(tail(evs), xa_air_l_cw_escape(tail(head(evs)), ctx))
    else:
        return xa_air_l_cw_replay(tail(evs), xa_air_l_cw_record(head(tail(head(evs))), tail(tail(head(evs))), ctx))

# xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
# already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
# call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
# definitions (entry, return-guarded, a repeated name) are walked as before.
def xa_air_l_cw_scan_logged(defs, sqs, dm, logs, ctx, bks):
    if (defs is None):
        return cons(ctx, bks)
    else:
        d = head(defs)
        nm = nth(0, d)
        lg = (xa_sb_get_val(nm, logs) if stringp(nm) else None)
        de = (None if (lg is None) else xa_sb_get_val(nm, dm))
        r = (
            cons(head(lg), xa_air_l_cw_replay(tail(lg), ctx))
            if (pairp(de) and al_eq(head(de), d))
            else xa_air_l_cw_walk_def_sq(d, head(sqs), ctx)
        )
        return xa_air_l_cw_scan_logged(tail(defs), tail(sqs), dm, logs, tail(r), (bks if (not stringp(nm)) else (xa_sb_put(nm, sym("none"), bks) if al_truthy(xa_sb_has_p(nm, bks)) else xa_sb_put(nm, head(r), bks))))

# Map every inferred return kind to unknown.
def xa_air_l_cw_none_kinds(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_l_cw_none_kinds(tail(names), xa_sb_put(head(names), sym("none"), acc))

# Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases).
def xa_air_l_cw_hook_name_p(nm: str) -> bool:
    return al_or(
        xa_bi_alias_p(nm),
        lambda: (
            (al_bool((al_len(nm) >= 7)) and al_equal(al_sub(nm, 0, 7), "xa-std-")) or
            (
                (al_bool((al_len(nm) >= 4)) and al_equal(al_sub(nm, 0, 4), "pvec")) or
                al_equal(nm, "xa-cli-main")
            )
        )
    )

# A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
# wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
def xa_air_l_cw_guards(d):
    sg = (nth(12, d) if (xa_list_len(d) > 12) else None)
    if (sg is None):
        return nth(6, d)
    else:
        return xa_air_l_cw_guards_loop(nth(6, d), nth(3, sg), None)

# Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both).
def xa_air_l_cw_guards_loop(pg, sd, acc):
    if ((pg is None) and (sd is None)):
        return reverse(acc)
    else:
        g = (head(pg) if pairp(pg) else None)
        d = (head(sd) if pairp(sd) else None)
        k = (g if (not (g is None)) else (None if (d is None) else (lambda dk: (None if al_eq(dk, sym("none")) else dk))(xa_air_l_cw_desc_kind(d))))
        return xa_air_l_cw_guards_loop((tail(pg) if pairp(pg) else None), (tail(sd) if pairp(sd) else None), cons(k, acc))

# Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
# them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
def xa_air_l_cw_cands(defs, locals, exports, tfn, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        local_p = (xa_sb_get_val(nm, locals) if stringp(nm) else None)
        keep = (
            (
                al_bool((nth(5, d) is None)) and
                (
                    al_bool((not al_equal(nm, tfn))) and
                    (
                        al_bool((not al_truthy(xa_air_l_cw_hook_name_p(nm)))) and
                        (
                            al_bool((not al_truthy(xa_sb_has_p(nm, exports)))) and
                            al_bool((not al_truthy(xa_sb_has_p(nm, acc))))
                        )
                    )
                )
            )
            if al_truthy(local_p)
            else None
        )
        guards = (xa_air_l_cw_guards(d) if al_truthy(keep) else None)
        return xa_air_l_cw_cands(tail(defs), locals, exports, tfn, (
            xa_sb_put(nm, guards, acc)
            if (al_truthy(keep) and (al_truthy(xa_air_l_has_nonnil_p(guards)) or pairp(nth(7, d))))
            else acc
        ))

# Set of the explicitly exported function names (`(export ...)` entries, as strings).
def xa_air_l_cw_export_set(names, acc):
    if (not pairp(names)):
        return acc
    elif stringp(head(names)):
        return xa_air_l_cw_export_set(tail(names), xa_sb_put(head(names), True, acc))
    elif (symbolp(head(names)) and (not (head(names) is None))):
        return xa_air_l_cw_export_set(tail(names), xa_sb_put(symbol_to_string(head(names)), True, acc))
    else:
        return xa_air_l_cw_export_set(tail(names), acc)

# Seed every candidate's guard proofs to all-true (one slot per parameter).
def xa_air_l_cw_init_proofs(names, cands, acc):
    if (names is None):
        return acc
    else:
        return xa_air_l_cw_init_proofs(tail(names), cands, xa_sb_put(head(names), xa_air_l_cw_trues(xa_sb_get_val(head(names), cands), None), acc))

# One `t` per element of `xs`.
def xa_air_l_cw_trues(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_l_cw_trues(tail(xs), cons(True, acc))

# Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
# unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
def xa_air_l_cw_kind_fact(g):
    if al_equal(g, "fix"):
        return "fix"
    elif al_truthy(xa_air_l_gk_int_p(g)):
        return None
    elif (not (xa_air_kind_info(g) is None)):
        return ["kind", g]
    else:
        return None

# Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
# dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
# returns `(params . pguards)`.
def xa_air_l_cw_rewrite_params(ps, cg, pg, proofs, pacc, gacc):
    if (ps is None):
        return cons(reverse(pacc), reverse(gacc))
    else:
        p = head(ps)
        g = (head(cg) if pairp(cg) else None)
        ok = ((head(proofs) if pairp(proofs) else None) if (not (g is None)) else None)
        f = (None if (not al_truthy(ok)) else (xa_air_l_cw_kind_fact(g) if stringp(g) else (None if al_truthy(xa_air_l_cw_opt_p(g)) else xa_air_l_cw_kind_fact(xa_air_l_cw_st_base(g)))))
        return xa_air_l_cw_rewrite_params(tail(ps), (tail(cg) if pairp(cg) else None), (tail(pg) if pairp(pg) else None), (tail(proofs) if pairp(proofs) else None), cons((p if (f is None) else [nth(0, p), nth(1, p), [f]]), pacc), cons((None if (al_truthy(ok) or (not pairp(pg))) else head(pg)), gacc))

# Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped).
def xa_air_l_cw_st_drops(cg, proofs, acc):
    if (cg is None):
        return reverse(acc)
    else:
        return xa_air_l_cw_st_drops(tail(cg), (tail(proofs) if pairp(proofs) else None), cons(
            (
                ((True if al_truthy(head(proofs)) else None) if pairp(proofs) else None)
                if al_truthy(al_or(
                    xa_air_l_cw_st_p(head(cg)),
                    lambda: al_or(xa_air_l_cw_opt_p(head(cg)), lambda: xa_rec_cw_k_p(head(cg)))
                ))
                else None
            ),
            acc
        ))

# AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
# (the `int` union included: no single kind covers both a fixnum and a BigInt).
def xa_air_l_cw_opt_refine_kind(inner):
    if al_equal(inner, "fix"):
        return "fix"
    elif al_truthy(xa_air_l_gk_int_p(inner)):
        return None
    elif stringp(inner):
        if (not (xa_air_kind_info(inner) is None)):
            return inner
        else:
            return None
    elif (al_truthy(xa_air_l_cw_st_p(inner)) or al_truthy(xa_rec_cw_k_p(inner))):
        return xa_air_l_cw_st_base(inner)
    else:
        return None

# Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
# struct) and optional (`(pn 'opt kind)`) parameters.
def xa_air_l_cw_dropped_kst(rnames, cg, proofs, acc):
    if ((rnames is None) or (cg is None)):
        return acc
    else:
        pn = head(rnames)
        g = head(cg)
        ok = ((head(proofs) if pairp(proofs) else None) if stringp(pn) else None)
        pl = (xa_air_l_cw_st_plain_len(g) if al_truthy(ok) else None)
        oknd = (
            xa_air_l_cw_opt_refine_kind(tail(g))
            if (al_truthy(ok) and al_truthy(xa_air_l_cw_opt_p(g)))
            else None
        )
        sacc = (
            [[pn, sym("st"), cons(nth(2, g), nth(3, g))]]
            if (numberp(pl) and al_eq(head(g), sym("s")) and al_eq(nth(1, g), sym("struct")))
            else None
        )
        nacc = (cons([pn, sym("vs"), cons(104, pl)], cons([pn, 104, pl], xa_append_fast(sacc, acc))) if numberp(pl) else (cons([pn, sym("opt"), oknd], acc) if (not (oknd is None)) else xa_vlin_sv_cw_dropped_vs(pn, g, ok, acc)))
        return xa_air_l_cw_dropped_kst(tail(rnames), tail(cg), (tail(proofs) if pairp(proofs) else None), nacc)

# Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
# leaving out the struct guards of the dropped parameters.
def xa_air_l_cw_rewrap_body(sgi, drops, cmod):
    rp = xa_air_l_cmod_rev_param_types(nth(1, sgi), xa_vecn_cw_drop_types(nth(2, sgi), drops, None), None, None)
    return xa_air_l_strip_contracts(xa_vlin_wrap_param_guards(head(rp), tail(rp), nth(0, sgi), cmod, nth(4, sgi)))

# True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`.
def xa_air_l_cw_ret_proven_p(rg, rc, bk):
    return (
        (
            (
                (
                    xa_air_l_cw_sat_p(bk, (head(rg) if stringp(head(rg)) else xa_air_l_cw_desc_kind(head(rg))))
                    if (not (bk is None))
                    else None
                )
                if al_equal(rc, 1)
                else None
            )
            if (tail(rg) is None)
            else None
        )
        if pairp(rg)
        else None
    )

# First `n` elements of a list.
def xa_air_l_cw_first_n(xs, n, acc):
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xa_air_l_cw_first_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`.
def xa_air_l_cw_append_kst(tail_2, extra):
    if (extra is None):
        return tail_2
    elif (tail_2 is None):
        return [None, extra]
    elif (tail(tail_2) is None):
        return [head(tail_2), extra]
    else:
        return [head(tail_2), xa_append_fast(nth(1, tail_2), extra)]

# Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
# plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
def xa_air_l_cw_rewrite_defs(defs, ctx, bks, cmod, tfn, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        nm = nth(0, d)
        live = (
            al_bool((not al_truthy(xa_sb_has_p(nm, ctx[3]))))
            if al_truthy(xa_sb_has_p(nm, ctx[0]))
            else None
        )
        pf = (xa_sb_get_val(nm, ctx[2]) if al_truthy(live) else None)
        d12 = xa_air_l_cw_first_n(d, 12, None)
        rg_elide = (
            (
                xa_air_l_cw_ret_proven_p(nth(7, d), nth(2, d), xa_sb_get_val(nm, bks))
                if (not al_equal(nm, tfn))
                else None
            )
            if (nth(5, d) is None)
            else None
        )
        rg = (None if al_truthy(rg_elide) else nth(7, d))
        nd = ((
            lambda cg:
                (
                    lambda pr:
                        (
                            lambda sgi:
                                (
                                    lambda drops:
                                        (
                                            lambda body:
                                                (
                                                    lambda ekst:
                                                        xa_append_fast(
                                                            [nth(0, d), head(pr), nth(2, d), nth(3, d), body, nth(5, d), tail(pr), rg, nth(8, d), nth(9, d)],
                                                            xa_air_l_cw_append_kst(xa_air_l_def_tail(d12, 10), ekst)
                                                        )
                                                )(xa_air_l_cw_dropped_kst(nth(9, d), cg, pf, None))
                                        )((
                                                xa_air_l_cw_rewrap_body(sgi, drops, cmod)
                                                if ((not (sgi is None)) and al_truthy(xa_air_l_has_nonnil_p(drops)))
                                                else nth(4, d)
                                            ))
                                )(xa_air_l_cw_st_drops(cg, pf, None))
                        )((nth(12, d) if (xa_list_len(d) > 12) else None))
                )(xa_air_l_cw_rewrite_params(nth(1, d), cg, nth(6, d), pf, None, None))
        )(xa_air_l_cw_guards(d)) if al_truthy(live) else (xa_append_fast(
            [
                nth(0, d),
                nth(1, d),
                nth(2, d),
                nth(3, d),
                nth(4, d),
                nth(5, d),
                nth(6, d),
                None,
                nth(8, d),
                nth(9, d)
            ],
            xa_air_l_def_tail(d12, 10)
        ) if al_truthy(rg_elide) else d12))
        return xa_air_l_cw_rewrite_defs(tail(defs), ctx, bks, cmod, tfn, cons(xa_dws_def_keep(d, nd), acc))

# True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
# `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
def xa_air_l_rcc_body_bad_p(stk):
    if (stk is None):
        return None
    elif (not pairp(head(stk))):
        return xa_air_l_rcc_body_bad_p(tail(stk))
    else:
        e = head(stk)
        hd = head(e)
        if (symbolp(hd) and
            al_truthy((
                lambda hn:
                    (
                        al_equal(hn, "catch-return") or
                        (
                            al_equal(hn, "return-val") or
                            (al_equal(hn, "with-arena") or (al_equal(hn, "__xa_setq") or al_equal(hn, "__xa_while")))
                        )
                    )
            )(symbol_to_string(hd)))):
            return True
        else:
            return xa_air_l_rcc_body_bad_p(xa_air_l_rcc_push_items(e, tail(stk)))

# Push the last body form of each `cond`/`case` clause (clauses with a body only).
def xa_air_l_rcc_push_clauses(cls, stk):
    if (not pairp(cls)):
        return stk
    elif (pairp(head(cls)) and pairp(tail(head(cls)))):
        return xa_air_l_rcc_push_clauses(tail(cls), xa_air_l_rcc_push_last(tail(head(cls)), stk))
    else:
        return xa_air_l_rcc_push_clauses(tail(cls), stk)

# Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
# walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
# `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
def xa_air_l_rcc_tails(stk, fn_sigs, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xa_air_l_rcc_tails(rem, fn_sigs, acc)
        elif (not symbolp(head(e))):
            return xa_air_l_rcc_tails(rem, fn_sigs, acc)
        else:
            hd = head(e)
            args = tail(e)
            if al_eq(hd, sym("if")):
                return xa_air_l_rcc_tails((xa_air_l_rcc_push_items(tail(args), rem) if pairp(args) else rem), fn_sigs, acc)
            elif (al_eq(hd, sym("cond")) or al_eq(hd, sym("case"))):
                return xa_air_l_rcc_tails(xa_air_l_rcc_push_clauses(((tail(args) if pairp(args) else None) if al_eq(hd, sym("case")) else args), rem), fn_sigs, acc)
            elif (al_eq(hd, sym("let")) or
                al_eq(hd, sym("let*")) or
                al_eq(hd, sym("bind")) or
                al_eq(hd, sym("mv-let"))):
                return xa_air_l_rcc_tails((xa_air_l_rcc_push_last(tail(args), rem) if pairp(args) else rem), fn_sigs, acc)
            elif (al_eq(hd, sym("progn")) or
                al_eq(hd, sym("and")) or
                al_eq(hd, sym("or")) or
                al_eq(hd, sym("with-arena")) or
                al_eq(hd, sym("catch-return")) or
                al_eq(hd, sym("__xa_uniq"))):
                return xa_air_l_rcc_tails(xa_air_l_rcc_push_last(args, rem), fn_sigs, acc)
            elif al_eq(hd, sym("->>")):
                ls = (head(reverse(args)) if (pairp(args) and pairp(tail(args))) else None)
                lh = (ls if symbolp(ls) else (head(ls) if (pairp(ls) and symbolp(head(ls))) else None))
                return xa_air_l_rcc_tails(rem, fn_sigs, (
                    xa_sb_put(symbol_to_string(lh), True, acc)
                    if ((not (lh is None)) and al_truthy(xa_sb_has_p(symbol_to_string(lh), fn_sigs)))
                    else acc
                ))
            else:
                hn = symbol_to_string(hd)
                return xa_air_l_rcc_tails(rem, fn_sigs, (xa_sb_put(hn, True, acc) if al_truthy(xa_sb_has_p(hn, fn_sigs)) else acc))

# Every `lambda` form inside an AST (worklist walk), as a list.
def xa_air_l_rcc_lambdas(stk, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xa_air_l_rcc_lambdas(tail(stk), acc)
    else:
        e = head(stk)
        return xa_air_l_rcc_lambdas(xa_air_l_rcc_push_items(e, tail(stk)), (cons(e, acc) if al_eq(head(e), sym("lambda")) else acc))

# Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
# A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
def xa_air_l_rcc_tail_map(defs, fn_sigs, skip, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        body = nth(4, d)
        t1 = (
            None
            if al_truthy(xa_sb_has_p(nm, skip))
            else xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, None), fn_sigs, {})
        )
        acc1 = xa_air_l_rcc_add_callers((None if (t1 is None) else map_keys(t1)), (nm if stringp(nm) else ""), acc)
        lams = xa_air_l_rcc_lambdas([body], None)
        return xa_air_l_rcc_tail_map(tail(defs), fn_sigs, skip, xa_air_l_rcc_lam_tails(lams, fn_sigs, acc1))

# Record each lambda body's tail callees with caller "".
def xa_air_l_rcc_lam_tails(lams, fn_sigs, acc):
    if (lams is None):
        return acc
    else:
        lm = head(lams)
        body = (tail(tail(lm)) if (pairp(tail(lm)) and pairp(tail(tail(lm)))) else None)
        t1 = xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, None), fn_sigs, {})
        return xa_air_l_rcc_lam_tails(tail(lams), fn_sigs, xa_air_l_rcc_add_callers((None if (t1 is None) else map_keys(t1)), "", acc))

# Add `caller` to the caller set of every callee in `callees`.
def xa_air_l_rcc_add_callers(callees, caller, acc):
    if (callees is None):
        return acc
    else:
        cs = xa_sb_get_val(head(callees), acc)
        return xa_air_l_rcc_add_callers(tail(callees), caller, xa_sb_put(head(callees), xa_sb_put(caller, True, ({} if (cs is None) else cs)), acc))

# True when some caller in `callers` other than `self` is outside the raw-return set `rset`.
def xa_air_l_rcc_bad_caller_p(callers, self, rset):
    if (callers is None):
        return None
    elif ((not al_equal(head(callers), self)) and (not al_truthy(xa_sb_has_p(head(callers), rset)))):
        return True
    else:
        return xa_air_l_rcc_bad_caller_p(tail(callers), self, rset)

# One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`.
def xa_air_l_rcc_ret_pass(names, tmap, rset, changed):
    if (names is None):
        return cons(rset, changed)
    else:
        nm = head(names)
        cs = xa_sb_get_val(nm, tmap)
        if ((not (cs is None)) and al_truthy(xa_air_l_rcc_bad_caller_p(map_keys(cs), nm, rset))):
            return xa_air_l_rcc_ret_pass(tail(names), tmap, map_del(rset, nm), True)
        else:
            return xa_air_l_rcc_ret_pass(tail(names), tmap, rset, changed)

# Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw).
def xa_air_l_rcc_ret_fix(tmap, rset, iters):
    if al_num_eq(al_len(rset), 0):
        return rset
    elif (iters <= 0):
        return {}
    else:
        r = xa_air_l_rcc_ret_pass(map_keys(rset), tmap, rset, None)
        if al_truthy(tail(r)):
            return xa_air_l_rcc_ret_fix(tmap, head(r), al_wrap((iters - 1)))
        else:
            return head(r)

# Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
# the body never reassigns the parameter, else "val".
def xa_air_l_rcc_ptys(cg, proofs, rnames, sq, acc):
    if (cg is None):
        return reverse(acc)
    else:
        ok = (
            (
                (
                    (
                        pairp(rnames) and
                        (
                            stringp(head(rnames)) and
                            al_bool((not ((not (sq is None)) and al_truthy(xa_sb_has_p(head(rnames), sq)))))
                        )
                    )
                    if al_truthy(head(proofs))
                    else None
                )
                if pairp(proofs)
                else None
            )
            if al_equal(head(cg), "f64")
            else None
        )
        return xa_air_l_rcc_ptys(tail(cg), (tail(proofs) if pairp(proofs) else None), (tail(rnames) if pairp(rnames) else None), sq, cons(("f64" if al_truthy(ok) else "val"), acc))

# True when a representation list holds an "f64".
def xa_air_l_rcc_any_f64_p(ptys):
    if (ptys is None):
        return None
    elif al_equal(head(ptys), "f64"):
        return True
    else:
        return xa_air_l_rcc_any_f64_p(tail(ptys))

# Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
# values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
# SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
# still use that area, so the total parameter count is not limited.
def xa_air_l_rcc_fp_cap(cmod):
    if al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))):
        return 6
    else:
        return 8

# Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val".
def xa_air_l_rcc_cap_ptys(ptys, k, acc):
    if (ptys is None):
        return reverse(acc)
    elif al_equal(head(ptys), "f64"):
        return xa_air_l_rcc_cap_ptys(tail(ptys), al_wrap((k - 1)), cons(("f64" if (k > 0) else "val"), acc))
    else:
        return xa_air_l_rcc_cap_ptys(tail(ptys), k, cons(head(ptys), acc))

# Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position.
def xa_air_l_rcc_cap_map(ks, pm, k, acc):
    if (ks is None):
        return acc
    else:
        np = xa_air_l_rcc_cap_ptys(xa_sb_get_val(head(ks), pm), k, None)
        return xa_air_l_rcc_cap_map(tail(ks), pm, k, (xa_sb_put(head(ks), np, acc) if al_truthy(xa_air_l_rcc_any_f64_p(np)) else acc))

# First pass over the original definitions: parameter representations of live candidates (any parameter count; the
# FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
# return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
def xa_air_l_rcc_seed(defs, ctx, pm, rset):
    if (defs is None):
        return cons(pm, rset)
    else:
        d = head(defs)
        nm = nth(0, d)
        live = (
            (
                al_bool((not al_truthy(xa_sb_has_p(nm, ctx[3]))))
                if al_truthy(xa_sb_has_p(nm, ctx[0]))
                else None
            )
            if stringp(nm)
            else None
        )
        gs = (xa_air_l_cw_guards(d) if al_truthy(live) else None)
        ptys = (
            xa_air_l_rcc_ptys(gs, xa_sb_get_val(nm, ctx[2]), nth(9, d), xa_air_l_scan_setq_names(nth(4, d)), None)
            if (al_truthy(live) and al_truthy(xa_air_l_rcc_any_f64_p(gs)))
            else None
        )
        rg = nth(7, d)
        rraw = (
            (
                al_equal(nth(2, d), 1) and
                (
                    pairp(rg) and
                    (
                        al_bool((tail(rg) is None)) and
                        (
                            al_equal(head(rg), "f64") and
                            (
                                al_bool((not al_truthy(xa_air_l_dual_noraw_p(nm, ctx)))) and
                                al_bool((not al_truthy(xa_air_l_rcc_body_bad_p(nth(4, d)))))
                            )
                        )
                    )
                )
            )
            if al_truthy(live)
            else None
        )
        return xa_air_l_rcc_seed(tail(defs), ctx, (
            xa_sb_put(nm, ptys, pm)
            if ((not (ptys is None)) and al_truthy(xa_air_l_rcc_any_f64_p(ptys)))
            else pm
        ), (xa_sb_put(nm, True, rset) if al_truthy(rraw) else rset))

# Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol.
def xa_air_l_rcc_head(e):
    if (pairp(e) and symbolp(head(e))):
        return xa_bi_name(symbol_to_string(head(e)))
    else:
        return None

# Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
# (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
# builtins).
def xa_air_l_rcc_f64_op_class(hn, fn_sigs):
    if al_truthy(xa_sb_has_p(hn, fn_sigs)):
        return 0
    elif (al_equal(hn, "f64-fma") or al_equal(hn, "f32-fma")):
        return 3
    elif (al_equal(hn, "f64+") or
        al_equal(hn, "f64-") or
        al_equal(hn, "f64*") or
        al_equal(hn, "f64/") or
        al_equal(hn, "f64<") or
        al_equal(hn, "f64>") or
        al_equal(hn, "f64=")):
        return 2
    elif (al_equal(hn, "f64sqrt") or
        al_equal(hn, "f64-floor") or
        al_equal(hn, "f64-ceil") or
        al_equal(hn, "f64-trunc") or
        al_equal(hn, "f64->str") or
        al_equal(hn, "f64->int") or
        al_equal(hn, "int") or
        al_equal(hn, "f64->bits")):
        return 1
    else:
        return 0

# True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
# a call to a function with a single `f64` return guard.
def xa_air_l_rcc_known_f64_p(e, fpar, fn_sigs):
    if f64p(e):
        return True
    elif symbolp(e):
        return xa_sb_has_p(symbol_to_string(e), fpar)
    else:
        hn = xa_air_l_rcc_head(e)
        if (hn is None):
            return None
        elif al_equal(hn, "quote"):
            return (pairp(tail(e)) and f64p(head(tail(e))))
        elif al_truthy(xa_sb_has_p(hn, fn_sigs)):
            rg = nth(3, xa_sb_get_val(hn, fn_sigs))
            return (pairp(rg) and (al_bool((tail(rg) is None)) and al_equal(head(rg), "f64")))
        else:
            return (
                al_equal(hn, "f64-fma") or
                (
                    al_equal(hn, "f32-fma") or
                    (
                        al_equal(hn, "f64+") or
                        (
                            al_equal(hn, "f64-") or
                            (
                                al_equal(hn, "f64*") or
                                (
                                    al_equal(hn, "f64/") or
                                    (
                                        al_equal(hn, "f64sqrt") or
                                        (
                                            al_equal(hn, "f64-floor") or
                                            (
                                                al_equal(hn, "f64-ceil") or
                                                (
                                                    al_equal(hn, "f64-trunc") or
                                                    (
                                                        al_equal(hn, "f64") or
                                                        (
                                                            al_equal(hn, "f64-vec-ref") or
                                                            (
                                                                al_equal(hn, "f32-vec-ref") or
                                                                (
                                                                    al_equal(hn, "f64-vec-dot") or
                                                                    (
                                                                        al_equal(hn, "ffi-read-f64") or
                                                                        (
                                                                            al_equal(hn, "ffi-read-f32") or
                                                                            (
                                                                                al_equal(hn, "ffi-f64-dot-ptr") or
                                                                                (
                                                                                    al_equal(hn, "f32-vec-dot") or
                                                                                    (
                                                                                        al_equal(hn, "f32-vec-dot-at") or
                                                                                        (al_equal(hn, "ext-bytes-f32-dot-at") or al_equal(hn, "ext-bytes-f32-l2-at"))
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
                                    )
                                )
                            )
                        )
                    )
                )
            )

# Push each form of a body under lexical shadow map `shad`: the last with context `ctx`, the others with 'none.
def xa_air_l_rcc_push_body(forms, ctx, shad, stk):
    if (not pairp(forms)):
        return stk
    elif (not pairp(tail(forms))):
        return cons(cons(head(forms), cons(ctx, shad)), stk)
    else:
        return xa_air_l_rcc_push_body(tail(forms), ctx, shad, cons(cons(head(forms), cons(sym("none"), shad)), stk))

# Push every element of a (possibly improper) list with context 'none under `shad`.
def xa_air_l_rcc_push_none(xs, shad, stk):
    if pairp(xs):
        return xa_air_l_rcc_push_none(tail(xs), shad, cons(cons(head(xs), cons(sym("none"), shad)), stk))
    else:
        return stk

# Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
# `case-p` (keys are data), under `shad`.
def xa_air_l_rcc_push_clauses_ctx(cls, ctx, case_p, shad, stk):
    if (not pairp(cls)):
        return stk
    elif (not pairp(head(cls))):
        return xa_air_l_rcc_push_clauses_ctx(tail(cls), ctx, case_p, shad, stk)
    else:
        c = head(cls)
        s1 = (stk if al_truthy(case_p) else cons(cons(head(c), cons(sym("none"), shad)), stk))
        return xa_air_l_rcc_push_clauses_ctx(tail(cls), ctx, case_p, shad, xa_air_l_rcc_push_body(tail(c), ctx, shad, s1))

# True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
# `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
def xa_air_l_rcc_known_f64_tails_p(stk, fpar, fn_sigs):
    if (stk is None):
        return True
    else:
        e = head(stk)
        hn0 = (symbol_to_string(head(e)) if (pairp(e) and symbolp(head(e))) else "")
        if (al_equal(hn0, "if") and pairp(tail(e)) and pairp(tail(tail(e))) and pairp(tail(tail(tail(e))))):
            return xa_air_l_rcc_known_f64_tails_p(cons(nth(2, e), cons(nth(3, e), tail(stk))), fpar, fn_sigs)
        elif al_equal(hn0, "cond"):
            return xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_cond_tails(tail(e), tail(stk)), fpar, fn_sigs)
        elif ((al_equal(hn0, "let") or al_equal(hn0, "let*")) and pairp(tail(e)) and pairp(tail(tail(e)))):
            return xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_push_last(tail(tail(e)), tail(stk)), fpar, fn_sigs)
        elif al_truthy(xa_air_l_rcc_known_f64_p(e, fpar, fn_sigs)):
            return xa_air_l_rcc_known_f64_tails_p(tail(stk), fpar, fn_sigs)
        else:
            return None

# The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
# `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
def xa_air_l_rcc_cond_tails(cls, stk):
    if (not pairp(cls)):
        return cons(None, stk)
    elif (not (pairp(head(cls)) and pairp(tail(head(cls))))):
        return cons(None, stk)
    elif ((tail(cls) is None) and
        symbolp(head(head(cls))) and
        (al_equal(symbol_to_string(head(head(cls))), "t") or
            al_equal(symbol_to_string(head(head(cls))), "else"))):
        return xa_air_l_rcc_push_last(tail(head(cls)), stk)
    else:
        return xa_air_l_rcc_cond_tails(tail(cls), xa_air_l_rcc_push_last(tail(head(cls)), stk))

# Push the operands of a binary/unary f64 builtin under `shad`: an operand H->L lowering consumes unboxed gets context
# 'f64 (a binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads
# the box), the others 'none.
def xa_air_l_rcc_push_f64_args(args, cls, fpar, fn_sigs, shad, stk):
    if (al_num_eq(cls, 2) and pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        a = head(args)
        b = head(tail(args))
        return cons(
            cons(
                b,
                cons(
                    (sym("f64") if al_truthy(xa_air_l_rcc_known_f64_tails_p([a], fpar, fn_sigs)) else sym("none")),
                    shad
                )
            ),
            cons(
                cons(
                    a,
                    cons(
                        (sym("f64") if al_truthy(xa_air_l_rcc_known_f64_tails_p([b], fpar, fn_sigs)) else sym("none")),
                        shad
                    )
                ),
                stk
            )
        )
    elif (al_num_eq(cls, 3) and al_num_eq(xa_list_len(args), 3)):
        return xa_air_l_rcc_push_none_ctx(args, sym("f64"), shad, stk)
    elif (al_num_eq(cls, 1) and pairp(args) and (tail(args) is None)):
        return cons(cons(head(args), cons(sym("f64"), shad)), stk)
    else:
        return xa_air_l_rcc_push_none(args, shad, stk)

# Push the arguments of a raw-convention call under `shad`: one at a raw-`f64` position gets context 'f64 (the caller
# unboxes it), the others 'none.
def xa_air_l_rcc_push_call_args(args, ptys, shad, stk):
    if (not pairp(args)):
        return stk
    else:
        return xa_air_l_rcc_push_call_args(tail(args), (tail(ptys) if pairp(ptys) else None), shad, cons(
            cons(
                head(args),
                cons((sym("f64") if (pairp(ptys) and al_equal(head(ptys), "f64")) else sym("none")), shad)
            ),
            stk
        ))

# Extends `shad` with every binder name introduced by `bs`, marking any rebinding of parameter `p` as `'rebound`.
# local
def xa_air_l_rcc_bind_shad(bs, p, shad):
    if (not pairp(bs)):
        n = xa_air_l_dual_binder_name(bs)
        if stringp(n):
            return xa_sb_put(n, (sym("rebound") if al_equal(n, p) else True), shad)
        else:
            return shad
    else:
        n = xa_air_l_dual_binder_name(head(bs))
        return xa_air_l_rcc_bind_shad(tail(bs), p, (xa_sb_put(n, (sym("rebound") if al_equal(n, p) else True), shad) if stringp(n) else shad))

# Pushes `let`/`let*` binding initializers (sequentially updating `shad` when `star`) and body forms onto `stk`.
# local
def xa_air_l_rcc_push_let(bs, star, body, tl, p, shad, oshad, stk):
    if (not pairp(bs)):
        return xa_air_l_rcc_push_body(body, tl, shad, stk)
    else:
        b = head(bs)
        isch = (shad if al_truthy(star) else oshad)
        s1 = (xa_air_l_rcc_push_none(tail(b), isch, stk) if (pairp(b) and pairp(tail(b))) else stk)
        n = xa_air_l_dual_binder_name(b)
        nshad = (xa_sb_put(n, (sym("rebound") if al_equal(n, p) else True), shad) if stringp(n) else shad)
        return xa_air_l_rcc_push_let(tail(bs), star, body, tl, p, nshad, oshad, s1)

# Soundness & profitability check for a raw `f64` parameter `p`: true when every unshadowed occurrence in the body is
# consumed unboxed (an unshadowed f64 builtin operand, a raw-position argument of an unshadowed raw-convention call in
# `pm`, an unshadowed packed setter lane, or a tail result of a raw-return function when `rraw`, also through the arms
# of an `if`/`cond` and the tail of a `let` in such a position), so H->L lowering never re-boxes `p` and preserves `eq`
# object identity. Worklist items are `(expr ctx . shad)`.
def xa_air_l_rcc_uses_ok_p(stk, p, rraw, fpar, pm, fn_sigs):
    if (stk is None):
        return True
    else:
        it = head(stk)
        e = head(it)
        tl = head(tail(it))
        shad = tail(tail(it))
        rem = tail(stk)
        if symbolp(e):
            if (al_equal(symbol_to_string(e), p) and
                (not al_eq(xa_sb_get_val(p, shad), sym("rebound"))) and
                (not al_eq(tl, sym("f64"))) and
                (not (al_truthy(rraw) and al_eq(tl, sym("tail"))))):
                return None
            else:
                return xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs)
        elif (not pairp(e)):
            return xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs)
        elif (not symbolp(head(e))):
            return xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_none(e, shad, rem), p, rraw, fpar, pm, fn_sigs)
        else:
            hn0 = symbol_to_string(head(e))
            hn = xa_bi_name(hn0)
            args = tail(e)
            shd = xa_sb_has_p(hn0, shad)
            cls = (0 if al_truthy(shd) else xa_air_l_rcc_f64_op_class(hn, fn_sigs))
            return xa_air_l_rcc_uses_ok_p((rem if (al_equal(hn0, "quote") or al_equal(hn0, "__xa_vec_lit")) else ((
                cons(
                    cons(head(args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_none_ctx(tail(args), tl, shad, rem)
                )
                if pairp(args)
                else rem
            ) if al_equal(hn0, "if") else (xa_air_l_rcc_push_clauses_ctx(args, tl, None, shad, rem) if al_equal(hn0, "cond") else ((
                cons(
                    cons(head(args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_clauses_ctx(tail(args), tl, True, shad, rem)
                )
                if pairp(args)
                else rem
            ) if al_equal(hn0, "case") else ((
                xa_air_l_rcc_push_let(head(args), al_equal(hn0, "let*"), tail(args), tl, p, shad, shad, rem)
                if pairp(args)
                else rem
            ) if (al_equal(hn0, "let") or al_equal(hn0, "let*")) else ((
                cons(
                    cons(nth(1, args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_body(tail(tail(args)), tl, xa_air_l_rcc_bind_shad(head(args), p, shad), rem)
                )
                if (pairp(args) and pairp(tail(args)))
                else rem
            ) if (al_equal(hn0, "bind") or al_equal(hn0, "mv-let")) else (xa_air_l_rcc_push_body(args, tl, shad, rem) if al_equal(hn0, "progn") else (xa_air_l_rcc_push_body(args, (sym("none") if al_eq(tl, sym("f64")) else tl), shad, rem) if (al_equal(hn0, "and") or al_equal(hn0, "or")) else ((
                (
                    lambda lbody:
                        xa_air_l_rcc_push_none(lbody, xa_air_l_rcc_bind_shad(head(args), p, shad), rem)
                )((
                        tail(tail(tail(args)))
                        if (pairp(tail(args)) and symbolp(nth(1, args)) and al_equal(symbol_to_string(nth(1, args)), "->"))
                        else tail(args)
                    ))
                if pairp(args)
                else rem
            ) if al_equal(hn0, "lambda") else (xa_air_l_rcc_push_f64_args(args, cls, fpar, fn_sigs, shad, rem) if (cls > 0) else (xa_air_l_rcc_push_set_args(args, shad, rem) if ((not al_truthy(shd)) and al_truthy(xa_air_l_rcc_fset_p(hn, args, fn_sigs))) else (xa_air_l_rcc_push_call_args(args, xa_sb_get_val(hn0, pm), shad, rem) if ((not al_truthy(shd)) and al_truthy(xa_sb_has_p(hn0, pm))) else xa_air_l_rcc_push_none(args, shad, rem))))))))))))), p, rraw, fpar, pm, fn_sigs)

# True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
# (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
def xa_air_l_rcc_fset_p(hn, args, fn_sigs):
    return (
        (
            al_equal(hn, "f64-vec-set") or
            (
                al_equal(hn, "f32-vec-set") or
                (al_equal(hn, "ffi-write-f64") or al_equal(hn, "ffi-write-f32"))
            )
        ) and
        (
            al_bool((not al_truthy(xa_sb_has_p(hn, fn_sigs)))) and
            (
                pairp(args) and
                (pairp(tail(args)) and (pairp(tail(tail(args))) and al_bool((tail(tail(tail(args))) is None))))
            )
        )
    )

# Push the operands of a packed f64/f32 setter under `shad`: the vector and index with context 'none, the lane value 'f64.
def xa_air_l_rcc_push_set_args(args, shad, stk):
    return cons(
        cons(nth(2, args), cons(sym("f64"), shad)),
        cons(
            cons(head(args), cons(sym("none"), shad)),
            cons(cons(nth(1, args), cons(sym("none"), shad)), stk)
        )
    )

# Push every element of a list with context `ctx` under `shad` (the branches of an `if`).
def xa_air_l_rcc_push_none_ctx(xs, ctx, shad, stk):
    if pairp(xs):
        return xa_air_l_rcc_push_none_ctx(tail(xs), ctx, shad, cons(cons(head(xs), cons(ctx, shad)), stk))
    else:
        return stk

# Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`.
def xa_air_l_rcc_fpar(names, ptys, acc):
    if ((names is None) or (ptys is None)):
        return acc
    else:
        return xa_air_l_rcc_fpar(tail(names), tail(ptys), (
            xa_sb_put(head(names), True, acc)
            if (al_equal(head(ptys), "f64") and stringp(head(names)))
            else acc
        ))

# Re-check each raw position of one function's representation list under parameter shadow map `shad0`; returns the new list.
def xa_air_l_rcc_recheck(names, ptys, body, rraw, fpar, pm, fn_sigs, shad0, acc):
    if (ptys is None):
        return reverse(acc)
    else:
        ok = (
            True
            if (not al_equal(head(ptys), "f64"))
            else xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_body(body, sym("tail"), shad0, None), head(names), rraw, fpar, pm, fn_sigs)
        )
        return xa_air_l_rcc_recheck(tail(names), tail(ptys), body, rraw, fpar, pm, fn_sigs, shad0, cons((head(ptys) if al_truthy(ok) else "val"), acc))

# One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`.
def xa_air_l_rcc_param_pass(defs, pm0, pm, rset, fpars, fn_sigs, changed):
    if (defs is None):
        return cons(pm, changed)
    else:
        d = head(defs)
        nm = nth(0, d)
        ptys = (xa_sb_get_val(nm, pm) if stringp(nm) else None)
        if (ptys is None):
            return xa_air_l_rcc_param_pass(tail(defs), pm0, pm, rset, fpars, fn_sigs, changed)
        else:
            np = xa_air_l_rcc_recheck(nth(9, d), ptys, nth(4, d), xa_sb_has_p(nm, rset), xa_sb_get_val(nm, fpars), pm, fn_sigs, xa_air_l_dual_bind_names(nth(9, d), {}), None)
            same = al_equal(np, ptys)
            return xa_air_l_rcc_param_pass(tail(defs), pm0, (pm if al_truthy(same) else (xa_sb_put(nm, np, pm) if al_truthy(xa_air_l_rcc_any_f64_p(np)) else map_del(pm, nm))), rset, fpars, fn_sigs, (changed if al_truthy(changed) else al_bool((not al_truthy(same)))))

# Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw).
def xa_air_l_rcc_param_fix(defs, pm, rset, fpars, fn_sigs, iters):
    if al_num_eq(al_len(pm), 0):
        return pm
    elif (iters <= 0):
        return {}
    else:
        r = xa_air_l_rcc_param_pass(defs, pm, pm, rset, fpars, fn_sigs, None)
        if al_truthy(tail(r)):
            return xa_air_l_rcc_param_fix(defs, head(r), rset, fpars, fn_sigs, al_wrap((iters - 1)))
        else:
            return head(r)

# Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
# xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
def xa_air_l_rcc_fpars(defs, pm, fn_sigs, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        ptys = (xa_sb_get_val(nm, pm) if stringp(nm) else None)
        return xa_air_l_rcc_fpars(tail(defs), pm, fn_sigs, (
            acc
            if (ptys is None)
            else xa_sb_put(
                nm,
                xa_air_l_rcc_let_fpar(nth(4, d), xa_air_l_rcc_fpar(nth(9, d), ptys, {}), fn_sigs, 32),
                acc
            )
        ))

# `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
# name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
# such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
# a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
def xa_air_l_rcc_let_fpar(body, fpar, fn_sigs, iters: int):
    r = xa_air_l_rcc_let_scan([body], fpar, fn_sigs, {}, {})
    nf = xa_air_l_rcc_let_merge(map_keys(head(r)), tail(r), fpar)
    if ((iters <= 0) or al_num_eq(al_len(nf), al_len(fpar))):
        return nf
    else:
        return xa_air_l_rcc_let_fpar(body, nf, fn_sigs, al_wrap((iters - 1)))

# Adds the names of `ks` absent from `bad` to `fpar`.
def xa_air_l_rcc_let_merge(ks, bad, fpar):
    if (ks is None):
        return fpar
    elif al_truthy(xa_sb_has_p(head(ks), bad)):
        return xa_air_l_rcc_let_merge(tail(ks), bad, fpar)
    else:
        return xa_air_l_rcc_let_merge(tail(ks), bad, xa_sb_put(head(ks), True, fpar))

# Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
# not (`bad`); returns `(good . bad)`.
def xa_air_l_rcc_let_scan(stk, fpar, fn_sigs, good, bad):
    if (stk is None):
        return cons(good, bad)
    else:
        e = head(stk)
        hn = (symbol_to_string(head(e)) if (pairp(e) and symbolp(head(e))) else "")
        if (not pairp(e)):
            return xa_air_l_rcc_let_scan(tail(stk), fpar, fn_sigs, good, bad)
        elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xa_air_l_rcc_let_scan(tail(stk), fpar, fn_sigs, good, bad)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*")) and
            pairp(tail(e)) and
            al_truthy(xa_air_proper_list_p(head(tail(e))))):
            r = xa_air_l_rcc_let_binds(head(tail(e)), fpar, fn_sigs, good, bad, tail(tail(e)), tail(stk))
            return xa_air_l_rcc_let_scan(nth(2, r), fpar, fn_sigs, nth(0, r), nth(1, r))
        else:
            return xa_air_l_rcc_let_scan(xa_air_l_rcc_push_all(e, tail(stk)), fpar, fn_sigs, good, bad)

# Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
# onto `stk`; returns `(good bad stk)`.
def xa_air_l_rcc_let_binds(bs, fpar, fn_sigs, good, bad, body, stk):
    if (not pairp(bs)):
        return [good, bad, xa_air_l_rcc_push_all(body, stk)]
    else:
        b = head(bs)
        v = (b if symbolp(b) else (head(head(b)) if (pairp(b) and pairp(head(b))) else (head(b) if pairp(b) else None)))
        nm = (symbol_to_string(v) if symbolp(v) else None)
        init = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        ok = (
            (
                (xa_air_l_rcc_known_f64_tails_p([init], fpar, fn_sigs) if pairp(tail(b)) else None)
                if pairp(b)
                else None
            )
            if (not (nm is None))
            else None
        )
        return xa_air_l_rcc_let_binds(tail(bs), fpar, fn_sigs, (xa_sb_put(nm, True, good) if (al_truthy(ok) and (not (nm is None))) else good), (xa_sb_put(nm, True, bad) if ((not al_truthy(ok)) and (not (nm is None))) else bad), body, (xa_air_l_rcc_push_all(tail(b), stk) if pairp(b) else stk))

# Pushes every element of a (possibly improper) list onto `stk`.
def xa_air_l_rcc_push_all(xs, stk):
    if pairp(xs):
        return xa_air_l_rcc_push_all(tail(xs), cons(head(xs), stk))
    else:
        return stk

# Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
# `fcap` raw parameters per function) and return the updated signature table.
def xa_air_l_rcc_apply(defs, ctx, fcap, fn_sigs):
    sr = xa_air_l_rcc_seed(defs, ctx, {}, {})
    pmu = head(sr)
    pm0 = xa_air_l_rcc_cap_map(map_keys(pmu), pmu, fcap, {})
    rset0 = tail(sr)
    rset = (
        rset0
        if al_num_eq(al_len(rset0), 0)
        else xa_air_l_rcc_ret_fix(xa_air_l_rcc_tail_map(defs, rset0, xa_air_l_dual_skip(ctx), {}), rset0, al_wrap((al_len(rset0) + 2)))
    )
    pm = (
        pm0
        if al_num_eq(al_len(pm0), 0)
        else (
            lambda pdefs:
                xa_air_l_rcc_param_fix(pdefs, pm0, rset, xa_air_l_rcc_fpars(pdefs, pmu, fn_sigs, {}), fn_sigs, al_wrap((al_len(pm0) + 8)))
        )(xa_air_l_rcc_filter_defs(defs, pmu, None))
    )
    names = xa_air_l_rcc_union(map_keys(pm), rset)
    if (names is None):
        return fn_sigs
    else:
        return xa_air_l_rcc_attach_direct(names, pm, rset, fn_sigs)

# Names of `xs` plus the keys of `m` not already in `xs`.
def xa_air_l_rcc_union(xs, m):
    return xa_air_l_rcc_union_loop(map_keys(m), xa_air_l_rcc_name_set(xs, {}), xs)

# Set of names.
def xa_air_l_rcc_name_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_l_rcc_name_set(tail(xs), xa_sb_put(head(xs), True, acc))

# Append the names not in `seen`.
def xa_air_l_rcc_union_loop(ks, seen, acc):
    if (ks is None):
        return acc
    elif al_truthy(xa_sb_has_p(head(ks), seen)):
        return xa_air_l_rcc_union_loop(tail(ks), seen, acc)
    else:
        return xa_air_l_rcc_union_loop(tail(ks), xa_sb_put(head(ks), True, seen), cons(head(ks), acc))

# The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention.
def xa_air_l_rcc_of(nm, fn_sigs):
    sig = (xa_sb_get_val(nm, fn_sigs) if stringp(nm) else None)
    if (pairp(sig) and (xa_list_len(sig) > 5)):
        return nth(5, sig)
    else:
        return None

# True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision.
def xa_air_l_cw_any_retguard_p(defs, tfn):
    if (defs is None):
        return None
    elif al_truthy((
        lambda d:
            (
                al_bool((nth(5, d) is None)) and
                (
                    al_bool((not al_equal(nth(0, d), tfn))) and
                    (al_equal(nth(2, d), 1) and (pairp(nth(7, d)) and al_bool((tail(nth(7, d)) is None))))
                )
            )
    )(head(defs))):
        return True
    else:
        return xa_air_l_cw_any_retguard_p(tail(defs), tfn)

# Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`.
def xa_air_l_cw_apply(sd, cmod, tfn):
    fn_sigs = (
        xa_sb_put(" ?wasm", True, nth(0, sd))
        if al_truthy(xa_tgt_wasm_p(xa_cmod_target_desc(cmod)))
        else nth(0, sd)
    )
    defs = nth(1, sd)
    if ((not (xa_cmod_trace_fn(cmod) is None)) or al_truthy(xa_cmod_no_typecheck_p(cmod))):
        return [fn_sigs, xa_vlin_sv_strip_defs(defs, cmod)]
    else:
        locals = xa_cmod_xcmlocals(cmod)
        exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), {})
        cands0 = xa_air_l_cw_cands(defs, locals, exports, tfn, {})
        dset = (
            xa_air_l_dual_cands(defs, locals, exports, fn_sigs, cmod, tfn, cands0, {})
            if al_truthy(xa_air_l_dual_on_p(cmod))
            else {}
        )
        cands = xa_air_l_dual_merge(map_keys(dset), dset, cands0)
        if (al_num_eq(al_len(cands), 0) and (not al_truthy(xa_air_l_cw_any_retguard_p(defs, tfn)))):
            return [fn_sigs, xa_vlin_sv_strip_defs(defs, cmod)]
        else:
            sqs = xa_air_l_cw_setq_sets(defs, None)
            sr = xa_air_l_cwh_solve_fast(defs, sqs, cands, fn_sigs, xa_cwh_elig(defs, locals, exports, tfn, {}))
            res = (
                xa_air_l_dual_finish(defs, sqs, sr, dset, fn_sigs, cmod, tfn)
                if (al_len(dset) > 0)
                else [
                    xa_air_l_rcc_apply(defs, head(sr), xa_air_l_rcc_fp_cap(cmod), fn_sigs),
                    xa_cwh_apply_defs(
                        xa_air_l_cw_rewrite_defs(defs, head(sr), tail(sr), cmod, tfn, None),
                        sqs,
                        head(sr)[10],
                        None
                    )
                ]
            )
            return cons(map_put(head(res), 0, xa_air_l_cw_setq_map(defs, sqs, {})), tail(res))

# True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
# `xa-air-l-sacc-gk-ok-p` accepts.
def xa_air_l_sacc_rg_ok_p(rgs):
    if (rgs is None):
        return True
    elif (not pairp(rgs)):
        return None
    elif (not (tail(rgs) is None)):
        return None
    else:
        return xa_air_l_sacc_gk_ok_p(head(rgs))

# True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
# (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
# or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
# nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
def xa_air_l_sacc_gk_ok_p(gk):
    if stringp(gk):
        return al_or(xa_air_l_gk_int_p(gk), lambda: xa_air_l_kind_testable_p(xa_air_l_gk_expand(gk)))
    elif (not pairp(gk)):
        return None
    elif al_truthy(xa_air_l_gk_or_p(gk)):
        return xa_air_l_sacc_gks_ok_p(tail(gk))
    elif al_eq(head(gk), sym("opt")):
        return xa_air_l_sacc_gk_ok_p(xa_air_l_gk_opt_inner(gk))
    else:
        return (
            True
            if al_eq(head(gk), sym("struct"))
            else (
                True
                if al_eq(head(gk), sym("raw-f64-struct"))
                else (
                    True
                    if al_eq(head(gk), sym("raw-i64-struct"))
                    else (
                        True
                        if al_eq(head(gk), sym("adt"))
                        else (
                            True
                            if al_eq(head(gk), sym("pvec"))
                            else (
                                True
                                if al_eq(head(gk), sym("tup"))
                                else al_or(xa_air_l_gk_tvec_p(gk), lambda: xa_air_l_gk_symlit_p(gk))
                            )
                        )
                    )
                )
            )
        )

# True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`.
def xa_air_l_sacc_gks_ok_p(ms):
    if (ms is None):
        return True
    elif (not pairp(ms)):
        return None
    elif al_truthy(xa_air_l_sacc_gk_ok_p(head(ms))):
        return xa_air_l_sacc_gks_ok_p(tail(ms))
    else:
        return None

# Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
# `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
def xa_air_l_sacc_body_slot(params, body, fn_sigs):
    if ((not pairp(params)) or
        (not (tail(params) is None)) or
        (not pairp(body)) or
        (not (tail(body) is None))):
        return None
    else:
        e = head(body)
        if (al_truthy(xa_air_proper_list_p(e)) and
            al_num_eq(xa_list_len(e), 3) and
            symbolp(head(e)) and
            symbolp(nth(1, e)) and
            al_eq(nth(1, e), head(params)) and
            (not al_eq(head(e), head(params))) and
            numberp(nth(2, e)) and
            (not f64p(nth(2, e))) and
            al_truthy(xa_air_l_fixnum_fits(nth(2, e)))):
            hn = symbol_to_string(head(e))
            if ((al_equal(hn, "vec-ref") and (not al_truthy(xa_sb_has_p(hn, fn_sigs)))) or
                (al_truthy(xa_bi_alias_p(hn)) and al_equal(xa_bi_name(hn), "vec-ref"))):
                return nth(2, e)
            else:
                return None
        else:
            return None

# Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
# field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
def xa_air_l_sacc_entry(d, fn_sigs, cmod):
    fname = nth(0, d)
    fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod))
    ftypes = head(xa_cmod_typtbl(cmod))
    thit = (None if (ftypes is None) else xa_sb_get(fname, ftypes))
    sig = xa_sb_get_val(fname, fn_sigs)
    k = (
        None
        if (fhit is None)
        else xa_air_l_sacc_body_slot(nth(2, tail(fhit)), nth(3, tail(fhit)), fn_sigs)
    )
    pts = (None if (thit is None) else head(tail(thit)))
    desc = (
        xa_air_l_cmod_struct_ret_guard(head(pts), cmod)
        if (pairp(pts) and (tail(pts) is None))
        else None
    )
    if (numberp(k) and
        pairp(desc) and
        al_eq(head(desc), sym("struct")) and
        (k >= 1) and
        (k <= nth(1, desc)) and
        (nth(5, d) is None) and
        al_num_eq(xa_list_len(nth(1, d)), 1) and
        al_equal(nth(2, d), 1) and
        pairp(sig) and
        (xa_list_len(sig) <= 6) and
        al_equal(nth(1, sig), 1) and
        al_equal(nth(2, sig), 0) and
        (xa_air_l_nth_or_nil(sig, 5) is None) and
        al_truthy(xa_air_l_sacc_rg_ok_p(nth(7, d)))):
        return [k, nth(1, desc), nth(2, desc), nth(7, d)]
    else:
        return None

# Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor.
def xa_air_l_sacc_sigs(defs, fn_sigs, cmod):
    if (defs is None):
        return fn_sigs
    else:
        e = xa_air_l_sacc_entry(head(defs), fn_sigs, cmod)
        nm = nth(0, head(defs))
        sig = (None if (e is None) else xa_sb_get_val(nm, fn_sigs))
        return xa_air_l_sacc_sigs(tail(defs), (
            fn_sigs
            if (e is None)
            else xa_sb_put(
                nm,
                [
                    nth(0, sig),
                    nth(1, sig),
                    nth(2, sig),
                    nth(3, sig),
                    xa_air_l_nth_or_nil(sig, 4),
                    None,
                    sym("sacc"),
                    e
                ],
                fn_sigs
            )
        ), cmod)

# Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
# instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
def xa_air_l_sacc_apply(sd, cmod):
    if ((not al_truthy(xa_cmod_o2_p(cmod))) or
        (xa_cmod_typtbl(cmod) is None) or
        (not (xa_cmod_trace_fn(cmod) is None)) or
        al_truthy(xa_cmod_no_typecheck_p(cmod)) or
        (not (xa_cmod_xcmprof(cmod) is None)) or
        al_truthy(xa_cmod_contracts_p(cmod))):
        return sd
    else:
        return [xa_air_l_sacc_sigs(nth(1, sd), nth(0, sd), cmod), nth(1, sd)]

# Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
# `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
# `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
# every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
# self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
def xa_air_l_bce_apply(sd, cmod):
    bt = (xa_lintbl_bce(xa_cmod_lintbl(cmod)) if al_truthy(xa_cmod_o2_p(cmod)) else None)
    if (bt is None):
        return sd
    else:
        return [nth(0, sd), xa_air_l_bce_defs(nth(1, sd), bt, None)]

# Rebuild every definition record that has a `bcetbl` entry.
def xa_air_l_bce_defs(defs, bt, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        ent = (xa_sb_get_val(nth(0, d), bt) if (pairp(d) and stringp(nth(0, d))) else None)
        return xa_air_l_bce_defs(tail(defs), bt, cons((xa_air_l_bce_def(d, ent) if pairp(ent) else d), acc))

# One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`.
def xa_air_l_bce_def(d, ent):
    groups = xa_air_l_bce_classes(nth(2, ent), None)
    return cons(
        nth(0, d),
        cons(xa_air_l_bce_params(nth(1, d), nth(0, ent), nth(3, ent), groups, None), tail(tail(d)))
    )

# Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes.
def xa_air_l_bce_classes(prs, groups):
    if (prs is None):
        return groups
    else:
        return xa_air_l_bce_classes(tail(prs), xa_air_l_bce_link(head(head(prs)), tail(head(prs)), groups))

# Merge the classes of names `a` and `b`.
def xa_air_l_bce_link(a, b, groups):
    ga = xa_air_l_bce_group_of(a, groups)
    gb = xa_air_l_bce_group_of(b, groups)
    if ((not (ga is None)) and al_equal(ga, gb)):
        return groups
    else:
        return cons(
            xa_air_h2l_bce_union(([a] if (ga is None) else ga), ([b] if (gb is None) else gb)),
            xa_air_l_bce_drop_groups(groups, ga, gb, None)
        )

# The class containing `nm`, else nil.
def xa_air_l_bce_group_of(nm, groups):
    if (groups is None):
        return None
    elif al_truthy(xa_air_h2l_bce_mem_p(nm, head(groups))):
        return head(groups)
    else:
        return xa_air_l_bce_group_of(nm, tail(groups))

# `groups` without classes `ga` and `gb`.
def xa_air_l_bce_drop_groups(groups, ga, gb, acc):
    if (groups is None):
        return reverse(acc)
    elif (al_equal(head(groups), ga) or al_equal(head(groups), gb)):
        return xa_air_l_bce_drop_groups(tail(groups), ga, gb, acc)
    else:
        return xa_air_l_bce_drop_groups(tail(groups), ga, gb, cons(head(groups), acc))

# Index of the class containing `nm` in `groups`, else nil.
def xa_air_l_bce_group_idx(nm, groups, i):
    if (groups is None):
        return None
    elif al_truthy(xa_air_h2l_bce_mem_p(nm, head(groups))):
        return i
    else:
        return xa_air_l_bce_group_idx(nm, tail(groups), al_wrap((i + 1)))

# Value paired with name `nm` in an association list of `(name . value)` cells, else nil.
def xa_air_l_bce_assoc(nm, al):
    if (al is None):
        return None
    elif al_equal(head(head(al)), nm):
        return tail(head(al))
    else:
        return xa_air_l_bce_assoc(nm, tail(al))

# Parameter specs `(name type facts)` with the facts of each name added.
def xa_air_l_bce_params(ps, ge0s, lenks, groups, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = (xa_air_ident_str(nth(0, p)) if pairp(p) else None)
        f0 = (nth(2, p) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else None)
        lk = (xa_air_l_bce_assoc(pn, lenks) if stringp(pn) else None)
        gi = (xa_air_l_bce_group_idx(pn, groups, 0) if stringp(pn) else None)
        f1 = (
            cons(["range", 0, 1152921504606846975], f0)
            if (stringp(pn) and al_truthy(xa_air_h2l_bce_mem_p(pn, ge0s)))
            else f0
        )
        f2 = (cons(["len-is", lk], f1) if numberp(lk) else f1)
        f3 = (cons(["len-class", ("c" + number_to_string(gi))], f2) if numberp(gi) else f2)
        return xa_air_l_bce_params(tail(ps), ge0s, lenks, groups, cons((p if (al_eq(f3, f0) or (not pairp(tail(p)))) else [nth(0, p), nth(1, p), f3]), acc))

# Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
# and resolve return arities.
def xa_air_l_scan_cmod(cmod0, top_fn, ext_sigs):
    cmod = xa_bor_cmod_with_ext(xa_rec_cmod_add_preds(xa_rstl_lower_cmod(cmod0)))
    tfn = ("xa_main" if (top_fn is None) else (top_fn if (stringp(top_fn) and (al_len(top_fn) > 0)) else (lambda ts: (ts if stringp(ts) else "xa_main"))(xa_air_ident_str(top_fn))))
    tt = xa_cmod_typtbl(cmod)
    ftypes = (None if (tt is None) else head(tt))
    ffi = xa_cmod_ffi(cmod)
    exts = (head(ffi) if pairp(ffi) else None)
    sigs_seed = xa_air_l_cmod_add_externs(exts, ({} if (ext_sigs is None) else ext_sigs))
    dr = xa_air_l_cmod_scan_defs_loop(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod), cmod, ftypes, xa_cmod_fncaps(cmod), xa_cmod_trace_fn(cmod), sigs_seed, None)
    if al_truthy(xa_air_err_p(dr)):
        return dr
    else:
        fn_sigs0 = head(tail(dr))
        defs_rev = tail(tail(dr))
        tops = xa_cmod_xcmtops(cmod)
        sr = (
            xa_air_ok(xa_air_l_resolve_retcnts(reverse(defs_rev), fn_sigs0))
            if (tops is None)
            else xa_air_l_scan_top_loop(tops, fn_sigs0, defs_rev, None, tfn)
        )
        if al_truthy(xa_air_err_p(sr)):
            return sr
        else:
            return xa_air_ok(
                xa_air_l_loop_opt_apply(xa_air_l_std_getor_apply(
                    xa_air_l_sacc_apply(xa_air_l_bce_apply(xa_air_l_cw_apply(tail(sr), cmod, tfn), cmod), cmod),
                    cmod
                ), cmod)
            )

# Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
# else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
def xa_air_l_loop_opt_apply(sd, cmod):
    lo0 = (
        (sym("acr-preempt") if al_truthy(xa_cmod_acr_preempt_p(cmod)) else True)
        if al_truthy(xa_cmod_o2_p(cmod))
        else None
    )
    lo = (cons(sym("size"), lo0) if (al_truthy(lo0) and al_truthy(xa_cmod_opt_size_p(cmod))) else lo0)
    fast = al_equal(xa_cmod_fp_contract_key(cmod), "fp-contract=fast")
    if (al_truthy(lo) or al_truthy(fast)):
        return cons(
            nth(0, sd),
            cons(
                xa_air_l_loop_opt_defs(nth(1, sd), (cons(sym("fp-contract-fast"), lo) if al_truthy(fast) else lo), None),
                tail(tail(sd))
            )
        )
    else:
        return sd

# Tail-recursive definition loop of xa-air-l-loop-opt-apply.
def xa_air_l_loop_opt_defs(defs, tag, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        return xa_air_l_loop_opt_defs(tail(defs), tag, cons(append(xa_dws_pad13(d, 0, (nth(13, d) if (xa_list_len(d) > 13) else None), None), [tag]), acc))

# Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
# checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
# per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
# module has escaping effectful closures (`" ?xe " = 1`).
def xa_air_l_cmod_pure_clo_p(cmod, pure_clo_verified):
    return al_bool((not (pure_clo_verified is None)))

# Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
# interprocedural effects.
def xa_air_l_lower_mod_cmod_opts(cmod, top_fn, opts):
    op = xa_air_l_cmod_parse_opts(opts)
    mod_name = nth(0, op)
    pure_clo_verified = xa_air_l_cmod_pure_clo_p(cmod, nth(1, op))
    ext_sigs = nth(2, op)
    mn = (lambda s: (s if stringp(s) else "module"))(xa_air_ident_str(mod_name))
    tfn = ("xa_main" if (top_fn is None) else (top_fn if (stringp(top_fn) and (al_len(top_fn) > 0)) else (lambda ts: (ts if stringp(ts) else "xa_main"))(xa_air_ident_str(top_fn))))
    sr = xa_air_l_scan_cmod(cmod, tfn, ext_sigs)
    if al_truthy(xa_air_err_p(sr)):
        return sr
    else:
        fn_sigs = nth(0, tail(sr))
        defs = nth(1, tail(sr))
        cb_map = xa_ffi_collect_callback_map(cmod)
        has_cb = (al_bool((not (cb_map is None))) and al_bool((al_len(cb_map) > 0)))
        has_ext = al_or(xa_air_l_has_extern_c_sigs_p(fn_sigs), lambda: has_cb)
        st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), None, 0)
        st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, None, None, tfn)
        lr = xa_air_l_lower_defs_loop(defs, st0a, None)
        if al_truthy(xa_air_err_p(lr)):
            return lr
        else:
            fns0 = head(tail(lr))
            data = tail(tail(lr))
            fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, None), cmod, tfn, cb_map)
            mattrs = ["target-independent"]
            return xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs))

# Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag.
def xa_air_lower_mod_forms_opts(mod_name, forms, top_fn_name, pure_clo_verified):
    return xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, None)

# Public API: lower module forms to AIR-H with a custom entry function name.
def xa_air_lower_mod_forms(mod_name, forms, top_fn_name):
    return xa_air_lower_mod_forms_opts(mod_name, forms, top_fn_name, None)

# Public API: lower module forms to AIR-H using the default `xa_main` entry function name.
def xa_air_lower_forms(mod_name, forms):
    return xa_air_lower_mod_forms(mod_name, forms, "xa_main")

# Public API: parse an ALIEN source string and lower it into an AIR-H module.
def xa_air_lower_str(mod_name, src):
    if (not stringp(src)):
        return xa_air_err("air-lower: expected string source")
    else:
        forms = xa_std_parse_lisp(src)
        return xa_air_lower_forms(mod_name, forms)

# Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text.
def xa_air_lower_to_text(mod_name, src):
    lr = xa_air_lower_str(mod_name, src)
    if al_truthy(xa_air_err_p(lr)):
        return lr
    else:
        mod = tail(lr)
        priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(mod), "privileged")
        vr = xa_air_verify_mod_opts(mod, priv_p)
        if (head(vr) is None):
            return xa_air_err(xa_air_l_join_errs(nth(1, vr), ""))
        else:
            return xa_air_ok(xa_air_print_mod(mod))

