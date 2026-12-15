# [Alien pure view (python) | 130 fns, 0 structs | 0 effectful]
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
        elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3) and (not (dst is None))):
            va = xa_air_pwf_var(nth(1, args))
            vb = xa_air_pwf_var(nth(2, args))
            mv = (None if ((va is None) or (vb is None)) else xa_air_ptw_meet_val(st.get(va), st.get(vb)))
            st1 = (xa_air_pwf_kill(st, dst) if (mv is None) else map_put(st, dst, mv))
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

# Self-test helper verifying root-PTW `cold-ok` `fbox` alignment (rejecting `fbox` after `call ro_id`, accepting clean `fbox`)
# and `ext-tc` kill-on-return in `xa-air-ptw-root-xfer`.
def xa_air_ptw_st_root_fbox_ok_p():
    i_ro = xa_air_mk_inst(
        [["y", "i64"]],
        "call",
        [[sym("imm-sym"), "ro_id"], [sym("var"), "i"]],
        None,
        None,
        None
    )
    i_al = xa_air_mk_inst(
        [["p0", "ptr"]],
        "l.alloc",
        [[sym("imm-i"), 16], [sym("imm-i"), 4312]],
        None,
        None,
        None
    )
    i_st = xa_air_mk_inst(
        None,
        "l.store",
        [[sym("imm-type"), "f64"], [sym("var"), "p0"], [sym("imm-i"), 8], [sym("var"), "fv"]],
        None,
        None,
        None
    )
    i_tg = xa_air_mk_inst([["bx", "val"]], "l.tag", [[sym("var"), "p0"], [sym("imm-i"), 5]], None, None, None)
    i_fb = xa_air_mk_inst(
        [["v1", "val"]],
        "call.rt",
        [[sym("imm-sym"), "rt_fbip_f64_vec_set"], [sym("var"), "v"], [sym("var"), "i"], [sym("var"), "bx"]],
        None,
        None,
        None
    )
    i_lf = xa_air_mk_inst(
        [["v2", "val"]],
        "call",
        [[sym("imm-sym"), "leaf_f"], [sym("var"), "v1"], [sym("var"), "i"]],
        None,
        None,
        None
    )
    i_ex = xa_air_mk_inst(
        [["c", "val"]],
        "call",
        [[sym("imm-sym"), "b_ext"], [sym("var"), "v"]],
        None,
        None,
        None
    )
    i_l2 = xa_air_mk_inst(
        [["v3", "val"]],
        "call",
        [[sym("imm-sym"), "leaf_f"], [sym("var"), "v"], [sym("var"), "i"]],
        None,
        None,
        None
    )
    rec_l = [None, [cons(0, "v")], None, sym("f64"), None, None, None, None, None, None, None]
    tw = map_put(map_put({}, "leaf_f", rec_l), "b_ext", rec_l)
    env = [tw, map_put({}, "ro_id", True), map_put({}, "leaf_f", sym("f64")), map_put({}, "b_ext", True)]
    st0 = map_put({}, "v", cons(sym("f64"), "v"))
    uses = map_put(map_put({}, "p0", 2), "bx", 1)
    r_neg = xa_air_ptw_root_xfer([i_ro, i_al, i_st, i_tg, i_fb, i_lf], 0, 6, True, st0, env, uses, {}, None, 0, None)
    r_pos = xa_air_ptw_root_xfer([i_al, i_st, i_tg, i_fb, i_lf], 0, 5, True, st0, env, uses, {}, None, 0, None)
    r_ext = xa_air_ptw_root_xfer([i_ex, i_l2], 0, 2, None, st0, env, uses, {}, None, 0, None)
    return (
        al_bool(al_num_eq(al_len(head(r_neg)), 0)) and
        (
            al_bool(al_num_eq(head(tail(r_neg)), 0)) and
            (
                al_bool((al_len(head(r_pos)) > 0)) and
                (
                    al_bool(al_num_eq(head(tail(r_pos)), 1)) and
                    (al_bool(al_num_eq(al_len(head(r_ext)), 0)) and al_bool(al_num_eq(head(tail(r_ext)), 1)))
                )
            )
        )
    )

# Construct a prefixed fresh block/SSA name `<pfx><tag>_<sfx>`.
def xa_air_ptw_nm_p(pfx, s, fs):
    return (pfx + (s + ("_" + fs)))

# True when operand `op` is a `var` carrying the `"fix"` fact in `valtbl`.
def xa_air_ptw_val_fix_p(op, valtbl):
    return (
        (
            xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix")
            if al_eq(xa_air_v_op_tag(op), sym("var"))
            else None
        )
        if (not (valtbl is None))
        else None
    )

# Match a 4-inst cold `fbox` sequence (`l.alloc 16 4312`, `l.store f64`, `l.tag 5`, `call.rt rt_fbip_f{64,32}_vec_set`)
# starting at `insts[k]`, verifying local-only uses of `p0` (2) and `bx` (1); returns `(kind v idx fv dst)` or nil.
def xa_air_ptw_match_fbox_at(insts, k: int, n: int, uses):
    if (al_wrap((k + 4)) > n):
        return None
    else:
        i0 = xa_air_v_inst_at(insts, k)
        i1 = xa_air_v_inst_at(insts, al_wrap((k + 1)))
        i2 = xa_air_v_inst_at(insts, al_wrap((k + 2)))
        i3 = xa_air_v_inst_at(insts, al_wrap((k + 3)))
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        a3 = xa_air_inst_args(i3)
        p0 = xa_air_pwf_dst(i0)
        bx = xa_air_pwf_dst(i2)
        dst = xa_air_pwf_dst(i3)
        rtn = (
            xa_air_v_callee_name(a3)
            if (al_equal(xa_air_pwf_op(i3), "call.rt") and
                al_num_eq(xa_list_len(a3), 4) and
                (not (dst is None)))
            else None
        )
        kind = (sym("f64") if al_equal(rtn, "rt_fbip_f64_vec_set") else (sym("f32") if al_equal(rtn, "rt_fbip_f32_vec_set") else None))
        if ((not (kind is None)) and
            (not (p0 is None)) and
            (not (bx is None)) and
            (xa_air_inst_attrs(i0) is None) and
            (xa_air_inst_attrs(i1) is None) and
            (xa_air_inst_attrs(i2) is None) and
            (xa_air_inst_attrs(i3) is None) and
            al_equal(xa_air_pwf_op(i0), "l.alloc") and
            al_equal(a0, [[sym("imm-i"), 16], [sym("imm-i"), 4312]]) and
            al_equal(xa_air_pwf_op(i1), "l.store") and
            al_num_eq(xa_list_len(a1), 4) and
            al_equal(nth(0, a1), [sym("imm-type"), "f64"]) and
            al_equal(xa_air_pwf_var(nth(1, a1)), p0) and
            al_equal(nth(2, a1), [sym("imm-i"), 8]) and
            al_equal(xa_air_pwf_op(i2), "l.tag") and
            al_num_eq(xa_list_len(a2), 2) and
            al_equal(xa_air_pwf_var(nth(0, a2)), p0) and
            al_equal(nth(1, a2), [sym("imm-i"), 5]) and
            al_equal(xa_air_pwf_var(nth(3, a3)), bx) and
            al_num_eq(xa_air_ipa_get_cnt(uses, p0), 2) and
            al_num_eq(xa_air_ipa_get_cnt(uses, bx), 1)):
            return [kind, nth(1, a3), nth(2, a3), nth(3, a1), dst]
        else:
            return None

# Add a `"fix"` fact to `vt` for every `l.fix.word` result of `insts[i..n)` (a fixnum by construction).
# local
def xa_air_ptw_fixword_vt_insts(insts, i: int, n: int, vt):
    if (i >= n):
        return vt
    else:
        ins = xa_air_v_inst_at(insts, i)
        d = xa_air_pwf_dst(ins)
        e = (None if (d is None) else vt.get(d))
        return xa_air_ptw_fixword_vt_insts(insts, al_wrap((i + 1)), n, (
            map_put(vt, d, ([nth(0, e), nth(1, e), cons("fix", nth(2, e))] if pairp(e) else [d, "val", ["fix"]]))
            if ((not (d is None)) and al_equal(xa_air_pwf_op(ins), "l.fix.word"))
            else vt
        ))

# Fixnum-augmented value table over `blocks[b..nb)` for cold `rt_fbip_i64_vec_set` expansion.
def xa_air_ptw_fixword_vt(blocks, b: int, nb: int, vt):
    if (b >= nb):
        return vt
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_ptw_fixword_vt(blocks, al_wrap((b + 1)), nb, xa_air_ptw_fixword_vt_insts(insts, 0, xa_air_v_ninsts(insts), vt))

# Match an expandable 1-inst `rt_fbip_*_vec_set` at `insts[k]`: `(tag rk v idx val dst width)` or nil.
def xa_air_ptw_match_fbip1_at(insts, k: int, valtbl):
    ins = xa_air_v_inst_at(insts, k)
    args = xa_air_inst_args(ins)
    dst = xa_air_pwf_dst(ins)
    rtn = (
        xa_air_v_callee_name(args)
        if (al_equal(xa_air_pwf_op(ins), "call.rt") and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(args), 4) and
            (not (dst is None)))
        else None
    )
    if (rtn is None):
        return None
    elif al_equal(rtn, "rt_fbip_i32_vec_set"):
        return [sym("i32"), sym("i32"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    elif al_equal(rtn, "rt_fbip_u8_vec_set"):
        return [sym("u8"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    elif (al_equal(rtn, "rt_fbip_i64_vec_set") and al_truthy(xa_air_ptw_val_fix_p(nth(3, args), valtbl))):
        return [sym("i64"), sym("i64"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    elif al_equal(rtn, "rt_fbip_u8_vec_set_u16"):
        return [sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 2]
    elif al_equal(rtn, "rt_fbip_u8_vec_set_u32"):
        return [sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 4]
    elif al_equal(rtn, "rt_fbip_u8_vec_set_u56"):
        return [sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 7]
    else:
        return None

# Match any expandable cold FBIP setter at `insts[k]` whose container is proven of matching kind in `b-st`.
# Returns `(tag step rk v idx val-or-fv dst width)` or nil.
def xa_air_ptw_match_cold_at(insts, k: int, n: int, b_st, uses, valtbl):
    fb = xa_air_ptw_match_fbox_at(insts, k, n, uses)
    if (not (fb is None)):
        vnm = xa_air_pwf_var(nth(1, fb))
        if ((not (vnm is None)) and al_eq(xa_air_ptw_vk(b_st.get(vnm)), nth(0, fb))):
            return [sym("fbox"), 4, nth(0, fb), nth(1, fb), nth(2, fb), nth(3, fb), nth(4, fb), 0]
        else:
            return None
    else:
        f1 = xa_air_ptw_match_fbip1_at(insts, k, valtbl)
        if (f1 is None):
            return None
        else:
            vnm = xa_air_pwf_var(nth(2, f1))
            if ((not (vnm is None)) and al_eq(xa_air_ptw_vk(b_st.get(vnm)), nth(1, f1))):
                return [nth(0, f1), 1, nth(1, f1), nth(2, f1), nth(3, f1), nth(4, f1), nth(5, f1), nth(6, f1)]
            else:
                return None

# Emit prefixed `u8` word-store instructions for `width` in `{2, 4, 7}`.
# local
def xa_air_ptw_u8w_st_p(width, v_op, v_bi, v_iv, pfx, fs):
    t1 = xa_air_ptw_nm_p(pfx, "wt1", fs)
    s1 = xa_air_ptw_nm_p(pfx, "ws1", fs)
    t2 = xa_air_ptw_nm_p(pfx, "wt2", fs)
    s2 = xa_air_ptw_nm_p(pfx, "ws2", fs)
    t3 = xa_air_ptw_nm_p(pfx, "wt3", fs)
    if al_num_eq(width, 2):
        return [
            xa_air_mk_inst(
                [[t1, "i16"]],
                "l.trunc",
                [[sym("imm-type"), "i16"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), t1]
                ],
                None,
                None,
                None
            )
        ]
    elif al_num_eq(width, 4):
        return [
            xa_air_mk_inst(
                [[t1, "i32"]],
                "l.trunc",
                [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), t1]
                ],
                None,
                None,
                None
            )
        ]
    else:
        return [
            xa_air_mk_inst(
                [[t1, "i32"]],
                "l.trunc",
                [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), t1]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[s1, "i64"]], "l.shr", [[sym("var"), v_iv], [sym("imm-i"), 32]], None, None, None),
            xa_air_mk_inst(
                [[t2, "i16"]],
                "l.trunc",
                [[sym("imm-type"), "i16"], [sym("var"), s1]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 15],
                    [sym("var"), t2]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[s2, "i64"]], "l.shr", [[sym("var"), v_iv], [sym("imm-i"), 48]], None, None, None),
            xa_air_mk_inst(
                [[t3, "i8"]],
                "l.trunc",
                [[sym("imm-type"), "i8"], [sym("var"), s2]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i8"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 17],
                    [sym("var"), t3]
                ],
                None,
                None,
                None
            )
        ]

# Build zero-alloc `nogc` index-check + negative-wrap prefix `(b0 b1 b2 b2b b-oob)` jumping to `b-ok(bi)` or `b-oob`.
# local
def xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_ok, pfx, fs):
    b_idx = xa_air_ptw_nm_p(pfx, "idx", fs)
    b_neg = xa_air_ptw_nm_p(pfx, "neg", fs)
    b_ng2 = xa_air_ptw_nm_p(pfx, "ng2", fs)
    b_oob = xa_air_ptw_nm_p(pfx, "oob", fs)
    v_wi = xa_air_ptw_nm_p(pfx, "wi", fs)
    v_itg = xa_air_ptw_nm_p(pfx, "itg", fs)
    v_iok = xa_air_ptw_nm_p(pfx, "iok", fs)
    v_i = xa_air_ptw_nm_p(pfx, "i", fs)
    v_n = xa_air_ptw_nm_p(pfx, "n", fs)
    v_ic = xa_air_ptw_nm_p(pfx, "ic", fs)
    v_lt0 = xa_air_ptw_nm_p(pfx, "lt0", fs)
    v_i2 = xa_air_ptw_nm_p(pfx, "i2", fs)
    v_u2 = xa_air_ptw_nm_p(pfx, "u2", fs)
    b0 = xa_air_mk_blk(
        bid,
        enm,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[v_wi, "i64"]], "l.val.bits", [idx_op], None, None, None),
                xa_air_mk_inst([[v_itg, "i64"]], "l.and", [[sym("var"), v_wi], [sym("imm-i"), 7]], None, None, None),
                xa_air_mk_inst([[v_iok, "b1"]], "l.eq", [[sym("var"), v_itg], [sym("imm-i"), 0]], None, None, None)
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), v_iok], [sym("blk-ref"), b_idx, None], [sym("blk-ref"), b_oob, None]],
            None,
            None
        ),
        ["cold"]
    )
    b1 = xa_air_mk_blk(
        0,
        b_idx,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[v_i, "i64"]], "l.sar", [[sym("var"), v_wi], [sym("imm-i"), 3]], None, None, None),
                xa_air_mk_inst(
                    [[v_n, "i64"]],
                    "l.load",
                    [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst([[v_ic, "b1"]], "l.ult", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None)
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), v_ic], [sym("blk-ref"), b_ok, [[sym("var"), v_i]]], [sym("blk-ref"), b_neg, None]],
            None,
            None
        ),
        ["cold"]
    )
    b2 = xa_air_mk_blk(
        0,
        b_neg,
        None,
        xa_air_list_to_vec([xa_air_mk_inst([[v_lt0, "b1"]], "l.lt", [[sym("var"), v_i], [sym("imm-i"), 0]], None, None, None)]),
        xa_air_mk_term(
            "br",
            [[sym("var"), v_lt0], [sym("blk-ref"), b_ng2, None], [sym("blk-ref"), b_oob, None]],
            None,
            None
        ),
        ["cold"]
    )
    b2b = xa_air_mk_blk(
        0,
        b_ng2,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[v_i2, "i64"]], "l.add", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None),
                xa_air_mk_inst([[v_u2, "b1"]], "l.ult", [[sym("var"), v_i2], [sym("var"), v_n]], None, None, None)
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), v_u2], [sym("blk-ref"), b_ok, [[sym("var"), v_i2]]], [sym("blk-ref"), b_oob, None]],
            None,
            None
        ),
        ["cold"]
    )
    b_ob = xa_air_mk_blk(
        0,
        b_oob,
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None),
        ["cold"]
    )
    return [b0, b1, b2, b2b, b_ob]

# Build zero-alloc `nogc` blocks for an `i32`/`u8`/`i64` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
# local
def xa_air_ptw_exp_int_blks(m, enm, bid, pfx, fs, jbn, jargs):
    tag = nth(0, m)
    v_op = nth(3, m)
    idx_op = nth(4, m)
    val_op = nth(5, m)
    is_i32 = al_eq(tag, sym("i32"))
    is_i64 = al_eq(tag, sym("i64"))
    b_cv = xa_air_ptw_nm_p(pfx, "cv", fs)
    b_nv = xa_air_ptw_nm_p(pfx, "nv", fs)
    b_rg = xa_air_ptw_nm_p(pfx, "rg", fs)
    b_st = xa_air_ptw_nm_p(pfx, "st", fs)
    b_ti = xa_air_ptw_nm_p(pfx, "ti", fs)
    b_rng = xa_air_ptw_nm_p(pfx, "rng", fs)
    v_bi = xa_air_ptw_nm_p(pfx, "bi", fs)
    v_wv = xa_air_ptw_nm_p(pfx, "wv", fs)
    v_vtg = xa_air_ptw_nm_p(pfx, "vtg", fs)
    v_vok = xa_air_ptw_nm_p(pfx, "vok", fs)
    v_big = xa_air_ptw_nm_p(pfx, "big", fs)
    v_iv = xa_air_ptw_nm_p(pfx, "iv", fs)
    v_tr = xa_air_ptw_nm_p(pfx, "tr", fs)
    v_sx = xa_air_ptw_nm_p(pfx, "sx", fs)
    v_rok = xa_air_ptw_nm_p(pfx, "rok", fs)
    ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_cv, pfx, fs)
    b3 = xa_air_mk_blk(
        0,
        b_cv,
        [[v_bi, "i64", None]],
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[v_wv, "i64"]], "l.val.bits", [val_op], None, None, None),
                xa_air_mk_inst([[v_vtg, "i64"]], "l.and", [[sym("var"), v_wv], [sym("imm-i"), 7]], None, None, None),
                xa_air_mk_inst([[v_vok, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 0]], None, None, None)
            ]
        ),
        xa_air_mk_term(
            "br",
            [
                [sym("var"), v_vok],
                [sym("blk-ref"), (b_st if al_truthy(is_i64) else b_rg), None],
                [sym("blk-ref"), (b_ti if al_truthy(is_i64) else b_nv), None]
            ],
            None,
            None
        ),
        ["cold"]
    )
    b6 = xa_air_mk_blk(
        0,
        b_st,
        None,
        xa_air_list_to_vec(
            ([
                xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    [
                        [sym("imm-type"), "i64"],
                        v_op,
                        [sym("var"), v_bi],
                        [sym("imm-i"), 8],
                        [sym("imm-i"), 11],
                        [sym("var"), v_iv]
                    ],
                    None,
                    None,
                    None
                )
            ] if al_truthy(is_i64) else ([
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    [
                        [sym("imm-type"), "i32"],
                        v_op,
                        [sym("var"), v_bi],
                        [sym("imm-i"), 4],
                        [sym("imm-i"), 11],
                        [sym("var"), v_tr]
                    ],
                    None,
                    None,
                    None
                )
            ] if al_truthy(is_i32) else [
                xa_air_mk_inst(
                    [[v_tr, "i8"]],
                    "l.trunc",
                    [[sym("imm-type"), "i8"], [sym("var"), v_iv]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    [
                        [sym("imm-type"), "i8"],
                        v_op,
                        [sym("var"), v_bi],
                        [sym("imm-i"), 1],
                        [sym("imm-i"), 11],
                        [sym("var"), v_tr]
                    ],
                    None,
                    None,
                    None
                )
            ]))
        ),
        xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
        ["cold"]
    )
    b8 = xa_air_mk_blk(
        0,
        b_ti,
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term("trap", [[sym("imm-sym"), "int"]], None, None),
        ["cold"]
    )
    if al_truthy(is_i64):
        return cons(head(ib), xa_append_fast(tail(ib), [b3, b6, b8]))
    else:
        b4 = xa_air_mk_blk(
            0,
            b_nv,
            None,
            xa_air_list_to_vec([xa_air_mk_inst([[v_big, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 6]], None, None, None)]),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_big], [sym("blk-ref"), b_rng, None], [sym("blk-ref"), b_ti, None]],
                None,
                None
            ),
            ["cold"]
        )
        b5 = xa_air_mk_blk(
            0,
            b_rg,
            None,
            xa_air_list_to_vec(
                (
                    [
                        xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                        xa_air_mk_inst(
                            [[v_tr, "i32"]],
                            "l.trunc",
                            [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            [[v_sx, "i64"]],
                            "l.sext",
                            [[sym("imm-type"), "i64"], [sym("var"), v_tr]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst([[v_rok, "b1"]], "l.eq", [[sym("var"), v_sx], [sym("var"), v_iv]], None, None, None)
                    ]
                    if al_truthy(is_i32)
                    else [
                        xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                        xa_air_mk_inst(
                            [[v_rok, "b1"]],
                            "l.ule",
                            [[sym("var"), v_iv], [sym("imm-i"), 255]],
                            None,
                            None,
                            None
                        )
                    ]
                )
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_rok], [sym("blk-ref"), b_st, None], [sym("blk-ref"), b_rng, None]],
                None,
                None
            ),
            ["cold"]
        )
        b9 = xa_air_mk_blk(
            0,
            b_rng,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        [[sym("imm-sym"), ("rt_err_i32_rng" if al_truthy(is_i32) else "rt_err_u8_rng")]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term("unreachable", None, None, None),
            ["cold"]
        )
        return cons(head(ib), xa_append_fast(tail(ib), [b3, b4, b5, b6, b8, b9]))

# Build zero-alloc `nogc` blocks for an `fbox` or `u8w` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
# local
def xa_air_ptw_exp_other_blks(m, enm, bid, pfx, fs, jbn, jargs):
    tag = nth(0, m)
    rk = nth(2, m)
    v_op = nth(3, m)
    idx_op = nth(4, m)
    val_op = nth(5, m)
    w = nth(7, m)
    if al_eq(tag, sym("fbox")):
        b_st = xa_air_ptw_nm_p(pfx, "fst", fs)
        v_bi = xa_air_ptw_nm_p(pfx, "fbi", fs)
        v_f32 = xa_air_ptw_nm_p(pfx, "ff32", fs)
        ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_st, pfx, fs)
        bst = xa_air_mk_blk(
            0,
            b_st,
            [[v_bi, "i64", None]],
            xa_air_list_to_vec(
                (
                    [
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            [[sym("imm-type"), "f64"], v_op, [sym("var"), v_bi], [sym("imm-i"), 8], [sym("imm-i"), 11], val_op],
                            None,
                            None,
                            None
                        )
                    ]
                    if al_eq(rk, sym("f64"))
                    else [
                        xa_air_mk_inst([[v_f32, "f32"]], "l.cvt.f32.f64", [val_op], None, None, None),
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            [
                                [sym("imm-type"), "f32"],
                                v_op,
                                [sym("var"), v_bi],
                                [sym("imm-i"), 4],
                                [sym("imm-i"), 11],
                                [sym("var"), v_f32]
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                )
            ),
            xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
            ["cold"]
        )
        return cons(head(ib), xa_append_fast(tail(ib), [bst]))
    else:
        b_i1 = xa_air_ptw_nm_p(pfx, "wi1", fs)
        b_i2 = xa_air_ptw_nm_p(pfx, "wi2", fs)
        b_cv = xa_air_ptw_nm_p(pfx, "wcv", fs)
        b_st = xa_air_ptw_nm_p(pfx, "wst", fs)
        b_oob = xa_air_ptw_nm_p(pfx, "woob", fs)
        b_ti = xa_air_ptw_nm_p(pfx, "wti", fs)
        v_wi = xa_air_ptw_nm_p(pfx, "wwi", fs)
        v_itg = xa_air_ptw_nm_p(pfx, "wit", fs)
        v_iok = xa_air_ptw_nm_p(pfx, "wik", fs)
        v_i = xa_air_ptw_nm_p(pfx, "wi", fs)
        v_n = xa_air_ptw_nm_p(pfx, "wn", fs)
        v_okn = xa_air_ptw_nm_p(pfx, "won", fs)
        v_lim = xa_air_ptw_nm_p(pfx, "wlm", fs)
        v_ic = xa_air_ptw_nm_p(pfx, "wic", fs)
        v_wv = xa_air_ptw_nm_p(pfx, "wwv", fs)
        v_vtg = xa_air_ptw_nm_p(pfx, "wvt", fs)
        v_vok = xa_air_ptw_nm_p(pfx, "wvk", fs)
        v_iv = xa_air_ptw_nm_p(pfx, "wiv", fs)
        b0 = xa_air_mk_blk(
            bid,
            enm,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_wi, "i64"]], "l.val.bits", [idx_op], None, None, None),
                    xa_air_mk_inst([[v_itg, "i64"]], "l.and", [[sym("var"), v_wi], [sym("imm-i"), 7]], None, None, None),
                    xa_air_mk_inst([[v_iok, "b1"]], "l.eq", [[sym("var"), v_itg], [sym("imm-i"), 0]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_iok], [sym("blk-ref"), b_i1, None], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b1 = xa_air_mk_blk(
            0,
            b_i1,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_i, "i64"]], "l.sar", [[sym("var"), v_wi], [sym("imm-i"), 3]], None, None, None),
                    xa_air_mk_inst(
                        [[v_n, "i64"]],
                        "l.load",
                        [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[v_okn, "b1"]],
                        "l.ule",
                        [[sym("imm-i"), al_wrap((w - 1))], [sym("var"), v_n]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_okn], [sym("blk-ref"), b_i2, None], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b2 = xa_air_mk_blk(
            0,
            b_i2,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst(
                        [[v_lim, "i64"]],
                        "l.sub",
                        [[sym("var"), v_n], [sym("imm-i"), al_wrap((w - 1))]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst([[v_ic, "b1"]], "l.ult", [[sym("var"), v_i], [sym("var"), v_lim]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_ic], [sym("blk-ref"), b_cv, None], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b3 = xa_air_mk_blk(
            0,
            b_cv,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_wv, "i64"]], "l.val.bits", [val_op], None, None, None),
                    xa_air_mk_inst([[v_vtg, "i64"]], "l.and", [[sym("var"), v_wv], [sym("imm-i"), 7]], None, None, None),
                    xa_air_mk_inst([[v_vok, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 0]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_vok], [sym("blk-ref"), b_st, None], [sym("blk-ref"), b_ti, None]],
                None,
                None
            ),
            ["cold"]
        )
        b4 = xa_air_mk_blk(
            0,
            b_st,
            None,
            xa_air_list_to_vec(
                cons(
                    xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                    xa_air_ptw_u8w_st_p(w, v_op, v_i, v_iv, pfx, fs)
                )
            ),
            xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
            ["cold"]
        )
        b5 = xa_air_mk_blk(
            0,
            b_oob,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None),
            ["cold"]
        )
        b6 = xa_air_mk_blk(
            0,
            b_ti,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", [[sym("imm-sym"), "int"]], None, None),
            ["cold"]
        )
        return cons(b0, [b1, b2, b3, b4, b5, b6])

# Dispatch cold expansion block construction for any match `m` from `xa-air-ptw-match-cold-at`.
# local
def xa_air_ptw_build_exp_blks(m, enm, bid, pfx, fs, jbn, jargs):
    tag = nth(0, m)
    if (al_eq(tag, sym("i32")) or al_eq(tag, sym("u8")) or al_eq(tag, sym("i64"))):
        return xa_air_ptw_exp_int_blks(m, enm, bid, pfx, fs, jbn, jargs)
    else:
        return xa_air_ptw_exp_other_blks(m, enm, bid, pfx, fs, jbn, jargs)

# Step proven-writable state `st` across one non-matched prefix instruction `ins` inside a cold block (kills on unsafe ops).
# local
def xa_air_ptw_cold_step_st(ins, st):
    op = xa_air_pwf_op(ins)
    args = xa_air_inst_args(ins)
    dst = xa_air_pwf_dst(ins)
    if (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
        v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
        vk = (None if (v is None) else st.get(v))
        if (dst is None):
            return st
        elif (vk is None):
            return xa_air_pwf_kill(st, dst)
        else:
            return map_put(st, dst, vk)
    elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3) and (not (dst is None))):
        va = xa_air_pwf_var(nth(1, args))
        vb = xa_air_pwf_var(nth(2, args))
        mv = (None if ((va is None) or (vb is None)) else xa_air_ptw_meet_val(st.get(va), st.get(vb)))
        if (mv is None):
            return xa_air_pwf_kill(st, dst)
        else:
            return map_put(st, dst, mv)
    elif (al_truthy(xa_air_pwf_safe_inst_p(ins)) or
        al_truthy(xa_air_ptw_ovf_alu_p(op)) or
        (al_equal(op, "call.rt") and
            (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) or
                al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))):
        return xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
    else:
        return {}

# Collect instruction slice `insts[i..n)` into a list.
# local
def xa_air_ptw_inst_slice(insts, i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_ptw_inst_slice(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))

# Find the first expandable cold FBIP setter in `insts[k..n)`: returns `(k m st-at-k)` or nil.
# local
def xa_air_ptw_find_cold_split(insts, k: int, n: int, st, uses, valtbl):
    if ((k >= n) or al_num_eq(al_len(st), 0)):
        return None
    else:
        m = xa_air_ptw_match_cold_at(insts, k, n, st, uses, valtbl)
        if (not (m is None)):
            return [k, m, st]
        else:
            return xa_air_ptw_find_cold_split(insts, al_wrap((k + 1)), n, xa_air_ptw_cold_step_st(xa_air_v_inst_at(insts, k), st), uses, valtbl)

# Strictly tail-recursive cold-block split loop accumulating `(head . extras)` in reverse into `acc`.
# local
def xa_air_ptw_split_cold_loop(blk, b: int, b_st, uses, valtbl, pfx, step: int, acc):
    if ((step >= 64) or
        (b_st is None) or
        al_num_eq(al_len(b_st), 0) or
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) or
        (not (xa_air_blk_params(blk) is None))):
        if (acc is None):
            return None
        else:
            rs = reverse(cons(blk, acc))
            return cons(head(rs), tail(rs))
    else:
        insts = xa_air_blk_insts(blk)
        n = xa_air_v_ninsts(insts)
        hit = xa_air_ptw_find_cold_split(insts, 0, n, b_st, uses, valtbl)
        if (hit is None):
            if (acc is None):
                return None
            else:
                rs = reverse(cons(blk, acc))
                return cons(head(rs), tail(rs))
        else:
            k = nth(0, hit)
            m = nth(1, hit)
            st = nth(2, hit)
            slen = nth(1, m)
            v_op = nth(3, m)
            dst = nth(6, m)
            term = xa_air_blk_term(blk)
            targs = (None if (term is None) else xa_air_term_args(term))
            fs = (str(b) if al_num_eq(step, 0) else (str(b) + ("_" + str(step))))
            sole_jump = (
                al_bool(al_num_eq(k, 0)) and
                (
                    al_bool(al_num_eq(slen, n)) and
                    (
                        al_bool((not (term is None))) and
                        (
                            al_equal(str(xa_air_term_op(term)), "jump") and
                            (
                                pairp(targs) and
                                (
                                    al_bool((tail(targs) is None)) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
                                        al_bool(al_num_eq(xa_air_ipa_get_cnt(uses, dst), xa_air_ptw_count_var_ops(xa_air_v_op_arg2(head(targs)), dst, 0)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(sole_jump):
                jbn = xa_air_v_op_arg1(head(targs))
                jargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(head(targs)), map_put({}, dst, v_op), None)
                er = xa_air_ptw_build_exp_blks(m, xa_air_blk_name(blk), (b if (acc is None) else 0), pfx, fs, jbn, jargs)
                if (acc is None):
                    return er
                else:
                    rs = xa_append_fast(reverse(acc), cons(head(er), tail(er)))
                    return cons(head(rs), tail(rs))
            else:
                ct_nm = xa_air_ptw_nm_p(pfx, "ct", fs)
                copy_i = xa_air_mk_inst(
                    [[dst, "val"]],
                    "h.refine",
                    [v_op, [sym("imm-fact"), ["kind", xa_air_ptw_kind_str(nth(2, m))]]],
                    None,
                    None,
                    None
                )
                ct_ins = xa_air_list_to_vec(cons(copy_i, xa_air_ptw_inst_slice(insts, al_wrap((k + slen)), n, None)))
                ct_blk = xa_air_mk_blk(0, ct_nm, None, ct_ins, term, ["cold"])
                vnm = xa_air_pwf_var(v_op)
                st1 = map_put(st, dst, st.get(vnm))
                if al_num_eq(k, 0):
                    er = xa_air_ptw_build_exp_blks(m, xa_air_blk_name(blk), (b if (acc is None) else 0), pfx, fs, ct_nm, None)
                    return xa_air_ptw_split_cold_loop(ct_blk, b, st1, uses, valtbl, pfx, al_wrap((step + 1)), xa_rev_prepend(cons(head(er), tail(er)), acc))
                else:
                    en_nm = xa_air_ptw_nm_p(pfx, "en", fs)
                    hd_blk = xa_air_mk_blk(
                        (b if (acc is None) else 0),
                        xa_air_blk_name(blk),
                        None,
                        xa_air_list_to_vec(xa_air_ptw_inst_slice(insts, 0, k, None)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), en_nm, None]], None, None),
                        xa_air_blk_attrs(blk)
                    )
                    er = xa_air_ptw_build_exp_blks(m, en_nm, 0, pfx, fs, ct_nm, None)
                    return xa_air_ptw_split_cold_loop(ct_blk, b, st1, uses, valtbl, pfx, al_wrap((step + 1)), xa_rev_prepend(cons(hd_blk, cons(head(er), tail(er))), acc))

# Generalized cold FBIP block splitter/expander: handles 1-inst, 4-inst fbox, prefix-sunk, and cfg-dce-merged
# cold blocks (up to 16 splits/block), returning `(head-blk . extra-blks)` or nil when no expansion applies.
def xa_air_ptw_split_cold_blk(blk, b: int, b_st, uses, valtbl, pfx, step: int):
    return xa_air_ptw_split_cold_loop(blk, b, b_st, uses, valtbl, pfx, step, None)

# Expand all proven cold FBIP blocks across `blocks[b..nb)` using `xa-air-ptw-split-cold-blk`.
def xa_air_ptw_inline_cold_blks_ex(blocks, b: int, nb: int, name_st, uses, valtbl, pfx, acc, extra):
    if (b >= nb):
        return xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    else:
        blk = al_vec_ref(blocks, b)
        b_st = name_st.get(xa_air_blk_name(blk))
        er = xa_air_ptw_split_cold_blk(blk, b, b_st, uses, valtbl, pfx, 0)
        if (er is None):
            return xa_air_ptw_inline_cold_blks_ex(blocks, al_wrap((b + 1)), nb, name_st, uses, valtbl, pfx, cons(blk, acc), extra)
        else:
            return xa_air_ptw_inline_cold_blks_ex(blocks, al_wrap((b + 1)), nb, name_st, uses, valtbl, pfx, cons(head(er), acc), xa_append_fast(extra, tail(er)))

# Compute block-name -> entry-state map from converged `exits`, `preds`, `est`, and `deadf`.
def xa_air_ptw_name_entries(blocks, i: int, nb: int, preds, exits, est, deadf, acc):
    if (i >= nb):
        return acc
    elif (i in deadf):
        return xa_air_ptw_name_entries(blocks, al_wrap((i + 1)), nb, preds, exits, est, deadf, acc)
    else:
        blk = al_vec_ref(blocks, i)
        es = preds.get(i)
        bps = xa_air_blk_params(blk)
        st0 = (est if (al_num_eq(i, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, est, {}, None, True, deadf)) if al_num_eq(i, 0) else (
            lambda jr:
                xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, True, deadf))))
        return xa_air_ptw_name_entries(blocks, al_wrap((i + 1)), nb, preds, exits, est, deadf, (map_put(acc, xa_air_blk_name(blk), st0) if (al_len(st0) > 0) else acc))

# Scan one reachable body block `insts[i..n)` for `lv-wdisp` safety, allowing expandable cold FBIP setters.
# local
def xa_air_opt_loop_wf_scan_insts(insts, i: int, n: int, cold_p, uses, valtbl, exp_calls, exp_reqs, has_exp):
    if (i >= n):
        return [True, exp_calls, exp_reqs, has_exp]
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        if al_truthy(xa_air_pwf_safe_inst_p(ins)):
            return xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, exp_calls, exp_reqs, has_exp)
        elif (al_equal(op, "call.rt") and
            (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) or
                al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args))))):
            return xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, exp_calls, exp_reqs, has_exp)
        elif al_truthy(cold_p):
            fb = xa_air_ptw_match_fbox_at(insts, i, n, uses)
            if ((not (fb is None)) and (not (xa_air_pwf_var(nth(1, fb)) is None))):
                return xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 4)), n, cold_p, uses, valtbl, map_put(exp_calls, nth(4, fb), nth(1, fb)), cons(cons(xa_air_pwf_var(nth(1, fb)), nth(0, fb)), exp_reqs), True)
            else:
                f1 = xa_air_ptw_match_fbip1_at(insts, i, valtbl)
                if ((not (f1 is None)) and (not (xa_air_pwf_var(nth(2, f1)) is None))):
                    return xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, map_put(exp_calls, nth(5, f1), nth(2, f1)), cons(cons(xa_air_pwf_var(nth(2, f1)), nth(1, f1)), exp_reqs), True)
                else:
                    return sym("no")
        else:
            return sym("no")

# True when terminator `term` is safe inside a writable-versioned loop body.
# local
def xa_air_opt_loop_wf_term_ok_p(term):
    top = ("" if (term is None) else str(xa_air_term_op(term)))
    return (
        al_equal(top, "jump") or
        (
            al_equal(top, "br") or
            (
                al_equal(top, "switch") or
                (
                    al_equal(top, "ret") or
                    (al_equal(top, "trap") or (al_equal(top, "unreachable") or al_equal(top, "tailcall")))
                )
            )
        )
    )

# Scan all reachable body blocks `ids` for `lv-wdisp` safety + expandable cold FBIP blocks; returns `(exp-blks exp-calls exp-reqs)` or `'no`.
def xa_air_opt_loop_wf_scan_rs(ids, blocks, uses, valtbl, exp_blks, exp_calls, exp_reqs):
    if (ids is None):
        return [exp_blks, exp_calls, exp_reqs]
    else:
        b = head(ids)
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        cold_p = (
            al_bool((xa_air_blk_params(blk) is None))
            if al_truthy(xa_air_v_has_attr_p(at, "cold"))
            else None
        )
        if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (not al_truthy(xa_air_opt_loop_wf_term_ok_p(xa_air_blk_term(blk))))):
            return sym("no")
        else:
            insts = xa_air_blk_insts(blk)
            r = xa_air_opt_loop_wf_scan_insts(insts, 0, al_len(insts), cold_p, uses, valtbl, exp_calls, exp_reqs, None)
            if al_eq(r, sym("no")):
                return sym("no")
            else:
                return xa_air_opt_loop_wf_scan_rs(tail(ids), blocks, uses, valtbl, (map_put(exp_blks, b, True) if al_truthy(nth(3, r)) else exp_blks), nth(1, r), nth(2, r))

# O(N) memoized identity worklist resolving `ws` to one common length-stable header param `hp`, stepping through `exp-calls`.
# local
def xa_air_opt_loop_ident_ex_wl(ws, lp, fx, rs, exp_calls, seen, hp, n: int):
    if (ws is None):
        return hp
    elif ((n > 256) or (not al_truthy(xa_air_opt_licm_var_p(head(ws))))):
        return None
    else:
        vn = nth(1, head(ws))
        if (vn in seen):
            return xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, hp, n)
        else:
            site = xa_air_opt_licm_site(vn, fx[2], fx[0])
            b = (nth(0, site) if pairp(site) else None)
            ins = (nth(1, site) if pairp(site) else None)
            if (b is None):
                return None
            elif (not (ins is None)):
                op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
                args = xa_air_inst_args(ins)
                ec = exp_calls.get(vn)
                if (not (ec is None)):
                    return xa_air_opt_loop_ident_ex_wl(cons(ec, tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, True), hp, al_wrap((n + 1)))
                elif ((al_equal(op, "l.copy") or al_equal(op, "h.refine")) and pairp(args)):
                    return xa_air_opt_loop_ident_ex_wl(cons(head(args), tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, True), hp, al_wrap((n + 1)))
                elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3)):
                    return xa_air_opt_loop_ident_ex_wl(cons(nth(1, args), cons(nth(2, args), tail(ws))), lp, fx, rs, exp_calls, map_put(seen, vn, True), hp, al_wrap((n + 1)))
                else:
                    return None
            elif al_num_eq(b, lp[0]):
                if (not (hp is None)):
                    if al_equal(hp, vn):
                        return xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, hp, n)
                    else:
                        return None
                elif al_truthy(xa_air_opt_loop_lenstable_p(vn, lp, fx)):
                    return xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, vn, n)
                else:
                    return None
            elif (not (b in lp[1])):
                return None
            else:
                blk = al_vec_ref(fx[0], b)
                as_ = xa_air_opt_loop_in_args(
                    xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0),
                    xa_air_opt_licm_body_order(fx[3].get(b), rs, None),
                    fx[0],
                    xa_air_blk_name(blk),
                    None
                )
                if (al_eq(as_, sym("no")) or (as_ is None)):
                    return None
                else:
                    return xa_air_opt_loop_ident_ex_wl(xa_append_fast(as_, tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, True), hp, al_wrap((n + 1)))

# Resolve every `(vnm . rk)` in `reqs` (setter sites + cold FBIP blocks) to length-stable `hps` (<= 4) with exact kind facts.
def xa_air_opt_loop_wf_hps_ex(reqs, lp, fx, rs, exp_calls, acc, kmap):
    if (reqs is None):
        if (acc is None):
            return sym("no")
        else:
            return cons(acc, kmap)
    else:
        req = head(reqs)
        vnm = head(req)
        rk = tail(req)
        kstr = xa_air_ptw_kind_str(rk)
        hp = (
            None
            if (kstr is None)
            else xa_air_opt_loop_ident_ex_wl([[sym("var"), vnm]], lp, fx, rs, exp_calls, {}, None, 0)
        )
        k = (
            -1
            if (hp is None)
            else xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), hp, 0)
        )
        la = (None if (k < 0) else nth(k, lp[6]))
        la_ok = (
            (
                al_equal((
                    hp
                    if al_equal(nth(1, la), hp)
                    else xa_air_opt_loop_ident_ex_wl([la], lp, fx, rs, exp_calls, {}, None, 0)
                ), hp)
                if al_truthy(xa_air_opt_licm_var_p(la))
                else None
            )
            if (not (hp is None))
            else None
        )
        kind_ok = (
            xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(hp, fx[2]), kstr)
            if al_truthy(la_ok)
            else None
        )
        old_k = (kmap.get(hp) if al_truthy(kind_ok) else None)
        if ((not al_truthy(kind_ok)) or ((not (old_k is None)) and (not al_eq(old_k, rk)))):
            return sym("no")
        elif (not (old_k is None)):
            return xa_air_opt_loop_wf_hps_ex(tail(reqs), lp, fx, rs, exp_calls, acc, kmap)
        elif (al_len(kmap) >= 4):
            return sym("no")
        else:
            return xa_air_opt_loop_wf_hps_ex(tail(reqs), lp, fx, rs, exp_calls, cons(hp, acc), map_put(kmap, hp, rk))

# Collect `(v . kind)` requirements from setter sites `sites` onto `acc`.
def xa_air_opt_loop_wf_site_reqs(sites, acc):
    if (sites is None):
        return acc
    else:
        return xa_air_opt_loop_wf_site_reqs(tail(sites), cons(cons(nth(4, head(sites)), nth(5, head(sites))), acc))

# True when no key in map `m` starts with `pfx`.
# local
def xa_air_opt_loop_pfx_free_m(m, pfx):
    return xa_air_opt_bw_pfx_free_m(m, pfx)

# Pick a fresh `"lvw<k>_"` prefix absent from `blkidx`, `valtbl`, and `taken`.
# local
def xa_air_opt_loop_lvw_pfx(k: int, blkidx, valtbl, taken):
    p = ("lvw" + (str(k) + "_"))
    if (al_truthy(xa_air_opt_loop_pfx_free_m(blkidx, p)) and
        al_truthy(xa_air_opt_loop_pfx_free_m(valtbl, p)) and
        al_truthy(xa_air_opt_loop_pfx_free_m(taken, p))):
        return p
    else:
        return xa_air_opt_loop_lvw_pfx(al_wrap((k + 1)), blkidx, valtbl, taken)

# Build cloned `c-bst` (`cloned_v -> (rk . hp)`) from `exp-reqs`, `vmap`, and `kmap`.
# local
def xa_air_opt_loop_wf_clone_st(exp_reqs, vmap, lp, fx, rs, exp_calls, kmap, acc):
    if (exp_reqs is None):
        return acc
    else:
        req = head(exp_reqs)
        ov = head(req)
        rk = tail(req)
        hp = xa_air_opt_loop_ident_ex_wl([[sym("var"), ov]], lp, fx, rs, exp_calls, {}, None, 0)
        cv0 = vmap.get(ov)
        cv = (ov if (cv0 is None) else xa_air_pwf_var(cv0))
        return xa_air_opt_loop_wf_clone_st(tail(exp_reqs), vmap, lp, fx, rs, exp_calls, kmap, (
            map_put(acc, cv, cons(rk, hp))
            if (stringp(cv) and (not (hp is None)) and al_eq(kmap.get(hp), rk))
            else acc
        ))

# Copy `"fix"` facts across `vmap` into cloned `valtbl` so `rt_fbip_i64_vec_set` expansion sees cloned `fix` vars.
# local
def xa_air_opt_loop_wf_clone_vt(ks, vmap, vt0, acc):
    if (ks is None):
        return acc
    else:
        ov = head(ks)
        cv0 = vmap.get(ov)
        cv = (None if (cv0 is None) else xa_air_pwf_var(cv0))
        ent = vt0.get(ov)
        return xa_air_opt_loop_wf_clone_vt(tail(ks), vmap, vt0, (map_put(acc, cv, ent) if (stringp(cv) and pairp(ent)) else acc))

# True when any instruction in `blks` still calls an `rt_fbip_*_vec_set` routine (fail-closed expansion check).
# local
def xa_air_opt_loop_has_fbip_blks_p(blks):
    if (blks is None):
        return None
    else:
        ins = xa_air_blk_insts(head(blks))
        n = al_len(ins)
        if al_truthy(xa_air_opt_loop_has_fbip_insts_p(ins, 0, n)):
            return True
        else:
            return xa_air_opt_loop_has_fbip_blks_p(tail(blks))

# True when any instruction in `ins[i..n)` calls an `rt_fbip_*_vec_set` runtime routine.
# local
def xa_air_opt_loop_has_fbip_insts_p(ins, i: int, n: int):
    if (i >= n):
        return None
    else:
        in0 = al_vec_ref(ins, i)
        if (al_equal(xa_air_pwf_op(in0), "call.rt") and
            al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(in0))))):
            return True
        else:
            return xa_air_opt_loop_has_fbip_insts_p(ins, al_wrap((i + 1)), n)

# Walk cloned blocks `cblks`, expanding every block in `cm` via `xa-air-ptw-split-cold-blk` (fails closed -> `'fail`).
# local
def xa_air_opt_loop_wf_exp_walk(cblks, cm, c_bst, uses, vt, pfx, bid: int, acc, extra):
    if (cblks is None):
        return xa_append_fast(reverse(acc), extra)
    else:
        blk = head(cblks)
        bn = xa_air_blk_name(blk)
        if (not (bn in cm)):
            return xa_air_opt_loop_wf_exp_walk(tail(cblks), cm, c_bst, uses, vt, pfx, al_wrap((bid + 1)), cons(blk, acc), extra)
        else:
            er = xa_air_ptw_split_cold_blk(blk, bid, c_bst, uses, vt, pfx, 0)
            if ((er is None) or al_truthy(xa_air_opt_loop_has_fbip_blks_p(cons(head(er), tail(er))))):
                return sym("fail")
            else:
                return xa_air_opt_loop_wf_exp_walk(tail(cblks), cm, c_bst, uses, vt, pfx, al_wrap((bid + 1)), cons(head(er), acc), xa_append_fast(extra, tail(er)))

# Map original block ids `ids` through `blocks` and `bmap` into a set of cloned block names.
# local
def xa_air_opt_loop_wf_clone_bset(ids, blocks, bmap, acc):
    if (ids is None):
        return acc
    else:
        cn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, head(ids))))
        return xa_air_opt_loop_wf_clone_bset(tail(ids), blocks, bmap, (acc if (cn is None) else map_put(acc, cn, True)))

# Expand reachable cold FBIP blocks in fast-clone `cblks` under writable plan `wf`; returns expanded `cblks` or `'fail`.
def xa_air_opt_loop_wf_expand_clone(cblks, wf, lp, fx, blocks, bmap, vmap, taken):
    exp_blks = nth(4, wf)
    if ((exp_blks is None) or al_num_eq(al_len(exp_blks), 0)):
        return cblks
    else:
        cv = xa_air_list_to_vec(cblks)
        uses = xa_air_pwf_uses(cv, 0, al_len(cv), {})
        vt = xa_air_opt_loop_wf_clone_vt(map_keys(vmap), vmap, fx[2], fx[2])
        c_bst = xa_air_opt_loop_wf_clone_st(nth(7, wf), vmap, lp, fx, nth(8, wf), nth(5, wf), nth(6, wf), {})
        cm = xa_air_opt_loop_wf_clone_bset(map_keys(exp_blks), blocks, bmap, {})
        pfx = xa_air_opt_loop_lvw_pfx(0, fx[1], fx[2], taken)
        return xa_air_opt_loop_wf_exp_walk(cblks, cm, c_bst, uses, vt, pfx, 0, None, None)

# True when `fn` is already a whole-function zero-alloc leaf PTW candidate (PTW hoists writability at function entry
# without duplicating the loop inside the wrapper or blocking `uiv_` induction-variable descaling).
# local
def xa_air_opt_loop_wbce_ptw_insts_p(insts, i: int, n: int, cold_p, uses):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_air_pwf_safe_inst_p(ins)) or al_truthy(xa_air_ptw_ovf_alu_p(op))):
            return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 1)), n, cold_p, uses)
        elif (al_equal(op, "call.rt") and
            al_truthy((
                lambda rtn:
                    al_or(
                        xa_air_ptw_trap_rt_p(rtn),
                        lambda: al_or(xa_air_ptw_fbip_rt_p(rtn), lambda: xa_air_ptw_ro_rt_p(rtn))
                    )
            )(xa_air_v_callee_name(args)))):
            return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 1)), n, cold_p, uses)
        elif (al_truthy(cold_p) and (not (xa_air_ptw_match_fbox_at(insts, i, n, uses) is None))):
            return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 4)), n, cold_p, uses)
        else:
            return None

# True when every block in `blocks[b..nb)` is a safe zero-alloc leaf block for whole-function PTW hoisting.
# local
def xa_air_opt_loop_wbce_ptw_blks_p(blocks, b: int, nb: int, uses):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        cold_p = (
            al_bool((xa_air_blk_params(blk) is None))
            if al_truthy(xa_air_v_has_attr_p(at, "cold"))
            else None
        )
        if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (not (al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch") or
                al_equal(top, "ret") or
                al_equal(top, "trap") or
                al_equal(top, "unreachable")))):
            return None
        else:
            ins = xa_air_blk_insts(blk)
            if al_truthy(xa_air_opt_loop_wbce_ptw_insts_p(ins, 0, al_len(ins), cold_p, uses)):
                return xa_air_opt_loop_wbce_ptw_blks_p(blocks, al_wrap((b + 1)), nb, uses)
            else:
                return None

# Skip pre-PTW `'wbce` loop duplication when `fn` is already a self-contained zero-alloc leaf PTW candidate.
def xa_air_opt_loop_wbce_skip_ptw_p(fn):
    nm = xa_air_fn_name(fn)
    nl = al_len(nm)
    at = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_air_opt_loop_wbce_ptw_blks_p(blocks, 0, nb, xa_air_pwf_uses(blocks, 0, nb, {}))
                                                if (not (xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 8, None) is None))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn)))))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn)))))
                                        else None
                                    )
                                    if (not ((nl >= 5) and al_truthy(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))
                                    else None
                                )
                                if (not al_truthy(xa_air_ptw_forbid_attr_p(fn)))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "entry")))
                else None
            )
            if al_truthy(xa_air_v_has_attr_p(at, "loop-opt"))
            else None
        )
        if (nb >= 2)
        else None
    )

# IV-free writable-only loop versioning (`'wbce`) for non-counted/indirect loops: hoists `sandbox != 2`,
# `rt_w1d_vec_writable`, and pairwise disjointness into one `lv-wdisp` block and expands cold FBIP blocks in the clone.
def xa_air_opt_loop_wbce(fn, fx, lp):
    wf = xa_air_opt_loop_wf_plan(fx, lp, None, None, None)
    if (wf is None):
        return None
    else:
        blocks = fx[0]
        rg = xa_air_opt_loop_region(lp, fx)
        defs = xa_air_opt_loop_defs(tail(rg), blocks, {})
        us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, al_len(blocks), head(rg), defs, {}))
        lc = (cons({}, {}) if (us is None) else xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, {}))
        if al_eq(lc, sym("no")):
            return None
        else:
            dk = xa_air_opt_loop_disp(lp, fx, tail(lc))
            wc = xa_air_opt_loop_wf_conds(wf, dk[2], xa_air_opt_loop_ms(dk[3]), None, fx)
            ok = (None if (wc is None) else xa_air_opt_loop_all(head(wc), tail(wc), fx))
            if (ok is None):
                return None
            else:
                ms = tail(ok)
                cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(tail(rg), head(lc), blocks, None), fx, "_lf", ms[1])
                bmap = cl[1]
                hn = lp[5]
                fh = bmap.get(hn)
                cb1 = xa_air_opt_loop_wf_force(nth(0, wf), cl[0], blocks, bmap, nth(3, wf))
                cb2 = xa_air_opt_loop_wf_expand_clone(cb1, wf, lp, fx, blocks, bmap, cl[2], cl[3])
                if al_eq(cb2, sym("fail")):
                    return None
                else:
                    cb3 = xa_air_opt_loop_mark_fh(cb2, fh)
                    dps = xa_air_sroa_param_vars(dk[1], None)
                    d1 = xa_air_mk_blk(
                        -1,
                        dk[0],
                        dk[1],
                        xa_air_list_to_vec(reverse(ms[0])),
                        xa_air_mk_term("br", [head(ok), [sym("blk-ref"), fh, dps], [sym("blk-ref"), hn, dps]], None, None),
                        ["lv-wdisp"]
                    )
                    return cons(xa_air_opt_loop_assemble(fn, fx, lp, head(lc), cons(d1, cb3), dk[0]), [hn, fh])

# True when any block in `blocks[b..nb)` has a `"handler"` attribute.
# local
def xa_air_ptw_root_has_handler_p(blocks, b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return True
    else:
        return xa_air_ptw_root_has_handler_p(blocks, al_wrap((b + 1)), nb)

# True when any instruction or tailcall in `blocks[b..nb)` directly calls a function in `twins`.
# local
def xa_air_ptw_root_has_twin_call_p(blocks, b: int, nb: int, twins):
    if ((b >= nb) or al_num_eq(al_len(twins), 0)):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        ins = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        ta = (None if (tm is None) else xa_air_term_args(tm))
        tc_hit = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "tailcall") and
                (
                    pairp(ta) and
                    (
                        al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) and
                        al_bool((str(xa_air_v_op_arg1(head(ta))) in twins))
                    )
                )
            )
        )
        if (al_truthy(tc_hit) or
            al_truthy(xa_air_ptw_root_insts_twin_p(ins, 0, xa_air_v_ninsts(ins), twins))):
            return True
        else:
            return xa_air_ptw_root_has_twin_call_p(blocks, al_wrap((b + 1)), nb, twins)

# True when any direct `call` in `insts[i..n)` targets a function present in `twins`.
# local
def xa_air_ptw_root_insts_twin_p(insts, i: int, n: int, twins):
    if (i >= n):
        return None
    else:
        in0 = xa_air_v_inst_at(insts, i)
        as_ = xa_air_inst_args(in0)
        if (al_equal(xa_air_pwf_op(in0), "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            (str(xa_air_v_op_arg1(head(as_))) in twins)):
            return True
        else:
            return xa_air_ptw_root_insts_twin_p(insts, al_wrap((i + 1)), n, twins)

# Discovery-only kill-on-unsafe transfer for root PTW candidates (`env = (twins ro-fns retp ext-tc)`).
# local
def xa_air_ptw_root_prov_insts(insts, i: int, n: int, cold_ok, st, env, uses, valtbl):
    if ((i >= n) or al_num_eq(al_len(st), 0)):
        return st
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        twins = nth(0, env)
        ro_fns = nth(1, env)
        retp = nth(2, env)
        ext_tc = nth(3, env)
        fb = (xa_air_ptw_match_fbox_at(insts, i, n, uses) if (al_truthy(cold_ok) and (i < 64)) else None)
        if (not (fb is None)):
            v = xa_air_pwf_var(nth(1, fb))
            ve = (None if (v is None) else st.get(v))
            if (not (ve is None)):
                return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 4)), n, cold_ok, map_put(st, nth(4, fb), ve), env, uses, valtbl)
            else:
                return {}
        elif (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
            v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
            vk = (None if (v is None) else st.get(v))
            return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (vk is None) else map_put(st, dst, vk))), env, uses, valtbl)
        elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3) and (not (dst is None))):
            va = xa_air_pwf_var(nth(1, args))
            vb = xa_air_pwf_var(nth(2, args))
            mv = (None if ((va is None) or (vb is None)) else xa_air_ptw_meet_val(st.get(va), st.get(vb)))
            return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, (xa_air_pwf_kill(st, dst) if (mv is None) else map_put(st, dst, mv)), env, uses, valtbl)
        elif (al_equal(op, "call.rt") and al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))):
            v = (xa_air_pwf_var(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
            ve = (None if (v is None) else st.get(v))
            exp_ok = (
                al_bool((not (xa_air_ptw_match_fbip1_at(insts, i, valtbl) is None)))
                if al_truthy(cold_ok)
                else None
            )
            if (ve is None):
                return {}
            else:
                return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, exp_ok, (st if (dst is None) else map_put(st, dst, ve)), env, uses, valtbl)
        elif (al_truthy(xa_air_pwf_safe_inst_p(ins)) or
            al_truthy(xa_air_ptw_ovf_alu_p(op)) or
            (al_equal(op, "call.rt") and
                (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) or
                    al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))):
            return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl)
        elif (al_equal(op, "call") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))):
            cn = str(xa_air_v_op_arg1(head(args)))
            cr = twins.get(cn)
            if ((not (cr is None)) and (cn in ext_tc)):
                return {}
            elif (not (cr is None)):
                rk = retp.get(cn)
                cpl = cr[1]
                c0 = (
                    nth(head(head(cpl)), tail(args))
                    if ((not (rk is None)) and pairp(cpl) and (tail(cpl) is None))
                    else None
                )
                cv = (None if (c0 is None) else xa_air_pwf_var(c0))
                ve = (None if (cv is None) else st.get(cv))
                st1 = (st if (dst is None) else (map_put(st, dst, ve) if (not (ve is None)) else xa_air_pwf_kill(st, dst)))
                return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, None, st1, env, uses, valtbl)
            elif (cn in ro_fns):
                return xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, None, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl)
            else:
                return {}
        else:
            return {}

# Single RPO provenance discovery pass for root PTW candidates.
# local
def xa_air_ptw_root_prov_pass(rpo, blocks, preds, exits, est, env, uses, valtbl):
    if (rpo is None):
        return exits
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        es = preds.get(b)
        bps = xa_air_blk_params(blk)
        cold_p = (
            al_bool((bps is None))
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
            else None
        )
        st0 = (est if (al_num_eq(b, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, est, {}, None, None, {})) if al_num_eq(b, 0) else (
            lambda jr:
                xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, None, {}))))
        insts = xa_air_blk_insts(blk)
        st1 = xa_air_ptw_root_prov_insts(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl)
        return xa_air_ptw_root_prov_pass(tail(rpo), blocks, preds, map_put(exits, b, st1), est, env, uses, valtbl)

# Collect `kmap` demands from direct twin calls/tailcalls across `blocks[b..nb)` using flattened `prov-m`.
# local
def xa_air_ptw_root_call_kmap(blocks, b: int, nb: int, twins, prov_m, kmap):
    if ((b >= nb) or al_eq(kmap, sym("conflict"))):
        return kmap
    else:
        blk = al_vec_ref(blocks, b)
        ins = xa_air_blk_insts(blk)
        km1 = xa_air_ptw_root_inst_kmap(ins, 0, xa_air_v_ninsts(ins), twins, prov_m, kmap)
        tm = xa_air_blk_term(blk)
        ta = (None if (tm is None) else xa_air_term_args(tm))
        km2 = (
            (
                lambda cr:
                    (km1 if (cr is None) else xa_air_ptw_prop_merge_args(cr[1], tail(ta), cr[3], prov_m, km1))
            )(twins.get(str(xa_air_v_op_arg1(head(ta)))))
            if ((not al_eq(km1, sym("conflict"))) and
                (not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "tailcall") and
                pairp(ta) and
                al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof"))))
            else km1
        )
        return xa_air_ptw_root_call_kmap(blocks, al_wrap((b + 1)), nb, twins, prov_m, km2)

# Accumulate `kmap` demands from direct `twins` calls across `insts[i..n)`.
# local
def xa_air_ptw_root_inst_kmap(insts, i: int, n: int, twins, prov_m, kmap):
    if ((i >= n) or al_eq(kmap, sym("conflict"))):
        return kmap
    else:
        ins = xa_air_v_inst_at(insts, i)
        args = xa_air_inst_args(ins)
        cr = (
            twins.get(str(xa_air_v_op_arg1(head(args))))
            if (al_equal(xa_air_pwf_op(ins), "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof"))))
            else None
        )
        km1 = (kmap if (cr is None) else xa_air_ptw_prop_merge_args(cr[1], tail(args), cr[3], prov_m, kmap))
        return xa_air_ptw_root_inst_kmap(insts, al_wrap((i + 1)), n, twins, prov_m, km1)

# Strict kill-on-unsafe instruction transfer for root PTW verification and call-site retargeting.
# `cold-ok` stays true only while every earlier op in the cold block is accepted by `xa-air-ptw-cold-step-st`/expander;
# non-tail calls to `ext-tc` twins retarget the call itself but kill `st1` to `(map)` on return.
# local
def xa_air_ptw_root_xfer(insts, i: int, n: int, cold_ok, st, env, uses, valtbl, rw_p, nrt: int, acc):
    if (i >= n):
        return cons(st, cons(nrt, acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        twins = nth(0, env)
        ro_fns = nth(1, env)
        retp = nth(2, env)
        ext_tc = nth(3, env)
        fb = (
            xa_air_ptw_match_fbox_at(insts, i, n, uses)
            if (al_truthy(cold_ok) and (i < 64) and (al_len(st) > 0))
            else None
        )
        if ((not (fb is None)) and
            al_truthy((
                lambda v:
                    (al_bool((not (v is None))) and al_eq(xa_air_ptw_vk(st.get(v)), nth(0, fb)))
            )(xa_air_pwf_var(nth(1, fb))))):
            v = xa_air_pwf_var(nth(1, fb))
            ve = st.get(v)
            acc1 = (
                cons(
                    xa_air_v_inst_at(insts, al_wrap((i + 3))),
                    cons(
                        xa_air_v_inst_at(insts, al_wrap((i + 2))),
                        cons(xa_air_v_inst_at(insts, al_wrap((i + 1))), cons(ins, acc))
                    )
                )
                if al_truthy(rw_p)
                else acc
            )
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 4)), n, cold_ok, map_put(st, nth(4, fb), ve), env, uses, valtbl, rw_p, nrt, acc1)
        elif (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
            v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
            vk = (None if (v is None) else st.get(v))
            st1 = (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (vk is None) else map_put(st, dst, vk)))
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, st1, env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
        elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3) and (not (dst is None))):
            va = xa_air_pwf_var(nth(1, args))
            vb = xa_air_pwf_var(nth(2, args))
            mv = (None if ((va is None) or (vb is None)) else xa_air_ptw_meet_val(st.get(va), st.get(vb)))
            st1 = (xa_air_pwf_kill(st, dst) if (mv is None) else map_put(st, dst, mv))
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, st1, env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
        elif (al_equal(op, "call.rt") and al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))):
            fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
            v = (xa_air_pwf_var(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
            ve = (None if (v is None) else st.get(v))
            ok = (al_bool((not (v is None))) and al_eq(xa_air_ptw_vk(ve), fk))
            exp_ok = (
                (
                    al_bool((not (xa_air_ptw_match_fbip1_at(insts, i, valtbl) is None)))
                    if al_truthy(ok)
                    else None
                )
                if al_truthy(cold_ok)
                else None
            )
            st1 = ((st if (dst is None) else map_put(st, dst, ve)) if al_truthy(ok) else {})
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, exp_ok, st1, env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
        elif (al_truthy(xa_air_pwf_safe_inst_p(ins)) or
            al_truthy(xa_air_ptw_ovf_alu_p(op)) or
            (al_equal(op, "call.rt") and
                (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) or
                    al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))):
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
        elif (al_equal(op, "call") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))):
            cn = str(xa_air_v_op_arg1(head(args)))
            cr = twins.get(cn)
            ok = (xa_air_ptw_call_args_ok_p(cr[1], tail(args), st, cr[3]) if (not (cr is None)) else None)
            if al_truthy(ok):
                rk = retp.get(cn)
                st1 = ({} if (cn in ext_tc) else (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (rk is None) else map_put(st, dst, cons(rk, None)))))
                nins = (
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        xa_air_inst_op(ins),
                        cons([sym("imm-sym"), (cn + "__pwf")], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                    if al_truthy(rw_p)
                    else ins
                )
                return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, st1, env, uses, valtbl, rw_p, al_wrap((nrt + 1)), (cons(nins, acc) if al_truthy(rw_p) else acc))
            elif (cn in ro_fns):
                return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
            else:
                return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, {}, env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))
        else:
            return xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, {}, env, uses, valtbl, rw_p, nrt, (cons(ins, acc) if al_truthy(rw_p) else acc))

# Single RPO pass for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)`.
# local
def xa_air_ptw_root_vpass(rpo, blocks, preds, exits, est, strict_p, env, uses, valtbl, nrt: int):
    if (rpo is None):
        return cons(exits, nrt)
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        es = preds.get(b)
        bps = xa_air_blk_params(blk)
        cold_p = (
            al_bool((bps is None))
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
            else None
        )
        st0 = (est if (al_num_eq(b, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, est, {}, None, strict_p, {})) if al_num_eq(b, 0) else (
            lambda jr:
                xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, strict_p, {}))))
        insts = xa_air_blk_insts(blk)
        xr = xa_air_ptw_root_xfer(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl, None, 0, None)
        st1 = head(xr)
        nrt1 = al_wrap((nrt + head(tail(xr))))
        twins = nth(0, env)
        tm = xa_air_blk_term(blk)
        ta = (None if (tm is None) else xa_air_term_args(tm))
        tc_ok = (
            (
                (
                    (
                        (
                            (
                                lambda cr:
                                    (xa_air_ptw_call_args_ok_p(cr[1], tail(ta), st1, cr[3]) if (not (cr is None)) else None)
                            )(twins.get(str(xa_air_v_op_arg1(head(ta)))))
                            if (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof")))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym"))
                        else None
                    )
                    if pairp(ta)
                    else None
                )
                if al_equal(str(xa_air_term_op(tm)), "tailcall")
                else None
            )
            if (not (tm is None))
            else None
        )
        return xa_air_ptw_root_vpass(tail(rpo), blocks, preds, map_put(exits, b, st1), est, strict_p, env, uses, valtbl, (al_wrap((nrt1 + 1)) if al_truthy(tc_ok) else nrt1))

# Bounded fixpoint for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)` or nil.
# local
def xa_air_ptw_root_vfp(rpo, blocks, preds, est, exits, prev, env, uses, valtbl, rounds: int):
    if (rounds <= 0):
        return None
    else:
        pr = xa_air_ptw_root_vpass(rpo, blocks, preds, exits, est, al_bool((not (prev is None))), env, uses, valtbl, 0)
        nex = head(pr)
        if ((not (prev is None)) and al_equal(nex, prev)):
            return pr
        else:
            return xa_air_ptw_root_vfp(rpo, blocks, preds, est, nex, nex, env, uses, valtbl, al_wrap((rounds - 1)))

# Filter `sites` down to only those proven writable of their required kind at block `h` in `exits`.
# local
def xa_air_ptw_root_proven_sites(sites, exits, acc):
    if (sites is None):
        return reverse(acc)
    else:
        s = head(sites)
        st = exits.get(nth(0, s))
        return xa_air_ptw_root_proven_sites(tail(sites), exits, (
            cons(s, acc)
            if ((not (st is None)) and al_eq(xa_air_ptw_vk(st.get(nth(4, s))), nth(5, s)))
            else acc
        ))

# Retarget only verified `call`/`tailcall` sites to `twins` in `blocks[b..nb)` using `name-entries` + forward transfer.
# local
def xa_air_ptw_root_retarget_blks(blocks, b: int, nb: int, nent, env, uses, valtbl, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        st0 = nent.get(xa_air_blk_name(blk))
        if ((st0 is None) or al_num_eq(al_len(st0), 0)):
            return xa_air_ptw_root_retarget_blks(blocks, al_wrap((b + 1)), nb, nent, env, uses, valtbl, cons(blk, acc))
        else:
            insts = xa_air_blk_insts(blk)
            bps = xa_air_blk_params(blk)
            cold_p = (
                al_bool((bps is None))
                if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
                else None
            )
            xr = xa_air_ptw_root_xfer(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl, True, 0, None)
            st1 = head(xr)
            nins = xa_air_list_to_vec(reverse(tail(tail(xr))))
            twins = nth(0, env)
            tm = xa_air_blk_term(blk)
            ta = (None if (tm is None) else xa_air_term_args(tm))
            ntm = (
                (
                    lambda cn:
                        (
                            lambda cr:
                                (
                                    xa_air_mk_term(
                                        "tailcall",
                                        cons([sym("imm-sym"), (cn + "__pwf")], tail(ta)),
                                        xa_air_term_src(tm),
                                        xa_air_term_attrs(tm)
                                    )
                                    if ((not (cr is None)) and al_truthy(xa_air_ptw_call_args_ok_p(cr[1], tail(ta), st1, cr[3])))
                                    else tm
                                )
                        )(twins.get(cn))
                )(str(xa_air_v_op_arg1(head(ta))))
                if ((not (tm is None)) and
                    al_equal(str(xa_air_term_op(tm)), "tailcall") and
                    pairp(ta) and
                    al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) and
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof"))))
                else tm
            )
            nblk = xa_air_mk_blk(xa_air_blk_id(blk), xa_air_blk_name(blk), bps, nins, ntm, xa_air_blk_attrs(blk))
            return xa_air_ptw_root_retarget_blks(blocks, al_wrap((b + 1)), nb, nent, env, uses, valtbl, cons(nblk, acc))

# Fail-closed check: true when any proven cold block in `blocks[b..nb)` still holds an unexpanded matched `fbox`.
# local
def xa_air_ptw_root_unexp_fbox_p(blocks, b: int, nb: int, nent, uses, valtbl):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        st = nent.get(xa_air_blk_name(blk))
        hit = (
            (
                lambda ins:
                    xa_air_ptw_find_cold_split(ins, 0, xa_air_v_ninsts(ins), st, uses, valtbl)
            )(xa_air_blk_insts(blk))
            if ((not (st is None)) and
                (al_len(st) > 0) and
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) and
                (xa_air_blk_params(blk) is None))
            else None
        )
        if ((not (hit is None)) and al_eq(nth(0, nth(1, hit)), sym("fbox"))):
            return True
        else:
            return xa_air_ptw_root_unexp_fbox_p(blocks, al_wrap((b + 1)), nb, nent, uses, valtbl)

# Analyze one non-`twins` function as a root (exit-allocating) PTW candidate; returns `(rec psites exits nent)` or nil.
# local
def xa_air_ptw_root_analyze(fn, all_names, env):
    twins = nth(0, env)
    nm = xa_air_fn_name(fn)
    nl = al_len(nm)
    at = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    elig = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                al_or(
                                                                    xa_air_pwf_any_probe_p(blocks, 0, nb),
                                                                    lambda: xa_air_ptw_root_has_twin_call_p(blocks, 0, nb, twins)
                                                                )
                                                                if (not al_truthy(xa_air_ptw_root_has_handler_p(blocks, 0, nb)))
                                                                else None
                                                            )
                                                            if al_truthy(xa_air_ptw_has_loop_p(blocks, 0, nb))
                                                            else None
                                                        )
                                                        if (not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn)))))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn)))))
                                                    else None
                                                )
                                                if (not ((nm + "__pwf") in all_names))
                                                else None
                                            )
                                            if (not ((nl >= 5) and al_truthy(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_ptw_forbid_attr_p(fn)))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "entry")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "wasm-compact")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "opt-size")))
                else None
            )
            if al_truthy(xa_air_v_has_attr_p(at, "loop-opt"))
            else None
        )
        if (nb >= 2)
        else None
    )
    if (not al_truthy(elig)):
        return None
    else:
        vps = xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 8, None)
        if (vps is None):
            return None
        else:
            blkidx = xa_air_fn_blkidx(fn)
            preds = head(xa_air_pwf_cfg(blocks, 0, nb, blkidx, {}, {}))
            defs = xa_air_pwf_defs(blocks, 0, nb, None, 0, {})
            uses = xa_air_pwf_uses(blocks, 0, nb, {})
            sites = xa_air_pwf_sites(blocks, 0, nb, preds, defs, uses, blkidx, None)
            if ((not al_truthy(xa_air_ptw_sites_kind_ok_p(sites))) or
                ((xa_list_len(sites) < 2) and
                    (not al_truthy(xa_air_ptw_root_has_twin_call_p(blocks, 0, nb, twins))))):
                return None
            else:
                rr = xa_air_opt_blks_rpo(blocks, blkidx)
                rpo = head(rr)
                vt = xa_air_ptw_fixword_vt(blocks, 0, nb, xa_air_fn_valtbl(fn))
                pest = xa_air_ptw_seed_prov(vps, {})
                ex1 = xa_air_ptw_root_prov_pass(rpo, blocks, preds, {}, pest, env, uses, vt)
                pm = xa_air_ptw_flat_exits(map_keys(ex1), ex1, xa_air_ptw_flat_st(map_keys(pest), pest, {}))
                kr = (cons({}, None) if (sites is None) else xa_air_ptw_sites_kmap(sites, ex1, {}, None))
                km0 = (
                    sym("conflict")
                    if al_eq(kr, sym("conflict"))
                    else xa_air_ptw_root_call_kmap(blocks, 0, nb, twins, pm, head(kr))
                )
                if (al_eq(km0, sym("conflict")) or al_num_eq(al_len(km0), 0)):
                    return None
                else:
                    pl = xa_air_ptw_filter_vps(vps, km0, None)
                    est = (xa_air_ptw_seed_est(pl, km0, {}) if ((not (pl is None)) and (xa_list_len(pl) <= 4)) else None)
                    vp = (
                        None
                        if (est is None)
                        else xa_air_ptw_root_vfp(rpo, blocks, preds, est, {}, None, env, uses, vt, 16)
                    )
                    if (vp is None):
                        return None
                    else:
                        psites = xa_air_ptw_root_proven_sites(sites, head(vp), None)
                        if ((xa_list_len(psites) < 2) and (tail(vp) < 1)):
                            return None
                        else:
                            nent = xa_air_ptw_name_entries(blocks, 0, nb, preds, head(vp), est, {}, {})
                            rec = [fn, pl, vps, km0, psites, None, blkidx, rr, preds, {}, pm]
                            return [rec, psites, head(vp), nent]

# Build a root (exit-allocating) `<fn>__pwf` twin from verified `rinfo`, returning nil fail-closed if any proven `fbox` stays unexpanded.
# local
def xa_air_ptw_build_root_twin(rinfo, env):
    rec = nth(0, rinfo)
    psites = nth(1, rinfo)
    exits = nth(2, rinfo)
    nent = nth(3, rinfo)
    fn = rec[0]
    sk = rec[3]
    blocks0 = xa_air_fn_blocks(fn)
    nb = al_len(blocks0)
    uses0 = xa_air_pwf_uses(blocks0, 0, nb, {})
    bv1 = (
        blocks0
        if (psites is None)
        else (
            lambda decs:
                (
                    lambda sr:
                        xa_air_pwf_assemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), None)
                )(xa_air_pwf_rw_sites(
                        decs,
                        blocks0,
                        uses0,
                        [0, None, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), {}],
                        {},
                        None,
                        nb
                    ))
        )(xa_air_ptw_all_decs(psites, None))
    )
    uses1 = xa_air_pwf_uses(bv1, 0, al_len(bv1), {})
    vt1 = xa_air_ptw_fixword_vt(bv1, 0, al_len(bv1), xa_air_fn_valtbl(fn))
    bv2 = xa_air_ptw_root_retarget_blks(bv1, 0, al_len(bv1), nent, env, uses1, vt1, None)
    tr = xa_air_ptw_tag_plist(rec[1], rec, exits, sk, bv2, xa_air_fn_params(fn))
    bv3 = head(tr)
    nparams = tail(tr)
    tfn0 = xa_air_mk_fn(
        (xa_air_fn_name(fn) + "__pwf"),
        nparams,
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        bv3,
        {},
        None,
        {},
        xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn), None)
    )
    tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3))
    b1 = xa_air_fn_blocks(tfn1)
    b1b = xa_air_ptw_elide_lv_wdisp(b1, 0, al_len(b1), nent, None)
    uses2 = xa_air_pwf_uses(b1b, 0, al_len(b1b), {})
    vt2 = xa_air_ptw_fixword_vt(b1b, 0, al_len(b1b), xa_air_fn_valtbl(tfn1))
    b2 = xa_air_ptw_inline_cold_blks_ex(b1b, 0, al_len(b1b), nent, uses2, vt2, "ptw_", None, None)
    uses3 = xa_air_pwf_uses(b2, 0, al_len(b2), {})
    if al_truthy(xa_air_ptw_root_unexp_fbox_p(b2, 0, al_len(b2), nent, uses3, vt2)):
        return None
    else:
        tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2))
        return xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))))

# Collect root (exit-allocating) PTW candidates across `fns` not already in `twins` (`env = (twins ro-fns retp ext-tc)`).
def xa_air_ptw_root_collect(fns, all_names, env, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        ri = (None if (nm in nth(0, env)) else xa_air_ptw_root_analyze(fn, all_names, env))
        return xa_air_ptw_root_collect(tail(fns), all_names, env, (acc if (ri is None) else map_put(acc, nm, ri)))

# Apply root PTW wrappers + twins across `fns`, appending newly built root twins onto `extra` (fail-closed if twin returns nil).
def xa_air_ptw_root_apply(fns, roots, env, acc, extra):
    if (fns is None):
        return xa_append_fast(reverse(acc), reverse(extra))
    else:
        fn = head(fns)
        ri = roots.get(xa_air_fn_name(fn))
        tw = (None if (ri is None) else xa_air_ptw_build_root_twin(ri, env))
        if (tw is None):
            return xa_air_ptw_root_apply(tail(fns), roots, env, cons(fn, acc), extra)
        else:
            return xa_air_ptw_root_apply(tail(fns), roots, env, cons(xa_air_ptw_wrap_orig(nth(0, ri)), acc), cons(tw, extra))

