# [Alien pure view (python) | 225 fns, 0 structs | 23 effectful]
# effects: sys-exec=1, io=4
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
# "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
# variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
# alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
def xae_smv_table(forms, smap):
    return xae_smv_table_loop(forms, smap, xae_smv_decl_loop(forms, map_put(map_put({}, " tp", {}), " smap", smap)))

# Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
# xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
def xae_smv_decl_loop(forms, tbl):
    if pairp(forms):
        f = head(forms)
        hn = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and al_truthy(xae_proper_list_p(f)))
            else ""
        )
        hdr = (None if al_equal(hn, "") else xae_smv_type_hdr(head(tail(f))))
        return xae_smv_decl_loop(tail(forms), (tbl if (hdr is None) else (xae_smv_add_tps(map_put(tbl, ("n:" + head(hdr)), xae_proper_list_len_loop(tail(hdr), 0)), tail(hdr)) if (al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "newtype")) else (map_put(map_put(tbl, ("t:" + head(hdr)), [tail(hdr), nth(2, f)]), " al", True) if (al_equal(hn, "type") and al_num_eq(xae_proper_list_len_loop(f, 0), 3)) else tbl))))
    else:
        return tbl

# Pass 2: folds xae-smv-table-form over the top-level forms.
def xae_smv_table_loop(forms, smap, tbl):
    if pairp(forms):
        return xae_smv_table_loop(tail(forms), smap, xae_smv_table_form(head(forms), smap, tbl))
    else:
        return tbl

# Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
# first declaration of a name wins.
def xae_smv_table_form(f, smap, tbl):
    if (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and al_truthy(xae_proper_list_p(f))):
        hn = string_downcase(str(head(f)))
        hdr = xae_smv_type_hdr(head(tail(f)))
        if (hdr is None):
            return tbl
        elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
            return xae_smv_table_struct(f, hdr, smap, tbl)
        elif al_equal(hn, "data"):
            return xae_smv_table_data(f, hdr, tbl)
        else:
            return tbl
    else:
        return tbl

# Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed.
def xae_smv_type_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        return cons(string_downcase(str(hdr)), None)
    elif (pairp(hdr) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        pairp(tail(hdr)) and
        al_truthy(xae_proper_list_p(hdr))):
        return cons(string_downcase(str(head(hdr))), reverse(xae_collect_sym_strs(tail(hdr), None)))
    else:
        return None

# Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams).
def xae_smv_add_tps(tbl, tps):
    if (tps is None):
        return tbl
    else:
        return map_put(tbl, " tp", xae_tparam_set(tps, tbl.get(" tp")))

# Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list).
def xae_smv_table_struct(f, hdr, smap, tbl):
    key = ("s:" + head(hdr))
    fields = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tail(hdr), {}), smap)
    nf = xae_proper_list_len_loop(fields, 0)
    if ((key in tbl) or (nf < 0)):
        return tbl
    else:
        return map_put(tbl, key, nf)

# Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
# variant or field spec is skipped.
def xae_smv_table_data(f, hdr, tbl):
    tname = head(hdr)
    vs = (
        sym("bad")
        if (("d:" + tname) in tbl)
        else xae_smv_variants(tail(tail(f)), xae_smv_id_sub(tail(hdr), {}), tbl, None)
    )
    if al_eq(vs, sym("bad")):
        return tbl
    else:
        return xae_smv_put_vars(vs, tname, map_put(tbl, ("d:" + tname), [tname, vs, tail(hdr)]))

# Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`.
def xae_smv_variants(vars, sub, tbl, acc):
    if (vars is None):
        return reverse(acc)
    elif (not pairp(vars)):
        return sym("bad")
    else:
        v = head(vars)
        if (symbolp(v) and (not (v is None))):
            return xae_smv_variants(tail(vars), sub, tbl, cons([string_downcase(str(v)), 0, None], acc))
        elif (pairp(v) and symbolp(head(v)) and (not (head(v) is None)) and al_truthy(xae_proper_list_p(v))):
            raws = xae_smv_raw_ftypes(tail(v), sub, tbl, None)
            if al_eq(raws, sym("bad")):
                return sym("bad")
            else:
                return xae_smv_variants(tail(vars), sub, tbl, cons([string_downcase(str(head(v))), xae_proper_list_len_loop(raws, 0), raws], acc))
        else:
            return sym("bad")

# True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
# generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
def xae_smv_bare_prom_p(sp, sub, tbl) -> bool:
    if ((sp is None) or al_eq(sp, True)):
        return None
    else:
        low = string_downcase(str(sp))
        nar = tbl.get(("n:" + low))
        tal = tbl.get(("t:" + low))
        sar = xae_lookup_tdecl_arity(low, tbl.get(" smap"))
        if (not (nar is None)):
            return al_bool(al_num_eq(nar, 0))
        elif (not (tal is None)):
            return al_bool((al_at(tal, 0) is None))
        elif (not (sar is None)):
            return al_bool(al_num_eq(sar, 0))
        elif ((low in sub) and (al_len(low) > 0) and (not al_num_eq(al_at(low, 0), 33))):
            return True
        else:
            return xae_promotable_builtin_p(sp)

# Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
# auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
def xae_smv_raw_ftypes(specs, sub, tbl, acc):
    if (specs is None):
        return reverse(acc)
    else:
        sp = head(specs)
        if (symbolp(sp) and (not (sp is None))):
            return xae_smv_raw_ftypes(tail(specs), sub, tbl, cons(
                (xae_smv_expand_type(sp, sub, tbl) if al_truthy(xae_smv_bare_prom_p(sp, sub, tbl)) else 0),
                acc
            ))
        elif (pairp(sp) and symbolp(head(sp)) and pairp(tail(sp)) and (tail(tail(sp)) is None)):
            return xae_smv_raw_ftypes(tail(specs), sub, tbl, cons(xae_smv_expand_type(head(tail(sp)), sub, tbl), acc))
        else:
            return sym("bad")

# Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name.
def xae_smv_put_vars(vs, tname, tbl):
    if (vs is None):
        return tbl
    else:
        key = ("v:" + al_at(head(vs), 0))
        return xae_smv_put_vars(tail(vs), tname, (tbl if (key in tbl) else map_put(tbl, key, [tname, al_at(head(vs), 1)])))

# Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap).
def xae_smv_id_sub(tps, acc):
    if pairp(tps):
        return xae_smv_id_sub(tail(tps), map_put(acc, head(tps), string_to_symbol(head(tps))))
    else:
        return acc

# Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise).
def xae_smv_expand_type(te, sub, tbl):
    if al_truthy(tbl.get(" al")):
        return xae_smv_ta(te, sub, {}, tbl, 64)
    else:
        return te

# Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
# aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
# bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
# (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
def xae_smv_ta(te, submap, vis, tbl, fuel: int):
    if (fuel <= 0):
        return te
    elif (symbolp(te) and (not (te is None))):
        low = string_downcase(str(te))
        ent = tbl.get(("t:" + low))
        if (low in submap):
            return submap.get(low)
        elif (ent is None):
            if ((al_len(vis) > 0) and al_equal(tbl.get(("n:" + low)), 0)):
                return [sym("struct"), te]
            else:
                return te
        elif ((not (al_at(ent, 0) is None)) or (low in vis)):
            return te
        else:
            return xae_smv_ta(al_at(ent, 1), {}, map_put(vis, low, True), tbl, al_wrap((fuel - 1)))
    elif (pairp(te) and
        symbolp(head(te)) and
        (not (head(te) is None)) and
        al_truthy(xae_proper_list_p(te))):
        hs = string_downcase(str(head(te)))
        ent = tbl.get(("t:" + hs))
        if (al_equal(hs, "struct") or al_equal(hs, "fn")):
            return te
        elif (ent is None):
            if (tail(te) is None):
                return te
            else:
                return cons(head(te), xae_smv_ta_list(tail(te), submap, vis, tbl, fuel))
        elif ((hs in vis) or
            (not al_num_eq(xae_proper_list_len_loop(al_at(ent, 0), 0), xae_proper_list_len_loop(tail(te), 0)))):
            return te
        else:
            return xae_smv_ta(al_at(ent, 1), xae_smv_bind_sub(al_at(ent, 0), xae_smv_ta_list(tail(te), submap, vis, tbl, fuel), {}), map_put(vis, hs, True), tbl, al_wrap((fuel - 1)))
    else:
        return te

# Expands each type of a list (alias arguments or constructor arguments) under the current substitution.
def xae_smv_ta_list(xs, submap, vis, tbl, fuel: int):
    if pairp(xs):
        return cons(
            xae_smv_ta(head(xs), submap, vis, tbl, fuel),
            xae_smv_ta_list(tail(xs), submap, vis, tbl, fuel)
        )
    else:
        return None

# Binds alias parameters to their expanded argument types (xa-ta-bind-submap).
def xae_smv_bind_sub(tps, vals, acc):
    if (pairp(tps) and pairp(vals)):
        return xae_smv_bind_sub(tail(tps), tail(vals), map_put(acc, head(tps), head(vals)))
    else:
        return acc

# Variant record #(type nfields) of a lowercase name, or nil.
def xae_smv_var(tbl, nm: str):
    return tbl.get(("v:" + nm))

# Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
# names a variant.
def xae_smv_pvar_p(p, allow_adt, tbl) -> bool:
    return (
        (
            lambda nm:
                (
                    al_bool((not al_equal(nm, "_"))) and
                    (
                        al_bool((not al_equal(nm, "nil"))) and
                        (
                            al_bool((not al_equal(nm, "t"))) and
                            (al_bool((not al_truthy(allow_adt))) or al_bool((xae_smv_var(tbl, nm) is None)))
                        )
                    )
                )
        )(string_downcase(str(p)))
        if symbolp(p)
        else None
    )

# Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
# (65536 steps, 512 `or` patterns, 64 queued alternatives).
def xae_smv_dup_loop(stk, seen, alts, allow_adt, tbl, brcnt: int, orsteps: int, steps: int):
    if (steps > 65536):
        return xae_raise("Match pattern complexity limit exceeded")
    else:
        nsteps = al_wrap((steps + 1))
        if (stk is None):
            if (alts is None):
                return True
            else:
                return xae_smv_dup_loop(head(head(alts)), tail(head(alts)), tail(alts), allow_adt, tbl, brcnt, orsteps, nsteps)
        elif al_truthy(xae_smv_pvar_p(head(stk), allow_adt, tbl)):
            low = string_downcase(str(head(stk)))
            if (low in seen):
                return xae_raise(("Match error: duplicate pattern variable " + str(head(stk))))
            else:
                return xae_smv_dup_loop(tail(stk), map_put(seen, low, True), alts, allow_adt, tbl, brcnt, orsteps, nsteps)
        elif ((not pairp(head(stk))) or (not symbolp(head(head(stk))))):
            return xae_smv_dup_loop(tail(stk), seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
        else:
            p = head(stk)
            rem = tail(stk)
            hn = string_downcase(str(head(p)))
            if (not al_truthy(xae_proper_list_p(tail(p)))):
                return xae_raise(("match: invalid or pattern" if al_equal(hn, "or") else "match: invalid pattern list"))
            elif al_equal(hn, "quote"):
                if (pairp(tail(p)) and (tail(tail(p)) is None)):
                    return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
                else:
                    return xae_raise("Match error: quote pattern expects 1 argument")
            elif al_equal(hn, "__xa_vec_lit"):
                return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            elif al_equal(hn, ":"):
                sub = (cons(head(tail(p)), rem) if pairp(tail(p)) else rem)
                return xae_smv_dup_loop(sub, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            elif al_equal(hn, "record"):
                it = xae_t18_rec_extract_items(tail(p), None, None)
                ns = xae_t18_smv_add_binders_dup(head(it), seen)
                return xae_smv_dup_loop(xae_rev_onto(tail(it), rem), ns, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            elif al_equal(hn, "or"):
                nos = al_wrap((orsteps + 1))
                if (nos > 512):
                    return xae_raise("Match error: pattern or-expansion limit exceeded")
                elif (tail(p) is None):
                    return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, nos, nsteps)
                else:
                    pr = xae_smv_dup_push_or(tail(tail(p)), rem, seen, alts, brcnt)
                    return xae_smv_dup_loop(cons(head(tail(p)), rem), seen, head(pr), allow_adt, tbl, tail(pr), nos, nsteps)
            else:
                return xae_smv_dup_loop(xae_rev_onto(tail(p), rem), seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)

# Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap).
def xae_smv_dup_push_or(args, rem, seen, alts, brcnt: int):
    if pairp(args):
        nb = al_wrap((brcnt + 1))
        if (nb > 64):
            return xae_raise("Match error: pattern or-expansion limit exceeded")
        else:
            return xae_smv_dup_push_or(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb)
    else:
        return cons(alts, brcnt)

# Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`).
def xae_smv_flat_vars(stk, allow_adt, tbl, vset):
    if (stk is None):
        return vset
    elif al_truthy(xae_smv_pvar_p(head(stk), allow_adt, tbl)):
        return xae_smv_flat_vars(tail(stk), allow_adt, tbl, map_put(vset, string_downcase(str(head(stk))), True))
    elif ((not pairp(head(stk))) or (not symbolp(head(head(stk))))):
        return xae_smv_flat_vars(tail(stk), allow_adt, tbl, vset)
    else:
        p = head(stk)
        hn = string_downcase(str(head(p)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_smv_flat_vars(tail(stk), allow_adt, tbl, vset)
        elif al_equal(hn, ":"):
            return xae_smv_flat_vars((cons(head(tail(p)), tail(stk)) if pairp(tail(p)) else tail(stk)), allow_adt, tbl, vset)
        elif al_equal(hn, "record"):
            it = xae_t18_rec_extract_items(tail(p), None, None)
            return xae_smv_flat_vars(xae_rev_onto(tail(it), tail(stk)), allow_adt, tbl, xae_t18_add_binders_set(head(it), vset))
        elif al_equal(hn, "or"):
            return xae_smv_flat_vars((cons(head(tail(p)), tail(stk)) if pairp(tail(p)) else tail(stk)), allow_adt, tbl, vset)
        else:
            return xae_smv_flat_vars(xae_rev_onto(tail(p), tail(stk)), allow_adt, tbl, vset)

# Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included.
def xae_smv_collect_ors(stk, acc):
    if (stk is None):
        return acc
    elif ((not pairp(head(stk))) or (not symbolp(head(head(stk))))):
        return xae_smv_collect_ors(tail(stk), acc)
    else:
        p = head(stk)
        hn = string_downcase(str(head(p)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_smv_collect_ors(tail(stk), acc)
        elif al_equal(hn, ":"):
            return xae_smv_collect_ors((cons(head(tail(p)), tail(stk)) if pairp(tail(p)) else tail(stk)), acc)
        elif al_equal(hn, "record"):
            it = xae_t18_rec_extract_items(tail(p), None, None)
            return xae_smv_collect_ors(xae_rev_onto(tail(it), tail(stk)), acc)
        else:
            return xae_smv_collect_ors(xae_rev_onto(tail(p), tail(stk)), (cons(tail(p), acc) if al_equal(hn, "or") else acc))

# Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
# variables of its first alternative.
def xae_smv_check_or_vars(pat, allow_adt, tbl):
    return xae_smv_check_or_list(xae_smv_collect_ors([pat], None), allow_adt, tbl)

# Checks each collected `or` alternative list in turn (xa-mac-check-one-or).
def xae_smv_check_or_list(ors, allow_adt, tbl):
    if (ors is None):
        return True
    elif ((head(ors) is None) or (not al_truthy(xae_proper_list_p(head(ors))))):
        return xae_raise("Match error: invalid or-pattern")
    else:
        alts = head(ors)
        ref = xae_smv_flat_vars([head(alts)], allow_adt, tbl, {})
        _ok = xae_smv_check_or_alts(tail(alts), ref, allow_adt, tbl)
        return xae_smv_check_or_list(tail(ors), allow_adt, tbl)

# Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop).
def xae_smv_check_or_alts(alts, ref, allow_adt, tbl):
    if (alts is None):
        return True
    elif al_truthy((
        lambda vs:
            (xae_var_keys_in_p(map_keys(vs), ref) if al_num_eq(al_len(vs), al_len(ref)) else None)
    )(xae_smv_flat_vars([head(alts)], allow_adt, tbl, {}))):
        return xae_smv_check_or_alts(tail(alts), ref, allow_adt, tbl)
    else:
        return xae_raise("Match error: or-pattern alternatives must bind identical variables")

# Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`.
def xae_smv_split_all(cls, acc):
    if pairp(cls):
        sc = xae_split_match_clause(head(cls))
        return xae_smv_split_all(tail(cls), cons([xae_norm_top_pat(al_at(sc, 0), None), al_at(sc, 1), al_at(sc, 2), al_at(sc, 3)], acc))
    else:
        return reverse(acc)

# Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order.
def xae_smv_check_dups(scls, allow_adt, tbl):
    if (scls is None):
        return True
    else:
        pat = al_at(head(scls), 0)
        _d = xae_smv_dup_loop([pat], {}, None, allow_adt, tbl, 1, 0, 0)
        _o = xae_smv_check_or_vars(pat, allow_adt, tbl)
        return xae_smv_check_dups(tail(scls), allow_adt, tbl)

# Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
# alternative) names, or nil.
def xae_smv_detect_pat(stk, tbl):
    if (stk is None):
        return None
    elif (pairp(head(stk)) and symbolp(head(head(stk)))):
        pat = head(stk)
        hn = string_downcase(str(head(pat)))
        if al_equal(hn, "or"):
            return xae_smv_detect_pat(append((tail(pat) if al_truthy(xae_proper_list_p(tail(pat))) else None), tail(stk)), tbl)
        else:
            v = xae_smv_var(tbl, hn)
            if (v is None):
                return xae_smv_detect_pat(tail(stk), tbl)
            else:
                return tbl.get(("d:" + al_at(v, 0)))
    elif symbolp(head(stk)):
        sn = string_downcase(str(head(stk)))
        if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t") or al_equal(sn, "nil")):
            return xae_smv_detect_pat(tail(stk), tbl)
        else:
            v = xae_smv_var(tbl, sn)
            if (v is None):
                return xae_smv_detect_pat(tail(stk), tbl)
            else:
                return tbl.get(("d:" + al_at(v, 0)))
    else:
        return xae_smv_detect_pat(tail(stk), tbl)

# Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant.
def xae_smv_detect(cls, tbl):
    if pairp(cls):
        hit = (xae_smv_detect_pat([head(head(cls))], tbl) if pairp(head(cls)) else None)
        if (hit is None):
            return xae_smv_detect(tail(cls), tbl)
        else:
            return hit
    else:
        return None

# Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)?
def xae_smv_any_adt_pat(stk, tbl):
    if (stk is None):
        return None
    elif (pairp(head(stk)) and symbolp(head(head(stk)))):
        pat = head(stk)
        hn = string_downcase(str(head(pat)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_smv_any_adt_pat(tail(stk), tbl)
        elif al_equal(hn, ":"):
            return xae_smv_any_adt_pat((cons(head(tail(pat)), tail(stk)) if pairp(tail(pat)) else tail(stk)), tbl)
        elif al_equal(hn, "record"):
            it = xae_t18_rec_extract_items(tail(pat), None, None)
            return xae_smv_any_adt_pat(append(tail(it), tail(stk)), tbl)
        elif (not (xae_smv_var(tbl, hn) is None)):
            return True
        else:
            return xae_smv_any_adt_pat(append((tail(pat) if al_truthy(xae_proper_list_p(tail(pat))) else None), tail(stk)), tbl)
    elif symbolp(head(stk)):
        sn = string_downcase(str(head(stk)))
        if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t") or al_equal(sn, "nil")):
            return xae_smv_any_adt_pat(tail(stk), tbl)
        elif (not (xae_smv_var(tbl, sn) is None)):
            return True
        else:
            return xae_smv_any_adt_pat(tail(stk), tbl)
    else:
        return xae_smv_any_adt_pat(tail(stk), tbl)

# Mirrors xa-mac-has-any-adt-p over raw match clauses.
def xae_smv_any_adt(cls, tbl):
    if (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and al_truthy(xae_smv_any_adt_pat([head(head(cls))], tbl))):
        return True
    else:
        return xae_smv_any_adt(tail(cls), tbl)

# Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant).
def xae_smv_simple_fields_p(pats, tbl):
    if (not pairp(pats)):
        return True
    elif symbolp(head(pats)):
        nm = string_downcase(str(head(pats)))
        if (al_equal(nm, "nil") or al_equal(nm, "t") or (not (xae_smv_var(tbl, nm) is None))):
            return None
        else:
            return xae_smv_simple_fields_p(tail(pats), tbl)
    else:
        return None

# Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p).
def xae_smv_member_p(p, ps):
    if (ps is None):
        return None
    elif al_equal(p, head(ps)):
        return True
    else:
        return xae_smv_member_p(p, tail(ps))

# Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch.
def xae_smv_chk_arity(hn: str, v, got: int):
    if al_num_eq(got, al_at(v, 1)):
        return True
    else:
        return xae_raise(("Match error: variant " + hn + " expects " + str(al_at(v, 1)) + " fields, got " + str(got)))

# Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
# counts, duplicates against earlier arms) and returns #(seen seenpats owild).
def xae_smv_or_check(stk, tname, tbl, hasg, preseen, seen, seenpats, owild):
    if (stk is None):
        return [seen, seenpats, owild]
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or (symbolp(p) and al_equal(string_downcase(str(p)), "nil"))):
            return xae_raise("Match error: invalid nil pattern in data match")
        elif (pairp(p) and symbolp(head(p))):
            hn = string_downcase(str(head(p)))
            fargs = tail(p)
            if (not al_truthy(xae_proper_list_p(fargs))):
                return xae_raise("Match error: invalid pattern list in data match")
            elif al_equal(hn, "or"):
                if (fargs is None):
                    return xae_raise("Match error: empty or-pattern in data match")
                else:
                    return xae_smv_or_check(append(fargs, rem), tname, tbl, hasg, preseen, seen, seenpats, owild)
            else:
                v = xae_smv_var(tbl, hn)
                if (v is None):
                    return xae_raise(("Match error: unknown variant " + hn))
                elif (not al_equal(al_at(v, 0), tname)):
                    return xae_raise(("Match error: variant " + hn + " does not belong to data type " + tname))
                elif (not al_truthy(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, 0)))):
                    return None
                elif (hn in preseen):
                    return xae_raise(("Match error: duplicate pattern for variant " + hn))
                elif ((not al_truthy(hasg)) and al_truthy(xae_smv_member_p(p, seenpats))):
                    return xae_raise(("Match error: duplicate pattern for variant " + hn))
                else:
                    return xae_smv_or_check(rem, tname, tbl, hasg, preseen, (
                        map_put(seen, hn, True)
                        if ((not al_truthy(hasg)) and al_truthy(xae_smv_simple_fields_p(fargs, tbl)))
                        else seen
                    ), (seenpats if al_truthy(hasg) else cons(p, seenpats)), owild)
        elif symbolp(p):
            sn = string_downcase(str(p))
            v = (None if al_equal(sn, "t") else xae_smv_var(tbl, sn))
            if al_equal(sn, "t"):
                return xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, owild)
            elif (v is None):
                return xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, True)
            elif (not al_equal(al_at(v, 0), tname)):
                return xae_raise(("Match error: variant " + sn + " does not belong to data type " + tname))
            elif (not al_num_eq(al_at(v, 1), 0)):
                return xae_raise(("Match error: variant " + sn + " expects " + str(al_at(v, 1)) + " fields, got 0"))
            elif (sn in preseen):
                return xae_raise(("Match error: duplicate pattern for variant " + sn))
            elif ((not al_truthy(hasg)) and al_truthy(xae_smv_member_p(p, seenpats))):
                return xae_raise(("Match error: duplicate pattern for variant " + sn))
            else:
                return xae_smv_or_check(rem, tname, tbl, hasg, preseen, (seen if al_truthy(hasg) else map_put(seen, sn, True)), (seenpats if al_truthy(hasg) else cons(p, seenpats)), owild)
        else:
            return xae_raise("Match error: invalid pattern in data match")

# Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
# unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
# returns #(seen haswild) for the exhaustiveness check.
def xae_smv_adt_validate(scls, tname, tbl, seen, seenpats, haswild):
    if (scls is None):
        return [seen, haswild]
    elif al_truthy(haswild):
        return xae_raise("Match error: unreachable arm after wildcard")
    else:
        sc = head(scls)
        pat = al_at(sc, 0)
        hasg = al_at(sc, 1)
        if ((pat is None) or (symbolp(pat) and al_equal(string_downcase(str(pat)), "nil"))):
            return xae_raise("Match error: invalid nil pattern in data match")
        elif (pairp(pat) and symbolp(head(pat))):
            hn = string_downcase(str(head(pat)))
            fargs = tail(pat)
            if (not al_truthy(xae_proper_list_p(fargs))):
                return xae_raise("Match error: invalid pattern list in data match")
            elif al_equal(hn, "or"):
                if (fargs is None):
                    return xae_raise("Match error: empty or-pattern in data match")
                else:
                    ores = xae_smv_or_check(fargs, tname, tbl, hasg, seen, seen, seenpats, None)
                    return xae_smv_adt_validate(tail(scls), tname, tbl, al_at(ores, 0), al_at(ores, 1), (True if ((not al_truthy(hasg)) and al_truthy(al_at(ores, 2))) else haswild))
            else:
                v = xae_smv_var(tbl, hn)
                if (v is None):
                    return xae_raise(("Match error: unknown variant " + hn))
                elif (not al_equal(al_at(v, 0), tname)):
                    return xae_raise(("Match error: variant " + hn + " does not belong to data type " + tname))
                elif (not al_truthy(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, 0)))):
                    return None
                elif (hn in seen):
                    return xae_raise(("Match error: duplicate pattern for variant " + hn))
                elif ((not al_truthy(hasg)) and al_truthy(xae_smv_member_p(pat, seenpats))):
                    return xae_raise(("Match error: duplicate pattern for variant " + hn))
                else:
                    return xae_smv_adt_validate(tail(scls), tname, tbl, (
                        map_put(seen, hn, True)
                        if ((not al_truthy(hasg)) and al_truthy(xae_smv_simple_fields_p(fargs, tbl)))
                        else seen
                    ), (seenpats if al_truthy(hasg) else cons(pat, seenpats)), haswild)
        elif symbolp(pat):
            sn = string_downcase(str(pat))
            wild = (al_equal(sn, "_") or (al_equal(sn, "else") or al_equal(sn, "t")))
            v = (None if al_truthy(wild) else xae_smv_var(tbl, sn))
            if (v is None):
                return xae_smv_adt_validate(tail(scls), tname, tbl, seen, seenpats, (haswild if al_truthy(hasg) else True))
            elif (not al_equal(al_at(v, 0), tname)):
                return xae_raise(("Match error: variant " + sn + " does not belong to data type " + tname))
            elif (not al_num_eq(al_at(v, 1), 0)):
                return xae_raise(("Match error: variant " + sn + " expects " + str(al_at(v, 1)) + " fields, got 0"))
            elif (sn in seen):
                return xae_raise(("Match error: duplicate pattern for variant " + sn))
            elif ((not al_truthy(hasg)) and al_truthy(xae_smv_member_p(pat, seenpats))):
                return xae_raise(("Match error: duplicate pattern for variant " + sn))
            else:
                return xae_smv_adt_validate(tail(scls), tname, tbl, (seen if al_truthy(hasg) else map_put(seen, sn, True)), (seenpats if al_truthy(hasg) else cons(pat, seenpats)), haswild)
        else:
            return xae_raise("Match error: invalid pattern in data match")

# Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives.
def xae_smv_sub_or(alts, vn: str, acc):
    if pairp(alts):
        p = head(alts)
        if (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), "or")):
            return xae_smv_sub_or(append(tail(p), tail(alts)), vn, acc)
        elif (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), vn)):
            return xae_smv_sub_or(tail(alts), vn, cons(tail(p), acc))
        elif (symbolp(p) and al_equal(string_downcase(str(p)), vn)):
            return xae_smv_sub_or(tail(alts), vn, cons(None, acc))
        else:
            return xae_smv_sub_or(tail(alts), vn, acc)
    else:
        return acc

# Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order).
def xae_smv_ung_rows(scls, vn: str, acc):
    if (scls is None):
        return acc
    else:
        pat = al_at(head(scls), 0)
        return xae_smv_ung_rows(tail(scls), vn, (acc if al_truthy(al_at(head(scls), 1)) else ((
            lambda hn:
                (xae_smv_sub_or(tail(pat), vn, acc) if al_equal(hn, "or") else (cons(tail(pat), acc) if al_equal(hn, vn) else acc))
        )(string_downcase(str(head(pat)))) if (pairp(pat) and symbolp(head(pat))) else (cons(None, acc) if (symbolp(pat) and al_equal(string_downcase(str(pat)), vn)) else acc))))

# Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`.
def xae_smv_targ_for(s: str, rt, tps, targs):
    if (not pairp(tps)):
        return rt
    elif al_equal(s, head(tps)):
        if pairp(targs):
            return head(targs)
        else:
            return 0
    else:
        return xae_smv_targ_for(s, rt, tail(tps), (tail(targs) if pairp(targs) else None))

# Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept).
def xae_smv_subst(rt, tps, targs):
    if (symbolp(rt) and (not (rt is None))):
        return xae_smv_targ_for(string_downcase(str(rt)), rt, tps, targs)
    elif (pairp(rt) and pairp(tail(rt)) and al_truthy(xae_proper_list_p(rt))):
        return cons(head(rt), xae_smv_domains(tail(rt), tps, targs))
    else:
        return rt

# Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments.
def xae_smv_domains(raws, tps, targs):
    if pairp(raws):
        return cons(xae_smv_subst(head(raws), tps, targs), xae_smv_domains(tail(raws), tps, targs))
    else:
        return None

# Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
# (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
# a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
def xae_smv_resolve(rt, tbl, fntps):
    if (rt is None):
        return None
    elif symbolp(rt):
        s = string_downcase(str(rt))
        if (((s in tbl.get(" tp")) and (not al_equal(tbl.get(("n:" + s)), 0))) or (s in fntps)):
            return None
        else:
            d = tbl.get(("d:" + s))
            if (d is None):
                return None
            else:
                return cons(d, None)
    elif (pairp(rt) and
        symbolp(head(rt)) and
        (not (head(rt) is None)) and
        al_truthy(xae_proper_list_p(rt))):
        d = tbl.get(("d:" + string_downcase(str(head(rt)))))
        if (d is None):
            return None
        else:
            return cons(d, tail(rt))
    else:
        return None

# Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not.
def xae_smv_wild_p(p, tbl) -> bool:
    if symbolp(p):
        sn = string_downcase(str(p))
        if al_equal(sn, "_"):
            return True
        elif (al_equal(sn, "nil") or al_equal(sn, "t")):
            return None
        else:
            return al_bool((xae_smv_var(tbl, sn) is None))
    else:
        return None

# Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p).
def xae_smv_wild_row_p(rows, tbl):
    if (rows is None):
        return None
    elif al_truthy(xae_smv_all_wild_p(head(rows), tbl)):
        return True
    else:
        return xae_smv_wild_row_p(tail(rows), tbl)

# Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p).
def xae_smv_all_wild_p(row, tbl):
    if (not pairp(row)):
        return True
    elif al_truthy(xae_smv_wild_p(head(row), tbl)):
        return xae_smv_all_wild_p(tail(row), tbl)
    else:
        return None

# Builds `n` wildcard cells (xa-mac-mat-mk-wilds).
def xae_smv_wilds(n: int, acc):
    if (n <= 0):
        return acc
    else:
        return xae_smv_wilds(al_wrap((n - 1)), cons(sym("_"), acc))

# Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`.
def xae_smv_replace_col(row, c: int, sub, acc):
    if (not pairp(row)):
        return reverse(acc)
    elif al_num_eq(c, 0):
        return xae_smv_replace_col(tail(row), al_wrap((c - 1)), sub, xae_rev_onto(sub, acc))
    else:
        return xae_smv_replace_col(tail(row), al_wrap((c - 1)), sub, cons(head(row), acc))

# Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list.
def xae_smv_flat_ors(stk, acc):
    if (stk is None):
        return reverse(acc)
    elif (pairp(head(stk)) and
        symbolp(head(head(stk))) and
        al_equal(string_downcase(str(head(head(stk)))), "or")):
        return xae_smv_flat_ors(append(tail(head(stk)), tail(stk)), acc)
    else:
        return xae_smv_flat_ors(tail(stk), cons(head(stk), acc))

# Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`.
def xae_smv_expand_rows(rows, c: int, acc):
    if (rows is None):
        return reverse(acc)
    else:
        pc = nth(c, head(rows))
        if (pairp(pc) and symbolp(head(pc)) and al_equal(string_downcase(str(head(pc))), "or")):
            return xae_smv_expand_rows(tail(rows), c, xae_smv_expand_alts(head(rows), c, xae_smv_flat_ors(tail(pc), None), acc))
        else:
            return xae_smv_expand_rows(tail(rows), c, cons(head(rows), acc))

# Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts).
def xae_smv_expand_alts(row, c: int, alts, acc):
    if (alts is None):
        return acc
    else:
        return xae_smv_expand_alts(row, c, tail(alts), cons(xae_smv_replace_col(row, c, [head(alts)], None), acc))

# Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1.
def xae_smv_find_col(rows, c: int, ncols: int, tbl):
    if (c >= ncols):
        return -1
    elif al_truthy(xae_smv_col_nonwild_p(rows, c, tbl)):
        return c
    else:
        return xae_smv_find_col(rows, al_wrap((c + 1)), ncols, tbl)

# Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p).
def xae_smv_col_nonwild_p(rows, c: int, tbl):
    if (rows is None):
        return None
    elif al_truthy(xae_smv_wild_p(nth(c, head(rows)), tbl)):
        return xae_smv_col_nonwild_p(tail(rows), c, tbl)
    else:
        return True

# Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
# only the wildcard rows (the default matrix of an open domain).
def xae_smv_spec_rows(rows, c: int, vname, varity: int, tbl, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        pc = nth(c, row)
        if al_truthy(xae_smv_wild_p(pc, tbl)):
            return xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, xae_smv_wilds(varity, None), None), acc))
        elif (al_truthy(vname) and
            pairp(pc) and
            symbolp(head(pc)) and
            al_equal(string_downcase(str(head(pc))), vname) and
            al_num_eq(xae_proper_list_len_loop(tail(pc), 0), varity)):
            return xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, tail(pc), None), acc))
        elif (al_truthy(vname) and
            symbolp(pc) and
            al_equal(string_downcase(str(pc)), vname) and
            al_num_eq(varity, 0)):
            return xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, None, None), acc))
        else:
            return xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, acc)

# Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT.
def xae_smv_push_vars(vs, drec, targs, rows, types, c: int, tbl, work):
    if pairp(vs):
        fields = xae_smv_domains(al_at(head(vs), 2), al_at(drec, 2), targs)
        srows = xae_smv_spec_rows(rows, c, al_at(head(vs), 0), xae_proper_list_len_loop(fields, 0), tbl, None)
        return xae_smv_push_vars(tail(vs), drec, targs, rows, types, c, tbl, cons(cons(srows, xae_smv_replace_col(types, c, fields, None)), work))
    else:
        return work

# Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist.
def xae_smv_exhaust(work, tbl, fntps):
    if (work is None):
        return True
    else:
        rows = head(head(work))
        types = tail(head(work))
        rem = tail(work)
        if (rows is None):
            return None
        elif al_truthy(xae_smv_wild_row_p(rows, tbl)):
            return xae_smv_exhaust(rem, tbl, fntps)
        else:
            c = xae_smv_find_col(rows, 0, xae_proper_list_len_loop(types, 0), tbl)
            erows = xae_smv_expand_rows(rows, c, None)
            dr = xae_smv_resolve(nth(c, types), tbl, fntps)
            if al_truthy(dr):
                return xae_smv_exhaust(xae_smv_push_vars(al_at(head(dr), 1), head(dr), tail(dr), erows, types, c, tbl, rem), tbl, fntps)
            else:
                return xae_smv_exhaust(cons(
                    cons(xae_smv_spec_rows(erows, c, None, 0, tbl, None), xae_smv_replace_col(types, c, None, None)),
                    rem
                ), tbl, fntps)

# Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
# matrix proof over its field domains instantiated with the scrutinee's type arguments.
def xae_smv_check_exhaust(vs, seen, tname: str, scls, targs, drec, tbl, fntps):
    if (not pairp(vs)):
        return True
    elif (al_at(head(vs), 0) in seen):
        return xae_smv_check_exhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps)
    else:
        vn = al_at(head(vs), 0)
        rows = xae_smv_ung_rows(scls, vn, None)
        if ((not (rows is None)) and
            al_truthy(xae_smv_exhaust([cons(rows, xae_smv_domains(al_at(head(vs), 2), al_at(drec, 2), targs))], tbl, fntps))):
            return xae_smv_check_exhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps)
        else:
            return xae_raise(("Non-exhaustive match on " + tname + ": missing variant " + vn))

# Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
# head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
def xae_smv_pt_chk(pat, allow_adt, tbl):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return True
    elif symbolp(pat):
        nm = string_downcase(str(pat))
        v = (
            None
            if ((not al_truthy(allow_adt)) or al_equal(nm, "nil") or al_equal(nm, "t"))
            else xae_smv_var(tbl, nm)
        )
        if ((v is None) or al_num_eq(al_at(v, 1), 0)):
            return True
        else:
            return xae_raise(("Match error: variant " + nm + " expects " + str(al_at(v, 1)) + " fields, got 0"))
    elif (not pairp(pat)):
        return True
    elif (not symbolp(head(pat))):
        return xae_raise("match: invalid pattern")
    else:
        hn = string_downcase(str(head(pat)))
        args = tail(pat)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return True
        elif al_equal(hn, "record"):
            return xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, None)
        elif al_equal(hn, ":"):
            return xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, None)
        elif (al_equal(hn, "list") or al_equal(hn, "vec")):
            return xae_smv_pt_chk_list(args, allow_adt, tbl)
        elif al_equal(hn, "or"):
            return xae_t18_smv_pt_chk_or_list(args, allow_adt, tbl, True)
        elif al_equal(hn, "cons"):
            if al_num_eq(xae_proper_list_len_loop(args, 0), 2):
                return xae_smv_pt_chk_list(args, allow_adt, tbl)
            else:
                return xae_raise("match: cons pattern expects 2 args")
        elif (not (tbl.get(("s:" + hn)) is None)):
            if al_num_eq(xae_proper_list_len_loop(args, 0), tbl.get(("s:" + hn))):
                return xae_smv_pt_chk_list(args, allow_adt, tbl)
            else:
                return xae_raise(("match: wrong arity for struct " + hn))
        else:
            v = xae_smv_var(tbl, hn)
            if (v is None):
                return xae_raise(("match: unknown pattern head: " + hn))
            else:
                xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(args, 0))
                return xae_smv_pt_chk_list(args, allow_adt, tbl)

# Applies xae-smv-pt-chk to each subpattern in order.
def xae_smv_pt_chk_list(xs, allow_adt, tbl):
    if pairp(xs):
        xae_smv_pt_chk(head(xs), allow_adt, tbl)
        return xae_smv_pt_chk_list(tail(xs), allow_adt, tbl)
    else:
        return True

# Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)?
def xae_smv_has_or_vars(stk, allow_adt, tbl):
    if (stk is None):
        return None
    elif ((not pairp(head(stk))) or (not symbolp(head(head(stk))))):
        return xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
    else:
        p = head(stk)
        hn = string_downcase(str(head(p)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
        elif al_equal(hn, ":"):
            return xae_smv_has_or_vars((cons(head(tail(p)), tail(stk)) if pairp(tail(p)) else tail(stk)), allow_adt, tbl)
        elif al_equal(hn, "record"):
            it = xae_t18_rec_extract_items(tail(p), None, None)
            return xae_smv_has_or_vars(xae_rev_onto(tail(it), tail(stk)), allow_adt, tbl)
        elif al_equal(hn, "or"):
            if (al_len(xae_smv_flat_vars([p], allow_adt, tbl, {})) > 0):
                return True
            else:
                return xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
        else:
            return xae_smv_has_or_vars(xae_rev_onto(tail(p), tail(stk)), allow_adt, tbl)

# Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none).
def xae_smv_find_or(cur, ctx):
    if pairp(cur):
        hd = head(cur)
        if (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
            return xae_smv_find_or_cont(cur, ctx)
        elif (symbolp(hd) and al_equal(string_downcase(str(hd)), ":")):
            return xae_t18_smv_find_or_ty(cur, ctx)
        elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "record")):
            return xae_t18_smv_find_or_rec(cur, ctx)
        elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "or")):
            return xae_smv_plug_alts(tail(cur), ctx, None)
        else:
            return xae_smv_find_or(head(cur), cons(cons(None, tail(cur)), ctx))
    else:
        return xae_smv_find_or_cont(cur, ctx)

# Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont).
def xae_smv_find_or_cont(val, ctx):
    if (ctx is None):
        return None
    else:
        ndone = cons(val, head(head(ctx)))
        todo = tail(head(ctx))
        if pairp(todo):
            return xae_smv_find_or(head(todo), cons(cons(ndone, tail(todo)), tail(ctx)))
        else:
            return xae_smv_find_or_cont(reverse(ndone), tail(ctx))

# Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts).
def xae_smv_plug_alts(alts, ctx, acc):
    if pairp(alts):
        return xae_smv_plug_alts(tail(alts), ctx, cons(xae_smv_plug(head(alts), ctx), acc))
    else:
        return reverse(acc)

# Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx).
def xae_smv_plug(val, ctx):
    if (ctx is None):
        return val
    else:
        return xae_smv_plug(xae_rev_onto(head(head(ctx)), cons(val, tail(head(ctx)))), tail(ctx))

# Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches.
def xae_smv_dist_ors(todo, done, cnt: int):
    if (todo is None):
        return reverse(done)
    else:
        ex = xae_smv_find_or(head(todo), None)
        if (ex is None):
            return xae_smv_dist_ors(tail(todo), cons(head(todo), done), cnt)
        else:
            nc = al_wrap((cnt + xae_proper_list_len_loop(ex, 0)))
            if (nc > 128):
                return xae_raise("Match error: or-pattern expansion exceeds 128 branches")
            else:
                return xae_smv_dist_ors(append(ex, tail(todo)), done, nc)

# Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
# into disjuncts lowered last-first, any other pattern is lowered as is.
def xae_smv_arm_chk(pat, allow_adt, tbl):
    xae_t18_chk_no_dflt_in_or(pat, None)
    if al_truthy(xae_smv_has_or_vars([pat], allow_adt, tbl)):
        return xae_smv_pt_chk_list(reverse(xae_smv_dist_ors([pat], None, 0)), allow_adt, tbl)
    else:
        return xae_smv_pt_chk(pat, allow_adt, tbl)

# Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one).
def xae_smv_arms_chk(rscls, allow_adt, tbl):
    if (rscls is None):
        return True
    else:
        xae_smv_arm_chk(al_at(head(rscls), 0), allow_adt, tbl)
        return xae_smv_arms_chk(tail(rscls), allow_adt, tbl)

# Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls).
def xae_smv_norm_adt(scls, acc):
    if (scls is None):
        return reverse(acc)
    else:
        sc = head(scls)
        pat = al_at(sc, 0)
        low = (string_downcase(str(pat)) if symbolp(pat) else "")
        return xae_smv_norm_adt(tail(scls), cons(
            [
                (sym("_") if (al_equal(low, "t") or al_equal(low, "else")) else pat),
                al_at(sc, 1),
                al_at(sc, 2),
                al_at(sc, 3)
            ],
            acc
        ))

# Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
# whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
def xae_smv_scrut_targs(scrut, tname: str, mtp):
    if (symbolp(scrut) and (not (scrut is None)) and (not (mtp is None))):
        rt = mtp.get(string_downcase(str(scrut)))
        if (pairp(rt) and
            symbolp(head(rt)) and
            (not (head(rt) is None)) and
            al_equal(string_downcase(str(head(rt))), tname)):
            return tail(rt)
        else:
            return None
    else:
        return None

# Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs).
def xae_smv_adt_pat_chk(pat, tbl):
    if (not pairp(pat)):
        return True
    elif (not symbolp(head(pat))):
        return xae_raise("match: invalid pattern")
    elif al_equal(string_downcase(str(head(pat))), "or"):
        return xae_smv_adt_pat_chk_list(tail(pat), tbl)
    else:
        return xae_smv_pt_chk_list(tail(pat), True, tbl)

# Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern.
def xae_smv_adt_pat_chk_list(pats, tbl):
    if pairp(pats):
        xae_smv_adt_pat_chk(head(pats), tbl)
        return xae_smv_adt_pat_chk_list(tail(pats), tbl)
    else:
        return True

# Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns.
def xae_smv_adt_arm_chk(pat, tbl):
    if al_truthy(xae_smv_has_or_vars([pat], True, tbl)):
        return xae_smv_adt_pat_chk_list(reverse(xae_smv_dist_ors([pat], None, 0)), tbl)
    else:
        return xae_smv_adt_pat_chk(pat, tbl)

# Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants.
def xae_smv_adt_arms_chk(rscls, tbl):
    if (rscls is None):
        return True
    else:
        xae_smv_adt_arm_chk(al_at(head(rscls), 0), tbl)
        return xae_smv_adt_arms_chk(tail(rscls), tbl)

# Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
# shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
def xae_smv_match(scrut, cls, ctx):
    tbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1))
    scls0 = xae_smv_split_all(cls, None)
    is_typed = xae_t18_smv_typed_match_p(scls0, tbl)
    drec = (None if al_truthy(is_typed) else xae_smv_detect(cls, tbl))
    allow_adt = (True if (not (drec is None)) else xae_smv_any_adt(cls, tbl))
    _d = xae_smv_check_dups(scls0, allow_adt, tbl)
    if (drec is None):
        return xae_smv_arms_chk(reverse(scls0), allow_adt, tbl)
    else:
        tname = al_at(drec, 0)
        scls = xae_smv_norm_adt(scls0, None)
        vr = xae_smv_adt_validate(scls, tname, tbl, {}, None, None)
        _e = (
            True
            if al_truthy(al_at(vr, 1))
            else xae_smv_check_exhaust(al_at(drec, 1), al_at(vr, 0), tname, scls, xae_smv_scrut_targs(scrut, tname, al_at(ctx, 2)), drec, tbl, al_at(ctx, 1))
        )
        return xae_smv_adt_arms_chk(reverse(scls), tbl)

# Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
# after-spec (timeout-expr . body)), raising its syntax errors.
def xae_smv_parse_recv(cls, seen_after, pcls, after):
    if (cls is None):
        if ((pcls is None) and (not al_truthy(seen_after))):
            return xae_raise("recv-match: expected at least one clause")
        else:
            return [reverse(pcls), seen_after, after]
    elif (not pairp(cls)):
        return xae_raise("Malformed recv-match: improper argument list")
    elif ((not pairp(head(cls))) or (not al_truthy(xae_proper_list_p(head(cls))))):
        return xae_raise("recv-match: invalid clause")
    elif al_truthy(seen_after):
        return xae_raise("recv-match: :after clause must be last")
    else:
        cl = head(cls)
        c0 = head(cl)
        crest = tail(cl)
        if (symbolp(c0) and al_equal(string_downcase(str(c0)), ":after")):
            return xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)")
        elif (pairp(c0) and symbolp(head(c0)) and al_equal(string_downcase(str(head(c0))), ":after")):
            if ((not pairp(tail(c0))) or (not (tail(tail(c0)) is None))):
                return xae_raise("recv-match: :after expects 1 timeout expression")
            else:
                return xae_smv_parse_recv(tail(cls), True, pcls, cons(head(tail(c0)), crest))
        elif (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when")):
            if pairp(tail(crest)):
                return xae_smv_parse_recv(tail(cls), None, cons([xae_norm_top_pat(c0, None), True, head(tail(crest)), tail(tail(crest))], pcls), after)
            else:
                return xae_raise("recv-match: :when expects guard expression")
        else:
            return xae_smv_parse_recv(tail(cls), None, cons([xae_norm_top_pat(c0, None), None, True, crest], pcls), after)

# Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant.
def xae_smv_detect_recv(pcls, tbl):
    if (pcls is None):
        return None
    else:
        hit = xae_smv_detect_pat([al_at(head(pcls), 0)], tbl)
        if (hit is None):
            return xae_smv_detect_recv(tail(pcls), tbl)
        else:
            return hit

# Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth.
def xae_smv_any_adt_recv(pcls, tbl):
    if (pcls is None):
        return None
    elif al_truthy(xae_smv_any_adt_pat([al_at(head(pcls), 0)], tbl)):
        return True
    else:
        return xae_smv_any_adt_recv(tail(pcls), tbl)

# Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
# (unmatched messages stay queued, so there is no exhaustiveness check).
def xae_smv_recv_loop(rcls, allow_adt, tbl):
    if (rcls is None):
        return True
    else:
        pat = al_at(head(rcls), 0)
        _d = xae_smv_dup_loop([pat], {}, None, allow_adt, tbl, 1, 0, 0)
        _o = xae_smv_check_or_vars(pat, allow_adt, tbl)
        _p = xae_smv_arm_chk(pat, allow_adt, tbl)
        return xae_smv_recv_loop(tail(rcls), allow_adt, tbl)

# Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type.
def xae_smv_chk_bnd(b):
    if (pairp(b) and pairp(head(b))):
        lhs = head(b)
        if ((not symbolp(head(lhs))) or (not pairp(tail(lhs))) or (not (tail(tail(lhs)) is None))):
            return xae_raise("Invalid typed binding in let/let*")
        else:
            return True
    else:
        return True

# Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
# guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
def xae_smv_walk(e, ctx):
    if (not pairp(e)):
        return True
    else:
        args = tail(e)
        if (not symbolp(head(e))):
            return xae_smv_walk_list(e, ctx)
        else:
            hn = string_downcase(str(head(e)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return True
            elif al_equal(hn, "pack-dyn"):
                if (pairp(args) and pairp(tail(args))):
                    return xae_smv_walk(head(tail(args)), ctx)
                else:
                    return True
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if pairp(args):
                    xae_smv_walk_bnds(head(args), ctx)
                    return xae_smv_walk_list(tail(args), ctx)
                else:
                    return True
            elif al_equal(hn, "par-let"):
                if pairp(args):
                    xae_smv_chk_bnds(head(args))
                    xae_smv_walk_bnd_inits(head(args), ctx)
                    return xae_smv_walk_list(tail(args), ctx)
                else:
                    return True
            elif al_equal(hn, "quasiquote"):
                if pairp(args):
                    return xae_smv_walk_qq(head(args), 0, ctx)
                else:
                    return True
            elif al_equal(hn, "cond"):
                return xae_smv_walk_cond(args, ctx)
            elif al_equal(hn, "lambda"):
                return xae_smv_walk_list(xae_smv_lambda_body(args), ctx)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind") or al_equal(hn, "__xa_setq")):
                if pairp(args):
                    return xae_smv_walk_list(tail(args), ctx)
                else:
                    return True
            elif al_equal(hn, "case"):
                if pairp(args):
                    xae_smv_walk(head(args), ctx)
                    return xae_smv_walk_bodies(tail(args), ctx)
                else:
                    return True
            elif al_equal(hn, "match"):
                if pairp(args):
                    xae_smv_walk(head(args), ctx)
                    xae_t18_walk_cls_dflts(tail(args), (lambda x: xae_smv_walk(x, ctx)))
                    xae_smv_walk_bodies(tail(args), ctx)
                    return xae_smv_match(head(args), tail(args), ctx)
                else:
                    return True
            elif al_equal(hn, "recv-match"):
                pr = xae_smv_parse_recv(args, None, None, None)
                rtbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1))
                xae_t18_walk_cls_dflts(args, (lambda x: xae_smv_walk(x, ctx)))
                xae_smv_walk_recv_bodies(al_at(pr, 0), ctx)
                xae_smv_walk_list(al_at(pr, 2), ctx)
                return xae_smv_recv_loop(reverse(al_at(pr, 0)), (
                    True
                    if (not (xae_smv_detect_recv(al_at(pr, 0), rtbl) is None))
                    else xae_smv_any_adt_recv(al_at(pr, 0), rtbl)
                ), rtbl)
            elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
                return xae_t18_smv_walk_some(hn, args, ctx)
            elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
                return xae_t18_smv_walk_ifmatch(hn, args, ctx)
            else:
                return xae_smv_walk_list(args, ctx)

# Walks every element of a list as an expression.
def xae_smv_walk_list(xs, ctx):
    if pairp(xs):
        xae_smv_walk(head(xs), ctx)
        return xae_smv_walk_list(tail(xs), ctx)
    else:
        return True

# Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond).
def xae_smv_walk_cond(cls, ctx):
    if pairp(cls):
        if pairp(head(cls)):
            xae_smv_walk_list(head(cls), ctx)
        else:
            xae_smv_walk(head(cls), ctx)
        return xae_smv_walk_cond(tail(cls), ctx)
    else:
        return True

# Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses).
def xae_smv_walk_bodies(cls, ctx):
    if pairp(cls):
        if pairp(head(cls)):
            xae_smv_walk_list(tail(head(cls)), ctx)
        else:
            True
        return xae_smv_walk_bodies(tail(cls), ctx)
    else:
        return True

# Walks the guards and bodies of parsed recv-match clauses.
def xae_smv_walk_recv_bodies(pcls, ctx):
    if (pcls is None):
        return True
    else:
        xae_smv_walk(al_at(head(pcls), 2), ctx)
        xae_smv_walk_list(al_at(head(pcls), 3), ctx)
        return xae_smv_walk_recv_bodies(tail(pcls), ctx)

# Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding.
def xae_smv_walk_bnds(bnds, ctx):
    if pairp(bnds):
        xae_smv_chk_bnd(head(bnds))
        if (pairp(head(bnds)) and pairp(tail(head(bnds)))):
            xae_smv_walk(head(tail(head(bnds))), ctx)
        else:
            True
        return xae_smv_walk_bnds(tail(bnds), ctx)
    else:
        return True

# Checks every typed binder of a binding list (par-let validates all of them before its initializers).
def xae_smv_chk_bnds(bnds):
    if pairp(bnds):
        xae_smv_chk_bnd(head(bnds))
        return xae_smv_chk_bnds(tail(bnds))
    else:
        return True

# Walks the initializers of a binding list.
def xae_smv_walk_bnd_inits(bnds, ctx):
    if pairp(bnds):
        if (pairp(head(bnds)) and pairp(tail(head(bnds)))):
            xae_smv_walk(head(tail(head(bnds))), ctx)
        else:
            True
        return xae_smv_walk_bnd_inits(tail(bnds), ctx)
    else:
        return True

# Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes.
def xae_smv_walk_qq_vec(v, i: int, n: int, depth: int, ctx):
    if (i >= n):
        return True
    else:
        xae_smv_walk_qq(al_at(v, i), depth, ctx)
        return xae_smv_walk_qq_vec(v, al_wrap((i + 1)), n, depth, ctx)

# Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data).
def xae_smv_walk_qq(e, depth: int, ctx):
    if vecp(e):
        return xae_smv_walk_qq_vec(e, 0, al_len(e), depth, ctx)
    elif (not pairp(e)):
        return True
    elif (symbolp(head(e)) and
        pairp(tail(e)) and
        (tail(tail(e)) is None) and
        (al_equal(string_downcase(str(head(e))), "unquote") or
            al_equal(string_downcase(str(head(e))), "unquote-splicing"))):
        if al_num_eq(depth, 0):
            return xae_smv_walk(head(tail(e)), ctx)
        else:
            return xae_smv_walk_qq(head(tail(e)), al_wrap((depth - 1)), ctx)
    elif (symbolp(head(e)) and
        pairp(tail(e)) and
        (tail(tail(e)) is None) and
        al_equal(string_downcase(str(head(e))), "quasiquote")):
        return xae_smv_walk_qq(head(tail(e)), al_wrap((depth + 1)), ctx)
    else:
        xae_smv_walk_qq(head(e), depth, ctx)
        return xae_smv_walk_qq(tail(e), depth, ctx)

# The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr).
def xae_smv_lambda_body(args):
    if pairp(args):
        rest = tail(args)
        if (pairp(rest) and
            symbolp(head(rest)) and
            al_equal(str(head(rest)), "->") and
            pairp(tail(rest)) and
            pairp(tail(tail(rest)))):
            return tail(tail(rest))
        else:
            return rest
    else:
        return None

# Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
# names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
def xae_smv_binders(stk, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xae_smv_binders(tail(stk), acc)
    else:
        e = head(stk)
        args = tail(e)
        hn = (string_downcase(str(head(e))) if (symbolp(head(e)) and (not (head(e) is None))) else "")
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_smv_binders(tail(stk), acc)
        else:
            return xae_smv_binders(xae_smv_push_any(e, tail(stk)), (acc if (not pairp(args)) else (xae_smv_bnd_names(head(args), acc) if (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) else (xae_smv_param_names(head(args), acc) if (al_equal(hn, "lambda") or al_equal(hn, "mv-let") or al_equal(hn, "bind")) else (xae_smv_param_names((head(tail(args)) if pairp(tail(args)) else None), xae_smv_param_names([head(args)], acc)) if (al_equal(hn, "def") or
                al_equal(hn, "defun") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "defmacro")) else (xae_smv_param_names([head(args)], acc) if (al_equal(hn, "setq") or al_equal(hn, "defvar")) else (xae_smv_cls_pat_syms(tail(args), acc) if al_equal(hn, "match") else (xae_smv_cls_pat_syms(args, acc) if al_equal(hn, "recv-match") else (xae_t18_smv_some_binders(args, acc) if (al_equal(hn, "if-some") or al_equal(hn, "when-some")) else (xae_smv_pat_syms([head(args)], acc) if (al_equal(hn, "if-match") or al_equal(hn, "when-match")) else acc))))))))))

# Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any).
def xae_smv_push_any(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xae_smv_push_any(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set.
def xae_smv_param_names(ps, acc):
    if pairp(ps):
        p = head(ps)
        return xae_smv_param_names(tail(ps), (map_put(acc, string_downcase(str(p)), True) if (symbolp(p) and (not (p is None))) else (map_put(acc, string_downcase(str(head(p))), True) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else acc)))
    elif (symbolp(ps) and (not (ps is None))):
        return map_put(acc, string_downcase(str(ps)), True)
    else:
        return acc

# Adds the binder names of a let/let*/par-let binding list (plain or typed binders) to a set.
def xae_smv_bnd_names(bnds, acc):
    if pairp(bnds):
        b = head(bnds)
        v = (b if symbolp(b) else ((head(head(b)) if pairp(head(b)) else head(b)) if pairp(b) else None))
        return xae_smv_bnd_names(tail(bnds), (map_put(acc, string_downcase(str(v)), True) if (symbolp(v) and (not (v is None))) else acc))
    else:
        return acc

# Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder).
def xae_smv_cls_pat_syms(cls, acc):
    if (not pairp(cls)):
        return acc
    elif pairp(head(cls)):
        return xae_smv_cls_pat_syms(tail(cls), xae_smv_pat_syms([head(head(cls))], acc))
    else:
        return xae_smv_cls_pat_syms(tail(cls), acc)

# Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`).
def xae_smv_pat_syms(stk, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        p = head(stk)
        if al_truthy(xae_t18_ty_pat_p(p)):
            return xae_smv_pat_syms((cons(head(tail(p)), tail(stk)) if pairp(tail(p)) else tail(stk)), acc)
        elif al_truthy(xae_t18_rec_pat_p(p)):
            it = xae_t18_rec_extract_items(tail(p), None, None)
            return xae_smv_pat_syms(xae_rev_onto(tail(it), tail(stk)), xae_t18_add_binders_set(head(it), acc))
        else:
            return xae_smv_pat_syms(cons(head(p), cons(tail(p), tail(stk))), acc)
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xae_smv_pat_syms(tail(stk), map_put(acc, string_downcase(str(head(stk))), True))
    else:
        return xae_smv_pat_syms(tail(stk), acc)

# Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`.
def xae_smv_typed_params(params, rebound, acc, sub, tbl):
    if pairp(params):
        p = head(params)
        return xae_smv_typed_params(tail(params), rebound, (
            map_put(acc, string_downcase(str(head(p))), xae_smv_expand_type(head(tail(p)), sub, tbl))
            if (pairp(p) and
                symbolp(head(p)) and
                (not (head(p) is None)) and
                pairp(tail(p)) and
                (not (string_downcase(str(head(p))) in rebound)))
            else acc
        ), sub, tbl)
    else:
        return acc

# Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
# untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
def xae_smv_scope(params, body, sub, tbl):
    typed = xae_smv_typed_params(params, {}, {}, sub, tbl)
    if al_num_eq(al_len(typed), 0):
        return None
    else:
        rebound = xae_smv_binders(body, {})
        if al_num_eq(al_len(rebound), 0):
            return typed
        else:
            return xae_smv_typed_params(params, rebound, {}, sub, tbl)

# Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
# refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
def xae_smv_def(f, tbl):
    if (pairp(tail(f)) and pairp(tail(tail(f))) and al_truthy(xae_proper_list_p(f))):
        hinfo = (xae_parse_fn_hdr(head(tail(f))) if pairp(head(tail(f))) else None)
        fntps = ({} if (hinfo is None) else al_at(hinfo, 2))
        params = nth(2, f)
        after = tail(tail(tail(f)))
        has_ret = (
            pairp(after) and
            (
                symbolp(head(after)) and
                (al_equal(str(head(after)), "->") and (pairp(tail(after)) and pairp(tail(tail(after)))))
            )
        )
        after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
        body = (
            tail(after1)
            if (pairp(after1) and pairp(tail(after1)) and al_truthy(xae_mac_cap_spec_p(head(after1))))
            else after1
        )
        pctx = [tbl, fntps, None]
        _p = xae_smv_walk_param_preds(params, pctx)
        _r = (
            xae_smv_walk(head(tail(head(tail(after)))), pctx)
            if (al_truthy(has_ret) and al_truthy(xae_mac_ret_refinement_p(head(tail(after)))))
            else True
        )
        return xae_smv_walk_list(body, [
            tbl,
            fntps,
            xae_smv_scope(params, body, xae_smv_id_sub((None if (hinfo is None) else al_at(hinfo, 1)), {}), tbl)
        ])
    else:
        return xae_smv_walk_list(tail(f), [tbl, {}, None])

# Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds).
def xae_smv_walk_param_preds(ps, ctx):
    if pairp(ps):
        if (pairp(head(ps)) and pairp(tail(head(ps))) and pairp(tail(tail(head(ps))))):
            xae_smv_walk(nth(2, head(ps)), ctx)
        else:
            True
        return xae_smv_walk_param_preds(tail(ps), ctx)
    else:
        return True

# Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check).
def xae_smv_top_form(f, tbl):
    hn = (str(head(f)) if (pairp(f) and symbolp(head(f))) else "")
    if (al_equal(hn, "defstruct") or
        al_equal(hn, "struct") or
        al_equal(hn, "data") or
        al_equal(hn, "export") or
        al_equal(hn, "type") or
        al_equal(hn, "extern-c") or
        al_equal(hn, "export-c") or
        al_equal(hn, "trait") or
        al_equal(hn, "impl") or
        al_equal(hn, "defmacro") or
        al_equal(hn, "__xa_mod_priv_meta") or
        al_equal(hn, "__xa_type_meta")):
        return True
    elif al_equal(hn, "__xa_mod_top"):
        if (pairp(tail(f)) and pairp(tail(tail(f)))):
            return xae_smv_walk(nth(2, f), [tbl, {}, None])
        else:
            return True
    elif (al_equal(hn, "defun") or
        al_equal(hn, "defun-local") or
        al_equal(hn, "def") or
        al_equal(hn, "def-")):
        return xae_smv_def(f, tbl)
    else:
        return xae_smv_walk(f, [tbl, {}, None])

# Validates every top-level form in order.
def xae_smv_top(forms, tbl):
    if pairp(forms):
        xae_smv_top_form(head(forms), tbl)
        return xae_smv_top(tail(forms), tbl)
    else:
        return True

# Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
# every top-level form before anything is evaluated.
def xae_smv_program(forms, smap):
    return xae_smv_top(forms, xae_smv_table(forms, smap))

# A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
# or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
# any internal builtin alias is conservatively treated as a possible ingress.
# local
def xae_plain_map_program_p(stk: list[Any]) -> bool:
    if (stk is None):
        return True
    else:
        x = head(stk)
        rest = tail(stk)
        if pairp(x):
            return xae_plain_map_program_p(cons(head(x), cons(tail(x), rest)))
        elif vecp(x):
            return xae_plain_map_program_p(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rest))
        elif symbolp(x):
            __xar_case_k = x
            if al_equal(__xar_case_k, sym("struct")) or al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("recv")) or al_equal(__xar_case_k, sym("recv-timeout")) or al_equal(__xar_case_k, sym("recv-match")) or al_equal(__xar_case_k, sym("xa-jit-call")):
                return None
            else:
                name = str(x)
                return (
                    xae_plain_map_program_p(rest)
                    if (not ((al_len(name) >= 2) and al_num_eq(al_at(name, 0), 95) and al_num_eq(al_at(name, 1), 95)))
                    else None
                )
        else:
            return xae_plain_map_program_p(rest)

# Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form.
def xae_unwrap_mod_top(f):
    if (pairp(f) and
        symbolp(head(f)) and
        al_equal(string_downcase(str(head(f))), "__xa_mod_top") and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        (tail(tail(tail(f))) is None)):
        return nth(2, f)
    else:
        return f

# Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper).
def xae_has_trait_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    elif al_truthy((
        lambda h:
            (al_equal(h, "trait") or al_equal(h, "impl"))
    )(xae_top_head(xae_unwrap_mod_top(head(forms))))):
        return True
    else:
        return xae_has_trait_p(tail(forms))

# Lowercase head name of a top-level form, or "" when it is not a symbol-headed list.
def xae_top_head(f) -> str:
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        return string_downcase(str(head(f)))
    else:
        return ""

# Partitions top-level forms into type declarations, traits, and everything else, each kept in source order.
def xae_trait_order_loop(forms, decls, traits, rest):
    if (not pairp(forms)):
        return append(reverse(decls), append(xae_trait_topo(reverse(traits)), reverse(rest)))
    else:
        f = head(forms)
        h = xae_top_head(f)
        if (al_equal(h, "struct") or
            al_equal(h, "defstruct") or
            al_equal(h, "data") or
            al_equal(h, "type")):
            return xae_trait_order_loop(tail(forms), cons(f, decls), traits, rest)
        elif al_equal(h, "trait"):
            return xae_trait_order_loop(tail(forms), decls, cons(f, traits), rest)
        else:
            return xae_trait_order_loop(tail(forms), decls, traits, cons(f, rest))

# Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that).
def xae_trait_form_name(f) -> str:
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        return string_downcase(str(head(hdr)))
    else:
        return ""

# Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause).
def xae_trait_form_supers(f):
    body = (tail(tail(f)) if pairp(tail(f)) else None)
    if (pairp(body) and al_truthy(xae_super_kw_p(head(body))) and pairp(tail(body))):
        return xae_trait_entry_names(xae_super_spec_entries(head(tail(body))), None)
    else:
        return None

# Lowercase head names of well-shaped `(Name a)` supertrait entries.
def xae_trait_entry_names(es, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_trait_entry_names(tail(es), (
            cons(string_downcase(str(head(head(es)))), acc)
            if (pairp(head(es)) and symbolp(head(head(es))) and (not (head(head(es)) is None)))
            else acc
        ))

# Maps each trait name to its first declaring form.
def xae_trait_name_map(fs, acc):
    if (not pairp(fs)):
        return acc
    else:
        nm = xae_trait_form_name(head(fs))
        return xae_trait_name_map(tail(fs), (acc if (al_equal(nm, "") or (nm in acc)) else map_put(acc, nm, head(fs))))

# Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first).
def xae_trait_cycle_str(path, nm: str, acc: str) -> str:
    if (not pairp(path)):
        return acc
    elif al_equal(head(path), nm):
        return (nm + " -> " + acc)
    else:
        return xae_trait_cycle_str(tail(path), nm, (head(path) + " -> " + acc))

# Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
# path is the cycle error. Returns (values done emitted-reversed).
def xae_trait_topo_visit(nm: str, nmap, path, done, acc):
    if (nm in done):
        return (done, acc)
    elif al_truthy(xae_eff_member_p(nm, path)):
        return xae_raise(("Trait error: supertrait cycle: " + xae_trait_cycle_str(path, nm, nm)))
    elif (not (nm in nmap)):
        return (done, acc)
    else:
        f = nmap.get(nm)
        d2, a2 = xae_trait_topo_supers(xae_trait_form_supers(f), nmap, cons(nm, path), done, acc)
        return (map_put(d2, nm, True), cons(f, a2))

# Visits every supertrait of one trait in declaration order.
def xae_trait_topo_supers(sups, nmap, path, done, acc):
    if (not pairp(sups)):
        return (done, acc)
    else:
        d2, a2 = xae_trait_topo_visit(head(sups), nmap, path, done, acc)
        return xae_trait_topo_supers(tail(sups), nmap, path, d2, a2)

# Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject.
def xae_trait_topo_loop(fs, nmap, done, acc):
    if (not pairp(fs)):
        return reverse(acc)
    else:
        f = head(fs)
        nm = xae_trait_form_name(f)
        if (al_equal(nm, "") or (not al_eq(nmap.get(nm), f))):
            return xae_trait_topo_loop(tail(fs), nmap, done, cons(f, acc))
        else:
            d2, a2 = xae_trait_topo_visit(nm, nmap, None, done, acc)
            return xae_trait_topo_loop(tail(fs), nmap, d2, a2)

# Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
# keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
def xae_trait_topo(fs):
    return xae_trait_topo_loop(fs, xae_trait_name_map(fs, {}), {}, None)

# Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
# any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
# methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
# are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
def xae_trait_order(forms):
    if al_truthy(xae_has_trait_p(forms)):
        _lb = xae_xat_chk_locals(forms)
        return xae_trait_order_loop(forms, None, None, None)
    else:
        return forms

# Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
# program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
def xae_xat_bind_chk(x) -> bool:
    if (symbolp(x) and (not (x is None)) and (string_find(string_downcase(str(x)), "__xat_", 0) >= 0)):
        return xae_raise(("Trait error: forbidden internal compiler name " + string_downcase(str(x)) + ": the __xat_ prefix is reserved for trait lowering"))
    else:
        return True

# Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol.
def xae_xat_chk_params(ps) -> bool:
    if symbolp(ps):
        return xae_xat_bind_chk(ps)
    elif (not pairp(ps)):
        return True
    else:
        p = head(ps)
        _c = (xae_xat_bind_chk(p) if symbolp(p) else (xae_xat_bind_chk(head(p)) if (pairp(p) and symbolp(head(p))) else True))
        return xae_xat_chk_params(tail(ps))

# Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`.
def xae_xat_chk_bnds(bs) -> bool:
    if (not pairp(bs)):
        return True
    else:
        b = head(bs)
        _c = (xae_xat_bind_chk(b) if symbolp(b) else (xae_xat_bind_chk(head(b)) if (pairp(b) and symbolp(head(b))) else (xae_xat_bind_chk(head(head(b))) if (pairp(b) and pairp(head(b)) and symbolp(head(head(b)))) else True)))
        return xae_xat_chk_bnds(tail(bs))

# Checks every symbol a `match` pattern binds (quoted literals excepted).
def xae_xat_chk_pat(stk) -> bool:
    if (not pairp(stk)):
        return True
    else:
        p = head(stk)
        if symbolp(p):
            xae_xat_bind_chk(p)
            return xae_xat_chk_pat(tail(stk))
        elif (pairp(p) and
            al_truthy((lambda ph: (al_equal(ph, "quote") or al_equal(ph, "quasiquote")))(xae_top_head(p)))):
            return xae_xat_chk_pat(tail(stk))
        elif pairp(p):
            return xae_xat_chk_pat(cons(head(p), cons(tail(p), tail(stk))))
        else:
            return xae_xat_chk_pat(tail(stk))

# Checks the pattern of every clause of a `match` / `recv-match`.
def xae_xat_chk_clauses(cls) -> bool:
    if (not pairp(cls)):
        return True
    else:
        _p = (xae_xat_chk_pat([head(head(cls))]) if pairp(head(cls)) else True)
        return xae_xat_chk_clauses(tail(cls))

# Pushes the initializer expressions of `let`-style bindings onto a worklist.
def xae_xat_bnd_inits(bs, stk):
    if (not pairp(bs)):
        return stk
    elif (pairp(head(bs)) and pairp(tail(head(bs)))):
        return xae_xat_bnd_inits(tail(bs), append(tail(head(bs)), stk))
    else:
        return xae_xat_bnd_inits(tail(bs), stk)

# Pushes the refinement predicates of `(x T pred)` parameters onto a worklist.
def xae_xat_push_param_preds(ps, stk):
    if (not pairp(ps)):
        return stk
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and pairp(tail(tail(head(ps))))):
        return xae_xat_push_param_preds(tail(ps), append(tail(tail(head(ps))), stk))
    else:
        return xae_xat_push_param_preds(tail(ps), stk)

# Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
# expressions onto a worklist.
def xae_xat_cls_exprs(cls, stk):
    if (not pairp(cls)):
        return stk
    elif pairp(head(cls)):
        _p = xae_xat_chk_pat([head(head(cls))])
        return xae_xat_cls_exprs(tail(cls), append(tail(head(cls)), stk))
    else:
        return xae_xat_cls_exprs(tail(cls), stk)

# Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
# `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
# initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
# compiler's Pass B checks.
def xae_xat_chk_locals(stk) -> bool:
    if (not pairp(stk)):
        return True
    else:
        f = head(stk)
        rem = tail(stk)
        if (not pairp(f)):
            return xae_xat_chk_locals(rem)
        else:
            h = xae_top_head(f)
            args = (tail(f) if al_truthy(xae_proper_list_p(f)) else None)
            if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
                return xae_xat_chk_locals(rem)
            elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
                _b = (xae_xat_chk_bnds(head(args)) if pairp(args) else True)
                return xae_xat_chk_locals((xae_xat_bnd_inits(head(args), append(tail(args), rem)) if pairp(args) else rem))
            elif (al_equal(h, "lambda") or al_equal(h, "bind") or al_equal(h, "mv-let")):
                _b = (xae_xat_chk_params(head(args)) if pairp(args) else True)
                return xae_xat_chk_locals((xae_xat_push_param_preds(head(args), append(tail(args), rem)) if pairp(args) else rem))
            elif (al_equal(h, "def") or
                al_equal(h, "def-") or
                al_equal(h, "defun") or
                al_equal(h, "defun-local")):
                if (pairp(args) and pairp(tail(args))):
                    _b = xae_xat_chk_params(head(tail(args)))
                    return xae_xat_chk_locals(xae_xat_push_param_preds(head(tail(args)), append(tail(tail(args)), rem)))
                else:
                    return xae_xat_chk_locals(rem)
            elif al_equal(h, "match"):
                return xae_xat_chk_locals((cons(head(args), xae_xat_cls_exprs(tail(args), rem)) if pairp(args) else rem))
            elif al_equal(h, "recv-match"):
                return xae_xat_chk_locals(xae_xat_cls_exprs(args, rem))
            else:
                return xae_xat_chk_locals(append((f if al_truthy(xae_proper_list_p(f)) else None), rem))

# Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`).
def xae_trait_macro_names(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = xae_unwrap_mod_top(head(forms))
        if (al_equal(xae_top_head(f), "defmacro") and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None))):
            return xae_trait_macro_names(tail(forms), map_put(acc, string_downcase(str(head(tail(f)))), True))
        else:
            return xae_trait_macro_names(tail(forms), acc)

# First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
# as `(method . trait)`, or nil.
def xae_trait_macro_hit_ms(ms0, tlow: str, mset):
    return xae_trait_macro_hit_l(xae_trait_body_items(ms0), tlow, mset)

# Spine walk of xae-trait-macro-hit-ms over the method items.
def xae_trait_macro_hit_l(ms, tlow: str, mset):
    h = (xae_trait_item_head(head(ms)) if pairp(ms) else None)
    if (not pairp(ms)):
        return None
    elif (symbolp(h) and (not (h is None)) and (string_downcase(str(h)) in mset)):
        return cons(string_downcase(str(h)), tlow)
    else:
        return xae_trait_macro_hit_l(tail(ms), tlow, mset)

# Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
# macro would silently rewrite every call of the method into its expansion.
def xae_trait_chk_macros(forms, mset) -> bool:
    if (not pairp(forms)):
        return True
    else:
        f = xae_unwrap_mod_top(head(forms))
        if (al_equal(xae_top_head(f), "trait") and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f))))):
            hit = xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(str(head(head(tail(f))))), mset)
            if (hit is None):
                return xae_trait_chk_macros(tail(forms), mset)
            else:
                return xae_raise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with the definition of " + head(hit) + " in this unit"))
        else:
            return xae_trait_chk_macros(tail(forms), mset)

# Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`.
def xae_trait_chk_unqual_imports(forms, unqual) -> bool:
    if ((not pairp(forms)) or al_num_eq(al_len(unqual), 0)):
        return True
    else:
        f = xae_unwrap_mod_top(head(forms))
        if (al_equal(xae_top_head(f), "trait") and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f))))):
            hit = xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(str(head(head(tail(f))))), unqual)
            if (hit is None):
                return xae_trait_chk_unqual_imports(tail(forms), unqual)
            else:
                qn = tail(unqual.get(head(hit)))
                return xae_raise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with imported " + qn + " in this unit"))
        else:
            return xae_trait_chk_unqual_imports(tail(forms), unqual)

# Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`).
def xae_sym_set_loop(stk: list[Any], acc: XaeStrSet) -> XaeStrSet:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xae_sym_set_loop(rem, (acc if (x is None) else map_put(acc, string_downcase(str(x)), True)))
        elif pairp(x):
            return xae_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        elif vecp(x):
            return xae_sym_set_loop(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), acc)
        else:
            return xae_sym_set_loop(rem, acc)

# Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
# compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_program(forms0, genv):
    forms0a = xae_t18c_erase_forms(xae_norm_f64_lits(forms0), None)
    _pgdm = xae_mac_chk_progn_defmacro(xae_mac_tag_forms(forms0a, None, None))
    _nxam = (xae_mac_chk_no_xam(forms0a) if al_truthy(xae_has_defmacro_p(forms0a)) else True)
    hasmac = xae_has_defmacro_p(forms0a)
    _pv0 = (xae_pvi_forms(forms0a) if al_truthy(hasmac) else xae_prevalidate(forms0a))
    forms = xae_t21a_desugar_forms(forms0a)
    hasm = xae_mod_has_forms_p(forms)
    mres = (xae_expand_modules_with_privs_u(forms) if al_truthy(hasm) else [forms, {}, {}, {}, {}])
    expanded0 = al_at(mres, 0)
    privmap = al_at(mres, 1)
    unqual = al_at(mres, 2)
    authcounts = al_at(mres, 3)
    _pchk0 = (
        xae_mod_chk_all_privs_pre(expanded0, privmap)
        if (al_truthy(hasm) or (al_len(privmap) > 0))
        else True
    )
    _tic = (
        xae_trait_chk_unqual_imports(expanded0, unqual)
        if ((al_len(unqual) > 0) and al_truthy(xae_has_trait_p(expanded0)))
        else True
    )
    scope = (
        xae_mod_scope_binds_all(forms, al_at(mres, 4), {})
        if (al_truthy(hasm) and (al_len(al_at(mres, 4)) > 0))
        else {}
    )
    _msc = (xae_mod_chk_scope_binds(forms, scope) if al_truthy(xae_has_trait_p(forms)) else True)
    _tmac = (
        xae_trait_chk_macros(expanded0, xae_trait_macro_names(expanded0, {}))
        if (al_truthy(hasmac) and al_truthy(xae_has_trait_p(expanded0)))
        else True
    )
    expanded1, authcounts2 = (
    (
        lambda wout, wac:
            (xae_norm_f64_lits(wout), wac)
    )(*(xae_mac_run_waves_acc(
            expanded0,
            (xae_mac_max_mg([expanded0], 0) + 1),
            0,
            {},
            unqual,
            privmap,
            hasm,
            authcounts
        )))
    if al_truthy(xae_has_defmacro_p(expanded0))
    else (expanded0, authcounts)
)
    _mscw = (xae_mod_chk_scope_binds(expanded1, scope) if (al_len(scope) > 0) else True)
    stripped = (
        xae_mh_strip_loop(expanded1, None)
        if (al_truthy(hasm) or (al_len(privmap) > 0))
        else expanded1
    )
    _gcol = (
        xae_mod_chk_gen_collisions(stripped, {})
        if (al_truthy(hasm) or (al_len(privmap) > 0))
        else True
    )
    _tpd = xae_chk_top_progn_decls(stripped, xae_top_def_names(stripped, {}))
    expanded_pre = (
        xae_mod_enforce_privs_loop(stripped, privmap, True, authcounts2, None)
        if (al_truthy(hasm) or (al_len(privmap) > 0))
        else expanded1
    )
    _pv1 = (xae_prevalidate(expanded_pre) if al_truthy(hasmac) else True)
    expanded = (xae_t21a_desugar_forms(expanded_pre) if al_truthy(hasmac) else expanded_pre)
    smap1 = xae_t15_prescan_assocs(expanded, xae_prescan_type_decls_loop(expanded, xae_genv_structs(genv)))
    _smv = xae_smv_program(expanded, smap1)
    _tchk = xae_validate_top_types(expanded, smap1)
    _t21h = xae_t21a_chk_helper_redefs(expanded, smap1)
    _t12 = xae_t12_static_program(expanded, smap1, privmap)
    expanded_t15 = xae_t15_static_and_rewrite(expanded, smap1)
    smap1d = xae_xat_prescan_defs(expanded_t15, smap1)
    ntr = xae_t21n_rewrite(expanded_t15, smap1)
    g1 = xae_genv_with_structs(
        genv,
        (smap1d if (al_at(ntr, 1) is None) else map_put(smap1d, sym("__t21n_dflt"), al_at(ntr, 1)))
    )
    eval_forms = (xae_t12e_wr_program(al_at(ntr, 0), smap1) if al_truthy(xae_genv_ctr(genv)) else al_at(ntr, 0))
    g2 = (map_put(g1, 17, sym("plain-maps")) if al_eq(al_at(genv, 17), sym("check-maps")) else g1)
    v, ng = xae_eval_forms_loop(xae_trait_order(eval_forms), g2, None)
    smap2 = xae_genv_structs(ng)
    xae_impl_chk_pending(reverse(al_map_get_or(smap2, sym("__xat_pending_sup"), None)), smap2)
    xae_t15_chk_pending(reverse(al_map_get_or(smap2, sym("__xat_t15_pending"), None)), smap2)
    if ((not (smap2.get(sym("__xat_any_gen")) is None)) or
        (not (smap2.get(sym("__xat_any_trait")) is None))):
        xae_xat_audit_program(expanded_t15, smap2)
    else:
        True
    xae_t18b_audit_program(expanded_t15, smap2)
    return (v, ng)

# Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_xa_jit_call(args, genv):
    xae_arity3(args, "xa-jit-call")
    forms = head(args)
    fn_name = xae_expect_str(head(tail(args)), "xa-jit-call")
    call_args = nth(2, args)
    xae_check_proper_list(forms, "xa-jit-call")
    xae_check_proper_list(call_args, "xa-jit-call")
    jit_env0 = xae_genv_with_nest_try(
        xae_genv_with_try_depth(xae_make_env(), xae_genv_try_depth(genv)),
        xae_genv_nest_try(genv)
    )
    fn_sym = string_to_symbol(fn_name)
    bm0 = xae_genv_bindings(jit_env0)
    pre_val = al_map_get_or(bm0, fn_sym, xae_ok_sentinel)
    _res, jit_env1 = xae_eval_program(forms, jit_env0)
    bm1 = xae_genv_bindings(jit_env1)
    if (not (fn_sym in bm1)):
        return xae_raise(("Unknown user function in xa-jit-call: " + fn_name))
    else:
        fn = bm1.get(fn_sym)
        if (al_eq(fn, pre_val) or
            (not al_truthy(functionp(fn))) or
            (not (al_eq(al_at(fn(), 0), sym("xae-clo")) or al_eq(al_at(fn(), 0), sym("xae-raw-ctor"))))):
            return xae_raise(("Unknown user function in xa-jit-call: " + fn_name))
        else:
            cres, _jit_env2 = xae_apply_tail(fn, call_args, jit_env1)
            return xae_single(cres)

xae_def_b_cap(xae_b_sys_argv, "sys-argv", _bangio, sys_argv)

xae_def_b_cap(xae_b_sys_stat, "sys-stat", _bangfs_ro, sys_stat, str)

xae_def_b_cap(xae_b_sys_lstat, "sys-lstat", _bangfs_ro, sys_lstat, str)

xae_def_b_cap(xae_b_sys_readlink, "sys-readlink", _bangfs_ro, sys_readlink, str)

xae_def_b_cap(xae_b_sys_getcwd, "sys-getcwd", _bangfs_ro, sys_getcwd)

xae_def_b_cap(xae_b_sys_mkdir, "sys-mkdir", _bangfs, sys_mkdir, str)

xae_def_b_cap(xae_b_sys_rename, "sys-rename", _bangfs, sys_rename, str, str)

xae_def_b_cap(xae_b_sys_unlink, "sys-unlink", _bangfs, sys_unlink, str)

xae_def_b_cap(xae_b_sys_time_ns, "sys-time-ns", _bangio, sys_time_ns)

xae_def_b_cap(xae_b_sys_wall_seconds, "sys-wall-seconds", _bangio, sys_wall_seconds)

xae_def_b_cap(xae_b_sys_readdir, "sys-readdir", _bangfs_ro, sys_readdir, str)

# Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
# (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
# backends, which check stdin first; it also walks a long argv once instead of twice.
# !caps: !exec
def xae_b_sys_exec(args, genv):
    xae_arity2(args, "sys-exec")
    return sys_exec(head(args), head(tail(args)))

# Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
# Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
# !caps: !exec
def xae_b_proc_spawn(args, genv):
    return proc_spawn(xae_arity1(args, "proc-spawn"))

# Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
# exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
# !caps: !exec
def xae_b_proc_write(args, genv):
    xae_arity2(args, "proc-write")
    return proc_write(head(args), head(tail(args)))

# Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout.
# !caps: !exec
def xae_b_proc_read_line(args, genv):
    h = xae_arity1(args, "proc-read-line")
    return proc_read_line(h)

# Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status.
# !caps: !exec
def xae_b_proc_wait(args, genv):
    h = xae_arity1(args, "proc-wait")
    return proc_wait(h)

# Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pmap_loop(fn, xs, genv, acc):
    if (xs is None):
        return (reverse(acc), genv)
    elif pairp(xs):
        v, ng = xae_apply_task_nt(fn, [head(xs)], genv)
        return xae_pmap_loop(fn, tail(xs), ng, cons(v, acc))
    else:
        return xae_raise("Expected pair")

# Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
# for anything but a proper list before any element runs.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_pmap(args, genv):
    xae_arity2(args, "pmap")
    fn = head(args)
    xs = head(tail(args))
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    elif (xae_proper_list_len_loop(xs, 0) < 0):
        return xae_raise("Expected pair")
    else:
        return xae_pmap_loop(fn, xs, genv, None)

# Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_force(args, genv):
    f = xae_arity1(args, "force")
    if al_truthy(xae_futurep(f)):
        desc = f()
        thunk = al_at(desc, 1)
        fid = al_vec_get_or(desc, 2, -1)
        fc = xae_genv_fcache(genv)
        cmap = tail(fc)
        if ((fid >= 0) and (fid in cmap)):
            return (cmap.get(fid), genv)
        else:
            v, ng = xae_apply_task(thunk, None, genv)
            sv = xae_single(v)
            fc2 = xae_genv_fcache(ng)
            ng2 = (xae_genv_with_fcache(ng, cons(head(fc2), map_put(tail(fc2), fid, sv))) if (fid >= 0) else ng)
            return (sv, ng2)
    else:
        return xae_raise(("force expects future, got " + xae_format_sexp(f)))

xae_def_b(xae_b_futurep, "futurep", xae_futurep, any)

# Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
# is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
# enclosing definition's pending typed tail return (that is the result vector).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pmap_vec_loop(fn, v, i, n, genv, acc):
    if (i >= n):
        return (vec(*reverse(acc)), genv)
    else:
        val, ng = xae_apply_task_nt(fn, [al_at(v, i)], genv)
        return xae_pmap_vec_loop(fn, v, al_wrap((i + 1)), n, ng, cons(val, acc))

# Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_pmap_vec(args, genv):
    xae_arity2(args, "pmap-vec")
    fn = head(args)
    v = head(tail(args))
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    elif (not al_truthy(xae_plain_vec_p(v))):
        return xae_raise("Runtime type error")
    else:
        return xae_pmap_vec_loop(fn, v, 0, al_len(v), genv, None)

# Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
# `-> T` checks its own result rather than joining the caller's pending typed tail return.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pfold_step(fn, combine, el, acc, genv):
    mapped, ng1 = xae_apply_task_nt(fn, [el], genv)
    nacc, ng2 = xae_apply_task_nt(combine, [acc, mapped], ng1)
    return (nacc, ng2)

# Folds a proper list left-to-right with xae-pfold-step under the task barrier.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pfold_list_loop(fn, combine, xs, acc, genv):
    if (xs is None):
        return (acc, genv)
    elif pairp(xs):
        nacc, ng = xae_pfold_step(fn, combine, head(xs), acc, genv)
        return xae_pfold_list_loop(fn, combine, tail(xs), nacc, ng)
    else:
        return xae_raise("pfold expects proper list")

# Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold.
def xae_pfold_elem(coll, kind, i):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("vec")):
        return al_at(coll, i)
    elif al_equal(__xar_case_k, sym("i64")):
        return al_vec_ref(coll, i)
    elif al_equal(__xar_case_k, sym("f64")):
        return al_vec_ref(coll, i)
    elif al_equal(__xar_case_k, sym("f32")):
        return al_vec_ref(coll, i)
    elif al_equal(__xar_case_k, sym("i32")):
        return al_vec_ref(coll, i)
    else:
        return al_vec_ref(coll, i)

# Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pfold_idx_loop(fn, combine, coll, kind, i, n, acc, genv):
    if (i >= n):
        return (acc, genv)
    else:
        nacc, ng = xae_pfold_step(fn, combine, xae_pfold_elem(coll, kind, i), acc, genv)
        return xae_pfold_idx_loop(fn, combine, coll, kind, al_wrap((i + 1)), n, nacc, ng)

# Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree.
def xae_pfold_k(n):
    k = al_div(n, 32)
    if (k < 1):
        return 1
    elif (k > 4096):
        return 4096
    else:
        return k

# Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pfold_chunks(fn, combine, init, coll, kind, n, k, j, lo, total, genv):
    if (j >= k):
        return (total, genv)
    else:
        hi = al_div(((j + 1) * n), k)
        r, g1 = xae_pfold_idx_loop(fn, combine, coll, kind, lo, hi, init, genv)
        if al_num_eq(j, 0):
            return xae_pfold_chunks(fn, combine, init, coll, kind, n, k, (j + 1), hi, r, g1)
        else:
            nt, g2 = xae_apply_task_nt(combine, [total, xae_single(r)], g1)
            return xae_pfold_chunks(fn, combine, init, coll, kind, n, k, (j + 1), hi, nt, g2)

# Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_pfold_run(fn, combine, init, coll, kind, n, genv):
    if (n <= 0):
        return (init, genv)
    else:
        return xae_pfold_chunks(fn, combine, init, coll, kind, n, xae_pfold_k(n), 0, 0, None, genv)

# Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
# compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_pfold(args, genv):
    xae_arity4(args, "pfold")
    fn = head(args)
    combine = head(tail(args))
    init = nth(2, args)
    coll = nth(3, args)
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    elif ((not al_truthy(functionp(combine))) or al_truthy(xae_futurep(combine))):
        return xae_raise("Not callable")
    elif al_truthy(xae_raw_struct_p(coll)):
        return xae_raise("Runtime type error")
    elif al_truthy(xae_vecp(coll)):
        return xae_pfold_run(fn, combine, init, coll, sym("vec"), al_len(coll), genv)
    elif isinstance(coll, list):
        return xae_pfold_run(fn, combine, init, coll, sym("i64"), al_len(coll), genv)
    elif isinstance(coll, list):
        return xae_pfold_run(fn, combine, init, coll, sym("f32"), al_len(coll), genv)
    elif isinstance(coll, list):
        return xae_pfold_run(fn, combine, init, coll, sym("i32"), al_len(coll), genv)
    elif isinstance(coll, list):
        return xae_pfold_run(fn, combine, init, coll, sym("u8"), al_len(coll), genv)
    elif isinstance(coll, list):
        return xae_pfold_run(fn, combine, init, coll, sym("f64"), al_len(coll), genv)
    elif ((coll is None) or pairp(coll)):
        if (xae_proper_list_len_loop(coll, 0) < 0):
            return xae_raise("Expected pair")
        else:
            return xae_pfold_run(fn, combine, init, vec(*coll), sym("vec"), al_len(coll), genv)
    else:
        return xae_raise("Runtime type error")

# Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked).
def xae_b_byte_scan(args, name, op):
    xae_arity2(args, name)
    s = xae_expect_str(head(args), name)
    i = head(tail(args))
    if (numberp(i) and al_truthy(xae_fix61p(i))):
        return op(s, i)
    else:
        return xae_raise("Index out of bounds")

# Dispatch the ASCII-whitespace scanner with native offset errors.
def xae_b_bytes_skip_ws(args, genv):
    return xae_b_byte_scan(args, "bytes-skip-ws", bytes_skip_ws)

# Dispatch the atom-delimiter scanner with native offset errors.
def xae_b_bytes_scan_atom(args, genv):
    return xae_b_byte_scan(args, "bytes-scan-atom", bytes_scan_atom)

# Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte.
def xae_b_bytes_find_byte(args, genv):
    xae_arity3(args, "bytes-find-byte")
    s = xae_expect_str(head(args), "bytes-find-byte")
    i = head(tail(args))
    b = nth(2, args)
    if (numberp(i) and al_truthy(xae_fix61p(i)) and numberp(b) and al_truthy(xae_fix61p(b))):
        return bytes_find_byte(s, i, b)
    else:
        return xae_raise("Index out of bounds")

# Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
# scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
def xae_b_bytes_find_html_special(args, genv):
    xae_arity2(args, "bytes-find-html-special")
    s = xae_expect_str(head(args), "bytes-find-html-special")
    i = head(tail(args))
    if (numberp(i) and al_truthy(xae_fix61p(i))):
        return xae_html_special_at(s, (0 if (i < 0) else i), al_len(s))
    else:
        return xae_raise("Index out of bounds")

# Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1.
def xae_html_special_at(s, i, n):
    if (i >= n):
        return -1
    else:
        b = al_at(s, i)
        if (al_num_eq(b, 34) or
            al_num_eq(b, 38) or
            al_num_eq(b, 39) or
            al_num_eq(b, 60) or
            al_num_eq(b, 62)):
            return i
        else:
            return xae_html_special_at(s, al_wrap((i + 1)), n)

# Mirror the runtime's checked start offset and end-of-string sentinel.
def xae_b_bytes_find_non_ascii(args, genv):
    xae_arity2(args, "bytes-find-non-ascii")
    s = xae_expect_str(head(args), "bytes-find-non-ascii")
    i = xae_expect_cidx(head(tail(args)), "bytes-find-non-ascii")
    if ((i < 0) or (i > al_len(s))):
        return xae_raise("Index out of bounds")
    else:
        return bytes_find_non_ascii(s, i)

# Dispatch bounded scans after checking offsets with native fixnum semantics.
def xae_b_bounded_scan(args, name, mode):
    if al_eq(mode, sym("find")):
        xae_arity4(args, name)
    else:
        xae_arity3(args, name)
    b = (xae_expect_cidx(nth(3, args), name) if al_eq(mode, sym("find")) else 0)
    s = xae_expect_str(head(args), name)
    i = xae_expect_cidx(head(tail(args)), name)
    end = xae_expect_cidx(nth(2, args), name)
    if al_eq(mode, sym("find")):
        return bytes_find_byte_in(s, i, end, b)
    elif al_eq(mode, sym("special")):
        return bytes_find_json_special(s, i, end)
    else:
        return bytes_skip_json_ws(s, i, end)

xae_def_b_bytes_at(xae_b_bytes_i64_at, "bytes-i64-at", 8, bytes_i64_at)

# Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
# in compiled code's order.
def xae_b_slice(args, genv):
    xae_arity3(args, "slice")
    src = head(args)
    st = xae_expect_cidx(head(tail(args)), "slice")
    en = xae_expect_cidx(nth(2, args), "slice")
    n = (al_len(src) if stringp(src) else (al_len(src) if al_truthy(slicep(src)) else xae_raise("Expected string")))
    if ((st < 0) or (st > en) or (en > n)):
        return xae_raise("Index out of bounds")
    else:
        return al_sub(src, st, en)

xae_def_b(xae_b_slicep, "slicep", slicep, any)

xae_def_b(xae_b_slice_len, "slice-len", len, slice)

xae_def_b_ref(xae_b_slice_ref, "slice-ref", slice, cidx, len, at)

xae_def_b(xae_b_slice_to_string, "slice-to-string", str, slice)

xae_def_b(xae_b_slice_to_symbol, "slice-to-symbol", sym, slice)

# Builtin handler for slice-eq comparing byte contents of any combination of strings and slices.
def xae_b_slice_eq(args, genv):
    xae_arity2(args, "slice-eq")
    a = head(args)
    b = head(tail(args))
    if ((stringp(a) or al_truthy(slicep(a))) and (stringp(b) or al_truthy(slicep(b)))):
        return slice_eq(a, b)
    else:
        return xae_raise("Expected string")

# Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk.
def xae_check_alist(xs):
    if (not pairp(xs)):
        return True
    elif pairp(head(xs)):
        return xae_check_alist(tail(xs))
    else:
        return xae_raise("Expected pair")

# Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail).
def xae_map_from_pairs_loop(ps, acc, plain: bool):
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        return xae_map_from_pairs_loop(tail(ps), xae_map_put_eq(acc, head(p), tail(p), plain), plain)

# Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise.
def xae_b_map_from_pairs(args, genv):
    ps = xae_arity1(args, "map-from-pairs")
    if ((ps is None) or pairp(ps)):
        xae_check_alist(ps)
        return xae_map_from_pairs_loop(ps, {}, xae_genv_plain_maps_p(genv))
    else:
        return {}

# Merges entries of host map b over acc with raw-struct and NaN key equivalence.
def xae_map_merge_loop(b: dict[Any, Any], ks: list[Any], acc, plain: bool):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xae_map_merge_loop(b, tail(ks), xae_map_put_eq(acc, k, b.get(k), plain), plain)

# Merges a list of (key . val) NaN-key entries into acc without host map get lookups.
def xae_map_merge_entries(entries: list[Any], acc, plain: bool):
    if (entries is None):
        return acc
    else:
        e = head(entries)
        return xae_map_merge_entries(tail(entries), xae_map_put_eq(acc, head(e), tail(e), plain), plain)

# Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a.
def xae_b_map_merge(args, genv):
    xae_arity2(args, "map-merge")
    a = xae_expect_map(head(args), "map-merge")
    b = xae_expect_map(head(tail(args)), "map-merge")
    bbase = (xae_nan_map_base(b) if al_truthy(xae_nan_map_p(b)) else b)
    plain = xae_genv_plain_maps_p(genv)
    acc1 = xae_map_merge_loop(bbase, map_keys(bbase), a, plain)
    if al_truthy(xae_nan_map_p(b)):
        return xae_map_merge_entries(xae_nan_map_entries(b), acc1, plain)
    else:
        return acc1

# Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_map_fold_keys(fn, m, ks, acc, genv):
    if (ks is None):
        return (acc, genv)
    else:
        k = head(ks)
        nacc, ng = xae_apply_nt(fn, [acc, k, m.get(k)], genv)
        return xae_map_fold_keys(fn, m, tail(ks), xae_single(nacc), ng)

# Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_map_fold_entries(fn, entries, acc, genv):
    if (entries is None):
        return (acc, genv)
    else:
        e = head(entries)
        nacc, ng = xae_apply_nt(fn, [acc, head(e), tail(e)], genv)
        return xae_map_fold_entries(fn, tail(entries), xae_single(nacc), ng)

# Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_map_fold(args, genv):
    xae_arity3(args, "map-fold")
    fn = head(args)
    init = head(tail(args))
    m = nth(2, args)
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    else:
        mv = xae_expect_map(m, "map-fold")
        mbase = (xae_nan_map_base(mv) if al_truthy(xae_nan_map_p(mv)) else mv)
        acc1, g1 = xae_map_fold_keys(fn, mbase, map_keys(mbase), init, genv)
        if al_truthy(xae_nan_map_p(mv)):
            return xae_map_fold_entries(fn, xae_nan_map_entries(mv), acc1, g1)
        else:
            return (acc1, g1)

# Validates a proper list of f64 or integer values for f64-vec-from-list.
def xae_check_f64num_list(xs, who):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_expect_f64num(head(xs), who)
        return xae_check_f64num_list(tail(xs), who)
    else:
        return xae_raise("Expected pair")

# Validates that a builtin argument is a packed f64-vec.
def xae_expect_f64vec(v, name):
    if isinstance(v, list):
        return v
    else:
        return xae_raise(("f64-vec operation expects an f64-vec, got " + xae_type_name(v)))

xae_def_b(xae_b_f64_vecp, "f64-vecp", f64_vecp, any)

# Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec.
def xae_b_f64_vec_from_list(args, genv):
    xs = xae_arity1(args, "f64-vec-from-list")
    xae_check_f64num_list(xs, "f64-vec-from-list")
    return [float(_x) for _x in xs]

xae_def_b(xae_b_f64_vec_len, "f64-vec-len", f64_vec_len, f64vec)

xae_def_b_ref(xae_b_f64_vec_ref, "f64-vec-ref", f64vec, cidx, f64_vec_len, f64_vec_ref)

xae_def_b_set(xae_b_f64_vec_set, "f64-vec-set", f64vec, f64num_f64, f64_vec_len, f64_vec_set)

xae_def_b_veclen2(xae_b_f64_vec_dot, "f64-vec-dot", f64vec, f64_vec_len, f64_vec_dot)

xae_def_b_veclen2(xae_b_f64_vec_add, "f64-vec-add", f64vec, f64_vec_len, f64_vec_add)

xae_def_b_veclen2(xae_b_f64_vec_mul, "f64-vec-mul", f64vec, f64_vec_len, f64_vec_mul)

xae_def_b(xae_b_f64_vec_scale, "f64-vec-scale", f64_vec_scale, f64vec, f64)

xae_def_b(xae_b_f64_vec_sum, "f64-vec-sum", f64_vec_sum, f64vec)

# Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y.
def xae_b_f64_vec_axpy(args, genv):
    xae_arity3(args, "f64-vec-axpy")
    a = xae_expect_f64(head(args), "f64-vec-axpy")
    x = xae_expect_f64vec(head(tail(args)), "f64-vec-axpy")
    y = xae_expect_f64vec(head(tail(tail(args))), "f64-vec-axpy")
    if (not al_num_eq(al_len(x), al_len(y))):
        return xae_raise("Index out of bounds")
    else:
        return f64_vec_axpy(a, x, y)

# Validates that a builtin argument is a packed i64-vec.
def xae_expect_i64vec(v, name):
    if isinstance(v, list):
        return v
    else:
        return xae_raise(("i64-vec operation expects an i64-vec, got " + xae_type_name(v)))

# Checks a packed i64 lane before calling the native builtin, preserving its integer error.
def xae_expect_i64_elem(v):
    if al_truthy(xae_fix64p(v)):
        return v
    else:
        return xae_raise("Expected integer")

# Validates a proper list of signed 64-bit integers for i64-vec-from-list.
def xae_check_i64_list(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_expect_i64_elem(head(xs))
        return xae_check_i64_list(tail(xs))
    else:
        return xae_raise("Expected pair")

xae_def_b(xae_b_i64_vecp, "i64-vecp", i64_vecp, any)

xae_def_b(xae_b_i64_vec_len, "i64-vec-len", i64_vec_len, i64vec)

# Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value.
def xae_b_i64_vec_make(args, genv):
    xae_arity2(args, "i64-vec-make")
    n = xae_expect_idx(head(args), "i64-vec-make")
    if ((n < 0) or (n > 33554432)):
        return xae_raise("Vector size out of range (valid sizes are 0 to 33554432 elements)")
    else:
        fill = xae_expect_i64_elem(head(tail(args)))
        return ([fill] * n)

# Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec.
def xae_b_i64_vec_from_list(args, genv):
    xs = xae_arity1(args, "i64-vec-from-list")
    xae_check_i64_list(xs)
    return list(xs)

xae_def_b_ref(xae_b_i64_vec_ref, "i64-vec-ref", i64vec, cidx, i64_vec_len, i64_vec_ref)

# Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements.
def xae_b_i64_vec_set(args, genv):
    xae_arity3(args, "i64-vec-set")
    v = xae_expect_i64vec(head(args), "i64-vec-set")
    idx = xae_expect_cidx(head(tail(args)), "i64-vec-set")
    n = al_len(v)
    ridx = ((idx + n) if (idx < 0) else idx)
    if ((ridx < 0) or (ridx >= n)):
        return xae_raise("Index out of bounds")
    else:
        val = xae_expect_i64_elem(nth(2, args))
        return i64_vec_set(v, ridx, val)

xae_def_b(xae_b_i64_vec_sum, "i64-vec-sum", i64_vec_sum, i64vec)

# Validates that a builtin argument is a packed f32-vec.
def xae_expect_f32vec(v, name):
    if isinstance(v, list):
        return v
    else:
        return xae_raise(("f32-vec operation expects an f32-vec, got " + xae_type_name(v)))

# Validates that a builtin argument is a packed i32-vec.
def xae_expect_i32vec(v, name):
    if isinstance(v, list):
        return v
    else:
        return xae_raise(("i32-vec operation expects an i32-vec, got " + xae_type_name(v)))

# Validates that a builtin argument is a packed u8-vec.
def xae_expect_u8vec(v, name):
    if isinstance(v, list):
        return v
    else:
        return xae_raise(("u8-vec operation expects a u8-vec, got " + xae_type_name(v)))

# Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1).
def xae_expect_i32(v, name):
    n = xae_expect_int(v, name)
    if ((n >= -2147483648) and (n <= 2147483647)):
        return n
    else:
        return xae_raise("i32 element out of range (expected -2147483648..2147483647)")

# Validates that a value is an integer within unsigned byte range (0..255).
def xae_expect_u8(v, name):
    n = xae_expect_int(v, name)
    if ((n >= 0) and (n <= 255)):
        return n
    else:
        return xae_raise("u8 element out of range (expected 0..255)")

# Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap.
def xae_check_i32_list(xs, who, cnt):
    if (xs is None):
        return True
    elif pairp(xs):
        if (cnt >= 134217724):
            return xae_raise((who + ": list exceeds max i32-vec length"))
        else:
            xae_expect_i32(head(xs), who)
            return xae_check_i32_list(tail(xs), who, (cnt + 1))
    else:
        return xae_raise("Expected pair")

# Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap.
def xae_check_u8_list(xs, who, cnt):
    if (xs is None):
        return True
    elif pairp(xs):
        if (cnt >= 268435456):
            return xae_raise((who + ": list exceeds max u8-vec length"))
        else:
            xae_expect_u8(head(xs), who)
            return xae_check_u8_list(tail(xs), who, (cnt + 1))
    else:
        return xae_raise("Expected pair")

# Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap.
def xae_check_f32_list(xs, who, cnt):
    if (xs is None):
        return True
    elif pairp(xs):
        if (cnt >= 134217724):
            return xae_raise((who + ": list exceeds max f32-vec length"))
        else:
            xae_expect_f64num(head(xs), who)
            return xae_check_f32_list(tail(xs), who, (cnt + 1))
    else:
        return xae_raise("Expected pair")

xae_def_b(xae_b_f32_vecp, "f32-vecp", f32_vecp, any)

xae_def_b(xae_b_f32_vec_len, "f32-vec-len", f32_vec_len, f32vec)

# Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value.
def xae_b_f32_vec_make(args, genv):
    xae_arity2(args, "f32-vec-make")
    n = xae_expect_idx(head(args), "f32-vec-make")
    if ((n < 0) or (n > 134217724)):
        return xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
    else:
        fill = xae_expect_f64num(head(tail(args)), "f32-vec-make")
        return ([fill] * n)

# Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec.
def xae_b_f32_vec_from_list(args, genv):
    xs = xae_arity1(args, "f32-vec-from-list")
    xae_check_f32_list(xs, "f32-vec-from-list", 0)
    return list(xs)

xae_def_b_ref(xae_b_f32_vec_ref, "f32-vec-ref", f32vec, cidx, f32_vec_len, f32_vec_ref)

xae_def_b_set(xae_b_f32_vec_set, "f32-vec-set", f32vec, f64num, f32_vec_len, f32_vec_set)

xae_def_b_veclen2(xae_b_f32_vec_dot, "f32-vec-dot", f32vec, f32_vec_len, f32_vec_dot)

xae_def_b_veclen2(xae_b_f32_vec_add, "f32-vec-add", f32vec, f32_vec_len, f32_vec_add)

xae_def_b(xae_b_f32_vec_scale, "f32-vec-scale", f32_vec_scale, f32vec, f64num)

xae_def_b(xae_b_f32_vec_sum, "f32-vec-sum", f32_vec_sum, f32vec)

xae_def_b(xae_b_i32_vecp, "i32-vecp", i32_vecp, any)

xae_def_b(xae_b_i32_vec_len, "i32-vec-len", i32_vec_len, i32vec)

# Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value.
def xae_b_i32_vec_make(args, genv):
    xae_arity2(args, "i32-vec-make")
    n = xae_expect_idx(head(args), "i32-vec-make")
    if ((n < 0) or (n > 134217724)):
        return xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
    else:
        fill = xae_expect_i32(head(tail(args)), "i32-vec-make")
        return ([fill] * n)

# Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec.
def xae_b_i32_vec_from_list(args, genv):
    xs = xae_arity1(args, "i32-vec-from-list")
    xae_check_i32_list(xs, "i32-vec-from-list", 0)
    return list(xs)

xae_def_b_ref(xae_b_i32_vec_ref, "i32-vec-ref", i32vec, cidx, i32_vec_len, i32_vec_ref)

xae_def_b_set(xae_b_i32_vec_set, "i32-vec-set", i32vec, i32, i32_vec_len, i32_vec_set)

xae_def_b_veclen2(xae_b_i32_vec_add, "i32-vec-add", i32vec, i32_vec_len, i32_vec_add)

# i32-vec-dot is exact (mathematical integer, BigInt when needed).
def xae_i32_dot_loop(a, b, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xae_i32_dot_loop(a, b, al_wrap((i + 1)), n, (acc + (al_vec_ref(a, i) * al_vec_ref(b, i))))

# Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product.
def xae_b_i32_vec_dot(args, genv):
    xae_arity2(args, "i32-vec-dot")
    a = xae_expect_i32vec(head(args), "i32-vec-dot")
    b = xae_expect_i32vec(head(tail(args)), "i32-vec-dot")
    if (not al_num_eq(al_len(a), al_len(b))):
        return xae_raise("Index out of bounds")
    else:
        return xae_i32_dot_loop(a, b, 0, al_len(a), 0)

xae_def_b(xae_b_i32_vec_sum, "i32-vec-sum", i32_vec_sum, i32vec)

xae_def_b(xae_b_u8_vecp, "u8-vecp", u8_vecp, any)

xae_def_b(xae_b_u8_vec_len, "u8-vec-len", u8_vec_len, u8vec)

# Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255.
def xae_b_u8_vec_make(args, genv):
    xae_arity2(args, "u8-vec-make")
    n = xae_expect_idx(head(args), "u8-vec-make")
    if ((n < 0) or (n > 268435456)):
        return xae_raise("Vector size out of range (valid sizes are 0 to 268435456 elements)")
    else:
        fill = xae_expect_u8(head(tail(args)), "u8-vec-make")
        return ([fill] * n)

# Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec.
def xae_b_u8_vec_from_list(args, genv):
    xs = xae_arity1(args, "u8-vec-from-list")
    xae_check_u8_list(xs, "u8-vec-from-list", 0)
    return list(xs)

xae_def_b_ref(xae_b_u8_vec_ref, "u8-vec-ref", u8vec, cidx, u8_vec_len, u8_vec_ref)

xae_def_b_set(xae_b_u8_vec_set, "u8-vec-set", u8vec, u8, u8_vec_len, u8_vec_set)

# Copy string bytes with the same bounds and persistent semantics as compiled code.
def xae_b_u8_vec_copy_str(args, genv):
    xae_arity3(args, "u8-vec-copy-str")
    v = xae_expect_u8vec(head(args), "u8-vec-copy-str")
    s = xae_expect_str(nth(2, args), "u8-vec-copy-str")
    i = xae_expect_cidx(head(tail(args)), "u8-vec-copy-str")
    if ((i < 0) or (i > (al_len(v) - al_len(s)))):
        return xae_raise("Index out of bounds")
    else:
        return u8_vec_copy_str(v, i, s)

# Enforces an exact argument count for the wide byte-buffer builtins, returning args.
def xae_arity_exact(args, n: int, name):
    got = xae_proper_list_len_loop(args, 0)
    if al_num_eq(got, n):
        return args
    else:
        return xae_raise_arity("function", n, got)

# True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
# runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
# no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
def xae_span2d_ok(vlen: int, off: int, st: int, w: int, rows: int) -> bool:
    if (off > vlen):
        return None
    elif (al_num_eq(rows, 0) or al_num_eq(w, 0)):
        return True
    elif (w > (vlen - off)):
        return None
    elif (al_num_eq(rows, 1) or al_num_eq(st, 0)):
        return True
    else:
        return al_bool(((rows - 1) <= al_wrap((((vlen - off) - w) // st))))

# Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
# stride and row count, all non-negative, rectangle inside the vector), then the native copy.
def xae_b_u8_vec_copy_str_2d(args, genv):
    xae_arity_exact(args, 5, "u8-vec-copy-str-2d")
    v = xae_expect_u8vec(head(args), "u8-vec-copy-str-2d")
    s = xae_expect_str(nth(4, args), "u8-vec-copy-str-2d")
    off = xae_expect_cidx(nth(1, args), "u8-vec-copy-str-2d")
    st = xae_expect_cidx(nth(2, args), "u8-vec-copy-str-2d")
    rows = xae_expect_cidx(nth(3, args), "u8-vec-copy-str-2d")
    if ((off < 0) or
        (st < 0) or
        (rows < 0) or
        (not al_truthy(xae_span2d_ok(al_len(v), off, st, al_len(s), rows)))):
        return xae_raise("Index out of bounds")
    else:
        return u8_vec_copy_str_2d(v, off, st, rows, s)

# Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
# non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
# it was before the call even when it is the destination itself.
def xae_b_u8_vec_blit_2d(args, genv):
    xae_arity_exact(args, 8, "u8-vec-blit-2d")
    d = xae_expect_u8vec(head(args), "u8-vec-blit-2d")
    s = xae_expect_u8vec(nth(3, args), "u8-vec-blit-2d")
    doff = xae_expect_cidx(nth(1, args), "u8-vec-blit-2d")
    dst = xae_expect_cidx(nth(2, args), "u8-vec-blit-2d")
    soff = xae_expect_cidx(nth(4, args), "u8-vec-blit-2d")
    sst = xae_expect_cidx(nth(5, args), "u8-vec-blit-2d")
    w = xae_expect_cidx(nth(6, args), "u8-vec-blit-2d")
    rows = xae_expect_cidx(nth(7, args), "u8-vec-blit-2d")
    if ((doff < 0) or
        (dst < 0) or
        (soff < 0) or
        (sst < 0) or
        (w < 0) or
        (rows < 0) or
        (not al_truthy(xae_span2d_ok(al_len(d), doff, dst, w, rows))) or
        (not al_truthy(xae_span2d_ok(al_len(s), soff, sst, w, rows)))):
        return xae_raise("Index out of bounds")
    else:
        return u8_vec_blit_2d(d, doff, dst, s, soff, sst, w, rows)

# Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning.
def xae_b_u8_vec_find(args, genv):
    xae_arity3(args, "u8-vec-find")
    v = xae_expect_u8vec(head(args), "u8-vec-find")
    b = xae_expect_u8(head(tail(args)), "u8-vec-find")
    st = xae_expect_cidx(nth(2, args), "u8-vec-find")
    n = al_len(v)
    if ((st < 0) or (st > n)):
        return xae_raise("Index out of bounds")
    else:
        return u8_vec_find(v, b, st)

xae_def_b(xae_b_u8_vec_sum, "u8-vec-sum", u8_vec_sum, u8vec)

# Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64.
def xae_b_f64(args, genv):
    v = xae_arity1(args, "f64")
    if (numberp(v) or f64p(v) or stringp(v)):
        return f64(v)
    else:
        return xae_raise("Expected integer")

xae_def_b(xae_b_f64_to_int, "f64->int", f64_to_int, f64num)

xae_def_b(xae_b_f64_to_str, "f64->str", f64_to_str, f64num)

xae_def_b(xae_b_f64p, "f64p", f64p, any)

xae_def_b(xae_b_f64_add, "f64+", f64_plus_, f64num, f64num)

xae_def_b(xae_b_f64_sub, "f64-", f64_, f64num, f64num)

xae_def_b(xae_b_f64_mul, "f64*", f64_star_, f64num, f64num)

xae_def_b(xae_b_f64_div, "f64/", f64_div_, f64num, f64num)

xae_def_b(xae_b_f64sqrt, "f64sqrt", f64sqrt, f64num)

xae_def_b(xae_b_f64_lt, "f64<", f64_lt_, f64num, f64num)

xae_def_b(xae_b_f64_gt, "f64>", f64_gt_, f64num, f64num)

xae_def_b(xae_b_f64_eq, "f64=", f64_eq_, f64num, f64num)

# Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT.
def xae_expect_pvec(v, name):
    if al_truthy(pvecp(v)):
        return v
    else:
        return xae_raise_nonl((name + ": expected pvec"))

xae_def_b(xae_b_pvec_empty, "pvec-empty", pvec_empty)

xae_def_b(xae_b_pvecp, "pvecp", pvecp, any)

xae_def_b(xae_b_pvec_len, "pvec-len", pvec_len, pvec)

xae_def_b_ref(xae_b_pvec_ref, "pvec-ref", pvec, idx, pvec_len, pvec_ref)

xae_def_b_set(xae_b_pvec_set, "pvec-set", pvec, any, pvec_len, pvec_set)

xae_def_b(xae_b_pvec_push, "pvec-push", pvec_push, pvec, any)

# Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it).
def xae_b_xa_pvec_ok_p(args, genv):
    return xae_b_pvecp(args, genv)

# Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin).
def xae_b_xa_pvec_len(args, genv):
    return xae_b_pvec_len(args, genv)

# Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin).
def xae_b_xa_pvec_ref(args, genv):
    return xae_b_pvec_ref(args, genv)

# Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts.
def xae_map_kv_loop(xs, acc, plain: bool):
    if (xs is None):
        return acc
    elif (tail(xs) is None):
        return xae_raise("map expects even number of key/value arguments")
    else:
        return xae_map_kv_loop(tail(tail(xs)), xae_map_put_eq(acc, head(xs), head(tail(xs)), plain), plain)

# Builtin handler for variadic (map k1 v1 ...) map construction.
def xae_b_map(args, genv):
    return xae_map_kv_loop(args, {}, xae_genv_plain_maps_p(genv))

# Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists.
def xae_b_len(args, genv):
    x = xae_arity1(args, "len")
    if (x is None):
        return 0
    elif stringp(x):
        return al_len(x)
    elif al_truthy(xae_mapp(x)):
        return xae_map_len_val(x)
    elif vecp(x):
        return al_len(xae_vec_unwrap(x))
    elif isinstance(x, list):
        return al_len(x)
    elif isinstance(x, list):
        return al_len(x)
    elif isinstance(x, list):
        return al_len(x)
    elif isinstance(x, list):
        return al_len(x)
    elif isinstance(x, list):
        return al_len(x)
    elif al_truthy(slicep(x)):
        return al_len(x)
    elif al_truthy(pvecp(x)):
        return pvec_len(x)
    elif pairp(x):
        return al_len(x)
    else:
        return xae_raise(("len expects str, vec, map, slice, or list, got " + xae_type_name(x)))

# Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists.
def xae_b_at(args, genv):
    xae_arity2(args, "at")
    seq = head(args)
    if al_truthy(xae_vecp(seq)):
        return xae_b_vec_ref(args, genv)
    elif isinstance(seq, list):
        return xae_b_i64_vec_ref(args, genv)
    elif isinstance(seq, list):
        return xae_b_f64_vec_ref(args, genv)
    elif isinstance(seq, list):
        return xae_b_f32_vec_ref(args, genv)
    elif isinstance(seq, list):
        return xae_b_i32_vec_ref(args, genv)
    elif isinstance(seq, list):
        return xae_b_u8_vec_ref(args, genv)
    elif al_truthy(pvecp(seq)):
        return xae_b_pvec_ref(args, genv)
    elif al_truthy(slicep(seq)):
        return xae_b_slice_ref(args, genv)
    elif stringp(seq):
        return xae_b_char_code_at(args, genv)
    elif (pairp(seq) or (seq is None)):
        idx = xae_expect_idx(head(tail(args)), "at")
        if (idx < 0):
            return None
        else:
            return xae_nth_walk(idx, seq)
    else:
        return xae_raise(("at expects str, list, vec, typed vec, or slice, got " + xae_type_name(seq)))

# Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs.
def xae_b_put(args, genv):
    xae_arity3(args, "put")
    col = head(args)
    if al_truthy(xae_mapp(col)):
        return xae_map_put_eq(col, head(tail(args)), nth(2, args), xae_genv_plain_maps_p(genv))
    elif vecp(col):
        return xae_b_vec_set(args, genv)
    elif isinstance(col, list):
        return xae_b_i64_vec_set(args, genv)
    elif isinstance(col, list):
        return xae_b_f32_vec_set(args, genv)
    elif isinstance(col, list):
        return xae_b_i32_vec_set(args, genv)
    elif isinstance(col, list):
        return xae_b_u8_vec_set(args, genv)
    elif al_truthy(pvecp(col)):
        return xae_b_pvec_set(args, genv)
    elif isinstance(col, list):
        return xae_b_f64_vec_set(args, genv)
    else:
        return xae_raise(("put expects vec, typed vec, f64-vec, or map, got " + xae_type_name(col)))

# Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers.
def xae_b_str(args, genv):
    x = xae_arity1(args, "str")
    if stringp(x):
        return x
    elif (x is None):
        return "nil"
    elif al_eq(x, True):
        return "t"
    elif symbolp(x):
        return str(x)
    elif numberp(x):
        return str(x)
    elif f64p(x):
        return str(x)
    elif al_truthy(slicep(x)):
        return str(x)
    else:
        return xae_format_sexp(x)

# Builtin handler for sym interning a symbol from a symbol, string, or byte slice.
def xae_b_sym(args, genv):
    x = xae_arity1(args, "sym")
    if symbolp(x):
        return x
    elif stringp(x):
        return string_to_symbol(x)
    elif al_truthy(slicep(x)):
        return string_to_symbol(x)
    else:
        return xae_raise(("sym expects str, sym, or slice, got " + xae_type_name(x)))

# Builtin handler for int converting integers, f64s, or lenient decimal strings into integers.
def xae_b_int(args, genv):
    x = xae_arity1(args, "int")
    if numberp(x):
        return x
    elif f64p(x):
        return al_int(x)
    elif stringp(x):
        return al_int(x)
    else:
        return xae_raise(("int expects integer, str, or f64, got " + xae_type_name(x)))

# Builtin handler for byte aliasing 2-arg char-code-at string byte indexing.
def xae_b_byte(args, genv):
    xae_arity2(args, "byte")
    return xae_b_char_code_at(args, genv)

# Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise.
def xae_b_map_get_or(args, genv):
    xae_arity3(args, "map-get-or")
    m = head(args)
    k = head(tail(args))
    default = nth(2, args)
    if (not al_truthy(xae_mapp(m))):
        return xae_raise_nonl("map-get-or: expected map")
    else:
        return xae_map_get_eq(m, k, default, xae_genv_plain_maps_p(genv))

# Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds.
def xae_b_vec_get_or(args, genv):
    xae_arity3(args, "vec-get-or")
    v = head(args)
    i = head(tail(args))
    default = nth(2, args)
    if (not al_truthy(xae_vecp(v))):
        return xae_raise_nonl("vec-get-or: expected vec")
    elif (not numberp(i)):
        return xae_raise_nonl("vec-get-or: expected integer index")
    else:
        return al_vec_get_or(xae_vec_unwrap(v), i, default)

# Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds.
def xae_b_pvec_get_or(args, genv):
    xae_arity3(args, "pvec-get-or")
    v = head(args)
    i = head(tail(args))
    default = nth(2, args)
    if (not al_truthy(pvecp(v))):
        return xae_raise_nonl("pvec-get-or: expected pvec")
    elif (not numberp(i)):
        return xae_raise_nonl("pvec-get-or: expected integer index")
    else:
        return al_vec_get_or(v, i, default)

# Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists.
def xae_b_list_head_or(args, genv):
    xae_arity2(args, "list-head-or")
    xs = head(args)
    default = head(tail(args))
    if pairp(xs):
        return head(xs)
    elif (xs is None):
        return default
    else:
        return xae_raise_nonl("list-head-or: expected list")

# Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no).
# !caps: !try
def xae_probe_native_nest_try():
    p = xa_try((lambda : xa_try((lambda : True))))
    if (vecp(p) and
        al_eq(al_at(p, 0), sym("ok")) and
        vecp(al_at(p, 1)) and
        al_eq(al_at(al_at(p, 1), 0), sym("ok"))):
        return 1
    else:
        return -1

# (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
# runtime errors alike (used for batch differential testing). Nestable both
# before and after native nestable xa-try lands.
# Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
def xae_try_unwrap(r, genv):
    d0 = xae_genv_depth(genv)
    c0 = xae_genv_chk(genv)
    b0 = xae_genv_barrier(genv)
    td0 = xae_genv_try_depth(genv)
    if al_eq(al_at(r, 0), sym("ok")):
        res = al_at(r, 1)
        if (vecp(res) and al_num_eq(al_len(res), 3) and al_eq(al_at(res, 0), xae_ok_sentinel)):
            return ([sym("ok"), al_at(res, 1)], xae_genv_with_try_depth(
                xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(res, 2), d0), c0), b0),
                td0
            ))
        elif (pairp(res) and al_eq(head(res), xae_err_sentinel)):
            return ([sym("err"), (al_at(tail(res), 1) if vecp(tail(res)) else (tail(res) + "\n"))], genv)
        elif (vecp(res) and al_num_eq(al_len(res), 3) and al_eq(al_at(res, 0), xae_ret_sentinel)):
            return ([sym("err"), "return-val outside catch-return\n"], genv)
        else:
            raise ReturnVal(res)
    else:
        return (r, genv)

# Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_xa_try(args, genv):
    f = xae_arity1(args, "xa-try")
    if ((not al_truthy(functionp(f))) or al_truthy(xae_futurep(f))):
        return xae_raise("xa-try expects a 0-arg function")
    else:
        td = xae_genv_try_depth(genv)
        nc0 = xae_genv_nest_try(genv)
        nc = (xae_probe_native_nest_try() if (al_num_eq(td, 0) and al_num_eq(nc0, 0)) else nc0)
        g0 = (genv if al_num_eq(nc, nc0) else xae_genv_with_nest_try(genv, nc))
        igenv = xae_genv_with_try_depth(xae_genv_with_barrier(g0, None), al_wrap((td + 1)))
        if ((td > 0) and (not al_num_eq(nc, 1))):
            return xae_try_unwrap([
                sym("ok"),
                catch_return(lambda: (lambda v, ng: [xae_ok_sentinel, v, ng])(*(xae_apply_nt(f, None, igenv))))
            ], g0)
        else:
            return xae_try_unwrap(xa_try((lambda : catch_return(lambda: (lambda v, ng: [xae_ok_sentinel, v, ng])(*(xae_apply_nt(f, None, igenv)))))), g0)

