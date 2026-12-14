# [Alien pure view (python) | 228 fns, 0 structs | 1 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `s` is a keyword symbol name (`:foo`, length >= 2).
def xae_t15_kw_sym_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 58)))

# True when `s` is a structural record type head (`record` or `!record`).
def xae_t15_record_head_p(s: str) -> bool:
    return (al_equal(s, "record") or al_equal(s, "!record"))

# True when `texpr` is a `(record ...)` or `(!record ...)` list form.
def xae_t15_record_form_p(texpr) -> bool:
    return (
        (
            (
                xae_t15_record_head_p(string_downcase(str(head(texpr))))
                if (not (head(texpr) is None))
                else None
            )
            if symbolp(head(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# True when `x` is a `(:type ...)` associated-type declaration or binding entry.
def xae_t15_assoc_form_p(x) -> bool:
    return (
        pairp(x) and
        (
            symbolp(head(x)) and
            (al_bool((not (head(x) is None))) and al_equal(string_downcase(str(head(x))), ":type"))
        )
    )

# Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space.
def xae_t15_chk_no_lead_space(raw: str) -> bool:
    base = tail(xae_split_mod_prefix(raw))
    if (((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 32)) or
        ((al_len(base) > 0) and al_num_eq(al_at(base, 0), 32))):
        return xae_raise(("Type error: type name |" + raw + "| is reserved: names may not start with a space"))
    else:
        return True

# Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin.
def xae_t15_chk_decl_type_name(raw: str, errpfx: str) -> bool:
    _sp = xae_t15_chk_no_lead_space(raw)
    low = string_downcase(raw)
    base = tail(xae_split_mod_prefix(low))
    if (al_equal(base, "record") or al_equal(base, "dyn") or al_truthy(xae_t15_kw_sym_p(base))):
        return xae_raise((errpfx + ": invalid type name " + raw))
    else:
        return True

# Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
# whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
def xae_t15_impl_par_form_p(args) -> bool:
    return (
        (
            (
                (
                    (
                        lambda y:
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    lambda bn:
                                                        (
                                                            al_bool((not al_truthy(xae_impl_def_head_p(string_to_symbol(bn))))) and
                                                            al_bool((not al_truthy(xae_t15_kw_sym_p(bn))))
                                                        )
                                                )(xae_base_name(string_downcase(str(head(y)))))
                                                if (not (head(y) is None))
                                                else None
                                            )
                                            if symbolp(head(y))
                                            else None
                                        )
                                        if pairp(tail(y))
                                        else None
                                    )
                                    if al_truthy(xae_proper_list_p(y))
                                    else None
                                )
                                if pairp(y)
                                else None
                            )
                    )(head(tail(args)))
                    if al_truthy(xae_proper_list_p(head(args)))
                    else None
                )
                if al_truthy(xae_proper_list_p(args))
                else None
            )
            if pairp(tail(args))
            else None
        )
        if pairp(args)
        else None
    )

# Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`.
# local
def xae_t15_parse_where_one(c, nstr: str):
    if (not (pairp(c) and al_truthy(xae_proper_list_p(c)) and symbolp(head(c)) and (not (head(c) is None)))):
        return xae_raise(("Type error: malformed :where constraint " + xae_format_sexp(c) + " in " + nstr))
    else:
        hd = string_downcase(str(head(c)))
        n = xae_proper_list_len_loop(c, 0)
        if al_equal(hd, "="):
            if (al_num_eq(n, 3) and
                pairp(head(tail(c))) and
                al_truthy(xae_proper_list_p(head(tail(c)))) and
                symbolp(head(head(tail(c)))) and
                (not (head(head(tail(c))) is None)) and
                pairp(tail(head(tail(c))))):
                return [sym("eq"), string_downcase(str(head(head(tail(c))))), tail(head(tail(c))), nth(2, c)]
            else:
                return xae_raise(("Type error: malformed equality constraint " + xae_format_sexp(c) + " in " + nstr))
        elif ((n < 2) or al_truthy(xae_sym_bang_p(head(c))) or al_truthy(xae_t15_kw_sym_p(hd))):
            return xae_raise(("Type error: malformed :where constraint " + xae_format_sexp(c) + " in " + nstr))
        else:
            return [sym("trait"), hd, tail(c)]

# Parses a non-empty `:where` tail inside a generic function header.
def xae_t15_parse_where_tail(ps, nstr: str, seen):
    if (not pairp(ps)):
        return xae_raise("Type error: :where needs at least one constraint")
    else:
        return xae_t15_parse_where_loop(ps, nstr, None)

# Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`.
def xae_t15_merge_unary_wcons(wcons, tpset, cns):
    if (not pairp(wcons)):
        return cns
    else:
        w = head(wcons)
        tp = xae_t18b_unary_wcon_tp(w, tpset)
        return xae_t15_merge_unary_wcons(tail(wcons), tpset, (cns if (tp is None) else xae_t15_add_cns_trait(tp, al_at(w, 1), cns)))

# Adds trait `tr` to `tp`'s constraint list inside `cns`.
# local
def xae_t15_add_cns_trait(tp: str, tr: str, cns):
    if (not pairp(cns)):
        return [[tp, tr]]
    elif al_equal(head(head(cns)), tp):
        if al_truthy(xae_eff_member_p(tr, tail(head(cns)))):
            return cns
        else:
            return cons(cons(tp, cons(tr, tail(head(cns)))), tail(cns))
    else:
        return cons(head(cns), xae_t15_add_cns_trait(tp, tr, tail(cns)))

# Accumulates parsed `:where` constraints in declaration order.
# local
def xae_t15_parse_where_loop(ps, nstr: str, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_t15_parse_where_loop(tail(ps), nstr, cons(xae_t15_parse_where_one(head(ps), nstr), acc))

# Lexicographic byte comparison `a < b` on strings.
# local
def xae_t15_str_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return al_bool((i < nb))
    elif (i >= nb):
        return None
    elif al_num_eq(al_at(a, i), al_at(b, i)):
        return xae_t15_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
    else:
        return al_bool((al_at(a, i) < al_at(b, i)))

# True when string `a` sorts lexicographically before string `b`.
# local
def xae_t15_str_lt_p(a: str, b: str) -> bool:
    return xae_t15_str_lt_loop(a, b, 0, al_len(a), al_len(b))

# Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list.
# local
def xae_t15_insert_field(fld, sorted):
    if (sorted is None):
        return [fld]
    elif al_truthy(xae_t15_str_lt_p(al_at(fld, 0), al_at(head(sorted), 0))):
        return cons(fld, sorted)
    else:
        return cons(head(sorted), xae_t15_insert_field(fld, tail(sorted)))

# Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`.
# local
def xae_t15_parse_rec_field(f):
    n = (xae_proper_list_len_loop(f, 0) if pairp(f) else -1)
    if (al_num_eq(n, 2) and symbolp(head(f)) and (not (head(f) is None))):
        ks = string_downcase(str(head(f)))
        if (not al_truthy(xae_t15_kw_sym_p(ks))):
            return xae_raise(("Type error: record key must be a keyword symbol, got " + str(head(f))))
        else:
            return [ks, None, head(tail(f))]
    elif (al_num_eq(n, 3) and
        symbolp(head(f)) and
        (not (head(f) is None)) and
        symbolp(head(tail(f))) and
        (not (head(tail(f)) is None)) and
        al_equal(string_downcase(str(head(tail(f)))), ":opt")):
        ks = string_downcase(str(head(f)))
        if (not al_truthy(xae_t15_kw_sym_p(ks))):
            return xae_raise(("Type error: record key must be a keyword symbol, got " + str(head(f))))
        else:
            return [ks, True, nth(2, f)]
    else:
        return xae_raise(("Type error: malformed record field " + xae_format_sexp(f) + ", expected (:key T) or (:key :opt T)"))

# Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable.
# local
def xae_t15_parse_rec_args(args, seen, sorted):
    if (args is None):
        return (True, sorted, None)
    elif (not pairp(args)):
        return xae_raise(("Type error: malformed record type tail " + xae_format_sexp(args)))
    else:
        a = head(args)
        rest = tail(args)
        if (symbolp(a) and (not (a is None)) and al_equal(string_downcase(str(a)), "&open")):
            if (rest is None):
                return (None, sorted, None)
            elif (pairp(rest) and (tail(rest) is None) and symbolp(head(rest)) and (not (head(rest) is None))):
                return (None, sorted, string_downcase(str(head(rest))))
            else:
                return xae_raise("Type error: &open must end a record type")
        elif pairp(a):
            fld = xae_t15_parse_rec_field(a)
            ks = al_at(fld, 0)
            if (ks in seen):
                return xae_raise(("Type error: duplicate record key " + ks))
            else:
                return xae_t15_parse_rec_args(rest, map_put(seen, ks, True), xae_t15_insert_field(fld, sorted))
        else:
            return xae_raise(("Type error: malformed record field " + xae_format_sexp(a) + ", expected (:key T) or (:key :opt T)"))

# Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`.
def xae_t15_parse_record(texpr):
    hd = head(texpr)
    isb = xae_sym_bang_p(hd)
    closed, fields, rvar = xae_t15_parse_rec_args(tail(texpr), {}, None)
    return [closed, fields, rvar, isb]

# Checks record nesting depth (including through expanded aliases) against the 16-level cap.
# local
def xae_t15_chk_rec_depth(texpr, smap, tpset, depth: int) -> bool:
    if (depth > 16):
        return xae_raise("Type error: record type nests deeper than 16 levels")
    else:
        et = xae_expand_type(texpr, smap, tpset, {}, {})
        if al_truthy(xae_t15_record_form_p(et)):
            if (depth >= 16):
                return xae_raise("Type error: record type nests deeper than 16 levels")
            else:
                rec = xae_t15_parse_record(et)
                return xae_t15_chk_rec_fields_depth(al_at(rec, 1), smap, tpset, al_wrap((depth + 1)))
        elif al_truthy(xae_t12_refine_p(et, smap, tpset)):
            return xae_t15_chk_rec_depth(head(et), smap, tpset, depth)
        elif al_truthy(xae_t12_quote_type_p(et)):
            return True
        elif (pairp(et) and
            al_truthy(xae_proper_list_p(et)) and
            symbolp(head(et)) and
            (not (head(et) is None)) and
            al_truthy((lambda hs: (al_equal(hs, "fn") or al_equal(hs, "function")))(string_downcase(str(head(et)))))):
            if (pairp(tail(et)) and pairp(tail(tail(et)))):
                if (pairp(head(tail(et))) and al_truthy(xae_proper_list_p(head(tail(et))))):
                    xae_t15_chk_list_depth(head(tail(et)), smap, tpset, depth)
                else:
                    True
                return xae_t15_chk_rec_depth(nth(2, et), smap, tpset, depth)
            else:
                return True
        elif (pairp(et) and al_truthy(xae_proper_list_p(et))):
            return xae_t15_chk_list_depth(tail(et), smap, tpset, depth)
        else:
            return True

# Checks nesting depth across all parsed field types of a record.
# local
def xae_t15_chk_rec_fields_depth(fields, smap, tpset, depth: int) -> bool:
    if (fields is None):
        return True
    else:
        xae_t15_chk_rec_depth(al_at(head(fields), 2), smap, tpset, depth)
        return xae_t15_chk_rec_fields_depth(tail(fields), smap, tpset, depth)

# Checks nesting depth across elements of a compound non-record type expression.
# local
def xae_t15_chk_list_depth(xs, smap, tpset, depth: int) -> bool:
    if (xs is None):
        return True
    else:
        xae_t15_chk_rec_depth(head(xs), smap, tpset, depth)
        return xae_t15_chk_list_depth(tail(xs), smap, tpset, depth)

# Validates every field type inside a parsed record field list.
# local
def xae_t15_validate_rec_fields(fields, smap, tpset, effset, depth: int) -> bool:
    if (fields is None):
        return True
    else:
        ft = al_at(head(fields), 2)
        xae_t21_chk_rec_field_no_lin(ft)
        xae_validate_type_expr(ft, smap, tpset, effset, True, None)
        xae_t15_chk_rec_depth(ft, smap, tpset, al_wrap((depth + 1)))
        return xae_t15_validate_rec_fields(tail(fields), smap, tpset, effset, depth)

# Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth.
def xae_t15_validate_record(texpr, smap, tpset, effset, intarg, isb, depth: int) -> bool:
    if (al_truthy(isb) and al_truthy(intarg)):
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    else:
        rec = xae_t15_parse_record(texpr)
        fields = al_at(rec, 1)
        rvar = al_at(rec, 2)
        if ((not (rvar is None)) and (not al_truthy(xae_lr_tp_p(tpset, rvar)))):
            return xae_raise(("Type error: row variable " + rvar + " is not declared in the header"))
        else:
            return xae_t15_validate_rec_fields(fields, smap, tpset, effset, depth)

# Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising.
def xae_t15_record_type_expr_p(expr, smap, tpset) -> bool:
    return xae_t15_rec_args_shape_p(tail(expr))

# Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`.
# local
def xae_t15_rec_args_shape_p(args) -> bool:
    if (args is None):
        return True
    elif (symbolp(head(args)) and
        (not (head(args) is None)) and
        al_equal(string_downcase(str(head(args))), "&open")):
        return (
            al_bool((tail(args) is None)) or
            (
                al_bool((tail(tail(args)) is None)) and
                (symbolp(head(tail(args))) and al_bool((not (head(tail(args)) is None))))
            )
        )
    elif (pairp(head(args)) and
        al_truthy(xae_proper_list_p(head(args))) and
        symbolp(head(head(args))) and
        (not (head(head(args)) is None)) and
        al_truthy(xae_t15_kw_sym_p(string_downcase(str(head(head(args))))))):
        n = xae_proper_list_len_loop(head(args), 0)
        return (
            xae_t15_rec_args_shape_p(tail(args))
            if (al_num_eq(n, 2) or
                (al_num_eq(n, 3) and
                    symbolp(head(tail(head(args)))) and
                    al_equal(string_downcase(str(head(tail(head(args))))), ":opt")))
            else None
        )
    else:
        return None

# Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks.
def xae_t15_alias_refs_record(texpr, tpset, smap, acc):
    return xae_t15_alias_refs_rec_args(tail(texpr), tpset, smap, acc)

# Walks record field specs collecting alias names from field value types.
# local
def xae_t15_alias_refs_rec_args(args, tpset, smap, acc):
    if (not pairp(args)):
        return acc
    else:
        a = head(args)
        if (pairp(a) and al_truthy(xae_proper_list_p(a))):
            n = xae_proper_list_len_loop(a, 0)
            if al_num_eq(n, 2):
                return xae_t15_alias_refs_rec_args(tail(args), tpset, smap, xae_alias_refs_loop(head(tail(a)), tpset, smap, acc))
            elif al_num_eq(n, 3):
                return xae_t15_alias_refs_rec_args(tail(args), tpset, smap, xae_alias_refs_loop(nth(2, a), tpset, smap, acc))
            else:
                return xae_t15_alias_refs_rec_args(tail(args), tpset, smap, acc)
        else:
            return xae_t15_alias_refs_rec_args(tail(args), tpset, smap, acc)

# Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact.
def xae_t15_expand_record_in(texpr, smap, tpset, submap, visiting, budget):
    eargs, asz, b1 = xae_t15_expand_rec_args(tail(texpr), smap, tpset, submap, visiting, budget, None, 0)
    return (cons(head(texpr), eargs), al_wrap((1 + asz)), b1)

# Expands field types across the argument list of a record type expression.
# local
def xae_t15_expand_rec_args(args, smap, tpset, submap, visiting, budget, acc, sz):
    if (not pairp(args)):
        return (reverse(acc), sz, budget)
    else:
        a = head(args)
        if (pairp(a) and
            al_truthy(xae_proper_list_p(a)) and
            symbolp(head(a)) and
            (not (head(a) is None)) and
            al_truthy(xae_t15_kw_sym_p(string_downcase(str(head(a)))))):
            n = xae_proper_list_len_loop(a, 0)
            if al_num_eq(n, 2):
                et, esz, b1 = xae_expand_type_in(head(tail(a)), smap, tpset, submap, visiting, budget)
                return xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, b1, cons([head(a), et], acc), al_wrap((sz + al_wrap((1 + esz)))))
            elif (al_num_eq(n, 3) and
                symbolp(head(tail(a))) and
                al_equal(string_downcase(str(head(tail(a)))), ":opt")):
                et, esz, b1 = xae_expand_type_in(nth(2, a), smap, tpset, submap, visiting, budget)
                return xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, b1, cons([head(a), head(tail(a)), et], acc), al_wrap((sz + al_wrap((2 + esz)))))
            else:
                return xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1)))
        else:
            return xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1)))

# Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding.
# local
def xae_t15_pt_to_sexp(pt):
    if al_equal(pt, 0):
        return sym("any")
    elif al_equal(pt, 1):
        return sym("i64")
    elif al_truthy(xae_or_pt_p(pt)):
        return cons(sym("or"), xae_t15_pts_to_sexp(tail(pt), None))
    elif al_truthy(xae_opt_pt_p(pt)):
        return [sym("?"), xae_t15_pt_to_sexp(tail(pt))]
    elif pairp(pt):
        return [sym("struct"), head(pt)]
    elif al_truthy(xae_str_pfx_p(pt, "rec:")):
        return head(parse_lisp(al_sub(pt, 4, al_len(pt))))
    elif al_truthy(xae_str_pfx_p(pt, "sym:")):
        return [sym("quote"), string_to_symbol(al_sub(pt, 4, al_len(pt)))]
    elif al_truthy(xae_str_pfx_p(pt, "tup:")):
        return cons(sym("tuple"), xae_t15_repeat_any(xae_parse_uint_loop(pt, 4, al_len(pt), 0), None))
    elif al_truthy(xae_str_pfx_p(pt, "vecn:")):
        return [sym("vec"), sym("any"), xae_parse_uint_loop(pt, 5, al_len(pt), 0)]
    elif al_truthy(xae_str_pfx_p(pt, "f64vn:")):
        return [sym("f64-vec"), xae_parse_uint_loop(pt, 6, al_len(pt), 0)]
    elif al_truthy(xae_str_pfx_p(pt, "i64vn:")):
        return [sym("i64-vec"), xae_parse_uint_loop(pt, 6, al_len(pt), 0)]
    elif al_truthy(xae_str_pfx_p(pt, "f32vn:")):
        return [sym("f32-vec"), xae_parse_uint_loop(pt, 6, al_len(pt), 0)]
    elif al_truthy(xae_str_pfx_p(pt, "i32vn:")):
        return [sym("i32-vec"), xae_parse_uint_loop(pt, 6, al_len(pt), 0)]
    elif al_truthy(xae_str_pfx_p(pt, "u8vn:")):
        return [sym("u8-vec"), xae_parse_uint_loop(pt, 5, al_len(pt), 0)]
    elif al_truthy(xae_t12_lenvar_pt_p(pt)):
        return xae_t21_lenvar_to_sexp(pt)
    elif al_truthy(xae_str_pfx_p(pt, "opt:")):
        inn = xae_opt_inner_pt(pt)
        return [sym("?"), xae_t15_pt_to_sexp(inn)]
    elif stringp(pt):
        return string_to_symbol(pt)
    else:
        return sym("any")

# Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction.
# local
def xae_t15_repeat_any(n: int, acc):
    if (n <= 0):
        return acc
    else:
        return xae_t15_repeat_any(al_wrap((n - 1)), cons(sym("any"), acc))

# Maps `xae-t15-pt-to-sexp` over a list of union member descriptors.
# local
def xae_t15_pts_to_sexp(pts, acc):
    if (pts is None):
        return reverse(acc)
    else:
        return xae_t15_pts_to_sexp(tail(pts), cons(xae_t15_pt_to_sexp(head(pts)), acc))

# Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors.
# local
def xae_t15_norm_rec_fields(fields, tpset, smap, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        ksym = string_to_symbol(al_at(f, 0))
        optp = al_at(f, 1)
        fpt = xae_norm_type(al_at(f, 2), tpset, smap)
        fsexp = xae_t15_pt_to_sexp(fpt)
        entry = ([ksym, sym(":opt"), fsexp] if al_truthy(optp) else [ksym, fsexp])
        return xae_t15_norm_rec_fields(tail(fields), tpset, smap, cons(entry, acc))

# Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`.
def xae_t15_norm_record(typ, tpset, smap) -> str:
    rec = xae_t15_parse_record(typ)
    closed = al_at(rec, 0)
    fsexps = xae_t15_norm_rec_fields(al_at(rec, 1), tpset, smap, None)
    body = (fsexps if al_truthy(closed) else append(fsexps, [sym("&open")]))
    return ("rec:" + xae_format_sexp(cons(sym("record"), body)))

# Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys.
# local
def xae_t15_rec_fields_ok_p(fields, v, smap, nreq: int, nopt: int):
    if (fields is None):
        return (True, nreq, nopt)
    else:
        f = head(fields)
        ksym = string_to_symbol(al_at(f, 0))
        optp = al_at(f, 1)
        fpt = xae_norm_type(al_at(f, 2), {}, smap)
        present = al_bool((ksym in v))
        if ((not al_truthy(optp)) and (not al_truthy(present))):
            return (None, 0, 0)
        elif (not al_truthy(present)):
            return xae_t15_rec_fields_ok_p(tail(fields), v, smap, nreq, nopt)
        elif (not al_truthy(xae_type_ok_p(fpt, v.get(ksym), smap))):
            return (None, 0, 0)
        elif al_truthy(optp):
            return xae_t15_rec_fields_ok_p(tail(fields), v, smap, nreq, al_wrap((nopt + 1)))
        else:
            return xae_t15_rec_fields_ok_p(tail(fields), v, smap, al_wrap((nreq + 1)), nopt)

# Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
# and exact key count for closed records (handling both host maps and wrapped nan-maps).
def xae_t15_rec_ok_p(pt: str, v, smap) -> bool:
    if (not al_truthy(xae_mapp(v))):
        return None
    else:
        parsed = parse_lisp(al_sub(pt, 4, al_len(pt)))
        rec = (
            xae_t15_parse_record(head(parsed))
            if (pairp(parsed) and al_truthy(xae_t15_record_form_p(head(parsed))))
            else None
        )
        if (rec is None):
            return None
        else:
            bv = (xae_nan_map_base(v) if al_truthy(xae_nan_map_p(v)) else v)
            ok, nreq, nopt = xae_t15_rec_fields_ok_p(al_at(rec, 1), bv, smap, 0, 0)
            return (
                (
                    al_bool((not al_truthy(al_at(rec, 0)))) or
                    al_bool(al_num_eq(xae_map_len_val(v), al_wrap((nreq + nopt))))
                )
                if al_truthy(ok)
                else None
            )

# Collects refinement predicates for every required and optional field of a record type bound to expression `to`.
# local
def xae_t15_rec_field_preds(fields, smap, tpset, to, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        ksym = string_to_symbol(al_at(f, 0))
        optp = al_at(f, 1)
        ft = al_at(f, 2)
        get_e = [sym("map-get"), to, [sym("quote"), ksym]]
        fps = xae_t12_preds_for(ft, smap, tpset, get_e)
        if (fps is None):
            return xae_t15_rec_field_preds(tail(fields), smap, tpset, to, acc)
        elif al_truthy(optp):
            guarded = [sym("or"), [sym("not"), [sym("map-has"), to, [sym("quote"), ksym]]], xae_t12_conj(fps)]
            return xae_t15_rec_field_preds(tail(fields), smap, tpset, to, cons(guarded, acc))
        else:
            return xae_t15_rec_field_preds(tail(fields), smap, tpset, to, xae_rev_append(fps, acc))

# True when `texpr` can expand to a record type without raising on an under-applied generic alias.
# local
def xae_t15_maybe_rec_p(texpr, smap, tpset) -> bool:
    if al_truthy(xae_t15_record_form_p(texpr)):
        return True
    elif (symbolp(texpr) and (not (texpr is None))):
        low = string_downcase(str(texpr))
        arec = (None if (low in tpset) else xae_lookup_alias(low, smap))
        return (al_bool((not (arec is None))) and al_bool((al_at(arec, 0) is None)))
    elif (pairp(texpr) and
        symbolp(head(texpr)) and
        (not (head(texpr) is None)) and
        al_truthy(xae_proper_list_p(texpr))):
        low = string_downcase(str(head(texpr)))
        arec = xae_lookup_alias(low, smap)
        return (
            al_bool((not (arec is None))) and
            al_bool(al_num_eq(xae_proper_list_len_loop(al_at(arec, 0), 0), xae_proper_list_len_loop(tail(texpr), 0)))
        )
    else:
        return None

# Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases).
def xae_t15_rec_refine_preds(texpr, smap, tpset, to):
    if (not al_truthy(xae_t15_maybe_rec_p(texpr, smap, tpset))):
        return None
    else:
        et = xae_expand_type(texpr, smap, tpset, {}, {})
        if al_truthy(xae_t15_record_form_p(et)):
            rec = xae_t15_parse_record(et)
            return xae_t15_rec_field_preds(al_at(rec, 1), smap, tpset, to, None)
        elif (al_truthy(xae_t12_opt_type_p(et)) and al_truthy(xae_t15_record_form_p(xae_t12_unwrap_opt(et)))):
            rec = xae_t15_parse_record(xae_t12_unwrap_opt(et))
            fps = xae_t15_rec_field_preds(al_at(rec, 1), smap, tpset, to, None)
            if (fps is None):
                return None
            else:
                return [[sym("if"), [sym("null"), to], True, xae_t12_conj(fps)]]
        else:
            return None

# Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
# qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
def xae_t15_mod_add_trait_assocs(f, typmap):
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    ar = (xae_t18b_hdr_tp_count(tail(hdr)) if (pairp(hdr) and al_truthy(xae_proper_list_p(hdr))) else 1)
    items = (xae_trait_body_items(tail(tail(f))) if pairp(tail(f)) else None)
    return xae_t15_mod_add_assocs_loop(items, ar, typmap)

# Spine loop registering each `(:type Name ...)` entry into `typmap`.
# local
def xae_t15_mod_add_assocs_loop(items, ar: int, typmap):
    if (not pairp(items)):
        return typmap
    else:
        it = head(items)
        if (al_truthy(xae_t15_assoc_form_p(it)) and
            pairp(tail(it)) and
            symbolp(head(tail(it))) and
            (not (head(tail(it)) is None))):
            return xae_t15_mod_add_assocs_loop(tail(items), ar, map_put(typmap, string_downcase(str(head(tail(it)))), ar))
        else:
            return xae_t15_mod_add_assocs_loop(tail(items), ar, typmap)

# Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
# `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
def xae_t15_mod_rw_record(texpr, tpset, env, lex):
    return cons(head(texpr), xae_t15_mod_rw_rec_args(tail(texpr), tpset, env, lex, None))

# Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified.
# local
def xae_t15_mod_rw_rec_args(args, tpset, env, lex, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        a = head(args)
        if (pairp(a) and al_truthy(xae_proper_list_p(a))):
            n = xae_proper_list_len_loop(a, 0)
            if al_num_eq(n, 2):
                return xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons([head(a), xae_mod_rw_type_lex(head(tail(a)), tpset, env, lex)], acc))
            elif (al_num_eq(n, 3) and
                symbolp(head(tail(a))) and
                al_equal(string_downcase(str(head(tail(a)))), ":opt")):
                return xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons([head(a), head(tail(a)), xae_mod_rw_type_lex(nth(2, a), tpset, env, lex)], acc))
            else:
                return xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(a, acc))
        else:
            return xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(a, acc))

# Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope.
def xae_t15_mod_rw_assoc_decl(m, curmod, env, tdisp: str):
    if (not (al_truthy(xae_proper_list_p(m)) and
        pairp(tail(m)) and
        symbolp(head(tail(m))) and
        (not (head(tail(m)) is None)))):
        return m
    else:
        nm = xae_mod_qualify_trait_binder(head(tail(m)), curmod, tdisp)
        bnds = xae_mod_rw_hdr_tnames(tail(tail(m)), env, None)
        return cons(head(m), cons(nm, bnds))

# Rewrites an impl associated-type binding `(:type Name T)` in module scope.
def xae_t15_mod_rw_assoc_bind(d, env):
    if (not (al_truthy(xae_proper_list_p(d)) and
        al_num_eq(xae_proper_list_len_loop(d, 0), 3) and
        symbolp(head(tail(d))) and
        (not (head(tail(d)) is None)))):
        return d
    else:
        nm = xae_mod_rw_sym(head(tail(d)), {}, None, env)
        ty = xae_mod_rw_type(nth(2, d), xae_mod_env_tpset(env), env)
        return [head(d), nm, ty]

# Rewrites constraints after `:where` in a generic `def` header during module flattening.
def xae_t15_mod_rw_where_list(cs, env, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        return xae_t15_mod_rw_where_list(tail(cs), env, cons(
            (
                (
                    lambda h:
                        (
                            [
                                head(c),
                                cons(
                                    xae_mod_rw_sym(head(head(tail(c))), {}, None, env),
                                    xae_mod_rw_type_list(tail(head(tail(c))), xae_mod_env_tpset(env), env, None)
                                ),
                                xae_mod_rw_type(nth(2, c), xae_mod_env_tpset(env), env)
                            ]
                            if (al_equal(h, "=") and
                                al_num_eq(xae_proper_list_len_loop(c, 0), 3) and
                                pairp(head(tail(c))) and
                                symbolp(head(head(tail(c)))))
                            else cons(
                                xae_mod_rw_sym(head(c), {}, None, env),
                                xae_mod_rw_type_list(tail(c), xae_mod_env_tpset(env), env, None)
                            )
                        )
                )(string_downcase(str(head(c))))
                if (pairp(c) and al_truthy(xae_proper_list_p(c)) and symbolp(head(c)) and (not (head(c) is None)))
                else c
            ),
            acc
        ))

# True when a trait record has >= 2 type parameters (multi-parameter trait).
def xae_t15_mp_trait_p(trec) -> bool:
    return (al_bool((al_len(trec) >= 5)) and (pairp(al_at(trec, 4)) and pairp(tail(al_at(trec, 4)))))

# Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records).
def xae_t15_trec_tps(trec):
    if (al_len(trec) >= 5):
        return al_at(trec, 4)
    else:
        return [al_at(trec, 1)]

# Returns the associated type declarations list of a trait record, or nil.
def xae_t15_trec_assocs(trec):
    if (al_len(trec) >= 6):
        return al_at(trec, 5)
    else:
        return None

# Returns true when a trait body list contains any `(:type ...)` entry.
# local
def xae_t15_has_assoc_entry_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t15_assoc_form_p(head(xs))):
        return True
    else:
        return xae_t15_has_assoc_entry_p(tail(xs))

# True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits).
def xae_t15_trait_needs_mp_p(args) -> bool:
    hdr = (head(args) if pairp(args) else None)
    body = (tail(args) if pairp(args) else None)
    has_sup = (
        (pairp(tail(body)) if al_truthy(xae_super_kw_p(head(body))) else None)
        if pairp(body)
        else None
    )
    items = (tail(tail(body)) if al_truthy(has_sup) else body)
    return al_or(
        (
            (
                al_bool((xae_proper_list_len_loop(hdr, 0) >= 3))
                if al_truthy(xae_proper_list_p(hdr))
                else None
            )
            if pairp(hdr)
            else None
        ),
        lambda: xae_t15_has_assoc_entry_p(items)
    )

# True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator.
def xae_t15_impl_needs_mp_p(args, smap) -> bool:
    if (not (pairp(args) and al_truthy(xae_proper_list_p(args)))):
        return None
    else:
        isp = (
            al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
            if al_truthy(xae_t15_impl_par_form_p(args))
            else None
        )
        hdr = (head(tail(args)) if al_truthy(isp) else head(args))
        body = (tail(tail(args)) if al_truthy(isp) else tail(args))
        tname = (
            string_downcase(str(head(hdr)))
            if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)))
            else ""
        )
        trec = (None if al_equal(tname, "") else xae_lookup_trait(tname, smap))
        return al_or(
            (
                (
                    al_bool((xae_proper_list_len_loop(hdr, 0) >= 3))
                    if al_truthy(xae_proper_list_p(hdr))
                    else None
                )
                if pairp(hdr)
                else None
            ),
            lambda: al_or(
                xae_t15_has_assoc_entry_p(body),
                lambda: al_or(
                    (
                        al_or(xae_t15_mp_trait_p(trec), lambda: al_bool((not (xae_t15_trec_assocs(trec) is None))))
                        if (not (trec is None))
                        else None
                    ),
                    lambda: (
                        (
                            (
                                (lambda et: xae_t15_record_form_p(et))(xae_expand_type(head(tail(hdr)), smap, {}, {}, {}))
                                if pairp(tail(hdr))
                                else None
                            )
                            if pairp(hdr)
                            else None
                        )
                        if (not al_truthy(isp))
                        else None
                    )
                )
            )
        )

# Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads.
def xae_t15_prescan_assocs(forms, smap):
    if (not pairp(forms)):
        return smap
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "trait") and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f))))):
            tname = string_downcase(str(head(head(tail(f)))))
            ar = xae_t18b_hdr_tp_count(tail(head(tail(f))))
            items = xae_trait_body_items(tail(tail(f)))
            return xae_t15_prescan_assocs(tail(forms), xae_t15_prescan_trait_assocs(items, tname, ar, smap))
        else:
            return xae_t15_prescan_assocs(tail(forms), smap)

# Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`.
# local
def xae_t15_prescan_trait_assocs(items, tname: str, ar: int, smap):
    if (not pairp(items)):
        return smap
    else:
        it = head(items)
        if (al_truthy(xae_t15_assoc_form_p(it)) and
            pairp(tail(it)) and
            symbolp(head(tail(it))) and
            (not (head(tail(it)) is None))):
            anm = string_downcase(str(head(tail(it))))
            return xae_t15_prescan_trait_assocs(tail(items), tname, ar, map_put(smap, string_to_symbol(("__trait_at_pre:" + anm)), [tname, ar]))
        else:
            return xae_t15_prescan_trait_assocs(tail(items), tname, ar, smap)

# Looks up an associated-type projection record from live or prescanned metadata.
def xae_t15_lookup_assoc(nm: str, smap):
    r = smap.get(string_to_symbol(("__trait_at:" + nm)))
    if (not (r is None)):
        return r
    else:
        return smap.get(string_to_symbol(("__trait_at_pre:" + nm)))

# Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`.
def xae_t15_assoc_proj_valid_p(s: str, args, smap, tpset, effset) -> bool:
    arec = xae_t15_lookup_assoc(s, smap)
    if (arec is None):
        return None
    else:
        ar = al_at(arec, 1)
        n = xae_proper_list_len_loop(args, 0)
        if (not al_num_eq(n, ar)):
            return xae_raise(("Type error: associated type " + s + " expects " + str(ar) + " arguments, got " + str(n)))
        elif al_num_eq(al_len(tpset), 0):
            return xae_raise(("Type error: projection " + xae_format_sexp(cons(string_to_symbol(s), args)) + " used outside a trait-constrained scope"))
        else:
            xae_validate_type_list(args, smap, tpset, effset, True)
            return True

# Shape check for associated-type projections inside `xae-type-expr-p`.
def xae_t15_assoc_proj_shape_p(s: str, args, smap, tpset) -> bool:
    arec = xae_t15_lookup_assoc(s, smap)
    return (
        (
            xae_type_expr_list_p(args, smap, tpset)
            if al_num_eq(xae_proper_list_len_loop(args, 0), al_at(arec, 1))
            else None
        )
        if (not (arec is None))
        else None
    )

# Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes.
# local
def xae_t15_parse_trait_tparams(ps, tname: str, seen, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        if (not (symbolp(p) and (not (p is None)))):
            return xae_raise(("Trait error: invalid type parameter in trait " + tname))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if al_truthy(xae_sym_bang_p(p)):
                return xae_raise(("Trait error: effect parameters are not supported in the header of trait " + tname))
            elif al_truthy(xae_t15_kw_sym_p(low)):
                return xae_raise(("Type error: keyword " + low + " is not a type parameter"))
            elif (al_truthy(xae_known_type_sym_p(p)) or (string_find(raw, "/", 0) >= 0)):
                return xae_raise(("Trait error: invalid type parameter " + low + " in trait " + tname))
            elif (low in seen):
                return xae_raise(("Trait error: trait " + tname + " declares type parameter " + low + " twice"))
            else:
                return xae_t15_parse_trait_tparams(tail(ps), tname, map_put(seen, low, True), cons(low, acc))

# Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`.
# local
def xae_t15_parse_trait_hdr(hdr, smap):
    if ((not pairp(hdr)) or
        (not al_truthy(xae_proper_list_p(hdr))) or
        (not symbolp(head(hdr))) or
        (head(hdr) is None) or
        (not pairp(tail(hdr)))):
        return xae_raise("Trait error: expected (trait (Name a ...) ...)")
    else:
        raw = str(head(hdr))
        _sp = xae_t15_chk_no_lead_space(raw)
        low = string_downcase(raw)
        if (al_truthy(xae_sym_bang_p(head(hdr))) or
            al_truthy(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low)))) or
            al_truthy(xae_t15_kw_sym_p(xae_base_name(low))) or
            (not al_truthy(xae_qual_name_ok_p(low)))):
            return xae_raise(("Trait error: invalid trait name " + low))
        elif (not (xae_lookup_trait(low, smap) is None)):
            return xae_raise(("Trait error: duplicate trait " + low))
        elif ((not (smap.get(string_to_symbol(("__stype:" + low))) is None)) or
            (not (smap.get(string_to_symbol(("__dtype:" + low))) is None)) or
            (not (xae_lookup_alias(low, smap) is None))):
            return xae_raise(("Trait error: trait " + low + " conflicts with an existing type"))
        else:
            return (low, xae_t15_parse_trait_tparams(tail(hdr), low, {}, None))

# Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`.
# local
def xae_t15_super_arg_idxs(args, tps, sn: str, tname: str, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        a = head(args)
        alow = (string_downcase(str(a)) if (symbolp(a) and (not (a is None))) else "")
        idx = xae_str_index(alow, tps, 0)
        if (idx < 0):
            return xae_raise(("Trait error: supertrait " + sn + " of trait " + tname + " must be applied to type parameters of " + tname))
        else:
            return xae_t15_super_arg_idxs(tail(args), tps, sn, tname, cons(idx, acc))

# Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`.
# local
def xae_t15_parse_supers(es, tname: str, tps, smap, seen, nacc, macc):
    if (not pairp(es)):
        return (reverse(nacc), reverse(macc))
    else:
        e = head(es)
        if (not (pairp(e) and
            al_truthy(xae_proper_list_p(e)) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            pairp(tail(e)))):
            return xae_raise(("Trait error: malformed supertrait " + xae_format_sexp(e) + " in trait " + tname))
        else:
            sn = string_downcase(str(head(e)))
            strec = xae_lookup_trait(sn, smap)
            want = (0 if (strec is None) else xae_proper_list_len_loop(xae_t15_trec_tps(strec), 0))
            got = xae_proper_list_len_loop(tail(e), 0)
            if al_equal(sn, tname):
                return xae_raise(("Trait error: supertrait cycle: " + tname + " -> " + tname))
            elif (strec is None):
                return xae_raise(("Trait error: unknown supertrait " + sn + " of trait " + tname))
            elif (not al_num_eq(want, got)):
                return xae_raise(("Type error: trait " + sn + " expects " + str(want) + " type arguments, got " + str(got)))
            else:
                idxs = xae_t15_super_arg_idxs(tail(e), tps, sn, tname, None)
                skey = (sn + ":" + xae_format_sexp(idxs))
                if (skey in seen):
                    return xae_raise(("Trait error: duplicate supertrait " + sn + " in trait " + tname))
                else:
                    return xae_t15_parse_supers(tail(es), tname, tps, smap, map_put(seen, skey, True), (nacc if al_truthy(xae_eff_member_p(sn, nacc)) else cons(sn, nacc)), cons(cons(sn, idxs), macc))

# Splits a trait's body items into `(values assoc-entries method-entries)`.
# local
def xae_t15_split_trait_items(items, aacc, macc):
    if (not pairp(items)):
        return (reverse(aacc), reverse(macc))
    elif al_truthy(xae_t15_assoc_form_p(head(items))):
        return xae_t15_split_trait_items(tail(items), cons(head(items), aacc), macc)
    else:
        return xae_t15_split_trait_items(tail(items), aacc, cons(head(items), macc))

# Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace.
# local
def xae_t15_parse_assocs(aes, tname: str, tps, tpset, smap, seen, acc):
    if (not pairp(aes)):
        return reverse(acc)
    else:
        a = head(aes)
        if (not (al_truthy(xae_proper_list_p(a)) and
            pairp(tail(a)) and
            symbolp(head(tail(a))) and
            (not (head(tail(a)) is None)))):
            return xae_raise(("Trait error: malformed associated type " + xae_format_sexp(a) + " in trait " + tname))
        else:
            raw = str(head(tail(a)))
            _sp = xae_t15_chk_no_lead_space(raw)
            anm = string_downcase(raw)
            base = xae_base_name(anm)
            bnds = xae_t15_parse_assoc_bounds(tail(tail(a)), anm, tname, smap, None)
            if (al_truthy(xae_sym_bang_p(head(tail(a)))) or
                al_truthy(xae_t15_kw_sym_p(base)) or
                (not al_truthy(xae_qual_name_ok_p(anm)))):
                return xae_raise(("Trait error: invalid associated type name " + anm + " in trait " + tname))
            elif (not al_truthy(xae_t15r_assoc_clash(anm, tname, tpset, smap, seen))):
                return None
            else:
                return xae_t15_parse_assocs(tail(aes), tname, tps, tpset, smap, map_put(seen, anm, True), cons([anm, bnds], acc))

# Validates single-parameter trait bounds listed on `(:type Name Bound ...)`.
# local
def xae_t15_parse_assoc_bounds(bs, anm: str, tname: str, smap, acc):
    if (not pairp(bs)):
        return reverse(acc)
    else:
        b = head(bs)
        if (not (symbolp(b) and (not (b is None)))):
            return xae_raise(("Trait error: invalid bound on associated type " + anm + " in trait " + tname))
        else:
            bn = string_downcase(str(b))
            btrec = xae_lookup_trait(bn, smap)
            if ((btrec is None) or al_truthy(xae_t15_mp_trait_p(btrec))):
                return xae_raise(("Trait error: associated type bound " + bn + " on " + anm + " must be a 1-parameter trait"))
            else:
                return xae_t15_parse_assoc_bounds(tail(bs), anm, tname, smap, cons(bn, acc))

# Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`.
# local
def xae_t15_expand_bare_assoc(texpr, amap, tps):
    if (symbolp(texpr) and (not (texpr is None)) and (string_downcase(str(texpr)) in amap)):
        return cons(texpr, xae_t15_syms_of_strs(tps, None))
    elif (pairp(texpr) and al_truthy(xae_proper_list_p(texpr))):
        h = head(texpr)
        if (symbolp(h) and (not (h is None)) and (string_downcase(str(h)) in amap)):
            return cons(h, xae_t15_expand_bare_assoc_list(tail(texpr), amap, tps, None))
        else:
            return cons(
                xae_t15_expand_bare_assoc(h, amap, tps),
                xae_t15_expand_bare_assoc_list(tail(texpr), amap, tps, None)
            )
    else:
        return texpr

# Helper mapping `xae-t15-expand-bare-assoc` over a list.
# local
def xae_t15_expand_bare_assoc_list(xs, amap, tps, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_expand_bare_assoc_list(tail(xs), amap, tps, cons(xae_t15_expand_bare_assoc(head(xs), amap, tps), acc))

# Converts a list of lowercase strings into symbols.
# local
def xae_t15_syms_of_strs(ss, acc):
    if (ss is None):
        return reverse(acc)
    else:
        return xae_t15_syms_of_strs(tail(ss), cons(string_to_symbol(head(ss)), acc))

# Builds a lowercase-name map of associated types declared by a trait (plus its supertraits).
# local
def xae_t15_assoc_map(assocs, acc):
    if (not pairp(assocs)):
        return acc
    else:
        return xae_t15_assoc_map(tail(assocs), map_put(acc, al_at(head(assocs), 0), True))

# True when `tp` appears in `texpr` outside associated-type projection arguments.
# local
def xae_t15_mentions_tp_outside_proj_p(texpr, tp: str, smap) -> bool:
    if (symbolp(texpr) and (not (texpr is None))):
        return al_equal(string_downcase(str(texpr)), tp)
    elif al_truthy(xae_t15_quote_or_eff_p(texpr)):
        return None
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        hs = string_downcase(str(head(texpr)))
        if (not (xae_t15_lookup_assoc(hs, smap) is None)):
            return None
        elif al_truthy(xae_t15_record_head_p(hs)):
            return xae_t15_rec_fields_mention_tp_p(al_at(xae_t15_parse_record(texpr), 1), tp, smap)
        else:
            return xae_t15_list_mentions_tp_p(tail(texpr), tp, smap)
    elif pairp(texpr):
        return al_or(
            xae_t15_mentions_tp_outside_proj_p(head(texpr), tp, smap),
            lambda: xae_t15_mentions_tp_outside_proj_p(tail(texpr), tp, smap)
        )
    else:
        return None

# True for a quoted singleton or capability list that carries no type variables.
# local
def xae_t15_quote_or_eff_p(x) -> bool:
    return al_or(xae_t12_quote_type_p(x), lambda: xae_sym_bang_p(x))

# Checks whether any field type of a parsed record mentions `tp` outside projections.
# local
def xae_t15_rec_fields_mention_tp_p(fields, tp: str, smap) -> bool:
    if (fields is None):
        return None
    elif al_truthy(xae_t15_mentions_tp_outside_proj_p(al_at(head(fields), 2), tp, smap)):
        return True
    else:
        return xae_t15_rec_fields_mention_tp_p(tail(fields), tp, smap)

# Checks whether any element of `xs` mentions `tp` outside projections.
# local
def xae_t15_list_mentions_tp_p(xs, tp: str, smap) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t15_mentions_tp_outside_proj_p(head(xs), tp, smap)):
        return True
    else:
        return xae_t15_list_mentions_tp_p(tail(xs), tp, smap)

# Checks that a trait method mentions every trait type parameter outside projection arguments.
# local
def xae_t15_chk_method_mentions_all(tps, params, ret, mlow: str, tname: str, smap) -> bool:
    if (not pairp(tps)):
        return True
    else:
        tp = head(tps)
        ptys = xae_t15_param_tys(params, None)
        ok = al_or(
            xae_t15_list_mentions_tp_p(ptys, tp, smap),
            lambda: xae_t15_mentions_tp_outside_proj_p(ret, tp, smap)
        )
        if (not al_truthy(ok)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " does not mention type parameter " + tp))
        else:
            return xae_t15_chk_method_mentions_all(tail(tps), params, ret, mlow, tname, smap)

# Extracts raw parameter type expressions from `((x T) ...)`.
# local
def xae_t15_param_tys(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_t15_param_tys(tail(ps), cons((head(tail(head(ps))) if (pairp(head(ps)) and pairp(tail(head(ps)))) else sym("any")), acc))

# Rewrites bare associated type names across a `((x T) ...)` parameter list.
# local
def xae_t15_expand_params_assoc(ps, amap, tps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_t15_expand_params_assoc(tail(ps), amap, tps, cons(
            (
                [head(p), xae_t15_expand_bare_assoc(head(tail(p)), amap, tps)]
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types.
# local
def xae_t15_parse_trait_method(item, tname: str, tps, tpset, amap, seen, smap):
    is_def = (xae_impl_def_head_p(head(item)) if pairp(item) else None)
    msig = (tail(item) if al_truthy(is_def) else item)
    n = (xae_proper_list_len_loop(msig, 0) if pairp(msig) else -1)
    if ((not pairp(msig)) or (not symbolp(head(msig))) or (head(msig) is None)):
        return xae_raise(("Trait error: malformed method signature in trait " + tname))
    else:
        mraw = str(head(msig))
        mlow = string_downcase(mraw)
        params0 = (head(tail(msig)) if (n >= 2) else None)
        arrow = (nth(2, msig) if (n >= 3) else None)
        ret0 = (nth(3, msig) if (n >= 4) else None)
        tail_2 = (tail(tail(tail(tail(msig)))) if (n >= 4) else None)
        has_eff = (xae_trait_cap_form_p(head(tail_2)) if pairp(tail_2) else None)
        eff = (head(tail_2) if al_truthy(has_eff) else None)
        rest = (tail(tail_2) if al_truthy(has_eff) else tail_2)
        owner = xae_trait_of_method(mlow, smap)
        if (al_num_eq(al_len(mraw), 0) or
            (not al_truthy(xae_qual_name_ok_p(mlow))) or
            al_truthy(xae_sym_bang_p(head(msig)))):
            return xae_raise(("Trait error: invalid method name " + mlow + " in trait " + tname))
        elif ((mlow in seen) or
            (not (owner is None)) or
            (not (smap.get(string_to_symbol(("__trait_at:" + mlow))) is None))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " collides with an existing trait member"))
        elif ((n < 4) or (not symbolp(arrow)) or (not al_equal(string_downcase(str(arrow)), "->"))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " must declare a return type"))
        elif (xae_proper_list_len_loop(params0, 0) < 1):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " requires at least 1 parameter"))
        elif al_truthy(xae_params_bind_result_p(params0)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " may not name a parameter result"))
        else:
            _rn = xae_chk_reserved_name(string_to_symbol(mlow))
            _ef = xae_t18b_chk_method_eff(eff, {}, mlow, tname)
            params = xae_t15_expand_params_assoc(params0, amap, tps, None)
            ret = xae_t15_expand_bare_assoc(ret0, amap, tps)
            _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset)
            _rc = xae_validate_and_expand_ret_type(ret, smap, tpset, {})
            _uq = xae_trait_chk_unique(params, ret, mlow, tname)
            _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap)
            self = (lambda si: (0 if (si < 0) else si))(xae_trait_self_idx(params, head(tps), 0))
            ar = xae_proper_list_len_loop(params, 0)
            if al_truthy(is_def):
                ctrs, body = xae_trait_split_ctrs(rest, None)
                if (not pairp(body)):
                    return xae_raise(("Trait error: default method " + mlow + " of trait " + tname + " has an empty body"))
                else:
                    return [mlow, params, ret, eff, self, ar, ctrs, [head(item), body]]
            else:
                xae_trait_chk_contracts(rest, mlow, tname)
                return [mlow, params, ret, eff, self, ar, rest]

# Parses all method entries of a Wave-T15 trait.
# local
def xae_t15_parse_trait_methods(ms, tname: str, tps, tpset, amap, seen, smap, acc):
    if (not pairp(ms)):
        return reverse(acc)
    else:
        rec = xae_t15_parse_trait_method(head(ms), tname, tps, tpset, amap, seen, smap)
        return xae_t15_parse_trait_methods(tail(ms), tname, tps, tpset, amap, map_put(seen, al_at(rec, 0), True), smap, cons(rec, acc))

# Registers each associated type of a trait in `smap` under `__trait_at:<name>`.
# local
def xae_t15_reg_assocs(assocs, tname: str, ar: int, smap):
    if (not pairp(assocs)):
        return smap
    else:
        a = head(assocs)
        return xae_t15_reg_assocs(tail(assocs), tname, ar, map_put(smap, string_to_symbol(("__trait_at:" + al_at(a, 0))), [tname, ar, al_at(a, 1)]))

# Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration.
def xae_t15_eval_trait(args, genv):
    smap = xae_genv_structs(genv)
    tname, tps = xae_t15_parse_trait_hdr(head(args), smap)
    tpset = xae_tparam_set(tps, {})
    body = tail(args)
    has_sup = (xae_super_kw_p(head(body)) if pairp(body) else None)
    sup_es = (
        (
            xae_raise(("Trait error: :super of trait " + tname + " names no supertrait"))
            if (not pairp(tail(body)))
            else (
                lambda es:
                    (xae_raise(("Trait error: malformed :super clause in trait " + tname)) if (es is None) else es)
            )(xae_super_spec_entries(head(tail(body))))
        )
        if al_truthy(has_sup)
        else None
    )
    raw_items = (tail(tail(body)) if al_truthy(has_sup) else body)
    sups, smaps = xae_t15_parse_supers(sup_es, tname, tps, smap, {}, None, None)
    aes, mitems = xae_t15_split_trait_items(raw_items, None, None)
    if ((mitems is None) and (sups is None) and (aes is None)):
        return xae_raise(("Trait error: trait " + tname + " declares no methods"))
    else:
        assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, {}, None)
        smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, 0), smap)
        amap = xae_t15_assoc_map(assocs, {})
        ms = xae_t15_parse_trait_methods(mitems, tname, tps, tpset, amap, {}, smap1, None)
        _mm = xae_trait_chk_method_mods(ms, tname)
        _fr = xae_trait_chk_free(ms, tname, genv)
        trec = [tname, head(tps), ms, sups, tps, assocs, smaps]
        g1 = xae_genv_with_structs(
            genv,
            map_put(map_put(smap1, sym("__xat_any_trait"), True), xae_trait_key(tname), trec)
        )
        g2 = xae_trait_register_methods(ms, tname, g1)
        return (string_to_symbol(tname), g2)

# Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`).
def xae_t15_tuple_key(tys) -> str:
    if (pairp(tys) and (tail(tys) is None)):
        return head(tys)
    else:
        return ("(" + string_join(tys, " ") + ")")

# Splits an impl's member forms into `(values assoc-bindings def-forms)`.
# local
def xae_t15_split_impl_items(items, bacc, dacc):
    if (not pairp(items)):
        return (reverse(bacc), reverse(dacc))
    elif al_truthy(xae_t15_assoc_form_p(head(items))):
        return xae_t15_split_impl_items(tail(items), cons(head(items), bacc), dacc)
    else:
        return xae_t15_split_impl_items(tail(items), bacc, cons(head(items), dacc))

# True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`).
# local
def xae_t15_has_uniq_bang_p(texpr) -> bool:
    if symbolp(texpr):
        return (
            (
                al_bool((not al_truthy(xae_cap_name_valid_p(al_sub(string_downcase(str(texpr)), 1, al_len(str(texpr))))))) and
                al_bool((not al_equal(string_downcase(str(texpr)), "!pure")))
            )
            if al_truthy(xae_sym_bang_p(texpr))
            else None
        )
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        hs = string_downcase(str(head(texpr)))
        if al_truthy(xae_sym_bang_p(head(texpr))):
            return True
        elif (al_equal(hs, "fn") or al_equal(hs, "function")):
            return (
                (
                    al_or(
                        xae_t15_list_has_uniq_p(head(tail(texpr))),
                        lambda: xae_t15_has_uniq_bang_p(nth(2, texpr))
                    )
                    if pairp(tail(tail(texpr)))
                    else None
                )
                if pairp(tail(texpr))
                else None
            )
        elif al_equal(hs, "quote"):
            return None
        else:
            return xae_t15_list_has_uniq_p(tail(texpr))
    elif pairp(texpr):
        return al_or(xae_t15_has_uniq_bang_p(head(texpr)), lambda: xae_t15_has_uniq_bang_p(tail(texpr)))
    else:
        return None

# Checks `xae-t15-has-uniq-bang-p` over a list of type expressions.
# local
def xae_t15_list_has_uniq_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t15_has_uniq_bang_p(head(xs))):
        return True
    else:
        return xae_t15_list_has_uniq_p(tail(xs))

# Rejects any refined alias or inline refinement inside an associated type binding.
# local
def xae_t15_chk_assoc_no_refine(texpr, anm: str, smap, tpset) -> bool:
    if symbolp(texpr):
        low = string_downcase(str(texpr))
        if ((not (low in tpset)) and (not (xae_t12_refine_of(texpr, smap, tpset) is None))):
            return xae_raise(("Type error: associated type " + anm + " cannot be bound to the refined alias " + str(texpr) + "; bind its base type"))
        else:
            return True
    elif al_truthy(xae_t12_refine_p(texpr, smap, tpset)):
        return xae_raise(("Type error: associated type " + anm + " cannot be bound to a refined type; bind its base type"))
    elif pairp(texpr):
        xae_t15_chk_assoc_no_refine(head(texpr), anm, smap, tpset)
        return xae_t15_chk_assoc_no_refine(tail(texpr), anm, smap, tpset)
    else:
        return True

# Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements.
# local
def xae_t15_parse_impl_assocs(bs, trec, tname: str, key: str, tpset, smap, acc):
    if (not pairp(bs)):
        return xae_t15_chk_all_assocs_bound(xae_t15_trec_assocs(trec), acc, tname, key)
    else:
        b = head(bs)
        if (not (al_truthy(xae_proper_list_p(b)) and
            al_num_eq(xae_proper_list_len_loop(b, 0), 3) and
            symbolp(head(tail(b))) and
            (not (head(tail(b)) is None)))):
            return xae_raise(("Impl error: malformed associated type binding " + xae_format_sexp(b) + " in impl " + tname))
        else:
            anm = string_downcase(str(head(tail(b))))
            ty = nth(2, b)
            decl = xae_t15_find_assoc(xae_t15_trec_assocs(trec), anm)
            if (decl is None):
                return xae_raise(("Impl error: trait " + tname + " has no associated type " + anm))
            elif (anm in acc):
                return xae_raise(("Impl error: duplicate binding for associated type " + anm + " in impl " + tname))
            elif (al_truthy(xae_t15r_chk_binding(ty, ty, smap)) and al_truthy(xae_t15_has_uniq_bang_p(ty))):
                return xae_raise(("Type error: associated type " + anm + " cannot be bound to a unique type"))
            else:
                xae_validate_type_expr(ty, smap, tpset, {}, None, None)
                xae_t15_chk_assoc_no_refine(ty, anm, smap, tpset)
                return xae_t15_parse_impl_assocs(tail(bs), trec, tname, key, tpset, smap, map_put(acc, anm, ty))

# Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil.
# local
def xae_t15_find_assoc(assocs, nm: str):
    if (not pairp(assocs)):
        return None
    elif (al_equal(al_at(head(assocs), 0), nm) or
        al_equal(xae_base_name(al_at(head(assocs), 0)), xae_base_name(nm))):
        return head(assocs)
    else:
        return xae_t15_find_assoc(tail(assocs), nm)

# Verifies every associated type declared by `tname` is bound in `bmap`.
# local
def xae_t15_chk_all_assocs_bound(assocs, bmap, tname: str, key: str):
    if (not pairp(assocs)):
        return bmap
    else:
        anm = al_at(head(assocs), 0)
        if ((anm in bmap) or (xae_base_name(anm) in bmap)):
            return xae_t15_chk_all_assocs_bound(tail(assocs), bmap, tname, key)
        else:
            return xae_raise(("Impl error: impl of trait " + tname + " for " + key + " does not bind associated type " + anm))

# Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types.
# local
def xae_t15_chk_conc_targets(ts, tname: str, smap, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        t0 = head(ts)
        et = xae_expand_type(t0, smap, {}, {}, {})
        if al_truthy(xae_t15_record_form_p(et)):
            return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        elif (not (symbolp(t0) and (not (t0 is None)))):
            return xae_raise(("Impl error: invalid target type " + xae_format_sexp(t0) + " for trait " + tname))
        else:
            ty = string_downcase(str(t0))
            if (not al_truthy(xae_impl_target_ok_p(ty, smap))):
                return xae_raise(("Impl error: invalid target type " + ty + " for trait " + tname))
            else:
                return xae_t15_chk_conc_targets(tail(ts), tname, smap, cons(ty, acc))

# Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`.
# local
def xae_t15_parse_pat_pos(p, tpset, tname: str, smap, seen):
    if (symbolp(p) and (not (p is None))):
        low = string_downcase(str(p))
        if (low in tpset):
            if (low in seen):
                return xae_raise(("Impl error: impl variable " + low + " occurs twice in the target of trait " + tname))
            else:
                return ([sym("var"), low], map_put(seen, low, True), None)
        elif al_truthy(xae_t15_record_form_p(xae_expand_type(p, smap, {}, {}, {}))):
            return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        elif al_truthy(xae_impl_target_ok_p(low, smap)):
            return ([sym("conc"), low], seen, True)
        else:
            return xae_raise(("Impl error: invalid target type " + low + " for trait " + tname))
    elif (pairp(p) and al_truthy(xae_proper_list_p(p)) and symbolp(head(p)) and (not (head(p) is None))):
        ctor = string_downcase(str(head(p)))
        if al_truthy(xae_t15_record_head_p(ctor)):
            return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        else:
            kind, arity = xae_impl_par_ctor(ctor, smap)
            if al_equal(kind, ""):
                return xae_raise(("Impl error: invalid target type " + xae_format_sexp(p) + " for trait " + tname))
            elif (not al_num_eq(xae_proper_list_len_loop(tail(p), 0), arity)):
                return xae_raise(("Impl error: target type " + xae_format_sexp(p) + " of impl " + tname + " expects " + str(arity) + " type arguments"))
            else:
                vars, seen2 = xae_t15_parse_ctor_vars(tail(p), tpset, tname, seen, None)
                return ([sym("ctor"), ctor, vars], seen2, True)
    else:
        return xae_raise(("Impl error: invalid target type " + xae_format_sexp(p) + " for trait " + tname))

# Validates constructor pattern arguments are distinct impl type variables.
# local
def xae_t15_parse_ctor_vars(args, tpset, tname: str, seen, acc):
    if (not pairp(args)):
        return (reverse(acc), seen)
    else:
        a = head(args)
        if (not (symbolp(a) and (not (a is None)))):
            return xae_raise(("Impl error: invalid pattern argument " + xae_format_sexp(a) + " in impl " + tname))
        else:
            low = string_downcase(str(a))
            if (not (low in tpset)):
                return xae_raise(("Impl error: undeclared impl variable " + low + " in target of trait " + tname))
            elif (low in seen):
                return xae_raise(("Impl error: impl variable " + low + " occurs twice in the target of trait " + tname))
            else:
                return xae_t15_parse_ctor_vars(tail(args), tpset, tname, map_put(seen, low, True), cons(low, acc))

# Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position.
# local
def xae_t15_parse_pat_tuple(ps, tpset, tname: str, smap, seen, anchored, acc):
    if (not pairp(ps)):
        if (not al_truthy(anchored)):
            return xae_raise(("Impl error: impl of " + tname + " must anchor at least one position"))
        else:
            return (reverse(acc), seen)
    else:
        pat, seen2, anch2 = xae_t15_parse_pat_pos(head(ps), tpset, tname, smap, seen)
        return xae_t15_parse_pat_tuple(tail(ps), tpset, tname, smap, seen2, (anchored if al_truthy(anchored) else anch2), cons(pat, acc))

# True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head).
# local
def xae_t15_pat_pos_overlap_p(p1, p2) -> bool:
    k1 = al_at(p1, 0)
    k2 = al_at(p2, 0)
    if (al_eq(k1, sym("var")) or al_eq(k2, sym("var"))):
        return True
    elif (al_eq(k1, sym("conc")) and al_eq(k2, sym("conc"))):
        return al_equal(al_at(p1, 1), al_at(p2, 1))
    elif (al_eq(k1, sym("ctor")) and al_eq(k2, sym("ctor"))):
        return al_equal(al_at(p1, 1), al_at(p2, 1))
    else:
        return None

# True when two target pattern tuples of equal arity overlap position-wise.
# local
def xae_t15_pat_tuple_overlap_p(ts1, ts2) -> bool:
    if ((ts1 is None) and (ts2 is None)):
        return True
    elif ((ts1 is None) or (ts2 is None)):
        return None
    elif al_truthy(xae_t15_pat_pos_overlap_p(head(ts1), head(ts2))):
        return xae_t15_pat_tuple_overlap_p(tail(ts1), tail(ts2))
    else:
        return None

# Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
# new impl's target display, used only in the diagnostic).
# local
def xae_t15_chk_overlap(pats, key: str, tname: str, smap) -> bool:
    return xae_t15_chk_overlap_loop(al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tname)), None), pats, key, tname)

# Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap.
# local
def xae_t15_chk_overlap_loop(entries, pats, key: str, tname: str) -> bool:
    if (not pairp(entries)):
        return True
    else:
        e = head(entries)
        if al_truthy(xae_t15_pat_tuple_overlap_p(pats, al_at(e, 1))):
            return xae_raise(("Impl error: overlapping impls of trait " + tname + " for " + xae_t15r_tgt_disp(al_at(e, 4)) + " and " + key))
        else:
            return xae_t15_chk_overlap_loop(tail(entries), pats, key, tname)

# Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity).
# local
def xae_t15_pat_key(pats, acc) -> str:
    if ((acc is None) and
        pairp(pats) and
        (tail(pats) is None) and
        al_eq(al_at(head(pats), 0), sym("ctor"))):
        return al_at(head(pats), 1)
    elif (not pairp(pats)):
        return xae_t15_tuple_key(reverse(acc))
    else:
        p = head(pats)
        return xae_t15_pat_key(tail(pats), cons(
            (al_at(p, 1) if al_eq(al_at(p, 0), sym("conc")) else ("_" if al_eq(al_at(p, 0), sym("var")) else ("(" + al_at(p, 1) + ")"))),
            acc
        ))

# Substitutes multiple trait type parameters and associated type bindings inside a surface type expression.
# local
def xae_t15_subst_many(texpr, submap):
    if (symbolp(texpr) and (not (texpr is None))):
        low = string_downcase(str(texpr))
        if (low in submap):
            return submap.get(low)
        else:
            return texpr
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        h = string_downcase(str(head(texpr)))
        if (("at:" + h) in submap):
            return submap.get(("at:" + h))
        else:
            return cons(head(texpr), xae_t15_subst_many_list(tail(texpr), submap, None))
    elif pairp(texpr):
        return cons(xae_t15_subst_many(head(texpr), submap), xae_t15_subst_many(tail(texpr), submap))
    else:
        return texpr

# Helper mapping `xae-t15-subst-many` over a list.
# local
def xae_t15_subst_many_list(xs, submap, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_subst_many_list(tail(xs), submap, cons(xae_t15_subst_many(head(xs), submap), acc))

# Builds a substitution map from trait parameter names + associated type bindings to target types.
# local
def xae_t15_build_submap(tps, targets, abinds, acc):
    if ((not pairp(tps)) or (not pairp(targets))):
        return xae_t15_add_assoc_subs(map_keys(abinds), abinds, acc)
    else:
        return xae_t15_build_submap(tail(tps), tail(targets), abinds, map_put(acc, head(tps), head(targets)))

# Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map.
# local
def xae_t15_add_assoc_subs(ks, abinds, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        v = abinds.get(k)
        b = xae_base_name(k)
        return xae_t15_add_assoc_subs(tail(ks), abinds, map_put(map_put(map_put(map_put(acc, k, v), ("at:" + k), v), b, v), ("at:" + b), v))

# Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`.
# local
def xae_t15_install_impl_defs(dfs, trec, tname: str, key: str, btp, abinds, genv, tbl):
    if (not pairp(dfs)):
        return (tbl, genv)
    else:
        d = head(dfs)
        if (not (pairp(d) and
            al_truthy(xae_proper_list_p(d)) and
            al_truthy(xae_impl_def_head_p(head(d))) and
            pairp(tail(d)) and
            symbolp(head(tail(d))) and
            (not (head(tail(d)) is None)))):
            return xae_raise(("Impl error: malformed method definition in impl of trait " + tname))
        else:
            mlow = string_downcase(str(head(tail(d))))
            rec = xae_trait_method_rec(al_at(trec, 2), mlow)
            if (rec is None):
                return xae_raise(("Impl error: trait " + tname + " has no method " + mlow))
            else:
                mnm = al_at(rec, 0)
                params_raw = nth(2, d)
                after = tail(tail(tail(d)))
                has_ret = xae_return_arrow_p(after)
                rawret = (xae_return_type_with_body(after, "impl") if al_truthy(has_ret) else None)
                after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
                rem = xae_split_defun_cap(after1, {})
                cinfo = xae_split_contracts_loop(rem, None, None, None)
                body = al_at(cinfo, 3)
                smap = xae_genv_structs(genv)
                pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, {})
                params = al_at(pinfo, 0)
                preqs = append(al_at(pinfo, 1), al_at(cinfo, 0))
                clo = xae_make_clo_trc(
                    params,
                    body,
                    None,
                    genv,
                    (tname + ":" + key + ":" + mnm),
                    preqs,
                    al_at(cinfo, 1),
                    al_at(cinfo, 2),
                    xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
                    (xae_ret_marker(rawret, btp, smap) if al_truthy(has_ret) else None),
                    al_at(pinfo, 2),
                    xae_caps_of_def(
                        after1,
                        {},
                        None,
                        (has_ret if al_truthy(has_ret) else xae_caps_typed_params_p(params_raw)),
                        params_raw,
                        None
                    )
                )
                ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
                return xae_t15_install_impl_defs(tail(dfs), trec, tname, key, btp, abinds, ng, map_put(tbl, string_to_symbol(mnm), True))

# Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings.
# local
def xae_t15_fill_defaults(ms, tname: str, key: str, submap, btp, genv, tbl):
    if (not pairp(ms)):
        return (tbl, genv)
    else:
        rec = head(ms)
        mnm = al_at(rec, 0)
        if ((not (tbl.get(string_to_symbol(mnm)) is None)) or
            (al_len(rec) < 8) or
            (not vecp(al_at(rec, 7)))):
            return xae_t15_fill_defaults(tail(ms), tname, key, submap, btp, genv, tbl)
        else:
            dvec = al_at(rec, 7)
            params_raw = xae_t15_subst_many(al_at(rec, 1), submap)
            ret_raw = xae_t15_subst_many(al_at(rec, 2), submap)
            smap = xae_genv_structs(genv)
            pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, {})
            clo = xae_make_clo_trc(
                al_at(pinfo, 0),
                al_at(dvec, 1),
                None,
                genv,
                (tname + ":" + key + ":" + mnm),
                al_at(pinfo, 1),
                None,
                None,
                xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
                xae_ret_marker(ret_raw, btp, smap),
                al_at(pinfo, 2),
                xae_caps_spec_mask((head(al_at(dvec, 0)) if pairp(al_at(dvec, 0)) else None), {}, True)
            )
            ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
            return xae_t15_fill_defaults(tail(ms), tname, key, submap, btp, ng, map_put(tbl, string_to_symbol(mnm), True))

# Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration.
def xae_t15_eval_impl(args, genv):
    smap = xae_genv_structs(genv)
    isp = (
        al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
        if al_truthy(xae_t15_impl_par_form_p(args))
        else None
    )
    hdr = (head(tail(args)) if al_truthy(isp) else head(args))
    items = (tail(tail(args)) if al_truthy(isp) else tail(args))
    if (not (pairp(hdr) and
        al_truthy(xae_proper_list_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return xae_raise("Impl error: expected (impl (Trait Type ...) ...)")
    else:
        tname = string_downcase(str(head(hdr)))
        trec = xae_lookup_trait(tname, smap)
        if (trec is None):
            return xae_raise(("Impl error: unknown trait " + tname))
        else:
            tps = xae_t15_trec_tps(trec)
            want = xae_proper_list_len_loop(tps, 0)
            got = xae_proper_list_len_loop(tail(hdr), 0)
            if (not al_num_eq(want, got)):
                return xae_raise(("Type error: trait " + tname + " expects " + str(want) + " type arguments, got " + str(got)))
            elif al_truthy(isp):
                return xae_t15_eval_impl_par(head(args), tail(hdr), items, trec, tname, smap, genv)
            else:
                return xae_t15_eval_impl_conc(tail(hdr), items, trec, tname, smap, genv)

# Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`.
# local
def xae_t15_eval_impl_conc(targets, items, trec, tname: str, smap, genv):
    tys = xae_t15_chk_conc_targets(targets, tname, smap, None)
    key = xae_t15_tuple_key(tys)
    pats = xae_t15_conc_pats(tys, None)
    _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap)
    abs_2, dfs = xae_t15_split_impl_items(items, None, None)
    abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, {}, smap, {})
    submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, {})
    _sg = xae_t15r_chk_mp_sigs(dfs, trec, tname, xae_t15r_tgt_disp(targets), submap, {}, smap)
    tbl1, g1 = xae_t15_install_impl_defs(dfs, trec, tname, key, {}, abinds, genv, {})
    tbl2, g2 = xae_t15_fill_defaults(al_at(trec, 2), tname, key, submap, {}, g1, tbl1)
    _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key)
    sm0 = xae_genv_structs(g2)
    old_ps = al_map_get_or(sm0, string_to_symbol(("__impl_pats:" + tname)), None)
    ent = [key, pats, None, abinds, targets]
    pend = [tname, key, targets, {}, None, abinds, trec]
    sm1 = map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(("__impl_pats:" + tname)), cons(ent, old_ps)), string_to_symbol(("__impl_at:" + tname + ":" + key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)))
    return (string_to_symbol((tname + ":" + key)), xae_genv_with_structs(g2, sm1))

# Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking.
# local
def xae_t15_conc_pats(tys, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xae_t15_conc_pats(tail(tys), cons([sym("conc"), head(tys)], acc))

# Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`.
# local
def xae_t15_eval_impl_par(tpdecls, targets, items, trec, tname: str, smap, genv):
    tps, eps, cns, _wc = xae_parse_fn_tparams_loop(tpdecls, ("impl " + tname), {}, None, None, None)
    if pairp(eps):
        return xae_raise(("Impl error: effect parameters are not supported in impl " + tname))
    elif (tps is None):
        return xae_raise(("Impl error: parameterized impl of trait " + tname + " declares no type parameters"))
    else:
        tpset = xae_tparam_set(tps, {})
        pats, _seen = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, {}, None, None)
        key = xae_t15_pat_key(pats, None)
        _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap)
        _cv = xae_impl_par_chk_cons(cns, tname, key, smap)
        abs_2, dfs = xae_t15_split_impl_items(items, None, None)
        abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, xae_t15r_tgt_disp(targets), tpset, smap, {})
        submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, {})
        _sg = xae_t15r_chk_mp_sigs(dfs, trec, tname, xae_t15r_tgt_disp(targets), submap, tpset, smap)
        tbl1, g1 = xae_t15_install_impl_defs(dfs, trec, tname, key, tpset, abinds, genv, {})
        tbl2, g2 = xae_t15_fill_defaults(al_at(trec, 2), tname, key, submap, tpset, g1, tbl1)
        _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key)
        sm0 = xae_genv_structs(g2)
        old_ps = al_map_get_or(sm0, string_to_symbol(("__impl_pats:" + tname)), None)
        ent = [key, pats, cns, abinds, targets]
        pend = [tname, key, targets, tpset, cns, abinds, trec]
        sm1 = map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(("__impl_pats:" + tname)), cons(ent, old_ps)), string_to_symbol(("__impl_at:" + tname + ":" + key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)))
        return (string_to_symbol((tname + ":" + key)), xae_genv_with_structs(g2, sm1))

# Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t15_disp_mp(trec, tr: str, m: str, arg_vals, smap, genv, d: int):
    tps = xae_t15_trec_tps(trec)
    mrec = xae_trait_method_rec(al_at(trec, 2), m)
    ps = (None if (mrec is None) else al_at(mrec, 1))
    vmap = xae_t15_rt_bind_args(ps, arg_vals, tps, smap, {})
    entries = al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tr)), None)
    hit = xae_t15_rt_find_impl(entries, tps, vmap, smap)
    if (hit is None):
        return xae_raise(("Type error: types " + xae_t15_rt_tuple_str(tps, vmap, smap, None) + " do not implement trait " + tr))
    else:
        key = al_at(hit, 0)
        fn = xae_genv_bindings(genv).get(xae_impl_fn_sym(tr, key, m))
        if (not al_truthy(functionp(fn))):
            return xae_raise(("Type error: impl of trait " + tr + " for " + key + " defines no method " + m))
        else:
            return xae_apply_tail_d(fn, arg_vals, genv, d)

# Maps each trait type parameter that directly types a parameter to its runtime argument value.
# local
def xae_t15_rt_bind_args(ps, args, tps, smap, acc):
    if ((not pairp(ps)) or (not pairp(args))):
        return acc
    else:
        pty = head(tail(head(ps)))
        v = head(args)
        if (symbolp(pty) and
            (not (pty is None)) and
            al_truthy(xae_eff_member_p(string_downcase(str(pty)), tps))):
            return xae_t15_rt_bind_args(tail(ps), tail(args), tps, smap, map_put(acc, string_downcase(str(pty)), v))
        else:
            return xae_t15_rt_bind_args(tail(ps), tail(args), tps, smap, acc)

# Formats runtime argument type names for a multi-parameter missing-impl diagnostic.
# local
def xae_t15_rt_tuple_str(tps, vmap, smap, acc) -> str:
    if (not pairp(tps)):
        return ("(" + string_join(reverse(acc), " ") + ")")
    else:
        tp = head(tps)
        return xae_t15_rt_tuple_str(tail(tps), vmap, smap, cons((xae_trait_val_tyname(vmap.get(tp), smap) if (tp in vmap) else "?"), acc))

# Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
# exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
# local
def xae_t15_rt_pos_score(pat, v, smap) -> int:
    k = al_at(pat, 0)
    if al_eq(k, sym("var")):
        return 0
    elif al_eq(k, sym("conc")):
        if al_equal(xae_trait_val_tyname(v, smap), al_at(pat, 1)):
            return 4
        else:
            return -1
    elif al_eq(k, sym("ctor")):
        c = al_at(pat, 1)
        if al_equal(c, "list"):
            if ((v is None) or (pairp(v) and al_truthy(xae_proper_list_p(v)))):
                return 3
            else:
                return -1
        elif al_equal(c, "pair"):
            if pairp(v):
                return 2
            else:
                return -1
        elif al_equal(c, "vec"):
            if al_truthy(xae_vecp(v)):
                return 3
            else:
                return -1
        elif al_equal(c, "pvec"):
            if (al_truthy(xae_plain_vec_p(v)) and al_truthy(pvecp(v))):
                return 3
            else:
                return -1
        elif al_equal(c, "?"):
            return 1
        else:
            if al_equal(xae_trait_val_tyname(v, smap), c):
                return 3
            else:
                return -1
    else:
        return -1

# Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match.
# local
def xae_t15_rt_entry_score(pats, tps, vmap, smap, acc: int) -> int:
    if ((not pairp(pats)) or (not pairp(tps))):
        return acc
    elif (not (head(tps) in vmap)):
        return -1
    else:
        sc = xae_t15_rt_pos_score(head(pats), vmap.get(head(tps)), smap)
        if (sc < 0):
            return -1
        else:
            return xae_t15_rt_entry_score(tail(pats), tail(tps), vmap, smap, al_wrap((acc + sc)))

# Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call.
# local
def xae_t15_rt_find_impl(entries, tps, vmap, smap):
    return xae_t15_rt_find_best(entries, tps, vmap, smap, None, -1)

# Tracks the highest-scoring matching impl entry across `entries`.
# local
def xae_t15_rt_find_best(entries, tps, vmap, smap, best, best_sc: int):
    if (not pairp(entries)):
        return best
    else:
        sc = xae_t15_rt_entry_score(al_at(head(entries), 1), tps, vmap, smap, 0)
        if (sc > best_sc):
            return xae_t15_rt_find_best(tail(entries), tps, vmap, smap, head(entries), sc)
        else:
            return xae_t15_rt_find_best(tail(entries), tps, vmap, smap, best, best_sc)

# Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`.
def xae_t15_validate_where_cons(wcons, fname: str, tpset, smap) -> bool:
    if (not pairp(wcons)):
        return True
    else:
        c = head(wcons)
        if al_eq(al_at(c, 0), sym("trait")):
            tr = al_at(c, 1)
            args = al_at(c, 2)
            trec = xae_lookup_trait(tr, smap)
            if (trec is None):
                return xae_raise(("Type error: unknown trait " + tr + " in :where of " + fname))
            elif (not al_num_eq(xae_proper_list_len_loop(args, 0), xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0))):
                return xae_raise(("Type error: trait " + tr + " expects " + str(xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0)) + " type arguments, got " + str(xae_proper_list_len_loop(args, 0))))
            else:
                return xae_t15_validate_where_cons(tail(wcons), fname, tpset, smap)
        else:
            anm = al_at(c, 1)
            arec = xae_t15_lookup_assoc(anm, smap)
            if (arec is None):
                return xae_raise(("Type error: unknown associated type " + anm + " in :where of " + fname))
            else:
                return xae_t15_validate_where_cons(tail(wcons), fname, tpset, smap)

# Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments.
def xae_t15_chk_def_hdr_and_body(fname: str, tps, cns, wcons, params, has_ret, rawret, body, smap) -> bool:
    ptys = xae_t15_param_tys(params, None)
    return xae_t15_chk_hdr_det_loop(tps, fname, ptys, (rawret if al_truthy(has_ret) else None), smap)

# Checks each header type variable is determined by parameter types or return type outside projections.
# local
def xae_t15_chk_hdr_det_loop(tps, fname: str, ptys, rawret, smap) -> bool:
    if (not pairp(tps)):
        return True
    else:
        tp = head(tps)
        if (al_truthy(xae_t15_list_mentions_tp_p(ptys, tp, smap)) or
            ((not (rawret is None)) and al_truthy(xae_t15_mentions_tp_outside_proj_p(rawret, tp, smap)))):
            return xae_t15_chk_hdr_det_loop(tail(tps), fname, ptys, rawret, smap)
        else:
            return xae_raise(("Type error: type parameter " + tp + " of " + fname + " is not determined by its parameters or result (it appears only in :where or inside projections)"))

# Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`.
# local
def xae_t15_forms_need_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    elif al_truthy(xae_t15_form_uses_p(head(forms))):
        return True
    else:
        return xae_t15_forms_need_p(tail(forms))

# Bounded recursive scan for any Wave-T15 construct in one top-level form.
# local
def xae_t15_form_uses_p(x) -> bool:
    if symbolp(x):
        low = string_downcase(str(x))
        return (
            al_equal(low, "record") or
            (al_equal(low, "!record") or (al_equal(low, ":where") or al_equal(low, ":type")))
        )
    elif pairp(x):
        h = (string_downcase(str(head(x))) if (symbolp(head(x)) and (not (head(x) is None))) else "")
        if (al_equal(h, "trait") and
            pairp(tail(x)) and
            pairp(head(tail(x))) and
            (xae_proper_list_len_loop(head(tail(x)), 0) >= 3)):
            return True
        elif (al_equal(h, "quote") or al_equal(h, "quasiquote")):
            return None
        else:
            return al_or(xae_t15_form_uses_p(head(x)), lambda: xae_t15_form_uses_p(tail(x)))
    else:
        return None

# Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
# Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
def xae_t15_static_and_rewrite(forms, smap):
    if (not al_truthy(xae_t15_forms_need_p(forms))):
        return forms
    else:
        ctx = xae_t15_collect_prog_ctx(forms, smap)
        _ra = xae_t15_rec_audit_forms(forms, ctx)
        rw = xae_t15_stamp_forms(forms, ctx, None)
        return rw

# Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass.
# local
def xae_t15_collect_prog_ctx(forms, smap):
    return xae_t15_collect_loop(forms, smap, {}, {}, {}, {})

# Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`.
# local
def xae_t15_collect_loop(forms, smap, traits, impls, methods, fsigs):
    if (not pairp(forms)):
        return [smap, traits, impls, methods, fsigs]
    else:
        f = head(forms)
        h = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))
            else ""
        )
        if (al_equal(h, "trait") and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f))))):
            tnm = string_downcase(str(head(head(tail(f)))))
            tps = xae_t18b_strip_eff_syms(tail(head(tail(f))))
            body = tail(tail(f))
            has_sup = (
                (pairp(tail(body)) if al_truthy(xae_super_kw_p(head(body))) else None)
                if pairp(body)
                else None
            )
            sup_es = (xae_super_spec_entries(head(tail(body))) if al_truthy(has_sup) else None)
            items = (tail(tail(body)) if al_truthy(has_sup) else body)
            amap = xae_t15_scan_trait_assocs(items, {})
            ms = xae_t15_scan_trait_ms(items, tnm, tps, amap, None)
            dflts = xae_t15_scan_trait_dflts(items, None)
            mm2 = xae_t15_reg_method_sigs(ms, tnm, methods)
            return xae_t15_collect_loop(tail(forms), smap, map_put(traits, tnm, [tnm, tps, ms, sup_es, dflts]), impls, mm2, fsigs)
        elif (al_equal(h, "impl") and pairp(tail(f))):
            ni = xae_t15_scan_impl_rec(xae_t15r_chk_rec_targets(tail(f), smap), smap, impls)
            return xae_t15_collect_loop(tail(forms), smap, traits, ni, methods, fsigs)
        elif ((al_equal(h, "struct") or al_equal(h, "defstruct")) and pairp(tail(f))):
            return xae_t15_collect_loop(tail(forms), xae_t15r_reg_struct(f, xae_t18b_reg_struct_ctor(f, smap)), traits, impls, methods, fsigs)
        elif (al_equal(h, "data") and pairp(tail(f))):
            return xae_t15_collect_loop(tail(forms), xae_t15_reg_data_form(f, smap), traits, impls, methods, fsigs)
        elif (al_truthy(xae_impl_def_head_p((head(f) if pairp(f) else None))) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            hinfo = xae_parse_fn_hdr(head(tail(f)))
            fnm = string_downcase(str(al_at(hinfo, 0)))
            ptys = xae_t15_param_tys(nth(2, f), None)
            after = tail(tail(tail(f)))
            rty = (head(tail(after)) if al_truthy(xae_return_arrow_p(after)) else None)
            return xae_t15_collect_loop(tail(forms), smap, traits, impls, methods, map_put(fsigs, fnm, [fnm, al_at(hinfo, 1), ptys, rty, al_vec_get_or(hinfo, 6, None), f, al_at(hinfo, 5)]))
        else:
            return xae_t15_collect_loop(tail(forms), smap, traits, impls, methods, fsigs)

# Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body.
# local
def xae_t15_scan_trait_assocs(items, acc):
    if (not pairp(items)):
        return acc
    else:
        it = head(items)
        return xae_t15_scan_trait_assocs(tail(items), (
            map_put(acc, string_downcase(str(head(tail(it)))), True)
            if (al_truthy(xae_t15_assoc_form_p(it)) and
                pairp(tail(it)) and
                symbolp(head(tail(it))) and
                (not (head(tail(it)) is None)))
            else acc
        ))

# Lowercases a list of symbols into strings.
# local
def xae_t15_syms_low(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_syms_low(tail(xs), (
            cons(string_downcase(str(head(xs))), acc)
            if (symbolp(head(xs)) and (not (head(xs) is None)))
            else acc
        ))

# Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs.
# local
def xae_t15_scan_trait_ms(items, tnm: str, tps, amap, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        it = head(items)
        if al_truthy(xae_t15_assoc_form_p(it)):
            return xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, acc)
        elif (pairp(it) and
            al_truthy(xae_impl_def_head_p(head(it))) and
            pairp(tail(it)) and
            pairp(tail(tail(it)))):
            mlow = string_downcase(str(head(tail(it))))
            ptys = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(nth(2, it), None), amap, tps, None)
            after = tail(tail(tail(it)))
            rty = (
                xae_t15_expand_bare_assoc(head(tail(after)), amap, tps)
                if al_truthy(xae_return_arrow_p(after))
                else None
            )
            return xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, cons([mlow, ptys, rty], acc))
        elif (pairp(it) and symbolp(head(it)) and (not (head(it) is None)) and pairp(tail(it))):
            mlow = string_downcase(str(head(it)))
            ptys = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(head(tail(it)), None), amap, tps, None)
            after = tail(tail(it))
            rty = (
                xae_t15_expand_bare_assoc(head(tail(after)), amap, tps)
                if al_truthy(xae_return_arrow_p(after))
                else None
            )
            return xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, cons([mlow, ptys, rty], acc))
        else:
            return xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, acc)

# Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping.
# local
def xae_t15_scan_trait_dflts(items, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        it = head(items)
        return xae_t15_scan_trait_dflts(tail(items), (cons(it, acc) if (pairp(it) and al_truthy(xae_impl_def_head_p(head(it)))) else acc))

# Registers each method descriptor under its lowercase method name in `methods`.
# local
def xae_t15_reg_method_sigs(ms, tnm: str, methods):
    if (not pairp(ms)):
        return methods
    else:
        m = head(ms)
        return xae_t15_reg_method_sigs(tail(ms), tnm, map_put(methods, al_at(m, 0), [tnm, al_at(m, 0), al_at(m, 1), al_at(m, 2)]))

# Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set.
# local
def xae_t15_scan_impl_rec(args, smap, impls):
    isp = xae_t15_impl_par_form_p(args)
    hdr = (head(tail(args)) if al_truthy(isp) else head(args))
    items = (tail(tail(args)) if al_truthy(isp) else tail(args))
    itpset = (xae_mod_cs_tp_set(head(args), {}) if al_truthy(isp) else {})
    if (not (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)))):
        return impls
    else:
        tnm = string_downcase(str(head(hdr)))
        targs = xae_t18b_strip_eff_args(tail(hdr))
        abinds = xae_t15_scan_assoc_binds(items, {})
        key = xae_t15_raw_impl_key(targs, itpset, None)
        old = al_map_get_or(impls, tnm, None)
        return map_put(impls, tnm, cons([key, targs, isp, abinds, itpset], old))

# Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly).
# local
def xae_t15_raw_impl_key(targs, itpset, acc) -> str:
    if ((acc is None) and
        pairp(targs) and
        (tail(targs) is None) and
        pairp(head(targs)) and
        symbolp(head(head(targs)))):
        return string_downcase(str(head(head(targs))))
    elif (not pairp(targs)):
        return xae_t15_tuple_key(reverse(acc))
    else:
        a = head(targs)
        return xae_t15_raw_impl_key(tail(targs), itpset, cons(
            (("(" + string_downcase(str(head(a))) + ")") if (pairp(a) and symbolp(head(a))) else ((lambda low: ("_" if (low in itpset) else low))(string_downcase(str(a))) if (symbolp(a) and (not (a is None))) else "_")),
            acc
        ))

# Extracts `(:type Name T)` bindings from raw impl items into a lowercase map.
# local
def xae_t15_scan_assoc_binds(items, acc):
    if (not pairp(items)):
        return acc
    else:
        it = head(items)
        if (al_truthy(xae_t15_assoc_form_p(it)) and
            al_num_eq(xae_proper_list_len_loop(it, 0), 3) and
            symbolp(head(tail(it)))):
            return xae_t15_scan_assoc_binds(tail(items), map_put(acc, string_downcase(str(head(tail(it)))), nth(2, it)))
        else:
            return xae_t15_scan_assoc_binds(tail(items), acc)

# Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics).
# local
def xae_t15_rec_audit_forms(forms, ctx) -> bool:
    if (not pairp(forms)):
        return True
    else:
        xae_t15_rec_audit_top(head(forms), ctx)
        return xae_t15_rec_audit_forms(tail(forms), ctx)

# Audits one top-level form under an empty local type environment.
# local
def xae_t15_rec_audit_top(f, ctx) -> bool:
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
        xae_t15_rec_expr_ty(f, {}, None, ctx)
        return True
    else:
        h = string_downcase(str(head(f)))
        if (al_equal(h, "type") or
            al_equal(h, "struct") or
            al_equal(h, "defstruct") or
            al_equal(h, "data") or
            al_equal(h, "trait")):
            return True
        elif al_equal(h, "impl"):
            isp = xae_t15_impl_par_form_p(tail(f))
            items = (tail(tail(tail(f))) if al_truthy(isp) else tail(tail(f)))
            return xae_t15_rec_audit_impl_items(items, xae_t15r_ctx_ivs(ctx, (head(tail(f)) if al_truthy(isp) else None)))
        elif al_truthy(xae_impl_def_head_p(head(f))):
            return xae_t15_rec_audit_def(f, ctx)
        else:
            xae_t15_rec_expr_ty(f, {}, None, ctx)
            return True

# Audits method bodies inside an `impl` form.
# local
def xae_t15_rec_audit_impl_items(items, ctx) -> bool:
    if (not pairp(items)):
        return True
    else:
        if (pairp(head(items)) and al_truthy(xae_impl_def_head_p(head(head(items))))):
            xae_t15_rec_audit_def(head(items), ctx)
        else:
            True
        return xae_t15_rec_audit_impl_items(tail(items), ctx)

# Converts a surface type expression into a lightweight static record/map/scalar descriptor.
# Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
# local
def xae_t15_static_ty(texpr, smap, tpset):
    if (texpr is None):
        return sym("any")
    else:
        et = xae_expand_type(texpr, smap, tpset, {}, {})
        if al_truthy(xae_t15_record_form_p(et)):
            r = xae_t15_parse_record(et)
            fmap = xae_t15_fields_to_map(al_at(r, 1), smap, tpset, {})
            return [sym("rec"), al_at(r, 0), fmap, al_at(r, 2), True]
        elif (pairp(et) and symbolp(head(et)) and (not (head(et) is None))):
            hs = xae_unbang_type_str(head(et))
            if al_truthy(xae_t12_refine_p(et, smap, tpset)):
                return xae_t15_static_ty(head(et), smap, tpset)
            elif (al_equal(hs, "map") and al_num_eq(xae_proper_list_len_loop(tail(et), 0), 2)):
                return [
                    sym("map"),
                    xae_t15_static_ty(head(tail(et)), smap, tpset),
                    xae_t15_static_ty(nth(2, et), smap, tpset)
                ]
            elif (al_equal(hs, "list") or al_equal(hs, "vec") or al_equal(hs, "pvec")):
                return [
                    sym("cont"),
                    hs,
                    (xae_t15_static_ty(head(tail(et)), smap, tpset) if pairp(tail(et)) else sym("any"))
                ]
            elif al_equal(hs, "?"):
                return [sym("opt"), (xae_t15_static_ty(head(tail(et)), smap, tpset) if pairp(tail(et)) else sym("any"))]
            elif (al_equal(hs, "fn") or al_equal(hs, "function")):
                return [
                    sym("fn"),
                    (
                        al_bool(al_num_eq(xae_proper_list_len_loop(tail(et), 0), 3)) and
                        al_bool((not (nth(3, et) is None)))
                    )
                ]
            else:
                return sym("any")
        elif symbolp(et):
            s = string_downcase(str(et))
            if al_equal(s, "map"):
                return sym("bare-map")
            elif al_equal(s, "any"):
                return sym("any")
            elif (al_equal(s, "i64") or
                al_equal(s, "int") or
                al_equal(s, "f64") or
                al_equal(s, "num") or
                al_equal(s, "str") or
                al_equal(s, "bool") or
                al_equal(s, "sym")):
                return s
            else:
                return sym("any")
        else:
            return sym("any")

# Builds a key -> `#(optp fty)` map from parsed record field records.
# local
def xae_t15_fields_to_map(fields, smap, tpset, acc):
    if (fields is None):
        return acc
    else:
        f = head(fields)
        return xae_t15_fields_to_map(tail(fields), smap, tpset, map_put(acc, al_at(f, 0), [al_at(f, 1), xae_t15_static_ty(al_at(f, 2), smap, tpset)]))

# True when `st` is a static record type `#(rec ...)`.
# local
def xae_t15_rec_ty_p(st) -> bool:
    return (vecp(st) and (al_bool((al_len(st) >= 5)) and al_eq(al_at(st, 0), sym("rec"))))

# True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...).
# local
def xae_t15_ty_has_eff_claim_p(st) -> bool:
    if (vecp(st) and al_eq(al_at(st, 0), sym("fn"))):
        return al_at(st, 1)
    elif al_truthy(xae_t15_rec_ty_p(st)):
        return xae_t15_rec_fields_have_eff_p(map_keys(al_at(st, 2)), al_at(st, 2))
    else:
        return None

# Checks whether any field in a record's field map has an effect claim.
# local
def xae_t15_rec_fields_have_eff_p(ks, fmap) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xae_t15_ty_has_eff_claim_p(al_at(fmap.get(head(ks)), 1))):
        return True
    else:
        return xae_t15_rec_fields_have_eff_p(tail(ks), fmap)

# True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type.
# local
def xae_t15_nested_rec_cont_p(st) -> bool:
    if (vecp(st) and al_eq(al_at(st, 0), sym("cont"))):
        return al_or(xae_t15_rec_ty_p(al_at(st, 2)), lambda: xae_t15_nested_rec_cont_p(al_at(st, 2)))
    elif (vecp(st) and al_eq(al_at(st, 0), sym("map"))):
        return al_or(xae_t15_rec_ty_p(al_at(st, 2)), lambda: xae_t15_nested_rec_cont_p(al_at(st, 2)))
    else:
        return None

# Formats declared keys of a record field map as `:a, :b, :c`.
# local
def xae_t15_declared_keys_str(fmap) -> str:
    return string_join(map_keys(fmap), ", ")

# Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`).
# local
def xae_t15_chk_flow(act, exp, ctx_kind: str) -> bool:
    if ((exp is None) or al_eq(exp, sym("any"))):
        return True
    elif al_truthy(xae_t15_nested_rec_cont_p(exp)):
        if (al_eq(act, sym("any")) or al_eq(act, sym("bare-map"))):
            return xae_raise("Type error: cannot cast an untyped value into a container holding a record")
        else:
            return True
    elif al_truthy(xae_t15_rec_ty_p(exp)):
        if al_truthy(xae_t15_rec_ty_p(act)):
            return xae_t15_chk_rec_sub(act, exp)
        elif (vecp(act) and al_eq(al_at(act, 0), sym("map"))):
            return xae_raise("Type error: (map ...) does not prove the keys of (record ...)")
        elif (al_eq(act, sym("any")) or al_eq(act, sym("bare-map"))):
            if (al_eq(ctx_kind, sym("let")) or al_eq(ctx_kind, sym("setq")) or al_eq(ctx_kind, sym("bind"))):
                return xae_raise(("Type error: cannot cast an untyped value into (record ...) at a " + xae_t15r_binder_word(ctx_kind) + "; pass it through a typed function parameter"))
            elif (not (al_at(exp, 3) is None)):
                return xae_raise("Type error: cannot cast an untyped value into a record with a named row variable")
            elif al_truthy(xae_t15_ty_has_eff_claim_p(exp)):
                return xae_raise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim")
            else:
                return True
        else:
            return xae_raise("Type error: expected (record ...)")
    elif (stringp(act) and stringp(exp)):
        if (al_equal(act, exp) or
            (al_equal(act, "i64") and (al_equal(exp, "int") or al_equal(exp, "num"))) or
            (al_equal(act, "int") and al_equal(exp, "num")) or
            (al_equal(act, "f64") and al_equal(exp, "num"))):
            return True
        else:
            return xae_raise(("Type error: expected " + exp + ", got " + act))
    else:
        return True

# Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
# the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
# extra keys of a closed expectation, an open actual into a closed expectation, then field types.
# local
def xae_t15_chk_rec_sub(act, exp) -> bool:
    a_cl = al_at(act, 1)
    a_fm = al_at(act, 2)
    e_cl = al_at(exp, 1)
    e_fm = al_at(exp, 2)
    xae_t15r_chk_optreq(map_keys(e_fm), a_fm, e_fm)
    xae_t15r_chk_missing(map_keys(e_fm), a_cl, a_fm, e_fm)
    if al_truthy(e_cl):
        xae_t15_chk_rec_no_extra(map_keys(a_fm), e_fm)
    else:
        True
    if (al_truthy(e_cl) and (not al_truthy(a_cl))):
        xae_raise("Type error: open record does not fit a closed record")
    else:
        True
    return xae_t15_chk_rec_exp_keys(map_keys(e_fm), a_cl, a_fm, e_fm)

# Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types).
# local
def xae_t15_chk_rec_exp_keys(ks, a_cl, a_fm, e_fm) -> bool:
    if (ks is None):
        return True
    else:
        k = head(ks)
        ef = e_fm.get(k)
        e_opt = al_at(ef, 0)
        e_ty = al_at(ef, 1)
        af = a_fm.get(k)
        if (af is None):
            if (not al_truthy(e_opt)):
                return xae_raise(("Type error: record is missing required key " + k))
            elif (not al_truthy(a_cl)):
                return xae_raise(("Type error: open record may hold key " + k + " at another type"))
            else:
                return xae_t15_chk_rec_exp_keys(tail(ks), a_cl, a_fm, e_fm)
        elif (al_truthy(al_at(af, 0)) and (not al_truthy(e_opt))):
            return xae_raise(("Type error: optional record key " + k + " cannot satisfy required key " + k))
        else:
            aty = al_at(af, 1)
            if (stringp(aty) and
                stringp(e_ty) and
                (not (al_equal(aty, e_ty) or
                    (al_equal(aty, "i64") and (al_equal(e_ty, "int") or al_equal(e_ty, "num"))) or
                    (al_equal(aty, "int") and al_equal(e_ty, "num")) or
                    (al_equal(aty, "f64") and al_equal(e_ty, "num"))))):
                xae_raise(("Type error: record key " + k + " expects " + e_ty + ", got " + aty))
            else:
                xae_t15_chk_flow(aty, e_ty, sym("boundary"))
            return xae_t15_chk_rec_exp_keys(tail(ks), a_cl, a_fm, e_fm)

# Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`.
# local
def xae_t15_chk_rec_no_extra(ks, e_fm) -> bool:
    if (ks is None):
        return True
    elif (not (head(ks) in e_fm)):
        return xae_raise(("Type error: closed record does not accept key " + head(ks)))
    else:
        return xae_t15_chk_rec_no_extra(tail(ks), e_fm)

# Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword.
# local
def xae_t15_lit_kw(e):
    if (pairp(e) and
        symbolp(head(e)) and
        al_equal(string_downcase(str(head(e))), "quote") and
        pairp(tail(e)) and
        (tail(tail(e)) is None) and
        symbolp(head(tail(e))) and
        (not (head(tail(e)) is None))):
        ks = string_downcase(str(head(tail(e))))
        if al_truthy(xae_t15_kw_sym_p(ks)):
            return ks
        else:
            return None
    else:
        return None

# Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords.
# local
def xae_t15_infer_map_lit(args, env, want, ctx):
    if (not pairp(args)):
        return sym("bare-map")
    else:
        return xae_t15_infer_map_lit_loop(args, env, (al_at(want, 2) if al_truthy(xae_t15_rec_ty_p(want)) else None), ctx, {})

# Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`.
# local
def xae_t15_infer_map_lit_loop(args, env, wfmap, ctx, acc):
    if (args is None):
        return [sym("rec"), True, acc, None, None]
    elif (not pairp(tail(args))):
        return sym("bare-map")
    else:
        k = xae_t15_lit_kw(head(args))
        if ((k is None) or (k in acc)):
            return sym("bare-map")
        else:
            fwant = (al_at(wfmap.get(k), 1) if ((not (wfmap is None)) and (k in wfmap)) else None)
            vty = xae_t15_rec_expr_ty(head(tail(args)), env, fwant, ctx)
            return xae_t15_infer_map_lit_loop(tail(tail(args)), env, wfmap, ctx, map_put(acc, k, [None, vty]))

# Audits one `def` form's body with its declared parameter types and expected return type.
# local
def xae_t15_rec_audit_def(f, ctx) -> bool:
    smap = al_at(ctx, 0)
    hinfo = xae_parse_fn_hdr(head(tail(f)))
    tpset = xae_t15r_def_tpset(al_at(hinfo, 2), ctx)
    ps = nth(2, f)
    env0 = xae_t15_bind_rec_params(ps, smap, tpset, {})
    after = tail(tail(tail(f)))
    has_ret = xae_return_arrow_p(after)
    want = (xae_t15_static_ty(head(tail(after)), smap, tpset) if al_truthy(has_ret) else None)
    after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
    rem = (
        tail(after1)
        if (pairp(after1) and pairp(tail(after1)) and al_truthy(xae_trait_cap_form_p(head(after1))))
        else after1
    )
    cinfo = xae_split_contracts_loop(rem, None, None, None)
    body = al_at(cinfo, 3)
    bty = xae_t15_rec_seq_ty(body, env0, want, ctx)
    if (al_truthy(xae_t15_rec_ty_p(want)) and al_truthy(xae_t15_rec_ty_p(bty))):
        xae_t15_chk_flow(bty, want, sym("boundary"))
    else:
        xae_t15r_chk_rigid_ret(want, body, env0, tpset, ctx)
    return True

# Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`.
# local
def xae_t15_env_put_raw(env, vn: str, rty):
    re = al_map_get_or(env, sym("__raw_env"), {})
    return map_put(env, sym("__raw_env"), (map_del(re, vn) if (rty is None) else map_put(re, vn, rty)))

# Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`.
# local
def xae_t15_bind_rec_params(ps, smap, tpset, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        if (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            vn = string_downcase(str(head(p)))
            return xae_t15_bind_rec_params(tail(ps), smap, tpset, xae_t15_env_put_raw(map_put(env, vn, xae_t15_static_ty(head(tail(p)), smap, tpset)), vn, head(tail(p))))
        else:
            return xae_t15_bind_rec_params(tail(ps), smap, tpset, (
                (
                    lambda vn:
                        xae_t15_env_put_raw(map_put(env, vn, sym("any")), vn, None)
                )(string_downcase(str(p)))
                if (symbolp(p) and (not (p is None)))
                else env
            ))

# Audits a sequence of expressions, threading expected type `want` only to the final expression.
# local
def xae_t15_rec_seq_ty(es, env, want, ctx):
    if (not pairp(es)):
        return sym("any")
    elif (tail(es) is None):
        return xae_t15_rec_expr_ty(head(es), env, want, ctx)
    else:
        xae_t15_rec_expr_ty(head(es), env, None, ctx)
        return xae_t15_rec_seq_ty(tail(es), env, want, ctx)

# Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil.
# local
def xae_t15_has_cond_pair(c, env):
    if (pairp(c) and
        al_num_eq(xae_proper_list_len_loop(c, 0), 3) and
        symbolp(head(c)) and
        al_truthy((lambda h: (al_equal(h, "has") or al_equal(h, "map-has")))(string_downcase(str(head(c))))) and
        symbolp(head(tail(c))) and
        (not (head(tail(c)) is None))):
        rn = string_downcase(str(head(tail(c))))
        rt = al_map_get_or(env, rn, sym("any"))
        ks = xae_t15_lit_kw(nth(2, c))
        if (al_truthy(xae_t15_rec_ty_p(rt)) and (not (ks is None)) and (ks in al_at(rt, 2))):
            return cons(rn, ks)
        else:
            return None
    else:
        return None

# Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`.
# local
def xae_t15_narrow_has_env(pair, env):
    if (pair is None):
        return env
    else:
        rn = head(pair)
        ks = tail(pair)
        rt = env.get(rn)
        fmap = al_at(rt, 2)
        fld = fmap.get(ks)
        return map_put(env, rn, [sym("rec"), al_at(rt, 1), map_put(fmap, ks, [None, al_at(fld, 1)]), al_at(rt, 3), al_at(rt, 4)])

# Audits one expression for structural record rules, returning its lightweight static type.
# local
def xae_t15_rec_expr_ty(e, env, want, ctx):
    if (e is None):
        return "bool"
    elif al_eq(e, True):
        return "bool"
    elif stringp(e):
        return "str"
    elif f64p(e):
        return "f64"
    elif numberp(e):
        if al_truthy(xae_fix61p(e)):
            return "i64"
        else:
            return "int"
    elif symbolp(e):
        return al_map_get_or(env, string_downcase(str(e)), sym("any"))
    elif (not (pairp(e) and al_truthy(xae_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))):
        return sym("any")
    else:
        h = string_downcase(str(head(e)))
        args = tail(e)
        if al_equal(h, "quote"):
            return "sym"
        elif al_equal(h, "pack-dyn"):
            if (pairp(args) and pairp(tail(args))):
                xae_t15_rec_expr_ty(head(tail(args)), env, None, ctx)
            else:
                sym("any")
            return sym("any")
        elif (al_equal(h, "quasiquote") or al_equal(h, "__xa_vec_lit")):
            return sym("any")
        elif al_equal(h, "map"):
            lt = xae_t15_infer_map_lit(args, env, want, ctx)
            if (al_truthy(xae_t15_rec_ty_p(want)) and al_truthy(xae_t15_rec_ty_p(lt))):
                xae_t15_chk_flow(lt, want, sym("boundary"))
                return lt
            else:
                return lt
        elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
            if pairp(args):
                env2 = xae_t15_rec_let_bnds(head(args), env, env, al_equal(h, "let*"), ctx)
                return xae_t15_rec_seq_ty(tail(args), env2, want, ctx)
            else:
                return sym("any")
        elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
            if (pairp(args) and pairp(tail(args))):
                vs = head(args)
                prod = head(tail(args))
                ptys = xae_t15_rec_mv_prod_tys(prod, env, ctx)
                env2 = xae_t15_rec_bind_vars(vs, ptys, env, ctx)
                return xae_t15_rec_seq_ty(tail(tail(args)), env2, want, ctx)
            else:
                return sym("any")
        elif al_equal(h, "setq"):
            if al_num_eq(xae_proper_list_len_loop(args, 0), 2):
                vn = (string_downcase(str(head(args))) if symbolp(head(args)) else "")
                vt = al_map_get_or(env, vn, sym("any"))
                rt = xae_t15_rec_expr_ty(head(tail(args)), env, vt, ctx)
                if al_truthy(xae_t15_rec_ty_p(vt)):
                    xae_t15_chk_flow(rt, vt, sym("setq"))
                else:
                    True
                return rt
            else:
                return sym("any")
        elif al_equal(h, "if"):
            if (xae_proper_list_len_loop(args, 0) >= 2):
                _c = xae_t15_rec_expr_ty(head(args), env, None, ctx)
                hp = xae_t15_has_cond_pair(head(args), env)
                t_ty = xae_t15_rec_expr_ty(head(tail(args)), xae_t15_narrow_has_env(hp, env), want, ctx)
                e_ty = (xae_t15_rec_expr_ty(nth(2, args), env, want, ctx) if pairp(tail(tail(args))) else "bool")
                if al_equal(t_ty, e_ty):
                    return t_ty
                else:
                    return sym("any")
            else:
                return sym("any")
        elif al_equal(h, "progn"):
            return xae_t15_rec_seq_ty(args, env, want, ctx)
        elif (al_equal(h, "get") or al_equal(h, "map-get")):
            return xae_t15_rec_op_get(args, env, ctx)
        elif (al_equal(h, "get-or") or al_equal(h, "map-get-or")):
            return xae_t15_rec_op_get_or(args, env, ctx)
        elif (al_equal(h, "put") or al_equal(h, "map-put")):
            return xae_t15_rec_op_put(args, env, ctx)
        elif (al_equal(h, "del") or al_equal(h, "map-del")):
            return xae_t15_rec_op_del(args, env, ctx)
        elif al_equal(h, "map-merge"):
            return xae_t15_rec_op_merge(args, env, ctx)
        elif (al_equal(h, "has") or al_equal(h, "map-has")):
            xae_t15_rec_walk_args(args, env, ctx)
            return "bool"
        elif (al_equal(h, "len") or al_equal(h, "map-len")):
            xae_t15_rec_walk_args(args, env, ctx)
            return "i64"
        elif ((al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec")) and
            vecp(want) and
            al_eq(al_at(want, 0), sym("cont")) and
            al_equal(al_at(want, 1), h) and
            al_truthy(xae_t15_rec_ty_p(al_at(want, 2))) and
            al_truthy(xae_t15_builtin_head_p(h, env, ctx))):
            return xae_t15_rec_cont_lit(args, env, want, ctx)
        elif al_truthy(xae_t15r_static_hook_p(h, env, ctx)):
            return xae_t15r_static_hook(h, args, env, ctx)
        else:
            return xae_t15_rec_audit_call(h, args, env, ctx)

# True when a call head names the builtin itself: neither a local binding nor a user definition shadows it.
# local
def xae_t15_builtin_head_p(h: str, env, ctx) -> bool:
    return (al_bool((not (h in env))) and al_bool((not (h in al_at(ctx, 4)))))

# A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
# element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
# it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
# caller's container flow check then rejects.
# local
def xae_t15_rec_cont_lit(args, env, want, ctx):
    if (not pairp(args)):
        return want
    else:
        aty = xae_t15_rec_expr_ty(head(args), env, al_at(want, 2), ctx)
        if al_truthy(xae_t15_rec_ty_p(aty)):
            xae_t15_chk_flow(aty, al_at(want, 2), sym("boundary"))
            return xae_t15_rec_cont_lit(tail(args), env, want, ctx)
        else:
            xae_t15_rec_walk_args(tail(args), env, ctx)
            return sym("any")

# Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression).
# local
def xae_t15_rec_mv_prod_tys(prod, env, ctx):
    if (pairp(prod) and symbolp(head(prod)) and al_equal(string_downcase(str(head(prod))), "values")):
        return xae_t15_rec_expr_list_tys(tail(prod), env, ctx, None)
    else:
        return [xae_t15_rec_expr_ty(prod, env, None, ctx)]

# Audits a list of expressions returning their static types in order.
# local
def xae_t15_rec_expr_list_tys(es, env, ctx, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_t15_rec_expr_list_tys(tail(es), env, ctx, cons(xae_t15_rec_expr_ty(head(es), env, None, ctx), acc))

# Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context.
# local
def xae_t15_rec_bind_vars(vs, ptys, env, ctx):
    if (not pairp(vs)):
        return env
    else:
        v = head(vs)
        pty = (head(ptys) if pairp(ptys) else sym("any"))
        rest_ptys = (tail(ptys) if pairp(ptys) else None)
        if (pairp(v) and symbolp(head(v)) and pairp(tail(v))):
            vn = string_downcase(str(head(v)))
            want = xae_t15_static_ty(head(tail(v)), al_at(ctx, 0), {})
            xae_t15_chk_flow(pty, want, sym("bind"))
            return xae_t15_rec_bind_vars(tail(vs), rest_ptys, xae_t15_env_put_raw(map_put(env, vn, want), vn, head(tail(v))), ctx)
        else:
            vn = (string_downcase(str(v)) if (symbolp(v) and (not (v is None))) else "")
            return xae_t15_rec_bind_vars(tail(vs), rest_ptys, (env if al_equal(vn, "") else xae_t15_env_put_raw(map_put(env, vn, pty), vn, None)), ctx)

# Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders.
# local
def xae_t15_rec_let_bnds(bnds, outer, cur, is_star: bool, ctx):
    if (not pairp(bnds)):
        return cur
    else:
        b = head(bnds)
        rhs_env = (cur if al_truthy(is_star) else outer)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t15_rec_let_bnds(tail(bnds), outer, cur, is_star, ctx)
        else:
            lhs = head(b)
            rhs = head(tail(b))
            if (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs))):
                vn = string_downcase(str(head(lhs)))
                want = xae_t15_static_ty(head(tail(lhs)), al_at(ctx, 0), {})
                rty = xae_t15_rec_expr_ty(rhs, rhs_env, want, ctx)
                xae_t15_chk_flow(rty, want, sym("let"))
                return xae_t15_rec_let_bnds(tail(bnds), outer, xae_t15_env_put_raw(map_put(cur, vn, want), vn, head(tail(lhs))), is_star, ctx)
            else:
                vn = (string_downcase(str(lhs)) if symbolp(lhs) else "")
                rty = xae_t15_rec_expr_ty(rhs, rhs_env, None, ctx)
                raw_ty = (
                    None
                    if al_equal(vn, "")
                    else xae_t15_infer_raw_ty(rhs, al_map_get_or(rhs_env, sym("__raw_env"), {}), ctx)
                )
                return xae_t15_rec_let_bnds(tail(bnds), outer, (cur if al_equal(vn, "") else xae_t15_env_put_raw(map_put(cur, vn, rty), vn, raw_ty)), is_star, ctx)

# Audits `(get r k)` / `(map-get r k)` on rigid and literal record types.
# local
def xae_t15_rec_op_get(args, env, ctx):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
        return sym("any")
    else:
        rt = xae_t15_rec_expr_ty(head(args), env, None, ctx)
        k = xae_t15_lit_kw(head(tail(args)))
        if (al_truthy(xae_t15_rec_ty_p(rt)) and (not (k is None))):
            fmap = al_at(rt, 2)
            if (k in fmap):
                fld = fmap.get(k)
                if al_truthy(al_at(fld, 0)):
                    return [sym("opt"), al_at(fld, 1)]
                else:
                    return al_at(fld, 1)
            elif al_truthy(al_at(rt, 4)):
                return xae_raise(("Type error: record has no key " + k + " (declared keys: " + xae_t15_declared_keys_str(fmap) + ")"))
            else:
                return "bool"
        else:
            return sym("any")

# Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types.
# local
def xae_t15_rec_op_get_or(args, env, ctx):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 3)):
        return sym("any")
    else:
        rt = xae_t15_rec_expr_ty(head(args), env, None, ctx)
        k = xae_t15_lit_kw(head(tail(args)))
        dty = xae_t15_rec_expr_ty(nth(2, args), env, None, ctx)
        if (al_truthy(xae_t15_rec_ty_p(rt)) and (not (k is None))):
            fmap = al_at(rt, 2)
            if (k in fmap):
                fty = al_at(fmap.get(k), 1)
                if ((not (nth(2, args) is None)) and stringp(fty) and stringp(dty) and (not al_equal(fty, dty))):
                    return xae_raise(("Type error: default for record key " + k + " expects " + fty + ", got " + dty))
                else:
                    return fty
            elif al_truthy(al_at(rt, 4)):
                return xae_raise(("Type error: record has no key " + k + " (declared keys: " + xae_t15_declared_keys_str(fmap) + ")"))
            else:
                return dty
        else:
            return sym("any")

# Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types.
# local
def xae_t15_rec_op_put(args, env, ctx):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 3)):
        return sym("any")
    else:
        rt = xae_t15_rec_expr_ty(head(args), env, None, ctx)
        k = xae_t15_lit_kw(head(tail(args)))
        vty = xae_t15_rec_expr_ty(nth(2, args), env, None, ctx)
        if (al_truthy(xae_t15_rec_ty_p(rt)) and (not (k is None))):
            fmap = al_at(rt, 2)
            if (k in fmap):
                fty = al_at(fmap.get(k), 1)
                if al_truthy(al_at(rt, 4)):
                    if (stringp(fty) and stringp(vty) and (not al_equal(fty, vty))):
                        xae_raise(("Type error: record key " + k + " expects " + fty + ", got " + vty))
                    else:
                        xae_t15_chk_flow(vty, fty, sym("boundary"))
                    return rt
                else:
                    return [sym("rec"), al_at(rt, 1), map_put(fmap, k, [None, vty]), al_at(rt, 3), None]
            elif al_truthy(al_at(rt, 4)):
                return xae_raise(("Type error: record has no key " + k + " (declared keys: " + xae_t15_declared_keys_str(fmap) + ")"))
            else:
                return [sym("rec"), al_at(rt, 1), map_put(fmap, k, [None, vty]), al_at(rt, 3), None]
        else:
            return sym("any")

# Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys.
# local
def xae_t15_rec_op_del(args, env, ctx):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
        return sym("any")
    else:
        rt = xae_t15_rec_expr_ty(head(args), env, None, ctx)
        k = xae_t15_lit_kw(head(tail(args)))
        if (al_truthy(xae_t15_rec_ty_p(rt)) and (not (k is None))):
            fmap = al_at(rt, 2)
            if (not (k in fmap)):
                if al_truthy(al_at(rt, 4)):
                    return xae_raise(("Type error: record has no key " + k + " (declared keys: " + xae_t15_declared_keys_str(fmap) + ")"))
                else:
                    return rt
            elif (al_truthy(al_at(rt, 4)) and (not al_truthy(al_at(fmap.get(k), 0)))):
                return xae_raise(("Type error: cannot delete required record key " + k))
            elif al_truthy(al_at(rt, 4)):
                return rt
            else:
                return [sym("rec"), al_at(rt, 1), map_del(fmap, k), al_at(rt, 3), None]
        else:
            return sym("any")

# Audits `(map-merge r1 r2)` on two closed records per Section 4.4.
# local
def xae_t15_rec_op_merge(args, env, ctx):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
        return sym("any")
    else:
        r1 = xae_t15_rec_expr_ty(head(args), env, None, ctx)
        r2 = xae_t15_rec_expr_ty(head(tail(args)), env, None, ctx)
        if (al_truthy(xae_t15_rec_ty_p(r1)) and
            al_truthy(xae_t15_rec_ty_p(r2)) and
            al_truthy(al_at(r1, 1)) and
            al_truthy(al_at(r2, 1))):
            return [
                sym("rec"),
                True,
                xae_t15_merge_fmaps(map_keys(al_at(r2, 2)), al_at(r1, 2), al_at(r2, 2)),
                None,
                (al_at(r2, 4) if al_truthy(al_at(r1, 4)) else None)
            ]
        else:
            return sym("bare-map")

# Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys.
# local
def xae_t15_merge_fmaps(ks, f1, f2):
    if (ks is None):
        return f1
    else:
        k = head(ks)
        fld2 = f2.get(k)
        if ((not (k in f1)) or (not al_truthy(al_at(fld2, 0)))):
            return xae_t15_merge_fmaps(tail(ks), map_put(f1, k, fld2), f2)
        else:
            fld1 = f1.get(k)
            opt = (al_at(fld2, 0) if al_truthy(al_at(fld1, 0)) else None)
            ty = (al_at(fld1, 1) if al_equal(al_at(fld1, 1), al_at(fld2, 1)) else sym("any"))
            return xae_t15_merge_fmaps(tail(ks), map_put(f1, k, [opt, ty]), f2)

# Walks argument expressions without expecting a specific record type.
# local
def xae_t15_rec_walk_args(args, env, ctx):
    if (not pairp(args)):
        return True
    else:
        xae_t15_rec_expr_ty(head(args), env, None, ctx)
        return xae_t15_rec_walk_args(tail(args), env, ctx)

# Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables).
# local
def xae_t15_rem_tpset(tpset, binds):
    return xae_t15_rem_keys(map_keys(binds), tpset)

# Deletes each key of `ks` from map `m`.
# local
def xae_t15_rem_keys(ks, m):
    if (not pairp(ks)):
        return m
    else:
        return xae_t15_rem_keys(tail(ks), map_del(m, head(ks)))

# Audits a call to a known top-level function or trait method, substituting type vars and associated-type
# projections in formal parameter and return types before checking record flows and instantiating row variables.
# local
def xae_t15_rec_audit_call(h: str, args, env, ctx):
    if (h in env):
        xae_t15_rec_walk_args(args, env, ctx)
        return sym("any")
    else:
        smap = al_at(ctx, 0)
        renv = al_map_get_or(env, sym("__raw_env"), {})
        sig = (al_at(ctx, 4)).get(h)
        msig = ((al_at(ctx, 3)).get(h) if (sig is None) else None)
        if (not (sig is None)):
            tps = al_at(sig, 1)
            tpset = xae_tparam_set(tps, {})
            ptys = al_at(sig, 2)
            rty_raw = al_at(sig, 3)
            if (not pairp(tps)):
                rmap = xae_t15_rec_audit_call_args(args, ptys, env, smap, tpset, ctx, {})
                rty = xae_t15_static_ty(rty_raw, smap, tpset)
                return xae_t15_subst_row_ret(rty, rmap)
            else:
                atys = xae_t15_infer_arg_tys(args, renv, ctx, None)
                _ok, b1 = xae_t15_match_ty_list(ptys, atys, tpset, smap, {})
                ptys2 = (xae_t15_subst_proj_list(ptys, b1, ctx, 0, None) if (al_len(b1) > 0) else ptys)
                rty2 = (
                    xae_t15_subst_and_proj(rty_raw, b1, ctx, 0)
                    if ((not (rty_raw is None)) and (al_len(b1) > 0))
                    else rty_raw
                )
                tpset2 = xae_t15_rem_tpset(tpset, b1)
                rmap = xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, {})
                rty = xae_t15_static_ty(rty2, smap, tpset2)
                return xae_t15_subst_row_ret(rty, rmap)
        elif (not (msig is None)):
            trec = (al_at(ctx, 1)).get(al_at(msig, 0))
            tps = (None if (trec is None) else al_at(trec, 1))
            tpset = xae_tparam_set(tps, {})
            ptys = al_at(msig, 2)
            rty_raw = al_at(msig, 3)
            atys = xae_t15_infer_arg_tys(args, renv, ctx, None)
            _ok, b1 = xae_t15_match_ty_list(ptys, atys, tpset, smap, {})
            ptys2 = (xae_t15_subst_proj_list(ptys, b1, ctx, 0, None) if (al_len(b1) > 0) else ptys)
            rty2 = (
                xae_t15_subst_and_proj(rty_raw, b1, ctx, 0)
                if ((not (rty_raw is None)) and (al_len(b1) > 0))
                else rty_raw
            )
            tpset2 = xae_t15_rem_tpset(tpset, b1)
            xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, {})
            return xae_t15_static_ty(rty2, smap, tpset2)
        else:
            xae_t15_rec_walk_args(args, env, ctx)
            return sym("any")

# Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`.
# local
def xae_t15_row_rem_fields(ks, a_fm, e_fm, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xae_t15_row_rem_fields(tail(ks), a_fm, e_fm, (acc if (k in e_fm) else map_put(acc, k, a_fm.get(k))))

# Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape.
# local
def xae_t15_subst_row_ret(rty, rmap):
    if (al_truthy(xae_t15_rec_ty_p(rty)) and (not (al_at(rty, 3) is None)) and (al_at(rty, 3) in rmap)):
        rb = rmap.get(al_at(rty, 3))
        r_cl = al_at(rb, 0)
        r_fm = al_at(rb, 1)
        merged = xae_t15_add_row_fields(map_keys(r_fm), r_fm, al_at(rty, 2))
        return [sym("rec"), r_cl, merged, None, al_at(rty, 4)]
    else:
        return rty

# Copies disjoint row fields `r-fm` into declared output record field map `out-fm`.
# local
def xae_t15_add_row_fields(ks, r_fm, out_fm):
    if (ks is None):
        return out_fm
    else:
        k = head(ks)
        return xae_t15_add_row_fields(tail(ks), r_fm, (out_fm if (k in out_fm) else map_put(out_fm, k, r_fm.get(k))))

# Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`.
# local
def xae_t15_rec_audit_call_args(args, ptys, env, smap, tpset, ctx, rmap):
    if (not pairp(args)):
        return rmap
    else:
        want = (xae_t15_static_ty(head(ptys), smap, tpset) if pairp(ptys) else None)
        aty = xae_t15_rec_expr_ty(head(args), env, want, ctx)
        _ok = (xae_t15_chk_flow(aty, want, sym("boundary")) if (not (want is None)) else True)
        rmap2 = (
            map_put(rmap, al_at(want, 3), [al_at(aty, 1), xae_t15_row_rem_fields(map_keys(al_at(aty, 2)), al_at(aty, 2), al_at(want, 2), {})])
            if (al_truthy(xae_t15_rec_ty_p(want)) and
                (not (al_at(want, 3) is None)) and
                al_truthy(xae_t15_rec_ty_p(aty)))
            else rmap
        )
        return xae_t15_rec_audit_call_args(tail(args), (tail(ptys) if pairp(ptys) else None), env, smap, tpset, ctx, rmap2)

# Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper.
# local
def xae_t15_stamp_forms(forms, ctx, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        return xae_t15_stamp_forms(tail(forms), ctx, cons(xae_t15_stamp_top(head(forms), ctx), acc))

# Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies).
# local
def xae_t15_stamp_top(f, ctx):
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
        return xae_t15_stamp_expr(f, {}, None, None, ctx)
    else:
        h = string_downcase(str(head(f)))
        if (al_equal(h, "type") or
            al_equal(h, "struct") or
            al_equal(h, "defstruct") or
            al_equal(h, "data") or
            al_equal(h, "trait")):
            return f
        elif al_equal(h, "impl"):
            isp = xae_t15_impl_par_form_p(tail(f))
            hdr_part = ([head(f), head(tail(f)), nth(2, f)] if al_truthy(isp) else [head(f), head(tail(f))])
            ihdr = (nth(2, f) if al_truthy(isp) else head(tail(f)))
            items = (tail(tail(tail(f))) if al_truthy(isp) else tail(tail(f)))
            dflts = (xae_t15_impl_synth_dflts(ihdr, items, ctx) if (not al_truthy(isp)) else None)
            if al_truthy(isp):
                return f
            else:
                return append(hdr_part, xae_t15_stamp_impl_items(append(items, dflts), ctx, None))
        elif al_truthy(xae_impl_def_head_p(head(f))):
            return xae_t15_stamp_def(f, ctx)
        else:
            return xae_t15_stamp_expr(f, {}, None, None, ctx)

# Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection).
# local
def xae_t15_impl_synth_dflts(ihdr, items, ctx):
    if (not (pairp(ihdr) and symbolp(head(ihdr)) and (not (head(ihdr) is None)))):
        return None
    else:
        tnm = string_downcase(str(head(ihdr)))
        trec = (al_at(ctx, 1)).get(tnm)
        if ((trec is None) or (not pairp(tail(al_at(trec, 1)))) or (al_at(trec, 4) is None)):
            return None
        else:
            tps = al_at(trec, 1)
            submap = xae_t15_build_submap(tps, tail(ihdr), xae_t15_scan_assoc_binds(items, {}), {})
            scope = xae_t15_subst_supers(al_at(trec, 3), submap, None)
            defined = xae_t15_impl_def_names(items, {})
            return xae_t15_synth_dflts_loop(al_at(trec, 4), defined, submap, scope, ctx, None)

# Collects lowercase names of `def` members already present in an impl body.
# local
def xae_t15_impl_def_names(items, acc):
    if (not pairp(items)):
        return acc
    else:
        it = head(items)
        return xae_t15_impl_def_names(tail(items), (
            map_put(acc, string_downcase(str(head(tail(it)))), True)
            if (pairp(it) and
                al_truthy(xae_impl_def_head_p(head(it))) and
                pairp(tail(it)) and
                symbolp(head(tail(it))))
            else acc
        ))

# Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries.
# local
def xae_t15_subst_supers(sups, submap, acc):
    if (not pairp(sups)):
        return reverse(acc)
    else:
        s = head(sups)
        if (pairp(s) and symbolp(head(s))):
            return xae_t15_subst_supers(tail(sups), submap, cons(
                [sym("trait"), string_downcase(str(head(s))), xae_t15_subst_many_list(tail(s), submap, None)],
                acc
            ))
        else:
            return xae_t15_subst_supers(tail(sups), submap, acc)

# Instantiates each omitted default method with concrete parameter/return types and stamped body.
# local
def xae_t15_synth_dflts_loop(dflts, defined, submap, scope, ctx, acc):
    if (not pairp(dflts)):
        return reverse(acc)
    else:
        d = head(dflts)
        mnm = string_downcase(str(head(tail(d))))
        if (mnm in defined):
            return xae_t15_synth_dflts_loop(tail(dflts), defined, submap, scope, ctx, acc)
        else:
            ps = xae_t15_subst_param_specs(nth(2, d), submap, None)
            after = tail(tail(tail(d)))
            has_ret = xae_return_arrow_p(after)
            ret = (xae_t15_subst_many(head(tail(after)), submap) if al_truthy(has_ret) else None)
            body = (tail(tail(after)) if al_truthy(has_ret) else after)
            env0 = xae_t15_stamp_bind_params(ps, {})
            sbody = xae_t15_stamp_seq(body, env0, ret, scope, ctx, None)
            nd = cons(
                head(d),
                cons(head(tail(d)), cons(ps, (cons(sym("->"), cons(ret, sbody)) if al_truthy(has_ret) else sbody)))
            )
            return xae_t15_synth_dflts_loop(tail(dflts), defined, submap, scope, ctx, cons(nd, acc))

# Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers.
# local
def xae_t15_subst_param_specs(ps, submap, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_t15_subst_param_specs(tail(ps), submap, cons(
            ([head(p), xae_t15_subst_many(head(tail(p)), submap)] if (pairp(p) and pairp(tail(p))) else p),
            acc
        ))

# Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads.
# local
def xae_t15_split_raw_contracts(forms, cacc):
    if (pairp(forms) and
        pairp(tail(forms)) and
        pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(forms))))))):
        return xae_t15_split_raw_contracts(tail(forms), cons(head(forms), cacc))
    else:
        return (reverse(cacc), forms)

# Stamps calls inside each `def` member of an `impl` form.
# local
def xae_t15_stamp_impl_items(items, ctx, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        it = head(items)
        return xae_t15_stamp_impl_items(tail(items), ctx, cons(
            (xae_t15_stamp_def(it, ctx) if (pairp(it) and al_truthy(xae_impl_def_head_p(head(it)))) else it),
            acc
        ))

# Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
# preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
# local
def xae_t15_stamp_def(f, ctx):
    hinfo = xae_parse_fn_hdr(head(tail(f)))
    tps = al_at(hinfo, 1)
    wcons = al_vec_get_or(hinfo, 6, None)
    ps = nth(2, f)
    env0 = xae_t15_stamp_bind_params(ps, {})
    after = tail(tail(tail(f)))
    has_ret = xae_return_arrow_p(after)
    want = (head(tail(after)) if al_truthy(has_ret) else None)
    after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
    has_cap = (
        (xae_trait_cap_form_p(head(after1)) if pairp(tail(after1)) else None)
        if pairp(after1)
        else None
    )
    rem = (tail(after1) if al_truthy(has_cap) else after1)
    if pairp(tps):
        return f
    else:
        raw_ctrs, body = xae_t15_split_raw_contracts(rem, None)
        nbody = xae_t15_stamp_seq(body, env0, want, wcons, ctx, None)
        tail_2 = append(raw_ctrs, nbody)
        tail2 = (cons(head(after1), tail_2) if al_truthy(has_cap) else tail_2)
        tail3 = (cons(head(after), cons(want, tail2)) if al_truthy(has_ret) else tail2)
        return cons(head(f), cons(head(tail(f)), cons(ps, tail3)))

# Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals).
# local
def xae_t15_stamp_bind_params(ps, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        if al_truthy(xae_rest_marker_p(p)):
            return xae_t15_stamp_bind_params(tail(ps), env)
        elif (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            return xae_t15_stamp_bind_params(tail(ps), map_put(env, string_downcase(str(head(p))), head(tail(p))))
        elif (symbolp(p) and (not (p is None))):
            return xae_t15_stamp_bind_params(tail(ps), map_put(env, string_downcase(str(p)), None))
        else:
            return xae_t15_stamp_bind_params(tail(ps), env)

# Threads expected type `want` through a sequence of expressions.
# local
def xae_t15_stamp_seq(es, env, want, scope, ctx, acc):
    if (not pairp(es)):
        return reverse(acc)
    elif (tail(es) is None):
        return reverse(cons(xae_t15_stamp_expr(head(es), env, want, scope, ctx), acc))
    else:
        return xae_t15_stamp_seq(tail(es), env, want, scope, ctx, cons(xae_t15_stamp_expr(head(es), env, None, scope, ctx), acc))

# Lowercase normalized string key for comparing two surface type expressions.
def xae_t15_ty_norm_str(t0) -> str:
    return string_downcase(xae_format_sexp(xae_t15_canon_ty(t0)))

# Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
# sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
# local
def xae_t15_canon_ty(t0):
    if al_truthy(xae_t15_record_form_p(t0)):
        r = xae_t15_parse_record(t0)
        return cons(
            head(t0),
            append(
                xae_t15_canon_fields(al_at(r, 1), None),
                (None if al_truthy(al_at(r, 0)) else ([sym("&open")] if (al_at(r, 2) is None) else [sym("&open"), string_to_symbol(al_at(r, 2))]))
            )
        )
    elif (pairp(t0) and al_truthy(xae_proper_list_p(t0))):
        return xae_t15_canon_list(t0, None)
    else:
        return t0

# Canonicalizes each element of a proper list type form.
# local
def xae_t15_canon_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xae_t15_canon_list(tail(xs), cons(xae_t15_canon_ty(head(xs)), acc))

# Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types.
# local
def xae_t15_canon_fields(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        ft = xae_t15_canon_ty(al_at(f, 2))
        form = (
            [string_to_symbol(al_at(f, 0)), sym(":opt"), ft]
            if al_truthy(al_at(f, 1))
            else [string_to_symbol(al_at(f, 0)), ft]
        )
        return xae_t15_canon_fields(tail(fields), cons(form, acc))

# Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening).
# local
def xae_t15_select_impl(tnm, targets, ctx):
    entries = al_map_get_or(al_at(ctx, 2), tnm, None)
    hit = xae_t15_select_impl_loop(entries, targets)
    if ((not (hit is None)) or
        (not pairp(targets)) or
        (not (tail(targets) is None)) or
        (not symbolp(head(targets)))):
        return hit
    else:
        s = string_downcase(str(head(targets)))
        if al_equal(s, "i64"):
            h1 = xae_t15_select_impl_loop(entries, [sym("int")])
            if (not (h1 is None)):
                return h1
            else:
                return xae_t15_select_impl_loop(entries, [sym("num")])
        elif (al_equal(s, "int") or al_equal(s, "f64")):
            return xae_t15_select_impl_loop(entries, [sym("num")])
        else:
            return None

# Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`.
# local
def xae_t15_select_impl_loop(entries, targets):
    if (not pairp(entries)):
        return None
    else:
        e = head(entries)
        itargs = al_at(e, 1)
        itpset = al_at(e, 4)
        if al_truthy(xae_t15_impl_tuple_match_p(itargs, targets, itpset)):
            return e
        else:
            return xae_t15_select_impl_loop(tail(entries), targets)

# True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards).
# local
def xae_t15_impl_tuple_match_p(itargs, targets, itpset) -> bool:
    if ((itargs is None) and (targets is None)):
        return True
    elif ((itargs is None) or (targets is None)):
        return None
    else:
        p = head(itargs)
        a = head(targets)
        if (pairp(p) and
            pairp(a) and
            symbolp(head(p)) and
            symbolp(head(a)) and
            al_equal(string_downcase(str(head(p))), string_downcase(str(head(a))))):
            return xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        elif (symbolp(p) and symbolp(a) and al_equal(string_downcase(str(p)), string_downcase(str(a)))):
            return xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        elif (symbolp(p) and (not (p is None)) and (string_downcase(str(p)) in itpset)):
            return xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        else:
            return None

# Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3).
# local
def xae_t15_scope_fill_binds(scope, tnm: str, tps, binds):
    hits = xae_t15_scope_matches(scope, tnm, tps, binds, None)
    if (pairp(hits) and (tail(hits) is None)):
        return xae_t15_bind_tuple(tps, head(hits), binds)
    else:
        return binds

# Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`.
# local
def xae_t15_scope_matches(scope, tnm: str, tps, binds, acc):
    if (not pairp(scope)):
        return acc
    else:
        c = head(scope)
        if (al_eq(al_at(c, 0), sym("trait")) and
            al_equal(al_at(c, 1), tnm) and
            al_truthy(xae_t15_tuple_agrees_p(tps, al_at(c, 2), binds))):
            return xae_t15_scope_matches(tail(scope), tnm, tps, binds, cons(al_at(c, 2), acc))
        else:
            return xae_t15_scope_matches(tail(scope), tnm, tps, binds, acc)

# True when every already-bound parameter in `tps` matches the corresponding position of `cargs`.
# local
def xae_t15_tuple_agrees_p(tps, cargs, binds) -> bool:
    if ((tps is None) and (cargs is None)):
        return True
    elif ((tps is None) or (cargs is None)):
        return None
    elif ((head(tps) in binds) and
        (not al_equal(xae_t15_ty_norm_str(binds.get(head(tps))), xae_t15_ty_norm_str(head(cargs))))):
        return None
    else:
        return xae_t15_tuple_agrees_p(tail(tps), tail(cargs), binds)

# Copies all positions of `cargs` into `binds` for each parameter in `tps`.
# local
def xae_t15_bind_tuple(tps, cargs, binds):
    if ((not pairp(tps)) or (not pairp(cargs))):
        return binds
    else:
        return xae_t15_bind_tuple(tail(tps), tail(cargs), map_put(binds, head(tps), head(cargs)))

# Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound.
# local
def xae_t15_extract_bound_tuple(tps, binds, tnm: str, m: str, acc):
    if (not pairp(tps)):
        return reverse(acc)
    else:
        tp = head(tps)
        if (not (tp in binds)):
            return xae_raise(("Type error: cannot determine type parameter " + tp + " of trait " + tnm + " at call to " + m + "; annotate the expected result type"))
        else:
            return xae_t15_extract_bound_tuple(tail(tps), binds, tnm, m, cons(binds.get(tp), acc))

# Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
# stamping the selected impl helper.
# local
def xae_t15_stamp_trait_call(h: str, args, env, want, scope, ctx):
    smap = al_at(ctx, 0)
    msig = (al_at(ctx, 3)).get(h)
    tnm = al_at(msig, 0)
    trec = (al_at(ctx, 1)).get(tnm)
    tps = al_at(trec, 1)
    tpset = xae_tparam_set(tps, {})
    ptys = al_at(msig, 2)
    rty = al_at(msig, 3)
    sargs = xae_t15_stamp_call_args(args, None, env, scope, ctx, None)
    atys = xae_t15_infer_arg_tys(sargs, env, ctx, None)
    ok1, b1 = xae_t15_match_ty_list(ptys, atys, tpset, smap, {})
    if (not al_truthy(ok1)):
        return xae_raise(("Type error: argument mismatch in call to trait method " + h))
    else:
        ok2, b2 = (
    xae_t15_match_ty(rty, want, tpset, smap, b1)
    if ((not (want is None)) and (not (rty is None)))
    else (True, b1)
)
        if (not al_truthy(ok2)):
            return xae_raise(("Type error: expected result type " + xae_format_sexp(want) + " does not match trait method " + h))
        else:
            b3 = xae_t15_scope_fill_binds(scope, tnm, tps, b2)
            targets = xae_t15_extract_bound_tuple(tps, b3, tnm, h, None)
            hit = xae_t15_select_impl(tnm, targets, ctx)
            if (hit is None):
                return xae_raise(("Type error: types " + xae_format_sexp(targets) + " do not implement trait " + tnm))
            else:
                return cons(xae_impl_fn_sym(tnm, al_at(hit, 0), h), sargs)

# Infers surface types for a list of stamped call argument expressions.
def xae_t15_infer_arg_tys(args, env, ctx, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        return xae_t15_infer_arg_tys(tail(args), env, ctx, cons(xae_t15_infer_raw_ty(head(args), env, ctx), acc))

# Stamps call arguments, threading declared callee parameter types as expected types.
# local
def xae_t15_stamp_call_args(args, ptys, env, scope, ctx, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        w = (head(ptys) if pairp(ptys) else None)
        return xae_t15_stamp_call_args(tail(args), (tail(ptys) if pairp(ptys) else None), env, scope, ctx, cons(xae_t15_stamp_expr(head(args), env, w, scope, ctx), acc))

# Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`.
# local
def xae_t15_unwrap_opt_want(want):
    if (pairp(want) and
        symbolp(head(want)) and
        al_equal(string_downcase(str(head(want))), "?") and
        pairp(tail(want))):
        return head(tail(want))
    else:
        return want

# Stamps `cond` clauses, threading expected type `want` into each clause's tail expression.
# local
def xae_t15_stamp_cond_cls(cls, env, want, scope, ctx, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_t15_stamp_cond_cls(tail(cls), env, want, scope, ctx, cons(
            (
                cons(
                    xae_t15_stamp_expr(head(cl), env, None, scope, ctx),
                    xae_t15_stamp_seq(tail(cl), env, want, scope, ctx, None)
                )
                if (pairp(cl) and pairp(tail(cl)))
                else cl
            ),
            acc
        ))

# Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched.
# local
def xae_t15_stamp_case_cls(cls, env, want, scope, ctx, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_t15_stamp_case_cls(tail(cls), env, want, scope, ctx, cons(
            (
                cons(head(cl), xae_t15_stamp_seq(tail(cl), env, want, scope, ctx, None))
                if (pairp(cl) and pairp(tail(cl)))
                else cl
            ),
            acc
        ))

# Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body.
# local
def xae_t15_stamp_match_cls(scr_ty, cls, env, want, scope, ctx, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_t15_stamp_match_cls(scr_ty, tail(cls), env, want, scope, ctx, cons(
            (
                (
                    lambda env2:
                        cons(head(cl), xae_t15_stamp_seq(tail(cl), env2, want, scope, ctx, None))
                )(xae_t15_bind_pat_env(head(cl), scr_ty, env, ctx))
                if (pairp(cl) and pairp(tail(cl)))
                else cl
            ),
            acc
        ))

# Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms.
# local
def xae_t15_shadow_pat_vars(pat, env):
    if (symbolp(pat) and (not (pat is None))):
        return map_put(env, string_downcase(str(pat)), None)
    elif pairp(pat):
        return xae_t15_shadow_pat_vars(tail(pat), xae_t15_shadow_pat_vars(head(pat), env))
    else:
        return env

# Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders.
# local
def xae_t15_stamp_bind_vars(vs, env, tacc):
    if (not pairp(vs)):
        return (cons(sym("values"), reverse(tacc)), env)
    else:
        v = head(vs)
        if (pairp(v) and symbolp(head(v)) and pairp(tail(v))):
            return xae_t15_stamp_bind_vars(tail(vs), map_put(env, string_downcase(str(head(v))), head(tail(v))), cons(head(tail(v)), tacc))
        else:
            vn = (string_downcase(str(v)) if (symbolp(v) and (not (v is None))) else "")
            return xae_t15_stamp_bind_vars(tail(vs), (env if al_equal(vn, "") else map_put(env, vn, None)), cons(sym("any"), tacc))

# Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil.
def xae_t15_eval_assoc_proj(anm: str, cargs, ctx):
    smap = al_at(ctx, 0)
    arec = xae_t15_lookup_assoc(anm, smap)
    if (arec is None):
        return None
    else:
        tnm = al_at(arec, 0)
        hit = xae_t15_select_impl(tnm, cargs, ctx)
        if (hit is None):
            return None
        else:
            abinds = al_at(hit, 3)
            raw_b = (abinds.get(anm) if (anm in abinds) else abinds.get(xae_base_name(anm)))
            itpset = al_at(hit, 4)
            if (raw_b is None):
                return None
            elif al_num_eq(al_len(itpset), 0):
                return raw_b
            else:
                _ok, sub = xae_t15_match_ty_list(al_at(hit, 1), cargs, itpset, smap, {})
                return xae_t15_subst_many(raw_b, sub)

# Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call.
# local
def xae_t15_chk_where_call(wcons, binds, fnm: str, ctx) -> bool:
    if (not pairp(wcons)):
        return True
    else:
        c = head(wcons)
        if al_eq(al_at(c, 0), sym("eq")):
            anm = al_at(c, 1)
            cargs = xae_t15_subst_proj_list(al_at(c, 2), binds, ctx, 0, None)
            want_ty = xae_t15_subst_and_proj(al_at(c, 3), binds, ctx, 0)
            got_ty = xae_t15_eval_assoc_proj(anm, cargs, ctx)
            if ((not (got_ty is None)) and
                (not al_equal(xae_t15_ty_norm_str(got_ty), xae_t15_ty_norm_str(want_ty)))):
                return xae_raise(("Type error: (" + anm + " " + xae_format_sexp(head(cargs)) + ") is " + xae_format_sexp(got_ty) + ", but " + fnm + " requires " + xae_format_sexp(want_ty)))
            else:
                return xae_t15_chk_where_call(tail(wcons), binds, fnm, ctx)
        else:
            tnm = al_at(c, 1)
            cargs = xae_t15_subst_proj_list(xae_t18b_strip_eff_args(al_at(c, 2)), binds, ctx, 0, None)
            hit = xae_t15_select_impl(tnm, cargs, ctx)
            if (hit is None):
                return xae_raise(("Type error: types " + xae_format_sexp(cargs) + " do not implement trait " + tnm))
            else:
                return xae_t15_chk_where_call(tail(wcons), binds, fnm, ctx)

# Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`.
# local
def xae_t15_chk_cns_call(cns, binds, ctx) -> bool:
    if (not pairp(cns)):
        return True
    else:
        tp = head(head(cns))
        trs = tail(head(cns))
        ty = binds.get(tp)
        if (not (ty is None)):
            xae_t15_chk_cns_traits(trs, ty, ctx)
        else:
            True
        return xae_t15_chk_cns_call(tail(cns), binds, ctx)

# Checks each single-parameter trait in `trs` has an impl for `ty`.
# local
def xae_t15_chk_cns_traits(trs, ty, ctx) -> bool:
    if (not pairp(trs)):
        return True
    elif (xae_t15_select_impl(head(trs), [ty], ctx) is None):
        return xae_raise(("Type error: type " + xae_format_sexp(ty) + " does not implement trait " + head(trs)))
    else:
        return xae_t15_chk_cns_traits(tail(trs), ty, ctx)

# True when `tp` appears in `cns` or in any constraint of `wcons`.
# local
def xae_t15_tp_constrained_p(tp: str, cns, wcons) -> bool:
    return (
        True
        if (not (xae_tcon_traits_of(cns, tp) is None))
        else xae_t15_wcons_mentions_tp_p(wcons, tp)
    )

# Checks whether any constraint in `wcons` mentions lowercase symbol `tp`.
# local
def xae_t15_wcons_mentions_tp_p(wcons, tp: str) -> bool:
    if (not pairp(wcons)):
        return None
    elif al_truthy((
        lambda c:
            (
                al_or(xae_t15_sexp_has_sym_p(al_at(c, 2), tp), lambda: xae_t15_sexp_has_sym_p(al_at(c, 3), tp))
                if al_eq(al_at(c, 0), sym("eq"))
                else xae_t15_sexp_has_sym_p(al_at(c, 2), tp)
            )
    )(head(wcons))):
        return True
    else:
        return xae_t15_wcons_mentions_tp_p(tail(wcons), tp)

# True when `x` contains a symbol matching lowercase `tp`.
# local
def xae_t15_sexp_has_sym_p(x, tp: str) -> bool:
    if (symbolp(x) and (not (x is None))):
        return al_equal(string_downcase(str(x)), tp)
    elif pairp(x):
        return al_or(xae_t15_sexp_has_sym_p(head(x), tp), lambda: xae_t15_sexp_has_sym_p(tail(x), tp))
    else:
        return None

# Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil.
# local
def xae_t15_first_unbound_ctps(tps, cns, wcons, binds):
    if (not pairp(tps)):
        return None
    elif (al_truthy(xae_t15_tp_constrained_p(head(tps), cns, wcons)) and (not (head(tps) in binds))):
        return head(tps)
    else:
        return xae_t15_first_unbound_ctps(tail(tps), cns, wcons, binds)

# True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing).
# local
def xae_t15_wcons_has_multi_or_eq_p(wcons, tpset) -> bool:
    if (not pairp(wcons)):
        return None
    elif al_truthy((
        lambda c:
            (
                al_eq(al_at(c, 0), sym("eq")) or
                al_bool((not (pairp(al_at(c, 2)) and
                    (tail(al_at(c, 2)) is None) and
                    symbolp(head(al_at(c, 2))) and
                    (not (head(al_at(c, 2)) is None)) and
                    (string_downcase(str(head(al_at(c, 2)))) in tpset))))
            )
    )(head(wcons))):
        return True
    else:
        return xae_t15_wcons_has_multi_or_eq_p(tail(wcons), tpset)

# Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections).
# local
def xae_t15_ret_only_tpset(tps, ptys, smap, acc):
    if (not pairp(tps)):
        return acc
    else:
        return xae_t15_ret_only_tpset(tail(tps), ptys, smap, (
            acc
            if al_truthy(xae_t15_list_mentions_tp_p(ptys, head(tps), smap))
            else map_put(acc, head(tps), True)
        ))

# True when parameter list `ps` includes `&rest`.
# local
def xae_t15_has_rest_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif al_truthy(xae_rest_marker_p(head(ps))):
        return True
    else:
        return xae_t15_has_rest_p(tail(ps))

# Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders.
# local
def xae_t15_guard_param_specs(ps, b2, tpset, ctx, fresh: bool, idx: int, acc, nacc):
    if (not pairp(ps)):
        return (reverse(acc), reverse(nacc))
    else:
        p = head(ps)
        nm = (string_to_symbol(("__xae_g" + str(idx))) if al_truthy(fresh) else (head(p) if pairp(p) else p))
        raw_t = (head(tail(p)) if (pairp(p) and pairp(tail(p))) else None)
        sub_t = (None if (raw_t is None) else xae_t15_subst_and_proj(raw_t, b2, ctx, 0))
        smap = al_at(ctx, 0)
        ok_t = (
            al_bool((not (sub_t is None))) and
            al_bool((not al_truthy(xae_t15_has_open_ty_p(sub_t, tpset, smap))))
        )
        spec = ([nm, xae_t15_strip_bang_ty(sub_t)] if al_truthy(ok_t) else nm)
        return xae_t15_guard_param_specs(tail(ps), b2, tpset, ctx, fresh, al_wrap((idx + 1)), cons(spec, acc), cons(nm, nacc))

# Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards.
# local
def xae_t15_make_guard_call(gsps, has_ret, ret_sub, body_forms, sargs, tpset, smap):
    ok_r = (
        (
            al_bool((not (ret_sub is None))) and
            al_bool((not al_truthy(xae_t15_has_open_ty_p(ret_sub, tpset, smap))))
        )
        if al_truthy(has_ret)
        else None
    )
    lam_tail = (
        cons(sym("->"), cons(xae_t15_strip_bang_ty(ret_sub), body_forms))
        if al_truthy(ok_r)
        else body_forms
    )
    return cons(sym("funcall"), cons(cons(sym("lambda"), cons(gsps, lam_tail)), sargs))

# Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
# constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
# local
def xae_t15_stamp_where_call(h: str, sig, args, env, want, scope, ctx):
    smap = al_at(ctx, 0)
    tps = al_at(sig, 1)
    tpset = xae_tparam_set(tps, {})
    ptys = al_at(sig, 2)
    rty = al_at(sig, 3)
    wcons = al_at(sig, 4)
    def_f = al_at(sig, 5)
    cns = al_at(sig, 6)
    want_ar = xae_proper_list_len_loop(ptys, 0)
    got_ar = xae_proper_list_len_loop(args, 0)
    if (not al_num_eq(want_ar, got_ar)):
        return xae_raise(("Type error: constrained generic " + h + " expects " + str(want_ar) + " arguments"))
    else:
        sargs = xae_t15_stamp_call_args(args, None, env, scope, ctx, None)
        atys = xae_t15_infer_arg_tys(sargs, env, ctx, None)
        ok1, b1 = xae_t15_match_ty_list(ptys, atys, tpset, smap, {})
        if (not al_truthy(ok1)):
            return xae_raise(("Type error: argument mismatch in call to constrained generic " + h))
        else:
            wset = (
                tpset
                if al_truthy(xae_t15_wcons_has_multi_or_eq_p(wcons, tpset))
                else xae_t15_ret_only_tpset(tps, ptys, smap, {})
            )
            _ok2, b2 = (
    xae_t15_match_ty(rty, want, wset, smap, b1)
    if ((not (want is None)) and (not (rty is None)) and (al_len(wset) > 0))
    else (True, b1)
)
            miss = xae_t15_first_unbound_ctps(tps, cns, wcons, b2)
            if (not (miss is None)):
                return xae_raise(("Type error: cannot infer type argument " + miss + " of constrained generic " + h))
            else:
                _wc = xae_t15_chk_where_call(wcons, b2, h, ctx)
                _cc = xae_t15_chk_cns_call(cns, b2, ctx)
                ps = nth(2, def_f)
                after = tail(tail(tail(def_f)))
                has_ret = xae_return_arrow_p(after)
                raw_ret = (head(tail(after)) if al_truthy(has_ret) else None)
                ret_sub = (xae_t15_subst_and_proj(raw_ret, b2, ctx, 0) if al_truthy(has_ret) else None)
                after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
                has_cap = (
                    (xae_trait_cap_form_p(head(after1)) if pairp(tail(after1)) else None)
                    if pairp(after1)
                    else None
                )
                rem = (tail(after1) if al_truthy(has_cap) else after1)
                need_g = (
                    al_or(
                        xae_t15_list_needs_guard_p(ptys, tpset, smap),
                        lambda: (xae_t15_needs_guard_ty_p(raw_ret, tpset, smap) if al_truthy(has_ret) else None)
                    )
                    if (not al_truthy(xae_t15_has_rest_p(ps)))
                    else None
                )
                raw_ctrs, body = xae_t15_split_raw_contracts(rem, None)
                if (al_truthy(xae_t15_body_has_mp_call_p(body, ctx)) and
                    (not al_truthy(xae_t15_body_calls_fn_p(body, h)))):
                    sps, _pns = xae_t15_guard_param_specs(ps, b2, tpset, ctx, None, 0, None, None)
                    benv = xae_t15_stamp_bind_params(sps, {})
                    cscope = xae_t15_subst_wcons_scope(wcons, b2, None)
                    sbody = xae_t15_stamp_seq(body, benv, ret_sub, cscope, ctx, None)
                    if (al_truthy(need_g) and (raw_ctrs is None)):
                        return xae_t15_make_guard_call(sps, has_ret, ret_sub, sbody, sargs, tpset, smap)
                    else:
                        return cons(sym("let"), cons(xae_t15_zip_let_bnds(ps, sargs, None), sbody))
                elif al_truthy(need_g):
                    gsps, gpns = xae_t15_guard_param_specs(ps, b2, tpset, ctx, True, 0, None, None)
                    return xae_t15_make_guard_call(gsps, has_ret, ret_sub, [cons(string_to_symbol(h), gpns)], sargs, tpset, smap)
                else:
                    return cons(string_to_symbol(h), sargs)

# True when every type parameter in `tps` has a concrete binding in `binds`.
def xae_t15_all_tps_bound_p(tps, binds) -> bool:
    if (not pairp(tps)):
        return True
    elif (head(tps) in binds):
        return xae_t15_all_tps_bound_p(tail(tps), binds)
    else:
        return None

# Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution.
# local
def xae_t15_subst_wcons_scope(wcons, binds, acc):
    if (not pairp(wcons)):
        return reverse(acc)
    else:
        c = head(wcons)
        return xae_t15_subst_wcons_scope(tail(wcons), binds, (
            cons([sym("trait"), al_at(c, 1), xae_t15_subst_many_list(al_at(c, 2), binds, None)], acc)
            if al_eq(al_at(c, 0), sym("trait"))
            else acc
        ))

# True when `expr` mentions any multi-parameter trait method in `ctx`.
# local
def xae_t15_body_has_mp_call_p(expr, ctx) -> bool:
    if (pairp(expr) and symbolp(head(expr)) and (not (head(expr) is None))):
        h = string_downcase(str(head(expr)))
        return al_or(
            (
                (
                    lambda tr:
                        (al_bool((not (tr is None))) and pairp(tail(al_at(tr, 1))))
                )((al_at(ctx, 1)).get(al_at((al_at(ctx, 3)).get(h), 0)))
                if (h in al_at(ctx, 3))
                else None
            ),
            lambda: xae_t15_body_has_mp_call_p(tail(expr), ctx)
        )
    elif pairp(expr):
        return al_or(
            xae_t15_body_has_mp_call_p(head(expr), ctx),
            lambda: xae_t15_body_has_mp_call_p(tail(expr), ctx)
        )
    else:
        return None

# True when `expr` calls `fnm` recursively.
# local
def xae_t15_body_calls_fn_p(expr, fnm: str) -> bool:
    if (symbolp(expr) and (not (expr is None))):
        return al_equal(string_downcase(str(expr)), fnm)
    elif pairp(expr):
        return al_or(
            xae_t15_body_calls_fn_p(head(expr), fnm),
            lambda: xae_t15_body_calls_fn_p(tail(expr), fnm)
        )
    else:
        return None

# Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings.
# local
def xae_t15_zip_let_bnds(ps, sargs, acc):
    if ((not pairp(ps)) or (not pairp(sargs))):
        return reverse(acc)
    else:
        p = head(ps)
        nm = (head(p) if pairp(p) else p)
        return xae_t15_zip_let_bnds(tail(ps), tail(sargs), cons([nm, head(sargs)], acc))

# Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls.
# local
def xae_t15_stamp_expr(e, env, want, scope, ctx):
    if (not (pairp(e) and al_truthy(xae_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))):
        return e
    else:
        h = string_downcase(str(head(e)))
        args = tail(e)
        w = xae_t15_unwrap_opt_want(want)
        if (al_equal(h, "quote") or al_equal(h, "quasiquote") or al_equal(h, "__xa_vec_lit")):
            return e
        elif (al_equal(h, "pack-dyn") and pairp(args) and pairp(tail(args))):
            return [head(e), head(args), xae_t15_stamp_expr(head(tail(args)), env, None, scope, ctx)]
        elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
            if pairp(args):
                nb, env2 = xae_t15_stamp_let_bnds(head(args), env, env, al_equal(h, "let*"), scope, ctx, None)
                return cons(head(e), cons(nb, xae_t15_stamp_seq(tail(args), env2, want, scope, ctx, None)))
            else:
                return e
        elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
            if (pairp(args) and pairp(tail(args))):
                pwant, env2 = xae_t15_stamp_bind_vars(head(args), env, None)
                return cons(
                    head(e),
                    cons(
                        head(args),
                        cons(
                            xae_t15_stamp_expr(head(tail(args)), env, pwant, scope, ctx),
                            xae_t15_stamp_seq(tail(tail(args)), env2, want, scope, ctx, None)
                        )
                    )
                )
            else:
                return e
        elif al_equal(h, "if"):
            if (xae_proper_list_len_loop(args, 0) >= 2):
                c2 = xae_t15_stamp_expr(head(args), env, None, scope, ctx)
                t2 = xae_t15_stamp_expr(head(tail(args)), env, want, scope, ctx)
                if pairp(tail(tail(args))):
                    return [head(e), c2, t2, xae_t15_stamp_expr(nth(2, args), env, want, scope, ctx)]
                else:
                    return [head(e), c2, t2]
            else:
                return e
        elif al_equal(h, "cond"):
            return cons(head(e), xae_t15_stamp_cond_cls(args, env, want, scope, ctx, None))
        elif al_equal(h, "case"):
            if pairp(args):
                return cons(
                    head(e),
                    cons(
                        xae_t15_stamp_expr(head(args), env, None, scope, ctx),
                        xae_t15_stamp_case_cls(tail(args), env, want, scope, ctx, None)
                    )
                )
            else:
                return e
        elif al_equal(h, "match"):
            if pairp(args):
                sscr = xae_t15_stamp_expr(head(args), env, None, scope, ctx)
                scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx)
                return cons(head(e), cons(sscr, xae_t15_stamp_match_cls(scr_ty, tail(args), env, want, scope, ctx, None)))
            else:
                return e
        elif al_equal(h, "recv-match"):
            return cons(head(e), xae_t15_stamp_match_cls(None, args, env, want, scope, ctx, None))
        elif (al_equal(h, "if-some") or al_equal(h, "when-some")):
            if (pairp(args) and pairp(head(args))):
                spec = head(args)
                env2 = xae_t15_bind_some_env(spec, env, ctx)
                if (al_equal(h, "if-some") and pairp(tail(args))):
                    return cons(
                        head(e),
                        cons(
                            spec,
                            cons(
                                xae_t15_stamp_expr(head(tail(args)), env2, want, scope, ctx),
                                xae_t15_stamp_seq(tail(tail(args)), env, want, scope, ctx, None)
                            )
                        )
                    )
                else:
                    return cons(head(e), cons(spec, xae_t15_stamp_seq(tail(args), env2, w, scope, ctx, None)))
            else:
                return e
        elif (al_equal(h, "if-match") or al_equal(h, "when-match")):
            if (pairp(args) and pairp(tail(args))):
                sscr = xae_t15_stamp_expr(head(tail(args)), env, None, scope, ctx)
                scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx)
                env2 = xae_t15_bind_pat_env(head(args), scr_ty, env, ctx)
                if (al_equal(h, "if-match") and pairp(tail(tail(args)))):
                    return cons(
                        head(e),
                        cons(
                            head(args),
                            cons(
                                sscr,
                                cons(
                                    xae_t15_stamp_expr(nth(2, args), env2, want, scope, ctx),
                                    xae_t15_stamp_seq(tail(tail(tail(args))), env, want, scope, ctx, None)
                                )
                            )
                        )
                    )
                else:
                    return cons(
                        head(e),
                        cons(head(args), cons(sscr, xae_t15_stamp_seq(tail(tail(args)), env2, w, scope, ctx, None)))
                    )
            else:
                return e
        elif (al_equal(h, "when") or al_equal(h, "unless")):
            if pairp(args):
                return cons(
                    head(e),
                    cons(
                        xae_t15_stamp_expr(head(args), env, None, scope, ctx),
                        xae_t15_stamp_seq(tail(args), env, want, scope, ctx, None)
                    )
                )
            else:
                return e
        elif al_equal(h, "progn"):
            return cons(head(e), xae_t15_stamp_seq(args, env, want, scope, ctx, None))
        elif (al_equal(h, "cons") and
            al_num_eq(xae_proper_list_len_loop(args, 0), 2) and
            pairp(w) and
            symbolp(head(w))):
            wh = string_downcase(str(head(w)))
            if (al_equal(wh, "pair") and al_num_eq(xae_proper_list_len_loop(tail(w), 0), 2)):
                return [
                    head(e),
                    xae_t15_stamp_expr(head(args), env, head(tail(w)), scope, ctx),
                    xae_t15_stamp_expr(head(tail(args)), env, nth(2, w), scope, ctx)
                ]
            elif (al_equal(wh, "list") and pairp(tail(w))):
                return [
                    head(e),
                    xae_t15_stamp_expr(head(args), env, head(tail(w)), scope, ctx),
                    xae_t15_stamp_expr(head(tail(args)), env, w, scope, ctx)
                ]
            else:
                return cons(head(e), xae_t15_stamp_call_args(args, None, env, scope, ctx, None))
        elif ((al_equal(h, "list") or al_equal(h, "vec")) and
            pairp(w) and
            symbolp(head(w)) and
            (al_equal(string_downcase(str(head(w))), "list") or
                al_equal(string_downcase(str(head(w))), "vec")) and
            pairp(tail(w))):
            return cons(head(e), xae_t15_stamp_all_want(args, head(tail(w)), env, scope, ctx, None))
        elif (al_equal(h, "values") and
            pairp(w) and
            symbolp(head(w)) and
            al_equal(string_downcase(str(head(w))), "values")):
            return cons(head(e), xae_t15_stamp_call_args(args, tail(w), env, scope, ctx, None))
        elif (al_equal(h, "lambda") and pairp(args)):
            ps = head(args)
            after = tail(args)
            has_ret = xae_return_arrow_p(after)
            lwant = (head(tail(after)) if al_truthy(has_ret) else None)
            body = (tail(tail(after)) if al_truthy(has_ret) else after)
            env2 = xae_t15_stamp_bind_params(ps, env)
            nbody = xae_t15_stamp_seq(body, env2, lwant, scope, ctx, None)
            return cons(head(e), cons(ps, (cons(head(after), cons(lwant, nbody)) if al_truthy(has_ret) else nbody)))
        elif ((not (h in env)) and
            (h in al_at(ctx, 3)) and
            al_truthy((
                lambda tr:
                    (al_bool((not (tr is None))) and pairp(tail(al_at(tr, 1))))
            )((al_at(ctx, 1)).get(al_at((al_at(ctx, 3)).get(h), 0))))):
            return xae_t15_stamp_trait_call(h, args, env, w, scope, ctx)
        else:
            sig = (None if (h in env) else (al_at(ctx, 4)).get(h))
            if ((not (sig is None)) and (pairp(al_at(sig, 4)) or pairp(al_at(sig, 6)))):
                return xae_t15_stamp_where_call(h, sig, args, env, w, scope, ctx)
            else:
                ptys = (al_at(sig, 2) if ((not (sig is None)) and (al_at(sig, 1) is None)) else None)
                return cons(head(e), xae_t15_stamp_call_args(args, ptys, env, scope, ctx, None))

# Stamps all items in a list with one shared expected element type `ewant`.
# local
def xae_t15_stamp_all_want(args, ewant, env, scope, ctx, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        return xae_t15_stamp_all_want(tail(args), ewant, env, scope, ctx, cons(xae_t15_stamp_expr(head(args), env, ewant, scope, ctx), acc))

# Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers.
# local
def xae_t15_stamp_let_bnds(bnds, outer, cur, is_star: bool, scope, ctx, acc):
    if (not pairp(bnds)):
        return (reverse(acc), cur)
    else:
        b = head(bnds)
        rhs_env = (cur if al_truthy(is_star) else outer)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t15_stamp_let_bnds(tail(bnds), outer, cur, is_star, scope, ctx, cons(b, acc))
        else:
            lhs = head(b)
            rhs = head(tail(b))
            if (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs))):
                vn = string_downcase(str(head(lhs)))
                bty = head(tail(lhs))
                nrhs = xae_t15_stamp_expr(rhs, rhs_env, bty, scope, ctx)
                return xae_t15_stamp_let_bnds(tail(bnds), outer, map_put(cur, vn, bty), is_star, scope, ctx, cons([lhs, nrhs], acc))
            else:
                vn = (string_downcase(str(lhs)) if (symbolp(lhs) and (not (lhs is None))) else "")
                nrhs = xae_t15_stamp_expr(rhs, rhs_env, None, scope, ctx)
                ity = (None if al_equal(vn, "") else xae_t15_infer_raw_ty(nrhs, rhs_env, ctx))
                return xae_t15_stamp_let_bnds(tail(bnds), outer, (cur if al_equal(vn, "") else map_put(cur, vn, ity)), is_star, scope, ctx, cons([lhs, nrhs], acc))

