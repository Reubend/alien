# [Alien pure view (python) | 113 fns, 0 structs | 30 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Skip the actor-state lookup below both non-tail stack limits.
def xae_depth_limit_p(d: int, genv: list[Any]) -> bool:
    return ((True if (d >= 12000) else al_at(genv, 4)) if (d >= 2500) else None)

# Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper.
def xae_sync_depth(genv: list[Any], d: int) -> list[Any]:
    if al_num_eq(d, xae_genv_depth(genv)):
        return genv
    else:
        return xae_genv_with_depth(genv, d)

# Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call.
def xae_unsync_depth(genv: list[Any], g_sync: list[Any], ng: list[Any]) -> list[Any]:
    if al_eq(ng, g_sync):
        return genv
    else:
        d0 = xae_genv_depth(genv)
        if al_num_eq(d0, xae_genv_depth(ng)):
            return ng
        else:
            return xae_genv_with_depth(ng, d0)

# Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_nt_raw_d(expr, lenv, genv, d: int):
    if pairp(expr):
        if al_truthy(xae_depth_limit_m(d, genv)):
            return xae_raise("Maximum recursion depth exceeded")
        else:
            return xae_eval_raw_d(expr, lenv, genv, al_wrap((d + 1)))
    else:
        return xae_eval_raw_d(expr, lenv, genv, d)

# Non-tail evaluation: bounds native recursion depth (clean LispError instead of
# SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_nt_raw(expr, lenv, genv):
    return xae_eval_nt_raw_d(expr, lenv, genv, xae_genv_depth(genv))

# Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_nt_d(expr, lenv, genv, d: int):
    if symbolp(expr):
        if (pairp(lenv) and al_eq(head(head(lenv)), expr)):
            return (tail(head(lenv)), genv)
        elif (pairp(lenv) and pairp(tail(lenv)) and al_eq(head(head(tail(lenv))), expr)):
            return (tail(head(tail(lenv))), genv)
        else:
            v = xae_env_lookup(expr, lenv, genv)
            return ((xae_chk_not_trait_value(expr, v) if al_truthy(functionp(v)) else v), genv)
    elif pairp(expr):
        if al_truthy(xae_depth_limit_m(d, genv)):
            return xae_raise("Maximum recursion depth exceeded")
        else:
            v, ng = xae_eval_raw_d(expr, lenv, genv, al_wrap((d + 1)))
            return (xae_single_m(v), ng)
    else:
        return (expr, genv)

# Evaluates atoms directly and truncates any multi-value expression result to its first value.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_nt(expr, lenv, genv):
    return xae_eval_nt_d(expr, lenv, genv, xae_genv_depth(genv))

# Non-tail closure application from a builtin (pmap, xa-try, ...).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_nt(fn, args, genv):
    d = xae_genv_depth(genv)
    if al_truthy(xae_depth_limit_p(d, genv)):
        return xae_raise("Maximum recursion depth exceeded")
    else:
        v, ng = xae_apply_tail_d(fn, args, genv, al_wrap((d + 1)))
        return (xae_single(v), ng)

# Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
# cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
# the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
# task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
# a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_task(fn, args, genv):
    b0 = xae_genv_barrier(genv)
    a0 = xae_genv_arena_depth(genv)
    c0 = xae_genv_caps(genv)
    v, ng = xae_apply_tail(fn, args, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(genv, True), 0), 0))
    return (v, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0))

# Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_task_nt(fn, args, genv):
    d = xae_genv_depth(genv)
    if al_truthy(xae_depth_limit_p(d, genv)):
        return xae_raise("Maximum recursion depth exceeded")
    else:
        v, ng = xae_apply_task(fn, args, xae_genv_with_depth(genv, al_wrap((d + 1))))
        return (xae_single(v), xae_genv_with_depth(ng, d))

# Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_seq_d(forms, lenv, genv, d: int):
    if (forms is None):
        return (None, genv)
    elif (tail(forms) is None):
        return xae_eval_raw_d(head(forms), lenv, genv, d)
    else:
        _v, ng = xae_eval_nt_raw_d(head(forms), lenv, genv, d)
        return xae_eval_seq_d(tail(forms), lenv, ng, d)

# Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_args_loop_d(exprs, lenv, genv, d: int, acc):
    if (exprs is None):
        return (reverse(acc), genv)
    elif pairp(exprs):
        v, ng = xae_eval_nt_d(head(exprs), lenv, genv, d)
        return xae_eval_args_loop_d(tail(exprs), lenv, ng, d, cons(v, acc))
    else:
        return xae_raise("Malformed argument list")

# Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_args_d(exprs, lenv, genv, d: int):
    if (exprs is None):
        return (None, genv)
    elif pairp(exprs):
        a, ng1 = xae_eval_nt_d(head(exprs), lenv, genv, d)
        r1 = tail(exprs)
        if (r1 is None):
            return ([a], ng1)
        elif pairp(r1):
            b, ng2 = xae_eval_nt_d(head(r1), lenv, ng1, d)
            r2 = tail(r1)
            if (r2 is None):
                return ([a, b], ng2)
            elif pairp(r2):
                c, ng3 = xae_eval_nt_d(head(r2), lenv, ng2, d)
                r3 = tail(r2)
                if (r3 is None):
                    return ([a, b, c], ng3)
                else:
                    return xae_eval_args_loop_d(r3, lenv, ng3, d, [c, b, a])
            else:
                return xae_raise("Malformed argument list")
        else:
            return xae_raise("Malformed argument list")
    else:
        return xae_raise("Malformed argument list")

# Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation.
def xae_extract_bind_lhs(lhs):
    if symbolp(lhs):
        return lhs
    elif (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs)) and (tail(tail(lhs)) is None)):
        _chk = xae_validate_type_expr_bangs(head(tail(lhs)))
        return head(lhs)
    else:
        return None

# Bind parallel let initializers against the original lexical scope, while building
# the body scope directly in reverse binding order. Duplicate names are case-insensitive.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_let_bnds_d(bnds, lenv, genv, d: int, body_env: XaeLenv, seen, who):
    if (bnds is None):
        return (body_env, genv)
    elif pairp(bnds):
        b = head(bnds)
        rest = tail(bnds)
        if ((seen is None) and
            (rest is None) and
            pairp(b) and
            symbolp(head(b)) and
            (not (head(b) is None)) and
            pairp(tail(b)) and
            (tail(tail(b)) is None)):
            vsym = head(b)
            v, ng0 = xae_eval_nt_d(head(tail(b)), lenv, genv, d)
            return (cons(cons(vsym, v), body_env), xae_genv_mark_hot_if(vsym, ng0))
        else:
            lhs = (head(b) if pairp(b) else None)
            vsym = (
                (lhs if symbolp(lhs) else xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv)))
                if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))
                else None
            )
            if (not (vsym is None)):
                key = string_downcase(str(vsym))
                if (al_truthy(seen) and (key in seen)):
                    return xae_raise(("Duplicate binding " + str(vsym) + " in " + who))
                else:
                    v, ng0 = xae_eval_nt_d(head(tail(b)), lenv, genv, d)
                    ng1 = xae_genv_mark_hot_if(vsym, ng0)
                    next_env = cons(cons(vsym, v), body_env)
                    if symbolp(lhs):
                        if (rest is None):
                            return (next_env, ng1)
                        else:
                            return xae_eval_let_bnds_d(rest, lenv, ng1, d, next_env, map_put((seen if al_truthy(seen) else {}), key, True), who)
                    else:
                        _ok, ng = xae_t12_check_typed_binder(lhs, cons(cons(vsym, v), lenv), ng1, who)
                        if (rest is None):
                            return (next_env, ng)
                        else:
                            return xae_eval_let_bnds_d(rest, lenv, ng, d, next_env, map_put((seen if al_truthy(seen) else {}), key, True), who)
            else:
                return xae_raise(("Invalid " + who + " binding: " + xae_format_sexp(b)))
    else:
        return xae_raise(("Malformed " + who + " bindings list"))

# Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_letstar_bnds_d(bnds, lenv, genv, d: int):
    if (bnds is None):
        return (lenv, genv)
    elif pairp(bnds):
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            lhs = head(b)
            vsym = (lhs if symbolp(lhs) else xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv)))
            if (not (vsym is None)):
                v, ng0 = xae_eval_nt_d(head(tail(b)), lenv, genv, d)
                nlenv = cons(cons(vsym, v), lenv)
                ng1 = xae_genv_mark_hot_if(vsym, ng0)
                if symbolp(lhs):
                    return xae_eval_letstar_bnds_d(tail(bnds), nlenv, ng1, d)
                else:
                    _ok, ng2 = xae_t12_check_typed_binder(lhs, nlenv, ng1, "let*")
                    return xae_eval_letstar_bnds_d(tail(bnds), nlenv, ng2, d)
            else:
                return xae_raise(("Invalid let* binding: " + xae_format_sexp(b)))
        else:
            return xae_raise(("Invalid let* binding: " + xae_format_sexp(b)))
    else:
        return xae_raise("Malformed let* bindings list")

# Binds mv-let/bind target variables to positional multi-values, padding missing values with nil.
def xae_bind_mv_vars(vars: XaeSymList, mvals: list[Any], lenv: XaeLenv) -> XaeLenv:
    if (vars is None):
        return lenv
    else:
        v = al_list_head_or(mvals, None)
        rm = (tail(mvals) if pairp(mvals) else None)
        return xae_bind_mv_vars(tail(vars), rm, cons(cons(head(vars), v), lenv))

# Checks whether a case key equals any datum in a clause's datum list.
def xae_case_match_list(key, datums):
    if (datums is None):
        return None
    elif pairp(datums):
        if al_truthy(xae_equal(key, head(datums))):
            return True
        else:
            return xae_case_match_list(key, tail(datums))
    else:
        return xae_raise("Malformed case datum list")

# Validates that a case clause datum list is a proper list before matching.
def xae_case_check_datums(ds):
    if al_truthy(xae_case_proper_p(ds)):
        return ds
    else:
        return xae_raise("Malformed case datum list")

# Proper-list predicate specialized for validating case clause datum lists.
def xae_case_proper_p(ds):
    if (ds is None):
        return True
    elif pairp(ds):
        return xae_case_proper_p(tail(ds))
    else:
        return None

# Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity.
def xae_case_float_key_p(chd):
    if f64p(chd):
        return True
    elif pairp(chd):
        if f64p(head(chd)):
            return True
        else:
            return xae_case_float_key_p(tail(chd))
    else:
        return None

# Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally.
def xae_cond_default_p(tst, lenv, genv):
    if al_eq(tst, True):
        return al_bool((xae_lenv_find(True, lenv) is None))
    elif (al_eq(tst, sym("else")) or al_eq(tst, sym("otherwise"))):
        return (
            al_bool((xae_lenv_find(tst, lenv) is None)) and
            al_bool((not (tst in xae_genv_bindings(genv))))
        )
    else:
        return None

# Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
# task with a fresh with-arena budget.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_par_let_bnds_d(bnds, lenv, genv, d: int):
    b0 = xae_genv_barrier(genv)
    a0 = xae_genv_arena_depth(genv)
    c0 = xae_genv_caps(genv)
    body_env, ng = xae_eval_let_bnds_d(bnds, lenv, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(genv, True), 0), 0), d, lenv, None, "par-let")
    return (body_env, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0))

# Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_catch(body, lenv, genv):
    d0 = xae_genv_depth(genv)
    c0 = xae_genv_chk(genv)
    b0 = xae_genv_barrier(genv)
    a0 = xae_genv_arena_depth(genv)
    caught = catch_return(lambda: (
        lambda v, ng:
            [xae_ok_sentinel, v, ng]
    )(*(xae_eval_nt_raw(cons(sym("progn"), body), lenv, xae_genv_with_barrier(genv, None)))))
    if (vecp(caught) and
        al_num_eq(al_len(caught), 3) and
        (al_eq(al_at(caught, 0), xae_ok_sentinel) or al_eq(al_at(caught, 0), xae_ret_sentinel))):
        return (al_at(caught, 1), xae_genv_with_arena_depth(
            xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(caught, 2), d0), c0), b0),
            a0
        ))
    else:
        raise ReturnVal(caught)

# Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_with_arena_d(args, lenv, genv, d: int):
    ad = xae_genv_arena_depth(genv)
    if (ad >= 64):
        return xae_raise_nonl("with-arena nesting depth exceeded")
    else:
        deeper = xae_genv_with_arena_depth(genv, al_wrap((ad + 1)))
        v, ng = xae_eval_seq_d(args, lenv, deeper, d)
        return (v, (genv if al_eq(ng, deeper) else xae_genv_with_arena_depth(ng, ad)))

# Binds positional call arguments to parameter names while enforcing exact arity.
def xae_bind_params_loop(params: XaeSymList, args: list[Any], lenv: XaeLenv, fn_name, n_done: int) -> XaeLenv:
    if (params is None):
        if (args is None):
            return lenv
        else:
            return xae_raise_arity(fn_name, n_done, al_wrap((n_done + xae_proper_list_len_loop(args, 0))))
    elif (args is None):
        return xae_raise_arity(fn_name, al_wrap((n_done + xae_proper_list_len_loop(params, 0))), n_done)
    else:
        return xae_bind_params_loop(tail(params), tail(args), cons(cons(head(params), head(args)), lenv), fn_name, al_wrap((n_done + 1)))

# Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
# and raising a minimum-arity error when fewer than k arguments are supplied.
def xae_pack_rest_args_loop(args: list[Any], k: int, i: int, acc: list[Any], fn_name) -> list[Any]:
    if (i >= k):
        return xae_rev_append(acc, [args])
    elif (args is None):
        return xae_raise_arity_min(fn_name, k, i)
    else:
        return xae_pack_rest_args_loop(tail(args), k, al_wrap((i + 1)), cons(head(args), acc), fn_name)

# Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args.
def xae_pack_rest_args(args: list[Any], k: int, fn_name) -> list[Any]:
    if al_num_eq(k, 0):
        return [args]
    else:
        return xae_pack_rest_args_loop(args, k, 0, None, fn_name)

# Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
# append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
# slot before the call, exactly as the compiled front end packs them.
def xae_large_apply_builtin_p(fn) -> bool:
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return None
    else:
        desc = fn()
        if al_eq(al_at(desc, 0), sym("xae-builtin")):
            bn = al_at(desc, 1)
            return (
                al_eq(bn, sym("+")) or
                (
                    al_eq(bn, sym("*")) or
                    (
                        al_eq(bn, sym("list")) or
                        (
                            al_eq(bn, sym("vec")) or
                            (al_eq(bn, sym("append")) or (al_eq(bn, sym("string-append")) or al_eq(bn, sym("cat"))))
                        )
                    )
                )
            )
        elif al_eq(al_at(desc, 0), sym("xae-clo")):
            return al_bool((al_vec_get_or(desc, 12, -1) >= 0))
        else:
            return None

# Extracts the display name of an apply target for argument-limit mismatch diagnostics.
def xae_callee_apply_name(fn: XaeCallable) -> str:
    desc = fn()
    if al_eq(al_at(desc, 0), sym("xae-clo")):
        return xae_arity_display_name(al_at(desc, 5))
    elif al_eq(al_at(desc, 0), sym("xae-raw-ctor")):
        return xae_arity_display_name(al_at(desc, 6))
    else:
        return "function"

# Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable.
def xae_raise_apply_limit(fn):
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    else:
        return xae_raise(("Arity mismatch: apply of " + xae_callee_apply_name(fn) + " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"))

# Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031.
def xae_walk_apply_tail(cur, cnt: int, fn):
    if (cur is None):
        return cnt
    elif pairp(cur):
        ncnt = al_wrap((cnt + 1))
        if al_num_eq(ncnt, 1031):
            if al_truthy(xae_large_apply_builtin_p(fn)):
                return xae_walk_apply_tail_unbounded(tail(cur), ncnt)
            else:
                return xae_raise_apply_limit(fn)
        else:
            return xae_walk_apply_tail(tail(cur), ncnt, fn)
    else:
        return xae_raise(("apply expects a proper list as its last argument, got " + xae_type_name(cur)))

# Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins.
def xae_walk_apply_tail_unbounded(cur, cnt: int):
    if (cur is None):
        return cnt
    elif pairp(cur):
        return xae_walk_apply_tail_unbounded(tail(cur), al_wrap((cnt + 1)))
    else:
        return xae_raise(("apply expects a proper list as its last argument, got " + xae_type_name(cur)))

# Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args.
def xae_flatten_apply_args(fn, xs, acc, npfx: int):
    if (tail(xs) is None):
        last_l = head(xs)
        _chk0 = (
            xae_raise_apply_limit(fn)
            if ((npfx > 1030) and (not al_truthy(xae_large_apply_builtin_p(fn))))
            else None
        )
        _tot = (
            xae_walk_apply_tail_unbounded(last_l, npfx)
            if (npfx > 1030)
            else xae_walk_apply_tail(last_l, npfx, fn)
        )
        if (acc is None):
            return last_l
        elif (tail(acc) is None):
            return cons(head(acc), last_l)
        else:
            return xae_rev_append(acc, last_l)
    else:
        return xae_flatten_apply_args(fn, tail(xs), cons(head(xs), acc), al_wrap((npfx + 1)))

# Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_check_contract_list(exprs, lenv, genv, kind, cname):
    if (exprs is None):
        return (True, genv)
    else:
        e = head(exprs)
        v, ng = xae_eval_nt(e, lenv, genv)
        if al_truthy(v):
            return xae_check_contract_list(tail(exprs), lenv, ng, kind, cname)
        else:
            return xae_raise(("Contract violation (" + kind + ") in " + cname + ": " + xae_format_sexp(e)))

# Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_check_decreases_list(exprs, lenv, genv, cname):
    if (exprs is None):
        return (True, genv)
    else:
        e = head(exprs)
        v, ng = xae_eval_nt(e, lenv, genv)
        if (numberp(v) and (v >= 0)):
            return xae_check_decreases_list(tail(exprs), lenv, ng, cname)
        else:
            return xae_raise(("Contract violation (decreases) in " + cname + ": " + xae_format_sexp(e)))

# Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop.
def xae_bind_params_fast(params: XaeSymList, args: list[Any], lenv: XaeLenv, fn_name) -> XaeLenv:
    if (params is None):
        if (args is None):
            return lenv
        else:
            return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (args is None):
        return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (tail(params) is None):
        if (tail(args) is None):
            return cons(cons(head(params), head(args)), lenv)
        else:
            return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (tail(args) is None):
        return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (tail(tail(params)) is None):
        if (tail(tail(args)) is None):
            return cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv))
        else:
            return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (tail(tail(args)) is None):
        return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    elif (tail(tail(tail(params))) is None):
        if (tail(tail(tail(args))) is None):
            return cons(
                cons(head(tail(tail(params))), head(tail(tail(args)))),
                cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv))
            )
        else:
            return xae_bind_params_loop(params, args, lenv, fn_name, 0)
    else:
        return xae_bind_params_loop(params, args, lenv, fn_name, 0)

# Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_dispatch_builtin_d(bname: str, arg_vals, genv, d: int):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("=")):
        return (xae_b_num_eq(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("-")):
        return (xae_b_sub(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("+")):
        return (xae_b_add(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("*")):
        return (xae_b_mul(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("cons")):
        return (xae_b_cons(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("car")):
        return (xae_b_car(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("cdr")):
        return (xae_b_cdr(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("list")):
        return (xae_b_list(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("null")):
        return (xae_b_null(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("not")):
        return (xae_b_not(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("eq")):
        return (xae_b_eq(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("<")):
        return (xae_b_lt(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym(">")):
        return (xae_b_gt(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("<=")):
        return (xae_b_le(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym(">=")):
        return (xae_b_ge(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx+")):
        return (xae_b_fx_add(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx-")):
        return (xae_b_fx_sub(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx*")):
        return (xae_b_fx_mul(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx=")):
        return (xae_b_fx_eq(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx<")):
        return (xae_b_fx_lt(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx>")):
        return (xae_b_fx_gt(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx<=")):
        return (xae_b_fx_le(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("fx>=")):
        return (xae_b_fx_ge(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("pairp")):
        return (xae_b_pairp(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("equal")):
        return (xae_b_equal(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("cadr")):
        return (xae_b_cadr(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("cddr")):
        return (xae_b_cddr(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("mod")):
        return (xae_b_mod(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("get")) or al_equal(__xar_case_k, sym("map-get")):
        return (xae_b_map_get(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("put")):
        return (xae_b_put(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("map-put")):
        return (xae_b_map_put(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("numberp")) or al_equal(__xar_case_k, sym("integerp")):
        return (xae_b_numberp(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("symbolp")):
        return (xae_b_symbolp(arg_vals, genv), genv)
    else:
        g_sync = xae_sync_depth(genv, d)
        v, ng = xae_dispatch_builtin(bname, arg_vals, g_sync)
        return (v, xae_unsync_depth(genv, g_sync, ng))

# Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
# narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
# non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
# stays a tail call.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_clo_caps_d(desc, arg_vals, genv, d: int):
    dc = (al_at(desc, 13) if (al_len(desc) > 13) else -1)
    if (al_truthy(fixnump(dc)) and (dc < 0)):
        return xae_apply_clo_d(desc, arg_vals, genv, d)
    else:
        ctx = (al_at(genv, 18) if (al_len(genv) > 18) else 767)
        nctx = xae_caps_narrow(ctx, (dc if al_truthy(fixnump(dc)) else xae_caps_resolve(dc, arg_vals, genv)))
        if al_num_eq(nctx, ctx):
            return xae_apply_clo_d(desc, arg_vals, genv, d)
        else:
            res, ng = xae_apply_clo_d(desc, arg_vals, map_put(genv, 18, nctx), d)
            return (res, map_put(ng, 18, ctx))

# Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_desc_d(desc, arg_vals, genv, d: int):
    kind = al_at(desc, 0)
    if al_eq(kind, sym("xae-clo")):
        return xae_apply_clo_caps_d(desc, arg_vals, genv, d)
    else:
        return xae_apply_desc_other_d(kind, desc, arg_vals, genv, d)

# Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_clo_d(desc, arg_vals, genv, d: int):
    params = al_at(desc, 1)
    body = al_at(desc, 2)
    clenv = al_at(desc, 3)
    cgenv = al_at(desc, 4)
    cname = al_at(desc, 5)
    flags = al_at(desc, 11)
    same_env = al_eq(al_at(cgenv, 7), al_at(genv, 7))
    if (al_num_eq(flags, 0) and al_truthy(same_env)):
        call_lenv = xae_bind_params_fast(params, arg_vals, clenv, cname)
        if (pairp(body) and (tail(body) is None)):
            return xae_eval_raw_d(head(body), call_lenv, genv, d)
        else:
            return xae_eval_seq_d(body, call_lenv, genv, d)
    elif (al_truthy(same_env) and al_num_eq((flags & -135), 0)):
        call_lenv = xae_bind_params_fast(params, arg_vals, clenv, cname)
        if (not al_num_eq((flags & 2), 0)):
            xae_check_ptypes(al_at(desc, 9), arg_vals, al_at(genv, 5), cname)
        return xae_call_typed_body_d(body, call_lenv, genv, flags, al_at(desc, 10), cname, d)
    else:
        reqs = al_at(desc, 6)
        ens = al_at(desc, 7)
        decs = al_at(desc, 8)
        ptypes = al_at(desc, 9)
        raw_rt = al_at(desc, 10)
        use_genv0 = (
            genv
            if al_truthy(same_env)
            else xae_genv_with_caps(
                xae_genv_with_arena_depth(
                    xae_genv_with_nest_try(
                        xae_genv_with_try_depth(
                            xae_genv_with_barrier(xae_genv_with_depth(cgenv, d), xae_genv_barrier(genv)),
                            xae_genv_try_depth(genv)
                        ),
                        xae_genv_nest_try(genv)
                    ),
                    xae_genv_arena_depth(genv)
                ),
                xae_genv_caps(genv)
            )
        )
        use_genv = (
            map_put(use_genv0, 16, 1)
            if ((not al_num_eq((flags & 32), 0)) and al_num_eq(al_at(use_genv0, 16), 0))
            else use_genv0
        )
        chk_ctr = xae_genv_ctr(use_genv)
        has_rt = al_bool((not al_num_eq((flags & 4), 0)))
        has_lg = al_bool((not al_num_eq((flags & 64), 0)))
        eff_args = (
            arg_vals
            if al_num_eq((flags & 16), 0)
            else xae_pack_rest_args(arg_vals, al_at(desc, 12), cname)
        )
        call_lenv = xae_bind_params_fast(params, eff_args, clenv, cname)
        _ptchk = (
            (
                (xae_check_ptypes(ptypes, eff_args, al_at(use_genv, 5), cname), (xae_t21_check_entry_guards(ptypes, raw_rt, eff_args, cname) if al_truthy(has_lg) else True))[-1]
                if al_num_eq((flags & 8), 0)
                else xae_check_lam_ptypes(params, ptypes, eff_args, al_at(use_genv, 5))
            )
            if (not al_num_eq((flags & 2), 0))
            else None
        )
        rt = (
            xae_t21_rt_lenvar(raw_rt, ptypes, eff_args)
            if (al_truthy(has_rt) and al_truthy(has_lg) and al_num_eq((flags & 8), 0))
            else raw_rt
        )
        if (((chk_ctr is None) or al_num_eq((flags & 1), 0)) and al_truthy(same_env)):
            if al_truthy(has_rt):
                return xae_eval_seq_rt_d(body, call_lenv, use_genv, rt, cname, d)
            else:
                return xae_eval_seq_d(body, call_lenv, use_genv, d)
        else:
            g_sync = xae_sync_depth(use_genv, d)
            _rq, ng1 = (
    (True, g_sync)
    if ((reqs is None) or (chk_ctr is None))
    else xae_check_contract_list(reqs, call_lenv, g_sync, "requires", cname)
)
            _dc, ng2 = (
    (True, ng1)
    if ((decs is None) or (chk_ctr is None))
    else xae_check_decreases_list(decs, call_lenv, ng1, cname)
)
            if ((ens is None) or (chk_ctr is None)):
                if al_truthy(same_env):
                    ng2u = xae_unsync_depth(use_genv, g_sync, ng2)
                    if al_truthy(has_rt):
                        return xae_eval_seq_rt_d(body, call_lenv, ng2u, rt, cname, d)
                    else:
                        return xae_eval_seq_d(body, call_lenv, ng2u, d)
                else:
                    res, _ng3 = (
    xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d)
    if al_truthy(has_rt)
    else xae_eval_seq_d(body, call_lenv, ng2, d)
)
                    return (res, genv)
            else:
                res, ng3 = (
    xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d)
    if al_truthy(has_rt)
    else xae_eval_seq_d(body, call_lenv, ng2, d)
)
                ens_lenv = xae_t12_bind_ens_results(res, call_lenv)
                _en, ng4 = xae_check_contract_list(ens, ens_lenv, ng3, "ensures", cname)
                return (res, (xae_unsync_depth(use_genv, g_sync, ng4) if al_truthy(same_env) else genv))

# Tail-applies a builtin, raw constructor or trait dispatcher descriptor.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_desc_other_d(kind, desc, arg_vals, genv, d: int):
    if al_eq(kind, sym("xae-builtin")):
        bname = al_at(desc, 1)
        if al_eq(bname, sym("funcall")):
            if (arg_vals is None):
                return xae_raise_arity_min("funcall", 1, 0)
            else:
                return xae_apply_tail_d(head(arg_vals), tail(arg_vals), genv, d)
        elif al_eq(bname, sym("apply")):
            if ((arg_vals is None) or (tail(arg_vals) is None)):
                return xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(arg_vals, 0))
            else:
                return xae_apply_tail_d(head(arg_vals), xae_flatten_apply_args(head(arg_vals), tail(arg_vals), None, 0), genv, d)
        else:
            return xae_dispatch_builtin_d(bname, arg_vals, genv, d)
    elif al_eq(kind, sym("xae-raw-ctor")):
        params = al_at(desc, 1)
        tag = al_at(desc, 2)
        rkind = al_at(desc, 3)
        ptypes = al_at(desc, 4)
        cgenv = al_at(desc, 5)
        cname = al_at(desc, 6)
        reqs = al_at(desc, 7)
        same_env = al_eq(xae_genv_id(cgenv), xae_genv_id(genv))
        smap = xae_genv_structs((genv if al_truthy(same_env) else cgenv))
        clenv = xae_bind_params_fast(params, arg_vals, None, cname)
        if (not (ptypes is None)):
            xae_check_ptypes(ptypes, arg_vals, smap, cname)
        _rq, ng = (
    (True, genv)
    if ((reqs is None) or (xae_genv_ctr(genv) is None))
    else xae_check_contract_list(reqs, clenv, genv, "requires", cname)
)
        return (xae_make_raw_struct(rkind, vec(*(cons(tag, arg_vals)))), ng)
    elif al_eq(kind, sym("xae-trait-disp")):
        tr = al_at(desc, 1)
        m = al_at(desc, 2)
        self = al_at(desc, 3)
        ar = al_at(desc, 4)
        n = xae_proper_list_len_loop(arg_vals, 0)
        if (not al_num_eq(n, ar)):
            return xae_raise(("Type error: trait method " + m + " expects " + str(ar) + " arguments"))
        else:
            smap = al_at(genv, 5)
            trec = smap.get((al_at(desc, 5) if (al_len(desc) > 5) else xae_trait_key(tr)))
            if (al_num_eq(self, 0) and pairp(arg_vals) and al_truthy(xae_t18b_dyn_val_p(head(arg_vals)))):
                return xae_t18b_disp_dyn(head(arg_vals), tr, m, arg_vals, smap, genv, d)
            elif ((not (trec is None)) and al_truthy(xae_t15_mp_trait_p(trec))):
                return xae_t15_disp_mp(trec, tr, m, arg_vals, smap, genv, d)
            else:
                sv = nth(self, arg_vals)
                rty = xae_trait_disp_key_trec(trec, tr, m, self, arg_vals, smap)
                ty = (xae_trait_val_tyname(sv, smap) if (rty is None) else rty)
                impl = (None if (rty is None) else xae_lookup_impl(tr, ty, smap))
                if (impl is None):
                    return xae_raise(("Type error: type " + ty + " does not implement trait " + tr + " (calling trait method " + m + ")"))
                else:
                    msym = (al_at(desc, 6) if (al_len(desc) > 6) else string_to_symbol(m))
                    fn = (None if (impl.get(msym) is None) else (al_at(genv, 0)).get(xae_impl_fn_sym(tr, ty, m)))
                    if (not al_truthy(functionp(fn))):
                        return xae_raise(("Type error: impl of trait " + tr + " for type " + ty + " defines no method " + m))
                    else:
                        _at = xae_trait_chk_arg_tys_trec(trec, tr, m, ty, arg_vals, smap)
                        return xae_apply_tail_d(fn, arg_vals, genv, d)
    else:
        return xae_raise("Not callable")

# Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_tail_d(fn, arg_vals, genv, d: int):
    if (not al_truthy(functionp(fn))):
        return xae_raise("Not callable")
    else:
        return xae_apply_desc_d(fn(), arg_vals, genv, d)

# Inlines the tail entry for a plain closure body, constructing its frame only once.
# macro
def xae_call_plain_body(body, frame, genv, depth):
    return [sym("let"), [[sym("body#"), body], [sym("frame#"), frame]], [sym("if"), [sym("and"), [sym("pairp"), sym("body#")], [sym("null"), [sym("cdr"), sym("body#")]]], [sym("xae-eval-raw-d"), [sym("car"), sym("body#")], sym("frame#"), genv, depth], [sym("xae-eval-seq-d"), sym("body#"), sym("frame#"), genv, depth]]]

# Evaluates argument expressions before applying a descriptor through the general call path.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_call_args_d(desc, args, lenv, genv, d: int):
    arg_vals, ng = xae_eval_args_d(args, lenv, genv, d)
    return xae_apply_desc_d(desc, arg_vals, ng, d)

# Walks the paired formal/actual spines up to four slots before any operand is evaluated.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_call_plain_d(desc, args, lenv, genv, d: int):
    params = al_at(desc, 1)
    body = al_at(desc, 2)
    clenv = al_at(desc, 3)
    if ((params is None) and (args is None)):
        return xae_call_plain_body(body, clenv, genv, d)
    elif (not (pairp(params) and pairp(args))):
        return xae_eval_call_args_d(desc, args, lenv, genv, d)
    else:
        p1 = tail(params)
        a1 = tail(args)
        if ((p1 is None) and (a1 is None)):
            v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
            return xae_call_plain_body(body, cons(cons(head(params), v0), clenv), ng1, d)
        elif (not (pairp(p1) and pairp(a1))):
            return xae_eval_call_args_d(desc, args, lenv, genv, d)
        else:
            p2 = tail(p1)
            a2 = tail(a1)
            if ((p2 is None) and (a2 is None)):
                v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
                v1, ng2 = xae_eval_nt_d(head(a1), lenv, ng1, d)
                return xae_call_plain_body(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, d)
            elif (not (pairp(p2) and pairp(a2))):
                return xae_eval_call_args_d(desc, args, lenv, genv, d)
            else:
                p3 = tail(p2)
                a3 = tail(a2)
                if ((p3 is None) and (a3 is None)):
                    v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
                    v1, ng2 = xae_eval_nt_d(head(a1), lenv, ng1, d)
                    v2, ng3 = xae_eval_nt_d(head(a2), lenv, ng2, d)
                    return xae_call_plain_body(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, d)
                elif (pairp(p3) and (tail(p3) is None) and pairp(a3) and (tail(a3) is None)):
                    v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
                    v1, ng2 = xae_eval_nt_d(head(a1), lenv, ng1, d)
                    v2, ng3 = xae_eval_nt_d(head(a2), lenv, ng2, d)
                    v3, ng4 = xae_eval_nt_d(head(a3), lenv, ng3, d)
                    return xae_call_plain_body(body, cons(
                        cons(head(p3), v3),
                        cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)))
                    ), ng4, d)
                else:
                    return xae_eval_call_args_d(desc, args, lenv, genv, d)

# Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
# hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_call_typed_body_d(body, frame, genv, flags: int, rt, cname, d: int):
    if al_num_eq((flags & 4), 0):
        return xae_call_plain_body(body, frame, genv, d)
    elif ((not al_num_eq((flags & 128), 0)) and
        al_num_eq(al_at(genv, 16), 0) and
        al_truthy((
            lambda cur:
                (al_bool((cur is None)) or al_bool((not al_num_eq(head(cur), d))))
        )(al_at(genv, 10)))):
        if al_truthy(xae_depth_limit_m(d, genv)):
            return xae_raise("Maximum recursion depth exceeded")
        else:
            res, ng = (
    xae_eval_raw_d(head(body), frame, genv, al_wrap((d + 1)))
    if (pairp(body) and (tail(body) is None))
    else xae_eval_seq_d(body, frame, genv, al_wrap((d + 1)))
)
            return ((
                res
                if (al_eq(rt, 1) and al_truthy(fixnump(res)))
                else xae_check_rets([rt], res, al_at(ng, 5), cname)
            ), ng)
    else:
        return xae_eval_seq_rt_d(body, frame, genv, rt, cname, d)

# Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors.
# macro
def xae_pt_ok_fast(pt, v):
    return [sym("or"), [sym("eq"), pt, 0], [sym("and"), [sym("eq"), pt, 1], [sym("fixnump"), v]]]

# Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
# without allocating an argument list or calling `xae-apply-clo-d`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_call_typed_d(desc, args, lenv, genv, d: int):
    params = al_at(desc, 1)
    body = al_at(desc, 2)
    clenv = al_at(desc, 3)
    cname = al_at(desc, 5)
    pts = al_at(desc, 9)
    rt = al_at(desc, 10)
    flags = al_at(desc, 11)
    if ((params is None) and (args is None)):
        return xae_call_typed_body_d(body, clenv, genv, flags, rt, cname, d)
    elif (not (pairp(params) and pairp(args))):
        return xae_eval_call_args_d(desc, args, lenv, genv, d)
    else:
        p1 = tail(params)
        a1 = tail(args)
        if ((p1 is None) and (a1 is None)):
            v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
            if ((not al_num_eq((flags & 2), 0)) and
                pairp(pts) and
                (not al_truthy(xae_pt_ok_fast(head(pts), v0)))):
                xae_check_ptypes(pts, [v0], al_at(ng1, 5), cname)
            return xae_call_typed_body_d(body, cons(cons(head(params), v0), clenv), ng1, flags, rt, cname, d)
        elif (not (pairp(p1) and pairp(a1))):
            return xae_eval_call_args_d(desc, args, lenv, genv, d)
        else:
            p2 = tail(p1)
            a2 = tail(a1)
            if ((p2 is None) and (a2 is None)):
                v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
                v1, ng2 = xae_eval_nt_d(head(a1), lenv, ng1, d)
                if ((not al_num_eq((flags & 2), 0)) and
                    pairp(pts) and
                    ((not al_truthy(xae_pt_ok_fast(head(pts), v0))) or
                        (pairp(tail(pts)) and (not al_truthy(xae_pt_ok_fast(head(tail(pts)), v1)))))):
                    xae_check_ptypes(pts, [v0, v1], al_at(ng2, 5), cname)
                return xae_call_typed_body_d(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, flags, rt, cname, d)
            elif (pairp(p2) and (tail(p2) is None) and pairp(a2) and (tail(a2) is None)):
                v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
                v1, ng2 = xae_eval_nt_d(head(a1), lenv, ng1, d)
                v2, ng3 = xae_eval_nt_d(head(a2), lenv, ng2, d)
                if (not al_num_eq((flags & 2), 0)):
                    xae_check_ptypes(pts, [v0, v1, v2], al_at(ng3, 5), cname)
                return xae_call_typed_body_d(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, flags, rt, cname, d)
            else:
                return xae_eval_call_args_d(desc, args, lenv, genv, d)

# Directly evaluates up to four arguments for a plain or simple-typed same-environment closure.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_call_fn_direct_d(fn, args, lenv, genv, d: int):
    if (not al_truthy(functionp(fn))):
        _arg_vals, _ng = xae_eval_args_d(args, lenv, genv, d)
        return xae_raise("Not callable")
    else:
        desc = fn()
        if (al_eq(al_at(desc, 0), sym("xae-clo")) and
            al_eq(al_at(al_at(desc, 4), 7), al_at(genv, 7)) and
            al_truthy((
                lambda dc:
                    al_or(
                        (al_bool((dc < 0)) if al_truthy(fixnump(dc)) else None),
                        lambda: xae_caps_keeps_p((al_at(genv, 18) if (al_len(genv) > 18) else 767), dc)
                    )
            )((al_at(desc, 13) if (al_len(desc) > 13) else -1)))):
            fl = al_at(desc, 11)
            if al_num_eq(fl, 0):
                return xae_call_plain_d(desc, args, lenv, genv, d)
            elif al_num_eq((fl & -135), 0):
                return xae_call_typed_d(desc, args, lenv, genv, d)
            else:
                return xae_eval_call_args_d(desc, args, lenv, genv, d)
        else:
            return xae_eval_call_args_d(desc, args, lenv, genv, d)

# Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_apply_tail(fn, arg_vals, genv):
    return xae_apply_tail_d(fn, arg_vals, genv, xae_genv_depth(genv))

# Matches a fixed-length (list ...) pattern element-by-element against a runtime list value.
def xae_match_list_elems(pats, val, lenv, genv):
    if (pats is None):
        if (val is None):
            return cons(True, lenv)
        else:
            return None
    elif (not pairp(val)):
        return None
    else:
        r1 = xae_match_pat(head(pats), head(val), lenv, genv)
        if (r1 is None):
            return None
        else:
            return xae_match_list_elems(tail(pats), tail(val), tail(r1), genv)

# Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index.
def xae_match_vec_elems(pats, val, idx, n, lenv, genv):
    if (idx >= n):
        return cons(True, lenv)
    else:
        r1 = xae_match_pat(head(pats), al_at(val, idx), lenv, genv)
        if (r1 is None):
            return None
        else:
            return xae_match_vec_elems(tail(pats), val, al_wrap((idx + 1)), n, tail(r1), genv)

# Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative.
def xae_match_or_pats(pats, val, lenv, genv):
    if (pats is None):
        return None
    else:
        r1 = xae_match_pat(head(pats), val, lenv, genv)
        if al_truthy(r1):
            return r1
        else:
            return xae_match_or_pats(tail(pats), val, lenv, genv)

# Looks up a struct descriptor in the registry with case-insensitive symbol fallback.
def xae_struct_lookup(s, smap: XaeSymMap):
    return al_or(
        smap.get(s),
        lambda: (smap.get(string_to_symbol(string_downcase(str(s)))) if symbolp(s) else None)
    )

# Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace.
def xae_dvar_lookup(s, smap: XaeSymMap):
    if symbolp(s):
        return smap.get(string_to_symbol(("__dvar:" + string_downcase(str(s)))))
    else:
        return None

# Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide).
def xae_is_adt_variant_sym_p(s, smap: XaeSymMap) -> bool:
    return al_bool((not (xae_dvar_lookup(s, smap) is None)))

# Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT.
def xae_is_adt_match_p(cls, smap: XaeSymMap) -> bool:
    if ((cls is None) or (not pairp(cls))):
        return None
    else:
        cl = head(cls)
        if (not pairp(cl)):
            return xae_is_adt_match_p(tail(cls), smap)
        else:
            pat = head(cl)
            if (pairp(pat) and symbolp(head(pat))):
                if al_truthy(xae_is_adt_variant_sym_p(head(pat), smap)):
                    return True
                else:
                    return xae_is_adt_match_p(tail(cls), smap)
            elif symbolp(pat):
                sn = string_downcase(str(pat))
                if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t") or al_equal(sn, "nil")):
                    return xae_is_adt_match_p(tail(cls), smap)
                elif al_truthy(xae_is_adt_variant_sym_p(pat, smap)):
                    return True
                else:
                    return xae_is_adt_match_p(tail(cls), smap)
            else:
                return xae_is_adt_match_p(tail(cls), smap)

# Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
# (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
def xae_norm_top_pat(pat, is_adt):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return sym("_")
    elif (al_truthy(is_adt) and al_eq(pat, True)):
        return sym("_")
    else:
        return pat

# Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors.
# local
def xae_pattern_payload(val, tag, n: int, smap: XaeSymMap):
    if (not al_truthy(xae_vecp(val))):
        return None
    elif symbolp(tag):
        rk = al_map_get_or(smap, string_to_symbol(("__raw_tag:" + str(tag))), None)
        raw = xae_raw_struct_p(val)
        payload = ((None if al_truthy(raw) else val) if (rk is None) else (xae_raw_struct_inner(val) if (al_truthy(raw) and al_eq(xae_raw_struct_rkind(val), rk)) else None))
        if (al_truthy(payload) and al_num_eq(al_len(payload), n) and al_eq(al_at(payload, 0), tag)):
            return payload
        else:
            return None
    elif ((not al_truthy(xae_raw_struct_p(val))) and
        al_num_eq(al_len(val), n) and
        al_equal(al_at(val, 0), tag)):
        return val
    else:
        return None

# Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee.
# local
def xae_match_constructor(hd, pargs, val, lenv, genv):
    smap = xae_genv_structs(genv)
    st = al_or(xae_dvar_lookup(hd, smap), lambda: xae_struct_lookup(hd, smap))
    if (st is None):
        return xae_raise(("match: unknown pattern head: " + str(hd)))
    elif (not al_num_eq(xae_proper_list_len_loop(pargs, 0), tail(st))):
        return xae_raise(("match: wrong arity for struct " + str(hd)))
    else:
        n = al_wrap((tail(st) + 1))
        payload = xae_pattern_payload(val, head(st), n, smap)
        if al_truthy(payload):
            return xae_match_vec_elems(pargs, payload, 1, n, lenv, genv)
        else:
            return None

# Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value.
def xae_match_pat(pat, val, lenv, genv):
    if (pat is None):
        if (val is None):
            return cons(True, lenv)
        else:
            return None
    elif al_eq(pat, True):
        if al_eq(val, True):
            return cons(True, lenv)
        else:
            return None
    elif (numberp(pat) or stringp(pat)):
        if al_equal(val, pat):
            return cons(True, lenv)
        else:
            return None
    elif symbolp(pat):
        if al_eq(pat, sym("_")):
            return cons(True, lenv)
        elif al_eq(pat, None):
            if (val is None):
                return cons(True, lenv)
            else:
                return None
        elif al_eq(pat, True):
            if al_eq(val, True):
                return cons(True, lenv)
            else:
                return None
        else:
            st = xae_dvar_lookup(pat, xae_genv_structs(genv))
            if (not (st is None)):
                vtag = head(st)
                nf = tail(st)
                if (not al_num_eq(nf, 0)):
                    return xae_raise(("match: wrong arity for variant " + str(pat)))
                elif (al_truthy(xae_plain_vec_p(val)) and al_num_eq(al_len(val), 1) and al_eq(al_at(val, 0), vtag)):
                    return cons(True, lenv)
                else:
                    return None
            else:
                return cons(True, cons(cons(pat, val), lenv))
    elif (not pairp(pat)):
        if al_truthy(xae_equal(val, pat)):
            return cons(True, lenv)
        else:
            return None
    else:
        hd = head(pat)
        pargs = tail(pat)
        if (not symbolp(hd)):
            return xae_raise("match: invalid pattern")
        elif al_eq(hd, sym("quote")):
            if (pairp(pargs) and al_truthy(xae_equal(val, head(pargs)))):
                return cons(True, lenv)
            else:
                return None
        elif al_eq(hd, sym("__xa_vec_lit")):
            if al_truthy(xae_equal(val, vec(*pargs))):
                return cons(True, lenv)
            else:
                return None
        elif al_eq(hd, sym("list")):
            return xae_match_list_elems(pargs, val, lenv, genv)
        elif al_eq(hd, sym("cons")):
            if (not (pairp(pargs) and pairp(tail(pargs)) and (tail(tail(pargs)) is None))):
                return xae_raise("match: cons pattern expects 2 args")
            elif (not pairp(val)):
                return None
            else:
                r1 = xae_match_pat(head(pargs), head(val), lenv, genv)
                if (r1 is None):
                    return None
                else:
                    return xae_match_pat(head(tail(pargs)), tail(val), tail(r1), genv)
        elif al_eq(hd, sym("vec")):
            k = xae_proper_list_len_loop(pargs, 0)
            if al_truthy(xae_vecp(val)):
                iv = xae_vec_unwrap(val)
                if al_num_eq(al_len(iv), k):
                    return xae_match_vec_elems(pargs, iv, 0, k, lenv, genv)
                else:
                    return None
            else:
                return None
        elif al_eq(hd, sym("or")):
            return xae_match_or_pats(pargs, val, lenv, genv)
        elif al_truthy(xae_t18_rec_pat_p(pat)):
            return xae_t18_match_record(pat, val, lenv, genv)
        elif al_truthy(xae_t18_ty_pat_p(pat)):
            return xae_t18_match_type(pat, val, lenv, genv)
        else:
            return xae_match_constructor(hd, pargs, val, lenv, genv)

# Checks a sequence of sub-patterns for duplicate bound variable names.
def xae_pat_check_dups_list(pats, genv, seen):
    if (pats is None):
        return seen
    elif (not pairp(pats)):
        return xae_raise("match: invalid pattern list")
    else:
        return xae_pat_check_dups_list(tail(pats), genv, xae_pat_check_dups(head(pats), genv, seen))

# Checks duplicate variables within each (or ...) alternative against the shared outer seen set.
def xae_pat_check_dups_or(pats, genv, base_seen, merged_seen):
    if (pats is None):
        return merged_seen
    elif (not pairp(pats)):
        return xae_raise("match: invalid or pattern")
    else:
        bseen = xae_pat_check_dups(head(pats), genv, base_seen)
        return xae_pat_check_dups_or(tail(pats), genv, base_seen, map_merge(merged_seen, bseen))

# Rejects duplicate pattern variable bindings within a match arm for compiler parity.
def xae_pat_check_dups(pat, genv, seen):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return seen
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or al_eq(pat, None) or al_eq(pat, True)):
            return seen
        else:
            st = xae_dvar_lookup(pat, xae_genv_structs(genv))
            if (not (st is None)):
                return seen
            elif (pat in seen):
                return xae_raise(("Match error: duplicate pattern variable " + str(pat)))
            else:
                return map_put(seen, pat, True)
    elif (not pairp(pat)):
        return seen
    else:
        hd = head(pat)
        pargs = tail(pat)
        if (not symbolp(hd)):
            return xae_raise("match: invalid pattern")
        elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
            if al_truthy(xae_case_proper_p(pargs)):
                return seen
            else:
                return xae_raise("match: invalid pattern list")
        elif al_eq(hd, sym("or")):
            return xae_pat_check_dups_or(pargs, genv, seen, seen)
        elif al_truthy(xae_t18_rec_pat_p(pat)):
            return xae_t18_pat_dups_rec(pat, genv, seen)
        elif al_truthy(xae_t18_ty_pat_p(pat)):
            return xae_pat_check_dups(head(xae_t18_parse_ty_pat(pat)), genv, seen)
        else:
            return xae_pat_check_dups_list(pargs, genv, seen)

# Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
# alternative), mirroring the compiler's binder-consistency rule.
def xae_pat_or_vars(pat, genv, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or al_eq(pat, None) or al_eq(pat, True)):
            return acc
        else:
            st = xae_dvar_lookup(pat, xae_genv_structs(genv))
            if (not (st is None)):
                return acc
            else:
                return map_put(acc, pat, True)
    elif ((not pairp(pat)) or (not symbolp(head(pat)))):
        return acc
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return acc
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        return xae_t18_pat_or_vars_rec(pat, genv, acc)
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if pairp(tail(pat)):
            return xae_pat_or_vars(head(tail(pat)), genv, acc)
        else:
            return acc
    elif al_eq(head(pat), sym("or")):
        if pairp(tail(pat)):
            return xae_pat_or_vars(head(tail(pat)), genv, acc)
        else:
            return acc
    else:
        return xae_pat_or_vars_list(tail(pat), genv, acc)

# Folds xae-pat-or-vars over the sub-patterns of a compound pattern.
def xae_pat_or_vars_list(pats, genv, acc):
    if pairp(pats):
        return xae_pat_or_vars_list(tail(pats), genv, xae_pat_or_vars(head(pats), genv, acc))
    else:
        return acc

# Tests whether every key of a variable list is present in a variable map.
def xae_var_keys_in_p(ks, m):
    if (ks is None):
        return True
    elif (head(ks) in m):
        return xae_var_keys_in_p(tail(ks), m)
    else:
        return None

# Rejects an or-pattern alternative whose bound variables differ from the first alternative's.
def xae_pat_check_or_alts(alts, genv, ref):
    if (alts is None):
        return True
    else:
        vs = xae_pat_or_vars(head(alts), genv, {})
        if (al_num_eq(al_len(vs), al_len(ref)) and al_truthy(xae_var_keys_in_p(map_keys(vs), ref))):
            return xae_pat_check_or_alts(tail(alts), genv, ref)
        else:
            return xae_raise("Match error: or-pattern alternatives must bind identical variables")

# Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
# raising the compiler's diagnostics.
def xae_pat_check_ors(pat, genv):
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return True
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return True
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if pairp(tail(pat)):
            return xae_pat_check_ors(head(tail(pat)), genv)
        else:
            return True
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        return xae_pat_check_ors_list(tail(xae_t18_rec_extract_items(tail(pat), None, None)), genv)
    else:
        if al_eq(head(pat), sym("or")):
            if ((tail(pat) is None) or (xae_proper_list_len_loop(tail(pat), 0) < 0)):
                xae_raise("Match error: invalid or-pattern")
            else:
                xae_pat_check_or_alts(tail(tail(pat)), genv, xae_pat_or_vars(head(tail(pat)), genv, {}))
        else:
            True
        return xae_pat_check_ors_list(tail(pat), genv)

# Applies xae-pat-check-ors to each sub-pattern of a compound pattern.
def xae_pat_check_ors_list(pats, genv):
    if pairp(pats):
        xae_pat_check_ors(head(pats), genv)
        return xae_pat_check_ors_list(tail(pats), genv)
    else:
        return True

# Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards.
def xae_split_match_clause(cl):
    if ((not pairp(cl)) or (xae_proper_list_len_loop(cl, 0) < 0)):
        return xae_raise("Match error: invalid match clause")
    else:
        pat = head(cl)
        crest = tail(cl)
        if (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when")):
            if (not pairp(tail(crest))):
                return xae_raise("Match error: :when expects guard expression")
            elif (not pairp(tail(tail(crest)))):
                return xae_raise("Match error: missing body after :when guard")
            else:
                return [pat, True, head(tail(crest)), tail(tail(crest))]
        else:
            return [pat, None, True, crest]

# Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards.
def xae_validate_match_clauses(cls, genv, is_adt, tpset):
    if (cls is None):
        return True
    elif (not pairp(cls)):
        return xae_raise("Malformed match clauses")
    else:
        sc = xae_split_match_clause(head(cls))
        pat = al_at(sc, 0)
        npat = xae_norm_top_pat(pat, al_eq(is_adt, True))
        xae_pat_check_dups(npat, genv, {})
        xae_pat_check_ors(npat, genv)
        xae_t18_validate_pat_rt(npat, xae_genv_structs(genv), tpset, None)
        if (al_eq(is_adt, True) and
            (not al_truthy(al_at(sc, 1))) and
            al_eq(npat, sym("_")) and
            pairp(tail(cls))):
            return xae_raise("Match error: unreachable arm after wildcard")
        else:
            return xae_validate_match_clauses(tail(cls), genv, is_adt, tpset)

# Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_match_clauses_d(scrut, cls, lenv, genv, is_adt, d: int):
    if (cls is None):
        if al_truthy(is_adt):
            return xae_raise_nonl("Match failure")
        else:
            return (None, genv)
    elif (not pairp(cls)):
        return xae_raise("Malformed match clauses")
    else:
        sc = xae_split_match_clause(head(cls))
        pat = al_at(sc, 0)
        hasg = al_at(sc, 1)
        guard = al_at(sc, 2)
        body = al_at(sc, 3)
        res = xae_match_pat(xae_norm_top_pat(pat, al_eq(is_adt, True)), scrut, lenv, genv)
        if (res is None):
            return xae_eval_match_clauses_d(scrut, tail(cls), lenv, genv, is_adt, d)
        else:
            alenv, ng0 = xae_t18_finish_arm_d(tail(res), lenv, genv, d)
            mg = (
                map_put(ng0, 16, 1)
                if (al_num_eq(xae_genv_hot_redef(ng0), 0) and al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv)))
                else ng0
            )
            if (not al_truthy(hasg)):
                if (body is None):
                    return (None, mg)
                else:
                    return xae_eval_seq_d(body, alenv, mg, d)
            else:
                gv, ng = xae_eval_nt_d(guard, alenv, mg, d)
                if al_truthy(gv):
                    if (body is None):
                        return (None, ng)
                    else:
                        return xae_eval_seq_d(body, alenv, ng, d)
                else:
                    return xae_eval_match_clauses_d(scrut, tail(cls), lenv, ng, is_adt, d)

# Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters.
def xae_known_type_sym_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        s = string_downcase(str(sym_2))
        return (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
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
                                                                    al_equal(s, "strbuf") or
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
                                                                                                            al_equal(s, "record") or
                                                                                                            (
                                                                                                                al_equal(s, "pid") or
                                                                                                                (
                                                                                                                    al_equal(s, "any") or
                                                                                                                    (
                                                                                                                        al_equal(s, "t") or
                                                                                                                        (
                                                                                                                            al_equal(s, "nil") or
                                                                                                                            (
                                                                                                                                al_equal(s, "_") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "list") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "pair") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "fn") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "function") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "values") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "future") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "tuple") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "?") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "struct") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "dyn") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "data") or
                                                                                                                                                                            (al_equal(s, "type") or (al_equal(s, "module") or al_equal(s, "import")))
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
                                )
                            )
                        )
                    )
                )
            )
        )

# Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors).
def xae_atomic_type_sym_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        s = string_downcase(str(sym_2))
        return (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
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
                                                                                                                al_equal(s, "t") or
                                                                                                                (
                                                                                                                    al_equal(s, "nil") or
                                                                                                                    (
                                                                                                                        al_equal(s, "_") or
                                                                                                                        (
                                                                                                                            al_equal(s, "list") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pair") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "fn") or
                                                                                                                                    (al_equal(s, "function") or (al_equal(s, "future") or al_equal(s, "strbuf")))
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

# Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
# `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
# list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
# `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
def xae_user_type_name_clash_p(sym_2) -> bool:
    return (
        (
            lambda s:
                al_bool((not (al_equal(s, "num") or al_equal(s, "number"))))
        )(string_downcase(str(sym_2)))
        if al_truthy(xae_known_type_sym_p(sym_2))
        else None
    )

# Lists the container base types eligible for ! uniqueness/FBIP annotations.
def xae_type_fbip_base_p(s):
    return (
        al_equal(s, "vec") or
        (
            al_equal(s, "map") or
            (
                al_equal(s, "record") or
                (
                    al_equal(s, "strbuf") or
                    (
                        al_equal(s, "i64-vec") or
                        (
                            al_equal(s, "f64-vec") or
                            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
                        )
                    )
                )
            )
        )
    )

# Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations).
def xae_sym_bang_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation.
def xae_type_has_top_bang_p(texpr) -> bool:
    return al_or(xae_sym_bang_p(texpr), lambda: (xae_sym_bang_p(head(texpr)) if pairp(texpr) else None))

# Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2).
def xae_fn_eff_sym_shape_p(x) -> bool:
    return (
        (lambda s: (al_bool((al_len(s) >= 2)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Checks whether a non-empty list is a proper list of !-prefixed effect symbols.
def xae_fn_eff_list_shape_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xae_fn_eff_sym_shape_p(head(xs)))):
        return xae_fn_eff_list_shape_p(tail(xs))
    else:
        return None

# Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax.
def xae_fn_eff_shape_p(eff) -> bool:
    if (eff is None):
        return True
    elif al_truthy(xae_fn_eff_sym_shape_p(eff)):
        return True
    elif pairp(eff):
        return xae_fn_eff_list_shape_p(eff)
    else:
        return None

# Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation.
def xae_validate_fn_eff_shape(eff):
    if al_truthy(xae_fn_eff_shape_p(eff)):
        return True
    else:
        return xae_raise(("Type error: invalid fn effect specifier " + xae_format_sexp(eff)))

# Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset.
def xae_validate_fn_eff_list(xs, effset):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return xae_raise("Type error: invalid fn effect list")
    else:
        c = head(xs)
        if (not al_truthy(xae_fn_eff_sym_shape_p(c))):
            return xae_raise(("Type error: invalid fn effect specifier " + xae_format_sexp(c)))
        else:
            low = string_downcase(str(c))
            base = al_sub(low, 1, al_len(low))
            if (al_truthy(xae_cap_name_valid_p(base)) or (low in effset)):
                return xae_validate_fn_eff_list(tail(xs), effset)
            else:
                return xae_raise(("Type error: unknown effect " + low))

# Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e.
def xae_validate_fn_eff(eff, effset):
    if (eff is None):
        return True
    elif symbolp(eff):
        if (not al_truthy(xae_fn_eff_sym_shape_p(eff))):
            return xae_raise(("Type error: invalid fn effect specifier " + xae_format_sexp(eff)))
        else:
            low = string_downcase(str(eff))
            base = al_sub(low, 1, al_len(low))
            if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base)) or (low in effset)):
                return True
            else:
                return xae_raise(("Type error: unknown effect " + low))
    elif pairp(eff):
        return xae_validate_fn_eff_list(eff, effset)
    else:
        return xae_raise(("Type error: invalid fn effect specifier " + xae_format_sexp(eff)))

# Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name.
def xae_check_bang_type(typ):
    s = (typ if stringp(typ) else str(typ))
    base = (string_downcase(al_sub(s, 1, al_len(s))) if (al_len(s) > 1) else "")
    if al_truthy(xae_type_fbip_base_p(base)):
        return base
    else:
        return xae_raise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")

# Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)).
def xae_validate_type_expr_list(xs, allow_bang):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_validate_type_expr_bangs_in(head(xs), allow_bang, None)
        return xae_validate_type_expr_list(tail(xs), allow_bang)
    else:
        return xae_raise("Type error: malformed type argument list")

# Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args.
def xae_validate_type_expr_bangs_in(texpr, allow_bang, allow_val):
    if (texpr is None):
        if al_eq(allow_bang, True):
            return True
        else:
            return xae_raise("Type error: invalid type argument nil")
    elif symbolp(texpr):
        s = string_downcase(str(texpr))
        if al_truthy(xae_sym_bang_p(texpr)):
            if al_eq(allow_bang, True):
                xae_check_bang_type(texpr)
                return True
            else:
                return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
        elif (al_equal(s, "?") or al_equal(s, "tuple") or al_equal(s, "dyn")):
            return xae_raise(("Type error: invalid type expression " + s))
        elif (not al_eq(allow_bang, True)):
            if (al_equal(s, "values") or
                al_equal(s, "struct") or
                al_equal(s, "data") or
                al_equal(s, "type") or
                al_equal(s, "module") or
                al_equal(s, "import") or
                al_equal(s, "_") or
                al_equal(s, "nil") or
                al_equal(s, "t")):
                return xae_raise(("Type error: invalid type argument " + s))
            else:
                return True
        else:
            return True
    elif pairp(texpr):
        if (symbolp(head(texpr)) and
            (not (head(texpr) is None)) and
            (xae_proper_list_len_loop(texpr, 0) >= 0)):
            hd = head(texpr)
            args = tail(texpr)
            isb = xae_sym_bang_p(hd)
            s = (xae_check_bang_type(hd) if al_truthy(isb) else string_downcase(str(hd)))
            n = xae_proper_list_len_loop(args, 0)
            if al_truthy(xae_t12_quote_type_p(texpr)):
                xae_t12_chk_singleton(texpr)
                return True
            elif al_truthy(xae_t12_refine_shape_p(texpr)):
                return xae_validate_type_expr_bangs_in(head(texpr), None, None)
            elif (al_truthy(isb) and (not al_eq(allow_bang, True))):
                return xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            elif (al_truthy(isb) and al_equal(s, "vec")):
                if al_num_eq(n, 1):
                    return xae_validate_type_expr_list(args, None)
                elif al_truthy(xae_vec_len_form_p(args, n, "!vec")):
                    return xae_validate_type_expr_bangs_in(head(args), None, None)
                else:
                    return xae_raise("Type error: !vec expects 1 type argument")
            elif (al_truthy(isb) and al_equal(s, "map")):
                if (not al_num_eq(n, 2)):
                    return xae_raise("Type error: !map expects 2 type arguments")
                else:
                    return xae_validate_type_expr_list(args, None)
            elif (al_truthy(isb) and al_truthy(xae_typed_vec_head_p(s))):
                if al_truthy(xae_typed_vec_len_form_p(args, n, ("!" + s))):
                    return True
                else:
                    return xae_raise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"))
            elif al_truthy(isb):
                return xae_raise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"))
            elif al_equal(s, "vec"):
                if al_num_eq(n, 1):
                    return xae_validate_type_expr_list(args, None)
                elif al_truthy(xae_vec_len_form_p(args, n, "vec")):
                    return xae_validate_type_expr_bangs_in(head(args), None, None)
                else:
                    return xae_raise("Type error: vec expects 1 type argument")
            elif al_truthy(xae_typed_vec_head_p(s)):
                if al_truthy(xae_typed_vec_len_form_p(args, n, s)):
                    return True
                else:
                    return xae_raise(("Type error: type " + s + " expects 0 type arguments, got " + str(n)))
            elif (al_equal(s, "list") or al_equal(s, "pvec") or al_equal(s, "?") or al_equal(s, "future")):
                if (not al_num_eq(n, 1)):
                    return xae_raise(("Type error: " + s + " expects 1 type argument"))
                else:
                    return xae_validate_type_expr_list(args, None)
            elif (al_equal(s, "map") or al_equal(s, "pair")):
                if (not al_num_eq(n, 2)):
                    return xae_raise(("Type error: " + s + " expects 2 type arguments"))
                else:
                    return xae_validate_type_expr_list(args, None)
            elif al_equal(s, "pid"):
                if (not al_num_eq(n, 1)):
                    return xae_raise("Type error: pid expects 1 type argument")
                else:
                    return xae_validate_type_expr_list(args, None)
            elif al_equal(s, "or"):
                if (n < 2):
                    return xae_raise("Type error: or expects at least 2 type arguments")
                elif (not al_truthy(xae_union_has_nonnil_p(args))):
                    return xae_raise("Type error: union type or cannot contain only nil")
                else:
                    return xae_validate_union_members_shape(args)
            elif al_equal(s, "values"):
                if (not al_truthy(allow_val)):
                    return xae_raise(("Type error: (values ...) is only allowed as a return type, got " + xae_format_sexp(texpr)))
                elif (n < 1):
                    return xae_raise("Type error: values expects at least 1 type argument")
                else:
                    return xae_validate_type_expr_list(args, None)
            elif al_equal(s, "tuple"):
                if (n < 1):
                    return xae_raise("Type error: tuple expects at least 1 type argument")
                else:
                    return xae_validate_type_expr_list(args, None)
            elif al_equal(s, "struct"):
                if ((not al_num_eq(n, 1)) or (not symbolp(head(args))) or (head(args) is None)):
                    return xae_raise("Type error: invalid struct type specifier")
                else:
                    return True
            elif al_equal(s, "dyn"):
                return xae_t18b_validate_dyn_bangs(texpr, args)
            elif (al_equal(s, "fn") or al_equal(s, "function")):
                if (((not al_num_eq(n, 2)) and (not al_num_eq(n, 3))) or
                    (xae_proper_list_len_loop(head(args), 0) < 0)):
                    return xae_raise(("Type error: invalid " + s + " type specifier"))
                else:
                    xae_validate_type_expr_list(head(args), None)
                    xae_validate_type_expr_bangs_in(head(tail(args)), None, True)
                    if al_num_eq(n, 3):
                        return xae_validate_fn_eff_shape(nth(2, args))
                    else:
                        return True
            else:
                return xae_validate_targ_list_shape(args)
        else:
            return xae_raise(("Type error: invalid type expression " + xae_format_sexp(texpr)))
    else:
        if al_eq(allow_bang, True):
            return xae_raise(("Type error: invalid type expression " + xae_format_sexp(texpr)))
        else:
            return xae_raise(("Type error: invalid type argument " + xae_format_sexp(texpr)))

# Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments.
def xae_validate_type_expr_bangs(texpr):
    return xae_validate_type_expr_bangs_in(texpr, True, None)

# Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or).
def xae_builtin_type_ctor_p(s):
    return (
        al_equal(s, "vec") or
        (
            al_equal(s, "pvec") or
            (
                al_equal(s, "list") or
                (
                    al_equal(s, "map") or
                    (
                        al_equal(s, "pair") or
                        (
                            al_equal(s, "values") or
                            (
                                al_equal(s, "fn") or
                                (
                                    al_equal(s, "function") or
                                    (
                                        al_equal(s, "struct") or
                                        (
                                            al_equal(s, "dyn") or
                                            (
                                                al_equal(s, "?") or
                                                (al_equal(s, "tuple") or (al_equal(s, "future") or (al_equal(s, "pid") or al_equal(s, "or"))))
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

# Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
def xae_vec_len_max() -> int:
    return 1048576

# Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
# Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
# error), and a range error for an out-of-bounds integer.
def xae_vec_len_index_p(x, disp: str) -> bool:
    if al_truthy(xae_t21_f64_lit_p(x)):
        return None
    elif pairp(x):
        xae_t21_parse_data(x, None)
        return True
    elif al_truthy(xae_t12_len_sym_p(x)):
        return True
    elif ((not numberp(x)) or f64p(x)):
        return None
    elif ((x >= 0) and (x <= xae_vec_len_max())):
        return True
    else:
        return xae_raise(("Type error: " + disp + " length index " + str(x) + " is out of range 0.." + str(xae_vec_len_max())))

# Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation.
def xae_vec_len_ok_p(x) -> bool:
    return al_or(
        xae_t12_len_sym_p(x),
        lambda: al_or(
            xae_t21_len_shape_p(x),
            lambda: (
                numberp(x) and
                (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= xae_vec_len_max()))))
            )
        )
    )

# Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4).
def xae_typed_vec_head_p(s: str) -> bool:
    return (
        al_equal(s, "f64-vec") or
        (
            al_equal(s, "i64-vec") or
            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
        )
    )

# Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name.
def xae_typed_vec_pfx(s: str) -> str:
    if al_equal(s, "f64-vec"):
        return "f64vn:"
    elif al_equal(s, "i64-vec"):
        return "i64vn:"
    elif al_equal(s, "f32-vec"):
        return "f32vn:"
    elif al_equal(s, "i32-vec"):
        return "i32vn:"
    else:
        return "u8vn:"

# True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index.
def xae_vec_len_form_p(args, n: int, disp: str) -> bool:
    return (xae_vec_len_index_p(head(tail(args)), disp) if al_num_eq(n, 2) else None)

# True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index.
def xae_typed_vec_len_form_p(args, n: int, disp: str) -> bool:
    return (xae_vec_len_index_p(head(args), disp) if al_num_eq(n, 1) else None)

# Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
# apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
def xae_eff_sym_shape_p(x) -> bool:
    return (
        (
            lambda base:
                (al_bool((al_len(base) > 0)) and al_bool((not al_truthy(xae_type_fbip_base_p(base)))))
        )(xae_unbang_type_str(x))
        if al_truthy(xae_sym_bang_p(x))
        else None
    )

# True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`).
def xae_eff_list_elems_shape_p(xs) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        h = head(xs)
        return (
            (
                xae_eff_list_elems_shape_p(tail(xs))
                if (not al_equal(xae_unbang_type_str(h), "pure"))
                else None
            )
            if al_truthy(xae_eff_sym_shape_p(h))
            else None
        )
    else:
        return None

# Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`.
def xae_eff_arg_shape_p(x) -> bool:
    return al_or(xae_eff_sym_shape_p(x), lambda: (xae_eff_list_elems_shape_p(x) if pairp(x) else None))

# Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params.
def xae_eff_list_type_arg_p(xs, effset) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        low = string_downcase(str(head(xs)))
        base = al_sub(low, 1, al_len(low))
        return (
            xae_eff_list_type_arg_p(tail(xs), effset)
            if al_truthy(al_or(xae_cap_name_valid_p(base), lambda: al_bool((low in effset))))
            else None
        )
    else:
        return None

# True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only).
def xae_eff_list_shape_p(x) -> bool:
    return (xae_eff_list_elems_shape_p(x) if pairp(x) else None)

# True when a lowercased parameter string from a declaration header is an `!e` effect parameter.
def xae_tparam_is_eff_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))

# Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
# a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
def xae_eff_type_arg_p(x, effset) -> bool:
    if al_truthy(xae_eff_sym_shape_p(x)):
        low = string_downcase(str(x))
        base = al_sub(low, 1, al_len(low))
        return (
            True
            if al_equal(base, "pure")
            else al_or(xae_cap_name_valid_p(base), lambda: al_bool((low in effset)))
        )
    elif (pairp(x) and al_truthy(xae_eff_list_elems_shape_p(x))):
        return xae_eff_list_type_arg_p(x, effset)
    else:
        return None

# Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
# Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
# only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
# expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
# symbol or a non-empty effect list, and value slots reject every effect argument.
def xae_validate_targ_pos(x, fp, is_alias, tname: str, smap, tpset, effset):
    if (fp is None):
        if al_truthy(xae_eff_arg_shape_p(x)):
            if al_truthy(xae_eff_type_arg_p(x, effset)):
                return True
            else:
                return xae_raise(("Type error: unknown effect " + string_downcase(str(x))))
        else:
            return xae_validate_type_expr(x, smap, tpset, effset, True, None)
    elif al_truthy(xae_tparam_is_eff_p(fp)):
        if al_truthy(is_alias):
            return True
        elif (x is None):
            return xae_raise("Type error: invalid type argument nil")
        elif al_truthy(xae_eff_arg_shape_p(x)):
            if al_truthy(xae_eff_type_arg_p(x, effset)):
                return True
            else:
                return xae_raise(("Type error: unknown effect " + string_downcase(str(x))))
        else:
            return xae_raise(("Type error: type " + tname + " expects an effect argument for " + fp + ", got " + xae_format_sexp(x)))
    else:
        return xae_validate_type_expr(x, smap, tpset, effset, True, None)

# Validates every positional argument of a user-declared parameterized type against its formal parameters.
def xae_validate_targ_list_pos(xs, dparams, is_alias, tname: str, smap, tpset, effset):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_validate_targ_pos(head(xs), (head(dparams) if pairp(dparams) else None), is_alias, tname, smap, tpset, effset)
        return xae_validate_targ_list_pos(tail(xs), (tail(dparams) if pairp(dparams) else None), is_alias, tname, smap, tpset, effset)
    else:
        return xae_raise("Type error: malformed type argument list")

# Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet.
def xae_validate_targ_list_shape(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        if ((head(xs) is None) or
            al_truthy(xae_eff_arg_shape_p(head(xs))) or
            al_truthy(xae_eff_list_shape_p(head(xs)))):
            True
        else:
            xae_validate_type_expr_bangs_in(head(xs), None, None)
        return xae_validate_targ_list_shape(tail(xs))
    else:
        return xae_raise("Type error: malformed type argument list")

# Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
# rejecting reserved names, slashes, concrete capability binders, and duplicates.
def xae_parse_tparams_loop(ps, nstr, seen, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        if (not symbolp(p)):
            return xae_raise(("Type error: invalid type parameter " + str(p) + " in " + nstr))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if al_truthy(xae_t15_kw_sym_p(low)):
                return xae_raise(("Type error: keyword " + low + " is not a type parameter"))
            elif (al_num_eq(al_len(raw), 0) or (string_find(raw, "/", 0) >= 0)):
                return xae_raise(("Type error: invalid type parameter " + raw + " in " + nstr))
            elif al_num_eq(al_at(raw, 0), 33):
                base = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_num_eq(al_len(base), 0) or
                    al_equal(base, "pure") or
                    al_equal(base, "unique") or
                    al_truthy(xae_cap_name_valid_p(base)) or
                    al_truthy(xae_type_fbip_base_p(base))):
                    return xae_raise(("Type error: invalid effect parameter " + raw + " in " + nstr))
                elif (low in seen):
                    return xae_raise(("Type error: duplicate effect parameter " + low + " in " + nstr))
                else:
                    return xae_parse_tparams_loop(tail(ps), nstr, map_put(seen, low, True), cons(low, acc))
            elif al_truthy(xae_known_type_sym_p(p)):
                return xae_raise(("Type error: invalid type parameter " + raw + " in " + nstr))
            elif (low in seen):
                return xae_raise(("Type error: duplicate type parameter " + low + " in " + nstr))
            else:
                return xae_parse_tparams_loop(tail(ps), nstr, map_put(seen, low, True), cons(low, acc))

# Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
# reserved type names, and repeats.
def xae_parse_tcon_traits(ts, nstr: str, low: str, seen, acc):
    if (ts is None):
        return reverse(acc)
    else:
        tr = head(ts)
        if ((not symbolp(tr)) or
            (tr is None) or
            al_eq(tr, True) or
            al_truthy(xae_sym_bang_p(tr)) or
            al_truthy(xae_user_type_name_clash_p(tr))):
            return xae_raise(("Type error: invalid trait constraint on type parameter " + low + " in " + nstr))
        else:
            tlow = string_downcase(str(tr))
            if (tlow in seen):
                return xae_raise(("Type error: duplicate trait constraint " + tlow + " on type parameter " + low + " in " + nstr))
            else:
                return xae_parse_tcon_traits(tail(ts), nstr, low, map_put(seen, tlow, True), cons(tlow, acc))

# Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits).
def xae_parse_tcon_entry(p, nstr: str, seen):
    if ((xae_proper_list_len_loop(p, 0) < 2) or (not symbolp(head(p))) or (head(p) is None)):
        return xae_raise(("Type error: malformed trait constraint in " + nstr))
    else:
        raw = str(head(p))
        low = string_downcase(raw)
        if (al_num_eq(al_len(raw), 0) or
            (string_find(raw, "/", 0) >= 0) or
            al_num_eq(al_at(raw, 0), 33) or
            al_truthy(xae_known_type_sym_p(head(p)))):
            return xae_raise(("Type error: invalid type parameter " + raw + " in " + nstr))
        elif (low in seen):
            return xae_raise(("Type error: duplicate type parameter " + low + " in " + nstr))
        else:
            return (low, xae_parse_tcon_traits(tail(p), nstr, low, {}, None))

# Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
# parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
def xae_parse_fn_tparams_loop(ps, nstr, seen, tpacc, epacc, cacc):
    if (ps is None):
        return (reverse(tpacc), reverse(epacc), reverse(cacc), None)
    else:
        p = head(ps)
        if pairp(p):
            clow, ctraits = xae_parse_tcon_entry(p, nstr, seen)
            return xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, clow, True), cons(clow, tpacc), epacc, cons(cons(clow, ctraits), cacc))
        elif (not symbolp(p)):
            return xae_raise(("Type error: invalid type parameter " + str(p) + " in " + nstr))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if al_equal(low, ":where"):
                wc = xae_t15_parse_where_tail(tail(ps), nstr, seen)
                return (reverse(tpacc), reverse(epacc), reverse(cacc), wc)
            elif al_truthy(xae_t15_kw_sym_p(low)):
                return xae_raise(("Type error: keyword " + low + " is not a type parameter"))
            elif (al_num_eq(al_len(raw), 0) or (string_find(raw, "/", 0) >= 0)):
                return xae_raise(("Type error: invalid type parameter " + raw + " in " + nstr))
            elif al_num_eq(al_at(raw, 0), 33):
                base = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_num_eq(al_len(base), 0) or
                    al_equal(base, "pure") or
                    al_equal(base, "unique") or
                    al_truthy(xae_cap_name_valid_p(base)) or
                    al_truthy(xae_type_fbip_base_p(base))):
                    return xae_raise(("Type error: invalid effect parameter " + raw + " in " + nstr))
                elif (low in seen):
                    return xae_raise(("Type error: duplicate effect parameter " + low + " in " + nstr))
                else:
                    return xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, low, True), tpacc, cons(low, epacc), cacc)
            elif al_truthy(xae_known_type_sym_p(p)):
                return xae_raise(("Type error: invalid type parameter " + raw + " in " + nstr))
            elif (low in seen):
                return xae_raise(("Type error: duplicate type parameter " + low + " in " + nstr))
            else:
                return xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, low, True), cons(low, tpacc), epacc, cacc)

# Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams).
def xae_parse_type_hdr(hdr, errpfx):
    if (symbolp(hdr) and (not (hdr is None))):
        raw = str(hdr)
        _chk = xae_t15_chk_decl_type_name(raw, errpfx)
        return [string_downcase(raw), 0, None]
    elif (pairp(hdr) and
        (xae_proper_list_len_loop(hdr, 0) >= 0) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None))):
        raw = str(head(hdr))
        _chk = xae_t15_chk_decl_type_name(raw, errpfx)
        nstr = string_downcase(raw)
        if (not pairp(tail(hdr))):
            return xae_raise(("Type error: generic " + nstr + " expects at least 1 type parameter"))
        else:
            tps = xae_parse_tparams_loop(tail(hdr), nstr, {}, None)
            return [nstr, xae_proper_list_len_loop(tps, 0), tps]
    else:
        return xae_raise((errpfx + ": expected type name"))

# Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid.
def xae_def_hdr_name(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        return hdr
    elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        return head(hdr)
    else:
        return None

# Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
# #(name-sym tparams tpset eparams effset constraints where-constraints).
def xae_parse_fn_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        return [hdr, None, {}, None, {}, None, None]
    elif pairp(hdr):
        if (xae_proper_list_len_loop(hdr, 0) < 0):
            return xae_raise("Type error: malformed generic function header")
        elif ((not symbolp(head(hdr))) or (head(hdr) is None)):
            return xae_raise("Type error: invalid generic function header")
        elif (not pairp(tail(hdr))):
            return xae_raise(("Type error: generic " + string_downcase(str(head(hdr))) + " expects at least 1 type parameter"))
        else:
            nstr = string_downcase(str(head(hdr)))
            tps, eps, cns, wcons = xae_parse_fn_tparams_loop(tail(hdr), nstr, {}, None, None, None)
            tpset = xae_tparam_set(tps, {})
            cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns)
            return [head(hdr), tps, tpset, eps, xae_tparam_set(eps, {}), cns2, wcons]
    else:
        return xae_raise("defun requires name, params, and body")

