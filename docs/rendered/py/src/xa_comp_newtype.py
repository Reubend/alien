# [Alien pure view (python) | 179 fns, 0 structs | 0 effectful]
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

# Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced.
def xa_nt_err(msg):
    raise RuntimeError(("Macro expansion error: newtype: " + msg))

# Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list.
def xa_nt_head_name(f):
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        return string_downcase(str(head(f)))
    else:
        return None

# True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`.
def xa_nt_head_p(hn, als):
    if (hn is None):
        return None
    elif al_equal(hn, "newtype"):
        return True
    elif al_equal(hn, "macros/newtype"):
        return True
    elif ((al_len(hn) > 8) and al_truthy(string_eq_at(hn, (al_len(hn) - 8), "/newtype"))):
        return al_bool((not (member(al_sub(hn, 0, (al_len(hn) - 8)), als) is None)))
    else:
        return None

# True when a head name could be a newtype declaration in any scope (the cheap fast-path test).
def xa_nt_head_any_p(hn):
    return (
        (
            True
            if al_equal(hn, "newtype")
            else (string_eq_at(hn, (al_len(hn) - 8), "/newtype") if (al_len(hn) > 8) else None)
        )
        if (not (hn is None))
        else None
    )

# Aliases `m` that `(import macros :as m)` forms in one scope bind.
def xa_nt_import_aliases(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        al = (
            string_downcase(str(nth(3, f)))
            if (al_equal(xa_nt_head_name(f), "import") and
                al_equal(xa_list_len(f), 4) and
                symbolp(nth(1, f)) and
                al_equal(string_downcase(str(nth(1, f))), "macros") and
                symbolp(nth(2, f)) and
                al_equal(string_downcase(str(nth(2, f))), ":as") and
                symbolp(nth(3, f)))
            else None
        )
        return xa_nt_import_aliases(tail(forms), (acc if (al is None) else cons(al, acc)))

# True when some form of one scope's list is headed like a newtype declaration.
def xa_nt_any_top_p(forms):
    if (pairp(forms) is None):
        return None
    elif al_truthy(xa_nt_head_any_p(xa_nt_head_cand(head(forms)))):
        return True
    else:
        return xa_nt_any_top_p(tail(forms))

# True when some form of the list, or of a directly nested module body, is headed like a newtype declaration.
def xa_nt_any_p(forms):
    if (pairp(forms) is None):
        return None
    elif al_truthy(xa_nt_head_any_p(xa_nt_head_cand(head(forms)))):
        return True
    elif (al_equal(xa_nt_head_cand(head(forms)), "module") and
        pairp(tail(head(forms))) and
        al_truthy(xa_nt_any_top_p(tail(tail(head(forms)))))):
        return True
    else:
        return xa_nt_any_p(tail(forms))

# Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
# A declaration nested anywhere else raises message 9.
def xa_nt_desugar_forms(forms):
    _n = xa_nt_chk_nested(xa_nt_nested_roots(forms, None), None)
    if (xa_nt_any_p(forms) is None):
        return forms
    else:
        return xa_nt_ds_list(forms, xa_nt_import_aliases(forms, None), None)

# Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration.
def xa_nt_nested_roots(forms, acc):
    if (pairp(forms) is None):
        return acc
    elif (al_equal(xa_nt_head_cand(head(forms)), "module") and
        pairp(tail(head(forms))) and
        al_truthy(xa_asm_proper_list_p(head(forms)))):
        return xa_nt_nested_roots(xa_rev_prepend(tail(tail(head(forms))), tail(forms)), acc)
    elif al_truthy(xa_nt_head_any_p(xa_nt_head_cand(head(forms)))):
        return xa_nt_nested_roots(tail(forms), acc)
    elif (pairp(head(forms)) and al_truthy(xa_asm_proper_list_p(head(forms)))):
        return xa_nt_nested_roots(tail(forms), xa_rev_prepend(tail(head(forms)), acc))
    else:
        return xa_nt_nested_roots(tail(forms), acc)

# Pushes the bodies of `case` clauses (never their literal keys) onto `stk`.
def xa_nt_case_bodies(cls, stk):
    if (pairp(cls) is None):
        return stk
    elif (pairp(head(cls)) and al_truthy(xa_asm_proper_list_p(head(cls)))):
        return xa_nt_case_bodies(tail(cls), xa_rev_prepend(tail(head(cls)), stk))
    else:
        return xa_nt_case_bodies(tail(cls), stk)

# Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
# (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
def xa_nt_head_cand(f):
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        s = str(head(f))
        n = al_len(s)
        if (((n >= 4) and (n <= 7)) or al_equal(n, 10) or ((n > 8) and al_equal(al_at(s, (n - 8)), 47))):
            return string_downcase(s)
        else:
            return None
    else:
        return None

# Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
# tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
def xa_nt_chk_nested(cur, stk):
    if (not pairp(cur)):
        if (stk is None):
            return True
        else:
            return xa_nt_chk_nested(head(stk), tail(stk))
    elif (not pairp(head(cur))):
        return xa_nt_chk_nested(tail(cur), stk)
    else:
        e = head(cur)
        hn = xa_nt_head_cand(e)
        stk2 = (stk if (tail(cur) is None) else cons(tail(cur), stk))
        if al_truthy(xa_str_in(hn, "quote", "quasiquote")):
            return xa_nt_chk_nested(tail(cur), stk)
        elif (al_equal(hn, "case") and pairp(tail(e)) and al_truthy(xa_asm_proper_list_p(e))):
            return xa_nt_chk_nested(cons(nth(1, e), xa_nt_case_bodies(tail(tail(e)), None)), stk2)
        elif (al_truthy(xa_nt_head_any_p(hn)) and pairp(tail(e)) and pairp(tail(tail(e)))):
            return xa_nt_nested_err()
        elif al_truthy(xa_asm_proper_list_p(e)):
            return xa_nt_chk_nested(e, stk2)
        else:
            return xa_nt_chk_nested(tail(cur), stk)

# Rewrites one scope's form list, recursing into directly nested module bodies.
def xa_nt_ds_list(forms, als, acc):
    if (pairp(forms) is None):
        return xa_rev_prepend(acc, forms)
    else:
        f = head(forms)
        hn = xa_nt_head_name(f)
        nf = (xa_nt_desugar_form(f) if al_truthy(xa_nt_head_p(hn, als)) else (cons(
            head(f),
            cons(nth(1, f), xa_nt_ds_body(tail(tail(f)), xa_nt_import_aliases(tail(tail(f)), None), None))
        ) if (al_equal(hn, "module") and pairp(tail(f)) and al_truthy(xa_nt_any_top_p(tail(tail(f))))) else f))
        return xa_nt_ds_list(tail(forms), als, cons(nf, acc))

# Rewrites one module body's form list (modules do not nest).
def xa_nt_ds_body(forms, als, acc):
    if (pairp(forms) is None):
        return xa_rev_prepend(acc, forms)
    else:
        f = head(forms)
        return xa_nt_ds_body(tail(forms), als, cons((xa_nt_desugar_form(f) if al_truthy(xa_nt_head_p(xa_nt_head_name(f), als)) else f), acc))

# Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix.
def xa_nt_valid_sym_p(s):
    if ((symbolp(s) is None) or (s is None) or al_eq(s, True)):
        return None
    else:
        low = string_downcase(str(s))
        n = al_len(low)
        if al_equal(n, 0):
            return None
        elif al_truthy(xa_str_in(low, "nil", "t", "&rest", "quote", "quasiquote", "unquote", "unquote-splicing")):
            return None
        elif al_equal(al_at(low, 0), 58):
            return None
        elif al_equal(al_at(low, 0), 33):
            return None
        elif al_truthy(string_eq_at(low, 0, "__xa_")):
            return None
        elif al_truthy(string_eq_at(low, 0, "__xam_")):
            return None
        elif al_truthy(string_eq_at(low, 0, "xa-std-")):
            return None
        else:
            return True

# Old macro `valid-binder-p`: a valid symbol with no module qualifier.
def xa_nt_valid_binder_p(s):
    return (al_bool((string_find(str(s), "/", 0) < 0)) if al_truthy(xa_nt_valid_sym_p(s)) else None)

# Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name.
def xa_nt_valid_type_ident_p(s):
    return (
        (
            lambda low:
                (
                    al_bool((string_find(low, "|", 0) >= 0)) or
                    al_bool((string_find(
                        "|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|",
                        ("|" + (low + "|")),
                        0
                    ) < 0))
                )
        )(string_downcase(str(s)))
        if al_truthy(xa_nt_valid_binder_p(s))
        else None
    )

# True when `s` (text after a `!`) reads back as a number literal rather than a symbol.
def xa_nt_numeric_text_p(s):
    n = al_len(s)
    if al_equal(n, 0):
        return None
    elif ((al_at(s, 0) >= 48) and (al_at(s, 0) <= 57)):
        return True
    elif ((n > 1) and
        (al_equal(al_at(s, 0), 43) or al_equal(al_at(s, 0), 45) or al_equal(al_at(s, 0), 46)) and
        (al_at(s, 1) >= 48) and
        (al_at(s, 1) <= 57)):
        return True
    else:
        return None

# Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`.
def xa_nt_valid_type_sym_p(s):
    return (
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
                                                    lambda base:
                                                        (
                                                            (
                                                                (
                                                                    (xa_nt_valid_sym_p(string_to_symbol(base)) if (xa_nt_numeric_text_p(base) is None) else None)
                                                                    if (not al_equal(al_at(base, 0), 47))
                                                                    else None
                                                                )
                                                                if (not al_equal(base, "_"))
                                                                else None
                                                            )
                                                            if (n > 1)
                                                            else None
                                                        )
                                                )(al_sub(low, 1, n))
                                                if al_equal(al_at(low, 0), 33)
                                                else xa_nt_valid_sym_p(s)
                                            )
                                            if (not al_equal(al_at(low, (n - 1)), 47))
                                            else None
                                        )
                                        if (not al_equal(al_at(low, 0), 47))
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
            if (not (s is None))
            else None
        )
        if symbolp(s)
        else None
    )

# Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively.
def xa_nt_chk_tparams(ps, seen):
    if (ps is None):
        return True
    else:
        tp = head(ps)
        en = xa_eff_token_name(tp)
        low = (("!" + en) if stringp(en) else (string_downcase(str(tp)) if al_truthy(xa_nt_valid_type_ident_p(tp)) else xa_nt_err(("invalid type parameter " + format_sexp(tp)))))
        if al_truthy(member(low, seen)):
            return xa_nt_err(("duplicate type parameter " + format_sexp(tp)))
        else:
            return xa_nt_chk_tparams(tail(ps), cons(low, seen))

# Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter.
def xa_nt_chk_hdr(hdr):
    if symbolp(hdr):
        if al_truthy(xa_nt_valid_type_ident_p(hdr)):
            return True
        else:
            return xa_nt_err(("invalid type name " + format_sexp(hdr)))
    elif (pairp(hdr) and
        al_truthy(xa_asm_proper_list_p(hdr)) and
        al_truthy(xa_nt_valid_type_ident_p(head(hdr)))):
        if pairp(tail(hdr)):
            return xa_nt_chk_tparams(tail(hdr), [string_downcase(str(head(hdr)))])
        else:
            return xa_nt_err(("generic type header expects at least 1 type parameter " + format_sexp(hdr)))
    else:
        return xa_nt_err(("invalid type header " + format_sexp(hdr)))

# Validates a base type with the old macro's rule: a valid type symbol or a proper application of one.
def xa_nt_chk_base(base):
    if (al_truthy(xa_nt_valid_type_sym_p(base)) or
        (pairp(base) and
            al_truthy(xa_asm_proper_list_p(base)) and
            al_truthy(xa_nt_valid_type_sym_p(head(base))) and
            pairp(tail(base)))):
        return True
    else:
        return xa_nt_err(("invalid base type " + format_sexp(base)))

# The field name: `val` by default, else one binder other than `p` and `_`.
def xa_nt_chk_field(rest):
    if (rest is None):
        return sym("val")
    elif (pairp(rest) and (tail(rest) is None)):
        f = head(rest)
        if (al_truthy(xa_nt_valid_binder_p(f)) and
            (not al_equal(str(f), "_")) and
            (not al_equal(string_downcase(str(f)), "p"))):
            return f
        else:
            return xa_nt_err(("invalid field name " + format_sexp(f)))
    else:
        return xa_nt_err("expected (newtype Name BaseType [field-name])")

# Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil.
def xa_nt_len_slot(t0):
    hn0 = xa_nt_head_name(t0)
    hn = (
        al_sub(hn0, 1, al_len(hn0))
        if (stringp(hn0) and (al_len(hn0) > 1) and al_equal(al_at(hn0, 0), 33))
        else hn0
    )
    if (hn is None):
        return None
    elif (al_truthy(xa_str_in(hn, "vec", "vector")) and al_equal(xa_list_len(t0), 3)):
        return nth(2, t0)
    elif (al_truthy(xa_str_in(hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec")) and
        al_equal(xa_list_len(t0), 2)):
        return nth(1, t0)
    else:
        return None

# Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17).
def xa_nt_chk_len_expr(stk, tps):
    if (stk is None):
        return True
    else:
        e = head(stk)
        if (symbolp(e) and (not (e is None)) and al_truthy(member(string_downcase(str(e)), tps))):
            return xa_nt_err(("length parameter " + (format_sexp(e) + " is not supported in a newtype header")))
        elif pairp(e):
            return xa_nt_chk_len_expr(cons(head(e), cons(tail(e), tail(stk))), tps)
        else:
            return xa_nt_chk_len_expr(tail(stk), tps)

# Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17).
def xa_nt_chk_no_len_param(stk, tps):
    if (stk is None):
        return True
    else:
        t0 = head(stk)
        ls = xa_nt_len_slot(t0)
        _l = (True if (ls is None) else xa_nt_chk_len_expr([ls], tps))
        if (pairp(t0) and al_truthy(xa_asm_proper_list_p(t0))):
            return xa_nt_chk_no_len_param(xa_rev_prepend(t0, tail(stk)), tps)
        else:
            return xa_nt_chk_no_len_param(tail(stk), tps)

# Lowercased names of a header's plain type parameters.
def xa_nt_hdr_tparams(hdr, acc):
    if (pairp(hdr) is None):
        return reverse(acc)
    elif (symbolp(head(hdr)) and (xa_eff_token_name(head(hdr)) is None)):
        return xa_nt_hdr_tparams(tail(hdr), cons(string_downcase(str(head(hdr))), acc))
    else:
        return xa_nt_hdr_tparams(tail(hdr), acc)

# Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`.
def xa_nt_desugar_form(f):
    if (((pairp(tail(f)) and pairp(tail(tail(f)))) if al_truthy(xa_asm_proper_list_p(f)) else None) is None):
        return xa_nt_err("expected (newtype Name BaseType [field-name])")
    else:
        hdr = nth(1, f)
        base = nth(2, f)
        _h = xa_nt_chk_hdr(hdr)
        _b = xa_nt_chk_base(base)
        field = xa_nt_chk_field(tail(tail(tail(f))))
        _l = (xa_nt_chk_no_len_param([base], xa_nt_hdr_tparams(tail(hdr), None)) if pairp(hdr) else True)
        return [sym("struct"), hdr, [field, [sym("__xa_ntbase"), base]]]

# Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
# the desugared `newtype` it came from (writing it by hand declares the same newtype).
def xa_nt_decl_args(hn, args):
    if (al_truthy(xa_str_in(hn, "struct", "defstruct")) and
        al_truthy(xa_nt_carrier_p(cons(sym("struct"), args)))):
        sp = nth(1, args)
        return [head(args), cons(head(sp), cons(nth(1, nth(1, sp)), tail(tail(sp))))]
    else:
        return args

# A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared.
def xa_nt_unit(forms0, xme_p):
    u = (xa_mod_xao_privmeta(forms0) if al_truthy(xme_p) else cons(forms0, None))
    return cons(xa_nt_desugar_forms(head(u)), tail(u))

# Raises message 9 for a newtype declaration reached in expression position.
def xa_nt_nested_err():
    return xa_nt_err("a newtype declaration is only allowed at top level or directly inside a module")

# True when a field type is the carrier marker `(__xa_ntbase Base)`.
def xa_nt_marker_p(t0):
    return (
        pairp(t0) and
        (
            symbolp(head(t0)) and
            (
                al_equal(str(head(t0)), "__xa_ntbase") and
                (pairp(tail(t0)) and al_bool((tail(tail(t0)) is None)))
            )
        )
    )

# A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`).
def xa_nt_strip_marker(t0):
    if al_truthy(xa_nt_marker_p(t0)):
        return nth(1, t0)
    else:
        return t0

# The single field spec of a carrier struct form, or nil when the form is not a newtype carrier.
def xa_nt_carrier_spec(f):
    if (pairp(f) and
        symbolp(head(f)) and
        al_truthy(xa_str_in(str(head(f)), "struct", "defstruct")) and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        (tail(tail(tail(f))) is None)):
        sp = nth(2, f)
        if (pairp(sp) and symbolp(head(sp)) and pairp(tail(sp)) and al_truthy(xa_nt_marker_p(nth(1, sp)))):
            return sp
        else:
            return None
    else:
        return None

# True when a top-level form is a newtype carrier struct.
def xa_nt_carrier_p(f):
    return al_bool((not (xa_nt_carrier_spec(f) is None)))

# Validates a carrier's base and field name like the declaration it stands for (its header may be
# module-qualified by now); returns it.
def xa_nt_chk_carrier(f):
    sp = xa_nt_carrier_spec(f)
    _b = xa_nt_chk_base(nth(1, nth(1, sp)))
    _f = xa_nt_chk_field([head(sp)])
    return f

# The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier.
def xa_nt_meta(f):
    hdr = nth(1, f)
    sp = xa_nt_carrier_spec(f)
    nstr = string_downcase(str((head(hdr) if pairp(hdr) else hdr)))
    tps = (xa_nt_meta_tparams(tail(hdr), None) if pairp(hdr) else None)
    pred = ([nth(2, sp)] if pairp(tail(tail(sp))) else None)
    return [
        sym("__xa_newtype_meta"),
        nstr,
        xa_list_len(tps),
        tps,
        nth(1, nth(1, sp)),
        string_downcase(str(head(sp))),
        pred
    ]

# Lowercased parameter names of a header, effect parameters spelled with their `!`.
def xa_nt_meta_tparams(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        en = xa_eff_token_name(head(ps))
        return xa_nt_meta_tparams(tail(ps), cons((("!" + en) if stringp(en) else string_downcase(str(head(ps)))), acc))

# True when a form is a well-shaped seven-element newtype record.
def xa_nt_meta_form_p(f):
    return (
        pairp(f) and
        (
            symbolp(head(f)) and
            (
                al_equal(str(head(f)), "__xa_newtype_meta") and
                (al_equal(xa_list_len(f), 7) and (stringp(nth(1, f)) and numberp(nth(2, f))))
            )
        )
    )

# Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail).
def xa_nt_collect_metas(forms, tbl):
    if (pairp(forms) is None):
        return tbl
    else:
        f = head(forms)
        m = (xa_nt_meta(xa_nt_chk_carrier(f)) if al_truthy(xa_nt_carrier_p(f)) else (f if al_truthy(xa_nt_meta_form_p(f)) else None))
        return xa_nt_collect_metas(tail(forms), (tbl if (m is None) else xa_sb_put((" ?ntmeta:" + nth(1, m)), tail(m), tbl)))

# Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype.
def xa_nt_step_name(t0, tbl):
    s = (string_downcase(str(t0)) if (symbolp(t0) and (not (t0 is None))) else (string_downcase(str(head(t0))) if (pairp(t0) and symbolp(head(t0)) and (not (head(t0) is None))) else None))
    if (stringp(s) and (not (xa_sb_get_val((" ?ntmeta:" + s), tbl) is None))):
        return s
    else:
        return None

# True when raw type `t0` mentions one of the header parameter names `tps`.
def xa_nt_mentions_p(stk, tps):
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(member(string_downcase(str(head(stk))), tps))):
        return True
    elif (pairp(head(stk)) and al_truthy(xa_asm_proper_list_p(head(stk)))):
        return xa_nt_mentions_p(xa_rev_prepend(head(stk), tail(stk)), tps)
    else:
        return xa_nt_mentions_p(tail(stk), tps)

# Plain (non-effect) parameter names of a newtype record.
def xa_nt_plain_tps(tps, acc):
    if (tps is None):
        return reverse(acc)
    elif (stringp(head(tps)) and (al_len(head(tps)) > 0) and al_equal(al_at(head(tps), 0), 33)):
        return xa_nt_plain_tps(tail(tps), acc)
    else:
        return xa_nt_plain_tps(tail(tps), cons(head(tps), acc))

# Formats a cycle path `a -> b -> ... -> a` for message 16.
def xa_nt_fmt_path(path, acc):
    if (path is None):
        return acc
    else:
        return xa_nt_fmt_path(tail(path), (head(path) if al_equal(acc, "") else (head(path) + (" -> " + acc))))

# Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`.
def xa_nt_resolve_chain(n, tbl, seen):
    if al_truthy(member(n, seen)):
        return xa_nt_err(("cyclic newtype definition " + xa_nt_fmt_path(cons(n, seen), "")))
    else:
        m = xa_sb_get_val((" ?ntmeta:" + n), tbl)
        tps = nth(2, m)
        base = nth(3, m)
        nx = xa_nt_step_name(base, tbl)
        if (not (nx is None)):
            return xa_nt_resolve_chain_next(nx, base, tps, tbl, cons(n, seen))
        elif al_truthy(xa_nt_affine_raw_p(base)):
            return base
        elif ((not (tps is None)) and al_truthy(xa_nt_mentions_p([base], xa_nt_plain_tps(tps, None)))):
            return sym("any")
        else:
            return base

# Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
# parameter-mentioning application of a non-affine newtype erases to `any`.
def xa_nt_resolve_chain_next(nx, base, tps, tbl, seen):
    r = xa_nt_resolve_chain(nx, tbl, seen)
    if (al_truthy(xa_nt_affine_raw_p(r)) or
        (tps is None) or
        (xa_nt_mentions_p([base], xa_nt_plain_tps(tps, None)) is None)):
        return r
    else:
        return sym("any")

# Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`.
def xa_nt_code_rk(raw):
    s = (string_downcase(str(raw)) if (symbolp(raw) and (not (raw is None))) else "")
    if al_truthy(xa_str_in(s, "f64", "float")):
        return "f"
    elif al_truthy(xa_str_in(s, "i64", "fixnum")):
        return "i"
    else:
        return "o"

# True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine.
def xa_nt_affine_raw_p(raw):
    h = (raw if symbolp(raw) else (head(raw) if pairp(raw) else None))
    return (
        symbolp(h) and
        (
            al_bool((not (h is None))) and
            (al_bool((al_len(str(h)) > 1)) and al_equal(al_at(str(h), 0), 33))
        )
    )

# Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`.
def xa_nt_seed_reps(names, tbl):
    if (names is None):
        return tbl
    else:
        raw = xa_nt_resolve_chain(head(names), tbl, None)
        return xa_nt_seed_reps(tail(names), xa_sb_put((" ?ntrep:" + head(names)), [raw, xa_nt_code_rk(raw), xa_nt_affine_raw_p(raw)], tbl))

# Newtype names declared or imported by `forms`.
def xa_nt_names(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        return xa_nt_names(tail(forms), (cons(nth(1, xa_nt_meta(f)), acc) if al_truthy(xa_nt_carrier_p(f)) else (cons(nth(1, f), acc) if al_truthy(xa_nt_meta_form_p(f)) else acc)))

# Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op).
def xa_nt_collect_bases(forms, tbl):
    names = xa_nt_names(forms, None)
    if (names is None):
        return tbl
    else:
        t1 = xa_sb_put(" ?nt", True, xa_nt_collect_metas(forms, tbl))
        return xa_nt_seed_reps(names, t1)

# Header, newtype and body collection in one call, the shared entry of the macro and interface front ends.
def xa_nt_collect_all(forms, stbl, alltp):
    return xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, xa_mac_collect_hdrs(forms, stbl, alltp)))

# Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
# type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
def xa_nt_collect_bodies(forms, tbl):
    return xa_mac_collect_bodies(xa_nt_rw_forms(forms, tbl), tbl)

# Unwraps a module-flattened `(__xa_mod_top owner form)` to its form.
def xa_nt_unwrap_top(f):
    if (pairp(f) and
        symbolp(head(f)) and
        al_equal(str(head(f)), "__xa_mod_top") and
        pairp(tail(f)) and
        pairp(tail(tail(f)))):
        return nth(2, f)
    else:
        return f

# Newtype record forms of an expanded form list (module wrappers unwrapped).
def xa_nt_meta_forms(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = xa_nt_unwrap_top(head(forms))
        return xa_nt_meta_forms(tail(forms), (cons(f, acc) if al_truthy(xa_nt_meta_form_p(f)) else acc))

# Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters).
def xa_nt_seed_typmeta(ms, st):
    if (ms is None):
        return st
    else:
        m = head(ms)
        ntp = nth(2, m)
        tps = nth(3, m)
        st1 = xa_sb_put((" ?typmeta:" + nth(1, m)), [ntp, tps, [nth(4, m)], None], st)
        st2 = (xa_sb_put(" ?has_gen", True, st1) if ((ntp > 0) or (not (nth(6, m) is None))) else st1)
        oldall = xa_sb_get_val(" ?all_tparams", st2)
        st3 = (
            st2
            if (tps is None)
            else xa_sb_put(" ?all_tparams", xa_str_list_to_avl(xa_nt_plain_tps(tps, None), oldall), st2)
        )
        return xa_nt_seed_typmeta(tail(ms), st3)

# Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
# newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
# and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
def xa_nt_scan_seed(forms, mod):
    ms = xa_nt_meta_forms(forms, None)
    tt = xa_cmod_typtbl(mod)
    st = (None if (tt is None) else head(tail(tt)))
    imp = xa_nt_imported_names(st, ms)
    if ((ms is None) and (imp is None)):
        return mod
    elif (ms is None):
        _hr = xa_nt_chk_helper_redefs(forms, st, None, None, xa_nt_helper_seed(imp, st, None), None, None)
        return mod
    else:
        ft = (None if (tt is None) else head(tt))
        st1 = xa_nt_collect_bases(ms, st)
        _hr = xa_nt_chk_helper_redefs(forms, st1, None, None, xa_nt_helper_seed(imp, st1, None), None, None)
        st2 = xa_sb_put(" ?nt_names", xa_append_fast(xa_nt_names(ms, None), imp), xa_nt_seed_typmeta(ms, st1))
        return xa_cmod_set_typtbl(mod, [ft, st2])

# Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
# compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
def xa_nt_imported_names(st, ms):
    ns = (None if (st is None) else xa_sb_get_val(" ?nt_names", st))
    if (pairp(ns) is None):
        return None
    else:
        return xa_nt_drop_names(ns, xa_nt_names(ms, None), None)

# Names of `ns` that are not members of `local`, in order.
def xa_nt_drop_names(ns, local, acc):
    if (pairp(ns) is None):
        return reverse(acc)
    elif al_truthy(member(head(ns), local)):
        return xa_nt_drop_names(tail(ns), local, acc)
    else:
        return xa_nt_drop_names(tail(ns), local, cons(head(ns), acc))

# Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones.
def xa_nt_helper_seed(ns, st, hm):
    if (ns is None):
        return hm
    else:
        return xa_nt_helper_seed(tail(ns), st, xa_air_l_scc_store_eff(xa_nt_helper_names(head(ns), st), head(ns), hm))

# Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
# `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
def xa_nt_helper_names(n, st):
    m = xa_sb_get_val((" ?ntmeta:" + n), st)
    rep = xa_nt_rep(n, st)
    fld = nth(4, m)
    mp = xa_split_mod_prefix(n)
    tl = [(n + ("-" + fld)), (n + ("-with-" + fld))]
    mk = (head(mp) + ("make-" + tail(mp)))
    if (pairp(rep) and al_truthy(nth(2, rep))):
        return cons(mk, tl)
    else:
        return cons(mk, cons((n + "-p"), tl))

# Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil.
def xa_nt_defun_name(f):
    if (pairp(f) and
        symbolp(head(f)) and
        al_truthy(xa_str_in(str(head(f)), "defun", "defun-local")) and
        pairp(tail(f))):
        h = xa_def_hdr_name(nth(1, f))
        if (symbolp(h) and (not (h is None))):
            return string_downcase(str(h))
        else:
            return None
    else:
        return None

# Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
# struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
# them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
# expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
# `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
# (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
def xa_nt_chk_helper_redefs(forms, st, pend, own, hm, defs, instd):
    if (pairp(forms) is None):
        if (hm is None):
            return True
        else:
            return xa_nt_chk_helper_hits(reverse(defs), hm)
    else:
        f = xa_nt_unwrap_top(head(forms))
        dn = (None if al_truthy(instd) else xa_nt_defun_name(f))
        if (pairp(f) and al_equal(head(f), sym("__xa_std_begin"))):
            return xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, True)
        elif (pairp(f) and al_equal(head(f), sym("__xa_std_end"))):
            return xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, None)
        elif al_truthy(instd):
            return xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, True)
        elif al_truthy(xa_nt_meta_form_p(f)):
            return xa_nt_chk_helper_redefs(tail(forms), st, xa_nt_helper_names(nth(1, f), st), nth(1, f), hm, defs, None)
        elif (stringp(dn) and pairp(pend) and al_equal(dn, head(pend))):
            if al_truthy(xa_sb_has_p(dn, hm)):
                return xa_nt_helper_clash(dn, own)
            else:
                return xa_nt_chk_helper_redefs(tail(forms), st, tail(pend), own, xa_sb_put(dn, own, hm), defs, None)
        elif stringp(dn):
            return xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, cons(dn, defs), None)
        else:
            return xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, None)

# Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises.
def xa_nt_chk_helper_hits(ds, hm):
    if (ds is None):
        return True
    elif al_truthy(xa_sb_has_p(head(ds), hm)):
        return xa_nt_helper_clash(head(ds), xa_sb_get_val(head(ds), hm))
    else:
        return xa_nt_chk_helper_hits(tail(ds), hm)

# Raises the helper collision diagnostic for generated name `h` of newtype `n`.
def xa_nt_helper_clash(h, n):
    return xa_nt_err(("helper " + (h + (" of newtype " + (n + (" collides with another definition of " + (h + " in this unit")))))))

# Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`).
def xa_nt_genfn_count(f, mod):
    tt = xa_cmod_typtbl(mod)
    rep = xa_nt_rep(nth(1, f), (None if (tt is None) else head(tail(tt))))
    if (pairp(rep) and al_truthy(nth(2, rep))):
        return 3
    else:
        return 4

# ` ?ntrep:<n>` record of a newtype name, or nil.
def xa_nt_rep(n, tbl):
    if ((tbl is None) or (stringp(n) is None)):
        return None
    else:
        return xa_sb_get_val((" ?ntrep:" + n), tbl)

# Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
# predicate for a struct or ADT base, `t` when the base erases to `any`.
def xa_nt_rep_test(v, raw, tbl):
    code = xa_norm_type_in(raw, None, None, None, None)
    pg = ([sym("__xa_b_fixnump"), v] if (al_equal(code, 1) or al_equal(code, "i64")) else (xa_air_l_cmod_prim_guard_expr(v, code) if stringp(code) else None))
    if (not (pg is None)):
        return pg
    elif (stringp(code) and al_truthy(xa_typ_is_struct_p(code))):
        return [string_to_symbol((al_sub(code, 7, al_len(code)) + "-p")), v]
    else:
        return True

# Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
# struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
def xa_nt_raw_read(refop, idx, sp, stbl):
    rd = [refop, sym("__xa_sv"), idx]
    ft = (nth(1, sp) if (pairp(sp) and pairp(tail(sp))) else None)
    if (symbolp(refop) and
        al_truthy(xa_str_in(str(refop), "__xa_raw_f64_ref", "__xa_raw_i64_ref")) and
        (not (ft is None)) and
        (not (xa_nt_step_name(ft, stbl) is None))):
        return [sym("__xa_ntwrap"), [sym("quote"), ft], rd]
    else:
        return rd

# Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header.
def xa_nt_tpsyms(hdr):
    if pairp(hdr):
        return tail(hdr)
    else:
        return None

# Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast.
def xa_nt_mk_fn(nstr, hdr, sp):
    mp = xa_split_mod_prefix(nstr)
    mksym = string_to_symbol((head(mp) + ("make-" + tail(mp))))
    par = xa_ref_mk_param([head(sp), nth(1, nth(1, sp)), xa_nth_safe(2, sp)])
    return xa_mac_gen_defun(
        mksym,
        xa_nt_tpsyms(hdr),
        [xa_nt_strip_nil(par)],
        hdr,
        [sym("__xa_ntwrap"), [sym("quote"), hdr], head(sp)]
    )

# Drops a trailing nil predicate slot from a three-element parameter spec.
def xa_nt_strip_nil(par):
    if (pairp(par) and al_equal(xa_list_len(par), 3) and (nth(2, par) is None)):
        return [head(par), nth(1, par)]
    else:
        return par

# Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`.
def xa_nt_acc_fn(nstr, hdr, sp):
    fstr = string_downcase(str(head(sp)))
    accsym = string_to_symbol((nstr + ("-" + fstr)))
    base = nth(1, nth(1, sp))
    fsp = ([head(sp), base, nth(2, sp)] if pairp(tail(tail(sp))) else [head(sp), base])
    return xa_mac_gen_defun_pure(
        accsym,
        xa_nt_tpsyms(hdr),
        [[sym("__xa_sv"), hdr]],
        xa_ref_acc_ret(fsp),
        [sym("__xa_ntunwrap"), [sym("quote"), base], sym("__xa_sv")]
    )

# Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor.
def xa_nt_with_fn(nstr, hdr, sp):
    fstr = string_downcase(str(head(sp)))
    updsym = string_to_symbol((nstr + ("-with-" + fstr)))
    base = nth(1, nth(1, sp))
    fsp = ([head(sp), base, nth(2, sp)] if pairp(tail(tail(sp))) else [head(sp), base])
    return xa_mac_gen_defun(
        updsym,
        xa_nt_tpsyms(hdr),
        [[sym("__xa_sv"), hdr], xa_ref_upd_param(fsp, sym("__xa_snv"))],
        hdr,
        [sym("__xa_ntwrap"), [sym("quote"), hdr], sym("__xa_snv")]
    )

# Predicate `<n>-p`: the representation test of the erased base only, never the refinement.
def xa_nt_pred_fn(nstr, raw, tbl):
    return [
        sym("defun"),
        string_to_symbol((nstr + "-p")),
        [sym("v")],
        sym("->"),
        sym("bool"),
        xa_nt_rep_test(sym("v"), raw, tbl)
    ]

# Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`).
def xa_nt_expand_decl(form, stbl, acc):
    hdr = nth(1, form)
    sp = xa_nt_carrier_spec(form)
    meta = xa_nt_meta(form)
    nstr = nth(1, meta)
    rep = xa_nt_rep(nstr, stbl)
    raw = (sym("any") if (rep is None) else head(rep))
    a1 = cons(xa_nt_rw_expr(xa_nt_mk_fn(nstr, hdr, sp), stbl), cons(meta, acc))
    a2 = (a1 if (pairp(rep) and al_truthy(nth(2, rep))) else cons(xa_nt_pred_fn(nstr, raw, stbl), a1))
    return cons(
        xa_nt_rw_expr(xa_nt_with_fn(nstr, hdr, sp), stbl),
        cons(xa_nt_rw_expr(xa_nt_acc_fn(nstr, hdr, sp), stbl), a2)
    )

# Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`.
def xa_nt_code(s, tbl):
    rep = xa_nt_rep(s, tbl)
    if (rep is None):
        return None
    else:
        return ("nt:" + (s + (":" + nth(1, rep))))

# Nominal code of a raw type head (symbol or application), or nil.
def xa_nt_code_of_raw(typ, tbl):
    if (tbl is None):
        return None
    elif (xa_sb_has_p(" ?nt", tbl) is None):
        return None
    elif (symbolp(typ) and (not (typ is None))):
        return xa_nt_code(string_downcase(str(typ)), tbl)
    elif (pairp(typ) and symbolp(head(typ)) and (not (head(typ) is None))):
        return xa_nt_code(string_downcase(str(head(typ))), tbl)
    else:
        return None

# Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased.
def xa_nt_norm_code(typ, tbl):
    if al_truthy(xa_sb_has_p(" ?nt_erased", tbl)):
        return xa_nte_name_code(string_downcase(str((head(typ) if pairp(typ) else typ))), tbl)
    else:
        return xa_nt_code_of_raw(typ, tbl)

# True for a nominal newtype code string.
def xa_nt_code_p(c):
    return ((string_eq_at(c, 0, "nt:") if (al_len(c) > 5) else None) if stringp(c) else None)

# Newtype name inside a nominal code.
def xa_nt_code_name(c):
    e = (al_len(c) - 2)
    return al_sub(c, 3, e)

# Representation class letter of a nominal code.
def xa_nt_code_cls(c):
    return al_sub(c, (al_len(c) - 1), al_len(c))

# True for the two internal casts.
def xa_nt_cast_head_p(hn):
    return (al_equal(hn, "__xa_ntwrap") or al_equal(hn, "__xa_ntunwrap"))

# Raw type quoted in a cast's first argument.
def xa_nt_cast_type(args):
    a = head(args)
    if (pairp(a) and symbolp(head(a)) and al_equal(str(head(a)), "quote")):
        return nth(1, a)
    else:
        return a

# Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
# helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
def xa_nt_cast_code(args, st, fn):
    tps = xa_nt_fn_plain_tps(fn, st)
    return xa_norm_type_in(
        xa_nt_cast_type(args),
        st,
        True,
        (None if (tps is None) else xa_str_list_to_avl(tps, None)),
        True
    )

# Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil.
def xa_nt_fn_plain_tps(fn, st):
    if ((st is None) or (stringp(fn) is None)):
        return None
    else:
        return xa_nt_plain_tps(xa_sb_get_val((" ?gfntp:" + fn), st), None)

# Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
# holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
# which `sym` contains (`xa-nt-cls-overlap-p`).
def xa_nt_code_cls_of(c):
    if al_equal(c, 1):
        return "i"
    elif (al_equal(c, 0) or (stringp(c) is None)):
        return "*"
    elif al_equal(c, "f64"):
        return "f"
    elif (al_truthy(xa_str_in(c, "int", "num", "number")) or al_truthy(xa_typ_is_opt_p(c))):
        return "*"
    elif al_truthy(xa_str_in(c, "sym", "bool")):
        return "sym"
    elif al_truthy(xa_str_in(c, "list", "pair")):
        return "pair"
    elif (al_truthy(xa_str_in(c, "vec", "pvec", "tuple")) or
        al_truthy(xa_typ_is_struct_p(c)) or
        al_truthy(string_eq_at(c, 0, "tup:")) or
        al_truthy(string_eq_at(c, 0, "vecn:"))):
        return "vec"
    elif al_truthy(xa_typ_rec_code_p(c)):
        return "map"
    else:
        return c

# Disjointness class of one mono member, reading a nominal code through its erased base.
def xa_nt_member_cls(c, st):
    if al_truthy(xa_nt_code_p(c)):
        rep = xa_nt_rep(xa_nt_code_name(c), st)
        if (rep is None):
            return "*"
        else:
            return xa_nt_code_cls_of(xa_norm_type_in(head(rep), None, None, None, None))
    else:
        return xa_nt_code_cls_of(c)

# Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms).
def xa_nt_members(c):
    if (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf")))):
        return tail(c)
    elif (pairp(c) and al_eq(head(c), sym("opt"))):
        return cons("nil", xa_nt_members_inner(tail(c)))
    elif al_truthy(xa_typ_is_opt_p(c)):
        return ["nil", xa_typ_opt_inner(c)]
    else:
        return [c]

# Members of the inner code of a nullable descriptor.
def xa_nt_members_inner(c):
    if (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf")))):
        return tail(c)
    else:
        return [c]

# First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil.
def xa_nt_overlap(ms, self, cls, st):
    if (ms is None):
        return None
    elif al_equal(head(ms), self):
        return xa_nt_overlap(tail(ms), self, cls, st)
    elif al_equal(head(ms), "nil"):
        if al_truthy(xa_str_in(cls, "sym", "pair", "*")):
            return "nil"
        else:
            return xa_nt_overlap(tail(ms), self, cls, st)
    else:
        mc = xa_nt_member_cls(head(ms), st)
        if al_truthy(xa_nt_cls_overlap_p(mc, cls)):
            return head(ms)
        else:
            return xa_nt_overlap(tail(ms), self, cls, st)

# True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol.
def xa_nt_cls_overlap_p(a, b):
    return (
        True
        if al_equal(a, "*")
        else (
            True
            if al_equal(b, "*")
            else (
                True
                if al_equal(a, b)
                else al_or(
                    (xa_sym_lit_p(b) if al_equal(a, "sym") else None),
                    lambda: (xa_sym_lit_p(a) if al_equal(b, "sym") else None)
                )
            )
        )
    )

# Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
# `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
# tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
def xa_nt_chk_pred_call(n, targ, st):
    self = xa_nt_code(n, st)
    cls = (
        "*"
        if al_truthy(xa_mty_nt_test_all_p(xa_nte_name_code(n, st)))
        else xa_nt_member_cls(self, st)
    )
    bad = (0 if al_equal(targ, 0) else xa_nt_overlap(xa_nt_members(targ), self, cls, st))
    if (bad is None):
        return True
    else:
        raise RuntimeError(("Type error: " + (n + ("-p cannot distinguish " + (n + (" from " + (xa_typ_name(xa_nt_disp(bad)) + "; newtypes are erased to their base representation, so test a tagged data type instead")))))))

# Displayable code: a nominal code prints as its newtype name.
def xa_nt_disp(c):
    if al_truthy(xa_nt_code_p(c)):
        return xa_nt_code_name(c)
    else:
        return c

# Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil.
def xa_nt_pred_name(hn, st):
    if (stringp(hn) and
        (al_len(hn) > 2) and
        al_truthy(string_eq_at(hn, (al_len(hn) - 2), "-p")) and
        al_truthy(xa_sb_has_p(" ?nt", st))):
        n = al_sub(hn, 0, (al_len(hn) - 2))
        rep = xa_nt_rep(n, st)
        if (pairp(rep) and (nth(2, rep) is None)):
            return n
        else:
            return None
    else:
        return None

# Message 12: a newtype predicate used as a first-class value.
def xa_nt_chk_pred_value(hn, st):
    n = xa_nt_pred_name(hn, st)
    if (n is None):
        return True
    else:
        raise RuntimeError(("Type error: newtype predicate " + (hn + " cannot be used as a value; its answer depends on the static type of its argument")))

# True when a mono code mentions a nominal newtype code anywhere.
def xa_nt_code_has_nt_p(c):
    if al_truthy(xa_nt_code_p(c)):
        return True
    elif al_truthy(xa_typ_is_opt_p(c)):
        return xa_nt_code_has_nt_p(xa_typ_opt_inner(c))
    elif pairp(c):
        return xa_nt_list_has_nt_p(tail(c))
    else:
        return None

# List form of `xa-nt-code-has-nt-p`.
def xa_nt_list_has_nt_p(xs):
    if (pairp(xs) is None):
        return xa_nt_code_has_nt_p(xs)
    elif al_truthy(xa_nt_code_has_nt_p(head(xs))):
        return True
    else:
        return xa_nt_list_has_nt_p(tail(xs))

# True when every member code is a known identity (no `any`, unknown or error member).
def xa_nt_all_known_p(ms):
    if (ms is None):
        return True
    elif (al_equal(head(ms), "nil") or al_truthy(xa_nt_known_p(head(ms)))):
        return xa_nt_all_known_p(tail(ms))
    else:
        return None

# True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping).
def xa_nt_member_in_p(a, m2):
    if (m2 is None):
        return None
    elif (al_equal(a, head(m2)) or al_truthy(xa_sym_mono_compat_p(a, head(m2)))):
        return True
    else:
        return xa_nt_member_in_p(a, tail(m2))

# True when the member lists share a member.
def xa_nt_common_p(m1, m2):
    if (m1 is None):
        return None
    elif al_truthy(xa_nt_member_in_p(head(m1), m2)):
        return True
    else:
        return xa_nt_common_p(tail(m1), m2)

# Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name.
def xa_nt_code_disp(c):
    n = xa_nt_ident(c)
    if ((not (n is None)) and al_equal(n, c)):
        return xa_nt_code_name(n)
    elif (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf")))):
        return ("(or" + (xa_nt_disp_list(tail(c), "") + ")"))
    else:
        return xa_typ_name(xa_nt_disp(c))

# Space-prefixed display names of member codes.
def xa_nt_disp_list(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_nt_disp_list(tail(ms), (acc + (" " + xa_nt_code_disp(head(ms)))))

# The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil.
def xa_nt_ident(c):
    if al_truthy(xa_nt_code_p(c)):
        return c
    elif (al_truthy(xa_typ_is_opt_p(c)) and al_truthy(xa_nt_code_p(xa_typ_opt_inner(c)))):
        return xa_typ_opt_inner(c)
    elif (pairp(c) and al_eq(head(c), sym("opt"))):
        return xa_nt_ident(tail(c))
    else:
        return None

# True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`.
def xa_nt_known_p(c):
    return (
        al_bool((not al_equal(c, 0))) and
        ((stringp(c) or al_equal(c, 1)) and al_bool((not al_truthy(xa_str_in(c, "nil", "__err__")))))
    )

# Message 13 for an equality builtin between two fully known static types with a newtype among them and no
# member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
def xa_nt_chk_eq_call(op, t1, t2):
    m1 = xa_nt_members(t1)
    m2 = xa_nt_members(t2)
    if ((al_truthy(xa_nt_list_has_nt_p(m1)) or al_truthy(xa_nt_list_has_nt_p(m2))) and
        al_truthy(xa_nt_all_known_p(m1)) and
        al_truthy(xa_nt_all_known_p(m2)) and
        (xa_nt_common_p(m1, m2) is None)):
        return xa_nt_eq_err(op, xa_nt_code_disp(t1), xa_nt_code_disp(t2))
    else:
        return True

# Raises message 13 with display names `d1` and `d2`.
def xa_nt_eq_err(op, d1, d2):
    raise RuntimeError(("Type error: " + (op + (" compares " + (d1 + (" with " + (d2 + "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type")))))))

# Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
# the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
def xa_nt_chk_case_mono(scrut, cls, env, state, v):
    st = nth(2, state)
    if ((st is None) or (xa_sb_has_p(" ?nt", st) is None)):
        return v
    else:
        ts = xa_typ_infer_val(scrut, env, state)
        n = xa_nt_ident(ts)
        opt_p = (al_bool((not (n is None))) and al_bool((not al_equal(n, ts))))
        lit = (None if (n is None) else xa_nt_case_lit(cls, opt_p))
        if (lit is None):
            return v
        else:
            return xa_nt_eq_err("case", xa_nt_code_name(n), lit)

# Type name of the first disallowed literal key among `case` clauses, else nil.
def xa_nt_case_lit(cls, opt_p):
    if (pairp(cls) is None):
        return None
    elif (pairp(head(cls)) is None):
        return xa_nt_case_lit(tail(cls), opt_p)
    else:
        k = xa_nt_lit_kind(head(head(cls)), opt_p)
        if (k is None):
            return xa_nt_case_lit(tail(cls), opt_p)
        else:
            return k

# Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all.
def xa_nt_lit_kind_elem(k, opt_p):
    if (k is None):
        if al_truthy(opt_p):
            return None
        else:
            return "nil"
    elif al_eq(k, True):
        return "bool"
    elif stringp(k):
        return "str"
    elif (numberp(k) and f64p(k)):
        return "f64"
    elif numberp(k):
        return "i64"
    elif symbolp(k):
        return ("'" + string_downcase(str(k)))
    else:
        return None

# Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`.
def xa_nt_lit_kind(k, opt_p):
    if (k is None):
        if al_truthy(opt_p):
            return None
        else:
            return "nil"
    elif al_eq(k, True):
        return None
    elif stringp(k):
        return "str"
    elif (numberp(k) and f64p(k)):
        return "f64"
    elif numberp(k):
        return "i64"
    elif symbolp(k):
        low = string_downcase(str(k))
        if al_truthy(xa_str_in(low, "else", "otherwise", "default", "t")):
            return None
        else:
            return ("'" + low)
    elif (pairp(k) and al_equal(xa_nt_head_name(k), "quote") and pairp(tail(k))):
        return xa_nt_lit_kind_elem(nth(1, k), opt_p)
    elif pairp(k):
        return xa_nt_lit_kind_list(k, opt_p)
    else:
        return None

# List form of `xa-nt-lit-kind-elem`.
def xa_nt_lit_kind_list(ks, opt_p):
    if (pairp(ks) is None):
        return None
    else:
        d = xa_nt_lit_kind_elem(head(ks), opt_p)
        if (d is None):
            return xa_nt_lit_kind_list(tail(ks), opt_p)
        else:
            return d

# Collection builtins that never apply to a newtype implicitly (message 19).
def xa_nt_coll_op_p(hn):
    return xa_str_in(
        hn,
        "at",
        "len",
        "put",
        "get",
        "has",
        "del",
        "vec-set",
        "vec-ref",
        "vec-len",
        "sub",
        "slice",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "string-length",
        "length",
        "first",
        "rest",
        "car",
        "cdr",
        "nth",
        "vec-push",
        "push"
    )

# Message 19: a collection builtin applied to a value of static newtype type.
def xa_nt_chk_coll_call(op, targ, st):
    n = xa_nt_ident(targ)
    if ((not (n is None)) and al_equal(n, targ)):
        nm = xa_nt_code_name(n)
        m = xa_sb_get_val((" ?ntmeta:" + nm), st)
        raise RuntimeError(("Type error: " + (op + (" cannot take newtype " + (nm + ("; unwrap it with " + (nm + ("-" + ((nth(4, m) if pairp(m) else "val") + " first")))))))))
    else:
        return True

# True for the equality builtins message 13 covers.
def xa_nt_eq_op_p(hn):
    return xa_str_in(hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq")

# True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate.
def xa_nt_refined_name_p(n, st, seen):
    m = xa_sb_get_val((" ?ntmeta:" + n), st)
    if ((pairp(m) is None) or al_truthy(member(n, seen))):
        return None
    elif (not (nth(5, m) is None)):
        return True
    else:
        nx = xa_nt_step_name(nth(3, m), st)
        if (nx is None):
            return None
        else:
            return xa_nt_refined_name_p(nx, st, cons(n, seen))

# Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
# `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
# declared over a refined one claims through its base in that table's fixpoint.
def xa_nt_refined_claims(keys, st0, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        m = (
            st0.get(k)
            if (stringp(k) and (al_len(k) > 9) and al_truthy(string_eq_at(k, 0, " ?ntmeta:")))
            else None
        )
        return xa_nt_refined_claims(tail(keys), st0, (
            xa_avl_put(al_sub(k, 9, al_len(k)), True, acc)
            if (pairp(m) and (not (nth(5, m) is None)))
            else acc
        ))

# Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
# containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
# ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
# parameter); a position the table does not cover is invariant.
def xa_nt_gref_var(name, idx, st):
    if (al_truthy(xa_gtrec_name_p(name)) or
        al_truthy(xa_str_in(name, "list", "vec", "pvec", "pair", "tuple", "map", "future"))):
        return sym("cov")
    elif al_equal(name, "pid"):
        return sym("inv")
    else:
        tv = xa_sb_get_val(" ?tvar", st)
        vs = (None if (tv is None) else xa_sb_get_val(name, tv))
        v = xa_nth_safe(idx, vs)
        if al_eq(v, sym("cov")):
            return sym("cov")
        elif al_eq(v, sym("contra")):
            return sym("contra")
        elif al_eq(v, sym("none")):
            return sym("none")
        else:
            return sym("inv")

# Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
# read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
# phantom one not at all.
def xa_nt_gref_push_g(name, args, idx, pos, st, rem):
    if (pairp(args) is None):
        return rem
    else:
        v = xa_nt_gref_var(name, idx, st)
        a = head(args)
        return xa_nt_gref_push_g(name, tail(args), (idx + 1), pos, st, (cons(cons(a, pos), rem) if al_eq(v, sym("cov")) else (cons(cons(a, al_bool((not al_truthy(pos)))), rem) if al_eq(v, sym("contra")) else (rem if al_eq(v, sym("none")) else cons(cons(a, True), cons(cons(a, None), rem))))))

# Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`.
def xa_nt_gref_push_pol(xs, pos, rem):
    if (pairp(xs) is None):
        return rem
    else:
        return xa_nt_gref_push_pol(tail(xs), pos, cons(cons(head(xs), pos), rem))

# Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
# position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
# elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
# that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
# an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
def xa_nt_gref_pol(stk, subst, st, n):
    if ((stk is None) or (n > xa_gtyp_size_lim())):
        return None
    else:
        d = xa_gtyp_deref(head(head(stk)), subst)
        pos = tail(head(stk))
        rem = tail(stk)
        if (al_truthy(pos) and
            al_truthy(xa_nt_code_p(d)) and
            al_truthy(xa_nt_refined_name_p(xa_nt_code_name(d), st, None))):
            return xa_nt_code_name(d)
        elif (pairp(d) is None):
            return xa_nt_gref_pol(rem, subst, st, (n + 1))
        elif (al_truthy(pos) and
            al_truthy(xa_str_in(head(d), "g", "m")) and
            stringp(nth(1, d)) and
            al_truthy(xa_nt_refined_name_p(nth(1, d), st, None))):
            return nth(1, d)
        elif al_truthy(xa_str_in(head(d), "g", "m")):
            return xa_nt_gref_pol(xa_nt_gref_push_g(nth(1, d), xa_nth_safe(2, d), 0, pos, st, rem), subst, st, (n + 1))
        elif al_equal(head(d), "fn"):
            return xa_nt_gref_pol(cons(
                cons(xa_nth_safe(2, d), pos),
                xa_nt_gref_push_pol(xa_nth_safe(1, d), al_bool((not al_truthy(pos))), rem)
            ), subst, st, (n + 1))
        elif al_truthy(xa_str_in(head(d), "or", "values")):
            return xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(1, d), pos, rem), subst, st, (n + 1))
        elif al_equal(head(d), "h"):
            return xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(2, d), pos, rem), subst, st, (n + 1))
        elif al_truthy(xa_str_in(head(d), "?", "u")):
            return xa_nt_gref_pol(xa_nt_gref_push_pol(tail(d), pos, rem), subst, st, (n + 1))
        elif al_equal(head(d), "vn"):
            return xa_nt_gref_pol(cons(cons(xa_nth_safe(2, d), pos), rem), subst, st, (n + 1))
        else:
            return xa_nt_gref_pol(rem, subst, st, (n + 1))

# Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
# refined one), or nil.
def xa_nt_gref_pos(t0, subst, st):
    return xa_nt_gref_pol([cons(t0, True)], subst, st, 0)

# Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
# container or a bare `fn`, any value could be passed there), or nil.
def xa_nt_gref_neg(t0, subst, st):
    return xa_nt_gref_pol([cons(t0, None)], subst, st, 0)

# True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown).
def xa_nt_gref_bare_name_p(d):
    return (
        xa_str_in(d, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future")
        if stringp(d)
        else None
    )

# True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
# expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
# vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
# `fn` against a function type.
def xa_nt_gref_bare_p(da, dk):
    if (al_truthy(xa_str_in(head(dk), "g", "m")) and al_truthy(xa_str_in(da, "pair", "list"))):
        return xa_str_in(nth(1, dk), "pair", "list")
    elif (al_truthy(xa_str_in(head(dk), "g", "m")) and al_truthy(xa_str_in(da, "vec", "tuple"))):
        return xa_str_in(nth(1, dk), "vec", "tuple")
    elif (al_truthy(xa_str_in(head(dk), "g", "m")) and al_equal(da, "map")):
        return (True if al_equal(nth(1, dk), "map") else xa_gtrec_name_p(nth(1, dk)))
    elif al_truthy(xa_str_in(head(dk), "g", "m")):
        return al_equal(da, nth(1, dk))
    elif al_equal(head(dk), "fn"):
        return al_equal(da, "fn")
    elif al_equal(head(dk), "vn"):
        return xa_str_in(da, "vec", "tuple")
    elif al_equal(head(dk), "h"):
        return al_equal(da, nth(1, dk))
    else:
        return None

# Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
# or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
# widened to `any` or a bare name while a function it holds expects a refined argument.
def xa_nt_gref_leaf(da, dk, subst, st):
    if (da is None):
        if (dk is None):
            return None
        else:
            return xa_nt_gref_pos(dk, subst, st)
    elif (dk is None):
        if pairp(da):
            return xa_nt_gref_neg(da, subst, st)
        else:
            return None
    elif (pairp(da) and al_truthy(xa_nt_gref_bare_name_p(dk))):
        return xa_nt_gref_neg(da, subst, st)
    elif (stringp(da) and pairp(dk) and al_truthy(xa_nt_gref_bare_p(da, dk))):
        return xa_nt_gref_pos(dk, subst, st)
    else:
        return None

# Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
# the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
# through a container element, record field, union member, option or function result, nor through the parameter of a
# function once the function is widened. Worklist of `(actual . expected)` pairs.
def xa_nt_gref_hole(stk, subst, st, n):
    if ((stk is None) or (n > xa_gtyp_size_lim())):
        return None
    else:
        da = xa_gtyp_deref(head(head(stk)), subst)
        dk = xa_gtyp_deref(tail(head(stk)), subst)
        hit = xa_nt_gref_leaf(da, dk, subst, st)
        if (hit is None):
            return xa_nt_gref_hole(xa_nt_gref_step(da, dk, subst, st, tail(stk)), subst, st, (n + 1))
        else:
            return hit

# Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
# pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
# argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
# expected type with every member, and an expected union every member with the actual (the value may be read as any).
def xa_nt_gref_step(da, dk, subst, st, rem):
    if (pairp(dk) is None):
        return rem
    elif al_equal(head(dk), "?"):
        return cons(cons((nth(1, da) if (pairp(da) and al_equal(head(da), "?")) else da), nth(1, dk)), rem)
    elif (pairp(da) and al_equal(head(da), "or")):
        return xa_nt_gref_push_pol(nth(1, da), dk, rem)
    elif al_equal(head(dk), "or"):
        return xa_nt_gref_to_each(da, nth(1, dk), rem)
    elif (pairp(da) is None):
        return rem
    elif al_equal(head(da), "?"):
        return cons(cons(nth(1, da), dk), rem)
    elif (al_truthy(xa_gtrec_term_p(da)) and al_truthy(xa_gtrec_term_p(dk))):
        return xa_nt_gref_rec_pairs(da, dk, subst, rem)
    elif (al_truthy(xa_str_in(head(da), "g", "m")) and
        al_truthy(xa_str_in(head(dk), "g", "m")) and
        al_equal(nth(1, da), nth(1, dk))):
        return xa_nt_gref_zip_g(nth(1, dk), xa_nth_safe(2, da), xa_nth_safe(2, dk), 0, st, rem)
    elif (al_equal(head(da), "fn") and al_equal(head(dk), "fn")):
        return cons(
            cons(xa_nth_safe(2, da), xa_nth_safe(2, dk)),
            xa_nt_gref_zip(xa_nth_safe(1, dk), xa_nth_safe(1, da), rem)
        )
    elif (al_equal(head(da), "values") and al_equal(head(dk), "values")):
        return xa_nt_gref_zip(nth(1, da), nth(1, dk), rem)
    else:
        return xa_nt_gref_elems(da, dk, subst, rem)

# Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
# `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
def xa_nt_gref_zip_g(name, as_, ks, idx, st, rem):
    if ((pairp(as_) is None) or (pairp(ks) is None)):
        return rem
    else:
        v = xa_nt_gref_var(name, idx, st)
        return xa_nt_gref_zip_g(name, tail(as_), tail(ks), (idx + 1), st, (cons(cons(head(as_), head(ks)), rem) if al_eq(v, sym("cov")) else (cons(cons(head(ks), head(as_)), rem) if al_eq(v, sym("contra")) else (rem if al_eq(v, sym("none")) else cons(cons(head(as_), head(ks)), cons(cons(head(ks), head(as_)), rem))))))

# Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
# key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
def xa_nt_gref_rec_pairs(da, dk, subst, rem):
    fa = xa_gtrec_flat(da, subst)
    fk = xa_gtrec_flat(dk, subst)
    c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fk), True, None, None, None)
    return xa_obj_wasm_bs(
        nth(1, c),
        (
            xa_nt_gref_unknown_fields(nth(3, c), rem)
            if (al_truthy(nth(1, fa)) and (nth(2, fa) is None))
            else rem
        )
    )

# Pushes `(any . T)` for the type `T` of every record field of `fs`.
def xa_nt_gref_unknown_fields(fs, rem):
    if (fs is None):
        return rem
    else:
        return xa_nt_gref_unknown_fields(tail(fs), cons(cons(None, nth(2, head(fs))), rem))

# Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
# length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
def xa_nt_gref_seq(d):
    if al_equal(head(d), "vn"):
        return ["hom", xa_nth_safe(2, d)]
    elif (al_equal(head(d), "h") and pairp(xa_nth_safe(2, d))):
        return cons("pos", nth(2, d))
    elif (al_truthy(xa_str_in(head(d), "g", "m")) and
        al_truthy(xa_str_in(nth(1, d), "vec", "list", "pvec")) and
        pairp(xa_nth_safe(2, d))):
        return ["hom", head(nth(2, d))]
    elif (al_truthy(xa_str_in(head(d), "g", "m")) and
        al_equal(nth(1, d), "tuple") and
        pairp(xa_nth_safe(2, d))):
        return cons("pos", nth(2, d))
    else:
        return None

# Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
# a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
# slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
# the value type of a map, either way round.
def xa_nt_gref_elems(da, dk, subst, rem):
    if (al_truthy(xa_nt_gref_app_p(da, "pair")) and al_truthy(xa_nt_gref_app_p(dk, "list"))):
        return cons(cons(head(nth(2, da)), head(nth(2, dk))), cons(cons(xa_nth_safe(1, nth(2, da)), dk), rem))
    elif (al_truthy(xa_nt_gref_app_p(da, "list")) and al_truthy(xa_nt_gref_app_p(dk, "pair"))):
        return cons(cons(head(nth(2, da)), head(nth(2, dk))), cons(cons(da, xa_nth_safe(1, nth(2, dk))), rem))
    elif (al_truthy(xa_gtrec_term_p(da)) and al_truthy(xa_nt_gref_app_p(dk, "map"))):
        return xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(da, subst)), None), xa_nth_safe(1, nth(2, dk)), rem)
    elif (al_truthy(xa_nt_gref_app_p(da, "map")) and al_truthy(xa_gtrec_term_p(dk))):
        return xa_nt_gref_to_each(xa_nth_safe(1, nth(2, da)), xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(dk, subst)), None), rem)
    else:
        return xa_nt_gref_seq_pairs(xa_nt_gref_seq(da), xa_nt_gref_seq(dk), rem)

# True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument.
def xa_nt_gref_app_p(d, name):
    return (
        (al_equal(nth(1, d), name) and pairp(xa_nth_safe(2, d)))
        if al_truthy(xa_str_in(head(d), "g", "m"))
        else None
    )

# Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`.
def xa_nt_gref_seq_pairs(sa, sk, rem):
    if ((sa is None) or (sk is None)):
        return rem
    elif al_equal(head(sk), "hom"):
        return xa_nt_gref_push_pol(tail(sa), nth(1, sk), rem)
    elif al_equal(head(sa), "hom"):
        return xa_nt_gref_to_each(nth(1, sa), tail(sk), rem)
    elif al_equal(xa_list_len(tail(sa)), xa_list_len(tail(sk))):
        return xa_nt_gref_zip(tail(sa), tail(sk), rem)
    else:
        return rem

# Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`.
def xa_nt_gref_to_each(a, ks, rem):
    if (pairp(ks) is None):
        return rem
    else:
        return xa_nt_gref_to_each(a, tail(ks), cons(cons(a, head(ks)), rem))

# Pushes the pairs of two term lists, position by position, onto `rem`.
def xa_nt_gref_zip(as_, ks, rem):
    if ((pairp(as_) is None) or (pairp(ks) is None)):
        return rem
    else:
        return xa_nt_gref_zip(tail(as_), tail(ks), cons(cons(head(as_), head(ks)), rem))

# Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
# `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
# of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
def xa_nt_gchk_refined(ta, tk, state, dyn):
    return xa_nt_gchk_refined_in(ta, tk, state[3], head(dyn))

# `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state).
def xa_nt_gchk_refined_in(ta, tk, st, subst):
    if ((st is None) or (xa_sb_has_p(" ?nt", st) is None)):
        return True
    else:
        n = xa_nt_gref_hole([cons(ta, tk)], subst, st, 0)
        if (n is None):
            return True
        else:
            mp = xa_split_mod_prefix(n)
            raise RuntimeError(("Type error: a value of type any cannot flow into refined newtype " + (n + ("; construct it with " + (head(mp) + ("make-" + tail(mp)))))))

# `xa-nt-gchk-refined` over argument and parameter term lists.
def xa_nt_gchk_refined_args(args, exps, state, dyn):
    if ((pairp(args) is None) or (pairp(exps) is None)):
        return True
    else:
        _r = xa_nt_gchk_refined(head(args), head(exps), state, dyn)
        return xa_nt_gchk_refined_args(tail(args), tail(exps), state, dyn)

# `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature).
def xa_nt_gchk_refined_unk(args, state, dyn):
    if (pairp(args) is None):
        return True
    else:
        _r = xa_nt_gchk_refined(head(args), None, state, dyn)
        return xa_nt_gchk_refined_unk(tail(args), state, dyn)

# Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise.
def xa_nt_chk_sym_val(expr, env, st):
    if (symbolp(expr) and
        (not (expr is None)) and
        al_truthy(xa_sb_has_p(" ?nt", st)) and
        (xa_sb_has_p(str(expr), env) is None)):
        return xa_nt_chk_pred_value(string_downcase(str(expr)), st)
    else:
        return True

# Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
# (arguments and the expected result); a module without newtypes returns t at once.
def xa_nt_chk_mono_call(hn, args, expr, env, exp, state):
    st = nth(2, state)
    if ((st is None) or (xa_sb_has_p(" ?nt", st) is None) or al_truthy(xa_sb_has_p(hn, env))):
        return True
    else:
        pn = xa_nt_pred_name(hn, st)
        fhit = xa_sb_get_val(hn, nth(1, state))
        _p = (
            xa_nt_chk_pred_call(pn, xa_typ_infer_val(head(args), env, state), st)
            if ((not (pn is None)) and pairp(args) and (tail(args) is None))
            else True
        )
        _e = (
            xa_nt_chk_eq_call(xa_bi_name(hn), xa_typ_infer_val(head(args), env, state), xa_typ_infer_val(nth(1, args), env, state))
            if (al_truthy(xa_nt_eq_op_p(xa_bi_name(hn))) and
                pairp(args) and
                pairp(tail(args)) and
                (tail(tail(args)) is None))
            else True
        )
        if ((fhit is None) and pairp(args) and al_truthy(xa_nt_coll_op_p(xa_bi_name(hn)))):
            return xa_nt_chk_coll_call(xa_bi_name(hn), xa_typ_infer_val(head(args), env, state), st)
        else:
            return True

# Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
# `0` for unknown, parametric and unification terms.
def xa_nt_gmember_code(t0, st):
    if (t0 is None):
        return 0
    elif al_equal(t0, "i64"):
        return 1
    elif stringp(t0):
        return t0
    elif (pairp(t0) and al_equal(head(t0), "g") and stringp(nth(1, t0))):
        c = xa_nt_code(nth(1, t0), st)
        if (not (c is None)):
            return c
        elif al_truthy(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple")):
            return nth(1, t0)
        elif al_truthy(xa_gtrec_name_p(nth(1, t0))):
            return "map"
        else:
            return ("struct:" + nth(1, t0))
    elif (pairp(t0) and al_equal(head(t0), "fn")):
        return "fn"
    else:
        return 0

# Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept).
def xa_nt_gcode(t0, dyn, st):
    d = xa_gtyp_deref(t0, head(dyn))
    if (pairp(d) and al_equal(head(d), "?")):
        return cons(sym("or"), cons("nil", xa_nt_gcode_list([nth(1, d)], dyn, st, None)))
    elif (pairp(d) and al_equal(head(d), "or") and pairp(tail(d))):
        return cons(sym("or"), xa_nt_gcode_list(nth(1, d), dyn, st, None))
    else:
        return xa_nt_gmember_code(d, st)

# Member codes of a list of generic terms, flattening nested unions.
def xa_nt_gcode_list(ts, dyn, st, acc):
    if (pairp(ts) is None):
        return reverse(acc)
    else:
        c = xa_nt_gcode(head(ts), dyn, st)
        return xa_nt_gcode_list(tail(ts), dyn, st, (xa_rev_prepend(tail(c), acc) if (pairp(c) and al_eq(head(c), sym("or"))) else cons(c, acc)))

# Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility.
def xa_nt_gchk_call(hn, argc, arg_vals, state, dyn):
    st = state[3]
    if ((st is None) or (xa_sb_has_p(" ?nt", st) is None)):
        return True
    elif (al_equal(argc, 2) and al_truthy(xa_nt_eq_op_p(hn))):
        return xa_nt_chk_eq_call(hn, xa_nt_geq_code(head(arg_vals), dyn, st), xa_nt_geq_code(nth(1, arg_vals), dyn, st))
    elif (al_equal(argc, 2) and (al_equal(hn, "apply") or al_equal(hn, "spawn"))):
        return xa_nt_gchk_apply(head(arg_vals), nth(1, arg_vals), state, dyn)
    elif ((argc > 0) and al_truthy(xa_nt_coll_op_p(hn)) and (xa_sb_has_p((" ?gfn:" + hn), st) is None)):
        return xa_nt_chk_coll_call(hn, xa_nt_gcode(head(arg_vals), dyn, st), st)
    elif (al_equal(argc, 1) and (not (xa_nt_pred_name(hn, st) is None))):
        c = xa_nt_gcode(head(arg_vals), dyn, st)
        return xa_nt_chk_pred_call(xa_nt_pred_name(hn, st), (0 if (pairp(c) and al_truthy(member(0, tail(c)))) else c), st)
    else:
        return True

# Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
# newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
# each of them is checked against every parameter; one with no recorded elements holds unknown ones.
def xa_nt_gchk_apply(ft, lt, state, dyn):
    df = xa_gtyp_deref(ft, head(dyn))
    dl = xa_gtyp_deref(lt, head(dyn))
    els = ([head(nth(2, dl))] if (pairp(dl) and al_equal(head(dl), "g") and pairp(tail(tail(dl))) and pairp(nth(2, dl))) else (nth(2, dl) if (pairp(dl) and al_equal(head(dl), "h") and pairp(xa_nth_safe(2, dl))) else [None]))
    if (pairp(df) and al_equal(head(df), "fn") and pairp(tail(df))):
        return xa_nt_gchk_refined_els(els, nth(1, df), state, dyn)
    else:
        return True

# `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`.
def xa_nt_gchk_refined_els(els, exps, state, dyn):
    if (pairp(els) is None):
        return True
    else:
        _r = xa_nt_gchk_refined_all(head(els), exps, state, dyn)
        return xa_nt_gchk_refined_els(tail(els), exps, state, dyn)

# `xa-nt-gchk-refined` of one actual term against every expected term of a list.
def xa_nt_gchk_refined_all(ta, exps, state, dyn):
    if (pairp(exps) is None):
        return True
    else:
        _r = xa_nt_gchk_refined(ta, head(exps), state, dyn)
        return xa_nt_gchk_refined_all(ta, tail(exps), state, dyn)

# Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
# `(id order)` are different identities), everything else is `xa-nt-gcode`.
def xa_nt_geq_code(t0, dyn, st):
    d = xa_gtyp_deref(t0, head(dyn))
    if (pairp(d) and
        al_equal(head(d), "g") and
        stringp(nth(1, d)) and
        pairp(tail(tail(d))) and
        pairp(nth(2, d)) and
        (not (xa_nt_rep(nth(1, d), st) is None))):
        f = xa_gtyp_fmt_eval(d, head(dyn), None)
        c = xa_nt_code(nth(1, d), st)
        if ((string_find(f, "?", 0) >= 0) or (string_find(f, "any", 0) >= 0)):
            return c
        else:
            return ("nt:" + (xa_nt_strip_struct_pfx(f, "") + al_sub(c, (al_len(c) - 2), al_len(c))))
    else:
        return xa_nt_gcode(t0, dyn, st)

# Display text with every `struct:` prefix removed.
def xa_nt_strip_struct_pfx(s, acc):
    i = string_find(s, "struct:", 0)
    if (i < 0):
        return (acc + s)
    else:
        return xa_nt_strip_struct_pfx(al_sub(s, (i + 7), al_len(s)), (acc + al_sub(s, 0, i)))

# Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
# parameters read as their rigid skolems even where a declared nullary type shares one's name.
def xa_nt_gcast_term(args, state):
    st0 = state[3]
    tps = xa_nt_fn_plain_tps(state[0], st0)
    return xa_gtyp_raw_eval(
        xa_nt_cast_type(args),
        (None if (tps is None) else xa_gtyp_skolem_tmap(tps, None)),
        st0,
        None
    )

# True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`.
def xa_nt_ntu_p(t0):
    return (
        pairp(t0) and
        (
            symbolp(head(t0)) and
            (
                al_bool((not (head(t0) is None))) and
                (al_equal(str(head(t0)), "__xa_ntu") and (pairp(tail(t0)) and pairp(tail(tail(t0)))))
            )
        )
    )

# True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`.
def xa_nt_ntb_p(t0):
    return (
        pairp(t0) and
        (
            symbolp(head(t0)) and
            (
                al_bool((not (head(t0) is None))) and
                (al_equal(str(head(t0)), "__xa_ntb") and (pairp(tail(t0)) and pairp(tail(tail(t0)))))
            )
        )
    )

# The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`).
def xa_nt_amp_of(b):
    h = (head(b) if pairp(b) else b)
    a = string_to_symbol(("&" + al_sub(str(h), 1, al_len(str(h)))))
    if pairp(b):
        return cons(a, tail(b))
    else:
        return a

# Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
# (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
def xa_nt_rw_ref(n, raw, pfx, stbl):
    rep = xa_nt_rep(n, stbl)
    aff = (nth(2, rep) if pairp(rep) else None)
    if (al_equal(pfx, "!") and (aff is None)):
        raise RuntimeError(("Type error: !" + (n + (" is not a unique type: newtype " + (n + (" erases to " + (format_sexp(head(rep)) + ", which has no unique form")))))))
    elif al_equal(pfx, "&"):
        amp = (xa_nt_amp_base(head(rep)) if pairp(rep) else None)
        if (amp is None):
            raise RuntimeError(("Type error: &" + (n + (" is not a borrow type: newtype " + (n + (" erases to " + (format_sexp(head(rep)) + ", which has no borrowed form")))))))
        else:
            return [sym("__xa_ntb"), raw, amp]
    elif (aff is None):
        return raw
    else:
        return [sym("__xa_ntu"), raw, head(rep)]

# The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
# base that is not a symbol or a proper application headed by one.
def xa_nt_bang_of(b):
    if (symbolp(b) and (not (b is None))):
        return string_to_symbol(("!" + str(b)))
    elif (pairp(b) and
        al_truthy(xa_asm_proper_list_p(b)) and
        symbolp(head(b)) and
        (not (head(b) is None))):
        return cons(string_to_symbol(("!" + str(head(b)))), tail(b))
    else:
        return None

# The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
# well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
def xa_nt_amp_base(raw):
    if al_truthy(xa_nt_affine_raw_p(raw)):
        return xa_nt_amp_of(raw)
    else:
        bang = xa_nt_bang_of(raw)
        if ((not (bang is None)) and al_truthy(xa_bor_valid_bang_p(bang))):
            return xa_nt_amp_of(bang)
        else:
            return None

# Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil.
def xa_nt_head_ref(h, stbl):
    if (symbolp(h) and (not (h is None))):
        s = string_downcase(str(h))
        c0 = (al_at(s, 0) if (al_len(s) > 1) else 0)
        pfx = ("!" if al_equal(c0, 33) else ("&" if al_equal(c0, 38) else ""))
        n = (s if al_equal(pfx, "") else al_sub(s, 1, al_len(s)))
        if (xa_nt_rep(n, stbl) is None):
            return None
        else:
            return cons(n, pfx)
    else:
        return None

# Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
# are rewritten argument by argument.
def xa_nt_rw_type(t0, stbl):
    if al_truthy(xa_nt_marker_p(t0)):
        return t0
    elif (al_truthy(xa_nt_ntu_p(t0)) or al_truthy(xa_nt_ntb_p(t0))):
        return t0
    elif symbolp(t0):
        r = xa_nt_head_ref(t0, stbl)
        if (r is None):
            return t0
        else:
            return xa_nt_rw_ref(head(r), (t0 if al_equal(tail(r), "") else string_to_symbol(head(r))), tail(r), stbl)
    elif (pairp(t0) and al_truthy(xa_asm_proper_list_p(t0))):
        r = xa_nt_head_ref(head(t0), stbl)
        if (r is None):
            return xa_nt_rw_types(t0, stbl, None)
        else:
            return xa_nt_rw_ref(head(r), (t0 if al_equal(tail(r), "") else cons(string_to_symbol(head(r)), tail(t0))), tail(r), stbl)
    else:
        return t0

# Type-rewrites each element of a type application.
def xa_nt_rw_types(ts, stbl, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xa_nt_rw_types(tail(ts), stbl, cons(xa_nt_rw_type(head(ts), stbl), acc))

# Rewrites the type slot of each `(name T ...)` parameter or field spec of a list.
def xa_nt_rw_params(ps, stbl, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_rev_prepend(acc, ps)
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        p = head(ps)
        return xa_nt_rw_params(tail(ps), stbl, cons(cons(head(p), cons(xa_nt_rw_type(nth(1, p), stbl), tail(tail(p)))), acc))
    else:
        return xa_nt_rw_params(tail(ps), stbl, cons(head(ps), acc))

# Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions.
def xa_nt_rw_tail(rest, stbl):
    if (pairp(rest) and symbolp(head(rest)) and al_equal(str(head(rest)), "->") and pairp(tail(rest))):
        return cons(
            head(rest),
            cons(xa_nt_rw_type(nth(1, rest), stbl), xa_nt_rw_list(tail(tail(rest)), stbl, None))
        )
    else:
        return xa_nt_rw_list(rest, stbl, None)

# Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
# initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
def xa_nt_rw_binds(bs, stbl, acc):
    if (bs is None):
        return reverse(acc)
    elif (pairp(bs) is None):
        return xa_rev_prepend(acc, bs)
    elif al_truthy(xa_nt_typed_bind_p(head(bs))):
        b = head(bs)
        lhs = head(b)
        return xa_nt_rw_binds(tail(bs), stbl, cons(
            cons(
                cons(head(lhs), cons(xa_nt_rw_type(nth(1, lhs), stbl), xa_nt_rw_list(tail(tail(lhs)), stbl, None))),
                xa_nt_rw_list(tail(b), stbl, None)
            ),
            acc
        ))
    elif (pairp(head(bs)) and
        al_truthy(xa_asm_proper_list_p(head(bs))) and
        al_equal(xa_list_len(head(bs)), 3)):
        b = head(bs)
        return xa_nt_rw_binds(tail(bs), stbl, cons([head(b), xa_nt_rw_type(nth(1, b), stbl), xa_nt_rw_expr(nth(2, b), stbl)], acc))
    elif pairp(head(bs)):
        return xa_nt_rw_binds(tail(bs), stbl, cons(xa_nt_rw_list(head(bs), stbl, None), acc))
    else:
        return xa_nt_rw_binds(tail(bs), stbl, cons(head(bs), acc))

# True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`.
def xa_nt_typed_bind_p(b):
    return (
        (
            (
                (
                    (
                        (
                            al_bool((xa_list_len(head(b)) >= 2)) and
                            (symbolp(head(head(b))) and al_bool((not (head(head(b)) is None))))
                        )
                        if al_truthy(xa_asm_proper_list_p(head(b)))
                        else None
                    )
                    if pairp(head(b))
                    else None
                )
                if al_equal(xa_list_len(b), 2)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )

# Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten.
def xa_nt_rw_expr(e, stbl):
    hn = xa_nt_head_name(e)
    if (pairp(e) is None):
        return e
    elif al_truthy(xa_str_in(hn, "quote", "quasiquote")):
        return e
    elif (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) and
        pairp(tail(e)) and
        pairp(tail(tail(e)))):
        return cons(
            head(e),
            cons(
                nth(1, e),
                cons(xa_nt_rw_params(nth(2, e), stbl, None), xa_nt_rw_tail(tail(tail(tail(e))), stbl))
            )
        )
    elif (al_equal(hn, "lambda") and pairp(tail(e)) and al_truthy(xa_asm_proper_list_p(nth(1, e)))):
        return cons(head(e), cons(xa_nt_rw_params(nth(1, e), stbl, None), xa_nt_rw_tail(tail(tail(e)), stbl)))
    elif (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) and pairp(tail(e))):
        return cons(head(e), cons(xa_nt_rw_binds(nth(1, e), stbl, None), xa_nt_rw_list(tail(tail(e)), stbl, None)))
    elif (al_truthy(xa_str_in(hn, "bind", "mv-let")) and pairp(tail(e))):
        return cons(
            head(e),
            cons(xa_nt_rw_params(nth(1, e), stbl, None), xa_nt_rw_list(tail(tail(e)), stbl, None))
        )
    elif (al_truthy(xa_str_in(hn, "struct", "defstruct")) and
        pairp(tail(e)) and
        (xa_nt_carrier_p(e) is None)):
        return cons(head(e), cons(nth(1, e), xa_nt_rw_params(tail(tail(e)), stbl, None)))
    elif (al_truthy(xa_str_in(hn, "data", "defdata")) and
        pairp(tail(e)) and
        al_truthy(xa_asm_proper_list_p(e))):
        return cons(head(e), cons(nth(1, e), xa_nt_rw_variants(tail(tail(e)), stbl, None)))
    else:
        return xa_nt_rw_list(e, stbl, None)

# Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields).
def xa_nt_rw_variants(vs, stbl, acc):
    if (vs is None):
        return reverse(acc)
    elif (pairp(head(vs)) and al_truthy(xa_asm_proper_list_p(head(vs)))):
        return xa_nt_rw_variants(tail(vs), stbl, cons(cons(head(head(vs)), xa_nt_rw_vfields(tail(head(vs)), stbl, None)), acc))
    else:
        return xa_nt_rw_variants(tail(vs), stbl, cons(head(vs), acc))

# Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols.
def xa_nt_rw_vfields(fs, stbl, acc):
    if (pairp(fs) is None):
        return xa_rev_prepend(acc, fs)
    elif (symbolp(head(fs)) and
        (not (head(fs) is None)) and
        (al_len(str(head(fs))) > 1) and
        (al_equal(al_at(str(head(fs)), 0), 33) or al_equal(al_at(str(head(fs)), 0), 38))):
        return xa_nt_rw_vfields(tail(fs), stbl, cons(xa_nt_rw_type(head(fs), stbl), acc))
    else:
        return xa_nt_rw_vfields(tail(fs), stbl, cons(head(xa_nt_rw_params([head(fs)], stbl, None)), acc))

# Rewrites each form of a list, keeping an improper tail.
def xa_nt_rw_list(xs, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_nt_rw_list(tail(xs), stbl, cons(xa_nt_rw_expr(head(xs), stbl), acc))

# Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
# fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
def xa_nt_rw_top_list(forms, stbl, acc):
    if (forms is None):
        return reverse(acc)
    elif (pairp(forms) is None):
        return xa_rev_prepend(acc, forms)
    else:
        e = head(forms)
        hn = xa_nt_head_name(e)
        ne = ((
            lambda tpset:
                (
                    lambda fs:
                        cons(head(e), cons(nth(1, e), xa_nt_rw_params(fs, stbl, None)))
                )(xa_mac_rewrite_fields_type_promote(xa_mac_struct_fields_in_with(e, stbl, tpset), stbl, tpset, None))
        )(xa_str_list_to_avl(nth(2, xa_parse_type_hdr(nth(1, e), "Struct error")), None)) if (al_truthy(xa_str_in(hn, "struct", "defstruct")) and
            pairp(tail(e)) and
            al_truthy(xa_asm_proper_list_p(e)) and
            (xa_nt_carrier_p(e) is None)) else ((
            lambda tpset:
                cons(head(e), cons(nth(1, e), xa_nt_rw_top_variants(tail(tail(e)), stbl, tpset, None)))
        )(xa_str_list_to_avl(nth(2, xa_parse_type_hdr(nth(1, e), "Data error")), None)) if (al_truthy(xa_str_in(hn, "data", "defdata")) and
            pairp(tail(e)) and
            al_truthy(xa_asm_proper_list_p(e))) else xa_nt_rw_expr(e, stbl)))
        return xa_nt_rw_top_list(tail(forms), stbl, cons(ne, acc))

# Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting.
def xa_nt_rw_top_variants(vs, stbl, tpset, acc):
    if (vs is None):
        return reverse(acc)
    elif (pairp(vs) is None):
        return xa_rev_prepend(acc, vs)
    elif (pairp(head(vs)) and al_truthy(xa_asm_proper_list_p(head(vs)))):
        fs = xa_mac_rewrite_fields_type_promote(tail(head(vs)), stbl, tpset, None)
        return xa_nt_rw_top_variants(tail(vs), stbl, tpset, cons(cons(head(head(vs)), xa_nt_rw_vfields(fs, stbl, None)), acc))
    else:
        return xa_nt_rw_top_variants(tail(vs), stbl, tpset, cons(head(vs), acc))

# Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes).
def xa_nt_rw_forms(forms, stbl):
    if (xa_sb_has_p(" ?nt", stbl) is None):
        return forms
    else:
        return xa_nt_rw_top_list(forms, stbl, None)

# Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
# borrowed form) in stypes `st`, else nil.
def xa_nt_affine_acc_name(hn, ns, st):
    if (ns is None):
        return None
    elif al_truthy((
        lambda n:
            (
                lambda m:
                    (
                        lambda rep:
                            (
                                (
                                    (
                                        al_or(nth(2, rep), lambda: al_bool((not (xa_nt_amp_base(head(rep)) is None))))
                                        if al_equal(hn, (n + ("-" + nth(4, m))))
                                        else None
                                    )
                                    if pairp(m)
                                    else None
                                )
                                if pairp(rep)
                                else None
                            )
                    )(xa_nt_rep(n, st))
            )(xa_sb_get_val((" ?ntmeta:" + n), st))
    )(head(ns))):
        return head(ns)
    else:
        return xa_nt_affine_acc_name(hn, tail(ns), st)

# True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
# its head is not lexically shadowed in `vars`.
def xa_nt_proj_step_p(a, st, vars):
    return (
        (
            (
                (
                    (
                        (
                            lambda s:
                                (
                                    lambda low:
                                        (
                                            al_bool((xa_sb_has_p(s, vars) is None)) and
                                            (
                                                al_bool((xa_sb_has_p(low, vars) is None)) and
                                                al_bool((not (xa_nt_affine_acc_name(low, xa_sb_get_val(" ?nt_names", st), st) is None)))
                                            )
                                        )
                                )(string_downcase(s))
                        )(str(head(a)))
                        if (tail(tail(a)) is None)
                        else None
                    )
                    if pairp(tail(a))
                    else None
                )
                if (not (head(a) is None))
                else None
            )
            if symbolp(head(a))
            else None
        )
        if pairp(a)
        else None
    )

# Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
# or nil.
def xa_nt_proj_root(a, st, vars):
    if (xa_nt_proj_step_p(a, st, vars) is None):
        return None
    elif (symbolp(nth(1, a)) and (not (nth(1, a) is None))):
        return nth(1, a)
    else:
        return xa_nt_proj_root(nth(1, a), st, vars)

# True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
# (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
def xa_nt_proj_call_p(a, st, vars):
    return al_bool((not (xa_nt_proj_root(a, st, vars) is None)))

# Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project.
def xa_nt_unproj_args(args, st, vars, acc):
    if ((st is None) or (xa_sb_has_p(" ?nt", st) is None)):
        return args
    elif (pairp(args) is None):
        return xa_rev_prepend(acc, args)
    elif al_truthy(xa_nt_proj_call_p(head(args), st, vars)):
        return xa_nt_unproj_args(tail(args), st, vars, cons(xa_nt_proj_root(head(args), st, vars), acc))
    else:
        return xa_nt_unproj_args(tail(args), st, vars, cons(head(args), acc))

# Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
# name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
def xa_nt_mod_rw_prefixed(texpr, tpset, env):
    s = str(texpr)
    rest = al_sub(s, 1, al_len(s))
    q = (
        None
        if (al_truthy(xa_type_fbip_base_p(string_downcase(rest))) or
            al_equal(string_downcase(rest), "record"))
        else xa_mod_rw_sym(string_to_symbol(rest), tpset, True, env)
    )
    if ((q is None) or al_equal(str(q), rest)):
        return texpr
    else:
        return string_to_symbol((al_sub(s, 0, 1) + str(q)))

