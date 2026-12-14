# [Alien pure view (python) | 176 fns, 0 structs | 0 effectful]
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

# Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
# `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
def xa_cap_one_mask(c):
    return xa_str_case(
        c,
        "io"(1),
        "fs-ro"(2),
        "fs-rw"(4),
        "fs"(6),
        "net"(8),
        "exec"(16),
        "actors"(32),
        "jit"(64),
        "try"(128),
        "dyn"(256),
        "ffi"(512),
        "io+ffi"(513),
        "io+fs-ro"(3),
        "io+fs-rw"(5),
        t(0)
    )

# Folds a list of capability names into a combined capability bitmask.
def xa_caps_to_mask_loop(caps, acc):
    if (caps is None):
        return acc
    else:
        return xa_caps_to_mask_loop(tail(caps), (acc | xa_cap_one_mask(head(caps))))

# Converts a list of capability name strings into a single integer bitmask.
def xa_caps_to_mask(caps):
    return xa_caps_to_mask_loop(caps, 0)

# Decodes a capability bitmask back into its ordered list of capability name strings.
def xa_mask_to_caps(mask):
    c9 = (["ffi"] if (not al_equal((mask & 512), 0)) else None)
    c8 = (cons("dyn", c9) if (not al_equal((mask & 256), 0)) else c9)
    c7 = (cons("try", c8) if (not al_equal((mask & 128), 0)) else c8)
    c6 = (cons("jit", c7) if (not al_equal((mask & 64), 0)) else c7)
    c5 = (cons("actors", c6) if (not al_equal((mask & 32), 0)) else c6)
    c4 = (cons("exec", c5) if (not al_equal((mask & 16), 0)) else c5)
    c3 = (cons("net", c4) if (not al_equal((mask & 8), 0)) else c4)
    c2 = (cons("fs-rw", c3) if (not al_equal((mask & 4), 0)) else c3)
    c1 = (cons("fs-ro", c2) if (not al_equal((mask & 2), 0)) else c2)
    if (not al_equal((mask & 1), 0)):
        return cons("io", c1)
    else:
        return c1

# Inserts a non-nil string into a small deduplicated capability/callee list.
def xa_fncap_add_cap(c, acc):
    if (c is None):
        return acc
    elif stringp(c):
        if al_truthy(xa_str_in_list_p(c, acc)):
            return acc
        else:
            return cons(c, acc)
    elif al_truthy(xa_fncap_cap_member_p(c, acc)):
        return acc
    else:
        return cons(c, acc)

# Structural membership test for a non-string capability item, so an instantiated call-site effect
# variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
def xa_fncap_cap_member_p(c, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), c):
        return True
    else:
        return xa_fncap_cap_member_p(c, tail(xs))

# Unions two deduplicated string lists used during per-function capability and escape scanning.
def xa_fncap_union_caps(cs, acc):
    if (cs is None):
        return acc
    else:
        return xa_fncap_union_caps(tail(cs), xa_fncap_add_cap(head(cs), acc))

# Separates `"dyn"` from concrete capability names in a function's declared capability list.
def xa_fncap_split_dyn(cs, hasdyn, acc):
    if (cs is None):
        return cons(hasdyn, reverse(acc))
    elif al_equal(head(cs), "dyn"):
        return xa_fncap_split_dyn(tail(cs), True, acc)
    else:
        return xa_fncap_split_dyn(tail(cs), hasdyn, cons(head(cs), acc))

# Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`.
def xa_fncap_ext_lookup(nm, globs):
    if (globs is None):
        return None
    else:
        h1 = xa_sb_get((" ?xc " + string_downcase(nm)), globs)
        if (al_bool((h1 is None)) is None):
            return h1
        else:
            return xa_sb_get((" ?xc " + nm), globs)

# Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack.
def xa_fncap_push_cond(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_push_exprs_with(bnd, stk, cl) if pairp(cl) else stk)
        return xa_fncap_push_cond(tail(cls), bnd, s1)

# Pushes all `case` clause bodies onto the per-function capability scan stack.
def xa_fncap_push_case(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_push_exprs_with(bnd, stk, tail(cl)) if pairp(cl) else stk)
        return xa_fncap_push_case(tail(cls), bnd, s1)

# Pushes `let` initializer RHS expressions onto the per-function capability scan stack.
def xa_fncap_push_let_rhss(bnds, bnd, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        s1 = (cons(cons(nth(1, b), bnd), stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xa_fncap_push_let_rhss(tail(bnds), bnd, s1)

# Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning.
def xa_fncap_push_letstar(bnds, bnd, stk):
    if (bnds is None):
        return cons(bnd, stk)
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return xa_fncap_push_letstar(tail(bnds), bnd, stk)
        else:
            s1 = cons(cons(nth(1, b), bnd), stk)
            nm = str(xa_mac_bnd_var(b))
            return xa_fncap_push_letstar(tail(bnds), xa_avl_put(nm, True, bnd), s1)

# Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
# Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
def xa_fncap_st_new(caps0):
    return [caps0, None, None, None, None, None, None, None, None, None, 0, None, None]

# Sets a required capability's bit in slot 0 of the capability scan state.
def xa_fncap_st_cap(st, rc):
    if (rc is None):
        return st
    else:
        cm = xa_cap_one_mask(rc)
        oldm = nth(0, st)
        if al_equal((oldm & cm), cm):
            return st
        else:
            return [
                (oldm | cm),
                nth(1, st),
                nth(2, st),
                nth(3, st),
                nth(4, st),
                nth(5, st),
                nth(6, st),
                nth(7, st),
                nth(8, st),
                nth(9, st),
                nth(10, st),
                nth(11, st),
                nth(12, st)
            ]

# Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state.
def xa_fncap_st_mask(st, mask):
    oldm = nth(0, st)
    if al_equal((oldm & mask), mask):
        return st
    else:
        return [
            (oldm | mask),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]

# Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state.
def xa_fncap_st_evars(st, evs):
    if (evs is None):
        return st
    else:
        return [
            nth(0, st),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            xa_fncap_union_caps(evs, nth(12, st))
        ]

# Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state.
def xa_fncap_st_targ(st, item):
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        cons(item, nth(11, st)),
        nth(12, st)
    ]

# Records a direct user-function call dependency in slots 1–2 of the capability scan state.
def xa_fncap_st_callee(st, hn):
    if (not (xa_sb_has_p(hn, nth(1, st)) is None)):
        return st
    else:
        return [
            nth(0, st),
            xa_avl_put(hn, True, nth(1, st)),
            cons(hn, nth(2, st)),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]

# Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
# tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
def xa_fncap_st_ind(st):
    if al_eq(nth(3, st), True):
        return st
    else:
        return [
            nth(0, st),
            nth(1, st),
            nth(2, st),
            True,
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]

# Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
# type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
# say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
def xa_fncap_st_ind_tracked(st):
    if (nth(3, st) is None):
        return [
            nth(0, st),
            nth(1, st),
            nth(2, st),
            sym("tracked"),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]
    else:
        return st

# Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
# which wins over no indirection at all.
def xa_fncap_ind_join(a, b):
    if (al_eq(a, True) or al_eq(b, True)):
        return True
    elif ((a is None) and (b is None)):
        return None
    elif (((a is None) or al_eq(a, sym("tracked"))) and ((b is None) or al_eq(b, sym("tracked")))):
        return sym("tracked")
    else:
        return True

# Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`).
def xa_fncap_st_escbi(st, nm, rc):
    nc = (nth(0, st) | xa_cap_one_mask(rc))
    nb = xa_fncap_add_cap(nm, nth(9, st))
    return [
        nc,
        nth(1, st),
        nth(2, st),
        nth(3, st),
        True,
        nth(5, st),
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nb,
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]

# Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
# `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
def xa_fncap_st_escpv(st, nm, rc):
    return xa_fncap_st_escbi(st, (" ?pv " + nm), rc)

# Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks.
def xa_fncap_st_escfn(st, nm):
    nf = xa_fncap_add_cap(nm, nth(5, st))
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nf,
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]

# Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis.
def xa_fncap_st_esclam(st, nbnd, lbody):
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        cons([nbnd, lbody], nth(6, st)),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]

# Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
# purity verification.
def xa_fncap_st_pmapfn(st, nm):
    np = xa_fncap_add_cap(nm, nth(7, st))
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        np,
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]

# Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification.
def xa_fncap_st_pmaplam(st, nbnd, lbody):
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        nth(7, st),
        cons([nbnd, lbody], nth(8, st)),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]

# Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
# `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
def xa_fncap_st_uniq_bit(st, bit):
    old = nth(10, st)
    if al_num_eq((old & bit), bit):
        return st
    else:
        return [
            nth(0, st),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            (old | bit),
            nth(11, st),
            nth(12, st)
        ]

# Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
# trigger uniqueness checking.
def xa_fncap_st_uniq(st):
    return xa_fncap_st_uniq_bit(st, 1)

# Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`.
def xa_fncap_rawt_fn_eff(rawt):
    if (pairp(rawt) and
        al_truthy(xa_proper_list_p(rawt)) and
        symbolp(head(rawt)) and
        al_equal(string_downcase(str(head(rawt))), "?") and
        al_equal(xa_list_len(tail(rawt)), 1)):
        return xa_fncap_rawt_fn_eff(nth(1, rawt))
    elif (pairp(rawt) and
        al_truthy(xa_proper_list_p(rawt)) and
        symbolp(head(rawt)) and
        al_equal(string_downcase(str(head(rawt))), "or")):
        return xa_fncap_rawt_or_fn_eff(tail(rawt))
    elif (pairp(rawt) and
        al_truthy(xa_proper_list_p(rawt)) and
        symbolp(head(rawt)) and
        al_equal(string_downcase(str(head(rawt))), "fn") and
        al_equal(xa_list_len(tail(rawt)), 3)):
        return xa_parse_fn_type_eff(nth(3, rawt), None, None)
    else:
        return None

# True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
# (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
def xa_fncap_rawt_may_be_fn_p(rawt):
    if (rawt is None):
        return None
    elif symbolp(rawt):
        return xa_str_in(string_downcase(str(rawt)), "any", "fn", "function")
    elif (pairp(rawt) and al_truthy(xa_proper_list_p(rawt)) and symbolp(head(rawt))):
        hs = string_downcase(str(head(rawt)))
        if al_truthy(xa_str_in(hs, "fn", "function")):
            return True
        elif (al_equal(hs, "?") and al_equal(xa_list_len(tail(rawt)), 1)):
            return xa_fncap_rawt_may_be_fn_p(nth(1, rawt))
        else:
            return None
    else:
        return None

# Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
# returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
def xa_fncap_rawt_or_fn_eff_loop(ms, found, mask, evs):
    if (pairp(ms) is None):
        if al_truthy(found):
            return ["eff", mask, evs]
        else:
            return None
    else:
        m = head(ms)
        pe = xa_fncap_rawt_fn_eff(m)
        if (not (pe is None)):
            return xa_fncap_rawt_or_fn_eff_loop(tail(ms), True, (mask | nth(1, pe)), xa_fncap_union_caps(nth(2, pe), evs))
        elif al_truthy(xa_fncap_rawt_may_be_fn_p(m)):
            return None
        else:
            return xa_fncap_rawt_or_fn_eff_loop(tail(ms), found, mask, evs)

# Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
# member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
def xa_fncap_rawt_or_fn_eff(ms):
    return xa_fncap_rawt_or_fn_eff_loop(ms, None, 0, None)

# Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
# to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
# entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
# ignoring it, because merely projecting a callback out of such a parameter is not an escape.
# Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
def xa_fncap_put_bnd(nm, val, bnd):
    if al_eq(val, True):
        return xa_avl_put(nm, True, bnd)
    else:
        return xa_avl_put(" ?has_eff_bnd", True, xa_avl_put(nm, val, bnd))

# Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked.
def xa_fncap_init_bnd(params, rawps, acc):
    if (params is None):
        return acc
    else:
        nm = str(head(params))
        rt = (head(rawps) if pairp(rawps) else None)
        pe = xa_fncap_rawt_fn_eff(rt)
        ce = (xa_fncap_rawt_cont_eff(rt) if (pe is None) else None)
        rnext = (tail(rawps) if pairp(rawps) else None)
        return xa_fncap_init_bnd(tail(params), rnext, xa_fncap_put_bnd(nm, (pe if (not (pe is None)) else (ce if (not (ce is None)) else True)), acc))

# Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
# (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
# other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
def xa_fncap_rawt_cont_eff(rawt):
    pe = xa_fncap_rawt_arg_eff(rawt)
    if (pairp(pe) and (not (nth(2, pe) is None)) and al_truthy(xa_fncap_rawt_calls_eff_p([rawt]))):
        return ["eff", nth(1, pe), nth(2, pe), "cont"]
    else:
        return None

# Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
# annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
def xa_fncap_bind_lam_params(rawps, bnd):
    if (rawps is None):
        return bnd
    else:
        p = head(rawps)
        if (pairp(p) and symbolp(head(p)) and pairp(tail(p))):
            return xa_fncap_bind_lam_params(tail(rawps), xa_avl_put(str(head(p)), True, bnd))
        elif symbolp(p):
            return xa_fncap_bind_lam_params(tail(rawps), xa_avl_put(str(p), True, bnd))
        else:
            return xa_fncap_bind_lam_params(tail(rawps), bnd)

# True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
# `error` parameter shadowing the builtin `error`.
def xa_fncap_stub_params_ok_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xa_proper_list_p(p)) and
            al_equal(xa_list_len(p), 2) and
            symbolp(head(p)) and
            (not al_equal(string_downcase(str(head(p))), "error")) and
            (not al_equal(string_downcase(str(head(p))), "&rest"))):
            return xa_fncap_stub_params_ok_p(tail(ps))
        else:
            return None

# True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
# contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
# declared effect annotation stays sound even under `--no-typecheck`.
def xa_fncap_pure_err_lam_p(val, bnd, funs):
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
                                                lambda body:
                                                    (
                                                        (
                                                            (
                                                                al_equal(xa_list_len(body), 2) and
                                                                (symbolp(head(body)) and (al_equal(str(head(body)), "error") and stringp(nth(1, body))))
                                                            )
                                                            if al_truthy(xa_proper_list_p(body))
                                                            else None
                                                        )
                                                        if pairp(body)
                                                        else None
                                                    )
                                            )(nth(4, val))
                                            if (xa_sb_has_p("error", funs) is None)
                                            else None
                                        )
                                        if (xa_sb_has_p("error", bnd) is None)
                                        else None
                                    )
                                    if al_equal(str(nth(2, val)), "->")
                                    else None
                                )
                                if symbolp(nth(2, val))
                                else None
                            )
                            if al_truthy(xa_fncap_stub_params_ok_p(nth(1, val)))
                            else None
                        )
                        if al_equal(string_downcase(str(head(val))), "lambda")
                        else None
                    )
                    if symbolp(head(val))
                    else None
                )
                if al_equal(xa_list_len(val), 5)
                else None
            )
            if al_truthy(xa_proper_list_p(val))
            else None
        )
        if pairp(val)
        else None
    )

# Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
# RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
# `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
def xa_fncap_let_bnd_peff(b, notc, bnd, funs):
    if ((pairp(b) is None) or (pairp(tail(b)) is None)):
        return None
    else:
        rhs = nth(1, b)
        if (pairp(rhs) and
            symbolp(head(rhs)) and
            al_equal(str(head(rhs)), "__xa_uniq") and
            pairp(tail(rhs)) and
            pairp(tail(tail(rhs))) and
            pairp(tail(tail(tail(rhs)))) and
            pairp(nth(3, rhs)) and
            al_equal(head(nth(3, rhs)), sym("quote")) and
            pairp(tail(nth(3, rhs)))):
            pe = xa_fncap_rawt_fn_eff(nth(1, nth(3, rhs)))
            val = nth(2, rhs)
            if (pairp(val) and
                symbolp(head(val)) and
                al_equal(string_downcase(str(head(val))), "lambda") and
                ((notc is None) or
                    ((not al_eq(funs, sym("no-funs"))) and al_truthy(xa_fncap_pure_err_lam_p(val, bnd, funs))))):
                return pe
            else:
                return None
        else:
            return None

# Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled.
def xa_fncap_bind_let_bnds(bnds, bnd, notc):
    if (bnds is None):
        return bnd
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            nm = str(xa_mac_bnd_var(b))
            pe = xa_fncap_let_bnd_peff(b, notc, bnd, sym("no-funs"))
            return xa_fncap_bind_let_bnds(tail(bnds), xa_fncap_put_bnd(nm, (True if (pe is None) else pe), bnd), notc)
        else:
            return xa_fncap_bind_let_bnds(tail(bnds), bnd, notc)

# Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled.
def xa_fncap_push_letstar_eff(bnds, bnd, stk, notc):
    if (bnds is None):
        return cons(bnd, stk)
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return xa_fncap_push_letstar_eff(tail(bnds), bnd, stk, notc)
        else:
            s1 = cons(cons(nth(1, b), bnd), stk)
            nm = str(xa_mac_bnd_var(b))
            pe = xa_fncap_let_bnd_peff(b, notc, bnd, sym("no-funs"))
            return xa_fncap_push_letstar_eff(tail(bnds), xa_fncap_put_bnd(nm, (True if (pe is None) else pe), bnd), s1, notc)

# Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
# (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
# may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
# site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
# keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
# left to the precise generic checker.
def xa_fncap_rawt_arg_eff(rawt):
    direct = xa_fncap_rawt_fn_eff(rawt)
    if (not (direct is None)):
        return direct
    elif ((pairp(rawt) is None) or (xa_proper_list_p(rawt) is None) or (symbolp(head(rawt)) is None)):
        return None
    else:
        hs = string_downcase(str(head(rawt)))
        if al_equal(hs, "fn"):
            return None
        else:
            return xa_fncap_rawt_arg_eff_list(tail(rawt), None)

# Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
# there is none, or `'multi` when two different ones appear (which no single positional effect can
# describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
# keeps the historical "cannot escape as first-class value without !dyn" treatment.
def xa_fncap_rawt_arg_eff_list(xs, acc):
    if (pairp(xs) is None):
        return acc
    else:
        pe = xa_fncap_rawt_arg_eff(head(xs))
        if al_eq(pe, sym("multi")):
            return sym("multi")
        elif ((pe is None) or (nth(2, pe) is None)):
            return xa_fncap_rawt_arg_eff_list(tail(xs), acc)
        elif (acc is None):
            return xa_fncap_rawt_arg_eff_list(tail(xs), pe)
        elif al_equal(acc, pe):
            return xa_fncap_rawt_arg_eff_list(tail(xs), acc)
        else:
            return sym("multi")

# Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
# Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
# container's element effect counts only when the callee itself declares every effect variable it names,
# because only then can the callee propagate that effect to its own caller.
def xa_fncap_param_eff(rawt, decl):
    direct = xa_fncap_rawt_fn_eff(rawt)
    if (not (direct is None)):
        return direct
    else:
        pe = xa_fncap_rawt_arg_eff(rawt)
        if (pairp(pe) and al_truthy(xa_fncap_evars_all_in_p(nth(2, pe), decl))):
            return pe
        else:
            return None

# Tests whether every effect variable name in `evs` is declared in `target`.
def xa_fncap_evars_all_in_p(evs, target):
    if (evs is None):
        return True
    elif (stringp(head(evs)) and al_truthy(xa_str_in_list_p(head(evs), target))):
        return xa_fncap_evars_all_in_p(tail(evs), target)
    else:
        return None

# Collect declared effect-parameter indices for a generic function signature.
def xa_fncap_eff_params_loop(rawps, idx, decl, acc):
    if (rawps is None):
        return reverse(acc)
    else:
        pe = xa_fncap_param_eff(head(rawps), decl)
        return xa_fncap_eff_params_loop(tail(rawps), (idx + 1), decl, (acc if (pe is None) else cons(cons(idx, pe), acc)))

# Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none).
def xa_fncap_callee_eff_params(callee, stypes):
    if (stypes is None):
        return None
    else:
        ghit = xa_sb_get_val((" ?gfn:" + callee), stypes)
        if (ghit is None):
            return None
        else:
            return xa_fncap_eff_params_loop(head(ghit), 0, xa_sb_get_val((" ?fneffdecl:" + callee), stypes), None)

# Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`.
def xa_fncap_eff_param_at(idx, eps):
    if (eps is None):
        return None
    elif al_equal(head(head(eps)), idx):
        return tail(head(eps))
    else:
        return xa_fncap_eff_param_at(idx, tail(eps))

# Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
# A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
# is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
def xa_fncap_bnd_peff(nm, bnd):
    pe = xa_fncap_bnd_peff_any(nm, bnd)
    if ((not (pe is None)) and (xa_nth_safe(3, pe) is None)):
        return pe
    else:
        return None

# Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
# whether a dynamic call target is effect-tracked.
def xa_fncap_bnd_peff_any(nm, bnd):
    bh = xa_avl_get(nm, bnd)
    if ((not (bh is None)) and pairp(tail(bh)) and al_equal(head(tail(bh)), "eff")):
        return tail(bh)
    else:
        return None

# Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
# travels with the element, so calling that element is still an accounted dynamic call.
def xa_fncap_proj_bi_p(bn):
    return xa_str_in(
        bn,
        "car",
        "cdr",
        "at",
        "vec-ref",
        "pvec-get",
        "get",
        "get-or",
        "map-get",
        "map-get-or",
        "vec-get-or",
        "pvec-get-or",
        "list-head-or",
        "first",
        "second",
        "third",
        "last",
        "rest"
    )

# True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
# also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
# function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
# the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
# no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
# and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
# call through the result effect-tracked.
def xa_fncap_fn_ret_evars_p(fn, stypes):
    ghit = (None if (stypes is None) else xa_sb_get_val((" ?gfn:" + fn), stypes))
    if (ghit is None):
        return None
    else:
        revs = xa_fncap_rawt_evars([tail(ghit)], None)
        return (
            (
                xa_fncap_rawt_calls_eff_p([tail(ghit)])
                if al_truthy(xa_fncap_evars_all_in_p(revs, xa_fncap_rawt_evars(head(ghit), None)))
                else None
            )
            if (not (revs is None))
            else None
        )

# True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
# explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
# name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
def xa_fncap_rawt_calls_eff_p(stk):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if numberp(x):
            return xa_fncap_rawt_calls_eff_p(rem)
        elif symbolp(x):
            if al_truthy(xa_fncap_rawt_scalar_p(string_downcase(str(x)))):
                return xa_fncap_rawt_calls_eff_p(rem)
            else:
                return None
        elif ((pairp(x) is None) or (xa_proper_list_p(x) is None) or (symbolp(head(x)) is None)):
            return None
        else:
            hs = string_downcase(str(head(x)))
            if al_equal(hs, "fn"):
                if (xa_fncap_rawt_fn_eff(x) is None):
                    return None
                else:
                    return xa_fncap_rawt_calls_eff_p(rem)
            elif al_truthy(xa_str_in(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "map", "future")):
                return xa_fncap_rawt_calls_eff_p(xa_rev_prepend(tail(x), rem))
            elif al_truthy(xa_fncap_rawt_scalar_p(hs)):
                return xa_fncap_rawt_calls_eff_p(rem)
            else:
                return None

# Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors).
def xa_fncap_rawt_scalar_p(s):
    return al_or(
        xa_str_in(
            s,
            "i64",
            "f64",
            "f32",
            "i32",
            "u8",
            "bool",
            "str",
            "sym",
            "nil",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid"
        ),
        lambda: xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
    )

# Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
# `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
# argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
def xa_fncap_rawt_nom_evars(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            ev = xa_eff_token_name(x)
            return xa_fncap_rawt_nom_evars(rem, (xa_fncap_add_cap(ev, acc) if stringp(ev) else acc))
        elif ((pairp(x) is None) or (xa_proper_list_p(x) is None)):
            return xa_fncap_rawt_nom_evars(rem, acc)
        elif (symbolp(head(x)) and al_equal(string_downcase(str(head(x))), "fn")):
            ps = xa_nth_safe(1, x)
            r1 = cons(xa_nth_safe(2, x), rem)
            return xa_fncap_rawt_nom_evars((xa_rev_prepend(ps, r1) if al_truthy(xa_proper_list_p(ps)) else r1), acc)
        elif al_truthy(xa_eff_list_targ_p(x)):
            return xa_fncap_rawt_nom_evars(xa_rev_prepend(x, rem), acc)
        else:
            return xa_fncap_rawt_nom_evars(xa_rev_prepend(tail(x), rem), acc)

# True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
# effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
# the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
# dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
def xa_fncap_fn_nom_evars_p(fn, stypes):
    ghit = (None if (stypes is None) else xa_sb_get_val((" ?gfn:" + fn), stypes))
    return (
        al_bool((not (ghit is None))) and
        (
            al_bool((not (xa_sb_get_val((" ?fneffdecl:" + fn), stypes) is None))) and
            al_bool((not (xa_fncap_rawt_nom_evars(head(ghit), None) is None)))
        )
    )

# Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
# projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
# tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
# publishes an effect variable.
# The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
# dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
def xa_fncap_eff_tracked_p(e, bnd, stypes, depth):
    if (depth > 8):
        return None
    elif symbolp(e):
        bh = xa_avl_get(str(e), bnd)
        return (
            al_bool((not (bh is None))) and
            (
                al_eq(tail(bh), sym("tracked-val")) or
                al_bool((not (xa_fncap_bnd_peff_any(str(e), bnd) is None)))
            )
        )
    elif ((pairp(e) is None) or
        (xa_proper_list_p(e) is None) or
        (symbolp(head(e)) is None) or
        (pairp(tail(e)) is None)):
        return None
    elif (not (xa_sb_has_p(str(head(e)), bnd) is None)):
        return None
    elif al_truthy(xa_trdyn_dynm_callee_p(e)):
        return True
    elif (al_equal(str(head(e)), "__xa_uniq") and pairp(tail(tail(e)))):
        spec = xa_gtyp_mfld_spec(tail(e))
        return al_or(
            (xa_fncap_fn_ret_evars_p(str(head(spec)), stypes) if (not (spec is None)) else None),
            lambda: xa_fncap_eff_tracked_p(nth(2, e), bnd, stypes, (depth + 1))
        )
    else:
        hn = string_downcase(str(head(e)))
        if al_truthy(xa_fncap_fn_ret_evars_p(hn, stypes)):
            return True
        elif al_equal(xa_bi_name(hn), "nth"):
            return xa_fncap_eff_tracked_p(xa_nth_safe(2, e), bnd, stypes, (depth + 1))
        elif al_truthy(xa_fncap_proj_bi_p(xa_bi_name(hn))):
            return xa_fncap_eff_tracked_p(nth(1, e), bnd, stypes, (depth + 1))
        else:
            return None

# Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
# escaping here is not covered by the declared return type's effect variables. Only a function whose return
# type publishes an effect variable pays for the marker, so the common path allocates nothing.
def xa_fncap_noret(bnd, effctx):
    if ((xa_nth_safe(4, effctx) is None) or (not (xa_sb_has_p(" ?noret", bnd) is None))):
        return bnd
    else:
        return xa_avl_put(" ?noret", True, bnd)

# Pure constructors that build the returned value itself (including the in-place field update a generated
# struct updater emits): return-position status propagates into their arguments and into nothing else, so a
# callback reaching the return value through one of them is still published by the declared return type.
# `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
# `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
def xa_fncap_ret_ctor_p(hn, bnd):
    return (
        xa_str_in(
            xa_bi_name(hn),
            "list",
            "vec",
            "__xa_vec_lit",
            "cons",
            "tuple",
            "pair",
            "vec-set",
            "put",
            "map-put",
            "__xa_raw_i64_struct",
            "__xa_raw_f64_struct"
        )
        if (xa_sb_has_p(hn, bnd) is None)
        else None
    )

# Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
# bindings nor the module declares any return-effect-polymorphic functions.
def xa_fncap_eff_tracked_ctx_p(rhs, bnd, effctx):
    idx = xa_nth_safe(6, effctx)
    if ((not (idx is None)) and
        (al_at(idx, 3) is None) and
        (xa_sb_has_p(" ?has_eff_bnd", bnd) is None)):
        return xa_trdyn_dynm_callee_p(rhs)
    else:
        return xa_fncap_eff_tracked_p(rhs, bnd, nth(0, effctx), 0)

# Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
# annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
# calling the name later stays an accounted dynamic call), else an opaque `t`.
def xa_fncap_let_bnd_val(b, rhs, bnd, funs, effctx):
    pe = xa_fncap_let_bnd_peff(b, xa_nth_safe(3, effctx), bnd, funs)
    if (not (pe is None)):
        return pe
    elif al_truthy(xa_fncap_eff_tracked_ctx_p(rhs, bnd, effctx)):
        return sym("tracked-val")
    else:
        return True

# Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing.
def xa_fncap_chk_evars_decl(evars, effdecl_set, curfn, what):
    if (evars is None):
        return True
    elif ((not (effdecl_set is None)) and al_truthy(xa_sb_has_p(head(evars), effdecl_set))):
        return xa_fncap_chk_evars_decl(tail(evars), effdecl_set, curfn, what)
    else:
        raise RuntimeError(("Capability error in " + (curfn + (": " + (what + (" requires effect !" + (head(evars) + (" not declared on " + curfn))))))))

# Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics.
def xa_fncap_fmt_mask_loop(cs, acc):
    if (cs is None):
        return (acc + ")")
    else:
        sep = ("" if al_equal(al_len(acc), 1) else " ")
        return xa_fncap_fmt_mask_loop(tail(cs), (acc + (sep + ("!" + head(cs)))))

# Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`).
def xa_fncap_fmt_mask(mask):
    if al_equal(mask, 0):
        return "()"
    else:
        cs = xa_mask_to_caps(mask)
        if (tail(cs) is None):
            return ("!" + head(cs))
        else:
            return xa_fncap_fmt_mask_loop(cs, "(")

# Tests whether any effect variable in `evs` appears in `target-list`.
def xa_fncap_any_in_list_p(evs, target_list):
    if ((evs is None) or (target_list is None)):
        return None
    elif al_truthy(xa_str_in_list_p(head(evs), target_list)):
        return True
    else:
        return xa_fncap_any_in_list_p(tail(evs), target_list)

# Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
# `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
def xa_fncap_ho_kind(hn0):
    hn = xa_bi_name(hn0)
    if (al_len(hn) < 4):
        return None
    else:
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 95):
            if al_equal(hn, "__xa_future"):
                return 6
            elif al_equal(hn, "__xa_par_run"):
                return 7
            else:
                return None
        elif al_equal(__xar_case_k, 97):
            if al_equal(hn, "apply"):
                return 3
            else:
                return None
        elif al_equal(__xar_case_k, 102):
            if al_equal(hn, "funcall"):
                return 3
            else:
                return None
        elif al_equal(__xar_case_k, 109):
            if al_equal(hn, "map-fold"):
                return 3
            else:
                return None
        elif al_equal(__xar_case_k, 112):
            if al_equal(hn, "pmap"):
                return 2
            elif al_equal(hn, "pmap-vec"):
                return 4
            elif al_equal(hn, "pfold"):
                return 5
            else:
                return None
        elif al_equal(__xar_case_k, 115):
            if al_equal(hn, "spawn"):
                return 0
            else:
                return None
        elif al_equal(__xar_case_k, 120):
            if al_equal(hn, "xa-try"):
                return 1
            else:
                return None
        else:
            return None

# Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`).
def xa_fncap_ho_req(kind):
    if (al_equal(kind, 0) or al_equal(kind, 2)):
        return "actors"
    elif al_equal(kind, 1):
        return "try"
    else:
        return None

# Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly.
def xa_fncap_is_inline_lam_p(x):
    return (pairp(x) and (symbolp(head(x)) and (al_equal(str(head(x)), "lambda") and pairp(tail(x)))))

# Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
# worker must be pure.
def xa_fncap_pure_worker_kind_p(kind):
    return (
        al_equal(kind, 2) or
        (al_equal(kind, 4) or (al_equal(kind, 5) or (al_equal(kind, 6) or al_equal(kind, 7))))
    )

# Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
# functions (`stypes`) and recording user fns/lambdas for purity checks.
def xa_fncap_scan_pure_arg(targ, kind, bnd, funs, stypes, st, sr):
    if (symbolp(targ) and (xa_sb_has_p(str(targ), bnd) is None)):
        tn = str(targ)
        if al_truthy(xa_sb_has_p(tn, funs)):
            return cons(xa_fncap_st_pmapfn(st, tn), sr)
        else:
            ext_p = xa_extern_c_p(tn, stypes)
            rc = ("ffi" if al_truthy(ext_p) else xa_op_required_cap(tn))
            thk = (None if al_truthy(ext_p) else xa_fncap_ho_kind(tn))
            if (not (rc is None)):
                raise RuntimeError((
    "Capability error: pmap worker function must be pure"
    if al_equal(kind, 2)
    else "Capability error: worker function must be pure"
))
            elif (al_equal(thk, 4) or al_equal(thk, 5) or al_equal(thk, 6) or al_equal(thk, 7)):
                raise RuntimeError(("Capability error: " + (tn + " cannot be used as first-class value (worker purity requires direct call)")))
            elif al_equal(thk, 2):
                raise RuntimeError("Capability error: indirect pmap call cannot verify worker purity")
            elif ((not (thk is None)) or (xa_builtin_info(tn) is None)):
                return cons(xa_fncap_st_pmaplam(st, bnd, [[sym("funcall"), None]]), sr)
            else:
                return cons(st, sr)
    elif (symbolp(targ) and (not (xa_fncap_bnd_peff(str(targ), bnd) is None))):
        pe = xa_fncap_bnd_peff(str(targ), bnd)
        if (al_equal(nth(1, pe), 0) and (nth(2, pe) is None)):
            return cons(st, sr)
        else:
            raise RuntimeError((
    "Capability error: pmap worker function must be pure"
    if al_equal(kind, 2)
    else "Capability error: worker function must be pure"
))
    elif al_truthy(xa_fncap_is_inline_lam_p(targ)):
        lh = xa_parse_lambda_hdr(tail(targ))
        _lhok = xa_chk_lam_hdr_types(lh)
        nbnd = xa_sym_set_add_list(nth(1, lh), bnd)
        lbody = nth(4, lh)
        st1 = (xa_fncap_st_uniq(st) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st)
        st2 = (
            xa_fncap_st_uniq_bit(st1, 2)
            if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh)))
            else st1
        )
        return cons(xa_fncap_st_pmaplam(st2, nbnd, lbody), sr)
    else:
        return cons(xa_fncap_st_pmaplam(st, bnd, [[sym("funcall"), None]]), cons(cons(targ, bnd), sr))

# Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity.
def xa_fncap_scan_par_vec(elems, kind, bnd, funs, stypes, st, sr):
    if (elems is None):
        return cons(st, sr)
    else:
        res = xa_fncap_scan_pure_arg(head(elems), kind, bnd, funs, stypes, st, sr)
        return xa_fncap_scan_par_vec(tail(elems), kind, bnd, funs, stypes, head(res), tail(res))

# Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
# for caps, indirection, and worker purity.
def xa_fncap_scan_ho(kind, args, bnd, rem, funs, st, effctx):
    st0 = xa_fncap_st_cap(st, xa_fncap_ho_req(kind))
    nbd = xa_fncap_noret(bnd, effctx)
    if (pairp(args) is None):
        if al_equal(kind, 7):
            return xa_fncap_scan_loop(rem, funs, xa_fncap_st_pmaplam(st0, bnd, [[sym("funcall"), None]]), effctx)
        else:
            return xa_fncap_scan_loop(rem, funs, st0, effctx)
    elif al_equal(kind, 7):
        a0 = head(args)
        if ((tail(args) is None) and
            pairp(a0) and
            symbolp(head(a0)) and
            al_equal(str(head(a0)), "__xa_par_vec")):
            pr = xa_fncap_scan_par_vec(tail(a0), kind, bnd, funs, nth(0, effctx), st0, rem)
            return xa_fncap_scan_loop(tail(pr), funs, head(pr), effctx)
        else:
            return xa_fncap_scan_loop(xa_push_exprs_with(nbd, rem, args), funs, xa_fncap_st_pmaplam(st0, bnd, [[sym("funcall"), None]]), effctx)
    elif al_equal(kind, 5):
        rest1 = tail(args)
        if pairp(rest1):
            sr0 = xa_push_exprs_with(nbd, rem, tail(rest1))
            p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, sr0)
            p1 = xa_fncap_scan_pure_arg(head(rest1), kind, bnd, funs, nth(0, effctx), head(p0), tail(p0))
            return xa_fncap_scan_loop(tail(p1), funs, head(p1), effctx)
        else:
            p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, rem)
            return xa_fncap_scan_loop(tail(p0), funs, head(p0), effctx)
    elif al_truthy(xa_fncap_pure_worker_kind_p(kind)):
        sr0 = xa_push_exprs_with(nbd, rem, tail(args))
        p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, sr0)
        return xa_fncap_scan_loop(tail(p0), funs, head(p0), effctx)
    else:
        targ = head(args)
        sr = xa_push_exprs_with(nbd, rem, tail(args))
        if (symbolp(targ) and (not (xa_fncap_bnd_peff(str(targ), bnd) is None))):
            pe = xa_fncap_bnd_peff(str(targ), bnd)
            _evok = xa_fncap_chk_evars_decl(nth(2, pe), nth(2, effctx), nth(1, effctx), ("calling " + str(targ)))
            return xa_fncap_scan_loop(sr, funs, xa_fncap_st_evars(xa_fncap_st_mask(st0, nth(1, pe)), nth(2, pe)), effctx)
        elif (symbolp(targ) and (xa_sb_has_p(str(targ), bnd) is None)):
            tn = str(targ)
            if al_truthy(xa_sb_has_p(tn, funs)):
                return xa_fncap_scan_loop(sr, funs, xa_fncap_st_callee((xa_fncap_st_ind(st0) if al_truthy(xa_fncap_fn_nom_evars_p(tn, nth(0, effctx))) else st0), tn), effctx)
            else:
                ext_p = xa_extern_c_p(tn, nth(0, effctx))
                rc = ("ffi" if al_truthy(ext_p) else xa_op_required_cap(tn))
                thk = (None if al_truthy(ext_p) else xa_fncap_ho_kind(tn))
                if (not (rc is None)):
                    if al_equal(thk, 2):
                        raise RuntimeError("Capability error: indirect pmap call cannot verify worker purity")
                    else:
                        st1 = xa_fncap_st_cap(st0, rc)
                        st2 = (xa_fncap_st_ind(st1) if (al_truthy(ext_p) or (not (thk is None))) else st1)
                        return xa_fncap_scan_loop(sr, funs, st2, effctx)
                elif (al_equal(thk, 4) or al_equal(thk, 5) or al_equal(thk, 6) or al_equal(thk, 7)):
                    raise RuntimeError(("Capability error: " + (tn + " cannot be used as first-class value (worker purity requires direct call)")))
                elif ((not (thk is None)) or (xa_builtin_info(tn) is None)):
                    return xa_fncap_scan_loop(sr, funs, xa_fncap_st_ind(st0), effctx)
                else:
                    return xa_fncap_scan_loop(sr, funs, st0, effctx)
        elif al_truthy(xa_fncap_is_inline_lam_p(targ)):
            lh = xa_parse_lambda_hdr(tail(targ))
            _lhok = xa_chk_lam_hdr_types(lh)
            nbnd = xa_sym_set_add_list(nth(1, lh), bnd)
            lbody = nth(4, lh)
            st1 = (xa_fncap_st_uniq(st0) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st0)
            st2 = xa_fncap_st_uniq_bit(st1, (10 if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))) else 8))
            return xa_fncap_scan_loop(xa_push_exprs_with(nbnd, sr, lbody), funs, st2, effctx)
        else:
            return xa_fncap_scan_loop(cons(cons(targ, nbd), sr), funs, (
                xa_fncap_st_ind_tracked(st0)
                if (al_equal(kind, 3) and
                    (xa_nth_safe(3, effctx) is None) and
                    al_truthy(xa_fncap_eff_tracked_ctx_p(targ, bnd, effctx)))
                else xa_fncap_st_ind(st0)
            ), effctx)

# Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
# container constructor in an effect-checked position first so its elements are checked one by one.
def xa_fncap_scan_eff_args(callee, args, idx, eps, bnd, funs, stypes, notc, st, sr):
    ex = xa_fncap_expand_eff_args(args, idx, eps, bnd, None, None, idx)
    return xa_fncap_scan_eff_args_loop(callee, head(ex), idx, tail(ex), bnd, funs, stypes, notc, st, sr)

# Expands an inline container constructor sitting in an effect-checked argument position into its own
# elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
# tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
# elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
# passed through unchanged.
def xa_fncap_expand_eff_args(args, idx, eps, bnd, aacc, eacc, nidx):
    if (args is None):
        return cons(reverse(aacc), eacc)
    else:
        a = head(args)
        pe = xa_fncap_eff_param_at(idx, eps)
        sp = (None if (pe is None) else xa_fncap_cont_split(a, bnd))
        if (not (sp is None)):
            es = head(sp)
            os = tail(sp)
            ne = xa_list_len(es)
            return xa_fncap_expand_eff_args(tail(args), (idx + 1), eps, bnd, xa_rev_prepend(os, xa_rev_prepend(es, aacc)), xa_fncap_all_eff_eps(es, nidx, pe, eacc), (nidx + (ne + xa_list_len(os))))
        else:
            return xa_fncap_expand_eff_args(tail(args), (idx + 1), eps, bnd, cons(a, aacc), (eacc if (pe is None) else cons(cons(nidx, pe), eacc)), (nidx + 1))

# Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal
def xa_fncap_scan_eff_args_loop(callee, args, idx, eps, bnd, funs, stypes, notc, st, sr):
    if (args is None):
        return cons(st, sr)
    else:
        a = head(args)
        pe = xa_fncap_eff_param_at(idx, eps)
        if (pe is None):
            return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st, cons(cons(a, bnd), sr))
        else:
            emask = nth(1, pe)
            eevars = nth(2, pe)
            ecnt = xa_nth_safe(3, pe)
            if ((a is None) or numberp(a) or stringp(a)):
                return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st, sr)
            elif al_truthy(xa_fncap_is_inline_lam_p(a)):
                lh = xa_parse_lambda_hdr(tail(a))
                _lhok = xa_chk_lam_hdr_types(lh)
                nbnd = xa_sym_set_add_list(nth(1, lh), bnd)
                st1 = (xa_fncap_st_uniq(st) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st)
                st2 = (
                    xa_fncap_st_uniq_bit(st1, 2)
                    if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh)))
                    else st1
                )
                st3 = xa_fncap_st_targ(st2, [callee, emask, eevars, sym("lam"), [nbnd, nth(4, lh)], ecnt])
                return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st3, sr)
            elif (symbolp(a) and (not (xa_fncap_bnd_peff(str(a), bnd) is None))):
                st1 = xa_fncap_st_targ(st, [callee, emask, eevars, sym("peff"), xa_fncap_bnd_peff(str(a), bnd), ecnt])
                return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st1, sr)
            elif (symbolp(a) and (xa_sb_has_p(str(a), bnd) is None)):
                sn = str(a)
                if al_truthy(xa_sb_has_p(sn, funs)):
                    return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, (xa_fncap_st_targ(xa_fncap_st_callee(xa_fncap_st_ind(st), sn), [callee, emask, eevars, sym("dyn"), None, ecnt]) if (not (xa_fncap_callee_eff_params(sn, stypes) is None)) else (xa_fncap_st_targ(xa_fncap_st_ind(st), [callee, emask, eevars, sym("dyn"), None, ecnt]) if ((not (stypes is None)) and (not (xa_sb_get_val((" ?fneffdecl:" + sn), stypes) is None))) else xa_fncap_st_targ(st, [callee, emask, eevars, sym("fn"), sn, ecnt]))), sr)
                elif (not (xa_builtin_info(xa_bi_name(sn)) is None)):
                    ext_p = xa_extern_c_p(sn, stypes)
                    rc = ("ffi" if al_truthy(ext_p) else xa_op_required_cap(sn))
                    thk = (None if al_truthy(ext_p) else xa_fncap_ho_kind(sn))
                    bm = (0 if (rc is None) else xa_cap_one_mask(rc))
                    if (al_equal(thk, 2) or
                        al_equal(thk, 4) or
                        al_equal(thk, 5) or
                        al_equal(thk, 6) or
                        al_equal(thk, 7)):
                        raise RuntimeError(("Capability error: " + (sn + " cannot be used as first-class value (worker purity requires direct call)")))
                    elif (not (thk is None)):
                        return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(xa_fncap_st_mask(xa_fncap_st_ind(st), bm), [callee, emask, eevars, sym("dyn"), None, ecnt]), sr)
                    else:
                        return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(st, [callee, emask, eevars, sym("bi"), cons(sn, bm), ecnt]), sr)
                else:
                    return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(xa_fncap_st_ind(st), [callee, emask, eevars, sym("dyn"), None, ecnt]), cons(cons(a, bnd), sr))
            else:
                return xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ((
                    xa_fncap_st_ind_tracked(st)
                    if ((notc is None) and al_truthy(xa_fncap_eff_tracked_p(a, bnd, stypes, 0)))
                    else xa_fncap_st_ind(st)
                ), [callee, emask, eevars, sym("dyn"), None, ecnt]), cons(cons(a, bnd), sr))

# Classifies an inline container constructor argument whose elements land in a parameter whose element
# type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
# a `put`/`map-put` insertion (only the value is), `0` for anything else.
def xa_fncap_cont_kind(a, bnd):
    if ((pairp(a) is None) or
        (symbolp(head(a)) is None) or
        (xa_proper_list_p(a) is None) or
        (pairp(tail(a)) is None) or
        (not (xa_sb_has_p(str(head(a)), bnd) is None))):
        return 0
    else:
        bn = xa_bi_name(str(head(a)))
        if al_truthy(xa_str_in(bn, "list", "vec", "__xa_vec_lit")):
            return 1
        elif (al_truthy(xa_str_in(bn, "put", "map-put")) and al_equal(xa_list_len(tail(a)), 3)):
            return 2
        else:
            return 0

# Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
# `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
# each element is checked against that effect instead of counting as an unconstrained escape.
def xa_fncap_container_ctor_p(a, bnd):
    return al_bool((xa_fncap_cont_kind(a, bnd) > 0))

# Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`.
def xa_fncap_cont_items(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_fncap_cont_items(tail(xs), cons(cons(head(xs), True), acc))

# Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
# candidate becomes an element unless it is itself a container, in which case its own parts are queued.
# `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
# which leaves the argument opaque exactly as before this expansion existed.
def xa_fncap_cont_split_loop(stk, bnd, elems, others, n):
    if (stk is None):
        return cons(reverse(elems), reverse(others))
    elif (n > 512):
        return None
    else:
        it = head(stk)
        x = head(it)
        rem = tail(stk)
        k = xa_fncap_cont_kind(x, bnd)
        if al_equal(k, 1):
            return xa_fncap_cont_split_loop(xa_append_fast(xa_fncap_cont_items(tail(x), None), rem), bnd, elems, others, (n + 1))
        elif al_equal(k, 2):
            as_ = tail(x)
            return xa_fncap_cont_split_loop(cons(cons(nth(0, as_), None), cons(cons(nth(1, as_), None), cons(cons(nth(2, as_), True), rem))), bnd, elems, others, (n + 1))
        elif (tail(it) is None):
            return xa_fncap_cont_split_loop(rem, bnd, elems, cons(x, others), (n + 1))
        else:
            return xa_fncap_cont_split_loop(rem, bnd, cons(x, elems), others, (n + 1))

# Splits a container-constructor argument into the element expressions that inherit the parameter's
# element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
# containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
# Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
def xa_fncap_cont_split(a, bnd):
    if (xa_fncap_container_ctor_p(a, bnd) is None):
        return None
    else:
        return xa_fncap_cont_split_loop([cons(a, True)], bnd, None, None, 0)

# Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
# carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
# module-wide laundering check can tell a closure built into a container from one passed directly.
def xa_fncap_all_eff_eps(xs, idx, pe, acc):
    if (xs is None):
        return acc
    else:
        return xa_fncap_all_eff_eps(tail(xs), (idx + 1), pe, cons(cons(idx, ["eff", nth(1, pe), nth(2, pe), "cont"]), acc))

# Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
# effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
def xa_fncap_cb_target(args, bnd, funs, stypes):
    if (pairp(args) and
        symbolp(head(args)) and
        (not (head(args) is None)) and
        (xa_sb_has_p(str(head(args)), bnd) is None)):
        tn = str(head(args))
        if al_truthy(xa_sb_has_p(tn, funs)):
            eps = xa_fncap_callee_eff_params(tn, stypes)
            if (eps is None):
                return None
            else:
                return cons(tn, eps)
        else:
            return None
    else:
        return None

# Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
# (the ones an `apply`/`spawn` feeds from a runtime list).
def xa_fncap_dyn_eff_params(callee, eps, from_, st):
    if (eps is None):
        return st
    elif (head(head(eps)) >= from_):
        pe = tail(head(eps))
        return xa_fncap_dyn_eff_params(callee, tail(eps), from_, xa_fncap_st_targ(xa_fncap_st_ind(st), [callee, nth(1, pe), nth(2, pe), sym("dyn"), None]))
    else:
        return xa_fncap_dyn_eff_params(callee, tail(eps), from_, st)

# Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
# callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
def xa_fncap_scan_ho_cb(bn, cbt, args, bnd, rem, funs, st, effctx):
    tn = head(cbt)
    eps = tail(cbt)
    rest = tail(args)
    nrest = xa_list_len(rest)
    abnd = xa_fncap_noret(bnd, effctx)
    npos = (nrest if al_equal(bn, "funcall") else ((nrest - 1) if (al_equal(bn, "apply") and (nrest > 0)) else 0))
    td = xa_take_drop(rest, npos, None)
    pr = xa_fncap_scan_eff_args(tn, head(td), 0, eps, abnd, funs, nth(0, effctx), xa_nth_safe(3, effctx), xa_fncap_st_callee(st, tn), xa_push_exprs_with(abnd, rem, tail(td)))
    st1 = (head(pr) if al_equal(bn, "funcall") else xa_fncap_dyn_eff_params(tn, eps, npos, head(pr)))
    st2 = (xa_fncap_st_ind(st1) if al_truthy(xa_fncap_fn_nom_evars_p(tn, nth(0, effctx))) else st1)
    return xa_fncap_scan_loop(tail(pr), funs, st2, effctx)

# Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
# skipping inert literals (numbers, strings, `nil`, `t`, floats).
def xa_fncap_push_exprs(bnd, acc, xs):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        return xa_fncap_push_exprs(bnd, (cons(cons(x, bnd), acc) if (pairp(x) or symbolp(x)) else acc), tail(xs))

# Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`.
def xa_fncap_mark_uq_name(st, nm, effctx):
    idx = xa_nth_safe(6, effctx)
    if ((idx is None) or (al_len(idx) < 5)):
        return st
    else:
        up = al_at(idx, 4)
        if (up is None):
            return st
        elif (nm in head(up)):
            return xa_fncap_st_uniq_bit(st, 16)
        elif (al_truthy(xa_str_has_upper_p(nm, 0, al_len(nm))) and (string_downcase(nm) in tail(up))):
            return xa_fncap_st_uniq_bit(st, 16)
        else:
            return st

# True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`.
def xa_fncap_names_in_up_p(nms, up):
    if (nms is None):
        return None
    else:
        nm = head(nms)
        if ((nm in head(up)) or
            (al_truthy(xa_str_has_upper_p(nm, 0, al_len(nm))) and (string_downcase(nm) in tail(up)))):
            return True
        else:
            return xa_fncap_names_in_up_p(tail(nms), up)

# True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`.
def xa_fncap_targs_in_up_p(stk, up):
    if (stk is None):
        return None
    else:
        ta = head(stk)
        rem = tail(stk)
        kind = nth(3, ta)
        aval = nth(4, ta)
        if al_eq(kind, sym("fn")):
            if ((aval in head(up)) or
                (al_truthy(xa_str_has_upper_p(aval, 0, al_len(aval))) and (string_downcase(aval) in tail(up)))):
                return True
            else:
                return xa_fncap_targs_in_up_p(rem, up)
        elif al_eq(kind, sym("lamrec")):
            return xa_fncap_targs_in_up_p(xa_append_fast(nth(9, aval), rem), up)
        else:
            return xa_fncap_targs_in_up_p(rem, up)

# Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning.
def xa_fncap_build_upstr_loop(ks, utbl, em, lm):
    if (ks is None):
        if al_num_eq(al_len(em), 0):
            return None
        else:
            return cons(em, lm)
    else:
        fn = head(ks)
        uhit = xa_sb_get_val(fn, utbl)
        if (pairp(uhit) and (not (head(uhit) is None))):
            return xa_fncap_build_upstr_loop(tail(ks), utbl, map_put(em, fn, True), map_put(lm, string_downcase(fn), True))
        else:
            return xa_fncap_build_upstr_loop(tail(ks), utbl, em, lm)

# Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys).
def xa_fncap_build_upstr(utbl):
    if (utbl is None):
        return None
    else:
        pfns = xa_sb_get_val(" ?uq_pfns", utbl)
        if (not (pfns is None)):
            return xa_fncap_build_upstr_loop(pfns, utbl, {}, {})
        else:
            return xa_fncap_build_upstr_loop(map_keys(utbl), utbl, {}, {})

# True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
# references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
def xa_fncap_rec_needs_uq_p(rec1, fidx):
    h = nth(9, rec1)
    if (not al_num_eq((h & 17), 0)):
        return True
    elif ((fidx is None) or (al_len(fidx) < 5) or (al_at(fidx, 4) is None)):
        return None
    else:
        up = al_at(fidx, 4)
        return al_or(
            xa_fncap_names_in_up_p(nth(2, rec1), up),
            lambda: al_or(
                xa_fncap_names_in_up_p(nth(6, rec1), up),
                lambda: (xa_fncap_targs_in_up_p(nth(10, rec1), up) if (not (nth(10, rec1) is None)) else None)
            )
        )

# Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
# `extern-c` calls, local effect variables, and callee typed-effect arguments.
def xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx):
    abnd = (
        bnd
        if ((xa_nth_safe(4, effctx) is None) or al_truthy(xa_fncap_ret_ctor_p(hn, bnd)))
        else xa_fncap_noret(bnd, effctx)
    )
    s1 = xa_fncap_push_exprs(abnd, rem, args)
    st0 = xa_fncap_mark_uq_name(st, hn, effctx)
    st_2 = (
        xa_fncap_st_uniq_bit(st0, 16)
        if (al_equal(hn, "vec-make") or al_equal(hn, "__xa_b_vec-make"))
        else st0
    )
    if ((al_equal(hn, "__xa_b_xa-try") or
            (al_equal(hn, "xa-try") and
                (xa_sb_has_p(hn, bnd) is None) and
                (xa_sb_get_val(hn, funs) is None) and
                (xa_extern_c_p(hn, nth(0, effctx)) is None))) and
        pairp(args) and
        (tail(args) is None) and
        al_truthy(xa_fncap_is_inline_lam_p(head(args))) and
        pairp(head(tail(head(args))))):
        raise RuntimeError(("Type error: xa-try expects a 0-argument thunk, got " + (str(xa_list_len(head(tail(head(args))))) + "-arg lambda")))
    elif (al_equal(hn, "__xa_par_run") or al_equal(hn, "__xa_future")):
        return xa_fncap_scan_ho(xa_fncap_ho_kind(hn), args, bnd, rem, funs, st_2, effctx)
    elif (al_equal(hn, "__xa_par_vec") or al_equal(hn, "__xa_par_ref")):
        return xa_fncap_scan_loop(s1, funs, st_2, effctx)
    else:
        bh = xa_avl_get(hn, bnd)
        if (not (bh is None)):
            bv = tail(bh)
            if (pairp(bv) and al_equal(head(bv), "eff") and (xa_nth_safe(3, bv) is None)):
                _evok = xa_fncap_chk_evars_decl(nth(2, bv), nth(2, effctx), nth(1, effctx), ("calling " + hn))
                st1 = xa_fncap_st_evars(xa_fncap_st_mask(st_2, nth(1, bv)), nth(2, bv))
                return xa_fncap_scan_loop(s1, funs, st1, effctx)
            elif al_eq(bv, sym("local-lam")):
                return xa_fncap_scan_loop(s1, funs, st_2, effctx)
            else:
                return xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx)
        elif al_truthy(xa_extern_c_p(hn, nth(0, effctx))):
            return xa_fncap_scan_loop(s1, funs, xa_fncap_st_cap(st_2, "ffi"), effctx)
        else:
            frec = xa_sb_get_val(hn, funs)
            if (not (frec is None)):
                if al_num_eq(xa_list_len(args), nth(1, frec)):
                    st1 = xa_fncap_st_callee(st_2, hn)
                    idx = xa_nth_safe(6, effctx)
                    eps = (
                        (lambda epm: (None if (epm is None) else epm.get(hn)))(al_at(idx, 2))
                        if (not (idx is None))
                        else xa_fncap_callee_eff_params(hn, nth(0, effctx))
                    )
                    if (eps is None):
                        return xa_fncap_scan_loop(s1, funs, st1, effctx)
                    else:
                        pr = xa_fncap_scan_eff_args(hn, args, 0, eps, abnd, funs, nth(0, effctx), xa_nth_safe(3, effctx), st1, rem)
                        return xa_fncap_scan_loop(tail(pr), funs, head(pr), effctx)
                else:
                    return xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx)
            else:
                hk = xa_fncap_ho_kind(hn)
                cbt = (
                    xa_fncap_cb_target(args, bnd, funs, nth(0, effctx))
                    if (al_equal(hk, 0) or al_equal(hk, 3))
                    else None
                )
                if (not (cbt is None)):
                    return xa_fncap_scan_ho_cb(xa_bi_name(hn), cbt, args, bnd, rem, funs, xa_fncap_st_cap(st_2, xa_fncap_ho_req(hk)), effctx)
                elif (not (hk is None)):
                    return xa_fncap_scan_ho(hk, args, bnd, rem, funs, st_2, effctx)
                else:
                    bn = xa_bi_name(hn)
                    s2 = (
                        rem
                        if ((al_equal(bn, "null") or al_equal(bn, "not") or al_equal(bn, "functionp")) and
                            pairp(args) and
                            (tail(args) is None) and
                            symbolp(head(args)) and
                            al_truthy(xa_sb_has_p(" ?has_eff_bnd", bnd)) and
                            (not (xa_fncap_bnd_peff(str(head(args)), bnd) is None)))
                        else s1
                    )
                    return xa_fncap_scan_loop(s2, funs, xa_fncap_st_cap(st_2, xa_op_call_required_cap(hn, args)), effctx)

# Tests whether symbol name `nm` appears in a list of binding symbols `syms`.
def xa_fncap_sym_in_list_p(nm, syms):
    if (syms is None):
        return None
    elif (symbolp(head(syms)) and al_equal(str(head(syms)), nm)):
        return True
    else:
        return xa_fncap_sym_in_list_p(nm, tail(syms))

# Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders.
def xa_fncap_dup_bnd_p(nm, bnds, cnt):
    if (pairp(bnds) is None):
        return al_bool((cnt > 1))
    elif (pairp(head(bnds)) and
        symbolp(xa_mac_bnd_var(head(bnds))) and
        al_equal(str(xa_mac_bnd_var(head(bnds))), nm)):
        return xa_fncap_dup_bnd_p(nm, tail(bnds), (cnt + 1))
    else:
        return xa_fncap_dup_bnd_p(nm, tail(bnds), cnt)

# Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation.
def xa_fncap_lam_has_eff_param_p(rawps):
    if (pairp(rawps) is None):
        return None
    elif (pairp(head(rawps)) and
        pairp(tail(head(rawps))) and
        (not (xa_fncap_rawt_fn_eff(nth(1, head(rawps))) is None))):
        return True
    else:
        return xa_fncap_lam_has_eff_param_p(tail(rawps))

# Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries.
def xa_fncap_direct_push_let_rhss(bnds, in_lam, stk):
    if (bnds is None):
        return stk
    elif (pairp(bnds) is None):
        return sym("bad")
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return sym("bad")
        else:
            return xa_fncap_direct_push_let_rhss(tail(bnds), in_lam, cons(cons(nth(1, b), in_lam), stk))

# Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists.
def xa_fncap_direct_let_shadows_p(bnds, nm):
    if (bnds is None):
        return None
    elif (pairp(bnds) is None):
        return sym("bad")
    elif ((pairp(head(bnds)) is None) or (symbolp(xa_mac_bnd_var(head(bnds))) is None)):
        return sym("bad")
    elif al_equal(str(xa_mac_bnd_var(head(bnds))), nm):
        return True
    else:
        return xa_fncap_direct_let_shadows_p(tail(bnds), nm)

# Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack.
def xa_fncap_direct_push_letstar(bnds, body, nm, in_lam, stk):
    if (bnds is None):
        return xa_push_exprs_with(in_lam, stk, body)
    elif (pairp(bnds) is None):
        return sym("bad")
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None) or (symbolp(xa_mac_bnd_var(b)) is None)):
            return sym("bad")
        else:
            s1 = cons(cons(nth(1, b), in_lam), stk)
            if al_equal(str(xa_mac_bnd_var(b)), nm):
                return s1
            else:
                return xa_fncap_direct_push_letstar(tail(bnds), body, nm, in_lam, s1)

# Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
def xa_fncap_direct_push_cond(cls, in_lam, stk):
    if (cls is None):
        return stk
    elif ((pairp(cls) is None) or (pairp(head(cls)) is None) or (xa_proper_list_p(head(cls)) is None)):
        return sym("bad")
    else:
        return xa_fncap_direct_push_cond(tail(cls), in_lam, xa_push_exprs_with(in_lam, stk, head(cls)))

# Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
def xa_fncap_direct_push_case(cls, in_lam, stk):
    if (cls is None):
        return stk
    elif ((pairp(cls) is None) or (pairp(head(cls)) is None) or (xa_proper_list_p(head(cls)) is None)):
        return sym("bad")
    else:
        return xa_fncap_direct_push_case(tail(cls), in_lam, xa_push_exprs_with(in_lam, stk, tail(head(cls))))

# Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
# and never referenced outside direct same-level call head position `(nm arg ...)`.
def xa_fncap_var_direct_loop(stk, nm):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        expr = head(it)
        in_lam = tail(it)
        if symbolp(expr):
            if al_equal(str(expr), nm):
                return None
            else:
                return xa_fncap_var_direct_loop(rem, nm)
        elif (pairp(expr) is None):
            return xa_fncap_var_direct_loop(rem, nm)
        elif (xa_proper_list_p(expr) is None):
            return None
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, expr), nm)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_fncap_var_direct_loop(rem, nm)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        s1 = xa_fncap_direct_push_let_rhss(head(args), in_lam, rem)
                        sh = xa_fncap_direct_let_shadows_p(head(args), nm)
                        if (al_eq(s1, sym("bad")) or al_eq(sh, sym("bad"))):
                            return None
                        else:
                            return xa_fncap_var_direct_loop((s1 if al_truthy(sh) else xa_push_exprs_with(in_lam, s1, tail(args))), nm)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        s1 = xa_fncap_direct_push_letstar(head(args), tail(args), nm, in_lam, rem)
                        if al_eq(s1, sym("bad")):
                            return None
                        else:
                            return xa_fncap_var_direct_loop(s1, nm)
                elif al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (xa_proper_list_p(head(args)) is None)):
                        return None
                    else:
                        sh = xa_fncap_sym_in_list_p(nm, xa_pure_param_names(head(args), None))
                        s1 = cons(
                            cons(nth(1, args), in_lam),
                            (rem if al_truthy(sh) else xa_push_exprs_with(in_lam, rem, tail(tail(args))))
                        )
                        return xa_fncap_var_direct_loop(s1, nm)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if (pairp(args) is None):
                        return None
                    else:
                        lh = xa_parse_lambda_hdr(args)
                        if al_truthy(xa_fncap_sym_in_list_p(nm, nth(1, lh))):
                            return xa_fncap_var_direct_loop(rem, nm)
                        else:
                            return xa_fncap_var_direct_loop(xa_push_exprs_with(True, rem, nth(4, lh)), nm)
                elif al_equal(__xar_case_k, sym("cond")):
                    s1 = xa_fncap_direct_push_cond(args, in_lam, rem)
                    if al_eq(s1, sym("bad")):
                        return None
                    else:
                        return xa_fncap_var_direct_loop(s1, nm)
                elif al_equal(__xar_case_k, sym("case")):
                    if (pairp(args) is None):
                        return None
                    else:
                        s1 = xa_fncap_direct_push_case(tail(args), in_lam, cons(cons(head(args), in_lam), rem))
                        if al_eq(s1, sym("bad")):
                            return None
                        else:
                            return xa_fncap_var_direct_loop(s1, nm)
                elif al_equal(__xar_case_k, sym("if")) or al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("catch-return")) or al_equal(__xar_case_k, sym("return-val")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("with-arena")):
                    return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                else:
                    hn = str(hd)
                    if al_equal(hn, "__xa_vec_lit"):
                        return xa_fncap_var_direct_loop(rem, nm)
                    elif al_equal(hn, "__xa_setq"):
                        if ((pairp(args) is None) or (pairp(tail(args)) is None) or (symbolp(head(args)) is None)):
                            return None
                        elif al_equal(str(head(args)), nm):
                            return None
                        else:
                            return xa_fncap_var_direct_loop(cons(cons(nth(1, args), in_lam), rem), nm)
                    elif al_equal(hn, "__xa_uniq"):
                        if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                            return None
                        else:
                            return xa_fncap_var_direct_loop(cons(cons(nth(1, args), in_lam), rem), nm)
                    elif al_equal(hn, "__xa_while"):
                        return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                    elif al_equal(hn, nm):
                        if al_truthy(in_lam):
                            return None
                        else:
                            return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                    else:
                        return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)

# Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
# the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
# scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
def xa_fncap_scan_let_bnds(bnds, allb, body, obnd, nbnd, funs, st, stk, effctx):
    if (pairp(bnds) is None):
        return [nbnd, st, stk]
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, nbnd, funs, st, stk, effctx)
        else:
            v0 = head(b)
            rhs = nth(1, b)
            nm = str(xa_mac_bnd_var(b))
            if (symbolp(v0) and
                (not (v0 is None)) and
                (tail(tail(b)) is None) and
                al_truthy(xa_fncap_is_inline_lam_p(rhs)) and
                (xa_fncap_dup_bnd_p(nm, allb, 0) is None) and
                al_truthy((
                    lambda lh:
                        (
                            xa_fncap_var_direct_loop(xa_push_exprs_with(None, None, body), nm)
                            if (xa_fncap_lam_has_eff_param_p(nth(0, lh)) is None)
                            else None
                        )
                )(xa_parse_lambda_hdr(tail(rhs))))):
                lh = xa_parse_lambda_hdr(tail(rhs))
                lbnd = xa_fncap_bind_lam_params(nth(0, lh), xa_fncap_noret(obnd, effctx))
                st1 = (xa_fncap_st_uniq(st) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st)
                st2 = xa_fncap_st_uniq_bit(st1, (10 if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))) else 8))
                stk1 = xa_push_exprs_with(lbnd, stk, nth(4, lh))
                return xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, xa_avl_put(nm, sym("local-lam"), nbnd), funs, st2, stk1, effctx)
            else:
                return xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, obnd, funs, effctx), nbnd), funs, st, cons(cons(rhs, xa_fncap_noret(obnd, effctx)), stk), effctx)

# Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
# into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
def xa_fncap_scan_letstar_bnds(bnds, body, cbnd, funs, st, stk, effctx):
    if (pairp(bnds) is None):
        return [cbnd, st, stk]
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return xa_fncap_scan_letstar_bnds(tail(bnds), body, cbnd, funs, st, stk, effctx)
        else:
            v0 = head(b)
            rhs = nth(1, b)
            nm = str(xa_mac_bnd_var(b))
            tail_2 = tail(bnds)
            if (symbolp(v0) and
                (not (v0 is None)) and
                (tail(tail(b)) is None) and
                al_truthy(xa_fncap_is_inline_lam_p(rhs)) and
                al_truthy((
                    lambda lh:
                        (
                            (
                                lambda s0:
                                    (xa_fncap_var_direct_loop(s0, nm) if (not al_eq(s0, sym("bad"))) else None)
                            )(xa_fncap_direct_push_letstar(tail_2, body, nm, None, None))
                            if (xa_fncap_lam_has_eff_param_p(nth(0, lh)) is None)
                            else None
                        )
                )(xa_parse_lambda_hdr(tail(rhs))))):
                lh = xa_parse_lambda_hdr(tail(rhs))
                lbnd = xa_fncap_bind_lam_params(nth(0, lh), xa_fncap_noret(cbnd, effctx))
                st1 = (xa_fncap_st_uniq(st) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st)
                st2 = xa_fncap_st_uniq_bit(st1, (10 if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))) else 8))
                stk1 = xa_push_exprs_with(lbnd, stk, nth(4, lh))
                return xa_fncap_scan_letstar_bnds(tail_2, body, xa_avl_put(nm, sym("local-lam"), cbnd), funs, st2, stk1, effctx)
            else:
                return xa_fncap_scan_letstar_bnds(tail_2, body, xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, cbnd, funs, effctx), cbnd), funs, st, cons(cons(rhs, xa_fncap_noret(cbnd, effctx)), stk), effctx)

# Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`).
def xa_fncap_push_seq(bnd, stk, exprs, effctx):
    if ((xa_nth_safe(4, effctx) is None) or al_truthy(xa_sb_has_p(" ?noret", bnd))):
        return xa_push_exprs_with(bnd, stk, exprs)
    else:
        return xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, stk)

# Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
# non-final body expressions are marked outside return position (`?noret`).
def xa_fncap_push_cond_ret(cls, bnd, stk, effctx):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        s1 = (
            (
                cons(cons(head(cl), bnd), stk)
                if (tail(cl) is None)
                else cons(cons(head(cl), xa_fncap_noret(bnd, effctx)), xa_fncap_push_seq(bnd, stk, tail(cl), effctx))
            )
            if pairp(cl)
            else stk
        )
        return xa_fncap_push_cond_ret(tail(cls), bnd, s1, effctx)

# Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`).
def xa_fncap_push_case_ret(cls, bnd, stk, effctx):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_fncap_push_seq(bnd, stk, tail(cl), effctx) if pairp(cl) else stk)
        return xa_fncap_push_case_ret(tail(cls), bnd, s1, effctx)

# Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches.
def xa_fncap_push_if_ret(args, bnd, stk, effctx):
    if (pairp(args) is None):
        return stk
    else:
        skip_test = (
            (
                al_bool((not (xa_fncap_bnd_peff(str(head(args)), bnd) is None)))
                if al_truthy(xa_sb_has_p(" ?has_eff_bnd", bnd))
                else None
            )
            if symbolp(head(args))
            else None
        )
        if al_truthy(skip_test):
            return xa_fncap_push_exprs(bnd, stk, tail(args))
        else:
            return cons(cons(head(args), xa_fncap_noret(bnd, effctx)), xa_fncap_push_exprs(bnd, stk, tail(args)))

# Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type.
def xa_fncap_values_comps(rawret):
    if (pairp(rawret) and
        al_truthy(xa_proper_list_p(rawret)) and
        symbolp(head(rawret)) and
        al_equal(string_downcase(str(head(rawret))), "values")):
        return tail(rawret)
    else:
        return None

# Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
# declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
# component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
def xa_fncap_push_values_loop(args, idx, comps, bnd, nbnd, stk):
    if (pairp(args) is None):
        return stk
    else:
        return xa_fncap_push_values_loop(tail(args), (idx + 1), comps, bnd, nbnd, cons(
            cons(head(args), (nbnd if (xa_fncap_rawt_evars([xa_nth_safe(idx, comps)], None) is None) else bnd)),
            stk
        ))

# Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all.
def xa_fncap_push_values(args, bnd, rem, effctx):
    if (xa_nth_safe(4, effctx) is None):
        return xa_push_exprs_with(bnd, rem, args)
    else:
        return xa_fncap_push_values_loop(args, 0, xa_fncap_values_comps(xa_nth_safe(5, effctx)), bnd, xa_fncap_noret(bnd, effctx), rem)

# Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
# `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
def xa_fncap_scan_loop(stk, funs, st, effctx):
    if (stk is None):
        return st
    else:
        it = head(stk)
        rem = tail(stk)
        expr = head(it)
        bnd = tail(it)
        if symbolp(expr):
            nm = str(expr)
            bh = xa_avl_get(nm, bnd)
            if (bh is None):
                if (((al_len(nm) > 0) and
                        al_num_eq(al_at(nm, 0), 95) and
                        (al_equal(nm, "__xa_par_run") or al_equal(nm, "__xa_future"))) or
                    al_eq(expr, sym("pmap")) or
                    al_eq(expr, sym("pmap-vec")) or
                    al_eq(expr, sym("pfold"))):
                    raise RuntimeError(("Capability error: " + (nm + " cannot be used as first-class value (worker purity requires direct call)")))
                else:
                    st0 = xa_fncap_mark_uq_name(st, nm, effctx)
                    rc = ("ffi" if al_truthy(xa_extern_c_p(nm, nth(0, effctx))) else xa_op_required_cap(nm))
                    if (not (rc is None)):
                        return xa_fncap_scan_loop(rem, funs, xa_fncap_st_escbi(st0, nm, rc), effctx)
                    elif al_truthy(xa_sb_has_p(nm, funs)):
                        return xa_fncap_scan_loop(rem, funs, xa_fncap_st_escfn(st0, nm), effctx)
                    else:
                        return xa_fncap_scan_loop(rem, funs, st0, effctx)
            elif (xa_sb_has_p(" ?has_eff_bnd", bnd) is None):
                return xa_fncap_scan_loop(rem, funs, st, effctx)
            else:
                bv = tail(bh)
                if (pairp(bv) and
                    al_equal(head(bv), "eff") and
                    (xa_nth_safe(3, bv) is None) and
                    ((not al_equal(nth(1, bv), 0)) or (not (nth(2, bv) is None)))):
                    _evok = xa_fncap_chk_evars_decl(nth(2, bv), nth(2, effctx), nth(1, effctx), ("escaping " + nm))
                    retok = (
                        xa_fncap_evars_all_in_p(nth(2, bv), xa_nth_safe(4, effctx))
                        if (xa_sb_has_p(" ?noret", bnd) is None)
                        else None
                    )
                    st1 = xa_fncap_st_evars(xa_fncap_st_mask(st, nth(1, bv)), nth(2, bv))
                    return xa_fncap_scan_loop(rem, funs, (xa_fncap_st_escpv(st1, nm, head(xa_mask_to_caps(nth(1, bv)))) if (not al_equal(nth(1, bv), 0)) else (st1 if al_truthy(retok) else xa_fncap_st_escpv(st1, nm, "dyn"))), effctx)
                else:
                    return xa_fncap_scan_loop(rem, funs, st, effctx)
        elif (pairp(expr) is None):
            return xa_fncap_scan_loop(rem, funs, st, effctx)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_fncap_scan_loop(xa_push_exprs_with(bnd, rem, expr), funs, xa_fncap_st_ind(st), effctx)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_fncap_scan_loop(rem, funs, st, effctx)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_scan_loop(rem, funs, st, effctx)
                    else:
                        bnds = head(args)
                        body = tail(args)
                        lr = xa_fncap_scan_let_bnds(bnds, bnds, body, bnd, bnd, funs, st, rem, effctx)
                        return xa_fncap_scan_loop(xa_fncap_push_seq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_scan_loop(rem, funs, st, effctx)
                    else:
                        body = tail(args)
                        lr = xa_fncap_scan_letstar_bnds(head(args), body, bnd, funs, st, rem, effctx)
                        return xa_fncap_scan_loop(xa_fncap_push_seq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
                elif al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_fncap_scan_loop(rem, funs, st, effctx)
                    else:
                        _uqok = xa_chk_binder_uniq_loop(head(args))
                        _nvok = xa_chk_binder_not_values_loop(head(args))
                        nbnd = xa_sym_set_add_list(xa_pure_param_names(head(args), None), bnd)
                        st1 = (xa_fncap_st_uniq_bit(st, 10) if al_truthy(xa_pure_typed_binder_p(head(args))) else st)
                        s1 = cons(
                            cons(nth(1, args), xa_fncap_noret(bnd, effctx)),
                            xa_fncap_push_seq(nbnd, rem, tail(tail(args)), effctx)
                        )
                        return xa_fncap_scan_loop(s1, funs, st1, effctx)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if (pairp(args) is None):
                        return xa_fncap_scan_loop(rem, funs, st, effctx)
                    else:
                        lh = xa_parse_lambda_hdr(args)
                        _rtok = (
                            raise_err("Type error: uniqueness annotation ! is not supported in lambda return type")
                            if (al_truthy(nth(2, lh)) and al_truthy(xa_lam_ret_has_uniq_p(nth(3, lh))))
                            else True
                        )
                        _lhok = xa_chk_lam_hdr_types(lh)
                        nbnd = xa_sym_set_add_list(nth(1, lh), bnd)
                        st1 = (xa_fncap_st_uniq(st) if al_truthy(xa_uq_ps_has_uniq_p(nth(0, lh))) else st)
                        st2 = xa_fncap_st_uniq_bit(st1, (10 if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))) else 8))
                        return xa_fncap_scan_loop(rem, funs, xa_fncap_st_esclam(st2, nbnd, nth(4, lh)), effctx)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_fncap_scan_loop(xa_fncap_push_cond_ret(args, bnd, rem, effctx), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("case")):
                    if (pairp(args) is None):
                        return xa_fncap_scan_loop(rem, funs, st, effctx)
                    else:
                        s1 = cons(cons(head(args), xa_fncap_noret(bnd, effctx)), rem)
                        return xa_fncap_scan_loop(xa_fncap_push_case_ret(tail(args), bnd, s1, effctx), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("if")):
                    return xa_fncap_scan_loop(xa_fncap_push_if_ret(args, bnd, rem, effctx), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("catch-return")):
                    return xa_fncap_scan_loop(xa_fncap_push_seq(bnd, rem, args, effctx), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("or")):
                    return xa_fncap_scan_loop(xa_fncap_push_exprs(bnd, rem, args), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("return-val")):
                    return xa_fncap_scan_loop(xa_fncap_push_exprs(xa_fncap_noret(bnd, effctx), rem, args), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("values")):
                    return xa_fncap_scan_loop(xa_fncap_push_values(args, bnd, rem, effctx), funs, st, effctx)
                elif al_equal(__xar_case_k, sym("with-arena")):
                    return xa_fncap_scan_loop(xa_fncap_push_seq(bnd, rem, args, effctx), funs, xa_fncap_st_uniq(st), effctx)
                else:
                    hn = str(hd)
                    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                        if al_equal(hn, "__xa_vec_lit"):
                            return xa_fncap_scan_loop(rem, funs, st, effctx)
                        elif al_equal(hn, "__xa_setq"):
                            s1 = (cons(cons(nth(1, args), xa_fncap_noret(bnd, effctx)), rem) if pairp(tail(args)) else rem)
                            return xa_fncap_scan_loop(s1, funs, xa_fncap_st_uniq_bit(st, 4), effctx)
                        elif (al_truthy(xa_nt_cast_head_p(hn)) and pairp(tail(args))):
                            return xa_fncap_scan_loop(cons(cons(nth(1, args), bnd), rem), funs, st, effctx)
                        elif al_equal(hn, "__xa_uniq"):
                            s1 = (cons(cons(nth(1, args), bnd), rem) if pairp(tail(args)) else rem)
                            b1 = (1 if (pairp(args) and (not (head(args) is None))) else 0)
                            b2 = (2 if (pairp(tail(args)) and pairp(tail(tail(args)))) else 0)
                            bits = (8 | (b1 | b2))
                            st1 = xa_fncap_st_uniq_bit(st, bits)
                            return xa_fncap_scan_loop(s1, funs, st1, effctx)
                        elif al_equal(hn, "__xa_while"):
                            return xa_fncap_scan_loop(xa_push_exprs_with(xa_fncap_noret(bnd, effctx), rem, args), funs, st, effctx)
                        else:
                            return xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx)
                    else:
                        return xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx)

# Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning.
def xa_fncap_targs_lams(targs, acc):
    if (targs is None):
        return acc
    else:
        ta = head(targs)
        return xa_fncap_targs_lams(tail(targs), (cons(nth(4, ta), acc) if al_eq(nth(3, ta), sym("lam")) else acc))

# Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
# a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
def xa_fncap_escbis_mask(escbis, stypes, mask):
    if (escbis is None):
        return mask
    else:
        rc = ("ffi" if al_truthy(xa_extern_c_p(head(escbis), stypes)) else xa_op_required_cap(head(escbis)))
        return xa_fncap_escbis_mask(tail(escbis), stypes, (mask if (rc is None) else (mask | xa_cap_one_mask(rc))))

# Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
# args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
def xa_fncap_analyze_lam_work(work, funs, caps, ind, effesc, callist, escfns, pmapfns, pmaplams, escbis, hasu, targs, evars, esclams, effctx):
    if (work is None):
        return [caps, ind, effesc, callist, escfns, pmapfns, pmaplams, escbis, hasu, targs, evars, esclams]
    else:
        lam = head(work)
        nbnd = nth(0, lam)
        lbody = nth(1, lam)
        lst = xa_fncap_scan_loop(xa_push_exprs_with(nbnd, None, lbody), funs, xa_fncap_st_new(0), effctx)
        nwork0 = xa_append_fast(nth(6, lst), tail(work))
        nwork = xa_fncap_targs_lams(nth(11, lst), nwork0)
        return xa_fncap_analyze_lam_work(nwork, funs, (nth(0, lst) | caps), (ind if al_truthy(ind) else nth(3, lst)), (effesc if al_truthy(effesc) else nth(4, lst)), xa_fncap_union_caps(nth(2, lst), callist), xa_fncap_union_caps(nth(5, lst), escfns), xa_fncap_union_caps(nth(7, lst), pmapfns), xa_append_fast(nth(8, lst), pmaplams), xa_fncap_union_caps(nth(9, lst), escbis), (hasu | nth(10, lst)), xa_append_fast(nth(11, lst), targs), xa_fncap_union_caps(nth(12, lst), evars), xa_append_fast(nth(6, lst), esclams), effctx)

# Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
# container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
# and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
def xa_fncap_analyze_targs_loop(todo, funs, effctx, ind, effesc, escfns, pmapfns, pmaplams, escbis, hasu, esclams, acc):
    if (todo is None):
        return [ind, pmapfns, pmaplams, hasu, reverse(acc), effesc, escfns, escbis, esclams]
    else:
        ta = head(todo)
        kind = nth(3, ta)
        if al_eq(kind, sym("lam")):
            lr = xa_fncap_analyze_lam_work([nth(4, ta)], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, effctx)
            ntodo = xa_append_fast(nth(9, lr), tail(todo))
            nta = [nth(0, ta), nth(1, ta), nth(2, ta), sym("lamrec"), lr, xa_nth_safe(5, ta)]
            return xa_fncap_analyze_targs_loop(ntodo, funs, effctx, (ind if al_truthy(ind) else nth(1, lr)), (effesc if al_truthy(effesc) else nth(2, lr)), xa_fncap_union_caps(nth(4, lr), escfns), xa_fncap_union_caps(nth(5, lr), pmapfns), xa_append_fast(nth(6, lr), pmaplams), xa_fncap_union_caps(nth(7, lr), escbis), (hasu | nth(8, lr)), xa_append_fast(nth(11, lr), esclams), cons(nta, acc))
        else:
            return xa_fncap_analyze_targs_loop(tail(todo), funs, effctx, ind, effesc, escfns, pmapfns, pmaplams, escbis, hasu, esclams, cons(ta, acc))

# Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
# their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
def xa_fncap_analyze_lams(lams, funs, caps, ind, callist, escfns, pmapfns, pmaplams, hasu, targs, effctx, acc):
    if (lams is None):
        return [caps, ind, callist, escfns, pmapfns, pmaplams, hasu, reverse(acc), targs]
    else:
        r0 = xa_fncap_analyze_lam_work([head(lams)], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, effctx)
        tr = (
            [None, None, None, 0, None, None, None, None, None]
            if (nth(9, r0) is None)
            else xa_fncap_analyze_targs_loop(nth(9, r0), funs, effctx, None, None, None, None, None, None, 0, None, None)
        )
        atargs = nth(4, tr)
        r = [
            nth(0, r0),
            al_or(nth(1, r0), lambda: nth(0, tr)),
            al_or(nth(2, r0), lambda: nth(5, tr)),
            nth(3, r0),
            xa_fncap_union_caps(nth(6, tr), nth(4, r0)),
            xa_fncap_union_caps(nth(1, tr), nth(5, r0)),
            xa_append_fast(nth(2, tr), nth(6, r0)),
            xa_fncap_union_caps(nth(7, tr), nth(7, r0)),
            (nth(8, r0) | nth(3, tr)),
            atargs,
            nth(10, r0)
        ]
        return xa_fncap_analyze_lams(tail(lams), funs, (nth(0, r) | caps), (ind if al_truthy(ind) else nth(1, r)), xa_fncap_union_caps(nth(3, r), callist), xa_fncap_union_caps(nth(4, r), escfns), xa_fncap_union_caps(nth(5, r), pmapfns), xa_append_fast(nth(6, r), pmaplams), (hasu | nth(8, r)), xa_append_fast(atargs, targs), effctx, cons(r, acc))

# Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
# (forcing conservative `ind`).
def xa_fncap_has_unknown_ext_p(deps, funs, globs):
    if (deps is None):
        return None
    else:
        d = head(deps)
        frec = xa_sb_get_val(d, funs)
        if ((not (frec is None)) and (nth(3, frec) is None) and (xa_fncap_ext_lookup(d, globs) is None)):
            return True
        else:
            return xa_fncap_has_unknown_ext_p(tail(deps), funs, globs)

# Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
# preserving all nested typed-effect arguments for capability propagation and checking.
def xa_fncap_collect_plams_loop(todo, funs, ind, pmapfns, pelams, hasu, ptargs, effctx):
    if (todo is None):
        return [ind, pmapfns, pelams, hasu, ptargs]
    else:
        pr = xa_fncap_analyze_lams(todo, funs, 0, None, None, None, None, None, 0, None, effctx, None)
        return xa_fncap_collect_plams_loop(nth(5, pr), funs, (ind if al_truthy(ind) else nth(1, pr)), xa_fncap_union_caps(nth(4, pr), pmapfns), xa_append_fast(nth(7, pr), pelams), (hasu | nth(6, pr)), xa_append_fast(nth(8, pr), ptargs), effctx)

# Pushes a function body onto the scan stack, marking every form but the last as outside return position:
# only the value the function actually returns is published by its declared return type, so a callback
# escaping into an earlier statement is not covered by the return type's effect variables.
def xa_fncap_push_body_loop(bnd, nbnd, exprs, acc):
    if (pairp(exprs) is None):
        return acc
    elif (pairp(tail(exprs)) is None):
        return cons(cons(head(exprs), bnd), acc)
    else:
        return xa_fncap_push_body_loop(bnd, nbnd, tail(exprs), cons(cons(head(exprs), nbnd), acc))

# Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
# variable in its return type (then no escape is ever covered and the marker would only cost work).
def xa_fncap_push_body(bnd, exprs, effctx):
    if (xa_nth_safe(4, effctx) is None):
        return xa_push_exprs_with(bnd, None, exprs)
    else:
        return xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, None)

# Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record.
def xa_fncap_scan_exprs(exprs, bnd0, funs, globs, effctx):
    st0 = xa_fncap_scan_loop(xa_fncap_push_body(bnd0, exprs, effctx), funs, xa_fncap_st_new(0), effctx)
    if ((nth(6, st0) is None) and (nth(8, st0) is None) and (nth(11, st0) is None)):
        prop0 = xa_fncap_union_caps(xa_trdyn_drop_thunks(nth(5, st0), None), nth(2, st0))
        own_ind = xa_fncap_ind_join(nth(3, st0), (True if al_truthy(xa_fncap_has_unknown_ext_p(prop0, funs, globs)) else None))
        return [
            nth(0, st0),
            own_ind,
            prop0,
            nth(4, st0),
            nth(5, st0),
            None,
            nth(7, st0),
            None,
            nth(9, st0),
            nth(10, st0),
            None
        ]
    else:
        tr = xa_fncap_analyze_targs_loop(nth(11, st0), funs, effctx, None, None, None, None, None, None, 0, None, None)
        all_elam_raw = xa_append_fast(nth(8, tr), nth(6, st0))
        er = xa_fncap_analyze_lams(all_elam_raw, funs, 0, None, None, None, None, None, 0, None, effctx, None)
        all_plams = xa_append_fast(nth(2, tr), xa_append_fast(nth(8, st0), nth(5, er)))
        pr = xa_fncap_collect_plams_loop(all_plams, funs, None, None, None, 0, None, effctx)
        all_targs = xa_append_fast(nth(4, tr), xa_append_fast(nth(8, er), nth(4, pr)))
        all_effesc = al_or(nth(4, st0), lambda: nth(5, tr))
        all_escfns = xa_fncap_union_caps(nth(6, tr), nth(5, st0))
        all_escbis = xa_fncap_union_caps(nth(7, tr), nth(9, st0))
        prop0 = xa_fncap_union_caps(xa_trdyn_drop_thunks(nth(3, er), None), xa_fncap_union_caps(nth(2, er), xa_fncap_union_caps(xa_trdyn_drop_thunks(all_escfns, None), nth(2, st0))))
        own_ind = xa_fncap_ind_join(nth(3, st0), xa_fncap_ind_join(nth(1, er), xa_fncap_ind_join(nth(0, tr), xa_fncap_ind_join(nth(0, pr), (True if al_truthy(xa_fncap_has_unknown_ext_p(prop0, funs, globs)) else None)))))
        caps0 = (xa_fncap_escbis_mask(nth(7, tr), nth(0, effctx), 0) | (nth(0, er) | nth(0, st0)))
        all_pfns = xa_fncap_union_caps(nth(1, tr), xa_fncap_union_caps(nth(1, pr), xa_fncap_union_caps(nth(4, er), nth(7, st0))))
        hasu = (nth(10, st0) | (nth(6, er) | (nth(3, tr) | nth(3, pr))))
        return [
            caps0,
            own_ind,
            prop0,
            all_effesc,
            all_escfns,
            nth(7, er),
            all_pfns,
            nth(2, pr),
            all_escbis,
            hasu,
            all_targs
        ]

# Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
# is allowed exactly when the function's declared return type publishes that effect to its caller.
def xa_fncap_rawt_evars(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            ev = xa_eff_token_name(x)
            return xa_fncap_rawt_evars(rem, (xa_fncap_add_cap(ev, acc) if stringp(ev) else acc))
        elif pairp(x):
            return xa_fncap_rawt_evars(cons(head(x), cons(tail(x), rem)), acc)
        else:
            return xa_fncap_rawt_evars(rem, acc)

# Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token.
def xa_fncap_rawt_has_evar_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if stringp(xa_eff_token_name(x)):
                return True
            else:
                return xa_fncap_rawt_has_evar_p(rem)
        elif pairp(x):
            return xa_fncap_rawt_has_evar_p(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_fncap_rawt_has_evar_p(rem)

# True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`).
def xa_fncap_rawps_has_pair_p(ps):
    if (ps is None):
        return None
    elif pairp(head(ps)):
        return True
    else:
        return xa_fncap_rawps_has_pair_p(tail(ps))

# Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism.
def xa_fncap_index_stypes(ks, stypes, gfn, fneff, retp):
    if (ks is None):
        return [gfn, fneff, retp]
    else:
        k = head(ks)
        n = al_len(k)
        if ((n >= 6) and al_truthy(string_eq_at(k, 0, " ?gfn:"))):
            fn = al_sub(k, 6, n)
            g = stypes.get(k)
            nretp = (retp if (al_truthy(retp) or (tail(g) is None)) else xa_fncap_rawt_has_evar_p([tail(g)]))
            return xa_fncap_index_stypes(tail(ks), stypes, map_put(gfn, fn, g), fneff, nretp)
        elif ((n >= 12) and al_truthy(string_eq_at(k, 0, " ?fneffdecl:"))):
            return xa_fncap_index_stypes(tail(ks), stypes, gfn, map_put(fneff, al_sub(k, 12, n), stypes.get(k)), retp)
        else:
            return xa_fncap_index_stypes(tail(ks), stypes, gfn, fneff, retp)

# Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types.
def xa_fncap_build_epm(ks, gfn, fneff, acc):
    if (ks is None):
        return acc
    else:
        fn = head(ks)
        rawps = head(gfn.get(fn))
        if al_truthy(xa_fncap_rawps_has_pair_p(rawps)):
            eps = xa_fncap_eff_params_loop(rawps, 0, (None if (fneff is None) else fneff.get(fn)), None)
            return xa_fncap_build_epm(tail(ks), gfn, fneff, (acc if (eps is None) else map_put(acc, fn, eps)))
        else:
            return xa_fncap_build_epm(tail(ks), gfn, fneff, acc)

# Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`.
def xa_fncap_build_idx(stypes, upstr):
    if ((stypes is None) or
        ((xa_sb_has_p(" ?has_gen", stypes) is None) and
            (xa_sb_has_p(" ?has_fneffdecl", stypes) is None))):
        return [None, None, None, None, upstr]
    else:
        ir = xa_fncap_index_stypes(map_keys(stypes), stypes, {}, {}, None)
        gfn0 = nth(0, ir)
        fneff0 = nth(1, ir)
        retp = nth(2, ir)
        gfn = (None if al_num_eq(al_len(gfn0), 0) else gfn0)
        fneff = (None if al_num_eq(al_len(fneff0), 0) else fneff0)
        epm0 = (None if (gfn is None) else xa_fncap_build_epm(map_keys(gfn), gfn, fneff, {}))
        epm = (None if ((epm0 is None) or al_num_eq(al_len(epm0), 0)) else epm0)
        return [gfn, fneff, epm, retp, upstr]

# Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`.
def xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx):
    frec = xa_sb_get_val(fn, funs)
    if ((frec is None) or (nth(3, frec) is None)):
        return None
    else:
        params = nth(2, frec)
        body = nth(3, frec)
        gfn = (None if (fidx is None) else al_at(fidx, 0))
        fneff = (None if (fidx is None) else al_at(fidx, 1))
        ghit = ((None if (gfn is None) else gfn.get(fn)) if (not (fidx is None)) else (None if (stypes is None) else xa_sb_get_val((" ?gfn:" + fn), stypes)))
        rawps = (None if (ghit is None) else head(ghit))
        bnd0 = xa_fncap_init_bnd(params, rawps, None)
        efdecl = ((None if (fneff is None) else fneff.get(fn)) if (not (fidx is None)) else (None if ((stypes is None) or (xa_sb_has_p(" ?has_fneffdecl", stypes) is None)) else xa_sb_get_val((" ?fneffdecl:" + fn), stypes)))
        efset = (None if (efdecl is None) else xa_str_list_to_avl(efdecl, None))
        retefs = (
            None
            if ((ghit is None) or (tail(ghit) is None) or ((not (fidx is None)) and (al_at(fidx, 3) is None)))
            else xa_fncap_rawt_evars([tail(ghit)], None)
        )
        effctx = [stypes, fn, efset, notc, retefs, (None if (ghit is None) else tail(ghit)), fidx]
        rec = xa_fncap_scan_exprs(body, bnd0, funs, globs, effctx)
        chit = xa_sb_get(fn, fncaps)
        cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
        dcaps = (None if (cspec is None) else head(cspec))
        rec1 = (
            (
                lambda c1:
                    [
                        c1,
                        nth(1, rec),
                        nth(2, rec),
                        nth(3, rec),
                        nth(4, rec),
                        nth(5, rec),
                        nth(6, rec),
                        nth(7, rec),
                        nth(8, rec),
                        nth(9, rec),
                        nth(10, rec)
                    ]
            )((256 | nth(0, rec)))
            if al_truthy(xa_str_in_list_p("dyn", dcaps))
            else rec
        )
        return cons(rec1, al_bool((not (tail(tail(tail(tail(frec)))) is None))))

# True when a scanned function summary may need post-typecheck let/lambda annotation stripping.
def xa_fncap_rec_needs_la_p(rec1, has5):
    return (
        has5
        if al_truthy(has5)
        else (
            al_bool((not al_num_eq((nth(9, rec1) & 10), 0))) or
            (
                al_bool((not (nth(5, rec1) is None))) or
                (al_bool((not (nth(7, rec1) is None))) or al_bool((not (nth(10, rec1) is None))))
            )
        )
    )

# Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets.
def xa_fncap_init_info_seq(names, fncaps, funs, globs, stypes, notc, fidx, tbl, depnames, hasu, uqfns, lafns, sqfns):
    if (names is None):
        return [tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)]
    else:
        fn = head(names)
        r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx)
        if (r is None):
            return xa_fncap_init_info_seq(tail(names), fncaps, funs, globs, stypes, notc, fidx, tbl, depnames, hasu, uqfns, lafns, sqfns)
        else:
            rec1 = head(r)
            has5 = tail(r)
            h = nth(9, rec1)
            ndep = (depnames if ((nth(2, rec1) is None) and (nth(10, rec1) is None)) else cons(fn, depnames))
            nuq = (map_put(uqfns, fn, True) if al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)) else uqfns)
            nla = (cons(fn, lafns) if al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)) else lafns)
            nsq = (sqfns if al_num_eq((h & 4), 0) else cons(fn, sqfns))
            return xa_fncap_init_info_seq(tail(names), fncaps, funs, globs, stypes, notc, fidx, xa_sb_put(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq)

# Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries.
def xa_fncap_init_chunk_loop(names, fncaps, funs, globs, stypes, notc, fidx, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx)
        if (r is None):
            return xa_fncap_init_chunk_loop(tail(names), fncaps, funs, globs, stypes, notc, fidx, acc)
        else:
            rec1 = head(r)
            has5 = tail(r)
            return xa_fncap_init_chunk_loop(tail(names), fncaps, funs, globs, stypes, notc, fidx, cons(
                (cons(sym("deep"), fn) if al_truthy(xa_ast_exceeds_depth_p(rec1, 200)) else [fn, rec1, has5]),
                acc
            ))

# `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`.
def xa_fncap_init_chunk_worker(task):
    return xa_fncap_init_chunk_loop(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4), al_at(task, 5), al_at(task, 6), None)

# Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`.
def xa_fncap_mk_init_tasks(chunks, fncaps, funs, globs, stypes, notc, fidx, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_fncap_mk_init_tasks(tail(chunks), fncaps, funs, globs, stypes, notc, fidx, cons([head(chunks), fncaps, funs, globs, stypes, notc, fidx], acc))

# Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order.
def xa_fncap_merge_init_items(items, tbl, depnames, hasu, uqfns, lafns, sqfns, fncaps, funs, globs, stypes, notc, fidx):
    if (items is None):
        return [tbl, depnames, hasu, uqfns, lafns, sqfns]
    else:
        it = head(items)
        if al_eq(head(it), sym("deep")):
            fn = tail(it)
            r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx)
            rec1 = head(r)
            has5 = tail(r)
            h = nth(9, rec1)
            ndep = (depnames if ((nth(2, rec1) is None) and (nth(10, rec1) is None)) else cons(fn, depnames))
            nuq = (map_put(uqfns, fn, True) if al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)) else uqfns)
            nla = (cons(fn, lafns) if al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)) else lafns)
            nsq = (sqfns if al_num_eq((h & 4), 0) else cons(fn, sqfns))
            return xa_fncap_merge_init_items(tail(items), xa_sb_put(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx)
        else:
            fn = nth(0, it)
            rec1 = nth(1, it)
            has5 = nth(2, it)
            h = nth(9, rec1)
            ndep = (depnames if ((nth(2, rec1) is None) and (nth(10, rec1) is None)) else cons(fn, depnames))
            nuq = (map_put(uqfns, fn, True) if al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)) else uqfns)
            nla = (cons(fn, lafns) if al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)) else lafns)
            nsq = (sqfns if al_num_eq((h & 4), 0) else cons(fn, sqfns))
            return xa_fncap_merge_init_items(tail(items), xa_sb_put(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx)

# Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order.
def xa_fncap_merge_init_vec(res_vec, idx, n, tbl, depnames, hasu, uqfns, lafns, sqfns, fncaps, funs, globs, stypes, notc, fidx):
    if (idx >= n):
        return [tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)]
    else:
        m = xa_fncap_merge_init_items(al_at(res_vec, idx), tbl, depnames, hasu, uqfns, lafns, sqfns, fncaps, funs, globs, stypes, notc, fidx)
        return xa_fncap_merge_init_vec(res_vec, al_wrap((idx + 1)), n, nth(0, m), nth(1, m), nth(2, m), nth(3, m), nth(4, m), nth(5, m), fncaps, funs, globs, stypes, notc, fidx)

# Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
# `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
def xa_fncap_init_info_par(names, fncaps, funs, globs, stypes, notc, fidx, sb):
    n = xa_list_len(names)
    if ((sb is None) and (n >= 1024)):
        nw = 8
        chunks = xa_o2_split_names_loop(names, nw, al_wrap((n // nw)), (n % nw), None)
        tasks = xa_fncap_mk_init_tasks(chunks, fncaps, funs, globs, stypes, notc, fidx, None)
        rv = pmap_vec(xa_fncap_init_chunk_worker, tasks)
        return xa_fncap_merge_init_vec(rv, 0, al_len(rv), {}, None, 0, {}, None, None, fncaps, funs, globs, stypes, notc, fidx)
    else:
        return xa_fncap_init_info_seq(names, fncaps, funs, globs, stypes, notc, fidx, {}, None, 0, {}, None, None)

# Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
# params in `bnd0`) and tracks uniqueness/typed-binder usage.
def xa_fncap_init_info(names, fncaps, funs, globs, stypes, tbl, depnames, hasu, notc):
    fidx = xa_fncap_build_idx(stypes, None)
    r = xa_fncap_init_info_seq(names, fncaps, funs, globs, stypes, notc, fidx, ({} if (tbl is None) else tbl), depnames, hasu, {}, None, None)
    return [nth(0, r), nth(1, r), nth(2, r)]

# Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`.
def xa_fncap_merge_deps(deps, info, globs, mask):
    if (deps is None):
        return mask
    else:
        d = head(deps)
        irec = xa_sb_get_val(d, info)
        if (not (irec is None)):
            return xa_fncap_merge_deps(tail(deps), info, globs, (nth(0, irec) | mask))
        else:
            xhit = xa_fncap_ext_lookup(d, globs)
            if (xhit is None):
                return xa_fncap_merge_deps(tail(deps), info, globs, mask)
            else:
                return xa_fncap_merge_deps(tail(deps), info, globs, (tail(xhit) | mask))

# Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments.
def xa_fncap_targ_mask_work(stk, info, globs, stypes, acc):
    if (stk is None):
        return acc
    else:
        ta = head(stk)
        rem = tail(stk)
        kind = nth(3, ta)
        aval = nth(4, ta)
        if al_eq(kind, sym("fn")):
            return xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | xa_fncap_fn_mask(aval, info, globs)))
        elif al_eq(kind, sym("bi")):
            return xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | tail(aval)))
        elif al_eq(kind, sym("peff")):
            return xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | nth(1, aval)))
        elif al_eq(kind, sym("lamrec")):
            m1 = xa_fncap_merge_deps(nth(3, aval), info, globs, nth(0, aval))
            m2 = xa_fncap_merge_deps(xa_trdyn_drop_thunks(nth(4, aval), None), info, globs, m1)
            nrem = xa_append_fast(nth(9, aval), rem)
            return xa_fncap_targ_mask_work(nrem, info, globs, stypes, (acc | m2))
        else:
            return xa_fncap_targ_mask_work(rem, info, globs, stypes, acc)

# Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
# arguments) passes an unchecked dynamic value (`'dyn`).
def xa_fncap_targs_has_dyn_p(stk):
    if (stk is None):
        return None
    else:
        ta = head(stk)
        kind = nth(3, ta)
        if al_eq(kind, sym("dyn")):
            return True
        elif al_eq(kind, sym("lamrec")):
            return xa_fncap_targs_has_dyn_p(xa_append_fast(nth(9, nth(4, ta)), tail(stk)))
        else:
            return xa_fncap_targs_has_dyn_p(tail(stk))

# Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`).
def xa_fncap_targs_has_poly_or_ind_p(stk, funs, info, globs, stypes):
    if (stk is None):
        return None
    else:
        ta = head(stk)
        rem = tail(stk)
        kind = nth(3, ta)
        aval = nth(4, ta)
        if al_eq(kind, sym("dyn")):
            return True
        elif (al_eq(kind, sym("peff")) and (not (nth(2, aval) is None))):
            return True
        elif al_eq(kind, sym("fn")):
            irec = xa_sb_get_val(aval, info)
            if (((not (stypes is None)) and (not (xa_sb_get_val((" ?fneffdecl:" + aval), stypes) is None))) or
                al_truthy(xa_fncap_unknown_ext_p(aval, funs, info, globs)) or
                ((not (irec is None)) and al_truthy(nth(1, irec)))):
                return True
            else:
                return xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes)
        elif al_eq(kind, sym("lamrec")):
            if (al_truthy(nth(1, aval)) or (not (nth(10, aval) is None))):
                return True
            else:
                return xa_fncap_targs_has_poly_or_ind_p(xa_append_fast(nth(9, aval), rem), funs, info, globs, stypes)
        else:
            return xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes)

# Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`.
def xa_fncap_merge_targs(targs, fncaps, info, globs, stypes, mask):
    if (targs is None):
        return mask
    else:
        ta = head(targs)
        callee = nth(0, ta)
        eevars = nth(2, ta)
        cdecl = (
            None
            if ((eevars is None) or (stypes is None))
            else xa_sb_get_val((" ?fneffdecl:" + callee), stypes)
        )
        prop = al_or(
            xa_fncap_any_in_list_p(eevars, cdecl),
            lambda: (xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs) if (not (eevars is None)) else None)
        )
        if al_truthy(prop):
            am = xa_fncap_targ_mask_work([ta], info, globs, stypes, 0)
            return xa_fncap_merge_targs(tail(targs), fncaps, info, globs, stypes, (mask | am))
        else:
            return xa_fncap_merge_targs(tail(targs), fncaps, info, globs, stypes, mask)

# Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`.
def xa_fncap_check_targs_loop(fn, effdecl_set, targs, funs, fncaps, info, globs, stypes):
    if (targs is None):
        return True
    else:
        ta = head(targs)
        callee = nth(0, ta)
        emask = nth(1, ta)
        eevars = nth(2, ta)
        kind = nth(3, ta)
        aval = nth(4, ta)
        amask = xa_fncap_targ_mask_work([ta], info, globs, stypes, 0)
        if (eevars is None):
            if (not al_equal((amask & emask), amask)):
                raise RuntimeError(("Capability error in " + (fn + (": argument to " + (callee + (" has effect " + (xa_fncap_fmt_mask(amask) + (" exceeding expected " + xa_fncap_fmt_mask(emask)))))))))
            elif al_truthy(xa_fncap_targs_has_poly_or_ind_p([ta], funs, info, globs, stypes)):
                raise RuntimeError(("Capability error in " + (fn + (": polymorphic or dynamic effect argument to " + (callee + (" exceeds expected " + xa_fncap_fmt_mask(emask)))))))
            else:
                return xa_fncap_check_targs_loop(fn, effdecl_set, tail(targs), funs, fncaps, info, globs, stypes)
        else:
            cdecl = (None if (stypes is None) else xa_sb_get_val((" ?fneffdecl:" + callee), stypes))
            prop = al_or(
                xa_fncap_any_in_list_p(eevars, cdecl),
                lambda: xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs)
            )
            _evok = (xa_fncap_chk_evars_decl(nth(2, aval), effdecl_set, fn, ("call to " + callee)) if (al_eq(kind, sym("peff")) and al_truthy(prop)) else (xa_fncap_chk_evars_decl(nth(10, aval), effdecl_set, fn, ("call to " + callee)) if (al_eq(kind, sym("lamrec")) and al_truthy(prop) and (not (nth(10, aval) is None))) else True))
            return xa_fncap_check_targs_loop(fn, effdecl_set, tail(targs), funs, fncaps, info, globs, stypes)

# Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects).
def xa_fncap_targs_dyn_ee_p(targs, funs, fncaps, info, globs, stypes):
    if (targs is None):
        return None
    else:
        ta = head(targs)
        callee = nth(0, ta)
        eevars = nth(2, ta)
        if ((not (eevars is None)) and
            al_truthy(xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs)) and
            ((not al_equal(xa_fncap_targ_mask_work([ta], info, globs, stypes, 0), 0)) or
                al_truthy(xa_fncap_targs_has_poly_or_unk_p([ta], funs, info, globs)))):
            return True
        else:
            return xa_fncap_targs_dyn_ee_p(tail(targs), funs, fncaps, info, globs, stypes)

# Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
# becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
# parameter whose effect variable the callee publishes in its declared return type, so the callable may come
# back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
# so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
# an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
# Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
# worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
# arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
def xa_fncap_targs_cont_ee_p(targs, encl, funs, info, globs, stypes):
    if (targs is None):
        return None
    else:
        ta = head(targs)
        cont = al_bool((not (xa_nth_safe(5, ta) is None)))
        if ((al_truthy(cont) or al_truthy(xa_fncap_ret_pubs_evars_p(nth(0, ta), nth(2, ta), stypes))) and
            ((not al_equal(xa_fncap_targ_mask_work([ta], info, globs, stypes, 0), 0)) or
                (al_truthy(xa_fncap_targs_has_poly_or_unk_p([ta], funs, info, globs)) and
                    (al_truthy(cont) or (xa_fncap_targ_repub_p(ta, encl, funs, info, globs, stypes) is None))))):
            return True
        else:
            return xa_fncap_targs_cont_ee_p(tail(targs), encl, funs, info, globs, stypes)

# True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
# those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
# `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
# with a value whose type names those variables, so every caller instantiating them with an effectful callable
# is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
def xa_fncap_targ_repub_p(ta, encl, funs, info, globs, stypes):
    kind = nth(3, ta)
    aval = nth(4, ta)
    evs = (nth(2, aval) if al_eq(kind, sym("peff")) else (nth(10, aval) if (al_eq(kind, sym("lamrec")) and
        (xa_fncap_targs_has_poly_or_unk_p(nth(9, aval), funs, info, globs) is None)) else None))
    ghit = (None if ((encl is None) or (stypes is None)) else xa_sb_get_val((" ?gfn:" + encl), stypes))
    return (
        al_bool((not (evs is None))) and
        (
            al_bool((not (ghit is None))) and
            al_bool((xa_gtyp_evars_minus(evs, xa_fncap_rawt_evars([tail(ghit)], None), None) is None))
        )
    )

# True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
# parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
def xa_fncap_ret_pubs_evars_p(callee, evs, stypes):
    if ((evs is None) or (stypes is None)):
        return None
    else:
        ghit = xa_sb_get_val((" ?gfn:" + callee), stypes)
        return (
            xa_fncap_any_in_list_p(evs, xa_fncap_rawt_evars([tail(ghit)], None))
            if (not (ghit is None))
            else None
        )

# Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record.
def xa_fncap_any_cont_ee_p(names, funs, info, globs, stypes):
    if (names is None):
        return None
    else:
        rec = xa_sb_get_val(head(names), info)
        if ((not (rec is None)) and
            al_truthy(xa_fncap_targs_cont_ee_p(nth(10, rec), head(names), funs, info, globs, stypes))):
            return True
        else:
            return xa_fncap_any_cont_ee_p(tail(names), funs, info, globs, stypes)

# Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls.
def xa_fncap_fp_step(names, fncaps, info, globs, stypes, changed):
    if (names is None):
        return cons(changed, info)
    else:
        fn = head(names)
        rec = xa_sb_get_val(fn, info)
        if (rec is None):
            return xa_fncap_fp_step(tail(names), fncaps, info, globs, stypes, changed)
        else:
            ocaps = nth(0, rec)
            ncaps0 = xa_fncap_merge_deps(nth(2, rec), info, globs, ocaps)
            ncaps = xa_fncap_merge_targs(nth(10, rec), fncaps, info, globs, stypes, ncaps0)
            if (not al_equal(ncaps, ocaps)):
                nrec = [
                    ncaps,
                    nth(1, rec),
                    nth(2, rec),
                    nth(3, rec),
                    nth(4, rec),
                    nth(5, rec),
                    nth(6, rec),
                    nth(7, rec),
                    nth(8, rec),
                    nth(9, rec),
                    nth(10, rec)
                ]
                return xa_fncap_fp_step(tail(names), fncaps, xa_sb_put(fn, nrec, info), globs, stypes, True)
            else:
                return xa_fncap_fp_step(tail(names), fncaps, info, globs, stypes, changed)

# Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph.
def xa_fncap_fp_loop(names, fncaps, info, globs, stypes):
    if (names is None):
        return info
    else:
        st = xa_fncap_fp_step(names, fncaps, info, globs, stypes, None)
        if al_truthy(head(st)):
            return xa_fncap_fp_loop(names, fncaps, tail(st), globs, stypes)
        else:
            return tail(st)

# Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist.
def xa_fncap_chk_decl_allowed(fn, dcaps, allowed):
    if (dcaps is None):
        return True
    else:
        dc = head(dcaps)
        if (al_equal(dc, "dyn") or al_truthy(xa_cap_allowed_p(dc, allowed))):
            return xa_fncap_chk_decl_allowed(fn, tail(dcaps), allowed)
        else:
            raise RuntimeError(("Capability error in " + (fn + (": declared !" + (dc + " not allowed by module --caps")))))

# Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics).
def xa_fncap_chk_inf_caps(fn, icaps, deffcaps, hasdecl, rawstr):
    if (icaps is None):
        return True
    else:
        ic = head(icaps)
        if al_truthy(xa_cap_allowed_p(ic, deffcaps)):
            return xa_fncap_chk_inf_caps(fn, tail(icaps), deffcaps, hasdecl, rawstr)
        elif al_truthy(hasdecl):
            raise RuntimeError(("Capability error in " + (fn + (": requires !" + (ic + (" not in " + rawstr))))))
        else:
            raise RuntimeError(("Capability error in " + (fn + (": requires !" + (ic + (" (functions are pure by default; annotate !" + (ic + " if intended)")))))))

# Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`.
def xa_fncap_fn_mask(nm, info, globs):
    irec = xa_sb_get_val(nm, info)
    if (not (irec is None)):
        return nth(0, irec)
    else:
        xhit = xa_fncap_ext_lookup(nm, globs)
        if (xhit is None):
            return 0
        else:
            return tail(xhit)

# Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
# potentially effectful).
def xa_fncap_unknown_ext_p(nm, funs, info, globs):
    return (
        (
            (
                lambda frec:
                    (al_bool((not (frec is None))) and al_bool((nth(3, frec) is None)))
            )(xa_sb_get_val(nm, funs))
            if (xa_fncap_ext_lookup(nm, globs) is None)
            else None
        )
        if (xa_sb_has_p(nm, info) is None)
        else None
    )

# Tests whether a local or external function carries the `!dyn` dynamic-effect permission.
def xa_fncap_fn_hasdyn_p(nm, fncaps, info, globs):
    irec = xa_sb_get_val(nm, info)
    if (not (irec is None)):
        if (not al_equal((nth(0, irec) & 256), 0)):
            return True
        else:
            chit = xa_sb_get(nm, fncaps)
            if ((chit is None) or (tail(chit) is None)):
                return None
            else:
                return head(xa_fncap_split_dyn(head(tail(chit)), None, None))
    else:
        xhit = xa_fncap_ext_lookup(nm, globs)
        if (xhit is None):
            return None
        else:
            return al_bool((not al_equal((tail(xhit) & 256), 0)))

# Enforces that every user function passed as a parallel worker
# (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
def xa_fncap_check_pmapfns(fn, pmapfns, funs, info, globs):
    if (pmapfns is None):
        return True
    else:
        pfn = head(pmapfns)
        if ((not al_equal(xa_fncap_fn_mask(pfn, info, globs), 0)) or
            al_truthy(xa_fncap_unknown_ext_p(pfn, funs, info, globs))):
            raise RuntimeError(("Capability error in " + (fn + (": pmap target " + (pfn + " must be pure")))))
        else:
            return xa_fncap_check_pmapfns(fn, tail(pmapfns), funs, info, globs)

# Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`.
def xa_fncap_any_dep_eff_p(deps, funs, info, globs, chk_dyn, fncaps):
    if (deps is None):
        return None
    else:
        d = head(deps)
        if ((not al_equal(xa_fncap_fn_mask(d, info, globs), 0)) or
            al_truthy(xa_fncap_unknown_ext_p(d, funs, info, globs)) or
            (al_truthy(chk_dyn) and al_truthy(xa_fncap_fn_hasdyn_p(d, fncaps, info, globs)))):
            return True
        else:
            return xa_fncap_any_dep_eff_p(tail(deps), funs, info, globs, chk_dyn, fncaps)

# Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
# invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
# which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
def xa_fncap_targs_has_poly_or_unk_p(stk, funs, info, globs):
    if (stk is None):
        return None
    else:
        ta = head(stk)
        rem = tail(stk)
        kind = nth(3, ta)
        aval = nth(4, ta)
        if (al_eq(kind, sym("peff")) and (not (nth(2, aval) is None))):
            return True
        elif (al_eq(kind, sym("fn")) and al_truthy(xa_fncap_unknown_ext_p(aval, funs, info, globs))):
            return True
        elif al_eq(kind, sym("lamrec")):
            if (not (nth(10, aval) is None)):
                return True
            else:
                return xa_fncap_targs_has_poly_or_unk_p(xa_append_fast(nth(9, aval), rem), funs, info, globs)
        else:
            return xa_fncap_targs_has_poly_or_unk_p(rem, funs, info, globs)

# Decides whether a lambda record can perform or escape any side effect (directly or via callees,
# polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
# lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
# in `xa-fncap-check-elams`.
def xa_fncap_lam_eff_p(lam, funs, info, globs, fncaps, stypes):
    return (
        True
        if (not al_equal(nth(0, lam), 0))
        else al_or(
            nth(2, lam),
            lambda: (
                True
                if (not (nth(7, lam) is None))
                else (
                    True
                    if (not (xa_nth_safe(10, lam) is None))
                    else (
                        True
                        if (not al_equal(xa_fncap_targ_mask_work(nth(9, lam), info, globs, stypes, 0), 0))
                        else al_or(
                            xa_fncap_targs_has_poly_or_unk_p(nth(9, lam), funs, info, globs),
                            lambda: al_or(
                                xa_fncap_any_dep_eff_p(nth(3, lam), funs, info, globs, True, fncaps),
                                lambda: al_or(
                                    xa_fncap_any_dep_eff_p(xa_trdyn_drop_thunks(nth(4, lam), None), funs, info, globs, True, fncaps),
                                    lambda: xa_fncap_any_dep_eff_p(nth(5, lam), funs, info, globs, True, fncaps)
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Enforces that every inline parallel-worker lambda is strictly pure.
def xa_fncap_check_pelams(fn, pelams, funs, info, globs, fncaps, stypes):
    if (pelams is None):
        return True
    elif al_truthy(xa_fncap_lam_eff_p(head(pelams), funs, info, globs, fncaps, stypes)):
        raise RuntimeError(("Capability error in " + (fn + ": pmap worker function must be pure")))
    else:
        return xa_fncap_check_pelams(fn, tail(pelams), funs, info, globs, fncaps, stypes)

# Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
# binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
# effect is not a builtin), every other entry is an effectful builtin.
def xa_fncap_esc_what(nm):
    if ((al_len(nm) > 5) and al_equal(al_sub(nm, 0, 5), " ?pv ")):
        return ("effect-carrying value " + al_sub(nm, 5, al_len(nm)))
    else:
        return ("effectful builtin " + nm)

# Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
# module-wide `has-ee`.
def xa_fncap_check_escbis(fn, hasdyn, istop, escbis, has_ee):
    if (escbis is None):
        return has_ee
    elif ((istop is None) and (hasdyn is None)):
        raise RuntimeError(("Capability error in " + (fn + (": " + (xa_fncap_esc_what(head(escbis)) + " cannot escape as first-class value without !dyn")))))
    else:
        return True

# Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
# updates `has-ee`.
def xa_fncap_check_escfns(fn, hasdyn, istop, escfns, funs, info, globs, has_ee):
    if (escfns is None):
        return has_ee
    else:
        efn = head(escfns)
        if ((not al_equal(xa_fncap_fn_mask(efn, info, globs), 0)) or
            al_truthy(xa_fncap_unknown_ext_p(efn, funs, info, globs))):
            if ((istop is None) and (hasdyn is None) and (xa_trdyn_thunk_fn_p(efn) is None)):
                raise RuntimeError(("Capability error in " + (fn + (": effectful function " + (efn + " cannot escape as first-class value without !dyn")))))
            else:
                return xa_fncap_check_escfns(fn, hasdyn, istop, tail(escfns), funs, info, globs, True)
        else:
            return xa_fncap_check_escfns(fn, hasdyn, istop, tail(escfns), funs, info, globs, has_ee)

# Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`.
def xa_fncap_check_elams(fn, hasdyn, istop, elams, funs, info, globs, fncaps, stypes, has_ee):
    if (elams is None):
        return has_ee
    elif al_truthy(xa_fncap_lam_eff_p(head(elams), funs, info, globs, fncaps, stypes)):
        if ((istop is None) and (hasdyn is None)):
            raise RuntimeError(("Capability error in " + (fn + ": effectful closure cannot escape as first-class value without !dyn")))
        else:
            return xa_fncap_check_elams(fn, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, True)
    else:
        return xa_fncap_check_elams(fn, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, (
            has_ee
            if al_truthy(has_ee)
            else xa_fncap_any_dep_eff_p(xa_trdyn_keep_thunks(nth(4, head(elams)), None), funs, info, globs, True, fncaps)
        ))

# Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
# compilation units.
def xa_fncap_deps_ext_dyneff_p(deps, info, globs):
    if (deps is None):
        return None
    else:
        d = head(deps)
        if (xa_sb_has_p(d, info) is None):
            xhit = xa_fncap_ext_lookup(d, globs)
            if ((not (xhit is None)) and numberp(tail(xhit)) and (not al_equal((tail(xhit) & 256), 0))):
                return True
            else:
                return xa_fncap_deps_ext_dyneff_p(tail(deps), info, globs)
        else:
            return xa_fncap_deps_ext_dyneff_p(tail(deps), info, globs)

# Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
# effectful escapes, and records ` ?xf <fn>` masks.
def xa_fncap_pass1_loop(names, fncaps, funs, info, globs, stypes, check_mod_p, allowed_mod, has_modcaps, has_ee):
    if (names is None):
        return cons(has_ee, globs)
    else:
        fn = head(names)
        rec = xa_sb_get_val(fn, info)
        if (rec is None):
            return xa_fncap_pass1_loop(tail(names), fncaps, funs, info, globs, stypes, check_mod_p, allowed_mod, has_modcaps, has_ee)
        else:
            chit = xa_sb_get(fn, fncaps)
            cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
            hasdecl = al_bool((not (cspec is None)))
            dcaps = (head(cspec) if al_truthy(hasdecl) else None)
            rawstr = (tail(cspec) if al_truthy(hasdecl) else "")
            hasdyn = xa_str_in_list_p("dyn", dcaps)
            efdecl = (
                None
                if ((stypes is None) or (xa_sb_has_p(" ?has_fneffdecl", stypes) is None))
                else xa_sb_get_val((" ?fneffdecl:" + fn), stypes)
            )
            efset = (None if (efdecl is None) else xa_str_list_to_avl(efdecl, None))
            _mck = (
                xa_fncap_chk_decl_allowed(fn, dcaps, allowed_mod)
                if (al_truthy(check_mod_p) and al_truthy(has_modcaps))
                else True
            )
            _tck = xa_fncap_check_targs_loop(fn, efset, nth(10, rec), funs, fncaps, info, globs, stypes)
            _pfk = xa_fncap_check_pmapfns(fn, nth(6, rec), funs, info, globs)
            _plk = xa_fncap_check_pelams(fn, nth(7, rec), funs, info, globs, fncaps, stypes)
            ee1 = xa_fncap_check_escbis(fn, hasdyn, None, nth(8, rec), has_ee)
            ee2 = xa_fncap_check_escfns(fn, hasdyn, None, nth(4, rec), funs, info, globs, ee1)
            ee3 = xa_fncap_check_elams(fn, hasdyn, None, nth(5, rec), funs, info, globs, fncaps, stypes, ee2)
            imask = nth(0, rec)
            _cck = (
                True
                if al_equal(imask, 0)
                else xa_fncap_chk_inf_caps(fn, xa_mask_to_caps(imask), dcaps, hasdecl, rawstr)
            )
            ee4 = (
                ee3
                if al_truthy(ee3)
                else al_or(
                    xa_fncap_targs_dyn_ee_p(nth(10, rec), funs, fncaps, info, globs, stypes),
                    lambda: xa_fncap_deps_ext_dyneff_p(nth(2, rec), info, globs)
                )
            )
            dmask = xa_caps_to_mask(dcaps)
            globs1 = xa_sb_put(
                (" ?xd " + string_downcase(fn)),
                dmask,
                xa_sb_put((" ?xf " + string_downcase(fn)), imask, globs)
            )
            return xa_fncap_pass1_loop(tail(names), fncaps, funs, info, globs1, stypes, check_mod_p, allowed_mod, has_modcaps, ee4)

# Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
# it calls (`xa-fncap-deps-poly-or-ind-p`).
def xa_fncap_pelams_ind_p(pelams, info, stypes):
    if (pelams is None):
        return None
    elif al_truthy(nth(1, head(pelams))):
        return True
    elif al_truthy(xa_fncap_deps_poly_or_ind_p(nth(3, head(pelams)), info, stypes)):
        return True
    else:
        return xa_fncap_pelams_ind_p(tail(pelams), info, stypes)

# True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
# effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
# effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
# callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
# callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
def xa_fncap_deps_poly_or_ind_p(deps, info, stypes):
    if (deps is None):
        return None
    elif al_truthy(xa_fncap_dep_poly_or_ind_p(head(deps), info, stypes)):
        return True
    else:
        return xa_fncap_deps_poly_or_ind_p(tail(deps), info, stypes)

# One callee of `xa-fncap-deps-poly-or-ind-p`.
def xa_fncap_dep_poly_or_ind_p(d, info, stypes):
    irec = xa_sb_get_val(d, info)
    return (
        (al_bool((not (irec is None))) and al_eq(nth(1, irec), sym("tracked"))) or
        (
            al_bool((not (stypes is None))) and
            al_bool((not (xa_sb_get_val((" ?fneffdecl:" + d), stypes) is None)))
        )
    )

# Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
# or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
# too, since its arguments (list elements, fold accumulators) are unchecked.
def xa_fncap_pmapfns_ind_p(pmapfns, info, stypes):
    if (pmapfns is None):
        return None
    else:
        pfn = head(pmapfns)
        irec = xa_sb_get_val(pfn, info)
        if (((not (irec is None)) and al_truthy(nth(1, irec))) or
            ((not (irec is None)) and al_truthy(xa_fncap_deps_poly_or_ind_p(nth(2, irec), info, stypes))) or
            ((not (stypes is None)) and (not (xa_sb_get_val((" ?fneffdecl:" + pfn), stypes) is None))) or
            (not (xa_fncap_callee_eff_params(pfn, stypes) is None))):
            return True
        else:
            return xa_fncap_pmapfns_ind_p(tail(pmapfns), info, stypes)

# Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`).
def xa_fncap_check_pmap_ind(fn, pmapfns, pelams, info, stypes, has_ee, has_pi):
    if ((pmapfns is None) and (pelams is None)):
        return has_pi
    else:
        l_ind = xa_fncap_pelams_ind_p(pelams, info, stypes)
        f_ind = xa_fncap_pmapfns_ind_p(pmapfns, info, stypes)
        if (al_truthy(l_ind) and al_truthy(has_ee)):
            raise RuntimeError("Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures")
        elif (al_truthy(f_ind) and al_truthy(has_ee)):
            raise RuntimeError(("Capability error in " + (fn + ": pmap target cannot perform dynamic closure call when module has escaping effectful closures")))
        else:
            return (has_pi if al_truthy(has_pi) else (l_ind if al_truthy(l_ind) else f_ind))

# Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table.
def xa_fncap_param_idx_map(pnames, idx, acc):
    if (pnames is None):
        return acc
    else:
        return xa_fncap_param_idx_map(tail(pnames), (idx + 1), xa_avl_put(str(head(pnames)), idx, acc))

# Checks whether an integer parameter index is already recorded in `xs`.
def xa_fncap_int_in_list_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_fncap_int_in_list_p(x, tail(xs))

# Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
# returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
def xa_fncap_param_ind_loop(stk, pmap, pset, funs, info, globs, stypes, pidxs):
    if (stk is None):
        return pidxs
    else:
        it = head(stk)
        rem = tail(stk)
        expr = head(it)
        sh = tail(it)
        if (pairp(expr) is None):
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return sym("bad")
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    else:
                        bnds = head(args)
                        s1 = xa_fncap_push_let_rhss(bnds, sh, rem)
                        nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), sh)
                        return xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, tail(args)), pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    else:
                        lr = xa_fncap_push_letstar(head(args), sh, rem)
                        return xa_fncap_param_ind_loop(xa_push_exprs_with(head(lr), tail(lr), tail(args)), pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    else:
                        nsh = xa_sym_set_add_list(xa_pure_param_names(head(args), None), sh)
                        s1 = cons(cons(nth(1, args), sh), xa_push_exprs_with(nsh, rem, tail(tail(args))))
                        return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if (pairp(args) is None):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    else:
                        lh = xa_parse_lambda_hdr(args)
                        allb = xa_sym_set_add_list(nth(1, lh), xa_sym_set_add_list(pset, sh))
                        lr = xa_fncap_analyze_lam_work([[allb, nth(4, lh)]], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, [stypes, "", None])
                        if (al_truthy(nth(1, lr)) or al_truthy(xa_fncap_has_unknown_ext_p(nth(3, lr), funs, globs))):
                            return sym("bad")
                        else:
                            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_fncap_param_ind_loop(xa_fncap_push_cond(args, sh, rem), pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("case")):
                    if (pairp(args) is None):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    else:
                        return xa_fncap_param_ind_loop(cons(cons(head(args), sh), xa_fncap_push_case(tail(args), sh, rem)), pmap, pset, funs, info, globs, stypes, pidxs)
                elif al_equal(__xar_case_k, sym("if")) or al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("catch-return")) or al_equal(__xar_case_k, sym("return-val")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("with-arena")):
                    return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                else:
                    hn = str(hd)
                    if al_equal(hn, "__xa_vec_lit"):
                        return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    elif (al_equal(hn, "__xa_setq") or al_equal(hn, "__xa_uniq")):
                        s1 = (cons(cons(nth(1, args), sh), rem) if pairp(tail(args)) else rem)
                        return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                    elif al_equal(hn, "__xa_while"):
                        return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                    elif al_truthy(xa_sb_has_p(hn, sh)):
                        return sym("bad")
                    elif (not (xa_avl_get(hn, pmap) is None)):
                        pidx = tail(xa_avl_get(hn, pmap))
                        np = (pidxs if al_truthy(xa_fncap_int_in_list_p(pidx, pidxs)) else cons(pidx, pidxs))
                        return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, np)
                    elif (not (xa_sb_get_val(hn, funs) is None)):
                        frec = xa_sb_get_val(hn, funs)
                        if (al_num_eq(xa_list_len(args), nth(1, frec)) and
                            (xa_fncap_unknown_ext_p(hn, funs, info, globs) is None) and
                            (xa_fncap_callee_eff_params(hn, stypes) is None) and
                            ((stypes is None) or (xa_sb_get_val((" ?fneffdecl:" + hn), stypes) is None))):
                            return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                        else:
                            return sym("bad")
                    else:
                        hk = xa_fncap_ho_kind(hn)
                        if (hk is None):
                            return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                        elif al_equal(hk, 3):
                            if (pairp(args) is None):
                                return sym("bad")
                            else:
                                t0 = head(args)
                                s1 = xa_push_exprs_with(sh, rem, tail(args))
                                if (symbolp(t0) and (xa_sb_has_p(str(t0), sh) is None)):
                                    tn = str(t0)
                                    ph = xa_avl_get(tn, pmap)
                                    if (not (ph is None)):
                                        pidx = tail(ph)
                                        np = (pidxs if al_truthy(xa_fncap_int_in_list_p(pidx, pidxs)) else cons(pidx, pidxs))
                                        return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, np)
                                    elif (al_truthy(xa_sb_has_p(tn, funs)) and
                                        (xa_fncap_unknown_ext_p(tn, funs, info, globs) is None) and
                                        ((stypes is None) or (xa_sb_get_val((" ?fneffdecl:" + tn), stypes) is None))):
                                        return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                    elif ((not (xa_builtin_info(xa_bi_name(tn)) is None)) and
                                        (xa_fncap_ho_kind(tn) is None) and
                                        (xa_extern_c_p(tn, stypes) is None)):
                                        return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                    else:
                                        return sym("bad")
                                elif al_truthy(xa_fncap_is_inline_lam_p(t0)):
                                    lh = xa_parse_lambda_hdr(tail(t0))
                                    nsh = xa_sym_set_add_list(nth(1, lh), sh)
                                    return xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, nth(4, lh)), pmap, pset, funs, info, globs, stypes, pidxs)
                                else:
                                    return sym("bad")
                        elif (al_equal(hk, 0) or al_equal(hk, 1)):
                            if (pairp(args) is None):
                                return sym("bad")
                            else:
                                t0 = head(args)
                                s1 = xa_push_exprs_with(sh, rem, tail(args))
                                if al_truthy(xa_fncap_is_inline_lam_p(t0)):
                                    lh = xa_parse_lambda_hdr(tail(t0))
                                    nsh = xa_sym_set_add_list(nth(1, lh), sh)
                                    return xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, nth(4, lh)), pmap, pset, funs, info, globs, stypes, pidxs)
                                elif (symbolp(t0) and
                                    (xa_sb_has_p(str(t0), sh) is None) and
                                    al_truthy(xa_sb_has_p(str(t0), funs)) and
                                    (xa_fncap_unknown_ext_p(str(t0), funs, info, globs) is None) and
                                    ((stypes is None) or (xa_sb_get_val((" ?fneffdecl:" + str(t0)), stypes) is None))):
                                    return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                else:
                                    return sym("bad")
                        else:
                            return xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)

