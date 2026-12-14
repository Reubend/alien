# [Alien pure view (python) | 196 fns, 0 structs | 1 effectful]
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

# Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names.
def xae_parse_type_alias_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        raw = str(hdr)
        _sp = xae_t15_chk_no_lead_space(raw)
        low = string_downcase(raw)
        if (al_num_eq(al_len(raw), 0) or
            al_truthy(xae_sym_bang_p(hdr)) or
            al_truthy(xae_user_type_name_clash_p(hdr)) or
            al_truthy(xae_t15_kw_sym_p(low))):
            return xae_raise(("Type error: invalid type alias name " + raw))
        else:
            return [low, 0, None]
    elif pairp(hdr):
        if (xae_proper_list_len_loop(hdr, 0) < 0):
            return xae_raise("Type error: malformed type alias header")
        elif ((not symbolp(head(hdr))) or (head(hdr) is None)):
            return xae_raise("Type error: invalid type alias header")
        else:
            raw = str(head(hdr))
            _sp = xae_t15_chk_no_lead_space(raw)
            low = string_downcase(raw)
            if (al_num_eq(al_len(raw), 0) or
                al_truthy(xae_sym_bang_p(head(hdr))) or
                al_truthy(xae_user_type_name_clash_p(head(hdr))) or
                al_truthy(xae_t15_kw_sym_p(low))):
                return xae_raise(("Type error: invalid type alias name " + raw))
            elif (not pairp(tail(hdr))):
                return xae_raise(("Type error: generic " + low + " expects at least 1 type parameter"))
            else:
                tps = xae_parse_tparams_loop(tail(hdr), low, {}, None)
                return [low, xae_proper_list_len_loop(tps, 0), tps]
    else:
        return xae_raise("Type error: invalid type alias header")

# Scans for the rightmost '/' in a qualified name to separate module prefix from local type name.
def xae_split_mod_prefix_loop(s: str, i: int, last: int) -> XaeStrPair:
    if (i >= al_len(s)):
        if (last < 0):
            return cons("", s)
        else:
            return cons(al_sub(s, 0, al_wrap((last + 1))), al_sub(s, al_wrap((last + 1)), al_len(s)))
    else:
        return xae_split_mod_prefix_loop(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Splits a possibly module-qualified type name into (prefix-with-slash . base-name).
def xae_split_mod_prefix(s: str) -> XaeStrPair:
    return xae_split_mod_prefix_loop(s, 0, -1)

# Queries the registered generic type-parameter arity for a declared struct, data type, or type alias.
def xae_lookup_tdecl_arity(nm: str, smap: XaeSymMap):
    hit = smap.get(string_to_symbol(("__typ_decl:" + nm)))
    if (not (hit is None)):
        return hit
    else:
        return None

# Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type.
def xae_lookup_tdecl_params(nm: str, smap: XaeSymMap):
    return smap.get(string_to_symbol(("__typ_params:" + nm)))

# Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist.
def xae_lookup_alias(nm: str, smap: XaeSymMap):
    if (smap.get(sym("__xae_has_alias")) is None):
        return None
    else:
        return smap.get(string_to_symbol(("__typ_alias:" + nm)))

# Collects all alias names referenced across a list of type expressions for cycle detection.
def xae_alias_refs_list(xs, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList) -> XaeStrList:
    if (not pairp(xs)):
        return acc
    else:
        return xae_alias_refs_list(tail(xs), tpset, smap, xae_alias_refs_loop(head(xs), tpset, smap, acc))

# Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
# A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
# binding and the predicates are ordinary value expressions, so neither names a type.
def xae_alias_refs_loop(texpr, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList) -> XaeStrList:
    if (texpr is None):
        return acc
    elif symbolp(texpr):
        if al_truthy(xae_sym_bang_p(texpr)):
            return acc
        else:
            s = string_downcase(str(texpr))
            if ((s in tpset) or (xae_lookup_alias(s, smap) is None)):
                return acc
            else:
                return cons(s, acc)
    elif al_truthy(xae_t12_quote_type_p(texpr)):
        return acc
    elif al_truthy(xae_t18b_dyn_form_p(texpr)):
        return xae_t18b_alias_refs_dyn(texpr, tpset, smap, acc)
    elif al_truthy(xae_t15_record_form_p(texpr)):
        return xae_t15_alias_refs_record(texpr, tpset, smap, acc)
    elif al_truthy(xae_t12_refine_p(texpr, smap, tpset)):
        return xae_alias_refs_loop(head(texpr), tpset, smap, acc)
    elif (pairp(texpr) and
        (xae_proper_list_len_loop(texpr, 0) >= 0) and
        symbolp(head(texpr)) and
        (not (head(texpr) is None))):
        hd = head(texpr)
        hs = string_downcase(str(hd))
        args = tail(texpr)
        acc1 = (
            acc
            if (al_truthy(xae_sym_bang_p(hd)) or (xae_lookup_alias(hs, smap) is None))
            else cons(hs, acc)
        )
        if ((al_equal(hs, "fn") or al_equal(hs, "function")) and
            pairp(args) and
            pairp(tail(args)) and
            ((tail(tail(args)) is None) or (tail(tail(tail(args))) is None))):
            return xae_alias_refs_loop(head(tail(args)), tpset, smap, xae_alias_refs_list(head(args), tpset, smap, acc1))
        else:
            return xae_alias_refs_list(args, tpset, smap, acc1)
    elif pairp(texpr):
        return xae_alias_refs_loop(tail(texpr), tpset, smap, xae_alias_refs_loop(head(texpr), tpset, smap, acc))
    else:
        return acc

# Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set.
def xae_alias_check_dfs_list(refs: XaeStrList, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet:
    if (refs is None):
        return done
    else:
        return xae_alias_check_dfs_list(tail(refs), visiting, xae_alias_check_dfs(head(refs), visiting, done, smap), smap)

# Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles.
def xae_alias_check_dfs(nm: str, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet:
    if (nm in visiting):
        return xae_raise(("Type error: cyclic type alias " + nm))
    elif (nm in done):
        return done
    else:
        arec = xae_lookup_alias(nm, smap)
        if (arec is None):
            return map_put(done, nm, True)
        else:
            tpset = xae_tparam_set(al_at(arec, 0), {})
            rhs = al_at(arec, 1)
            refs = xae_alias_refs_loop(rhs, tpset, smap, None)
            done1 = xae_alias_check_dfs_list(refs, map_put(visiting, nm, True), done, smap)
            return map_put(done1, nm, True)

# Checks all registered type alias names in a batch for direct or mutual dependency cycles.
def xae_alias_check_all(names: XaeStrList, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet:
    if (names is None):
        return done
    else:
        return xae_alias_check_all(tail(names), xae_alias_check_dfs(head(names), {}, done, smap), smap)

# True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
# all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
def xae_union_has_nonnil_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif (not (head(xs) is None)):
        return True
    else:
        return xae_union_has_nonnil_p(tail(xs))

# Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
# type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
def xae_union_nonnil_members(xs, acc) -> list[Any]:
    if (not pairp(xs)):
        return reverse(acc)
    elif (head(xs) is None):
        return xae_union_nonnil_members(tail(xs), acc)
    else:
        return xae_union_nonnil_members(tail(xs), cons(head(xs), acc))

# Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
# type argument (so a !unique member is rejected like any other nested uniqueness annotation).
def xae_validate_union_members(xs, smap, tpset, effset):
    if (xs is None):
        return True
    elif pairp(xs):
        if (head(xs) is None):
            True
        else:
            xae_validate_type_expr(head(xs), smap, tpset, effset, True, None)
        return xae_validate_union_members(tail(xs), smap, tpset, effset)
    else:
        return xae_raise("Type error: malformed type argument list")

# Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal.
def xae_validate_union_members_shape(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        if (head(xs) is None):
            True
        else:
            xae_validate_type_expr_bangs_in(head(xs), None, None)
        return xae_validate_union_members_shape(tail(xs))
    else:
        return xae_raise("Type error: malformed type argument list")

# Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)).
def xae_validate_type_list(xs, smap, tpset, effset, intarg):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_validate_type_expr(head(xs), smap, tpset, effset, intarg, None)
        return xae_validate_type_list(tail(xs), smap, tpset, effset, intarg)
    else:
        return xae_raise("Type error: malformed type argument list")

# Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params.
def xae_validate_type_expr(texpr, smap, tpset, effset, intarg, allow_val):
    if (texpr is None):
        if al_truthy(intarg):
            return xae_raise("Type error: invalid type argument nil")
        else:
            return True
    elif symbolp(texpr):
        s = string_downcase(str(texpr))
        if al_truthy(xae_sym_bang_p(texpr)):
            if ((al_len(s) > 1) and (string_to_symbol(("__nt_erased:" + al_sub(s, 1, al_len(s)))) in smap)):
                return xae_t21a_validate_qual_sym(None, al_sub(s, 1, al_len(s)), smap, intarg)
            elif al_truthy(intarg):
                return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            elif al_equal(s, "!record"):
                return xae_raise("Type error: !record must be applied as (!record (:k T) ...)")
            else:
                xae_check_bang_type(texpr)
                return True
        elif (al_truthy(xae_t21a_sym_amp_p(texpr)) and
            (string_to_symbol(("__nt_erased:" + al_sub(s, 1, al_len(s)))) in smap)):
            return xae_t21a_validate_qual_sym(True, al_sub(s, 1, al_len(s)), smap, intarg)
        elif al_truthy(xae_atomic_type_sym_p(texpr)):
            if (al_truthy(intarg) and (al_equal(s, "t") or al_equal(s, "nil") or al_equal(s, "_"))):
                return xae_raise(("Type error: invalid type argument " + s))
            else:
                return True
        elif al_truthy(xae_known_type_sym_p(texpr)):
            return xae_raise(("Type error: invalid type expression " + s))
        elif (s in tpset):
            return True
        else:
            ar = xae_lookup_tdecl_arity(s, smap)
            if (ar is None):
                return xae_raise(("Type error: unknown type " + s))
            elif al_num_eq(ar, 0):
                return True
            else:
                return xae_raise(("Type error: type " + s + " expects " + str(ar) + (" type argument, got 0" if al_num_eq(ar, 1) else " type arguments, got 0")))
    elif pairp(texpr):
        if (not ((xae_proper_list_len_loop(texpr, 0) >= 0) and
            symbolp(head(texpr)) and
            (not (head(texpr) is None)))):
            return xae_raise(("Type error: invalid type expression " + xae_format_sexp(texpr)))
        else:
            hd = head(texpr)
            args = tail(texpr)
            raw_h = string_downcase(str(hd))
            isb = xae_sym_bang_p(hd)
            isa = xae_t21a_sym_amp_p(hd)
            is_qnt = (
                (
                    al_bool((al_len(raw_h) > 1)) and
                    al_bool((string_to_symbol(("__nt_erased:" + al_sub(raw_h, 1, al_len(raw_h)))) in smap))
                )
                if al_truthy((isb if al_truthy(isb) else isa))
                else None
            )
            s = (al_sub(raw_h, 1, al_len(raw_h)) if al_truthy(is_qnt) else (xae_check_bang_type(hd) if al_truthy(isb) else raw_h))
            n = xae_proper_list_len_loop(args, 0)
            if al_truthy(is_qnt):
                return xae_t21a_validate_qual_app(isa, s, args, smap, tpset, effset, intarg)
            elif al_truthy(xae_t12_quote_type_p(texpr)):
                xae_t12_chk_singleton(texpr)
                return True
            elif al_truthy(xae_t15_record_head_p(s)):
                return xae_t15_validate_record(texpr, smap, tpset, effset, intarg, isb, 0)
            elif al_truthy(xae_t12_refine_p(texpr, smap, tpset)):
                return xae_t12_validate_refine(texpr, smap, tpset, effset)
            elif (al_truthy(isb) and al_truthy(intarg)):
                return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            elif (al_truthy(isb) and al_equal(s, "vec")):
                if al_num_eq(n, 1):
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
                elif al_truthy(xae_vec_len_form_p(args, n, "!vec")):
                    xae_t21_chk_len_scope(head(tail(args)), tpset, texpr)
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
                else:
                    return xae_raise("Type error: !vec expects 1 type argument")
            elif (al_truthy(isb) and al_equal(s, "map")):
                if (not al_num_eq(n, 2)):
                    return xae_raise("Type error: !map expects 2 type arguments")
                else:
                    return xae_validate_type_list(args, smap, tpset, effset, True)
            elif (al_truthy(isb) and al_truthy(xae_typed_vec_head_p(s))):
                if al_truthy(xae_typed_vec_len_form_p(args, n, ("!" + s))):
                    return xae_t21_chk_len_scope(head(args), tpset, texpr)
                else:
                    return xae_raise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"))
            elif al_truthy(isb):
                return xae_raise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"))
            elif al_equal(s, "vec"):
                if al_num_eq(n, 1):
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
                elif al_truthy(xae_vec_len_form_p(args, n, "vec")):
                    xae_t21_chk_len_scope(head(tail(args)), tpset, texpr)
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
                else:
                    return xae_raise("Type error: vec expects 1 type argument")
            elif al_truthy(xae_typed_vec_head_p(s)):
                if al_truthy(xae_typed_vec_len_form_p(args, n, s)):
                    return xae_t21_chk_len_scope(head(args), tpset, texpr)
                else:
                    return xae_raise(("Type error: type " + s + " expects 0 type arguments, got " + str(n)))
            elif (al_equal(s, "list") or al_equal(s, "pvec") or al_equal(s, "?") or al_equal(s, "future")):
                if (not al_num_eq(n, 1)):
                    return xae_raise(("Type error: " + s + " expects 1 type argument"))
                else:
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
            elif (al_equal(s, "map") or al_equal(s, "pair")):
                if (not al_num_eq(n, 2)):
                    return xae_raise(("Type error: " + s + " expects 2 type arguments"))
                else:
                    return xae_validate_type_list(args, smap, tpset, effset, True)
            elif al_equal(s, "pid"):
                if (not al_num_eq(n, 1)):
                    return xae_raise("Type error: pid expects 1 type argument")
                else:
                    return xae_validate_type_expr(head(args), smap, tpset, effset, True, None)
            elif al_equal(s, "or"):
                if (n < 2):
                    return xae_raise("Type error: or expects at least 2 type arguments")
                elif (not al_truthy(xae_union_has_nonnil_p(args))):
                    return xae_raise("Type error: union type or cannot contain only nil")
                else:
                    return xae_validate_union_members(args, smap, tpset, effset)
            elif al_equal(s, "values"):
                if (not al_truthy(allow_val)):
                    return xae_raise(("Type error: (values ...) is only allowed as a return type, got " + xae_format_sexp(texpr)))
                elif (n < 1):
                    return xae_raise("Type error: values expects at least 1 type argument")
                else:
                    return xae_validate_type_list(args, smap, tpset, effset, True)
            elif al_equal(s, "tuple"):
                if (n < 1):
                    return xae_raise("Type error: tuple expects at least 1 type argument")
                else:
                    return xae_validate_type_list(args, smap, tpset, effset, True)
            elif al_equal(s, "struct"):
                if ((not al_num_eq(n, 1)) or (not symbolp(head(args))) or (head(args) is None)):
                    return xae_raise("Type error: invalid struct type specifier")
                else:
                    return True
            elif al_equal(s, "dyn"):
                return xae_t18b_validate_dyn_type(args, smap, tpset, effset)
            elif (al_equal(s, "fn") or al_equal(s, "function")):
                if (((not al_num_eq(n, 2)) and (not al_num_eq(n, 3))) or
                    (xae_proper_list_len_loop(head(args), 0) < 0)):
                    return xae_raise(("Type error: invalid " + s + " type specifier"))
                else:
                    xae_validate_type_list(head(args), smap, tpset, effset, True)
                    xae_validate_type_expr(head(tail(args)), smap, tpset, effset, True, True)
                    if al_num_eq(n, 3):
                        return xae_validate_fn_eff(nth(2, args), effset)
                    else:
                        return True
            else:
                ar = xae_lookup_tdecl_arity(s, smap)
                if (not (ar is None)):
                    if (not al_num_eq(n, ar)):
                        return xae_raise(("Type error: type " + s + " expects " + str(ar) + (" type argument, got " if al_num_eq(ar, 1) else " type arguments, got ") + str(n)))
                    else:
                        return xae_validate_targ_list_pos(
                            args,
                            xae_lookup_tdecl_params(s, smap),
                            al_bool((not (xae_lookup_alias(s, smap) is None))),
                            s,
                            smap,
                            tpset,
                            effset
                        )
                elif al_truthy(xae_t15_assoc_proj_valid_p(s, args, smap, tpset, effset)):
                    return True
                elif al_truthy(xae_known_type_sym_p(hd)):
                    return xae_raise(("Type error: type " + s + " expects 0 type arguments, got " + str(n)))
                else:
                    return xae_raise(("Type error: unknown parameterized type " + s))
    else:
        return xae_raise(("Type error: invalid type expression " + xae_format_sexp(texpr)))

# Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size).
def xae_bind_tparam_sub(tps, args, szs, acc):
    if ((tps is None) or (args is None)):
        return acc
    else:
        return xae_bind_tparam_sub(tail(tps), tail(args), tail(szs), map_put(acc, head(tps), cons(head(args), head(szs))))

# Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget.
def xae_expand_type_list_in(xs, smap, tpset, submap, visiting, budget, eacc, szacc, tot_sz):
    if (xs is None):
        return (reverse(eacc), reverse(szacc), tot_sz, budget)
    else:
        et, sz, b1 = xae_expand_type_in(head(xs), smap, tpset, submap, visiting, budget)
        return xae_expand_type_list_in(tail(xs), smap, tpset, submap, visiting, b1, cons(et, eacc), cons(sz, szacc), al_wrap((tot_sz + sz)))

# Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`.
def xae_subst_eff_list(xs, submap, acc):
    if (xs is None):
        if (acc is None):
            return None
        else:
            return reverse(acc)
    else:
        sv = xae_subst_eff(head(xs), submap)
        if ((sv is None) or (symbolp(sv) and al_equal(string_downcase(str(sv)), "!pure"))):
            return xae_subst_eff_list(tail(xs), submap, acc)
        elif (pairp(sv) and (xae_proper_list_len_loop(sv, 0) >= 0)):
            return xae_subst_eff_list(tail(xs), submap, xae_rev_append(reverse(sv), acc))
        else:
            return xae_subst_eff_list(tail(xs), submap, cons(sv, acc))

# Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
# flattening nested capability lists and dropping pure identities (`()`, `!pure`).
def xae_subst_eff(eff, submap):
    if (eff is None):
        return None
    elif (symbolp(eff) and al_truthy(xae_sym_bang_p(eff))):
        s = string_downcase(str(eff))
        if (s in submap):
            return head(submap.get(s))
        else:
            return eff
    elif (pairp(eff) and (xae_proper_list_len_loop(eff, 0) >= 0)):
        return xae_subst_eff_list(eff, submap, None)
    else:
        return eff

# True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
# effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
def xae_alias_eff_item_ok_p(x, pure_ok: bool) -> bool:
    return (
        (
            (
                lambda raw:
                    (
                        lambda n:
                            (
                                (
                                    (
                                        (
                                            lambda low:
                                                (
                                                    pure_ok
                                                    if al_equal(low, "pure")
                                                    else al_or(xae_cap_name_valid_p(low), lambda: al_bool((not al_truthy(xae_type_fbip_base_p(low)))))
                                                )
                                        )(string_downcase(al_sub(raw, 1, n)))
                                        if (string_find(raw, "/", 0) < 0)
                                        else None
                                    )
                                    if al_num_eq(al_at(raw, 0), 33)
                                    else None
                                )
                                if (n > 1)
                                else None
                            )
                    )(al_len(raw))
            )(str(x))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`).
def xae_alias_eff_list_ok_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        return (
            xae_alias_eff_list_ok_p(tail(xs))
            if al_truthy(xae_alias_eff_item_ok_p(head(xs), None))
            else None
        )

# Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`.
def xae_alias_eff_syntax_p(eff) -> bool:
    if (eff is None):
        return True
    elif symbolp(eff):
        return xae_alias_eff_item_ok_p(eff, True)
    elif pairp(eff):
        return xae_alias_eff_list_ok_p(eff)
    else:
        return None

# Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
# rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
# `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
def xae_subst_fn_eff(eff, submap):
    se = xae_subst_eff(eff, submap)
    if (al_equal(se, eff) or al_truthy(xae_alias_eff_syntax_p(se))):
        return se
    else:
        return xae_raise("Type error: a type alias effect parameter needs an effect argument")

# Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
# each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
def xae_subst_eff_elems(xs, submap, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        x = head(xs)
        k = (
            string_downcase(str(x))
            if (symbolp(x) and (not (x is None)) and al_truthy(xae_sym_bang_p(x)))
            else ""
        )
        return xae_subst_eff_elems(tail(xs), submap, cons((head(submap.get(k)) if ((al_len(k) > 0) and (k in submap)) else x), acc))

# Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
# A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
# validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
def xae_expand_type_in(texpr, smap, tpset, submap, visiting, budget):
    if (budget <= 0):
        return xae_raise("Type error: type alias expansion limit exceeded")
    else:
        b0 = al_wrap((budget - 1))
        if (texpr is None):
            return (None, 1, b0)
        elif symbolp(texpr):
            if al_truthy(xae_sym_bang_p(texpr)):
                bs = string_downcase(str(texpr))
                if (bs in submap):
                    ent = submap.get(bs)
                    sz = tail(ent)
                    if (budget < sz):
                        return xae_raise("Type error: type alias expansion limit exceeded")
                    else:
                        return (head(ent), sz, al_wrap((budget - sz)))
                else:
                    return (texpr, 1, b0)
            else:
                s = string_downcase(str(texpr))
                if (s in submap):
                    ent = submap.get(s)
                    sz = tail(ent)
                    if (budget < sz):
                        return xae_raise("Type error: type alias expansion limit exceeded")
                    else:
                        return (head(ent), sz, al_wrap((budget - sz)))
                elif (s in tpset):
                    return (texpr, 1, b0)
                else:
                    arec = xae_lookup_alias(s, smap)
                    if (arec is None):
                        return (texpr, 1, b0)
                    else:
                        tps = al_at(arec, 0)
                        rhs = al_at(arec, 1)
                        if (not (tps is None)):
                            want = xae_proper_list_len_loop(tps, 0)
                            return xae_raise(("Type error: type " + s + " expects " + str(want) + (" type argument, got 0" if al_num_eq(want, 1) else " type arguments, got 0")))
                        elif (s in visiting):
                            return xae_raise(("Type error: cyclic type alias " + s))
                        else:
                            return xae_expand_type_in(rhs, smap, {}, {}, map_put(visiting, s, True), b0)
        elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
            hd = head(texpr)
            args = tail(texpr)
            hs = string_downcase(str(hd))
            if (xae_proper_list_len_loop(args, 0) < 0):
                return (texpr, 1, b0)
            elif al_truthy(xae_t12_quote_type_p(texpr)):
                return (texpr, 1, b0)
            elif al_truthy(xae_t15_record_form_p(texpr)):
                return xae_t15_expand_record_in(texpr, smap, tpset, submap, visiting, b0)
            elif al_truthy(xae_t12_refine_p(texpr, smap, tpset)):
                eb, bsz, b1 = xae_expand_type_in(head(texpr), smap, tpset, submap, visiting, b0)
                return (xae_t12_refine_merge(eb, head(tail(texpr)), tail(tail(texpr)), smap, tpset), al_wrap((bsz + 1)), b1)
            elif (al_equal(hs, "fn") or al_equal(hs, "function")):
                if (not (pairp(args) and (xae_proper_list_len_loop(head(args), 0) >= 0))):
                    return (texpr, 1, b0)
                elif (pairp(tail(args)) and (tail(tail(args)) is None)):
                    eparams, _pszs, psz, b1 = xae_expand_type_list_in(head(args), smap, tpset, submap, visiting, b0, None, None, 0)
                    eret, rsz, b2 = xae_expand_type_in(head(tail(args)), smap, tpset, submap, visiting, b1)
                    return ([hd, eparams, eret], al_wrap((1 + al_wrap((psz + rsz)))), b2)
                elif (pairp(tail(args)) and pairp(tail(tail(args))) and (tail(tail(tail(args))) is None)):
                    eparams, _pszs, psz, b1 = xae_expand_type_list_in(head(args), smap, tpset, submap, visiting, b0, None, None, 0)
                    eret, rsz, b2 = xae_expand_type_in(head(tail(args)), smap, tpset, submap, visiting, b1)
                    return ([hd, eparams, eret, xae_subst_fn_eff(nth(2, args), submap)], al_wrap((2 + al_wrap((psz + rsz)))), b2)
                else:
                    return (texpr, 1, b0)
            elif al_equal(hs, "?"):
                if (pairp(args) and (tail(args) is None)):
                    et, esz, b1 = xae_expand_type_in(head(args), smap, tpset, submap, visiting, b0)
                    if (pairp(et) and symbolp(head(et)) and al_equal(string_downcase(str(head(et))), "?")):
                        return (et, esz, b1)
                    else:
                        return ([hd, et], al_wrap((1 + esz)), b1)
                else:
                    return (texpr, 1, b0)
            elif al_equal(hs, "struct"):
                if (pairp(args) and (tail(args) is None) and symbolp(head(args))):
                    et, esz, b1 = xae_expand_type_in(head(args), smap, tpset, submap, visiting, b0)
                    return (([hd, et] if symbolp(et) else et), al_wrap((1 + esz)), b1)
                else:
                    return (texpr, 1, b0)
            elif al_equal(hs, "dyn"):
                return xae_t18b_expand_dyn_in(texpr, smap, tpset, submap, visiting, b0)
            elif (al_truthy(xae_eff_arg_shape_p(hd)) and (not al_truthy(xae_t21a_qual_nt_head_p(hd, smap)))):
                se = xae_subst_eff_elems(texpr, submap, None)
                sz = (al_wrap((1 + xae_proper_list_len_loop(se, 0))) if pairp(se) else 1)
                if (budget < sz):
                    return xae_raise("Type error: type alias expansion limit exceeded")
                else:
                    return (se, sz, al_wrap((budget - sz)))
            else:
                arec = (None if al_truthy(xae_sym_bang_p(hd)) else xae_lookup_alias(hs, smap))
                if (arec is None):
                    eargs, _szs, asz, b1 = xae_expand_type_list_in(args, smap, tpset, submap, visiting, b0, None, None, 0)
                    return (cons(hd, eargs), al_wrap((1 + asz)), b1)
                else:
                    tps = al_at(arec, 0)
                    rhs = al_at(arec, 1)
                    want = xae_proper_list_len_loop(tps, 0)
                    got = xae_proper_list_len_loop(args, 0)
                    if (not al_num_eq(want, got)):
                        return xae_raise(("Type error: type " + hs + " expects " + str(want) + (" type argument, got " if al_num_eq(want, 1) else " type arguments, got ") + str(got)))
                    else:
                        eargs, eszs, _asz, b1 = xae_expand_type_list_in(args, smap, tpset, submap, visiting, b0, None, None, 0)
                        if (hs in visiting):
                            return xae_raise(("Type error: cyclic type alias " + hs))
                        else:
                            return xae_expand_type_in(rhs, smap, {}, xae_bind_tparam_sub(tps, eargs, eszs, {}), map_put(visiting, hs, True), b1)
        else:
            return (texpr, 1, b0)

# Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget.
def xae_expand_type(texpr, smap, tpset, submap, visiting):
    et, _sz, _rem = xae_expand_type_in(texpr, smap, tpset, submap, visiting, 4096)
    return et

# Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
# The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
def xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, allow_val):
    xae_t12_chk_binder_tp_own(texpr, smap, tpset)
    xae_validate_type_expr(texpr, smap, tpset, effset, None, allow_val)
    et = xae_expand_type(texpr, smap, tpset, {}, {})
    xae_validate_type_expr(et, smap, tpset, effset, None, allow_val)
    return et

# Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`).
def xae_validate_and_expand_type(texpr, smap, tpset, effset):
    return xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, None)

# Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`).
def xae_validate_and_expand_ret_type(texpr, smap, tpset, effset):
    return xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, True)

# Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
# holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
def xae_chk_not_values_type(et):
    if (pairp(et) and symbolp(head(et)) and al_equal(string_downcase(str(head(et))), "values")):
        return xae_raise(("Type error: (values ...) is only allowed as a return type, got " + xae_format_sexp(et)))
    else:
        return et

# Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`.
def xae_validate_type_nobang(texpr, smap, tpset, effset):
    if al_truthy(xae_type_has_top_bang_p(texpr)):
        return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
    else:
        et = xae_validate_and_expand_type(texpr, smap, tpset, effset)
        if al_truthy(xae_type_has_top_bang_p(et)):
            return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
        else:
            return et

# Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness).
def xae_validate_ret_type_nobang(texpr, smap, tpset, effset):
    if al_truthy(xae_type_has_top_bang_p(texpr)):
        return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
    else:
        et = xae_validate_and_expand_ret_type(texpr, smap, tpset, effset)
        if al_truthy(xae_type_has_top_bang_p(et)):
            return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
        else:
            return et

# Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes.
def xae_validate_qq_vec_types(v, i, n, depth, smap, tpset, effset):
    if (i >= n):
        return True
    else:
        xae_validate_qq_types(al_at(v, i), depth, smap, tpset, effset)
        return xae_validate_qq_vec_types(v, al_wrap((i + 1)), n, depth, smap, tpset, effset)

# Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes.
def xae_validate_qq_types(form, depth, smap, tpset, effset):
    if vecp(form):
        return xae_validate_qq_vec_types(form, 0, al_len(form), depth, smap, tpset, effset)
    elif (not pairp(form)):
        return True
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
            )(string_downcase(str(hd)))) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                return xae_validate_expr_types(head(tl), smap, tpset, effset)
            else:
                return xae_validate_qq_types(head(tl), al_wrap((depth - 1)), smap, tpset, effset)
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xae_validate_qq_types(head(tl), al_wrap((depth + 1)), smap, tpset, effset)
        else:
            xae_validate_qq_types(hd, depth, smap, tpset, effset)
            return xae_validate_qq_types(tl, depth, smap, tpset, effset)

# Validates typed annotations across both test and body expressions of every cond clause.
def xae_validate_cond_types(cls, smap, tpset, effset):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if pairp(cl):
            xae_validate_exprs_types(cl, smap, tpset, effset)
        else:
            xae_validate_expr_types(cl, smap, tpset, effset)
        return xae_validate_cond_types(tail(cls), smap, tpset, effset)

# Validates type annotations and initializer expressions across a let/let*/par-let binding list.
def xae_validate_let_bnds_types(bnds, smap, tpset, effset):
    if (not pairp(bnds)):
        return True
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            lhs = head(b)
            if (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs)) and (tail(tail(lhs)) is None)):
                xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(lhs)), smap, tpset, effset))
            else:
                True
            xae_validate_expr_types(head(tail(b)), smap, tpset, effset)
        else:
            True
        return xae_validate_let_bnds_types(tail(bnds), smap, tpset, effset)

# Validates typed annotations inside case clause bodies while skipping literal datum keys.
def xae_validate_case_types(cls, smap, tpset, effset):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if pairp(cl):
            xae_validate_exprs_types(tail(cl), smap, tpset, effset)
        else:
            True
        return xae_validate_case_types(tail(cls), smap, tpset, effset)

# Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns.
def xae_validate_match_types(cls, isrecv, smap, tpset, effset):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if pairp(cl):
            pat = head(cl)
            rem = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                xae_validate_expr_types(head(tail(pat)), smap, tpset, effset)
                xae_validate_exprs_types(rem, smap, tpset, effset)
            elif (pairp(rem) and
                symbolp(head(rem)) and
                al_equal(string_downcase(str(head(rem))), ":when") and
                pairp(tail(rem))):
                xae_t18_walk_pat_dflts(pat, (lambda e: xae_validate_expr_types(e, smap, tpset, effset)))
                xae_validate_exprs_types(tail(rem), smap, tpset, effset)
            else:
                xae_t18_walk_pat_dflts(pat, (lambda e: xae_validate_expr_types(e, smap, tpset, effset)))
                xae_validate_exprs_types(rem, smap, tpset, effset)
        else:
            True
        return xae_validate_match_types(tail(cls), isrecv, smap, tpset, effset)

# Recursively validates typed annotations across a list of expressions under the active function tpset and effset.
def xae_validate_exprs_types(exprs, smap, tpset, effset):
    if (not pairp(exprs)):
        return True
    else:
        xae_validate_expr_types(head(exprs), smap, tpset, effset)
        return xae_validate_exprs_types(tail(exprs), smap, tpset, effset)

# Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms.
def xae_validate_expr_types(expr, smap, tpset, effset):
    if (not pairp(expr)):
        return True
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xae_validate_exprs_types(expr, smap, tpset, effset)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return True
            elif al_equal(hn, "quasiquote"):
                if (pairp(args) and (tail(args) is None)):
                    return xae_validate_qq_types(head(args), 0, smap, tpset, effset)
                else:
                    return True
            elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
                if pairp(args):
                    xae_validate_let_bnds_types(head(args), smap, tpset, effset)
                    return xae_validate_exprs_types(tail(args), smap, tpset, effset)
                else:
                    return True
            elif al_equal(hn, "lambda"):
                if pairp(args):
                    _ps = xae_parse_lambda_bind_params(head(args), "lambda", smap, tpset, effset)
                    _pp = xae_t12e_validate_lam_preds(head(args), smap, tpset, effset)
                    after = tail(args)
                    has_ret = (pairp(after) and (symbolp(head(after)) and al_equal(string_downcase(str(head(after))), "->")))
                    if al_truthy(has_ret):
                        if (pairp(tail(after)) and pairp(tail(tail(after)))):
                            rr = xae_t12e_split_lam_ret(head(tail(after)), smap, tpset)
                            xae_validate_ret_type_nobang(head(rr), smap, tpset, effset)
                            xae_check_ret_values_arity(head(rr), smap, tpset)
                            if (tail(rr) is None):
                                True
                            else:
                                xae_validate_expr_types(tail(rr), smap, tpset, effset)
                            return xae_validate_exprs_types(tail(tail(after)), smap, tpset, effset)
                        else:
                            return xae_raise("lambda -> requires return type and body")
                    else:
                        return xae_validate_exprs_types(after, smap, tpset, effset)
                else:
                    return True
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if pairp(args):
                    xae_parse_lambda_bind_params(head(args), hn, smap, tpset, effset)
                    return xae_validate_exprs_types(tail(args), smap, tpset, effset)
                else:
                    return True
            elif al_equal(hn, "values"):
                if (xae_proper_list_len_loop(args, 0) > 8):
                    return xae_raise("values: more than 8 return values not supported")
                else:
                    return xae_validate_exprs_types(args, smap, tpset, effset)
            elif al_equal(hn, "case"):
                if pairp(args):
                    xae_validate_expr_types(head(args), smap, tpset, effset)
                    return xae_validate_case_types(tail(args), smap, tpset, effset)
                else:
                    return True
            elif al_equal(hn, "cond"):
                return xae_validate_cond_types(args, smap, tpset, effset)
            elif al_equal(hn, "match"):
                if pairp(args):
                    xae_validate_expr_types(head(args), smap, tpset, effset)
                    return xae_validate_match_types(tail(args), None, smap, tpset, effset)
                else:
                    return True
            elif al_equal(hn, "recv-match"):
                return xae_validate_match_types(args, True, smap, tpset, effset)
            elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
                return xae_t18_validate_some_types(hn, args, smap, tpset, effset)
            elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
                return xae_t18_validate_ifmatch_types(hn, args, smap, tpset, effset)
            elif al_equal(hn, "pack-dyn"):
                return xae_t18b_validate_pack_dyn_expr(args, smap, tpset, effset)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "trait") or
                al_equal(hn, "impl") or
                al_equal(hn, "export")):
                return True
            else:
                return xae_validate_exprs_types(args, smap, tpset, effset)

# Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset.
def xae_validate_top_types(forms, smap):
    if (forms is None):
        return True
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "progn") and
            al_truthy(xae_proper_list_p(f))):
            xae_validate_top_types(tail(f), smap)
        elif (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "type")):
            True
        else:
            xae_validate_expr_types(f, smap, {}, {})
        return xae_validate_top_types(tail(forms), smap)

# Lowercases a type symbol and strips any leading '!' uniqueness sigil.
def xae_unbang_type_str(sym_2):
    s = string_downcase(str(sym_2))
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        return al_sub(s, 1, al_len(s))
    else:
        return s

# Checks that every element of a list is a well-formed type expression.
def xae_type_expr_list_p(xs, smap, tpset):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xae_type_expr_p(head(xs), smap, tpset))):
        return xae_type_expr_list_p(tail(xs), smap, tpset)
    else:
        return None

# Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types.
def xae_type_expr_p(expr, smap, tpset):
    if symbolp(expr):
        s = (
            al_sub(string_downcase(str(expr)), 1, al_len(str(expr)))
            if al_truthy(xae_t21a_sym_amp_p(expr))
            else xae_unbang_type_str(expr)
        )
        return al_or(
            xae_atomic_type_sym_p(expr),
            lambda: al_or(
                (xae_type_fbip_base_p(s) if al_truthy(xae_sym_bang_p(expr)) else None),
                lambda: (
                    True
                    if (string_downcase(str(expr)) in tpset)
                    else (
                        lambda ar:
                            (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
                    )(xae_lookup_tdecl_arity(s, smap))
                )
            )
        )
    elif (pairp(expr) and
        (xae_proper_list_len_loop(expr, 0) >= 0) and
        symbolp(head(expr)) and
        (not (head(expr) is None)) and
        (not al_eq(head(expr), True))):
        hd = head(expr)
        args = tail(expr)
        raw_s = string_downcase(str(hd))
        is_bang = xae_sym_bang_p(hd)
        s = xae_unbang_type_str(hd)
        n = xae_proper_list_len_loop(args, 0)
        if al_truthy(xae_t12_quote_type_p(expr)):
            return al_bool((not (xae_t12_singleton_name(expr) is None)))
        elif al_truthy(xae_t15_record_head_p(s)):
            return xae_t15_record_type_expr_p(expr, smap, tpset)
        elif al_truthy(xae_t12_refine_p(expr, smap, tpset)):
            return xae_type_expr_p(head(expr), smap, tpset)
        elif (al_truthy(is_bang) and al_equal(s, "vec")):
            return (
                xae_type_expr_p(head(args), smap, tpset)
                if al_truthy((True if al_num_eq(n, 1) else (xae_vec_len_ok_p(head(tail(args))) if al_num_eq(n, 2) else None)))
                else None
            )
        elif (al_truthy(is_bang) and al_equal(s, "map")):
            return (xae_type_expr_list_p(args, smap, tpset) if al_num_eq(n, 2) else None)
        elif (al_truthy(is_bang) and al_truthy(xae_typed_vec_head_p(s))):
            return (xae_vec_len_ok_p(head(args)) if al_num_eq(n, 1) else None)
        elif ((al_truthy(is_bang) or al_truthy(xae_t21a_sym_amp_p(hd))) and
            al_truthy(xae_t21a_qual_nt_head_p(hd, smap))):
            nt = al_sub(raw_s, 1, al_len(raw_s))
            ar = xae_lookup_tdecl_arity(nt, smap)
            return (
                ((xae_targ_list_p(args, smap, tpset) if al_num_eq(n, ar) else None) if (ar > 0) else None)
                if (not (ar is None))
                else None
            )
        elif al_truthy(is_bang):
            return None
        elif al_equal(s, "vec"):
            return (
                xae_type_expr_p(head(args), smap, tpset)
                if al_truthy((True if al_num_eq(n, 1) else (xae_vec_len_ok_p(head(tail(args))) if al_num_eq(n, 2) else None)))
                else None
            )
        elif al_truthy(xae_typed_vec_head_p(s)):
            return (xae_vec_len_ok_p(head(args)) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "list") or al_equal(s, "pvec") or al_equal(s, "?") or al_equal(s, "future")):
            return (xae_type_expr_p(head(args), smap, tpset) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "map") or al_equal(s, "pair")):
            return (xae_type_expr_list_p(args, smap, tpset) if al_num_eq(n, 2) else None)
        elif al_equal(s, "pid"):
            return (xae_type_expr_p(head(args), smap, tpset) if al_num_eq(n, 1) else None)
        elif al_equal(s, "or"):
            return (
                (
                    xae_type_expr_list_p(xae_union_nonnil_members(args, None), smap, tpset)
                    if al_truthy(xae_union_has_nonnil_p(args))
                    else None
                )
                if (n >= 2)
                else None
            )
        elif (al_equal(s, "values") or al_equal(s, "tuple")):
            return (xae_type_expr_list_p(args, smap, tpset) if (n >= 1) else None)
        elif al_equal(s, "struct"):
            return (xae_type_expr_p(head(args), smap, tpset) if al_num_eq(n, 1) else None)
        elif al_equal(s, "dyn"):
            return xae_t18b_dyn_type_expr_p(args, smap, tpset)
        elif (al_equal(s, "fn") or al_equal(s, "function")):
            return (
                (
                    (
                        xae_type_expr_p(head(tail(args)), smap, tpset)
                        if al_truthy(xae_type_expr_list_p(head(args), smap, tpset))
                        else None
                    )
                    if (xae_proper_list_len_loop(head(args), 0) >= 0)
                    else None
                )
                if al_truthy((True if al_num_eq(n, 2) else (xae_fn_eff_shape_p(nth(2, args)) if al_num_eq(n, 3) else None)))
                else None
            )
        else:
            ar = xae_lookup_tdecl_arity(raw_s, smap)
            return al_or(
                (
                    ((xae_targ_list_p(args, smap, tpset) if al_num_eq(n, ar) else None) if (ar > 0) else None)
                    if (not (ar is None))
                    else None
                ),
                lambda: xae_t15_assoc_proj_shape_p(raw_s, args, smap, tpset)
            )
    else:
        return None

# Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
# (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
def xae_targ_list_p(xs, smap, tpset) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and
        ((head(xs) is None) or
            al_truthy(xae_eff_arg_shape_p(head(xs))) or
            al_truthy(xae_eff_list_shape_p(head(xs))) or
            al_truthy(xae_type_expr_p(head(xs), smap, tpset)))):
        return xae_targ_list_p(tail(xs), smap, tpset)
    else:
        return None

# Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result.
def xae_ret_mentions_result_loop(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if (symbolp(expr) and (not (expr is None))):
            if al_equal(string_downcase(str(expr)), "result"):
                return True
            else:
                return xae_ret_mentions_result_loop(rem)
        elif pairp(expr):
            hd = head(expr)
            if (symbolp(hd) and
                (not (hd is None)) and
                al_truthy((lambda hn: (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")))(string_downcase(str(hd))))):
                return xae_ret_mentions_result_loop(rem)
            else:
                return xae_ret_mentions_result_loop(cons(hd, cons(tail(expr), rem)))
        else:
            return xae_ret_mentions_result_loop(rem)

# Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args.
def xae_ret_mentions_result_p(expr):
    return xae_ret_mentions_result_loop([expr])

# Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)).
def xae_ret_pred_head_p(p0):
    return (
        (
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
                                                                                al_equal(s, "f64<=") or
                                                                                (
                                                                                    al_equal(s, "f64>=") or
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
                                                                                                                            (al_equal(s, "numberp") or (al_equal(s, "stringp") or al_equal(s, "symbolp")))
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
                )(string_downcase(str(head(p0))))
                if (not (head(p0) is None))
                else None
            )
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction.
def xae_or_head_p(p0) -> bool:
    return (
        pairp(p0) and
        (
            symbolp(head(p0)) and
            (al_bool((not (head(p0) is None))) and al_equal(string_downcase(str(head(p0))), "or"))
        )
    )

# True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
# nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
def xae_or_members_type_p(xs, smap, tpset) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (head(xs) is None):
        return xae_or_members_type_p(tail(xs), smap, tpset)
    elif al_truthy(xae_or_head_p(head(xs))):
        return (
            xae_or_members_type_p(tail(xs), smap, tpset)
            if al_truthy(xae_or_type_expr_p(head(xs), smap, tpset))
            else None
        )
    elif al_truthy(xae_type_expr_p(head(xs), smap, tpset)):
        return xae_or_members_type_p(tail(xs), smap, tpset)
    else:
        return None

# True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
# `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
# count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
def xae_or_type_expr_p(p0, smap, tpset) -> bool:
    return (
        (
            xae_or_members_type_p(tail(p0), smap, tpset)
            if (xae_proper_list_len_loop(tail(p0), 0) >= 2)
            else None
        )
        if al_truthy(xae_or_head_p(p0))
        else None
    )

# Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
# refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
# whose refined alias base contributes its own predicates too.
def xae_split_ret_refinement(rawret, smap, tpset):
    t12 = xae_t12_ret_refine(rawret, smap, tpset)
    if (t12 is None):
        return xae_t12_ret_alias2(xae_split_ret_refinement_tp(rawret, smap, tpset), smap, tpset)
    else:
        return t12

# Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
# datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
# an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
def xae_split_ret_refinement_tp(rawret, smap, tpset):
    if (pairp(rawret) and al_num_eq(xae_proper_list_len_loop(rawret, 0), 2)):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        res_tp = al_bool(("result" in tpset))
        res_ty = (
            lambda ar:
                (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
        )(xae_lookup_tdecl_arity("result", smap))
        t0_non_atomic = (
            (
                (
                    lambda ts:
                        (
                            al_equal(ts, "values") or
                            (
                                al_equal(ts, "fn") or
                                (
                                    al_equal(ts, "function") or
                                    (al_equal(ts, "struct") or (al_equal(ts, "?") or al_equal(ts, "tuple")))
                                )
                            )
                        )
                )(string_downcase(str(t0)))
                if (not (t0 is None))
                else None
            )
            if symbolp(t0)
            else None
        )
        has_res = (xae_ret_mentions_result_p(p0) if (not al_truthy(res_tp)) else None)
        if ((not al_truthy(res_tp)) and
            (not al_truthy(res_ty)) and
            (not al_truthy(t0_non_atomic)) and
            al_eq(p0, sym("result"))):
            return cons(t0, p0)
        elif ((not pairp(p0)) or al_truthy(xae_t12_quote_type_p(p0))):
            return cons(rawret, None)
        elif (symbolp(t0) and (not (t0 is None))):
            ts = string_downcase(str(t0))
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "function") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple")):
                return cons(rawret, None)
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "map") or
                al_equal(ts, "!map") or
                al_equal(ts, "pair") or
                al_equal(ts, "future")):
                if ((al_truthy(has_res) or
                        (al_truthy(xae_ret_pred_head_p(p0)) and (not al_truthy(xae_or_type_expr_p(p0, smap, tpset))))) and
                    (not al_truthy(xae_t12_ctr_spec_p(rawret, smap, tpset)))):
                    return cons(t0, p0)
                else:
                    return cons(rawret, None)
            else:
                ar = xae_lookup_tdecl_arity(ts, smap)
                if ((not (ar is None)) and (ar > 0)):
                    if (al_num_eq(ar, 1) and (not al_truthy(has_res)) and al_truthy(xae_type_expr_p(p0, smap, tpset))):
                        return cons(rawret, None)
                    elif al_truthy(has_res):
                        return cons(t0, p0)
                    else:
                        return cons(rawret, None)
                elif al_truthy(xae_type_expr_p(rawret, smap, tpset)):
                    return cons(rawret, None)
                else:
                    return cons(t0, p0)
        else:
            return cons(t0, p0)
    else:
        return cons(rawret, None)

# Validates lowercase capability names against Alien's supported capability set.
def xae_cap_name_valid_p(low):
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
                                (
                                    al_equal(low, "jit") or
                                    (al_equal(low, "try") or (al_equal(low, "dyn") or al_equal(low, "ffi")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation.
def xae_check_one_cap(sym_2, effset):
    if (not symbolp(sym_2)):
        return xae_raise(("Unknown capability annotation: " + xae_format_sexp(sym_2)))
    else:
        raw = str(sym_2)
        if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
            return xae_raise(("Unknown capability annotation: " + raw))
        else:
            low_full = string_downcase(raw)
            low = al_sub(low_full, 1, al_len(low_full))
            if al_equal(low, "pure"):
                return xae_raise("Capability error: functions are pure by default; !pure is removed")
            elif al_truthy(xae_cap_name_valid_p(low)):
                return low
            elif (low_full in effset):
                return low_full
            else:
                return xae_raise(("Unknown capability annotation: " + raw))

# Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause.
def xae_check_cap_list_loop(xs, effset):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return xae_raise("Unknown capability annotation: invalid capability list")
    else:
        xae_check_one_cap(head(xs), effset)
        return xae_check_cap_list_loop(tail(xs), effset)

# Validates either a single capability/effect-var symbol or a list of them on a function definition.
def xae_check_cap_spec(c0, effset):
    if symbolp(c0):
        xae_check_one_cap(c0, effset)
        return True
    elif pairp(c0):
        return xae_check_cap_list_loop(c0, effset)
    else:
        return xae_raise("Unknown capability annotation: invalid capability spec")

# Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body.
def xae_split_defun_cap(rest, effset):
    if (pairp(rest) and pairp(tail(rest))):
        c0 = head(rest)
        if (al_truthy(xae_sym_bang_p(c0)) or (pairp(c0) and al_truthy(xae_sym_bang_p(head(c0))))):
            xae_check_cap_spec(c0, effset)
            return tail(rest)
        else:
            return rest
    else:
        return rest

# Tail-recursively prepends reversed list elements onto a target list.
def xae_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xae_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body.
def xae_split_contracts_loop(forms, reqs_rev, ens_rev, decs_rev):
    if (pairp(forms) and pairp(tail(forms)) and pairp(head(forms)) and symbolp(head(head(forms)))):
        hd = string_downcase(str(head(head(forms))))
        tail_2 = tail(head(forms))
        if (al_equal(hd, "requires") or al_equal(hd, "ensures") or al_equal(hd, "decreases")):
            if (not al_truthy(xae_proper_list_p(tail_2))):
                return xae_raise("Malformed expression: improper argument list")
            elif al_equal(hd, "requires"):
                return xae_split_contracts_loop(tail(forms), xae_rev_append(tail_2, reqs_rev), ens_rev, decs_rev)
            elif al_equal(hd, "ensures"):
                return xae_split_contracts_loop(tail(forms), reqs_rev, xae_rev_append(tail_2, ens_rev), decs_rev)
            else:
                return xae_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xae_rev_append(tail_2, decs_rev))
        else:
            return [reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
    else:
        return [reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]

# Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list.
def xae_rest_marker_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), "&rest")))

# Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts.
def xae_list_type_p(texpr) -> bool:
    if symbolp(texpr):
        return (al_bool((not (texpr is None))) and al_equal(string_downcase(str(texpr)), "list"))
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        return (
            al_equal(string_downcase(str(head(texpr))), "list") and
            (pairp(tail(texpr)) and al_bool((tail(tail(texpr)) is None)))
        )
    else:
        return None

# Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
# so the collected rest arguments always keep their (list T) representation.
def xae_validate_rest_type(texpr, nm, who: str, smap, tpset, effset):
    if al_truthy(xae_type_has_top_bang_p(texpr)):
        return xae_raise(("Type error: &rest parameter " + str(nm) + " in " + who + " cannot be a !unique type"))
    else:
        et = xae_validate_and_expand_type(texpr, smap, tpset, effset)
        if al_truthy(xae_list_type_p(et)):
            return et
        else:
            return xae_raise(("Type error: &rest parameter annotation must be a list type (" + str(nm) + " in " + who + ")"))

# Extracts the single binder that must close a parameter list after &rest, validating a typed
# (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
# (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
def xae_parse_rest_binder(xs, who: str, smap, tpset, effset, allow_pred):
    if ((not pairp(xs)) or (not (tail(xs) is None))):
        return xae_raise(("Invalid &rest parameter in " + who + ": &rest expects exactly one trailing parameter"))
    else:
        p = head(xs)
        if (symbolp(p) and (not (p is None)) and (not al_truthy(xae_rest_marker_p(p)))):
            return (p, None)
        elif (pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            pairp(tail(p)) and
            (tail(tail(p)) is None) and
            (not al_truthy(xae_rest_marker_p(head(p))))):
            xae_validate_rest_type(head(tail(p)), head(p), who, smap, tpset, effset)
            return (head(p), None)
        elif (al_truthy(allow_pred) and
            pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            pairp(tail(p)) and
            pairp(tail(tail(p))) and
            (tail(tail(tail(p))) is None) and
            (not al_truthy(xae_rest_marker_p(head(p))))):
            xae_validate_rest_type(head(tail(p)), head(p), who, smap, tpset, effset)
            return (head(p), nth(2, p))
        else:
            return xae_raise(("Invalid &rest parameter in " + who + ": expects symbol or (name (list T))" + (" or (name (list T) pred)" if al_truthy(allow_pred) else "")))

# Strips type annotations from parameter or field declarations while validating and expanding types in scope.
def xae_strip_param_types_loop(xs, who: str, smap: XaeSymMap, tpset: XaeStrSet, acc: XaeSymList) -> XaeSymList:
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        p = head(xs)
        if symbolp(p):
            return xae_strip_param_types_loop(tail(xs), who, smap, tpset, cons(p, acc))
        elif (pairp(p) and symbolp(head(p)) and pairp(tail(p)) and (tail(tail(p)) is None)):
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, tpset))
            return xae_strip_param_types_loop(tail(xs), who, smap, tpset, cons(head(p), acc))
        else:
            return xae_raise((who + " expects symbol or (name type), got " + xae_format_sexp(p)))
    else:
        return xae_raise((who + " expects proper list"))

# Extracts bare parameter/field symbol names from an optionally typed declaration list.
def xae_strip_param_types(xs, who: str, smap: XaeSymMap, tpset: XaeStrSet) -> XaeSymList:
    return xae_strip_param_types_loop(xs, who, smap, tpset, None)

# Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
# returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
def xae_parse_params_with_reqs_loop(xs, who, smap, tpset, effset, pacc, racc, idx: int):
    if (xs is None):
        return [reverse(pacc), reverse(racc), -1]
    elif pairp(xs):
        p = head(xs)
        if al_truthy(xae_rest_marker_p(p)):
            rnm, rpred = xae_parse_rest_binder(tail(xs), who, smap, tpset, effset, True)
            return [reverse(cons(rnm, pacc)), reverse((racc if (rpred is None) else cons(rpred, racc))), idx]
        elif symbolp(p):
            return xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(p, pacc), racc, al_wrap((idx + 1)))
        elif (pairp(p) and symbolp(head(p)) and pairp(tail(p)) and (tail(tail(p)) is None)):
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, effset))
            return xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), xae_rev_append(xae_t12_preds_for(head(tail(p)), smap, tpset, head(p)), racc), al_wrap((idx + 1)))
        elif (pairp(p) and
            symbolp(head(p)) and
            pairp(tail(p)) and
            pairp(tail(tail(p))) and
            (tail(tail(tail(p))) is None)):
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, effset))
            return xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), cons(nth(2, p), xae_rev_append(xae_t12_preds_for(head(tail(p)), smap, tpset, head(p)), racc)), al_wrap((idx + 1)))
        elif (pairp(p) and (not al_truthy(xae_proper_list_p(p)))):
            return xae_raise("Malformed expression: improper argument list")
        else:
            return xae_raise("Invalid parameter specification")
    else:
        return xae_raise("Malformed argument list")

# Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
# returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
def xae_parse_lambda_bind_params_loop(xs, who, smap, tpset, effset, seen, acc, idx: int):
    if (xs is None):
        return cons(reverse(acc), -1)
    elif pairp(xs):
        p = head(xs)
        if (al_truthy(xae_rest_marker_p(p)) and al_equal(who, "lambda")):
            rnm, _rpred = xae_parse_rest_binder(tail(xs), who, smap, tpset, effset, None)
            nm = rnm
            key = string_downcase(str(nm))
            if (key in seen):
                return xae_raise(("Duplicate parameter " + str(nm) + " in " + who))
            else:
                return cons(reverse(cons(nm, acc)), idx)
        elif (symbolp(p) and (not (p is None))):
            key = string_downcase(str(p))
            if (key in seen):
                return xae_raise(("Duplicate " + ("parameter " if al_equal(who, "lambda") else "variable ") + str(p) + " in " + who))
            else:
                return xae_parse_lambda_bind_params_loop(tail(xs), who, smap, tpset, effset, map_put(seen, key, True), cons(p, acc), al_wrap((idx + 1)))
        elif (pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            pairp(tail(p)) and
            ((tail(tail(p)) is None) or
                (al_equal(who, "lambda") and
                    pairp(tail(tail(p))) and
                    (tail(tail(tail(p))) is None) and
                    pairp(nth(2, p))))):
            nm = head(p)
            key = string_downcase(str(nm))
            if (key in seen):
                return xae_raise(("Duplicate " + ("parameter " if al_equal(who, "lambda") else "variable ") + str(nm) + " in " + who))
            else:
                xae_chk_not_values_type(xae_validate_type_nobang(head(tail(p)), smap, tpset, effset))
                return xae_parse_lambda_bind_params_loop(tail(xs), who, smap, tpset, effset, map_put(seen, key, True), cons(nm, acc), al_wrap((idx + 1)))
        else:
            return xae_raise((who + " expects symbol or (name type), got " + xae_format_sexp(p)))
    else:
        return xae_raise((who + " expects proper list"))

# Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list.
def xae_parse_lambda_params_rest(xs, who, smap, tpset, effset):
    return xae_parse_lambda_bind_params_loop(xs, who, smap, tpset, effset, {}, None, 0)

# Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list.
def xae_parse_lambda_bind_params(xs, who, smap, tpset, effset):
    return head(xae_parse_lambda_params_rest(xs, who, smap, tpset, effset))

# Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list.
def xae_parse_params_with_reqs(xs, who, smap, tpset, effset):
    return xae_parse_params_with_reqs_loop(xs, who, smap, tpset, effset, None, None, 0)

# Runtime type descriptors (mirror of the compiler's normalised types):
#   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
#   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
#   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
#   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
#   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
#   (name-sym . dtype-key-sym)  struct / data type reference
# Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
def xae_struct_pt(s: str) -> tuple[str, str]:
    return cons(string_to_symbol(s), string_to_symbol(("__dtype:" + s)))

# Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor.
def xae_norm_sym_type(s):
    if (al_equal(s, "any") or al_equal(s, "t") or al_equal(s, "nil") or al_equal(s, "_")):
        return 0
    elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return 1
    elif al_equal(s, "int"):
        return "int"
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return "num"
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return "f64"
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return "bool"
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return "str"
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return "sym"
    elif (al_equal(s, "slice") or
        al_equal(s, "strbuf") or
        al_equal(s, "f64-vec") or
        al_equal(s, "i64-vec") or
        al_equal(s, "f32-vec") or
        al_equal(s, "i32-vec") or
        al_equal(s, "u8-vec")):
        return s
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return "vec"
    elif (al_equal(s, "pvec") or
        al_equal(s, "map") or
        al_equal(s, "pid") or
        al_equal(s, "pair") or
        al_equal(s, "list") or
        al_equal(s, "future")):
        return s
    elif (al_equal(s, "fn") or al_equal(s, "function")):
        return "fn"
    else:
        return xae_struct_pt(s)

# Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
# declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
# alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
def xae_norm_sym_type_in(s: str, smap):
    if (string_to_symbol(("__nt_erased:" + s)) in smap):
        return smap.get(string_to_symbol(("__nt_erased:" + s)))
    elif ((al_equal(s, "num") or al_equal(s, "number")) and
        (not (smap.get(string_to_symbol(("__typ_decl:" + s))) is None))):
        return xae_struct_pt(s)
    else:
        return xae_norm_sym_type(s)

# Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation).
def xae_str_pfx_p(s, pfx: str) -> bool:
    return (string_eq_at(s, 0, pfx) if stringp(s) else None)

# Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding.
def xae_opt_inner_pt(pt: str) -> Any:
    in_s = al_sub(pt, 4, al_len(pt))
    if al_equal(in_s, "i64"):
        return 1
    elif ((al_len(in_s) > 7) and al_equal(al_sub(in_s, 0, 7), "struct:")):
        return xae_struct_pt(al_sub(in_s, 7, al_len(in_s)))
    else:
        return in_s

# Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs.
def xae_or_pt_p(pt) -> bool:
    return (pairp(pt) and (al_eq(head(pt), sym("or")) and pairp(tail(pt))))

# Recognizes a nullable closed-union (opt or m ...) runtime descriptor.
def xae_opt_pt_p(pt) -> bool:
    return (pairp(pt) and (al_eq(head(pt), sym("opt")) and pairp(tail(pt))))

# Recognizes either union descriptor flavour so diagnostics can print a readable expected type.
def xae_union_pt_p(pt) -> bool:
    return al_or(xae_or_pt_p(pt), lambda: xae_opt_pt_p(pt))

# Tests membership of a normalized descriptor in a member list by value equality (union deduplication).
def xae_pt_member_p(pt, xs) -> bool:
    return ((True if al_equal(pt, head(xs)) else xae_pt_member_p(pt, tail(xs))) if pairp(xs) else None)

# Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order.
# local
def xae_pt_dedup_seen(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (x in seen):
            return xae_pt_dedup_seen(tail(xs), seen, acc)
        else:
            return xae_pt_dedup_seen(tail(xs), map_put(seen, x, True), cons(x, acc))

# Seed a deduplication map from an initial reversed accumulator list.
# local
def xae_pt_seed_seen(xs, seen):
    if (xs is None):
        return seen
    else:
        return xae_pt_seed_seen(tail(xs), map_put(seen, head(xs), True))

# Deduplicates union member descriptors while preserving their declaration order.
def xae_pt_dedup(xs, acc):
    return xae_pt_dedup_seen(xs, xae_pt_seed_seen(acc, {}), acc)

# Detects a union member that imposes no runtime check, which makes the whole union unchecked.
def xae_pts_any_trivial_p(pts) -> bool:
    return (
        al_or(xae_pt_trivial_p(head(pts)), lambda: xae_pts_any_trivial_p(tail(pts)))
        if pairp(pts)
        else None
    )

# Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately.
def xae_union_add_member(nt, opt, acc):
    if al_truthy(xae_or_pt_p(nt)):
        return cons(opt, xae_rev_append(tail(nt), acc))
    elif al_truthy(xae_opt_pt_p(nt)):
        return cons(True, xae_rev_append(tail(tail(nt)), acc))
    elif (stringp(nt) and al_truthy(xae_str_pfx_p(nt, "opt:"))):
        return cons(True, cons(xae_opt_inner_pt(nt), acc))
    else:
        return cons(opt, cons(nt, acc))

# Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag.
def xae_norm_union_members(ms, tpset, smap, opt, acc):
    if (ms is None):
        return cons(opt, reverse(acc))
    else:
        m = head(ms)
        if ((m is None) or (symbolp(m) and al_equal(string_downcase(str(m)), "nil"))):
            return xae_norm_union_members(tail(ms), tpset, smap, True, acc)
        else:
            pr = xae_union_add_member(xae_norm_type(m, tpset, smap), opt, acc)
            return xae_norm_union_members(tail(ms), tpset, smap, head(pr), tail(pr))

# Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
# one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
def xae_norm_union_type(ms, tpset, smap):
    pr = xae_norm_union_members(ms, tpset, smap, None, None)
    opt = head(pr)
    mems = xae_pt_dedup(tail(pr), None)
    if (mems is None):
        return 0
    elif al_truthy(xae_pts_any_trivial_p(mems)):
        return 0
    elif (tail(mems) is None):
        if al_truthy(opt):
            return xae_norm_opt_type(head(mems))
        else:
            return head(mems)
    elif al_truthy(opt):
        return cons(sym("opt"), cons(sym("or"), mems))
    else:
        return cons(sym("or"), mems)

# Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types.
def xae_norm_opt_type(inner):
    if (al_equal(inner, 0) or al_equal(inner, "bool") or al_equal(inner, "list")):
        return inner
    elif al_equal(inner, 1):
        return "opt:i64"
    elif al_truthy(xae_str_pfx_p(inner, "opt:")):
        return inner
    elif stringp(inner):
        return ("opt:" + inner)
    elif al_truthy(xae_or_pt_p(inner)):
        return cons(sym("opt"), inner)
    elif al_truthy(xae_opt_pt_p(inner)):
        return inner
    elif pairp(inner):
        return ("opt:struct:" + str(head(inner)))
    else:
        return 0

# Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor.
def xae_norm_type(typ0, tpset, smap):
    typ = xae_expand_type(typ0, smap, tpset, {}, {})
    if (typ is None):
        return 0
    elif symbolp(typ):
        s = string_downcase(str(typ))
        if ((al_len(s) > 1) and
            (al_num_eq(al_at(s, 0), 33) or
                (al_num_eq(al_at(s, 0), 38) and
                    (string_to_symbol(("__nt_erased:" + al_sub(s, 1, al_len(s)))) in smap)))):
            return xae_norm_sym_type_in(al_sub(s, 1, al_len(s)), smap)
        elif (s in tpset):
            return 0
        else:
            return xae_norm_sym_type_in(s, smap)
    elif (pairp(typ) and symbolp(head(typ))):
        hs = xae_unbang_type_str(head(typ))
        if al_truthy(xae_t12_quote_type_p(typ)):
            return xae_t12_singleton_pt(typ)
        elif al_equal(hs, "record"):
            return xae_t15_norm_record(typ, tpset, smap)
        elif al_truthy(xae_t12_refine_p(typ, smap, tpset)):
            return xae_norm_type(head(typ), tpset, smap)
        elif al_equal(hs, "vec"):
            as_ = tail(typ)
            if (not al_num_eq(xae_proper_list_len_loop(as_, 0), 2)):
                return "vec"
            elif pairp(head(tail(as_))):
                return xae_t21_norm_vec_len("vec", head(tail(as_)))
            elif al_truthy(xae_t12_len_sym_p(head(tail(as_)))):
                return xae_t12_lenvar_pt("vec", head(tail(as_)))
            elif al_truthy(xae_vec_len_ok_p(head(tail(as_)))):
                return ("vecn:" + str(head(tail(as_))))
            else:
                return "vec"
        elif al_truthy(xae_typed_vec_head_p(hs)):
            as_ = tail(typ)
            if (not al_num_eq(xae_proper_list_len_loop(as_, 0), 1)):
                return hs
            elif pairp(head(as_)):
                return xae_t21_norm_vec_len(hs, head(as_))
            elif al_truthy(xae_t12_len_sym_p(head(as_))):
                return xae_t12_lenvar_pt(hs, head(as_))
            elif al_truthy(xae_vec_len_ok_p(head(as_))):
                return (xae_typed_vec_pfx(hs) + str(head(as_)))
            else:
                return hs
        elif (al_equal(hs, "pvec") or
            al_equal(hs, "list") or
            al_equal(hs, "map") or
            al_equal(hs, "pair") or
            al_equal(hs, "future")):
            return hs
        elif al_equal(hs, "pid"):
            return "pid"
        elif al_equal(hs, "or"):
            return xae_norm_union_type(tail(typ), tpset, smap)
        elif (al_equal(hs, "fn") or al_equal(hs, "function")):
            return "fn"
        elif al_equal(hs, "values"):
            return 0
        elif al_equal(hs, "tuple"):
            n = xae_proper_list_len_loop(tail(typ), 0)
            if (n >= 1):
                return ("tup:" + str(n))
            else:
                return 0
        elif al_equal(hs, "?"):
            return xae_norm_opt_type((xae_norm_type(head(tail(typ)), tpset, smap) if pairp(tail(typ)) else 0))
        elif (al_equal(hs, "struct") and pairp(tail(typ)) and symbolp(head(tail(typ)))):
            return xae_struct_pt(string_downcase(str(head(tail(typ)))))
        elif al_equal(hs, "dyn"):
            return xae_t18b_norm_dyn(typ, smap)
        elif (string_to_symbol(("__nt_erased:" + hs)) in smap):
            return smap.get(string_to_symbol(("__nt_erased:" + hs)))
        elif (al_truthy(xae_t21a_sym_amp_p(head(typ))) and
            (string_to_symbol(("__nt_erased:" + al_sub(hs, 1, al_len(hs)))) in smap)):
            return smap.get(string_to_symbol(("__nt_erased:" + al_sub(hs, 1, al_len(hs)))))
        else:
            return xae_struct_pt(hs)
    else:
        return 0

# Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
# (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
# `-> (values ...)` declares multiple results and keeps them (marker nil).
# Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
def xae_values_type_p(typ):
    return (pairp(typ) and (symbolp(head(typ)) and al_equal(string_downcase(str(head(typ))), "values")))

# Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values.
def xae_ret_marker(typ0, tpset, smap):
    typ = xae_expand_type(typ0, smap, tpset, {}, {})
    if al_truthy(xae_values_type_p(typ)):
        slots = tail(typ)
        if (pairp(slots) and (tail(slots) is None)):
            return "any"
        else:
            return None
    else:
        nt = xae_norm_type(typ, tpset, smap)
        if al_equal(nt, 0):
            return "any"
        else:
            return nt

# Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks.
def xae_norm_types_list(ts, tpset, smap, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xae_norm_types_list(tail(ts), tpset, smap, cons(xae_norm_type(head(ts), tpset, smap), acc))

# Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
# (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
def xae_lam_ret_marker(typ0, tpset, smap):
    typ = xae_expand_type(typ0, smap, tpset, {}, {})
    if al_truthy(xae_values_type_p(typ)):
        slots = tail(typ)
        if (not pairp(slots)):
            return None
        elif (tail(slots) is None):
            nt = xae_norm_type(head(slots), tpset, smap)
            if al_equal(nt, 0):
                return "any"
            else:
                return nt
        else:
            pts = xae_norm_types_list(slots, tpset, smap, None)
            if al_truthy(xae_list_all_p(xae_pt_trivial_p, pts)):
                return None
            else:
                return cons(sym("mv"), pts)
    else:
        nt = xae_norm_type(typ, tpset, smap)
        if al_equal(nt, 0):
            return "any"
        else:
            return nt

# Checks whether an integer fits in signed 64-bit two's-complement raw i64 range.
def xae_fix64p(v):
    return (
        numberp(v) and
        (
            al_bool((not f64p(v))) and
            (al_bool((v >= -9223372036854775808)) and al_bool((v <= 9223372036854775807)))
        )
    )

# Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow.
def xae_parse_uint_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return -1
            else:
                return xae_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return -1

# Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values.
def xae_raw_struct_kind(tag, smap):
    if symbolp(tag):
        return smap.get(string_to_symbol(("__raw_tag:" + str(tag))))
    else:
        return None

# Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation.
def xae_raw_struct_fields_ok_p(v: list[Any], i: int, nf: int, rkind: str) -> bool:
    if (i > nf):
        return True
    elif al_eq(rkind, sym("raw-i64")):
        return (
            xae_raw_struct_fields_ok_p(v, al_wrap((i + 1)), nf, rkind)
            if al_truthy(xae_fix64p(al_at(v, i)))
            else None
        )
    elif al_eq(rkind, sym("raw-f64")):
        return (xae_raw_struct_fields_ok_p(v, al_wrap((i + 1)), nf, rkind) if f64p(al_at(v, i)) else None)
    else:
        return True

# Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard.
def xae_union_ok_p(ms, v, smap) -> bool:
    return (
        al_or(xae_type_ok_p(head(ms), v, smap), lambda: xae_union_ok_p(tail(ms), v, smap))
        if pairp(ms)
        else None
    )

# Collect rendered union member names in O(N) time for `xae-union-name`.
# local
def xae_union_name_parts(ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xae_union_name_parts(tail(ms), cons(xae_type_expected_name(head(ms)), acc))

# Joins union member names with " | " so a failed union guard can name every accepted alternative.
def xae_union_name(ms, acc: str) -> str:
    joined = string_join(xae_union_name_parts(ms, None), " | ")
    if al_equal(acc, ""):
        return joined
    elif al_equal(joined, ""):
        return acc
    else:
        return (acc + " | " + joined)

# Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
# ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
def xae_type_expected_name(pt) -> str:
    if (pt is None):
        return "any"
    elif al_equal(pt, 0):
        return "any"
    elif al_equal(pt, 1):
        return "i64"
    elif al_equal(pt, "i64raw"):
        return "i64"
    elif al_truthy(xae_or_pt_p(pt)):
        return xae_union_name(tail(pt), "")
    elif al_truthy(xae_opt_pt_p(pt)):
        return ("(? (" + xae_type_expected_name(tail(pt)) + "))")
    elif pairp(pt):
        return str(head(pt))
    elif al_truthy(xae_t21_vlin_pt_p(pt)):
        return xae_t21_vlin_pt_name(pt)
    elif al_truthy(xae_str_pfx_p(pt, "vecn:")):
        return ("(vec _ " + al_sub(pt, 5, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "f64vn:")):
        return ("(f64-vec " + al_sub(pt, 6, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "i64vn:")):
        return ("(i64-vec " + al_sub(pt, 6, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "f32vn:")):
        return ("(f32-vec " + al_sub(pt, 6, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "i32vn:")):
        return ("(i32-vec " + al_sub(pt, 6, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "u8vn:")):
        return ("(u8-vec " + al_sub(pt, 5, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "opt:")):
        return ("(? " + xae_type_expected_name(xae_opt_inner_pt(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "tup:")):
        return ("(tuple " + al_sub(pt, 4, al_len(pt)) + ")")
    elif al_truthy(xae_str_pfx_p(pt, "sym:")):
        return ("'" + al_sub(pt, 4, al_len(pt)))
    elif al_truthy(xae_str_pfx_p(pt, "rec:")):
        return al_sub(pt, 4, al_len(pt))
    elif al_truthy(xae_str_pfx_p(pt, "dyn:")):
        return ("(dyn " + al_sub(pt, 4, al_len(pt)) + ")")
    elif al_truthy(xae_t12_lenvar_pt_p(pt)):
        return xae_t12_lenvar_name(pt)
    elif stringp(pt):
        return pt
    else:
        return "any"

# Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks.
def xae_type_ok_p(pt, v, smap):
    if al_truthy(xae_t21_ret_pt_p(pt)):
        return xae_t21_ret_ok_p(pt, v)
    elif al_equal(pt, 0):
        return True
    elif al_equal(pt, "any"):
        return True
    elif al_equal(pt, 1):
        return (xae_fix61p(v) if numberp(v) else None)
    elif al_equal(pt, "int"):
        return (numberp(v) and al_bool((not f64p(v))))
    elif al_equal(pt, "num"):
        return (f64p(v) or numberp(v))
    elif al_truthy(xae_or_pt_p(pt)):
        return xae_union_ok_p(tail(pt), v, smap)
    elif al_truthy(xae_opt_pt_p(pt)):
        return (True if (v is None) else xae_type_ok_p(tail(pt), v, smap))
    elif pairp(pt):
        st = smap.get(head(pt))
        if ((not (st is None)) and symbolp(head(st))):
            rk = xae_raw_struct_kind(head(st), smap)
            if (rk is None):
                return (
                    (al_bool(al_num_eq(al_len(v), al_wrap((tail(st) + 1)))) and al_eq(al_at(v, 0), head(st)))
                    if al_truthy(xae_plain_vec_p(v))
                    else None
                )
            else:
                return (
                    (
                        (
                            lambda iv:
                                (
                                    (xae_raw_struct_fields_ok_p(iv, 1, tail(st), rk) if al_eq(al_at(iv, 0), head(st)) else None)
                                    if al_num_eq(al_len(iv), al_wrap((tail(st) + 1)))
                                    else None
                                )
                        )(xae_raw_struct_inner(v))
                        if al_eq(xae_raw_struct_rkind(v), rk)
                        else None
                    )
                    if al_truthy(xae_raw_struct_p(v))
                    else None
                )
        else:
            dt = smap.get(tail(pt))
            if (dt is None):
                return True
            else:
                return (
                    (
                        (
                            lambda tg:
                                (
                                    (
                                        (al_bool((tg >= head(dt))) and al_bool((tg < al_wrap((head(dt) + tail(dt))))))
                                        if al_truthy(xae_fix61p(tg))
                                        else None
                                    )
                                    if numberp(tg)
                                    else None
                                )
                        )(al_at(v, 0))
                        if (al_len(v) >= 1)
                        else None
                    )
                    if al_truthy(xae_plain_vec_p(v))
                    else None
                )
    elif al_equal(pt, "f64"):
        return f64p(v)
    elif al_equal(pt, "str"):
        return stringp(v)
    elif al_equal(pt, "sym"):
        return symbolp(v)
    elif al_equal(pt, "bool"):
        return True
    elif al_equal(pt, "list"):
        return (al_bool((v is None)) or pairp(v))
    elif al_equal(pt, "pair"):
        return pairp(v)
    elif al_equal(pt, "fn"):
        return (al_bool((not al_truthy(xae_futurep(v)))) if al_truthy(functionp(v)) else None)
    elif al_equal(pt, "future"):
        return xae_futurep(v)
    elif al_equal(pt, "vec"):
        return xae_vecp(v)
    elif al_equal(pt, "pvec"):
        return (pvecp(v) if al_truthy(xae_plain_vec_p(v)) else None)
    elif al_equal(pt, "map"):
        return xae_mapp(v)
    elif al_equal(pt, "slice"):
        return slicep(v)
    elif al_equal(pt, "pid"):
        return pidp(v)
    elif al_equal(pt, "i64-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(pt, "f32-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(pt, "i32-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(pt, "u8-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(pt, "strbuf"):
        return strbufp(v)
    elif al_equal(pt, "f64-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(pt, "i64raw"):
        return xae_fix64p(v)
    elif al_truthy(xae_t21_vlin_pt_p(pt)):
        return xae_t21_vlin_kind_ok_p(pt, v)
    elif al_truthy(xae_str_pfx_p(pt, "vecn:")):
        n = xae_parse_uint_loop(pt, 5, al_len(pt), 0)
        return (
            (al_bool(al_num_eq(al_len(v), n)) if al_truthy(xae_plain_vec_p(v)) else None)
            if (n >= 0)
            else None
        )
    elif al_truthy(xae_str_pfx_p(pt, "f64vn:")):
        n = xae_parse_uint_loop(pt, 6, al_len(pt), 0)
        return (al_bool((n >= 0)) and (al_bool(isinstance(v, list)) and al_bool(al_num_eq(al_len(v), n))))
    elif al_truthy(xae_str_pfx_p(pt, "i64vn:")):
        n = xae_parse_uint_loop(pt, 6, al_len(pt), 0)
        return (al_bool((n >= 0)) and (al_bool(isinstance(v, list)) and al_bool(al_num_eq(al_len(v), n))))
    elif al_truthy(xae_str_pfx_p(pt, "f32vn:")):
        n = xae_parse_uint_loop(pt, 6, al_len(pt), 0)
        return (al_bool((n >= 0)) and (al_bool(isinstance(v, list)) and al_bool(al_num_eq(al_len(v), n))))
    elif al_truthy(xae_str_pfx_p(pt, "i32vn:")):
        n = xae_parse_uint_loop(pt, 6, al_len(pt), 0)
        return (al_bool((n >= 0)) and (al_bool(isinstance(v, list)) and al_bool(al_num_eq(al_len(v), n))))
    elif al_truthy(xae_str_pfx_p(pt, "u8vn:")):
        n = xae_parse_uint_loop(pt, 5, al_len(pt), 0)
        return (al_bool((n >= 0)) and (al_bool(isinstance(v, list)) and al_bool(al_num_eq(al_len(v), n))))
    elif al_truthy(xae_str_pfx_p(pt, "sym:")):
        return xae_t12_singleton_ok_p(pt, v)
    elif al_truthy(xae_str_pfx_p(pt, "rec:")):
        return xae_t15_rec_ok_p(pt, v, smap)
    elif al_truthy(xae_str_pfx_p(pt, "dyn:")):
        return xae_t18b_dyn_ok_p(pt, v, smap)
    elif al_truthy(xae_t12_lenvar_pt_p(pt)):
        return xae_type_ok_p(xae_t12_lenvar_head(pt), v, smap)
    elif (stringp(pt) and (al_len(pt) > 4) and al_equal(al_sub(pt, 0, 4), "tup:")):
        tn = xae_parse_uint_loop(pt, 4, al_len(pt), 0)
        return (
            (al_bool(al_num_eq(al_len(v), tn)) if al_truthy(xae_plain_vec_p(v)) else None)
            if (tn >= 1)
            else None
        )
    elif (stringp(pt) and (al_len(pt) > 4) and al_equal(al_sub(pt, 0, 4), "opt:")):
        if (v is None):
            return True
        else:
            in_s = al_sub(pt, 4, al_len(pt))
            if al_equal(in_s, "i64"):
                return xae_type_ok_p(1, v, smap)
            elif ((al_len(in_s) > 7) and al_equal(al_sub(in_s, 0, 7), "struct:")):
                return xae_type_ok_p(xae_struct_pt(al_sub(in_s, 7, al_len(in_s))), v, smap)
            else:
                return xae_type_ok_p(in_s, v, smap)
    else:
        return True

# Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
# names the expected and the actual type, like a union, instead of the bare "Runtime type error".
def xae_t12_named_pt_p(pt) -> bool:
    return al_or(xae_str_pfx_p(pt, "sym:"), lambda: xae_t12_lenvar_pt_p(pt))

# Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
# "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
def xae_exact_num_pt_p(pt) -> bool:
    return (
        al_equal(pt, "int") or
        (al_equal(pt, "num") or (al_equal(pt, "opt:int") or al_equal(pt, "opt:num")))
    )

# Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline.
def xae_check_ptypes(pts, vals, smap, cname):
    if ((pts is None) or (vals is None)):
        return True
    else:
        pt = head(pts)
        v = head(vals)
        if (al_eq(pt, 0) or
            (al_eq(pt, 1) and al_truthy(fixnump(v))) or
            al_truthy(xae_type_ok_p(pt, v, smap))):
            return xae_check_ptypes(tail(pts), tail(vals), smap, cname)
        elif al_equal(pt, 1):
            if (numberp(v) and (not f64p(v))):
                return xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
            else:
                return xae_raise(("Type error: expected i64, got " + xae_type_name(v)))
        elif al_equal(pt, "i64raw"):
            if (numberp(v) and (not f64p(v))):
                return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
            else:
                return xae_raise(("Type error: expected i64, got " + xae_type_name(v)))
        elif (al_truthy(xae_union_pt_p(pt)) or
            al_truthy(xae_exact_num_pt_p(pt)) or
            al_truthy(xae_t12_named_pt_p(pt))):
            return xae_raise(("Type error: expected " + xae_type_expected_name(pt) + ", got " + xae_type_name(v)))
        else:
            return xae_raise("Runtime type error")

# Checks a typed lambda's arguments: any failure raises compiled code's newline-free
# "Type error: lambda parameter <name> failed runtime type check".
def xae_check_lam_ptypes(names, pts, vals, smap):
    if ((pts is None) or (vals is None) or (not pairp(names))):
        return True
    elif al_truthy(xae_type_ok_p(head(pts), head(vals), smap)):
        return xae_check_lam_ptypes(tail(names), tail(pts), tail(vals), smap)
    else:
        return xae_raise_nonl(("Type error: lambda parameter " + str(head(names)) + " failed runtime type check"))

# Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
# with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
def xae_check_ret_values_arity(typ, smap, tpset):
    x = xae_expand_type(typ, smap, tpset, {}, {})
    if (al_truthy(xae_values_type_p(x)) and (xae_proper_list_len_loop(tail(x), 0) > 8)):
        return xae_raise("values: more than 8 return values not supported")
    else:
        return True

# Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs.
def xae_mv_pt_p(pt) -> bool:
    return (pairp(pt) and (al_eq(head(pt), sym("mv")) and pairp(tail(pt))))

# Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail.
def xae_lam_pt_p(pt) -> bool:
    return (pairp(pt) and al_eq(head(pt), xae_lam_ret_tag))

# Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity.
def xae_check_mv_slots(pts, mvals, idx: int, smap, acc):
    if (pts is None):
        return reverse(acc)
    else:
        v = (head(mvals) if pairp(mvals) else None)
        rest = (tail(mvals) if pairp(mvals) else None)
        if al_truthy(xae_type_ok_p(head(pts), v, smap)):
            return xae_check_mv_slots(tail(pts), rest, al_wrap((idx + 1)), smap, cons(v, acc))
        else:
            return xae_raise_nonl(("Type error: lambda return slot " + str(idx) + " failed runtime type check"))

# Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker.
def xae_check_rets(pend, v, smap, cname):
    if (pend is None):
        return v
    else:
        pt = head(pend)
        if al_truthy(xae_mv_pt_p(pt)):
            mvals = (tail(v) if al_truthy(xae_mvp(v)) else [v])
            trunc = xae_check_mv_slots(tail(pt), mvals, 0, smap, None)
            nv = (head(trunc) if (tail(trunc) is None) else cons(xae_mv_sentinel, trunc))
            return xae_check_rets(tail(pend), nv, smap, cname)
        elif al_truthy(xae_lam_pt_p(pt)):
            sv = xae_single(v)
            if al_truthy(xae_type_ok_p(tail(pt), sv, smap)):
                return xae_check_rets(tail(pend), sv, smap, cname)
            else:
                return xae_raise_nonl("Type error: lambda return failed runtime type check")
        else:
            sv = xae_single(v)
            if al_truthy(xae_type_ok_p(pt, sv, smap)):
                return xae_check_rets(tail(pend), sv, smap, cname)
            elif (al_equal(pt, 1) or al_equal(pt, "opt:i64")):
                if (numberp(sv) and (not f64p(sv))):
                    return xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
                else:
                    return xae_raise(("Type error: expected i64, got " + xae_type_name(sv)))
            elif al_equal(pt, "i64raw"):
                if (numberp(sv) and (not f64p(sv))):
                    return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
                else:
                    return xae_raise(("Type error: expected i64, got " + xae_type_name(sv)))
            elif (al_truthy(xae_union_pt_p(pt)) or
                al_truthy(xae_exact_num_pt_p(pt)) or
                al_truthy(xae_t12_named_pt_p(pt))):
                return xae_raise(("Type error: expected " + xae_type_expected_name(pt) + ", got " + xae_type_name(sv)))
            else:
                return xae_raise("Runtime type error")

# Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check.
def xae_pt_trivial_p(pt) -> bool:
    return (al_bool((pt is None)) or (al_equal(pt, 0) or al_equal(pt, "bool")))

# Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup.
def xae_pt_remove(pt, xs: list[Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(pt, head(xs)):
        return xae_pt_remove(pt, tail(xs), acc)
    else:
        return xae_pt_remove(pt, tail(xs), cons(head(xs), acc))

# Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
# moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_seq_rt_d(body, lenv, cgenv, rt, cname, d: int):
    cur = al_at(cgenv, 10)
    if ((not (cur is None)) and al_num_eq(head(cur), d)):
        ps = tail(cur)
        g1 = (
            cgenv
            if (pairp(ps) and (al_eq(rt, head(ps)) or al_equal(rt, head(ps))))
            else xae_genv_with_chk(cgenv, cons(d, cons(rt, xae_pt_remove(rt, ps, None))))
        )
        if (pairp(body) and (tail(body) is None)):
            return xae_eval_raw_d(head(body), lenv, g1, d)
        else:
            return xae_eval_seq_d(body, lenv, g1, d)
    elif al_truthy(xae_depth_limit_m(d, cgenv)):
        return xae_raise("Maximum recursion depth exceeded")
    else:
        nd = al_wrap((d + 1))
        g1 = xae_genv_with_chk(cgenv, cons(nd, [rt]))
        res, ng = (
    xae_eval_raw_d(head(body), lenv, g1, nd)
    if (pairp(body) and (tail(body) is None))
    else xae_eval_seq_d(body, lenv, g1, nd)
)
        pend_pair = al_at(ng, 10)
        pend = (tail(pend_pair) if (pairp(pend_pair) and al_num_eq(head(pend_pair), nd)) else [rt])
        ng1 = (cgenv if al_eq(ng, g1) else xae_genv_with_chk(ng, cur))
        res1 = (
            res
            if (pairp(pend) and (tail(pend) is None) and al_eq(head(pend), 1) and al_truthy(fixnump(res)))
            else xae_check_rets(pend, res, al_at(ng1, 5), cname)
        )
        return (res1, ng1)

# Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
# gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
# the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
# programs that compile and run. The annotation is still expanded so an invalid one is rejected.
def xae_norm_rest_ptype(rp, tpset, smap):
    if (pairp(rp) and pairp(tail(rp))):
        _et = xae_expand_type(head(tail(rp)), smap, tpset, {}, {})
        return "list"
    else:
        return 0

# Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
# annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
def xae_params_ptypes(xs, tpset, smap):
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_rest_marker_p(head(xs))):
        if pairp(tail(xs)):
            return [xae_norm_rest_ptype(head(tail(xs)), tpset, smap)]
        else:
            return None
    else:
        return cons(
            (
                xae_norm_type(head(tail(head(xs))), tpset, smap)
                if (pairp(head(xs)) and pairp(tail(head(xs))))
                else 0
            ),
            xae_params_ptypes(tail(xs), tpset, smap)
        )

# Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped.
def xae_all_trivial_p(pts: list[Any]) -> bool:
    return xae_list_all_p((lambda pt: al_equal(pt, 0)), pts)

# Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names.
def xae_field_texpr_p(texpr, tpset, smap):
    if al_truthy(xae_known_type_sym_p(texpr)):
        return True
    elif al_truthy(xae_sym_bang_p(texpr)):
        xae_check_bang_type(texpr)
        return True
    elif symbolp(texpr):
        low = string_downcase(str(texpr))
        return (
            al_bool((string_find(low, "/", 0) >= 0)) or
            (
                al_bool((low in tpset)) or
                (
                    al_bool((not (smap.get(texpr) is None))) or
                    (
                        al_bool((not (smap.get(string_to_symbol(low)) is None))) or
                        al_bool((not (smap.get(string_to_symbol(("__typ_decl:" + low))) is None)))
                    )
                )
            )
        )
    elif (pairp(texpr) and (xae_proper_list_len_loop(texpr, 0) >= 0) and symbolp(head(texpr))):
        return True
    else:
        return None

# Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
# excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
def xae_promotable_builtin_p(sp) -> bool:
    return (
        (
            lambda s:
                (
                    al_bool((not al_equal(s, "t"))) and
                    (al_bool((not al_equal(s, "nil"))) and al_bool((not al_equal(s, "_"))))
                )
        )(string_downcase(str(sp)))
        if al_truthy(xae_atomic_type_sym_p(sp))
        else None
    )

# Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
# type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
# preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
def xae_rewrite_fields_type_promote(fields, smap, tpset, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xae_rev_onto(acc, fields)
    else:
        sp = head(fields)
        bare = (symbolp(sp) and (al_bool((not (sp is None))) and al_bool((not al_eq(sp, True)))))
        if (bare is None):
            return xae_rewrite_fields_type_promote(tail(fields), smap, tpset, cons(sp, acc))
        else:
            fnm = string_downcase(str(sp))
            ar = xae_lookup_tdecl_arity(fnm, smap)
            prom = (al_bool(al_num_eq(ar, 0)) if (not (ar is None)) else (True if ((fnm in tpset) and (al_len(fnm) > 0) and (not al_num_eq(al_at(fnm, 0), 33))) else xae_promotable_builtin_p(sp)))
            return xae_rewrite_fields_type_promote(tail(fields), smap, tpset, cons(([string_to_symbol(fnm), sp] if al_truthy(prom) else sp), acc))

# Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails.
def xae_promote_data_variants(vs, smap, tpset, acc):
    if (vs is None):
        return reverse(acc)
    elif (not pairp(vs)):
        return xae_rev_onto(acc, vs)
    elif pairp(head(vs)):
        return xae_promote_data_variants(tail(vs), smap, tpset, cons(cons(head(head(vs)), xae_rewrite_fields_type_promote(tail(head(vs)), smap, tpset, None)), acc))
    else:
        return xae_promote_data_variants(tail(vs), smap, tpset, cons(head(vs), acc))

# Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
# auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
def xae_defstruct_raw_fields(r2, tpset, smap):
    raw = (r2 if (not pairp(r2)) else (xae_t21a_unwrap_carrier_r2(r2) if al_truthy(xae_t21a_carrier_r2_p(r2)) else ((
        lambda f0:
            (None if (f0 is None) else ([f0] if (symbolp(head(f0)) and
                pairp(tail(f0)) and
                (tail(tail(f0)) is None) and
                al_truthy(xae_field_texpr_p(head(tail(f0)), tpset, smap))) else f0))
    )(head(r2)) if ((tail(r2) is None) and ((head(r2) is None) or pairp(head(r2)))) else r2)))
    return xae_rewrite_fields_type_promote(raw, smap, tpset, None)

# Extracts normalized runtime type descriptors for each declared struct or ADT variant field.
def xae_field_pts(raw_fields, tpset, smap):
    if pairp(raw_fields):
        return cons(
            (
                xae_norm_type(head(tail(head(raw_fields))), tpset, smap)
                if (pairp(head(raw_fields)) and pairp(tail(head(raw_fields))))
                else 0
            ),
            xae_field_pts(tail(raw_fields), tpset, smap)
        )
    else:
        return None

# Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT.
def xae_all_i64_pts_p(pts: list[Any]) -> bool:
    return xae_list_all_p((lambda pt: al_equal(pt, 1)), pts)

# Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p.
def xae_all_f64_pts_p(pts: list[Any]) -> bool:
    return xae_list_all_p((lambda pt: al_equal(pt, "f64")), pts)

# Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters.
def xae_raw_i64_pts(pts: list[Any]) -> XaeStrList:
    return xae_list_map_acc((lambda _p: "i64raw"), pts, None)

# Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks.
def xae_opt_pts(pts: list[Any]) -> list[Any]:
    if al_truthy(xae_all_trivial_p(pts)):
        return None
    else:
        return pts

# Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items.
def xae_collect_sym_strs(xs, acc: XaeStrList) -> XaeStrList:
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xae_collect_sym_strs(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return xae_collect_sym_strs(tail(xs), acc)

# Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope.
def xae_filter_val_tparams(tps: XaeStrList, acc: XaeStrList) -> XaeStrList:
    if (tps is None):
        return reverse(acc)
    else:
        return xae_filter_val_tparams(tail(tps), (acc if al_truthy(xae_tparam_is_eff_p(head(tps))) else cons(head(tps), acc)))

# Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope).
def xae_smap_add_all_tparams(smap: XaeSymMap, tps: XaeStrList) -> XaeSymMap:
    vtps = xae_filter_val_tparams(tps, None)
    if (vtps is None):
        return smap
    else:
        cur = al_map_get_or(smap, sym("__all_tparams"), {})
        return map_put(smap, sym("__all_tparams"), xae_tparam_set(vtps, cur))

# The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
# (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
# declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
# stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
def xae_implicit_tpset(smap: XaeSymMap) -> XaeStrSet:
    all = al_map_get_or(smap, sym("__all_tparams"), {})
    return xae_implicit_tpset_loop(map_keys(all), smap, all)

# Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`.
def xae_implicit_tpset_loop(ks, smap: XaeSymMap, acc: XaeStrSet) -> XaeStrSet:
    if (ks is None):
        return acc
    elif al_equal(smap.get(string_to_symbol(("__typ_decl:" + head(ks)))), 0):
        return xae_implicit_tpset_loop(tail(ks), smap, map_put(map_del(acc, head(ks)), xae_lr_key(head(ks)), True))
    else:
        return xae_implicit_tpset_loop(tail(ks), smap, acc)

# `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
# (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
def xae_lr_key(nm: str) -> str:
    return (" lr:" + nm)

# True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
# parameter, including one a declared nullary type shadows in type-name positions.
def xae_lr_tp_p(tpset, nm: str) -> bool:
    return (al_bool((nm in tpset)) or al_bool((xae_lr_key(nm) in tpset)))

# Builds a lookup set map from a list of keys to erase generic type parameters during normalization.
def xae_tparam_set[K](tps: list[K], acc: dict[K, bool]) -> dict[K, bool]:
    if (tps is None):
        return acc
    else:
        return xae_tparam_set(tail(tps), map_put(acc, head(tps), True))

# Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
# `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
# containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
def xae_chk_reserved_name(nm: str) -> bool:
    low = string_downcase(str(nm))
    if (string_find(low, "__xat_", 0) >= 0):
        return xae_raise(("Trait error: forbidden internal compiler name " + low + ": the __xat_ prefix is reserved for trait lowering"))
    else:
        __xar_case_k = string_to_symbol(low)
        if al_equal(__xar_case_k, sym("xa-pvec-ok-p")) or al_equal(__xar_case_k, sym("xa-pvec-len")) or al_equal(__xar_case_k, sym("xa-pvec-ref")) or al_equal(__xar_case_k, sym("xa-std-parse-lisp-try")):
            return xae_raise(("Reserved internal name: " + str(nm)))
        else:
            return True

# Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
# `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
# `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
def xae_defstruct_fields_loop(nstr, fields, idx, genv, pts, cpts, rawi64, fupds, tsc):
    if (fields is None):
        return genv
    else:
        fstr = str(head(fields))
        accsym = string_to_symbol((nstr + "-" + fstr))
        updsym = string_to_symbol((nstr + "-with-" + fstr))
        _ra = xae_chk_reserved_name(accsym)
        _ru = xae_chk_reserved_name(updsym)
        stpt = xae_struct_pt(nstr)
        g1 = xae_env_define_global(
            accsym,
            xae_make_clo_t(
                [sym("v")],
                [[sym("__xae_b_vec-ref"), sym("v"), idx]],
                None,
                genv,
                str(accsym),
                None,
                None,
                None,
                [stpt],
                ("i64raw" if al_truthy(rawi64) else head(pts))
            ),
            genv
        )
        g2 = xae_env_define_global(
            updsym,
            xae_make_clo_t(
                [sym("__xa_sv"), sym("__xa_snv")],
                [[sym("__xae_b_vec-set"), sym("__xa_sv"), idx, sym("__xa_snv")]],
                tsc,
                g1,
                str(updsym),
                (head(fupds) if pairp(fupds) else None),
                None,
                None,
                [stpt, head(cpts)],
                None
            ),
            g1
        )
        return xae_defstruct_fields_loop(nstr, tail(fields), al_wrap((idx + 1)), g2, tail(pts), tail(cpts), rawi64, (tail(fupds) if pairp(fupds) else None), tsc)

# Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
# symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
def xae_validate_fields(fields, pfx: str, ctx: str, seen: XaeStrSet) -> bool:
    if (fields is None):
        return True
    elif (not pairp(fields)):
        return xae_raise((pfx + ": malformed field list in " + ctx))
    else:
        sp = head(fields)
        if (not (symbolp(sp) or
            (pairp(sp) and symbolp(head(sp)) and pairp(tail(sp)) and (tail(tail(sp)) is None)))):
            return xae_raise((pfx + ": invalid field specification in " + ctx))
        else:
            fnm = string_downcase(str((head(sp) if pairp(sp) else sp)))
            if (fnm in seen):
                return xae_raise((pfx + ": duplicate field name " + fnm + " in " + ctx))
            else:
                return xae_validate_fields(tail(fields), pfx, ctx, map_put(seen, fnm, True))

# Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
# struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
def xae_chk_struct_redecl(nstr: str, smap) -> bool:
    if (not (smap.get(string_to_symbol(("__dtype:" + nstr))) is None)):
        return xae_raise(("Struct error: type " + nstr + " conflicts with existing data type"))
    elif (not (smap.get(string_to_symbol(("__stype:" + nstr))) is None)):
        return xae_raise(("Struct error: duplicate struct type " + nstr))
    else:
        return True

# Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters.
def xae_eval_defstruct(args, genv):
    if (not pairp(args)):
        return xae_raise("defstruct requires struct name")
    elif al_truthy(xae_t21a_carrier_args_p(args)):
        return xae_t21a_eval_newtype(args, genv)
    else:
        hinfo = xae_parse_type_hdr(head(args), "Struct error")
        nstr = al_at(hinfo, 0)
        _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv))
        _pchk = (
            True
            if al_truthy(xae_proper_list_p(args))
            else xae_raise("Struct error: malformed struct form")
        )
        ntparams = al_at(hinfo, 1)
        tparams = al_at(hinfo, 2)
        tpset = xae_tparam_set(tparams, {})
        sname = string_to_symbol(nstr)
        smap = xae_genv_structs(genv)
        smap0 = xae_smap_add_all_tparams(map_put(map_put(smap, string_to_symbol(("__typ_decl:" + nstr)), ntparams), string_to_symbol(("__typ_params:" + nstr)), tparams), tparams)
        r2 = tail(args)
        raw_fields = xae_defstruct_raw_fields(r2, tpset, smap0)
        _fchk = xae_validate_fields(raw_fields, "Struct error", nstr, {})
        fields = xae_strip_param_types(raw_fields, "defstruct", smap0, tpset)
        nf = xae_proper_list_len_loop(fields, 0)
        pts = xae_field_pts(raw_fields, tpset, smap0)
        freqs = xae_t12_field_reqs(raw_fields, fields, smap0, tpset)
        fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset)
        rawi64 = (
            ((xae_all_i64_pts_p(pts) if (nf <= 6) else None) if (nf >= 1) else None)
            if al_num_eq(ntparams, 0)
            else None
        )
        rawf64 = (
            ((xae_all_f64_pts_p(pts) if (nf <= 6) else None) if (nf >= 1) else None)
            if al_num_eq(ntparams, 0)
            else None
        )
        cpts = (xae_raw_i64_pts(pts) if al_truthy(rawi64) else pts)
        tag = string_to_symbol(("__struct_" + nstr))
        raw_kind = (sym("raw-i64") if al_truthy(rawi64) else (sym("raw-f64") if al_truthy(rawf64) else None))
        mp = xae_split_mod_prefix(nstr)
        mksym = string_to_symbol((head(mp) + "make-" + tail(mp)))
        predsym = string_to_symbol((nstr + "-p"))
        _rm = xae_chk_reserved_name(mksym)
        _rp = xae_chk_reserved_name(predsym)
        smap1a = map_put(map_put(map_put(smap0, sname, cons(tag, nf)), string_to_symbol(("__raw_tag:" + str(tag))), raw_kind), string_to_symbol(("__stype:" + nstr)), True)
        smap1 = (
            smap1a
            if al_num_eq(ntparams, 0)
            else xae_evar_register(
                map_put(smap1a, string_to_symbol(("__gslots:" + nstr)), [sym("struct"), xae_gslot_descs(raw_fields, tparams, None)]),
                nstr,
                tparams,
                xae_field_types(raw_fields, None)
            )
        )
        g1 = (
            lambda g0:
                (g0 if (raw_kind is None) else map_put(g0, 17, None))
        )(xae_genv_with_structs(genv, smap1))
        g2 = xae_env_define_global(
            mksym,
            (
                xae_make_clo_t(
                    fields,
                    [cons(sym("__xae_b_vec"), cons([sym("quote"), tag], fields))],
                    xae_t12_tscope(tpset),
                    g1,
                    str(mksym),
                    freqs,
                    None,
                    None,
                    xae_opt_pts(cpts),
                    None
                )
                if (raw_kind is None)
                else xae_make_raw_ctor(fields, tag, raw_kind, xae_opt_pts(cpts), g1, str(mksym), freqs)
            ),
            g1
        )
        g3 = xae_env_define_global(
            predsym,
            xae_make_clo(
                [sym("v")],
                [
                    ([sym("__xae_b_raw-f64-struct-p"), sym("v"), nf, [sym("quote"), tag]] if al_eq(raw_kind, sym("raw-f64")) else ([sym("__xae_b_raw-i64-struct-p"), sym("v"), nf, [sym("quote"), tag]] if al_eq(raw_kind, sym("raw-i64")) else [
                        sym("and"),
                        [sym("__xae_b_plain-vec-p"), sym("v")],
                        [
                            sym("and"),
                            [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                            [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0], [sym("quote"), tag]]
                        ]
                    ]))
                ],
                None,
                g2,
                str(predsym)
            ),
            g2
        )
        g4 = xae_defstruct_fields_loop(nstr, fields, 1, g3, pts, cpts, rawi64, fupds, xae_t12_tscope(tpset))
        return (sname, g4)

# Index of a string in a list of strings, or -1.
def xae_str_index(s: str, xs, i: int) -> int:
    if (not pairp(xs)):
        return -1
    elif al_equal(head(xs), s):
        return i
    else:
        return xae_str_index(s, tail(xs), al_wrap((i + 1)))

# Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
# bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
# (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
# holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
def xae_gslot_desc(texpr, tparams):
    if (symbolp(texpr) and (not (texpr is None))):
        return xae_str_index(string_downcase(str(texpr)), tparams, 0)
    elif (pairp(texpr) and
        al_truthy(xae_proper_list_p(texpr)) and
        symbolp(head(texpr)) and
        (not (head(texpr) is None))):
        h = xae_unbang_type_str(head(texpr))
        as_ = tail(texpr)
        if ((al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec")) and pairp(as_)):
            return xae_gslot_wrap(string_to_symbol(h), xae_gslot_desc(head(as_), tparams))
        elif (al_equal(h, "map") and pairp(as_) and pairp(tail(as_))):
            return xae_gslot_wrap(sym("map"), xae_gslot_desc(head(tail(as_)), tparams))
        elif (al_equal(h, "?") and pairp(as_)):
            return xae_gslot_wrap(sym("opt"), xae_gslot_desc(head(as_), tparams))
        elif (al_equal(h, "pair") and pairp(as_) and pairp(tail(as_))):
            d1 = xae_gslot_desc(head(as_), tparams)
            d2 = xae_gslot_desc(head(tail(as_)), tparams)
            if (al_equal(d1, -1) and al_equal(d2, -1)):
                return -1
            else:
                return cons(sym("pair"), cons(d1, d2))
        elif al_equal(h, "tuple"):
            ds = xae_gslot_descs_of(as_, tparams, None)
            if al_truthy(xae_list_all_p((lambda d: al_equal(d, -1)), ds)):
                return -1
            else:
                return cons(sym("tup"), ds)
        else:
            return -1
    else:
        return -1

# Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained.
def xae_gslot_wrap(kind: str, d):
    if al_equal(d, -1):
        return -1
    else:
        return cons(kind, d)

# Descriptors of a list of type expressions.
def xae_gslot_descs_of(ts, tparams, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_gslot_descs_of(tail(ts), tparams, cons(xae_gslot_desc(head(ts), tparams), acc))

# Slot descriptors of every declared field in order (an untyped field gets -1).
def xae_gslot_descs(fields, tparams, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        return xae_gslot_descs(tail(fields), tparams, cons(
            (
                xae_gslot_desc(head(tail(head(fields))), tparams)
                if (pairp(head(fields)) and pairp(tail(head(fields))))
                else -1
            ),
            acc
        ))

# Per-variant slot descriptors of a generic data declaration, in variant (tag) order.
def xae_gslot_variants(vs, tparams, acc):
    if (not pairp(vs)):
        return reverse(acc)
    else:
        return xae_gslot_variants(tail(vs), tparams, cons((xae_gslot_descs(tail(head(vs)), tparams, None) if pairp(head(vs)) else None), acc))

# Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base.
def xae_data_hash_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xae_data_hash_loop(s, al_wrap((i + 1)), n, (((acc * 31) + al_at(s, i)) % 100000))

# Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
# probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
def xae_data_alloc_base_loop(h, cnt, smap):
    if (cnt >= 100000):
        return xae_raise("Data error: exhausted ADT tag space")
    else:
        base = (1000 + (h * 64))
        if (smap.get(string_to_symbol(("__data_base:" + str(base)))) is None):
            return base
        else:
            return xae_data_alloc_base_loop(((h + 1) % 100000), al_wrap((cnt + 1)), smap)

# Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
# order against the data types already evaluated in `smap`.
def xae_data_base_tag(tlow, smap):
    return xae_data_alloc_base_loop(xae_data_hash_loop(tlow, 0, al_len(tlow), 7), 0, smap)

# Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope.
def xae_data_fields_loop(vlow, fields, idx, nf, vtag, genv, pts, tpt):
    if (fields is None):
        return genv
    else:
        fstr = string_downcase(str(head(fields)))
        accsym = string_to_symbol((vlow + "-" + fstr))
        _ra = xae_chk_reserved_name(accsym)
        chk = [
            sym("and"),
            [sym("__xae_b_vecp"), sym("v")],
            [
                sym("and"),
                [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0], vtag]
            ]
        ]
        body = [
            sym("if"),
            chk,
            [sym("__xae_b_vec-ref"), sym("v"), idx],
            [sym("__xa_b_error"), ("ADT accessor tag mismatch: " + vlow + "-" + fstr)]
        ]
        g1 = xae_env_define_global(
            accsym,
            xae_make_clo_t([sym("v")], [body], None, genv, str(accsym), None, None, None, [tpt], head(pts)),
            genv
        )
        return xae_data_fields_loop(vlow, tail(fields), al_wrap((idx + 1)), nf, vtag, g1, tail(pts), tpt)

# Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
# spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
def xae_data_precheck_loop(tstr: str, variants, k: int) -> bool:
    if (variants is None):
        return True
    elif (not pairp(variants)):
        return xae_raise(("Data error: malformed data declaration in " + tstr))
    elif (k >= 64):
        return xae_raise(("Data error: too many variants (max 64) in " + tstr))
    else:
        v = head(variants)
        if (not (symbolp(v) or (pairp(v) and al_truthy(xae_proper_list_p(v)) and symbolp(head(v))))):
            return xae_raise(("Data error: invalid variant spec in " + tstr))
        else:
            vlow = string_downcase(str((v if symbolp(v) else head(v))))
            if (al_equal(vlow, "nil") or
                al_equal(vlow, "t") or
                al_equal(vlow, "_") or
                al_equal(vlow, "record") or
                al_equal(vlow, ":")):
                return xae_raise(("Data error: reserved variant name " + vlow))
            else:
                xae_validate_fields((tail(v) if pairp(v) else None), "Data error", (tstr + "/" + vlow), {})
                return xae_data_precheck_loop(tstr, tail(variants), al_wrap((k + 1)))

# Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv.
def xae_data_validate_loop(tstr, variants, k, smap, seen, acc, tpset):
    if (variants is None):
        return reverse(acc)
    elif (not pairp(variants)):
        return xae_raise("data: malformed variant list")
    elif (k >= 64):
        return xae_raise(("Data error: too many variants (max 64) in " + tstr))
    else:
        v = head(variants)
        if (not (symbolp(v) or (pairp(v) and symbolp(head(v))))):
            return xae_raise(("data: malformed variant " + xae_format_sexp(v)))
        else:
            vsym_raw = (v if symbolp(v) else head(v))
            vlow = string_downcase(str(vsym_raw))
            vsym = string_to_symbol(vlow)
            if ((vlow in seen) or (not (smap.get(string_to_symbol(("__dvar:" + vlow))) is None))):
                return xae_raise(("Data error: duplicate variant name " + vlow))
            else:
                raw_fields = (tail(v) if pairp(v) else None)
                fields = xae_strip_param_types(raw_fields, "data", smap, tpset)
                return xae_data_validate_loop(tstr, tail(variants), al_wrap((k + 1)), smap, map_put(seen, vlow, True), cons(
                    [
                        vsym,
                        fields,
                        xae_field_pts(raw_fields, tpset, smap),
                        xae_t12_field_reqs(raw_fields, fields, smap, tpset)
                    ],
                    acc
                ), tpset)

# Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
# is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
def xae_data_commit_loop(vspecs, base_tag, k, genv, arities_rev, tpt, tsc):
    if (vspecs is None):
        return (reverse(arities_rev), genv)
    else:
        spec = head(vspecs)
        vsym_raw = al_at(spec, 0)
        vlow = string_downcase(str(vsym_raw))
        vsym = string_to_symbol(vlow)
        fields = al_at(spec, 1)
        fpts = al_at(spec, 2)
        nf = xae_proper_list_len_loop(fields, 0)
        vtag = (base_tag + k)
        vpredsym = string_to_symbol((vlow + "-p"))
        _rv = xae_chk_reserved_name(vsym)
        _rp = xae_chk_reserved_name(vpredsym)
        g1 = xae_genv_with_structs(
            genv,
            map_put(map_put(xae_genv_structs(genv), string_to_symbol(("__dvar:" + vlow)), cons(vtag, nf)), string_to_symbol(("__dvar_dt:" + vlow)), head(tpt))
        )
        ctor_body = ([vtag] if al_num_eq(nf, 0) else cons(sym("__xae_b_vec"), cons(vtag, fields)))
        g2 = xae_env_define_global(
            vsym,
            xae_make_clo_t(
                fields,
                [ctor_body],
                tsc,
                g1,
                vlow,
                al_at(spec, 3),
                None,
                None,
                xae_opt_pts(fpts),
                None
            ),
            g1
        )
        g3 = xae_env_define_global(
            vpredsym,
            xae_make_clo(
                [sym("v")],
                [
                    [
                        sym("and"),
                        [sym("__xae_b_vecp"), sym("v")],
                        [
                            sym("and"),
                            [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                            [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0], vtag]
                        ]
                    ]
                ],
                None,
                g2,
                str(vpredsym)
            ),
            g2
        )
        g4 = xae_data_fields_loop(vlow, fields, 1, nf, vtag, g3, fpts, tpt)
        return xae_data_commit_loop(tail(vspecs), base_tag, al_wrap((k + 1)), g4, cons(nf, arities_rev), tpt, tsc)

# Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
# predicate plus all variants.
def xae_eval_data(args, genv):
    if (not pairp(args)):
        return xae_raise("data requires type name")
    else:
        hinfo = xae_parse_type_hdr(head(args), "Data error")
        tlow = al_at(hinfo, 0)
        ntparams = al_at(hinfo, 1)
        tname = string_to_symbol(tlow)
        smap = xae_genv_structs(genv)
        base_tag = xae_data_base_tag(tlow, smap)
        bkey = string_to_symbol(("__data_base:" + str(base_tag)))
        bhit = smap.get(string_to_symbol(("__dtype:" + tlow)))
        if (not (bhit is None)):
            return xae_raise(("Data error: duplicate data type " + tlow))
        else:
            _sclash = (
                True
                if (smap.get(string_to_symbol(("__stype:" + tlow))) is None)
                else xae_raise(("Data error: type " + tlow + " conflicts with existing struct type"))
            )
            tpredsym = string_to_symbol((tlow + "-p"))
            _rtp = xae_chk_reserved_name(tpredsym)
            smap0 = xae_smap_add_all_tparams(map_put(map_put(smap, string_to_symbol(("__typ_decl:" + tlow)), ntparams), string_to_symbol(("__typ_params:" + tlow)), al_at(hinfo, 2)), al_at(hinfo, 2))
            tpset = xae_tparam_set(al_at(hinfo, 2), {})
            _vchk = xae_data_precheck_loop(tlow, tail(args), 0)
            pvars = xae_promote_data_variants(tail(args), smap0, tpset, None)
            vspecs = xae_data_validate_loop(tlow, pvars, 0, smap0, {}, None, tpset)
            smapd = map_put(map_put(smap0, bkey, tlow), string_to_symbol(("__dtype:" + tlow)), cons(base_tag, xae_proper_list_len_loop(vspecs, 0)))
            g1 = xae_genv_with_structs(
                genv,
                (
                    smapd
                    if al_num_eq(ntparams, 0)
                    else xae_evar_register(
                        map_put(smapd, string_to_symbol(("__gslots:" + tlow)), [sym("data"), xae_gslot_variants(pvars, al_at(hinfo, 2), None)]),
                        tlow,
                        al_at(hinfo, 2),
                        xae_variant_field_types(pvars, None)
                    )
                )
            )
            arities, g2 = xae_data_commit_loop(vspecs, base_tag, 0, g1, None, xae_struct_pt(tlow), xae_t12_tscope(xae_tparam_set(al_at(hinfo, 2), {})))
            nv = xae_proper_list_len_loop(arities, 0)
            g3 = (
                xae_env_define_global(tpredsym, xae_make_clo([sym("v")], [None], None, g2, str(tpredsym)), g2)
                if al_num_eq(nv, 0)
                else xae_env_define_global(
                    tpredsym,
                    xae_make_clo(
                        [sym("v")],
                        [
                            [
                                sym("and"),
                                [sym("__xae_b_vecp"), sym("v")],
                                [
                                    sym("and"),
                                    [sym("__xae_b_fx>="), [sym("__xae_b_vec-len"), sym("v")], 1],
                                    [
                                        sym("let"),
                                        [[sym("tg"), [sym("__xae_b_vec-ref"), sym("v"), 0]]],
                                        [
                                            sym("and"),
                                            [sym("__xae_b_numberp"), sym("tg")],
                                            [
                                                sym("and"),
                                                [sym("__xae_b_>="), sym("tg"), base_tag],
                                                [sym("__xae_b_<"), sym("tg"), al_wrap((base_tag + nv))]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        None,
                        g2,
                        str(tpredsym)
                    ),
                    g2
                )
            )
            return (tname, g3)

# Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation.
def xae_eval_type(args, genv):
    if (not al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
        return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
    else:
        hinfo = xae_parse_type_alias_hdr(head(args))
        aname = al_at(hinfo, 0)
        ntparams = al_at(hinfo, 1)
        tparams = al_at(hinfo, 2)
        rhs = head(tail(args))
        smap = xae_genv_structs(genv)
        prev = xae_lookup_alias(aname, smap)
        decl = xae_lookup_tdecl_arity(aname, smap)
        if ((not (prev is None)) and al_equal(al_at(prev, 0), tparams) and al_equal(al_at(prev, 1), rhs)):
            return (None, genv)
        elif (not (prev is None)):
            return xae_raise(("Type error: duplicate type alias " + aname))
        elif (not (decl is None)):
            return xae_raise(("Type error: duplicate type definition " + aname))
        else:
            smap1 = map_put(map_put(map_put(map_put(smap, sym("__xae_has_alias"), True), string_to_symbol(("__typ_decl:" + aname)), ntparams), string_to_symbol(("__typ_params:" + aname)), tparams), string_to_symbol(("__typ_alias:" + aname)), [tparams, rhs])
            _cyc = xae_alias_check_dfs(aname, {}, {}, smap1)
            _val = xae_validate_and_expand_ret_type(rhs, smap1, xae_tparam_set(tparams, {}), xae_tparam_set(tparams, {}))
            return (None, xae_genv_with_structs(genv, smap1))

# Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`.
def xae_t15_subst_and_proj(texpr, submap, ctx, depth: int):
    if (depth > 16):
        return texpr
    elif (symbolp(texpr) and (not (texpr is None))):
        low = string_downcase(str(texpr))
        if (low in submap):
            return submap.get(low)
        else:
            return texpr
    elif (pairp(texpr) and
        al_truthy(xae_proper_list_p(texpr)) and
        symbolp(head(texpr)) and
        (not (head(texpr) is None))):
        h = string_downcase(str(head(texpr)))
        if al_equal(h, "quote"):
            return texpr
        elif al_truthy(xae_t15_record_head_p(h)):
            return cons(head(texpr), xae_t15_subst_proj_rec_args(tail(texpr), submap, ctx, depth, None))
        elif (not (xae_t15_lookup_assoc(h, al_at(ctx, 0)) is None)):
            sargs = xae_t15_subst_proj_list(tail(texpr), submap, ctx, depth, None)
            res = xae_t15_eval_assoc_proj(h, sargs, ctx)
            if (res is None):
                return cons(head(texpr), sargs)
            else:
                return xae_t15_subst_and_proj(res, {}, ctx, al_wrap((depth + 1)))
        else:
            return cons(head(texpr), xae_t15_subst_proj_list(tail(texpr), submap, ctx, depth, None))
    elif pairp(texpr):
        return cons(
            xae_t15_subst_and_proj(head(texpr), submap, ctx, depth),
            xae_t15_subst_and_proj(tail(texpr), submap, ctx, depth)
        )
    else:
        return texpr

# Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions.
def xae_t15_subst_proj_list(xs, submap, ctx, depth: int, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_subst_proj_list(tail(xs), submap, ctx, depth, cons(xae_t15_subst_and_proj(head(xs), submap, ctx, depth), acc))

# Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`.
# local
def xae_t15_subst_proj_rec_args(args, submap, ctx, depth: int, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        a = head(args)
        if (pairp(a) and
            al_truthy(xae_proper_list_p(a)) and
            symbolp(head(a)) and
            (not (head(a) is None)) and
            al_truthy(xae_t15_kw_sym_p(string_downcase(str(head(a)))))):
            n = xae_proper_list_len_loop(a, 0)
            if al_num_eq(n, 2):
                return xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons([head(a), xae_t15_subst_and_proj(head(tail(a)), submap, ctx, depth)], acc))
            elif (al_num_eq(n, 3) and
                symbolp(head(tail(a))) and
                al_equal(string_downcase(str(head(tail(a)))), ":opt")):
                return xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons([head(a), head(tail(a)), xae_t15_subst_and_proj(nth(2, a), submap, ctx, depth)], acc))
            else:
                return xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(a, acc))
        else:
            return xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(a, acc))

# Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`).
# local
def xae_t15_quote_raw_ty(args):
    if (not pairp(args)):
        return None
    else:
        q = head(args)
        if (q is None):
            return None
        elif al_eq(q, True):
            return sym("bool")
        elif stringp(q):
            return sym("str")
        elif f64p(q):
            return sym("f64")
        elif numberp(q):
            if al_truthy(xae_fix61p(q)):
                return sym("i64")
            else:
                return None
        elif symbolp(q):
            return sym("sym")
        else:
            return None

# The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree.
# local
def xae_t15_uniform_raw_ty(args, env, ctx, first):
    if (not pairp(args)):
        return first
    else:
        ty = xae_t15_infer_raw_ty(head(args), env, ctx)
        if (ty is None):
            return None
        elif (first is None):
            return xae_t15_uniform_raw_ty(tail(args), env, ctx, ty)
        elif al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first)):
            return xae_t15_uniform_raw_ty(tail(args), env, ctx, first)
        else:
            return None

# True when every argument in a non-empty list infers the scalar raw type `want`.
# local
def xae_t15_all_raw_ty_p(args, env, ctx, want: str) -> bool:
    if (not pairp(args)):
        return True
    else:
        ty = xae_t15_infer_raw_ty(head(args), env, ctx)
        if ((not (ty is None)) and al_equal(xae_t15_ty_norm_str(ty), want)):
            return xae_t15_all_raw_ty_p(tail(args), env, ctx, want)
        else:
            return None

# Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference.
# local
def xae_t15_infer_let_env(bnds, outer, cur, is_star: bool, ctx):
    if (not pairp(bnds)):
        return cur
    else:
        b = head(bnds)
        rhs_env = (cur if al_truthy(is_star) else outer)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t15_infer_let_env(tail(bnds), outer, cur, is_star, ctx)
        else:
            lhs = head(b)
            rhs = head(tail(b))
            if (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs))):
                return xae_t15_infer_let_env(tail(bnds), outer, map_put(cur, string_downcase(str(head(lhs))), head(tail(lhs))), is_star, ctx)
            else:
                vn = (string_downcase(str(lhs)) if (symbolp(lhs) and (not (lhs is None))) else "")
                return xae_t15_infer_let_env(tail(bnds), outer, (cur if al_equal(vn, "") else map_put(cur, vn, xae_t15_infer_raw_ty(rhs, rhs_env, ctx))), is_star, ctx)

# Infers the raw surface type of the last expression in a non-empty sequence.
# local
def xae_t15_infer_seq_raw_ty(es, env, ctx):
    if (not pairp(es)):
        return None
    elif (tail(es) is None):
        return xae_t15_infer_raw_ty(head(es), env, ctx)
    else:
        return xae_t15_infer_seq_raw_ty(tail(es), env, ctx)

# Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding.
# local
def xae_t15_data_vftys(fs, acc):
    if (not pairp(fs)):
        return reverse(acc)
    else:
        fld = head(fs)
        return xae_t15_data_vftys(tail(fs), cons((head(tail(fld)) if (pairp(fld) and pairp(tail(fld))) else None), acc))

# Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`.
def xae_t15_reg_data_form(f, smap):
    if (not pairp(tail(f))):
        return smap
    else:
        hdr = head(tail(f))
        if (symbolp(hdr) and (not (hdr is None))):
            return xae_t15_reg_data_vs(tail(tail(f)), string_downcase(str(hdr)), None, smap)
        elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
            hi = xae_parse_type_hdr(hdr, "Data error")
            return xae_t15_reg_data_vs(tail(tail(f)), al_at(hi, 0), al_at(hi, 2), smap)
        else:
            return smap

# Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`.
# local
def xae_t15_reg_data_vs(vs, dn: str, tps, smap):
    if (not pairp(vs)):
        return smap
    else:
        v = head(vs)
        vsym = (head(v) if (pairp(v) and symbolp(head(v)) and (not (head(v) is None))) else (v if (symbolp(v) and (not (v is None))) else None))
        sm2 = (
            smap
            if (vsym is None)
            else (
                lambda vn:
                    (
                        lambda ftys:
                            (
                                map_put(map_put(smap, string_to_symbol(("__t15_ctor:" + vn)), string_to_symbol(dn)), string_to_symbol(("__t15_vftys:" + vn)), ftys)
                                if (tps is None)
                                else map_put(smap, string_to_symbol(("__t15_gvftys:" + vn)), [dn, tps, ftys])
                            )
                    )((
                            xae_t15_data_vftys(xae_rewrite_fields_type_promote(tail(v), smap, xae_tparam_set(tps, {}), None), None)
                            if pairp(v)
                            else None
                        ))
            )(string_downcase(str(vsym)))
        )
        return xae_t15_reg_data_vs(tail(vs), dn, tps, sm2)

# Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil.
def xae_t15_unwrap_opt_ty(ty, smap, d: int):
    if ((ty is None) or (d > 8)):
        return None
    elif (symbolp(ty) and (not (ty is None))):
        a = xae_lookup_alias(string_downcase(str(ty)), smap)
        if (vecp(a) and (not pairp(al_at(a, 0)))):
            return xae_t15_unwrap_opt_ty(al_at(a, 1), smap, al_wrap((d + 1)))
        else:
            return None
    elif (pairp(ty) and
        al_truthy(xae_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "?") and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None)):
        return head(tail(ty))
    else:
        return None

# Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type.
def xae_t15_bind_some_env(spec, env, ctx):
    if (not pairp(spec)):
        return env
    else:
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
        return xae_t15_bind_some_loop(bs, env, ctx)

# Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`.
# local
def xae_t15_bind_some_loop(bs, env, ctx):
    if (not pairp(bs)):
        return env
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t15_bind_some_loop(tail(bs), env, ctx)
        else:
            lhs = head(b)
            rhs = head(tail(b))
            if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None)) and pairp(tail(lhs))):
                return xae_t15_bind_some_loop(tail(bs), map_put(env, string_downcase(str(head(lhs))), head(tail(lhs))), ctx)
            elif (symbolp(lhs) and (not (lhs is None))):
                rty = xae_t15_infer_raw_ty(rhs, env, ctx)
                uty = xae_t15_unwrap_opt_ty(rty, al_at(ctx, 0), 0)
                return xae_t15_bind_some_loop(tail(bs), map_put(env, string_downcase(str(lhs)), uty), ctx)
            else:
                return xae_t15_bind_some_loop(tail(bs), env, ctx)

# Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown.
# local
def xae_t15_match_variant_ftys(hn: str, scr_ty, smap):
    plain = smap.get(string_to_symbol(("__t15_vftys:" + hn)))
    if (not (plain is None)):
        return plain
    else:
        gv = smap.get(string_to_symbol(("__t15_gvftys:" + hn)))
        if ((gv is None) or
            (not (pairp(scr_ty) and al_truthy(xae_proper_list_p(scr_ty)) and symbolp(head(scr_ty))))):
            return None
        else:
            tps = al_at(gv, 1)
            if (al_equal(string_downcase(str(head(scr_ty))), al_at(gv, 0)) and
                al_num_eq(xae_proper_list_len_loop(tps, 0), xae_proper_list_len_loop(tail(scr_ty), 0))):
                return xae_t15_subst_list(al_at(gv, 2), xae_t21n_zip(tps, tail(scr_ty), {}), None)
            else:
                return None

# Maps `xae-t15-subst-many` over a list of raw field type expressions.
# local
def xae_t15_subst_list(ts, bm, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_t15_subst_list(tail(ts), bm, cons((None if (head(ts) is None) else xae_t15_subst_many(head(ts), bm)), acc))

# Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings.
# local
def xae_t15_bind_pat_zip(pats, ftys, env, smap):
    if ((not pairp(pats)) or (not pairp(ftys))):
        return env
    else:
        return xae_t15_bind_pat_zip(tail(pats), tail(ftys), xae_t15_bind_pat_ty(head(pats), head(ftys), env, smap), smap)

# Binds every sub-pattern in `pats` against one uniform element type `ety`.
# local
def xae_t15_bind_pat_all(pats, ety, env, smap):
    if (not pairp(pats)):
        return env
    else:
        return xae_t15_bind_pat_all(tail(pats), ety, xae_t15_bind_pat_ty(head(pats), ety, env, smap), smap)

# Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names.
def xae_t15_bind_pat_env(pat, scr_ty, env, ctx):
    env0 = xae_t15_shadow_pat_vars(pat, env)
    return xae_t15_bind_pat_ty(pat, scr_ty, env0, al_at(ctx, 0))

# Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`.
# local
def xae_t15_bind_pat_ty(pat, scr_ty, env, smap):
    if (symbolp(pat) and (not (pat is None))):
        s = string_downcase(str(pat))
        if (al_equal(s, "_") or
            al_equal(s, "t") or
            al_equal(s, "nil") or
            ((al_len(s) > 0) and al_num_eq(al_at(s, 0), 58)) or
            (not (smap.get(string_to_symbol(("__t15_ctor:" + s))) is None)) or
            (not (smap.get(string_to_symbol(("__dvar:" + s))) is None))):
            return env
        else:
            return map_put(env, s, scr_ty)
    elif (not (pairp(pat) and
        al_truthy(xae_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not (head(pat) is None)))):
        return env
    else:
        hn = string_downcase(str(head(pat)))
        ps = tail(pat)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "or")):
            return env
        elif (al_equal(hn, ":") and pairp(ps) and pairp(tail(ps))):
            return xae_t15_bind_pat_ty(head(ps), head(tail(ps)), env, smap)
        elif (al_equal(hn, "cons") and
            pairp(ps) and
            pairp(tail(ps)) and
            (tail(tail(ps)) is None) and
            pairp(scr_ty) and
            al_truthy(xae_proper_list_p(scr_ty)) and
            symbolp(head(scr_ty))):
            sh = string_downcase(str(head(scr_ty)))
            if (al_equal(sh, "pair") and pairp(tail(scr_ty)) and pairp(tail(tail(scr_ty)))):
                return xae_t15_bind_pat_ty(head(tail(ps)), nth(2, scr_ty), xae_t15_bind_pat_ty(head(ps), head(tail(scr_ty)), env, smap), smap)
            elif (al_equal(sh, "list") and pairp(tail(scr_ty))):
                return xae_t15_bind_pat_ty(head(tail(ps)), scr_ty, xae_t15_bind_pat_ty(head(ps), head(tail(scr_ty)), env, smap), smap)
            else:
                return env
        elif ((al_equal(hn, "list") or al_equal(hn, "vec")) and
            pairp(scr_ty) and
            al_truthy(xae_proper_list_p(scr_ty)) and
            symbolp(head(scr_ty)) and
            pairp(tail(scr_ty))):
            sh = string_downcase(str(head(scr_ty)))
            if (al_equal(sh, hn) or (al_equal(hn, "vec") and al_equal(sh, "pvec"))):
                return xae_t15_bind_pat_all(ps, head(tail(scr_ty)), env, smap)
            else:
                return env
        else:
            ftys = xae_t15_match_variant_ftys(hn, scr_ty, smap)
            if (not (ftys is None)):
                return xae_t15_bind_pat_zip(ps, ftys, env, smap)
            else:
                return env

# True when `test` is an unshadowed `t` or `else` default `cond` clause test.
# local
def xae_t15_cond_default_p(test, env) -> bool:
    return (
        (
            (
                lambda s:
                    ((al_equal(s, "t") or al_equal(s, "else")) and al_bool((not (s in env))))
            )(string_downcase(str(test)))
            if (not (test is None))
            else None
        )
        if symbolp(test)
        else None
    )

# Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type.
# local
def xae_t15_infer_cond_raw_ty(cls, env, ctx, first):
    if (not pairp(cls)):
        return None
    else:
        cl = head(cls)
        rem = tail(cls)
        if (not (pairp(cl) and al_truthy(xae_proper_list_p(cl)) and pairp(tail(cl)))):
            return None
        else:
            ty = xae_t15_infer_seq_raw_ty(tail(cl), env, ctx)
            if (ty is None):
                return None
            elif ((not (first is None)) and (not al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first)))):
                return None
            elif (rem is None):
                if al_truthy(xae_t15_cond_default_p(head(cl), env)):
                    return ty
                else:
                    return None
            else:
                return xae_t15_infer_cond_raw_ty(rem, env, ctx, (ty if (first is None) else first))

# Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`.
# local
def xae_t15_match_cl_body(cl):
    rest = tail(cl)
    if (pairp(rest) and
        symbolp(head(rest)) and
        (not (head(rest) is None)) and
        al_equal(string_downcase(str(head(rest))), ":when") and
        pairp(tail(rest))):
        return tail(tail(rest))
    else:
        return rest

# Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type.
# local
def xae_t15_infer_match_raw_ty(scr_ty, cls, env, ctx, first):
    if (not pairp(cls)):
        return first
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xae_proper_list_p(cl)) and pairp(tail(cl)))):
            return None
        else:
            env2 = xae_t15_bind_pat_env(head(cl), scr_ty, env, ctx)
            ty = xae_t15_infer_seq_raw_ty(xae_t15_match_cl_body(cl), env2, ctx)
            if (ty is None):
                return None
            elif ((not (first is None)) and (not al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first)))):
                return None
            else:
                return xae_t15_infer_match_raw_ty(scr_ty, tail(cls), env, ctx, (ty if (first is None) else first))

# Joins two branch raw surface types when both are non-nil and canonically equal.
# local
def xae_t15_join_raw_ty(t1, t2):
    if ((not (t1 is None)) and
        (not (t2 is None)) and
        al_equal(xae_t15_ty_norm_str(t1), xae_t15_ty_norm_str(t2))):
        return t1
    else:
        return None

# Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`.
# local
def xae_t15_infer_bind_env(ps, ptys, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        pty = (head(ptys) if pairp(ptys) else None)
        return xae_t15_infer_bind_env(tail(ps), (tail(ptys) if pairp(ptys) else None), (map_put(env, string_downcase(str(head(p))), (head(tail(p)) if pairp(tail(p)) else pty)) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (map_put(env, string_downcase(str(p)), pty) if (symbolp(p) and (not (p is None))) else env)))

# Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`).
# local
def xae_t15_infer_call_raw_ty(h: str, args, env, ctx):
    if al_equal(h, "quote"):
        return xae_t15_quote_raw_ty(args)
    elif (al_equal(h, "pack-dyn") and pairp(args)):
        return [sym("dyn"), head(args)]
    elif al_equal(h, "__xa_vec_lit"):
        return sym("vec")
    elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
        if pairp(args):
            return xae_t15_infer_seq_raw_ty(tail(args), xae_t15_infer_let_env(head(args), env, env, al_equal(h, "let*"), ctx), ctx)
        else:
            return None
    elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
        if (pairp(args) and pairp(tail(args))):
            pty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx)
            ptys = (None if (pty is None) else (tail(pty) if (pairp(pty) and
                al_truthy(xae_proper_list_p(pty)) and
                symbolp(head(pty)) and
                al_equal(string_downcase(str(head(pty))), "values")) else [pty]))
            env2 = xae_t15_infer_bind_env(head(args), ptys, env)
            return xae_t15_infer_seq_raw_ty(tail(tail(args)), env2, ctx)
        else:
            return None
    elif (al_equal(h, "progn") or al_equal(h, "with-arena") or al_equal(h, "catch-return")):
        return xae_t15_infer_seq_raw_ty(args, env, ctx)
    elif al_equal(h, "if"):
        if al_num_eq(xae_proper_list_len_loop(args, 0), 3):
            return xae_t15_join_raw_ty(xae_t15_infer_raw_ty(head(tail(args)), env, ctx), xae_t15_infer_raw_ty(nth(2, args), env, ctx))
        else:
            return None
    elif al_equal(h, "cond"):
        return xae_t15_infer_cond_raw_ty(args, env, ctx, None)
    elif (al_equal(h, "match") and pairp(args) and pairp(tail(args))):
        return xae_t15_infer_match_raw_ty(xae_t15_infer_raw_ty(head(args), env, ctx), tail(args), env, ctx, None)
    elif (al_equal(h, "if-some") and al_num_eq(xae_proper_list_len_loop(args, 0), 3)):
        env2 = xae_t15_bind_some_env(head(args), env, ctx)
        return xae_t15_join_raw_ty(xae_t15_infer_raw_ty(head(tail(args)), env2, ctx), xae_t15_infer_raw_ty(nth(2, args), env, ctx))
    elif (al_equal(h, "when-some") and pairp(args) and pairp(tail(args))):
        tb = xae_t15_infer_seq_raw_ty(tail(args), xae_t15_bind_some_env(head(args), env, ctx), ctx)
        if (tb is None):
            return None
        elif (not (xae_t15_unwrap_opt_ty(tb, al_at(ctx, 0), 0) is None)):
            return tb
        else:
            return [sym("?"), tb]
    elif (al_equal(h, "if-match") and al_num_eq(xae_proper_list_len_loop(args, 0), 4)):
        scr_ty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx)
        env2 = xae_t15_bind_pat_env(head(args), scr_ty, env, ctx)
        return xae_t15_join_raw_ty(xae_t15_infer_raw_ty(nth(2, args), env2, ctx), xae_t15_infer_raw_ty(nth(3, args), env, ctx))
    elif (al_equal(h, "when-match") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
        scr_ty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx)
        tb = xae_t15_infer_seq_raw_ty(tail(tail(args)), xae_t15_bind_pat_env(head(args), scr_ty, env, ctx), ctx)
        if (tb is None):
            return None
        elif (not (xae_t15_unwrap_opt_ty(tb, al_at(ctx, 0), 0) is None)):
            return tb
        else:
            return [sym("?"), tb]
    elif (al_equal(h, "funcall") and
        pairp(args) and
        pairp(head(args)) and
        symbolp(head(head(args))) and
        al_equal(string_downcase(str(head(head(args)))), "lambda") and
        pairp(tail(head(args))) and
        al_truthy(xae_return_arrow_p(tail(tail(head(args)))))):
        return head(tail(tail(tail(head(args)))))
    elif (h in env):
        return None
    else:
        smap = al_at(ctx, 0)
        sig = (al_at(ctx, 4)).get(h)
        msig = ((al_at(ctx, 3)).get(h) if (sig is None) else None)
        if (not (sig is None)):
            if (al_at(sig, 1) is None):
                return al_at(sig, 3)
            else:
                tps = al_at(sig, 1)
                tpset = xae_tparam_set(tps, {})
                atys = xae_t15_infer_arg_tys(args, env, ctx, None)
                ok, b1 = xae_t15_match_ty_list(al_at(sig, 2), atys, tpset, smap, {})
                if (al_truthy(ok) and
                    (not (al_at(sig, 3) is None)) and
                    al_truthy(xae_t15_all_tps_bound_p(tps, b1))):
                    return xae_t15_subst_and_proj(al_at(sig, 3), b1, ctx, 0)
                else:
                    return None
        elif (not (msig is None)):
            trec = (al_at(ctx, 1)).get(al_at(msig, 0))
            tps = (None if (trec is None) else al_at(trec, 1))
            tpset = xae_tparam_set(tps, {})
            atys = xae_t15_infer_arg_tys(args, env, ctx, None)
            ok, b1 = xae_t15_match_ty_list(al_at(msig, 2), atys, tpset, smap, {})
            if (al_truthy(ok) and
                (not (al_at(msig, 3) is None)) and
                al_truthy(xae_t15_all_tps_bound_p(tps, b1))):
                return xae_t15_subst_and_proj(al_at(msig, 3), b1, ctx, 0)
            else:
                return None
        elif (not (smap.get(string_to_symbol(("__t15_ctor:" + h))) is None)):
            return smap.get(string_to_symbol(("__t15_ctor:" + h)))
        elif (not (smap.get(string_to_symbol(("__t15_gctor:" + h))) is None)):
            return xae_t18b_infer_t15_gctor(smap.get(string_to_symbol(("__t15_gctor:" + h))), args, env, ctx)
        elif (pairp(al_map_get_or(smap, sym("__nt_names"), None)) and
            (not (xae_t21n_helper_ty(h, args, env, ctx) is None))):
            return xae_t21n_helper_ty(h, args, env, ctx)
        elif ((al_len(h) > 5) and
            al_equal(al_sub(h, 0, 5), "make-") and
            (not (smap.get(string_to_symbol(("__stype:" + al_sub(h, 5, al_len(h))))) is None)) and
            al_equal(smap.get(string_to_symbol(("__typ_decl:" + al_sub(h, 5, al_len(h))))), 0)):
            return string_to_symbol(al_sub(h, 5, al_len(h)))
        elif al_truthy((
            lambda own:
                (
                    al_bool((not al_equal(own, ""))) and
                    al_equal(smap.get(string_to_symbol(("__typ_decl:" + own))), 0)
                )
        )(xae_xat_dvar_owner(string_to_symbol(h), smap))):
            return string_to_symbol(xae_xat_dvar_owner(string_to_symbol(h), smap))
        elif al_truthy(xae_t15r_raw_hook_p(h, smap)):
            return xae_t15r_raw_hook(h, args, env, ctx)
        elif (al_equal(h, "get") or
            al_equal(h, "map-get") or
            al_equal(h, "get-or") or
            al_equal(h, "map-get-or")):
            return xae_t15r_map_rec_read(h, args, env, ctx)
        elif al_equal(h, "list"):
            u = xae_t15_uniform_raw_ty(args, env, ctx, None)
            if (u is None):
                return None
            else:
                return [sym("list"), u]
        elif al_equal(h, "vec"):
            u = xae_t15_uniform_raw_ty(args, env, ctx, None)
            if (u is None):
                return None
            else:
                return [sym("vec"), u]
        elif (al_equal(h, "len") or
            al_equal(h, "fx+") or
            al_equal(h, "fx-") or
            al_equal(h, "fx*") or
            al_equal(h, "fx/") or
            al_equal(h, "string-find") or
            al_equal(h, "int") or
            al_equal(h, "byte")):
            return sym("i64")
        elif (al_equal(h, "cat") or
            al_equal(h, "str") or
            al_equal(h, "sub") or
            al_equal(h, "string-downcase") or
            al_equal(h, "string-upcase") or
            al_equal(h, "format-sexp")):
            return sym("str")
        elif al_equal(h, "sym"):
            return sym("sym")
        elif (al_equal(h, "f64+") or
            al_equal(h, "f64-") or
            al_equal(h, "f64*") or
            al_equal(h, "f64/") or
            al_equal(h, "float")):
            return sym("f64")
        elif (al_equal(h, "null") or
            al_equal(h, "pairp") or
            al_equal(h, "vecp") or
            al_equal(h, "mapp") or
            al_equal(h, "numberp") or
            al_equal(h, "stringp") or
            al_equal(h, "symbolp") or
            al_equal(h, "f64p") or
            al_equal(h, "not") or
            al_equal(h, "equal") or
            al_equal(h, "eq") or
            al_equal(h, "<") or
            al_equal(h, ">") or
            al_equal(h, "<=") or
            al_equal(h, ">=") or
            al_equal(h, "=") or
            al_equal(h, "fx<") or
            al_equal(h, "fx>") or
            al_equal(h, "fx<=") or
            al_equal(h, "fx>=") or
            al_equal(h, "fx=") or
            al_equal(h, "f64<") or
            al_equal(h, "f64>") or
            al_equal(h, "f64=")):
            return sym("bool")
        elif ((al_equal(h, "+") or al_equal(h, "-") or al_equal(h, "*")) and pairp(args)):
            if al_truthy(xae_t15_all_raw_ty_p(args, env, ctx, "i64")):
                return sym("i64")
            elif al_truthy(xae_t15_all_raw_ty_p(args, env, ctx, "f64")):
                return sym("f64")
            else:
                return None
        else:
            return None

# Infers a conservative raw surface type for an expression during trait and generic resolution.
def xae_t15_infer_raw_ty(e, env, ctx):
    if (e is None):
        return None
    elif al_eq(e, True):
        return sym("bool")
    elif stringp(e):
        return sym("str")
    elif f64p(e):
        return sym("f64")
    elif numberp(e):
        if al_truthy(xae_fix61p(e)):
            return sym("i64")
        elif ((e >= -9223372036854775808) and (e <= 9223372036854775807)):
            return None
        else:
            return sym("int")
    elif symbolp(e):
        return al_map_get_or(env, string_downcase(str(e)), None)
    elif (pairp(e) and al_truthy(xae_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
        return xae_t15_infer_call_raw_ty(string_downcase(str(head(e))), tail(e), env, ctx)
    else:
        return None

# Builds a lowercase key -> field-type map from parsed record fields for order-independent matching.
# local
def xae_t15_rec_fmap_raw(flds, acc):
    if (not pairp(flds)):
        return acc
    else:
        return xae_t15_rec_fmap_raw(tail(flds), map_put(acc, al_at(head(flds), 0), al_at(head(flds), 2)))

# Matches each field of parsed pattern record `pfs` against actual record field map `afm`.
# local
def xae_t15_match_rec_fields(pfs, afm, tpset, smap, binds):
    if (not pairp(pfs)):
        return (True, binds)
    else:
        pf = head(pfs)
        k = al_at(pf, 0)
        pt = al_at(pf, 2)
        if (k in afm):
            ok, b2 = xae_t15_match_ty(pt, afm.get(k), tpset, smap, binds)
            if al_truthy(ok):
                return xae_t15_match_rec_fields(tail(pfs), afm, tpset, smap, b2)
            else:
                return (None, binds)
        elif al_truthy(al_at(pf, 1)):
            return xae_t15_match_rec_fields(tail(pfs), afm, tpset, smap, binds)
        else:
            return (None, binds)

# Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base).
# local
def xae_t15_match_norm(ty, tpset, smap):
    et = (
        ty
        if ((ty is None) or
            (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in tpset)) or
            (pairp(ty) and
                symbolp(head(ty)) and
                (not (head(ty) is None)) and
                (not (xae_t15_lookup_assoc(string_downcase(str(head(ty))), smap) is None))))
        else xae_expand_type(ty, smap, tpset, {}, {})
    )
    if al_truthy(xae_t12_refine_p(et, smap, tpset)):
        return head(et)
    else:
        return et

# Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key).
def xae_t15_match_ty(pat, act, tpset, smap, binds):
    if ((act is None) or (symbolp(act) and al_equal(string_downcase(str(act)), "any"))):
        return (True, binds)
    elif (pairp(pat) and
        symbolp(head(pat)) and
        (not (head(pat) is None)) and
        (not (xae_t15_lookup_assoc(string_downcase(str(head(pat))), smap) is None))):
        return (True, binds)
    elif (symbolp(pat) and (not (pat is None)) and (string_downcase(str(pat)) in tpset)):
        pl = string_downcase(str(pat))
        if (pl in binds):
            if al_equal(xae_t15_ty_norm_str(binds.get(pl)), xae_t15_ty_norm_str(act)):
                return (True, binds)
            else:
                return (None, binds)
        else:
            return (True, map_put(binds, pl, act))
    else:
        p = xae_t15_match_norm(pat, tpset, smap)
        a = xae_t15_match_norm(act, {}, smap)
        if (symbolp(p) and (not (p is None))):
            pl = string_downcase(str(p))
            if (al_equal(pl, "any") or (symbolp(a) and al_equal(pl, string_downcase(str(a))))):
                return (True, binds)
            else:
                return (None, binds)
        elif (al_truthy(xae_t15_record_form_p(p)) and al_truthy(xae_t15_record_form_p(a))):
            pr = xae_t15_parse_record(p)
            ar = xae_t15_parse_record(a)
            return xae_t15_match_rec_fields(al_at(pr, 1), xae_t15_rec_fmap_raw(al_at(ar, 1), {}), tpset, smap, binds)
        elif (pairp(p) and
            pairp(a) and
            al_truthy(xae_proper_list_p(p)) and
            al_truthy(xae_proper_list_p(a)) and
            al_num_eq(xae_proper_list_len_loop(p, 0), xae_proper_list_len_loop(a, 0)) and
            symbolp(head(p)) and
            symbolp(head(a)) and
            al_equal(string_downcase(str(head(p))), string_downcase(str(head(a))))):
            return xae_t15_match_ty_list(tail(p), tail(a), tpset, smap, binds)
        else:
            return (None, binds)

# Matches two lists of surface types element-wise.
def xae_t15_match_ty_list(ps, as_, tpset, smap, binds):
    if (not pairp(ps)):
        return (True, binds)
    else:
        ok, b2 = xae_t15_match_ty(head(ps), head(as_), tpset, smap, binds)
        if al_truthy(ok):
            return xae_t15_match_ty_list(tail(ps), tail(as_), tpset, smap, b2)
        else:
            return (None, binds)

# Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly.
def xae_t15_strip_bang_ty(texpr):
    if (symbolp(texpr) and (not (texpr is None)) and al_truthy(xae_sym_bang_p(texpr))):
        s = string_downcase(str(texpr))
        if (al_truthy(xae_cap_name_valid_p(al_sub(s, 1, al_len(s)))) or al_equal(s, "!pure")):
            return texpr
        else:
            return string_to_symbol(al_sub(s, 1, al_len(s)))
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        h = string_downcase(str(head(texpr)))
        if al_equal(h, "quote"):
            return texpr
        elif al_equal(h, "!"):
            if pairp(tail(texpr)):
                return xae_t15_strip_bang_ty(head(tail(texpr)))
            else:
                return texpr
        else:
            return cons(xae_t15_strip_bang_ty(head(texpr)), xae_t15_strip_bang_list(tail(texpr), None))
    elif pairp(texpr):
        return cons(xae_t15_strip_bang_ty(head(texpr)), xae_t15_strip_bang_ty(tail(texpr)))
    else:
        return texpr

# Maps `xae-t15-strip-bang-ty` over a list.
# local
def xae_t15_strip_bang_list(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_strip_bang_list(tail(xs), cons(xae_t15_strip_bang_ty(head(xs)), acc))

# True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection.
def xae_t15_has_open_ty_p(texpr, tpset, smap) -> bool:
    if (symbolp(texpr) and (not (texpr is None))):
        return al_bool((string_downcase(str(texpr)) in tpset))
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        h = string_downcase(str(head(texpr)))
        if al_equal(h, "quote"):
            return None
        elif (not (xae_t15_lookup_assoc(h, smap) is None)):
            return True
        else:
            return xae_t15_list_has_open_ty_p(tail(texpr), tpset, smap)
    elif pairp(texpr):
        return al_or(
            xae_t15_has_open_ty_p(head(texpr), tpset, smap),
            lambda: xae_t15_has_open_ty_p(tail(texpr), tpset, smap)
        )
    else:
        return None

# Checks `xae-t15-has-open-ty-p` across a list of type expressions.
# local
def xae_t15_list_has_open_ty_p(xs, tpset, smap) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t15_has_open_ty_p(head(xs), tpset, smap)):
        return True
    else:
        return xae_t15_list_has_open_ty_p(tail(xs), tpset, smap)

# True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`.
def xae_t15_needs_guard_ty_p(texpr, tpset, smap) -> bool:
    if (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        h = string_downcase(str(head(texpr)))
        if al_equal(h, "quote"):
            return None
        elif (not (xae_t15_lookup_assoc(h, smap) is None)):
            return True
        elif al_truthy(xae_t15_record_head_p(h)):
            return xae_t15_has_open_ty_p(texpr, tpset, smap)
        else:
            return xae_t15_list_needs_guard_p(tail(texpr), tpset, smap)
    elif pairp(texpr):
        return al_or(
            xae_t15_needs_guard_ty_p(head(texpr), tpset, smap),
            lambda: xae_t15_needs_guard_ty_p(tail(texpr), tpset, smap)
        )
    else:
        return None

# Checks `xae-t15-needs-guard-ty-p` across a list of parameter types.
def xae_t15_list_needs_guard_p(xs, tpset, smap) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t15_needs_guard_ty_p(head(xs), tpset, smap)):
        return True
    else:
        return xae_t15_list_needs_guard_p(tail(xs), tpset, smap)

