# [Alien pure view (python) | 175 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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

# Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`).
def xa_mod_alpha_p(c):
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_equal(c, 95))
    )

# Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`).
def xa_mod_rest_p(c):
    return al_or(
        xa_mod_alpha_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_equal(c, 45))
    )

# Tail-recursive character check over positions `1..n-1` of a single module name or alias segment.
def xa_mod_valid_seg_loop(s, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_mod_rest_p(al_at(s, i))):
        return xa_mod_valid_seg_loop(s, (i + 1), n)
    else:
        return None

# Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`).
def xa_mod_valid_seg_p(s):
    return (
        (
            (
                (xa_mod_valid_seg_loop(s, 1, al_len(s)) if al_truthy(xa_mod_alpha_p(al_at(s, 0))) else None)
                if (al_len(s) <= 64)
                else None
            )
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`.
def xa_mod_valid_name_loop(s, i, n, dotstart, seg_cnt):
    if (i >= n):
        return (al_bool((i > dotstart)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_equal(c, 46):
            if (al_equal(i, dotstart) or (seg_cnt >= 8)):
                return None
            else:
                return xa_mod_valid_name_loop(s, (i + 1), n, (i + 1), (seg_cnt + 1))
        elif al_equal(i, dotstart):
            if al_truthy(xa_mod_alpha_p(c)):
                return xa_mod_valid_name_loop(s, (i + 1), n, dotstart, seg_cnt)
            else:
                return None
        elif al_truthy(xa_mod_rest_p(c)):
            return xa_mod_valid_name_loop(s, (i + 1), n, dotstart, seg_cnt)
        else:
            return None

# Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments).
def xa_mod_valid_name_p(s):
    return (
        (
            (xa_mod_valid_name_loop(s, 0, al_len(s), 0, 1) if (al_len(s) <= 64) else None)
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified).
def xa_mod_last_slash(s, i, last):
    if (i >= al_len(s)):
        return last
    else:
        return xa_mod_last_slash(s, (i + 1), (i if al_equal(al_at(s, i), 47) else last))

# Fast-path scan checking whether top-level forms contain any `module` or `import` declarations.
def xa_mod_has_forms_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") or al_equal(hn, "import")):
                return True
            else:
                return xa_mod_has_forms_p(tail(forms))
        else:
            return xa_mod_has_forms_p(tail(forms))

# Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name.
def xa_mod_check_no_slash_sym(sym_2, what):
    if (symbolp(sym_2) is None):
        raise RuntimeError(("Module error: expected identifier for " + what))
    else:
        s = str(sym_2)
        if (string_find(s, "/", 0) >= 0):
            raise RuntimeError(("Module error: identifier cannot contain '/': " + s))
        else:
            return string_downcase(s)

# Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
def xa_mod_trait_decl_name(f, mname):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    if (pairp(hdr) and symbolp(head(hdr))):
        return xa_mod_check_no_slash_sym(head(hdr), ("trait in module " + mname))
    else:
        raise RuntimeError(("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module " + mname))

# Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
# spelled `defun`), whose member name is its second element and not its head. A trait method is always a
# member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
# `xa-tr-chk-trait-entry` rejects a trait that uses one.
def xa_mod_trait_def_entry_p(m):
    return (
        (
            (
                (
                    (pairp(tail(m)) and (symbolp(nth(1, m)) and al_bool((not (nth(1, m) is None)))))
                    if al_truthy(xa_tr_trait_def_head_p(string_downcase(str(head(m)))))
                    else None
                )
                if (not (head(m) is None))
                else None
            )
            if symbolp(head(m))
            else None
        )
        if pairp(m)
        else None
    )

# Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
# default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
# method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
# operand name no method and are skipped; a malformed method is left for the trait validator to report.
def xa_mod_trait_method_names(ms, mname, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    elif al_truthy(xa_tr_super_kw_p(head(ms))):
        return xa_mod_trait_method_names((tail(tail(ms)) if pairp(tail(ms)) else None), mname, acc)
    else:
        m = head(ms)
        _pv = xa_tr_chk_trait_entry(m, ("in module " + mname))
        mh = (nth(1, m) if al_truthy(xa_mod_trait_def_entry_p(m)) else (xa_nth_safe(1, m) if al_truthy(xa_trmp_assoc_entry_p(m)) else (head(m) if pairp(m) else None)))
        return xa_mod_trait_method_names(tail(ms), mname, (
            cons(xa_mod_check_no_slash_sym(mh, ("trait method in module " + mname)), acc)
            if (symbolp(mh) and (not (mh is None)))
            else acc
        ))

# Registers a module trait and its methods in the module definition table, so they are qualified, exported,
# kept private and imported exactly as the module's functions and types are.
def xa_mod_add_trait_defs(names, defmap):
    if (names is None):
        return defmap
    else:
        return xa_mod_add_trait_defs(tail(names), xa_avl_put(head(names), True, defmap))

# Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
def xa_mod_trait_exp_map(body, mname, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "trait") and
            pairp(tail(f))):
            return xa_mod_trait_exp_map(tail(body), mname, xa_avl_put(
                xa_mod_trait_decl_name(f, mname),
                xa_mod_trait_method_names(tail(tail(f)), mname, None),
                acc
            ))
        else:
            return xa_mod_trait_exp_map(tail(body), mname, acc)

# Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
# declares, while an unexported trait and its methods stay private to the module.
def xa_mod_add_trait_exports(exps, tmap, acc):
    if (exps is None):
        return reverse(acc)
    else:
        e = head(exps)
        hit = xa_avl_get(e, tmap)
        nacc = (cons(e, acc) if (hit is None) else xa_rev_prepend(tail(hit), cons(e, acc)))
        return xa_mod_add_trait_exports(tail(exps), tmap, nacc)

# Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
# at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
def xa_mod_add_struct_defs(nstr, fields, defmap):
    if (not pairp(fields)):
        return defmap
    else:
        fnm = string_downcase(str(xa_mac_field_name(head(fields))))
        __th_1 = defmap
        __th_2 = xa_avl_put((nstr + ("-" + fnm)), True, __th_1)
        __th_3 = xa_avl_put((nstr + ("-with-" + fnm)), True, __th_2)
        return xa_mod_add_struct_defs(nstr, tail(fields), __th_3)

# Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
# tail so the post-expansion variant validator reports the malformed spec.
def xa_mod_add_data_var_defs(vname, fspecs, defmap):
    if (not pairp(fspecs)):
        return defmap
    else:
        fnm = string_downcase(str(xa_mac_field_name(head(fspecs))))
        return xa_mod_add_data_var_defs(vname, tail(fspecs), xa_avl_put((vname + ("-" + fnm)), True, defmap))

# Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
# rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
def xa_mod_add_data_vars(tname, vars, defmap, adtset, mname):
    if (not pairp(vars)):
        return cons(defmap, adtset)
    else:
        v = head(vars)
        vsym = (v if symbolp(v) else (head(v) if pairp(v) else None))
        vn = xa_mod_check_no_slash_sym(vsym, ("variant of " + tname))
        fspecs = (None if symbolp(v) else tail(v))
        _fchk = xa_mod_chk_no_slash_names(fspecs)
        d1 = xa_avl_put(vn, True, xa_avl_put((vn + "-p"), True, defmap))
        d2 = xa_mod_add_data_var_defs(vn, fspecs, d1)
        a1 = xa_avl_put(vn, (sym("nullary") if (fspecs is None) else sym("ctor")), adtset)
        return xa_mod_add_data_vars(tname, tail(vars), d2, a1, mname)

# Collects and validates bare symbol names from an `(export ...)` declaration inside a module.
def xa_mod_add_exports_loop(syms, mname, exps):
    if (syms is None):
        return exps
    else:
        nm = xa_mod_check_no_slash_sym(head(syms), ("export in module " + mname))
        return xa_mod_add_exports_loop(tail(syms), mname, cons(nm, exps))

# Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references.
def xa_mod_prescan_types(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                tn = nth(0, hinfo)
                return xa_mod_prescan_types(tail(body), xa_avl_put(tn, nth(1, hinfo), acc))
            else:
                return xa_mod_prescan_types(tail(body), acc)
        else:
            return xa_mod_prescan_types(tail(body), acc)

# Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
# (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
def xa_mod_chk_type_name(tname, mname):
    if (al_equal(al_len(tname), 0) or
        al_equal(al_at(tname, 0), 33) or
        al_truthy(xa_builtin_type_name_p(tname))):
        raise RuntimeError(("Module error: cannot define builtin type name " + (tname + (" in module " + mname))))
    else:
        return True

# Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
def xa_mod_sym_list_len(xs, acc):
    if (xs is None):
        return acc
    elif (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None)) and (not al_eq(head(xs), True))):
        return xa_mod_sym_list_len(tail(xs), (acc + 1))
    else:
        return -1

# Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
def xa_mod_try_type_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))):
        return cons(string_downcase(str(hdr)), 0)
    elif (pairp(hdr) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True))):
        n = xa_mod_sym_list_len(tail(hdr), 0)
        if (n >= 0):
            return cons(string_downcase(str(head(hdr))), n)
        else:
            return None
    else:
        return None

# Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
def xa_mod_prescan_types_safe(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                hi = xa_mod_try_type_hdr(nth(1, f))
                if (hi is None):
                    return xa_mod_prescan_types_safe(tail(body), acc)
                else:
                    return xa_mod_prescan_types_safe(tail(body), xa_avl_put(head(hi), tail(hi), acc))
            else:
                return xa_mod_prescan_types_safe(tail(body), acc)
        else:
            return xa_mod_prescan_types_safe(tail(body), acc)

# Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
def xa_mod_prescan_exp_syms(syms, acc):
    if (syms is None):
        return acc
    elif (pairp(syms) and symbolp(head(syms))):
        return xa_mod_prescan_exp_syms(tail(syms), xa_avl_put(string_downcase(str(head(syms))), True, acc))
    elif pairp(syms):
        return xa_mod_prescan_exp_syms(tail(syms), acc)
    else:
        return acc

# Walks a module body collecting all declared export names into an AVL set.
def xa_mod_prescan_mod_exports(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            return xa_mod_prescan_mod_exports(tail(body), xa_mod_prescan_exp_syms(tail(f), acc))
        else:
            return xa_mod_prescan_mod_exports(tail(body), acc)

# Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
def xa_mod_filter_exp_types(ks, typmap, expset, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (not (xa_sb_has_p(k, expset) is None)):
            return xa_mod_filter_exp_types(tail(ks), typmap, expset, xa_avl_put(k, tail(xa_avl_get(k, typmap)), acc))
        else:
            return xa_mod_filter_exp_types(tail(ks), typmap, expset, acc)

# Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
def xa_mod_prescan_mod_exptyps(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            al_truthy(xa_proper_list_p(f))):
            mname = string_downcase(str(nth(1, f)))
            if (al_truthy(xa_mod_valid_name_p(mname)) and (xa_avl_get(mname, acc) is None)):
                body = tail(tail(f))
                typs = xa_mod_prescan_types_safe(body, None)
                exps = xa_mod_prescan_mod_exports(body, None)
                exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk([typs], None), typs, exps, None)
                return xa_mod_prescan_mod_exptyps(tail(forms), xa_avl_put(mname, exptyps, acc))
            else:
                return xa_mod_prescan_mod_exptyps(tail(forms), acc)
        else:
            return xa_mod_prescan_mod_exptyps(tail(forms), acc)

# Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints.
def xa_mod_scan_imp_opts(opts, hasas, hasonly, onlyset):
    if (pairp(opts) is None):
        return [hasas, hasonly, onlyset]
    else:
        kw = head(opts)
        if (not symbolp(kw)):
            return [True, None, None]
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if pairp(tail(opts)):
                    return xa_mod_scan_imp_opts(tail(tail(opts)), True, hasonly, onlyset)
                else:
                    return [True, None, None]
            elif al_equal(ks, ":only"):
                if (pairp(tail(opts)) and al_truthy(xa_proper_list_p(nth(1, opts)))):
                    return xa_mod_scan_imp_opts(tail(tail(opts)), hasas, True, xa_mod_prescan_exp_syms(nth(1, opts), onlyset))
                else:
                    return [True, None, None]
            else:
                return [True, None, None]

# Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`.
def xa_mod_put_imp_tdecls(ks, typmap, hasonly, onlyset, stbl):
    if (ks is None):
        return stbl
    else:
        k = head(ks)
        if (al_truthy(hasonly) and (xa_sb_has_p(k, onlyset) is None)):
            return xa_mod_put_imp_tdecls(tail(ks), typmap, hasonly, onlyset, stbl)
        else:
            ar = tail(xa_avl_get(k, typmap))
            return xa_mod_put_imp_tdecls(tail(ks), typmap, hasonly, onlyset, xa_avl_put(("__typ_decl:" + k), [True, ar, None], stbl))

# Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope.
def xa_mod_scan_imp_decls(impform, mod_exptyps, decls):
    if (al_truthy(xa_proper_list_p(impform)) and pairp(tail(impform)) and symbolp(nth(1, impform))):
        tname = string_downcase(str(nth(1, impform)))
        mhit = xa_avl_get(tname, mod_exptyps)
        if (mhit is None):
            return decls
        else:
            opts = xa_mod_scan_imp_opts(tail(tail(impform)), None, None, None)
            hasas = nth(0, opts)
            hasonly = nth(1, opts)
            onlyset = nth(2, opts)
            exptyps = tail(mhit)
            if al_truthy(hasas):
                return decls
            else:
                return xa_mod_put_imp_tdecls(xa_avl_keys_stk([exptyps], None), exptyps, hasonly, onlyset, decls)
    else:
        return decls

# Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
# nested modules and a `/` in a definition, type, trait, variant or field name.
def xa_mod_scan_body(body, mname, exps, defmap, typmap, adtset, field_decls, mod_exptyps):
    if (body is None):
        return [reverse(exps), defmap, typmap, adtset]
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                raise RuntimeError("Module error: nested modules are not allowed")
            elif al_equal(hn, "import"):
                return xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, xa_mod_scan_imp_decls(f, mod_exptyps, field_decls), mod_exptyps)
            elif al_equal(hn, "export"):
                if (xa_proper_list_p(f) is None):
                    raise RuntimeError(("Module error: invalid export form in module " + mname))
                else:
                    return xa_mod_scan_body(tail(body), mname, xa_mod_add_exports_loop(tail(f), mname, exps), defmap, typmap, adtset, field_decls, mod_exptyps)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                hdr = nth(1, f)
                nm = (
                    (
                        lambda hi:
                            xa_mod_check_no_slash_sym(head(hdr), (hn + " in module " + mname))
                    )(xa_parse_fn_hdr(hdr, "Function error"))
                    if pairp(hdr)
                    else xa_mod_check_no_slash_sym(hdr, (hn + " in module " + mname))
                )
                return xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(nm, True, defmap), typmap, adtset, field_decls, mod_exptyps)
            elif al_equal(hn, "defmacro"):
                nm = xa_mod_check_no_slash_sym(nth(1, f), (hn + " in module " + mname))
                return xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(nm, True, defmap), typmap, adtset, field_decls, mod_exptyps)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                if (pairp(tail(f)) is None):
                    raise RuntimeError(("Module error: invalid struct in module " + mname))
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                    sname = nth(0, hinfo)
                    _chk = (
                        raise_err(("Module error: struct name cannot contain '/': " + sname))
                        if (string_find(sname, "/", 0) >= 0)
                        else True
                    )
                    _bchk = xa_mod_chk_type_name(sname, mname)
                    _pchk = (True if al_truthy(xa_proper_list_p(f)) else raise_err("Struct error: malformed struct form"))
                    mp = xa_split_mod_prefix(sname)
                    tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                    stbl = xa_mod_put_tdecls(xa_avl_keys_stk([typmap], None), typmap, field_decls)
                    fields = xa_mac_struct_fields_in_with(f, stbl, tpset)
                    _fchk = xa_mod_chk_no_slash_names(fields)
                    d0 = xa_avl_put(
                        sname,
                        True,
                        xa_avl_put(("make-" + sname), True, xa_avl_put((sname + "-p"), True, defmap))
                    )
                    d1 = xa_mod_add_struct_defs(sname, fields, d0)
                    return xa_mod_scan_body(tail(body), mname, exps, d1, xa_avl_put(sname, nth(1, hinfo), typmap), adtset, field_decls, mod_exptyps)
            elif al_equal(hn, "data"):
                if (pairp(tail(f)) is None):
                    raise RuntimeError(("Module error: invalid data type in module " + mname))
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                    tname = nth(0, hinfo)
                    _chk = (
                        raise_err(("Module error: data name cannot contain '/': " + tname))
                        if (string_find(tname, "/", 0) >= 0)
                        else True
                    )
                    _bchk = xa_mod_chk_type_name(tname, mname)
                    d0 = xa_avl_put(tname, True, xa_avl_put((tname + "-p"), True, defmap))
                    res = xa_mod_add_data_vars(tname, tail(tail(f)), d0, adtset, mname)
                    return xa_mod_scan_body(tail(body), mname, exps, head(res), xa_avl_put(tname, nth(1, hinfo), typmap), tail(res), field_decls, mod_exptyps)
            elif al_equal(hn, "type"):
                if ((xa_proper_list_p(f) is None) or (not al_equal(xa_list_len(f), 3))):
                    raise RuntimeError("Type error: expected (type Name Target)")
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                    tname = nth(0, hinfo)
                    _chk = (
                        raise_err(("Module error: type alias name cannot contain '/': " + tname))
                        if (string_find(tname, "/", 0) >= 0)
                        else True
                    )
                    _bchk = xa_mod_chk_type_name(tname, mname)
                    return xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(tname, True, defmap), xa_avl_put(tname, nth(1, hinfo), typmap), adtset, field_decls, mod_exptyps)
            elif al_equal(hn, "trait"):
                return xa_mod_scan_body(tail(body), mname, exps, xa_mod_add_trait_defs(cons(xa_mod_trait_decl_name(f, mname), xa_mod_trait_method_names(tail(tail(f)), mname, None)), defmap), xa_trat_mod_assoc_types(f, typmap), adtset, field_decls, mod_exptyps)
            else:
                return xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, field_decls, mod_exptyps)
        else:
            return xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, field_decls, mod_exptyps)

# Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set.
def xa_mod_verify_exports(exps, defmap, mname, acc):
    if (exps is None):
        return acc
    else:
        e = head(exps)
        if (xa_sb_has_p(e, defmap) is None):
            raise RuntimeError(("Module error: exported symbol " + (e + (" is not defined in module " + mname))))
        else:
            return xa_mod_verify_exports(tail(exps), defmap, mname, xa_avl_put(e, True, acc))

# Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks.
def xa_mod_macro_names(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "defmacro") and
            pairp(tail(f)) and
            symbolp(nth(1, f))):
            return xa_mod_macro_names(tail(body), xa_avl_put(string_downcase(str(nth(1, f))), True, acc))
        else:
            return xa_mod_macro_names(tail(body), acc)

# Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols.
def xa_mod_collect_loop(forms, modmap, topdefs, toptypes, topadt, global_decls, mod_exptyps):
    if (forms is None):
        return [modmap, topdefs, toptypes, topadt]
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                if ((xa_proper_list_p(f) is None) or (pairp(tail(f)) is None) or (symbolp(nth(1, f)) is None)):
                    raise RuntimeError("Module error: expected (module name ...)")
                else:
                    mname = string_downcase(str(nth(1, f)))
                    if (xa_mod_valid_name_p(mname) is None):
                        raise RuntimeError(("Module error: invalid module name " + str(nth(1, f))))
                    elif (not (xa_sb_has_p(mname, modmap) is None)):
                        raise RuntimeError(("Module error: duplicate module " + mname))
                    else:
                        pretyps = xa_mod_prescan_types(tail(tail(f)), None)
                        sc = xa_mod_scan_body(tail(tail(f)), mname, None, None, pretyps, None, global_decls, mod_exptyps)
                        exps = xa_mod_add_trait_exports(nth(0, sc), xa_mod_trait_exp_map(tail(tail(f)), mname, None), None)
                        defmap = nth(1, sc)
                        typmap = nth(2, sc)
                        adtset = nth(3, sc)
                        expmap = xa_mod_verify_exports(exps, defmap, mname, None)
                        mrec = [expmap, defmap, typmap, adtset, xa_mod_macro_names(tail(tail(f)), None)]
                        return xa_mod_collect_loop(tail(forms), xa_avl_put(mname, mrec, modmap), topdefs, toptypes, topadt, global_decls, mod_exptyps)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                hdr = nth(1, f)
                nm = (
                    (lambda hi: xa_mod_check_no_slash_sym(head(hdr), hn))(xa_parse_fn_hdr(hdr, "Function error"))
                    if pairp(hdr)
                    else xa_mod_check_no_slash_sym(hdr, hn)
                )
                return xa_mod_collect_loop(tail(forms), modmap, xa_avl_put(nm, True, topdefs), toptypes, topadt, global_decls, mod_exptyps)
            elif al_equal(hn, "defmacro"):
                nm = xa_mod_check_no_slash_sym(nth(1, f), hn)
                return xa_mod_collect_loop(tail(forms), modmap, xa_avl_put(nm, True, topdefs), toptypes, topadt, global_decls, mod_exptyps)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sname = nth(0, hinfo)
                _chk = (
                    raise_err(("Module error: identifier cannot contain '/': " + sname))
                    if (string_find(sname, "/", 0) >= 0)
                    else True
                )
                return xa_mod_collect_loop(tail(forms), modmap, topdefs, xa_avl_put(sname, nth(1, hinfo), toptypes), topadt, global_decls, mod_exptyps)
            elif al_equal(hn, "data"):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tname = nth(0, hinfo)
                _chk = (
                    raise_err(("Module error: identifier cannot contain '/': " + tname))
                    if (string_find(tname, "/", 0) >= 0)
                    else True
                )
                res = xa_mod_add_data_vars(tname, tail(tail(f)), topdefs, topadt, "")
                return xa_mod_collect_loop(tail(forms), modmap, head(res), xa_avl_put(tname, nth(1, hinfo), toptypes), tail(res), global_decls, mod_exptyps)
            elif al_equal(hn, "type"):
                if ((xa_proper_list_p(f) is None) or (not al_equal(xa_list_len(f), 3))):
                    raise RuntimeError("Type error: expected (type Name Target)")
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                    tname = nth(0, hinfo)
                    _chk = (
                        raise_err(("Module error: identifier cannot contain '/': " + tname))
                        if (string_find(tname, "/", 0) >= 0)
                        else True
                    )
                    return xa_mod_collect_loop(tail(forms), modmap, topdefs, xa_avl_put(tname, nth(1, hinfo), toptypes), topadt, global_decls, mod_exptyps)
            else:
                return xa_mod_collect_loop(tail(forms), modmap, topdefs, toptypes, topadt, global_decls, mod_exptyps)
        else:
            return xa_mod_collect_loop(tail(forms), modmap, topdefs, toptypes, topadt, global_decls, mod_exptyps)

# Validates an `:only (...)` import list against the target module's export table.
def xa_mod_parse_only_list(syms, tname, expmap, onlyset):
    if (syms is None):
        return onlyset
    else:
        s = xa_mod_check_no_slash_sym(head(syms), (":only import of " + tname))
        if (xa_sb_has_p(s, expmap) is None):
            raise RuntimeError(("Module error: symbol " + (s + (" is not exported by module " + tname))))
        else:
            return xa_mod_parse_only_list(tail(syms), tname, expmap, xa_avl_put(s, True, onlyset))

# Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
# unknown options.
def xa_mod_parse_imp_opts(opts, tname, expmap, alias, onlyset, hasonly):
    if (opts is None):
        return [alias, onlyset, hasonly]
    else:
        kw = head(opts)
        if (symbolp(kw) is None):
            raise RuntimeError(("Module error: invalid import option in import of " + tname))
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if (not (alias is None)):
                    raise RuntimeError(("Module error: duplicate :as option in import of " + tname))
                elif ((pairp(tail(opts)) is None) or (symbolp(nth(1, opts)) is None)):
                    raise RuntimeError(("Module error: invalid :as option in import of " + tname))
                else:
                    al = string_downcase(str(nth(1, opts)))
                    if (xa_mod_valid_seg_p(al) is None):
                        raise RuntimeError(("Module error: invalid import alias " + str(nth(1, opts))))
                    else:
                        return xa_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
            elif al_equal(ks, ":only"):
                if (al_truthy(hasonly) or (pairp(tail(opts)) is None) or (xa_proper_list_p(nth(1, opts)) is None)):
                    raise RuntimeError(("Module error: invalid :only option in import of " + tname))
                else:
                    os = xa_mod_parse_only_list(nth(1, opts), tname, expmap, None)
                    return xa_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, os, True)
            else:
                raise RuntimeError(("Module error: unknown import option " + ks))

# Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
# isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
# other imports.
def xa_mod_bind_unqual_keys(keys, tname, curmod, localdefs, unqual, macset, partial):
    if (keys is None):
        return unqual
    else:
        k = head(keys)
        if ((partial is None) and (not (curmod is None)) and (not (xa_sb_has_p(k, localdefs) is None))):
            raise RuntimeError(("Module error: ambiguous import of " + (k + (" conflicts with local definition in " + curmod))))
        else:
            _mclash = (True if ((not (partial is None)) or (not (curmod is None)) or (xa_sb_has_p(k, localdefs) is None)) else (raise_err(("Module error: local definition of " + (k + (" conflicts with imported macro " + (tname + ("/" + k)))))) if (not (xa_sb_has_p(k, macset) is None)) else raise_err(("Module error: top-level definition of " + (k + (" conflicts with imported " + (tname + ("/" + k))))))))
            prev = xa_avl_get(k, unqual)
            nq = (tname + ("/" + k))
            if ((not (prev is None)) and (not al_equal(tail(tail(prev)), nq))):
                raise RuntimeError(("Module error: ambiguous unqualified import of " + (k + (" from " + (head(tail(prev)) + (" and " + tname))))))
            else:
                return xa_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, xa_avl_put(k, cons(tname, nq), unqual), macset, partial)

# Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets).
def xa_mod_avl_union(ks, dst):
    if (ks is None):
        return dst
    else:
        return xa_mod_avl_union(tail(ks), xa_avl_put(head(ks), True, dst))

# Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet.
def xa_mod_parse_deferred_imp_opts(opts, tname, alias, hasonly):
    if (opts is None):
        return alias
    else:
        kw = head(opts)
        if (symbolp(kw) is None):
            raise RuntimeError(("Module error: invalid import option in import of " + tname))
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if (not (alias is None)):
                    raise RuntimeError(("Module error: duplicate :as option in import of " + tname))
                elif ((pairp(tail(opts)) is None) or (symbolp(nth(1, opts)) is None)):
                    raise RuntimeError(("Module error: invalid :as option in import of " + tname))
                else:
                    al = string_downcase(str(nth(1, opts)))
                    if (xa_mod_valid_seg_p(al) is None):
                        raise RuntimeError(("Module error: invalid import alias " + str(nth(1, opts))))
                    else:
                        return xa_mod_parse_deferred_imp_opts(tail(tail(opts)), tname, al, hasonly)
            elif al_equal(ks, ":only"):
                if (al_truthy(hasonly) or (pairp(tail(opts)) is None) or (xa_proper_list_p(nth(1, opts)) is None)):
                    raise RuntimeError(("Module error: invalid :only option in import of " + tname))
                else:
                    return xa_mod_parse_deferred_imp_opts(tail(tail(opts)), tname, alias, True)
            else:
                raise RuntimeError(("Module error: unknown import option " + ks))

# Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
# alias/unqualified maps.
def xa_mod_process_import(impform, curmod, localdefs, unqual, aliases, modmap, partial):
    if ((xa_proper_list_p(impform) is None) or
        (pairp(tail(impform)) is None) or
        (symbolp(nth(1, impform)) is None)):
        raise RuntimeError("Module error: invalid import declaration")
    else:
        tname = string_downcase(str(nth(1, impform)))
        if (xa_mod_valid_name_p(tname) is None):
            raise RuntimeError(("Module error: invalid module name " + str(nth(1, impform))))
        elif ((not (curmod is None)) and al_equal(tname, curmod)):
            raise RuntimeError(("Module error: module cannot import itself: " + curmod))
        else:
            mhit = xa_avl_get(tname, modmap)
            if (mhit is None):
                if (partial is None):
                    raise RuntimeError(("Module error: unknown module " + tname))
                else:
                    alias = xa_mod_parse_deferred_imp_opts(tail(tail(impform)), tname, None, None)
                    apfx = (tname if (alias is None) else alias)
                    aprev = xa_avl_get(apfx, aliases)
                    if ((not (aprev is None)) and (not al_equal(head(tail(aprev)), tname))):
                        raise RuntimeError(("Module error: duplicate import alias " + apfx))
                    else:
                        return cons(unqual, xa_avl_put(apfx, [tname, None, None, True], aliases))
            else:
                mrec = tail(mhit)
                expmap = nth(0, mrec)
                opts = xa_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, None, None)
                alias = nth(0, opts)
                onlyset = nth(1, opts)
                hasonly = nth(2, opts)
                allowed = (onlyset if al_truthy(hasonly) else expmap)
                qallowed = (expmap if (alias is None) else allowed)
                apfx = (tname if (alias is None) else alias)
                aprev = xa_avl_get(apfx, aliases)
                if ((not (aprev is None)) and (not al_equal(head(tail(aprev)), tname))):
                    raise RuntimeError(("Module error: duplicate import alias " + apfx))
                else:
                    mqallowed = (
                        qallowed
                        if (aprev is None)
                        else xa_mod_avl_union(xa_avl_keys_stk([nth(1, tail(aprev))], None), qallowed)
                    )
                    naliases = xa_avl_put(apfx, [tname, mqallowed, expmap], aliases)
                    if (alias is None):
                        keys = xa_avl_keys_stk([allowed], None)
                        nunqual = xa_mod_bind_unqual_keys(keys, tname, curmod, localdefs, unqual, nth(4, mrec), partial)
                        return cons(nunqual, naliases)
                    else:
                        return cons(unqual, naliases)

# Tests whether a module exports a declared `struct` or `data` type of the given name.
def xa_mod_is_exported_type_p(tmod, nm, modmap):
    mhit = xa_avl_get(tmod, modmap)
    if (mhit is None):
        return None
    else:
        mrec = tail(mhit)
        return (
            al_bool((not (xa_sb_has_p(nm, nth(0, mrec)) is None))) and
            al_bool((not (xa_sb_has_p(nm, nth(2, mrec)) is None)))
        )

# Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported.
def xa_mod_exported_type_arity(tmod, nm, modmap):
    mhit = xa_avl_get(tmod, modmap)
    if (mhit is None):
        return None
    else:
        mrec = tail(mhit)
        if (xa_sb_has_p(nm, nth(0, mrec)) is None):
            return None
        else:
            thit = xa_avl_get(nm, nth(2, mrec))
            if (thit is None):
                return None
            else:
                return tail(thit)

# Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table.
def xa_mod_is_nullary_adt_p(nm, adtset):
    hit = xa_avl_get(nm, adtset)
    return (al_bool((not (hit is None))) and al_eq(tail(hit), sym("nullary")))

# Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
# pattern variable).
def xa_mod_is_adt_ctor_p(nm, unqual, env):
    curmod = nth(0, env)
    adtset = nth(3, env)
    modmap = nth(6, env)
    if ((not (curmod is None)) and al_truthy(xa_mod_is_nullary_adt_p(nm, adtset))):
        return True
    else:
        uhit = xa_avl_get(nm, unqual)
        if (uhit is None):
            return None
        else:
            tmod = head(tail(uhit))
            mhit = xa_avl_get(tmod, modmap)
            if (mhit is None):
                return None
            else:
                mrec = tail(mhit)
                return (
                    xa_mod_is_nullary_adt_p(nm, nth(3, mrec))
                    if (not (xa_sb_has_p(nm, nth(0, mrec)) is None))
                    else None
                )

# Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports.
def xa_mod_rw_sym(s, lex, istype, env):
    if (symbolp(s) is None):
        return s
    else:
        nm = string_downcase(str(s))
        if (al_equal(nm, "/") or al_equal(nm, "fx/") or al_equal(nm, "f64/")):
            return s
        elif ((istype is None) and (not (xa_sb_has_p(nm, lex) is None))):
            return s
        elif (al_truthy(istype) and (not (xa_sb_has_p(nm, lex) is None))):
            return s
        else:
            curmod = nth(0, env)
            defmap = nth(1, env)
            typmap = nth(2, env)
            unqual = nth(4, env)
            aliases = nth(5, env)
            modmap = nth(6, env)
            sl = xa_mod_last_slash(nm, 0, -1)
            if (sl >= 0):
                pfx = al_sub(nm, 0, sl)
                mem = al_sub(nm, (sl + 1), al_len(nm))
                if (al_equal(al_len(pfx), 0) or al_equal(al_len(mem), 0)):
                    raise RuntimeError(("Module error: invalid qualified symbol " + nm))
                else:
                    ahit = xa_avl_get(pfx, aliases)
                    if (ahit is None):
                        mhit = xa_avl_get(pfx, modmap)
                        if (mhit is None):
                            raise RuntimeError(("Module error: undefined alias " + (pfx + (" in " + nm))))
                        elif (xa_sb_has_p(mem, nth(0, tail(mhit))) is None):
                            raise RuntimeError(("Module error: symbol " + (mem + (" is not exported by module " + pfx))))
                        else:
                            raise RuntimeError(("Module error: module " + (pfx + (" is not imported for " + nm))))
                    else:
                        rec = tail(ahit)
                        tm = nth(0, rec)
                        if (pairp(tail(tail(tail(rec)))) and al_truthy(nth(3, rec))):
                            return string_to_symbol((tm + ("/" + mem)))
                        elif (xa_sb_has_p(mem, nth(2, rec)) is None):
                            raise RuntimeError(("Module error: symbol " + (mem + (" is not exported by module " + tm))))
                        elif (xa_sb_has_p(mem, nth(1, rec)) is None):
                            raise RuntimeError(("Module error: symbol " + (mem + (" is not imported from module " + tm))))
                        else:
                            return string_to_symbol((tm + ("/" + mem)))
            elif al_truthy(istype):
                if ((not (curmod is None)) and (not (xa_sb_has_p(nm, typmap) is None))):
                    return string_to_symbol((curmod + ("/" + nm)))
                else:
                    uhit = xa_avl_get(nm, unqual)
                    if ((not (uhit is None)) and al_truthy(xa_mod_is_exported_type_p(head(tail(uhit)), nm, modmap))):
                        return string_to_symbol(tail(tail(uhit)))
                    else:
                        return s
            elif ((not (curmod is None)) and (not (xa_sb_has_p(nm, defmap) is None))):
                return string_to_symbol((curmod + ("/" + nm)))
            else:
                uhit = xa_avl_get(nm, unqual)
                if (not (uhit is None)):
                    return string_to_symbol(tail(tail(uhit)))
                else:
                    return s

# Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting.
def xa_mod_rw_type_list(xs, tpset, env, kstk):
    if (xs is None):
        return xa_mod_rw_type_cont(None, tpset, env, kstk)
    else:
        return xa_mod_rw_type_eval(head(xs), tpset, env, cons([0, None, tail(xs)], kstk))

# Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
# type parameters.
def xa_mod_rw_type_eval(texpr, tpset, env, kstk):
    if symbolp(texpr):
        s = str(texpr)
        if ((al_len(s) > 1) and (al_equal(al_at(s, 0), 33) or al_equal(al_at(s, 0), 38))):
            return xa_mod_rw_type_cont(xa_nt_mod_rw_prefixed(texpr, tpset, env), tpset, env, kstk)
        else:
            return xa_mod_rw_type_cont(xa_mod_rw_sym(texpr, tpset, True, env), tpset, env, kstk)
    elif (pairp(texpr) and
        symbolp(head(texpr)) and
        al_equal(string_downcase(str(head(texpr))), "dyn") and
        pairp(tail(texpr)) and
        (tail(tail(texpr)) is None)):
        return xa_mod_rw_type_cont([head(texpr), xa_mod_rw_dyn_spec(nth(1, texpr), tpset, env)], tpset, env, kstk)
    elif (pairp(texpr) and al_truthy(xa_proper_list_p(texpr))):
        return xa_mod_rw_type_list(texpr, tpset, env, kstk)
    else:
        return xa_mod_rw_type_cont(texpr, tpset, env, kstk)

# Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
# types (effect arguments stay as written) through the type scope.
def xa_mod_rw_dyn_spec(spec, tpset, env):
    if symbolp(spec):
        return xa_mod_rw_sym(spec, None, None, env)
    elif (pairp(spec) and al_truthy(xa_proper_list_p(spec)) and symbolp(head(spec))):
        return cons(xa_mod_rw_sym(head(spec), None, None, env), xa_mod_rw_type_all(tail(spec), tpset, env, None))
    else:
        return spec

# Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists.
def xa_mod_rw_type_cont(val, tpset, env, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        ndone = cons(val, nth(1, fr))
        todo = nth(2, fr)
        if (todo is None):
            return xa_mod_rw_type_cont(reverse(ndone), tpset, env, rem)
        else:
            return xa_mod_rw_type_eval(head(todo), tpset, env, cons([0, ndone, tail(todo)], rem))

# Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
# scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
def xa_mod_rw_type(texpr, tpset, env):
    return xa_mod_rw_type_lex(texpr, tpset, env, None)

# `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
# as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
# shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
# nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
# types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
# `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
# or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
# same name.
def xa_mod_rw_type_lex(texpr, tpset, env, lex):
    if al_truthy(xa_mod_wrap_type_p(texpr)):
        return cons(head(texpr), xa_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None))
    elif al_truthy(xa_rec_type_p(texpr)):
        return cons(head(texpr), xa_mod_rw_rec_items(tail(texpr), tpset, env, lex, None))
    elif al_truthy(xa_mod_ctr_type_p(texpr, env)):
        return cons(
            xa_mod_rw_type_eval(head(texpr), tpset, env, None),
            xa_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None)
        )
    elif al_truthy(xa_mod_rspec_shape_p(texpr)):
        return xa_mod_rw_rtype(texpr, tpset, env, lex)
    else:
        return xa_mod_rw_type_eval(texpr, tpset, env, None)

# True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
# `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
def xa_mod_ctr_type_p(texpr, env):
    return (
        al_bool((not (xa_ref_ctr_parts(texpr, None) is None))) and
        al_bool((xa_mod_type_arity(head(texpr), env) is None))
    )

# True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
# (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
# checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
# `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
def xa_mod_ctr_spec_p(texpr, tpset, env):
    return (
        xa_mod_spec_leaf_p(tail(texpr), tpset, env, 0)
        if al_truthy(xa_mod_ctr_type_p(texpr, env))
        else None
    )

# Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it).
def xa_mod_spec_leaf_p(stk, tpset, env, n):
    if ((pairp(stk) is None) or (n > 4096)):
        return None
    else:
        u = head(xa_ref_unwrap_opt(head(stk), 0))
        if (al_truthy(xa_mod_rspec_shape_p(u)) and al_equal(xa_mod_rspec_kind(u, tpset, env), 2)):
            return True
        elif al_truthy(xa_rec_type_p(u)):
            return xa_mod_spec_leaf_p(xa_ref_rec_leaves([u], tail(stk)), tpset, env, (n + 1))
        elif al_truthy(xa_mod_ctr_type_p(u, env)):
            return xa_mod_spec_leaf_p(xa_append_fast(tail(u), tail(stk)), tpset, env, (n + 1))
        else:
            return xa_mod_spec_leaf_p(tail(stk), tpset, env, (n + 1))

# Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
# `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
# plain type, as before; an improper tail stays verbatim for the record validator.
def xa_mod_rw_rec_items(items, tpset, env, lex, acc):
    if (pairp(items) is None):
        return xa_rev_prepend(acc, items)
    else:
        a = head(items)
        n = (xa_list_len(a) if (pairp(a) and al_truthy(xa_proper_list_p(a))) else 0)
        return xa_mod_rw_rec_items(tail(items), tpset, env, lex, cons(
            ([xa_mod_rw_type_eval(head(a), tpset, env, None), xa_mod_rw_type_lex(nth(1, a), tpset, env, lex)] if al_equal(n, 2) else ([
                xa_mod_rw_type_eval(head(a), tpset, env, None),
                xa_mod_rw_type_eval(nth(1, a), tpset, env, None),
                xa_mod_rw_type_lex(nth(2, a), tpset, env, lex)
            ] if al_equal(n, 3) else xa_mod_rw_type_eval(a, tpset, env, None))),
            acc
        ))

# Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
# call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
def xa_mod_rspec_shape_p(texpr):
    return (
        (
            (
                (
                    (
                        (xa_ref_preds_shape_p(tail(tail(texpr))) if al_truthy(xa_proper_list_p(texpr)) else None)
                        if pairp(tail(tail(texpr)))
                        else None
                    )
                    if symbolp(nth(1, texpr))
                    else None
                )
                if pairp(tail(texpr))
                else None
            )
            if symbolp(head(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
# as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
# function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
# `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
# a refinement (a type application) is qualified as a plain type, exactly as before.
def xa_mod_rw_rtype(texpr, tpset, env, lex):
    if al_equal(xa_mod_rspec_kind(texpr, tpset, env), 2):
        return cons(
            xa_mod_rw_type_eval(head(texpr), tpset, env, None),
            cons(
                nth(1, texpr),
                xa_mod_rw_exprs(tail(tail(texpr)), xa_avl_put(xa_ref_low(nth(1, texpr)), True, lex), env)
            )
        )
    else:
        return xa_mod_rw_type_eval(texpr, tpset, env, None)

# `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
# and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
# a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
# A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
# read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
# into a type application that qualified the binder or left the module helper unbound.
def xa_mod_rspec_kind(texpr, tpset, env):
    ar = xa_mod_type_arity(head(texpr), env)
    top = xa_nth_safe(12, env)
    if (numberp(ar) and (ar > 0)):
        return 0
    else:
        m = xa_mod_merge_arities(xa_avl_keys_stk([top], None), top, xa_mod_all_types_env(env))
        return xa_ref_spec_kind(
            texpr,
            (xa_avl_put(xa_ref_low(head(texpr)), 0, m) if al_equal(ar, 0) else m),
            tpset
        )

# Adds each type arity of `src` that the module map `acc` does not already carry.
def xa_mod_merge_arities(ks, src, acc):
    if (ks is None):
        return acc
    elif (not (xa_avl_get(head(ks), acc) is None)):
        return xa_mod_merge_arities(tail(ks), src, acc)
    else:
        return xa_mod_merge_arities(tail(ks), src, xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), acc))

# Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
# accessor and updater contracts all bind.
def xa_mod_field_lex(sp):
    if (symbolp(head(sp)) and (not (head(sp) is None))):
        return xa_avl_put(xa_ref_low(head(sp)), True, None)
    else:
        return None

# Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
# binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
def xa_mod_rw_field_tail(sp, env):
    tl = tail(tail(sp))
    if (pairp(tl) and
        (tail(tl) is None) and
        pairp(head(tl)) and
        symbolp(head(sp)) and
        (not (head(sp) is None))):
        return [xa_mod_rw_expr(head(tl), xa_mod_field_lex(sp), env)]
    else:
        return tl

# `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
# has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
# helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
# `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
# key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
# item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
# plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
# `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
def xa_mtp_rtype(texpr, tpset, mlex, env, sc):
    if (pairp(texpr) and
        al_truthy(xa_proper_list_p(texpr)) and
        al_truthy(xa_mtp_hole_p(head(texpr))) and
        al_truthy(xa_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(
            xa_mtp_hole(head(texpr), mlex, env),
            xa_mtp_hole_items(tail(texpr), tpset, mlex, env, sc, None)
        )
    elif (al_truthy(xa_mod_wrap_type_p(texpr)) and al_truthy(xa_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(head(texpr), xa_mtp_wrap_types(tail(texpr), tpset, mlex, env, sc, None))
    elif (al_truthy(xa_rec_type_p(texpr)) and
        al_truthy(xa_proper_list_p(texpr)) and
        al_truthy(xa_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(head(texpr), xa_mtp_rec_items(tail(texpr), tpset, mlex, env, sc, None))
    elif (al_truthy(xa_mod_ctr_type_p(texpr, env)) and al_truthy(xa_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(
            xa_mtp_type(head(texpr), tpset, mlex, env),
            xa_mtp_wrap_types(tail(texpr), tpset, mlex, env, sc, None)
        )
    elif (al_truthy(xa_mod_rspec_shape_p(texpr)) and al_equal(xa_mod_rspec_kind(texpr, tpset, env), 2)):
        return cons(
            xa_mtp_type(head(texpr), tpset, mlex, env),
            cons(
                nth(1, texpr),
                xa_mtp_list(tail(tail(texpr)), xa_mtp_bind(nth(1, texpr), sc), mlex, env, tpset)
            )
        )
    else:
        return xa_mtp_type(texpr, tpset, mlex, env)

# Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
# `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
# `sc`.
def xa_mtp_hole_items(items, tpset, mlex, env, sc, acc):
    if (pairp(items) is None):
        return reverse(acc)
    else:
        a = head(items)
        return xa_mtp_hole_items(tail(items), tpset, mlex, env, sc, cons(
            (
                head(xa_mtp_rec_items([a], tpset, mlex, env, sc, None))
                if (pairp(a) and al_truthy(xa_proper_list_p(a)) and (not (xa_rec_kw_name(head(a)) is None)))
                else xa_mtp_rtype(a, tpset, mlex, env, sc)
            ),
            acc
        ))

# Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
# template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
# template type, as before.
def xa_mtp_rec_items(items, tpset, mlex, env, sc, acc):
    if (pairp(items) is None):
        return reverse(acc)
    else:
        a = head(items)
        n = (
            xa_list_len(a)
            if (pairp(a) and (xa_mtp_hole_p(a) is None) and al_truthy(xa_proper_list_p(a)))
            else 0
        )
        return xa_mtp_rec_items(tail(items), tpset, mlex, env, sc, cons(
            ([xa_mtp_type(head(a), tpset, mlex, env), xa_mtp_rtype(nth(1, a), tpset, mlex, env, sc)] if al_equal(n, 2) else ([
                xa_mtp_type(head(a), tpset, mlex, env),
                xa_mtp_type(nth(1, a), tpset, mlex, env),
                xa_mtp_rtype(nth(2, a), tpset, mlex, env, sc)
            ] if al_equal(n, 3) else xa_mtp_type(a, tpset, mlex, env))),
            acc
        ))

# True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
# refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
def xa_mod_wrap_type_p(texpr):
    return (
        (
            (
                (
                    lambda hs:
                        ((al_equal(hs, "?") and al_bool((tail(tail(texpr)) is None))) or al_equal(hs, "values"))
                )(xa_ref_low2(head(texpr)))
                if pairp(tail(texpr))
                else None
            )
            if al_truthy(xa_proper_list_p(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope.
def xa_mod_rw_wrap_types(ts, tpset, env, lex, acc):
    if (pairp(ts) is None):
        return reverse(acc)
    else:
        return xa_mod_rw_wrap_types(tail(ts), tpset, env, lex, cons(xa_mod_rw_type_lex(head(ts), tpset, env, lex), acc))

# `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope.
def xa_mtp_wrap_types(ts, tpset, mlex, env, sc, acc):
    if (pairp(ts) is None):
        return reverse(acc)
    else:
        return xa_mtp_wrap_types(tail(ts), tpset, mlex, env, sc, cons(xa_mtp_rtype(head(ts), tpset, mlex, env, sc), acc))

# True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
# `xa-mtp-type` rewrites as one hole.
def xa_mtp_no_hole_tail_p(xs):
    if (pairp(xs) is None):
        return True
    elif al_truthy(xa_mtp_hole_p(xs)):
        return None
    else:
        return xa_mtp_no_hole_tail_p(tail(xs))

# Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
# pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
def xa_mod_pat_eval(pat, headp, env, pvars, kstk):
    if ((headp is None) and pairp(pat) and al_truthy(xa_mpat_rich_p(pat))):
        return xa_mod_pat_rich(pat, env, pvars, kstk)
    elif ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return xa_mod_pat_cont(pat, pvars, env, kstk)
    elif symbolp(pat):
        sn = string_downcase(str(pat))
        if (al_equal(sn, "_") or
            al_equal(sn, "nil") or
            al_equal(sn, "t") or
            (al_equal(sn, "else") and (kstk is None))):
            return xa_mod_pat_cont(pat, pvars, env, kstk)
        elif al_truthy(headp):
            return xa_mod_pat_cont(xa_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        elif ((xa_mod_last_slash(sn, 0, -1) >= 0) or al_truthy(xa_mod_is_adt_ctor_p(sn, nth(4, env), env))):
            return xa_mod_pat_cont(xa_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        elif ((xa_mod_is_nullary_adt_p(sn, nth(3, env)) is None) and
            (xa_avl_get(sn, nth(4, env)) is None) and
            al_truthy(xa_mod_is_nullary_adt_p(sn, xa_nth_safe(13, env)))):
            return xa_mod_pat_cont(pat, pvars, env, kstk)
        else:
            return xa_mod_pat_cont(pat, xa_avl_put(sn, True, pvars), env, kstk)
    elif (pairp(pat) is None):
        return xa_mod_pat_cont(pat, pvars, env, kstk)
    else:
        hd = head(pat)
        if (symbolp(hd) is None):
            return xa_mod_pat_cont(pat, pvars, env, kstk)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_mod_pat_cont(pat, pvars, env, kstk)
            elif (xa_proper_list_p(tail(pat)) is None):
                raise RuntimeError(("match: invalid or pattern" if al_equal(hn, "or") else "match: invalid pattern list"))
            else:
                nhd = (
                    hd
                    if (al_equal(hn, "cons") or al_equal(hn, "vec") or al_equal(hn, "list") or al_equal(hn, "or"))
                    else xa_mod_rw_sym(hd, None, None, env)
                )
                return xa_mod_pat_list(tail(pat), env, pvars, cons([0, [nhd]], kstk))

# Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
# as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
def xa_mod_pat_rich(pat, env, pvars, kstk):
    r = xa_mod_pat_rich_slots(xa_mpat_pslots_full(pat), env, pvars, pvars, None)
    return xa_mod_pat_cont(xa_mpat_pfill_full(pat, head(r)), tail(r), env, kstk)

# Rewrites the full slots of a rich pattern; returns `(values . pvars)`.
def xa_mod_pat_rich_slots(slots, env, lex, pvars, acc):
    if (slots is None):
        return cons(reverse(acc), pvars)
    else:
        s = head(slots)
        k = head(s)
        v = nth(1, s)
        if al_equal(k, "P"):
            r = xa_mod_pat_eval(v, None, env, pvars, None)
            return xa_mod_pat_rich_slots(tail(slots), env, lex, tail(r), cons(head(r), acc))
        elif al_equal(k, "B"):
            return xa_mod_pat_rich_slots(tail(slots), env, lex, xa_avl_put(string_downcase(str(v)), True, pvars), cons(v, acc))
        elif al_equal(k, "T"):
            return xa_mod_pat_rich_slots(tail(slots), env, lex, pvars, cons(xa_mod_rw_type(v, xa_nth_safe(11, env), env), acc))
        else:
            return xa_mod_pat_rich_slots(tail(slots), env, lex, pvars, cons(xa_mod_rw_expr(v, lex, env), acc))

# Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
# initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
def xa_mod_rw_bform(hd, hn, args, lex, env):
    if al_truthy(xa_str_in(hn, "if-match", "when-match")):
        if (pairp(args) and pairp(tail(args))):
            pr = xa_mod_pat_eval(head(args), None, env, lex, None)
            ne = xa_mod_rw_expr(nth(1, args), lex, env)
            nthen = xa_mod_rw_exprs((xa_list_head_n(tail(tail(args)), 1) if al_equal(hn, "if-match") else tail(tail(args))), tail(pr), env)
            nelse = (xa_mod_rw_exprs(xa_list_tail_safe(args, 3), lex, env) if al_equal(hn, "if-match") else None)
            return cons(hd, cons(head(pr), cons(ne, xa_append_fast(nthen, nelse))))
        else:
            return cons(hd, args)
    elif pairp(args):
        sr = xa_mod_rw_some_spec(head(args), lex, env)
        nthen = xa_mod_rw_exprs((xa_list_head_n(tail(args), 1) if al_equal(hn, "if-some") else tail(args)), tail(sr), env)
        nelse = (xa_mod_rw_exprs(xa_list_tail_safe(args, 2), lex, env) if al_equal(hn, "if-some") else None)
        return cons(hd, cons(head(sr), xa_append_fast(nthen, nelse)))
    else:
        return cons(hd, args)

# First `n` elements of a list.
def xa_list_head_n(xs, n):
    return xa_list_head_n_acc(xs, n, None)

# Worker of `xa-list-head-n`.
def xa_list_head_n_acc(xs, n, acc):
    if ((n <= 0) or (pairp(xs) is None)):
        return reverse(acc)
    else:
        return xa_list_head_n_acc(tail(xs), (n - 1), cons(head(xs), acc))

# Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`.
def xa_mod_rw_some_spec(spec, lex, env):
    if (pairp(spec) and symbolp(head(spec)) and (not (head(spec) is None))):
        return cons(
            cons(head(spec), xa_mod_rw_exprs(tail(spec), lex, env)),
            xa_avl_put(string_downcase(str(head(spec))), True, lex)
        )
    else:
        return xa_mod_rw_some_ents(spec, lex, env, None)

# Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders.
def xa_mod_rw_some_ents(bs, lex, env, acc):
    if (pairp(bs) is None):
        return cons(reverse(acc), lex)
    else:
        b = head(bs)
        lhs = (head(b) if pairp(b) else None)
        x = (head(lhs) if pairp(lhs) else lhs)
        nlhs = xa_mod_rw_bnd_pair(b, lex, None, env)
        nb = (cons(nlhs, xa_mod_rw_exprs(tail(b), lex, env)) if pairp(b) else b)
        return xa_mod_rw_some_ents(tail(bs), (xa_avl_put(string_downcase(str(x)), True, lex) if (symbolp(x) and (not (x is None))) else lex), env, cons(nb, acc))

# Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion.
def xa_mod_pat_list(xs, env, pvars, kstk):
    if (xs is None):
        return xa_mod_pat_cont(None, pvars, env, kstk)
    else:
        return xa_mod_pat_eval(head(xs), None, env, pvars, cons([1, None, tail(xs)], kstk))

# Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables.
def xa_mod_pat_cont(val, pvars, env, kstk):
    if (kstk is None):
        return cons(val, pvars)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), 0):
            return xa_mod_pat_cont(xa_append_fast(nth(1, fr), val), pvars, env, rem)
        else:
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_pat_cont(reverse(ndone), pvars, env, rem)
            else:
                return xa_mod_pat_eval(head(todo), None, env, pvars, cons([1, ndone, tail(todo)], rem))

# Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
# malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
# The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
# left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
def xa_mod_rw_bnd_pair(b, lex, tpset, env):
    if pairp(b):
        lhs = head(b)
        if (pairp(lhs) and pairp(tail(lhs))):
            tps = (xa_nth_safe(11, env) if (tpset is None) else tpset)
            slex = (
                xa_avl_put(string_downcase(str(head(lhs))), True, lex)
                if (symbolp(head(lhs)) and (not (head(lhs) is None)))
                else lex
            )
            return cons(head(lhs), cons(xa_mod_rw_type_lex(nth(1, lhs), tps, env, slex), tail(tail(lhs))))
        else:
            return lhs
    else:
        return b

# Explicit-stack helper rewriting a list of module expressions under the same lexical scope.
def xa_mod_rw_expr_list(xs, lex, env, kstk):
    if (xs is None):
        return xa_mod_rw_expr_cont(None, lex, env, kstk)
    else:
        return xa_mod_rw_expr_eval(head(xs), lex, env, cons([0, None, tail(xs), lex], kstk))

# Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list.
def xa_mod_lex_add_bnds(bnds, set_2):
    if (bnds is None):
        return set_2
    else:
        b = head(bnds)
        nm = (string_downcase(str(xa_mac_bnd_var(b))) if pairp(b) else string_downcase(str(b)))
        return xa_mod_lex_add_bnds(tail(bnds), xa_avl_put(nm, True, set_2))

# Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting.
def xa_mod_bnds_pair_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    else:
        b = head(xs)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            return xa_mod_bnds_pair_list_p(tail(xs))
        else:
            return None

# Tests whether `xs` is a proper (nil-terminated) list before module rewriting.
def xa_mod_proper_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    else:
        return xa_mod_proper_list_p(tail(xs))

# Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses).
def xa_mod_all_proper_pairs_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (pairp(head(xs)) and al_truthy(xa_mod_proper_list_p(tail(head(xs))))):
        return xa_mod_all_proper_pairs_p(tail(xs))
    else:
        return None

# ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
# whose result reaches a macro result) can become part of an expansion ----
# fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
# not positively know to be consumed as data). The only constructs that stop the flow are listed in
# xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
# the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
# templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
# set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
# Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
# macro-template flow.
def xa_mfl_consume_p(hn):
    return (
        al_equal(hn, "equal") or
        (
            al_equal(hn, "eq") or
            (
                al_equal(hn, "null") or
                (
                    al_equal(hn, "not") or
                    (
                        al_equal(hn, "pairp") or
                        (
                            al_equal(hn, "symbolp") or
                            (
                                al_equal(hn, "numberp") or
                                (
                                    al_equal(hn, "stringp") or
                                    (
                                        al_equal(hn, "atom") or
                                        (
                                            al_equal(hn, "length") or
                                            (
                                                al_equal(hn, "len") or
                                                (
                                                    al_equal(hn, "has") or
                                                    (
                                                        al_equal(hn, "map-has") or
                                                        (
                                                            al_equal(hn, "str") or
                                                            (
                                                                al_equal(hn, "cat") or
                                                                (
                                                                    al_equal(hn, "format-sexp") or
                                                                    (
                                                                        al_equal(hn, "error") or
                                                                        (
                                                                            al_equal(hn, "=") or
                                                                            (
                                                                                al_equal(hn, "<") or
                                                                                (
                                                                                    al_equal(hn, ">") or
                                                                                    (
                                                                                        al_equal(hn, "<=") or
                                                                                        (
                                                                                            al_equal(hn, ">=") or
                                                                                            (
                                                                                                al_equal(hn, "+") or
                                                                                                (
                                                                                                    al_equal(hn, "-") or
                                                                                                    (
                                                                                                        al_equal(hn, "*") or
                                                                                                        (
                                                                                                            al_equal(hn, "/") or
                                                                                                            (
                                                                                                                al_equal(hn, "mod") or
                                                                                                                (
                                                                                                                    al_equal(hn, "fx=") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "fx<") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "fx>") or
                                                                                                                            (al_equal(hn, "fx<=") or (al_equal(hn, "fx>=") or (al_equal(hn, "fx+") or al_equal(hn, "fx-"))))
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

# results are (parts of) their arguments: the arguments flow when the call's value does
def xa_mfl_derive_p(hn):
    return (
        al_equal(hn, "car") or
        (
            al_equal(hn, "cdr") or
            (
                al_equal(hn, "cadr") or
                (
                    al_equal(hn, "cddr") or
                    (
                        al_equal(hn, "caar") or
                        (
                            al_equal(hn, "nth") or
                            (
                                al_equal(hn, "first") or
                                (
                                    al_equal(hn, "second") or
                                    (al_equal(hn, "third") or (al_equal(hn, "rest") or al_equal(hn, "last")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output.
def xa_mfl_lookup_p(hn):
    return (
        al_equal(hn, "assoc") or
        (al_equal(hn, "member") or (al_equal(hn, "map-get") or al_equal(hn, "get")))
    )

# Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis.
def xa_mfl_memq(x, xs):
    if (xs is None):
        return None
    elif al_eq(x, head(xs)):
        return True
    else:
        return xa_mfl_memq(x, tail(xs))

# Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration.
def xa_mfl_name_in_p(v, fv):
    return (
        symbolp(v) and
        (
            al_bool((not (v is None))) and
            al_bool((not (xa_sb_has_p(string_downcase(str(v)), fv) is None)))
        )
    )

# Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`.
def xa_mfl_names_in_p(vs, fv):
    if (pairp(vs) is None):
        return None
    elif al_truthy(xa_mfl_name_in_p(head(vs), fv)):
        return True
    else:
        return xa_mfl_names_in_p(tail(vs), fv)

# Recognizes `(quote ...)` forms during macro-hygiene flow analysis.
def xa_mfl_quote_form_p(x):
    return (
        pairp(x) and
        (symbolp(head(x)) and (al_equal(string_downcase(str(head(x))), "quote") and pairp(tail(x))))
    )

# Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders.
def xa_mfl_definer_quote_p(x):
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "def") or
                        (
                            al_equal(s, "defun") or
                            (al_equal(s, "def-") or (al_equal(s, "defun-local") or al_equal(s, "defmacro")))
                        )
                    )
            )(string_downcase(str(nth(1, x))))
            if symbolp(nth(1, x))
            else None
        )
        if al_truthy(xa_mfl_quote_form_p(x))
        else None
    )

# Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis.
def xa_mfl_sub(e, fl, fv, acc):
    return xa_mfl_expr(e, fl, fv, acc)

# Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`.
def xa_mfl_list(xs, fl, fv, acc):
    if pairp(xs):
        return xa_mfl_list(tail(xs), fl, fv, xa_mfl_sub(head(xs), fl, fv, acc))
    else:
        return acc

# lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
# a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
# plain probe, so it is not a template and the helpers building it keep their run-time values
# Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
def xa_mfl_call_form_p(x):
    return (pairp(x) and (symbolp(head(x)) and al_bool((not al_truthy(xa_mfl_quote_form_p(x))))))

# Checks whether any argument to a lookup call is a quoted probe literal.
def xa_mfl_any_quote_p(xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xa_mfl_quote_form_p(head(xs))):
        return True
    else:
        return xa_mfl_any_quote_p(tail(xs))

# Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
# probed by quotes.
def xa_mfl_lookup_args_in(xs, fl, qp, fv, acc):
    if pairp(xs):
        return xa_mfl_lookup_args_in(tail(xs), fl, qp, fv, xa_mfl_sub(head(xs), (
            (
                al_bool((not al_truthy(xa_mfl_quote_form_p(head(xs))))) and
                al_bool((not (al_truthy(qp) and al_truthy(xa_mfl_call_form_p(head(xs))))))
            )
            if al_truthy(fl)
            else None
        ), fv, acc))
    else:
        return acc

# Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments.
def xa_mfl_lookup_args(xs, fl, fv, acc):
    return xa_mfl_lookup_args_in(xs, fl, xa_mfl_any_quote_p(xs), fv, acc)

# (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
def xa_mfl_list_args(xs, fv, acc):
    if (pairp(xs) and al_truthy(xa_mfl_definer_quote_p(head(xs))) and pairp(tail(xs))):
        return xa_mfl_list(tail(tail(xs)), True, fv, xa_mfl_sub(nth(1, xs), al_bool((not al_truthy(xa_mfl_quote_form_p(nth(1, xs))))), fv, acc))
    else:
        return xa_mfl_list(xs, True, fv, acc)

# Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
# quoted `',x` data).
def xa_mfl_qq_loop(stk, fl, fv, acc):
    if (stk is None):
        return acc
    else:
        top = head(stk)
        q = head(top)
        depth = tail(top)
        rem = tail(stk)
        if (pairp(q) is None):
            return xa_mfl_qq_loop(rem, fl, fv, acc)
        else:
            hd = head(q)
            tl = tail(q)
            if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
                return xa_mfl_qq_loop(xa_chk_push_qq_list(tl, depth, rem), fl, fv, acc)
            elif (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "unquote") or
                    al_equal(string_downcase(str(hd)), "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_equal(depth, 0):
                    return xa_mfl_qq_loop(rem, fl, fv, xa_mfl_sub(head(tl), fl, fv, acc))
                else:
                    return xa_mfl_qq_loop(cons(cons(head(tl), (depth - 1)), rem), fl, fv, acc)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tl) and
                (tail(tl) is None)):
                return xa_mfl_qq_loop(cons(cons(head(tl), (depth + 1)), rem), fl, fv, acc)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quote") and
                al_equal(depth, 0) and
                pairp(tl) and
                (tail(tl) is None) and
                al_truthy(xa_mtp_hole_p(head(tl)))):
                return xa_mfl_qq_loop(rem, fl, fv, xa_mfl_sub(nth(1, head(tl)), None, fv, acc))
            else:
                return xa_mfl_qq_loop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc)

# Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing.
def xa_mfl_clauses(cls, fl, fv, acc):
    if (pairp(cls) is None):
        return acc
    else:
        cl = head(cls)
        return xa_mfl_clauses(tail(cls), fl, fv, (acc if (pairp(cl) is None) else (xa_mfl_sub(head(cl), fl, fv, acc) if (pairp(tail(cl)) is None) else xa_mfl_list(tail(cl), fl, fv, xa_mfl_sub(head(cl), None, fv, acc)))))

# Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns.
def xa_mfl_body_clauses(cls, fl, fv, acc):
    if (pairp(cls) is None):
        return acc
    else:
        cl = head(cls)
        return xa_mfl_body_clauses(tail(cls), fl, fv, (xa_mfl_list(tail(cl), fl, fv, acc) if pairp(cl) else acc))

# Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`.
def xa_mfl_let_bnds(bnds, fv, acc):
    if (pairp(bnds) is None):
        return acc
    else:
        b = head(bnds)
        return xa_mfl_let_bnds(tail(bnds), fv, (
            xa_mfl_sub(nth(1, b), xa_mfl_name_in_p((head(head(b)) if pairp(head(b)) else head(b)), fv), fv, acc)
            if (pairp(b) and pairp(tail(b)))
            else acc
        ))

# Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
# `list`, and general calls.
def xa_mfl_call(e, hd, hn, tl, fl, fv, acc):
    acc1 = (cons(e, cons(hn, acc)) if (al_truthy(fl) and (not (hd is None))) else acc)
    if al_truthy(xa_mfl_consume_p(hn)):
        return xa_mfl_list(tl, None, fv, acc1)
    elif al_truthy(xa_mfl_derive_p(hn)):
        return xa_mfl_list(tl, fl, fv, acc1)
    elif al_truthy(xa_mfl_lookup_p(hn)):
        return xa_mfl_lookup_args(tl, fl, fv, acc1)
    elif (al_equal(hn, "map-get-or") or al_equal(hn, "get-or")):
        if (pairp(tl) and pairp(tail(tl))):
            acc2 = xa_mfl_lookup_args([head(tl), nth(1, tl)], fl, fv, acc1)
            return xa_mfl_list(tail(tail(tl)), fl, fv, acc2)
        else:
            return xa_mfl_list(tl, fl, fv, acc1)
    elif al_equal(hn, "list"):
        return xa_mfl_list_args(tl, fv, acc1)
    else:
        return xa_mfl_list(tl, True, fv, acc1)

# Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
# variable/helper names.
def xa_mfl_expr(e, fl, fv, acc):
    if symbolp(e):
        if (al_truthy(fl) and (not (e is None))):
            return cons(string_downcase(str(e)), acc)
        else:
            return acc
    elif (pairp(e) is None):
        return acc
    else:
        hd = head(e)
        tl = tail(e)
        if (symbolp(hd) is None):
            return xa_mfl_list(e, True, fv, acc)
        else:
            hn = string_downcase(str(hd))
            if al_equal(hn, "__xa_vec_lit"):
                return acc
            elif al_equal(hn, "quote"):
                if (al_truthy(fl) and pairp(tl) and symbolp(head(tl)) and (not (head(tl) is None))):
                    return cons(e, acc)
                else:
                    return acc
            elif al_equal(hn, "quasiquote"):
                if (pairp(tl) and (tail(tl) is None)):
                    return xa_mfl_qq_loop([cons(head(tl), 0)], fl, fv, (cons(e, acc) if al_truthy(fl) else acc))
                else:
                    return acc
            elif al_equal(hn, "if"):
                if pairp(tl):
                    return xa_mfl_list(tail(tl), fl, fv, xa_mfl_sub(head(tl), None, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "cond"):
                return xa_mfl_clauses(tl, fl, fv, acc)
            elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
                if pairp(tl):
                    return xa_mfl_list(tail(tl), fl, fv, xa_mfl_let_bnds(head(tl), fv, acc))
                else:
                    return acc
            elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
                if (pairp(tl) and pairp(tail(tl))):
                    return xa_mfl_list(tail(tail(tl)), fl, fv, xa_mfl_sub(nth(1, tl), xa_mfl_names_in_p(head(tl), fv), fv, acc))
                else:
                    return acc
            elif al_equal(hn, "lambda"):
                if pairp(tl):
                    return xa_mfl_list(tail(tl), fl, fv, acc)
                else:
                    return acc
            elif al_equal(hn, "case"):
                if pairp(tl):
                    return xa_mfl_body_clauses(tail(tl), fl, fv, xa_mfl_sub(head(tl), None, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "match"):
                if pairp(tl):
                    return xa_mfl_body_clauses(tail(tl), fl, fv, xa_mfl_sub(head(tl), True, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "recv-match"):
                return xa_mfl_body_clauses(tl, fl, fv, acc)
            elif (al_equal(hn, "and") or
                al_equal(hn, "or") or
                al_equal(hn, "progn") or
                al_equal(hn, "values") or
                al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "future") or
                al_equal(hn, "->>")):
                return xa_mfl_list(tl, fl, fv, acc)
            else:
                return xa_mfl_call(e, hd, hn, tl, fl, fv, acc)

# Walks a function/macro body sequence so only the final tail expression inherits return flow `t`.
def xa_mfl_body_loop(xs, fv, acc):
    if (pairp(xs) is None):
        return acc
    elif (pairp(tail(xs)) is None):
        return xa_mfl_sub(head(xs), True, fv, acc)
    else:
        return xa_mfl_body_loop(tail(xs), fv, xa_mfl_sub(head(xs), None, fv, acc))

# the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
# helper functions only when some flowing position names them (name in fv)
def xa_mfl_specs(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = head(forms)
        return xa_mfl_specs(tail(forms), (
            (
                lambda hn:
                    (cons([True, "", tail(tail(tail(f)))], acc) if (al_equal(hn, "defmacro") and symbolp(nth(1, f))) else (cons(
                        [
                            None,
                            string_downcase(str(xa_def_hdr_name(nth(1, f)))),
                            nth(4, xa_split_defun_sig(tail(tail(tail(f)))))
                        ],
                        acc
                    ) if ((al_equal(hn, "def") or
                            al_equal(hn, "defun") or
                            al_equal(hn, "def-") or
                            al_equal(hn, "defun-local")) and
                        (not (xa_def_hdr_name(nth(1, f)) is None))) else acc))
            )(string_downcase(str(head(f))))
            if (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and pairp(tail(tail(f))))
            else acc
        ))

# Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis.
def xa_mfl_has_macro_p(specs):
    if (specs is None):
        return None
    elif al_truthy(head(head(specs))):
        return True
    else:
        return xa_mfl_has_macro_p(tail(specs))

# Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`.
def xa_mfl_pass(specs, fv, acc):
    if (specs is None):
        return acc
    else:
        sp = head(specs)
        return xa_mfl_pass(tail(specs), fv, (
            xa_mfl_body_loop(nth(2, sp), fv, acc)
            if (al_truthy(nth(0, sp)) or (not (xa_sb_has_p(nth(1, sp), fv) is None)))
            else acc
        ))

# Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set.
def xa_mfl_grow(acc, fv):
    if (acc is None):
        return fv
    elif (stringp(head(acc)) and (xa_sb_has_p(head(acc), fv) is None)):
        return xa_mfl_grow(tail(acc), xa_avl_put(head(acc), True, fv))
    else:
        return xa_mfl_grow(tail(acc), fv)

# Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions.
def xa_mfl_nodes(acc, out):
    if (acc is None):
        return out
    elif pairp(head(acc)):
        return xa_mfl_nodes(tail(acc), cons(head(acc), out))
    else:
        return xa_mfl_nodes(tail(acc), out)

# Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module.
def xa_mfl_fix(specs, fv):
    acc = xa_mfl_pass(specs, fv, None)
    nf = xa_mfl_grow(acc, fv)
    if al_eq(nf, fv):
        return cons(fv, xa_mfl_nodes(acc, None))
    else:
        return xa_mfl_fix(specs, nf)

# (flowing-names . template-nodes) of a module body (list of forms)
def xa_mfl_module(forms):
    specs = xa_mfl_specs(forms, None)
    if al_truthy(xa_mfl_has_macro_p(specs)):
        return xa_mfl_fix(specs, None)
    else:
        return cons(None, None)

# ---- scope-aware template walker ----
# Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
def xa_mtp_hole_p(x):
    return (
        (
            (
                (
                    (
                        lambda hn:
                            (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
                    )(string_downcase(str(head(x))))
                    if (tail(tail(x)) is None)
                    else None
                )
                if pairp(tail(x))
                else None
            )
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment.
def xa_mtp_hole(x, mlex, env):
    return [head(x), xa_mod_rw_expr(nth(1, x), mlex, env)]

# template data / unsupported shapes: nothing is renamed, only unquote holes are processed
def xa_mtp_opaque(f, mlex, env):
    return xa_mod_rw_qq_eval(f, 0, mlex, env, None)

# Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
# symbols untouched.
def xa_mtp_sym(s, sc, env):
    nm = string_downcase(str(s))
    sl = xa_mod_last_slash(nm, 0, -1)
    if ((sl >= 0) and ((sl <= 0) or (xa_sb_has_p(al_sub(nm, 0, sl), nth(5, env)) is None))):
        return s
    else:
        return xa_mod_rw_sym(s, sc, None, env)

# Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set.
def xa_mtp_bind(x, sc):
    s = (head(x) if (pairp(x) and (xa_mtp_hole_p(x) is None)) else x)
    if (symbolp(s) and (not (s is None)) and (not al_equal(string_downcase(str(s)), "&rest"))):
        return xa_avl_put(string_downcase(str(s)), True, sc)
    else:
        return sc

# Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting.
def xa_mtp_rev_onto(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xa_mtp_rev_onto(tail(acc), cons(head(acc), tail_2))

# Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set.
def xa_mtp_sub(f, sc, mlex, env, tpset):
    return xa_mtp_expr_tp(f, sc, mlex, env, tpset)

# Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes.
def xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_mtp_rev_onto(acc, xs)
    elif al_truthy(xa_mtp_hole_p(xs)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env))
    else:
        return xa_mtp_list_loop(tail(xs), sc, mlex, env, tpset, cons(xa_mtp_sub(head(xs), sc, mlex, env, tpset), acc))

# Entry point rewriting all elements of a code list inside a macro quasiquote template.
def xa_mtp_list(xs, sc, mlex, env, tpset):
    return xa_mtp_list_loop(xs, sc, mlex, env, tpset, None)

# names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
# typed pairs (name type [default]) and unquote holes
def xa_mtp_params_ok(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    elif al_truthy(xa_mtp_hole_p(ps)):
        return True
    else:
        p = head(ps)
        if (symbolp(p) or
            al_truthy(xa_mtp_hole_p(p)) or
            (pairp(p) and
                (symbolp(head(p)) or al_truthy(xa_mtp_hole_p(head(p)))) and
                pairp(tail(p)) and
                al_truthy(xa_proper_list_p(p)) and
                (xa_list_len(p) <= 3))):
            return xa_mtp_params_ok(tail(ps))
        else:
            return None

# Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
# parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
def xa_mtp_type_sym(s, tpset, env):
    raw = str(s)
    if ((al_len(raw) > 0) and al_equal(al_at(raw, 0), 33)):
        return s
    else:
        nm = string_downcase(raw)
        sl = xa_mod_last_slash(nm, 0, -1)
        if ((sl >= 0) and ((sl <= 0) or (xa_sb_has_p(al_sub(nm, 0, sl), nth(5, env)) is None))):
            return s
        else:
            return xa_mod_rw_sym(s, tpset, True, env)

# Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
# through `xa-mtp-hole` in the macro's lexical environment.
def xa_mtp_type_eval(texpr, tpset, mlex, env, kstk):
    if al_truthy(xa_mtp_hole_p(texpr)):
        return xa_mtp_type_cont(xa_mtp_hole(texpr, mlex, env), tpset, mlex, env, kstk)
    elif (symbolp(texpr) and (not (texpr is None))):
        return xa_mtp_type_cont(xa_mtp_type_sym(texpr, tpset, env), tpset, mlex, env, kstk)
    elif pairp(texpr):
        return xa_mtp_type_eval(head(texpr), tpset, mlex, env, cons([0, None, tail(texpr)], kstk))
    else:
        return xa_mtp_type_cont(texpr, tpset, mlex, env, kstk)

# Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails.
def xa_mtp_type_cont(val, tpset, mlex, env, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        ndone = cons(val, nth(1, fr))
        todo = nth(2, fr)
        if (todo is None):
            return xa_mtp_type_cont(reverse(ndone), tpset, mlex, env, rem)
        elif al_truthy(xa_mtp_hole_p(todo)):
            return xa_mtp_type_cont(xa_mtp_rev_onto(ndone, xa_mtp_hole(todo, mlex, env)), tpset, mlex, env, rem)
        elif (pairp(todo) is None):
            return xa_mtp_type_cont(xa_mtp_rev_onto(ndone, todo), tpset, mlex, env, rem)
        else:
            return xa_mtp_type_eval(head(todo), tpset, mlex, env, cons([0, ndone, tail(todo)], rem))

# Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
# environment while non-hole type names are module-qualified with `tpset` left unprefixed.
def xa_mtp_type(texpr, tpset, mlex, env):
    return xa_mtp_type_eval(texpr, tpset, mlex, env, None)

# Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque.
def xa_mtp_params_scope(ps, sc):
    if ((pairp(ps) is None) or al_truthy(xa_mtp_hole_p(ps))):
        return sc
    else:
        return xa_mtp_params_scope(tail(ps), xa_mtp_bind(head(ps), sc))

# Rewrites parameter type annotations and refinements using the full parameter scope for predicates.
def xa_mtp_params_loop(ps, sc, mlex, env, tpset, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_mtp_rev_onto(acc, ps)
    elif al_truthy(xa_mtp_hole_p(ps)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(ps, mlex, env))
    else:
        p = head(ps)
        return xa_mtp_params_loop(tail(ps), sc, mlex, env, tpset, cons(
            (xa_mtp_hole(p, mlex, env) if al_truthy(xa_mtp_hole_p(p)) else ((
                lambda pn:
                    (
                        [pn, xa_mtp_rtype(nth(1, p), tpset, mlex, env, sc), xa_mtp_sub(nth(2, p), sc, mlex, env, tpset)]
                        if pairp(tail(tail(p)))
                        else [pn, xa_mtp_rtype(nth(1, p), tpset, mlex, env, sc)]
                    )
            )((xa_mtp_hole(head(p), mlex, env) if al_truthy(xa_mtp_hole_p(head(p))) else head(p))) if pairp(p) else p)),
            acc
        ))

# Returns the rewritten binder list and its full lexical scope for the template's body and contracts.
def xa_mtp_params(ps, sc, mlex, env, tpset):
    psc = xa_mtp_params_scope(ps, sc)
    return cons(xa_mtp_params_loop(ps, psc, mlex, env, tpset, None), psc)

# Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
# opaque on exotic shapes.
def xa_mtp_lambda(f, sc, mlex, env, tpset):
    if (pairp(tail(f)) and al_truthy(xa_mtp_params_ok(nth(1, f)))):
        pr = xa_mtp_params(nth(1, f), sc, mlex, env, tpset)
        rest = tail(tail(f))
        if al_truthy(xa_defun_has_ret_p(rest)):
            return cons(
                head(f),
                cons(
                    head(pr),
                    cons(
                        sym("->"),
                        cons(
                            xa_mtp_ret(nth(1, rest), tail(pr), mlex, env, tpset),
                            xa_mtp_list(tail(tail(rest)), tail(pr), mlex, env, tpset)
                        )
                    )
                )
            )
        else:
            return cons(head(f), cons(head(pr), xa_mtp_list(rest, tail(pr), mlex, env, tpset)))
    else:
        return xa_mtp_opaque(f, mlex, env)

# Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
# and whose type parameters are plain symbols.
def xa_mtp_def_hdr_ok(hdr):
    if symbolp(hdr):
        return al_bool((not (hdr is None)))
    elif al_truthy(xa_mtp_hole_p(hdr)):
        return True
    elif (pairp(hdr) and
        al_truthy(xa_proper_list_p(hdr)) and
        pairp(tail(hdr)) and
        ((symbolp(head(hdr)) and (not (head(hdr) is None))) or al_truthy(xa_mtp_hole_p(head(hdr))))):
        return xa_mtp_syms_p(tail(hdr))
    else:
        return None

# Tests that every element of a proper list is a non-nil symbol (template generic type parameters).
def xa_mtp_syms_p(xs):
    if (xs is None):
        return True
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xa_mtp_syms_p(tail(xs))
    else:
        return None

# Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
# quoted data and unquote holes.
def xa_mtp_mentions_result_p(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if al_truthy(xa_mtp_hole_p(expr)):
            return xa_mtp_mentions_result_p(rem)
        elif symbolp(expr):
            if al_equal(string_downcase(str(expr)), "result"):
                return True
            else:
                return xa_mtp_mentions_result_p(rem)
        elif pairp(expr):
            hd = head(expr)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xa_mtp_mentions_result_p(rem)
            else:
                return xa_mtp_mentions_result_p(cons(head(expr), cons(tail(expr), rem)))
        else:
            return xa_mtp_mentions_result_p(rem)

# Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
# `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
# non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
# or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
# after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
# a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
# `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
# even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
# `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
# (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
# reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
def xa_mtp_ret_refined_p(rawret, env, tpset):
    t0 = head(rawret)
    p0 = nth(1, rawret)
    res_is_tp = (al_bool((not (tpset is None))) and al_bool((not (xa_sb_has_p("result", tpset) is None))))
    ment_res = (xa_mtp_mentions_result_p([p0]) if (res_is_tp is None) else None)
    if (pairp(t0) and (xa_mtp_hole_p(t0) is None)):
        return xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), tpset)
    elif al_truthy(xa_mod_ret_result_p(t0, p0, env, tpset)):
        return True
    elif al_truthy(xa_mtp_hole_p(p0)):
        return None
    elif (pairp(p0) is None):
        return None
    elif al_truthy(xa_mtp_hole_p(t0)):
        return al_or(
            xa_ret_pred_head_ctx_p(p0, [sym("env"), env]),
            lambda: al_bool((xa_mtp_type_call_p(p0, env, tpset) is None))
        )
    elif symbolp(t0):
        ts = string_downcase(str(t0))
        if al_truthy(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record")):
            return None
        elif (al_equal(xa_mod_type_arity(t0, env), 1) and (ment_res is None)):
            return None
        elif ((al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "future") or
                al_equal(ts, "pid")) and
            (ment_res is None) and
            (xa_ret_pred_head_ctx_p(p0, [sym("env"), env]) is None)):
            return None
        elif al_truthy(xa_mod_ctr_spec_p(rawret, tpset, env)):
            return None
        else:
            return True
    else:
        return True

# True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
# type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
# union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
# a quoted singleton, a type parameter, or a type the module sees.
def xa_mtp_type_call_p(p0, env, tpset):
    h = head(p0)
    return (
        True
        if (symbolp(h) is None)
        else (
            True
            if (h is None)
            else al_or(
                xa_ret_pred_head_sym_p(h),
                lambda: al_or(
                    xa_sym_bang_p(h),
                    lambda: al_or(
                        xa_prim_type_name_p(string_downcase(str(h))),
                        lambda: al_or(
                            xa_str_in(string_downcase(str(h)), "quote", "opt", "record"),
                            lambda: (
                                al_bool((not (xa_rec_kw_name(h) is None))) or
                                (
                                    al_bool((not (xa_sb_has_p(string_downcase(str(h)), tpset) is None))) or
                                    al_bool((not (xa_mod_type_arity(h, env) is None)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
# rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
# heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
# helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
# does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
# or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
def xa_mtp_ret(rawret, sc, mlex, env, tpset):
    two = (
        (
            (pairp(tail(rawret)) and al_bool((tail(tail(rawret)) is None)))
            if al_truthy(xa_proper_list_p(rawret))
            else None
        )
        if pairp(rawret)
        else None
    )
    rsc = xa_avl_put("result", True, sc)
    if al_truthy(xa_mtp_hole_p(rawret)):
        return xa_mtp_hole(rawret, mlex, env)
    elif (al_truthy(two) and al_truthy(xa_mtp_ret_refined_p(rawret, env, tpset))):
        return [
            xa_mtp_rtype(head(rawret), tpset, mlex, env, rsc),
            xa_mtp_expr_tp(nth(1, rawret), rsc, mlex, env, tpset)
        ]
    else:
        return xa_mtp_rtype(rawret, tpset, mlex, env, rsc)

# Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
# only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
def xa_mtp_contracts_body(xs, sc, mlex, env, tpset, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_mtp_rev_onto(acc, xs)
    elif al_truthy(xa_mtp_hole_p(xs)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env))
    else:
        f = head(xs)
        if al_truthy(xa_mtp_hole_p(f)):
            return xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(xa_mtp_hole(f, mlex, env), acc))
        elif ((not (tail(xs) is None)) and pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "ensures"):
                return xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xa_mtp_list(tail(f), xa_avl_put("result", True, sc), mlex, env, tpset)), acc))
            elif (al_equal(hn, "requires") or al_equal(hn, "decreases")):
                return xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xa_mtp_list(tail(f), sc, mlex, env, tpset)), acc))
            else:
                return xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc)
        else:
            return xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc)

# (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
# header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
# body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
def xa_mtp_def(f, sc, mlex, env, tpset):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    shape_ok = (
        (
            (
                (
                    xa_mtp_params_ok(nth(2, f))
                    if al_truthy((
                        True
                        if symbolp(hdr)
                        else al_or(
                            xa_mtp_hole_p(hdr),
                            lambda: al_bool((al_equal(string_downcase(str(head(f))), "defmacro") is None))
                        )
                    ))
                    else None
                )
                if al_truthy(xa_mtp_def_hdr_ok(hdr))
                else None
            )
            if pairp(tail(tail(f)))
            else None
        )
        if pairp(tail(f))
        else None
    )
    isdm = al_equal(string_downcase(str(head(f))), "defmacro")
    sig = (None if (shape_ok is None) else ([None, None, None, None, tail(tail(tail(f)))] if al_truthy(isdm) else xa_split_defun_sig(tail(tail(tail(f))))))
    if al_truthy(shape_ok):
        genp = (pairp(hdr) and al_bool((xa_mtp_hole_p(hdr) is None)))
        tpset1 = (xa_str_list_to_avl(xa_mtp_tparam_names(tail(hdr), None), tpset) if al_truthy(genp) else tpset)
        pr = xa_mtp_params(nth(2, f), sc, mlex, env, tpset1)
        bsc = tail(pr)
        nhdr = (xa_mtp_hole(hdr, mlex, env) if al_truthy(xa_mtp_hole_p(hdr)) else (cons(xa_mtp_hole(head(hdr), mlex, env), tail(hdr)) if (al_truthy(genp) and al_truthy(xa_mtp_hole_p(head(hdr)))) else hdr))
        nret = (xa_mtp_ret(nth(1, sig), bsc, mlex, env, tpset1) if al_truthy(nth(0, sig)) else None)
        nbody = (
            xa_mtp_list(nth(4, sig), bsc, mlex, env, tpset1)
            if al_truthy(isdm)
            else xa_mtp_contracts_body(nth(4, sig), bsc, mlex, env, tpset1, None)
        )
        withcap = (cons(xa_mtp_opaque(nth(3, sig), mlex, env), nbody) if al_truthy(nth(2, sig)) else nbody)
        return cons(
            head(f),
            cons(
                nhdr,
                cons(head(pr), (cons(sym("->"), cons(nret, withcap)) if al_truthy(nth(0, sig)) else withcap))
            )
        )
    else:
        return xa_mtp_opaque(f, mlex, env)

# Lowercase names of a template def's generic type parameter symbols.
def xa_mtp_tparam_names(tps, acc):
    if (tps is None):
        return reverse(acc)
    else:
        return xa_mtp_tparam_names(tail(tps), cons(string_downcase(str(head(tps))), acc))

# Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
# scope-aware rewriting.
def xa_mtp_bnds_ok(bnds):
    if (bnds is None):
        return True
    elif (pairp(bnds) is None):
        return None
    else:
        b = head(bnds)
        if ((symbolp(b) and (not (b is None))) or
            al_truthy(xa_mtp_hole_p(b)) or
            (pairp(b) and
                al_truthy(xa_proper_list_p(b)) and
                pairp(tail(b)) and
                (tail(tail(b)) is None) and
                (symbolp(head(b)) or
                    al_truthy(xa_mtp_hole_p(head(b))) or
                    (pairp(head(b)) and
                        (symbolp(head(head(b))) or al_truthy(xa_mtp_hole_p(head(head(b))))) and
                        pairp(tail(head(b))) and
                        (tail(tail(head(b))) is None))))):
            return xa_mtp_bnds_ok(tail(bnds))
        else:
            return None

# rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
# sees the binder itself as well (`xa-mod-rw-bnd-pair`).
def xa_mtp_bnds_loop(bnds, sc, isstar, nsc, mlex, env, tpset, acc):
    if (pairp(bnds) is None):
        return cons(reverse(acc), nsc)
    else:
        b = head(bnds)
        if al_truthy(xa_mtp_hole_p(b)):
            return xa_mtp_bnds_loop(tail(bnds), sc, isstar, nsc, mlex, env, tpset, cons(xa_mtp_hole(b, mlex, env), acc))
        elif pairp(b):
            lhs = head(b)
            init = xa_mtp_sub(nth(1, b), (nsc if al_truthy(isstar) else sc), mlex, env, tpset)
            nlhs = (xa_mtp_hole(lhs, mlex, env) if al_truthy(xa_mtp_hole_p(lhs)) else ([
                (xa_mtp_hole(head(lhs), mlex, env) if al_truthy(xa_mtp_hole_p(head(lhs))) else head(lhs)),
                xa_mtp_rtype(nth(1, lhs), tpset, mlex, env, xa_mtp_bind(lhs, (nsc if al_truthy(isstar) else sc)))
            ] if pairp(lhs) else lhs))
            return xa_mtp_bnds_loop(tail(bnds), sc, isstar, xa_mtp_bind(lhs, nsc), mlex, env, tpset, cons([nlhs, init], acc))
        else:
            return xa_mtp_bnds_loop(tail(bnds), sc, isstar, xa_mtp_bind(b, nsc), mlex, env, tpset, cons(b, acc))

# Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
# opaque on exotic shapes.
def xa_mtp_let(f, sc, mlex, env, tpset):
    bnds = nth(1, f)
    if (pairp(tail(f)) is None):
        return xa_mtp_opaque(f, mlex, env)
    elif al_truthy(xa_mtp_hole_p(bnds)):
        return cons(head(f), cons(xa_mtp_hole(bnds, mlex, env), xa_mtp_list(tail(tail(f)), sc, mlex, env, tpset)))
    elif al_truthy(xa_mtp_bnds_ok(bnds)):
        isstar = al_equal(string_downcase(str(head(f))), "let*")
        br = xa_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, tpset, None)
        return cons(head(f), cons(head(br), xa_mtp_list(tail(tail(f)), tail(br), mlex, env, tpset)))
    else:
        return xa_mtp_opaque(f, mlex, env)

# Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope.
def xa_mtp_bind_form(f, sc, mlex, env, tpset):
    if (pairp(tail(f)) and pairp(tail(tail(f))) and al_truthy(xa_mtp_params_ok(nth(1, f)))):
        pr = xa_mtp_params(nth(1, f), sc, mlex, env, tpset)
        return cons(
            head(f),
            cons(
                head(pr),
                cons(
                    xa_mtp_sub(nth(2, f), sc, mlex, env, tpset),
                    xa_mtp_list(tail(tail(tail(f))), tail(pr), mlex, env, tpset)
                )
            )
        )
    else:
        return xa_mtp_opaque(f, mlex, env)

# Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails.
def xa_mtp_cond_cls(cls, sc, mlex, env, tpset, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_mtp_rev_onto(acc, cls)
    elif al_truthy(xa_mtp_hole_p(cls)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xa_mtp_cond_cls(tail(cls), sc, mlex, env, tpset, cons(
            (
                xa_mtp_hole(cl, mlex, env)
                if al_truthy(xa_mtp_hole_p(cl))
                else xa_mtp_list(cl, sc, mlex, env, tpset)
            ),
            acc
        ))

# Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes).
def xa_mtp_case_cls(cls, sc, mlex, env, tpset, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_mtp_rev_onto(acc, cls)
    elif al_truthy(xa_mtp_hole_p(cls)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xa_mtp_case_cls(tail(cls), sc, mlex, env, tpset, cons(
            (xa_mtp_hole(cl, mlex, env) if al_truthy(xa_mtp_hole_p(cl)) else (cons(xa_mtp_opaque(head(cl), mlex, env), xa_mtp_list(tail(cl), sc, mlex, env, tpset)) if pairp(cl) else cl)),
            acc
        ))

# Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes.
def xa_mtp_pat_has_hole(stk):
    if (stk is None):
        return None
    elif al_truthy(xa_mtp_hole_p(head(stk))):
        return True
    elif pairp(head(stk)):
        return xa_mtp_pat_has_hole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    else:
        return xa_mtp_pat_has_hole(tail(stk))

# Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
# `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
def xa_mtp_pat_syms(stk, sc):
    if (stk is None):
        return sc
    elif symbolp(head(stk)):
        s = string_downcase(str(head(stk)))
        if ((head(stk) is None) or al_equal(s, "_") or al_equal(s, "t")):
            return xa_mtp_pat_syms(tail(stk), sc)
        else:
            return xa_mtp_pat_syms(tail(stk), xa_avl_put(s, True, sc))
    elif pairp(head(stk)):
        p = head(stk)
        rem = tail(stk)
        if (symbolp(head(p)) and (not (head(p) is None))):
            hs = string_downcase(str(head(p)))
            if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
                return xa_mtp_pat_syms(rem, sc)
            elif (al_equal(hs, ":") and pairp(tail(p))):
                return xa_mtp_pat_syms(cons(head(tail(p)), rem), sc)
            elif ((al_len(hs) > 1) and al_equal(al_at(hs, 0), 58)):
                if (tail(p) is None):
                    pun = al_sub(hs, 1, al_len(hs))
                    if (al_equal(pun, "_") or al_equal(pun, "t") or al_equal(pun, "nil")):
                        return xa_mtp_pat_syms(rem, sc)
                    else:
                        return xa_mtp_pat_syms(rem, xa_avl_put(pun, True, sc))
                elif (pairp(tail(p)) and
                    symbolp(head(tail(p))) and
                    al_equal(string_downcase(str(head(tail(p)))), ":opt") and
                    pairp(tail(tail(p)))):
                    return xa_mtp_pat_syms(cons(head(tail(tail(p))), rem), sc)
                else:
                    return xa_mtp_pat_syms(cons(tail(p), rem), sc)
            else:
                return xa_mtp_pat_syms(cons(tail(p), rem), sc)
        else:
            return xa_mtp_pat_syms(cons(head(p), cons(tail(p), rem)), sc)
    else:
        return xa_mtp_pat_syms(tail(stk), sc)

# Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings.
def xa_mtp_match_cls(cls, isrecv, sc, mlex, env, tpset, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_mtp_rev_onto(acc, cls)
    elif al_truthy(xa_mtp_hole_p(cls)):
        return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xa_mtp_match_cls(tail(cls), isrecv, sc, mlex, env, tpset, cons(
            (xa_mtp_hole(cl, mlex, env) if al_truthy(xa_mtp_hole_p(cl)) else (cl if (pairp(cl) is None) else (cons(
                [head(head(cl)), xa_mtp_sub(nth(1, head(cl)), sc, mlex, env, tpset)],
                xa_mtp_list(tail(cl), sc, mlex, env, tpset)
            ) if (al_truthy(isrecv) and
                pairp(head(cl)) and
                symbolp(head(head(cl))) and
                al_equal(string_downcase(str(head(head(cl)))), ":after") and
                pairp(tail(head(cl)))) else (cons(
                xa_mtp_opaque(head(cl), mlex, env),
                xa_mtp_list(tail(cl), xa_mtp_pat_syms([head(cl)], sc), mlex, env, tpset)
            ) if al_truthy(xa_mtp_pat_has_hole([head(cl)])) else (
                lambda pr:
                    cons(head(pr), xa_mtp_list(tail(cl), tail(pr), mlex, env, tpset))
            )(xa_mod_pat_eval(head(cl), None, env, sc, None)))))),
            acc
        ))

# Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases.
def xa_mtp_call_head(s, sc, env):
    r = xa_mtp_sym(s, sc, env)
    if (symbolp(r) and al_eq(r, s) and (not (s is None))):
        nm = string_downcase(str(s))
        if ((xa_sb_has_p(nm, sc) is None) and al_truthy(xa_mtp_shielded_bi_p(nm))):
            return string_to_symbol(("__xa_b_" + nm))
        else:
            return r
    else:
        return r

# Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`).
def xa_mtp_some_form(f, is_if, sc, mlex, env, tpset):
    if (pairp(tail(f)) is None):
        return xa_mtp_opaque(f, mlex, env)
    else:
        spec = nth(1, f)
        rest = tail(tail(f))
        if al_truthy(xa_mtp_hole_p(spec)):
            return cons(head(f), cons(xa_mtp_hole(spec, mlex, env), xa_mtp_list(rest, sc, mlex, env, tpset)))
        elif (pairp(spec) and
            (symbolp(head(spec)) or al_truthy(xa_mtp_hole_p(head(spec)))) and
            al_truthy(xa_proper_list_p(spec)) and
            al_equal(xa_list_len(spec), 2)):
            br = xa_mtp_bnds_loop([spec], sc, True, sc, mlex, env, tpset, None)
            nspec = head(head(br))
            bsc = tail(br)
            if (al_truthy(is_if) and pairp(rest)):
                return cons(
                    head(f),
                    cons(
                        nspec,
                        cons(xa_mtp_sub(head(rest), bsc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            else:
                return cons(head(f), cons(nspec, xa_mtp_list(rest, bsc, mlex, env, tpset)))
        elif (pairp(spec) and al_truthy(xa_mtp_bnds_ok(spec))):
            br = xa_mtp_bnds_loop(spec, sc, True, sc, mlex, env, tpset, None)
            bsc = tail(br)
            if (al_truthy(is_if) and pairp(rest)):
                return cons(
                    head(f),
                    cons(
                        head(br),
                        cons(xa_mtp_sub(head(rest), bsc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            else:
                return cons(head(f), cons(head(br), xa_mtp_list(rest, bsc, mlex, env, tpset)))
        else:
            return xa_mtp_opaque(f, mlex, env)

# Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`).
def xa_mtp_ifmatch_form(f, is_if, sc, mlex, env, tpset):
    if ((pairp(tail(f)) is None) or (pairp(tail(tail(f))) is None)):
        return xa_mtp_opaque(f, mlex, env)
    else:
        pat = nth(1, f)
        nscrut = xa_mtp_sub(nth(2, f), sc, mlex, env, tpset)
        rest = tail(tail(tail(f)))
        pr = (
            cons(xa_mtp_opaque(pat, mlex, env), xa_mtp_pat_syms([pat], sc))
            if al_truthy(xa_mtp_pat_has_hole([pat]))
            else xa_mod_pat_eval(pat, None, env, sc, None)
        )
        npat = head(pr)
        psc = tail(pr)
        if (al_truthy(is_if) and pairp(rest)):
            return cons(
                head(f),
                cons(
                    npat,
                    cons(
                        nscrut,
                        cons(xa_mtp_sub(head(rest), psc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            )
        else:
            return cons(head(f), cons(npat, cons(nscrut, xa_mtp_list(rest, psc, mlex, env, tpset))))

# Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
# type annotations and leaving binders, quotes, and decls intact.
def xa_mtp_expr_tp(f, sc, mlex, env, tpset):
    if (pairp(f) is None):
        if (symbolp(f) and (not (f is None))):
            return xa_mtp_sym(f, sc, env)
        else:
            return f
    elif al_truthy(xa_mtp_hole_p(f)):
        return xa_mtp_hole(f, mlex, env)
    elif (xa_proper_list_p(f) is None):
        return xa_mtp_opaque(f, mlex, env)
    elif (symbolp(head(f)) is None):
        return xa_mtp_list(f, sc, mlex, env, tpset)
    else:
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "quote") or
            al_equal(hn, "__xa_vec_lit") or
            al_equal(hn, "quasiquote") or
            al_equal(hn, "unquote") or
            al_equal(hn, "unquote-splicing") or
            al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type") or
            al_equal(hn, "module") or
            al_equal(hn, "import") or
            al_equal(hn, "export")):
            return xa_mtp_opaque(f, mlex, env)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            return xa_mtp_let(f, sc, mlex, env, tpset)
        elif al_equal(hn, "lambda"):
            return xa_mtp_lambda(f, sc, mlex, env, tpset)
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            return xa_mtp_bind_form(f, sc, mlex, env, tpset)
        elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
            return xa_mtp_some_form(f, al_equal(hn, "if-some"), sc, mlex, env, tpset)
        elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
            return xa_mtp_ifmatch_form(f, al_equal(hn, "if-match"), sc, mlex, env, tpset)
        elif (al_equal(hn, "def") or
            al_equal(hn, "defun") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "defmacro")):
            return xa_mtp_def(f, sc, mlex, env, tpset)
        elif al_equal(hn, "cond"):
            return cons(head(f), xa_mtp_cond_cls(tail(f), sc, mlex, env, tpset, None))
        elif al_equal(hn, "case"):
            if pairp(tail(f)):
                return cons(
                    head(f),
                    cons(
                        xa_mtp_sub(nth(1, f), sc, mlex, env, tpset),
                        xa_mtp_case_cls(tail(tail(f)), sc, mlex, env, tpset, None)
                    )
                )
            else:
                return f
        elif al_equal(hn, "match"):
            if pairp(tail(f)):
                return cons(
                    head(f),
                    cons(
                        xa_mtp_sub(nth(1, f), sc, mlex, env, tpset),
                        xa_mtp_match_cls(tail(tail(f)), None, sc, mlex, env, tpset, None)
                    )
                )
            else:
                return f
        elif al_equal(hn, "recv-match"):
            return cons(head(f), xa_mtp_match_cls(tail(f), True, sc, mlex, env, tpset, None))
        elif (al_equal(hn, "if") or
            al_equal(hn, "and") or
            al_equal(hn, "or") or
            al_equal(hn, "progn") or
            al_equal(hn, "__xa_while") or
            al_equal(hn, "catch-return") or
            al_equal(hn, "return-val") or
            al_equal(hn, "values") or
            al_equal(hn, "with-arena") or
            al_equal(hn, "future") or
            al_equal(hn, "->>")):
            return cons(head(f), xa_mtp_list(tail(f), sc, mlex, env, tpset))
        else:
            return cons(xa_mtp_call_head(head(f), sc, env), xa_mtp_list(tail(f), sc, mlex, env, tpset))

# Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set.
def xa_mtp_expr(f, sc, mlex, env):
    return xa_mtp_expr_tp(f, sc, mlex, env, None)

# names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
def xa_mtp_def_names(stk, sc):
    if (stk is None):
        return sc
    elif (pairp(head(stk)) is None):
        return xa_mtp_def_names(tail(stk), sc)
    else:
        x = head(stk)
        hd = head(x)
        hn = (string_downcase(str(hd)) if symbolp(hd) else "")
        sc2 = (
            xa_avl_put(string_downcase(str(xa_def_hdr_name(nth(1, x)))), True, sc)
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "defmacro")) and
                pairp(tail(x)) and
                (not (xa_def_hdr_name(nth(1, x)) is None)))
            else sc
        )
        return xa_mtp_def_names(cons(head(x), cons(tail(x), tail(stk))), sc2)

# Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
# stay use-site local.
def xa_mod_tpl_root(form, mlex, env):
    return xa_mtp_expr(form, xa_mtp_def_names([form], None), mlex, env)

# Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
# inside vectors never hijack the tail spine.
def xa_mod_rw_qq_vec(xs, depth, lex, env, kstk):
    if (pairp(xs) is None):
        return xa_mod_rw_qq_cont(xs, lex, env, kstk)
    else:
        return xa_mod_rw_qq_eval(head(xs), depth, lex, env, cons([3, tail(xs), depth], kstk))

# Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
# qualifies depth-0 unquotes.
def xa_mod_rw_qq_eval(form, depth, lex, env, kstk):
    if (pairp(form) is None):
        return xa_mod_rw_qq_cont(form, lex, env, kstk)
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
            return xa_mod_rw_qq_vec(tl, depth, lex, env, cons([1, hd], kstk))
        elif (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "unquote") or
                al_equal(string_downcase(str(hd)), "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_equal(depth, 0):
                return xa_mod_rw_qq_cont([hd, xa_mod_rw_expr(head(tl), lex, env)], lex, env, kstk)
            else:
                return xa_mod_rw_qq_eval(head(tl), (depth - 1), lex, env, cons([2, hd], kstk))
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xa_mod_rw_qq_eval(head(tl), (depth + 1), lex, env, cons([2, hd], kstk))
        else:
            return xa_mod_rw_qq_eval(hd, depth, lex, env, cons([0, tl, depth], kstk))

# Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers.
def xa_mod_rw_qq_cont(val, lex, env, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            return xa_mod_rw_qq_eval(nth(1, fr), nth(2, fr), lex, env, cons([1, val], rem))
        elif al_equal(kind, 1):
            return xa_mod_rw_qq_cont(cons(nth(1, fr), val), lex, env, rem)
        elif al_equal(kind, 3):
            return xa_mod_rw_qq_vec(nth(1, fr), nth(2, fr), lex, env, cons([1, val], rem))
        else:
            return xa_mod_rw_qq_cont([nth(1, fr), val], lex, env, rem)

# macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
# macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
def xa_mod_rw_csym(s, lex, env, callp):
    r = xa_mod_rw_sym(s, lex, None, env)
    if (al_truthy(callp) and
        (not (nth(7, env) is None)) and
        (not (nth(0, env) is None)) and
        symbolp(s) and
        (not (s is None)) and
        (not (nth(10, env) is None))):
        nm = string_downcase(str(s))
        if ((xa_sb_has_p(nm, lex) is None) and
            (not (xa_sb_has_p(nm, nth(10, env)) is None)) and
            al_equal(string_downcase(str(r)), (nth(0, env) + ("/" + nm)))):
            return string_to_symbol((nth(0, env) + ("/__xa_mh_" + nm)))
        else:
            return r
    else:
        return r

# Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
# macro-time templates.
def xa_mod_rw_expr_eval(expr, lex, env, kstk):
    if (pairp(expr) is None):
        if symbolp(expr):
            return xa_mod_rw_expr_cont(xa_mod_rw_csym(expr, lex, env, True), lex, env, kstk)
        else:
            return xa_mod_rw_expr_cont(expr, lex, env, kstk)
    elif (xa_mod_proper_list_p(tail(expr)) is None):
        return xa_mod_rw_expr_cont(expr, lex, env, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_mod_rw_expr_list(expr, lex, env, kstk)
        else:
            hn = string_downcase(str(hd))
            if al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match")):
                return xa_mod_rw_expr_cont(xa_mod_rw_bform(hd, hn, args, lex, env), lex, env, kstk)
            elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_mod_rw_expr_cont((
                    [hd, xa_mtp_sym(head(args), None, env)]
                    if (al_equal(hn, "quote") and
                        (not (nth(7, env) is None)) and
                        pairp(args) and
                        al_truthy(xa_mfl_memq(expr, nth(8, env))))
                    else expr
                ), lex, env, kstk)
            elif al_equal(hn, "quasiquote"):
                if (pairp(args) and (tail(args) is None)):
                    return xa_mod_rw_expr_cont([
                        hd,
                        (
                            xa_mod_tpl_root(head(args), lex, env)
                            if ((not (nth(7, env) is None)) and al_truthy(xa_mfl_memq(expr, nth(8, env))))
                            else xa_mod_rw_qq_eval(head(args), 0, lex, env, None)
                        )
                    ], lex, env, kstk)
                else:
                    raise RuntimeError("Malformed quasiquote: expects 1 argument")
            elif al_equal(hn, "module"):
                raise RuntimeError("Module error: module must be at top level")
            elif al_equal(hn, "import"):
                raise RuntimeError("Module error: (import ...) is only allowed at top level or inside (module ...)")
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                pairp(args) and
                al_truthy(xa_mod_bnds_pair_list_p(head(args)))):
                bnds = head(args)
                body = tail(args)
                if (bnds is None):
                    return xa_mod_rw_expr_list(body, lex, env, cons([1, [hd, None]], kstk))
                else:
                    b0 = head(bnds)
                    nlhs = xa_mod_rw_bnd_pair(b0, lex, None, env)
                    return xa_mod_rw_expr_eval(nth(1, b0), lex, env, cons([2, hd, None, tail(bnds), body, nlhs, lex, al_equal(hn, "let*"), lex], kstk))
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                pairp(args) and
                pairp(tail(args)) and
                al_truthy(xa_mod_proper_list_p(head(args)))):
                pr = xa_mod_rw_params(head(args), lex, env)
                return xa_mod_rw_expr_eval(nth(1, args), lex, env, cons([3, hd, nth(0, pr), tail(tail(args)), nth(1, pr)], kstk))
            elif (al_equal(hn, "lambda") and pairp(args) and al_truthy(xa_mod_proper_list_p(head(args)))):
                lh = xa_parse_lambda_hdr(args)
                pr = xa_mod_rw_params(nth(0, lh), lex, env)
                pfx = (
                    [hd, nth(0, pr), sym("->"), xa_mod_rw_ret_sig(nth(3, lh), nth(1, pr), env)]
                    if al_truthy(nth(2, lh))
                    else [hd, nth(0, pr)]
                )
                return xa_mod_rw_expr_list(nth(4, lh), nth(1, pr), env, cons([1, pfx], kstk))
            elif (al_equal(hn, "case") and pairp(args) and al_truthy(xa_mod_all_proper_pairs_p(tail(args)))):
                return xa_mod_rw_expr_eval(head(args), lex, env, cons([4, hd, tail(args), lex], kstk))
            elif (al_equal(hn, "cond") and al_truthy(xa_mod_all_proper_pairs_p(args))):
                return xa_mod_rw_expr_cond(args, lex, env, kstk)
            elif (al_equal(hn, "match") and pairp(args) and al_truthy(xa_mod_all_proper_pairs_p(tail(args)))):
                return xa_mod_rw_expr_eval(head(args), lex, env, cons([6, hd, tail(args), lex], kstk))
            elif (al_equal(hn, "recv-match") and al_truthy(xa_mod_all_proper_pairs_p(args))):
                return xa_mod_rw_expr_matchcls(args, True, lex, env, cons([1, [hd]], kstk))
            elif (al_equal(hn, "if") or
                al_equal(hn, "and") or
                al_equal(hn, "or") or
                al_equal(hn, "progn") or
                al_equal(hn, "__xa_while") or
                al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "values") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "let") or
                al_equal(hn, "let*") or
                al_equal(hn, "par-let") or
                al_equal(hn, "mv-let") or
                al_equal(hn, "bind") or
                al_equal(hn, "lambda") or
                al_equal(hn, "case") or
                al_equal(hn, "cond") or
                al_equal(hn, "match") or
                al_equal(hn, "recv-match") or
                al_equal(hn, "future") or
                al_equal(hn, "->>")):
                return xa_mod_rw_expr_list(args, lex, env, cons([1, [hd]], kstk))
            elif (al_equal(hn, "pack-dyn") and pairp(args)):
                return xa_mod_rw_expr_list(tail(args), lex, env, cons([1, [hd, xa_mod_rw_dyn_spec(head(args), xa_nth_safe(11, env), env)]], kstk))
            elif al_equal(hn, "__xa_setq"):
                v = xa_mod_rw_sym(head(args), lex, None, env)
                return xa_mod_rw_expr_list(tail(args), lex, env, cons([1, [hd, v]], kstk))
            else:
                nhd = xa_mod_rw_csym(hd, lex, env, xa_mfl_memq(expr, nth(8, env)))
                return xa_mod_rw_expr_list(args, lex, env, cons([1, [nhd]], kstk))

# Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification.
def xa_mod_rw_expr_cond(cls, lex, env, kstk):
    if (cls is None):
        return xa_mod_rw_expr_cont([sym("cond")], lex, env, kstk)
    else:
        return xa_mod_rw_expr_list(head(cls), lex, env, cons([5, None, tail(cls), lex], cons([1, [sym("cond")]], kstk)))

# Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal.
def xa_mod_rw_expr_casecls(cls, lex, env, kstk):
    if (cls is None):
        return xa_mod_rw_expr_cont(None, lex, env, kstk)
    else:
        cl0 = head(cls)
        return xa_mod_rw_expr_list(tail(cl0), lex, env, cons([7, None, tail(cls), head(cl0), lex], kstk))

# Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope.
def xa_mod_rw_expr_matchcls(cls, isrecv, lex, env, kstk):
    if (cls is None):
        return xa_mod_rw_expr_cont(None, lex, env, kstk)
    else:
        cl0 = head(cls)
        if (al_truthy(isrecv) and
            pairp(head(cl0)) and
            symbolp(head(head(cl0))) and
            al_equal(string_downcase(str(head(head(cl0)))), ":after")):
            a0 = head(cl0)
            return xa_mod_rw_expr_eval(nth(1, a0), lex, env, cons([9, None, tail(cls), tail(cl0), isrecv, lex], kstk))
        else:
            pr = xa_mod_pat_eval(head(cl0), None, env, lex, None)
            npat = head(pr)
            clex = tail(pr)
            return xa_mod_rw_expr_list(tail(cl0), clex, env, cons([8, None, tail(cls), npat, isrecv, lex], kstk))

# Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
# and `match` forms.
def xa_mod_rw_expr_cont(val, lex, env, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            else:
                return xa_mod_rw_expr_eval(head(todo), nth(3, fr), env, cons([0, ndone, tail(todo), nth(3, fr)], rem))
        elif al_equal(kind, 1):
            return xa_mod_rw_expr_cont(xa_append_fast(nth(1, fr), val), lex, env, rem)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            ndone = cons([nth(5, fr), val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            curlex = nth(6, fr)
            isstar = nth(7, fr)
            baselex = nth(8, fr)
            vn = string_downcase(str(xa_mac_bnd_var([nth(5, fr), None])))
            nextlex = (xa_avl_put(vn, True, curlex) if al_truthy(isstar) else curlex)
            if (btodo is None):
                rbnds = reverse(ndone)
                f_lex = (nextlex if al_truthy(isstar) else xa_mod_lex_add_bnds(rbnds, baselex))
                return xa_mod_rw_expr_list(body, f_lex, env, cons([1, [hd, rbnds]], rem))
            else:
                bn = head(btodo)
                nlhs = xa_mod_rw_bnd_pair(bn, nextlex, None, env)
                return xa_mod_rw_expr_eval(nth(1, bn), nextlex, env, cons([2, hd, ndone, tail(btodo), body, nlhs, nextlex, isstar, baselex], rem))
        elif al_equal(kind, 3):
            return xa_mod_rw_expr_list(nth(3, fr), nth(4, fr), env, cons([1, [nth(1, fr), nth(2, fr), val]], rem))
        elif al_equal(kind, 4):
            return xa_mod_rw_expr_casecls(nth(2, fr), nth(3, fr), env, cons([1, [nth(1, fr), val]], rem))
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            else:
                return xa_mod_rw_expr_list(head(todo), nth(3, fr), env, cons([5, ndone, tail(todo), nth(3, fr)], rem))
        elif al_equal(kind, 6):
            return xa_mod_rw_expr_matchcls(nth(2, fr), None, nth(3, fr), env, cons([1, [nth(1, fr), val]], rem))
        elif al_equal(kind, 7):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            else:
                nxt = head(todo)
                return xa_mod_rw_expr_list(tail(nxt), nth(4, fr), env, cons([7, ndone, tail(todo), head(nxt), nth(4, fr)], rem))
        elif al_equal(kind, 8):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            else:
                nxt = head(todo)
                if (al_truthy(nth(4, fr)) and
                    pairp(head(nxt)) and
                    symbolp(head(head(nxt))) and
                    al_equal(string_downcase(str(head(head(nxt)))), ":after")):
                    return xa_mod_rw_expr_eval(nth(1, head(nxt)), nth(5, fr), env, cons([9, ndone, tail(todo), tail(nxt), True, nth(5, fr)], rem))
                else:
                    pr = xa_mod_pat_eval(head(nxt), None, env, nth(5, fr), None)
                    return xa_mod_rw_expr_list(tail(nxt), tail(pr), env, cons([8, ndone, tail(todo), head(pr), nth(4, fr), nth(5, fr)], rem))
        else:
            abody = xa_mod_rw_exprs(nth(3, fr), nth(5, fr), env)
            ncl = cons([sym(":after"), val], abody)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            else:
                nxt = head(todo)
                pr = xa_mod_pat_eval(head(nxt), None, env, nth(5, fr), None)
                return xa_mod_rw_expr_list(tail(nxt), tail(pr), env, cons([8, ndone, tail(todo), head(pr), True, nth(5, fr)], rem))

# Entry point qualifying all module-scoped references in an expression under a given lexical scope.
def xa_mod_rw_expr(expr, lex, env):
    return xa_mod_rw_expr_eval(expr, lex, env, None)

# Qualifies a list of expressions under a shared lexical scope during module expansion.
def xa_mod_rw_exprs(xs, lex, env):
    if (xs is None):
        return None
    else:
        return xa_mod_rw_exprs_loop(xs, lex, env, None)

# Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions.
def xa_mod_rw_exprs_loop(xs, lex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_mod_rw_exprs_loop(tail(xs), lex, env, cons(xa_mod_rw_expr(head(xs), lex, env), acc))

# Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
# (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
def xa_mod_param_lex_loop(ps, lex):
    if (not pairp(ps)):
        return lex
    else:
        p = head(ps)
        nm = string_downcase((str(head(p)) if pairp(p) else str(p)))
        return xa_mod_param_lex_loop(tail(ps), xa_avl_put(nm, True, lex))

# Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
# a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
def xa_mod_rw_params_loop(ps, lex, env, acc):
    if (ps is None):
        return [reverse(acc), lex]
    elif (not pairp(ps)):
        return [xa_rev_prepend(acc, ps), lex]
    else:
        return xa_mod_rw_params_loop(tail(ps), lex, env, cons(xa_mod_rw_param_spec(head(ps), lex, env), acc))

# Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
# `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
def xa_mod_rw_param_spec(p, lex, env):
    if (pairp(p) and pairp(tail(p))):
        nt = xa_mod_rw_type_lex(nth(1, p), xa_nth_safe(11, env), env, lex)
        tl = tail(tail(p))
        if pairp(tl):
            return cons(head(p), cons(nt, cons(xa_mod_rw_expr(head(tl), lex, env), tail(tl))))
        else:
            return cons(head(p), cons(nt, tl))
    else:
        return p

# Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
# for predicates.
def xa_mod_rw_params(ps, lex, env):
    nlex = xa_mod_param_lex_loop(ps, lex)
    return xa_mod_rw_params_loop(ps, nlex, env, None)

# Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
# the function body.
def xa_mod_rw_contracts_body(xs, lex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        f = head(xs)
        if ((not (tail(xs) is None)) and pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "ensures"):
                elex = xa_avl_put("result", True, lex)
                return xa_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xa_mod_rw_exprs(tail(f), elex, env)), acc))
            elif (al_equal(hn, "requires") or al_equal(hn, "decreases")):
                return xa_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xa_mod_rw_exprs(tail(f), lex, env)), acc))
            else:
                return xa_mod_rw_exprs_rev(xs, lex, env, acc)
        else:
            return xa_mod_rw_exprs_rev(xs, lex, env, acc)

# Tail-recursively qualifies remaining body forms onto an existing reversed accumulator.
def xa_mod_rw_exprs_rev(xs, lex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_mod_rw_exprs_rev(tail(xs), lex, env, cons(xa_mod_rw_expr(head(xs), lex, env), acc))

