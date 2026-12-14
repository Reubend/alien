# [Alien pure view (python) | 189 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Builds a list of `n` `0` (`any`) gradual-type tags.
def xa_typ_mk_zeros(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_typ_mk_zeros((n - 1), cons(0, acc))

# Returns the tail (result-producing) expression of a `progn`/`let`/clause body list.
def xa_typ_last_expr(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xa_typ_last_expr(tail(xs))

# Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`).
def xa_typ_join2(acc, val):
    if al_equal(val, "__err__"):
        return acc
    elif al_equal(val, 0):
        return 0
    elif (acc is None):
        return val
    elif al_equal(acc, val):
        return acc
    elif ((al_equal(acc, 1) and al_equal(val, "i64b")) or (al_equal(acc, "i64b") and al_equal(val, 1))):
        return 1
    elif ((al_equal(acc, "i64b") and al_equal(val, "int")) or
        (al_equal(acc, "int") and al_equal(val, "i64b"))):
        return "int"
    else:
        return 0

# Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal).
def xa_typ_num_base_mono_p(d):
    return (
        al_equal(d, 1) or
        (al_equal(d, "i64b") or (al_equal(d, "int") or (al_equal(d, "num") or al_equal(d, "f64"))))
    )

# Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
# `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
# (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
# reaches an `i64`, `int` or `f64` slot unchecked.
def xa_typ_num_res_mono(a, b):
    if (al_equal(a, "f64") and al_equal(b, "f64")):
        return "f64"
    elif ((xa_typ_num_base_mono_p(b) if al_truthy(xa_typ_num_base_mono_p(a)) else None) is None):
        return 0
    elif ((xa_str_in(a, "int", "num") is None) and (xa_str_in(b, "int", "num") is None)):
        return 0
    elif ((al_equal(a, 1) or al_equal(a, "i64b") or al_equal(a, "int")) and
        (al_equal(b, 1) or al_equal(b, "i64b") or al_equal(b, "int"))):
        return "int"
    else:
        return "num"

# Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
# 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
# `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
def xa_typ_int_lit_type(x):
    if al_truthy(xa_fixnum_fits(x)):
        return 1
    elif ((x >= -9223372036854775808) and (x <= 9223372036854775807)):
        return 0
    else:
        return "int"

# Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
# literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
def xa_typ_quote_type(qv):
    if (qv is None):
        return 0
    elif al_eq(qv, True):
        return "bool"
    elif f64p(qv):
        return "f64"
    elif numberp(qv):
        return xa_typ_int_lit_type(qv)
    elif stringp(qv):
        return "str"
    elif symbolp(qv):
        return xa_sym_mk(str(qv))
    elif pairp(qv):
        if (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
            return "vec"
        else:
            return "pair"
    elif vecp(qv):
        return "vec"
    else:
        return 0

# Queues short-circuit operands that must have the selected truth value.
def xa_typ_f64_push_tests(tests, truth, stk):
    if pairp(tests):
        return xa_typ_f64_push_tests(tail(tests), truth, cons(cons(head(tests), truth), stk))
    else:
        return stk

# Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
# builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
def xa_typ_scalar_pred_target(name):
    if al_equal(name, "f64p"):
        return "f64"
    elif al_equal(name, "integerp"):
        return "int"
    elif al_equal(name, "fixnump"):
        return "i64"
    else:
        return None

# Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path.
def xa_typ_f64_test_vars(stk, env, funs, mset, acc):
    if (stk is None):
        return acc
    else:
        test = head(head(stk))
        truth = tail(head(stk))
        rem = tail(stk)
        if (pairp(test) and symbolp(head(test))):
            hn = str(head(test))
            c0 = (al_at(hn, 0) if (al_len(hn) > 0) else 0)
            args = tail(test)
            if ((al_truthy(truth) and al_num_eq(c0, 97) and al_equal(hn, "and")) or
                ((truth is None) and al_num_eq(c0, 111) and al_equal(hn, "or"))):
                return xa_typ_f64_test_vars(xa_typ_f64_push_tests(args, truth, rem), env, funs, mset, acc)
            elif ((al_num_eq(c0, 101) or al_num_eq(c0, 95)) and
                pairp(args) and
                pairp(tail(args)) and
                (tail(tail(args)) is None)):
                eqf = xa_sym_mono_eq_fact(hn, args, env, funs, mset, truth)
                return xa_typ_f64_test_vars(rem, env, funs, mset, (acc if (eqf is None) else cons(eqf, acc)))
            elif (pairp(args) and
                (tail(args) is None) and
                (al_num_eq(c0, 110) or al_num_eq(c0, 102) or al_num_eq(c0, 105) or al_num_eq(c0, 95))):
                is_al = (xa_bi_alias_p(hn) if al_num_eq(c0, 95) else None)
                name = (xa_bi_name(hn) if al_truthy(is_al) else hn)
                isnot = al_equal(name, "not")
                tgt = (xa_typ_scalar_pred_fact(name, truth) if symbolp(head(args)) else None)
                if (not (al_truthy(isnot) or al_truthy(tgt))):
                    return xa_typ_f64_test_vars(rem, env, funs, mset, acc)
                elif ((not al_truthy(is_al)) and
                    (al_truthy(xa_sb_has_p(hn, env)) or al_truthy(xa_sb_has_p(hn, funs)))):
                    return xa_typ_f64_test_vars(rem, env, funs, mset, acc)
                elif al_truthy(isnot):
                    return xa_typ_f64_test_vars(cons(cons(head(args), al_bool((truth is None))), rem), env, funs, mset, acc)
                else:
                    vn = str(head(args))
                    return xa_typ_f64_test_vars(rem, env, funs, mset, (
                        cons(cons(vn, tgt), acc)
                        if (al_truthy(xa_sb_has_p(vn, env)) and (xa_sb_has_p(vn, mset) is None))
                        else acc
                    ))
            else:
                return xa_typ_f64_test_vars(rem, env, funs, mset, acc)
        else:
            return xa_typ_f64_test_vars(rem, env, funs, mset, acc)

# Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
# or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
# `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
# A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
# narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
# its erased base (`xa-typ-pred-refine-nt`).
def xa_typ_pred_refine_one(tp, tgt):
    if (al_truthy(xa_sym_lit_p(tgt)) or (pairp(tgt) and al_eq(head(tgt), sym("sym-not")))):
        return xa_sym_mono_refine(tp, tgt)
    elif al_truthy(xa_nt_code_p(tp)):
        return xa_typ_pred_refine_nt(tp, tgt)
    elif (al_truthy(xa_typ_is_opt_p(tp)) and al_truthy(xa_nt_code_p(xa_typ_opt_inner(tp)))):
        return xa_typ_pred_refine_nt(xa_typ_opt_inner(tp), tgt)
    elif al_equal(tgt, "f64"):
        if (al_equal(tp, 1) or
            (stringp(tp) and
                (not al_truthy(xa_str_in(tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num"))))):
            return sym("dead")
        else:
            return "f64"
    elif al_equal(tgt, "int"):
        if (al_equal(tp, 1) or al_equal(tp, "opt:i64")):
            return 1
        elif ((tp is None) or al_equal(tp, 0)):
            return "int"
        elif (stringp(tp) is None):
            return "int"
        elif al_truthy(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__")):
            return "int"
        else:
            return sym("dead")
    else:
        if (al_equal(tp, 1) or al_equal(tp, "opt:i64")):
            return 1
        elif ((tp is None) or al_equal(tp, 0)):
            return 1
        elif (stringp(tp) is None):
            return 1
        elif al_truthy(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__")):
            return 1
        else:
            return sym("dead")

# Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
# predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
# stays itself (never the bare scalar, which would drop its identity) when its representation class
# (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
# only when the class cannot.
def xa_typ_pred_refine_nt(c, tgt):
    cls = xa_nt_code_cls(c)
    if al_equal(cls, "o"):
        return c
    elif al_equal(tgt, "f64"):
        if al_equal(cls, "f"):
            return c
        else:
            return sym("dead")
    else:
        if al_equal(cls, "i"):
            return c
        else:
            return sym("dead")

# Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
# path unreachable.
def xa_typ_f64_refine(vars, env):
    if (vars is None):
        return cons(True, env)
    else:
        vn = head(head(vars))
        tgt = tail(head(vars))
        nt = xa_typ_pred_refine_fact(xa_sb_get_val(vn, env), tgt)
        if al_eq(nt, sym("dead")):
            return None
        else:
            return xa_typ_f64_refine(tail(vars), xa_avl_put(vn, nt, env))

# Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`.
def xa_struct_match_test_pair(test):
    if (pairp(test) and
        symbolp(head(test)) and
        (al_equal(str(head(test)), "__xa_raw_f64_struct_p") or
            al_equal(str(head(test)), "__xa_raw_i64_struct_p")) and
        al_equal(xa_list_len(tail(test)), 3) and
        symbolp(nth(1, test))):
        qtag = nth(3, test)
        if (pairp(qtag) and
            al_equal(head(qtag), sym("quote")) and
            pairp(tail(qtag)) and
            symbolp(nth(1, qtag))):
            qs = str(nth(1, qtag))
            if ((al_len(qs) >= 10) and al_equal(al_sub(qs, 0, 9), "__struct_")):
                return cons(str(nth(1, test)), al_sub(qs, 9, al_len(qs)))
            else:
                return None
        else:
            return None
    elif (pairp(test) and
        symbolp(head(test)) and
        al_equal(str(head(test)), "and") and
        al_equal(xa_list_len(tail(test)), 2)):
        p1 = nth(1, test)
        p2 = nth(2, test)
        if (pairp(p1) and
            symbolp(head(p1)) and
            (al_equal(str(head(p1)), "__xa_plain_vec_p") or al_equal(str(head(p1)), "__xa_b_vecp")) and
            al_equal(xa_list_len(tail(p1)), 1) and
            symbolp(nth(1, p1)) and
            pairp(p2) and
            symbolp(head(p2)) and
            al_equal(str(head(p2)), "and") and
            al_equal(xa_list_len(tail(p2)), 2)):
            p2b = nth(2, p2)
            if (pairp(p2b) and
                symbolp(head(p2b)) and
                al_equal(str(head(p2b)), "__xa_b_eq") and
                al_equal(xa_list_len(tail(p2b)), 2)):
                qtag = nth(2, p2b)
                if (pairp(qtag) and
                    al_equal(head(qtag), sym("quote")) and
                    pairp(tail(qtag)) and
                    symbolp(nth(1, qtag))):
                    qs = str(nth(1, qtag))
                    if ((al_len(qs) >= 10) and al_equal(al_sub(qs, 0, 9), "__struct_")):
                        return cons(str(nth(1, p1)), al_sub(qs, 9, al_len(qs)))
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None
    else:
        return None

# Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`.
def xa_typ_struct_match_always_true_p(test, env, state):
    pr = xa_struct_match_test_pair(test)
    if (pr is None):
        return None
    else:
        vnm = head(pr)
        sn = tail(pr)
        hit = (None if al_truthy(xa_sb_has_p(vnm, nth(3, state))) else xa_avl_get(vnm, env))
        return (al_bool((not (hit is None))) and al_equal(tail(hit), ("struct:" + sn)))

# Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks.
def xa_typ_f64_test_env(test, truth, env, state):
    if ((truth is None) and al_truthy(xa_typ_struct_match_always_true_p(test, env, state))):
        return None
    else:
        return xa_typ_f64_refine(xa_typ_f64_test_vars([cons(test, truth)], env, nth(5, state), nth(3, state), None), env)

# Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`).
def xa_typ_env_get(nm, env):
    hit = xa_avl_get(nm, env)
    if (hit is None):
        return 0
    else:
        return tail(hit)

# Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`).
def xa_typ_env_bind_params(params, ptypes, env):
    if (params is None):
        return env
    elif (ptypes is None):
        return xa_typ_env_shadow(params, env)
    else:
        return xa_typ_env_bind_params(tail(params), tail(ptypes), xa_avl_put(str(head(params)), head(ptypes), env))

# Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
# one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
def xa_gtyp_f64_refine(vars, env, subst):
    if (vars is None):
        return cons(True, env)
    else:
        vn = head(head(vars))
        k = (
            xa_gtyp_f64p_kind(xa_sb_get_val(vn, head(env)), subst)
            if al_equal(tail(head(vars)), "f64")
            else sym("keep")
        )
        if al_eq(k, sym("dead")):
            return None
        elif al_eq(k, sym("f64")):
            return xa_gtyp_f64_refine(tail(vars), xa_gtyp_env_put(vn, "f64", env), subst)
        else:
            return xa_gtyp_f64_refine(tail(vars), env, subst)

# Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`.
def xa_gtyp_struct_match_always_true_p(test, env, state, subst):
    pr = xa_struct_match_test_pair(test)
    if (pr is None):
        return None
    else:
        vnm = head(pr)
        sn = tail(pr)
        hit = (None if al_truthy(xa_sb_has_p(vnm, state[4])) else xa_avl_get(vnm, head(env)))
        cur = (None if (hit is None) else xa_gtyp_deref(tail(hit), subst))
        return (
            al_equal(cur, ("struct:" + sn)) or
            (pairp(cur) and (al_equal(head(cur), "g") and al_equal(nth(1, cur), sn)))
        )

# Applies float facts after resolving any substitutions already established by the test, and prunes
# unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
def xa_gtyp_f64_test_env(test, truth, env, state, subst):
    if ((truth is None) and al_truthy(xa_gtyp_struct_match_always_true_p(test, env, state, subst))):
        return None
    else:
        return xa_gtyp_f64_refine(xa_typ_f64_test_vars([cons(test, truth)], head(env), state[1], state[4], None), env, subst)

# Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment.
def xa_typ_env_shadow(syms, env):
    if (syms is None):
        return env
    else:
        nm = xa_chk_binder_name(head(syms))
        return xa_typ_env_shadow(tail(syms), (env if (nm is None) else xa_avl_put(str(nm), 0, env)))

# Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`).
def xa_typ_scan_mset_loop(stk, mset):
    if (stk is None):
        return mset
    else:
        expr = head(stk)
        rem = tail(stk)
        if (pairp(expr) is None):
            return xa_typ_scan_mset_loop(rem, mset)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_typ_scan_mset_loop(xa_rev_prepend(expr, rem), mset)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_typ_scan_mset_loop(rem, mset)
                elif al_equal(hn, "__xa_setq"):
                    nmset = (xa_avl_put(str(head(args)), True, mset) if (pairp(args) and symbolp(head(args))) else mset)
                    return xa_typ_scan_mset_loop((cons(nth(1, args), rem) if pairp(tail(args)) else rem), nmset)
                elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                    return xa_typ_scan_mset_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), mset)
                elif al_equal(hn, "mv-let"):
                    return xa_typ_scan_mset_loop(xa_rev_prepend(tail(args), rem), mset)
                elif al_equal(hn, "lambda"):
                    return xa_typ_scan_mset_loop(xa_rev_prepend(nth(4, xa_parse_lambda_hdr(args)), rem), mset)
                elif al_equal(hn, "case"):
                    return xa_typ_scan_mset_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), mset)
                elif al_equal(hn, "cond"):
                    return xa_typ_scan_mset_loop(xa_leaf_cond_push(args, rem), mset)
                else:
                    return xa_typ_scan_mset_loop(xa_rev_prepend(args, rem), mset)

# Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
# `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
def xa_typ_cond_catch_all_p(test, lex, funs):
    if ((test is None) or (symbolp(test) is None)):
        return None
    elif al_equal(test, True):
        return al_bool((xa_avl_get("t", lex) is None))
    else:
        nm = str(test)
        return (
            (al_equal(nm, "else") or al_equal(nm, "otherwise")) and
            (al_bool((xa_avl_get(nm, lex) is None)) and al_bool((xa_sb_has_p(nm, funs) is None)))
        )

# Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
# vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
def xa_typ_never_nil_p(tp):
    if al_equal(tp, 1):
        return True
    elif al_truthy(xa_norm_or_desc_p(tp)):
        return xa_typ_never_nil_all_p(tail(tp))
    elif (stringp(tp) is None):
        return None
    elif (al_truthy(xa_typ_is_struct_p(tp)) or
        al_truthy(xa_typ_is_tup_p(tp)) or
        al_truthy(xa_typ_is_vecn_p(tp)) or
        al_truthy(xa_sym_lit_p(tp))):
        return True
    else:
        return xa_str_in(
            tp,
            "f64",
            "str",
            "sym",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "vec",
            "pvec",
            "map",
            "pair",
            "fn",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        )

# Tests whether every member of a closed-union descriptor never holds `nil` at runtime.
def xa_typ_never_nil_all_p(ms):
    if (ms is None):
        return True
    elif al_truthy(xa_typ_never_nil_p(head(ms))):
        return xa_typ_never_nil_all_p(tail(ms))
    else:
        return None

# Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
# with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
# its flow-narrowed fallthrough precisely.
def xa_typ_cond_local_never_nil_p(test, env, state, defer):
    if ((test is None) or (symbolp(test) is None)):
        return None
    else:
        nm = str(test)
        hit = xa_avl_get(nm, env)
        stypes = nth(2, state)
        return (
            (
                al_or(
                    xa_typ_never_nil_p(tail(hit)),
                    lambda: (
                        (
                            (xa_sb_has_p(" ?has_gen", stypes) if (not (stypes is None)) else None)
                            if al_truthy(xa_typ_is_opt_p(tail(hit)))
                            else None
                        )
                        if al_truthy(defer)
                        else None
                    )
                )
                if (xa_sb_has_p(nm, nth(3, state)) is None)
                else None
            )
            if (not (hit is None))
            else None
        )

# Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
# a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
def xa_typ_cond_exprs(cls, env, state, acc, exh):
    if (cls is None):
        if al_truthy(exh):
            return reverse(acc)
        else:
            return None
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            test = head(cl)
            branch = xa_typ_f64_test_env(test, True, env, state)
            next = xa_typ_f64_test_env(test, None, env, state)
            nacc = (cons(cons(xa_typ_last_expr(tail(cl)), tail(branch)), acc) if al_truthy(branch) else acc)
            if ((next is None) or al_truthy(xa_typ_cond_catch_all_p(test, env, nth(5, state)))):
                return reverse(nacc)
            else:
                return xa_typ_cond_exprs(tail(cls), tail(next), state, nacc, (exh if al_truthy(exh) else xa_typ_cond_local_never_nil_p(test, env, state, None)))

# Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present.
def xa_typ_case_exprs(cls, hasdef, acc):
    if (cls is None):
        if al_truthy(hasdef):
            return reverse(acc)
        else:
            return None
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            isdef = (hasdef if al_truthy(hasdef) else xa_case_is_def_head_p(head(cl)))
            return xa_typ_case_exprs(tail(cls), isdef, cons(xa_typ_last_expr(tail(cl)), acc))

# Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`.
def xa_typ_st_field(sname, idx, stypes):
    if (stypes is None):
        return 0
    else:
        rec = xa_sb_get_val(sname, stypes)
        if (rec is None):
            return 0
        elif ((idx < 1) or (idx > head(rec))):
            return 0
        else:
            return nth((idx - 1), tail(rec))

# Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
# returning `(list st ftypes)` or `nil`.
def xa_typ_vec_struct_spec(hn, args, stypes):
    if (pairp(args) and
        pairp(head(args)) and
        symbolp(head(head(args))) and
        al_equal(str(head(head(args))), "quote") and
        pairp(tail(head(args))) and
        (tail(tail(head(args))) is None) and
        symbolp(nth(1, head(args)))):
        qs = string_downcase(str(nth(1, head(args))))
        if al_equal(qs, "__pvec"):
            if (al_equal(hn, "vec") and al_equal(xa_list_len(args), 5)):
                return ["pvec", [0, 0, 0, 0]]
            else:
                return None
        elif ((al_len(qs) >= 10) and al_equal(al_sub(qs, 0, 9), "__struct_")):
            st = ("struct:" + al_sub(qs, 9, al_len(qs)))
            rec = xa_sb_get_val(st, stypes)
            if ((not (rec is None)) and (head(rec) >= 0) and al_equal(xa_list_len(tail(args)), head(rec))):
                ftypes = tail(rec)
                isgen = xa_typ_stypes_generic_p(st, stypes)
                israwf64 = (xa_typ_all_f64_fields_p(ftypes) if (isgen is None) else None)
                israwi64 = ((xa_typ_all_i64_fields_p(ftypes) if (isgen is None) else None) if (israwf64 is None) else None)
                repok = ((al_bool((israwf64 is None)) and al_bool((israwi64 is None))) if al_equal(hn, "vec") else (israwf64 if al_equal(hn, "__xa_raw_f64_struct") else israwi64))
                if al_truthy(repok):
                    return [st, ftypes]
                else:
                    return None
            else:
                return None
        else:
            return None
    else:
        return None

# Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`.
def xa_typ_vec_adt_spec(hn, args, stypes):
    if (al_equal(hn, "vec") and pairp(args) and numberp(head(args))):
        tagk = head(args)
        dstr = xa_sb_get_val(("datatag:" + str(tagk)), stypes)
        if (dstr is None):
            return None
        else:
            tname = al_sub(dstr, 7, al_len(dstr))
            dhit = xa_sb_get_val(("data:" + tname), stypes)
            if (dhit is None):
                return None
            else:
                base = head(dhit)
                vmeta = nth(1, dhit)
                idx = (tagk - base)
                if ((idx >= 0) and (idx < xa_list_len(vmeta))):
                    ftypes = nth(3, nth(idx, vmeta))
                    if al_equal(xa_list_len(tail(args)), xa_list_len(ftypes)):
                        return [dstr, ftypes]
                    else:
                        return None
                else:
                    return None
    else:
        return None

# Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals.
def xa_typ_nullary_adt_literal(args, fn, stypes):
    if (pairp(args) and (tail(args) is None) and numberp(head(args)) and (not f64p(head(args)))):
        tag = head(args)
        spec = xa_typ_vec_adt_spec("vec", args, stypes)
        if (spec is None):
            return None
        else:
            ty = head(spec)
            rec = xa_sb_get_val(("data:" + al_sub(ty, 7, al_len(ty))), stypes)
            variant = nth((tag - head(rec)), nth(1, rec))
            if al_equal(fn, str(head(variant))):
                return ty
            else:
                return None
    else:
        return None

# Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call.
def xa_typ_vec_chk_step(st, fb, es, fts, env, kstk, state):
    if (es is None):
        return xa_typ_cont(st, kstk, state)
    else:
        ft = head(fts)
        if ((ft is None) or al_equal(ft, 0) or al_equal(ft, "bool")):
            return xa_typ_vec_chk_step(st, fb, tail(es), tail(fts), env, kstk, state)
        else:
            return xa_typ_eval(head(es), env, cons([12, st, fb, tail(es), tail(fts), env, ft], kstk), state)

# Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
# and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
def xa_typ_eval_vec(hn, args, env, kstk, state):
    stypes = nth(2, state)
    fb = ("vec" if al_equal(hn, "vec") else 0)
    sp0 = xa_typ_vec_struct_spec(hn, args, stypes)
    sp = (sp0 if (not (sp0 is None)) else xa_typ_vec_adt_spec(hn, args, stypes))
    if (sp is None):
        return xa_typ_cont(fb, kstk, state)
    else:
        return xa_typ_vec_chk_step(nth(0, sp), fb, tail(args), nth(1, sp), env, kstk, state)

# Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix.
def xa_typ_stypes_rec(sname, stypes):
    if (stypes is None):
        return None
    else:
        hit = xa_sb_get_val(sname, stypes)
        if (not (hit is None)):
            return hit
        elif ((al_len(sname) >= 7) and al_equal(al_sub(sname, 0, 7), "struct:")):
            return None
        else:
            return xa_sb_get_val(("struct:" + string_downcase(sname)), stypes)

# Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
# slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
def xa_typ_vecset_struct(hn, val, args, env, rem, state):
    rec = xa_typ_stypes_rec(val, nth(2, state))
    _seal = (True if (rec is None) else xa_ref_vecset_seal(hn, xa_ref_type_nm(val)))
    if (rec is None):
        return xa_typ_cont(val, rem, state)
    elif (head(rec) < 0):
        return xa_typ_cont("vec", rem, state)
    else:
        nf = head(rec)
        ftypes = tail(rec)
        isgen = xa_typ_stypes_generic_p(val, nth(2, state))
        israwf64 = (
            ((xa_typ_all_f64_fields_p(ftypes) if (nf <= 6) else None) if (nf >= 1) else None)
            if (isgen is None)
            else None
        )
        israwi64 = (
            None
            if al_truthy(israwf64)
            else (
                ((xa_typ_all_i64_fields_p(ftypes) if (nf <= 6) else None) if (nf >= 1) else None)
                if (isgen is None)
                else None
            )
        )
        if (al_equal(xa_list_len(args), 3) and
            numberp(nth(1, args)) and
            (nth(1, args) >= 1) and
            (nth(1, args) <= nf)):
            exp = ("f64" if al_truthy(israwf64) else (1 if al_truthy(israwi64) else nth((nth(1, args) - 1), ftypes)))
            if ((exp is None) or al_equal(exp, 0)):
                return xa_typ_cont(val, rem, state)
            else:
                return xa_typ_eval(nth(2, args), env, cons([13, val, exp], rem), state)
        else:
            return xa_typ_cont("vec", rem, state)

# Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
# not guaranteed 61-bit fixnum).
def xa_typ_body_is_raw_i64_ref_p(body):
    if (pairp(body) and (tail(body) is None)):
        e = head(body)
        return (pairp(e) and (symbolp(head(e)) and al_equal(str(head(e)), "__xa_raw_i64_ref")))
    else:
        return None

# Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater.
def xa_typ_body_is_raw_i64_ctor_p(body):
    if (pairp(body) and (tail(body) is None)):
        e = head(body)
        if (pairp(e) and symbolp(head(e))):
            hn = str(head(e))
            if al_equal(hn, "__xa_raw_i64_struct"):
                return True
            elif al_equal(hn, "vec-set"):
                return (
                    al_equal(xa_list_len(tail(e)), 3) and
                    (symbolp(nth(1, e)) and (numberp(nth(2, e)) and symbolp(nth(3, e))))
                )
            else:
                return None
        else:
            return None
    else:
        return None

# Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`).
def xa_typ_stypes_has_ri64_ref_p(fname, body, stypes):
    if (xa_typ_body_is_raw_i64_ref_p(body) is None):
        return None
    elif ((not (stypes is None)) and al_truthy(xa_sb_has_p(" ?ri64_tracked", stypes))):
        return al_bool((not (xa_sb_get_val((" ?ri64ref:" + fname), stypes) is None)))
    else:
        return True

# Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`).
def xa_typ_stypes_has_ri64_ctor_p(fname, body, stypes):
    if (xa_typ_body_is_raw_i64_ctor_p(body) is None):
        return None
    elif ((not (stypes is None)) and al_truthy(xa_sb_has_p(" ?ri64_tracked", stypes))):
        return al_bool((not (xa_sb_get_val((" ?ri64ctor:" + fname), stypes) is None)))
    else:
        return True

# Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`.
def xa_typ_fn_is_raw_i64_p(hn, funs, stypes):
    frec = xa_sb_get_val(hn, funs)
    if (frec is None):
        return None
    else:
        return xa_typ_stypes_has_ri64_ref_p(hn, nth(3, frec), stypes)

# Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
# unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
def xa_typ_st_field_for(sname, idx, state):
    ft = xa_typ_st_field(sname, idx, nth(2, state))
    if (nth(4, state) is None):
        return ft
    else:
        rec = xa_typ_stypes_rec(sname, nth(2, state))
        if ((not (rec is None)) and
            (xa_typ_stypes_generic_p(sname, nth(2, state)) is None) and
            (head(rec) >= 1) and
            (head(rec) <= 6) and
            al_truthy(xa_typ_all_f64_fields_p(tail(rec))) and
            al_equal(ft, "f64")):
            return "f64"
        else:
            return 0

# Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
# direct self-calls as `"__err__"` bottom in return-inference mode).
def xa_typ_eval_fn_ret(hn, kstk, state):
    fhit = xa_sb_get_val(hn, nth(1, state))
    rt = (0 if (fhit is None) else tail(fhit))
    if (not al_equal(rt, 0)):
        if ((not (nth(4, state) is None)) and
            al_equal(rt, 1) and
            al_truthy(xa_typ_fn_is_raw_i64_p(hn, nth(5, state), nth(2, state)))):
            return xa_typ_cont(0, kstk, state)
        else:
            return xa_typ_cont(rt, kstk, state)
    elif (al_eq(nth(4, state), True) and al_equal(hn, head(state))):
        return xa_typ_cont("__err__", kstk, state)
    else:
        return xa_typ_cont(0, kstk, state)

# Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
# `vec-ref`/`at`/`put`, and builtins.
def xa_typ_eval_call(hn0, args, env, kstk, state):
    if (al_equal(hn0, "__xa_par_vec") or al_equal(hn0, "__xa_par_run")):
        return xa_typ_cont("vec", kstk, state)
    elif al_equal(hn0, "__xa_par_ref"):
        return xa_typ_cont(0, kstk, state)
    elif al_equal(hn0, "__xa_future"):
        return xa_typ_cont("future", kstk, state)
    elif al_truthy(xa_nt_cast_head_p(hn0)):
        return xa_typ_cont(xa_nt_cast_code(args, nth(2, state), head(state)), kstk, state)
    elif (not (xa_sb_has_p(hn0, env) is None)):
        return xa_typ_cont(0, kstk, state)
    elif al_truthy(xa_sb_has_p(hn0, nth(5, state))):
        fhit = xa_sb_get_val(hn0, nth(1, state))
        rt = (0 if (fhit is None) else tail(fhit))
        if (al_equal(rt, 0) and
            (nth(4, state) is None) and
            al_truthy(xa_pub_std_name_p(hn0)) and
            (xa_sb_get_val((" ?user_std:" + hn0), nth(2, state)) is None)):
            bt = xa_typ_builtin_ret(hn0, xa_list_len(args))
            if (not al_equal(bt, 0)):
                return xa_typ_cont(bt, kstk, state)
            else:
                return xa_typ_eval_fn_ret(hn0, kstk, state)
        else:
            return xa_typ_eval_fn_ret(hn0, kstk, state)
    else:
        hn = xa_bi_name(hn0)
        argc = xa_list_len(args)
        if (al_equal(hn, "error") or al_equal(hn, "__xa_contract_fail")):
            return xa_typ_cont("__err__", kstk, state)
        elif al_equal(hn, "not"):
            return xa_typ_cont("bool", kstk, state)
        elif al_equal(hn, "cons"):
            return xa_typ_cont(("pair" if al_equal(argc, 2) else 0), kstk, state)
        elif al_equal(hn, "list"):
            return xa_typ_cont(("list" if (argc > 0) else 0), kstk, state)
        elif (al_equal(hn, "vec") or
            al_equal(hn, "__xa_raw_f64_struct") or
            al_equal(hn, "__xa_raw_i64_struct")):
            return xa_typ_eval_vec(hn, args, env, kstk, state)
        elif al_equal(hn, "__xa_raw_f64_ref"):
            return xa_typ_cont("f64", kstk, state)
        elif al_equal(hn, "__xa_raw_i64_ref"):
            return xa_typ_cont(0, kstk, state)
        elif (al_equal(hn, "__xa_plain_vec_p") or
            al_equal(hn, "__xa_raw_f64_struct_p") or
            al_equal(hn, "__xa_raw_i64_struct_p")):
            return xa_typ_cont("bool", kstk, state)
        elif al_equal(hn, "vec-set"):
            if (argc >= 1):
                return xa_typ_eval(head(args), env, cons([5, args, env], kstk), state)
            else:
                return xa_typ_cont("vec", kstk, state)
        elif al_equal(hn, "vec-ref"):
            if (al_equal(argc, 2) and numberp(nth(1, args)) and (nth(1, args) >= 1)):
                return xa_typ_eval(head(args), env, cons([4, nth(1, args)], kstk), state)
            else:
                return xa_typ_cont(0, kstk, state)
        elif (al_equal(hn, "at") and al_equal(argc, 2)):
            return xa_typ_eval(head(args), env, cons([6, nth(1, args)], kstk), state)
        elif (al_equal(hn, "put") and al_equal(argc, 3)):
            return xa_typ_eval(head(args), env, cons([7, args, env], kstk), state)
        elif (al_truthy(xa_str_in(hn, "get", "map-get")) and
            al_equal(argc, 2) and
            al_truthy(xa_rec_kw_lit_p(nth(1, args)))):
            return xa_typ_eval(head(args), env, cons([15, str(nth(1, nth(1, args)))], kstk), state)
        elif (al_equal(hn, "int") and al_equal(argc, 1)):
            return xa_typ_eval(head(args), env, cons([8], kstk), state)
        elif (al_equal(hn, "mod") and al_equal(argc, 2)):
            return xa_typ_eval(nth(1, args), env, cons([8], kstk), state)
        elif (al_equal(argc, 2) and
            (al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*") or al_equal(hn, "/"))):
            return xa_typ_eval(head(args), env, cons([9, nth(1, args), env], kstk), state)
        elif al_truthy(xa_vlu_bi_p(hn, argc)):
            return xa_typ_eval(head(args), env, cons(
                [16, (nth(1, args) if (al_equal(hn, "vec-append") and al_equal(argc, 2)) else None), env],
                kstk
            ), state)
        else:
            bt = xa_typ_builtin_ret(hn, argc)
            if (not al_equal(bt, 0)):
                return xa_typ_cont(bt, kstk, state)
            else:
                return xa_typ_eval_fn_ret(hn0, kstk, state)

# Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
# other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
# that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
# `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
def xa_typ_ann_num_name(tag, state):
    if (pairp(tag) and
        symbolp(head(tag)) and
        al_equal(str(head(tag)), "quote") and
        pairp(tail(tag)) and
        (tail(tail(tag)) is None) and
        symbolp(nth(1, tag)) and
        (not (nth(1, tag) is None))):
        s = string_downcase(str(nth(1, tag)))
        if (not (xa_typ_stypes_rec(s, nth(2, state)) is None)):
            return None
        elif al_equal(s, "int"):
            return "int"
        elif (al_equal(s, "num") or al_equal(s, "number")):
            return "num"
        else:
            return None
    else:
        return None

# Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
# inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
def xa_typ_ann_widen(d, val):
    if al_equal(d, "int"):
        if (al_equal(val, 1) or al_equal(val, "i64b") or al_equal(val, "int")):
            return "int"
        else:
            return val
    elif al_equal(d, "num"):
        if (al_equal(val, 1) or
            (stringp(val) and al_truthy(xa_str_in(val, "i64b", "int", "num", "f64", "float")))):
            return "num"
        else:
            return val
    else:
        return val

# Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment.
def xa_typ_eval_let(isstar, args, env, kstk, state):
    bnds = head(args)
    body = tail(args)
    if (body is None):
        return xa_typ_cont(0, kstk, state)
    else:
        lastb = xa_typ_last_expr(body)
        if (bnds is None):
            return xa_typ_eval(lastb, env, kstk, state)
        else:
            b0 = head(bnds)
            v0 = str(xa_mac_bnd_var(b0))
            fr = ([2, v0, tail(bnds), lastb, env] if al_truthy(isstar) else [1, v0, tail(bnds), lastb, env, env])
            return xa_typ_eval(nth(1, b0), env, cons(fr, kstk), state)

# Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
# (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
# only the generic checker models narrowed pattern types.
def xa_typ_eval_mty_marker(args, env, kstk, state):
    if al_truthy(xa_mty_legacy_inner_p(args)):
        return xa_typ_eval(nth(1, args), env, kstk, state)
    else:
        return xa_typ_cont(0, kstk, state)

# Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
# whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
# `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
def xa_typ_mfld_call(args, env):
    spec = xa_gtyp_mfld_spec(args)
    rhs = (None if (spec is None) else nth(1, args))
    vs = (
        nth(1, rhs)
        if (pairp(rhs) and pairp(tail(rhs)) and symbolp(nth(1, rhs)) and (not (nth(1, rhs) is None)))
        else None
    )
    vh = (None if (vs is None) else xa_avl_get(str(vs), env))
    if ((not (vh is None)) and al_equal(tail(vh), ("struct:" + nth(1, spec)))):
        return [head(spec), vs]
    else:
        return None

# Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
# `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
def xa_typ_mfld_hint(args, env, state):
    spec = xa_gtyp_mfld_spec(args)
    call = (xa_typ_mfld_call(args, env) if (pairp(spec) and pairp(tail(tail(spec)))) else None)
    ty = (0 if (call is None) else xa_norm_type_in(nth(2, spec), nth(2, state), True, None, True))
    if al_equal(ty, 0):
        return None
    else:
        return ty

# Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`.
def xa_typ_eval(expr, env, kstk, state):
    if (expr is None):
        return xa_typ_cont("nil", kstk, state)
    elif f64p(expr):
        return xa_typ_cont("f64", kstk, state)
    elif numberp(expr):
        return xa_typ_cont(xa_typ_int_lit_type(expr), kstk, state)
    elif stringp(expr):
        return xa_typ_cont("str", kstk, state)
    elif symbolp(expr):
        nm = str(expr)
        hit = xa_avl_get(nm, env)
        if (al_bool((hit is None)) is None):
            return xa_typ_cont(tail(hit), kstk, state)
        elif al_equal(nm, "t"):
            return xa_typ_cont("bool", kstk, state)
        else:
            return xa_typ_cont(0, kstk, state)
    elif (pairp(expr) is None):
        return xa_typ_cont(0, kstk, state)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_typ_cont(0, kstk, state)
        else:
            hn = str(hd)
            if al_equal(hn, "quote"):
                return xa_typ_cont(xa_typ_quote_type(head(args)), kstk, state)
            elif al_equal(hn, "__xa_vec_lit"):
                return xa_typ_cont(al_or(xa_typ_nullary_adt_literal(args, nth(0, state), nth(2, state)), lambda: "vec"), kstk, state)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
                if (args is None):
                    return xa_typ_cont(0, kstk, state)
                else:
                    return xa_typ_eval(xa_typ_last_expr(args), env, kstk, state)
            elif al_equal(hn, "__xa_uniq"):
                if al_truthy(xa_mty_marker_spec(args)):
                    return xa_typ_eval_mty_marker(args, env, kstk, state)
                elif al_truthy(xa_trdyn_mspec(args)):
                    return xa_typ_cont(0, kstk, state)
                elif al_truthy(xa_typ_mfld_hint(args, env, state)):
                    return xa_typ_cont(xa_typ_mfld_hint(args, env, state), kstk, state)
                elif al_truthy(xa_typ_mfld_call(args, env)):
                    return xa_typ_eval_fn_ret(str(head(xa_typ_mfld_call(args, env))), kstk, state)
                elif (pairp(tail(args)) and pairp(tail(tail(args))) and al_truthy(xa_cc_copy_tag_p(nth(2, args)))):
                    return xa_typ_eval(nth(1, nth(2, args)), env, kstk, state)
                elif pairp(tail(args)):
                    d = (xa_typ_ann_num_name(nth(2, args), state) if pairp(tail(tail(args))) else None)
                    return xa_typ_eval(nth(1, args), env, (kstk if (d is None) else cons([14, d], kstk)), state)
                else:
                    return xa_typ_cont(0, kstk, state)
            elif al_equal(hn, "let"):
                return xa_typ_eval_let(None, args, env, kstk, state)
            elif al_equal(hn, "let*"):
                return xa_typ_eval_let(True, args, env, kstk, state)
            elif al_equal(hn, "mv-let"):
                body = tail(tail(args))
                if (body is None):
                    return xa_typ_cont(0, kstk, state)
                else:
                    return xa_typ_eval(xa_typ_last_expr(body), xa_typ_env_shadow(head(args), env), kstk, state)
            elif al_equal(hn, "lambda"):
                return xa_typ_cont("fn", kstk, state)
            elif al_equal(hn, "__xa_setq"):
                if pairp(tail(args)):
                    return xa_typ_eval(nth(1, args), env, kstk, state)
                else:
                    return xa_typ_cont(0, kstk, state)
            elif al_equal(hn, "if"):
                if al_equal(xa_list_len(args), 3):
                    yes = xa_typ_f64_test_env(head(args), True, env, state)
                    no = xa_typ_f64_test_env(head(args), None, env, state)
                    if (yes is None):
                        if al_truthy(no):
                            return xa_typ_eval(nth(2, args), tail(no), kstk, state)
                        else:
                            return xa_typ_cont("__err__", kstk, state)
                    elif (no is None):
                        return xa_typ_eval(nth(1, args), tail(yes), kstk, state)
                    else:
                        return xa_typ_eval(nth(1, args), tail(yes), cons([0, None, [nth(2, args)], tail(no)], kstk), state)
                else:
                    return xa_typ_cont(0, kstk, state)
            elif al_equal(hn, "cond"):
                es = xa_typ_cond_exprs(args, env, state, None, None)
                if (es is None):
                    return xa_typ_cont(0, kstk, state)
                else:
                    return xa_typ_eval(head(head(es)), tail(head(es)), cons([11, None, tail(es)], kstk), state)
            elif al_equal(hn, "case"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_typ_cont(0, kstk, state)
                else:
                    es = xa_typ_case_exprs(tail(args), None, None)
                    if (es is None):
                        return xa_typ_cont(0, kstk, state)
                    else:
                        return xa_typ_eval(head(es), env, cons([0, None, tail(es), env], kstk), state)
            elif al_equal(hn, "and"):
                if (args is None):
                    return xa_typ_cont("bool", kstk, state)
                else:
                    return xa_typ_eval(xa_typ_last_expr(args), env, cons([3], kstk), state)
            elif al_equal(hn, "or"):
                if (args is None):
                    return xa_typ_cont(0, kstk, state)
                else:
                    return xa_typ_eval(head(args), env, cons([0, None, tail(args), env], kstk), state)
            elif (al_equal(hn, "__xa_while") or al_equal(hn, "catch-return") or al_equal(hn, "return-val")):
                return xa_typ_cont(0, kstk, state)
            elif al_equal(hn, "values"):
                if (args is None):
                    return xa_typ_cont("nil", kstk, state)
                else:
                    return xa_typ_cont(0, kstk, state)
            else:
                return xa_typ_eval_call(hn, args, env, kstk, state)

# Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
# indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
def xa_typ_cont(val, kstk, state):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            nacc = xa_typ_join2(nth(1, fr), val)
            todo = nth(2, fr)
            if al_equal(nacc, 0):
                return xa_typ_cont(0, rem, state)
            elif (todo is None):
                return xa_typ_cont((0 if (nacc is None) else nacc), rem, state)
            else:
                return xa_typ_eval(head(todo), nth(3, fr), cons([0, nacc, tail(todo), nth(3, fr)], rem), state)
        elif al_equal(kind, 11):
            joined = xa_typ_join2(nth(1, fr), val)
            todo = nth(2, fr)
            if (al_equal(joined, 0) or (todo is None)):
                return xa_typ_cont(joined, rem, state)
            else:
                return xa_typ_eval(head(head(todo)), tail(head(todo)), cons([11, joined, tail(todo)], rem), state)
        elif al_equal(kind, 1):
            vn = nth(1, fr)
            btodo = nth(2, fr)
            lastb = nth(3, fr)
            oenv = nth(4, fr)
            cenv = nth(5, fr)
            btyp = (0 if (al_equal(val, "__err__") or (not (xa_sb_has_p(vn, nth(3, state)) is None))) else val)
            nenv = xa_avl_put(vn, btyp, cenv)
            if (btodo is None):
                return xa_typ_eval(lastb, nenv, rem, state)
            else:
                bn = head(btodo)
                nvn = str(xa_mac_bnd_var(bn))
                return xa_typ_eval(nth(1, bn), oenv, cons([1, nvn, tail(btodo), lastb, oenv, nenv], rem), state)
        elif al_equal(kind, 2):
            vn = nth(1, fr)
            btodo = nth(2, fr)
            lastb = nth(3, fr)
            cenv = nth(4, fr)
            btyp = (0 if (al_equal(val, "__err__") or (not (xa_sb_has_p(vn, nth(3, state)) is None))) else val)
            nenv = xa_avl_put(vn, btyp, cenv)
            if (btodo is None):
                return xa_typ_eval(lastb, nenv, rem, state)
            else:
                bn = head(btodo)
                nvn = str(xa_mac_bnd_var(bn))
                return xa_typ_eval(nth(1, bn), nenv, cons([2, nvn, tail(btodo), lastb, nenv], rem), state)
        elif al_equal(kind, 3):
            return xa_typ_cont(("bool" if al_equal(val, "bool") else 0), rem, state)
        elif al_equal(kind, 4):
            if al_truthy(xa_typ_is_struct_p(val)):
                return xa_typ_cont(xa_typ_st_field_for(val, nth(1, fr), state), rem, state)
            else:
                return xa_typ_cont(0, rem, state)
        elif al_equal(kind, 5):
            if al_truthy(xa_typ_is_struct_p(val)):
                return xa_typ_vecset_struct("vec-set", val, nth(1, fr), nth(2, fr), rem, state)
            else:
                return xa_typ_cont("vec", rem, state)
        elif al_equal(kind, 6):
            if (al_equal(val, "str") or
                al_equal(val, "slice") or
                al_equal(val, "i32-vec") or
                al_equal(val, "u8-vec")):
                return xa_typ_cont(1, rem, state)
            elif (al_equal(val, "f64-vec") or al_equal(val, "f32-vec")):
                return xa_typ_cont("f64", rem, state)
            else:
                arg1 = nth(1, fr)
                if (al_truthy(xa_typ_is_struct_p(val)) and numberp(arg1) and (arg1 >= 1)):
                    return xa_typ_cont(xa_typ_st_field_for(val, arg1, state), rem, state)
                else:
                    return xa_typ_cont(0, rem, state)
        elif al_equal(kind, 7):
            if (al_equal(val, "map") or
                al_equal(val, "vec") or
                al_equal(val, "i64-vec") or
                al_equal(val, "f64-vec") or
                al_equal(val, "f32-vec") or
                al_equal(val, "i32-vec") or
                al_equal(val, "u8-vec")):
                return xa_typ_cont(val, rem, state)
            elif al_truthy(xa_typ_is_struct_p(val)):
                return xa_typ_vecset_struct("put", val, nth(1, fr), nth(2, fr), rem, state)
            else:
                return xa_typ_cont(0, rem, state)
        elif al_equal(kind, 8):
            return xa_typ_cont((1 if al_equal(val, 1) else ("int" if (al_equal(val, "int") or al_equal(val, "num")) else 0)), rem, state)
        elif al_equal(kind, 9):
            if al_truthy(xa_typ_num_base_mono_p(val)):
                return xa_typ_eval(nth(1, fr), nth(2, fr), cons([10, val], rem), state)
            else:
                return xa_typ_cont(0, rem, state)
        elif al_equal(kind, 10):
            return xa_typ_cont(xa_typ_num_res_mono(nth(1, fr), val), rem, state)
        elif al_equal(kind, 12):
            if al_equal(val, nth(6, fr)):
                return xa_typ_vec_chk_step(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, state)
            else:
                return xa_typ_cont(nth(2, fr), rem, state)
        elif al_equal(kind, 13):
            if al_equal(val, "__err__"):
                return xa_typ_cont("__err__", rem, state)
            else:
                return xa_typ_cont((nth(1, fr) if al_equal(val, nth(2, fr)) else "vec"), rem, state)
        elif al_equal(kind, 14):
            return xa_typ_cont(xa_typ_ann_widen(nth(1, fr), val), rem, state)
        elif al_equal(kind, 15):
            return xa_typ_cont(xa_rec_mono_get(val, nth(1, fr)), rem, state)
        elif al_equal(kind, 16):
            k = xa_vlu_mono_vec_kind(val)
            if stringp(k):
                return xa_typ_cont(k, rem, state)
            elif (not (nth(1, fr) is None)):
                return xa_typ_eval(nth(1, fr), nth(2, fr), cons([16, None, None], rem), state)
            else:
                return xa_typ_cont(0, rem, state)
        else:
            return xa_typ_cont(0, rem, state)

# Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`).
def xa_typ_infer_val(expr, env, state):
    r = xa_typ_eval(expr, env, None, state)
    if al_equal(r, "__err__"):
        return 0
    else:
        return r

# Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum.
def xa_typ_merge_fp_flags(ptypes, pflags, acc):
    if (ptypes is None):
        return reverse(acc)
    else:
        pt = head(ptypes)
        pf = (0 if (pflags is None) else head(pflags))
        nf = (1 if (al_equal(pt, 1) or al_equal(pf, 1)) else 0)
        return xa_typ_merge_fp_flags(tail(ptypes), (None if (pflags is None) else tail(pflags)), cons(nf, acc))

# Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter.
def xa_typ_has_one_p(xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), 1):
        return True
    else:
        return xa_typ_has_one_p(tail(xs))

# Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
# inference proved them fixnum.
def xa_typ_enrich_ptypes(ptypes, pflags, acc):
    if (ptypes is None):
        return reverse(acc)
    else:
        pt = head(ptypes)
        pf = (0 if (pflags is None) else head(pflags))
        nt = (1 if (al_equal(pt, 0) and al_equal(pf, 1)) else pt)
        return xa_typ_enrich_ptypes(tail(ptypes), (None if (pflags is None) else tail(pflags)), cons(nt, acc))

# Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
# annotations.
def xa_typ_flags_to_ptypes(pflags, acc):
    if (pflags is None):
        return reverse(acc)
    else:
        return xa_typ_flags_to_ptypes(tail(pflags), cons((1 if al_equal(head(pflags), 1) else 0), acc))

# Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
# and inferred fixparams reinforce each other.
def xa_typ_sync_fix_loop(names, funs, ftypes, fixp):
    if (names is None):
        return cons(ftypes, fixp)
    else:
        fn = head(names)
        fhit = xa_sb_get_val(fn, ftypes)
        pflags = xa_sb_get_val(fn, fixp)
        if (not (fhit is None)):
            ptypes = head(fhit)
            ret = tail(fhit)
            mflags = xa_typ_merge_fp_flags(ptypes, pflags, None)
            nfixp = (xa_sb_put(fn, mflags, fixp) if al_truthy(xa_typ_has_one_p(mflags)) else fixp)
            eptypes = (ptypes if (pflags is None) else xa_typ_enrich_ptypes(ptypes, pflags, None))
            nftypes = (ftypes if (pflags is None) else xa_sb_put(fn, cons(eptypes, ret), ftypes))
            return xa_typ_sync_fix_loop(tail(names), funs, nftypes, nfixp)
        elif (not (pflags is None)):
            if al_truthy(xa_typ_has_one_p(pflags)):
                nptypes = xa_typ_flags_to_ptypes(pflags, None)
                return xa_typ_sync_fix_loop(tail(names), funs, xa_sb_put(fn, cons(nptypes, 0), ftypes), fixp)
            else:
                return xa_typ_sync_fix_loop(tail(names), funs, ftypes, fixp)
        else:
            return xa_typ_sync_fix_loop(tail(names), funs, ftypes, fixp)

# Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes.
def xa_typ_build_msets(names, funs, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        body = nth(3, funs.get(fn))
        ms = (None if (body is None) else xa_typ_scan_mset_loop(body, None))
        return xa_typ_build_msets(tail(names), funs, (acc if (ms is None) else map_put(acc, fn, ms)))

# Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`).
def xa_typ_infer_round(names, funs, ftypes, stypes, msets):
    if (names is None):
        return ftypes
    else:
        fn = head(names)
        fhit = xa_sb_get_val(fn, ftypes)
        ptypes = (None if (fhit is None) else head(fhit))
        ret = (0 if (fhit is None) else tail(fhit))
        if (not al_equal(ret, 0)):
            return xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
        else:
            frec = xa_sb_get_val(fn, funs)
            params = nth(2, frec)
            body = nth(3, frec)
            if (body is None):
                return xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
            else:
                mset = msets.get(fn)
                env0 = xa_typ_env_bind_params(params, ptypes, None)
                state = [fn, ftypes, stypes, mset, True, funs]
                inf = xa_typ_infer_val(xa_typ_last_expr(body), env0, state)
                if (al_equal(inf, 0) or al_equal(inf, "nil")):
                    return xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
                else:
                    nptypes = (xa_typ_mk_zeros(xa_list_len(params), None) if (ptypes is None) else ptypes)
                    return xa_typ_infer_round(tail(names), funs, xa_sb_put(fn, cons(nptypes, inf), ftypes), stypes, msets)

# Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
# argument position.
def xa_typ_builtin_vec3_arg(hn, argc, idx):
    if ((al_equal(argc, 1) and al_truthy(xa_str_in(hn, "f32-vec-len", "f32-vec-sum"))) or
        (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "f32-vec-dot", "f32-vec-add")))):
        return "f32-vec"
    elif (al_equal(argc, 2) and al_equal(hn, "f32-vec-scale")):
        if al_equal(idx, 0):
            return "f32-vec"
        else:
            return 0
    elif ((al_equal(argc, 2) and al_equal(hn, "f32-vec-ref")) or
        (al_equal(argc, 3) and al_equal(hn, "f32-vec-set"))):
        if al_equal(idx, 0):
            return "f32-vec"
        elif al_equal(idx, 1):
            return 1
        else:
            return 0
    elif (al_equal(argc, 2) and al_equal(hn, "f32-vec-make")):
        if al_equal(idx, 0):
            return 1
        else:
            return 0
    elif ((al_equal(argc, 1) and al_truthy(xa_str_in(hn, "i32-vec-len", "i32-vec-sum"))) or
        (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "i32-vec-add", "i32-vec-dot")))):
        return "i32-vec"
    elif ((al_equal(argc, 2) and al_equal(hn, "i32-vec-ref")) or
        (al_equal(argc, 3) and al_equal(hn, "i32-vec-set"))):
        if al_equal(idx, 0):
            return "i32-vec"
        else:
            return 1
    elif (al_equal(argc, 2) and al_equal(hn, "i32-vec-make")):
        return 1
    elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "u8-vec-len", "u8-vec-sum"))):
        return "u8-vec"
    elif ((al_equal(argc, 2) and
            al_truthy(xa_str_in(hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at"))) or
        (al_equal(argc, 3) and
            al_truthy(xa_str_in(hn, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "u8-vec-find"))) or
        (al_equal(argc, 4) and al_equal(hn, "u8-vec-fill"))):
        if al_equal(idx, 0):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 2) and al_equal(hn, "u8-vec-make")):
        return 1
    elif (al_equal(argc, 3) and al_equal(hn, "u8-vec-copy-str")):
        if al_equal(idx, 0):
            return "u8-vec"
        elif al_equal(idx, 1):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 5) and al_equal(hn, "u8-vec-copy-str-2d")):
        if al_equal(idx, 0):
            return "u8-vec"
        elif al_equal(idx, 4):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 5) and al_truthy(xa_str_in(hn, "u8-vec-copy", "u8-vec-eq-range"))):
        if (al_equal(idx, 0) or al_equal(idx, 2)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 6) and al_equal(hn, "u8-vec-lut256")):
        if (al_equal(idx, 0) or al_equal(idx, 2) or al_equal(idx, 4)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 6) and al_equal(hn, "u8-vec-swizzle4")):
        if (al_equal(idx, 0) or al_equal(idx, 2)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 7) and al_equal(hn, "u8-vec-deinterleave")):
        if (al_equal(idx, 0) or al_equal(idx, 3)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 7) and al_equal(hn, "u8-vec-interleave")):
        if (al_equal(idx, 0) or al_equal(idx, 2)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 8) and al_equal(hn, "u8-vec-blit-2d")):
        if (al_equal(idx, 0) or al_equal(idx, 3)):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 8) and al_equal(hn, "u8-vec-byte-op")):
        if al_equal(idx, 1):
            return "u8-vec"
        elif (al_equal(idx, 3) or al_equal(idx, 5)):
            return 0
        else:
            return 1
    elif (al_equal(argc, 8) and al_equal(hn, "u8-vec-macc-u8")):
        if al_equal(idx, 1):
            return 1
        elif (al_equal(idx, 6) or al_equal(idx, 7)):
            return "i64-vec"
        else:
            return "u8-vec"
    elif (al_equal(argc, 8) and al_equal(hn, "u8-vec-resample-h")):
        if al_equal(idx, 0):
            return "i32-vec"
        elif al_equal(idx, 2):
            return "u8-vec"
        elif (al_equal(idx, 1) or al_equal(idx, 3)):
            return 1
        else:
            return "i64-vec"
    elif (al_equal(argc, 8) and al_equal(hn, "u8-vec-resample-v16")):
        if al_equal(idx, 0):
            return "u8-vec"
        elif al_equal(idx, 2):
            return "i32-vec"
        elif (al_equal(idx, 1) or al_equal(idx, 3)):
            return 1
        else:
            return "i64-vec"
    elif (al_equal(argc, 9) and al_equal(hn, "u8-vec-png-unfilter-row")):
        if (al_equal(idx, 2) or al_equal(idx, 6)):
            return "u8-vec"
        elif al_equal(idx, 4):
            return 0
        else:
            return 1
    elif (al_equal(argc, 6) and al_equal(hn, "u8-vec-vp8-lpf")):
        if al_equal(idx, 1):
            return "u8-vec"
        else:
            return 1
    else:
        return None

# Recognize the arity of each strbuf append for typing and ownership transfer.
def xa_strbuf_update_p(hn, argc):
    return al_or(
        (
            al_or(
                xa_str_in(hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!"),
                lambda: al_or(xa_word_push_p(hn), lambda: xa_word_pushf_p(hn))
            )
            if al_equal(argc, 2)
            else None
        ),
        lambda: (
            xa_str_in(hn, "strbuf-push-slice!", "strbuf-push-backref!")
            if al_equal(argc, (3 if al_equal(hn, "strbuf-push-backref!") else 4))
            else None
        )
    )

# Filters builtin signatures by initial byte before checking arity and argument position.
def xa_typ_builtin_arg_type(hn, argc, idx):
    if al_num_eq(al_len(hn), 0):
        return 0
    else:
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 101):
            if (al_equal(argc, 1) and al_equal(hn, "ext-bytes-from-str")):
                return "str"
            elif (al_equal(argc, 1) and al_equal(hn, "ext-bytes-len")):
                return "ext-bytes"
            elif (al_equal(argc, 2) and
                al_truthy(xa_str_in(
                    hn,
                    "ext-bytes-u8-at",
                    "ext-bytes-u16-at",
                    "ext-bytes-u32-at",
                    "ext-bytes-i64-at",
                    "ext-bytes-u64-at"
                ))):
                if al_equal(idx, 0):
                    return "ext-bytes"
                else:
                    return 1
            elif (al_equal(argc, 2) and al_equal(hn, "ext-bytes-eq")):
                return "ext-bytes"
            elif (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "ext-bytes-slice", "ext-bytes-to-str"))):
                if al_equal(idx, 0):
                    return "ext-bytes"
                else:
                    return 1
            elif (al_equal(argc, 3) and al_equal(hn, "ext-bytes-eq-str-at")):
                if al_equal(idx, 0):
                    return "ext-bytes"
                elif al_equal(idx, 1):
                    return 1
                else:
                    return "str"
            elif (al_equal(argc, 4) and al_equal(hn, "ext-bytes-crc32c")):
                if al_equal(idx, 1):
                    return "ext-bytes"
                else:
                    return 1
            elif (al_equal(argc, 4) and al_equal(hn, "ext-bytes-cmp-str-range")):
                if al_equal(idx, 0):
                    return "ext-bytes"
                elif al_equal(idx, 3):
                    return "str"
                else:
                    return 1
            elif (al_equal(argc, 4) and al_truthy(xa_str_in(hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))):
                if al_equal(idx, 0):
                    return "ext-bytes"
                elif al_equal(idx, 2):
                    return "f32-vec"
                else:
                    return 1
            elif (al_equal(argc, 9) and al_equal(hn, "ext-bytes-f32-dot-batch")):
                if al_equal(idx, 0):
                    return "f32-vec"
                elif al_equal(idx, 1):
                    return "ext-bytes"
                elif al_equal(idx, 5):
                    return "i32-vec"
                elif al_equal(idx, 8):
                    return "f64-vec"
                else:
                    return 1
            elif (al_equal(argc, 5) and al_equal(hn, "ext-bytes-f32-certify-slab")):
                if al_equal(idx, 0):
                    return "ext-bytes"
                else:
                    return 1
            elif (al_equal(argc, 4) and al_equal(hn, "ext-bytes-f32-beam-search")):
                if al_equal(idx, 0):
                    return "f32-vec"
                elif al_equal(idx, 1):
                    return "ext-bytes"
                elif al_equal(idx, 2):
                    return "i64-vec"
                else:
                    return "f64-vec"
            else:
                return 0
        elif al_equal(__xar_case_k, 102):
            if (al_equal(argc, 1) and al_equal(hn, "ffi-ext-bytes-wrap")):
                return 1
            elif (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr"))):
                return "int"
            elif ((al_equal(hn, "fx-") and (al_equal(argc, 1) or al_equal(argc, 2))) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(
                        hn,
                        "fx+",
                        "fx*",
                        "fx/",
                        "fxmod",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "fxmulhi"
                    )))):
                return 1
            elif ((al_equal(argc, 1) and
                    al_truthy(xa_str_in(hn, "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64->int", "f64->str", "f64->bits"))) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64=")))):
                return "f64"
            elif ((al_equal(argc, 1) and al_truthy(xa_str_in(hn, "f64-vec-len", "f64-vec-sum"))) or
                (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul")))):
                return "f64-vec"
            elif (al_equal(argc, 2) and al_equal(hn, "f64-vec-scale")):
                if al_equal(idx, 0):
                    return "f64-vec"
                else:
                    return "f64"
            elif (al_equal(argc, 3) and al_equal(hn, "f64-vec-set")):
                if al_equal(idx, 0):
                    return "f64-vec"
                elif al_equal(idx, 1):
                    return 1
                else:
                    return 0
            elif (al_equal(argc, 2) and al_equal(hn, "f64-vec-ref")):
                if al_equal(idx, 0):
                    return "f64-vec"
                else:
                    return 1
            elif (al_equal(argc, 2) and al_equal(hn, "f64-vec-make")):
                if al_equal(idx, 0):
                    return 1
                else:
                    return 0
            elif (al_equal(argc, 1) and al_equal(hn, "force")):
                return "future"
            else:
                ty = xa_typ_builtin_vec3_arg(hn, argc, idx)
                if (ty is None):
                    return 0
                else:
                    return ty
        elif al_equal(__xar_case_k, 105):
            if (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "i64-popcnt", "i64-ctz", "i64-clz"))):
                return "int"
            elif (al_equal(argc, 2) and al_equal(hn, "i64-vec-make")):
                return 1
            elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "i64-vec-len", "i64-vec-sum"))):
                return "i64-vec"
            elif (al_equal(argc, 2) and al_equal(hn, "i64-vec-ref")):
                if al_equal(idx, 0):
                    return "i64-vec"
                else:
                    return 1
            elif (al_equal(argc, 3) and al_equal(hn, "i64-vec-set")):
                if al_equal(idx, 0):
                    return "i64-vec"
                elif al_equal(idx, 1):
                    return 1
                else:
                    return "int"
            else:
                ty = xa_typ_builtin_vec3_arg(hn, argc, idx)
                if (ty is None):
                    return 0
                else:
                    return ty
        elif al_equal(__xar_case_k, 117):
            ty = xa_typ_builtin_vec3_arg(hn, argc, idx)
            if (ty is None):
                return xa_word_arg_type(hn, argc, idx)
            else:
                return ty
        elif al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116):
            if (al_equal(argc, 1) and al_equal(hn, "strbuf-new")):
                return 1
            elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!"))):
                return "strbuf"
            elif al_truthy(xa_strbuf_update_p(hn, argc)):
                if al_equal(idx, 0):
                    return "strbuf"
                elif al_equal(hn, "strbuf-push-i64!"):
                    return 0
                elif (al_equal(idx, 1) and al_truthy(xa_str_in(hn, "strbuf-push-str!", "strbuf-push-slice!"))):
                    return "str"
                elif al_truthy(xa_word_pushf_p(hn)):
                    return "num"
                else:
                    if al_truthy(xa_word_push_p(hn)):
                        return "int"
                    else:
                        return 1
            elif ((al_equal(argc, 4) and al_equal(hn, "bytes-find-byte-in")) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hn, "bytes-find-json-special", "bytes-skip-json-ws"))) or
                (al_equal(argc, 2) and al_equal(hn, "bytes-find-html-special"))):
                if al_equal(idx, 0):
                    return "str"
                else:
                    return 1
            elif (al_equal(argc, 3) and al_equal(hn, "bytes-span-eq")):
                if al_equal(idx, 1):
                    return 1
                else:
                    return "str"
            elif (al_truthy(xa_str_in(hn, "string-append", "cat")) or
                (al_equal(argc, 2) and al_equal(hn, "hmac-sha256")) or
                (al_equal(argc, 1) and
                    al_truthy(xa_str_in(hn, "string-length", "string-downcase", "string-to-symbol", "sha256", "try-parse-lisp")))):
                return "str"
            elif ((al_equal(argc, 2) and al_truthy(xa_str_in(hn, "string-ref", "char-code-at", "byte"))) or
                (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "substring", "sub")))):
                if al_equal(idx, 0):
                    return "str"
                else:
                    return 1
            elif (al_equal(argc, 1) and al_equal(hn, "symbol-to-string")):
                return "sym"
            elif (al_equal(argc, 1) and al_equal(hn, "number-to-string")):
                return "int"
            elif (al_equal(argc, 2) and al_equal(idx, 0) and al_equal(hn, "send")):
                return "pid"
            elif (al_equal(argc, 2) and al_equal(idx, 0) and al_equal(hn, "has")):
                return "map"
            else:
                return xa_word_arg_type(hn, argc, idx)
        elif al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 109):
            if (al_equal(argc, 1) and al_equal(hn, "monitor")):
                return "pid"
            elif (al_equal(argc, 2) and al_equal(hn, "mod")):
                return "int"
            elif ((al_equal(argc, 1) and al_truthy(xa_str_in(hn, "map-len", "map-keys"))) or
                (al_equal(argc, 2) and
                    (al_equal(hn, "map-merge") or
                        (al_equal(idx, 0) and al_truthy(xa_str_in(hn, "map-get", "get", "map-has", "map-del", "del"))))) or
                (al_equal(argc, 3) and
                    al_equal(idx, 0) and
                    al_truthy(xa_str_in(hn, "map-put", "map-get-or", "get-or"))) or
                (al_equal(argc, 3) and al_equal(idx, 2) and al_equal(hn, "map-fold"))):
                return "map"
            else:
                return xa_typ_mut_bytes_arg_type(hn, argc, idx)
        elif al_equal(__xar_case_k, 112):
            if ((al_equal(argc, 1) and al_equal(hn, "pvec-len")) or
                (al_equal(argc, 2) and al_equal(idx, 0) and al_truthy(xa_str_in(hn, "pvec-ref", "pvec-push"))) or
                (al_equal(argc, 3) and al_equal(idx, 0) and al_truthy(xa_str_in(hn, "pvec-set", "pvec-get-or")))):
                return "pvec"
            elif ((al_equal(argc, 2) and al_equal(idx, 1) and al_equal(hn, "pvec-ref")) or
                (al_equal(argc, 3) and al_equal(idx, 1) and al_truthy(xa_str_in(hn, "pvec-set", "pvec-get-or")))):
                return 1
            elif (al_equal(argc, 2) and al_equal(idx, 1) and al_equal(hn, "pmap-vec")):
                return "vec"
            else:
                return 0
        elif al_equal(__xar_case_k, 118):
            if (al_equal(argc, 3) and al_equal(hn, "vec-get-or")):
                if al_equal(idx, 0):
                    return "vec"
                elif al_equal(idx, 1):
                    return 1
                else:
                    return 0
            else:
                return xa_word_arg_type(hn, argc, idx)
        elif al_equal(__xar_case_k, 97):
            if (al_equal(argc, 2) and al_equal(idx, 1) and al_equal(hn, "at")):
                return 1
            else:
                return xa_word_arg_type(hn, argc, idx)
        else:
            return 0

# Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
# final tail expression.
def xa_typ_chk_push_seq(exprs, env, exp, stk):
    if (exprs is None):
        return stk
    elif (tail(exprs) is None):
        return cons([head(exprs), env, exp], stk)
    else:
        return xa_typ_chk_push_seq(tail(exprs), env, exp, cons([head(exprs), env, 0], stk))

# Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings.
def xa_typ_chk_let_bnds(bnds, oenv, cenv, state, stk):
    if (bnds is None):
        return cons(cenv, stk)
    else:
        b = head(bnds)
        vn = str(xa_mac_bnd_var(b))
        rhs = nth(1, b)
        tb = xa_typ_infer_val(rhs, oenv, state)
        tbind = (tb if (xa_sb_has_p(vn, nth(3, state)) is None) else 0)
        return xa_typ_chk_let_bnds(tail(bnds), oenv, xa_avl_put(vn, tbind, cenv), state, cons([rhs, oenv, 0], stk))

# Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
# subsequent bindings.
def xa_typ_chk_letstar_bnds(bnds, cenv, state, stk):
    if (bnds is None):
        return cons(cenv, stk)
    else:
        b = head(bnds)
        vn = str(xa_mac_bnd_var(b))
        rhs = nth(1, b)
        tb = xa_typ_infer_val(rhs, cenv, state)
        tbind = (tb if (xa_sb_has_p(vn, nth(3, state)) is None) else 0)
        return xa_typ_chk_letstar_bnds(tail(bnds), xa_avl_put(vn, tbind, cenv), state, cons([rhs, cenv, 0], stk))

# Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
# test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
def xa_typ_chk_test_only(test, env, exp, state):
    if al_equal(exp, 0):
        return True
    else:
        tr = (
            "bool"
            if al_truthy(xa_typ_cond_catch_all_p(test, env, nth(5, state)))
            else xa_typ_eval(test, env, None, state)
        )
        vt = (xa_typ_opt_inner(tr) if al_truthy(xa_typ_is_opt_p(tr)) else tr)
        if (al_equal(tr, "nil") or al_equal(tr, "__err__")):
            return True
        elif al_truthy(xa_typ_compat_p(vt, exp)):
            return True
        else:
            raise RuntimeError(("Type error in " + (head(state) + (": return expected " + (xa_typ_name(exp) + (", got " + xa_typ_name(vt)))))))

# Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
# catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
def xa_typ_chk_cond_cls(cls, env, exp, stk, state, exh):
    if (cls is None):
        if (al_truthy(exh) or al_equal(exp, 0)):
            return stk
        else:
            return cons([None, env, exp], stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_typ_chk_cond_cls(tail(cls), env, exp, stk, state, exh)
        else:
            test = head(cl)
            test_stk = cons([test, env, 0], stk)
            branch = xa_typ_f64_test_env(test, True, env, state)
            next = xa_typ_f64_test_env(test, None, env, state)
            body_stk = (
                (
                    (lambda _ok: test_stk)(xa_typ_chk_test_only(test, env, exp, state))
                    if (tail(cl) is None)
                    else xa_typ_chk_push_seq(tail(cl), tail(branch), exp, test_stk)
                )
                if al_truthy(branch)
                else test_stk
            )
            if ((next is None) or al_truthy(xa_typ_cond_catch_all_p(test, env, nth(5, state)))):
                return body_stk
            else:
                return xa_typ_chk_cond_cls(tail(cls), tail(next), exp, body_stk, state, (exh if al_truthy(exh) else xa_typ_cond_local_never_nil_p(test, env, state, True)))

# Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
# checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
def xa_typ_chk_case_cls(cls, hasdef, env, exp, stk):
    if (cls is None):
        if (al_truthy(hasdef) or al_equal(exp, 0)):
            return stk
        else:
            return cons([None, env, exp], stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_typ_chk_case_cls(tail(cls), hasdef, env, exp, stk)
        else:
            nd = (
                hasdef
                if al_truthy(hasdef)
                else (xa_case_is_def_head_p(head(cl)) if pairp(tail(cl)) else None)
            )
            s1 = (
                (stk if al_equal(exp, 0) else cons([None, env, exp], stk))
                if (tail(cl) is None)
                else xa_typ_chk_push_seq(tail(cl), env, exp, stk)
            )
            return xa_typ_chk_case_cls(tail(cls), nd, env, exp, s1)

# Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type.
def xa_typ_chk_push_all0(exprs, env, stk):
    if (exprs is None):
        return stk
    else:
        return xa_typ_chk_push_all0(tail(exprs), env, cons([head(exprs), env, 0], stk))

# Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
# because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
def xa_typ_opt_defer_p(ta, exp, stypes):
    return (
        (
            (xa_sb_has_p(" ?has_gen", stypes) if (not (stypes is None)) else None)
            if al_truthy(al_or(
                xa_typ_opt_like_p(exp),
                lambda: (al_equal(exp, "nil") or (al_equal(exp, "bool") or al_equal(exp, "list")))
            ))
            else None
        )
        if al_truthy(xa_typ_opt_like_p(ta))
        else None
    )

# Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair.
def xa_typ_opt_like_p(tp):
    return al_or(xa_typ_is_opt_p(tp), lambda: (pairp(tp) and al_eq(head(tp), sym("opt"))))

# Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type.
def xa_typ_chk_fn_args(hn, args, ptypes, env, state):
    if ((args is None) or (ptypes is None)):
        return True
    else:
        tk = head(ptypes)
        if al_equal(tk, 0):
            return xa_typ_chk_fn_args(hn, tail(args), tail(ptypes), env, state)
        else:
            ta = xa_typ_infer_val(head(args), env, state)
            if (al_truthy(xa_typ_compat_p(ta, tk)) or al_truthy(xa_typ_opt_defer_p(ta, tk, nth(2, state)))):
                return xa_typ_chk_fn_args(hn, tail(args), tail(ptypes), env, state)
            else:
                raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected " + (xa_typ_name(tk) + (", got " + xa_typ_name(ta)))))))))

# Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking).
def xa_typ_non_num_p(ta0):
    ta = (xa_typ_opt_inner(ta0) if al_truthy(xa_typ_is_opt_p(ta0)) else ta0)
    if al_truthy(xa_norm_or_desc_p(ta)):
        return xa_typ_non_num_all_p(tail(ta))
    elif (pairp(ta) and al_eq(head(ta), sym("opt"))):
        return xa_typ_non_num_p(tail(ta))
    else:
        return (
            al_bool((not al_equal(ta, 0))) and
            (
                al_bool((not al_equal(ta, 1))) and
                (
                    al_bool((not al_equal(ta, "i64b"))) and
                    (
                        al_bool((not al_equal(ta, "int"))) and
                        (
                            al_bool((not al_equal(ta, "num"))) and
                            (al_bool((not al_equal(ta, "f64"))) and al_bool((not al_equal(ta, "__err__"))))
                        )
                    )
                )
            )
        )

# Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
# permissive on a union that still has a numeric member, because flow-sensitive narrowing
# (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
def xa_typ_non_num_all_p(ms):
    if (ms is None):
        return None
    elif (xa_typ_non_num_p(head(ms)) is None):
        return None
    elif (tail(ms) is None):
        return True
    else:
        return xa_typ_non_num_all_p(tail(ms))

# Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
# checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
def xa_typ_non_pair_p(ta0):
    ta = (xa_typ_opt_inner(ta0) if al_truthy(xa_typ_is_opt_p(ta0)) else ta0)
    if al_truthy(xa_norm_or_desc_p(ta)):
        return xa_typ_non_pair_all_p(tail(ta))
    elif (pairp(ta) and al_eq(head(ta), sym("opt"))):
        return xa_typ_non_pair_p(tail(ta))
    else:
        return (
            al_bool((not al_equal(ta, 0))) and
            (
                al_bool((not al_equal(ta, "__err__"))) and
                (
                    al_bool((not al_equal(ta, "nil"))) and
                    (al_bool((not al_equal(ta, "pair"))) and al_bool((not al_equal(ta, "list"))))
                )
            )
        )

# Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
# permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
# un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
def xa_typ_non_pair_all_p(ms):
    if (ms is None):
        return None
    elif (xa_typ_non_pair_p(head(ms)) is None):
        return None
    elif (tail(ms) is None):
        return True
    else:
        return xa_typ_non_pair_all_p(tail(ms))

# Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`.
def xa_typ_unwrap_opt_str(t0):
    if (stringp(t0) and (al_len(t0) >= 5) and al_equal(al_sub(t0, 0, 4), "opt:")):
        inner = al_sub(t0, 4, al_len(t0))
        if al_equal(inner, "i64"):
            return 1
        else:
            return xa_typ_unwrap_opt_str(inner)
    else:
        return t0

# Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test.
def xa_typ_null_else_env(test, env, state):
    if (pairp(test) and
        symbolp(head(test)) and
        pairp(tail(test)) and
        (tail(tail(test)) is None) and
        symbolp(nth(1, test))):
        rhn = str(head(test))
        bn = xa_bi_name(rhn)
        unshad = al_or(
            xa_bi_alias_p(rhn),
            lambda: (
                al_bool((xa_sb_has_p(rhn, env) is None)) and
                al_bool((xa_sb_has_p(rhn, nth(5, state)) is None))
            )
        )
        if (al_equal(bn, "null") and al_truthy(unshad)):
            vn = str(nth(1, test))
            mset = nth(4, state)
            cur = (0 if al_truthy(xa_sb_has_p(vn, mset)) else xa_typ_env_get(vn, env))
            if (stringp(cur) and (al_len(cur) >= 5) and al_equal(al_sub(cur, 0, 4), "opt:")):
                return xa_avl_put(vn, xa_typ_unwrap_opt_str(cur), env)
            else:
                return env
        else:
            return env
    else:
        return env

# Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions).
def xa_typ_pairp_env_loop(stk, env, state):
    if (stk is None):
        return env
    else:
        c = head(stk)
        rem = tail(stk)
        if (pairp(c) and symbolp(head(c)) and al_equal(str(head(c)), "and")):
            return xa_typ_pairp_env_loop(xa_rev_prepend(tail(c), rem), env, state)
        elif (pairp(c) and
            symbolp(head(c)) and
            al_equal(xa_bi_name(str(head(c))), "pairp") and
            pairp(tail(c)) and
            (tail(tail(c)) is None) and
            symbolp(nth(1, c))):
            rhn = str(head(c))
            unshad = al_or(
                xa_bi_alias_p(rhn),
                lambda: (
                    al_bool((xa_sb_has_p(rhn, env) is None)) and
                    al_bool((xa_sb_has_p(rhn, nth(5, state)) is None))
                )
            )
            vn = str(nth(1, c))
            mset = nth(4, state)
            cur = xa_typ_env_get(vn, env)
            return xa_typ_pairp_env_loop(rem, (
                env
                if ((unshad is None) or
                    al_truthy(xa_sb_has_p(vn, mset)) or
                    al_equal(cur, "pair") or
                    al_equal(cur, "list"))
                else xa_avl_put(vn, "pair", env)
            ), state)
        else:
            return xa_typ_pairp_env_loop(rem, env, state)

# Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
# `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
def xa_typ_chk_bi_args(hn, argc, args, idx, env, state):
    if (al_equal(idx, 0) and al_truthy(xa_vlu_bi_p(hn, argc))):
        return xa_vlu_mono_chk_bi(hn, argc, args, env, state)
    elif (args is None):
        return True
    else:
        tk = xa_typ_bi_argk(hn, argc, args, idx, env, state)
        if (not al_equal(tk, 0)):
            ta = xa_typ_infer_val(head(args), env, state)
            ok = (
                al_or(xa_typ_compat_p(ta, "sym"), lambda: xa_typ_compat_p(ta, "bool"))
                if (al_equal(hn, "symbol-to-string") and al_equal(argc, 1))
                else xa_typ_compat_p(ta, tk)
            )
            if al_truthy(ok):
                return xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
            else:
                raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected " + (xa_typ_name(tk) + (", got " + xa_typ_name(ta)))))))))
        elif al_truthy(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">=")):
            ta = xa_typ_infer_val(head(args), env, state)
            if al_truthy(xa_typ_non_num_p(ta)):
                raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected numeric, got " + xa_typ_name(ta)))))))
            else:
                return xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
        elif ((al_equal(hn, "car") or al_equal(hn, "cdr")) and
            al_equal(argc, 1) and
            (not numberp(head(args)))):
            ta = xa_typ_infer_val(head(args), env, state)
            if al_truthy(xa_typ_non_pair_p(ta)):
                raise RuntimeError(("Type error in " + (head(state) + (": argument to " + (hn + (" expected pair/list, got " + xa_typ_name(ta)))))))
            else:
                return xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
        else:
            return xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)

# Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
# (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
def xa_typ_chk_ret(expr, env, exp, state):
    if al_equal(exp, 0):
        return True
    else:
        tr = xa_typ_eval(expr, env, None, state)
        if al_equal(tr, "__err__"):
            return True
        elif al_truthy(xa_typ_compat_p(tr, exp)):
            return True
        elif al_truthy(xa_typ_opt_defer_p(tr, exp, nth(2, state))):
            return True
        else:
            raise RuntimeError(("Type error in " + (head(state) + (": return expected " + (xa_typ_name(exp) + (", got " + xa_typ_name(tr)))))))

# Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
# recursively checking arguments.
def xa_typ_chk_call(hn, args, expr, env, exp, rem, state):
    _nt = xa_nt_chk_mono_call(hn, args, expr, env, exp, state)
    ok1 = (True if al_equal(exp, 0) else xa_typ_chk_ret(expr, env, exp, state))
    ok2 = (
        (
            lambda fhit:
                ((
                    lambda ptypes:
                        (
                            xa_typ_chk_fn_args(hn, args, ptypes, env, state)
                            if (al_equal(xa_list_len(args), xa_list_len(ptypes)) and
                                ((
                                    xa_sb_get((" ?rest:" + hn), nth(2, state))
                                    if al_truthy(xa_rest_any_p(nth(2, state)))
                                    else None
                                ) is None))
                            else True
                        )
                )(head(fhit)) if (not (fhit is None)) else (xa_typ_chk_bi_args(xa_bi_name(hn), xa_list_len(args), args, 0, env, state) if (xa_sb_has_p(hn, nth(5, state)) is None) else True))
        )(xa_sb_get_val(hn, nth(1, state)))
        if (xa_sb_has_p(hn, env) is None)
        else True
    )
    if (al_truthy(ok1) and al_truthy(ok2)):
        return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
    else:
        return None

# Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
# enclosing expected type.
def xa_typ_chk_setq(args, env, exp, rem, state):
    rhs = (nth(1, args) if pairp(tail(args)) else None)
    trhs = xa_typ_infer_val(rhs, env, state)
    tv = (xa_typ_env_get(str(head(args)), env) if (pairp(args) and symbolp(head(args))) else 0)
    if ((not al_equal(tv, 0)) and (not al_truthy(xa_typ_compat_p(trhs, tv)))):
        raise RuntimeError(("Type error in " + (head(state) + (": setq expected " + (xa_typ_name(tv) + (", got " + xa_typ_name(trhs)))))))
    elif ((not al_equal(exp, 0)) and (not al_truthy(xa_typ_compat_p(trhs, exp)))):
        raise RuntimeError(("Type error in " + (head(state) + (": return expected " + (xa_typ_name(exp) + (", got " + xa_typ_name(trhs)))))))
    else:
        return xa_typ_chk_loop((cons([rhs, env, 0], rem) if pairp(tail(args)) else rem), state)

# Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests.
def xa_typ_chk_short_circuit(args, truth, env, stk, state):
    if (args is None):
        return stk
    else:
        test = head(args)
        next = xa_typ_f64_test_env(test, truth, env, state)
        s1 = cons([test, env, 0], stk)
        if al_truthy(next):
            nenv = (xa_typ_pairp_env_loop([test], tail(next), state) if al_truthy(truth) else tail(next))
            return xa_typ_chk_short_circuit(tail(args), truth, nenv, s1, state)
        else:
            return s1

# Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types.
def xa_typ_chk_loop(stk, state):
    if (stk is None):
        return True
    else:
        item = head(stk)
        rem = tail(stk)
        expr = head(item)
        env = nth(1, item)
        exp = nth(2, item)
        if (pairp(expr) is None):
            if (al_truthy(xa_nt_chk_sym_val(expr, env, nth(2, state))) and
                (al_equal(exp, 0) or al_truthy(xa_typ_chk_ret(expr, env, exp, state)))):
                return xa_typ_chk_loop(rem, state)
            else:
                return None
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_typ_chk_loop(xa_typ_chk_push_all0(expr, env, rem), state)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    if (al_equal(exp, 0) or al_truthy(xa_typ_chk_ret(expr, env, exp, state))):
                        return xa_typ_chk_loop(rem, state)
                    else:
                        return None
                elif al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("with-arena")):
                    return xa_typ_chk_loop(xa_typ_chk_push_seq(args, env, exp, rem), state)
                elif al_equal(__xar_case_k, sym("let")):
                    res = xa_typ_chk_let_bnds(head(args), env, env, state, rem)
                    return xa_typ_chk_loop(xa_typ_chk_push_seq(tail(args), head(res), exp, tail(res)), state)
                elif al_equal(__xar_case_k, sym("let*")):
                    res = xa_typ_chk_letstar_bnds(head(args), env, state, rem)
                    return xa_typ_chk_loop(xa_typ_chk_push_seq(tail(args), head(res), exp, tail(res)), state)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    s1 = cons([nth(1, args), env, 0], rem)
                    nenv = xa_typ_env_shadow(head(args), env)
                    return xa_typ_chk_loop(xa_typ_chk_push_seq(tail(tail(args)), nenv, exp, s1), state)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if al_truthy(xa_typ_chk_ret(expr, env, exp, state)):
                        lh = xa_parse_lambda_hdr(args)
                        nenv = xa_typ_env_shadow(nth(1, lh), env)
                        return xa_typ_chk_loop(xa_typ_chk_push_all0(nth(4, lh), nenv, rem), state)
                    else:
                        return None
                elif al_equal(__xar_case_k, sym("if")):
                    yes = (xa_typ_f64_test_env(head(args), True, env, state) if pairp(args) else cons(True, env))
                    no = (xa_typ_f64_test_env(head(args), None, env, state) if pairp(args) else cons(True, env))
                    tenv = (xa_typ_pairp_env_loop([head(args)], tail(yes), state) if (al_truthy(yes) and pairp(args)) else (tail(yes) if al_truthy(yes) else env))
                    eenv = (xa_typ_null_else_env(head(args), tail(no), state) if (al_truthy(no) and pairp(args)) else (tail(no) if al_truthy(no) else env))
                    s1 = (
                        cons([(nth(2, args) if pairp(tail(tail(args))) else None), eenv, exp], rem)
                        if al_truthy(no)
                        else rem
                    )
                    s2 = (cons([nth(1, args), tenv, exp], s1) if (al_truthy(yes) and pairp(tail(args))) else s1)
                    s3 = (cons([head(args), env, 0], s2) if pairp(args) else s2)
                    return xa_typ_chk_loop(s3, state)
                elif al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")):
                    if al_truthy(xa_typ_chk_ret(expr, env, exp, state)):
                        return xa_typ_chk_loop(xa_typ_chk_short_circuit(args, al_eq(hd, sym("and")), env, rem, state), state)
                    else:
                        return None
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_typ_chk_loop(xa_typ_chk_cond_cls(args, env, exp, rem, state, None), state)
                elif al_equal(__xar_case_k, sym("case")):
                    s1 = (cons([head(args), env, 0], rem) if pairp(args) else rem)
                    s2 = (xa_typ_chk_case_cls(tail(args), xa_nt_chk_case_mono(
                        head(args),
                        tail(args),
                        env,
                        state,
                        xa_sym_case_exh_mono(head(args), tail(args), env, state)
                    ), env, exp, s1) if pairp(tail(args)) else (s1 if al_equal(exp, 0) else cons([None, env, exp], s1)))
                    return xa_typ_chk_loop(s2, state)
                elif al_equal(__xar_case_k, sym("error")):
                    if ((xa_sb_has_p("error", env) is None) and (xa_sb_has_p("error", nth(5, state)) is None)):
                        return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
                    else:
                        return xa_typ_chk_call("error", args, expr, env, exp, rem, state)
                else:
                    hn = str(hd)
                    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                        if al_equal(hn, "__xa_vec_lit"):
                            if al_truthy(xa_typ_chk_ret(expr, env, exp, state)):
                                return xa_typ_chk_loop(rem, state)
                            else:
                                return None
                        elif al_equal(hn, "__xa_contract_fail"):
                            return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
                        elif al_equal(hn, "__xa_uniq"):
                            if al_truthy(xa_mty_marker_spec(args)):
                                if al_truthy(xa_mty_legacy_inner_p(args)):
                                    return xa_typ_chk_loop(cons([nth(1, args), env, exp], rem), state)
                                else:
                                    return xa_typ_chk_loop(rem, state)
                            elif al_truthy(xa_trdyn_mspec(args)):
                                return xa_typ_chk_loop(rem, state)
                            elif (not (xa_gtyp_mfld_spec(args) is None)):
                                if al_truthy(xa_typ_chk_ret(expr, env, exp, state)):
                                    return xa_typ_chk_loop(rem, state)
                                else:
                                    return None
                            elif (pairp(tail(args)) and pairp(tail(tail(args))) and al_truthy(xa_cc_copy_tag_p(nth(2, args)))):
                                return xa_typ_chk_loop(cons([nth(1, nth(2, args)), env, exp], rem), state)
                            elif pairp(tail(args)):
                                return xa_typ_chk_loop(cons([nth(1, args), env, exp], rem), state)
                            else:
                                return xa_typ_chk_loop(rem, state)
                        elif al_equal(hn, "__xa_setq"):
                            return xa_typ_chk_setq(args, env, exp, rem, state)
                        else:
                            return xa_typ_chk_call(hn, args, expr, env, exp, rem, state)
                    else:
                        return xa_typ_chk_call(hn, args, expr, env, exp, rem, state)

# Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
# `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
def xa_gtyp_norm_base(t0):
    if ((t0 is None) or al_equal(t0, 0)):
        return None
    elif al_equal(t0, 1):
        return "i64"
    elif stringp(t0):
        if al_equal(t0, "any"):
            return None
        elif (al_equal(t0, "i64") or al_equal(t0, "fixnum")):
            return "i64"
        elif al_equal(t0, "int"):
            return "int"
        elif (al_equal(t0, "num") or al_equal(t0, "number")):
            return "num"
        elif al_equal(t0, "float"):
            return "f64"
        elif al_equal(t0, "boolean"):
            return "bool"
        elif al_equal(t0, "string"):
            return "str"
        elif al_equal(t0, "symbol"):
            return "sym"
        elif al_equal(t0, "vector"):
            return "vec"
        elif al_equal(t0, "pvec"):
            return "pvec"
        elif al_equal(t0, "function"):
            return "fn"
        elif al_truthy(xa_typ_is_vecn_p(t0)):
            vk = xa_typ_vecn_kind(t0)
            vl = xa_typ_vecn_len(t0)
            if ((not (vl is None)) and (not al_truthy(xa_vlin_desc_suffix_p(xa_vecn_desc_suffix(t0))))):
                return xa_gtyp_mk_vn(vk, (None if al_equal(vk, "vec") else xa_vecn_packed_elem(vk)), vl)
            else:
                return vk
        elif al_truthy(xa_typ_is_tup_p(t0)):
            return "vec"
        elif al_truthy(xa_typ_rec_code_p(t0)):
            return xa_gtrec_from_code(t0)
        elif al_truthy(xa_typ_is_opt_p(t0)):
            in_ = xa_typ_opt_inner(t0)
            return xa_gtyp_mk_opt(("i64" if al_equal(in_, 1) else (xa_gtrec_from_code(in_) if al_truthy(xa_typ_rec_code_p(in_)) else in_)))
        else:
            return t0
    elif al_truthy(xa_norm_or_desc_p(t0)):
        return xa_gtyp_mk_or(xa_gtyp_norm_list(tail(t0), None))
    elif (pairp(t0) and al_eq(head(t0), sym("opt")) and al_truthy(xa_norm_or_desc_p(tail(t0)))):
        return xa_gtyp_mk_opt(xa_gtyp_mk_or(xa_gtyp_norm_list(tail(tail(t0)), None)))
    else:
        return None

# Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
# signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
# nominal newtypes); anything wider is the exact `int`.
def xa_gtyp_int_lit_type(x):
    if al_truthy(xa_fixnum_fits(x)):
        return "i64"
    elif ((x >= -9223372036854775808) and (x <= 9223372036854775807)):
        return "i64b"
    else:
        return "int"

# Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
# inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
def xa_gtyp_mk_opt_k(t0, inf):
    if (t0 is None):
        return None
    elif al_truthy(xa_gtyp_ea_p(t0)):
        return ["ea"]
    elif al_truthy(xa_gtyp_ja_p(t0)):
        return xa_gtyp_mk_ja([t0, "nil"])
    elif al_equal(t0, "__err__"):
        return "nil"
    elif (al_equal(t0, "bool") or al_equal(t0, "list") or al_equal(t0, "nil")):
        return t0
    elif (pairp(t0) and al_equal(head(t0), "?")):
        if (al_truthy(inf) and (not (xa_nth_safe(2, t0) is None))):
            return t0
        else:
            return ["?", nth(1, t0)]
    elif (pairp(t0) and
        (al_equal(head(t0), "g") or al_equal(head(t0), "h")) and
        al_equal(nth(1, t0), "list")):
        return t0
    else:
        if al_truthy(inf):
            return ["?", t0, sym("inf")]
        else:
            return ["?", t0]

# Constructs an explicit normalized nullable generic type `("?" t0)`.
def xa_gtyp_mk_opt(t0):
    return xa_gtyp_mk_opt_k(t0, None)

# Tail-recursive structural membership test deduplicating closed-union members.
def xa_gtyp_or_member_p(m, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), m):
        return True
    else:
        return xa_gtyp_or_member_p(m, tail(xs))

# Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
# `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
# and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
def xa_gtyp_or_add(m, acc):
    if al_eq(acc, sym("ea")):
        return acc
    elif al_truthy(xa_gtyp_ea_p(m)):
        return sym("ea")
    elif al_eq(acc, sym("any")):
        return acc
    elif (m is None):
        return sym("any")
    elif al_eq(acc, sym("over")):
        return acc
    elif al_equal(m, "__err__"):
        return acc
    elif al_equal(m, "nil"):
        return cons(head(acc), True)
    elif al_truthy(xa_gtyp_ja_p(m)):
        if al_eq(nth(1, m), sym("over")):
            return sym("over")
        else:
            return xa_gtyp_or_add_list(nth(1, m), acc)
    elif (pairp(m) and al_equal(head(m), "?")):
        return xa_gtyp_or_add(nth(1, m), cons(head(acc), True))
    elif (pairp(m) and al_equal(head(m), "or")):
        return xa_gtyp_or_add_list(nth(1, m), acc)
    elif al_truthy(xa_gtyp_or_member_p(m, head(acc))):
        return acc
    else:
        return cons(cons(m, head(acc)), tail(acc))

# Folds a member list into a closed-union accumulator.
def xa_gtyp_or_add_list(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_gtyp_or_add_list(tail(ms), xa_gtyp_or_add(head(ms), acc))

# Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
# or their nullable `("?" ...)` wrapper.
def xa_gtyp_mk_or_fin_k(rs, optp, inf):
    if (rs is None):
        if al_truthy(optp):
            return "nil"
        else:
            return None
    elif (tail(rs) is None):
        if al_truthy(optp):
            return xa_gtyp_mk_opt(head(rs))
        else:
            return head(rs)
    else:
        u = (["or", rs, sym("inf")] if al_truthy(inf) else ["or", rs])
        if al_truthy(optp):
            return xa_gtyp_mk_opt(u)
        else:
            return u

# Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper.
def xa_gtyp_mk_or_fin(rs, optp):
    return xa_gtyp_mk_or_fin_k(rs, optp, None)

# Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
# runs for union subtyping.
def xa_gtyp_or_lim():
    return 32

# Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`.
def xa_gtyp_or_budget_err(subst):
    fn = (None if (subst is None) else subst.get(" ?fn"))
    raise RuntimeError((
    ("Type error in " + (fn + ": closed union exceeds the member type budget"))
    if stringp(fn)
    else "Type error: closed union exceeds the member type budget"
))

# Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
# the enclosing function on member-budget overflow.
def xa_gtyp_mk_or_k_in(ms, inf, subst):
    acc = xa_gtyp_or_add_list(ms, cons(None, None))
    if al_eq(acc, sym("ea")):
        return ["ea"]
    elif al_eq(acc, sym("any")):
        return None
    elif al_eq(acc, sym("over")):
        return xa_gtyp_or_budget_err(subst)
    else:
        rs = reverse(head(acc))
        if (xa_list_len(rs) > xa_gtyp_or_lim()):
            return xa_gtyp_or_budget_err(subst)
        else:
            return xa_gtyp_mk_or_fin_k(rs, tail(acc), inf)

# Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow).
def xa_gtyp_mk_or_in(ms, subst):
    return xa_gtyp_mk_or_k_in(ms, None, subst)

# Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
# `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
def xa_gtyp_mk_or_k(ms, inf):
    return xa_gtyp_mk_or_k_in(ms, inf, None)

# Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
# `"nil"` members hoisted into a surrounding `("?" ...)`.
def xa_gtyp_mk_or(ms):
    return xa_gtyp_mk_or_k_in(ms, None, None)

# Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
# shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
def xa_gtyp_or_nil_ok_p(ms):
    if (ms is None):
        return None
    elif (al_equal(head(ms), "nil") or
        al_equal(head(ms), "bool") or
        al_equal(head(ms), "list") or
        (pairp(head(ms)) and al_equal(head(head(ms)), "?")) or
        (pairp(head(ms)) and
            (al_equal(head(head(ms)), "g") or al_equal(head(head(ms)), "h")) and
            al_equal(nth(1, head(ms)), "list"))):
        return True
    else:
        return xa_gtyp_or_nil_ok_p(tail(ms))

# Tests whether any member of a closed union is statically known not to be a vector-like value (including an
# unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
def xa_gtyp_or_non_vec_p(ms):
    if (ms is None):
        return None
    elif (pairp(head(ms)) and
        al_equal(head(head(ms)), "tp") and
        (not al_truthy(xa_gtyp_vec_tp_p(head(ms)))) and
        (not (stringp(xa_gtyp_tp_ref_kind(head(ms))) and
            al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(head(ms))))))):
        return True
    elif al_truthy((
        lambda k:
            (al_bool((not (k is None))) and al_bool((xa_str_in(k, "vec", "tuple", "struct") is None)))
    )(xa_gtyp_member_kind(head(ms)))):
        return True
    else:
        return xa_gtyp_or_non_vec_p(tail(ms))

# Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
# value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
def xa_gtyp_no_len_p(t0):
    return (
        True
        if al_equal(t0, "pid")
        else (
            True
            if al_equal(t0, "future")
            else (
                True
                if al_equal(t0, "strbuf")
                else (
                    True
                    if (pairp(t0) and al_equal(head(t0), "fn"))
                    else (
                        (
                            xa_str_in(nth(1, t0), "pid", "future")
                            if (al_equal(head(t0), "g") or al_equal(head(t0), "m"))
                            else None
                        )
                        if pairp(t0)
                        else None
                    )
                )
            )
        )
    )

# Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
# reaches `len` / `at`.
def xa_gtyp_or_non_len_p(ms):
    if (ms is None):
        return None
    elif al_truthy((
        lambda k:
            (
                al_bool((not (k is None))) and
                al_bool((xa_str_in(
                    k,
                    "str",
                    "vec",
                    "tuple",
                    "struct",
                    "map",
                    "pvec",
                    "list",
                    "pair",
                    "slice",
                    "i64-vec",
                    "f64-vec",
                    "f32-vec",
                    "i32-vec",
                    "u8-vec",
                    "nil"
                ) is None))
            )
    )(xa_gtyp_member_kind(head(ms)))):
        return True
    else:
        return xa_gtyp_or_non_len_p(tail(ms))

# Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
# `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
def xa_gtyp_or_non_idx_p(ms):
    if (ms is None):
        return None
    elif (pairp(head(ms)) and
        al_equal(head(head(ms)), "tp") and
        (not al_truthy(xa_str_in(
            xa_gtyp_tp_ref_kind(head(ms)),
            "vec",
            "str",
            "pair",
            "nil",
            "slice",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ))) and
        (not (stringp(xa_gtyp_tp_ref_kind(head(ms))) and
            al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(head(ms))))))):
        return True
    elif al_truthy((
        lambda k:
            (
                al_bool((not (k is None))) and
                al_bool((xa_str_in(
                    k,
                    "str",
                    "vec",
                    "tuple",
                    "struct",
                    "list",
                    "pair",
                    "slice",
                    "i64-vec",
                    "f64-vec",
                    "f32-vec",
                    "i32-vec",
                    "u8-vec",
                    "nil"
                ) is None))
            )
    )(xa_gtyp_member_kind(head(ms)))):
        return True
    else:
        return xa_gtyp_or_non_idx_p(tail(ms))

# Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`.
def xa_gtyp_or_p(tp):
    return (pairp(tp) and (al_equal(head(tp), "or") and pairp(nth(1, tp))))

# Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise.
def xa_gtyp_mk_fn(fps, fret, eff):
    if (eff is None):
        return ["fn", fps, fret]
    else:
        return ["fn", fps, fret, eff]

# Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained.
def xa_gtyp_fn_eff(ft):
    if (pairp(ft) and al_equal(head(ft), "fn")):
        return xa_nth_safe(3, ft)
    else:
        return None

# Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`).
def xa_gtyp_fmt_eff_items(cs, evs, acc):
    if (not (cs is None)):
        return xa_gtyp_fmt_eff_items(tail(cs), evs, cons(("!" + head(cs)), acc))
    elif (not (evs is None)):
        ev = head(evs)
        return xa_gtyp_fmt_eff_items(None, tail(evs), cons((("!" + ev) if stringp(ev) else "!e?"), acc))
    else:
        return reverse(acc)

# Joins a non-empty list of formatted effect tokens with spaces inside parentheses.
def xa_gtyp_fmt_eff_join(xs, acc):
    if (xs is None):
        return (acc + ")")
    else:
        sep = ("" if al_equal(al_len(acc), 1) else " ")
        return xa_gtyp_fmt_eff_join(tail(xs), (acc + (sep + head(xs))))

# Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`).
def xa_gtyp_fmt_eff(eff):
    if (eff is None):
        return "dynamic"
    else:
        mask = nth(1, eff)
        evs = nth(2, eff)
        cs = (None if al_equal(mask, 0) else xa_mask_to_caps(mask))
        items = xa_gtyp_fmt_eff_items(cs, evs, None)
        if (items is None):
            return "()"
        elif (tail(items) is None):
            return head(items)
        else:
            return xa_gtyp_fmt_eff_join(items, "(")

# Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
# closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
# effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
def xa_gtyp_eff_term(x, tmap):
    if al_truthy(xa_eff_list_targ_p(x)):
        eff = xa_parse_fn_type_eff(x, None, None)
        _chk = xa_gtyp_chk_eff_var_names(nth(2, eff))
        return xa_gtyp_subst_eff(eff, tmap)
    else:
        nm = xa_eff_token_name(x)
        if al_eq(nm, sym("cap")):
            return xa_parse_fn_type_eff(x, None, None)
        else:
            hit = xa_avl_get(("!" + nm), tmap)
            if ((not (hit is None)) and pairp(tail(hit)) and al_equal(head(tail(hit)), "eff")):
                return tail(hit)
            else:
                return ["eff", 0, [nm]]

# Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`.
def xa_gtyp_eff_var_mem_p(v, xs):
    if (xs is None):
        return None
    elif al_equal(v, head(xs)):
        return True
    else:
        return xa_gtyp_eff_var_mem_p(v, tail(xs))

# Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free.
def xa_gtyp_eff_add_uniq(xs, acc):
    if (xs is None):
        return acc
    elif al_truthy(xa_gtyp_eff_var_mem_p(head(xs), acc)):
        return xa_gtyp_eff_add_uniq(tail(xs), acc)
    else:
        return xa_gtyp_eff_add_uniq(tail(xs), cons(head(xs), acc))

# Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
# `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
def xa_gtyp_subst_eff(eff, tmap):
    if ((eff is None) or (tmap is None) or (nth(2, eff) is None)):
        return eff
    else:
        return xa_gtyp_subst_eff_loop(nth(2, eff), tmap, nth(1, eff), None)

# Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
# capability mask and deduplicated residual effect-variable list.
def xa_gtyp_subst_eff_loop(evs, tmap, mask, acc):
    if (evs is None):
        return ["eff", mask, reverse(acc)]
    else:
        ev = head(evs)
        hit = (xa_avl_get(("!" + ev), tmap) if stringp(ev) else None)
        if ((not (hit is None)) and pairp(tail(hit)) and al_equal(head(tail(hit)), "eff")):
            return xa_gtyp_subst_eff_loop(tail(evs), tmap, (mask | nth(1, tail(hit))), xa_gtyp_eff_add_uniq(nth(2, tail(hit)), acc))
        else:
            return xa_gtyp_subst_eff_loop(tail(evs), tmap, mask, (acc if al_truthy(xa_gtyp_eff_var_mem_p(ev, acc)) else cons(ev, acc)))

# Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
# uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
# would make `(Bad !unique)` mean two different things in two different passes.
def xa_gtyp_chk_eff_var_name(nm):
    if al_equal(nm, "unique"):
        raise RuntimeError("Type error: !unique is not a valid effect variable")
    else:
        return True

# Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`.
def xa_gtyp_chk_eff_var_names(evs):
    if (evs is None):
        return True
    else:
        _c = xa_gtyp_chk_eff_var_name(head(evs))
        return xa_gtyp_chk_eff_var_names(tail(evs))

# Raises the kind mismatch between a declared type parameter and the argument written at a use site:
# an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
# demands a type, because the two live in different kinds and are substituted by different machinery.
def xa_gtyp_kind_err(hs, param, arg, want_eff):
    raise RuntimeError(("Type error: Type " + (hs + ((" expects an effect argument for " if al_truthy(want_eff) else " expects a type argument for ") + (param + (", got " + str(arg)))))))

# Checks every written type argument of a parameterized nominal type against its declared parameter's
# kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
# `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
def xa_gtyp_chk_targ_kinds(hs, params, args):
    if (args is None):
        return True
    else:
        p = (head(params) if pairp(params) else None)
        pstr = (p if stringp(p) else "")
        want_eff = (al_bool((al_len(pstr) > 0)) and al_equal(al_at(pstr, 0), 33))
        got = (sym("cap") if al_truthy(xa_eff_list_targ_p(head(args))) else xa_eff_token_name(head(args)))
        if (al_truthy(want_eff) and (got is None)):
            return xa_gtyp_kind_err(hs, pstr, head(args), True)
        elif ((want_eff is None) and (not (got is None))):
            return xa_gtyp_kind_err(hs, ("this position" if al_equal(pstr, "") else pstr), head(args), None)
        else:
            return xa_gtyp_chk_targ_kinds(hs, (tail(params) if pairp(params) else None), tail(args))

# Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
# declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
def xa_gtyp_sym_type(low, st0):
    if (not (xa_nt_code_of_raw(string_to_symbol(low), st0) is None)):
        return xa_nt_norm_code(string_to_symbol(low), st0)
    elif (al_truthy(xa_num_prim_name_p(low)) and al_truthy(xa_tdecl_any_p(low, st0))):
        return ("struct:" + low)
    else:
        return xa_norm_sym_type(low)

# Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
# `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
# to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
# a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
def xa_gtyp_raw_eval(rawt, tmap, st0, kstk):
    if ((rawt is None) or al_equal(rawt, 0)):
        return xa_gtyp_raw_cont(None, tmap, st0, kstk)
    elif al_equal(rawt, 1):
        return xa_gtyp_raw_cont("i64", tmap, st0, kstk)
    elif (not (xa_eff_token_name(rawt) is None)):
        _evn = xa_gtyp_chk_eff_var_name(xa_eff_token_name(rawt))
        return xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk)
    elif al_truthy(xa_eff_list_targ_p(rawt)):
        return xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk)
    elif (not (xa_vecn_parse(rawt) is None)):
        pr = xa_vecn_parse(rawt)
        vn = xa_vecn_raw_len(pr, rawt, tmap, st0)
        vk = nth(0, pr)
        if al_equal(vk, "vec"):
            return xa_gtyp_raw_eval(nth(1, pr), tmap, st0, cons([10, vk, vn], kstk))
        else:
            return xa_gtyp_raw_cont(xa_gtyp_mk_vn(vk, xa_vecn_packed_elem(vk), vn), tmap, st0, kstk)
    elif (al_truthy(xa_nt_ntu_p(rawt)) or al_truthy(xa_nt_ntb_p(rawt))):
        return xa_gtyp_raw_eval(nth(1, rawt), tmap, st0, kstk)
    elif al_truthy(xa_bor_type_p(rawt)):
        return xa_gtyp_raw_eval(xa_bor_erase(rawt), tmap, st0, kstk)
    elif al_truthy(xa_rec_type_p(rawt)):
        return xa_gtrec_raw_start(rawt, tmap, st0, kstk)
    elif al_truthy(xa_type_is_unique_p(rawt)):
        ubase = xa_type_unique_base(rawt)
        if (pairp(rawt) and pairp(tail(rawt))):
            args = tail(rawt)
            return xa_gtyp_raw_eval(head(args), tmap, st0, cons([0, ubase, None, tail(args)], kstk))
        else:
            return xa_gtyp_raw_cont(xa_gtyp_norm_base(ubase), tmap, st0, kstk)
    elif stringp(rawt):
        return xa_gtyp_raw_cont((["ea"] if al_equal(rawt, "any") else xa_gtyp_norm_base(rawt)), tmap, st0, kstk)
    elif symbolp(rawt):
        low = string_downcase(str(rawt))
        thit = xa_avl_get(low, tmap)
        if (not (thit is None)):
            return xa_gtyp_raw_cont(tail(thit), tmap, st0, kstk)
        elif al_equal(low, "any"):
            return xa_gtyp_raw_cont(["ea"], tmap, st0, kstk)
        else:
            alltp = xa_sb_get_val(" ?all_tparams", st0)
            if (xa_sb_has_p(low, alltp) is None):
                return xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk)
            elif (xa_tparam_shadowed_p(low, st0, True) is None):
                return xa_gtyp_raw_cont(["tp", low], tmap, st0, kstk)
            elif al_truthy(xa_gtyp_lr_slot_p(kstk, st0)):
                return xa_gtyp_raw_cont(xa_gtyp_lr_term(low, tmap), tmap, st0, kstk)
            else:
                return xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk)
    elif (pairp(rawt) and symbolp(head(rawt))):
        hs = string_downcase(str(head(rawt)))
        tm = xa_sb_get_val((" ?typmeta:" + hs), st0)
        if ((not (tm is None)) and (nth(0, tm) > 0)):
            args = tail(rawt)
            if (args is None):
                return xa_gtyp_raw_cont(("struct:" + hs), tmap, st0, kstk)
            else:
                _kc = xa_gtyp_chk_targ_kinds(hs, nth(1, tm), args)
                return xa_gtyp_raw_eval(head(args), tmap, st0, cons([0, hs, None, tail(args)], kstk))
        elif (al_equal(hs, "vec") or
            al_equal(hs, "list") or
            al_equal(hs, "pvec") or
            al_equal(hs, "map") or
            al_equal(hs, "pair") or
            al_equal(hs, "tuple") or
            al_equal(hs, "pid") or
            al_equal(hs, "future")):
            args = tail(rawt)
            if (args is None):
                return xa_gtyp_raw_cont(hs, tmap, st0, kstk)
            else:
                _kc = xa_gtyp_chk_targ_kinds(hs, None, args)
                return xa_gtyp_raw_eval(head(args), tmap, st0, cons([0, hs, None, tail(args)], kstk))
        elif al_equal(hs, "or"):
            args = xa_or_nil_members_as_type(tail(rawt), None)
            if (args is None):
                return xa_gtyp_raw_cont(None, tmap, st0, kstk)
            elif (tail(args) is None):
                return xa_gtyp_raw_eval(head(args), tmap, st0, kstk)
            else:
                return xa_gtyp_raw_eval(head(args), tmap, st0, cons([5, None, tail(args)], kstk))
        elif al_truthy(xa_sym_type_quote_p(rawt)):
            return xa_gtyp_raw_cont(xa_sym_type_quote_norm(rawt), tmap, st0, kstk)
        elif al_equal(hs, "?"):
            if pairp(tail(rawt)):
                return xa_gtyp_raw_eval(nth(1, rawt), tmap, st0, cons([4], kstk))
            else:
                return xa_gtyp_raw_cont(None, tmap, st0, kstk)
        elif al_equal(hs, "fn"):
            args = tail(rawt)
            alen = xa_list_len(args)
            if ((al_equal(alen, 2) or al_equal(alen, 3)) and al_truthy(xa_proper_list_p(head(args)))):
                fps = head(args)
                fret = nth(1, args)
                feff = (
                    xa_gtyp_subst_eff(xa_parse_fn_type_eff(nth(2, args), None, None), tmap)
                    if al_equal(alen, 3)
                    else None
                )
                if (fps is None):
                    return xa_gtyp_raw_eval(fret, tmap, st0, cons([2, None, feff], kstk))
                else:
                    return xa_gtyp_raw_eval(head(fps), tmap, st0, cons([1, None, tail(fps), fret, feff], kstk))
            else:
                return xa_gtyp_raw_cont("fn", tmap, st0, kstk)
        elif al_equal(hs, "values"):
            args = tail(rawt)
            if (args is None):
                return xa_gtyp_raw_cont(None, tmap, st0, kstk)
            elif (tail(args) is None):
                return xa_gtyp_raw_eval(head(args), tmap, st0, kstk)
            else:
                return xa_gtyp_raw_eval(head(args), tmap, st0, cons([3, None, tail(args)], kstk))
        elif (al_equal(hs, "struct") and pairp(tail(rawt)) and symbolp(nth(1, rawt))):
            return xa_gtyp_raw_cont(("struct:" + string_downcase(str(nth(1, rawt)))), tmap, st0, kstk)
        else:
            args = tail(rawt)
            if (args is None):
                return xa_gtyp_raw_cont(("struct:" + hs), tmap, st0, kstk)
            else:
                return xa_gtyp_raw_eval(head(args), tmap, st0, cons([0, hs, None, tail(args)], kstk))
    else:
        return xa_gtyp_raw_cont(None, tmap, st0, kstk)

# Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms.
def xa_gtyp_raw_cont(val, tmap, st0, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xa_gtyp_raw_cont(["g", nth(1, fr), reverse(ndone)], tmap, st0, rem)
            else:
                return xa_gtyp_raw_eval(head(todo), tmap, st0, cons([0, nth(1, fr), ndone, tail(todo)], rem))
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_raw_eval(nth(3, fr), tmap, st0, cons([2, reverse(ndone), nth(4, fr)], rem))
            else:
                return xa_gtyp_raw_eval(head(todo), tmap, st0, cons([1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem))
        elif al_equal(kind, 2):
            return xa_gtyp_raw_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_raw_cont(["values", reverse(ndone), True], tmap, st0, rem)
            else:
                return xa_gtyp_raw_eval(head(todo), tmap, st0, cons([3, ndone, tail(todo)], rem))
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_raw_cont(xa_gtyp_mk_or(reverse(ndone)), tmap, st0, rem)
            else:
                return xa_gtyp_raw_eval(head(todo), tmap, st0, cons([5, ndone, tail(todo)], rem))
        elif al_equal(kind, 10):
            return xa_gtyp_raw_cont(xa_gtyp_mk_vn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
        elif al_equal(kind, 11):
            return xa_gtrec_raw_cont(val, tmap, st0, fr, rem)
        else:
            return xa_gtyp_raw_cont(xa_gtyp_mk_opt(val), tmap, st0, rem)

# Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body.
def xa_gtyp_skolem_tmap(tps, acc):
    if (tps is None):
        return acc
    else:
        return xa_gtyp_skolem_tmap(tail(tps), xa_avl_put(head(tps), ["tp", head(tps)], acc))

# Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
# types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
# nullary type shares its name. Nil for a non-generic declaration.
def xa_gtyp_tm_own_tmap(tm):
    tps = (None if ((tm is None) or (pairp(nth(1, tm)) is None)) else xa_nt_plain_tps(nth(1, tm), None))
    if (tps is None):
        return None
    else:
        return xa_gtyp_skolem_tmap(tps, None)

# Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`.
def xa_gtyp_raw_list(xs, tmap, st0, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_raw_list(tail(xs), tmap, st0, cons(xa_gtyp_raw_eval(head(xs), tmap, st0, None), acc))

# Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map.
def xa_gtyp_bind_tmap(tps, targs, tmap):
    if ((tps is None) or (targs is None)):
        return tmap
    else:
        return xa_gtyp_bind_tmap(tail(tps), tail(targs), xa_avl_put(head(tps), head(targs), tmap))

# Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
# With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
# that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
# with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
# `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
def xa_gtyp_fresh_tmap_loop(stk, alltp, tmap, gid, st0):
    return xa_gtyp_fresh_tmap_walk(stk, alltp, tmap, gid, st0, stk, None)

# Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
# as lengths or rows (`xa-gtyp-fresh-lr-loop`).
def xa_gtyp_fresh_tmap_walk(stk, alltp, tmap, gid, st0, sig, shd):
    if ((alltp is None) or (stk is None)):
        if (shd is None):
            return cons(tmap, gid)
        else:
            return xa_gtyp_fresh_lr_loop(xa_gtyp_lr_roots(sig), shd, tmap, gid, st0)
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            low = string_downcase(str(x))
            if ((xa_sb_has_p(low, alltp) is None) or (not (xa_sb_has_p(low, tmap) is None))):
                return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd)
            elif ((st0 is None) or (xa_tparam_shadowed_p(low, st0, True) is None)):
                return xa_gtyp_fresh_tmap_walk(rem, alltp, xa_avl_put(low, ["uv", gid], tmap), (gid + 1), st0, sig, shd)
            else:
                return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, xa_avl_put(low, True, shd))
        elif pairp(x):
            return xa_gtyp_fresh_tmap_walk(cons(head(x), cons(tail(x), rem)), alltp, tmap, gid, st0, sig, shd)
        else:
            return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd)

# `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
# of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
def xa_gtyp_lr_key(nm):
    return (" ?lr:" + nm)

# Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself.
def xa_gtyp_lr_plain(k):
    if (stringp(k) and (al_len(k) > 5) and al_truthy(string_eq_at(k, 0, " ?lr:"))):
        return al_sub(k, 5, al_len(k))
    else:
        return k

# Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
# one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
def xa_gtyp_lr_get(nm, tmap):
    hit = xa_avl_get(nm, tmap)
    if ((not (hit is None)) or (tmap is None) or (stringp(nm) is None)):
        return hit
    else:
        return xa_avl_get(xa_gtyp_lr_key(nm), tmap)

# `xa-gtyp-lr-plain` of every key in `ks`, in order.
def xa_gtyp_lr_plain_list(ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_gtyp_lr_plain_list(tail(ks), cons(xa_gtyp_lr_plain(head(ks)), acc))

# Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result.
def xa_gtyp_lr_roots(sig):
    return xa_vecn_roles_push_args(head(sig), ([cons(nth(1, sig), None)] if pairp(tail(sig)) else None))

# Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
# fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
def xa_gtyp_fresh_lr_loop(stk, shd, tmap, gid, st0):
    if (stk is None):
        return cons(tmap, gid)
    else:
        it = head(stk)
        typ = head(it)
        rem = tail(stk)
        if ((not (tail(it) is None)) and symbolp(typ) and (not (typ is None))):
            low = string_downcase(str(typ))
            k = xa_gtyp_lr_key(low)
            if ((not (xa_sb_has_p(low, shd) is None)) and (xa_sb_has_p(k, tmap) is None)):
                return xa_gtyp_fresh_lr_loop(rem, shd, xa_avl_put(k, ["uv", gid], tmap), (gid + 1), st0)
            else:
                return xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0)
        elif (pairp(typ) and al_truthy(xa_proper_list_p(typ))):
            return xa_gtyp_fresh_lr_loop(xa_gtyp_lr_push(typ, rem, st0), shd, tmap, gid, st0)
        else:
            return xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0)

# `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
# role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
def xa_gtyp_lr_push(typ, rem, st0):
    if (xa_gtyp_gen_app_tm(typ, st0) is None):
        return xa_vecn_roles_push(typ, rem)
    else:
        return xa_gtyp_lr_push_targs(string_downcase(str(head(typ))), tail(typ), 0, st0, rem)

# Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
# (a length-indexed vector, a record, a builtin container, or a non-generic head).
def xa_gtyp_gen_app_tm(typ, st0):
    h = head(typ)
    hs = (string_downcase(str(h)) if (symbolp(h) and (not (h is None))) else None)
    tm = (None if (hs is None) else xa_sb_get_val((" ?typmeta:" + hs), st0))
    if ((tm is None) or
        (not (nth(0, tm) > 0)) or
        (not (xa_vecn_parse(typ) is None)) or
        al_truthy(xa_rec_type_p(typ))):
        return None
    else:
        return tm

# Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role.
def xa_gtyp_lr_push_targs(hs, args, idx, st0, rem):
    if (pairp(args) is None):
        return rem
    else:
        return xa_gtyp_lr_push_targs(hs, tail(args), (idx + 1), st0, cons(cons(head(args), xa_gtyp_tparam_role(hs, idx, st0)), rem))

# Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
# lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
# as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
# (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
def xa_gtyp_tparam_role(hs, idx, st0):
    tm = xa_sb_get_val((" ?typmeta:" + hs), st0)
    p = (None if ((tm is None) or (not (nth(0, tm) > 0))) else xa_nth_safe(idx, nth(1, tm)))
    if (stringp(p) is None):
        return None
    else:
        return xa_gtyp_trole_loop([cons(p, xa_gtyp_tm_role_items(tm))], xa_avl_put(xa_gtyp_trole_key(hs, idx), True, None), st0, None, None, None)

# Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT.
def xa_gtyp_tm_role_items(tm):
    return xa_vecn_roles_push_args(
        (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(nth(3, tm)) else nth(2, tm)),
        None
    )

# Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`.
def xa_gtyp_trole_key(hs, idx):
    return (hs + (" " + str(idx)))

# Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
# declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
# the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
def xa_gtyp_trole_loop(frs, vis, st0, ln, rw, vl):
    if ((frs is None) or al_truthy(vl)):
        if al_truthy(vl):
            return None
        elif al_truthy(ln):
            return True
        elif al_truthy(rw):
            return sym("row")
        else:
            return None
    elif (tail(head(frs)) is None):
        return xa_gtyp_trole_loop(tail(frs), vis, st0, ln, rw, vl)
    else:
        p = head(head(frs))
        it = head(tail(head(frs)))
        typ = head(it)
        role = tail(it)
        frs1 = cons(cons(p, tail(tail(head(frs)))), tail(frs))
        if (al_eq(role, sym("row")) and symbolp(typ)):
            return xa_gtyp_trole_loop(frs1, vis, st0, ln, (rw if al_truthy(rw) else al_equal(string_downcase(str(typ)), p)), vl)
        elif (al_truthy(role) and symbolp(typ)):
            return xa_gtyp_trole_loop(frs1, vis, st0, (ln if al_truthy(ln) else al_equal(xa_vecn_len_sym_name(typ), p)), rw, vl)
        elif symbolp(typ):
            return xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, al_equal(string_downcase(str(typ)), p))
        elif (pairp(typ) and al_truthy(xa_proper_list_p(typ))):
            tm = xa_gtyp_gen_app_tm(typ, st0)
            if (tm is None):
                return xa_gtyp_trole_loop(cons(cons(p, xa_vecn_roles_push(typ, tail(head(frs1)))), tail(frs1)), vis, st0, ln, rw, vl)
            else:
                return xa_gtyp_trole_targs(string_downcase(str(head(typ))), tm, tail(typ), 0, frs1, vis, st0, ln, rw, vl)
        else:
            return xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, vl)

# Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
# the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
# `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
def xa_gtyp_trole_targs(hs, tm, args, idx, frs, vis, st0, ln, rw, vl):
    if (pairp(args) is None):
        return xa_gtyp_trole_loop(frs, vis, st0, ln, rw, vl)
    else:
        a = head(args)
        top = head(frs)
        q = xa_nth_safe(idx, nth(1, tm))
        k = xa_gtyp_trole_key(hs, idx)
        if ((a is None) or
            (symbolp(a) is None) or
            (stringp(q) is None) or
            (al_equal(string_downcase(str(a)), head(top)) is None)):
            return xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), cons(cons(head(top), cons(cons(a, None), tail(top))), tail(frs)), vis, st0, ln, rw, vl)
        elif (not (xa_sb_has_p(k, vis) is None)):
            return xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), frs, vis, st0, ln, rw, vl)
        else:
            return xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), cons(top, cons(cons(q, xa_gtyp_tm_role_items(tm)), tail(frs))), xa_avl_put(k, True, vis), st0, ln, rw, vl)

# True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
# generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
def xa_gtyp_lr_slot_p(kstk, st0):
    fr = (head(kstk) if pairp(kstk) else None)
    return (
        pairp(fr) and
        (
            al_equal(head(fr), 0) and
            (
                stringp(nth(1, fr)) and
                al_bool((not (xa_gtyp_tparam_role(nth(1, fr), xa_list_len(nth(2, fr)), st0) is None)))
            )
        )
    )

# Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`.
def xa_gtyp_lr_term(low, tmap):
    h = xa_gtyp_lr_get(low, tmap)
    if (h is None):
        return ["tp", low]
    else:
        return tail(h)

# Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type.
def xa_gtyp_variant_bottom(params, used, tmap):
    if (params is None):
        return tmap
    else:
        return xa_gtyp_variant_bottom(tail(params), used, (
            tmap
            if al_truthy(xa_sb_has_p(head(params), used))
            else xa_avl_put(head(params), "__err__", tmap)
        ))

# Refines a variant's return type without constraining any type parameter that its fields actually use.
def xa_gtyp_variant_tmap(params, fields, tmap):
    return xa_gtyp_variant_bottom(params, head(xa_gtyp_fresh_tmap_loop([fields], xa_str_list_to_avl(params, None), None, 0, None)), tmap)

# Allocates fresh unification variables for an explicit list of generic type-parameter names.
def xa_gtyp_fresh_from_list(tps, tmap, gid):
    if (tps is None):
        return cons(tmap, gid)
    else:
        tp = head(tps)
        if (xa_sb_has_p(tp, tmap) is None):
            return xa_gtyp_fresh_from_list(tail(tps), xa_avl_put(tp, ["uv", gid], tmap), (gid + 1))
        else:
            return xa_gtyp_fresh_from_list(tail(tps), tmap, gid)

# Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`.
def xa_gtyp_uvs_from_tmap(tps, tmap, acc):
    if (tps is None):
        return reverse(acc)
    else:
        hit = xa_avl_get(head(tps), tmap)
        return xa_gtyp_uvs_from_tmap(tail(tps), tmap, cons((None if (hit is None) else tail(hit)), acc))

# Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
# string), else its printed form as before.
def xa_gtyp_uv_key(id):
    if (numberp(id) and (not f64p(id))):
        return id
    else:
        return str(id)

# Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`.
def xa_gtyp_deref_raw(tp, subst):
    if (al_truthy(subst) and pairp(tp) and al_equal(head(tp), "uv")):
        key = xa_gtyp_uv_key(nth(1, tp))
        val = subst.get(key)
        if al_truthy(val):
            return xa_gtyp_deref_raw(val, subst)
        elif (key in subst):
            return None
        else:
            return tp
    else:
        return tp

# Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
# `("ja" ...)` all mean `any`.
def xa_gtyp_deref(tp, subst):
    if pairp(tp):
        if (al_equal(head(tp), "ja") or al_equal(head(tp), "ea")):
            return None
        elif (al_truthy(subst) and al_equal(head(tp), "uv")):
            key = xa_gtyp_uv_key(nth(1, tp))
            val = subst.get(key)
            if al_truthy(val):
                return xa_gtyp_deref(val, subst)
            elif (key in subst):
                return None
            else:
                return tp
        else:
            return tp
    else:
        return tp

# Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
# so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
def xa_gtyp_size_lim():
    return 4096

# Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`.
def xa_gtyp_size_chk_in(n, lim, subst):
    if (n > lim):
        fn = (None if (subst is None) else subst.get(" ?fn"))
        raise RuntimeError((
    ("Type error: inferred type exceeds the type size budget (in " + (fn + ")"))
    if stringp(fn)
    else "Type error: inferred type exceeds the type size budget"
))
    else:
        return True

# Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error.
def xa_gtyp_size_chk(n, lim):
    return xa_gtyp_size_chk_in(n, lim, None)

# Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
# 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
# and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
# per-operation F1 alias/size/unify/join/fmt DoS budget.
def xa_gtyp_work_lim(mod):
    if al_truthy(xa_cmod_sandbox_p(mod)):
        cspec = xa_cmod_caps(mod)
        if (pairp(cspec) and al_eq(head(cspec), sym("xa-macro-scratch"))):
            return None
        else:
            return 200000
    else:
        return None

# Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`.
def xa_gtyp_size_n(stk, subst, n, lim):
    if ((stk is None) or (n > lim)):
        return n
    else:
        t0 = xa_gtyp_deref_raw(head(stk), subst)
        rem = tail(stk)
        if (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
            s1 = xa_rev_prepend(nth(2, t0), rem)
            lits = xa_nth_safe(3, t0)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_size_n(s2, subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "h")):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_size_n((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "values")):
            return xa_gtyp_size_n(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1), lim)
        elif al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_size_n(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "?")):
            return xa_gtyp_size_n(cons(nth(1, t0), rem), subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "fn")):
            return xa_gtyp_size_n(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_size_n(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, (n + 1), lim)
        elif al_truthy(xa_gtyp_vn_p(t0)):
            return xa_gtyp_size_n(cons(nth(2, t0), rem), subst, (n + 1), lim)
        elif (pairp(t0) and al_equal(head(t0), "poly")):
            return xa_gtyp_size_n(cons(nth(2, t0), rem), subst, (n + 1), lim)
        else:
            return xa_gtyp_size_n(rem, subst, (n + 1), lim)

# Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
# `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
def xa_gtyp_make_state(fn, funs, ft2, st0, mset, grtbl, isinf, sktmap, wlim):
    return [
        fn,
        funs,
        ft2,
        st0,
        mset,
        grtbl,
        isinf,
        sktmap,
        wlim,
        xa_sb_get_val(" ?gfn-index", st0),
        (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?strict_tc", st0) is None)))),
        xa_sb_get_val(" ?gfn-mono", st0),
        xa_sb_get_val(" ?ft2-norm", st0),
        (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?has-user-std", st0) is None)))),
        (
            al_bool((not (st0 is None))) and
            al_bool((not (xa_sb_get_val(" ?has-struct-data", st0) is None)))
        )
    ]

# Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
# of `dyn` whenever `state` carries a budget, failing once the clock passes it.
def xa_gtyp_charge(val, wlim, dyn):
    w = (tail(dyn) + xa_gtyp_size_n([val], head(dyn), 0, xa_gtyp_size_lim()))
    if (w > wlim):
        raise RuntimeError("Type error: type inference exceeds the sandbox work budget")
    else:
        return cons(head(dyn), w)

# Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
# `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
def xa_gtyp_resolve_eval(tp, subst, kstk):
    if ((kstk is None) and (not pairp(tp))):
        return tp
    else:
        return xa_gtyp_resolve_ev(tp, subst, kstk, 0)

# Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
# independent local budget so join provenance never inflates an enclosing type's size budget.
def xa_gtyp_resolve_ev(tp, subst, kstk, n):
    d = xa_gtyp_deref_raw(tp, subst)
    _c = xa_gtyp_size_chk_in(n, xa_gtyp_size_lim(), subst)
    if (pairp(d) and (al_equal(head(d), "g") or al_equal(head(d), "m")) and pairp(nth(2, d))):
        args = nth(2, d)
        lits = xa_nth_safe(3, d)
        return xa_gtyp_resolve_ev(head(args), subst, cons([0, head(d), nth(1, d), None, tail(args), lits], kstk), (n + 1))
    elif (pairp(d) and al_equal(head(d), "h") and pairp(xa_nth_safe(2, d))):
        lits = nth(2, d)
        return xa_gtyp_resolve_ev(head(lits), subst, cons([8, nth(1, d), None, tail(lits), xa_gtyp_het_obl(d)], kstk), (n + 1))
    elif (pairp(d) and al_equal(head(d), "values") and pairp(nth(1, d))):
        ts = nth(1, d)
        expl = xa_nth_safe(2, d)
        return xa_gtyp_resolve_ev(head(ts), subst, cons([5, None, tail(ts), expl], kstk), (n + 1))
    elif al_truthy(xa_gtyp_or_p(d)):
        ms = nth(1, d)
        return xa_gtyp_resolve_ev(head(ms), subst, cons([9, None, tail(ms), xa_nth_safe(2, d)], kstk), (n + 1))
    elif (al_truthy(xa_gtyp_ja_p(d)) and pairp(nth(1, d))):
        ms = nth(1, d)
        return xa_gtyp_resolve_ev(head(ms), subst, cons([11, None, tail(ms), (n + 1)], kstk), 0)
    elif (pairp(d) and al_equal(head(d), "?")):
        return xa_gtyp_resolve_ev(nth(1, d), subst, cons([6, xa_nth_safe(2, d)], kstk), (n + 1))
    elif (pairp(d) and al_equal(head(d), "fn")):
        fps = nth(1, d)
        fret = nth(2, d)
        feff = xa_gtyp_fn_eff(d)
        if (fps is None):
            return xa_gtyp_resolve_ev(fret, subst, cons([2, None, feff], kstk), (n + 1))
        else:
            return xa_gtyp_resolve_ev(head(fps), subst, cons([1, None, tail(fps), fret, feff], kstk), (n + 1))
    elif (pairp(d) and al_equal(head(d), "u")):
        return xa_gtyp_resolve_ev(nth(1, d), subst, cons([3, nth(2, d)], kstk), (n + 1))
    elif al_truthy(xa_gtyp_vn_p(d)):
        return xa_gtyp_resolve_ev(nth(2, d), subst, cons([10, nth(1, d), xa_vecn_resolve_len(nth(3, d), subst), xa_nth_safe(4, d)], kstk), (n + 1))
    else:
        return xa_gtyp_resolve_cont(d, subst, kstk, (n + 1))

# Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
def xa_gtyp_resolve_cont(val, subst, kstk, n):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            lits = nth(5, fr)
            if (todo is None):
                rargs = reverse(ndone)
                if pairp(lits):
                    return xa_gtyp_resolve_ev(head(lits), subst, cons([7, nth(1, fr), nth(2, fr), rargs, None, tail(lits)], rem), n)
                elif (not (lits is None)):
                    return xa_gtyp_resolve_cont([nth(1, fr), nth(2, fr), rargs, lits], subst, rem, n)
                else:
                    return xa_gtyp_resolve_cont(xa_gtrec_resolved_fix([nth(1, fr), nth(2, fr), rargs]), subst, rem, n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([0, nth(1, fr), nth(2, fr), ndone, tail(todo), lits], rem), n)
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_resolve_ev(nth(3, fr), subst, cons([2, reverse(ndone), nth(4, fr)], rem), n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), n)
        elif al_equal(kind, 2):
            return xa_gtyp_resolve_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), subst, rem, n)
        elif al_equal(kind, 3):
            return xa_gtyp_resolve_ev(nth(1, fr), subst, cons([4, val], rem), n)
        elif al_equal(kind, 4):
            return xa_gtyp_resolve_cont(["u", nth(1, fr), val], subst, rem, n)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            expl = nth(3, fr)
            if (todo is None):
                return xa_gtyp_resolve_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), subst, rem, n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([5, ndone, tail(todo), expl], rem), n)
        elif al_equal(kind, 6):
            return xa_gtyp_resolve_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), subst, rem, n)
        elif al_equal(kind, 7):
            ndone = cons(val, nth(4, fr))
            todo = nth(5, fr)
            if (todo is None):
                return xa_gtyp_resolve_cont([nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], subst, rem, n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem), n)
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            inf = nth(3, fr)
            if (todo is None):
                return xa_gtyp_resolve_cont(xa_gtyp_mk_or_k_in(reverse(ndone), inf, subst), subst, rem, n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([9, ndone, tail(todo), inf], rem), n)
        elif al_equal(kind, 10):
            return xa_gtyp_resolve_cont((
                (["g", "vec", [val]] if al_equal(nth(1, fr), "vec") else nth(1, fr))
                if (nth(2, fr) is None)
                else xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            ), subst, rem, n)
        elif al_equal(kind, 11):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_resolve_cont(xa_gtyp_mk_ja(reverse(ndone)), subst, rem, nth(3, fr))
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([11, ndone, tail(todo), nth(3, fr)], rem), n)
        else:
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xa_gtyp_resolve_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(4, fr)), subst, rem, n)
            else:
                return xa_gtyp_resolve_ev(head(todo), subst, cons([8, nth(1, fr), ndone, tail(todo), nth(4, fr)], rem), n)

# Deeply resolves every type term in a list under `subst`.
def xa_gtyp_resolve_list(xs, subst, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_resolve_list(tail(xs), subst, cons(xa_gtyp_resolve_eval(head(xs), subst, None), acc))

# Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes).
def xa_gtyp_fmt_eval(tp, subst, kstk):
    return xa_gtyp_fmt_eval_n(tp, subst, kstk, 0)

# Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`.
def xa_gtyp_fmt_eval_n(tp, subst, kstk, n):
    if (n > 256):
        return xa_gtyp_fmt_cont_n("...", subst, kstk, n)
    else:
        d = xa_gtyp_deref(tp, subst)
        n1 = al_wrap((n + 1))
        if (d is None):
            return xa_gtyp_fmt_cont_n("any", subst, kstk, n1)
        elif al_equal(d, "__unk__"):
            return xa_gtyp_fmt_cont_n("unknown", subst, kstk, n1)
        elif al_equal(d, "__het__"):
            return xa_gtyp_fmt_cont_n("mixed", subst, kstk, n1)
        elif al_equal(d, "__err__"):
            return xa_gtyp_fmt_cont_n("?", subst, kstk, n1)
        elif al_equal(d, "i64b"):
            return xa_gtyp_fmt_cont_n("int", subst, kstk, n1)
        elif al_truthy(xa_nt_code_p(d)):
            return xa_gtyp_fmt_cont_n(xa_nt_code_name(d), subst, kstk, n1)
        elif stringp(d):
            return xa_gtyp_fmt_cont_n((xa_sym_disp(d) if al_truthy(xa_sym_lit_p(d)) else d), subst, kstk, n1)
        elif (pairp(d) and al_equal(head(d), "uv")):
            return xa_gtyp_fmt_cont_n("?", subst, kstk, n1)
        elif (pairp(d) and al_equal(head(d), "tp")):
            return xa_gtyp_fmt_cont_n(xa_gtyp_tp_fmt_name(nth(1, d)), subst, kstk, n1)
        elif (pairp(d) and al_equal(head(d), "h")):
            return xa_gtyp_fmt_cont_n((nth(1, d) + " (heterogeneous)"), subst, kstk, n1)
        elif (pairp(d) and al_equal(head(d), "values")):
            ts = nth(1, d)
            if pairp(ts):
                return xa_gtyp_fmt_eval_n(head(ts), subst, cons([0, "values", "", tail(ts)], kstk), n1)
            else:
                return xa_gtyp_fmt_cont_n("(values)", subst, kstk, n1)
        elif al_truthy(xa_gtyp_or_p(d)):
            ms = nth(1, d)
            return xa_gtyp_fmt_eval_n(head(ms), subst, cons([0, "or", "", tail(ms)], kstk), n1)
        elif (pairp(d) and al_equal(head(d), "?")):
            return xa_gtyp_fmt_eval_n(nth(1, d), subst, cons([5], kstk), n1)
        elif al_truthy(xa_gtrec_term_p(d)):
            return xa_gtyp_fmt_cont_n(xa_gtrec_fmt(d, subst), subst, kstk, n1)
        elif (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "vec") and
            pairp(nth(2, d)) and
            (xa_gtyp_deref(head(nth(2, d)), subst) is None) and
            (not (xa_nth_safe(3, d) is None))):
            return xa_gtyp_fmt_cont_n("vec", subst, kstk, n1)
        elif (pairp(d) and (al_equal(head(d), "g") or al_equal(head(d), "m")) and pairp(nth(2, d))):
            args = nth(2, d)
            return xa_gtyp_fmt_eval_n(head(args), subst, cons([0, nth(1, d), "", tail(args)], kstk), n1)
        elif (pairp(d) and al_equal(head(d), "fn")):
            fps = nth(1, d)
            fret = nth(2, d)
            feff = xa_gtyp_fn_eff(d)
            if (fps is None):
                return xa_gtyp_fmt_eval_n(fret, subst, cons([2, "", feff], kstk), n1)
            else:
                return xa_gtyp_fmt_eval_n(head(fps), subst, cons([1, "", tail(fps), fret, feff], kstk), n1)
        elif (pairp(d) and al_equal(head(d), "u")):
            return xa_gtyp_fmt_eval_n(nth(1, d), subst, cons([3, nth(2, d)], kstk), n1)
        elif (pairp(d) and al_equal(head(d), "eff")):
            return xa_gtyp_fmt_cont_n(xa_gtyp_fmt_eff(d), subst, kstk, n1)
        elif al_truthy(xa_gtyp_vn_p(d)):
            if al_equal(nth(1, d), "vec"):
                return xa_gtyp_fmt_eval_n(nth(2, d), subst, cons([6, "vec", xa_vecn_fmt_len(nth(3, d), subst)], kstk), n1)
            else:
                return xa_gtyp_fmt_cont_n(("(" + (nth(1, d) + (" " + (xa_vecn_fmt_len(nth(3, d), subst) + ")")))), subst, kstk, n1)
        else:
            return xa_gtyp_fmt_cont_n("any", subst, kstk, n1)

# Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`.
def xa_gtyp_fmt_cont_n(val, subst, kstk, n):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if (n > 256):
            return xa_gtyp_fmt_cont_n("...", subst, rem, n)
        elif al_equal(kind, 0):
            nacc = (nth(2, fr) + (" " + val))
            todo = nth(3, fr)
            if (todo is None):
                return xa_gtyp_fmt_cont_n(("(" + (nth(1, fr) + (nacc + ")"))), subst, rem, n)
            else:
                return xa_gtyp_fmt_eval_n(head(todo), subst, cons([0, nth(1, fr), nacc, tail(todo)], rem), n)
        elif al_equal(kind, 1):
            cur = nth(1, fr)
            nacc = (val if al_equal(al_len(cur), 0) else (cur + (" " + val)))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_fmt_eval_n(nth(3, fr), subst, cons([2, nacc, nth(4, fr)], rem), n)
            else:
                return xa_gtyp_fmt_eval_n(head(todo), subst, cons([1, nacc, tail(todo), nth(3, fr), nth(4, fr)], rem), n)
        elif al_equal(kind, 2):
            feff = nth(2, fr)
            if ((feff is None) or (al_equal(nth(1, feff), 0) and (nth(2, feff) is None))):
                return xa_gtyp_fmt_cont_n(("(fn (" + (nth(1, fr) + (") " + (val + ")")))), subst, rem, n)
            else:
                return xa_gtyp_fmt_cont_n(("(fn (" + (nth(1, fr) + (") " + (val + (" " + (xa_gtyp_fmt_eff(feff) + ")")))))), subst, rem, n)
        elif al_equal(kind, 3):
            return xa_gtyp_fmt_eval_n(nth(1, fr), subst, cons([4, val], rem), n)
        elif al_equal(kind, 4):
            return xa_gtyp_fmt_cont_n(("(union " + (nth(1, fr) + (" " + (val + ")")))), subst, rem, n)
        elif al_equal(kind, 6):
            return xa_gtyp_fmt_cont_n(("(" + (nth(1, fr) + (" " + (val + (" " + (nth(2, fr) + ")")))))), subst, rem, n)
        else:
            return xa_gtyp_fmt_cont_n(("(? " + (val + ")")), subst, rem, n)

# Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes).
def xa_gtyp_occurs_p(uid, stk, subst):
    return xa_gtyp_occurs_n(uid, stk, subst, 0)

# Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`.
def xa_gtyp_occurs_n(uid, stk, subst, n):
    if (stk is None):
        return None
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        n1 = (n + 1)
        _c = xa_gtyp_size_chk(n1, (4 * xa_gtyp_size_lim()))
        if (pairp(t0) and al_equal(head(t0), "uv")):
            if al_equal(nth(1, t0), uid):
                return True
            else:
                return xa_gtyp_occurs_n(uid, rem, subst, n1)
        elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
            s1 = xa_rev_prepend(nth(2, t0), rem)
            lits = xa_nth_safe(3, t0)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_occurs_n(uid, s2, subst, n1)
        elif (pairp(t0) and al_equal(head(t0), "h")):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_occurs_n(uid, (xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst, n1)
        elif (pairp(t0) and al_equal(head(t0), "values")):
            return xa_gtyp_occurs_n(uid, xa_rev_prepend(nth(1, t0), rem), subst, n1)
        elif al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_occurs_n(uid, xa_rev_prepend(nth(1, t0), rem), subst, n1)
        elif (pairp(t0) and al_equal(head(t0), "?")):
            return xa_gtyp_occurs_n(uid, cons(nth(1, t0), rem), subst, n1)
        elif (pairp(t0) and al_equal(head(t0), "fn")):
            return xa_gtyp_occurs_n(uid, cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, n1)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_occurs_n(uid, cons(nth(1, t0), cons(nth(2, t0), rem)), subst, n1)
        elif al_truthy(xa_gtyp_vn_p(t0)):
            return xa_gtyp_occurs_n(uid, cons(nth(2, t0), cons(nth(3, t0), rem)), subst, n1)
        elif al_truthy(xa_vlin_p(t0)):
            return xa_gtyp_occurs_n(uid, xa_vlu_push_vars(nth(2, t0), rem), subst, n1)
        else:
            return xa_gtyp_occurs_n(uid, rem, subst, n1)

# Zips two parallel type-argument lists onto the unification constraint stack.
def xa_gtyp_push_pairs[A, B](xs: list[A], ys: list[B], stk: XaCompAnaPairList[A, B]) -> XaCompAnaPairList[A, B]:
    if ((xs is None) or (ys is None)):
        return stk
    else:
        return xa_gtyp_push_pairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), stk))

# Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
# container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
def xa_gtyp_gradual_compat_p(g, s: str) -> bool:
    c = nth(1, g)
    if al_equal(c, "vec"):
        return al_equal(s, "vec")
    elif al_equal(c, "tuple"):
        return al_equal(s, "vec")
    elif al_equal(c, "list"):
        return (al_equal(s, "list") or al_equal(s, "pair"))
    elif al_equal(c, "map"):
        return al_equal(s, "map")
    elif al_equal(c, "pair"):
        return (al_equal(s, "pair") or al_equal(s, "list"))
    elif al_equal(c, "pvec"):
        return al_equal(s, "pvec")
    elif al_equal(c, "future"):
        return al_equal(s, "future")
    elif al_equal(c, "pid"):
        return al_equal(s, "pid")
    else:
        return None

# Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
# container base string (allowing `"pair"` for `"list"`).
def xa_gtyp_het_compat_str_p(h, s: str) -> bool:
    c = nth(1, h)
    return (al_equal(c, s) or (al_equal(c, "list") and al_equal(s, "pair")))

# Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
# `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
def xa_gtyp_het_compat_g_p(h, g, subst):
    hc = nth(1, h)
    gc = nth(1, g)
    gargs = nth(2, g)
    if (al_equal(hc, gc) and al_equal(xa_list_len(gargs), 1)):
        return al_bool((xa_gtyp_deref(head(gargs), subst) is None))
    elif (al_equal(hc, "list") and al_equal(gc, "pair") and al_equal(xa_list_len(gargs), 2)):
        return (
            al_bool((xa_gtyp_deref(nth(0, gargs), subst) is None)) and
            al_bool((xa_gtyp_deref(nth(1, gargs), subst) is None))
        )
    else:
        return None

# Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
# the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
# element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
# (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
# generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
# the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
def xa_gtyp_mk_het_list(ts, subst):
    ds = xa_gtyp_het_distinct(ts, subst, None, 0)
    if (ds is None):
        return xa_gtyp_mk_h("list", None, xa_gtyp_het_obl_collect(ts, subst, None))
    else:
        return ["h", "list", ds]

# Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
# `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
def xa_gtyp_mk_h(ctor, ds, obl):
    if pairp(obl):
        return ["h", ctor, (ds if pairp(ds) else None), obl]
    elif pairp(ds):
        return ["h", ctor, ds]
    else:
        return ["h", ctor]

# Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil.
def xa_gtyp_het_obl(h):
    o = xa_nth_safe(3, h)
    if pairp(o):
        return o
    else:
        return None

# Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
# which reads a nested obligated list through its slot 3), appended to `acc`.
def xa_gtyp_het_obl_collect(ts, subst, acc):
    if (ts is None):
        return reverse(acc)
    else:
        d = xa_gtyp_deref(head(ts), subst)
        if al_truthy(xa_gtyp_eff_claim_neg_p(d, subst)):
            r = xa_gtyp_resolve_eval(d, subst, None)
            return xa_gtyp_het_obl_collect(tail(ts), subst, (acc if al_truthy(xa_gtyp_or_member_p(r, acc)) else cons(r, acc)))
        else:
            return xa_gtyp_het_obl_collect(tail(ts), subst, acc)

# Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`.
def xa_gtyp_het_obl_union(a, b):
    if (b is None):
        return a
    elif al_truthy(xa_gtyp_or_member_p(head(b), a)):
        return xa_gtyp_het_obl_union(a, tail(b))
    else:
        return xa_gtyp_het_obl_union(xa_append_fast(a, [head(b)]), tail(b))

# Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
# more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
def xa_gtyp_het_distinct(ts, subst, acc, n):
    if (ts is None):
        return reverse(acc)
    else:
        d = xa_gtyp_deref(head(ts), subst)
        if al_truthy(xa_gtyp_or_member_p(d, acc)):
            return xa_gtyp_het_distinct(tail(ts), subst, acc, n)
        elif (n >= xa_gtyp_or_lim()):
            return None
        elif (xa_gtyp_het_closed_p([d], subst, 0) is None):
            return None
        else:
            return xa_gtyp_het_distinct(tail(ts), subst, cons(d, acc), (n + 1))

# Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
# unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
# effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
def xa_gtyp_het_closed_p(stk, subst, n):
    if (stk is None):
        return True
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (n > 64):
            return None
        elif (t0 is None):
            return None
        elif stringp(t0):
            if (al_equal(t0, "fn") or al_equal(t0, "__het__")):
                return None
            else:
                return xa_gtyp_het_closed_p(rem, subst, (n + 1))
        elif (pairp(t0) is None):
            return None
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            s1 = xa_rev_prepend(nth(2, t0), rem)
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_het_closed_p((xa_rev_prepend(lits, s1) if pairp(lits) else s1), subst, (n + 1))
        elif (al_equal(head(t0), "h") and pairp(xa_gtyp_het_obl(t0))):
            return None
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_het_closed_p((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_het_closed_p(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_het_closed_p(cons(nth(1, t0), rem), subst, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_het_closed_p(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, (n + 1))
        else:
            return None

# True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
# branch join of two literals records them; a type-variable binding or a container-literal element join
# strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
def xa_gtyp_het_list_elems_p(h):
    return (al_equal(nth(1, h), "list") and pairp(xa_nth_safe(2, h)))

# Tests whether a dereferenced element type is a closed union or a nullable closed union.
def xa_gtyp_or_elem_type_p(d, subst):
    return al_or(
        xa_gtyp_or_p(d),
        lambda: (
            (xa_gtyp_or_p(xa_gtyp_deref(nth(1, d), subst)) if al_equal(head(d), "?") else None)
            if pairp(d)
            else None
        )
    )

# True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
# then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
def xa_gtyp_het_or_elem_p(h, g, subst):
    return (
        (
            (
                xa_gtyp_or_elem_type_p(xa_gtyp_deref(head(nth(2, g)), subst), subst)
                if al_equal(xa_list_len(nth(2, g)), 1)
                else None
            )
            if al_equal(nth(1, g), "list")
            else None
        )
        if al_truthy(xa_gtyp_het_list_elems_p(h))
        else None
    )

# Branch join of two heterogeneous list types: the result records the element types of both sides, or none
# when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
# obligated element types).
def xa_gtyp_het_list_join(h1, h2, subst):
    if (al_truthy(xa_gtyp_het_list_elems_p(h1)) and al_truthy(xa_gtyp_het_list_elems_p(h2))):
        return xa_gtyp_mk_het_list(xa_append_fast(nth(2, h1), nth(2, h2)), subst)
    else:
        return xa_gtyp_mk_h("list", None, xa_gtyp_het_obl_union(xa_gtyp_het_own_obl(h1, subst), xa_gtyp_het_own_obl(h2, subst)))

# Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types.
def xa_gtyp_het_own_obl(h, subst):
    return xa_gtyp_het_obl_union(xa_gtyp_het_obl(h), xa_gtyp_het_obl_collect(xa_gtyp_het_elems(h), subst, None))

# Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
# set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
def xa_gtyp_het_elems(h):
    es = xa_nth_safe(2, h)
    if pairp(es):
        return es
    else:
        return None

# Tests whether every rigid effect variable string in `evs1` appears in `evs2`.
def xa_gtyp_evars_subset_p(evs1, evs2):
    if (evs1 is None):
        return True
    elif pairp(head(evs1)):
        return xa_gtyp_evars_subset_p(tail(evs1), evs2)
    elif al_truthy(xa_str_in_list_p(head(evs1), evs2)):
        return xa_gtyp_evars_subset_p(tail(evs1), evs2)
    else:
        return None

# Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`.
def xa_gtyp_evars_has_euv_p(evs):
    if (evs is None):
        return None
    elif (pairp(head(evs)) and al_equal(head(head(evs)), "euv")):
        return True
    else:
        return xa_gtyp_evars_has_euv_p(tail(evs))

