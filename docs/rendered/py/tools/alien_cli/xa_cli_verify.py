# [Alien pure view (python) | 181 fns, 0 structs | 24 effectful]
# effects: sys-exec=9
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

# Return the length of a proper list, or -1 if the list is dotted/improper.
def xac_proper_list_len_loop(xs: Any, acc: int) -> int:
    if (xs is None):
        return acc
    elif pairp(xs):
        return xac_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Test whether an AST node is a symbol beginning with '!' (capability annotation).
def xac_bang_sym_p(x: Any) -> bool:
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Lowercase a symbol name and strip a leading '!' if present.
def xac_unbang_str(sym_2: str) -> str:
    s = string_downcase(str(sym_2))
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        return al_sub(s, 1, al_len(s))
    else:
        return s

# Test whether an AST node is the return-type arrow symbol '->'.
def xac_arrow_sym_p(x: Any) -> bool:
    return (symbolp(x) and al_equal(string_downcase(str(x)), "->"))

# Check whether a lowercased capability name (including 'dyn') is recognized in function signatures.
def xac_valid_cap_name_p(low: str) -> bool:
    return (
        al_equal(low, "io") or
        (
            al_equal(low, "fs-ro") or
            (
                al_equal(low, "fs-rw") or
                (
                    al_equal(low, "fs") or
                    (
                        al_equal(low, "net") or
                        (
                            al_equal(low, "exec") or
                            (
                                al_equal(low, "actors") or
                                (al_equal(low, "jit") or (al_equal(low, "try") or al_equal(low, "dyn")))
                            )
                        )
                    )
                )
            )
        )
    )

# Check whether an AST node is a valid '!cap' capability symbol.
def xac_valid_cap_sym_p(x: Any) -> bool:
    return (xac_valid_cap_name_p(xac_unbang_str(x)) if al_truthy(xac_bang_sym_p(x)) else None)

# Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols.
def xac_valid_cap_list_p(xs: Any) -> bool:
    if ((xs is None) or (not pairp(xs))):
        return None
    elif (tail(xs) is None):
        return xac_valid_cap_sym_p(head(xs))
    else:
        return (xac_valid_cap_list_p(tail(xs)) if al_truthy(xac_valid_cap_sym_p(head(xs))) else None)

# Test whether an AST node is a valid capability annotation (single '!cap' or list of them).
def xac_cap_form_p(x: Any) -> bool:
    return al_or(xac_valid_cap_sym_p(x), lambda: xac_valid_cap_list_p(x))

# Skip an optional leading capability annotation before a function's contract/body forms.
def xac_skip_cap_spec(forms: Any) -> Any:
    if (pairp(forms) and al_truthy(xac_cap_form_p(head(forms))) and pairp(tail(forms))):
        return tail(forms)
    else:
        return forms

# Check whether a symbol names a built-in primitive or container type in contract/refinement scanning.
def xac_known_prim_type_p(sym_2: Any) -> bool:
    if (not symbolp(sym_2)):
        return None
    else:
        s = xac_unbang_str(sym_2)
        return (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
                (
                    al_equal(s, "integer") or
                    (
                        al_equal(s, "fixnum") or
                        (
                            al_equal(s, "num") or
                            (
                                al_equal(s, "number") or
                                (
                                    al_equal(s, "f64") or
                                    (
                                        al_equal(s, "float") or
                                        (
                                            al_equal(s, "bool") or
                                            (
                                                al_equal(s, "boolean") or
                                                (
                                                    al_equal(s, "str") or
                                                    (
                                                        al_equal(s, "string") or
                                                        (
                                                            al_equal(s, "sym") or
                                                            (
                                                                al_equal(s, "symbol") or
                                                                (
                                                                    al_equal(s, "slice") or
                                                                    (
                                                                        al_equal(s, "f64-vec") or
                                                                        (
                                                                            al_equal(s, "i64-vec") or
                                                                            (
                                                                                al_equal(s, "f32-vec") or
                                                                                (
                                                                                    al_equal(s, "i32-vec") or
                                                                                    (
                                                                                        al_equal(s, "u8-vec") or
                                                                                        (
                                                                                            al_equal(s, "vec") or
                                                                                            (
                                                                                                al_equal(s, "vector") or
                                                                                                (
                                                                                                    al_equal(s, "pvec") or
                                                                                                    (
                                                                                                        al_equal(s, "map") or
                                                                                                        (
                                                                                                            al_equal(s, "pid") or
                                                                                                            (
                                                                                                                al_equal(s, "any") or
                                                                                                                (
                                                                                                                    al_equal(s, "val") or
                                                                                                                    (
                                                                                                                        al_equal(s, "list") or
                                                                                                                        (
                                                                                                                            al_equal(s, "pair") or
                                                                                                                            (
                                                                                                                                al_equal(s, "fn") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "function") or
                                                                                                                                    (al_equal(s, "values") or (al_equal(s, "struct") or al_equal(s, "future")))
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

# Count the number of type parameters declared on a struct or ADT header form.
def xac_tparam_cnt(hdr: Any) -> int:
    if symbolp(hdr):
        return 0
    elif (pairp(hdr) and symbolp(head(hdr)) and pairp(tail(hdr))):
        n = xac_proper_list_len_loop(tail(hdr), 0)
        if (n > 0):
            return n
        else:
            return 0
    else:
        return 0

# Extract the lowercased type name from a struct/data header symbol or parameterized list.
def xac_type_hdr_name(hdr: Any) -> Any:
    if symbolp(hdr):
        return string_downcase(str(hdr))
    elif (pairp(hdr) and symbolp(head(hdr))):
        return string_downcase(str(head(hdr)))
    else:
        return None

# Find the index of the final '/' byte in a string, scanning forward.
def xac_last_slash_idx(s: str, i: int, last: int) -> int:
    if (i >= al_len(s)):
        return last
    else:
        return xac_last_slash_idx(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Parse optional :as alias and :only symbol-list clauses from an (import ...) form.
def xac_parse_imp_alias_only(opts: Any, alias: Any, onlys: list[Any], has_only: bool) -> list[Any]:
    if (opts is None):
        return [alias, onlys, has_only]
    elif (not pairp(opts)):
        return [alias, onlys, has_only]
    else:
        kw = head(opts)
        if (symbolp(kw) and pairp(tail(opts))):
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                al = (string_downcase(str(head(tail(opts)))) if symbolp(head(tail(opts))) else alias)
                return xac_parse_imp_alias_only(tail(tail(opts)), al, onlys, has_only)
            elif al_equal(ks, ":only"):
                ol = (head(tail(opts)) if (xac_proper_list_len_loop(head(tail(opts)), 0) >= 0) else onlys)
                return xac_parse_imp_alias_only(tail(tail(opts)), alias, ol, True)
            else:
                return [alias, onlys, has_only]
        else:
            return [alias, onlys, has_only]

# Bind imported module type arities into the active type map under qualified and/or unqualified names.
def xac_bind_imported_tkeys(keys: XacStrlist, tm: str, pfx: Any, unqual: bool, tmap: XacStrintmap) -> XacStrintmap:
    if (keys is None):
        return tmap
    else:
        k = head(keys)
        ar = tmap.get((tm + "/" + k))
        if (ar is None):
            return xac_bind_imported_tkeys(tail(keys), tm, pfx, unqual, tmap)
        else:
            t1 = (map_put(tmap, (pfx + "/" + k), ar) if (not (pfx is None)) else tmap)
            t2 = (map_put(t1, k, ar) if al_truthy(unqual) else t1)
            return xac_bind_imported_tkeys(tail(keys), tm, pfx, unqual, t2)

# Collect lowercased string names from a list of symbol AST nodes.
def xac_sym_names_loop(xs: list[Any], acc: XacStrlist) -> XacStrlist:
    if (xs is None):
        return reverse(acc)
    elif symbolp(head(xs)):
        return xac_sym_names_loop(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return xac_sym_names_loop(tail(xs), acc)

# Apply an (import ...) form's exported type declarations into the current scope's type map.
def xac_apply_imp_types(f: tuple[Any, Any], cur_mod: Any, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap) -> XacStrintmap:
    if (not (pairp(f[1]) and symbolp(head(tail(f))))):
        return tmap
    else:
        tm = string_downcase(str(head(tail(f))))
        parsed = xac_parse_imp_alias_only(tail(tail(f)), None, None, None)
        al = al_at(parsed, 0)
        onlys = al_at(parsed, 1)
        hason = al_at(parsed, 2)
        allkeys = (lambda mt: (None if (mt is None) else map_keys(mt)))(mtyps.get(tm))
        keys = (xac_sym_names_loop(onlys, None) if al_truthy(hason) else allkeys)
        pfx = (tm if (al is None) else al)
        t1 = xac_bind_imported_tkeys(allkeys, tm, pfx, None, tmap)
        if (al is None):
            return xac_bind_imported_tkeys(keys, tm, None, True, t1)
        else:
            return t1

# Apply top-level (import ...) type bindings to build the effective type map for a scope.
def xac_resolve_imp_tmap_loop(forms: list[Any], cur_mod: Any, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap) -> XacStrintmap:
    if (forms is None):
        return tmap
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))):
                mname = string_downcase(str(head(tail(f))))
                mt = mtyps.get(mname)
                mod_t = (tmap if (mt is None) else xac_bind_imported_tkeys(map_keys(mt), mname, None, True, tmap))
                _sub = xac_resolve_imp_tmap_loop(tail(tail(f)), mname, mod_t, mexps, mtyps)
                return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)
            elif al_equal(hn, "import"):
                return xac_resolve_imp_tmap_loop(rem, cur_mod, xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps), mexps, mtyps)
            else:
                return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)

# Check whether every element of a list is a well-formed Alien type expression under tmap.
def xac_type_expr_list_p(xs: Any, tmap: XacStrintmap) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xac_type_expr_p(head(xs), tmap))):
        return xac_type_expr_list_p(tail(xs), tmap)
    else:
        return None

# Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions.
def xac_union_member_list_p(xs: Any, tmap: XacStrintmap) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and ((head(xs) is None) or al_truthy(xac_type_expr_p(head(xs), tmap)))):
        return xac_union_member_list_p(tail(xs), tmap)
    else:
        return None

# Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate.
def xac_or_type_expr_p(p0: Any, tmap: XacStrintmap) -> bool:
    return (
        (
            (
                (xac_type_expr_p(p0, tmap) if al_equal(string_downcase(str(head(p0))), "or") else None)
                if (not (head(p0) is None))
                else None
            )
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type.
def xac_fn_eff_sym_p(x: Any, allow_pure: bool) -> bool:
    if (not symbolp(x)):
        return None
    else:
        raw = str(x)
        return (
            (
                (
                    (
                        lambda low:
                            (
                                (
                                    True
                                    if al_equal(low, "pure")
                                    else al_or(
                                        xac_valid_cap_name_p(low),
                                        lambda: al_bool((not (al_equal(low, "vec") or
                                            al_equal(low, "map") or
                                            al_equal(low, "i64-vec") or
                                            al_equal(low, "f64-vec") or
                                            al_equal(low, "f32-vec") or
                                            al_equal(low, "i32-vec") or
                                            al_equal(low, "u8-vec"))))
                                    )
                                )
                                if al_truthy((allow_pure if al_truthy(allow_pure) else al_bool((not al_equal(low, "pure")))))
                                else None
                            )
                    )(string_downcase(al_sub(raw, 1, al_len(raw))))
                    if (bytes_find_byte(raw, 0, 47) < 0)
                    else None
                )
                if al_num_eq(al_at(raw, 0), 33)
                else None
            )
            if (al_len(raw) > 1)
            else None
        )

# Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`).
def xac_fn_eff_list_p(xs: Any) -> bool:
    if ((xs is None) or (not pairp(xs))):
        return None
    elif (tail(xs) is None):
        return xac_fn_eff_sym_p(head(xs), None)
    else:
        return (xac_fn_eff_list_p(tail(xs)) if al_truthy(xac_fn_eff_sym_p(head(xs), None)) else None)

# Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list).
def xac_fn_eff_syntax_p(eff: Any) -> bool:
    if (eff is None):
        return True
    elif symbolp(eff):
        return xac_fn_eff_sym_p(eff, True)
    elif pairp(eff):
        return xac_fn_eff_list_p(eff)
    else:
        return None

# Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
def xac_vec_len_max() -> int:
    return 1048576

# Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`.
def xac_vec_len_ok_p(x: Any) -> bool:
    return (
        numberp(x) and
        (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= xac_vec_len_max()))))
    )

# Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`.
def xac_typed_vec_head_p(s: str) -> bool:
    return (
        al_equal(s, "f64-vec") or
        (
            al_equal(s, "i64-vec") or
            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
        )
    )

# Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
# (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
def xac_targ_list_p(xs: Any, tmap: XacStrintmap) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and
        (al_truthy(xac_fn_eff_syntax_p(head(xs))) or al_truthy(xac_type_expr_p(head(xs), tmap)))):
        return xac_targ_list_p(tail(xs), tmap)
    else:
        return None

# Validate whether an AST form is a recognized primitive, compound, or declared user type expression.
def xac_type_expr_p(expr: Any, tmap: XacStrintmap) -> bool:
    if symbolp(expr):
        ls = string_downcase(str(expr))
        return al_or(xac_known_prim_type_p(expr), lambda: al_bool(al_num_eq(al_map_get_or(tmap, ls, -1), 0)))
    elif (pairp(expr) and
        (xac_proper_list_len_loop(expr, 0) >= 0) and
        symbolp(head(expr)) and
        (not (head(expr) is None)) and
        (not al_eq(head(expr), True))):
        hd = head(expr)
        args = tail(expr)
        hs = string_downcase(str(hd))
        s = xac_unbang_str(hd)
        n = xac_proper_list_len_loop(args, 0)
        if al_equal(s, "vec"):
            return (
                xac_type_expr_p(head(args), tmap)
                if al_truthy((True if al_num_eq(n, 1) else (xac_vec_len_ok_p(head(tail(args))) if al_num_eq(n, 2) else None)))
                else None
            )
        elif al_truthy(xac_typed_vec_head_p(s)):
            return (xac_vec_len_ok_p(head(args)) if al_num_eq(n, 1) else None)
        elif (al_equal(hs, "list") or al_equal(hs, "pvec") or al_equal(hs, "?") or al_equal(hs, "future")):
            return (xac_type_expr_p(head(args), tmap) if al_num_eq(n, 1) else None)
        elif (al_equal(hs, "pair") or al_equal(s, "map")):
            return (xac_type_expr_list_p(args, tmap) if al_num_eq(n, 2) else None)
        elif al_equal(hs, "pid"):
            return (xac_type_expr_p(head(args), tmap) if al_num_eq(n, 1) else None)
        elif al_equal(hs, "or"):
            return (xac_union_member_list_p(args, tmap) if (n >= 2) else None)
        elif al_equal(hs, "values"):
            return xac_type_expr_list_p(args, tmap)
        elif al_equal(hs, "tuple"):
            return (xac_type_expr_list_p(args, tmap) if (n >= 1) else None)
        elif al_equal(hs, "struct"):
            return (xac_type_expr_p(head(args), tmap) if al_num_eq(n, 1) else None)
        elif (al_equal(hs, "fn") or al_equal(hs, "function")):
            return (
                (
                    (
                        xac_type_expr_p(head(tail(args)), tmap)
                        if al_truthy(xac_type_expr_list_p(head(args), tmap))
                        else None
                    )
                    if (xac_proper_list_len_loop(head(args), 0) >= 0)
                    else None
                )
                if al_truthy((True if al_num_eq(n, 2) else (xac_fn_eff_syntax_p(nth(2, args)) if al_num_eq(n, 3) else None)))
                else None
            )
        else:
            nt = al_map_get_or(tmap, hs, 0)
            return ((xac_targ_list_p(args, tmap) if al_num_eq(n, nt) else None) if (nt > 0) else None)
    else:
        return None

# Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
# symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
def xac_ret_mentions_result_loop(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            if al_equal(string_downcase(str(e)), "result"):
                return True
            else:
                return xac_ret_mentions_result_loop(rem)
        elif pairp(e):
            hd = head(e)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xac_ret_mentions_result_loop(rem)
            else:
                return xac_ret_mentions_result_loop(cons(head(e), cons(tail(e), rem)))
        else:
            return xac_ret_mentions_result_loop(rem)

# Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate?
def xac_ret_pred_head_p(p0: Any) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "=") or
                        (
                            al_equal(s, "<") or
                            (
                                al_equal(s, ">") or
                                (
                                    al_equal(s, "<=") or
                                    (
                                        al_equal(s, ">=") or
                                        (
                                            al_equal(s, "fx=") or
                                            (
                                                al_equal(s, "fx<") or
                                                (
                                                    al_equal(s, "fx>") or
                                                    (
                                                        al_equal(s, "fx<=") or
                                                        (
                                                            al_equal(s, "fx>=") or
                                                            (
                                                                al_equal(s, "f64=") or
                                                                (
                                                                    al_equal(s, "f64<") or
                                                                    (
                                                                        al_equal(s, "f64>") or
                                                                        (
                                                                            al_equal(s, "and") or
                                                                            (
                                                                                al_equal(s, "or") or
                                                                                (
                                                                                    al_equal(s, "not") or
                                                                                    (
                                                                                        al_equal(s, "eq") or
                                                                                        (
                                                                                            al_equal(s, "equal") or
                                                                                            (
                                                                                                al_equal(s, "null") or
                                                                                                (
                                                                                                    al_equal(s, "pairp") or
                                                                                                    (
                                                                                                        al_equal(s, "vecp") or
                                                                                                        (
                                                                                                            al_equal(s, "pvecp") or
                                                                                                            (
                                                                                                                al_equal(s, "mapp") or
                                                                                                                (
                                                                                                                    al_equal(s, "numberp") or
                                                                                                                    (al_equal(s, "stringp") or (al_equal(s, "symbolp") or al_equal(s, "futurep")))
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
                                    )
                                )
                            )
                        )
                    )
            )(string_downcase(str(head(p0))))
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
# refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
def xac_ret_has_refinement_p(rawret: Any, tmap: XacStrintmap, res_is_tp: bool) -> bool:
    if (pairp(rawret) and al_num_eq(xac_proper_list_len_loop(rawret, 0), 2)):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        ment = (xac_ret_mentions_result_loop([p0]) if (not al_truthy(res_is_tp)) else None)
        if (not pairp(p0)):
            return None
        elif (not symbolp(t0)):
            return True
        else:
            ts = string_downcase(str(t0))
            ar = al_map_get_or(tmap, ts, -1)
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple")):
                return None
            elif (al_equal(ts, "or") or al_equal(ts, "pid")):
                return al_bool((not al_truthy(xac_type_expr_p(rawret, tmap))))
            elif (ar > 0):
                return ment
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "future")):
                return (
                    ment
                    if al_truthy(ment)
                    else (
                        al_bool((not al_truthy(xac_or_type_expr_p(p0, tmap))))
                        if al_truthy(xac_ret_pred_head_p(p0))
                        else None
                    )
                )
            else:
                return True
    else:
        return None

# Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive).
def xac_hdr_result_tparam_p(hdr: Any) -> bool:
    return (xac_sym_list_has_result_p(tail(hdr)) if pairp(hdr) else None)

# Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
# `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
def xac_sym_list_has_result_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and al_equal(string_downcase(str(head(xs))), "result")):
        return True
    elif (pairp(head(xs)) and
        symbolp(head(head(xs))) and
        al_equal(string_downcase(str(head(head(xs)))), "result")):
        return True
    else:
        return xac_sym_list_has_result_p(tail(xs))

# Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both).
def xac_def_header_p(hdr: Any) -> bool:
    return (symbolp(hdr) or (pairp(hdr) and symbolp(head(hdr))))

# Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present.
def xac_split_contracts_has_ens_p(forms: Any, has_ens: bool) -> bool:
    if (pairp(forms) and pairp(tail(forms)) and pairp(head(forms)) and symbolp(head(head(forms)))):
        hd = string_downcase(str(head(head(forms))))
        if al_equal(hd, "ensures"):
            return xac_split_contracts_has_ens_p(tail(forms), (has_ens if al_truthy(has_ens) else pairp(tail(head(forms)))))
        elif (al_equal(hd, "requires") or al_equal(hd, "decreases")):
            return xac_split_contracts_has_ens_p(tail(forms), has_ens)
        else:
            return has_ens
    else:
        return has_ens

# Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition.
def xac_defun_has_ensures_with(f: Any, tmap: XacStrintmap) -> bool:
    if (pairp(f) and
        (al_eq(head(f), sym("defun")) or
            al_eq(head(f), sym("defun-local")) or
            al_eq(head(f), sym("def")) or
            al_eq(head(f), sym("def-"))) and
        (xac_proper_list_len_loop(f, 0) >= 4) and
        al_truthy(xac_def_header_p(head(tail(f))))):
        after = tail(tail(tail(f)))
        res_tp = xac_hdr_result_tparam_p(head(tail(f)))
        if (pairp(after) and al_truthy(xac_arrow_sym_p(head(after)))):
            if (xac_proper_list_len_loop(after, 0) >= 3):
                rawret = head(tail(after))
                if al_truthy(xac_ret_has_refinement_p(rawret, tmap, res_tp)):
                    return True
                else:
                    return xac_split_contracts_has_ens_p(xac_skip_cap_spec(tail(tail(after))), None)
            else:
                return None
        else:
            return xac_split_contracts_has_ens_p(xac_skip_cap_spec(after), None)
    else:
        return None

# Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
# clauses hold ordinary def bodies the contract and spec scanners must still see.
def xac_is_impl_form_p(f: Any) -> bool:
    return (
        pairp(f) and
        (
            symbolp(head(f)) and
            (al_equal(string_downcase(str(head(f))), "impl") and (pairp(tail(f)) and pairp(head(tail(f)))))
        )
    )

# Ignore symbol and grouped effect arguments when counting value type targets in an impl application.
# local
def xac_impl_has_type_target_p(args: Any) -> bool:
    return (
        (
            xac_impl_has_type_target_p(tail(args))
            if ((head(args) is None) or
                al_truthy(xac_fn_eff_sym_p(head(args), True)) or
                (pairp(head(args)) and al_truthy(xac_fn_eff_list_p(head(args)))))
            else True
        )
        if pairp(args)
        else None
    )

# Require a value target in a proper trait application, ignoring its trailing effects.
def xac_impl_constrained_p(f: Any) -> bool:
    return (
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
                                                lambda h:
                                                    al_bool((not (al_equal(h, "def") or
                                                        al_equal(h, "defun") or
                                                        al_equal(h, "def-") or
                                                        al_equal(h, "defun-local") or
                                                        ((al_len(h) > 0) and al_num_eq(al_at(h, 0), 58)))))
                                            )(string_downcase(str(head(y))))
                                            if al_truthy(xac_impl_has_type_target_p(tail(y)))
                                            else None
                                        )
                                        if (xac_proper_list_len_loop(y, 0) >= 2)
                                        else None
                                    )
                                    if (not (head(y) is None))
                                    else None
                                )
                                if symbolp(head(y))
                                else None
                            )
                            if pairp(y)
                            else None
                        )
                )(head(tail(tail(f))))
                if pairp(tail(tail(f)))
                else None
            )
            if pairp(tail(f))
            else None
        )
        if al_truthy(xac_is_impl_form_p(f))
        else None
    )

# Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
# for any other form.
def xac_impl_clauses(f: Any) -> Any:
    if (not al_truthy(xac_is_impl_form_p(f))):
        return None
    elif al_truthy(xac_impl_constrained_p(f)):
        if pairp(tail(tail(f))):
            return tail(tail(tail(f)))
        else:
            return None
    else:
        return tail(tail(f))

# Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
# use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
# `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
# here as a default method the compiler then rejects.
def xac_def_clause_p(m: Any) -> bool:
    return (
        (
            (lambda h: (al_equal(h, "def") or al_equal(h, "defun")))(string_downcase(str(head(m))))
            if symbolp(head(m))
            else None
        )
        if pairp(m)
        else None
    )

# Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
def xac_super_kw_p(x: Any) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
# `(def ...)` methods the contract and spec scanners must still see.
def xac_is_trait_form_p(f: Any) -> bool:
    return (
        pairp(f) and
        (symbolp(head(f)) and (al_equal(string_downcase(str(head(f))), "trait") and pairp(tail(f))))
    )

# Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
# `:super <spec>` pair.
def xac_trait_defs_loop(ms: Any, acc: Any) -> Any:
    if (not pairp(ms)):
        return reverse(acc)
    elif al_truthy(xac_super_kw_p(head(ms))):
        return xac_trait_defs_loop((tail(tail(ms)) if pairp(tail(ms)) else None), acc)
    elif al_truthy(xac_def_clause_p(head(ms))):
        return xac_trait_defs_loop(tail(ms), cons(head(ms), acc))
    else:
        return xac_trait_defs_loop(tail(ms), acc)

# Default method clauses of a trait declaration, or nil for any other form.
def xac_trait_clauses(f: Any) -> Any:
    if al_truthy(xac_is_trait_form_p(f)):
        return xac_trait_defs_loop(tail(tail(f)), None)
    else:
        return None

# Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping.
def xac_count_contracts_loop(forms: list[Any], acc: int, cur_mod: Any, base_tmap: XacStrintmap, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap, ra: XacStrset) -> int:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            pairp(tail(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            mt = mtyps.get(mname)
            mod_t = (
                base_tmap
                if (mt is None)
                else xac_bind_imported_tkeys(map_keys(mt), mname, None, True, base_tmap)
            )
            sub_cnt = xac_count_contracts_loop(tail(tail(f)), 0, mname, mod_t, mod_t, mexps, mtyps, ra)
            return xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        elif (pairp(f) and al_eq(head(f), sym("import"))):
            nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps)
            return xac_count_contracts_loop(rem, acc, cur_mod, base_tmap, nt, mexps, mtyps, ra)
        elif al_truthy(xac_is_impl_form_p(f)):
            sub_cnt = xac_count_contracts_loop(xac_impl_clauses(f), 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
            return xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        elif al_truthy(xac_is_trait_form_p(f)):
            sub_cnt = xac_count_contracts_loop(xac_trait_clauses(f), 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
            return xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        else:
            return xac_count_contracts_loop(rem, (
                (acc + 1)
                if (al_truthy(xac_defun_has_ensures_with(f, tmap)) or
                    al_truthy(xac_def_alias_refined_p(f, ra, None)))
                else acc
            ), cur_mod, base_tmap, tmap, mexps, mtyps, ra)

# Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program.
def xac_collect_mod_tdecls_state(forms: list[Any], cur_mod: Any, tmap: XacStrintmap, mtyps: XacModtypemap) -> tuple[XacStrintmap, XacModtypemap]:
    if (forms is None):
        return cons(tmap, mtyps)
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))):
                mname = string_downcase(str(head(tail(f))))
                sub = xac_collect_mod_tdecls_state(tail(tail(f)), mname, tmap, mtyps)
                return xac_collect_mod_tdecls_state(rem, cur_mod, head(sub), tail(sub))
            elif ((al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "type")) and
                pairp(tail(f))):
                nm = xac_type_hdr_name(head(tail(f)))
                if (nm is None):
                    return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)
                else:
                    ar = xac_tparam_cnt(head(tail(f)))
                    t1 = (map_put(tmap, nm, ar) if (cur_mod is None) else map_put(tmap, (cur_mod + "/" + nm), ar))
                    mt1 = (
                        mtyps
                        if (cur_mod is None)
                        else map_put(mtyps, cur_mod, map_put(al_map_get_or(mtyps, cur_mod, {}), nm, True))
                    )
                    return xac_collect_mod_tdecls_state(rem, cur_mod, t1, mt1)
            else:
                return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)

# Parse a source file and count its declared postcondition contracts for --verify completeness checking.
# !caps: !fs-ro
def xac_count_contracts_file(path: str) -> XacResult[Any]:
    return xac_let_ok_with(
        e(cons(None, ("parse error in " + path + ": " + e))),
        forms(xac_parse_lisp(read_file(path)))(),
        (
            lambda st:
                (
                    lambda base_t:
                        (
                            lambda mtyps:
                                cons(
                                    True,
                                    xac_count_contracts_loop(forms, 0, None, base_t, base_t, {}, mtyps, xac_refined_alias_names(forms))
                                )
                        )(tail(st))
                )(head(st))
        )(xac_collect_mod_tdecls_state(forms, None, {}, {}))
    )

# Check whether any parameter binding in a function signature carries a refinement predicate.
def xac_params_have_refinement_p(params: Any) -> bool:
    if (not pairp(params)):
        return None
    else:
        p = head(params)
        if (pairp(p) and (xac_proper_list_len_loop(p, 0) >= 3)):
            return True
        else:
            return xac_params_have_refinement_p(tail(params))

# Scan leading contract clauses to check if any requires, ensures, or decreases specification is present.
def xac_split_contracts_has_any_p(forms: Any, has_c: bool) -> bool:
    if (pairp(forms) and pairp(tail(forms)) and pairp(head(forms)) and symbolp(head(head(forms)))):
        hd = string_downcase(str(head(head(forms))))
        if (al_equal(hd, "ensures") or al_equal(hd, "requires") or al_equal(hd, "decreases")):
            return xac_split_contracts_has_any_p(tail(forms), (has_c if al_truthy(has_c) else pairp(tail(head(forms)))))
        else:
            return has_c
    else:
        return has_c

# Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause.
def xac_defun_has_any_contract_with(f: Any, tmap: XacStrintmap) -> bool:
    if (pairp(f) and
        (al_eq(head(f), sym("defun")) or
            al_eq(head(f), sym("defun-local")) or
            al_eq(head(f), sym("def")) or
            al_eq(head(f), sym("def-"))) and
        (xac_proper_list_len_loop(f, 0) >= 4) and
        al_truthy(xac_def_header_p(head(tail(f))))):
        params = nth(2, f)
        after = tail(tail(tail(f)))
        res_tp = xac_hdr_result_tparam_p(head(tail(f)))
        if al_truthy(xac_params_have_refinement_p(params)):
            return True
        elif (pairp(after) and al_truthy(xac_arrow_sym_p(head(after)))):
            if (xac_proper_list_len_loop(after, 0) >= 3):
                rawret = head(tail(after))
                if al_truthy(xac_ret_has_refinement_p(rawret, tmap, res_tp)):
                    return True
                else:
                    return xac_split_contracts_has_any_p(xac_skip_cap_spec(tail(tail(after))), None)
            else:
                return None
        else:
            return xac_split_contracts_has_any_p(xac_skip_cap_spec(after), None)
    else:
        return None

# Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem).
def xac_is_law_form_p(f: Any) -> bool:
    return (
        pairp(f) and
        (
            symbolp(head(f)) and
            (
                al_eq(head(f), sym("law")) or
                (al_eq(head(f), sym("bidi-law")) or al_eq(head(f), sym("verify-theorem")))
            )
        )
    )

# Validate that a law declaration's bound variable list consists of distinct non-boolean symbols.
def xac_law_binders_valid_p(vars: Any, seen: XacSymset) -> bool:
    if (vars is None):
        return True
    else:
        return (
            (
                lambda v:
                    (
                        (
                            (
                                (xac_law_binders_valid_p(tail(vars), map_put(seen, v, True)) if (not (v in seen)) else None)
                                if (not al_eq(v, True))
                                else None
                            )
                            if (not (v is None))
                            else None
                        )
                        if symbolp(v)
                        else None
                    )
            )(head(vars))
            if pairp(vars)
            else None
        )

# Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form.
def xac_law_form_valid_p(f: Any) -> bool:
    return (
        (
            (
                (xac_law_binders_valid_p(nth(2, f), {}) if (not al_eq(head(tail(f)), True)) else None)
                if (not (head(tail(f)) is None))
                else None
            )
            if symbolp(head(tail(f)))
            else None
        )
        if al_num_eq(xac_proper_list_len_loop(f, 0), 5)
        else None
    )

# Only verification treats top-level laws as proof declarations. Keep the
# original source for the extractor, optimizer and source fingerprint.
def xac_verify_project_forms(forms: list[Any], acc: list[Any], laws: int, seen: XacSymset) -> XacResult[Any]:
    if (forms is None):
        return cons(True, cons(reverse(acc), laws))
    else:
        f = head(forms)
        rem = tail(forms)
        if al_truthy(xac_is_law_form_p(f)):
            if (not al_truthy(xac_law_form_valid_p(f))):
                return cons(
                    None,
                    ("Malformed " + str(head(f)) + ": expected (name (vars...) lhs rhs) with valid, distinct variables")
                )
            elif (head(tail(f)) in seen):
                return cons(None, ("Duplicate law name '" + str(head(tail(f))) + "'"))
            else:
                return xac_verify_project_forms(rem, acc, al_wrap((laws + 1)), map_put(seen, head(tail(f)), True))
        elif (pairp(f) and
            al_eq(head(f), sym("module")) and
            (xac_proper_list_len_loop(f, 0) >= 2) and
            symbolp(head(tail(f)))):
            return xac_let_ok(
                (projected(xac_verify_project_forms(tail(tail(f)), None, 0, {})))(),
                xac_verify_project_forms(rem, cons(cons(head(f), cons(head(tail(f)), head(projected))), acc), al_wrap((laws + tail(projected))), seen)
            )
        else:
            return xac_verify_project_forms(rem, cons(f, acc), laws, seen)

# Lowercased base name of a symbol after its last '/' module qualifier.
def xac_sym_base_name(s: Any) -> str:
    low = string_downcase(str(s))
    i = xac_last_slash_idx(low, 0, -1)
    if (i < 0):
        return low
    else:
        return al_sub(low, al_wrap((i + 1)), al_len(low))

# Push every element of a vector literal onto an explicit scan stack.
def xac_push_vec_elems(v: Any, i: int, stk: list[Any]) -> list[Any]:
    if (i < 0):
        return stk
    else:
        return xac_push_vec_elems(v, al_wrap((i - 1)), cons(al_at(v, i), stk))

# Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set.
def xac_prune_scan_syms(stk: list[Any], acc: XacStrset) -> XacStrset:
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            return xac_prune_scan_syms(rem, map_put(acc, xac_sym_base_name(e), True))
        elif pairp(e):
            return xac_prune_scan_syms(cons(head(e), cons(tail(e), rem)), acc)
        elif vecp(e):
            return xac_prune_scan_syms(xac_push_vec_elems(e, al_wrap((al_len(e) - 1)), rem), acc)
        else:
            return xac_prune_scan_syms(rem, acc)

# Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms.
def xac_prune_def_name(f: Any) -> Any:
    if (pairp(f) and
        (al_eq(head(f), sym("def")) or
            al_eq(head(f), sym("def-")) or
            al_eq(head(f), sym("defun")) or
            al_eq(head(f), sym("defun-local"))) and
        (xac_proper_list_len_loop(f, 0) >= 4)):
        hdr = head(tail(f))
        if symbolp(hdr):
            return xac_sym_base_name(hdr)
        elif (pairp(hdr) and symbolp(head(hdr))):
            return xac_sym_base_name(head(hdr))
        else:
            return None
    else:
        return None

# Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
# requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
# type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
# refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
def xac_prune_maybe_contract_p(f: Any) -> bool:
    after = tail(tail(tail(f)))
    res_tp = xac_hdr_result_tparam_p(head(tail(f)))
    return al_or(
        xac_params_have_refinement_p(nth(2, f)),
        lambda: al_or(
            (
                (
                    (xac_ret_has_refinement_p(head(tail(after)), {}, res_tp) if pairp(tail(after)) else None)
                    if al_truthy(xac_arrow_sym_p(head(after)))
                    else None
                )
                if pairp(after)
                else None
            ),
            lambda: xac_split_contracts_has_any_p(xac_skip_cap_spec((
                tail(tail(after))
                if (pairp(after) and al_truthy(xac_arrow_sym_p(head(after))) and pairp(tail(after)))
                else after
            )), None)
        )
    )

# Is a module-body form a prunable candidate (a contract-free def)?
def xac_prune_candidate_p(f: Any) -> bool:
    return (
        al_bool((not (xac_prune_def_name(f) is None))) and
        al_bool((not al_truthy(xac_prune_maybe_contract_p(f))))
    )

# Gather every def form of a program: top level, module bodies, and impl and trait method clauses.
def xac_prune_all_defs(forms: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (xac_prune_def_name(f) is None)):
            return xac_prune_all_defs(rem, cons(f, acc))
        elif (pairp(f) and al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xac_prune_all_defs(rem, xac_prune_all_defs(tail(tail(f)), acc))
        elif al_truthy(xac_is_impl_form_p(f)):
            return xac_prune_all_defs(rem, xac_prune_all_defs(xac_impl_clauses(f), acc))
        elif al_truthy(xac_is_trait_form_p(f)):
            return xac_prune_all_defs(rem, xac_prune_all_defs(xac_trait_clauses(f), acc))
        else:
            return xac_prune_all_defs(rem, acc)

# Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header?
def xac_prune_tdecl_p(f: Any) -> bool:
    return (
        (
            (
                (
                    lambda h:
                        (
                            al_equal(h, "struct") or
                            (
                                al_equal(h, "defstruct") or
                                (
                                    al_equal(h, "data") or
                                    (al_equal(h, "type") or (al_equal(h, "enum") or al_equal(h, "newtype")))
                                )
                            )
                        )
                )(string_downcase(str(head(f))))
                if pairp(tail(f))
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
# xac-prune-any-tname-p compares mentioned symbols against.
def xac_prune_put_name(acc: XacStrset, nm: str) -> XacStrset:
    return map_put(map_put(acc, nm, True), xac_prune_strip_suffix(nm, al_len(nm)), True)

# Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`.
def xac_prune_variant_names(vs: Any, acc: XacStrset) -> XacStrset:
    if (not pairp(vs)):
        return acc
    elif symbolp(head(vs)):
        return xac_prune_variant_names(tail(vs), xac_prune_put_name(acc, xac_sym_base_name(head(vs))))
    elif (pairp(head(vs)) and symbolp(head(head(vs)))):
        return xac_prune_variant_names(tail(vs), xac_prune_put_name(acc, xac_sym_base_name(head(head(vs)))))
    else:
        return xac_prune_variant_names(tail(vs), acc)

# Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
# every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
# aliases) goes to `others`. Returns (aliases . others).
def xac_prune_tdecl_add(f: Any, al: dict[str, Any], others: XacStrset) -> tuple[dict[str, Any], XacStrset]:
    h = string_downcase(str(head(f)))
    raw = xac_type_hdr_name(head(tail(f)))
    nm = (None if (raw is None) else xac_sym_base_name(raw))
    o1 = (
        xac_prune_variant_names(tail(tail(f)), others)
        if (al_equal(h, "data") or al_equal(h, "enum"))
        else others
    )
    if (nm is None):
        return cons(al, o1)
    elif (al_equal(h, "type") and
        symbolp(head(tail(f))) and
        al_num_eq(xac_proper_list_len_loop(f, 0), 3) and
        (not (nm in al))):
        return cons(map_put(al, nm, nth(2, f)), o1)
    else:
        return cons(al, xac_prune_put_name(o1, nm))

# Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add).
def xac_prune_tdecls(forms: Any, acc: tuple[dict[str, Any], XacStrset]) -> tuple[dict[str, Any], XacStrset]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xac_prune_tdecls(rem, xac_prune_tdecls(tail(tail(f)), acc))
        elif al_truthy(xac_prune_tdecl_p(f)):
            return xac_prune_tdecls(rem, xac_prune_tdecl_add(f, acc[0], acc[1]))
        else:
            return xac_prune_tdecls(rem, acc)

# Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
# length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
# head (scalars, typed vectors, fn, values, user types), which is never plain.
def xac_prune_head_arity(h: Any) -> int:
    if (not symbolp(h)):
        return 0
    else:
        s = xac_unbang_str(h)
        if (al_equal(s, "list") or
            al_equal(s, "pvec") or
            al_equal(s, "?") or
            al_equal(s, "future") or
            al_equal(s, "vec") or
            al_equal(s, "vector")):
            return 1
        elif (al_equal(s, "pair") or al_equal(s, "map")):
            return 2
        elif al_equal(s, "tuple"):
            return -1
        elif al_equal(s, "or"):
            return -2
        else:
            return 0

# Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
# and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
# function type or length index)?
def xac_prune_plain_type_p(ty: Any, pa: XacStrset) -> bool:
    if symbolp(ty):
        return al_or(xac_known_prim_type_p(ty), lambda: al_bool((xac_sym_base_name(ty) in pa)))
    elif pairp(ty):
        ar = xac_prune_head_arity(head(ty))
        n = xac_proper_list_len_loop(tail(ty), 0)
        return (
            (
                xac_prune_plain_types_p(tail(ty), pa)
                if al_truthy((al_bool(al_num_eq(n, ar)) if (ar > 0) else al_bool((n >= al_wrap((0 - ar))))))
                else None
            )
            if (not al_num_eq(ar, 0))
            else None
        )
    else:
        return None

# Is every element of a proper list a plain type (xac-prune-plain-type-p)?
def xac_prune_plain_types_p(ts: Any, pa: XacStrset) -> bool:
    if (ts is None):
        return True
    elif pairp(ts):
        return (
            xac_prune_plain_types_p(tail(ts), pa)
            if al_truthy(xac_prune_plain_type_p(head(ts), pa))
            else None
        )
    else:
        return None

# One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
# Returns (changed . pa).
def xac_prune_pa_pass(names: list[str], al: dict[str, Any], others: XacStrset, pa: XacStrset, changed: bool) -> tuple[bool, XacStrset]:
    if (names is None):
        return cons(changed, pa)
    elif ((not (head(names) in pa)) and
        (not (head(names) in others)) and
        al_truthy(xac_prune_plain_type_p(al.get(head(names)), pa))):
        return xac_prune_pa_pass(tail(names), al, others, map_put(pa, head(names), True), True)
    else:
        return xac_prune_pa_pass(tail(names), al, others, pa, changed)

# Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types.
def xac_prune_pa_fix(al: dict[str, Any], others: XacStrset, pa: XacStrset) -> XacStrset:
    r = xac_prune_pa_pass(map_keys(al), al, others, pa, None)
    if al_truthy(head(r)):
        return xac_prune_pa_fix(al, others, tail(r))
    else:
        return tail(r)

# Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`.
def xac_prune_obl_tnames(names: list[str], pa: XacStrset, acc: XacStrset) -> XacStrset:
    if (names is None):
        return acc
    elif (head(names) in pa):
        return xac_prune_obl_tnames(tail(names), pa, acc)
    else:
        return xac_prune_obl_tnames(tail(names), pa, xac_prune_put_name(acc, head(names)))

# Is every parameter of a def either bare or a two-element `(name type)` with a plain type?
def xac_prune_params_plain_p(ps: Any, pa: XacStrset) -> bool:
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif symbolp(head(ps)):
        return xac_prune_params_plain_p(tail(ps), pa)
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and (tail(tail(head(ps))) is None)):
        return (
            xac_prune_params_plain_p(tail(ps), pa)
            if al_truthy(xac_prune_plain_type_p(head(tail(head(ps))), pa))
            else None
        )
    else:
        return None

# Are the parameter annotations and the declared return type (if any) of def `f` all plain?
def xac_prune_sig_plain_p(f: Any, pa: XacStrset) -> bool:
    after = tail(tail(tail(f)))
    return (
        (
            True
            if (not (pairp(after) and al_truthy(xac_arrow_sym_p(head(after))) and pairp(tail(after))))
            else xac_prune_plain_type_p(head(tail(after)), pa)
        )
        if al_truthy(xac_prune_params_plain_p(nth(2, f), pa))
        else None
    )

# Drop trailing '?' and '!' bytes from the first `n` bytes of `s`.
def xac_prune_strip_suffix(s: str, n: int) -> str:
    if ((n > 0) and
        (al_num_eq(al_at(s, al_wrap((n - 1))), 63) or al_num_eq(al_at(s, al_wrap((n - 1))), 33))):
        return xac_prune_strip_suffix(s, al_wrap((n - 1)))
    else:
        return al_sub(s, 0, n)

# Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`?
def xac_prune_tname_ends(s: str, i: int, j: int, n: int, tn: XacStrset) -> bool:
    d = string_find(s, "-", j)
    if (d < 0):
        return al_bool((al_sub(s, i, n) in tn))
    else:
        return (True if (al_sub(s, i, d) in tn) else xac_prune_tname_ends(s, i, al_wrap((d + 1)), n, tn))

# Try every component start of `s` at or after byte `i` for xac-prune-tname-ends.
def xac_prune_tname_starts(s: str, i: int, n: int, tn: XacStrset) -> bool:
    if (i > n):
        return None
    elif al_truthy(xac_prune_tname_ends(s, i, i, n, tn)):
        return True
    else:
        d = string_find(s, "-", i)
        if (d < 0):
            return None
        else:
            return xac_prune_tname_starts(s, al_wrap((d + 1)), n, tn)

# Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
# trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
def xac_prune_any_tname_p(syms: list[str], tn: XacStrset) -> bool:
    if (syms is None):
        return None
    elif al_truthy(xac_prune_tname_starts(head(syms), 0, al_len(head(syms)), tn)):
        return True
    elif al_truthy((
        lambda core:
            xac_prune_tname_starts(core, 0, al_len(core), tn)
    )(xac_prune_strip_suffix(head(syms), al_len(head(syms))))):
        return True
    else:
        return xac_prune_any_tname_p(tail(syms), tn)

# Is any string of `xs` in the set `s`?
def xac_prune_any_in_p(xs: list[str], s: XacStrset) -> bool:
    if (xs is None):
        return None
    elif (head(xs) in s):
        return True
    else:
        return xac_prune_any_in_p(tail(xs), s)

# Is a `let`-family binding list free of non-plain `((name type) value)` annotations?
def xac_prune_binds_plain_p(bs: Any, pa: XacStrset) -> bool:
    if (not pairp(bs)):
        return True
    elif (pairp(head(bs)) and pairp(head(head(bs)))):
        return (
            xac_prune_binds_plain_p(tail(bs), pa)
            if al_truthy(xac_prune_params_plain_p([head(head(bs))], pa))
            else None
        )
    else:
        return xac_prune_binds_plain_p(tail(bs), pa)

# Does a lambda/fn form carry a non-plain parameter or `-> type` annotation?
def xac_prune_lambda_obl_p(e: Any, pa: XacStrset) -> bool:
    return (
        True
        if (not pairp(tail(e)))
        else (
            True
            if (not al_truthy(xac_prune_params_plain_p(head(tail(e)), pa)))
            else (
                (
                    (
                        al_bool((not pairp(tail(tail(tail(e)))))) or
                        al_bool((not al_truthy(xac_prune_plain_type_p(head(tail(tail(tail(e)))), pa))))
                    )
                    if al_truthy(xac_arrow_sym_p(head(tail(tail(e)))))
                    else None
                )
                if pairp(tail(tail(e)))
                else None
            )
        )
    )

# Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
# or length parameters), or a non-plain signature?
def xac_prune_def_obl_p(e: Any, pa: XacStrset) -> bool:
    return al_or(
        xac_prune_maybe_contract_p(e),
        lambda: (pairp(head(tail(e))) or al_bool((not al_truthy(xac_prune_sig_plain_p(e, pa)))))
    )

# Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
# a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
# singleton symbol? Over-approximates on ordinary code (only keeps more defs).
def xac_prune_node_obl_p(e: Any, pa: XacStrset, tn: XacStrset) -> bool:
    h = (xac_unbang_str(head(e)) if symbolp(head(e)) else "")
    if (not (xac_prune_def_name(e) is None)):
        return xac_prune_def_obl_p(e, pa)
    elif (al_equal(h, "lambda") or al_equal(h, "fn")):
        return xac_prune_lambda_obl_p(e, pa)
    elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "letrec") or al_equal(h, "letrec*")):
        return (pairp(tail(e)) and al_bool((not al_truthy(xac_prune_binds_plain_p(head(tail(e)), pa)))))
    elif al_equal(h, "bind"):
        return (pairp(tail(e)) and al_bool((not al_truthy(xac_prune_params_plain_p(head(tail(e)), pa)))))
    elif (al_equal(h, "i64-vec") or
        al_equal(h, "f64-vec") or
        al_equal(h, "f32-vec") or
        al_equal(h, "i32-vec") or
        al_equal(h, "u8-vec")):
        return True
    elif (al_equal(h, "vec") or al_equal(h, "vector")):
        return (
            (
                (
                    al_or(
                        xac_known_prim_type_p(head(tail(e))),
                        lambda: (
                            al_bool((xac_sym_base_name(head(tail(e))) in pa)) or
                            al_bool((xac_sym_base_name(head(tail(e))) in tn))
                        )
                    )
                    if symbolp(head(tail(e)))
                    else None
                )
                if pairp(tail(tail(e)))
                else None
            )
            if pairp(tail(e))
            else None
        )
    elif al_equal(h, "or"):
        return xac_prune_has_quoted_sym_p(tail(e))
    else:
        return None

# Does a list contain a quoted symbol element `'s`?
def xac_prune_has_quoted_sym_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and
        al_eq(head(head(xs)), sym("quote")) and
        pairp(tail(head(xs))) and
        symbolp(head(tail(head(xs))))):
        return True
    else:
        return xac_prune_has_quoted_sym_p(tail(xs))

# Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
# carries a Wave-T12 annotation (xac-prune-node-obl-p).
def xac_prune_walk_obl_p(stk: list[Any], pa: XacStrset, tn: XacStrset) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if pairp(e):
            if al_truthy(xac_prune_node_obl_p(e, pa, tn)):
                return True
            else:
                return xac_prune_walk_obl_p(cons(head(e), cons(tail(e), rem)), pa, tn)
        elif vecp(e):
            return xac_prune_walk_obl_p(xac_push_vec_elems(e, al_wrap((al_len(e) - 1)), rem), pa, tn)
        else:
            return xac_prune_walk_obl_p(rem, pa, tn)

# Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
# self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
# mentions an obligation-bearing declared type name `tn`.
def xac_prune_def_infos(defs: list[Any], pa: XacStrset, tn: XacStrset, acc: list[Any]) -> list[Any]:
    if (defs is None):
        return acc
    else:
        f = head(defs)
        syms = map_keys(xac_prune_scan_syms([f], {}))
        self = al_or(xac_prune_walk_obl_p([f], pa, tn), lambda: xac_prune_any_tname_p(syms, tn))
        return xac_prune_def_infos(tail(defs), pa, tn, cons([xac_prune_def_name(f), syms, self], acc))

# One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set).
def xac_prune_obl_pass(infos: list[Any], obl: XacStrset, changed: bool) -> tuple[bool, XacStrset]:
    if (infos is None):
        return cons(changed, obl)
    else:
        inf = head(infos)
        nm = al_at(inf, 0)
        if ((not (nm in obl)) and
            (al_truthy(al_at(inf, 2)) or al_truthy(xac_prune_any_in_p(al_at(inf, 1), obl)))):
            return xac_prune_obl_pass(tail(infos), map_put(obl, nm, True), True)
        else:
            return xac_prune_obl_pass(tail(infos), obl, changed)

# Iterate xac-prune-obl-pass to its fixpoint.
def xac_prune_obl_fix(infos: list[Any], obl: XacStrset) -> XacStrset:
    r = xac_prune_obl_pass(infos, obl, None)
    if al_truthy(head(r)):
        return xac_prune_obl_fix(infos, tail(r))
    else:
        return tail(r)

# Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation.
def xac_prune_obligated_names(forms: list[Any]) -> XacStrset:
    td = xac_prune_tdecls(forms, cons({}, {}))
    pa = xac_prune_pa_fix(head(td), tail(td), {})
    tn = xac_prune_obl_tnames(map_keys(head(td)), pa, tail(td))
    return xac_prune_obl_fix(xac_prune_def_infos(xac_prune_all_defs(forms, None), pa, tn, None), {})

# Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
# comparison/logical predicate head), or a plain rename of a refined alias?
def xac_refined_alias_body_p(b: Any, ra: XacStrset) -> bool:
    if symbolp(b):
        return al_bool((xac_sym_base_name(b) in ra))
    elif (pairp(b) and
        al_num_eq(xac_proper_list_len_loop(b, 0), 3) and
        symbolp(head(b)) and
        symbolp(head(tail(b)))):
        h = xac_unbang_str(head(b))
        return (
            xac_ret_pred_head_p(nth(2, b))
            if (al_equal(h, "i64") or
                al_equal(h, "int") or
                al_equal(h, "integer") or
                al_equal(h, "fixnum") or
                al_equal(h, "num") or
                al_equal(h, "number") or
                al_equal(h, "f64") or
                al_equal(h, "float") or
                (xac_sym_base_name(head(b)) in ra))
            else None
        )
    else:
        return None

# One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra).
def xac_ra_pass(names: list[str], al: dict[str, Any], others: XacStrset, ra: XacStrset, changed: bool) -> tuple[bool, XacStrset]:
    if (names is None):
        return cons(changed, ra)
    elif ((not (head(names) in ra)) and
        (not (head(names) in others)) and
        al_truthy(xac_refined_alias_body_p(al.get(head(names)), ra))):
        return xac_ra_pass(tail(names), al, others, map_put(ra, head(names), True), True)
    else:
        return xac_ra_pass(tail(names), al, others, ra, changed)

# Iterate xac-ra-pass to its fixpoint.
def xac_ra_fix(al: dict[str, Any], others: XacStrset, ra: XacStrset) -> XacStrset:
    r = xac_ra_pass(map_keys(al), al, others, ra, None)
    if al_truthy(head(r)):
        return xac_ra_fix(al, others, tail(r))
    else:
        return tail(r)

# Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
# chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
def xac_refined_alias_names(forms: Any) -> XacStrset:
    td = xac_prune_tdecls(forms, cons({}, {}))
    return xac_ra_fix(head(td), tail(td), {})

# Does some `(name type)` parameter of a def use a refined alias in `ra` as its type?
def xac_params_alias_p(ps: Any, ra: XacStrset) -> bool:
    if (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        symbolp(head(tail(head(ps)))) and
        (xac_sym_base_name(head(tail(head(ps)))) in ra)):
        return True
    else:
        return xac_params_alias_p(tail(ps), ra)

# Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
# type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
def xac_def_alias_refined_p(f: Any, ra: XacStrset, params: bool) -> bool:
    return (
        (
            lambda after:
                al_or(
                    (
                        (
                            (
                                pairp(tail(after)) and
                                (symbolp(head(tail(after))) and al_bool((xac_sym_base_name(head(tail(after))) in ra)))
                            )
                            if al_truthy(xac_arrow_sym_p(head(after)))
                            else None
                        )
                        if pairp(after)
                        else None
                    ),
                    lambda: (xac_params_alias_p(nth(2, f), ra) if al_truthy(params) else None)
                )
        )(tail(tail(tail(f))))
        if (not (xac_prune_def_name(f) is None))
        else None
    )

# Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)?
def xac_prune_lib_mod_p(f: Any, libs: XacStrset) -> bool:
    return (
        pairp(f) and
        (
            al_eq(head(f), sym("module")) and
            (pairp(tail(f)) and (symbolp(head(tail(f))) and al_bool((str(head(tail(f))) in libs))))
        )
    )

# Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
# obligation (its base name is not in the obligated-name set `obl`)?
# Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
# anti-skip counters (which count such defs) never exceed what the verifiers see.
def xac_prune_cand_in_p(f: Any, lib: bool, obl: XacStrset, ra: XacStrset) -> bool:
    return (
        (
            (lib if al_truthy(lib) else al_bool((not (xac_prune_def_name(f) in obl))))
            if (not al_truthy(xac_def_alias_refined_p(f, ra, True)))
            else None
        )
        if al_truthy(xac_prune_candidate_p(f))
        else None
    )

# Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
# (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
def xac_prune_split_loop(forms: list[Any], libs: XacStrset, obl: XacStrset, ra: XacStrset, cands: list[Any], roots: list[Any]) -> tuple[list[Any], list[Any]]:
    if (forms is None):
        return cons(cands, roots)
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("module")) and pairp(tail(f))):
            sub = xac_prune_split_body(tail(tail(f)), xac_prune_lib_mod_p(f, libs), obl, ra, cands, roots)
            return xac_prune_split_loop(tail(forms), libs, obl, ra, head(sub), tail(sub))
        else:
            return xac_prune_split_loop(tail(forms), libs, obl, ra, cands, cons(f, roots))

# Classify the forms of one module body for xac-prune-split-loop.
def xac_prune_split_body(body: Any, lib: bool, obl: XacStrset, ra: XacStrset, cands: list[Any], roots: list[Any]) -> tuple[list[Any], list[Any]]:
    if (not pairp(body)):
        return cons(cands, roots)
    elif al_truthy(xac_prune_cand_in_p(head(body), lib, obl, ra)):
        return xac_prune_split_body(tail(body), lib, obl, ra, cons(head(body), cands), roots)
    elif (pairp(head(body)) and al_eq(head(head(body)), sym("export"))):
        return xac_prune_split_body(tail(body), lib, obl, ra, cands, roots)
    else:
        return xac_prune_split_body(tail(body), lib, obl, ra, cands, cons(head(body), roots))

# One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
# name is referenced. Returns (changed kept-ids names).
def xac_prune_pass(cands: list[Any], idx: int, kept_ids: dict[int, bool], names: XacStrset, changed: bool) -> list[Any]:
    if (cands is None):
        return [changed, kept_ids, names]
    else:
        f = head(cands)
        nm = xac_prune_def_name(f)
        if ((idx in kept_ids) or (not (nm in names))):
            return xac_prune_pass(tail(cands), al_wrap((idx + 1)), kept_ids, names, changed)
        else:
            return xac_prune_pass(tail(cands), al_wrap((idx + 1)), map_put(kept_ids, idx, True), xac_prune_scan_syms([f], names), True)

# Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
# those whose base name it contains).
def xac_prune_fix(cands: list[Any], kept_ids: dict[int, bool], names: XacStrset) -> XacStrset:
    r = xac_prune_pass(cands, 0, kept_ids, names, None)
    if al_truthy(al_at(r, 0)):
        return xac_prune_fix(cands, al_at(r, 1), al_at(r, 2))
    else:
        return al_at(r, 2)

# Base names of all candidates (kept or not) for export-list filtering.
def xac_prune_cand_names(cands: list[Any], acc: XacStrset) -> XacStrset:
    if (cands is None):
        return acc
    else:
        return xac_prune_cand_names(tail(cands), map_put(acc, xac_prune_def_name(head(cands)), True))

# Drop exported names that only refer to pruned defs.
def xac_prune_export_syms(xs: Any, dropped: XacStrset, acc: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return reverse(acc)
    elif (symbolp(head(xs)) and (xac_sym_base_name(head(xs)) in dropped)):
        return xac_prune_export_syms(tail(xs), dropped, acc)
    else:
        return xac_prune_export_syms(tail(xs), dropped, cons(head(xs), acc))

# Rewrite one module body, dropping pruned candidate defs and their export entries.
def xac_prune_body(body: Any, lib: bool, obl: XacStrset, ra: XacStrset, kept: XacStrset, dropped: XacStrset, acc: list[Any]) -> list[Any]:
    if (not pairp(body)):
        return reverse(acc)
    elif (al_truthy(xac_prune_cand_in_p(head(body), lib, obl, ra)) and
        (not (xac_prune_def_name(head(body)) in kept))):
        return xac_prune_body(tail(body), lib, obl, ra, kept, dropped, acc)
    elif (pairp(head(body)) and al_eq(head(head(body)), sym("export"))):
        return xac_prune_body(tail(body), lib, obl, ra, kept, dropped, cons(cons(sym("export"), xac_prune_export_syms(tail(head(body)), dropped, None)), acc))
    else:
        return xac_prune_body(tail(body), lib, obl, ra, kept, dropped, cons(head(body), acc))

# Rewrite top-level forms with every module body pruned.
def xac_prune_forms_loop(forms: list[Any], libs: XacStrset, obl: XacStrset, ra: XacStrset, kept: XacStrset, dropped: XacStrset, acc: list[Any]) -> list[Any]:
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        return xac_prune_forms_loop(tail(forms), libs, obl, ra, kept, dropped, cons(
            (
                cons(
                    sym("module"),
                    cons(
                        head(tail(f)),
                        xac_prune_body(tail(tail(f)), xac_prune_lib_mod_p(f, libs), obl, ra, kept, dropped, None)
                    )
                )
                if (pairp(f) and al_eq(head(f), sym("module")) and pairp(tail(f)))
                else f
            ),
            acc
        ))

# Names of pruned (unreachable) candidates that no kept candidate shares a base name with.
def xac_prune_dropped(names: list[str], kept: XacStrset, acc: XacStrset) -> XacStrset:
    if (names is None):
        return acc
    elif (head(names) in kept):
        return xac_prune_dropped(tail(names), kept, acc)
    else:
        return xac_prune_dropped(tail(names), kept, map_put(acc, head(names), True))

# Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count).
def xac_prune_verify_forms(forms: list[Any], libs: XacStrset) -> tuple[list[Any], int]:
    obl = xac_prune_obligated_names(forms)
    ra = xac_refined_alias_names(forms)
    sp = xac_prune_split_loop(forms, libs, obl, ra, None, None)
    cands = head(sp)
    names0 = xac_prune_scan_syms(tail(sp), {})
    kept = xac_prune_fix(cands, {}, names0)
    dropped = xac_prune_dropped(map_keys(xac_prune_cand_names(cands, {})), kept, {})
    if (map_keys(dropped) is None):
        return cons(forms, 0)
    else:
        return cons(xac_prune_forms_loop(forms, libs, obl, ra, kept, dropped, None), al_len(map_keys(dropped)))

# Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry.
def xac_prune_lib_filter(mods: list[str], entry_mods: XacStrset, imported: XacStrset, acc: XacStrset) -> XacStrset:
    if (mods is None):
        return acc
    elif ((head(mods) in imported) and (not (head(mods) in entry_mods))):
        return xac_prune_lib_filter(tail(mods), entry_mods, imported, map_put(acc, head(mods), True))
    else:
        return xac_prune_lib_filter(tail(mods), entry_mods, imported, acc)

# Set of the strings in a list.
def xac_prune_str_set(xs: list[str], acc: XacStrset) -> XacStrset:
    if (xs is None):
        return acc
    else:
        return xac_prune_str_set(tail(xs), map_put(acc, head(xs), True))

# The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
# final newline added when missing (mirrors xac-concat-pair-contents-loop).
def xac_prune_entry_part(raw: str) -> str:
    n = al_len(raw)
    sb = xac_skip_shebang(raw, n)
    txt = (("\n" + al_sub(raw, sb, n)) if (sb > 0) else raw)
    tn = al_len(txt)
    if ((tn > 0) and al_num_eq(al_at(txt, al_wrap((tn - 1))), 10)):
        return txt
    else:
        return (txt + "\n")

# Library module names from the bundle text and the entry part it ends with: declared in the bundle,
# imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
def xac_prune_lib_mods_text(btxt: str, part: str) -> XacStrset:
    er = xac_parse_lisp(part)
    br = xac_parse_lisp(btxt)
    es = (xac_scan_ast_mods_imports(tail(er)) if al_truthy(head(er)) else cons(None, None))
    bs = (xac_scan_ast_mods_imports(tail(br)) if al_truthy(head(br)) else cons(None, None))
    if (al_truthy(head(es)) and al_truthy(head(bs))):
        return xac_prune_lib_filter(map_keys(al_at(tail(bs), 0)), al_at(tail(es), 0), xac_prune_str_set(al_at(tail(bs), 1), {}), {})
    else:
        return {}

# Names of the modules a bundled verification input took from imported library files. `bundle` is the
# private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
# bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
# with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
# as a library; every module gets the obligation-aware rule).
# !caps: (!fs-ro !try)
def xac_prune_lib_mods(bundle: str, entry_raw: Any) -> XacStrset:
    rb = xa_try((lambda : read_file(bundle)))
    if (al_eq(al_at(rb, 0), sym("ok")) and stringp(al_at(rb, 1)) and stringp(entry_raw)):
        btxt = al_at(rb, 1)
        part = xac_prune_entry_part(entry_raw)
        lb = al_len(btxt)
        lp = al_len(part)
        if ((lb >= lp) and al_equal(al_sub(btxt, al_wrap((lb - lp)), lb), part)):
            return xac_prune_lib_mods_text(btxt, part)
        else:
            return {}
    else:
        return {}

# Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
# xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
# !caps: (!fs-ro !try)
def xac_verify_lib_mods(bundle: str, bpair: Any) -> XacStrset:
    if (pairp(bpair) and vecp(head(bpair)) and (al_len(head(bpair)) >= 4)):
        return xac_prune_lib_mods(bundle, al_at(head(bpair), 3))
    else:
        return {}

# Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
# `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
# round-trips through the reader.
# !caps: !fs
def xac_prune_verify_file(src: str, libs: XacStrset, dir: str, tag: str) -> XacResult[Any]:
    return xac_let_ok_with(
        e(cons(None, ("parse error in " + src + ": " + e))),
        forms(xac_parse_lisp(read_file(src)))(),
        (
            lambda pr:
                (
                    cons(True, src)
                    if al_num_eq(tail(pr), 0)
                    else (
                        lambda text, dest:
                            xac_let_ok(
                                roundtrip(xac_parse_lisp(text))(),
                                (
                                    (write_file(dest, text), cons(True, dest))[-1]
                                    if al_equal(roundtrip, head(pr))
                                    else cons(None, "pruned verification source changed a kept form")
                                )
                            )
                    )(format_program(head(pr)), xac_path_join(dir, (tag + "_pruned.aln")))
                )
        )(xac_prune_verify_forms(forms, libs))
    )

# Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation.
# !caps: !fs
def xac_verify_runtime_source(source: str, dir: str) -> XacResult[Any]:
    return xac_let_ok_with(
        e(cons(None, ("parse error in " + source + ": " + e))),
        forms(xac_parse_lisp(read_file(source)))(),
        xac_let_ok(
            (projected(xac_verify_project_forms(forms, None, 0, {})))(),
            (
                lambda laws:
                    (
                        cons(True, cons(source, laws))
                        if al_num_eq(laws, 0)
                        else (
                            lambda runtime_src:
                                (
                                    lambda runtime_forms:
                                        (
                                            lambda runtime_text:
                                                xac_let_ok(
                                                    roundtrip(xac_parse_lisp(runtime_text))(),
                                                    (
                                                        (write_file(runtime_src, runtime_text), cons(True, cons(runtime_src, laws)))[-1]
                                                        if al_equal(roundtrip, runtime_forms)
                                                        else cons(None, "runtime source projection changed an executable form")
                                                    )
                                                )
                                        )(format_program(runtime_forms))
                                )(head(projected))
                        )(xac_path_join(dir, "runtime.aln"))
                    )
            )(tail(projected))
        )
    )

# Count functions with any contract/refinement and top-level law declarations across a parsed program.
def xac_count_native_loop(forms: list[Any], s_acc: int, l_acc: int, cur_mod: Any, base_tmap: XacStrintmap, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap, ra: XacStrset) -> tuple[int, int]:
    if (forms is None):
        return cons(s_acc, l_acc)
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            pairp(tail(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            mt = mtyps.get(mname)
            mod_t0 = (
                base_tmap
                if (mt is None)
                else xac_bind_imported_tkeys(map_keys(mt), mname, None, True, base_tmap)
            )
            mod_t = xac_resolve_imp_tmap_loop(tail(tail(f)), mname, mod_t0, mexps, mtyps)
            sub = xac_count_native_loop(tail(tail(f)), 0, 0, mname, mod_t, mod_t, mexps, mtyps, ra)
            return xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        elif (pairp(f) and al_eq(head(f), sym("import"))):
            nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps)
            return xac_count_native_loop(rem, s_acc, l_acc, cur_mod, base_tmap, nt, mexps, mtyps, ra)
        elif al_truthy(xac_is_law_form_p(f)):
            return xac_count_native_loop(rem, s_acc, (l_acc + 1), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        elif al_truthy(xac_is_impl_form_p(f)):
            sub = xac_count_native_loop(xac_impl_clauses(f), 0, 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
            return xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        elif al_truthy(xac_is_trait_form_p(f)):
            sub = xac_count_native_loop(xac_trait_clauses(f), 0, 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
            return xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        else:
            return xac_count_native_loop(rem, (
                (s_acc + 1)
                if (al_truthy(xac_defun_has_any_contract_with(f, tmap)) or
                    al_truthy(xac_def_alias_refined_p(f, ra, True)))
                else s_acc
            ), l_acc, cur_mod, base_tmap, tmap, mexps, mtyps, ra)

# Parse a source file and count declared specs and laws for --verify-native completeness checks.
# !caps: !fs-ro
def xac_count_native_specs_and_laws_file(path: str) -> XacResult[Any]:
    return xac_let_ok_with(
        e(cons(None, ("parse error in " + path + ": " + e))),
        forms(xac_parse_lisp(read_file(path)))(),
        (
            lambda st:
                (
                    lambda base_t:
                        (
                            lambda mtyps:
                                (
                                    lambda top_t:
                                        cons(
                                            True,
                                            xac_count_native_loop(forms, 0, 0, None, base_t, top_t, {}, mtyps, xac_refined_alias_names(forms))
                                        )
                                )(xac_resolve_imp_tmap_loop(forms, None, base_t, {}, mtyps))
                        )(tail(st))
                )(head(st))
        )(xac_collect_mod_tdecls_state(forms, None, {}, {}))
    )

# Advance past consecutive ASCII decimal digits starting at index i.
def xac_scan_digits_end(s: str, i: int, n: int) -> int:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xac_scan_digits_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Find the first whitespace-delimited key=<uint> metric in tool output.
def xac_extract_stat_uint_loop(text: str, key: str, klen: int, start: int) -> Any:
    hit = xac_str_find_from(text, key, start)
    if (hit < 0):
        return None
    else:
        ok_bnd = (True if al_num_eq(hit, 0) else xac_ws_byte_p(al_at(text, al_wrap((hit - 1)))))
        dstart = al_wrap((hit + klen))
        if al_truthy(ok_bnd):
            dend = xac_scan_digits_end(text, dstart, al_len(text))
            num_s = al_sub(text, dstart, dend)
            if ((dend > dstart) and
                (al_num_eq(dend, al_len(text)) or al_truthy(xac_ws_byte_p(al_at(text, dend))))):
                return xac_parse_uint(num_s)
            else:
                return xac_extract_stat_uint_loop(text, key, klen, dstart)
        else:
            return xac_extract_stat_uint_loop(text, key, klen, dstart)

# Extract the first unsigned integer metric matching key from verifier or optimizer stats output.
def xac_extract_stat_uint(text: str, key: str) -> Any:
    return xac_extract_stat_uint_loop(text, key, al_len(key), 0)

# Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines.
def xac_extract_stat_uint_last_loop(text: str, key: str, klen: int, start: int, last_v: Any) -> Any:
    hit = xac_str_find_from(text, key, start)
    if (hit < 0):
        return last_v
    else:
        ok_bnd = (True if al_num_eq(hit, 0) else xac_ws_byte_p(al_at(text, al_wrap((hit - 1)))))
        dstart = al_wrap((hit + klen))
        if al_truthy(ok_bnd):
            dend = xac_scan_digits_end(text, dstart, al_len(text))
            num_s = al_sub(text, dstart, dend)
            v = (
                xac_parse_uint(num_s)
                if ((dend > dstart) and
                    (al_num_eq(dend, al_len(text)) or al_truthy(xac_ws_byte_p(al_at(text, dend)))))
                else None
            )
            return xac_extract_stat_uint_last_loop(text, key, klen, (dstart if (v is None) else dend), (last_v if (v is None) else v))
        else:
            return xac_extract_stat_uint_last_loop(text, key, klen, dstart, last_v)

# Extract the final unsigned integer metric matching key from verifier or optimizer stats output.
def xac_extract_stat_uint_last(text: str, key: str) -> Any:
    return xac_extract_stat_uint_last_loop(text, key, al_len(key), 0, None)

# Return the first existing regular file path from a candidate list.
# !caps: (!fs-ro !try)
def xac_probe_regular(paths: XacStrlist) -> Any:
    if (paths is None):
        return None
    elif al_truthy(xac_regular_file_p(head(paths))):
        return head(paths)
    else:
        return xac_probe_regular(tail(paths))

# Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification.
# !caps: (!fs-ro !exec !try)
def xac_resolve_opt_rules_lean(self_dir: str) -> Any:
    d = xac_real_self_dir(self_dir)
    if al_truthy(xac_abs_path_p(d)):
        return xac_probe_regular([
            xac_path_join(d, "../bench/verify/alien_opt_rules.lean"),
            xac_path_join(d, "bench/verify/alien_opt_rules.lean")
        ])
    else:
        return None

# Check whether a list of strings contains an exact match for needle.
def xac_str_list_contains_p(xs: XacStrlist, needle: str) -> bool:
    return xac_list_contains_p(xs, needle)

# Check whether string s ends with suffix suf.
def xac_str_ends_with_p(s: str, suf: str) -> bool:
    slen = al_len(s)
    suflen = al_len(suf)
    return (al_bool((slen >= suflen)) and al_equal(al_sub(s, al_wrap((slen - suflen)), slen), suf))

# Check whether string s starts with prefix pfx.
def xac_str_starts_with_p(s: str, pfx: str) -> bool:
    slen = al_len(s)
    plen = al_len(pfx)
    return (al_bool((slen >= plen)) and al_equal(al_sub(s, 0, plen), pfx))

# Tail-recursively count elements of a list matching a pure predicate.
def xac_list_count_p[A](xs: list[A], pred: Callable[[A], bool], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return xac_list_count_p(tail(xs), pred, ((acc + 1) if al_truthy(pred(head(xs))) else acc))

# Count optimizer soundness theorems matching the opt_*_sound naming convention.
def xac_count_opt_sound_thms(thm_names: XacStrlist, acc: int) -> int:
    return xac_list_count_p(thm_names, (lambda nm: (xac_str_ends_with_p(nm, "_sound") if al_truthy(xac_str_starts_with_p(nm, "opt_")) else None)), acc)

# Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws.
# !caps: (!io !fs !exec !try)
def xac_run_opt_for_verify(opts: XacOpts, self_dir: str, src_path: str) -> XacResult[Any]:
    if (not (opts.get("opt-laws") is None)):
        return cons(
            None,
            "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)"
        )
    else:
        return xac_let_ok(
            (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
            (
                lambda tmp_opt:
                    (
                        lambda tmp_cert:
                            (
                                lambda want_stats:
                                    (
                                        lambda cmd:
                                            (
                                                lambda ex:
                                                    (
                                                        lambda rc:
                                                            (
                                                                lambda out:
                                                                    (
                                                                        lambda err:
                                                                            (
                                                                                (xac_rm_temp_dir(tmp_dir), (xac_forward_io(out, err) if (opts.get("json") is None) else None), cons(
                                                                                    None,
                                                                                    (
                                                                                        xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed")
                                                                                        if al_truthy(opts.get("json"))
                                                                                        else "alien-opt proof-carrying optimization failed"
                                                                                    )
                                                                                ))[-1]
                                                                                if ((not al_num_eq(rc, 0)) or
                                                                                    (not al_truthy(xac_regular_file_p(tmp_opt))) or
                                                                                    (not al_truthy(xac_regular_file_p(tmp_cert))))
                                                                                else (
                                                                                    lambda combined:
                                                                                        (
                                                                                            lambda rw:
                                                                                                (
                                                                                                    lambda vf:
                                                                                                        (
                                                                                                            (xac_safe_unlink(tmp_opt), xac_safe_unlink(tmp_cert), xac_rm_temp_dir(tmp_dir), cons(
                                                                                                                None,
                                                                                                                ("alien-opt rewrite verification failed (rewritten=" + ("missing" if (rw is None) else str(rw)) + ", verified=" + ("missing" if (vf is None) else str(vf)) + ")")
                                                                                                            ))[-1]
                                                                                                            if ((rw is None) or (vf is None) or (not al_num_eq(rw, vf)))
                                                                                                            else ((
                                                                                                                (xac_write_stdout(out), xac_write_stderr(err))[-1]
                                                                                                                if (al_truthy(want_stats) and (opts.get("json") is None))
                                                                                                                else None
                                                                                                            ), cons(True, [cons(tmp_dir, tmp_opt), rw]))[-1]
                                                                                                        )
                                                                                                )(xac_extract_stat_uint(combined, "verified="))
                                                                                        )(xac_extract_stat_uint(combined, "rewritten="))
                                                                                )((out + "\n" + err))
                                                                            )
                                                                    )(nth(2, ex))
                                                            )(nth(1, ex))
                                                    )(nth(0, ex))
                                            )(sys_exec(cmd, ""))
                                    )([opt_bin, "--file", src_path, "--out", tmp_opt, "--emit-lean-proof", tmp_cert, "--stats"])
                            )(opts.get("opt-stats"))
                    )(xac_path_join(tmp_dir, "opt_cert.lean"))
            )(xac_path_join(tmp_dir, "opt.aln"))
        )

# Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens.
def xac_lean_scan_loop(s: str, i: int, n: int, thm: int, thm_names: XacStrlist, forb: XacStrlist, mod_name: str, expect: int, istk: list[int]) -> list[Any]:
    if (i >= n):
        return [
            thm,
            reverse(thm_names),
            reverse(forb),
            ("AlienExtracted" if al_num_eq(al_len(mod_name), 0) else mod_name)
        ]
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 45)):
            return xac_lean_scan_loop(s, xac_lean_skip_line_comment(s, al_wrap((i + 2)), n), n, thm, thm_names, forb, mod_name, expect, istk)
        elif (al_num_eq(c, 47) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 45)):
            return xac_lean_scan_loop(s, xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, 1), n, thm, thm_names, forb, mod_name, expect, istk)
        elif (al_num_eq(c, 194) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 171)):
            return xac_lean_scan_loop(s, al_wrap((i + 2)), n, thm, thm_names, forb, mod_name, expect, istk)
        elif (al_num_eq(c, 194) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 187)):
            return xac_lean_scan_loop(s, al_wrap((i + 2)), n, thm, thm_names, forb, mod_name, 0, istk)
        elif (al_num_eq(c, 123) and (not (istk is None))):
            return xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, cons(al_wrap((head(istk) + 1)), tail(istk)))
        elif (al_num_eq(c, 125) and (not (istk is None))):
            if al_num_eq(head(istk), 0):
                ir = xac_lean_skip_interp_str(s, al_wrap((i + 1)), n)
                if al_truthy(head(ir)):
                    return xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, istk)
                else:
                    return xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, tail(istk))
            else:
                return xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, cons(al_wrap((head(istk) - 1)), tail(istk)))
        elif (al_num_eq(c, 33) and
            (al_wrap((i + 1)) < n) and
            al_num_eq(al_at(s, al_wrap((i + 1))), 34) and
            (i > 0) and
            al_truthy(xac_lean_ident_char_p(al_at(s, al_wrap((i - 1)))))):
            ir = xac_lean_skip_interp_str(s, al_wrap((i + 2)), n)
            if al_truthy(head(ir)):
                return xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, cons(0, istk))
            else:
                return xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, istk)
        elif (al_num_eq(c, 114) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 35)):
            hr = xac_lean_count_hashes(s, al_wrap((i + 1)), n, 0)
            hashes = head(hr)
            qpos = tail(hr)
            if ((hashes > 0) and (qpos < n) and al_num_eq(al_at(s, qpos), 34)):
                return xac_lean_scan_loop(s, xac_lean_skip_raw_str(s, al_wrap((qpos + 1)), n, hashes), n, thm, thm_names, forb, mod_name, 0, istk)
            else:
                end = xac_lean_scan_ident_end(s, al_wrap((i + 1)), n)
                tok = al_sub(s, i, end)
                nforb = (cons(tok, forb) if al_truthy(xac_lean_forbidden_tok_p(tok)) else forb)
                if al_num_eq(expect, 1):
                    return xac_lean_scan_loop(s, end, n, (thm + 1), cons(tok, thm_names), nforb, mod_name, 0, istk)
                elif al_num_eq(expect, 2):
                    mn = (tok if al_num_eq(al_len(mod_name), 0) else mod_name)
                    return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, 0, istk)
                else:
                    return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 0, istk)
        elif al_num_eq(c, 34):
            return xac_lean_scan_loop(s, xac_lean_skip_str(s, al_wrap((i + 1)), n), n, thm, thm_names, forb, mod_name, 0, istk)
        elif al_num_eq(c, 39):
            return xac_lean_scan_loop(s, xac_lean_skip_char(s, al_wrap((i + 1)), n), n, thm, thm_names, forb, mod_name, 0, istk)
        elif al_truthy(xac_lean_ident_start_p(c)):
            end = xac_lean_scan_ident_end(s, al_wrap((i + 1)), n)
            tok = al_sub(s, i, end)
            nforb = (cons(tok, forb) if al_truthy(xac_lean_forbidden_tok_p(tok)) else forb)
            if al_num_eq(expect, 1):
                return xac_lean_scan_loop(s, end, n, (thm + 1), cons(tok, thm_names), nforb, mod_name, 0, istk)
            elif al_num_eq(expect, 2):
                mn = (tok if al_num_eq(al_len(mod_name), 0) else mod_name)
                return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, 0, istk)
            elif al_equal(tok, "private"):
                return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 3, istk)
            elif al_equal(tok, "theorem"):
                return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, (0 if al_num_eq(expect, 3) else 1), istk)
            elif al_equal(tok, "namespace"):
                return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 2, istk)
            else:
                return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 0, istk)
        elif al_truthy(xac_ws_byte_p(c)):
            return xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, expect, istk)
        else:
            return xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, istk)

# A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
# synthetic helper, whatever namespace its function lives in.
def xac_spec_suffix_p(tname: str) -> bool:
    return (xac_str_ends_with_p(tname, "_spec") if (al_len(tname) >= 6) else None)

# Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
# monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
# exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
# method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
def xac_prelude_thm_p(tname: str) -> bool:
    return (
        True
        if al_equal(tname, "aTruth_aBool")
        else (
            True
            if al_equal(tname, "aTruth_if_true_nil")
            else al_or(
                xac_str_starts_with_p(tname, "__xal_vlen_"),
                lambda: al_or(
                    (
                        al_bool((not al_truthy(xac_spec_suffix_p(tname))))
                        if al_truthy(xac_str_starts_with_p(tname, "__xat_"))
                        else None
                    ),
                    lambda: (
                        True
                        if al_equal(tname, "aMapGetList_remove_ne")
                        else (
                            True
                            if al_equal(tname, "aMapGetOrList_remove_ne")
                            else (
                                True
                                if al_equal(tname, "aMapAnyDataTagCmp_sym")
                                else (
                                    True
                                    if al_equal(tname, "aMapAnyDataTagCmp_str")
                                    else (
                                        True
                                        if al_equal(tname, "aMapAnyDataTagCmp_nil")
                                        else (
                                            True
                                            if al_equal(tname, "aMapHasList_put_eq")
                                            else (
                                                True
                                                if al_equal(tname, "aMapHasList_put_ne")
                                                else (
                                                    True
                                                    if al_equal(tname, "aMapHasList_remove_eq")
                                                    else (
                                                        True
                                                        if al_equal(tname, "aMapHasList_remove_ne")
                                                        else (
                                                            True
                                                            if al_equal(tname, "aI64VecLenTyped_set")
                                                            else (
                                                                True
                                                                if al_equal(tname, "aI32VecLenTyped_set")
                                                                else (
                                                                    True
                                                                    if al_equal(tname, "aU8VecLenTyped_set")
                                                                    else (
                                                                        True
                                                                        if al_equal(tname, "aF32VecLenTyped_set")
                                                                        else (
                                                                            True
                                                                            if al_equal(tname, "aF32VecLenTyped_scale")
                                                                            else al_or(
                                                                                xac_str_starts_with_p(tname, "__xal_inv_"),
                                                                                lambda: al_or(
                                                                                    xac_prelude_t18_a_p(tname),
                                                                                    lambda: al_or(xac_prelude_t18_b_p(tname), lambda: xac_prelude_t21c_p(tname))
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
    )

# Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
# emitted into every extraction and so excluded from user theorem counts.
# local
def xac_prelude_t21c_p(tname: str) -> bool:
    return (
        al_equal(tname, "aVecAppend_vec_len") or
        (
            al_equal(tname, "aVecAppend_i64_len") or
            (
                al_equal(tname, "aVecAppend_i32_len") or
                (
                    al_equal(tname, "aVecAppend_u8_len") or
                    (
                        al_equal(tname, "aVecPush_vec_len") or
                        (
                            al_equal(tname, "aVecPush_i64_len") or
                            (
                                al_equal(tname, "aVecPush_i32_len") or
                                (
                                    al_equal(tname, "aVecPush_u8_len") or
                                    (
                                        al_equal(tname, "aVecSub_vec_len") or
                                        (
                                            al_equal(tname, "aVecSub_i64_len") or
                                            (
                                                al_equal(tname, "aVecAppendChecked_length") or
                                                (
                                                    al_equal(tname, "aVecPushChecked_length") or
                                                    (
                                                        al_equal(tname, "aVecPushIntChecked_length") or
                                                        (
                                                            al_equal(tname, "aVecSubChecked_length") or
                                                            (
                                                                al_equal(tname, "aVecTakeChecked_length") or
                                                                (al_equal(tname, "aVecDropChecked_length") or al_equal(tname, "aVecTailChecked_length"))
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

# Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts.
# local
def xac_prelude_t18_a_p(tname: str) -> bool:
    return (
        al_equal(tname, "aAllElems_getElemOpt") or
        (
            al_equal(tname, "aAllElems_mono") or
            (
                al_equal(tname, "aAllElems_set") or
                (
                    al_equal(tname, "aAllList_append") or
                    (
                        al_equal(tname, "aAllList_car") or
                        (
                            al_equal(tname, "aAllList_cdr") or
                            (
                                al_equal(tname, "aAllList_cons") or
                                (
                                    al_equal(tname, "aAllList_headOr") or
                                    (
                                        al_equal(tname, "aAllList_mono") or
                                        (
                                            al_equal(tname, "aAllList_nth") or
                                            (
                                                al_equal(tname, "aAllList_nthNat") or
                                                (
                                                    al_equal(tname, "aAllList_revAcc") or
                                                    (
                                                        al_equal(tname, "aAllList_reverse") or
                                                        (
                                                            al_equal(tname, "aAllMapPairs_getList") or
                                                            (
                                                                al_equal(tname, "aAllMapPairs_getOrList") or
                                                                (
                                                                    al_equal(tname, "aAllMapPairs_mono") or
                                                                    (
                                                                        al_equal(tname, "aAllMapPairs_remove") or
                                                                        (
                                                                            al_equal(tname, "aAllMapVals_del_isSym") or
                                                                            (
                                                                                al_equal(tname, "aAllMapVals_del_str") or
                                                                                (
                                                                                    al_equal(tname, "aAllMapVals_del_sym") or
                                                                                    (
                                                                                        al_equal(tname, "aAllMapVals_getOr_isSym") or
                                                                                        (
                                                                                            al_equal(tname, "aAllMapVals_getOr_str") or
                                                                                            (
                                                                                                al_equal(tname, "aAllMapVals_getOr_sym") or
                                                                                                (
                                                                                                    al_equal(tname, "aAllMapVals_get_isSym") or
                                                                                                    (
                                                                                                        al_equal(tname, "aAllMapVals_get_str") or
                                                                                                        (
                                                                                                            al_equal(tname, "aAllMapVals_get_sym") or
                                                                                                            (
                                                                                                                al_equal(tname, "aAllMapVals_mono") or
                                                                                                                (
                                                                                                                    al_equal(tname, "aAllMapVals_put_isSym") or
                                                                                                                    (
                                                                                                                        al_equal(tname, "aAllMapVals_put_str") or
                                                                                                                        (
                                                                                                                            al_equal(tname, "aAllMapVals_put_sym") or
                                                                                                                            (
                                                                                                                                al_equal(tname, "aAllVec_getOr") or
                                                                                                                                (
                                                                                                                                    al_equal(tname, "aAllVec_mono") or
                                                                                                                                    (
                                                                                                                                        al_equal(tname, "aAllVec_ref") or
                                                                                                                                        (al_equal(tname, "aAllVec_set") or al_equal(tname, "aFix61Pred_in61"))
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

# Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts.
# local
def xac_prelude_t18_b_p(tname: str) -> bool:
    return (
        al_equal(tname, "aFix61Pred_noErr") or
        (
            al_equal(tname, "aFix61Pred_unbox") or
            (
                al_equal(tname, "aIntPred_noErr") or
                (
                    al_equal(tname, "aIntPred_unbox") or
                    (
                        al_equal(tname, "aIsMap_del_sym") or
                        (
                            al_equal(tname, "aIsMap_put_sym") or
                            (
                                al_equal(tname, "aKeyEq_sym_disjoint") or
                                (
                                    al_equal(tname, "aKeyEq_sym_iff") or
                                    (
                                        al_equal(tname, "aLenAcc_shift") or
                                        (
                                            al_equal(tname, "aMapGetOrList_of_has") or
                                            (
                                                al_equal(tname, "aMapGetOrList_of_not_has") or
                                                (
                                                    al_equal(tname, "aMapGetOr_sym_of_has") or
                                                    (
                                                        al_equal(tname, "aMapGetOr_sym_of_not_has") or
                                                        (
                                                            al_equal(tname, "aMapGet_del_sym_ne") or
                                                            (
                                                                al_equal(tname, "aMapGet_put_sym_ne") or
                                                                (
                                                                    al_equal(tname, "aMapGet_put_sym_same") or
                                                                    (
                                                                        al_equal(tname, "aMapHasB_del_sym_ne") or
                                                                        (
                                                                            al_equal(tname, "aMapHasB_del_sym_same") or
                                                                            (
                                                                                al_equal(tname, "aMapHasB_put_sym_ne") or
                                                                                (
                                                                                    al_equal(tname, "aMapHasB_put_sym_same") or
                                                                                    (
                                                                                        al_equal(tname, "aMapHasList_remove_imp") or
                                                                                        (
                                                                                            al_equal(tname, "aMapHasList_remove_sym_self") or
                                                                                            (
                                                                                                al_equal(tname, "aMapLenN_del_sym") or
                                                                                                (
                                                                                                    al_equal(tname, "aMapLenN_put_sym") or
                                                                                                    (
                                                                                                        al_equal(tname, "aMapNoDupList_remove") or
                                                                                                        (
                                                                                                            al_equal(tname, "aMapNoDup_del_sym") or
                                                                                                            (
                                                                                                                al_equal(tname, "aMapNoDup_put_sym") or
                                                                                                                (
                                                                                                                    al_equal(tname, "aMapPutChecked_eq") or
                                                                                                                    (
                                                                                                                        al_equal(tname, "aMapRemoveList_len_not_has") or
                                                                                                                        (
                                                                                                                            al_equal(tname, "aMapRemoveList_len_sym_has") or
                                                                                                                            (
                                                                                                                                al_equal(tname, "aStrPred_noErr") or
                                                                                                                                (
                                                                                                                                    al_equal(tname, "aStrPred_unbox") or
                                                                                                                                    (
                                                                                                                                        al_equal(tname, "aSymPred_noErr") or
                                                                                                                                        (
                                                                                                                                            al_equal(tname, "aSymPred_val") or
                                                                                                                                            (al_equal(tname, "aVecLen_set_vec") or al_equal(tname, "aVecSetChecked_eq"))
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

# Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'.
def xac_spec_thm_p(tname: str) -> bool:
    return (
        al_bool((not al_truthy(xac_prelude_thm_p(tname))))
        if al_truthy(xac_spec_suffix_p(tname))
        else None
    )

# Count extracted user *_spec contract theorems in a scanned Lean 4 file.
def xac_count_spec_thms(thm_names: XacStrlist, acc: int) -> int:
    return xac_list_count_p(thm_names, xac_spec_thm_p, acc)

# Count non-prelude theorems in a scanned Lean 4 file.
def xac_count_user_thms(thm_names: XacStrlist, acc: int) -> int:
    return xac_list_count_p(thm_names, (lambda nm: al_bool((not al_truthy(xac_prelude_thm_p(nm))))), acc)

# Count extracted law_* theorems in a scanned Lean 4 file.
def xac_count_law_thms(thm_names: XacStrlist, acc: int) -> int:
    return xac_list_count_p(thm_names, (lambda nm: xac_str_starts_with_p(nm, "law_")), acc)

# Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
# must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
def xac_count_spec_or_law_thms(thm_names: XacStrlist, acc: int) -> int:
    return xac_list_count_p(thm_names, (lambda nm: al_or(xac_spec_thm_p(nm), lambda: xac_str_starts_with_p(nm, "law_"))), acc)

# Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace.
def xac_lean_scan_tokens(s: Any) -> list[Any]:
    if (s is None):
        return [0, None, None, "AlienExtracted"]
    else:
        # with-arena
        return xac_lean_scan_loop(s, 0, al_len(s), 0, None, None, "", 0, None)

# Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel.
def xac_build_print_axioms_loop(mod_name: str, thm_names: XacStrlist, acc: XacStrlist) -> str:
    if (thm_names is None):
        return bytes_concat(reverse(acc))
    else:
        return xac_build_print_axioms_loop(mod_name, tail(thm_names), cons(("#print axioms " + mod_name + "." + head(thm_names) + "\n"), acc))

# Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound).
def xac_allowed_axiom_p(ax: str) -> bool:
    return (al_equal(ax, "propext") or (al_equal(ax, "Classical.choice") or al_equal(ax, "Quot.sound")))

# Advance past LF, CR, or CRLF at nl to the start index of the following line.
# local
def xac_next_line_pos(s: str, nl: int, n: int) -> int:
    if (nl >= n):
        return n
    elif (al_num_eq(al_at(s, nl), 13) and
        (al_wrap((nl + 1)) < n) and
        al_num_eq(al_at(s, al_wrap((nl + 1))), 10)):
        return al_wrap((nl + 2))
    else:
        return al_wrap((nl + 1))

# Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes.
# local
def xac_axiom_thm_name_ok_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if ((c <= 32) or al_num_eq(c, 127) or al_num_eq(c, 91) or al_num_eq(c, 93) or al_num_eq(c, 34)):
            return None
        else:
            return xac_axiom_thm_name_ok_loop(s, al_wrap((i + 1)), n)

# Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content.
# local
def xac_axiom_cont_line_p(line: str) -> bool:
    return (
        al_bool((al_len(line) > 0)) and
        (
            (al_bool(al_num_eq(al_at(line, 0), 32)) or al_bool(al_num_eq(al_at(line, 0), 9))) and
            al_bool((al_len(xac_trim(line)) > 0))
        )
    )

# Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps.
# local
def xac_collect_axiom_body(text: str, seg: str, pos: int, n: int, cont_rem: int, tname: str, acc: XacStrlist) -> XacResult[Any]:
    nested_lb = xac_str_find_from(seg, "[", 0)
    rb = xac_str_find_from(seg, "]", 0)
    if (nested_lb >= 0):
        return cons(None, ("malformed Lean axiom report: nested '[' in " + tname))
    elif (rb >= 0):
        if (not al_num_eq(al_wrap((rb + 1)), al_len(seg))):
            return cons(None, ("malformed Lean axiom report: trailing text after ']' in " + tname))
        else:
            body = bytes_concat(reverse(cons(al_sub(seg, 0, rb), acc)))
            return cons(True, cons(body, pos))
    elif (cont_rem <= 0):
        return cons(None, ("malformed Lean axiom report: too many continuation lines in " + tname))
    elif (pos >= n):
        return cons(None, ("malformed Lean axiom report: unclosed '[' in " + tname))
    else:
        nl2 = xac_find_nl(text, pos, n)
        cln = al_sub(text, pos, nl2)
        nxt2 = xac_next_line_pos(text, nl2, n)
        if (not al_truthy(xac_axiom_cont_line_p(cln))):
            return cons(None, ("malformed Lean axiom report: unclosed '[' in " + tname))
        else:
            return xac_collect_axiom_body(text, cln, nxt2, n, al_wrap((cont_rem - 1)), tname, cons("\n", cons(seg, acc)))

# Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma).
# local
def xac_has_ws_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xac_ws_byte_p(al_at(s, i))):
        return True
    else:
        return xac_has_ws_loop(s, al_wrap((i + 1)), n)

# Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist.
def xac_split_check_axioms_loop(s: str, i: int, n: int, acc_ok: bool) -> Any:
    if (i > n):
        return acc_ok
    else:
        comma = xac_str_find_from(s, ",", i)
        end = (n if (comma < 0) else comma)
        item = xac_trim(al_sub(s, i, end))
        nxt = (al_wrap((n + 1)) if (comma < 0) else al_wrap((comma + 1)))
        if al_num_eq(al_len(item), 0):
            return cons(None, "")
        elif al_truthy(xac_has_ws_loop(item, 0, al_len(item))):
            return cons(None, " ")
        elif al_truthy(xac_allowed_axiom_p(item)):
            return xac_split_check_axioms_loop(s, nxt, n, True)
        else:
            return cons(None, item)

# Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line.
def xac_extract_quoted_thm(line: str, pos: int) -> Any:
    if ((pos <= 1) or
        (pos >= al_len(line)) or
        (not al_num_eq(al_at(line, 0), 39)) or
        (not al_num_eq(al_at(line, pos), 39))):
        return None
    else:
        tname = al_sub(line, 1, pos)
        if al_truthy(xac_axiom_thm_name_ok_loop(tname, 0, al_len(tname))):
            return tname
        else:
            return None

# Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms.
def xac_scan_axiom_lines(text: str, i: int, n: int, reported: XacStrset) -> XacResult[Any]:
    if (i >= n):
        return cons(True, reported)
    else:
        nl = xac_find_nl(text, i, n)
        line = al_sub(text, i, nl)
        nxt = xac_next_line_pos(text, nl, n)
        dep_pos = xac_str_find_from(line, "' depends on axioms: [", 0)
        noax_pos = xac_str_find_from(line, "' does not depend on any axioms", 0)
        if al_num_eq(al_len(xac_trim(line)), 0):
            return xac_scan_axiom_lines(text, nxt, n, reported)
        elif (dep_pos >= 0):
            tname = xac_extract_quoted_thm(line, dep_pos)
            if (tname is None):
                return cons(None, ("malformed Lean axiom report: " + line))
            else:
                return xac_let_ok(
                    (collected(xac_collect_axiom_body(text, al_sub(line, al_wrap((dep_pos + 22)), al_len(line)), nxt, n, 8, tname, None)))(),
                    (
                        lambda ax_body:
                            (
                                lambda next_i:
                                    (
                                        lambda chk:
                                            (
                                                (cons(None, ("malformed Lean axiom report: empty axiom entry in " + tname)) if (pairp(chk) and al_num_eq(al_len(tail(chk)), 0)) else (cons(None, ("malformed Lean axiom report: missing comma in " + tname)) if (pairp(chk) and al_equal(tail(chk), " ")) else cons(None, ("forbidden Lean axiom in " + tname + ": " + (tail(chk) if pairp(chk) else ax_body)))))
                                                if (not al_eq(chk, True))
                                                else xac_scan_axiom_lines(text, next_i, n, map_put(reported, tname, True))
                                            )
                                    )(xac_split_check_axioms_loop(ax_body, 0, al_len(ax_body), None))
                            )(tail(collected))
                    )(head(collected))
                )
        elif (noax_pos >= 0):
            tname = xac_extract_quoted_thm(line, noax_pos)
            if ((tname is None) or (not al_num_eq(al_wrap((noax_pos + 31)), al_len(line)))):
                return cons(None, ("malformed Lean axiom report: " + line))
            else:
                return xac_scan_axiom_lines(text, nxt, n, map_put(reported, tname, True))
        else:
            return cons(None, ("malformed Lean axiom report: " + line))

# Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output.
def xac_check_all_thms_reported(mod_name: str, thm_names: XacStrlist, reported: XacStrset) -> XacResult[Any]:
    if (thm_names is None):
        return cons(True, None)
    else:
        full = (mod_name + "." + head(thm_names))
        if (full in reported):
            return xac_check_all_thms_reported(mod_name, tail(thm_names), reported)
        else:
            return cons(None, ("missing Lean #print axioms verification for " + full))

# Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms.
def xac_verify_axioms_output(full_k: str, mod_name: str, thm_names: XacStrlist) -> XacResult[Any]:
    return xac_let_ok(
        (reported(xac_scan_axiom_lines(full_k, 0, al_len(full_k), {})))(),
        xac_check_all_thms_reported(mod_name, thm_names, reported)
    )

# Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms.
# !caps: (!fs-ro !exec !try)
def xac_verify_opt_cert(lean_exe: str, opt_dir: str, self_dir: str, expected_rw: int) -> XacResult[Any]:
    cert_path = xac_path_join(opt_dir, "opt_cert.lean")
    if (not al_truthy(xac_regular_file_p(cert_path))):
        return cons(None, "alien-opt did not emit Lean proof certificate")
    else:
        cert_txt = read_file(cert_path)
        toks = xac_lean_scan_tokens(cert_txt)
        thm_names = al_at(toks, 1)
        thm_cnt = xac_proper_list_len_loop(thm_names, 0)
        sound_cnt = xac_count_opt_sound_thms(thm_names, 0)
        forb = al_at(toks, 2)
        mod_name = al_at(toks, 3)
        if (not (forb is None)):
            return cons(None, ("alien-opt Lean certificate contains forbidden token (" + head(forb) + ")"))
        elif (not al_equal(mod_name, "AlienOptCert")):
            return cons(None, ("alien-opt Lean certificate has unexpected namespace: " + mod_name))
        elif ((not al_truthy(xac_str_list_contains_p(thm_names, "opt_cert_laws_certified"))) or
            (not al_truthy(xac_str_list_contains_p(thm_names, "opt_cert_steps_certified")))):
            return cons(None, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified")
        elif ((thm_cnt < (2 + expected_rw)) or (sound_cnt < expected_rw)):
            return cons(
                None,
                ("alien-opt Lean certificate incomplete: opt_theorems=" + str(thm_cnt) + " (opt_*_sound=" + str(sound_cnt) + "), required >= " + str((2 + expected_rw)) + " for rewritten=" + str(expected_rw))
            )
        else:
            rules_path = xac_resolve_opt_rules_lean(self_dir)
            if (rules_path is None):
                return cons(None, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)")
            else:
                rules_toks = xac_lean_scan_tokens(read_file(rules_path))
                rules_thms = al_at(rules_toks, 1)
                rules_forb = al_at(rules_toks, 2)
                rules_mod = al_at(rules_toks, 3)
                if (not (rules_forb is None)):
                    return cons(None, ("alien_opt_rules.lean contains forbidden token (" + head(rules_forb) + ")"))
                elif ((not al_equal(rules_mod, "AlienOptRules")) or (rules_thms is None)):
                    return cons(None, ("alien_opt_rules.lean missing AlienOptRules theorems (mod=" + rules_mod + ")"))
                else:
                    rules_dir = xac_dirname(rules_path)
                    olean_path = xac_path_join(opt_dir, "alien_opt_rules.olean")
                    ex_r = sys_exec([lean_exe, "-R", rules_dir, "-o", olean_path, rules_path], "")
                    rc_r = nth(0, ex_r)
                    out_r = nth(1, ex_r)
                    err_r = nth(2, ex_r)
                    full_r = (out_r + "\n" + err_r)
                    bt_sorry = ("uses " + bytes_byte(96) + "sorry" + bytes_byte(96))
                    if ((not al_num_eq(rc_r, 0)) or (not al_truthy(xac_regular_file_p(olean_path)))):
                        return cons(None, xac_pick_lean_err_msg(out_r, err_r, "Lean 4 compilation of alien_opt_rules.lean failed"))
                    elif (al_truthy(xac_str_contains_p(full_r, "sorryAx")) or
                        al_truthy(xac_str_contains_p(full_r, "uses 'sorry'")) or
                        al_truthy(xac_str_contains_p(full_r, bt_sorry))):
                        return cons(None, "alien_opt_rules.lean output references sorryAx/sorry")
                    elif al_truthy(xac_has_lean_warning_p(full_r)):
                        return cons(None, xac_pick_lean_err_msg(out_r, err_r, "alien_opt_rules.lean emitted a Lean 4 warning"))
                    else:
                        return xac_let_ok_with(
                            e(cons(None, ("alien_opt_rules.lean axiom check failed: " + e))),
                            (_rules(xac_verify_axioms_output(full_r, rules_mod, rules_thms)))(),
                            (
                                lambda ex_c:
                                    (
                                        lambda rc_c:
                                            (
                                                lambda out_c:
                                                    (
                                                        lambda err_c:
                                                            (
                                                                lambda full_c:
                                                                    (cons(
                                                                        None,
                                                                        xac_pick_lean_err_msg(out_c, err_c, "Lean 4 kernel verification of alien-opt certificate failed")
                                                                    ) if (not al_num_eq(rc_c, 0)) else (cons(None, "alien-opt Lean certificate output references sorryAx/sorry") if (al_truthy(xac_str_contains_p(full_c, "sorryAx")) or
                                                                        al_truthy(xac_str_contains_p(full_c, "uses 'sorry'")) or
                                                                        al_truthy(xac_str_contains_p(full_c, bt_sorry))) else (cons(
                                                                        None,
                                                                        xac_pick_lean_err_msg(out_c, err_c, "alien-opt Lean certificate emitted a Lean 4 warning")
                                                                    ) if al_truthy(xac_has_lean_warning_p(full_c)) else xac_let_ok_with(
                                                                        e(cons(None, ("alien-opt certificate axiom check failed: " + e))),
                                                                        (_ax(xac_verify_axioms_output(full_c, mod_name, thm_names)))(),
                                                                        cons(True, thm_cnt)
                                                                    ))))
                                                            )((out_c + "\n" + err_c))
                                                    )(nth(2, ex_c))
                                            )(nth(1, ex_c))
                                    )(nth(0, ex_c))
                            )(sys_exec(["/usr/bin/env", ("LEAN_PATH=" + opt_dir), lean_exe, cert_path], ""))
                        )

# Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format.
# !caps: (!io !fs !exec)
def xac_emit_verify_ok(opts: XacOpts, path: str, source: str, contracts: int, theorems: int, opt_thms: int, lean_lines: int, t0: int) -> int:
    hash_line = xac_macro_digest(read_file(source))
    ms = xac_format_ms((sys_time_ns() - t0))
    if (al_len(hash_line) < 64):
        return xac_err_opts(opts, "verify", "could not fingerprint checked source", 1, t0)
    else:
        digest = al_sub(hash_line, 0, 64)
        if al_truthy(opts.get("json")):
            print(
                bytes_concat(
                    [
                        "{\"ok\":true,\"stage\":\"verify\",\"file\":",
                        xac_json_str(path),
                        ",\"source_sha256\":",
                        xac_json_str(digest),
                        ",\"optimized_contracts_checked\":",
                        ("true" if al_truthy(opts.get("opt")) else "false"),
                        ",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
                        str(contracts),
                        ",\"theorems\":",
                        str(theorems),
                        ((",\"opt_theorems\":" + str(opt_thms)) if (opt_thms > 0) else ""),
                        ",\"sorry\":0,\"lean_lines\":",
                        str(lean_lines),
                        ",\"ms\":",
                        ms,
                        "}"
                    ]
                )
            )
        else:
            print(("[VERIFIED] " + path + " (SHA-256 " + digest + ")" + ": pure --caps none OK, Lean 4 kernel exit=0" + ", contracts=" + str(contracts) + ", theorems=" + str(theorems) + ((", opt_theorems=" + str(opt_thms)) if (opt_thms > 0) else "") + ", sorry=0 (" + str(lean_lines) + " lines) in " + ms + " ms"))
        return 0

# Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel.
# !caps: (!io !fs !exec !try)
def xac_verify_lean_kernel(opts: XacOpts, file_p: str, lean_bin: str, lean_exe: str, work_src: str, libs: XacStrset, contracts_cnt: int, laws_cnt: int, opt_thms: int, t0: int, emit_ok: bool) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        lean_dir(xac_mktemp_dir("xa_ver_lean"))(),
        (
            lambda tmp_lean:
                (
                    lambda pr:
                        (
                            lambda ex_gen:
                                (
                                    lambda rc_gen:
                                        (
                                            lambda out_gen:
                                                (
                                                    lambda err_gen:
                                                        (
                                                            (xac_rm_temp_dir(lean_dir), xac_err_opts(
                                                                opts,
                                                                "verify",
                                                                xac_pick_err_msg(out_gen, err_gen, "alien-lean failed"),
                                                                (1 if al_num_eq(rc_gen, 0) else xac_norm_rc(rc_gen)),
                                                                t0
                                                            ))[-1]
                                                            if ((not al_num_eq(rc_gen, 0)) or (not al_truthy(xac_regular_file_p(tmp_lean))))
                                                            else (
                                                                lambda lean_txt:
                                                                    (
                                                                        lambda toks:
                                                                            (
                                                                                lambda thm_names:
                                                                                    (
                                                                                        lambda theorems:
                                                                                            (
                                                                                                lambda spec_theorems:
                                                                                                    (
                                                                                                        lambda law_theorems:
                                                                                                            (
                                                                                                                lambda spec_law_theorems:
                                                                                                                    (
                                                                                                                        lambda forb:
                                                                                                                            (
                                                                                                                                lambda mod_name:
                                                                                                                                    (
                                                                                                                                        lambda lean_lines:
                                                                                                                                            ((xac_rm_temp_dir(lean_dir), xac_err_opts(
                                                                                                                                                opts,
                                                                                                                                                "verify",
                                                                                                                                                ("Lean proof contains forbidden construct (" + head(forb) + "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
                                                                                                                                                1,
                                                                                                                                                t0
                                                                                                                                            ))[-1] if (not (forb is None)) else ((xac_rm_temp_dir(lean_dir), xac_err_opts(
                                                                                                                                                opts,
                                                                                                                                                "verify",
                                                                                                                                                ("Lean proof count (" + str(spec_theorems) + ") < declared contracts (" + str(contracts_cnt) + ")"),
                                                                                                                                                1,
                                                                                                                                                t0
                                                                                                                                            ))[-1] if (spec_theorems < contracts_cnt) else ((xac_rm_temp_dir(lean_dir), xac_err_opts(
                                                                                                                                                opts,
                                                                                                                                                "verify",
                                                                                                                                                ("Lean law proof count (" + str(law_theorems) + ") < declared laws (" + str(laws_cnt) + ")"),
                                                                                                                                                1,
                                                                                                                                                t0
                                                                                                                                            ))[-1] if (law_theorems < laws_cnt) else ((xac_rm_temp_dir(lean_dir), xac_err_opts(
                                                                                                                                                opts,
                                                                                                                                                "verify",
                                                                                                                                                ("Lean spec+law proof count (" + str(spec_law_theorems) + ") < declared contracts + laws (" + str((contracts_cnt + laws_cnt)) + ")"),
                                                                                                                                                1,
                                                                                                                                                t0
                                                                                                                                            ))[-1] if (spec_law_theorems < (contracts_cnt + laws_cnt)) else ((
                                                                                                                                                (
                                                                                                                                                    lambda ax_cmds:
                                                                                                                                                        write_file(tmp_lean, (lean_txt + "\n" + ax_cmds))
                                                                                                                                                )(xac_build_print_axioms_loop(mod_name, thm_names, None))
                                                                                                                                                if (not (thm_names is None))
                                                                                                                                                else None
                                                                                                                                            ), (
                                                                                                                                                lambda ex_k:
                                                                                                                                                    (
                                                                                                                                                        lambda rc_k:
                                                                                                                                                            (
                                                                                                                                                                lambda out_k:
                                                                                                                                                                    (
                                                                                                                                                                        lambda err_k:
                                                                                                                                                                            (xac_rm_temp_dir(lean_dir), (
                                                                                                                                                                                xac_err_opts(
                                                                                                                                                                                    opts,
                                                                                                                                                                                    "verify",
                                                                                                                                                                                    xac_pick_lean_err_msg(out_k, err_k, "Lean 4 kernel verification failed"),
                                                                                                                                                                                    xac_norm_rc(rc_k),
                                                                                                                                                                                    t0
                                                                                                                                                                                )
                                                                                                                                                                                if (not al_num_eq(rc_k, 0))
                                                                                                                                                                                else (
                                                                                                                                                                                    lambda bt_sorry, full_k:
                                                                                                                                                                                        (xac_err_opts(opts, "verify", "Lean 4 verification output references sorryAx/sorry", 1, t0) if (al_truthy(xac_str_contains_p(full_k, "sorryAx")) or
                                                                                                                                                                                            al_truthy(xac_str_contains_p(full_k, "uses 'sorry'")) or
                                                                                                                                                                                            al_truthy(xac_str_contains_p(full_k, bt_sorry))) else (xac_err_opts(
                                                                                                                                                                                            opts,
                                                                                                                                                                                            "verify",
                                                                                                                                                                                            xac_pick_lean_err_msg(out_k, err_k, "Lean 4 verification emitted a warning"),
                                                                                                                                                                                            1,
                                                                                                                                                                                            t0
                                                                                                                                                                                        ) if al_truthy(xac_has_lean_warning_p(full_k)) else xac_let_ok_with(
                                                                                                                                                                                            e(xac_err_opts(opts, "verify", e, 1, t0)),
                                                                                                                                                                                            (_ax(xac_verify_axioms_output(full_k, mod_name, thm_names)))(),
                                                                                                                                                                                            (
                                                                                                                                                                                                xac_emit_verify_ok(opts, file_p, work_src, contracts_cnt, theorems, opt_thms, lean_lines, t0)
                                                                                                                                                                                                if al_truthy(emit_ok)
                                                                                                                                                                                                else 0
                                                                                                                                                                                            )
                                                                                                                                                                                        )))
                                                                                                                                                                                )(("uses " + bytes_byte(96) + "sorry" + bytes_byte(96)), (out_k + "\n" + err_k))
                                                                                                                                                                            ))[-1]
                                                                                                                                                                    )(nth(2, ex_k))
                                                                                                                                                            )(nth(1, ex_k))
                                                                                                                                                    )(nth(0, ex_k))
                                                                                                                                            )(sys_exec([lean_exe, tmp_lean], "")))[-1]))))
                                                                                                                                    )(xac_count_lines(lean_txt))
                                                                                                                            )(al_at(toks, 3))
                                                                                                                    )(al_at(toks, 2))
                                                                                                            )(xac_count_spec_or_law_thms(thm_names, 0))
                                                                                                    )(xac_count_law_thms(thm_names, 0))
                                                                                            )(xac_count_spec_thms(thm_names, 0))
                                                                                    )(xac_count_user_thms(thm_names, 0))
                                                                            )(al_at(toks, 1))
                                                                    )(xac_lean_scan_tokens(lean_txt))
                                                            )(read_file(tmp_lean))
                                                        )
                                                )(nth(2, ex_gen))
                                        )(nth(1, ex_gen))
                                )(nth(0, ex_gen))
                        )((
                                sys_exec([lean_bin, "--file", tail(pr), "--out", tmp_lean, "--stats"], "")
                                if al_truthy(head(pr))
                                else [1, "", tail(pr)]
                            ))
                )(xac_prune_verify_file(work_src, libs, lean_dir, "lean_input"))
        )(xac_path_join(lean_dir, "verify.lean"))
    )

# Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot.
# !caps: (!io !fs !exec !try)
def xac_verify_file(opts: XacOpts, compiler: str, lean_bin: str, lean_exe: str, source: str, libs: XacStrset, label: str, dir: str, contracts_cnt: int, opt_thms: int, t0: int, emit_ok: bool) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        (runtime_source(xac_verify_runtime_source(source, dir)))(),
        (
            lambda tmp_bin:
                (
                    lambda opts_pure:
                        (
                            lambda _:
                                (
                                    lambda ex:
                                        (
                                            lambda rc:
                                                (
                                                    xac_err_opts(
                                                        opts,
                                                        "verify",
                                                        xac_pick_err_msg(head(tail(ex)), nth(2, ex), "pure compilation failed"),
                                                        (1 if al_num_eq(rc, 0) else xac_norm_rc(rc)),
                                                        t0
                                                    )
                                                    if ((not al_num_eq(rc, 0)) or (not al_truthy(xac_regular_file_p(tmp_bin))))
                                                    else xac_verify_lean_kernel(opts, label, lean_bin, lean_exe, source, libs, contracts_cnt, tail(runtime_source), opt_thms, t0, emit_ok)
                                                )
                                        )(head(ex))
                                )(xac_run_elf_compile(opts_pure, compiler, tmp_bin))
                        )(xac_safe_unlink(tmp_bin))
                )(map_del(map_put(map_put(opts, "caps", "none"), "file", head(runtime_source)), "manifest"))
        )(xac_path_join(dir, "verify_bin"))
    )

# Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt).
# !caps: (!io !fs !exec !try)
def xac_verify_snapshot(opts: XacOpts, self_dir: str, compiler: str, lean_bin: str, lean_exe: str, src_file: str, libs: XacStrset, orig_label: str, dir: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        src_bytes(xac_try_read_file(src_file))(),
        (
            lambda source:
                (
                    lambda _:
                        xac_let_ok_with(
                            e(xac_err_opts(opts, "verify", e, 1, t0)),
                            contracts_cnt(xac_count_contracts_file(source))(),
                            (
                                xac_verify_file(opts, compiler, lean_bin, lean_exe, source, libs, orig_label, dir, contracts_cnt, 0, t0, True)
                                if (opts.get("opt") is None)
                                else xac_let_ok_with(
                                    e(xac_err_opts(opts, "verify", e, 1, t0)),
                                    (opt_info(xac_run_opt_for_verify(opts, self_dir, source)))(),
                                    (
                                        lambda opt_pair, opt_rw:
                                            xac_let_ok_with(
                                                e((xac_cleanup_opt_pair(opt_pair), xac_err_opts(opts, "verify", e, 1, t0))[-1]),
                                                (opt_thms(xac_verify_opt_cert(lean_exe, head(opt_pair), self_dir, opt_rw)))(),
                                                (
                                                    lambda rc:
                                                        (xac_cleanup_opt_pair(opt_pair), (
                                                            xac_verify_file(opts, compiler, lean_bin, lean_exe, source, libs, orig_label, dir, contracts_cnt, opt_thms, t0, True)
                                                            if al_num_eq(rc, 0)
                                                            else rc
                                                        ))[-1]
                                                )(xac_verify_file(opts, compiler, lean_bin, lean_exe, tail(opt_pair), libs, orig_label, dir, contracts_cnt, opt_thms, t0, None))
                                            )
                                    )(al_at(opt_info, 0), al_at(opt_info, 1))
                                )
                            )
                        )
                )(write_file(source, src_bytes))
        )(xac_path_join(dir, "source.aln"))
    )

# Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig.
# !caps: (!io !fs !exec !try)
def xac_run_opt_for_verify_native(opts: XacOpts, self_dir: str, verify_bin: str, src_path: str) -> XacResult[Any]:
    if (not (opts.get("opt-laws") is None)):
        return cons(
            None,
            "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)"
        )
    else:
        return xac_let_ok(
            (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_optn"))),
            (
                lambda tmp_opt:
                    (
                        lambda snap_opt:
                            (
                                lambda want_stats:
                                    (
                                        lambda cmd:
                                            (
                                                lambda ex:
                                                    (
                                                        lambda rc:
                                                            (
                                                                lambda out:
                                                                    (
                                                                        lambda err:
                                                                            (
                                                                                (xac_rm_temp_dir(tmp_dir), (xac_forward_io(out, err) if (opts.get("json") is None) else None), cons(
                                                                                    None,
                                                                                    (
                                                                                        xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed")
                                                                                        if al_truthy(opts.get("json"))
                                                                                        else "alien-opt proof-carrying optimization failed"
                                                                                    )
                                                                                ))[-1]
                                                                                if ((not al_num_eq(rc, 0)) or
                                                                                    (not al_truthy(xac_regular_file_p(tmp_opt))) or
                                                                                    al_truthy(xac_symlink_p(tmp_opt)))
                                                                                else (
                                                                                    lambda _snap:
                                                                                        (
                                                                                            lambda _unlk:
                                                                                                (
                                                                                                    lambda combined:
                                                                                                        (
                                                                                                            lambda rw:
                                                                                                                (
                                                                                                                    lambda vf:
                                                                                                                        (
                                                                                                                            (xac_rm_temp_dir(tmp_dir), cons(
                                                                                                                                None,
                                                                                                                                ("alien-opt rewrite verification failed (rewritten=" + ("missing" if (rw is None) else str(rw)) + ", verified=" + ("missing" if (vf is None) else str(vf)) + ")")
                                                                                                                            ))[-1]
                                                                                                                            if ((rw is None) or (vf is None) or (not al_num_eq(rw, vf)))
                                                                                                                            else (
                                                                                                                                lambda ex_eq:
                                                                                                                                    (
                                                                                                                                        lambda rc_eq:
                                                                                                                                            (
                                                                                                                                                lambda out_eq:
                                                                                                                                                    (
                                                                                                                                                        lambda err_eq:
                                                                                                                                                            (
                                                                                                                                                                lambda comb_eq:
                                                                                                                                                                    (
                                                                                                                                                                        lambda eq_rw:
                                                                                                                                                                            (
                                                                                                                                                                                lambda eq_certs:
                                                                                                                                                                                    ((xac_rm_temp_dir(tmp_dir), cons(None, xac_pick_err_msg(out_eq, err_eq, "alien-verify optimizer equivalence proof failed")))[-1] if ((not al_num_eq(rc_eq, 0)) or (eq_rw is None) or (eq_certs is None)) else ((xac_rm_temp_dir(tmp_dir), cons(
                                                                                                                                                                                        None,
                                                                                                                                                                                        ("alien-opt rewrite count mismatch (opt reported rewritten=" + str(rw) + ", verifier observed rewritten=" + str(eq_rw) + ")")
                                                                                                                                                                                    ))[-1] if (not al_num_eq(rw, eq_rw)) else ((xac_rm_temp_dir(tmp_dir), cons(None, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns"))[-1] if ((eq_rw > 0) and al_num_eq(eq_certs, 0)) else ((
                                                                                                                                                                                        (xac_write_stdout(out), xac_write_stderr(err))[-1]
                                                                                                                                                                                        if (al_truthy(want_stats) and (opts.get("json") is None))
                                                                                                                                                                                        else None
                                                                                                                                                                                    ), cons(True, [cons(tmp_dir, snap_opt), eq_rw, eq_certs]))[-1])))
                                                                                                                                                                            )(xac_extract_stat_uint_last(comb_eq, "kernel_certs="))
                                                                                                                                                                    )(xac_extract_stat_uint_last(comb_eq, "rewritten="))
                                                                                                                                                            )((out_eq + "\n" + err_eq))
                                                                                                                                                    )(nth(2, ex_eq))
                                                                                                                                            )(nth(1, ex_eq))
                                                                                                                                    )(nth(0, ex_eq))
                                                                                                                            )(sys_exec([verify_bin, "--equiv-orig", src_path, "--file", snap_opt, "--stats"], ""))
                                                                                                                        )
                                                                                                                )(xac_extract_stat_uint_last(combined, "verified="))
                                                                                                        )(xac_extract_stat_uint_last(combined, "rewritten="))
                                                                                                )((out + "\n" + err))
                                                                                        )(xac_safe_unlink(tmp_opt))
                                                                                )(write_file(snap_opt, read_file(tmp_opt)))
                                                                            )
                                                                    )(nth(2, ex))
                                                            )(nth(1, ex))
                                                    )(nth(0, ex))
                                            )(sys_exec(cmd, ""))
                                    )([opt_bin, "--file", src_path, "--out", tmp_opt, "--stats", "--equiv-orig"])
                            )(opts.get("opt-stats"))
                    )(xac_path_join(tmp_dir, "opt_snap.aln"))
            )(xac_path_join(tmp_dir, "opt.aln"))
        )

# Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format.
# !caps: (!io !fs !exec)
def xac_emit_verify_native_ok(opts: XacOpts, path: str, source: str, contracts: int, specs: int, laws: int, vcs: int, certs: int, opt_rw: int, opt_certs: int, t0: int) -> int:
    hash_line = xac_macro_digest(read_file(source))
    ms = xac_format_ms((sys_time_ns() - t0))
    if (al_len(hash_line) < 64):
        return xac_err_opts(opts, "verify-native", "could not fingerprint checked source", 1, t0)
    else:
        digest = al_sub(hash_line, 0, 64)
        if al_truthy(opts.get("json")):
            print(
                bytes_concat(
                    [
                        "{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
                        xac_json_str(path),
                        ",\"source_sha256\":",
                        xac_json_str(digest),
                        ",\"optimized_contracts_checked\":",
                        ("true" if al_truthy(opts.get("opt")) else "false"),
                        ",\"pure\":true,\"caps\":\"none\",\"contracts\":",
                        str(contracts),
                        ",\"specs\":",
                        str(specs),
                        ",\"laws\":",
                        str(laws),
                        ",\"vcs\":",
                        str(vcs),
                        ",\"kernel_certs\":",
                        str(certs),
                        ((",\"opt_rewrites_verified\":" + str(opt_rw)) if (opt_rw > 0) else ""),
                        (
                            (",\"opt_equiv_verified\":true,\"opt_equiv_certs\":" + str(opt_certs))
                            if al_truthy(opts.get("opt"))
                            else ""
                        ),
                        ",\"ms\":",
                        ms,
                        "}"
                    ]
                )
            )
        else:
            print(("[VERIFIED-NATIVE] " + path + " (SHA-256 " + digest + ")" + ": pure --caps none OK, native kernel exit=0" + ", contracts=" + str(contracts) + ", specs=" + str(specs) + ", laws=" + str(laws) + ", vcs=" + str(vcs) + ", kernel_certs=" + str(certs) + ((", opt_verified=" + str(opt_rw)) if (opt_rw > 0) else "") + ((", opt_equiv_certs=" + str(opt_certs)) if al_truthy(opts.get("opt")) else "") + " in " + ms + " ms"))
        return 0

# Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts.
# !caps: (!io !fs !exec !try)
def xac_verify_native_file(opts: XacOpts, compiler: str, verify_bin: str, source: str, libs: XacStrset, label: str, dir: str, contracts_cnt: int, laws_cnt: int, opt_rw: int, opt_certs: int, t0: int, emit_ok: bool) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "verify-native", e, 1, t0)),
        (runtime_source(xac_verify_runtime_source(source, dir)))(),
        (
            lambda tmp_bin:
                (
                    lambda opts_pure:
                        (
                            lambda _:
                                (
                                    lambda ex:
                                        (
                                            lambda rc:
                                                (
                                                    xac_err_opts(
                                                        opts,
                                                        "verify-native",
                                                        xac_pick_err_msg(head(tail(ex)), nth(2, ex), "pure compilation failed"),
                                                        (1 if al_num_eq(rc, 0) else xac_norm_rc(rc)),
                                                        t0
                                                    )
                                                    if ((not al_num_eq(rc, 0)) or (not al_truthy(xac_regular_file_p(tmp_bin))))
                                                    else (
                                                        lambda pr:
                                                            (
                                                                lambda ex_v:
                                                                    (
                                                                        lambda rc_v:
                                                                            (
                                                                                lambda out_v:
                                                                                    (
                                                                                        lambda err_v:
                                                                                            (
                                                                                                xac_err_opts(
                                                                                                    opts,
                                                                                                    "verify-native",
                                                                                                    xac_pick_err_msg(out_v, err_v, "alien-verify failed"),
                                                                                                    xac_norm_rc(rc_v),
                                                                                                    t0
                                                                                                )
                                                                                                if (not al_num_eq(rc_v, 0))
                                                                                                else (
                                                                                                    lambda combined:
                                                                                                        (
                                                                                                            lambda specs:
                                                                                                                (
                                                                                                                    lambda laws:
                                                                                                                        (
                                                                                                                            lambda vcs:
                                                                                                                                (
                                                                                                                                    lambda certs:
                                                                                                                                        (xac_err_opts(opts, "verify-native", "alien-verify did not emit verifiable stats", 1, t0) if ((specs is None) or (laws is None) or (vcs is None) or (certs is None)) else (xac_err_opts(
                                                                                                                                            opts,
                                                                                                                                            "verify-native",
                                                                                                                                            ("native verifier spec count (" + str(specs) + ") < declared contracts (" + str(contracts_cnt) + ")"),
                                                                                                                                            1,
                                                                                                                                            t0
                                                                                                                                        ) if (specs < contracts_cnt) else (xac_err_opts(
                                                                                                                                            opts,
                                                                                                                                            "verify-native",
                                                                                                                                            ("native verifier law count (" + str(laws) + ") < declared laws (" + str(laws_cnt) + ")"),
                                                                                                                                            1,
                                                                                                                                            t0
                                                                                                                                        ) if (laws < laws_cnt) else (xac_emit_verify_native_ok(opts, label, source, contracts_cnt, specs, laws, vcs, certs, opt_rw, opt_certs, t0) if al_truthy(emit_ok) else 0))))
                                                                                                                                )(xac_extract_stat_uint(combined, "kernel_certs="))
                                                                                                                        )(xac_extract_stat_uint(combined, "vcs="))
                                                                                                                )(xac_extract_stat_uint(combined, "laws="))
                                                                                                        )(xac_extract_stat_uint(combined, "specs="))
                                                                                                )((out_v + "\n" + err_v))
                                                                                            )
                                                                                    )(nth(2, ex_v))
                                                                            )(nth(1, ex_v))
                                                                    )(nth(0, ex_v))
                                                            )((
                                                                    sys_exec([verify_bin, "--file", tail(pr), "--stats"], "")
                                                                    if al_truthy(head(pr))
                                                                    else [1, "", tail(pr)]
                                                                ))
                                                    )(xac_prune_verify_file(source, libs, dir, "native_input"))
                                                )
                                        )(head(ex))
                                )(xac_run_elf_compile(opts_pure, compiler, tmp_bin))
                        )(xac_safe_unlink(tmp_bin))
                )(map_del(map_put(map_put(opts, "caps", "none"), "file", head(runtime_source)), "manifest"))
        )(xac_path_join(dir, "verify_native_bin"))
    )

# Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set).
# !caps: (!io !fs !exec !try)
def xac_verify_native_snapshot(opts: XacOpts, self_dir: str, compiler: str, verify_bin: str, src_file: str, libs: XacStrset, orig_label: str, dir: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "verify-native", e, 1, t0)),
        src_bytes(xac_try_read_file(src_file))(),
        (
            lambda source:
                (
                    lambda _:
                        xac_let_ok_with(
                            e(xac_err_opts(opts, "verify-native", e, 1, t0)),
                            counts(xac_count_native_specs_and_laws_file(source))(),
                            (
                                lambda contracts_cnt, laws_cnt:
                                    (
                                        xac_verify_native_file(opts, compiler, verify_bin, source, libs, orig_label, dir, contracts_cnt, laws_cnt, 0, 0, t0, True)
                                        if (opts.get("opt") is None)
                                        else xac_let_ok_with(
                                            e(xac_err_opts(opts, "verify-native", e, 1, t0)),
                                            (opt_info(xac_run_opt_for_verify_native(opts, self_dir, verify_bin, source)))(),
                                            (
                                                lambda opt_pair:
                                                    (
                                                        lambda opt_rw:
                                                            (
                                                                lambda opt_certs:
                                                                    (
                                                                        lambda rc:
                                                                            (xac_cleanup_opt_pair(opt_pair), (
                                                                                xac_verify_native_file(opts, compiler, verify_bin, source, libs, orig_label, dir, contracts_cnt, laws_cnt, opt_rw, opt_certs, t0, True)
                                                                                if al_num_eq(rc, 0)
                                                                                else rc
                                                                            ))[-1]
                                                                    )(xac_verify_native_file(opts, compiler, verify_bin, tail(opt_pair), libs, orig_label, dir, contracts_cnt, laws_cnt, opt_rw, opt_certs, t0, None))
                                                            )(al_at(opt_info, 2))
                                                    )(al_at(opt_info, 1))
                                            )(al_at(opt_info, 0))
                                        )
                                    )
                            )(head(counts), tail(counts))
                        )
                )(write_file(source, src_bytes))
        )(xac_path_join(dir, "source.aln"))
    )

# Whitelist option keys permitted alongside --verify-native.
def xac_verify_native_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "lean-out-flag") or
        (
            al_equal(k, "verify-native") or
            (
                al_equal(k, "verify") or
                (
                    al_equal(k, "native") or
                    (
                        al_equal(k, "file") or
                        (
                            al_equal(k, "orig-file") or
                            (
                                al_equal(k, "caps") or
                                (
                                    al_equal(k, "opt") or
                                    (
                                        al_equal(k, "opt-bin") or
                                        (
                                            al_equal(k, "opt-stats") or
                                            (
                                                al_equal(k, "verify-bin") or
                                                (
                                                    al_equal(k, "compiler") or
                                                    (
                                                        al_equal(k, "lib-dir") or
                                                        (
                                                            al_equal(k, "no-macro-cache") or
                                                            (
                                                                al_equal(k, "json") or
                                                                (al_equal(k, "o2") or (al_equal(k, "o1-set") or al_equal(k, "strict-types")))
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

# Find the first active CLI option key incompatible with --verify-native.
def xac_verify_native_bad_key(ks: XacStrlist, opts: XacOpts) -> Any:
    return xac_find_bad_opt_key(ks, opts, xac_verify_native_allowed_key_p)

# Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags.
def xac_verify_native_conflict_err(opts: XacOpts) -> Any:
    if al_truthy(opts.get("no-typecheck")):
        return "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
    elif al_truthy(opts.get("opt-laws")):
        return "--verify-native requires built-in optimizer laws"
    elif (not (opts.get("manifest") is None)):
        return "--verify-native does not support --aln-manifest (use --file <path>)"
    elif ((not (opts.get("caps") is None)) and (not al_equal(opts.get("caps"), "none"))):
        return "--verify-native requires --caps none (or omit --caps)"
    elif ((opts.get("opt") is None) and
        ((not (opts.get("opt-bin") is None)) or al_truthy(opts.get("opt-stats")))):
        return "--verify-native: --opt-bin and --opt-stats require --opt"
    else:
        badk = xac_verify_native_bad_key(map_keys(opts), opts)
        if (badk is None):
            return None
        else:
            return ("--verify-native cannot be combined with " + xac_flag_for_key(opts, badk))

# Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir.
# !caps: (!io !fs !exec !try)
def xac_do_verify_native(opts: XacOpts, self_dir: str, t0: int) -> int:
    file_p = opts.get("file")
    conf_err = xac_verify_native_conflict_err(opts)
    if (not (conf_err is None)):
        return xac_err_opts(opts, "verify-native", conf_err, 1, t0)
    elif (file_p is None):
        return xac_err_opts(opts, "verify-native", "--verify-native requires --file <path>", 1, t0)
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, "verify-native", ("input file not found: " + file_p), 1, t0)
    else:
        return xac_let_tagged(
            e(xac_err_opts(opts, "verify-native", e, 1, t0)),
            sym("bundled"),
            work_src0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "verify-native", e, 1, t0))[-1]),
                sym("expanded"),
                work_src,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
                xac_let_ok_with(
                    e((xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(opts, "verify-native", e, 1, t0))[-1]),
                    (compiler(xac_resolve_compiler(opts, self_dir)))(
                        verify_bin(xac_resolve_verify_bin(opts, self_dir)),
                        td(xac_mktemp_dir("xa_verify_nat"))
                    ),
                    (
                        lambda rc:
                            (xac_rm_temp_dir(td), xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                    )(xac_verify_native_snapshot(opts, self_dir, compiler, verify_bin, work_src, xac_verify_lib_mods(work_src0, bpair), xac_orig_label(opts, "file"), td, t0))
                )
            )
        )

# Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification.
# !caps: (!io !fs !exec !try)
def xac_do_verify(opts: XacOpts, self_dir: str, t0: int) -> int:
    if al_truthy(opts.get("native")):
        return xac_do_verify_native(opts, self_dir, t0)
    else:
        file_p = opts.get("file")
        if al_truthy(opts.get("no-typecheck")):
            return xac_err_opts(
                opts,
                "verify",
                "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
                1,
                t0
            )
        elif (not (opts.get("manifest") is None)):
            return xac_err_opts(opts, "verify", "--verify does not support --aln-manifest (use --file <path>)", 1, t0)
        elif (file_p is None):
            return xac_err_opts(opts, "verify", "--verify requires --file <path>", 1, t0)
        elif (not al_truthy(xac_regular_file_p(file_p))):
            return xac_err_opts(opts, "verify", ("input file not found: " + file_p), 1, t0)
        elif al_truthy(xac_non_x64_target_p(opts)):
            return xac_err_opts(opts, "verify", ("--verify does not support --target " + opts.get("target")), 1, t0)
        elif (not (opts.get("xao-cache") is None)):
            return xac_err_opts(opts, "verify", "--verify does not support --xao-cache", 1, t0)
        elif ((not (opts.get("caps") is None)) and (not al_equal(opts.get("caps"), "none"))):
            return xac_err_opts(opts, "verify", "--verify requires --caps none (or omit --caps)", 1, t0)
        elif al_truthy(opts.get("opt-laws")):
            return xac_err_opts(opts, "verify", "--verify requires built-in optimizer laws", 1, t0)
        else:
            return xac_let_tagged(
                e(xac_err_opts(opts, "verify", e, 1, t0)),
                sym("bundled"),
                work_src0,
                bpair,
                xac_prepare_bundled_file(opts, file_p, self_dir),
                xac_let_tagged(
                    e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "verify", e, 1, t0))[-1]),
                    sym("expanded"),
                    work_src,
                    mpair,
                    xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
                    xac_let_ok_with(
                        e((xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(opts, "verify", e, 1, t0))[-1]),
                        (compiler(xac_resolve_compiler(opts, self_dir)))(lean_bin(xac_resolve_lean_bin(opts, self_dir))),
                        (
                            lambda lean_exe:
                                (
                                    (xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(
                                        opts,
                                        "verify",
                                        "Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean",
                                        1,
                                        t0
                                    ))[-1]
                                    if (lean_exe is None)
                                    else xac_let_ok_with(
                                        e((xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(opts, "verify", e, 1, t0))[-1]),
                                        td(xac_mktemp_dir("xa_verify"))(),
                                        (
                                            lambda rc:
                                                (xac_rm_temp_dir(td), xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                                        )(xac_verify_snapshot(opts, self_dir, compiler, lean_bin, lean_exe, work_src, xac_verify_lib_mods(work_src0, bpair), xac_orig_label(opts, "file"), td, t0))
                                    )
                                )
                        )(xac_probe_lean_exe())
                    )
                )
            )

# Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd).
def xac_input_cap() -> int:
    return 16777216

# Check whether a string is a 1..9-digit ASCII decimal file descriptor number.
def xac_all_digits_p(s: str) -> bool:
    return (
        (xac_all_digits_loop(s, 0, al_len(s)) if (al_len(s) <= 9) else None)
        if (al_len(s) > 0)
        else None
    )

# Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9').
def xac_all_digits_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xac_all_digits_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Test whether string s starts with literal prefix pfx.
def xac_has_prefix_p(s: str, pfx: str) -> bool:
    return (al_bool((al_len(s) >= al_len(pfx))) and al_equal(al_sub(s, 0, al_len(pfx)), pfx))

# Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files.
# local
# !caps: (!fs-ro !try)
def xac_stream_fd_with_stat(p: str) -> tuple[Any, Any]:
    if al_equal(p, "/dev/stdin"):
        return cons("0", None)
    elif (al_truthy(xac_has_prefix_p(p, "/dev/fd/")) and
        al_truthy(xac_all_digits_p(al_sub(p, 8, al_len(p))))):
        return cons(al_sub(p, 8, al_len(p)), None)
    elif (al_truthy(xac_has_prefix_p(p, "/proc/self/fd/")) and
        al_truthy(xac_all_digits_p(al_sub(p, 14, al_len(p))))):
        return cons(al_sub(p, 14, al_len(p)), None)
    else:
        st = xac_try_stat(p)
        if ((not (st is None)) and
            (not al_truthy(nth(3, st))) and
            al_truthy((
                lambda ty:
                    (
                        al_bool(al_num_eq(ty, 4096)) or
                        (al_bool(al_num_eq(ty, 8192)) or al_bool(al_num_eq(ty, 49152)))
                    )
            )((nth(2, st) & 61440)))):
            return cons("", st)
        else:
            return cons(None, st)

# fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
# on /dev/fd), everything is capped with head -c.
# !caps: !exec
def xac_read_stream(p: str, fdn: str) -> XacResult[str]:
    cap = xac_input_cap()
    script = (
        "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\""
        if (al_len(fdn) > 0)
        else "exec /usr/bin/head -c \"$1\" -- \"$2\""
    )
    ex = sys_exec(
        ["/bin/sh", "-c", script, "_", str(al_wrap((cap + 1))), (fdn if (al_len(fdn) > 0) else p)],
        ""
    )
    out = nth(1, ex)
    if (not al_num_eq(nth(0, ex), 0)):
        return cons(None, ("cannot read input " + p + ": " + xac_trim(nth(2, ex))))
    elif (al_len(out) > cap):
        return cons(None, ("input " + p + " exceeds " + str(cap) + " byte limit"))
    else:
        return cons(True, out)

# -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
# Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
# returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
# !caps: (!fs !exec !try)
def xac_mat_keys(keys: XacStrlist, opts: XacOpts, td: Any) -> XacResult[Any]:
    return xac_mat_keys_seen(keys, opts, td, {}, None)

# seen: map from normalized stream key to snapshot path so each distinct stream is read once
# and shared by every option that names it (a pipe cannot be read twice).
# !caps: (!fs !exec !try)
def xac_mat_keys_seen(keys: XacStrlist, opts: XacOpts, td: Any, seen: XacStrmap, file_st: Any) -> XacResult[Any]:
    if (keys is None):
        return cons(True, [opts, td, file_st])
    else:
        k = head(keys)
        p = opts.get(k)
        sres = (
            xac_stream_fd_with_stat(p)
            if ((not (p is None)) and stringp(p) and (al_len(p) > 0))
            else cons(None, None)
        )
        fdn = head(sres)
        st = tail(sres)
        if (fdn is None):
            fst1 = (st if (al_equal(k, "file") and (not (st is None))) else file_st)
            return xac_mat_keys_seen(tail(keys), opts, td, seen, fst1)
        elif (xac_seen_key(p, fdn) in seen):
            return xac_mat_keys_seen(tail(keys), xac_mat_note(k, p, map_put(opts, k, seen.get(xac_seen_key(p, fdn)))), td, seen, file_st)
        else:
            return xac_let_ok_with(
                e(cons(None, cons(e, td))),
                (bytes(xac_read_stream(p, fdn)))(dir((xac_mktemp_dir("xa_cli_in") if (td is None) else cons(True, td)))),
                (
                    lambda dest:
                        (
                            lambda w:
                                (
                                    xac_mat_keys_seen(tail(keys), xac_mat_note(k, p, map_put(opts, k, dest)), dir, map_put(seen, xac_seen_key(p, fdn), dest), file_st)
                                    if al_eq(al_at(w, 0), sym("ok"))
                                    else cons(None, cons(("cannot snapshot input " + p), dir))
                                )
                        )(xa_try((lambda : bytes_write_file(bytes, dest, 384))))
                )(xac_path_join(dir, (k + ".in")))
            )

# Remember the path the user typed (snapshot paths are temp files).
# Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
def xac_seen_key(p: str, fdn: str) -> str:
    if (al_len(fdn) > 0):
        return ("fd:" + fdn)
    else:
        return p

# Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path.
def xac_mat_note(k: str, p: str, opts: XacOpts) -> XacOpts:
    return map_put(opts, ("orig-" + k), p)

# Return the user's original path label for an option key, falling back to its current value.
def xac_orig_label(opts: XacOpts, k: str) -> Any:
    return al_map_get_or(opts, ("orig-" + k), opts.get(k))

