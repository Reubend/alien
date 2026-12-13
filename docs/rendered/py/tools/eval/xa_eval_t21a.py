# [Alien pure view (python) | 213 fns, 0 structs | 1 effectful]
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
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

# Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
def xae_t21a_ntbase_tag():
    return None

# True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`.
def xae_t21a_ntbase_p(x) -> bool:
    return (
        pairp(x) and
        (al_eq(head(x), xae_t21a_ntbase_tag) and (pairp(tail(x)) and al_bool((tail(tail(x)) is None))))
    )

# True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`.
def xae_t21a_carrier_r2_p(r2) -> bool:
    return (
        (
            (
                lambda f0:
                    (
                        (
                            (
                                (
                                    (xae_t21a_ntbase_p(head(tail(f0))) if (tail(tail(f0)) is None) else None)
                                    if pairp(tail(f0))
                                    else None
                                )
                                if (not (head(f0) is None))
                                else None
                            )
                            if symbolp(head(f0))
                            else None
                        )
                        if pairp(f0)
                        else None
                    )
            )(head(r2))
            if (tail(r2) is None)
            else None
        )
        if pairp(r2)
        else None
    )

# True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`.
def xae_t21a_carrier_args_p(args) -> bool:
    return (xae_t21a_carrier_r2_p(tail(args)) if pairp(args) else None)

# True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
def xae_t21a_carrier_p(f) -> bool:
    return (
        (
            (
                (
                    xae_t21a_carrier_args_p(tail(f))
                    if al_equal(string_downcase(str(head(f))), "struct")
                    else None
                )
                if (not (head(f) is None))
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers.
def xae_t21a_unwrap_carrier_r2(r2):
    f0 = head(r2)
    return [[head(f0), head(tail(head(tail(f0))))]]

# Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier.
def xae_t21a_prescan_carrier(f, nm: str, tps, smap):
    if (not al_truthy(xae_t21a_carrier_p(f))):
        return smap
    else:
        f0 = nth(2, f)
        field = head(f0)
        base = head(tail(head(tail(f0))))
        prev = al_map_get_or(smap, sym("__nt_names"), None)
        return map_put(map_put(smap, string_to_symbol(("__nt_base:" + nm)), [tps, base, field]), sym("__nt_names"), cons(nm, prev))

# Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes.
# local
def xae_t21a_valid_sym_p(s) -> bool:
    if ((symbolp(s) is None) or (s is None) or al_eq(s, True)):
        return None
    else:
        low = string_downcase(str(s))
        n = al_len(low)
        if al_num_eq(n, 0):
            return None
        elif (al_equal(low, "nil") or al_equal(low, "t")):
            return None
        elif (al_num_eq(al_at(low, 0), 58) or al_num_eq(al_at(low, 0), 33)):
            return None
        elif (al_equal(low, "&rest") or
            al_equal(low, "quote") or
            al_equal(low, "quasiquote") or
            al_equal(low, "unquote") or
            al_equal(low, "unquote-splicing")):
            return None
        elif (al_truthy(xae_str_pfx_p(low, "__xa_")) or
            al_truthy(xae_str_pfx_p(low, "__xam_")) or
            al_truthy(xae_str_pfx_p(low, "xa-std-"))):
            return None
        else:
            return True

# Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`).
# local
def xae_t21a_valid_binder_p(s) -> bool:
    return (al_bool((string_find(str(s), "/", 0) < 0)) if al_truthy(xae_t21a_valid_sym_p(s)) else None)

# Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords.
# local
def xae_t21a_valid_type_ident_p(s) -> bool:
    return (
        (
            lambda low:
                (
                    al_bool((string_find(low, "|", 0) >= 0)) or
                    al_bool((string_find(
                        "|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|",
                        ("|" + low + "|"),
                        0
                    ) < 0))
                )
        )(string_downcase(str(s)))
        if al_truthy(xae_t21a_valid_binder_p(s))
        else None
    )

# Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases).
# local
def xae_t21a_valid_eff_param_p(s) -> bool:
    return (
        (
            (
                (
                    lambda low:
                        (
                            lambda n:
                                (
                                    (
                                        (
                                            (
                                                lambda tail_2:
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xae_t21a_valid_binder_p(string_to_symbol(tail_2))
                                                                            if (not al_equal(tail_2, "strbuf"))
                                                                            else None
                                                                        )
                                                                        if (not al_equal(tail_2, "record"))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xae_type_fbip_base_p(tail_2)))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xae_cap_name_valid_p(tail_2)))
                                                                else None
                                                            )
                                                            if (not al_equal(tail_2, "unique"))
                                                            else None
                                                        )
                                                        if (not al_equal(tail_2, "pure"))
                                                        else None
                                                    )
                                            )(al_sub(low, 1, n))
                                            if (string_find(low, "/", 0) < 0)
                                            else None
                                        )
                                        if al_num_eq(al_at(low, 0), 33)
                                        else None
                                    )
                                    if (n > 1)
                                    else None
                                )
                        )(al_len(low))
                )(string_downcase(str(s)))
                if (not al_eq(s, True))
                else None
            )
            if (not (s is None))
            else None
        )
        if symbolp(s)
        else None
    )

# Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`).
# local
def xae_t21a_valid_type_sym_p(s) -> bool:
    return (
        (
            (
                (
                    lambda low:
                        (
                            lambda n:
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            lambda base:
                                                                (
                                                                    lambda p:
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        xae_t21a_valid_sym_p(string_to_symbol(base))
                                                                                        if al_equal(al_at(p, 1), [string_to_symbol(base)])
                                                                                        else None
                                                                                    )
                                                                                    if al_eq(al_at(p, 0), sym("ok"))
                                                                                    else None
                                                                                )
                                                                                if (not al_num_eq(al_at(base, 0), 47))
                                                                                else None
                                                                            )
                                                                            if (not al_equal(base, "_"))
                                                                            else None
                                                                        )
                                                                )(try_parse_lisp(base))
                                                        )(al_sub(low, 1, n))
                                                        if (n > 1)
                                                        else None
                                                    )
                                                    if al_num_eq(al_at(low, 0), 33)
                                                    else xae_t21a_valid_sym_p(s)
                                                )
                                                if (not al_num_eq(al_at(low, al_wrap((n - 1))), 47))
                                                else None
                                            )
                                            if (not al_num_eq(al_at(low, 0), 47))
                                            else None
                                        )
                                        if (not al_equal(low, "_"))
                                        else None
                                    )
                                    if (n > 0)
                                    else None
                                )
                        )(al_len(low))
                )(string_downcase(str(s)))
                if (not al_eq(s, True))
                else None
            )
            if (not (s is None))
            else None
        )
        if symbolp(s)
        else None
    )

# Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name).
# local
def xae_t21a_check_tparams(ps, seen, acc):
    if (ps is None):
        return reverse(acc)
    else:
        tp = head(ps)
        ok = al_or(xae_t21a_valid_type_ident_p(tp), lambda: xae_t21a_valid_eff_param_p(tp))
        low = (
            string_downcase(str(tp))
            if al_truthy(ok)
            else xae_raise(("newtype: invalid type parameter " + xae_format_sexp(tp)))
        )
        if (low in seen):
            return xae_raise(("newtype: duplicate type parameter " + xae_format_sexp(tp)))
        else:
            return xae_t21a_check_tparams(tail(ps), map_put(seen, low, True), cons(low, acc))

# Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names.
# local
def xae_t21a_check_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        if al_truthy(xae_t21a_valid_type_ident_p(hdr)):
            return None
        else:
            return xae_raise(("newtype: invalid type name " + xae_format_sexp(hdr)))
    elif (pairp(hdr) and
        al_truthy(xae_proper_list_p(hdr)) and
        al_truthy(xae_t21a_valid_type_ident_p(head(hdr)))):
        if pairp(tail(hdr)):
            return xae_t21a_check_tparams(tail(hdr), map_put({}, string_downcase(str(head(hdr))), True), None)
        else:
            return xae_raise(("newtype: generic type header expects at least 1 type parameter " + xae_format_sexp(hdr)))
    else:
        return xae_raise(("newtype: invalid type header " + xae_format_sexp(hdr)))

# Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`.
# local
def xae_t21a_chk_len_expr(e, tpset) -> bool:
    if (symbolp(e) and (not (e is None))):
        low = string_downcase(str(e))
        if (low in tpset):
            return xae_raise(("newtype: length parameter " + low + " is not supported in a newtype header"))
        else:
            return True
    elif pairp(e):
        xae_t21a_chk_len_expr(head(e), tpset)
        return xae_t21a_chk_len_expr(tail(e), tpset)
    else:
        return True

# Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17).
# local
def xae_t21a_chk_no_len_param(ty, tpset) -> bool:
    if (not (pairp(ty) and
        al_truthy(xae_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)))):
        return True
    else:
        hs = xae_unbang_type_str(head(ty))
        args = tail(ty)
        n = xae_proper_list_len_loop(args, 0)
        if ((al_equal(hs, "vec") or al_equal(hs, "vector")) and al_num_eq(n, 2)):
            xae_t21a_chk_no_len_param(head(args), tpset)
            return xae_t21a_chk_len_expr(head(tail(args)), tpset)
        elif (al_truthy(xae_typed_vec_head_p(hs)) and al_num_eq(n, 1)):
            return xae_t21a_chk_len_expr(head(args), tpset)
        else:
            return xae_t21a_chk_no_len_list(args, tpset)

# Helper walking child type expressions for `xae-t21a-chk-no-len-param`.
# local
def xae_t21a_chk_no_len_list(xs, tpset) -> bool:
    if (not pairp(xs)):
        return True
    else:
        xae_t21a_chk_no_len_param(head(xs), tpset)
        return xae_t21a_chk_no_len_list(tail(xs), tpset)

# Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`.
# local
def xae_t21a_desugar_one(f):
    if ((not al_truthy(xae_proper_list_p(f))) or (not pairp(tail(f))) or (not pairp(tail(tail(f))))):
        return xae_raise("newtype: expected (newtype Name BaseType [field-name])")
    else:
        hdr = head(tail(f))
        base = nth(2, f)
        rest = tail(tail(tail(f)))
        tps = xae_t21a_check_hdr(hdr)
        _bt = (
            True
            if (al_truthy(xae_t21a_valid_type_sym_p(base)) or
                (pairp(base) and
                    al_truthy(xae_proper_list_p(base)) and
                    al_truthy(xae_t21a_valid_type_sym_p(head(base))) and
                    pairp(tail(base))))
            else xae_raise(("newtype: invalid base type " + xae_format_sexp(base)))
        )
        field = (sym("val") if (rest is None) else ((
            lambda fn:
                (
                    fn
                    if (al_truthy(xae_t21a_valid_binder_p(fn)) and
                        (not al_equal(str(fn), "_")) and
                        (not al_equal(string_downcase(str(fn)), "p")))
                    else xae_raise(("newtype: invalid field name " + xae_format_sexp(fn)))
                )
        )(head(rest)) if (pairp(rest) and (tail(rest) is None)) else xae_raise("newtype: expected (newtype Name BaseType [field-name])")))
        _nl = (True if (tps is None) else xae_t21a_chk_no_len_param(base, xae_tparam_set(tps, {})))
        return [sym("struct"), hdr, [field, [xae_t21a_ntbase_tag, base]]]

# True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`.
# local
def xae_t21a_newtype_head_p(hd, maliases) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "newtype") or
                        (
                            al_bool((al_len(s) > 8)) and
                            (
                                al_equal(al_sub(s, al_wrap((al_len(s) - 8)), al_len(s)), "/newtype") and
                                al_bool((al_sub(s, 0, al_wrap((al_len(s) - 8))) in maliases))
                            )
                        )
                    )
            )(string_downcase(str(hd)))
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# True when `forms` defines an explicit `(module macros ...)` declaration.
# local
def xae_t21a_has_macros_mod_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None)) and
            al_equal(string_downcase(str(head(tail(f)))), "macros")):
            return True
        else:
            return xae_t21a_has_macros_mod_p(tail(forms))

# Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`.
# local
def xae_t21a_parse_macros_import(f):
    if (pairp(f) and
        symbolp(head(f)) and
        (not (head(f) is None)) and
        al_equal(string_downcase(str(head(f))), "import") and
        pairp(tail(f)) and
        symbolp(head(tail(f))) and
        (not (head(tail(f)) is None)) and
        al_equal(string_downcase(str(head(tail(f)))), "macros") and
        al_truthy(xae_proper_list_p(f))):
        return cons(True, xae_t21a_find_as_alias(tail(tail(f))))
    else:
        return cons(None, None)

# Scan import option list for `:as <sym>` and return the lowercased alias string or nil.
# local
def xae_t21a_find_as_alias(opts):
    if (not pairp(opts)):
        return None
    elif (symbolp(head(opts)) and
        (not (head(opts) is None)) and
        al_equal(string_downcase(str(head(opts))), ":as") and
        pairp(tail(opts)) and
        symbolp(head(tail(opts))) and
        (not (head(tail(opts)) is None))):
        return string_downcase(str(head(tail(opts))))
    else:
        return xae_t21a_find_as_alias(tail(opts))

# Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`.
# local
def xae_t21a_chk_nested_bnds(bnds, maliases) -> bool:
    if (not pairp(bnds)):
        return True
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            xae_t21a_chk_nested_list(tail(b), maliases)
        else:
            True
        return xae_t21a_chk_nested_bnds(tail(bnds), maliases)

# Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
# while allowing binders, parameters, and 1-arg forms named `newtype`.
# local
def xae_t21a_chk_nested(e, maliases) -> bool:
    if (not pairp(e)):
        return True
    else:
        hd = head(e)
        if (symbolp(hd) and (not (hd is None))):
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or
                al_equal(hn, "quasiquote") or
                al_equal(hn, "__xa_vec_lit") or
                al_equal(hn, "defmacro") or
                al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                return True
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(e)) and
                pairp(tail(tail(e)))):
                return xae_t21a_chk_nested_list(tail(tail(tail(e))), maliases)
            elif (al_equal(hn, "lambda") and pairp(tail(e))):
                return xae_t21a_chk_nested_list(tail(tail(e)), maliases)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(tail(e))):
                xae_t21a_chk_nested_bnds(head(tail(e)), maliases)
                return xae_t21a_chk_nested_list(tail(tail(e)), maliases)
            elif (al_truthy(xae_t21a_newtype_head_p(hd, maliases)) and pairp(tail(e)) and pairp(tail(tail(e)))):
                return xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
            else:
                return xae_t21a_chk_nested_list(tail(e), maliases)
        else:
            xae_t21a_chk_nested(hd, maliases)
            return xae_t21a_chk_nested_list(tail(e), maliases)

# Walk a list of sub-expressions for `xae-t21a-chk-nested`.
# local
def xae_t21a_chk_nested_list(xs, maliases) -> bool:
    if (not pairp(xs)):
        return True
    else:
        xae_t21a_chk_nested(head(xs), maliases)
        return xae_t21a_chk_nested_list(tail(xs), maliases)

# Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`.
# local
def xae_t21a_desugar_scope(forms, maliases, has_mm: bool, in_mod: bool, acc, found: bool):
    if (not pairp(forms)):
        return (reverse(acc), found)
    else:
        f = head(forms)
        if (not pairp(f)):
            return xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(f, acc), found)
        elif al_truthy(xae_t21a_newtype_head_p(head(f), maliases)):
            return xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(xae_t21a_desugar_one(f), acc), True)
        elif ((not al_truthy(in_mod)) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            al_truthy(xae_proper_list_p(f))):
            mbody, mfound = xae_t21a_desugar_scope(tail(tail(f)), map_put({}, "macros", True), has_mm, True, None, None)
            mbody2 = (
                xae_t21a_strip_macros_imports(mbody, None)
                if (al_truthy(mfound) and (not al_truthy(has_mm)))
                else mbody
            )
            return xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(cons(head(f), cons(head(tail(f)), mbody2)), acc), (found if al_truthy(found) else mfound))
        else:
            mi = xae_t21a_parse_macros_import(f)
            if al_truthy(head(mi)):
                ma2 = (maliases if (tail(mi) is None) else map_put(maliases, tail(mi), True))
                return xae_t21a_desugar_scope(tail(forms), ma2, has_mm, in_mod, cons(f, acc), found)
            else:
                xae_t21a_chk_nested(f, maliases)
                return xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(f, acc), found)

# Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used.
# local
def xae_t21a_strip_macros_imports(forms, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        mi = xae_t21a_parse_macros_import(head(forms))
        return xae_t21a_strip_macros_imports(tail(forms), (acc if al_truthy(head(mi)) else cons(head(forms), acc)))

# Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules.
def xae_t21a_desugar_forms(forms):
    has_mm = xae_t21a_has_macros_mod_p(forms)
    out, found = xae_t21a_desugar_scope(forms, map_put({}, "macros", True), has_mm, None, None, None)
    if (al_truthy(found) and (not al_truthy(has_mm))):
        return xae_t21a_strip_macros_imports(out, None)
    else:
        return out

# Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype.
# local
def xae_t21a_base_target(ty, tpset, smap, depth: int):
    if (depth > 32):
        return None
    elif (symbolp(ty) and (not (ty is None))):
        s = xae_unbang_type_str(ty)
        if (s in tpset):
            return None
        elif (string_to_symbol(("__nt_base:" + s)) in smap):
            return s
        elif (not (xae_lookup_alias(s, smap) is None)):
            ar = xae_lookup_alias(s, smap)
            if (al_at(ar, 0) is None):
                return xae_t21a_base_target(al_at(ar, 1), {}, smap, al_wrap((depth + 1)))
            else:
                return None
        else:
            return None
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        hs = xae_unbang_type_str(head(ty))
        if (string_to_symbol(("__nt_base:" + hs)) in smap):
            return hs
        elif al_truthy(xae_t12_refine_p(ty, smap, tpset)):
            return xae_t21a_base_target(head(ty), tpset, smap, al_wrap((depth + 1)))
        elif (not (xae_lookup_alias(hs, smap) is None)):
            ar = xae_lookup_alias(hs, smap)
            return xae_t21a_base_target(al_at(ar, 1), xae_tparam_set(al_at(ar, 0), {}), smap, al_wrap((depth + 1)))
        else:
            return None
    else:
        return None

# Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`.
# local
def xae_t21a_cycle_slice(path: XaeStrList, target: str) -> XaeStrList:
    if (not pairp(path)):
        return [target]
    elif al_equal(head(path), target):
        return append(path, [target])
    else:
        return xae_t21a_cycle_slice(tail(path), target)

# True when `target` already appears in `path`.
# local
def xae_t21a_in_path_p(path: XaeStrList, target: str) -> bool:
    return (
        (True if al_equal(head(path), target) else xae_t21a_in_path_p(tail(path), target))
        if pairp(path)
        else None
    )

# Follow newtype base links from `nm`, raising message 16 on any cycle.
# local
def xae_t21a_check_one_cycle(nm: str, path: XaeStrList, smap) -> bool:
    rec = smap.get(string_to_symbol(("__nt_base:" + nm)))
    if (rec is None):
        return True
    else:
        tpset = xae_tparam_set(al_at(rec, 0), {})
        nxt = xae_t21a_base_target(al_at(rec, 1), tpset, smap, 0)
        if (nxt is None):
            return True
        elif al_truthy(xae_t21a_in_path_p(path, nxt)):
            return xae_raise(("newtype: cyclic newtype definition " + string_join(xae_t21a_cycle_slice(path, nxt), " -> ")))
        else:
            return xae_t21a_check_one_cycle(nxt, append(path, [nxt]), smap)

# True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
# type aliases of each base expanded as the compiler expands them before it collects newtype bases.
# local
def xae_t21a_base_affine_p(ty, tpset, smap, depth: int) -> bool:
    if (depth > 32):
        return None
    else:
        ex = xae_t21a_unwrap_nt(xae_t21a_ta_exp(ty, tpset, {}, None, smap, 0), tpset, smap)
        hd = (ex if (symbolp(ex) and (not (ex is None))) else (head(ex) if (pairp(ex) and symbolp(head(ex)) and (not (head(ex) is None))) else None))
        s = ("" if (hd is None) else string_downcase(str(hd)))
        if (hd is None):
            return None
        elif al_truthy(xae_sym_bang_p(hd)):
            return True
        elif (symbolp(ex) and (s in tpset)):
            return None
        elif (string_to_symbol(("__nt_base:" + s)) in smap):
            rec = smap.get(string_to_symbol(("__nt_base:" + s)))
            return xae_t21a_base_affine_p(al_at(rec, 1), xae_tparam_set(al_at(rec, 0), {}), smap, al_wrap((depth + 1)))
        else:
            return None

# The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
# shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
# local
def xae_t21a_unwrap_nt(ty, tpset, smap):
    if (pairp(ty) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "struct") and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None) and
        symbolp(head(tail(ty))) and
        (not (head(tail(ty)) is None))):
        s = string_downcase(str(head(tail(ty))))
        if ((string_to_symbol(("__nt_base:" + s)) in smap) and (not (s in tpset))):
            return head(tail(ty))
        else:
            return ty
    else:
        return ty

# Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
# (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
# body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
# `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
# local
def xae_t21a_ta_exp(ty, tpset, sub, inbody: bool, smap, depth: int):
    if (depth > 32):
        return ty
    elif (symbolp(ty) and (not (ty is None))):
        s = string_downcase(str(ty))
        ar = (None if ((s in sub) or (s in tpset)) else xae_lookup_alias(s, smap))
        if (s in sub):
            return sub.get(s)
        elif (s in tpset):
            return ty
        elif ((not (ar is None)) and (al_at(ar, 0) is None)):
            return xae_t21a_ta_exp(al_at(ar, 1), {}, {}, True, smap, al_wrap((depth + 1)))
        elif (al_truthy(inbody) and (ar is None) and al_equal(xae_lookup_tdecl_arity(s, smap), 0)):
            return [sym("struct"), ty]
        else:
            return ty
    elif (pairp(ty) and
        al_truthy(xae_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        hs = string_downcase(str(head(ty)))
        if (al_equal(hs, "struct") or al_equal(hs, "quote")):
            return ty
        else:
            ar = xae_lookup_alias(hs, smap)
            args = xae_t21a_ta_exp_list(tail(ty), tpset, sub, inbody, smap, depth, None)
            if ((not (ar is None)) and
                al_num_eq(xae_proper_list_len_loop(al_at(ar, 0), 0), xae_proper_list_len_loop(args, 0))):
                return xae_t21a_ta_exp(al_at(ar, 1), {}, xae_t15r_zip_map(al_at(ar, 0), args, {}), True, smap, al_wrap((depth + 1)))
            else:
                return cons(head(ty), args)
    else:
        return ty

# Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order.
# local
def xae_t21a_ta_exp_list(ts, tpset, sub, inbody: bool, smap, depth: int, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_t21a_ta_exp_list(tail(ts), tpset, sub, inbody, smap, depth, cons(xae_t21a_ta_exp(head(ts), tpset, sub, inbody, smap, al_wrap((depth + 1))), acc))

# Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks).
# local
def xae_t21a_erase_one(nm: str, smap):
    ek = string_to_symbol(("__nt_erased:" + nm))
    if (ek in smap):
        return smap
    else:
        rec = smap.get(string_to_symbol(("__nt_base:" + nm)))
        if (rec is None):
            return smap
        else:
            tpset = xae_tparam_set(al_at(rec, 0), {})
            base = al_at(rec, 1)
            nxt = xae_t21a_base_target(base, tpset, smap, 0)
            sm1 = (smap if (nxt is None) else xae_t21a_erase_one(nxt, smap))
            pt = xae_norm_type(base, tpset, sm1)
            aff = xae_t21a_base_affine_p(base, tpset, sm1, 0)
            return map_put(map_put(sm1, ek, pt), string_to_symbol(("__nt_affine:" + nm)), aff)

# Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`.
def xae_t21a_finalize_prescan(nt_names, smap):
    if (nt_names is None):
        return smap
    else:
        _chk = xae_t21a_check_cycles_all(nt_names, smap)
        return xae_t21a_erase_all(nt_names, smap)

# Helper running cycle detection over all prescanned newtype names.
# local
def xae_t21a_check_cycles_all(nms, smap) -> bool:
    if (not pairp(nms)):
        return True
    else:
        xae_t21a_check_one_cycle(head(nms), [head(nms)], smap)
        return xae_t21a_check_cycles_all(tail(nms), smap)

# Helper computing erased runtime descriptors for all prescanned newtype names.
# local
def xae_t21a_erase_all(nms, smap):
    if (not pairp(nms)):
        return smap
    else:
        return xae_t21a_erase_all(tail(nms), xae_t21a_erase_one(head(nms), smap))

# True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`.
def xae_t21a_sym_amp_p(x) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_bool((al_len(s) > 1)) and
                        (
                            al_bool(al_num_eq(al_at(s, 0), 38)) and
                            (al_bool((not al_equal(s, "&rest"))) and al_bool((not al_equal(s, "&open"))))
                        )
                    )
            )(string_downcase(str(x)))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`.
def xae_t21a_qual_nt_head_p(hd, smap) -> bool:
    return (
        (
            lambda s:
                (
                    al_bool((al_len(s) > 1)) and
                    al_bool((string_to_symbol(("__nt_erased:" + al_sub(s, 1, al_len(s)))) in smap))
                )
        )(string_downcase(str(hd)))
        if al_truthy(al_or(xae_sym_bang_p(hd), lambda: xae_t21a_sym_amp_p(hd)))
        else None
    )

# Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15.
def xae_t21a_erased_name(nm: str, smap) -> str:
    pt = smap.get(string_to_symbol(("__nt_erased:" + nm)))
    if al_equal(pt, 1):
        return "i64"
    elif al_equal(pt, 0):
        return "any"
    elif pairp(pt):
        if al_truthy(xae_or_pt_p(pt)):
            return "or"
        elif al_truthy(xae_opt_pt_p(pt)):
            return "?"
        else:
            return str(head(pt))
    elif stringp(pt):
        if al_truthy(xae_str_pfx_p(pt, "opt:")):
            return ("(? " + al_sub(pt, 4, al_len(pt)) + ")")
        elif al_truthy(xae_str_pfx_p(pt, "tup:")):
            return "tuple"
        elif al_truthy(xae_str_pfx_p(pt, "sym:")):
            return ("'" + al_sub(pt, 4, al_len(pt)))
        else:
            return pt
    else:
        return "any"

# Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base.
# local
def xae_t21a_raise_bad_qual(is_amp: bool, tail_2: str, smap):
    bn = xae_t21a_erased_name(tail_2, smap)
    if al_truthy(is_amp):
        return xae_raise(("Type error: &" + tail_2 + " is not a borrow type: newtype " + tail_2 + " erases to " + bn + ", which has no borrowed form"))
    else:
        return xae_raise(("Type error: !" + tail_2 + " is not a unique type: newtype " + tail_2 + " erases to " + bn + ", which has no unique form"))

# Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity.
def xae_t21a_validate_qual_sym(is_amp: bool, tail_2: str, smap, intarg) -> bool:
    if ((not al_truthy(is_amp)) and al_truthy(intarg)):
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    elif (al_truthy(is_amp) and al_truthy(intarg)):
        return xae_raise(("Type error: unknown type &" + tail_2))
    elif (not al_truthy(xae_t21a_qual_nt_ok_p(is_amp, tail_2, smap))):
        return xae_t21a_raise_bad_qual(is_amp, tail_2, smap)
    else:
        ar = xae_lookup_tdecl_arity(tail_2, smap)
        if ((not (ar is None)) and al_num_eq(ar, 0)):
            return True
        else:
            return xae_raise(("Type error: type " + tail_2 + " expects " + str(ar) + (" type argument, got 0" if al_num_eq(ar, 1) else " type arguments, got 0")))

# Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args.
def xae_t21a_validate_qual_app(is_amp: bool, tail_2: str, args, smap, tpset, effset, intarg) -> bool:
    if ((not al_truthy(is_amp)) and al_truthy(intarg)):
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    elif (al_truthy(is_amp) and al_truthy(intarg)):
        return xae_raise(("Type error: unknown parameterized type &" + tail_2))
    elif (not al_truthy(xae_t21a_qual_nt_ok_p(is_amp, tail_2, smap))):
        return xae_t21a_raise_bad_qual(is_amp, tail_2, smap)
    else:
        ar = xae_lookup_tdecl_arity(tail_2, smap)
        n = xae_proper_list_len_loop(args, 0)
        if ((ar is None) or (not al_num_eq(n, ar))):
            return xae_raise(("Type error: type " + tail_2 + " expects " + str(ar) + (" type argument, got " if al_num_eq(ar, 1) else " type arguments, got ") + str(n)))
        else:
            return xae_validate_targ_list_pos(
                args,
                xae_lookup_tdecl_params(tail_2, smap),
                None,
                tail_2,
                smap,
                tpset,
                effset
            )

# Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names.
def xae_t21a_mod_rw_qual_sym(texpr, tpset, env):
    s = str(texpr)
    low = string_downcase(s)
    n = al_len(s)
    if ((n <= 1) or (low in tpset)):
        return texpr
    else:
        pfx = al_sub(s, 0, 1)
        tail_2 = al_sub(s, 1, n)
        tlow = al_sub(low, 1, n)
        if (al_truthy(xae_type_fbip_base_p(tlow)) or
            al_equal(tlow, "record") or
            al_equal(tlow, "strbuf") or
            al_equal(tlow, "rest") or
            al_equal(tlow, "open") or
            al_equal(tlow, "pure") or
            al_truthy(xae_cap_name_valid_p(tlow))):
            return texpr
        else:
            rw = xae_mod_rw_sym(string_to_symbol(tail_2), tpset, True, env)
            if al_equal(string_downcase(str(rw)), tlow):
                return texpr
            else:
                return string_to_symbol((pfx + str(rw)))

# Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`.
def xae_t21a_extract_bind_lhs(lhs, smap):
    if symbolp(lhs):
        return lhs
    elif (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs)) and (tail(tail(lhs)) is None)):
        ty = head(tail(lhs))
        if ((symbolp(ty) and al_truthy(xae_t21a_qual_nt_head_p(ty, smap))) or
            (pairp(ty) and symbolp(head(ty)) and al_truthy(xae_t21a_qual_nt_head_p(head(ty), smap)))):
            return head(lhs)
        else:
            return xae_extract_bind_lhs(lhs)
    else:
        return None

# True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type.
def xae_t21a_bang_nt_ok_p(s: str, smap) -> bool:
    if (not (string_to_symbol(("__nt_erased:" + s)) in smap)):
        return None
    else:
        pt = smap.get(string_to_symbol(("__nt_erased:" + s)))
        return (
            al_or(
                xae_type_fbip_base_p(pt),
                lambda: (
                    True
                    if al_equal(pt, "strbuf")
                    else al_or(
                        xae_str_pfx_p(pt, "rec:"),
                        lambda: al_or(
                            xae_str_pfx_p(pt, "vecn:"),
                            lambda: al_or(
                                xae_str_pfx_p(pt, "i64vn:"),
                                lambda: al_or(
                                    xae_str_pfx_p(pt, "f64vn:"),
                                    lambda: al_or(
                                        xae_str_pfx_p(pt, "f32vn:"),
                                        lambda: al_or(xae_str_pfx_p(pt, "i32vn:"), lambda: xae_str_pfx_p(pt, "u8vn:"))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if stringp(pt)
            else None
        )

# True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
# is admissible for newtype `s`, matching the compiler's messages 14 and 15.
def xae_t21a_qual_nt_ok_p(is_amp: bool, s: str, smap) -> bool:
    return (
        (
            is_amp
            if al_truthy(is_amp)
            else al_bool((not (al_map_get_or(smap, string_to_symbol(("__nt_affine:" + s)), None) is None)))
        )
        if al_truthy(xae_t21a_bang_nt_ok_p(s, smap))
        else None
    )

# True when lowercase name `low` is a declared newtype in `smap`.
def xae_t21a_is_newtype_p(low: str, smap) -> bool:
    return al_bool((string_to_symbol(("__nt_erased:" + low)) in smap))

# Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
# (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
def xae_t21a_type_pat_test(low: str, val, smap) -> bool:
    pt = smap.get(string_to_symbol(("__nt_erased:" + low)))
    if (al_equal(pt, "bool") or al_equal(pt, "opt:bool")):
        return (al_eq(val, True) or al_bool((val is None)))
    else:
        return xae_type_ok_p(pt, val, smap)

# Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t21a_eval_nt_ok_p(args, lenv, genv, d: int):
    v, ng1 = xae_eval_nt_d(head(tail(args)), lenv, genv, d)
    return (xae_type_ok_p(head(args), v, xae_genv_structs(ng1)), ng1)

# Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers.
def xae_t21a_eval_newtype(args, genv):
    hinfo = xae_parse_type_hdr(head(args), "Struct error")
    nstr = al_at(hinfo, 0)
    _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv))
    ntparams = al_at(hinfo, 1)
    tparams = al_at(hinfo, 2)
    tpset = xae_tparam_set(tparams, {})
    sname = string_to_symbol(nstr)
    f0 = head(tail(args))
    field_sym = head(f0)
    fstr = string_downcase(str(field_sym))
    base = head(tail(head(tail(f0))))
    smap = xae_genv_structs(genv)
    smap0 = xae_smap_add_all_tparams(
        map_put(map_put(map_put(smap, string_to_symbol(("__typ_decl:" + nstr)), ntparams), string_to_symbol(("__typ_params:" + nstr)), tparams), string_to_symbol(("__stype:" + nstr)), True),
        tparams
    )
    raw_fields = [[field_sym, base]]
    _vbase = xae_strip_param_types(raw_fields, "newtype", smap0, tpset)
    base_pt = (
        smap0.get(string_to_symbol(("__nt_erased:" + nstr)))
        if (string_to_symbol(("__nt_erased:" + nstr)) in smap0)
        else xae_norm_type(base, tpset, smap0)
    )
    is_aff = al_map_get_or(smap0, string_to_symbol(("__nt_affine:" + nstr)), xae_t21a_base_affine_p(base, tpset, smap0, 0))
    freqs = xae_t12_field_reqs(raw_fields, [field_sym], smap0, tpset)
    fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset)
    fens = xae_t12_preds_for(base, smap0, tpset, sym("result"))
    tsc = xae_t12_tscope(tpset)
    mp = xae_split_mod_prefix(nstr)
    mksym = string_to_symbol((head(mp) + "make-" + tail(mp)))
    accsym = string_to_symbol((nstr + "-" + fstr))
    updsym = string_to_symbol((nstr + "-with-" + fstr))
    predsym = string_to_symbol((nstr + "-p"))
    _rm = xae_chk_reserved_name(mksym)
    _ra = xae_chk_reserved_name(accsym)
    _ru = xae_chk_reserved_name(updsym)
    _rp = xae_chk_reserved_name(predsym)
    g1 = xae_genv_with_structs(genv, smap0)
    g2 = xae_env_define_global(
        mksym,
        xae_make_clo_t(
            [field_sym],
            [field_sym],
            tsc,
            g1,
            str(mksym),
            freqs,
            None,
            None,
            xae_opt_pts([base_pt]),
            None
        ),
        g1
    )
    g3 = xae_env_define_global(
        accsym,
        xae_make_clo_t(
            [sym("__xa_sv")],
            [sym("__xa_sv")],
            tsc,
            g2,
            str(accsym),
            None,
            fens,
            None,
            xae_opt_pts([base_pt]),
            None
        ),
        g2
    )
    g4 = xae_env_define_global(
        updsym,
        xae_make_clo_t(
            [sym("__xa_sv"), sym("__xa_snv")],
            [sym("__xa_snv")],
            tsc,
            g3,
            str(updsym),
            (head(fupds) if pairp(fupds) else None),
            None,
            None,
            xae_opt_pts([base_pt, base_pt]),
            None
        ),
        g3
    )
    g5 = (
        g4
        if al_truthy(is_aff)
        else xae_env_define_global(
            predsym,
            xae_make_clo([sym("v")], [[sym("__xae_b_nt_ok_p"), base_pt, sym("v")]], None, g4, str(predsym)),
            g4
        )
    )
    return (sname, g5)

# Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
# newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
# local
def xae_t21a_helper_names(nm: str, smap):
    rec = smap.get(string_to_symbol(("__nt_base:" + nm)))
    if (rec is None):
        return None
    else:
        fstr = string_downcase(str(al_at(rec, 2)))
        mp = xae_split_mod_prefix(nm)
        tl = [(nm + "-" + fstr), (nm + "-with-" + fstr)]
        return cons(
            (head(mp) + "make-" + tail(mp)),
            (tl if al_truthy(smap.get(string_to_symbol(("__nt_affine:" + nm)))) else cons((nm + "-p"), tl))
        )

# Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`.
# local
def xae_t21a_helper_clash(h: str, nm: str):
    return xae_raise(("newtype: helper " + h + " of newtype " + nm + " collides with another definition of " + h + " in this unit"))

# Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
# of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
# local
def xae_t21a_helper_put(hs, nm: str, hm):
    if (not pairp(hs)):
        return hm
    elif (head(hs) in hm):
        return xae_t21a_helper_clash(head(hs), nm)
    else:
        return xae_t21a_helper_put(tail(hs), nm, map_put(hm, head(hs), nm))

# Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
# newtype is the duplicate type evaluation reports.
# local
def xae_t21a_helper_map(nms, smap, hm, seen):
    if (not pairp(nms)):
        return hm
    elif (head(nms) in seen):
        return xae_t21a_helper_map(tail(nms), smap, hm, seen)
    else:
        return xae_t21a_helper_map(tail(nms), smap, xae_t21a_helper_put(xae_t21a_helper_names(head(nms), smap), head(nms), hm), map_put(seen, head(nms), True))

# Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none.
# local
def xae_t21a_spec_name(spec) -> str:
    x = (head(spec) if pairp(spec) else spec)
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return ""

# Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`.
# local
def xae_t21a_field_names(s: str, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fnm = xae_t21a_spec_name(head(fields))
        return xae_t21a_field_names(s, tail(fields), (acc if al_equal(fnm, "") else cons((s + "-with-" + fnm), cons((s + "-" + fnm), acc))))

# Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`.
# local
def xae_t21a_variant_names(vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vn = xae_t21a_spec_name(v)
        return xae_t21a_variant_names(tail(vars), (
            acc
            if al_equal(vn, "")
            else xae_t21a_vfield_names(vn, (tail(v) if pairp(v) else None), cons((vn + "-p"), cons(vn, acc)))
        ))

# Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`.
# local
def xae_t21a_vfield_names(v: str, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fnm = xae_t21a_spec_name(head(fields))
        return xae_t21a_vfield_names(v, tail(fields), (acc if al_equal(fnm, "") else cons((v + "-" + fnm), acc)))

# Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
# `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
# accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
# parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
# local
def xae_t21a_decl_names(hn: str, f, smap):
    hdr = head(tail(f))
    h = xae_def_hdr_name(hdr)
    nm = ("" if (h is None) else string_downcase(str(h)))
    if (al_equal(nm, "") or (not (smap.get(string_to_symbol(("__nt_base:" + nm))) is None))):
        return None
    elif al_equal(hn, "data"):
        return reverse(xae_t21a_variant_names(tail(tail(f)), [(nm + "-p")]))
    else:
        mp = xae_split_mod_prefix(nm)
        tps = (xae_collect_sym_strs(tail(hdr), None) if pairp(hdr) else None)
        return reverse(xae_t21a_field_names(nm, xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, {}), smap), [(nm + "-p"), (head(mp) + "make-" + tail(mp))]))

# Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
# of a struct or ADT declaration.
# local
def xae_t21a_form_names(hn: str, f, smap):
    if (al_equal(hn, "def") or
        al_equal(hn, "def-") or
        al_equal(hn, "defun") or
        al_equal(hn, "defun-local")):
        nm = xae_def_hdr_name(head(tail(f)))
        if (nm is None):
            return None
        else:
            return [string_downcase(str(nm))]
    elif al_truthy(xae_t21a_carrier_p(f)):
        return None
    elif (al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")):
        return xae_t21a_decl_names(hn, f, smap)
    else:
        return None

# Raises when one of `names` is a generated helper of map `hm`.
# local
def xae_t21a_chk_names(names, hm) -> bool:
    if (not pairp(names)):
        return True
    elif (head(names) in hm):
        return xae_t21a_helper_clash(head(names), hm.get(head(names)))
    else:
        return xae_t21a_chk_names(tail(names), hm)

# Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`.
# local
def xae_t21a_chk_defs(forms, hm, smap) -> bool:
    if (not pairp(forms)):
        return True
    else:
        f = head(forms)
        hn = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))
            else ""
        )
        if (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
            return xae_t21a_chk_defs(cons(nth(2, f), tail(forms)), hm, smap)
        elif (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
            return xae_t21a_chk_defs(append(tail(f), tail(forms)), hm, smap)
        else:
            _c = xae_t21a_chk_names(xae_t21a_form_names(hn, f, smap), hm)
            return xae_t21a_chk_defs(tail(forms), hm, smap)

# Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
# a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
# name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
# checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
def xae_t21a_chk_helper_redefs(forms, smap) -> bool:
    nms = al_map_get_or(smap, sym("__nt_names"), None)
    hm = ({} if (nms is None) else xae_t21a_helper_map(reverse(nms), smap, {}, {}))
    _h = (True if (nms is None) else xae_t21a_chk_defs(forms, hm, smap))
    return xae_t21a_chk_externs(forms, hm, smap)

# Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
# definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
# helper (`hm`), or a public function of the embedded stdlib.
# local
def xae_t21a_chk_externs(forms, hm, smap) -> bool:
    ext = al_at(xae_t21a_top_names(forms, smap, [None, hm], None), 0)
    if (ext is None):
        return True
    else:
        return xae_t21a_chk_extern_hits(reverse(ext), al_at(xae_t21a_top_names(forms, smap, [None, hm], True), 1))

# Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
# binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
# local
def xae_t21a_top_names(forms, smap, acc, defs_p: bool):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))
            else ""
        )
        if (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
            return xae_t21a_top_names(cons(nth(2, f), tail(forms)), smap, acc, defs_p)
        elif (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
            return xae_t21a_top_names(append(tail(f), tail(forms)), smap, acc, defs_p)
        elif (al_equal(hn, "extern-c") and symbolp(head(tail(f))) and (not (head(tail(f)) is None))):
            return xae_t21a_top_names(tail(forms), smap, [cons(head(tail(f)), al_at(acc, 0)), al_at(acc, 1)], defs_p)
        elif (not al_truthy(defs_p)):
            return xae_t21a_top_names(tail(forms), smap, acc, defs_p)
        else:
            return xae_t21a_top_names(tail(forms), smap, [al_at(acc, 0), xae_t21a_put_names(xae_t21a_form_names(hn, f, smap), al_at(acc, 1))], defs_p)

# Adds each name of `names` to set `m`.
# local
def xae_t21a_put_names(names, m):
    if (not pairp(names)):
        return m
    else:
        return xae_t21a_put_names(tail(names), map_put(m, head(names), True))

# Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function.
# local
def xae_t21a_chk_extern_hits(exts, defs) -> bool:
    if (not pairp(exts)):
        return True
    elif al_truthy((
        lambda low:
            (True if (low in defs) else xae_t21a_std_fn_p(low))
    )(string_downcase(str(head(exts))))):
        return xae_raise(("FFI error: extern-c binding " + str(head(exts)) + " collides with a defined function"))
    else:
        return xae_t21a_chk_extern_hits(tail(exts), defs)

# True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
# defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
# local
def xae_t21a_std_fn_p(low: str) -> bool:
    return xae_t21a_str_in_p(low, [
        "pvec-empty",
        "pvecp",
        "pvec-len",
        "pvec-ref",
        "pvec-set",
        "pvec-push",
        "map-get-or",
        "get-or",
        "vec-get-or",
        "pvec-get-or",
        "list-head-or",
        "try-parse-lisp"
    ])

# Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
# helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
def xae_t21a_chk_extern_name(aname, smap) -> bool:
    if al_truthy(xae_t21a_helper_of_p(string_downcase(str(aname)), al_map_get_or(smap, sym("__nt_names"), None), smap)):
        return xae_raise(("FFI error: extern-c binding " + str(aname) + " collides with a defined function"))
    else:
        return True

# True when lowercase name `h` is a generated helper of one of the newtype names `nms`.
# local
def xae_t21a_helper_of_p(h: str, nms, smap) -> bool:
    return (
        al_or(
            xae_t21a_str_in_p(h, xae_t21a_helper_names(head(nms), smap)),
            lambda: xae_t21a_helper_of_p(h, tail(nms), smap)
        )
        if pairp(nms)
        else None
    )

# True when string `s` is an element of list `xs`.
# local
def xae_t21a_str_in_p(s: str, xs) -> bool:
    return ((True if al_equal(head(xs), s) else xae_t21a_str_in_p(s, tail(xs))) if pairp(xs) else None)

# Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source).
def xae_t21n_spec_pfx() -> str:
    return "__xae_b_nts:"

# Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand.
def xae_t21n_key_pfx() -> str:
    return "__xae_b_ntkey:"

# Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling.
def xae_t21n_norm(ty):
    if (symbolp(ty) and (not (ty is None))):
        return string_to_symbol(string_downcase(str(ty)))
    elif pairp(ty):
        return cons(xae_t21n_norm(head(ty)), xae_t21n_norm(tail(ty)))
    else:
        return ty

# True when normalized type `ty` mentions a declared newtype anywhere.
def xae_t21n_ment_p(ty, nts) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_bool((str(ty) in nts))
    elif pairp(ty):
        return al_or(xae_t21n_ment_p(head(ty), nts), lambda: xae_t21n_ment_p(tail(ty), nts))
    else:
        return None

# Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
# is recognized as that newtype.
def xae_t21n_unalias(ty, smap, d: int):
    if (d > 16):
        return ty
    elif (symbolp(ty) and (not (ty is None))):
        a = xae_lookup_alias(string_downcase(str(ty)), smap)
        if (vecp(a) and (not pairp(al_at(a, 0)))):
            return xae_t21n_unalias(al_at(a, 1), smap, al_wrap((d + 1)))
        else:
            return ty
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xae_proper_list_p(ty))):
        a = xae_lookup_alias(string_downcase(str(head(ty))), smap)
        if (vecp(a) and
            pairp(al_at(a, 0)) and
            al_num_eq(xae_proper_list_len_loop(al_at(a, 0), 0), xae_proper_list_len_loop(tail(ty), 0))):
            return xae_t21n_unalias(xae_t15_subst_many(al_at(a, 1), xae_t21n_zip(al_at(a, 0), tail(ty), {})), smap, al_wrap((d + 1)))
        else:
            return cons(head(ty), xae_t21n_unalias_list(tail(ty), smap, d, None))
    else:
        return ty

# Maps `xae-t21n-unalias` over a list of types.
def xae_t21n_unalias_list(xs, smap, d: int, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t21n_unalias_list(tail(xs), smap, d, cons(xae_t21n_unalias(head(xs), smap, d), acc))

# Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil.
def xae_t21n_ty(e, env, cx):
    ty = xae_t15_infer_raw_ty(e, env, al_at(cx, 0))
    if (ty is None):
        return None
    else:
        return xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(ty, al_at(cx, 4)), al_at(al_at(cx, 0), 0), 0))

# Static types of a list of expressions.
def xae_t21n_tys(es, env, cx, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_t21n_tys(tail(es), env, cx, cons(xae_t21n_ty(head(es), env, cx), acc))

# Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied).
def xae_t21n_decl_ty(texpr, cx):
    return xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(texpr, al_at(cx, 4)), al_at(al_at(cx, 0), 0), 0))

# Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
# generic newtype), or nil when `h` is no such helper.
def xae_t21n_helper_ty(h: str, args, env, ctx):
    smap = al_at(ctx, 0)
    mp = xae_split_mod_prefix(h)
    mk = (
        (head(mp) + al_sub(tail(mp), 5, al_len(tail(mp))))
        if al_truthy(xae_str_pfx_p(tail(mp), "make-"))
        else ""
    )
    if ((not al_equal(mk, "")) and (string_to_symbol(("__nt_base:" + mk)) in smap)):
        if pairp(al_at(smap.get(string_to_symbol(("__nt_base:" + mk))), 0)):
            return None
        else:
            return string_to_symbol(mk)
    else:
        return xae_t21n_with_ty(h, string_find(h, "-with-", 0), args, env, ctx)

# Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`.
def xae_t21n_with_ty(h: str, i: int, args, env, ctx):
    if (i < 0):
        return None
    else:
        smap = al_at(ctx, 0)
        n = al_sub(h, 0, i)
        nb = smap.get(string_to_symbol(("__nt_base:" + n)))
        if ((not (nb is None)) and
            al_equal(al_sub(h, al_wrap((i + 6)), al_len(h)), string_downcase(str(al_at(nb, 2))))):
            if pairp(al_at(nb, 0)):
                if pairp(args):
                    return xae_t15_infer_raw_ty(head(args), env, ctx)
                else:
                    return None
            else:
                return string_to_symbol(n)
        else:
            return xae_t21n_with_ty(h, string_find(h, "-with-", al_wrap((i + 1))), args, env, ctx)

# Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
# specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
def xae_t21n_rewrite(forms, smap):
    nl = al_map_get_or(smap, sym("__nt_names"), None)
    if (not (al_truthy(xae_has_trait_p(forms)) and (pairp(nl) or al_truthy(xae_t21n_need_p(forms))))):
        return [forms, None]
    else:
        t15 = xae_t15_collect_prog_ctx(forms, smap)
        heads = xae_t21n_name_set(nl, (map_put({}, "?", True) if al_truthy(xae_t21n_opt_impls_p(forms)) else {}))
        cx = [
            t15,
            heads,
            xae_t21n_gens(al_at(t15, 4), map_keys(al_at(t15, 4)), {}),
            xae_t21n_bimpls(forms, {}),
            {},
            {},
            None
        ]
        out = xae_t21n_top_forms(forms, cx, None)
        dfl = xae_t21n_dflts(forms, cx, {})
        roots = xae_t21n_scan([out, xae_t21n_map_vals(dfl, map_keys(dfl), None)], {})
        specs = xae_t21n_specs(roots, 1, cx, {}, None)
        return [append(specs, out), (None if al_num_eq(al_len(dfl), 0) else dfl)]

# True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
# the compiler checks abstractly) or a definition with a generic header.
def xae_t21n_need_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    elif al_truthy((
        lambda f:
            (
                al_or(
                    (xae_t15_impl_par_form_p(tail(f)) if al_equal(xae_top_head(f), "impl") else None),
                    lambda: (
                        (pairp(tail(f)) and (pairp(head(tail(f))) and pairp(tail(head(tail(f))))))
                        if al_truthy(xae_impl_def_head_p(head(f)))
                        else None
                    )
                )
                if pairp(f)
                else None
            )
    )(xae_unwrap_mod_top(head(forms)))):
        return True
    else:
        return xae_t21n_need_p(tail(forms))

# True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
# dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
def xae_t21n_opt_impls_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    elif al_truthy((
        lambda f:
            (
                lambda args:
                    (
                        lambda hdr:
                            (
                                lambda tg:
                                    (
                                        pairp(tg) and
                                        (symbolp(head(tg)) and (al_bool((not (head(tg) is None))) and al_equal(str(head(tg)), "?")))
                                    )
                            )((head(tail(hdr)) if (pairp(hdr) and pairp(tail(hdr)) and (tail(tail(hdr)) is None)) else None))
                    )((
                            head(tail(args))
                            if (al_equal(xae_top_head(f), "impl") and al_truthy(xae_t15_impl_par_form_p(args)))
                            else None
                        ))
            )((tail(f) if pairp(f) else None))
    )(xae_unwrap_mod_top(head(forms)))):
        return True
    else:
        return xae_t21n_opt_impls_p(tail(forms))

# Set of declared newtype names.
def xae_t21n_name_set(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xae_t21n_name_set(tail(xs), map_put(acc, head(xs), True))

# Values of map `m` for keys `ks`.
def xae_t21n_map_vals(m, ks, acc):
    if (not pairp(ks)):
        return acc
    else:
        return xae_t21n_map_vals(m, tail(ks), cons(m.get(head(ks)), acc))

# Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name.
def xae_t21n_gens(fsigs, ks, acc):
    if (not pairp(ks)):
        return acc
    else:
        sig = fsigs.get(head(ks))
        return xae_t21n_gens(fsigs, tail(ks), (
            map_put(acc, head(ks), sig)
            if (pairp(al_at(sig, 1)) and (pairp(al_at(sig, 6)) or pairp(al_at(sig, 4))))
            else acc
        ))

# Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
def xae_t21n_cs_tps(cs, acc):
    if (not pairp(cs)):
        return reverse(acc)
    elif (symbolp(head(cs)) and
        (not (head(cs) is None)) and
        al_equal(string_downcase(str(head(cs))), ":where")):
        return reverse(acc)
    elif (symbolp(head(cs)) and (not (head(cs) is None))):
        return xae_t21n_cs_tps(tail(cs), cons(string_downcase(str(head(cs))), acc))
    elif (pairp(head(cs)) and symbolp(head(head(cs))) and (not (head(head(cs)) is None))):
        return xae_t21n_cs_tps(tail(cs), cons(string_downcase(str(head(head(cs)))), acc))
    else:
        return xae_t21n_cs_tps(tail(cs), acc)

# Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
# `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
def xae_t21n_bimpls(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = xae_unwrap_mod_top(head(forms))
        args = (tail(f) if pairp(f) else None)
        hdr = (
            head(tail(args))
            if (al_equal(xae_top_head(f), "impl") and al_truthy(xae_t15_impl_par_form_p(args)))
            else None
        )
        tg = (head(tail(hdr)) if (pairp(hdr) and pairp(tail(hdr)) and (tail(tail(hdr)) is None)) else None)
        return xae_t21n_bimpls(tail(forms), (
            map_put(acc, (string_downcase(str(head(hdr))) + "|" + string_downcase(str(head(tg)))), [
                xae_t21n_cs_tps(head(args), None),
                [tg],
                tail(tail(args)),
                xae_mod_cs_tp_set(head(args), {}),
                head(args)
            ])
            if (pairp(hdr) and
                symbolp(head(hdr)) and
                (not (head(hdr) is None)) and
                pairp(tg) and
                symbolp(head(tg)) and
                (not (head(tg) is None)))
            else acc
        ))

# Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is.
def xae_t21n_top_forms(forms, cx, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        return xae_t21n_top_forms(tail(forms), cx, cons(xae_t21n_top(head(forms), cx), acc))

# Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
# methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
def xae_t21n_top(f, cx):
    h = xae_top_head(f)
    if al_truthy(xae_impl_def_head_p((head(f) if pairp(f) else None))):
        return xae_t21n_def(f, cx)
    elif (al_equal(h, "impl") and al_truthy(xae_proper_list_p(f)) and pairp(tail(f))):
        if al_truthy(xae_t15_impl_par_form_p(tail(f))):
            return cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(nth(2, f), xae_t21n_items(tail(tail(tail(f))), xae_t21n_impl_cx(f, cx), None))
                )
            )
        else:
            return cons(head(f), cons(head(tail(f)), xae_t21n_items(tail(tail(f)), cx, None)))
    elif (al_equal(h, "__xa_mod_top") and
        al_truthy(xae_proper_list_p(f)) and
        al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
        return [head(f), head(tail(f)), xae_t21n_top(nth(2, f), cx)]
    elif (al_equal(h, "struct") or
        al_equal(h, "defstruct") or
        al_equal(h, "data") or
        al_equal(h, "type") or
        al_equal(h, "trait") or
        al_equal(h, "export") or
        al_equal(h, "extern-c") or
        al_equal(h, "export-c") or
        al_equal(h, "law") or
        al_equal(h, "bidi-law") or
        al_equal(h, "verify-theorem") or
        al_truthy(xae_str_pfx_p(h, "__xa_"))):
        return f
    else:
        return xae_t21n_ex(f, {}, cx)

# Rewrites the method definitions among an impl's items (associated-type bindings are kept).
def xae_t21n_items(items, cx, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        it = head(items)
        return xae_t21n_items(tail(items), cx, cons(
            (xae_t21n_def(it, cx) if (pairp(it) and al_truthy(xae_impl_def_head_p(head(it)))) else it),
            acc
        ))

# Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
# parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
# abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
def xae_t21n_def(f, cx0):
    if (not (al_truthy(xae_proper_list_p(f)) and (xae_proper_list_len_loop(f, 0) >= 3))):
        return f
    else:
        cx = [
            al_at(cx0, 0),
            al_at(cx0, 1),
            al_at(cx0, 2),
            al_at(cx0, 3),
            al_at(cx0, 4),
            (xae_t21n_open_tvs(tail(head(tail(f))), {}) if pairp(head(tail(f))) else {}),
            xae_t21n_def_abs(head(tail(f)), cx0)
        ]
        ps = nth(2, f)
        env = xae_t21n_param_env(ps, {}, cx)
        after = tail(tail(tail(f)))
        return cons(
            head(f),
            cons(
                head(tail(f)),
                cons(
                    ps,
                    (
                        cons(head(after), cons(head(tail(after)), xae_t21n_exs(tail(tail(after)), env, cx, None)))
                        if (al_truthy(xae_return_arrow_p(after)) and pairp(tail(after)))
                        else xae_t21n_exs(after, env, cx, None)
                    )
                )
            )
        )

# Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
# concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
# context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
def xae_t21n_def_abs(hdr, cx):
    a = al_at(cx, 6)
    if (al_len(al_at(cx, 4)) > 0):
        return None
    elif pairp(hdr):
        if (symbolp(head(hdr)) and
            (not (head(hdr) is None)) and
            al_num_eq(al_len(xae_t21n_open_tvs(tail(hdr), {})), 0)):
            return xae_t21n_abs_ctx(string_downcase(str(head(hdr))), tail(hdr), cx)
        else:
            return None
    elif ((not (a is None)) and symbolp(hdr) and (not (hdr is None))):
        return [
            (al_at(a, 0) + xae_xat_sanitize(xae_base_name(string_downcase(str(hdr))))),
            al_at(a, 1),
            al_at(a, 2),
            al_at(a, 3)
        ]
    else:
        return None

# Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
# abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
def xae_t21n_impl_cx(f, cx):
    hdr = nth(2, f)
    tg = (head(tail(hdr)) if (pairp(hdr) and pairp(tail(hdr)) and (tail(tail(hdr)) is None)) else None)
    pfx = (
        ("__xat_bimpl_" + xae_xat_sanitize(string_downcase(str(head(hdr)))) + "_" + xae_xat_sanitize(string_downcase(str(head(tg)))) + "_")
        if (pairp(hdr) and
            symbolp(head(hdr)) and
            (not (head(hdr) is None)) and
            pairp(tg) and
            symbolp(head(tg)) and
            (not (head(tg) is None)))
        else None
    )
    return [
        al_at(cx, 0),
        al_at(cx, 1),
        al_at(cx, 2),
        al_at(cx, 3),
        al_at(cx, 4),
        al_at(cx, 5),
        (None if (pfx is None) else xae_t21n_abs_ctx(pfx, head(tail(f)), cx))
    ]

# Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
# type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
# `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
# each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
def xae_t21n_abs_ctx(name: str, xs, cx):
    bs, ws = xae_t21n_abs_tps(xs, {})
    bs2, fs, eqs = xae_t21n_abs_where(ws, bs, None, {})
    return [name, xae_t21n_abs_close(map_keys(bs2), bs2, cx, {}), xae_t21n_fact_close(fs, cx, None), eqs]

# Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`.
def xae_t21n_abs_tps(xs, bs):
    if (not pairp(xs)):
        return (bs, None)
    elif (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(string_downcase(str(head(xs))), ":where")):
        return (bs, tail(xs))
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and (not al_truthy(xae_sym_bang_p(head(xs))))):
        v = string_downcase(str(head(xs)))
        return xae_t21n_abs_tps(tail(xs), map_put(bs, v, al_map_get_or(bs, v, None)))
    elif (pairp(head(xs)) and symbolp(head(head(xs))) and (not (head(head(xs)) is None))):
        v = string_downcase(str(head(head(xs))))
        return xae_t21n_abs_tps(tail(xs), map_put(bs, v, append(xae_t21n_tr_names(tail(head(xs)), None), al_map_get_or(bs, v, None))))
    else:
        return xae_t21n_abs_tps(tail(xs), bs)

# Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
# unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
def xae_t21n_abs_where(ws, bs, fs, eqs):
    if (not pairp(ws)):
        return (bs, fs, eqs)
    else:
        w = head(ws)
        is_eq = (
            (
                (
                    al_bool(al_num_eq(xae_proper_list_len_loop(w, 0), 3)) and
                    (symbolp(head(w)) and (al_bool((not (head(w) is None))) and al_equal(str(head(w)), "=")))
                )
                if al_truthy(xae_proper_list_p(w))
                else None
            )
            if pairp(w)
            else None
        )
        ta = (
            xae_t18b_strip_eff_args(tail(w))
            if ((not al_truthy(is_eq)) and
                pairp(w) and
                al_truthy(xae_proper_list_p(w)) and
                symbolp(head(w)) and
                (not (head(w) is None)))
            else None
        )
        tn = (xae_t21n_tr_name(head(w)) if (pairp(ta) and (tail(ta) is None)) else "")
        ty = (None if al_equal(tn, "") else xae_t21n_norm(head(ta)))
        if al_truthy(is_eq):
            lhs = xae_t21n_norm(head(tail(w)))
            rhs = xae_t21n_norm(nth(2, w))
            return xae_t21n_abs_where(tail(ws), bs, fs, map_put(eqs, string_downcase(xae_format_sexp(lhs)), rhs))
        elif al_equal(tn, ""):
            return xae_t21n_abs_where(tail(ws), bs, fs, eqs)
        elif (symbolp(ty) and (not (ty is None)) and (str(ty) in bs)):
            return xae_t21n_abs_where(tail(ws), map_put(bs, str(ty), cons(tn, bs.get(str(ty)))), fs, eqs)
        else:
            return xae_t21n_abs_where(tail(ws), bs, cons(cons(tn, ty), fs), eqs)

# Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
# entry.
def xae_t21n_tr_name(x) -> str:
    if stringp(x):
        if al_truthy(xae_str_pfx_p(x, "!")):
            return ""
        else:
            return x
    elif (symbolp(x) and (not (x is None)) and (not al_truthy(xae_sym_bang_p(x)))):
        return string_downcase(str(x))
    else:
        return ""

# Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`.
def xae_t21n_tr_names(trs, acc):
    if (not pairp(trs)):
        return acc
    elif al_equal(xae_t21n_tr_name(head(trs)), ""):
        return xae_t21n_tr_names(tail(trs), acc)
    else:
        return xae_t21n_tr_names(tail(trs), cons(xae_t21n_tr_name(head(trs)), acc))

# Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure).
def xae_t21n_abs_close(ks, bs, cx, acc):
    if (not pairp(ks)):
        return acc
    else:
        return xae_t21n_abs_close(tail(ks), bs, cx, map_put(acc, head(ks), xae_t21n_tr_closure(bs.get(head(ks)), cx, None)))

# Every trait of `trs` and every supertrait of each, onto `acc`.
def xae_t21n_tr_closure(trs, cx, acc):
    if (not pairp(trs)):
        return acc
    else:
        return xae_t21n_tr_closure(tail(trs), cx, cons(head(trs), append(xae_t21n_all_sups(head(trs), cx), acc)))

# `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait.
def xae_t21n_fact_close(fs, cx, acc):
    if (not pairp(fs)):
        return acc
    else:
        return xae_t21n_fact_close(tail(fs), cx, xae_t21n_fact_keys(xae_t21n_tr_closure([head(head(fs))], cx, None), tail(head(fs)), acc))

# `trait|type` key of each trait of `trs` at type `ty`, onto `acc`.
def xae_t21n_fact_keys(trs, ty, acc):
    if (not pairp(trs)):
        return acc
    else:
        return xae_t21n_fact_keys(tail(trs), ty, cons(xae_t21n_fact_key(head(trs), ty), acc))

# Key of constraint `(tn ty)` among an abstract context's facts.
def xae_t21n_fact_key(tn: str, ty) -> str:
    return (tn + "|" + string_downcase(xae_format_sexp(ty)))

# Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
# of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
# generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
# static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
def xae_t21n_open_tvs(xs, acc):
    if (not pairp(xs)):
        return acc
    elif (not (symbolp(head(xs)) and (not (head(xs) is None)))):
        return {}
    elif al_equal(string_downcase(str(head(xs))), ":where"):
        return {}
    elif al_truthy(xae_sym_bang_p(head(xs))):
        return xae_t21n_open_tvs(tail(xs), acc)
    else:
        return xae_t21n_open_tvs(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))

# Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil.
def xae_t21n_param_env(ps, env, cx):
    if (symbolp(ps) and (not (ps is None))):
        return map_put(env, string_downcase(str(ps)), None)
    elif (not pairp(ps)):
        return env
    else:
        p = head(ps)
        return xae_t21n_param_env(tail(ps), (map_put(env, string_downcase(str(head(p))), (xae_t21n_decl_ty(head(tail(p)), cx) if pairp(tail(p)) else None)) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (map_put(env, string_downcase(str(p)), None) if (symbolp(p) and (not (p is None)) and (not al_truthy(xae_rest_marker_p(p)))) else env)), cx)

# Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`).
def xae_t21n_values_tys(pty):
    if (pty is None):
        return None
    elif (pairp(pty) and
        al_truthy(xae_proper_list_p(pty)) and
        symbolp(head(pty)) and
        al_equal(string_downcase(str(head(pty))), "values")):
        return tail(pty)
    else:
        return [pty]

# Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`.
def xae_t21n_bind_env(ps, ptys, env, cx):
    if (symbolp(ps) and (not (ps is None))):
        return map_put(env, string_downcase(str(ps)), (head(ptys) if pairp(ptys) else None))
    elif (not pairp(ps)):
        return env
    else:
        p = head(ps)
        pty = (head(ptys) if pairp(ptys) else None)
        return xae_t21n_bind_env(tail(ps), (tail(ptys) if pairp(ptys) else None), (map_put(env, string_downcase(str(head(p))), (xae_t21n_decl_ty(head(tail(p)), cx) if pairp(tail(p)) else pty)) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (map_put(env, string_downcase(str(p)), pty) if (symbolp(p) and (not (p is None)) and (not al_truthy(xae_rest_marker_p(p)))) else env)), cx)

# Rewrites one expression (see T21A.6).
def xae_t21n_ex(e, env, cx):
    if (not (pairp(e) and al_truthy(xae_proper_list_p(e)))):
        return e
    elif (symbolp(head(e)) and (not (head(e) is None))):
        return xae_t21n_form(string_downcase(str(head(e))), e, tail(e), env, cx)
    else:
        return xae_t21n_exs(e, env, cx, None)

# Rewrites every expression of a list in order.
def xae_t21n_exs(es, env, cx, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_t21n_exs(tail(es), env, cx, cons(xae_t21n_ex(head(es), env, cx), acc))

# Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
# constrained generic call may be resolved, and every other form has its operands rewritten.
def xae_t21n_form(h: str, e, args, env, cx):
    if (al_equal(h, "quote") or al_equal(h, "quasiquote") or al_equal(h, "__xa_vec_lit")):
        return e
    elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
        if pairp(args):
            nb, env2 = xae_t21n_let_bnds(head(args), env, env, al_equal(h, "let*"), cx, None)
            return cons(head(e), cons(nb, xae_t21n_exs(tail(args), env2, cx, None)))
        else:
            return e
    elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
        if (pairp(args) and pairp(tail(args))):
            ptys = xae_t21n_values_tys(xae_t21n_ty(head(tail(args)), env, cx))
            env2 = xae_t21n_bind_env(head(args), ptys, env, cx)
            return cons(
                head(e),
                cons(
                    head(args),
                    cons(xae_t21n_ex(head(tail(args)), env, cx), xae_t21n_exs(tail(tail(args)), env2, cx, None))
                )
            )
        else:
            return e
    elif al_equal(h, "lambda"):
        if pairp(args):
            env2 = xae_t21n_param_env(head(args), env, cx)
            after = tail(args)
            return cons(
                head(e),
                cons(
                    head(args),
                    (
                        cons(head(after), cons(head(tail(after)), xae_t21n_exs(tail(tail(after)), env2, cx, None)))
                        if (al_truthy(xae_return_arrow_p(after)) and pairp(tail(after)))
                        else xae_t21n_exs(after, env2, cx, None)
                    )
                )
            )
        else:
            return e
    elif al_equal(h, "match"):
        if pairp(args):
            return cons(
                head(e),
                cons(
                    xae_t21n_ex(head(args), env, cx),
                    xae_t21n_cls(tail(args), env, cx, sym("pat"), xae_t21n_ty(head(args), env, cx), None)
                )
            )
        else:
            return e
    elif al_equal(h, "recv-match"):
        return cons(head(e), xae_t21n_cls(args, env, cx, sym("pat"), None, None))
    elif al_equal(h, "case"):
        if pairp(args):
            return cons(
                head(e),
                cons(xae_t21n_ex(head(args), env, cx), xae_t21n_cls(tail(args), env, cx, sym("key"), None, None))
            )
        else:
            return e
    elif al_equal(h, "cond"):
        return cons(head(e), xae_t21n_cls(args, env, cx, sym("cond"), None, None))
    elif (al_equal(h, "if-some") or al_equal(h, "when-some")):
        return xae_t21n_some(e, args, env, cx)
    elif (al_equal(h, "if-match") or al_equal(h, "when-match")):
        if (pairp(args) and pairp(tail(args))):
            env2 = xae_t21n_pat_env(head(args), xae_t21n_ty(head(tail(args)), env, cx), env, cx)
            return cons(
                head(e),
                cons(
                    head(args),
                    cons(
                        xae_t21n_ex(head(tail(args)), env, cx),
                        (
                            cons(xae_t21n_ex(nth(2, args), env2, cx), xae_t21n_exs(tail(tail(tail(args))), env, cx, None))
                            if (al_equal(h, "if-match") and pairp(tail(tail(args))))
                            else xae_t21n_exs(tail(tail(args)), env2, cx, None)
                        )
                    )
                )
            )
        else:
            return e
    elif al_equal(h, "->>"):
        if pairp(args):
            return cons(
                head(e),
                cons(
                    xae_t21n_ex(head(args), env, cx),
                    xae_t21n_steps(tail(args), xae_t21n_ty(head(args), env, cx), env, cx, None)
                )
            )
        else:
            return e
    elif al_equal(h, "pack-dyn"):
        return xae_t21n_pack(e, args, env, cx)
    elif (h in env):
        return cons(head(e), xae_t21n_exs(args, env, cx, None))
    elif al_truthy(xae_t21n_sp_method_p(h, cx)):
        return xae_t21n_tcall(e, args, env, cx)
    elif (h in al_at(cx, 2)):
        return xae_t21n_gcall(h, e, args, env, cx)
    else:
        return cons(head(e), xae_t21n_exs(args, env, cx, None))

# Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
# type and an untyped one the static type of its (unrewritten) initializer.
def xae_t21n_let_bnds(bnds, outer, cur, is_star: bool, cx, acc):
    if (not pairp(bnds)):
        return (reverse(acc), cur)
    else:
        b = head(bnds)
        renv = (cur if al_truthy(is_star) else outer)
        if (pairp(b) and
            pairp(tail(b)) and
            pairp(head(b)) and
            symbolp(head(head(b))) and
            (not (head(head(b)) is None))):
            return xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(str(head(head(b)))), (xae_t21n_decl_ty(head(tail(head(b))), cx) if pairp(tail(head(b))) else None)), is_star, cx, cons(cons(head(b), xae_t21n_exs(tail(b), renv, cx, None)), acc))
        elif (pairp(b) and pairp(tail(b)) and symbolp(head(b)) and (not (head(b) is None))):
            return xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(str(head(b))), xae_t21n_ty(head(tail(b)), renv, cx)), is_star, cx, cons(cons(head(b), xae_t21n_exs(tail(b), renv, cx, None)), acc))
        elif (pairp(b) and symbolp(head(b)) and (not (head(b) is None))):
            return xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(str(head(b))), None), is_star, cx, cons(b, acc))
        elif (symbolp(b) and (not (b is None))):
            return xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(str(b)), None), is_star, cx, cons(b, acc))
        else:
            return xae_t21n_let_bnds(tail(bnds), outer, cur, is_star, cx, cons(b, acc))

# Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`.
# local
def xae_t21n_norm_env(ks, env0, env1, cx, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        v = env1.get(k)
        return xae_t21n_norm_env(tail(ks), env0, env1, cx, (
            map_put(acc, k, xae_t21n_decl_ty(v, cx))
            if ((not (v is None)) and (not ((k in env0) and al_equal(env0.get(k), v))))
            else acc
        ))

# Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`.
# local
def xae_t21n_pat_env(pat, scr_ty, env, cx):
    env1 = xae_t15_bind_pat_env(pat, scr_ty, env, al_at(cx, 0))
    return xae_t21n_norm_env(map_keys(env1), env, env1, cx, env1)

# Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
# (`'cond`: every element rewritten) clauses.
def xae_t21n_cls(cls, env, cx, mode: str, scr_ty, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_t21n_cls(tail(cls), env, cx, mode, scr_ty, cons(
            (cl if (not pairp(cl)) else (xae_t21n_exs(cl, env, cx, None) if al_eq(mode, sym("cond")) else (cons(head(cl), xae_t21n_exs(tail(cl), env, cx, None)) if al_eq(mode, sym("key")) else cons(head(cl), xae_t21n_exs(tail(cl), xae_t21n_pat_env(head(cl), scr_ty, env, cx), cx, None))))),
            acc
        ))

# Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially.
def xae_t21n_some(e, args, env, cx):
    if (not (pairp(args) and pairp(head(args)))):
        return cons(head(e), xae_t21n_exs(args, env, cx, None))
    else:
        spec = head(args)
        single = (
            (symbolp(head(spec)) and al_bool((not (head(spec) is None)))) or
            (
                pairp(head(spec)) and
                (
                    symbolp(head(head(spec))) and
                    (
                        pairp(tail(head(spec))) and
                        (
                            al_bool((tail(tail(head(spec))) is None)) and
                            (pairp(tail(spec)) and al_bool((tail(tail(spec)) is None)))
                        )
                    )
                )
            )
        )
        bs = ([spec] if al_truthy(single) else spec)
        nbs, env2 = xae_t21n_some_bnds(bs, env, cx, None)
        nspec = (head(nbs) if al_truthy(single) else nbs)
        if (al_equal(string_downcase(str(head(e))), "if-some") and pairp(tail(args))):
            return cons(
                head(e),
                cons(
                    nspec,
                    cons(xae_t21n_ex(head(tail(args)), env2, cx), xae_t21n_exs(tail(tail(args)), env, cx, None))
                )
            )
        else:
            return cons(head(e), cons(nspec, xae_t21n_exs(tail(args), env2, cx, None)))

# Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types.
def xae_t21n_some_bnds(bs, env, cx, acc):
    if (not pairp(bs)):
        return (reverse(acc), env)
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t21n_some_bnds(tail(bs), env, cx, cons(b, acc))
        else:
            lhs = head(b)
            rhs = head(tail(b))
            nrhs = xae_t21n_exs(tail(b), env, cx, None)
            env2 = (map_put(env, string_downcase(str(head(lhs))), xae_t21n_decl_ty(head(tail(lhs)), cx)) if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None)) and pairp(tail(lhs))) else ((
                lambda rty:
                    (
                        lambda uty:
                            map_put(env, string_downcase(str(lhs)), (None if (uty is None) else xae_t21n_decl_ty(uty, cx)))
                    )(xae_t15_unwrap_opt_ty(rty, al_at(al_at(cx, 0), 0), 0))
            )(xae_t21n_ty(rhs, env, cx)) if (symbolp(lhs) and (not (lhs is None))) else env))
            return xae_t21n_some_bnds(tail(bs), env2, cx, cons(cons(lhs, nrhs), acc))

# True when `h` names a method of a declared single-parameter trait.
def xae_t21n_sp_method_p(h: str, cx) -> bool:
    t15 = al_at(cx, 0)
    msig = (al_at(t15, 3)).get(h)
    tr = (None if (msig is None) else (al_at(t15, 1)).get(al_at(msig, 0)))
    return (
        al_bool((not (tr is None))) and
        (pairp(al_at(tr, 1)) and al_bool((tail(al_at(tr, 1)) is None)))
    )

# Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1.
def xae_t21n_self_idx(ptys, tp: str, i: int) -> int:
    if (not pairp(ptys)):
        return -1
    elif (symbolp(head(ptys)) and
        (not (head(ptys) is None)) and
        al_equal(string_downcase(str(head(ptys))), tp)):
        return i
    else:
        return xae_t21n_self_idx(tail(ptys), tp, al_wrap((i + 1)))

# Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
# parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
def xae_t21n_tcall(e, args, env, cx):
    t15 = al_at(cx, 0)
    msig = (al_at(t15, 3)).get(string_downcase(str(head(e))))
    tnm = al_at(msig, 0)
    tp = string_downcase(str(head(al_at((al_at(t15, 1)).get(tnm), 1))))
    ptys = al_at(msig, 2)
    sargs = xae_t21n_exs(args, env, cx, None)
    si = xae_t21n_self_idx(ptys, tp, 0)
    if ((si < 0) or
        (not al_num_eq(xae_proper_list_len_loop(args, 0), xae_proper_list_len_loop(ptys, 0)))):
        return cons(head(e), sargs)
    else:
        hit = xae_t21n_disp(tnm, al_at(msig, 1), xae_t21n_ty(nth(si, args), env, cx), cx)
        return cons((head(e) if (hit is None) else hit), sargs)

# True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`.
def xae_t21n_conc_impl_p(tnm: str, k: str, entries) -> bool:
    if (not pairp(entries)):
        return None
    elif (al_equal(al_at(head(entries), 0), k) and (not al_truthy(al_at(head(entries), 2)))):
        return True
    else:
        return xae_t21n_conc_impl_p(tnm, k, tail(entries))

# Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
# is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
# whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
# receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
# structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
# since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
# does (xae-t21n-chk-entail).
def xae_t21n_disp(tnm: str, m: str, d, cx):
    _ab = (xae_t21n_chk_entail(tnm, d, cx) if al_truthy(xae_t21n_abs_ment_p(d, cx)) else True)
    if (symbolp(d) and (not (d is None)) and (str(d) in al_at(cx, 1))):
        if al_truthy(xae_t21n_conc_impl_p(tnm, str(d), al_map_get_or(al_at(al_at(cx, 0), 2), tnm, None))):
            return xae_impl_fn_sym(tnm, str(d), m)
        else:
            return xae_raise(("Type error: type " + str(d) + " does not implement trait " + tnm + " (calling trait method " + m + ")"))
    elif (pairp(d) and symbolp(head(d)) and (not (head(d) is None))):
        hn = str(head(d))
        bi = (al_at(cx, 3)).get((tnm + "|" + hn))
        _ck = (xae_t21n_chk_call(tnm, d, cx) if al_truthy(xae_t21n_chk_p(d, tnm, cx)) else True)
        if (bi is None):
            return None
        else:
            ok, b = xae_t21n_tg_bind(bi, d, cx)
            bl = xae_t21n_binds_list(al_at(bi, 0), b, None)
            if ((not al_truthy(ok)) or (bl is None)):
                return None
            elif ((al_truthy(xae_t21n_ment_p(bl, al_at(cx, 1))) or (hn in al_at(cx, 1))) and
                (not (xae_t21n_bdef(bi, tnm, m, cx) is None))):
                return string_to_symbol(xae_t21n_spec_name("b", (tnm + " " + hn + " " + m), bl))
            elif (hn in al_at(cx, 1)):
                return xae_impl_fn_sym(tnm, hn, m)
            else:
                return None
    else:
        return None

# True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
# (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
# nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
# dispatches through its vtable).
def xae_t21n_chk_p(d, tn: str, cx) -> bool:
    return (
        (
            (
                al_bool((not (pairp(d) and al_eq(head(d), sym("dyn")))))
                if al_truthy(xae_t21n_known_ty_p(d, tn, cx))
                else None
            )
            if al_truthy(al_or(xae_t21n_ment_p(d, al_at(cx, 1)), lambda: xae_t21n_open_p(d, al_at(cx, 5))))
            else None
        )
        if (not (d is None))
        else None
    )

# True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
# application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
# `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
# its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
# Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
# left to run-time dispatch.
def xae_t21n_known_ty_p(ty, tn: str, cx) -> bool:
    if pairp(ty):
        return ((xae_proper_list_p(ty) if (not (head(ty) is None)) else None) if symbolp(head(ty)) else None)
    elif (symbolp(ty) and (not (ty is None))):
        h = str(ty)
        return (
            True
            if (h in al_at(cx, 1))
            else al_or(
                xae_impl_target_ok_p(h, al_at(al_at(cx, 0), 0)),
                lambda: al_or(
                    xae_t21n_conc_impl_p(tn, h, al_map_get_or(al_at(al_at(cx, 0), 2), tn, None)),
                    lambda: al_or(xae_t21n_builtin_ty_p(h), lambda: al_bool((h in al_at(cx, 5))))
                )
            )
        )
    else:
        return None

# True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
# impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
def xae_t21n_builtin_ty_p(h: str) -> bool:
    return al_or(
        xae_str_pfx_p(h, " dyn:"),
        lambda: al_or(
            xae_str_pfx_p(h, "__struct_ dyn:"),
            lambda: al_bool((not (member(
                h,
                [
                    "any",
                    "list",
                    "vec",
                    "pvec",
                    "map",
                    "pair",
                    "fn",
                    "function",
                    "tuple",
                    "record",
                    "future",
                    "chan",
                    "ref",
                    "pid",
                    "slice",
                    "strbuf",
                    "bytes",
                    "i64-vec",
                    "f64-vec",
                    "i32-vec",
                    "f32-vec",
                    "u8-vec"
                ]
            ) is None)))
        )
    )

# True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
# concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
# target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
# type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
# passes and is left to run-time dispatch.
def xae_t21n_impl_ok_p(tn: str, ty, cx, d: int) -> bool:
    ents = al_map_get_or(al_at(al_at(cx, 0), 2), tn, None)
    if (d > 16):
        return None
    elif (not al_truthy(xae_t21n_known_ty_p(ty, tn, cx))):
        return True
    elif symbolp(ty):
        return (xae_t21n_conc_impl_p(tn, str(ty), ents) if (not (str(ty) in al_at(cx, 5))) else None)
    elif al_truthy(xae_t21n_conc_impl_p(tn, str(head(ty)), ents)):
        return True
    else:
        bi = (al_at(cx, 3)).get((tn + "|" + str(head(ty))))
        return (
            (
                lambda ok, bm:
                    (xae_t21n_cs_ok_p(al_at(bi, 4), bm, cx, al_wrap((d + 1)), None) if al_truthy(ok) else None)
            )(*(xae_t21n_tg_bind(bi, ty, cx)))
            if (not (bi is None))
            else None
        )

# Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
# `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
# an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
# target shape goes through the pattern matcher. Returns `(values ok binding)`.
def xae_t21n_tg_bind(bi, ty, cx):
    tg = head(al_at(bi, 1))
    if (pairp(tg) and
        al_truthy(xae_proper_list_p(ty)) and
        al_truthy(xae_t21n_dist_tps_p(tail(tg), al_at(bi, 3), {})) and
        al_num_eq(xae_proper_list_len_loop(tail(tg), 0), xae_proper_list_len_loop(tail(ty), 0))):
        return (True, xae_t21n_zip(tail(tg), tail(ty), {}))
    else:
        return xae_t15_match_ty_list(al_at(bi, 1), [ty], al_at(bi, 3), al_at(al_at(cx, 0), 0), {})

# True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met).
def xae_t21n_dist_tps_p(xs, tpset, seen) -> bool:
    if (xs is None):
        return True
    elif (not (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None)))):
        return None
    else:
        s = string_downcase(str(head(xs)))
        return (
            (xae_t21n_dist_tps_p(tail(xs), tpset, map_put(seen, s, True)) if (not (s in seen)) else None)
            if (s in tpset)
            else None
        )

# True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
# name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
# raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
def xae_t21n_cs_ok_p(cs, bm, cx, d: int, raise_p: bool) -> bool:
    return xae_t21n_cs_walk(cs, bm, (lambda trs, bt: xae_t21n_trs_ok_p(trs, bt, cx, d, raise_p)))

# Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
# calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
# each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
# constraints are left to the impl's own checks). True when every call is.
def xae_t21n_cs_walk(cs, bm, chk) -> bool:
    if (not pairp(cs)):
        return True
    elif (symbolp(head(cs)) and
        (not (head(cs) is None)) and
        al_equal(string_downcase(str(head(cs))), ":where")):
        return xae_t21n_wcs_walk(tail(cs), bm, chk)
    elif (pairp(head(cs)) and symbolp(head(head(cs))) and (not (head(head(cs)) is None))):
        return (
            xae_t21n_cs_walk(tail(cs), bm, chk)
            if al_truthy(chk(tail(head(cs)), al_map_get_or(bm, string_downcase(str(head(head(cs)))), None)))
            else None
        )
    else:
        return xae_t21n_cs_walk(tail(cs), bm, chk)

# xae-t21n-cs-walk over the constraints `ws` of a `:where` tail.
def xae_t21n_wcs_walk(ws, bm, chk) -> bool:
    if (not pairp(ws)):
        return True
    else:
        w = head(ws)
        ta = (
            xae_t18b_strip_eff_args(tail(w))
            if (pairp(w) and
                al_truthy(xae_proper_list_p(w)) and
                symbolp(head(w)) and
                (not (head(w) is None)) and
                (not al_equal(str(head(w)), "=")))
            else None
        )
        return (
            xae_t21n_wcs_walk(tail(ws), bm, chk)
            if al_truthy((
                True
                if (not (pairp(ta) and (tail(ta) is None)))
                else chk([head(w)], xae_t21n_norm(xae_t15_subst_many(head(ta), bm)))
            ))
            else None
        )

# True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
# impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
# diagnostic.
def xae_t21n_trs_ok_p(trs, bt, cx, d: int, raise_p: bool) -> bool:
    if (not pairp(trs)):
        return True
    else:
        tn = xae_t21n_tr_name(head(trs))
        if (al_equal(tn, "") or al_truthy(xae_t21n_impl_ok_p(tn, bt, cx, d))):
            return xae_t21n_trs_ok_p(tail(trs), bt, cx, d, raise_p)
        elif al_truthy(raise_p):
            return xae_t21n_no_impl(bt, tn)
        else:
            return None

# Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
# type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
def xae_t21n_no_impl(ty, tn: str) -> bool:
    dt = xae_t21n_disp_ty(ty)
    return xae_raise(("Type error: type " + string_downcase((str(dt) if symbolp(dt) else xae_format_sexp(dt))) + " does not implement trait " + tn))

# Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`.
def xae_t21n_disp_ty(ty):
    if (pairp(ty) and
        al_eq(head(ty), sym("dyn")) and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None) and
        symbolp(head(tail(ty))) and
        (not (head(tail(ty)) is None))):
        return string_to_symbol((" dyn:" + xae_t18b_dyn_nom(str(head(tail(ty))))))
    elif pairp(ty):
        return cons(xae_t21n_disp_ty(head(ty)), xae_t21n_disp_ty(tail(ty)))
    else:
        return ty

# Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
# `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
# parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
# element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
# compiler's type error.
def xae_t21n_chk_call(tn: str, d, cx) -> bool:
    hn = str(head(d))
    if al_truthy(xae_t21n_conc_impl_p(tn, hn, al_map_get_or(al_at(al_at(cx, 0), 2), tn, None))):
        return True
    else:
        bi = (al_at(cx, 3)).get((tn + "|" + hn))
        if (bi is None):
            return xae_t21n_no_impl(d, tn)
        else:
            ok, bm = xae_t21n_tg_bind(bi, d, cx)
            if (not al_truthy(ok)):
                return xae_t21n_no_impl(d, tn)
            else:
                return (
                    xae_t21n_sups_ok_p(xae_t21n_all_sups(tn, cx), d, tn, cx)
                    if al_truthy(xae_t21n_cs_ok_p(al_at(bi, 4), bm, cx, 0, True))
                    else None
                )

# Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic.
def xae_t21n_sups_ok_p(ss, d, tn: str, cx) -> bool:
    if (not pairp(ss)):
        return True
    elif al_truthy(xae_t21n_impl_ok_p(head(ss), d, cx, 0)):
        return xae_t21n_sups_ok_p(tail(ss), d, tn, cx)
    else:
        return xae_raise(("Type error: type " + string_downcase(xae_format_sexp(d)) + " must implement supertrait " + head(ss) + " required by " + tn))

# Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name.
def xae_t21n_all_sups(tn: str, cx):
    return xae_t21n_sups_walk(xae_t21n_sup_list(tn, cx), cx, map_put({}, tn, True), None)

# Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait).
def xae_t21n_sup_list(tn: str, cx):
    tr = (al_at(al_at(cx, 0), 1)).get(tn)
    if (tr is None):
        return None
    else:
        return xae_t21n_sup_names(al_at(tr, 3), None)

# Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`.
def xae_t21n_sups_walk(wl, cx, vis, acc):
    if (not pairp(wl)):
        return reverse(acc)
    elif (head(wl) in vis):
        return xae_t21n_sups_walk(tail(wl), cx, vis, acc)
    else:
        return xae_t21n_sups_walk(append(tail(wl), xae_t21n_sup_list(head(wl), cx)), cx, map_put(vis, head(wl), True), cons(head(wl), acc))

# Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
# (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
# of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
def xae_t21n_chk_pack(tn: str, d, cx) -> bool:
    if (not al_truthy(xae_t21n_impl_ok_p(tn, d, cx, 0))):
        return xae_t21n_no_impl(d, tn)
    elif pairp(d):
        return xae_t21n_chk_calls(cons(tn, xae_t21n_all_sups(tn, cx)), d, cx)
    else:
        return True

# xae-t21n-chk-call of each trait of `trs` at `d`.
def xae_t21n_chk_calls(trs, d, cx) -> bool:
    if (not pairp(trs)):
        return True
    else:
        return (
            xae_t21n_chk_calls(tail(trs), d, cx)
            if al_truthy(xae_t21n_chk_call(head(trs), d, cx))
            else None
        )

# True when static type `d` mentions a type variable of the template being rewritten (context slot 6).
def xae_t21n_abs_ment_p(d, cx) -> bool:
    return (xae_t21n_open_p(d, al_at(al_at(cx, 6), 1)) if (not (al_at(cx, 6) is None)) else None)

# Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
# check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
# receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
def xae_t21n_chk_entail(tn: str, d0, cx) -> bool:
    eqs = (
        al_at(al_at(cx, 6), 3)
        if ((not (al_at(cx, 6) is None)) and (al_len(al_at(cx, 6)) > 3))
        else {}
    )
    dk = (string_downcase(xae_format_sexp(d0)) if pairp(d0) else "")
    d = (eqs.get(dk) if ((not al_equal(dk, "")) and (dk in eqs)) else d0)
    if (pairp(d) and al_eq(head(d), sym("dyn"))):
        return True
    elif symbolp(d):
        return xae_t21n_ent_trs([tn], d, cx)
    elif (not (symbolp(head(d)) and (not (head(d) is None)) and al_truthy(xae_proper_list_p(d)))):
        return True
    elif al_truthy(xae_t21n_conc_impl_p(tn, str(head(d)), al_map_get_or(al_at(al_at(cx, 0), 2), tn, None))):
        return True
    else:
        bi = (al_at(cx, 3)).get((tn + "|" + str(head(d))))
        if (bi is None):
            return xae_t21n_no_impl(d, tn)
        else:
            ok, bm = xae_t21n_tg_bind(bi, d, cx)
            if al_truthy(ok):
                return xae_t21n_cs_walk(al_at(bi, 4), bm, (lambda trs, bt: xae_t21n_ent_trs(trs, bt, cx)))
            else:
                return xae_t21n_no_impl(d, tn)

# Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
# binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
# it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
# element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
def xae_t21n_ent_trs(trs, bt, cx) -> bool:
    if (not pairp(trs)):
        return True
    else:
        tn = xae_t21n_tr_name(head(trs))
        bs = al_at(al_at(cx, 6), 1)
        return (
            xae_t21n_ent_trs(tail(trs), bt, cx)
            if al_truthy((True if al_equal(tn, "") else (al_or(
                xae_eff_member_p(tn, bs.get(str(bt))),
                lambda: xae_raise(("Type error: type parameter " + str(bt) + " lacks required trait constraint " + tn))
            ) if (symbolp(bt) and (not (bt is None)) and (str(bt) in bs)) else (al_or(xae_t21n_impl_ok_p(tn, bt, cx, 0), lambda: xae_t21n_no_impl(bt, tn)) if (symbolp(bt) and (not (bt is None))) else ((True if ((tn + "|" + str(head(bt))) in al_at(cx, 3)) else xae_t21n_no_impl(bt, tn)) if (pairp(bt) and symbolp(head(bt)) and (not (head(bt) is None))) else True)))))
            else None
        )

# xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
# binding is checked when the call runs.
def xae_t21n_ent_open(trs, bt, cx) -> bool:
    return (
        True
        if (not al_truthy(xae_t21n_open_p(bt, al_at(al_at(cx, 6), 1))))
        else xae_t21n_ent_trs(trs, bt, cx)
    )

# Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
# `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
def xae_t21n_chk_entailed(tn: str, d, cx) -> bool:
    return al_or(
        xae_t21n_entailed_p(tn, d, cx, 0),
        lambda: xae_raise(("Type error: constraint (" + tn + " " + string_downcase(xae_format_sexp(xae_t21n_disp_ty(d))) + ") is not entailed in " + al_at(al_at(cx, 6), 0)))
    )

# Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
# decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
# (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
# constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
def xae_t21n_entailed_p(tn: str, ty, cx, d: int) -> bool:
    bs = al_at(al_at(cx, 6), 1)
    if (d > 16):
        return None
    elif al_truthy(xae_eff_member_p(xae_t21n_fact_key(tn, ty), al_at(al_at(cx, 6), 2))):
        return True
    elif (symbolp(ty) and (not (ty is None)) and (str(ty) in bs)):
        return xae_eff_member_p(tn, bs.get(str(ty)))
    elif (not al_truthy(xae_t21n_open_p(ty, bs))):
        return xae_t21n_impl_ok_p(tn, ty, cx, 0)
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xae_proper_list_p(ty))):
        bi = (al_at(cx, 3)).get((tn + "|" + str(head(ty))))
        return (
            (
                lambda ok, bm:
                    (
                        xae_t21n_cs_walk(al_at(bi, 4), bm, (lambda trs, bt: xae_t21n_ent_all_p(trs, bt, cx, al_wrap((d + 1)))))
                        if al_truthy(ok)
                        else None
                    )
            )(*(xae_t21n_tg_bind(bi, ty, cx)))
            if (not (bi is None))
            else None
        )
    else:
        return None

# xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped).
def xae_t21n_ent_all_p(trs, bt, cx, d: int) -> bool:
    return (
        True
        if (not pairp(trs))
        else (
            lambda tn:
                (
                    xae_t21n_ent_all_p(tail(trs), bt, cx, d)
                    if al_truthy((True if al_equal(tn, "") else xae_t21n_entailed_p(tn, bt, cx, d)))
                    else None
                )
        )(xae_t21n_tr_name(head(trs)))
    )

# Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
# generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
# of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
# supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
def xae_t21n_chk_open_pack(sp, d, cx) -> bool:
    if ((not al_truthy(xae_t21n_open_p(d, al_at(cx, 5)))) or
        ((al_at(sp, 2) is None) and
            pairp(d) and
            al_truthy(xae_t21n_free_impls_p(cons(al_at(sp, 0), xae_t21n_all_sups(al_at(sp, 0), cx)), str(head(d)), cx)))):
        return True
    else:
        return xae_raise(("Type error: pack-dyn needs a statically known receiver type for trait " + al_at(sp, 0) + "; annotate the operand"))

# True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element.
def xae_t21n_free_impls_p(trs, hn: str, cx) -> bool:
    return (
        True
        if (not pairp(trs))
        else (
            lambda bi:
                (
                    (
                        xae_t21n_free_impls_p(tail(trs), hn, cx)
                        if al_truthy(xae_t21n_cs_free_p(al_at(bi, 4)))
                        else None
                    )
                    if (not (bi is None))
                    else None
                )
        )((al_at(cx, 3)).get((head(trs) + "|" + hn)))
    )

# True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
# and no `:where` constraint.
def xae_t21n_cs_free_p(cs) -> bool:
    if (not pairp(cs)):
        return True
    elif (symbolp(head(cs)) and
        (not (head(cs) is None)) and
        al_equal(string_downcase(str(head(cs))), ":where")):
        return al_bool((not pairp(tail(cs))))
    elif (symbolp(head(cs)) or (pairp(head(cs)) and (tail(head(cs)) is None))):
        return xae_t21n_cs_free_p(tail(cs))
    else:
        return None

# True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic).
def xae_t21n_open_p(ty, tvs) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_bool((str(ty) in tvs))
    elif pairp(ty):
        return al_or(xae_t21n_open_p(head(ty), tvs), lambda: xae_t21n_open_p(tail(ty), tvs))
    else:
        return None

# Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound.
def xae_t21n_binds_list(tps, b, acc):
    if (not pairp(tps)):
        return reverse(acc)
    elif (head(tps) in b):
        return xae_t21n_binds_list(tail(tps), b, cons(xae_t21n_norm(b.get(head(tps))), acc))
    else:
        return None

# Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
# with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
def xae_t21n_bdef(bi, tnm: str, m: str, cx):
    own = xae_t21n_item_def(al_at(bi, 2), m)
    if (not (own is None)):
        return own
    else:
        tr = (al_at(al_at(cx, 0), 1)).get(tnm)
        d = (None if (tr is None) else xae_t21n_item_def(al_at(tr, 4), m))
        if ((d is None) or (not pairp(tail(tail(d))))):
            return None
        else:
            tp = string_downcase(str(head(al_at(tr, 1))))
            tg = head(al_at(bi, 1))
            after = tail(tail(tail(d)))
            return cons(
                head(d),
                cons(
                    head(tail(d)),
                    cons(
                        xae_subst_param_types(nth(2, d), tp, tg, None),
                        (
                            cons(head(after), cons(xae_subst_tparam(head(tail(after)), tp, tg), tail(tail(after))))
                            if (al_truthy(xae_return_arrow_p(after)) and pairp(tail(after)))
                            else after
                        )
                    )
                )
            )

# The `(def m ...)` method item of an impl named `m` (by base name), or nil.
def xae_t21n_item_def(items, m: str):
    if (not pairp(items)):
        return None
    elif al_truthy((
        lambda it:
            (
                (
                    (
                        pairp(tail(it)) and
                        (
                            symbolp(head(tail(it))) and
                            (
                                al_bool((not (head(tail(it)) is None))) and
                                al_equal(xae_base_name(string_downcase(str(head(tail(it))))), xae_base_name(m))
                            )
                        )
                    )
                    if al_truthy(xae_impl_def_head_p(head(it)))
                    else None
                )
                if pairp(it)
                else None
            )
    )(head(items))):
        return head(items)
    else:
        return xae_t21n_item_def(tail(items), m)

# Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
# specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
def xae_t21n_gcall(h: str, e, args, env, cx):
    sargs = xae_t21n_exs(args, env, cx, None)
    g = xae_t21n_gspec(h, xae_t21n_tys(args, env, cx, None), cx)
    return cons((head(e) if (g is None) else g), sargs)

# Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
# give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
# matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
# and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
# erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
# time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
# checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
# their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
# head specializes (its header keeps the constraints of the parameters still dispatched at run time,
# xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
def xae_t21n_gspec(h: str, atys, cx):
    sig = (al_at(cx, 2)).get(h)
    tps = al_at(sig, 1)
    ptys = al_at(sig, 2)
    if (not al_num_eq(xae_proper_list_len_loop(atys, 0), xae_proper_list_len_loop(ptys, 0))):
        return None
    else:
        ok, b = xae_t21n_gmatch(ptys, atys, xae_tparam_set(tps, {}), al_at(al_at(cx, 0), 0), True, {})
        bl = (xae_t21n_binds_list(tps, b, None) if al_truthy(ok) else None)
        bc = xae_t21n_fill_unbound(tps, b)
        _ab = (
            xae_t21n_gcs_walk(al_at(sig, 6), al_at(sig, 4), bc, (lambda trs, bt: xae_t21n_ent_open(trs, bt, cx)))
            if (not (al_at(cx, 6) is None))
            else True
        )
        if (al_truthy(xae_t21n_ment_p(bl, al_at(cx, 1))) or al_truthy(xae_t21n_ment_p(atys, al_at(cx, 1)))):
            xae_t21n_gen_cs_chk(al_at(sig, 6), al_at(sig, 4), bc, cx)
            if al_truthy(xae_t21n_ment_p(bl, al_at(cx, 1))):
                return string_to_symbol(xae_t21n_spec_name("g", h, bl))
            else:
                return None
        else:
            return None

# Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
# every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
# read as a type variable of the caller.
def xae_t21n_fill_unbound(tps, b):
    if (not pairp(tps)):
        return b
    elif (head(tps) in b):
        return xae_t21n_fill_unbound(tail(tps), b)
    else:
        return xae_t21n_fill_unbound(tail(tps), map_put(b, head(tps), sym("__xae_b_unbound")))

# Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
# matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
# argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
def xae_t21n_gmatch(ps, as_, tpset, smap, ok: bool, b):
    if (not pairp(ps)):
        return (ok, b)
    else:
        ok1, b1 = xae_t21n_gmatch_1(head(ps), head(as_), tpset, smap, b)
        return xae_t21n_gmatch(tail(ps), tail(as_), tpset, smap, (ok1 if al_truthy(ok) else None), (b1 if al_truthy(ok1) else b))

# xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
# binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
# mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
# one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
# matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
# is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
# A failed pair keeps `b`.
def xae_t21n_gmatch_1(p, a, tpset, smap, b):
    pn = xae_t21n_norm(xae_t21n_unalias(p, smap, 0))
    if (not (al_truthy(xae_t21n_any_p(a)) or al_truthy(xae_t21n_anyb_p(pn, b)))):
        return xae_t15_match_ty(p, a, tpset, smap, b)
    elif (symbolp(pn) and (not (pn is None)) and (str(pn) in tpset)):
        if (str(pn) in b):
            return (xae_t21n_gcons_p(b.get(str(pn)), a, smap), b)
        else:
            return (True, map_put(b, str(pn), a))
    elif (pairp(pn) and
        pairp(a) and
        al_truthy(xae_proper_list_p(pn)) and
        al_truthy(xae_proper_list_p(a)) and
        symbolp(head(pn)) and
        (not (head(pn) is None)) and
        al_eq(head(pn), head(a)) and
        al_num_eq(al_len(pn), al_len(a)) and
        (not (str(head(pn)) in tpset)) and
        (xae_t15_lookup_assoc(str(head(pn)), smap) is None) and
        (not al_truthy(xae_t15_record_form_p(pn)))):
        ok1, b1 = xae_t21n_gmatch(tail(pn), tail(a), tpset, smap, True, b)
        return (ok1, (b1 if al_truthy(ok1) else b))
    else:
        ps = xae_t21n_unopt(xae_t21n_anysub(pn, b))
        return xae_t15_match_ty((p if al_equal(ps, pn) else ps), a, tpset, smap, b)

# True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`.
def xae_t21n_anyb_p(ty, b) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return xae_t21n_any_p(al_map_get_or(b, str(ty), None))
    elif pairp(ty):
        return al_or(xae_t21n_anyb_p(head(ty), b), lambda: xae_t21n_anyb_p(tail(ty), b))
    else:
        return None

# Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it.
def xae_t21n_anysub(ty, b):
    if (symbolp(ty) and
        (not (ty is None)) and
        al_truthy(xae_t21n_any_p(al_map_get_or(b, str(ty), None)))):
        return b.get(str(ty))
    elif pairp(ty):
        return cons(xae_t21n_anysub(head(ty), b), xae_t21n_anysub(tail(ty), b))
    else:
        return ty

# Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
# `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
def xae_t21n_gcons_p(bt, a, smap) -> bool:
    ok, _b = xae_t15_match_ty(xae_t21n_unopt(bt), xae_t21n_unopt(a), {}, smap, {})
    return ok

# Normalized type `ty` with every `(? any)` inside it read as `any`.
def xae_t21n_unopt(ty):
    if (not (pairp(ty) and al_truthy(xae_proper_list_p(ty)))):
        return ty
    elif (symbolp(head(ty)) and
        al_equal(str(head(ty)), "?") and
        al_num_eq(al_len(ty), 2) and
        al_eq(xae_t21n_unopt(head(tail(ty))), sym("any"))):
        return sym("any")
    else:
        return xae_t21n_unopt_list(ty, None)

# Maps `xae-t21n-unopt` over a list of types.
def xae_t21n_unopt_list(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t21n_unopt_list(tail(xs), cons(xae_t21n_unopt(head(xs)), acc))

# True when normalized type `ty` mentions the type `any`.
def xae_t21n_any_p(ty) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_eq(ty, sym("any"))
    elif pairp(ty):
        return al_or(xae_t21n_any_p(head(ty)), lambda: xae_t21n_any_p(tail(ty)))
    else:
        return None

# Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
# compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
def xae_t21n_gen_cs_chk(cns, wcons, b, cx) -> bool:
    return xae_t21n_gcs_walk(cns, wcons, b, (lambda trs, bt: xae_t21n_trs_ok_p(trs, bt, cx, 0, True)))

# Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
# each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
# constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
# True when every call is.
def xae_t21n_gcs_walk(cns, wcons, b, chk) -> bool:
    if pairp(cns):
        return (
            xae_t21n_gcs_walk(tail(cns), wcons, b, chk)
            if al_truthy((
                True
                if (not pairp(head(cns)))
                else chk(tail(head(cns)), al_map_get_or(b, str(head(head(cns))), None))
            ))
            else None
        )
    elif (not pairp(wcons)):
        return True
    elif al_truthy((
        lambda w:
            (
                vecp(w) and
                (
                    al_eq(al_at(w, 0), sym("trait")) and
                    (
                        pairp(xae_t18b_strip_eff_args(al_at(w, 2))) and
                        al_bool((tail(xae_t18b_strip_eff_args(al_at(w, 2))) is None))
                    )
                )
            )
    )(head(wcons))):
        return (
            xae_t21n_gcs_walk(None, tail(wcons), b, chk)
            if al_truthy(chk([al_at(head(wcons), 1)], xae_t21n_norm(xae_t15_subst_many(head(xae_t18b_strip_eff_args(al_at(head(wcons), 2))), b))))
            else None
        )
    else:
        return xae_t21n_gcs_walk(None, tail(wcons), b, chk)

# Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
# `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
# the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
# any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
# is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
# the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
# verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
def xae_t21n_pack(e, args, env, cx):
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return cons(head(e), xae_t21n_exs(args, env, cx, None))
    else:
        sx = xae_t21n_ex(head(tail(args)), env, cx)
        sp = xae_t18b_try_parse_dyn_spec(head(args))
        d = (None if (sp is None) else xae_t21n_ty(head(tail(args)), env, cx))
        _ab = (
            xae_t21n_chk_entailed(al_at(sp, 0), d, cx)
            if ((not (sp is None)) and al_truthy(xae_t21n_abs_ment_p(d, cx)))
            else True
        )
        _ck = (
            (
                xae_t21n_chk_pack(al_at(sp, 0), d, cx)
                if al_truthy(xae_t21n_chk_open_pack(sp, d, cx))
                else None
            )
            if ((not (sp is None)) and al_truthy(xae_t21n_chk_p(d, al_at(sp, 0), cx)))
            else True
        )
        k = ("" if (sp is None) else xae_t21n_pack_key(al_at(sp, 0), d, cx))
        ss = (xae_t21n_pack_specs(al_at(sp, 0), d, cx) if ((not (sp is None)) and pairp(d)) else None)
        if pairp(ss):
            return [head(e), head(args), sx, cons(string_to_symbol((xae_t21n_key_pfx() + str(head(d)))), ss)]
        elif (not al_equal(k, "")):
            return [head(e), head(args), sx, string_to_symbol((xae_t21n_key_pfx() + k))]
        else:
            return [head(e), head(args), sx]

# Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution.
def xae_t21n_pack_key(tnm: str, d, cx) -> str:
    if (symbolp(d) and
        (not (d is None)) and
        (str(d) in al_at(cx, 1)) and
        al_truthy(xae_t21n_conc_impl_p(tnm, str(d), al_map_get_or(al_at(al_at(cx, 0), 2), tnm, None)))):
        return str(d)
    elif (pairp(d) and
        symbolp(head(d)) and
        (not (head(d) is None)) and
        (str(head(d)) in al_at(cx, 1)) and
        ((tnm + "|" + str(head(d))) in al_at(cx, 3)) and
        (not al_truthy(xae_t21n_ment_p(tail(d), al_at(cx, 1))))):
        return str(head(d))
    else:
        return ""

# Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
# its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
# constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
# its impl-key marker or run-time resolution.
def xae_t21n_pack_specs(tnm: str, d, cx):
    if (not (symbolp(head(d)) and (not (head(d) is None)))):
        return None
    else:
        return xae_t21n_pack_tr_specs([tnm], d, cx, {}, None)

# Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
# A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
# emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
# the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
# `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
# verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
# keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
# cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
# mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
# `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
# (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
def xae_t21n_pack_tr_specs(trs, d, cx, vis, acc):
    if (not pairp(trs)):
        return reverse(acc)
    elif (head(trs) in vis):
        return xae_t21n_pack_tr_specs(tail(trs), d, cx, vis, acc)
    else:
        tn = head(trs)
        tr = (al_at(al_at(cx, 0), 1)).get(tn)
        hn = str(head(d))
        bi = (al_at(cx, 3)).get((tn + "|" + hn))
        bl = (
            None
            if (bi is None)
            else (
                lambda ok, b:
                    (xae_t21n_binds_list(al_at(bi, 0), b, None) if al_truthy(ok) else None)
            )(*(xae_t21n_tg_bind(bi, d, cx)))
        )
        return xae_t21n_pack_tr_specs(append((None if (tr is None) else xae_t21n_sup_names(al_at(tr, 3), None)), tail(trs)), d, cx, map_put(vis, tn, True), (
            (
                lambda ms, cps:
                    (
                        ms
                        if (al_eq(ms, acc) or (not pairp(cps)))
                        else cons(string_to_symbol(xae_t21n_spec_name("c", (tn + " " + hn), cps)), ms)
                    )
            )(xae_t21n_pack_m_specs(al_at(tr, 2), bi, tn, hn, bl, cx, acc), (
                    None
                    if al_truthy(xae_t21n_cs_free_p(al_at(bi, 4)))
                    else xae_t21n_bare_tps(al_at(bi, 0), bl, cx, None)
                ))
            if ((not (tr is None)) and
                (not (bl is None)) and
                (al_truthy(xae_t21n_ment_p(bl, al_at(cx, 1))) or (hn in al_at(cx, 1))) and
                ((not (al_truthy(xae_t21n_open_p(bl, al_at(cx, 5))) or
                        (al_truthy(xae_t21n_abs_ment_p(bl, cx)) and (not al_truthy(xae_t21n_ment_p(bl, al_at(cx, 1))))))) or
                    al_truthy(xae_t21n_cs_free_p(al_at(bi, 4)))) and
                al_truthy(xae_t21n_pack_cs_ok_p(al_at(bi, 4), xae_t21n_zip(al_at(bi, 0), bl, {}), cx)))
            else acc
        ))

# Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
# and no erased head, so a run-time element check sees exactly the value it stands for.
def xae_t21n_bare_tps(tps, bl, cx, acc):
    if (not (pairp(tps) and pairp(bl))):
        return reverse(acc)
    else:
        return xae_t21n_bare_tps(tail(tps), tail(bl), cx, (
            cons(string_downcase(str(head(tps))), acc)
            if (al_truthy(xae_t21n_abs_ment_p(head(bl), cx)) and
                (not al_truthy(xae_t21n_ment_p(head(bl), al_at(cx, 1)))))
            else acc
        ))

# Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition).
def xae_t21n_chk_pfx() -> str:
    return (xae_t21n_spec_pfx() + "c:")

# Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
# holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
# element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
# position (an erased element, verified statically) being skipped. True when there is no such marker.
def xae_t21n_pack_slot_chk(specs, otr: str, key: str, v, smap) -> bool:
    if (not pairp(specs)):
        return True
    elif (not al_truthy(xae_str_pfx_p(str(head(specs)), xae_t21n_chk_pfx()))):
        return xae_t21n_pack_slot_chk(tail(specs), otr, key, v, smap)
    else:
        pr = xae_t21n_spec_parse(str(head(specs)))
        par = smap.get(xae_impl_par_key(otr, key))
        if (not al_equal(al_at(pr, 1), (otr + " " + key))):
            return xae_t21n_pack_slot_chk(tail(specs), otr, key, v, smap)
        elif (par is None):
            return True
        else:
            return xae_t21n_par_chk_at(al_at(par, 0), v, al_at(par, 1), xae_t21n_trs_only(al_at(par, 1), al_at(par, 2), al_at(pr, 2), None), otr, key, smap)

# The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
# `ps` emptied (no check there).
def xae_t21n_trs_only(names, trss, ps, acc):
    if (not (pairp(names) and pairp(trss))):
        return reverse(acc)
    else:
        return xae_t21n_trs_only(tail(names), tail(trss), ps, cons((head(trss) if al_truthy(xae_t21n_str_mem_p(head(names), ps)) else None), acc))

# True when string `s` is an element of the list of strings `xs`.
def xae_t21n_str_mem_p(s: str, xs) -> bool:
    return ((True if al_equal(s, head(xs)) else xae_t21n_str_mem_p(s, tail(xs))) if pairp(xs) else None)

# xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
# trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
def xae_t21n_par_chk_at(kind: str, v, names, trss, tr: str, key: str, smap) -> bool:
    if al_equal(kind, "list"):
        return xae_trait_desc_chk(v, cons(sym("list"), 0), names, trss, tr, key, smap)
    elif (al_equal(kind, "vec") or al_equal(kind, "pvec")):
        return xae_trait_desc_chk(v, cons(sym("vec"), 0), names, trss, tr, key, smap)
    elif al_equal(kind, "?"):
        return xae_trait_desc_chk(v, cons(sym("opt"), 0), names, trss, tr, key, smap)
    elif al_equal(kind, "pair"):
        return xae_trait_desc_chk(v, cons(sym("pair"), cons(0, 1)), names, trss, tr, key, smap)
    else:
        return xae_trait_user_par_chk(v, key, names, trss, tr, smap)

# True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
# `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
# structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
# diagnostic (as the compiler rejects the instantiation).
def xae_t21n_pack_cs_ok_p(cs, bm, cx) -> bool:
    return xae_t21n_cs_ok_p(cs, bm, cx, 0, True)

# Lowercase trait names of raw `(Super a)` supertrait entries.
def xae_t21n_sup_names(es, acc):
    if (not pairp(es)):
        return reverse(acc)
    elif (pairp(head(es)) and symbolp(head(head(es))) and (not (head(head(es)) is None))):
        return xae_t21n_sup_names(tail(es), cons(string_downcase(str(head(head(es)))), acc))
    else:
        return xae_t21n_sup_names(tail(es), acc)

# Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
# that parameterized impl `bi` over constructor `hn` defines or inherits.
def xae_t21n_pack_m_specs(ms, bi, tn: str, hn: str, bl, cx, acc):
    if (not pairp(ms)):
        return acc
    else:
        return xae_t21n_pack_m_specs(tail(ms), bi, tn, hn, bl, cx, (
            acc
            if (xae_t21n_bdef(bi, tn, al_at(head(ms), 0), cx) is None)
            else cons(string_to_symbol(xae_t21n_spec_name("b", (tn + " " + hn + " " + al_at(head(ms), 0)), bl)), acc)
        ))

# Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step.
def xae_t21n_thr_name() -> str:
    return "__xae_b_t21n_thr"

# Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
# resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
# (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
# next step.
def xae_t21n_steps(steps, ct, env, cx, acc):
    if (not pairp(steps)):
        return reverse(acc)
    else:
        s = head(steps)
        hd = (s if (symbolp(s) and (not (s is None))) else (head(s) if (pairp(s) and al_truthy(xae_proper_list_p(s)) and symbolp(head(s)) and (not (head(s) is None))) else None))
        h = ("" if (hd is None) else string_downcase(str(hd)))
        sargs0 = (tail(s) if pairp(s) else None)
        sargs = (xae_t21n_exs(sargs0, env, cx, None) if pairp(s) else None)
        glob = (al_bool((not al_equal(h, ""))) and al_bool((not (h in env))))
        tc = (
            xae_t21n_step_call(h, sargs0, ct, env, cx)
            if (al_truthy(glob) and al_truthy(xae_t21n_sp_method_p(h, cx)))
            else None
        )
        gs = (
            xae_t21n_gspec(h, append(xae_t21n_tys(sargs0, env, cx, None), [ct]), cx)
            if (al_truthy(glob) and (tc is None) and (h in al_at(cx, 2)))
            else None
        )
        callee = (gs if (tc is None) else head(tc))
        return xae_t21n_steps(tail(steps), (xae_t21n_step_ty(s, ct, env, cx) if (tc is None) else tail(tc)), env, cx, cons(
            ((cons(callee, sargs) if pairp(s) else callee) if (not (callee is None)) else ((xae_t21n_exs(s, env, cx, None) if (hd is None) else cons(hd, sargs)) if pairp(s) else s)),
            acc
        ))

# Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
# step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
def xae_t21n_step_ty(s, ct, env, cx):
    v = string_to_symbol(xae_t21n_thr_name())
    env2 = map_put(env, xae_t21n_thr_name(), ct)
    if (symbolp(s) and (not (s is None))):
        return xae_t21n_ty([s, v], env2, cx)
    elif (pairp(s) and al_truthy(xae_proper_list_p(s)) and symbolp(head(s)) and (not (head(s) is None))):
        return xae_t21n_ty(append(s, [v]), env2, cx)
    else:
        return None

# Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`.
def xae_t21n_step_call(h: str, sargs0, ct, env, cx):
    t15 = al_at(cx, 0)
    msig = (al_at(t15, 3)).get(h)
    tnm = al_at(msig, 0)
    tp = string_downcase(str(head(al_at((al_at(t15, 1)).get(tnm), 1))))
    ptys = al_at(msig, 2)
    k = xae_proper_list_len_loop(sargs0, 0)
    si = xae_t21n_self_idx(ptys, tp, 0)
    if ((si < 0) or (not al_num_eq(al_wrap((k + 1)), xae_proper_list_len_loop(ptys, 0)))):
        return cons(None, None)
    else:
        d = (ct if al_num_eq(si, k) else xae_t21n_ty(nth(si, sargs0), env, cx))
        return cons(
            xae_t21n_disp(tnm, al_at(msig, 1), d, cx),
            (
                None
                if ((d is None) or (al_at(msig, 3) is None))
                else xae_t21n_norm(xae_t15_subst_many(al_at(msig, 3), map_put({}, tp, d)))
            )
        )

# Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
# kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
# and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
def xae_t21n_spec_name(kind: str, id: str, bl) -> str:
    return (xae_t21n_spec_pfx() + kind + ":" + str(al_len(id)) + ":" + id + ":" + xae_format_sexp(bl))

# Parses a specialization name into `#(kind id binding)`.
def xae_t21n_spec_parse(s: str):
    p = al_len(xae_t21n_spec_pfx())
    c = string_find(s, ":", al_wrap((p + 2)))
    n = al_int(al_sub(s, al_wrap((p + 2)), c))
    b = al_wrap((al_wrap((c + 1)) + n))
    return [
        al_sub(s, p, al_wrap((p + 1))),
        al_sub(s, al_wrap((c + 1)), b),
        head(parse_lisp(al_sub(s, al_wrap((b + 1)), al_len(s))))
    ]

# Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
# xae-t21n-chk-pfx, name no definition).
def xae_t21n_scan(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            return xae_t21n_scan(cons(head(x), cons(tail(x), rem)), acc)
        elif (symbolp(x) and
            (not (x is None)) and
            al_truthy(xae_str_pfx_p(str(x), xae_t21n_spec_pfx())) and
            (not al_truthy(xae_str_pfx_p(str(x), xae_t21n_chk_pfx())))):
            return xae_t21n_scan(rem, map_put(acc, str(x), True))
        else:
            return xae_t21n_scan(rem, acc)

# Names of `ks` not yet in `done`.
def xae_t21n_new_keys(ks, done, acc):
    if (not pairp(ks)):
        return reverse(acc)
    elif (head(ks) in done):
        return xae_t21n_new_keys(tail(ks), done, acc)
    else:
        return xae_t21n_new_keys(tail(ks), done, cons(head(ks), acc))

# Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
# compiler's monomorphization cap (16) fails with its diagnostic.
def xae_t21n_specs(todo, d: int, cx, done, acc):
    ks = xae_t21n_new_keys(map_keys(todo), done, None)
    if (not pairp(ks)):
        return reverse(acc)
    elif (d > 16):
        return xae_raise(("Type error: trait specialization depth exceeded while instantiating " + al_at(xae_t21n_spec_parse(head(ks)), 1)))
    else:
        defs = xae_t21n_gen_all(ks, cx, None)
        return xae_t21n_specs(xae_t21n_scan(defs, {}), al_wrap((d + 1)), cx, xae_t21n_name_set(ks, done), append(reverse(defs), acc))

# Generates the specialization definitions named by `ks`.
def xae_t21n_gen_all(ks, cx, acc):
    if (not pairp(ks)):
        return reverse(acc)
    else:
        return xae_t21n_gen_all(tail(ks), cx, cons(xae_t21n_gen(head(ks), cx), acc))

# Binding map of type-parameter names `tps` to the types of `bl`.
def xae_t21n_zip(tps, bl, acc):
    if ((not pairp(tps)) or (not pairp(bl))):
        return acc
    else:
        return xae_t21n_zip(tail(tps), tail(bl), map_put(acc, string_downcase(str(head(tps))), head(bl)))

# Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
# inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
# still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
# erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
def xae_t21n_ghdr_tps(xs, bm, cx, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(string_downcase(str(head(xs))), ":where")):
        return reverse(acc)
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xae_t21n_ghdr_tps(tail(xs), bm, cx, cons(head(xs), acc))
    elif (pairp(head(xs)) and symbolp(head(head(xs))) and (not (head(head(xs)) is None))):
        return xae_t21n_ghdr_tps(tail(xs), bm, cx, cons(
            (
                head(head(xs))
                if al_truthy(xae_t21n_ment_p(al_map_get_or(bm, string_downcase(str(head(head(xs)))), None), al_at(cx, 1)))
                else head(xs)
            ),
            acc
        ))
    else:
        return xae_t21n_ghdr_tps(tail(xs), bm, cx, acc)

# Splits `"<trait> <ctor> <method>"` at its spaces.
def xae_t21n_split3(s: str):
    i = string_find(s, " ", 0)
    j = string_find(s, " ", al_wrap((i + 1)))
    return [al_sub(s, 0, i), al_sub(s, al_wrap((i + 1)), j), al_sub(s, al_wrap((j + 1)), al_len(s))]

# Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
# apart from the template's own type parameters, xae-t21n-uncap).
def xae_t21n_gen(name: str, cx):
    pr = xae_t21n_spec_parse(name)
    bl = al_at(pr, 2)
    if al_equal(al_at(pr, 0), "g"):
        sig = (al_at(cx, 2)).get(al_at(pr, 1))
        f = al_at(sig, 5)
        return xae_t21n_spec_def(string_to_symbol(name), xae_t21n_ghdr_tps(tail(head(tail(f))), xae_t21n_zip(al_at(sig, 1), bl, {}), cx, None), f, [
            al_at(cx, 0),
            al_at(cx, 1),
            al_at(cx, 2),
            al_at(cx, 3),
            xae_t21n_zip(al_at(sig, 1), xae_t21n_uncap(bl, xae_t21n_low_set(al_at(sig, 1), {})), {}),
            {},
            None
        ])
    else:
        ps = xae_t21n_split3(al_at(pr, 1))
        bi = (al_at(cx, 3)).get((head(ps) + "|" + head(tail(ps))))
        return xae_t21n_spec_def(string_to_symbol(name), xae_t21n_syms(al_at(bi, 0), None), xae_t21n_bdef(bi, head(ps), nth(2, ps), cx), [
            al_at(cx, 0),
            al_at(cx, 1),
            al_at(cx, 2),
            al_at(cx, 3),
            xae_t21n_zip(al_at(bi, 0), xae_t21n_uncap(bl, xae_t21n_low_set(al_at(bi, 0), {})), {}),
            {},
            None
        ])

# Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
# `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
# binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
# xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
# an unknown type, left to run-time dispatch as before.
def xae_t21n_uncap(ty, ks):
    if (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in ks)):
        return string_to_symbol(("__xae_b_tv:" + string_downcase(str(ty))))
    elif pairp(ty):
        return cons(xae_t21n_uncap(head(ty), ks), xae_t21n_uncap(tail(ty), ks))
    else:
        return ty

# Set of the lowercase names of `xs` (symbols or strings).
def xae_t21n_low_set(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xae_t21n_low_set(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))

# Symbols of a list of names.
def xae_t21n_syms(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t21n_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))

# Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`.
def xae_t21n_spec_def(nm, tps, f, cx):
    g = xae_t21n_def(f, cx)
    return cons(sym("def"), cons((cons(nm, tps) if pairp(tps) else nm), tail(tail(g))))

# Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
# method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
def xae_t21n_dflts(forms, cx, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = xae_unwrap_mod_top(head(forms))
        args = (tail(f) if pairp(f) else None)
        hdr = (
            head(args)
            if (al_equal(xae_top_head(f), "impl") and
                pairp(args) and
                (not al_truthy(xae_t15_impl_par_form_p(args))))
            else None
        )
        tnm = (
            string_downcase(str(head(hdr)))
            if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)))
            else ""
        )
        tg = (head(tail(hdr)) if (pairp(hdr) and pairp(tail(hdr)) and (tail(tail(hdr)) is None)) else None)
        tr = (None if al_equal(tnm, "") else (al_at(al_at(cx, 0), 1)).get(tnm))
        return xae_t21n_dflts(tail(forms), cx, (
            xae_t21n_dflt_ms(al_at(tr, 4), tnm, string_downcase(str(head(al_at(tr, 1)))), xae_t21n_norm(tg), tail(args), cx, acc)
            if ((not (tr is None)) and
                symbolp(tg) and
                (not (tg is None)) and
                (string_downcase(str(tg)) in al_at(cx, 1)) and
                pairp(al_at(tr, 1)) and
                (tail(al_at(tr, 1)) is None))
            else acc
        ))

# Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`.
def xae_t21n_dflt_ms(ds, tnm: str, tp: str, tg, items, cx, acc):
    if (not pairp(ds)):
        return acc
    else:
        d = head(ds)
        m = (
            string_downcase(str(head(tail(d))))
            if (pairp(tail(d)) and symbolp(head(tail(d))) and (not (head(tail(d)) is None)))
            else ""
        )
        return xae_t21n_dflt_ms(tail(ds), tnm, tp, tg, items, cx, (
            acc
            if (al_equal(m, "") or (not (xae_t21n_item_def(items, m) is None)) or (not pairp(tail(tail(d)))))
            else (
                lambda cx2:
                    (
                        lambda after:
                            (
                                lambda tail_2:
                                    (
                                        lambda rest:
                                            (
                                                lambda _ctrs, body:
                                                    map_put(acc, (tnm + "|" + str(tg) + "|" + m), xae_t21n_exs(body, xae_t21n_param_env(nth(2, d), {}, cx2), cx2, None))
                                            )(*(xae_trait_split_ctrs(rest, None)))
                                    )((tail(tail_2) if (pairp(tail_2) and al_truthy(xae_trait_cap_form_p(head(tail_2)))) else tail_2))
                            )((tail(tail(after)) if (pairp(after) and pairp(tail(after))) else None))
                    )(tail(tail(tail(d))))
            )([al_at(cx, 0), al_at(cx, 1), al_at(cx, 2), al_at(cx, 3), map_put({}, tp, tg), {}, None])
        ))

# Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
# target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
def xae_t21n_default_form(rec, tp: str, tysym, tname: str, ty: str, smap):
    sb = al_map_get_or(al_map_get_or(smap, sym("__t21n_dflt"), {}), (tname + "|" + ty + "|" + al_at(rec, 0)), None)
    if (sb is None):
        return xae_trait_default_form(rec, tp, tysym)
    else:
        return append(
            [
                sym("def"),
                string_to_symbol(al_at(rec, 0)),
                xae_subst_param_types(al_at(rec, 1), tp, tysym, None),
                sym("->"),
                xae_subst_tparam(al_at(rec, 2), tp, tysym)
            ],
            append(al_at(al_at(rec, 7), 0), sb)
        )

# Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
# `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
def xae_t21n_pack_okey(args) -> str:
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (tail(tail(tail(args))) is None)):
        m = head(tail(tail(args)))
        if al_truthy(xae_t21n_key_sym_p(m)):
            s = str(m)
            return al_sub(s, al_len(xae_t21n_key_pfx()), al_len(s))
        elif (pairp(m) and
            al_truthy(xae_t21n_key_sym_p(head(m))) and
            al_truthy(xae_t21n_spec_syms_p(tail(m)))):
            s = str(head(m))
            return al_sub(s, al_len(xae_t21n_key_pfx()), al_len(s))
        else:
            return ""
    else:
        return ""

# True for an unforgeable `pack-dyn` impl-key marker symbol.
def xae_t21n_key_sym_p(x) -> bool:
    return (
        (xae_str_pfx_p(str(x), xae_t21n_key_pfx()) if (not (x is None)) else None)
        if symbolp(x)
        else None
    )

# True when `xs` is a non-empty proper list of unforgeable specialization symbols.
def xae_t21n_spec_syms_p(xs) -> bool:
    if (xs is None):
        return None
    elif (not pairp(xs)):
        return None
    elif (not (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_truthy(xae_str_pfx_p(str(head(xs)), xae_t21n_spec_pfx())))):
        return None
    elif (tail(xs) is None):
        return True
    else:
        return xae_t21n_spec_syms_p(tail(xs))

# Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list.
def xae_t21n_pack_ospecs(args):
    if al_equal(xae_t21n_pack_okey(args), ""):
        return None
    else:
        m = head(tail(tail(args)))
        if pairp(m):
            return tail(m)
        else:
            return None

# The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
# method a vtable slot calls), or nil.
def xae_t21n_pack_slot_fn(specs, otr: str, key: str, mnm: str):
    if (not pairp(specs)):
        return None
    elif al_truthy((
        lambda pr:
            (al_equal(al_at(pr, 0), "b") and al_equal(al_at(pr, 1), (otr + " " + key + " " + mnm)))
    )(xae_t21n_spec_parse(str(head(specs))))):
        return head(specs)
    else:
        return xae_t21n_pack_slot_fn(tail(specs), otr, key, mnm)

