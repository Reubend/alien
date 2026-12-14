# [Alien pure view (python) | 74 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
# `&open` and other `&` markers are never mistaken for a borrow type.
def xa_bor_head_p(s):
    return xa_str_in(
        s,
        "&vec",
        "&map",
        "&record",
        "&strbuf",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
    )

# True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
# one (`(&vec i64)`).
def xa_bor_type_p(typ):
    if al_truthy(xa_nt_ntb_p(typ)):
        return True
    elif (symbolp(typ) and (not (typ is None))):
        return xa_bor_head_p(string_downcase(str(typ)))
    elif (pairp(typ) and symbolp(head(typ)) and (not (head(typ) is None))):
        return xa_bor_head_p(string_downcase(str(head(typ))))
    else:
        return None

# Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
def xa_bor_tail(s):
    n = str(s)
    return al_sub(n, 1, al_len(n))

# The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
# `(record ...)`. Any other type is returned unchanged.
def xa_bor_erase(typ):
    if al_truthy(xa_nt_ntb_p(typ)):
        return nth(1, typ)
    elif (xa_bor_type_p(typ) is None):
        return typ
    elif pairp(typ):
        return cons(string_to_symbol(xa_bor_tail(head(typ))), tail(typ))
    else:
        return string_to_symbol(xa_bor_tail(typ))

# The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
def xa_bor_to_bang(typ):
    if pairp(typ):
        return cons(string_to_symbol(("!" + xa_bor_tail(head(typ)))), tail(typ))
    else:
        return string_to_symbol(("!" + xa_bor_tail(typ)))

# True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
# `xa-type-unique-base` on it cannot fail.
def xa_bor_valid_bang_p(bang):
    if pairp(bang):
        return (
            (
                lambda s:
                    (
                        lambda base:
                            (
                                lambda argc:
                                    (True if al_equal(base, "record") else ((al_equal(argc, 1) or (al_equal(argc, 2) and al_bool((not (xa_vecn_parse(bang) is None))))) if al_equal(base, "vec") else (al_equal(argc, 2) if al_equal(base, "map") else ((al_equal(argc, 1) and al_bool((not (xa_vecn_parse(bang) is None)))) if al_truthy(xa_vecn_packed_kind_p(base)) else None))))
                            )(xa_list_len(tail(bang)))
                    )(al_sub(s, 1, al_len(s)))
            )(string_downcase(str(head(bang))))
            if al_truthy(xa_asm_proper_list_p(bang))
            else None
        )
    else:
        s = string_downcase(str(bang))
        return xa_type_fbip_base_p(al_sub(s, 1, al_len(s)))

# Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
# `Type error: invalid borrow type <t>` for a malformed one.
def xa_bor_base(typ):
    bang = (xa_bor_to_bang(nth(2, typ)) if al_truthy(xa_nt_ntb_p(typ)) else xa_bor_to_bang(typ))
    if al_truthy(xa_bor_valid_bang_p(bang)):
        return xa_type_unique_base(bang)
    else:
        raise RuntimeError(("Type error: invalid borrow type " + str(typ)))

# Message for a borrow type outside the top level of a `def` parameter.
def xa_bor_pos_msg():
    return "Type error: borrow annotation & is only allowed at the top level of a def parameter"

# Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
# when `typ` is not a borrow type.
def xa_bor_chk_not_here(typ):
    if al_truthy(xa_bor_type_p(typ)):
        raise RuntimeError(xa_bor_pos_msg())
    else:
        return True

# Rejects a borrow type on a lambda or `bind` parameter.
def xa_bor_chk_lambda_param(typ):
    if al_truthy(xa_bor_type_p(typ)):
        raise RuntimeError("Type error: borrow annotation & is not supported in lambda/bind")
    else:
        return True

# True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
def xa_bor_slot_p(x):
    return (pairp(x) and al_eq(head(x), sym("bor")))

# Uniqueness-table slot for a borrow parameter of container base `base`.
def xa_bor_mk_slot(base):
    return cons(sym("bor"), base)

# Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
def xa_bor_param_slot(rawt):
    if al_truthy(xa_type_is_unique_p(rawt)):
        return xa_type_unique_base(rawt)
    elif al_truthy(xa_bor_type_p(rawt)):
        return xa_bor_mk_slot(xa_bor_base(rawt))
    else:
        return None

# 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
# index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
# sound).
def xa_bor_mask(pu, idx, acc):
    if ((pu is None) or (idx >= 60)):
        return acc
    elif al_truthy(xa_bor_slot_p(head(pu))):
        return xa_bor_mask(tail(pu), (idx + 1), (acc | al_wrap((1 << (idx & 63)))))
    else:
        return xa_bor_mask(tail(pu), (idx + 1), acc)

# Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
# and turning a set bit over a nil slot into `(bor . "!any")`.
def xa_bor_mask_merge(bmask, pu0, idx, ar, acc):
    if (idx >= ar):
        return reverse(acc)
    else:
        s0 = (head(pu0) if pairp(pu0) else None)
        bit = (al_bool((idx < 60)) and al_bool((not al_equal((bmask & al_wrap((1 << (idx & 63)))), 0))))
        s1 = (xa_bor_mk_slot("!any") if (al_truthy(bit) and (s0 is None)) else s0)
        return xa_bor_mask_merge(bmask, (tail(pu0) if pairp(pu0) else None), (idx + 1), ar, cons(s1, acc))

# Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
# `(bor base fname)` so later diagnostics can name the borrowing function.
def xa_bor_env_pu(pu, fname, acc):
    if (pu is None):
        return reverse(acc)
    else:
        s = head(pu)
        return xa_bor_env_pu(tail(pu), fname, cons(([sym("bor"), tail(s), fname] if al_truthy(xa_bor_slot_p(s)) else s), acc))

# True for a `ubor` checker value (a borrowed container read outside a borrow position).
def xa_bor_val_p(v):
    return (pairp(v) and al_eq(head(v), sym("ubor")))

# Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
def xa_bor_err(v, verb):
    raise RuntimeError(("Borrow error: borrowed parameter " + (nth(3, v) + (" of " + (nth(4, v) + (" cannot " + verb))))))

# Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
def xa_bor_err_slot(nm, slot, verb):
    return xa_bor_err([sym("ubor"), nth(1, slot), 0, nm, nth(2, slot)], verb)

# Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
# inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
def xa_bor_read(nm, slot, vuid, borrow_p, env):
    if (vuid < xa_uq_env_lamfloor(env)):
        return xa_bor_err_slot(nm, slot, "be captured by a closure")
    elif al_truthy(borrow_p):
        return sym("shared")
    else:
        return [sym("ubor"), nth(1, slot), vuid, nm, nth(2, slot)]

# Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
def xa_bor_alias_slot(v):
    return [sym("bor"), nth(1, v), nth(4, v)]

# Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
def xa_bor_bind_alias_list(pnames, vars, ld, ad, uid, slot):
    if (pnames is None):
        return cons(vars, uid)
    else:
        return xa_bor_bind_alias_list(tail(pnames), xa_avl_put(str(head(pnames)), [slot, ld, ad, uid], vars), ld, ad, (uid + 1), slot)

# Builtins that store an argument inside the container they build or update.
def xa_bor_store_ctor_p(fname):
    return (
        xa_str_in(
            fname,
            "cons",
            "list",
            "list*",
            "vec",
            "map",
            "make-map",
            "pvec",
            "pvec-conj",
            "pvec-set",
            "append",
            "put",
            "map-put",
            "vec-set",
            "vec-set!",
            "vec-push",
            "vec-make",
            "__xa_par_vec",
            "make-vec",
            "hash-set",
            "send",
            "spawn",
            "atom",
            "reset!",
            "box",
            "set-box!"
        )
        if stringp(fname)
        else None
    )

# Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
# a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
# returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
def xa_bor_call_arg(v, pt, i, fname):
    if al_truthy(xa_bor_slot_p(pt)):
        return True
    elif al_truthy(xa_str_in((fname if stringp(fname) else ""), "return-val", "values", "catch-return")):
        return xa_bor_err(v, "be returned")
    elif ((pt is None) and al_truthy(xa_bor_store_ctor_p(fname))):
        return xa_bor_err(v, ("be stored in " + fname))
    else:
        return xa_bor_err(v, ("be passed to non-borrowing parameter " + (str(i) + (" of " + (fname if stringp(fname) else "funcall")))))

# Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
# so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
def xa_bor_collect_lent(args, pu, env, acc):
    if ((args is None) or (pu is None)):
        return acc
    else:
        a0 = head(args)
        if (al_truthy(xa_bor_slot_p(head(pu))) and symbolp(a0) and (not (a0 is None))):
            hit = xa_avl_get(str(a0), xa_uq_env_vars(env))
            if ((not (hit is None)) and stringp(nth(0, tail(hit)))):
                return xa_bor_collect_lent(tail(args), tail(pu), env, cons(cons(nth(3, tail(hit)), str(a0)), acc))
            else:
                return xa_bor_collect_lent(tail(args), tail(pu), env, acc)
        else:
            return xa_bor_collect_lent(tail(args), tail(pu), env, acc)

# Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
def xa_bor_cast_binder(rem):
    if (rem is None):
        return "?"
    else:
        fr = head(rem)
        if (al_eq(head(fr), sym("let-bnd")) or al_eq(head(fr), sym("letstar-bnd"))):
            return str(xa_mac_bnd_var(nth(1, fr)))
        elif al_eq(head(fr), sym("par-branch")):
            return ("par-let branch " + str(nth(1, fr)))
        else:
            return "?"

# Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
# without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
# `utbl` already holds for it, so a caller lends rather than consumes.
def xa_bor_build_ext(ks, globs, funs, utbl0, utbl):
    if (ks is None):
        return utbl
    else:
        k = head(ks)
        if (stringp(k) and (al_len(k) >= 6) and al_truthy(string_eq_at(k, 0, " ?xb "))):
            nm = al_sub(k, 5, al_len(k))
            vhit = xa_sb_get(k, globs)
            bmask = (0 if (vhit is None) else tail(vhit))
            fhit = xa_sb_get(nm, funs)
            if (numberp(bmask) and
                (bmask > 0) and
                (not (fhit is None)) and
                (xa_sb_has_p(nm, utbl0) is None) and
                (nth(1, tail(fhit)) > 0)):
                old = xa_sb_get_val(nm, utbl)
                pu0 = (head(old) if pairp(old) else None)
                pu = xa_bor_mask_merge(bmask, pu0, 0, nth(1, tail(fhit)), None)
                ut1 = xa_sb_put(" ?has_uniq", True, xa_sb_put(nm, cons(pu, (tail(old) if pairp(old) else None)), utbl))
                return xa_bor_build_ext(tail(ks), globs, funs, utbl0, ut1)
            else:
                return xa_bor_build_ext(tail(ks), globs, funs, utbl0, utbl)
        else:
            return xa_bor_build_ext(tail(ks), globs, funs, utbl0, utbl)

# Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
# assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
# dropped value is `'shared`.
def xa_bor_drop(val, tag):
    if (xa_bor_val_p(val) is None):
        return sym("shared")
    elif al_eq(tag, sym("setq")):
        return xa_bor_err(val, "be stored by assignment")
    elif al_eq(tag, sym("andor")):
        return val
    else:
        return sym("shared")

# Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
# `'shared`.
def xa_bor_tv(val):
    if al_truthy(xa_bor_val_p(val)):
        return val
    else:
        return sym("shared")

# Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
# signatures where a borrow may appear at no depth.
def xa_bor_tree_has_loop(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        if (symbolp(x) and (not (x is None))):
            if al_truthy(xa_bor_head_p(string_downcase(str(x)))):
                return True
            else:
                return xa_bor_tree_has_loop(tail(stk))
        elif pairp(x):
            return xa_bor_tree_has_loop(cons(head(x), cons(tail(x), tail(stk))))
        else:
            return xa_bor_tree_has_loop(tail(stk))

# Rejects a borrow type anywhere in a trait method's parameter or return types.
def xa_bor_chk_trait_sig(ps, ret, mdisp, tdisp):
    if al_truthy(xa_bor_tree_has_loop([ps, ret])):
        raise RuntimeError(("Trait error: borrow annotation & is not supported in the signature of method " + (mdisp + (" of trait " + tdisp))))
    else:
        return True

# Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
def xa_bor_chk_type_name(nm):
    if (stringp(nm) and (al_len(nm) > 0) and al_equal(al_at(nm, 0), 38)):
        raise RuntimeError("Struct error: type names may not begin with &")
    else:
        return True

# The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
# consumers (contract pre-state copies) that only track owned parameters.
def xa_bor_uniq_only(pu):
    if (xa_uq_any_nonnull_p(pu) is None):
        return None
    else:
        return xa_bor_uniq_only_loop(pu, None)

# Worker of `xa-bor-uniq-only`.
def xa_bor_uniq_only_loop(pu, acc):
    if (pu is None):
        return reverse(acc)
    else:
        return xa_bor_uniq_only_loop(tail(pu), cons((head(pu) if stringp(head(pu)) else None), acc))

# `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
def xa_bor_collect_bexp(names, utbl, acc):
    if ((names is None) or (utbl is None)):
        return acc
    else:
        fname = head(names)
        uhit = (
            lambda h1:
                (xa_sb_get(string_downcase(fname), utbl) if (h1 is None) else h1)
        )(xa_sb_get(fname, utbl))
        bm = (0 if ((uhit is None) or (tail(uhit) is None)) else xa_bor_mask(head(tail(uhit)), 0, 0))
        return xa_bor_collect_bexp(tail(names), utbl, (cons(cons(string_downcase(fname), bm), acc) if (bm > 0) else acc))

# `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
# (`UNIQ_BORROW_CHECKED`).
def xa_bor_collect_bchk(ks, globs, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (stringp(k) and (al_len(k) >= 6) and al_truthy(string_eq_at(k, 0, " ?xb "))):
            vhit = xa_sb_get(k, globs)
            bm = (0 if (vhit is None) else tail(vhit))
            return xa_bor_collect_bchk(tail(ks), globs, (cons(cons(al_sub(k, 5, al_len(k)), bm), acc) if (numberp(bm) and (bm > 0)) else acc))
        else:
            return xa_bor_collect_bchk(tail(ks), globs, acc)

# Checked borrow pairs of a module (empty without globals).
def xa_bor_mod_bchk(mod):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return None
    else:
        return xa_bor_collect_bchk(map_keys(globs), globs, None)

# Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
def xa_bor_emit_lines(tag, pairs, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        return xa_bor_emit_lines(tag, tail(pairs), cons(xa_cat5(tag, xa_xao_esc(head(p)), " ", str(tail(p)), "\n"), acc))

# XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
# externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
def xa_bor_fmt_xao(pubs, mod, acc):
    __th_1 = acc
    __th_2 = xa_bor_emit_lines("UNIQ_BORROW ", xa_xao_sort_pairs(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod), None), None), __th_1)
    return xa_bor_emit_lines("UNIQ_BORROW_CHECKED ", xa_xao_sort_pairs(xa_bor_mod_bchk(mod), None), __th_2)

# Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
# `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
# slot is dropped to an ordinary parameter by `xa-bor-cap60`.
def xa_bor_record_xb(name, pu, mod):
    bm = xa_bor_mask(pu, 0, 0)
    if (bm > 0):
        return xa_cmod_upd(mod, _globs, xa_sb_put((" ?xb " + string_downcase(name)), bm, xa_cmod_xcmglobs(mod)))
    else:
        return mod

# A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
# borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
def xa_bor_cap60(pu, idx, acc):
    if (pu is None):
        return reverse(acc)
    else:
        return xa_bor_cap60(tail(pu), (idx + 1), cons((None if ((idx >= 60) and al_truthy(xa_bor_slot_p(head(pu)))) else head(pu)), acc))

# Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
# (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
# method signature is expanded through the trait context's alias table before the borrow ban is applied.
def xa_bor_chk_trait_rec(rec, tdisp, ctx):
    return xa_bor_chk_trait_sig(xa_bor_exp_param_tys(nth(2, rec), ctx, None), xa_tr_exp_ty(nth(3, rec), None, ctx), nth(1, rec), tdisp)

# Alias-expanded types of `(name . type)` parameter pairs.
def xa_bor_exp_param_tys(ps, ctx, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_bor_exp_param_tys(tail(ps), ctx, (cons(xa_tr_exp_ty(tail(p), None, ctx), acc) if pairp(p) else acc))

# 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
def xa_bor_utbl_bmask(fname, ut):
    if (ut is None):
        return 0
    else:
        uhit = xa_uq_utbl_get(fname, ut)
        if (pairp(uhit) and pairp(tail(uhit)) and pairp(head(tail(uhit)))):
            return xa_bor_mask(head(tail(uhit)), 0, 0)
        else:
            return 0

# Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
def xa_bor_cmod_with_ext(cmod):
    ut0 = xa_cmod_utbl(cmod)
    ut1 = xa_uq_build_tbl(xa_cmod_xcmfuns(cmod), ut0, xa_cmod_xcmglobs(cmod))
    if al_eq(ut1, ut0):
        return cmod
    else:
        return xa_cmod_set_utbl(cmod, ut1)

# True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
def xa_borp_thunk_p(th):
    return (
        pairp(th) and
        (
            symbolp(head(th)) and
            (
                al_equal(str(head(th)), "lambda") and
                (
                    pairp(tail(th)) and
                    (
                        al_bool((nth(1, th) is None)) and
                        (pairp(tail(tail(th))) and al_bool((tail(tail(tail(th))) is None)))
                    )
                )
            )
        )
    )

# True when every element of `ths` is a `(lambda () body)` thunk.
def xa_borp_thunks_p(ths):
    if (ths is None):
        return True
    elif (pairp(ths) is None):
        return None
    elif al_truthy(xa_borp_thunk_p(head(ths))):
        return xa_borp_thunks_p(tail(ths))
    else:
        return None

# True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
def xa_borp_shape_p(args):
    return (
        (
            (
                lambda v:
                    (
                        (
                            (
                                (xa_borp_thunks_p(tail(v)) if pairp(tail(v)) else None)
                                if al_equal(str(head(v)), "__xa_par_vec")
                                else None
                            )
                            if symbolp(head(v))
                            else None
                        )
                        if pairp(v)
                        else None
                    )
            )(head(args))
            if (tail(args) is None)
            else None
        )
        if pairp(args)
        else None
    )

# True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
def xa_borp_in_branch_p(kstk):
    if (kstk is None):
        return None
    elif (pairp(head(kstk)) and al_eq(head(head(kstk)), sym("par-branch"))):
        return True
    else:
        return xa_borp_in_branch_p(tail(kstk))

# Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
def xa_borp_err(kind, ctx, vnm):
    raise RuntimeError((("Borrow error: par-let branch " + (str(ctx) + (" cannot return the borrowed variable " + vnm))) if al_eq(kind, sym("b1")) else (("Borrow error: par-let branch " + (str(ctx) + (" cannot consume or update the outer unique variable " + (vnm + "; par-let branches may only read it")))) if al_eq(kind, sym("b2")) else ("Borrow error: par-let branch " + (str(ctx) + (" cannot assign the outer variable " + vnm))))))

# Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
def xa_borp_eval(args, env, dead, uid, kstk, state):
    if al_truthy(xa_borp_in_branch_p(kstk)):
        return xa_uq_eval_fn_args(
            args,
            0,
            None,
            "__xa_par_run",
            env,
            dead,
            uid,
            cons([sym("ret-shared")], kstk),
            state
        )
    else:
        bodies = xa_mpat_field_subs(tail(head(args)), None)
        return xa_uq_eval(
            head(bodies),
            None,
            env,
            dead,
            uid,
            cons([sym("par-branch"), 1, tail(bodies), dead, uid, env], kstk),
            state
        )

# Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
def xa_borp_chk_result(i, val, floor):
    if al_truthy(xa_bor_val_p(val)):
        return xa_borp_err(sym("b1"), i, nth(3, val))
    elif (pairp(val) and al_eq(head(val), sym("uvar")) and (nth(2, val) < floor)):
        return xa_borp_err(sym("b1"), i, nth(3, val))
    else:
        return True

# Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
def xa_borp_uid_name(ks, vars, target_uid):
    if (ks is None):
        return "?"
    else:
        k = head(ks)
        ent = vars.get(k)
        if (pairp(ent) and al_equal(nth(3, ent), target_uid)):
            return k
        else:
            return xa_borp_uid_name(tail(ks), vars, target_uid)

# Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
def xa_borp_outer_dead(i, us, stop, pre_dead, floor, env, found):
    if ((us is None) or al_eq(us, stop)):
        if (found is None):
            return True
        else:
            vars = xa_uq_env_vars(env)
            return xa_borp_err(sym("b2"), i, xa_borp_uid_name((None if (vars is None) else map_keys(vars)), vars, found))
    else:
        u = head(us)
        hit = (al_bool((u < floor)) and al_bool((xa_uq_dead_has_p(u, pre_dead) is None)))
        return xa_borp_outer_dead(i, tail(us), stop, pre_dead, floor, env, (u if al_truthy(hit) else found))

# Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
def xa_borp_cont(fr, val, dead, uid, rem, state):
    i = nth(1, fr)
    bodies = nth(2, fr)
    pre_dead = nth(3, fr)
    floor = nth(4, fr)
    env = nth(5, fr)
    _rchk = xa_borp_chk_result(i, val, floor)
    _dchk = xa_borp_outer_dead(i, tail(dead), tail(pre_dead), pre_dead, floor, env, None)
    if (bodies is None):
        return xa_uq_cont(sym("shared"), pre_dead, uid, rem, state)
    else:
        return xa_uq_eval(
            head(bodies),
            None,
            env,
            pre_dead,
            uid,
            cons([sym("par-branch"), (i + 1), tail(bodies), pre_dead, uid, env], rem),
            state
        )

# Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
def xa_borp_chk_setq(vn, hit, kstk):
    if (kstk is None):
        return True
    elif (pairp(head(kstk)) and al_eq(head(head(kstk)), sym("par-branch"))):
        fr = head(kstk)
        i = nth(1, fr)
        floor = nth(4, fr)
        if ((hit is None) or (nth(3, tail(hit)) < floor)):
            return xa_borp_err(sym("b3"), i, vn)
        else:
            return xa_borp_chk_setq(vn, hit, tail(kstk))
    else:
        return xa_borp_chk_setq(vn, hit, tail(kstk))

# True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
def xa_air_ptw_sk_nonempty_p(sk):
    if (sk is None):
        return None
    elif symbolp(sk):
        return xa_air_ptw_kind_ok_p(sk)
    elif mapp(sk):
        return al_bool((al_len(sk) > 0))
    else:
        return None

# Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
# local
def xa_air_ptw_kmap_uniform(ks, kmap, cur):
    if (ks is None):
        return cur
    else:
        k = kmap.get(head(ks))
        if (k is None):
            return None
        elif (cur is None):
            return xa_air_ptw_kmap_uniform(tail(ks), kmap, k)
        elif al_eq(k, cur):
            return xa_air_ptw_kmap_uniform(tail(ks), kmap, cur)
        else:
            return None

# Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
def xa_air_ptw_sk_uniform(sk):
    if (sk is None):
        return None
    elif symbolp(sk):
        if al_truthy(xa_air_ptw_kind_ok_p(sk)):
            return sk
        else:
            return None
    elif mapp(sk):
        return xa_air_ptw_kmap_uniform(map_keys(sk), sk, None)
    else:
        return None

# True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
def xa_air_ptw_kind_dup_p(plist, sk, want_k, seen):
    if (plist is None):
        return None
    elif al_eq(xa_air_ptw_param_kind(sk, head(head(plist))), want_k):
        if al_truthy(seen):
            return True
        else:
            return xa_air_ptw_kind_dup_p(tail(plist), sk, want_k, True)
    else:
        return xa_air_ptw_kind_dup_p(tail(plist), sk, want_k, seen)

# Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
# local
def xa_air_ptw_seed_prov(vps, acc):
    if (vps is None):
        return acc
    else:
        p = head(vps)
        return xa_air_ptw_seed_prov(tail(vps), map_put(acc, tail(p), cons(sym("any"), head(p))))

# Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
# local
def xa_air_ptw_prov_xfer(insts, i, n, st):
    if (i >= n):
        return st
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        if (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
            v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
            vk = (None if (v is None) else st.get(v))
            st1 = (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (vk is None) else map_put(st, dst, vk)))
            return xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, st1)
        elif (al_equal(op, "call.rt") and al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))):
            v = (xa_air_pwf_var(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
            ve = (None if (v is None) else st.get(v))
            st1 = (
                map_put(st, dst, ve)
                if ((not (ve is None)) and (not (dst is None)))
                else xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
            )
            return xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, st1)
        else:
            return xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st))

# Single RPO pass for local entry-parameter provenance discovery.
# local
def xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, exits, entry_st, strict_p):
    if (rpo is None):
        return exits
    else:
        b = head(rpo)
        if (b in deadf):
            return xa_air_ptw_prov_pass(tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p)
        else:
            blk = al_vec_ref(blocks, b)
            es = preds.get(b)
            bps = xa_air_blk_params(blk)
            st0 = (entry_st if (al_num_eq(b, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, {}, None, strict_p, deadf)) if al_num_eq(b, 0) else (
                lambda jr:
                    xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, strict_p, deadf))))
            insts = xa_air_blk_insts(blk)
            st1 = xa_air_ptw_prov_xfer(insts, 0, xa_air_v_ninsts(insts), st0)
            return xa_air_ptw_prov_pass(tail(rpo), blocks, preds, deadf, map_put(exits, b, st1), entry_st, strict_p)

# Bounded fixpoint for local entry-parameter provenance discovery.
# local
def xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, exits, prev, rounds):
    if (rounds <= 0):
        return None
    else:
        nex = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, exits, est, al_bool((not (prev is None))))
        if ((not (prev is None)) and al_equal(nex, prev)):
            return nex
        else:
            return xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1)))

# Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
# local
def xa_air_ptw_flat_st(ks, st, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        r = xa_air_ptw_vroot(st.get(k))
        return xa_air_ptw_flat_st(tail(ks), st, (map_put(acc, k, r) if numberp(r) else acc))

# Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
# local
def xa_air_ptw_flat_exits(bs, ex, acc):
    if (bs is None):
        return acc
    else:
        st = ex.get(head(bs))
        return xa_air_ptw_flat_exits(tail(bs), ex, (acc if (st is None) else xa_air_ptw_flat_st(map_keys(st), st, acc)))

# Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
# local
def xa_air_ptw_sites_kmap(sites, ex, kmap, unm):
    if (sites is None):
        return cons(kmap, unm)
    else:
        s = head(sites)
        st = ex.get(nth(0, s))
        ve = (None if (st is None) else st.get(nth(4, s)))
        pidx = xa_air_ptw_vroot(ve)
        sk = nth(5, s)
        if (not numberp(pidx)):
            return xa_air_ptw_sites_kmap(tail(sites), ex, kmap, True)
        else:
            old = kmap.get(pidx)
            if ((not (old is None)) and (not al_eq(old, sk))):
                return sym("conflict")
            elif ((old is None) and (al_len(kmap) >= 4)):
                return sym("conflict")
            else:
                return xa_air_ptw_sites_kmap(tail(sites), ex, map_put(kmap, pidx, sk), unm)

# Take at most `n` entries from list `xs` in order.
# local
def xa_air_ptw_take_n(xs, n: int, acc):
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xa_air_ptw_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
# local
def xa_air_ptw_uniform_kmap(plist, sk, acc):
    if (plist is None):
        return acc
    else:
        return xa_air_ptw_uniform_kmap(tail(plist), sk, map_put(acc, head(head(plist)), sk))

# Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
# local
def xa_air_ptw_try_uniform_prefix(k, rpo, blocks, preds, deadf, sites, vps, sk0):
    if (k > 4):
        return None
    else:
        vk = xa_air_ptw_take_n(vps, k, None)
        if al_truthy(xa_air_ptw_local_sites_ok_p(rpo, blocks, preds, deadf, sites, vk, sk0)):
            return [vk, xa_air_ptw_uniform_kmap(vk, sk0, {})]
        elif (xa_list_len(vk) < k):
            return None
        else:
            return xa_air_ptw_try_uniform_prefix(al_wrap((k + 1)), rpo, blocks, preds, deadf, sites, vps, sk0)

# Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
# Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
# returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
def xa_air_ptw_infer_local(rpo, blocks, preds, deadf, sites, vps, callees):
    est = xa_air_ptw_seed_prov(vps, {})
    ex1 = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, {}, est, None)
    ex = xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, ex1, ex1, 7)
    pm0 = xa_air_ptw_flat_st(map_keys(est), est, {})
    pm1 = xa_air_ptw_flat_exits(map_keys(ex1), ex1, pm0)
    prov_m = (pm1 if (ex is None) else xa_air_ptw_flat_exits(map_keys(ex), ex, pm1))
    if (sites is None):
        return [None, {}, prov_m]
    elif (ex is None):
        return None
    else:
        kr0 = xa_air_ptw_sites_kmap(sites, ex, {}, None)
        kr = (
            xa_air_ptw_sites_kmap(sites, ex1, {}, None)
            if (pairp(kr0) and al_truthy(tail(kr0)) and pairp(callees))
            else kr0
        )
        if al_eq(kr, sym("conflict")):
            return None
        elif (not al_truthy(tail(kr))):
            km = head(kr)
            if al_num_eq(al_len(km), 0):
                return None
            else:
                return [xa_air_ptw_filter_vps(vps, km, None), km, prov_m]
        elif pairp(callees):
            return [xa_air_ptw_filter_vps(vps, head(kr), None), head(kr), prov_m]
        else:
            sk0 = xa_air_ptw_sites_kind(sites, None)
            if ((sk0 is None) or al_eq(sk0, sym("mix"))):
                return None
            else:
                pr = xa_air_ptw_try_uniform_prefix(1, rpo, blocks, preds, deadf, sites, vps, sk0)
                if (pr is None):
                    return None
                else:
                    return [nth(0, pr), nth(1, pr), prov_m]

# Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
# local
def xa_air_ptw_prop_merge_args(cplist, cargs, csk, prov_m, kmap):
    if ((cplist is None) or al_eq(kmap, sym("conflict"))):
        return kmap
    else:
        cidx = head(head(cplist))
        ck = xa_air_ptw_param_kind(csk, cidx)
        ca = nth(cidx, cargs)
        cv = (None if (ca is None) else xa_air_pwf_var(ca))
        pidx = (None if (cv is None) else prov_m.get(cv))
        if ((ck is None) or (not numberp(pidx))):
            return xa_air_ptw_prop_merge_args(tail(cplist), cargs, csk, prov_m, kmap)
        else:
            old = kmap.get(pidx)
            if ((not (old is None)) and (not al_eq(old, ck))):
                return sym("conflict")
            elif ((old is None) and (al_len(kmap) >= 4)):
                return sym("conflict")
            else:
                return xa_air_ptw_prop_merge_args(tail(cplist), cargs, csk, prov_m, map_put(kmap, pidx, ck))

# Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
def xa_air_ptw_prop_callees(cs, cands, prov_m, kmap):
    if ((cs is None) or al_eq(kmap, sym("conflict"))):
        return kmap
    else:
        c = head(cs)
        cr = cands.get(head(tail(c)))
        if ((cr is None) or (not al_truthy(xa_air_ptw_sk_nonempty_p(cr[3])))):
            return xa_air_ptw_prop_callees(tail(cs), cands, prov_m, kmap)
        else:
            return xa_air_ptw_prop_callees(tail(cs), cands, prov_m, xa_air_ptw_prop_merge_args(cr[1], tail(tail(c)), cr[3], prov_m, kmap))

# Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
# `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
def xa_air_ptw_st_mix3_ok_p():
    st = map_put(map_put(map_put(map_put(map_put({}, "a", cons(sym("f64"), "ra")), "b", cons(sym("f64"), "rb")), "c", cons(sym("f64"), "rc")), "iv", cons(sym("i64"), "ri")), "uv", cons(sym("u8"), "ru"))
    pl3 = [cons(0, "p0"), cons(1, "p1"), cons(2, "p2")]
    km3 = map_put(map_put(map_put({}, 0, sym("i64")), 1, sym("f64")), 2, sym("u8"))
    km_dup = map_put(map_put(map_put({}, 0, sym("i64")), 1, sym("f64")), 2, sym("f64"))
    return (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_air_ptw_call_args_ok_p(
                                    pl3,
                                    [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "a"]],
                                    st,
                                    km_dup
                                ))))
                                if al_truthy(xa_air_ptw_call_args_ok_p(
                                    pl3,
                                    [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "b"]],
                                    st,
                                    km_dup
                                ))
                                else None
                            )
                            if (not al_truthy(xa_air_ptw_call_args_ok_p(pl3, [[sym("var"), "a"], [sym("var"), "iv"], [sym("var"), "uv"]], st, km3)))
                            else None
                        )
                        if al_truthy(xa_air_ptw_call_args_ok_p(pl3, [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "uv"]], st, km3))
                        else None
                    )
                    if (not al_truthy(xa_air_ptw_call_args_ok_p(
                        pl3,
                        [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "b"]],
                        st,
                        sym("f64")
                    )))
                    else None
                )
                if (not al_truthy(xa_air_ptw_call_args_ok_p(
                    pl3,
                    [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "a"]],
                    st,
                    sym("f64")
                )))
                else None
            )
            if (not al_truthy(xa_air_ptw_call_args_ok_p(
                pl3,
                [[sym("var"), "a"], [sym("var"), "a"], [sym("var"), "c"]],
                st,
                sym("f64")
            )))
            else None
        )
        if al_truthy(xa_air_ptw_call_args_ok_p(
            pl3,
            [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "c"]],
            st,
            sym("f64")
        ))
        else None
    )

