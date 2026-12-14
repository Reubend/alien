# [Alien pure view (python) | 216 fns, 0 structs | 6 effectful]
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

# List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names).
type XaeStrList = list[str]

# List of symbols (builtin names, parameter lists, symbol key lists).
type XaeSymList = list[str]

# Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets).
type XaeStrSet = dict[str, bool]

# String-to-string lookup table (module privacy maps).
type XaeStrMap = dict[str, str]

# String-to-integer lookup table (module type-arity maps, macro gensym ownership maps).
type XaeStrIntMap = dict[str, int]

# Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry).
type XaeSymMap = dict[str, Any]

# Pair of strings (module prefix and local name).
type XaeStrPair = tuple[str, str]

# Lexical environment association list mapping bound symbols to runtime values.
type XaeLenv = list[tuple[str, Any]]

# Token stream or iterative formatter work stack of tagged items (tag-code . payload).
type XaeTaggedList = list[tuple[int, Any]]

# Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk.
type XaeCallable = Callable[[], list[Any]]

# Result pair from high-level try helpers: (ok-bool . value-or-error-msg).
type XaeTryRes = tuple[bool, Any]

# Polymorphic predicate function type used by higher-order list helpers.
type XaePred[A] = Callable[[A], bool]

# Unforgeable marker tagging normal return values inside catch-return envelopes.
def xae_ok_sentinel():
    return None

# Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return.
def xae_ret_sentinel():
    return None

# Unforgeable marker tagging raised runtime errors across catch-return boundaries.
def xae_err_sentinel():
    return None

# Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists.
def xae_mv_sentinel():
    return None

# Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards.
def xae_lam_ret_tag():
    return None

# Unforgeable vector-slot-0 marker identifying interpreted future thunks.
def xae_future_sentinel():
    return None

# Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors.
def xae_raw_struct_tag():
    return None

# Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors.
def xae_nan_map_tag():
    return None

# Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance.
def xae_make_raw_struct(rkind: str, inner: list[Any]) -> list[Any]:
    return [xae_raw_struct_tag, rkind, inner]

# Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors.
def xae_raw_struct_p(v) -> bool:
    return (vecp(v) and (al_bool(al_num_eq(al_len(v), 3)) and al_eq(al_at(v, 0), xae_raw_struct_tag)))

# Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper.
def xae_raw_struct_rkind(v: list[Any]) -> str:
    return al_at(v, 1)

# Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper.
def xae_raw_struct_inner(v: list[Any]) -> list[Any]:
    return al_at(v, 2)

# Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN.
def xae_make_nan_map(base: dict[Any, Any], nans: list[Any]) -> list[Any]:
    return [xae_nan_map_tag, base, nans]

# Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors.
def xae_nan_map_p(v) -> bool:
    return (vecp(v) and (al_bool(al_num_eq(al_len(v), 3)) and al_eq(al_at(v, 0), xae_nan_map_tag)))

# Returns the non-NaN host map inside a wrapped nan-map.
def xae_nan_map_base(v: list[Any]) -> dict[Any, Any]:
    return al_at(v, 1)

# Returns the (key . val) list of NaN-key entries inside a wrapped nan-map.
def xae_nan_map_entries(v: list[Any]) -> list[Any]:
    return al_at(v, 2)

# Recognizes any user map value (native host map or wrapped nan-map).
def xae_mapp(v) -> bool:
    return (True if mapp(v) else xae_nan_map_p(v))

# Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps).
def xae_vecp(v) -> bool:
    return (vecp(v) and al_bool((not al_truthy(xae_nan_map_p(v)))))

# Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps).
def xae_plain_vec_p(v) -> bool:
    return (
        vecp(v) and
        (al_bool((not al_truthy(xae_raw_struct_p(v)))) and al_bool((not al_truthy(xae_nan_map_p(v)))))
    )

# Returns the total entry count of a native host map or wrapped nan-map.
def xae_map_len_val(m) -> int:
    if al_truthy(xae_nan_map_p(m)):
        return al_wrap((al_len(xae_nan_map_base(m)) + al_len(xae_nan_map_entries(m))))
    else:
        return al_len(m)

# Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec.
def xae_vec_unwrap(v: list[Any]) -> list[Any]:
    if al_truthy(xae_raw_struct_p(v)):
        return al_at(v, 2)
    else:
        return v

# Unwinds evaluation to the enclosing evaluator boundary with an error envelope.
def xae_raise(msg: str) -> Any:
    raise ReturnVal(cons(xae_err_sentinel, msg))

# Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
# exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
def xae_raise_nonl(msg: str) -> Any:
    raise ReturnVal(cons(xae_err_sentinel, [sym("nonl"), msg]))

# Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper.
def xae_err_text(m):
    if vecp(m):
        return al_at(m, 1)
    else:
        return m

# Recognizes packed multi-value envelopes produced by (values ...) with 2+ results.
def xae_mvp(v) -> bool:
    return (pairp(v) and al_eq(head(v), xae_mv_sentinel))

# Truncates a multi-value envelope to its primary (first) value for single-value contexts.
def xae_single(v):
    if (pairp(v) and al_eq(head(v), xae_mv_sentinel)):
        return al_list_head_or(tail(v), None)
    else:
        return v

# Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check).
def xae_fix61p(n):
    return fixnump(n)

# Inline single-value extraction macro avoiding function-call overhead on non-pair values.
# macro
def xae_single_m(v):
    return [sym("let"), [[sym("_v#"), v]], [sym("if"), [sym("and"), [sym("pairp"), sym("_v#")], [sym("eq"), [sym("car"), sym("_v#")], sym("xae-mv-sentinel")]], [sym("list-head-or"), [sym("cdr"), sym("_v#")], None], sym("_v#")]]

# Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression.
# macro
def xae_depth_limit_m(d, genv):
    return [sym("and"), [sym("fx>="), d, 2500], [sym("or"), [sym("fx>="), d, 12000], [sym("at"), genv, 4]]]

# Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range.
def xae_to_fix61(n):
    if al_truthy(xae_fix61p(n)):
        return n
    else:
        m = (n % 2305843009213693952)
        if (m >= 1152921504606846976):
            return (m - 2305843009213693952)
        else:
            return m

# Interpreted closures and builtins are represented as native 0-arg pure closures
# returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
# all behave with 100% exact parity without tag collisions or escaping effects.
# True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
# local
def xae_expr_no_tc_p(e) -> bool:
    if (not pairp(e)):
        return True
    elif (not symbolp(head(e))):
        return None
    else:
        __xar_case_k = head(e)
        if al_equal(__xar_case_k, sym("+")) or al_equal(__xar_case_k, sym("-")) or al_equal(__xar_case_k, sym("*")) or al_equal(__xar_case_k, sym("=")) or al_equal(__xar_case_k, sym("<")) or al_equal(__xar_case_k, sym(">")) or al_equal(__xar_case_k, sym("<=")) or al_equal(__xar_case_k, sym(">=")) or al_equal(__xar_case_k, sym("fx+")) or al_equal(__xar_case_k, sym("fx-")) or al_equal(__xar_case_k, sym("fx*")) or al_equal(__xar_case_k, sym("fx=")) or al_equal(__xar_case_k, sym("fx<")) or al_equal(__xar_case_k, sym("fx>")) or al_equal(__xar_case_k, sym("fx<=")) or al_equal(__xar_case_k, sym("fx>=")) or al_equal(__xar_case_k, sym("f64+")) or al_equal(__xar_case_k, sym("f64-")) or al_equal(__xar_case_k, sym("cons")) or al_equal(__xar_case_k, sym("car")) or al_equal(__xar_case_k, sym("cdr")) or al_equal(__xar_case_k, sym("cadr")) or al_equal(__xar_case_k, sym("cddr")) or al_equal(__xar_case_k, sym("list")) or al_equal(__xar_case_k, sym("null")) or al_equal(__xar_case_k, sym("not")) or al_equal(__xar_case_k, sym("eq")) or al_equal(__xar_case_k, sym("equal")) or al_equal(__xar_case_k, sym("numberp")) or al_equal(__xar_case_k, sym("symbolp")) or al_equal(__xar_case_k, sym("pairp")) or al_equal(__xar_case_k, sym("stringp")) or al_equal(__xar_case_k, sym("quote")):
            return True
        elif al_equal(__xar_case_k, sym("if")):
            return (
                (
                    (
                        (
                            True
                            if (tail(tail(tail(e))) is None)
                            else (
                                (xae_expr_no_tc_p(head(tail(tail(tail(e))))) if (tail(tail(tail(tail(e)))) is None) else None)
                                if pairp(tail(tail(tail(e))))
                                else None
                            )
                        )
                        if al_truthy(xae_expr_no_tc_p(head(tail(tail(e)))))
                        else None
                    )
                    if pairp(tail(tail(e)))
                    else None
                )
                if pairp(tail(e))
                else None
            )
        else:
            return None

# True when the last expression of implicit progn `body` cannot tail-call a user closure.
# local
def xae_body_no_tc_p(body) -> bool:
    if (not pairp(body)):
        return True
    elif (tail(body) is None):
        return xae_expr_no_tc_p(head(body))
    else:
        return xae_body_no_tc_p(tail(body))

# Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
# bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
def xae_clo_flags(reqs, ens, decs, ptypes, rt, rest_idx: int) -> int:
    f0 = (1 if ((not (reqs is None)) or (not (ens is None)) or (not (decs is None))) else 0)
    f1 = ((f0 | 2) if (not (ptypes is None)) else f0)
    has_rt = (
        al_bool((not (rt is None))) and
        (
            al_equal(rt, "any") or
            (al_equal(rt, "bool") or al_bool((not al_truthy(xae_pt_trivial_p(rt)))))
        )
    )
    f2 = ((f1 | 4) if al_truthy(has_rt) else f1)
    f3 = ((f2 | 16) if (rest_idx >= 0) else f2)
    if (((not (ptypes is None)) or al_truthy(has_rt)) and
        (al_truthy(xae_t21_sig_has_lin_p(ptypes, rt)) or
            al_truthy(xae_t12_any_lenvar_p(ptypes)) or
            al_truthy(xae_t12_lenvar_pt_p(rt)))):
        return (f3 | 64)
    else:
        return f3

# Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch.
# local
def xae_any_hot_bi_p(xs) -> bool:
    if pairp(xs):
        if (symbolp(head(xs)) and al_truthy(xae_hot_bi_p(head(xs)))):
            return True
        else:
            return xae_any_hot_bi_p(tail(xs))
    elif symbolp(xs):
        return xae_hot_bi_p(xs)
    else:
        return None

# Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin.
# local
def xae_lenv_has_hot_bi_p(nlenv, stop) -> bool:
    if ((nlenv is None) or al_eq(nlenv, stop)):
        return None
    elif (symbolp(head(head(nlenv))) and al_truthy(xae_hot_bi_p(head(head(nlenv))))):
        return True
    else:
        return xae_lenv_has_hot_bi_p(tail(nlenv), stop)

# Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly.
# local
def xae_genv_mark_hot_if(sym_2: str, genv: list[Any]) -> list[Any]:
    if (al_num_eq(xae_genv_hot_redef(genv), 0) and al_truthy(xae_hot_bi_p(sym_2))):
        return map_put(genv, 16, 1)
    else:
        return genv

# Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
# whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
def xae_make_clo_trc(params, body, lenv: XaeLenv, genv: list[Any], name, reqs, ens, decs, ptypes, rt, rest_idx: int, caps) -> XaeCallable:
    f0 = xae_clo_flags(reqs, ens, decs, ptypes, rt, rest_idx)
    f1 = (
        (f0 | 32)
        if (al_truthy(xae_any_hot_bi_p(params)) or al_truthy(xae_lenv_has_hot_bi_p(lenv, None)))
        else f0
    )
    f2 = ((f1 | 128) if ((not al_num_eq((f1 & 4), 0)) and al_truthy(xae_body_no_tc_p(body))) else f1)
    desc = [sym("xae-clo"), params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, f2, rest_idx, caps]
    return (lambda : desc)

# Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers).
def xae_make_clo_tr(params, body, lenv: XaeLenv, genv: list[Any], name, reqs, ens, decs, ptypes, rt, rest_idx: int) -> XaeCallable:
    return xae_make_clo_trc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, rest_idx, -1)

# Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards.
def xae_make_clo_t(params, body, lenv: XaeLenv, genv: list[Any], name, reqs, ens, decs, ptypes, rt) -> XaeCallable:
    return xae_make_clo_tr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, -1)

# Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
# code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
# keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
def xae_make_lam_clo(params, body, lenv: XaeLenv, genv: list[Any], ptypes, rt, rest_idx: int) -> XaeCallable:
    f0 = xae_clo_flags(None, None, None, ptypes, rt, rest_idx)
    f1 = (f0 if (ptypes is None) else (f0 | 8))
    f2 = (
        (f1 | 32)
        if (al_truthy(xae_any_hot_bi_p(params)) or al_truthy(xae_lenv_has_hot_bi_p(lenv, None)))
        else f1
    )
    desc = [
        sym("xae-clo"),
        params,
        body,
        lenv,
        genv,
        "<lambda>",
        None,
        None,
        None,
        ptypes,
        rt,
        f2,
        rest_idx,
        -1
    ]
    return (lambda : desc)

# Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards).
def xae_make_clo_cd(params, body, lenv: XaeLenv, genv: list[Any], name, reqs, ens, decs) -> XaeCallable:
    return xae_make_clo_t(params, body, lenv, genv, name, reqs, ens, decs, None, None)

# Builds an interpreted closure with requires/ensures contracts and no decreases or type guards.
def xae_make_clo_c(params, body, lenv: XaeLenv, genv: list[Any], name, reqs, ens) -> XaeCallable:
    return xae_make_clo_cd(params, body, lenv, genv, name, reqs, ens, None)

# Builds a plain interpreted closure with no contracts or runtime type annotations.
def xae_make_clo(params, body, lenv: XaeLenv, genv: list[Any], name) -> XaeCallable:
    return xae_make_clo_c(params, body, lenv, genv, name, None, None)

# Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity.
def xae_make_builtin(bname: str) -> XaeCallable:
    desc = [sym("xae-builtin"), bname]
    return (lambda : desc)

# Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
# `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
def xae_make_raw_ctor(params, tag: str, rkind: str, ptypes, genv: list[Any], name, reqs) -> XaeCallable:
    desc = [sym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs]
    return (lambda : desc)

# Wraps a thunk closure and memoization id in a future descriptor closure.
def xae_make_future_id(fid: int, val) -> XaeCallable:
    desc = [xae_future_sentinel, val, fid]
    return (lambda : desc)

# Wraps a restored or uncached thunk in a future descriptor closure with id -1.
def xae_make_future(val) -> XaeCallable:
    return xae_make_future_id(-1, val)

# Recognizes interpreted future objects without misclassifying ordinary closures.
def xae_futurep(v) -> bool:
    return (
        (
            lambda desc:
                (vecp(desc) and (al_bool((al_len(desc) >= 2)) and al_eq(al_at(desc, 0), xae_future_sentinel)))
        )(v())
        if al_truthy(functionp(v))
        else None
    )

# genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
# pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
# Reads the global symbol-to-value binding map from evaluator state.
# local
def xae_genv_bindings(genv: list[Any]) -> XaeSymMap:
    return al_at(genv, 0)

# Reads the local distributed-actor node descriptor from evaluator state.
def xae_genv_node(genv: list[Any]):
    return al_at(genv, 1)

# Reads the map of connected remote actor peer nodes from evaluator state.
def xae_genv_peers(genv: list[Any]) -> dict[Any, Any]:
    return al_at(genv, 2)

# Reads the set of child actor pids that reported internal crash tags.
def xae_genv_crashed(genv: list[Any]) -> dict[Any, Any]:
    return al_at(genv, 3)

# Returns whether this evaluator instance runs inside a spawned child actor thread.
def xae_genv_is_child(genv: list[Any]) -> bool:
    return al_at(genv, 4)

# Reads the struct/ADT descriptor and type-declaration registry from evaluator state.
def xae_genv_structs(genv: list[Any]) -> XaeSymMap:
    return al_at(genv, 5)

# Reads the selective-receive mailbox stash of unmatched actor messages.
def xae_genv_stash(genv: list[Any]) -> list[Any]:
    return al_at(genv, 6)

# Reads the unique environment identity used to detect cross-environment closure calls.
def xae_genv_id(genv: list[Any]):
    return al_at(genv, 7)

# Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden.
def xae_genv_pure_p(genv: list[Any]) -> bool:
    gid = xae_genv_id(genv)
    return (pairp(gid) and al_eq(head(gid), sym("pure-env")))

# Reads the current non-tail evaluation nesting depth for recursion-limit enforcement.
# local
def xae_genv_depth(genv: list[Any]) -> int:
    return al_at(genv, 8)

# Reads whether --check-contracts runtime contract checking is enabled.
def xae_genv_ctr(genv: list[Any]) -> bool:
    return al_at(genv, 9)

# Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls.
def xae_genv_chk(genv: list[Any]):
    return al_at(genv, 10)

# Reads the (next-id . results-map) future memoization cache from evaluator state.
def xae_genv_fcache(genv: list[Any]):
    return al_at(genv, 11)

# 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body)
def xae_genv_barrier(genv: list[Any]) -> bool:
    return al_at(genv, 12)

# Reads the current xa-try nesting depth from evaluator state (0 outside xa-try).
def xae_genv_try_depth(genv: list[Any]) -> int:
    return al_at(genv, 13)

# Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable).
def xae_genv_nest_try(genv: list[Any]) -> int:
    return al_at(genv, 14)

# Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity).
def xae_genv_arena_depth(genv: list[Any]) -> int:
    return al_at(genv, 15)

# Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths.
# local
def xae_genv_hot_redef(genv: list[Any]) -> int:
    return al_at(genv, 16)

# Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations.
# local
def xae_genv_plain_maps_p(genv: list[Any]) -> bool:
    return al_eq(al_at(genv, 17), sym("plain-maps"))

# Returns updated evaluator state with a replaced global binding map.
def xae_genv_with_bindings(genv: list[Any], nb: XaeSymMap) -> list[Any]:
    return map_put(genv, 0, nb)

# Returns updated evaluator state with a replaced local distributed node descriptor.
def xae_genv_with_node(genv: list[Any], nn) -> list[Any]:
    return map_put(genv, 1, nn)

# Returns updated evaluator state with a replaced remote actor peer table.
def xae_genv_with_peers(genv: list[Any], np: dict[Any, Any]) -> list[Any]:
    return map_put(genv, 2, np)

# Returns updated evaluator state with a replaced crashed-child pid set.
def xae_genv_with_crashed(genv: list[Any], nc: dict[Any, Any]) -> list[Any]:
    return map_put(genv, 3, nc)

# Returns updated evaluator state with a replaced struct/ADT metadata registry.
def xae_genv_with_structs(genv: list[Any], ns: XaeSymMap) -> list[Any]:
    return map_put(genv, 5, ns)

# Returns updated evaluator state with a replaced selective-receive message stash.
def xae_genv_with_stash(genv: list[Any], nst: list[Any]) -> list[Any]:
    return map_put(genv, 6, nst)

# Returns updated evaluator state with a replaced non-tail recursion depth counter.
def xae_genv_with_depth(genv: list[Any], nd: int) -> list[Any]:
    return map_put(genv, 8, nd)

# Returns updated evaluator state with contract-checking mode toggled.
def xae_genv_with_ctr(genv: list[Any], nc: bool) -> list[Any]:
    return map_put(genv, 9, nc)

# Returns updated evaluator state with a replaced pending typed-return check frame.
def xae_genv_with_chk(genv: list[Any], nck) -> list[Any]:
    return map_put(genv, 10, nck)

# Returns updated evaluator state with a replaced future memoization cache.
def xae_genv_with_fcache(genv: list[Any], nfc) -> list[Any]:
    return map_put(genv, 11, nfc)

# Returns updated evaluator state with the parallel-task catch-return barrier flag updated.
def xae_genv_with_barrier(genv: list[Any], nb: bool) -> list[Any]:
    return map_put(genv, 12, nb)

# Returns updated evaluator state with a replaced xa-try nesting depth.
def xae_genv_with_try_depth(genv: list[Any], td: int) -> list[Any]:
    return map_put(genv, 13, td)

# Returns updated evaluator state with a replaced native xa-try nestability cache flag.
def xae_genv_with_nest_try(genv: list[Any], nt: int) -> list[Any]:
    return map_put(genv, 14, nt)

# Returns updated evaluator state with the active with-arena nesting depth updated.
def xae_genv_with_arena_depth(genv: list[Any], nad: int) -> list[Any]:
    return map_put(genv, 15, nad)

# Reads the running function's capability context (slot 18) without `vec-get-or` overhead.
def xae_genv_caps(genv: list[Any]) -> int:
    if (al_len(genv) > 18):
        return al_at(genv, 18)
    else:
        return 767

# Returns updated evaluator state with a replaced capability context.
def xae_genv_with_caps(genv: list[Any], c: int) -> list[Any]:
    return map_put(genv, 18, c)

# Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames).
def xae_lenv_find[K, V](sym_2: K, lenv: list[tuple[K, V]]) -> Any:
    if (lenv is None):
        return None
    else:
        e0 = head(lenv)
        r1 = tail(lenv)
        if al_eq(head(e0), sym_2):
            return e0
        elif (r1 is None):
            return None
        else:
            e1 = head(r1)
            r2 = tail(r1)
            if al_eq(head(e1), sym_2):
                return e1
            elif (r2 is None):
                return None
            else:
                e2 = head(r2)
                r3 = tail(r2)
                if al_eq(head(e2), sym_2):
                    return e2
                elif (r3 is None):
                    return None
                else:
                    e3 = head(r3)
                    if al_eq(head(e3), sym_2):
                        return e3
                    else:
                        return xae_lenv_find(sym_2, tail(r3))

# Private missing-binding marker keeps bound nil distinct from an absent global.
def xae_unbound_sentinel():
    return None

# Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
# impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
# internal dispatcher binding must not make a first-class trait method work here but not when compiled.
# local
def xae_chk_not_trait_value(sym_2: str, v):
    if al_eq(al_at(v(), 0), sym("xae-trait-disp")):
        return xae_raise(("Unbound variable: " + str(sym_2)))
    else:
        return v

# Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
# `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
# local
def xae_env_lookup(sym_2: str, lenv: XaeLenv, genv: list[Any]):
    ent = xae_lenv_find(sym_2, lenv)
    if al_truthy(ent):
        return tail(ent)
    else:
        v = al_map_get_or(xae_genv_bindings(genv), sym_2, xae_unbound_sentinel)
        if (not al_eq(v, xae_unbound_sentinel)):
            return v
        elif al_eq(sym_2, True):
            return True
        elif al_eq(sym_2, sym("nil")):
            return None
        else:
            spec = xae_xat_spec_lookup(sym_2, genv)
            if (spec is None):
                return xae_raise(("Unbound symbol: " + str(sym_2)))
            else:
                return spec

# Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d.
def xae_hot_bi_p(sym_2: str) -> bool:
    __xar_case_k = sym_2
    if al_equal(__xar_case_k, sym("=")) or al_equal(__xar_case_k, sym("-")) or al_equal(__xar_case_k, sym("+")) or al_equal(__xar_case_k, sym("*")) or al_equal(__xar_case_k, sym("mod")) or al_equal(__xar_case_k, sym("<")) or al_equal(__xar_case_k, sym(">")) or al_equal(__xar_case_k, sym("<=")) or al_equal(__xar_case_k, sym(">=")) or al_equal(__xar_case_k, sym("cons")) or al_equal(__xar_case_k, sym("car")) or al_equal(__xar_case_k, sym("cdr")) or al_equal(__xar_case_k, sym("cadr")) or al_equal(__xar_case_k, sym("cddr")) or al_equal(__xar_case_k, sym("nth")) or al_equal(__xar_case_k, sym("list")) or al_equal(__xar_case_k, sym("apply")) or al_equal(__xar_case_k, sym("funcall")) or al_equal(__xar_case_k, sym("null")) or al_equal(__xar_case_k, sym("not")) or al_equal(__xar_case_k, sym("eq")) or al_equal(__xar_case_k, sym("equal")) or al_equal(__xar_case_k, sym("numberp")) or al_equal(__xar_case_k, sym("symbolp")) or al_equal(__xar_case_k, sym("pairp")) or al_equal(__xar_case_k, sym("stringp")) or al_equal(__xar_case_k, sym("map-get")) or al_equal(__xar_case_k, sym("get")) or al_equal(__xar_case_k, sym("map-put")) or al_equal(__xar_case_k, sym("fx+")) or al_equal(__xar_case_k, sym("fx-")) or al_equal(__xar_case_k, sym("fx*")) or al_equal(__xar_case_k, sym("fx=")) or al_equal(__xar_case_k, sym("fx<")) or al_equal(__xar_case_k, sym("fx>")) or al_equal(__xar_case_k, sym("fx<=")) or al_equal(__xar_case_k, sym("fx>=")) or al_equal(__xar_case_k, sym("f64+")) or al_equal(__xar_case_k, sym("f64-")) or al_equal(__xar_case_k, sym("byte")):
        return True
    else:
        return None

# Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed.
def xae_env_define_global(sym_2: str, val, genv: list[Any]) -> list[Any]:
    g1 = xae_genv_with_bindings(genv, map_put(xae_genv_bindings(genv), sym_2, val))
    if (al_num_eq(xae_genv_hot_redef(g1), 0) and al_truthy(xae_hot_bi_p(sym_2))):
        return map_put(g1, 16, 1)
    else:
        return g1

# Tests whether every element of a proper list satisfies a predicate (tail-recursive).
def xae_list_all_p[A](pred: XaePred[A], xs: list[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xae_list_all_p(pred, tail(xs))
    else:
        return None

# Tests whether any element of a proper list satisfies a predicate (tail-recursive).
def xae_list_any_p[A](pred: XaePred[A], xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xae_list_any_p(pred, tail(xs))

# Maps a function over a proper list using an accumulator (tail-recursive).
def xae_list_map_acc[A, B](f: Callable[[A], B], xs: list[A], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xae_list_map_acc(f, tail(xs), cons(f(head(xs)), acc))

# Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails.
def xae_proper_list_len_loop(xs, acc: int) -> int:
    if (xs is None):
        return acc
    elif pairp(xs):
        return xae_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Verifies a value is a proper list and returns its length, raising a formatted error otherwise.
def xae_check_proper_list(xs, who: str) -> int:
    n = xae_proper_list_len_loop(xs, 0)
    if (n < 0):
        return xae_raise((who + ": expected proper list, got " + xae_format_sexp(xs)))
    else:
        return n

# Maps a runtime value to the compiler-parity type name used in error diagnostics.
def xae_type_name(v) -> str:
    if (v is None):
        return "nil"
    elif numberp(v):
        return "integer"
    elif pairp(v):
        return "pair"
    elif stringp(v):
        return "string"
    elif symbolp(v):
        return "symbol"
    elif al_truthy(xae_futurep(v)):
        return "object"
    elif al_truthy(functionp(v)):
        return "function"
    elif f64p(v):
        return "f64"
    elif al_truthy(xae_nan_map_p(v)):
        return "map"
    elif al_truthy(xae_raw_struct_p(v)):
        return "struct"
    elif vecp(v):
        return "vec"
    elif mapp(v):
        return "map"
    elif al_truthy(slicep(v)):
        return "slice"
    elif al_truthy(pidp(v)):
        return "pid"
    elif isinstance(v, list):
        return "i64-vec"
    elif isinstance(v, list):
        return "f64-vec"
    elif isinstance(v, list):
        return "f32-vec"
    elif isinstance(v, list):
        return "i32-vec"
    elif isinstance(v, list):
        return "u8-vec"
    elif al_truthy(strbufp(v)):
        return "strbuf"
    else:
        return "object"

# Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages.
def xae_arity_display_name(fn_name) -> str:
    if ((fn_name is None) or
        al_equal(fn_name, "") or
        al_equal(fn_name, "<lambda>") or
        al_equal(fn_name, "<future>")):
        return "function"
    else:
        return fn_name

# Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format.
def xae_raise_arity(fn_name, expected: int, got: int) -> Any:
    return xae_raise(("Arity mismatch: " + xae_arity_display_name(fn_name) + " expects " + str(expected) + (" argument, got " if al_num_eq(expected, 1) else " arguments, got ") + str(got)))

# Raises a minimum-arity mismatch error for variadic callables like funcall and apply.
def xae_raise_arity_min(fn_name, min_n: int, got: int) -> Any:
    return xae_raise(("Arity mismatch: " + xae_arity_display_name(fn_name) + " expects at least " + str(min_n) + (" argument, got " if al_num_eq(min_n, 1) else " arguments, got ") + str(got)))

# Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail.
def xae_len_gt_p(xs, lim: int) -> bool:
    if (lim <= 0):
        return pairp(xs)
    elif pairp(xs):
        return xae_len_gt_p(tail(xs), al_wrap((lim - 1)))
    else:
        return None

# Enforces zero-argument arity for nullary builtins.
def xae_arity0(args, name):
    if (args is None):
        return None
    else:
        return xae_raise_arity("function", 0, xae_proper_list_len_loop(args, 0))

# Enforces unary arity and extracts the single argument for 1-arg builtins.
def xae_arity1(args, name):
    if (pairp(args) and (tail(args) is None)):
        return head(args)
    else:
        return xae_raise_arity("function", 1, xae_proper_list_len_loop(args, 0))

# Enforces binary arity for 2-arg builtins.
def xae_arity2(args, name):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        return args
    else:
        return xae_raise_arity("function", 2, xae_proper_list_len_loop(args, 0))

# Enforces ternary arity for 3-arg builtins.
def xae_arity3(args, name):
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (tail(tail(tail(args))) is None)):
        return args
    else:
        return xae_raise_arity("function", 3, xae_proper_list_len_loop(args, 0))

# Enforces 4-argument arity for 4-arg builtins.
def xae_arity4(args, name):
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        pairp(tail(tail(tail(args)))) and
        (tail(tail(tail(tail(args)))) is None)):
        return args
    else:
        return xae_raise_arity("function", 4, xae_proper_list_len_loop(args, 0))

# Validates that a builtin argument is an integer (fixnum or BigInt).
def xae_expect_int(v, name):
    if numberp(v):
        return v
    else:
        return xae_raise("Expected integer")

# Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity.
def xae_expect_idx(v, name):
    if (numberp(v) and al_truthy(xae_fix61p(v))):
        return v
    else:
        return xae_raise("Expected integer")

# Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds.
def xae_expect_cidx(v, name):
    if (numberp(v) and al_truthy(xae_fix61p(v))):
        return v
    else:
        return xae_raise("Index out of bounds")

# Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error.
def xae_expect_i64(v, name):
    if al_truthy(xae_fix64p(v)):
        return v
    elif numberp(v):
        return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
    else:
        return xae_raise(("Type error: expected i64, got " + xae_type_name(v)))

# Validates that a builtin argument is a string.
def xae_expect_str(v, name):
    if stringp(v):
        return v
    else:
        return xae_raise("Expected string")

# Validates that an argument is a vector, matching compiled runtime error messages per caller builtin.
def xae_expect_vec(v, name):
    if al_truthy(xae_vecp(v)):
        return v
    elif (al_equal(name, "vec-ref") or al_equal(name, "vec-set")):
        return xae_raise((name + " expects vec, got " + xae_type_name(v)))
    elif al_equal(name, "vec-len"):
        return xae_raise("Index out of bounds")
    elif al_equal(name, "pmap-vec"):
        return xae_raise("Runtime type error")
    else:
        return xae_raise("Expected vector")

# Validates that a builtin argument is a map.
def xae_expect_map(v, name):
    if al_truthy(xae_mapp(v)):
        return v
    else:
        return xae_raise("Expected map")

# Validates that a builtin argument is an actor pid.
def xae_expect_pid(v, name):
    if al_truthy(pidp(v)):
        return v
    else:
        return xae_raise("Expected pid")

# Validates that a builtin argument is a byte slice.
def xae_expect_slice(v, name):
    if al_truthy(slicep(v)):
        return v
    else:
        return xae_raise("Expected slice")

# Validates that an argument is numeric (f64 or integer) with caller-specific type error parity.
def xae_expect_f64num(v, name):
    if (f64p(v) or numberp(v)):
        return v
    elif (al_equal(name, "f64-vec-from-list") or al_equal(name, "f64-vec-set")):
        return xae_raise(("expected an f64 value, got " + xae_type_name(v)))
    else:
        return xae_raise("Expected integer")

# Validates that a proper list contains only strings.
def xae_check_str_list(xs, who):
    if (xs is None):
        return True
    elif pairp(xs):
        xae_expect_str(head(xs), who)
        return xae_check_str_list(tail(xs), who)
    else:
        return xae_raise((who + " expects proper list of strings"))

# Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics.
def xae_check_str_list_long(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        if stringp(head(xs)):
            return xae_check_str_list_long(tail(xs))
        else:
            return xae_raise(("string-append expects strings, got " + xae_type_name(head(xs))))
    else:
        return xae_raise("Expected string")

# Validates that a proper list contains only symbols (used by export and macro forms).
def xae_check_sym_list(xs, who):
    if (xs is None):
        return True
    elif pairp(xs):
        if symbolp(head(xs)):
            return xae_check_sym_list(tail(xs), who)
        else:
            return xae_raise((who + " expects symbol, got " + xae_format_sexp(head(xs))))
    else:
        return xae_raise((who + " expects proper list of symbols"))

# Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes.
def xae_esc_char(cc: int, ch: str) -> str:
    __xar_case_k = cc
    if al_equal(__xar_case_k, 92):
        return "\\\\"
    elif al_equal(__xar_case_k, 34):
        return "\\\""
    elif al_equal(__xar_case_k, 10):
        return "\\n"
    elif al_equal(__xar_case_k, 9):
        return "\\t"
    elif al_equal(__xar_case_k, 13):
        return "\\r"
    else:
        return ch

# Tail-recursively scans string bytes and wraps the escaped text in double quotes.
def xae_esc_loop(s: str, idx: int, lim: int, acc: XaeStrList) -> str:
    if (idx >= lim):
        return bytes_concat(reverse(cons("\"", acc)))
    else:
        cc = al_at(s, idx)
        rep = (
            xae_esc_char(cc, "")
            if (al_num_eq(cc, 92) or
                al_num_eq(cc, 34) or
                al_num_eq(cc, 10) or
                al_num_eq(cc, 9) or
                al_num_eq(cc, 13))
            else string_ref(s, idx)
        )
        return xae_esc_loop(s, al_wrap((idx + 1)), lim, cons(rep, acc))

# Formats a string as a double-quoted Lisp literal with standard backslash escapes.
def xae_escape_str(s: str) -> str:
    return xae_esc_loop(s, 0, al_len(s), ["\""])

# Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax.
def xae_is_quote_form(v) -> bool:
    return (
        pairp(v) and
        (al_eq(head(v), sym("quote")) and (pairp(tail(v)) and al_bool((tail(tail(v)) is None))))
    )

# Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr).
def xae_collect_list(cur, acc: list[Any]) -> tuple[list[Any], Any]:
    if pairp(cur):
        return xae_collect_list(tail(cur), cons(head(cur), acc))
    else:
        return cons(acc, cur)

# Pushes reversed list elements separated by spaces onto the iterative formatter work stack.
def xae_push_rev_elems(relems: list[Any], stk: XaeTaggedList) -> XaeTaggedList:
    if (relems is None):
        return stk
    else:
        s1 = cons(cons(1, head(relems)), stk)
        nxt = tail(relems)
        if (nxt is None):
            return s1
        else:
            return xae_push_rev_elems(nxt, cons(cons(0, " "), s1))

# Pushes vector elements in index order separated by spaces onto the iterative formatter stack.
def xae_push_vec_elems(v: list[Any], idx: int, stk: XaeTaggedList) -> XaeTaggedList:
    if (idx < 0):
        return stk
    else:
        s1 = cons(cons(1, al_at(v, idx)), stk)
        if al_num_eq(idx, 0):
            return s1
        else:
            return xae_push_vec_elems(v, al_wrap((idx - 1)), cons(cons(0, " "), s1))

# Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>.
def xae_fmt_loop(stk: XaeTaggedList, out: XaeStrList) -> str:
    if (stk is None):
        return bytes_concat(reverse(out))
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        item = tail(top)
        if al_num_eq(tag, 0):
            return xae_fmt_loop(rem, cons(item, out))
        elif (item is None):
            return xae_fmt_loop(rem, cons("nil", out))
        elif symbolp(item):
            return xae_fmt_loop(rem, cons(xa_std_sym_repr(str(item)), out))
        elif numberp(item):
            return xae_fmt_loop(rem, cons(str(item), out))
        elif stringp(item):
            return xae_fmt_loop(rem, cons(xae_escape_str(item), out))
        elif al_truthy(xae_nan_map_p(item)):
            return xae_fmt_loop(rem, cons(("#<map:" + str(xae_map_len_val(item)) + ">"), out))
        elif al_truthy(xae_raw_struct_p(item)):
            iv = xae_raw_struct_inner(item)
            n = al_len(iv)
            s1 = cons(cons(0, ")"), rem)
            s2 = xae_push_vec_elems(iv, al_wrap((n - 1)), s1)
            return xae_fmt_loop(s2, cons("#(", out))
        elif vecp(item):
            n = al_len(item)
            s1 = cons(cons(0, ")"), rem)
            s2 = xae_push_vec_elems(item, al_wrap((n - 1)), s1)
            return xae_fmt_loop(s2, cons("#(", out))
        elif mapp(item):
            return xae_fmt_loop(rem, cons(("#<map:" + str(al_len(item)) + ">"), out))
        elif al_truthy(pidp(item)):
            return xae_fmt_loop(rem, cons(format_sexp(item), out))
        elif f64p(item):
            return xae_fmt_loop(rem, cons(str(item), out))
        elif (isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list)):
            return xae_fmt_loop(rem, cons(format_sexp(item), out))
        elif al_truthy(slicep(item)):
            return xae_fmt_loop(rem, cons(xae_escape_str(str(item)), out))
        elif al_truthy(functionp(item)):
            return xae_fmt_loop(rem, cons(("#<future>" if al_truthy(xae_futurep(item)) else "#<fn>"), out))
        elif pairp(item):
            if al_truthy(xae_is_quote_form(item)):
                return xae_fmt_loop(cons(cons(1, head(tail(item))), rem), cons("'", out))
            else:
                col = xae_collect_list(item, None)
                relems = head(col)
                tail_2 = tail(col)
                s1 = cons(cons(0, ")"), rem)
                s2 = (s1 if (tail_2 is None) else cons(cons(0, " . "), cons(cons(1, tail_2), s1)))
                s3 = xae_push_rev_elems(relems, s2)
                return xae_fmt_loop(s3, cons("(", out))
        else:
            return xae_fmt_loop(rem, cons("#<obj>", out))

# Formats any Alien runtime value into its canonical S-expression string representation.
def xae_format_sexp(val) -> str:
    return xae_fmt_loop([cons(1, val)], None)

# Tail-recursively builds an indentation string using 8-space chunks to minimize consing.
def xae_spaces_loop(n: int, acc: XaeStrList) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    elif (n >= 8):
        return xae_spaces_loop(al_wrap((n - 8)), cons("        ", acc))
    else:
        return xae_spaces_loop(al_wrap((n - 1)), cons(" ", acc))

# Returns a string of n ASCII spaces for pretty-printer indentation.
def xae_spaces(n: int) -> str:
    return xae_spaces_loop(n, None)

# Formats a list of values with xae-format-sexp joined by a fixed separator string.
def xae_fmt_list_sep(xs: list[Any], sep: str, acc: XaeStrList) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        s = xae_format_sexp(head(xs))
        nxt = tail(xs)
        if (nxt is None):
            return bytes_concat(reverse(cons(s, acc)))
        else:
            return xae_fmt_list_sep(nxt, sep, cons(sep, cons(s, acc)))

# Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad.
def xae_fmt_pretty_items(xs: list[Any], ind: int, pad: str, acc: XaeStrList) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        s = (pad + xae_format_pretty(head(xs), ind))
        return xae_fmt_pretty_items(tail(xs), ind, pad, cons(s, acc))

# 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program.
def xae_format_pretty(val, ind: int) -> str:
    if (pairp(val) and
        (al_eq(head(val), sym("defun")) or
            al_eq(head(val), sym("defun-local")) or
            al_eq(head(val), sym("def")) or
            al_eq(head(val), sym("def-")))):
        n = xae_proper_list_len_loop(val, 0)
        if (n >= 4):
            kw = str(head(val))
            nm = xae_format_sexp(nth(1, val))
            ps = nth(2, val)
            pstr = xae_format_sexp(ps)
            body = tail(tail(tail(val)))
            hdr = ("(" + kw + " " + nm + " " + pstr)
            flat = (hdr + " " + xae_fmt_list_sep(body, " ", None) + ")")
            if (al_wrap((al_len(flat) + ind)) <= 88):
                return flat
            else:
                nind = al_wrap((ind + 2))
                pad = ("\n" + xae_spaces(nind))
                return (hdr + xae_fmt_pretty_items(body, nind, pad, None) + ")")
        else:
            return xae_format_sexp(val)
    else:
        flat = xae_format_sexp(val)
        if ((al_wrap((al_len(flat) + ind)) <= 88) or (not pairp(val))):
            return flat
        else:
            n = xae_proper_list_len_loop(val, 0)
            if (n < 0):
                return flat
            else:
                hd = head(val)
                nind = al_wrap((ind + 2))
                pad = ("\n" + xae_spaces(nind))
                if ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and (n >= 3) and pairp(nth(1, val))):
                    kw = str(hd)
                    bnds = nth(1, val)
                    bindind = al_wrap((ind + (6 if al_eq(hd, sym("let")) else 10)))
                    bpad = ("\n" + xae_spaces(bindind))
                    first_b = xae_format_pretty(head(bnds), bindind)
                    rest_b = xae_fmt_pretty_items(tail(bnds), bindind, bpad, None)
                    body = tail(tail(val))
                    return ("(" + kw + " (" + first_b + rest_b + ")" + xae_fmt_pretty_items(body, nind, pad, None) + ")")
                elif (al_eq(hd, sym("if")) and (al_num_eq(n, 3) or al_num_eq(n, 4))):
                    tst = xae_format_pretty(nth(1, val), al_wrap((ind + 4)))
                    thn = xae_format_pretty(nth(2, val), nind)
                    if al_num_eq(n, 4):
                        return ("(if " + tst + pad + thn + pad + xae_format_pretty(nth(3, val), nind) + ")")
                    else:
                        return ("(if " + tst + pad + thn + ")")
                elif (al_eq(hd, sym("progn")) and (n >= 2)):
                    return ("(progn" + xae_fmt_pretty_items(tail(val), nind, pad, None) + ")")
                else:
                    return flat

# Formats top-level forms separated by blank lines with a single trailing newline.
def xae_format_program_loop(forms: list[Any], acc: XaeStrList) -> str:
    if (forms is None):
        return bytes_concat(reverse(cons("\n", acc)))
    else:
        s = xae_format_pretty(head(forms), 0)
        nxt = tail(forms)
        if (nxt is None):
            return xae_format_program_loop(nxt, cons(s, acc))
        else:
            return xae_format_program_loop(nxt, cons("\n\n", cons(s, acc)))

# Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
# compiled code.
def xae_format_program(forms) -> str:
    if (xae_proper_list_len_loop(forms, 0) < 0):
        return xae_raise("Expected pair")
    elif (forms is None):
        return ""
    else:
        return xae_format_program_loop(forms, None)

# Finds the terminating newline of a comment without allocating a substring.
# local
def xae_skip_comment(s: str, idx: int, n: int) -> int:
    end = bytes_find_byte(s, idx, 10)
    if (end < 0):
        return n
    else:
        return end

# Translates backslash escape characters inside string and |symbol| literals.
def xae_unesc_char(cc: int, ch: str) -> str:
    __xar_case_k = cc
    if al_equal(__xar_case_k, 110):
        return "\n"
    elif al_equal(__xar_case_k, 116):
        return "\t"
    elif al_equal(__xar_case_k, 114):
        return "\r"
    elif al_equal(__xar_case_k, 34):
        return "\""
    elif al_equal(__xar_case_k, 92):
        return "\\"
    else:
        return ch

# Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF.
def xae_scan_str(s: str, idx: int, n: int, seg_start: int, acc: XaeStrList, term: int) -> tuple[int, str]:
    if (idx >= n):
        return xae_raise(("Unterminated string literal" if al_num_eq(term, 34) else "Unterminated |symbol|"))
    else:
        cc = al_at(s, idx)
        if al_num_eq(cc, term):
            acc2 = (cons(al_sub(s, seg_start, idx), acc) if (idx > seg_start) else acc)
            return cons(al_wrap((idx + 1)), bytes_concat(reverse(acc2)))
        elif (al_num_eq(cc, 92) and (al_wrap((idx + 1)) < n)):
            acc2 = (cons(al_sub(s, seg_start, idx), acc) if (idx > seg_start) else acc)
            ncc = al_at(s, al_wrap((idx + 1)))
            rep = (
                xae_unesc_char(ncc, "")
                if (al_num_eq(ncc, 110) or
                    al_num_eq(ncc, 116) or
                    al_num_eq(ncc, 114) or
                    al_num_eq(ncc, 34) or
                    al_num_eq(ncc, 92))
                else string_ref(s, al_wrap((idx + 1)))
            )
            return xae_scan_str(s, al_wrap((idx + 2)), n, al_wrap((idx + 2)), cons(rep, acc2), term)
        else:
            return xae_scan_str(s, al_wrap((idx + 1)), n, seg_start, acc, term)

# Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
# Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
# local
def xae_tok_loop(s: str, start: int, n: int, acc: XaeTaggedList) -> XaeTaggedList:
    idx = bytes_skip_ws(s, start)
    if (idx >= n):
        return acc
    else:
        cc = al_at(s, idx)
        next = al_wrap((idx + 1))
        __xar_case_k = cc
        if al_equal(__xar_case_k, 59):
            return xae_tok_loop(s, xae_skip_comment(s, next, n), n, acc)
        elif al_equal(__xar_case_k, 35):
            if ((next < n) and al_num_eq(al_at(s, next), 40)):
                return xae_tok_loop(s, al_wrap((next + 1)), n, cons([6], acc))
            else:
                return xae_tok_atom(s, idx, next, n, acc)
        elif al_equal(__xar_case_k, 40):
            return xae_tok_loop(s, next, n, cons([1], acc))
        elif al_equal(__xar_case_k, 41):
            return xae_tok_loop(s, next, n, cons([2], acc))
        elif al_equal(__xar_case_k, 39):
            return xae_tok_loop(s, next, n, cons([3], acc))
        elif al_equal(__xar_case_k, 96):
            return xae_tok_loop(s, next, n, cons([7], acc))
        elif al_equal(__xar_case_k, 44):
            if ((next < n) and al_num_eq(al_at(s, next), 64)):
                return xae_tok_loop(s, al_wrap((next + 1)), n, cons([9], acc))
            else:
                return xae_tok_loop(s, next, n, cons([8], acc))
        elif al_equal(__xar_case_k, 34):
            res = xae_scan_str(s, next, n, next, None, 34)
            return xae_tok_loop(s, head(res), n, cons(cons(4, tail(res)), acc))
        elif al_equal(__xar_case_k, 124):
            res = xae_scan_str(s, next, n, next, None, 124)
            return xae_tok_loop(s, head(res), n, cons(cons(10, tail(res)), acc))
        else:
            return xae_tok_atom(s, idx, next, n, acc)

# Scans the remaining bytes of a bare atom with the runtime reader's delimiter set.
# local
def xae_tok_atom(s: str, idx: int, next: int, n: int, acc: XaeTaggedList) -> XaeTaggedList:
    end = bytes_scan_atom(s, next)
    return xae_tok_loop(s, end, n, cons(cons(5, al_sub(s, idx, end)), acc))

# Checks whether every byte in a string slice is an ASCII decimal digit.
def xae_all_digits(s: str, idx: int, n: int) -> bool:
    if (idx >= n):
        return True
    else:
        cc = al_at(s, idx)
        if ((cc < 48) or (cc > 57)):
            return None
        else:
            return xae_all_digits(s, al_wrap((idx + 1)), n)

# Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing.
def xae_is_int_str(s: str) -> bool:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) and (n > 1)):
            return xae_all_digits(s, 1, n)
        else:
            return xae_all_digits(s, 0, n)

# f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
# "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
# Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
def xae_fl_digits(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xae_fl_digits(s, (i + 1), n)
        else:
            return i

# Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits.
def xae_fl_exp_end(s: str, i: int, n: int) -> int:
    if ((i < n) and (al_equal(al_at(s, i), 101) or al_equal(al_at(s, i), 69))):
        j = (
            (i + 2)
            if (((i + 1) < n) and (al_equal(al_at(s, (i + 1)), 45) or al_equal(al_at(s, (i + 1)), 43)))
            else (i + 1)
        )
        k = xae_fl_digits(s, j, n)
        if al_equal(k, j):
            return -1
        else:
            return k
    else:
        return i

# Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols.
def xae_fl_lit_p(s: str) -> bool:
    n = al_len(s)
    c0 = (al_at(s, 0) if (n > 0) else 0)
    i1 = (1 if (al_equal(c0, 45) or al_equal(c0, 43)) else 0)
    e1 = xae_fl_digits(s, i1, n)
    if al_equal(e1, i1):
        return None
    else:
        dot = (al_bool((e1 < n)) and al_equal(al_at(s, e1), 46))
        e2 = (xae_fl_digits(s, (e1 + 1), n) if al_truthy(dot) else e1)
        if (al_truthy(dot) and al_equal(e2, (e1 + 1))):
            return None
        else:
            e3 = xae_fl_exp_end(s, e2, n)
            return ((dot if al_truthy(dot) else al_bool((e3 > e2))) if al_equal(e3, n) else None)

# Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols.
# local
def xae_parse_atom(s: str):
    n = al_len(s)
    cc = (al_at(s, 0) if (n > 0) else 0)
    if (al_num_eq(n, 1) and (al_num_eq(cc, 116) or al_num_eq(cc, 84))):
        return True
    elif (al_num_eq(n, 3) and
        (al_num_eq(cc, 110) or al_num_eq(cc, 78)) and
        al_equal(string_downcase(s), "nil")):
        return None
    elif (al_num_eq(cc, 45) or al_num_eq(cc, 43) or ((cc >= 48) and (cc <= 57))):
        if al_truthy(xae_is_int_str(s)):
            return al_int(s)
        elif al_truthy(xae_fl_lit_p(s)):
            return f64(s)
        else:
            return string_to_symbol(s)
    elif (al_num_eq(n, 1) and al_num_eq(cc, 46)):
        return xae_dot_marker()
    else:
        return string_to_symbol(s)

# Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward.
def xae_wrap_quotes(val, qs: list[int]):
    if (qs is None):
        return val
    else:
        q = head(qs)
        if al_num_eq(q, 7):
            return xae_wrap_quotes([sym("quasiquote"), val], tail(qs))
        elif al_num_eq(q, 8):
            return xae_wrap_quotes([sym("unquote"), val], tail(qs))
        elif al_num_eq(q, 9):
            return xae_wrap_quotes([sym("unquote-splicing"), val], tail(qs))
        else:
            return xae_wrap_quotes([sym("quote"), val], tail(qs))

# A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
# (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
def xae_dot_marker() -> float:
    return al_div(float(f64(0)), float(f64(0)))

# Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token.
def xae_dot_p(x) -> bool:
    return (f64p(x) and al_bool((not al_num_eq(x, x))))

# Converts a non-structural dotted-pair sentinel back into the ordinary symbol '.
def xae_undot(x):
    if al_truthy(xae_dot_p(x)):
        return sym(".")
    else:
        return x

# Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols.
def xae_fix_dots(ritems: list[Any], acc: list[Any]) -> list[Any]:
    if (ritems is None):
        return acc
    else:
        return xae_fix_dots(tail(ritems), cons(xae_undot(head(ritems)), acc))

# Reverses elements before a penultimate dot onto the dotted tail cdr.
def xae_build_dotted_rev(ritems: list[Any], acc):
    if (ritems is None):
        return acc
    else:
        return xae_build_dotted_rev(tail(ritems), cons(xae_undot(head(ritems)), acc))

# Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b).
def xae_has_dot_penult(ritems: list[Any]) -> bool:
    return (
        (
            (xae_dot_p(head(tail(ritems))) if pairp(tail(tail(ritems))) else None)
            if pairp(tail(ritems))
            else None
        )
        if pairp(ritems)
        else None
    )

# Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals.
def xae_close_frame(fkind: int, ritems: list[Any]):
    if al_num_eq(fkind, 2):
        if al_truthy(xae_has_dot_penult(ritems)):
            return xae_raise("Dotted pair syntax not allowed inside vector literal")
        else:
            return vec(*(xae_fix_dots(ritems, None)))
    elif al_truthy(xae_has_dot_penult(ritems)):
        return xae_build_dotted_rev(tail(tail(ritems)), xae_undot(head(ritems)))
    else:
        return xae_fix_dots(ritems, None)

# Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame.
# local
def xae_parse_attach(val, stk: list[list[Any]], kstk: list[int], qstk: list[list[int]], toks: XaeTaggedList) -> list[Any]:
    qs = head(qstk)
    if (qs is None):
        return xae_parse_loop(toks, cons(cons(val, head(stk)), tail(stk)), kstk, qstk)
    else:
        w = xae_wrap_quotes(xae_undot(val), qs)
        return xae_parse_loop(toks, cons(cons(w, head(stk)), tail(stk)), kstk, cons(None, tail(qstk)))

# kstk kinds: 0=TOP, 1=LIST, 2=VEC
# Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
# local
def xae_parse_loop(toks: XaeTaggedList, stk: list[list[Any]], kstk: list[int], qstk: list[list[int]]) -> list[Any]:
    if (toks is None):
        if (pairp(tail(stk)) or (not (head(qstk) is None))):
            return xae_raise("Unclosed '(' or '#(' or dangling quote")
        else:
            return xae_fix_dots(head(stk), None)
    else:
        tok = head(toks)
        rem = tail(toks)
        kind = head(tok)
        val = tail(tok)
        __xar_case_k = kind
        if al_equal(__xar_case_k, 3):
            return xae_parse_loop(rem, stk, kstk, cons(cons(3, head(qstk)), tail(qstk)))
        elif al_equal(__xar_case_k, 7):
            return xae_parse_loop(rem, stk, kstk, cons(cons(7, head(qstk)), tail(qstk)))
        elif al_equal(__xar_case_k, 8):
            return xae_parse_loop(rem, stk, kstk, cons(cons(8, head(qstk)), tail(qstk)))
        elif al_equal(__xar_case_k, 9):
            return xae_parse_loop(rem, stk, kstk, cons(cons(9, head(qstk)), tail(qstk)))
        elif al_equal(__xar_case_k, 1):
            return xae_parse_loop(rem, cons(None, stk), cons(1, kstk), cons(None, qstk))
        elif al_equal(__xar_case_k, 6):
            return xae_parse_loop(rem, cons(None, stk), cons(2, kstk), cons(None, qstk))
        elif al_equal(__xar_case_k, 2):
            if (tail(stk) is None):
                return xae_raise("Unexpected ')'")
            elif (not (head(qstk) is None)):
                return xae_raise("Dangling quote before ')'")
            else:
                closed = xae_close_frame(head(kstk), head(stk))
                return xae_parse_attach(closed, tail(stk), tail(kstk), tail(qstk), rem)
        elif al_equal(__xar_case_k, 4):
            return xae_parse_attach(val, stk, kstk, qstk, rem)
        elif al_equal(__xar_case_k, 10):
            return xae_parse_attach(string_to_symbol(val), stk, kstk, qstk, rem)
        else:
            return xae_parse_attach(xae_parse_atom(val), stk, kstk, qstk, rem)

# Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order.
# local
def xae_intern_toks(toks: XaeTaggedList, m: dict[Any, Any], acc: XaeTaggedList) -> XaeTaggedList:
    if (toks is None):
        return acc
    else:
        tok = head(toks)
        kind = head(tok)
        val = tail(tok)
        if al_num_eq(kind, 4):
            hit = m.get(val)
            if (hit is None):
                return xae_intern_toks(tail(toks), map_put(m, val, val), cons(tok, acc))
            else:
                return xae_intern_toks(tail(toks), m, cons(cons(4, hit), acc))
        elif (al_num_eq(kind, 5) and (al_len(val) >= 19) and al_truthy(xae_is_int_str(val))):
            key = [sym("big"), val]
            hit = m.get(key)
            n = (al_int(val) if (hit is None) else hit)
            return xae_intern_toks(tail(toks), (map_put(m, key, n) if (hit is None) else m), cons(cons(4, n), acc))
        else:
            return xae_intern_toks(tail(toks), m, cons(tok, acc))

# Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
def xae_skip_shebang(s: str, n: int) -> int:
    if ((n >= 2) and al_num_eq(al_at(s, 0), 35) and al_num_eq(al_at(s, 1), 33)):
        nl = xae_skip_comment(s, 2, n)
        if (nl < n):
            return al_wrap((nl + 1))
        else:
            return n
    else:
        return 0

# Pushes vector elements onto a worklist stack for the O(1)-stack interning scan.
# local
def xae_intern_push_vec_raw(v: list[Any], i: int, stk):
    if (i < 0):
        return stk
    else:
        return xae_intern_push_vec_raw(v, al_wrap((i - 1)), cons(al_at(v, i), stk))

# O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning.
# local
def xae_intern_need_p(stk) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rest = tail(stk)
        if stringp(x):
            return True
        elif pairp(x):
            return xae_intern_need_p(cons(head(x), cons(tail(x), rest)))
        elif (numberp(x) and (not al_truthy(xae_fix61p(x)))):
            return True
        elif vecp(x):
            return xae_intern_need_p(xae_intern_push_vec_raw(x, al_wrap((al_len(x) - 1)), rest))
        else:
            return xae_intern_need_p(rest)

# Counts cons cells along the spine of a possibly improper list (O(1) stack).
# local
def xae_intern_list_len(x, n: int) -> int:
    if pairp(x):
        return xae_intern_list_len(tail(x), al_wrap((n + 1)))
    else:
        return n

# Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack).
# local
def xae_intern_list_tail(x):
    if pairp(x):
        return xae_intern_list_tail(tail(x))
    else:
        return x

# Collects the spine elements of a possibly improper list in reverse order (O(1) stack).
# local
def xae_intern_rev_spine(x, acc):
    if pairp(x):
        return xae_intern_rev_spine(tail(x), cons(head(x), acc))
    else:
        return acc

# Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order.
# local
def xae_intern_push_rev(rxs, stk):
    if (rxs is None):
        return stk
    else:
        return xae_intern_push_rev(tail(rxs), cons(cons(0, head(rxs)), stk))

# Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order.
# local
def xae_intern_push_vec(v: list[Any], i: int, stk):
    if (i < 0):
        return stk
    else:
        return xae_intern_push_vec(v, al_wrap((i - 1)), cons(cons(0, al_at(v, i)), stk))

# Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`.
# local
def xae_intern_pop_n(n: int, vals, acc):
    if (n <= 0):
        return cons(acc, vals)
    else:
        return xae_intern_pop_n(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))

# True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write).
# local
def xae_intern_same_p(a, b) -> bool:
    if al_eq(a, b):
        return True
    elif (pairp(a) and pairp(b) and al_eq(head(a), head(b))):
        return xae_intern_same_p(tail(a), tail(b))
    else:
        return None

# True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack).
# local
def xae_intern_vec_same_p(xs, v: list[Any], i: int) -> bool:
    if (xs is None):
        return True
    else:
        return (xae_intern_vec_same_p(tail(xs), v, al_wrap((i + 1))) if al_eq(head(xs), al_at(v, i)) else None)

# O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing.
# local
def xae_intern_loop(stk, vals, m: dict[Any, Any]):
    if (stk is None):
        return (head(vals), m)
    else:
        fr = head(stk)
        kind = head(fr)
        x = tail(fr)
        rest = tail(stk)
        if al_num_eq(kind, 0):
            if (stringp(x) or (numberp(x) and (not al_truthy(xae_fix61p(x))))):
                hit = al_map_get_or(m, x, None)
                if (hit is None):
                    return xae_intern_loop(rest, cons(x, vals), map_put(m, x, x))
                else:
                    return xae_intern_loop(rest, cons(hit, vals), m)
            elif pairp(x):
                n = xae_intern_list_len(x, 0)
                tl = xae_intern_list_tail(x)
                rxs = xae_intern_rev_spine(x, None)
                st1 = (
                    cons(cons(1, cons(n, x)), rest)
                    if (tl is None)
                    else cons(cons(0, tl), cons(cons(2, cons(n, x)), rest))
                )
                return xae_intern_loop(xae_intern_push_rev(rxs, st1), vals, m)
            elif vecp(x):
                n = al_len(x)
                return xae_intern_loop(xae_intern_push_vec(x, al_wrap((n - 1)), cons(cons(3, cons(n, x)), rest)), vals, m)
            else:
                return xae_intern_loop(rest, cons(x, vals), m)
        elif al_num_eq(kind, 1):
            pr = xae_intern_pop_n(head(x), vals, None)
            return xae_intern_loop(rest, cons((tail(x) if al_truthy(xae_intern_same_p(head(pr), tail(x))) else head(pr)), tail(pr)), m)
        elif al_num_eq(kind, 2):
            pr = xae_intern_pop_n(head(x), tail(vals), head(vals))
            return xae_intern_loop(rest, cons((tail(x) if al_truthy(xae_intern_same_p(head(pr), tail(x))) else head(pr)), tail(pr)), m)
        else:
            pr = xae_intern_pop_n(head(x), vals, None)
            return xae_intern_loop(rest, cons(
                (tail(x) if al_truthy(xae_intern_vec_same_p(head(pr), tail(x), 0)) else vec(*head(pr))),
                tail(pr)
            ), m)

# Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack.
# local
def xae_intern_ast(x, m: dict[Any, Any]):
    if al_truthy(xae_intern_need_p([x])):
        return xae_intern_loop([cons(0, x)], None, m)
    else:
        return (x, m)

# Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity.
def xae_parse_lisp(src: str) -> list[Any]:
    r = try_parse_lisp(src)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return xae_raise(al_at(r, 1))
    else:
        forms = al_at(r, 1)
        if ((al_len(src) < 19) and (bytes_find_byte(src, 0, 34) < 0)):
            return forms
        else:
            res, _m = xae_intern_ast(forms, {})
            return res

# Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil.
def xae_assq(k, xs: list[Any]):
    if (xs is None):
        return None
    elif al_eq(k, head(head(xs))):
        return head(xs)
    else:
        return xae_assq(k, tail(xs))

# Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range.
# local
def xae_hmix(h: int, x: int) -> int:
    return (al_wrap(((h | x) * 1099511628211)) & 1152921504606846975)

# Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
# Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
# local
def xae_shape_code(x) -> int:
    if (x is None):
        return 1
    elif f64p(x):
        return 2
    elif numberp(x):
        if al_truthy(xae_fix61p(x)):
            return (3 | al_wrap(((x & 1048575) << 4)))
        else:
            return 3
    elif stringp(x):
        return (4 | al_wrap(((al_len(x) & 1048575) << 4)))
    elif symbolp(x):
        return 5
    elif pairp(x):
        return 6
    elif vecp(x):
        return (7 | al_wrap(((al_len(x) & 1048575) << 4)))
    elif mapp(x):
        return (8 | al_wrap(((al_len(x) & 1048575) << 4)))
    else:
        return 9

# Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
# structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
# local
def xae_node_hash(x) -> int:
    if pairp(x):
        a = head(x)
        d = tail(x)
        return xae_hmix(xae_hmix(xae_hmix(6, xae_shape_code(a)), xae_shape_code(d)), xae_hmix((xae_shape_code(head(a)) if pairp(a) else 0), (xae_shape_code(head(d)) if pairp(d) else 0)))
    elif vecp(x):
        n = al_len(x)
        return xae_hmix(xae_hmix(7, n), xae_hmix((xae_shape_code(al_at(x, 0)) if (n > 0) else 0), (xae_shape_code(al_at(x, 1)) if (n > 1) else 0)))
    elif mapp(x):
        return xae_hmix(8, al_len(x))
    else:
        return xae_hmix(9, xae_shape_code(x))

# Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
# flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
def xae_eqt_new() -> dict[Any, Any]:
    return {}

# Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes.
def xae_eqt_has(tab: dict[Any, Any], x) -> bool:
    b = al_map_get_or(tab, xae_node_hash(x), None)
    return (xae_memq(x, tail(b)) if (not (b is None)) else None)

# Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
# so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
def xae_eqt_add(tab: dict[Any, Any], x) -> dict[Any, Any]:
    h = xae_node_hash(x)
    b = al_map_get_or(tab, h, None)
    if (b is None):
        return map_put(tab, h, cons(1, [x]))
    elif (head(b) >= 64):
        return tab
    else:
        return map_put(tab, h, cons(al_wrap((head(b) + 1)), cons(x, tail(b))))

# Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil.
def xae_eqt_get(tab: dict[Any, Any], x):
    b = al_map_get_or(tab, xae_node_hash(x), None)
    if (b is None):
        return None
    else:
        return xae_assq(x, tail(b))

# Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64.
def xae_eqt_put(tab: dict[Any, Any], x, v) -> dict[Any, Any]:
    h = xae_node_hash(x)
    b = al_map_get_or(tab, h, None)
    if (b is None):
        return map_put(tab, h, cons(1, [cons(x, v)]))
    elif (head(b) >= 64):
        return tab
    else:
        return map_put(tab, h, cons(al_wrap((head(b) + 1)), cons(cons(x, v), tail(b))))

# Pushes vector elements onto an iterative work stack.
def xae_push_vec_work[A](v: list[A], idx: int, stk: list[A]) -> list[A]:
    if (idx < 0):
        return stk
    else:
        return xae_push_vec_work(v, al_wrap((idx - 1)), cons(al_at(v, idx), stk))

# Pushes map keys and values onto an iterative work stack.
def xae_push_map_work[K, V](m: dict[K, V], ks: list[K], stk: list[Any]) -> list[Any]:
    if (ks is None):
        return stk
    else:
        k0 = head(ks)
        return xae_push_map_work(m, tail(ks), cons(k0, cons(m.get(k0), stk)))

# Pushes keys and values from a (key . val) entry list onto an iterative work stack.
def xae_push_entries_work(entries: list[Any], stk: list[Any]) -> list[Any]:
    if (entries is None):
        return stk
    else:
        e = head(entries)
        return xae_push_entries_work(tail(entries), cons(head(e), cons(tail(e), stk)))

# Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table).
def xae_pure_loop(stk: list[Any], seen: dict[Any, Any]) -> bool:
    if (stk is None):
        return True
    else:
        item = head(stk)
        rem = tail(stk)
        if ((item is None) or
            numberp(item) or
            stringp(item) or
            symbolp(item) or
            al_truthy(pidp(item)) or
            f64p(item) or
            al_truthy(slicep(item)) or
            isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list) or
            isinstance(item, list)):
            return xae_pure_loop(rem, seen)
        elif al_truthy(xae_futurep(item)):
            return None
        elif (pairp(item) or vecp(item) or mapp(item)):
            if al_truthy(xae_eqt_has(seen, item)):
                return xae_pure_loop(rem, seen)
            else:
                ns = xae_eqt_add(seen, item)
                if pairp(item):
                    return xae_pure_loop(cons(head(item), cons(tail(item), rem)), ns)
                elif al_truthy(xae_raw_struct_p(item)):
                    return xae_pure_loop(cons(xae_raw_struct_inner(item), rem), ns)
                elif al_truthy(xae_nan_map_p(item)):
                    base = xae_nan_map_base(item)
                    s1 = xae_push_entries_work(xae_nan_map_entries(item), rem)
                    s2 = xae_push_map_work(base, map_keys(base), s1)
                    return xae_pure_loop(s2, ns)
                elif vecp(item):
                    return xae_pure_loop(xae_push_vec_work(item, al_wrap((al_len(item) - 1)), rem), ns)
                else:
                    return xae_pure_loop(xae_push_map_work(item, map_keys(item), rem), ns)
        else:
            return None

# Returns true iff a value and all nested containers are pure immutable values safe to send across actors.
def xae_is_pure_p(val) -> bool:
    return xae_pure_loop([val], xae_eqt_new())

# Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure.
def xae_check_pure(val, who: str):
    if al_truthy(xae_is_pure_p(val)):
        return val
    else:
        return xae_raise((who + ": value is not pure immutable: " + xae_format_sexp(val)))

# Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table).
def xae_wire_needs_pack_loop(stk: list[Any], seen: dict[Any, Any]) -> bool:
    if (stk is None):
        return None
    else:
        item = head(stk)
        rem = tail(stk)
        if (al_truthy(xae_raw_struct_p(item)) or al_truthy(xae_nan_map_p(item))):
            return True
        elif (pairp(item) or vecp(item) or mapp(item)):
            if al_truthy(xae_eqt_has(seen, item)):
                return xae_wire_needs_pack_loop(rem, seen)
            else:
                ns = xae_eqt_add(seen, item)
                if vecp(item):
                    return xae_wire_needs_pack_loop(xae_push_vec_work(item, al_wrap((al_len(item) - 1)), rem), ns)
                elif pairp(item):
                    return xae_wire_needs_pack_loop(cons(head(item), cons(tail(item), rem)), ns)
                else:
                    return xae_wire_needs_pack_loop(xae_push_map_work(item, map_keys(item), rem), ns)
        else:
            return xae_wire_needs_pack_loop(rem, seen)

# Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision).
def xae_wire_needs_pack_p(val) -> bool:
    return (
        True
        if (vecp(val) and al_num_eq(al_len(val), 3) and al_eq(al_at(val, 0), sym("__xae_wire_dag")))
        else xae_wire_needs_pack_loop([val], xae_eqt_new())
    )

# Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack.
def xae_wp_take(n: int, out: list[Any], acc: list[Any]):
    if (n <= 0):
        return (acc, out)
    else:
        return xae_wp_take(al_wrap((n - 1)), tail(out), cons(head(out), acc))

# Splits the first n slots off a child-order slot list, returning both halves in order.
def xae_wp_split(n: int, xs: list[Any], acc: list[Any]):
    if ((n <= 0) or (xs is None)):
        return (reverse(acc), xs)
    else:
        return xae_wp_split(al_wrap((n - 1)), tail(xs), cons(head(xs), acc))

# Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs.
def xae_wp_pair_slots(sls: list[Any], acc: list[Any]) -> list[Any]:
    if ((sls is None) or (tail(sls) is None)):
        return reverse(acc)
    else:
        return xae_wp_pair_slots(tail(tail(sls)), cons(cons(head(sls), head(tail(sls))), acc))

# Pushes visit frames for vector elements so element 0 is processed first.
def xae_wp_push_vec(v: list[Any], i: int, stk: list[Any]) -> list[Any]:
    if (i < 0):
        return stk
    else:
        return xae_wp_push_vec(v, al_wrap((i - 1)), cons(cons(sym("v"), al_at(v, i)), stk))

# Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order.
def xae_wp_push_map(m: dict[Any, Any], rks: list[Any], stk: list[Any]) -> list[Any]:
    if (rks is None):
        return stk
    else:
        k = head(rks)
        return xae_wp_push_map(m, tail(rks), cons(cons(sym("v"), k), cons(cons(sym("v"), m.get(k)), stk)))

# Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order.
def xae_wp_push_entries(rents: list[Any], stk: list[Any]) -> list[Any]:
    if (rents is None):
        return stk
    else:
        e = head(rents)
        return xae_wp_push_entries(tail(rents), cons(cons(sym("v"), head(e)), cons(cons(sym("v"), tail(e)), stk)))

# Assembles one completed post-order pack frame's wire node from its children's slots on the output stack.
def xae_wp_build(f: list[Any], out: list[Any]):
    k = al_at(f, 0)
    if al_eq(k, sym("ep")):
        sls, rest = xae_wp_take(2, out, None)
        return ([1, head(sls), head(tail(sls))], rest)
    elif al_eq(k, sym("ev")):
        sls, rest = xae_wp_take(al_at(f, 2), out, None)
        return ([2, sls], rest)
    elif al_eq(k, sym("em")):
        sls, rest = xae_wp_take(al_wrap((al_at(f, 2) * 2)), out, None)
        return ([3, xae_wp_pair_slots(sls, None)], rest)
    else:
        sls, rest = xae_wp_take(al_wrap((al_wrap((al_at(f, 2) + al_at(f, 3))) * 2)), out, None)
        bsl, nsl = xae_wp_split(al_wrap((al_at(f, 2) * 2)), sls, None)
        return ([4, xae_wp_pair_slots(bsl, None), xae_wp_pair_slots(nsl, None)], rest)

# Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
# post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
def xae_wire_pack_loop(stk: list[Any], out: list[Any], memo: dict[Any, Any], nodes: list[Any], nid: int):
    if (stk is None):
        return (head(out), memo, nodes, nid)
    else:
        f = head(stk)
        rem = tail(stk)
        if pairp(f):
            val = tail(f)
            contp = (pairp(val) or (vecp(val) or mapp(val)))
            hit = (xae_eqt_get(memo, val) if al_truthy(contp) else None)
            if (not al_truthy(contp)):
                return xae_wire_pack_loop(rem, cons(cons(0, val), out), memo, nodes, nid)
            elif (not (hit is None)):
                return xae_wire_pack_loop(rem, cons(cons(1, tail(hit)), out), memo, nodes, nid)
            elif al_truthy(xae_raw_struct_p(val)):
                return xae_wire_pack_loop(rem, cons(cons(1, nid), out), xae_eqt_put(memo, val, nid), cons([0, xae_raw_struct_rkind(val), xae_raw_struct_inner(val)], nodes), al_wrap((nid + 1)))
            elif al_truthy(xae_nan_map_p(val)):
                base = xae_nan_map_base(val)
                bks = map_keys(base)
                ents = xae_nan_map_entries(val)
                s1 = xae_wp_push_entries(reverse(ents), cons([sym("en"), val, al_len(bks), al_len(ents)], rem))
                s2 = xae_wp_push_map(base, reverse(bks), s1)
                return xae_wire_pack_loop(s2, out, memo, nodes, nid)
            elif vecp(val):
                return xae_wire_pack_loop(xae_wp_push_vec(val, al_wrap((al_len(val) - 1)), cons([sym("ev"), val, al_len(val)], rem)), out, memo, nodes, nid)
            elif pairp(val):
                return xae_wire_pack_loop(cons(cons(sym("v"), head(val)), cons(cons(sym("v"), tail(val)), cons([sym("ep"), val], rem))), out, memo, nodes, nid)
            else:
                ks = map_keys(val)
                return xae_wire_pack_loop(xae_wp_push_map(val, reverse(ks), cons([sym("em"), val, al_len(ks)], rem)), out, memo, nodes, nid)
        else:
            nd, rest = xae_wp_build(f, out)
            return xae_wire_pack_loop(rem, cons(cons(1, nid), rest), xae_eqt_put(memo, al_at(f, 1), nid), cons(nd, nodes), al_wrap((nid + 1)))

# Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire.
def xae_wire_pack_go(val, memo: dict[Any, Any], nodes: list[Any], nid: int):
    return xae_wire_pack_loop([cons(sym("v"), val)], None, memo, nodes, nid)

# Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent.
def xae_wire_pack(val):
    if al_truthy(xae_wire_needs_pack_p(val)):
        root_sl, _m, nodes, _nid = xae_wire_pack_go(val, xae_eqt_new(), None, 0)
        return [sym("__xae_wire_dag"), root_sl, vec(*reverse(nodes))]
    else:
        return val

# Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table.
def xae_dag_resolve(sl, tbl: dict[Any, Any]):
    if al_num_eq(head(sl), 0):
        return tail(sl)
    else:
        return tbl.get(tail(sl))

# Resolves a list of DAG wire slots into a proper list of unpacked element values.
def xae_dag_resolve_list(sls: list[Any], tbl: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (sls is None):
        return reverse(acc)
    else:
        return xae_dag_resolve_list(tail(sls), tbl, cons(xae_dag_resolve(head(sls), tbl), acc))

# Resolves a list of (k-slot . v-slot) pairs into a native host map.
def xae_dag_resolve_map(kvs: list[Any], tbl: dict[Any, Any], acc: dict[Any, Any]) -> dict[Any, Any]:
    if (kvs is None):
        return acc
    else:
        kv = head(kvs)
        return xae_dag_resolve_map(tail(kvs), tbl, map_put(acc, xae_dag_resolve(head(kv), tbl), xae_dag_resolve(tail(kv), tbl)))

# Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map.
def xae_dag_resolve_entries(kvs: list[Any], tbl: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (kvs is None):
        return reverse(acc)
    else:
        kv = head(kvs)
        return xae_dag_resolve_entries(tail(kvs), tbl, cons(cons(xae_dag_resolve(head(kv), tbl), xae_dag_resolve(tail(kv), tbl)), acc))

# Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion.
def xae_wire_unpack_dag_loop(nodes: list[Any], i: int, n: int, tbl: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return tbl
    else:
        nd = al_at(nodes, i)
        tag = al_at(nd, 0)
        v = (xae_make_raw_struct(al_at(nd, 1), al_at(nd, 2)) if al_num_eq(tag, 0) else (cons(xae_dag_resolve(al_at(nd, 1), tbl), xae_dag_resolve(al_at(nd, 2), tbl)) if al_num_eq(tag, 1) else (vec(*(xae_dag_resolve_list(al_at(nd, 1), tbl, None))) if al_num_eq(tag, 2) else (xae_dag_resolve_map(al_at(nd, 1), tbl, {}) if al_num_eq(tag, 3) else xae_make_nan_map(xae_dag_resolve_map(al_at(nd, 1), tbl, {}), xae_dag_resolve_entries(al_at(nd, 2), tbl, None))))))
        return xae_wire_unpack_dag_loop(nodes, al_wrap((i + 1)), n, map_put(tbl, i, v))

# Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked.
def xae_wire_unpack(val):
    if (vecp(val) and
        al_num_eq(al_len(val), 3) and
        al_eq(al_at(val, 0), sym("__xae_wire_dag")) and
        vecp(al_at(val, 2))):
        nodes = al_at(val, 2)
        tbl = xae_wire_unpack_dag_loop(nodes, 0, al_len(nodes), {})
        return xae_dag_resolve(al_at(val, 1), tbl)
    else:
        return val

# Extracts the numeric node id from a formatted #<pid node.local> value.
def xae_pid_node_id(pid: Pid) -> int:
    s = format_sexp(pid)
    dot = string_find(s, ".", 6)
    return al_int(al_sub(s, 6, dot))

# Extracts the numeric local actor id from a formatted #<pid node.local> value.
def xae_pid_local_id(pid: Pid) -> int:
    s = format_sexp(pid)
    dot = string_find(s, ".", 6)
    n = al_len(s)
    return al_int(al_sub(s, al_wrap((dot + 1)), al_wrap((n - 1))))

# Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn.
def xae_snap_clo(desc: list[Any], sub: XaeLenv) -> list[Any]:
    rt0 = al_vec_get_or(desc, 10, None)
    rt_wire = (cons(sym("__xae_wire_lamrt"), tail(rt0)) if al_truthy(xae_lam_pt_p(rt0)) else rt0)
    is_lam = al_bool((not al_num_eq((al_vec_get_or(desc, 11, 0) & 8), 0)))
    return [
        sym("sc"),
        al_at(desc, 1),
        al_at(desc, 2),
        sub,
        al_at(desc, 5),
        al_at(desc, 6),
        al_at(desc, 7),
        al_vec_get_or(desc, 9, None),
        rt_wire,
        is_lam,
        al_vec_get_or(desc, 12, -1),
        al_vec_get_or(desc, 13, -1)
    ]

# Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors.
def xae_snap_lenv(lenv: XaeLenv, depth: int, acc: XaeLenv) -> XaeLenv:
    if (lenv is None):
        return reverse(acc)
    else:
        ent = head(lenv)
        sym_2 = head(ent)
        v = tail(ent)
        if al_truthy(xae_futurep(v)):
            if (depth > 0):
                tdesc = (al_at(v(), 1))()
                sub = xae_snap_lenv(al_at(tdesc, 3), al_wrap((depth - 1)), None)
                return xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, [sym("sfut"), xae_snap_clo(tdesc, sub)]), acc))
            else:
                return xae_snap_lenv(tail(lenv), depth, acc)
        elif al_truthy(xae_is_pure_p(v)):
            return xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, [sym("sv"), xae_wire_pack(v)]), acc))
        elif al_truthy(functionp(v)):
            desc = v()
            if al_eq(al_at(desc, 0), sym("xae-builtin")):
                return xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, [sym("sb"), al_at(desc, 1)]), acc))
            elif al_eq(al_at(desc, 0), sym("xae-raw-ctor")):
                return xae_snap_lenv(tail(lenv), depth, cons(
                    cons(
                        sym_2,
                        [
                            sym("sraw"),
                            al_at(desc, 1),
                            al_at(desc, 2),
                            al_at(desc, 3),
                            al_at(desc, 4),
                            al_at(desc, 6),
                            al_at(desc, 7)
                        ]
                    ),
                    acc
                ))
            elif al_eq(al_at(desc, 0), sym("xae-trait-disp")):
                return xae_snap_lenv(tail(lenv), depth, cons(
                    cons(sym_2, [sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]),
                    acc
                ))
            elif (al_eq(al_at(desc, 0), sym("xae-clo")) and (depth > 0)):
                sub = xae_snap_lenv(al_at(desc, 3), al_wrap((depth - 1)), None)
                return xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, xae_snap_clo(desc, sub)), acc))
            else:
                return xae_snap_lenv(tail(lenv), depth, acc)
        else:
            return xae_snap_lenv(tail(lenv), depth, acc)

# Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn.
def xae_snap_fn(fn: XaeCallable) -> list[Any]:
    desc = fn()
    if al_eq(al_at(desc, 0), sym("xae-builtin")):
        return [sym("sb"), al_at(desc, 1)]
    elif al_eq(al_at(desc, 0), sym("xae-raw-ctor")):
        return [
            sym("sraw"),
            al_at(desc, 1),
            al_at(desc, 2),
            al_at(desc, 3),
            al_at(desc, 4),
            al_at(desc, 6),
            al_at(desc, 7)
        ]
    elif al_eq(al_at(desc, 0), sym("xae-trait-disp")):
        return [sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]
    else:
        return xae_snap_clo(desc, xae_snap_lenv(al_at(desc, 3), 4, None))

# Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors.
def xae_snap_genv_loop(m: XaeSymMap, ks: XaeSymList, acc: XaeSymMap) -> XaeSymMap:
    if (ks is None):
        return acc
    else:
        sym_2 = head(ks)
        v = m.get(sym_2)
        if al_truthy(functionp(v)):
            desc = v()
            if al_eq(al_at(desc, 0), xae_future_sentinel):
                return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, [sym("sfut"), xae_snap_fn(al_at(desc, 1))]))
            elif al_eq(al_at(desc, 0), sym("xae-builtin")):
                if al_eq(al_at(desc, 1), sym_2):
                    return xae_snap_genv_loop(m, tail(ks), acc)
                else:
                    return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, [sym("sb"), al_at(desc, 1)]))
            elif al_eq(al_at(desc, 0), sym("xae-raw-ctor")):
                return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, [
                    sym("sraw"),
                    al_at(desc, 1),
                    al_at(desc, 2),
                    al_at(desc, 3),
                    al_at(desc, 4),
                    al_at(desc, 6),
                    al_at(desc, 7)
                ]))
            elif al_eq(al_at(desc, 0), sym("xae-trait-disp")):
                return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, [sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]))
            else:
                sub = xae_snap_lenv(al_at(desc, 3), 4, None)
                return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, xae_snap_clo(desc, sub)))
        elif al_truthy(xae_is_pure_p(v)):
            return xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, [sym("sv"), xae_wire_pack(v)]))
        else:
            return xae_snap_genv_loop(m, tail(ks), acc)

# Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor.
def xae_snap_genv(genv: list[Any]) -> list[Any]:
    m = xae_genv_bindings(genv)
    return [
        xae_snap_genv_loop(m, map_keys(m), {}),
        xae_genv_node(genv),
        xae_genv_peers(genv),
        xae_genv_structs(genv),
        xae_genv_ctr(genv),
        xae_genv_caps(genv)
    ]

# Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot.
def xae_restore_lenv(entries: XaeLenv, genv: list[Any], acc: XaeLenv) -> XaeLenv:
    if (entries is None):
        return reverse(acc)
    else:
        ent = head(entries)
        sym_2 = head(ent)
        val = xae_restore_val(tail(ent), genv)
        return xae_restore_lenv(tail(entries), genv, cons(cons(sym_2, val), acc))

# Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv.
def xae_restore_val(sval: list[Any], genv: list[Any]):
    tag = al_at(sval, 0)
    if al_eq(tag, sym("sv")):
        return xae_wire_unpack(al_at(sval, 1))
    elif al_eq(tag, sym("sfut")):
        return xae_make_future(xae_restore_val(al_at(sval, 1), genv))
    elif al_eq(tag, sym("sb")):
        return xae_genv_bindings(genv).get(al_at(sval, 1))
    elif al_eq(tag, sym("sraw")):
        return xae_make_raw_ctor(al_at(sval, 1), al_at(sval, 2), al_at(sval, 3), al_at(sval, 4), genv, al_at(sval, 5), al_vec_get_or(sval, 6, None))
    elif al_eq(tag, sym("stdisp")):
        return xae_make_trait_disp(al_at(sval, 1), al_at(sval, 2), al_at(sval, 3), al_at(sval, 4))
    else:
        rlenv = xae_restore_lenv(al_at(sval, 3), genv, None)
        reqs = al_vec_get_or(sval, 5, None)
        ens = al_vec_get_or(sval, 6, None)
        ptypes = al_vec_get_or(sval, 7, None)
        rt_wire = al_vec_get_or(sval, 8, None)
        rt = (
            cons(xae_lam_ret_tag, tail(rt_wire))
            if (pairp(rt_wire) and al_eq(head(rt_wire), sym("__xae_wire_lamrt")))
            else rt_wire
        )
        is_lam = al_vec_get_or(sval, 9, None)
        rest_idx = al_vec_get_or(sval, 10, -1)
        if al_truthy(is_lam):
            return xae_make_lam_clo(al_at(sval, 1), al_at(sval, 2), rlenv, genv, ptypes, rt, rest_idx)
        else:
            return xae_make_clo_trc(al_at(sval, 1), al_at(sval, 2), rlenv, genv, al_at(sval, 4), reqs, ens, None, ptypes, rt, rest_idx, al_vec_get_or(sval, 11, -1))

# Populates a newly spawned child actor's global environment from the parent's binding snapshot.
def xae_restore_genv_loop(snap_map: XaeSymMap, ks: XaeSymList, genv: list[Any]) -> list[Any]:
    if (ks is None):
        return genv
    else:
        sym_2 = head(ks)
        val = xae_restore_val(snap_map.get(sym_2), genv)
        ng = xae_env_define_global(sym_2, val, genv)
        return xae_restore_genv_loop(snap_map, tail(ks), ng)

# Top-level zero-capture entry point invoked by native OS-thread (spawn ...)
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_actor_entry(fn_snap, args, genv_snap, spawner_pid):
    cg0 = xae_make_env_ex(True)
    cg1 = xae_genv_with_node(cg0, al_at(genv_snap, 1))
    cg2 = xae_genv_with_peers(cg1, al_at(genv_snap, 2))
    cg3 = xae_genv_with_structs(cg2, al_at(genv_snap, 3))
    cg4 = xae_genv_with_caps(xae_genv_with_ctr(cg3, al_at(genv_snap, 4)), al_vec_get_or(genv_snap, 5, xae_caps_all()))
    smap = al_at(genv_snap, 0)
    cgenv = xae_restore_genv_loop(smap, map_keys(smap), cg4)
    fn = xae_restore_val(fn_snap, cgenv)
    uargs = xae_wire_unpack(args)
    res = catch_return(lambda: (lambda v, _ng: cons(xae_ok_sentinel, v))(*(xae_apply_tail(fn, uargs, cgenv))))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        None
    else:
        raise RuntimeError("actor-crash")
    return None

# Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
# !caps: !actors
def xae_recv_raw_blocking(genv):
    return (xae_wire_unpack(recv()), genv)

# Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
# !caps: !actors
def xae_recv_raw_timeout(ms, genv):
    r = recv_timeout(ms)
    return ((None if (r is None) else cons(head(r), xae_wire_unpack(tail(r)))), genv)

# Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match.
# !caps: (!io !actors)
def xae_recv_mbox_until(deadline, genv):
    if (deadline < 0):
        return (cons(sym("ok"), xae_wire_unpack(recv())), genv)
    elif al_num_eq(deadline, 0):
        r = recv_timeout(0)
        return ((None if (r is None) else cons(head(r), xae_wire_unpack(tail(r)))), genv)
    else:
        rem = (deadline - sys_time_ns())
        if (rem <= 0):
            return (None, genv)
        else:
            wms0 = al_div(rem, 1000000)
            wms = (1 if (wms0 <= 0) else wms0)
            hit = recv_timeout(wms)
            if (hit is None):
                return xae_recv_mbox_until(deadline, genv)
            else:
                return (cons(head(hit), xae_wire_unpack(tail(hit))), genv)

# Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive.
# !caps: !actors
def xae_recv_loop(genv):
    return xae_recv_raw_blocking((map_put(genv, 17, None) if al_eq(al_at(genv, 17), sym("plain-maps")) else genv))

# Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages.
# !caps: !actors
def xae_recv_timeout_loop(ms, genv):
    return xae_recv_raw_timeout(ms, (map_put(genv, 17, None) if al_eq(al_at(genv, 17), sym("plain-maps")) else genv))

